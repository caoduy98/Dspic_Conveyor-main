#include <main.h>
#include <stdint.h>

uint16_t systick = 0;

#INT_TIMER3
void  timer3_isr(void) 
{
   systick++;
   if(systick >= 9999) systick = 0;
}

void display_7seg(unsigned int16 num);

void main()
{
   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_256, 14400);
   enable_interrupts(INT_TIMER3);
   enable_interrupts(INTR_GLOBAL);
   

   while(TRUE)
   {
      display_7seg(systick);
   }

}

void convert (unsigned char num)
{
   switch(num)
   {
      case 0:{output_low(K0);  output_low(K1);  output_low(K2);  output_low(K3);break;}
      case 1:{output_high(K0); output_low(K1);  output_low(K2);  output_low(K3);break;}
      case 2:{output_low(K0);  output_high(K1); output_low(K2);  output_low(K3);break;}
      case 3:{output_high(K0); output_high(K1); output_low(K2);  output_low(K3);break;}
      case 4:{output_low(K0);  output_low(K1);  output_high(K2); output_low(K3);break;}
      case 5:{output_high(K0); output_low(K1);  output_high(K2); output_low(K3);break;}
      case 6:{output_low(K0);  output_high(K1); output_high(K2); output_low(K3);break;}
      case 7:{output_high(K0); output_high(K1); output_high(K2); output_low(K3);break;}
      case 8:{output_low(K0);  output_low(K1);  output_low(K2);  output_high(K3);break;}
      case 9:{output_high(K0); output_low(K1);  output_low(K2);  output_high(K3);break;}
   }
}

void display_7seg(unsigned int16 num)
{
   unsigned char nghin,tram,chuc,donvi;
   
   nghin = num/1000;
   tram = (num%1000)/100;
   chuc = ((num%1000)%100)/10;
   donvi = ((num%1000)%100)%10;
   
   output_low(A0);output_low(A1);output_low(A2); 
   convert(donvi);
   delay_ms(5);
   
   output_high(A0);output_low(A1);output_low(A2); 
   convert(chuc);
   delay_ms(5);
   
   output_low(A0);output_high(A1);output_low(A2); 
   convert(tram);
   delay_ms(5);
   
   output_high(A0);output_high(A1);output_low(A2); 
   convert(nghin);
   delay_ms(5);
}
