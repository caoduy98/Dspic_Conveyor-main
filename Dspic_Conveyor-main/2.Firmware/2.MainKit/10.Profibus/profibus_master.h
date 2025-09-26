#ifndef __PROFIBUS_MASTER_H__
#define __PROFIBUS_MASTER_H__

#include "profibus_comm.h"

/**
 * Address
 */
#define SAP_OFFSET            128   // Service Access Point Adress Offset
#define BROADCAST_ADD         127
#define DEFAULT_ADD           126   // Delivery address

/**
 * Ident Number DP Slave
 */
#define IDENT_HIGH_BYTE       0xC0
#define IDENT_LOW_BYTE        0xDE

#endif /* __PROFIBUS_MASTER_H__ */
