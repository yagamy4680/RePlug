#include "policy.h"

static uint32_t word(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
        ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static void revoke(struct d_policy *p, bool fault) {
    p->owner = D_NONE;
    p->path = D_NONE_PATH;
    p->routes = 0;
    p->limit_ma = 0;
    p->latched = p->latched || fault;
    p->last_seq = 0;
    /* Never wrap into a previous session. Re-provision at exhaustion. */
    if (p->generation != UINT32_MAX) ++p->generation;
}
static bool online(const struct d_inputs *in) {
    return in->j3_live && in->control_ok && !in->hub_reset && !in->tripped;
}
void d_tick(struct d_policy *p, const struct d_inputs *in, uint32_t now) {
    if (p->owner == D_NONE) {
        if (in->tripped) p->latched = true;
        return;
    }
    if (!online(in) || now - p->renewed_at >= D_LEASE_MS ||
        (p->owner == D_I2C && !in->pi_live) ||
        (p->path != D_NONE_PATH && (in->jumper != p->path ||
                                   in->approved_ma < p->limit_ma)) ||
        (p->path == D_EXTERNAL && !in->external_valid) ||
        (p->routes && (!in->rail_ok || !in->vtref_ok)) ||
        ((p->routes & D_PI_UART) && !in->pi_live) ||
        ((p->routes & D_SERVICE) && !in->service_budget))
        revoke(p,true);
}
enum d_result d_request(struct d_policy *p, const struct d_inputs *in,
                        uint32_t now, enum d_port src, const uint8_t *b,
                        size_t len) {
    d_tick(p,in,now);
    if (!b || (src != D_I2C && src != D_HID) ||
        len != (src == D_I2C ? D_FRAME_BYTES : D_HID_BYTES) ||
        b[0] != 1 || b[1] > D_CLEAR || b[3] || b[14] || b[15])
        return D_FRAME;
    for (size_t i=D_FRAME_BYTES; i<len; ++i)
        if (b[i]) return D_FRAME;
    const uint8_t op=b[1], arg=b[2];
    const uint32_t gen=word(b+4), seq=word(b+8);
    const uint16_t ma=(uint16_t)word(b+12);
    if ((op != D_ARM && ma) ||
        (op != D_ATTACH && op != D_ARM && arg)) return D_FRAME;
    if (op == D_STATUS) return D_OK;
    if (op == D_OFF) {
        if (p->owner != D_NONE) revoke(p,false);
        return D_OK;
    }
    if (src == D_I2C && !in->pi_live) return D_BLOCKED;
    if (gen != p->generation || gen == UINT32_MAX ||
        seq == 0 || seq <= p->last_seq) return D_STALE;
    if (op == D_CLEAR) {
        if (p->owner != D_NONE || !p->latched ||
            !online(in) || !in->off_confirmed) return D_BLOCKED;
        p->latched=false;
        revoke(p,false);
        return D_OK;
    }
    if (p->latched) return D_LATCHED;
    if (!online(in)) return D_BLOCKED;
    if (op == D_CLAIM) {
        if (p->owner != D_NONE) return D_BUSY;
        if (!in->off_confirmed) return D_BLOCKED;
        p->owner=src;
        p->renewed_at=now;
        p->last_seq=seq;
        return D_OK;
    }
    if (p->owner != src) return D_BUSY;
    p->last_seq=seq; /* consume denied operations too, no deferred execution */
    if (op == D_RENEW) {
        p->renewed_at=now;
        return D_OK;
    }
    if (op == D_ARM) {
        if (p->path != D_NONE_PATH || !in->off_confirmed ||
            (arg != D_HOST && arg != D_EXTERNAL) || arg != in->jumper ||
            (arg == D_EXTERNAL && !in->external_valid) ||
            !ma || ma > 300 || ma > in->approved_ma) return D_BLOCKED;
        p->path=(enum d_path)arg;
        p->limit_ma=ma;
        return D_OK;
    }
    if (op == D_ATTACH) {
        /* To change an active route, request isolation first. Hardware must
         * still complete break-before-make even for adjacent requests. */
        if (arg && (p->routes || p->path==D_NONE_PATH ||
            !in->rail_ok || !in->vtref_ok || arg>31 ||
            (arg & (D_PICO|D_ARM14)) == (D_PICO|D_ARM14) ||
            (arg & (D_CDC|D_PI_UART)) == (D_CDC|D_PI_UART) ||
            ((arg & D_PI_UART) && !in->pi_live) ||
            ((arg & D_SERVICE) && (arg != D_SERVICE || !in->service_budget))))
            return D_BLOCKED;
        p->routes=arg;
        return D_OK;
    }
    return D_FRAME;
}

