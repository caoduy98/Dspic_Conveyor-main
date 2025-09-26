#ifndef __LIB_MODBUS_H__
#define __LIB_MODBUS_H__

#include <stdint.h>
#include <stdbool.h>
#include <stdint.h>

#define MODBUS_ADDR           0x02
#define MODBUS_PORT           UART_MODBUS

#define MODBUS_FUNCTION_READ_COILS            1
#define MODBUS_FUNCTION_READ_DISCRETE_INPUTS  2
#define MODBUS_FUNCTION_READ_HOLDING_REGS     3
#define MODBUS_FUNCTION_READ_INPUT_REGS       4
#define MODBUS_FUNCTION_WRITE_SINGLE_COIL     5
#define MODBUS_FUNCTION_WRITE_SINGLE_REG      6
#define MODBUS_FUNCTION_WRITE_MULTIPLE_COILS  15
#define MODBUS_FUNCTION_WRITE_MULTIPLE_REGS   16

#ifndef READBIT
#define READBIT(value, bit) (((value) >> (bit)) & 0x01)
#endif

#ifndef SETBIT
#define SETBIT(addr, bit)       ((addr) |= (1 << (bit)))
#endif

#ifndef CLEARBIT
#define CLEARBIT(addr, bit)      ((addr) &= ~(1 << (bit)))
#endif

#define MODBUS_SET_COIL(a, n)   ((a)[(n) / 8] |= (1 << ((n) % 8)))
#define MODBUS_RESET_COIL(a, n) ((a)[(n) / 8] &= ~(1 << ((n) % 8)))

#endif /* __LIB_MODBUS_H__ */


