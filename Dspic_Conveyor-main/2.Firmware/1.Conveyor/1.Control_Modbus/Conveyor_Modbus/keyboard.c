#ifndef __KEYBOARD_C__
#define __KEYBOARD_C__

#include <main.h>

extern volatile uint32_t systick;
extern volatile uint32_t speed_control;
extern volatile uint32_t speed_setup;
extern volatile uint8_t state_display;
extern volatile uint8_t send_mess;

uint8_t matrix_key[4][4] = {   'A', 'B', 'C', 'D',
                               '3', '6', '9', '#',
                               '2', '5', '8', '0', 
                               '1', '4', '7', '*' ,
};

void low_row (uint8_t row)
{
   switch(row)
   {
      case 0:
         output_low(KEY_0);
         output_high(KEY_1);
         output_high(KEY_2);
         //output_high(KEY_3);
         break;
      case 1:
         output_high(KEY_0);
         output_low(KEY_1);
         output_high(KEY_2);
         //output_high(KEY_3);
         break;
      case 2:
         output_high(KEY_0);
         output_high(KEY_1);
         output_low(KEY_2);
         //output_high(KEY_3);
         break;
     case 3:
         output_high(KEY_0);
         output_high(KEY_1);
         output_high(KEY_2);
         //output_low(KEY_3);
         break;
   }
}

uint8_t scan_keyboard (void)
{
   uint8_t row = 0;
   uint8_t column = 0;
   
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
      return  11;//matrix_key[row][column];
}

uint8_t read_key()
{
   uint8_t row = 0;
   uint8_t column = 0;
   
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
void KeyPad_Process()
{
   uint8_t g_key = 0;
   g_key = read_key();
   
   if(g_key != 0)
   {
      switch(g_key)
      {
         case '2':
            if(state_display) 
            {
               if(speed_setup < 450) speed_setup += 10;
               speed_setup += 50;
            }
            
            break;
         case '8':
            if(state_display) 
            {
               speed_setup -= 50;
            }
            break;
            
         case '5':
            if(!state_display)
            {
               state_display = 1;
               speed_setup = speed_control;
            }
            else
            {
               state_display = 0;
               speed_control  = speed_setup;
               send_mess = 1;
            }
            break;
            
         case '#':
            if(state_display) 
            {
               state_display = 0;
            }
            break;
            
         default:
            break;
      }
   }
}
#endif /* __KEYBOARD_C__ */

