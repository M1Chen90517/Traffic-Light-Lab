#include <reg51.h>
unsigned char code LED[12] = {0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0XFF,0XF6};
unsigned char code dispbit[8] = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f};
unsigned char dat[8] = {2,5,2,5,2,5,2,5};
void delay(unsigned int x)
{
    unsigned char i;
    while(x--)
    {
        for (i=0; i<100;i++);
    }
}
void main(void)
{
   	unsigned char dat[8] = {2,5,2,5,2,5,2,5};
    unsigned char ledcount = 0;
    unsigned char second = 25;
    unsigned int count = 0;
    while(1)
    {
        count ++;
        if(count >200)
        {
            count = 0;
            second = (second == 0) ? 25 : second - 1;
			dat[0] = second/10;
			dat[1] = second%10;
            dat[2] = second/10;
            dat[3] = second%10;
			dat[4] = second/10;
            dat[5] = second%10;
			dat[6] = second/10;
			dat[7] = second%10;
        }
        P2 =0xff;
        P0 = LED[dat[ledcount]];
        P2 = dispbit[ledcount];
        ledcount ++;
        if(ledcount >7)
            ledcount =0;
        delay(5);
    }
}

