#include <main.h>

int pin_led[] = {D8, D9, D10, D11, D12, D13, D14, D15};
int index_led = 0;
void main()
{
   while(TRUE)
   {
      //All low
      for(index_led = 0; index_led < 8; index_led++)
      {
         output_low(pin_led[index_led]);
      }
      delay_ms(1000);
      
      //Single led
      for(index_led = 0; index_led < 8; index_led++)
      {
         output_high(pin_led[index_led]);
         delay_ms(1000);
      }
      
      //All low
      for(index_led = 0; index_led < 8; index_led++)
      {
         output_low(pin_led[index_led]);
      }
      delay_ms(1000);
      
      //All high
      for(index_led = 0; index_led < 8; index_led++)
      {
         output_high(pin_led[index_led]);
      }
      delay_ms(1000);
   }

}
