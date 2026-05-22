#ifndef DTC_H
#define DTC_H

#include <stdint.h>

#define DTC_BRAKE_UV_FAULT      0xC12345U
#define DTC_BRAKE_OC_FAULT      0xC12445U

#define DTC_STATUS_INACTIVE     0x00U
#define DTC_STATUS_ACTIVE       0x01U

#pragma pack(push, 1)
typedef struct
{
    uint32_t dtcCode;
    uint8_t status;
    uint8_t sourceReg;
    uint8_t sourceData;
} DTC_Record_t;
#pragma pack(pop)

extern void DTC_Create(uint32_t dtcCode, uint8_t sourceReg, uint8_t sourceData);
extern DTC_Record_t *DTC_GetRecord(void);
extern DTC_Record_t *DTC_GetReadBackRecord(void);

#endif
