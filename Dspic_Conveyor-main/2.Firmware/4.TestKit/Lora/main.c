#include <main.h>
#include "lcd_4bit.c"
#include "sx1278.c"

#include <stdint.h>
volatile uint32_t systick = 0;
volatile uint32_t systick100 = 0;
uint8_t uRxData[32] = {0};
uint8_t buf_lcd[20] = {0};
SX1278_t SX1278;
char buffer[32] = {0};

#INT_TIMER3
void  timer3_isr(void) 
{
   systick++;
   systick100++;
}

#INT_EXT1
void  ext1_isr(void) 
{
      disable_interrupts(INT_EXT1);
      SX1287_GetRxPacket(&SX1278);
      SX1278_LoRaEntryRx(&SX1278, 4);
      enable_interrupts(INT_EXT1);
}

void main()
{
   uint8_t ret;
   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   ext_int_edge( 1, L_TO_H);
   enable_interrupts(INT_EXT1);
   enable_interrupts(INT_TIMER3);
   enable_interrupts(INTR_GLOBAL);
   
   output_high(ZIGBEE_CS);
   output_low(ZIGBEE_RESET);
   
   delay_ms(300);
   lcd_init();
   lcd_gotoxy(0, 0);
   printf(lcd_putchar,"LORA-TEST");
   delay_ms(1000);
   SX1278_init(&SX1278, 434000000, SX1278_POWER_17DBM, SX1278_LORA_SF_7,
   SX1278_LORA_BW_125KHZ, SX1278_LORA_CR_4_5, SX1278_LORA_CRC_EN, 10);
   
   SX1278_LoRaEntryRx(&SX1278, 4);
   
   while(TRUE)
   {
      if(systick >= 1000)
      {
         systick = 0;
      }
      
      if(systick100 >= 100)
      {
         systick100 = 0;
         lcd_gotoxy(0, 1);
         memset(buf_lcd, ' ', 20);
         sprintf(buf_lcd, "value = %3u", SX1278.rxBuffer[0]);
         lcd_puts(buf_lcd);
      }
   }

}
