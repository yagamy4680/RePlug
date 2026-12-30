#include "policy.h"
#include <stdio.h>
#include <assert.h>
#ifdef NDEBUG
#error Assertions must be enabled
#endif
static struct d_policy p;
static struct d_inputs in;
static uint32_t ms;
static unsigned checks;
static uint8_t f[64];
static void set32(uint8_t *b, uint32_t v) {
    for (unsigned i=0; i<4; ++i) b[i]=(uint8_t)(v>>(8*i));
}
static void setup(void) {
    ms=UINT32_MAX-100u;
    p=(struct d_policy){.generation=7};
    in=(struct d_inputs){.j3_live=true,.control_ok=true,.off_confirmed=true,
        .external_valid=true,.pi_live=true,.jumper=D_HOST,.approved_ma=300};
}
static void send(enum d_port port, uint8_t op, uint8_t arg, uint16_t ma,
                 enum d_result result) {
    f[0]=1; f[1]=op; f[2]=arg;
    set32(f+4,p.generation); set32(f+8,p.last_seq+1); set32(f+12,ma);
    assert(d_request(&p,&in,ms,port,f,port==D_HID?64u:16u)==result);
    ++checks;
}
static void armed(enum d_port port) {
    setup();
    send(port,D_CLAIM,0,0,D_OK);
    send(port,D_ARM,D_HOST,300,D_OK);
    in.off_confirmed=false; in.rail_ok=true; in.vtref_ok=true;
}
int main(void) {
    for (int n=1;n<=2;++n) {
        enum d_port own = n==1 ? D_I2C : D_HID;
        enum d_port other = n==1 ? D_HID : D_I2C;
        setup();
        send(own,D_CLAIM,0,0,D_OK);
        send(other,D_CLAIM,0,0,D_BUSY);
        send(other,D_STATUS,0,0,D_OK);
        send(other,D_RENEW,0,0,D_BUSY);
        send(own,D_ARM,D_EXTERNAL,200,D_BLOCKED);
        send(own,D_ARM,D_HOST,301,D_BLOCKED);
        in.approved_ma=100;
        send(own,D_ARM,D_HOST,200,D_BLOCKED);
        send(own,D_ARM,D_HOST,100,D_OK);
        send(own,D_ATTACH,D_PICO,0,D_BLOCKED);
        in.rail_ok=true;in.vtref_ok=true;in.off_confirmed=false;
        send(own,D_ATTACH,D_PICO|D_CDC,0,D_OK);
        assert(d_request(&p,&in,ms,own,f,n==1?16u:64u)==D_STALE);
        send(own,D_ATTACH,D_ARM14,0,D_BLOCKED);
        send(own,D_ATTACH,0,0,D_OK);
        send(own,D_ATTACH,D_ARM14|D_PI_UART,0,D_OK);
        in.vtref_ok=false;
        d_tick(&p,&in,ms);
        assert(p.latched && !p.owner && !p.path && !p.routes && p.generation==8);
        send(other,D_OFF,0,0,D_OK);
        send(own,D_CLEAR,0,0,D_BLOCKED);
        in.off_confirmed=true; in.rail_ok=false;
        send(own,D_CLEAR,0,0,D_OK);
        send(own,D_CLAIM,0,0,D_OK);
        in.jumper=D_EXTERNAL;in.external_valid=false;
        send(own,D_ARM,D_EXTERNAL,100,D_BLOCKED);
        in.external_valid=true;
        send(own,D_ARM,D_EXTERNAL,100,D_OK);
        in.external_valid=false;
        d_tick(&p,&in,ms);
        assert(!p.path && p.latched && in.j3_live);
        armed(own);
        ms+=1999;send(own,D_RENEW,0,0,D_OK);
        ms+=1999;d_tick(&p,&in,ms);assert(p.owner==own);
        ms+=1;d_tick(&p,&in,ms);assert(!p.owner && p.latched);
        armed(own);send(other,D_OFF,0,0,D_OK);
        assert(!p.path && !p.owner && !p.latched);
        printf("ok  %s  arbitration, lease wrap, stale command, isolation, loss of EXT\n",n==1?"I2C":"HID");
    }
    for (unsigned a=0;a<256;++a) {
        armed(D_HID);in.service_budget=true;
        bool valid=(a==0 || a==1 || a==2 || a==4 || a==5 || a==6 ||
                    a==8 || a==9 || a==10 || a==16);
        send(D_HID,D_ATTACH,(uint8_t)a,0,valid?D_OK:D_BLOCKED);
        assert(p.routes==(valid?a:0));
    }
    puts("ok  all 256 route masks");
    armed(D_HID);send(D_HID,D_ATTACH,D_SERVICE,0,D_BLOCKED);
    in.service_budget=true; send(D_HID,D_ATTACH,D_SERVICE,0,D_OK);
    in.service_budget=false;d_tick(&p,&in,ms);assert(p.latched && !p.routes);
    armed(D_HID);in.pi_live=false;
    send(D_HID,D_ATTACH,D_PI_UART,0,D_BLOCKED);
    send(D_HID,D_ATTACH,D_ARM14|D_CDC,0,D_OK);
    in.hub_reset=true;d_tick(&p,&in,ms);assert(p.latched && !p.path);
    armed(D_HID);in.approved_ma=100;d_tick(&p,&in,ms);assert(p.latched);
    armed(D_I2C);in.tripped=true;d_tick(&p,&in,ms);assert(!p.path && p.latched);
    armed(D_I2C);in.pi_live=false;d_tick(&p,&in,ms);assert(!p.owner);
    armed(D_HID);in.j3_live=false;d_tick(&p,&in,ms);assert(!p.owner);
    setup();p.generation=UINT32_MAX;
    send(D_HID,D_CLAIM,0,0,D_STALE);
    setup();
    for (size_t n=0;n<64;++n) assert(d_request(&p,&in,ms,D_HID,f,n)==D_FRAME);
    for (size_t n=16;n<64;++n) {
        f[n]=1; assert(d_request(&p,&in,ms,D_HID,f,64)==D_FRAME); f[n]=0;
    }
    assert(!p.owner && !p.path);
    puts("ok  service budget, disconnected Pi, hub reset, fault, frame lengths and padding");
    printf("passed  %u command expectations plus state and framing assertions\n",checks);
    return 0;
}

