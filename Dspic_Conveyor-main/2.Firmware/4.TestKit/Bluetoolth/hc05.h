#ifndef __HC05_H__
#define __HC05_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

#ifndef BLUE_KEY
#define BLUE_KEY   PIN_B14
#endif

#ifndef BLUE_RESET
#define BLUE_RESET   PIN_B15
#endif

//#define HC05_MODE_MASTER
#define HC05_MODE_SLAVE

#ifdef __cplusplus
}
#endif

#endif /* __HC05_H__ */
