#ifndef EEPROM_H
#define EEPROM_H

#include <stdint.h>

#define EEPROM_CMD_WREN         0x06U
#define EEPROM_CMD_WRITE        0x02U
#define EEPROM_CMD_READ         0x03U
#define EEPROM_DTC_ADDR         0x0000U

extern void EEPROM_Process(void);
extern void EEPROM_RequestWrite(void);

#endif
