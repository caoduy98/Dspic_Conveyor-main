#include <main.h>
#include <stdint.h>
#include "lib_modbus_master.c"

volatile uint16_t systick_500ms = 0;
volatile uint16_t systick_1000ms = 0;
volatile uint8_t rx_char = 0;

#define MB_SLAVE 0x02

#INT_TIMER3
void  timer3_isr(void) 
{
   systick_500ms++;
   systick_1000ms++;
   MODBUS_TickCheckMs();
}

#INT_RDA2
void  rda2_isr(void) 
{
   rx_char = fgetc(UART_MODBUS);
   MODBUS_GetData(rx_char);
}

/**
thuc hien function 5 va function 6
**/

void main()
{

   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INT_RDA2);
   enable_interrupts(INTR_GLOBAL);
   
   MODBUS_Init();
   
   uint8_t value_coil = 1;
   uint8_t value_res = 1;
   while(TRUE)
   {
      if(systick_500ms >= 5)
      {
         systick_500ms = 0;
      }
      
      if(systick_1000ms >= 1000)
      {
		systick_1000ms = 0;

		MODBUS_WriteCoils(MB_SLAVE, 0x0000, value_coil);
		value_coil = (value_coil ? 0 : 1);

		MODBUS_WriteRegister(MB_SLAVE, 0x0000, value_res);
		value_res++;
      }
   }
}
