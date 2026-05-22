#include "testcase.h"

#if TESTCASE

#include "pmic.h"
#include "dtc.h"
#include "eeprom.h"
#include "can_app.h"
#include <stdint.h>

/*
 * Test Result
 * 1 = PASS
 * 0 = FAIL
 */
static volatile uint8_t wb01_result = 0U;
static volatile uint8_t wb02_result = 0U;
static volatile uint8_t bb01_result = 0U;
static volatile uint8_t bb02_result = 0U;

static void TC_WB_01_Reg07_BuckA_UV(void);
static void TC_WB_02_Reg08_BuckB_OC(void);
static void TC_BB_01_Fault_DTC_Read(void);
static void TC_BB_02_DTC_Write_Clear(void);

void Run_TestCases(void)
{
    TC_WB_01_Reg07_BuckA_UV();
    TC_WB_02_Reg08_BuckB_OC();

    TC_BB_01_Fault_DTC_Read();
    TC_BB_02_DTC_Write_Clear();
}

/*
 * White Box Test 1
 *
 * 입력:
 * Reg 0x07 = 0b1000_0000
 *
 * 예상 결과:
 * buckA_uv bit가 1로 해석되어야 한다.
 */
static void TC_WB_01_Reg07_BuckA_UV(void)
{
    MP5475_Reg07Data_t reg07;

    reg07.data = 0b10000000U;

    if ((reg07.bits.buckA_uv == 1U) &&
        (reg07.bits.buckB_uv == 0U) &&
        (reg07.bits.buckC_uv == 0U) &&
        (reg07.bits.buckD_uv == 0U))
    {
        wb01_result = 1U;
    }
    else
    {
        wb01_result = 0U;
    }
}

/*
 * White Box Test 2
 *
 * 입력:
 * Reg 0x08 = 0b0100_0000
 *
 * 예상 결과:
 * buckB_oc bit가 1로 해석되어야 한다.
 */
static void TC_WB_02_Reg08_BuckB_OC(void)
{
    MP5475_Reg08Data_t reg08;

    reg08.data = 0b01000000U;

    if ((reg08.bits.buckB_oc == 1U) &&
        (reg08.bits.buckA_oc == 0U) &&
        (reg08.bits.buckC_oc == 0U) &&
        (reg08.bits.buckD_oc == 0U))
    {
        wb02_result = 1U;
    }
    else
    {
        wb02_result = 0U;
    }
}

/*
 * Black Box Test 1
 *
 * 목적:
 * Fault 발생 후 DTC 생성, EEPROM 저장/읽기, UDS Read 응답 흐름 확인
 *
 * 입력 조건:
 * BUCKA_UV Fault가 발생했다고 가정
 *
 * 예상 결과:
 * DTC가 active 상태가 되고, UDS Read 요청 시 0x59 응답이 생성된다.
 */
static void TC_BB_01_Fault_DTC_Read(void)
{
    DTC_Record_t *readBackDtc;
    const uint8_t *tx;

    DTC_Create(DTC_BRAKE_UV_FAULT, MP5475_REG_UV_OV_STATUS, 0x80U);

    /*
     * EEPROM_Process 1회:
     * Write 요청 처리
     *
     * EEPROM_Process 2회:
     * Read 요청 처리
     */
    EEPROM_Process();
    EEPROM_Process();

    readBackDtc = DTC_GetReadBackRecord();

    CAN_MockReceiveUDSRead();
    CAN_Process();

    tx = CAN_GetTxData();

    if ((readBackDtc->status == DTC_STATUS_ACTIVE) &&
        (readBackDtc->dtcCode == DTC_BRAKE_UV_FAULT) &&
        (tx[1] == 0x59U))
    {
        bb01_result = 1U;
    }
    else
    {
        bb01_result = 0U;
    }
}

/*
 * Black Box Test 2
 *
 * 목적:
 * UDS Write DTC와 Clear DTC 동작 확인
 *
 * 입력 조건:
 * 0x2E Write 요청으로 DTC를 기록한 뒤,
 * 0x14 Clear 요청으로 DTC를 삭제한다.
 *
 * 예상 결과:
 * Write 요청 시 0x6E 응답,
 * Clear 요청 시 0x54 응답,
 * 최종 DTC 상태는 inactive가 된다.
 */
static void TC_BB_02_DTC_Write_Clear(void)
{
    DTC_Record_t *dtc;
    const uint8_t *tx;
    uint8_t writeResponseOk;
    uint8_t clearResponseOk;

    CAN_MockReceiveUDSWrite(DTC_BRAKE_OC_FAULT);
    CAN_Process();

    tx = CAN_GetTxData();

    if (tx[1] == 0x6EU)
    {
        writeResponseOk = 1U;
    }
    else
    {
        writeResponseOk = 0U;
    }

    EEPROM_Process();
    EEPROM_Process();

    CAN_MockReceiveUDSClear();
    CAN_Process();

    tx = CAN_GetTxData();

    if (tx[1] == 0x54U)
    {
        clearResponseOk = 1U;
    }
    else
    {
        clearResponseOk = 0U;
    }

    EEPROM_Process();
    EEPROM_Process();

    dtc = DTC_GetRecord();

    if ((writeResponseOk == 1U) &&
        (clearResponseOk == 1U) &&
        (dtc->status == DTC_STATUS_INACTIVE))
    {
        bb02_result = 1U;
    }
    else
    {
        bb02_result = 0U;
    }
}

#endif
