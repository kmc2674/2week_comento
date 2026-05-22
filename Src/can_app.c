#include "can_app.h"
#include "dtc.h"
#include "eeprom.h"
#include <stdint.h>
#include <string.h>

/*
 * can_app.c
 *
 * CAN / UDS 처리 모듈
 *
 * 현재 프로젝트는 실제 HAL/CubeMX CAN 설정이 없는 빌드 환경이므로
 * HAL_CAN_AddTxMessage(), HAL_CAN_GetRxMessage()를 직접 호출하지 않고
 * Mock 방식으로 구성하였다.
 *
 * 실제 STM32CubeMX/HAL 환경에서는 CAN 수신 Interrupt Callback에서
 * 수신 데이터를 rxData에 저장하고 canRxFlag를 1로 설정하면 된다.
 */

/* CAN 수신 Interrupt 발생을 표현하는 Flag */
static volatile uint8_t canRxFlag = 0U;

/* CAN 수신/송신 데이터 Mock Buffer */
static uint8_t rxData[8] = {0};
static uint8_t txData[8] = {0};

/* 송신 CAN ID Mock */
static uint32_t txCanId = 0x7E8U;

/* 내부 함수 */
static void CAN_SendDTC_UDS(void);
static void CAN_ClearDTC_UDS(void);
static void CAN_WriteDTC_UDS(void);

/*
 * CAN_Process
 *
 * 개발 요구사항:
 * 외부 제어기에서 CAN으로 UDS 명령이 들어오면
 * SID를 확인하여 DTC Read / Clear / Write 기능을 수행한다.
 */
void CAN_Process(void)
{
    if (canRxFlag == 1U)
    {
        canRxFlag = 0U;

        /*
         * UDS ReadDTCInformation
         * SID = 0x19
         */
        switch (rxData[1])
        {
            case 0x19U:
                /* Read DTC */
                CAN_SendDTC_UDS();
                break;

            case 0x14U:
                /* Clear DTC */
                CAN_ClearDTC_UDS();
                break;

            case 0x2EU:
                /* Write DTC, test purpose */
                CAN_WriteDTC_UDS();
                break;

            default:
                /* Unsupported UDS command */
                break;
        }
    }
}

/*
 * CAN_SendDTC_UDS
 *
 * UDS ReadDTCInformation 요청에 대한 응답 생성.
 * 실제 환경에서는 HAL_CAN_AddTxMessage()로 txData를 송신한다.
 */
static void CAN_SendDTC_UDS(void)
{
    DTC_Record_t *dtc;

    memset(txData, 0x00, sizeof(txData));

    /*
     * EEPROM에서 다시 읽은 DTC를 우선 사용한다.
     * 없다면 현재 RAM의 DTC를 사용한다.
     */
    dtc = DTC_GetReadBackRecord();

    if (dtc->status != DTC_STATUS_ACTIVE)
    {
        dtc = DTC_GetRecord();
    }

    /*
     * UDS Positive Response
     * Request SID: 0x19
     * Response SID: 0x59
     */
    if (dtc->status == DTC_STATUS_ACTIVE)
    {
        txData[0] = 0x06U;   /* 응답 데이터 길이 예시 */
        txData[1] = 0x59U;   /* Positive Response: 0x19 + 0x40 */
        txData[2] = 0x02U;   /* Report DTC by status mask 예시 */

        txData[3] = (uint8_t)((dtc->dtcCode >> 16) & 0xFFU);
        txData[4] = (uint8_t)((dtc->dtcCode >> 8) & 0xFFU);
        txData[5] = (uint8_t)(dtc->dtcCode & 0xFFU);
        txData[6] = dtc->status;
    }
    else
    {
        /*
         * 활성화된 DTC가 없는 경우
         */
        txData[0] = 0x03U;
        txData[1] = 0x59U;
        txData[2] = 0x02U;
        txData[3] = 0x00U;
    }

    /*
     * 실제 HAL 환경에서는 아래처럼 송신한다.
     *
     * HAL_CAN_AddTxMessage(&hcan1, &txHeader, txData, &txMailbox);
     *
     * 현재는 하드웨어가 없으므로 txData를 구성하는 것까지만 수행한다.
     */
    (void)txCanId;
}

static void CAN_ClearDTC_UDS(void)
{
    DTC_Record_t *dtc;
    DTC_Record_t *readBackDtc;

    dtc = DTC_GetRecord();
    readBackDtc = DTC_GetReadBackRecord();

    dtc->status = DTC_STATUS_INACTIVE;
    readBackDtc->status = DTC_STATUS_INACTIVE;

    /*
     * Clear된 DTC 상태를 EEPROM에도 반영하기 위해 저장 요청
     */
    EEPROM_RequestWrite();

    memset(txData, 0x00, sizeof(txData));

    txData[0] = 0x01U;
    txData[1] = 0x54U;   /* Positive Response: 0x14 + 0x40 */

    /*
     * 실제 환경에서는 여기서 CAN 송신:
     * HAL_CAN_AddTxMessage(...)
     */
    (void)txCanId;
}

static void CAN_WriteDTC_UDS(void)
{
    uint32_t dtcCode;

    /*
     * 예시:
     * rxData[2], rxData[3], rxData[4]에 DTC 코드가 들어왔다고 가정
     */
    dtcCode = ((uint32_t)rxData[2] << 16)
            | ((uint32_t)rxData[3] << 8)
            | ((uint32_t)rxData[4]);

    DTC_Create(dtcCode, 0x2EU, 0x00U);

    memset(txData, 0x00, sizeof(txData));

    txData[0] = 0x01U;
    txData[1] = 0x6EU;   /* Positive Response: 0x2E + 0x40 */

    /*
     * 실제 환경에서는 여기서 CAN 송신:
     * HAL_CAN_AddTxMessage(...)
     */
    (void)txCanId;
}

/*
 * CAN_MockReceiveUDSRead
 *
 * CAN 수신 Interrupt가 발생하여 UDS Read DTC 요청이 들어온 상황을
 * 테스트하기 위한 Mock 함수.
 *
 * 실제 환경에서는 HAL_CAN_RxFifo0MsgPendingCallback()에서
 * rxData를 채우고 canRxFlag를 1로 설정한다.
 */

void CAN_MockReceiveUDSRead(void)
{
    memset(rxData, 0x00, sizeof(rxData));

    rxData[0] = 0x02U;
    rxData[1] = 0x19U;
    rxData[2] = 0x02U;

    canRxFlag = 1U;
}
void CAN_MockReceiveUDSClear(void)
{
    memset(rxData, 0x00, sizeof(rxData));

    rxData[0] = 0x01U;
    rxData[1] = 0x14U;   /* UDS ClearDiagnosticInformation */

    canRxFlag = 1U;
}

void CAN_MockReceiveUDSWrite(uint32_t dtcCode)
{
    memset(rxData, 0x00, sizeof(rxData));

    rxData[0] = 0x04U;
    rxData[1] = 0x2EU;   /* Test purpose Write DTC */
    rxData[2] = (uint8_t)((dtcCode >> 16) & 0xFFU);
    rxData[3] = (uint8_t)((dtcCode >> 8) & 0xFFU);
    rxData[4] = (uint8_t)(dtcCode & 0xFFU);

    canRxFlag = 1U;
}

const uint8_t *CAN_GetTxData(void)
{
    return txData;
}
