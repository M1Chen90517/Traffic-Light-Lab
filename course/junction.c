#include <reg51.h>
#define LEDSS1 0
#define LEDSS2 1
#define LEDSN1 2
#define LEDSN2 3
#define LEDSW1 4
#define LEDSW2 5
#define LEDSE1 6
#define LEDSE2 7

sbit NSG = P3^0;
sbit NSY = P3^1;
sbit NSR = P3^2;
sbit WEG = P3^3;
sbit WEY = P3^4;
sbit WER = P3^5;

unsigned char code LED[12] = {0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90,0xff,0xf6};
unsigned char code dispbit[8] = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f};
unsigned char dat[8] = {0,0,0,0,0,0,0,0};


void delay(unsigned int x)
{
    unsigned char i;
    while(x--)
    {
        for(i=0;i<100;i++);
    }
}


void save_dat(unsigned char second)
{
    dat[LEDSS1] = second/10;
    dat[LEDSN1] = second/10;
    dat[LEDSW1] = second/10;
    dat[LEDSE1] = second/10;
    dat[LEDSS2] = second%10;
    dat[LEDSN2] = second%10;
    dat[LEDSW2] = second%10;
    dat[LEDSE2] = second%10;
}

void main(void)
{
    unsigned char ledcount = 0;
    unsigned int circle_count = 0;
    unsigned char second = 25;
    unsigned char jtd_status = 1;
    unsigned char flash_count = 3;

    NSG = 1;
    NSY = 1;
    WEG = 1;
    WEY = 1;
    NSR = 0;
    WER = 0;

    save_dat(second);

    while(1)
    {
        switch(jtd_status)
        {
            case 0x01:
                if((circle_count % 200) == 0)
                {
                    NSR = 1;
                    WER = 0;
                    NSG = 0;
                    WEY = 1;
                    save_dat(second);
                    second--;
                }
                if(circle_count > 3200)
                {
                    circle_count = 0;
                    jtd_status = 2;
                }
                break;

            case 0x02:
                if(circle_count > 200)
                {
                    NSG = 1;
                    circle_count = 0;
                    save_dat(second);
                    second--;
                    flash_count--;
                    if(flash_count > 0)
                        jtd_status = 3;
                    else
                        jtd_status = 4;
                }
                break;

            case 0x03:
                if(circle_count > 200)
                {
                    NSG = 0;
                    circle_count = 0;
                    save_dat(second);
                    second--;
                    jtd_status = 2;
                }
                break;

            case 0x04:
                if(circle_count > 200)
                {
                    NSY = 0;
                    circle_count = 0;
                    save_dat(second);
                    second--;
                    if(second == 0)
                    {
                        jtd_status = 5;
                        second = 25;
                    }
                }
                break;

            case 0x05:
                if((circle_count % 200) == 0)
                {
                    NSY = 1;
                    NSR = 0;
                    WER = 1;
                    NSG = 1;
                    WEG = 0;
                    save_dat(second);
                    second--;
                }
                if(circle_count > 3200)
                {
                    circle_count = 0;
                    jtd_status = 6;
                    flash_count = 3;
                }
                break;

            case 0x06:
                if(circle_count > 200)
                {
                    WEG = 1;
                    circle_count = 0;
                    save_dat(second);
                    second--;
                    flash_count--;
                    if(flash_count > 0)
                        jtd_status = 7;
                    else
                        jtd_status = 8;
                }
                break;

            case 0x07:
                if(circle_count > 200)
                {
                    WEG = 0;
                    circle_count = 0;
                    save_dat(second);
                    second--;
                    jtd_status = 6;
                }
                break;

            case 0x08:
                if(circle_count > 200)
                {
                    WEY = 0;
                    circle_count = 0;
                    save_dat(second);
                    second--;
                    if(second == 0)
                    {
                        jtd_status = 1;
                        second = 25;
                        flash_count = 3;
                    }
                }
                break;

            default:
                break;
        }

        /***********display************/
        P2 = 0xff;
        P0 = LED[dat[ledcount]];
        P2 = dispbit[ledcount];
        ledcount++;
        if(ledcount > 7)
            ledcount = 0;
        delay(5);
        circle_count++;
    }
}
