#include <main.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h> 

#define MAX_SIZE_DATA_RX   32
#define MAX_SIZE_DATA_TX   32

uint8_t rs232_rx_buff[MAX_SIZE_DATA_RX];
uint8_t rs232_tx_buff[MAX_SIZE_DATA_TX];

uint8_t rs232_rx_count = 0;
uint8_t rs232_tx_count = 0;

volatile uint8_t systick = 0;
volatile uint8_t tick_rx_rs232 = 0;

uint8_t lcd_putchar[64];
unsigned int16 keypad;

uint8_t matrix_key[4][4] = {   'A', 'B', 'C', 'D',
                               '3', '6', '9', '#',
                               '2', '5', '8', '0', 
                               '1', '4', '7', '*' ,
};

#INT_TIMER3
void  timer3_isr(void) 
{
   systick++;
}

#INT_RDA
void  rda_isr(void) 
{
   rs232_rx_buff[rs232_rx_count] = fgetc(UART_RS232);
   rs232_rx_count++;
   if(rs232_rx_count >= MAX_SIZE_DATA_RX) rs232_rx_count = MAX_SIZE_DATA_RX - 1;
   tick_rx_rs232 = 3;
}

void low_row (uint8_t row)
{
   switch(row)
   {
      case 0:
         output_low(KEY_0);
         output_high(KEY_1);
         output_high(KEY_2);
         output_high(KEY_3);
         break;
      case 1:
         output_high(KEY_0);
         output_low(KEY_1);
         output_high(KEY_2);
         output_high(KEY_3);
         break;
      case 2:
         output_high(KEY_0);
         output_high(KEY_1);
         output_low(KEY_2);
         output_high(KEY_3);
         break;
     case 3:
         output_high(KEY_0);
         output_high(KEY_1);
         output_high(KEY_2);
         output_low(KEY_3);
         break;
   }
}

uint8_t row = 0;
uint8_t column = 0;
uint8_t read_data (void)
{
   row = 0;
   column = 0;
   low_row(row);
   if(!input_state(KEY_4)) {column = 0; goto check_key;}
   if(!input_state(KEY_5)) {column = 1; goto check_key;}
   if(!input_state(KEY_6)) {column = 2; goto check_key;}
   if(!input_state(KEY_7)) {column = 3; goto check_key;}
   
   row = 1;
   low_row(row);
   if(!input_state(KEY_4)) {column = 0; goto check_key;}
   if(!input_state(KEY_5)) {column = 1; goto check_key;}
   if(!input_state(KEY_6)) {column = 2; goto check_key;}
   if(!input_state(KEY_7)) {column = 3; goto check_key;}
   
   row = 2;
   low_row(row);
   if(!input_state(KEY_4)) {column = 0; goto check_key;}
   if(!input_state(KEY_5)) {column = 1; goto check_key;}
   if(!input_state(KEY_6)) {column = 2; goto check_key;}
   if(!input_state(KEY_7)) {column = 3; goto check_key;}
   
   row = 3;
   low_row(row);
   if(!input_state(KEY_4)) {column = 0; goto check_key;}
   if(!input_state(KEY_5)) {column = 1; goto check_key;}
   if(!input_state(KEY_6)) {column = 2; goto check_key;}
   if(!input_state(KEY_7)) {column = 3; goto check_key;}
   
   return 0;
   
   check_key:
      return  matrix_key[row][column];
}

void main()
{
   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INT_RDA);
   enable_interrupts(INTR_GLOBAL);
   
   delay_ms(1000);
   fputs("Demo rs232 communication ", UART_RS232);

   while(TRUE)
   {
      keypad = read_data();
      if(keypad)
      {
         sprintf(lcd_putchar, "matrix_key = %c ", keypad);
         fputs(lcd_putchar, UART_RS232);
         delay_ms(500);
      }
      if(systick >= 5)
      {
         systick = 0;
         
         if(tick_rx_rs232)
         {
            tick_rx_rs232--;
            if(!tick_rx_rs232)
            {
               memset(rs232_tx_buff, 0x00, MAX_SIZE_DATA_RX);
               memcpy(rs232_tx_buff, rs232_rx_buff, rs232_rx_count);
               memset(rs232_rx_buff, 0x00, MAX_SIZE_DATA_RX);
               rs232_rx_count = 0;
               fputs(rs232_tx_buff, UART_RS232);
            }
         }
      }
   }

}
