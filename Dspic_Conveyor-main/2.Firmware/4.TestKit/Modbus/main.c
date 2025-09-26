#include <main.h>
#include <lib_modbus.c>
#include "lcd_4bit.c"

volatile uint8_t rx_uart = 0;
volatile uint16_t systick = 0;
volatile uint16_t systick100 = 0;
volatile uint16_t systick1000 = 0;

uint8_t buf_lcd[20] = {0};

#INT_TIMER3
void  timer3_isr(void) 
{
   systick++;
   systick100++;
   systick1000++;
}

#INT_RDA
void  rda_isr(void) 
{
   rx_uart = fgetc(UART_MODBUS);
   MODBUS_GetData(rx_uart);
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
   printf(lcd_putchar,"MODBUS-TEST");
   
   MODBUS_Init();
   
   while(TRUE)
   {
      if(systick >= 10)
      {
         systick = 0;
         MODBUS_Procees();
      }
      
      if(systick100 >= 100)
      {
         systick100 = 0;
         
         if(READBIT(modbus_coil, 0))
         {
            output_high(LED_3);
         }
         else
         {
            output_low(LED_3);
         }
       
         lcd_gotoxy(0, 1);
         memset(buf_lcd, 0x00, 20);
         sprintf(buf_lcd, "f6 add=0 va=%u", modbus_register_value[0]);
         lcd_puts(buf_lcd);
      }
      
      if(systick1000 >= 1000)
      {
         systick1000 = 0;
         output_toggle(LED_2);
      }
   }

}
