#include <reg51.h>

sbit NSG = P3^0;
sbit NSY = P3^1;
sbit NSR = P3^2;
sbit WEG = P3^3;
sbit WEY = P3^4;
sbit WER = P3^5;


void delay(unsigned int x)
{
    unsigned char i;
    while(x--)
    {
        for(i=0;i<100;i++);
    }
}

void main(void)
{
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
                    second--;
                    jtd_status = 2;
                }
                break;

            case 0x04:
                if(circle_count > 200)
                {
                    NSY = 0;
                    circle_count = 0;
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
                    second--;
                    jtd_status = 6;
                }
                break;

            case 0x08:
                if(circle_count > 200)
                {
                    WEY = 0;
                    circle_count = 0;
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

        delay(5);
        circle_count++;
    }
}
