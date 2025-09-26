#include <main.h>
#include <lcd_4bit.c>
#define CAN_USE_EXTENDED_ID   TRUE

#include <can-PIC24.c>

#define RESPOND_TO_ID_LED 0x202

volatile uint16_t systick = 0;
volatile uint16_t systick1000 = 0;

uint8_t buf_lcd[20] = {0};
unsigned int8 i;

#INT_TIMER3
void  timer3_isr(void) 
{
   systick++;
   systick1000++;
}

void main()
{
   struct rx_stat rxstat;
   unsigned int32 rx_id;
   unsigned int8 buffer[8];
   unsigned int8 rx_len;

   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3686);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INTR_GLOBAL);
   
   can_init();
   can_enable_b_transfer(TRB0);
   can_enable_b_transfer(TRB1);
   can_enable_b_transfer(TRB2);
   can_enable_b_transfer(TRB3);
   delay_ms(1000);
   
   lcd_init();
   lcd_gotoxy(0, 0);
   printf(lcd_putchar,"CAN-TEST");


   while(TRUE)
   {
      if(systick >= 10)
      {
         systick = 0;
         
      }
      
      if ( can_kbhit() )   //if data is waiting in buffer...
      {
         if(can_getd(rx_id, &buffer[0], rx_len, rxstat)) { //...then get data from buffer
            if (rx_id == RESPOND_TO_ID_LED) {
               output_toggle(LED_2);
            }
         }
      }
      
      if(systick1000 >= 1000)
      {
         lcd_gotoxy(0, 1);
         memset(buf_lcd, 0x00, 20);
         sprintf(buf_lcd, "value = %3u", buffer[0]);
         lcd_puts(buf_lcd);
         systick1000 = 0;
         
      }
      
      
   }

}
