/* Draft D protocol and grant model. No peripheral access or power sequencing.
 * Run serialized by the device task. The sequencer must ALSO permit every action.
 */
#ifndef REPLUG_D_POLICY_H
#define REPLUG_D_POLICY_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

enum d_port { D_NONE, D_I2C, D_HID };
enum d_op { D_STATUS, D_CLAIM, D_RENEW, D_ARM, D_ATTACH, D_OFF, D_CLEAR };
enum d_result { D_OK, D_FRAME, D_BUSY, D_STALE, D_BLOCKED, D_LATCHED };
enum d_path { D_NONE_PATH, D_HOST, D_EXTERNAL };
enum { D_PICO=1, D_ARM14=2, D_CDC=4, D_PI_UART=8, D_SERVICE=16 };
enum { D_LEASE_MS=2000, D_FRAME_BYTES=16, D_HID_BYTES=64 };

struct d_inputs {
    bool j3_live, control_ok, tripped, off_confirmed, rail_ok, vtref_ok;
    bool external_valid, service_budget, pi_live, hub_reset;
    enum d_path jumper; /* Operator's power-off declaration. J16 has no sensor. */
    uint16_t approved_ma; /* local supply and harness policy, zero if unknown */
};
struct d_policy {
    enum d_port owner;
    enum d_path path;
    uint32_t generation, last_seq, renewed_at;
    uint16_t limit_ma;
    uint8_t routes;
    bool latched;
};
void d_tick(struct d_policy *p, const struct d_inputs *in, uint32_t now);
enum d_result d_request(struct d_policy *p, const struct d_inputs *in,
                        uint32_t now, enum d_port src, const uint8_t *buf,
                        size_t len);
#endif

