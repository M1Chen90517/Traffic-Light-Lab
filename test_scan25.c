#define HOST_TEST
#include "scan25.c"
#include <stdio.h>
#include <assert.h>
int main(void){
    unsigned long i;
    unsigned char cathode[]={63,6,91,79,102,109,125,7,127,111};
    for(i=0;i<52000;i++){
        int n=25-(i/1000)%26;
        int k=i%8;
        assert(remaining==n);
        timer0();
        assert(P2==255-(1<<k));
        assert(P0==255-cathode[k%2 ? n%10 : n/10]);
        assert(TH0==252 && TL0==24);
    }
    assert(remaining==25 && slot==0 && ms==0);
    puts("PASS 52000 slots, 6500 frames");
    return 0;
}
