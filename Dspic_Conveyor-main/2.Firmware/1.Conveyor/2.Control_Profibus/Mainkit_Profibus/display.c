#ifndef __DISPLAY_C__
#define __DISPLAY_C__

#include <main.h>

extern volatile uint8_t state_display;
extern volatile uint32_t speed_control;
extern volatile uint32_t speed_setup;

void convert (unsigned char num)
{
   switch(num)
   {
      case 0:{output_low(K0);output_low(K1);output_low(K2);output_low(K3);break;}
      case 1:{output_high(K0);output_low(K1);output_low(K2);output_low(K3);break;}
      case 2:{output_low(K0);output_high(K1);output_low(K2);output_low(K3);break;}
      case 3:{output_high(K0);output_high(K1);output_low(K2);output_low(K3);break;}
      case 4:{output_low(K0);output_low(K1);output_high(K2);output_low(K3);break;}
      case 5:{output_high(K0);output_low(K1);output_high(K2);output_low(K3);break;}
      case 6:{output_low(K0);output_high(K1);output_high(K2);output_low(K3);break;}
      case 7:{output_high(K0);output_high(K1);output_high(K2);output_low(K3);break;}
      case 8:{output_low(K0);output_low(K1);output_low(K2);output_high(K3);break;}
      case 9:{output_high(K0);output_low(K1);output_low(K2);output_high(K3);break;}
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

uint8_t count_blink = 0;
bool state_blink = true;
void Display_Process()
{
   //display_7seg((uint16_t)speed_control);
   
   if(!state_display)
   {
      display_7seg((uint16_t)speed_control);
   }
   else
   {
      count_blink++;
      if(count_blink >= 15)
      {
         count_blink = 0;
         state_blink = state_blink ? false : true;
      }
      
      if(state_blink)
      {
         display_7seg((uint16_t)speed_setup);
      }
      else
      {
          output_high(A0);output_high(A1);output_high(A2);
          output_high(K0);output_high(K1);output_high(K2);output_high(K3);
      }
   }
}
#endif /* __DISPLAY_C__ */

