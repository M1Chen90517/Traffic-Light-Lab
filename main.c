#include <reg51.h>
/* 12 MHz, 12T. T0 mode 2: 250 us per overflow. */
unsigned char code glyph[]={192,249,164,176,153,146,130,248,128,144};
unsigned char phase=0,remain=25,slot=0;
unsigned int ticks=0;
void advance(void){
    if(remain>1) remain--;
    else {phase=(phase+1)&1;remain=25;}
}
unsigned char lamps(void){
    unsigned char green;
    if(remain<=3) return phase?0xEB:0xDD;
    green=(remain>8 || (remain&1)==1);
    if(phase) return green?0xF3:0xFB;
    return green?0xDE:0xDF;
}
void timer0(void) interrupt 1 {
    static unsigned char sub=0;
    if(++sub<4) return;
    sub=0;
    if(++ticks==1000){ticks=0;advance();P3=lamps();}
    P2=255;
    P0=glyph[(slot&1)?remain%10:remain/10];
    P2=~(1<<slot);
    slot=(slot+1)&7;
}
void main(void){
    P2=255;P3=lamps();
    TMOD=2;TH0=6;TL0=6;TF0=0;ET0=1;EA=1;TR0=1;
    while(1){}
}


