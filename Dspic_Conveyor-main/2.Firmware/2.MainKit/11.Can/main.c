#include <main.h>

#define CAN_USE_EXTENDED_ID   TRUE

#include <can-PIC24.c>

#define RESPOND_TO_ID_LED 0x202

unsigned int8 i;

void main()
{
   can_init();
   can_enable_b_transfer(TRB0);
   can_enable_b_transfer(TRB1);
   can_enable_b_transfer(TRB2);
   can_enable_b_transfer(TRB3);
   
   while(TRUE)
   {
      //TODO: User Code
      if(can_putd(RESPOND_TO_ID_LED, &i, 1,1,1,0))
      {
         output_toggle(D14);
      }
      i++;
      if(i > 100) i = 0;
      
      delay_ms(1000);
   }

}
