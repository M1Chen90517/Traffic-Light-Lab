/* Classic 12T 8051, 12 MHz. Common anode, bit 0=a, bit 7=dp. */
#ifdef HOST_TEST
#define code
#define ISR
static unsigned char P0,P2,TH0,TL0;
#else
#include <reg51.h>
#define ISR interrupt 1
#endif
static unsigned char code segments[10] = {
    0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90
};
static unsigned char remaining=25, slot=0, tens=2, units=5;
static unsigned int ms=0;

void timer0(void) ISR
{
    TH0=0xfc;
    TL0=0x18;
    P2=0xff;
    P0=segments[(slot & 1) ? units : tens];
    P2=(unsigned char)~(1U << slot);
    slot=(slot+1)&7;
    if (++ms==1000) {
        ms=0;
        if (remaining==0) remaining=25;
        else --remaining;
        tens=remaining/10;
        units=remaining%10;
    }
}

#ifndef HOST_TEST
void main(void)
{
    P2=0xff;
    TMOD=(TMOD & 0xf0)|1;
    TH0=0xfc;
    TL0=0x18;
    ET0=1;
    EA=1;
    TR0=1;
    while(1) {}
}
#endif
