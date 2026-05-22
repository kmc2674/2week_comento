#ifndef CAN_APP_H
#define CAN_APP_H

#include <stdint.h>

extern void CAN_Process(void);

extern void CAN_MockReceiveUDSRead(void);
extern void CAN_MockReceiveUDSClear(void);
extern void CAN_MockReceiveUDSWrite(uint32_t dtcCode);

extern const uint8_t *CAN_GetTxData(void);

#endif
