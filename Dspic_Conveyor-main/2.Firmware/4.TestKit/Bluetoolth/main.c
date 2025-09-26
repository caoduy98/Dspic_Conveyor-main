#include <main.h>
#include <stdint.h>
#include <stdbool.h>
#include "hc05.c"
#include "lcd_4bit.c"

uint32_t systick_10ms = 0;
uint32_t systick_100ms = 0;
uint32_t systick_1000ms = 0;

uint8_t char_rx = 0;
volatile uint8_t tick_rx = 0;
uint8_t value = 0;
uint8_t buf_lcd[20] = {0};

uint8_t aa = 0;

#INT_TIMER3
void  timer3_isr(void) 
{
   systick_10ms++;
   systick_100ms++;
   systick_1000ms++;
}
/*
#INT_RDA2
void  rda2_isr(void) 
{
   char_rx = fgetc(BT_SERIAL);
   HC05_GetChar(char_rx);
   tick_rx = 5;
   aa++;
}
*/


void main()
{

   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   //enable_interrupts(INT_RDA2);
   enable_interrupts(INTR_GLOBAL);
   
   lcd_init();
   delay_ms(10);
   lcd_gotoxy(0,0);
   printf(lcd_putchar,"HC05-TEST");
   
   //HC05_Init();
   
   // Enter At Mode
   output_low(BLUE_RESET);
   delay_ms(10);
   output_low(BLUE_KEY);
   delay_ms(10);
   output_high(BLUE_RESET);
   
   tick_rx = 0;
   
   while(TRUE)
   {
      if( kbhit (BT_SERIAL))
      {
         char_rx = fgetc(BT_SERIAL);
         HC05_GetChar(char_rx);
         tick_rx = 5;
         output_toggle(LED_2);
      }
      
      if(systick_10ms >= 10)
      {
         systick_10ms = 0;
         if(tick_rx)
         {
            tick_rx--;
            if(tick_rx == 0)
            {
               value = char_rx;
            }
         }
      }
      
      if(systick_100ms >= 100)
      {
         systick_100ms = 0;
         
         memset(buf_lcd, 0x00, 20);
         sprintf(buf_lcd, "value = %3d", char_rx);
         lcd_gotoxy(0,1);
         lcd_puts(buf_lcd);
      }
      
      if(systick_1000ms >= 1000)
      {
         systick_1000ms = 0;
         output_toggle(LED_3);
      }
   }

}
