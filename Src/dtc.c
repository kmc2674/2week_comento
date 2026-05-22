#include "dtc.h"
#include "eeprom.h"

static DTC_Record_t g_dtcRecord = {0};
static DTC_Record_t g_eepromReadBackDtc = {0};

void DTC_Create(uint32_t dtcCode, uint8_t sourceReg, uint8_t sourceData)
{
    g_dtcRecord.dtcCode = dtcCode;
    g_dtcRecord.status = DTC_STATUS_ACTIVE;
    g_dtcRecord.sourceReg = sourceReg;
    g_dtcRecord.sourceData = sourceData;

    EEPROM_RequestWrite();
}

DTC_Record_t *DTC_GetRecord(void)
{
    return &g_dtcRecord;
}

DTC_Record_t *DTC_GetReadBackRecord(void)
{
    return &g_eepromReadBackDtc;
}
