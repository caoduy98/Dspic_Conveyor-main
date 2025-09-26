#include <main.h>

#include "lcd_4bit.c"
#include "profibus_slave.c"

volatile uint8_t rx_uart = 0;
volatile uint16_t systick10 = 0;
volatile uint16_t systick1000 = 0;

uint8_t buf_lcd[20] = {0};
uint8_t bbb = 0;
#INT_TIMER3
void  timer3_isr(void) 
{
   systick10++;
   systick1000++;
}

#INT_RDA
void  rda_isr(void) 
{
   rx_uart = fgetc(UART_FROFIBUS);
   PROFIBUS_GetRxData(rx_uart);
   bbb++;
   
}

void main()
{
   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3686);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INT_RDA);
   enable_interrupts(INTR_GLOBAL);
   
   delay_ms(1000);
   
   lcd_init();
   lcd_gotoxy(0, 0);
   printf(lcd_putchar,"PROFIBUS-TEST");

   PROFIBUS_Init();
   
   while(TRUE)
   {
      if(systick10 >= 10)
      {
         systick10 = 0;
         PROFIBUS_Process();
      }
      
      if(systick1000 >= 1000)
      {
         systick1000 = 0;
         lcd_gotoxy(0, 1);
         memset(buf_lcd, ' ', 20);
         sprintf(buf_lcd, "reg value = %u", pfbus_write_register[0]);
         lcd_puts(buf_lcd);
      }
   }

}
