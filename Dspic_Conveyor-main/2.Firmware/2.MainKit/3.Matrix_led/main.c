#include <main.h>
#include <stdint.h>

uint8_t counter = 0;

unsigned char font[80] = {
 0xFF,0x81,0x7E,0x7E,0x7E,0x81,0xFF,0xFF,   // U+0030 (0)
 0xFF,0xFF,0x7E,0x00,0xFE,0xFF,0xFF,0xFF,   // U+0031 (1)
 0xFF,0xBE,0x7C,0x7A,0x76,0x8C,0xFF,0xFF,   // U+0032 (2)
 0xFF,0xBE,0x7E,0x6E,0x6E,0x91,0xFF,0xFF,   // U+0033 (3)
 0xFF,0xF3,0xCB,0xBB,0x00,0xFB,0xFF,0xFF,   // U+0034 (4)
 0xFF,0xFF,0x1E,0x5E,0x6E,0x71,0xFF,0xFF,   // U+0035 (5)
 0xFF,0xE1,0xD6,0xAE,0x6E,0x71,0xFF,0xFF,   // U+0036 (6)
 0xFF,0xBF,0x7F,0x7C,0x63,0x1F,0xFF,0xFF,   // U+0037 (7)
 0xFF,0x99,0x66,0x66,0x66,0x99,0xFF,0xFF,   // U+0038 (8)
 0xFF,0x8E,0x76,0x75,0x71,0x87,0xFF,0xFF,   // U+0039 (9)
};

uint8_t value_colums[8] = {0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80};

#INT_TIMER3
void  timer3_isr(void) 
{
   counter++;
   if(counter > 9) counter = 0;
}

void display (unsigned char number);
void scan_column (unsigned char colums);
void putData_row (unsigned char data);

void main()
{

   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_256, 14400);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INTR_GLOBAL);

   while(TRUE)
   {
      display(counter);
   }

}

void display (unsigned char number)
{
   unsigned char i;
   for(i = 0;i < 8;i++)
   {
      scan_column(value_colums[i]);
      putData_row(font[i + number*8]);
      delay_ms(2);    
   }
}

void scan_column (unsigned char colums)
{
   if((colums >> 0) & 1) {output_high(D0); } else {output_low(D0); }
   if((colums >> 1) & 1) {output_high(D1); } else {output_low(D1); }
   if((colums >> 2) & 1) {output_high(D2); } else {output_low(D2); }
   if((colums >> 3) & 1) {output_high(D3); } else {output_low(D3); }
   if((colums >> 4) & 1) {output_high(D4); } else {output_low(D4); }
   if((colums >> 5) & 1) {output_high(D5); } else {output_low(D5); }
   if((colums >> 6) & 1) {output_high(D6); } else {output_low(D6); }
   if((colums >> 7) & 1) {output_high(D7); } else {output_low(D7); }
}

void putData_row (unsigned char data)
{
   if((data >> 7) & 1) {output_high(D8); } else {output_low(D8); }
   if((data >> 6) & 1) {output_high(D9); } else {output_low(D9); }
   if((data >> 5) & 1) {output_high(D10); } else {output_low(D10); }
   if((data >> 4) & 1) {output_high(D11); } else {output_low(D11); }
   if((data >> 3) & 1) {output_high(D12); } else {output_low(D12); }
   if((data >> 2) & 1) {output_high(D13); } else {output_low(D13); }
   if((data >> 1) & 1) {output_high(D14); } else {output_low(D14); }
   if((data >> 0) & 1) {output_high(D15); } else {output_low(D15); }
}
