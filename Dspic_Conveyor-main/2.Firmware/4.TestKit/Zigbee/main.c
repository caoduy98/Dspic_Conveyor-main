#include <main.h>
#include "lcd_4bit.c"
#include "mrf24j40.c"
#include <stdint.h>

volatile uint16_t systick100 = 0;
volatile uint16_t systick1000 = 0;

uint16_t value = 0;
uint8_t buf_lcd[20] = {0};

#INT_TIMER3
void  timer3_isr(void) 
{
   systick100++;
   systick1000++;
}

#INT_EXT2
void  ext2_isr(void) 
{
      MRF24J40ME_InterruptHandle();
      disable_interrupts(INT_EXT2);
      enable_interrupts(INT_EXT2);
}



void main()
{

   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   
   ext_int_edge( 2, H_TO_L);
   enable_interrupts(INT_EXT2);
   enable_interrupts(INTR_GLOBAL);
   
   delay_ms(1000);
   lcd_init();
   delay_ms(10);
   lcd_gotoxy(0,0);
   printf(lcd_putchar,"Zigbee-Test");
   
   delay_ms(1000);
   MRF24J40ME_Init();
  
   while(TRUE)
   {
      
      MRF24J40ME_Process();
         
      if(systick100 >= 100)
      {
         systick100 = 0;
         
         lcd_gotoxy(0,1);
         memset(buf_lcd, 0x00, 20);
         sprintf(buf_lcd, "reg value = %4d", data_rec);
         lcd_puts(buf_lcd);
      }
      
      if(systick1000 >= 1000)
      {
         systick1000 = 0;
         output_toggle(LED_2);
      }
   }

}
