//---------------------------------------------------------------------------------------------------------------------
// DspHrIDriver.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2003-09-18 jvf   SPR 70935      - updated for checker
// 2003-02-18 jvf   SPR LTXun24888 - fix marker load
// 2003-02-17 jvf   SPR LTXun25723 - fix generic code
// 2003-01-08 jvf   SPR LTXun24890 - add connect marker syntax
//---------------------------------------------------------------------------------------------------------------------

#ifndef DspHrIDriver_H
#define DspHrIDriver_H



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------

#include "../GIDrivers.h"
#include "DspHrBoard.h"



//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// GENERIC DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define DSPHR_NUM_CHANNELS                2

#define DSPHR_NAME                        "DspHr"

#define DSPHR_MEM_SIZE                    (512*1024)



//---------------------------------------------------------------------------------------------------------------------
// REGISTER ADDRESS DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define DSPHR_BD_ID                       0x0000
#define DSPHR_BD_PPROM                    0x0001
#define DSPHR_BD_IRQ_EN                   0x0002
#define DSPHR_BD_IRQ                      0x0003
#define DSPHR_BD_BCNT_H                   0x0004 // burst count high
#define DSPHR_BD_BCNT_L                   0x0005 // burst count low
#define DSPHR_CONTROL                     0x0008
#define DSPHR_SYN_DIR                     0x0009
#define DSPHR_WFMC_CNFG                   0x000A
#define DSPHR_WFMC_CNFG_DATA              0x000B
#define DSPHR_WFMC_WAIT                   0x000C
#define DSPHR_PLL_CNFG                    0x000D

#define DSPHR_DDS_A_FUD                   0x0040
#define DSPHR_DDS_A_SND                   0x0041
#define DSPHR_DDS_B_FUD                   0x0042
#define DSPHR_DDS_B_SND                   0x0043
#define DSPHR_DDS_P_FUD                   0x0044
#define DSPHR_DDS_P_SND                   0x0045
#define DSPHR_DUT_RLY                     0x0046
#define DSPHR_ABUS_RLY                    0x0047
#define DSPHR_CBUS_RLY                    0x0048

#define DSPHR_CHANNEL_REG_BASE            0x0080

#define DSPHR_INC                         0x0040
#define DSPHR_CLK_SEL(p)                  (0x0080+DSPHR_INC*(p-1))
#define DSPHR_DMA_CTRL(p)                 (0x0081+DSPHR_INC*(p-1))
#define DSPHR_DMA_ADDR_L(p)               (0x0082+DSPHR_INC*(p-1))
#define DSPHR_DMA_ADDR_H(p)               (0x0083+DSPHR_INC*(p-1))
#define DSPHR_DMA_DATA_L(p)               (0x0084+DSPHR_INC*(p-1))
#define DSPHR_DMA_DATA_H(p)               (0x0085+DSPHR_INC*(p-1))
#define DSPHR_SYN_CTRL(p)                 (0x0086+DSPHR_INC*(p-1))


//---------------------------------------------------------------------------------------------------------------------
// REGISTER BITS DEFINES
//---------------------------------------------------------------------------------------------------------------------
// DSPHR_CONTROL
#define DSPHR_RESET                       0x0100
#define DSPHR_RLY_ENABLE                  0x0001
// DSPHR_WFMC_WAIT
#define DSPHR_WFMC_WAIT_INIT              0x000A
// DSPHR_PLL_CNFG
#define DSPHR_PLL_LOCK_DETECT             0x0100

// DSPHR_DDS_P_FUD
#define DSPHR_DDS_FUD_ENABLE              0x0001
// DSPHR_DUT_RLY
#define DSPHR_DUT_P(p)                    (0x0001 << ((p-1)*2))
#define DSPHR_DUT_N(p)                    (0x0002 << ((p-1)*2))
#define DSPHR_PCLK_SQUA_WAVE              0x0010
#define DSPHR_PCLK_SINE_WAVE              0x0020
#define DSPHR_DUT_MASK(p)                 (DSPHR_DUT_P(p) | DSPHR_DUT_N(p))
// DSPHR_ABUS_RLY
#define DSPHR_ABUS_P(p)                   (0x0001 << ((p-1)*2))
#define DSPHR_ABUS_N(p)                   (0x0002 << ((p-1)*2))
#define DSPHR_ABUS_MASK(p)                (DSPHR_ABUS_P(p) | DSPHR_ABUS_N(p))
// DSPHR_CBUS_RLY
#define DSPHR_CBUS_HI_P(p)                (0x0001 << ((p-1)*2))
#define DSPHR_CBUS_HI_N(p)                (0x0002 << ((p-1)*2))
#define DSPHR_CBUS_LO(p)                  (0x0010 << (p-1))
// This macro has _MASK suffix to avoid name conflict with DSPHR_CBUS_LO_GND defined in enum in GDspHr.h
#define DSPHR_CBUS_LO_GND_MASK            0x0040
#define DSPHR_CBUS_MASK(p)                (DSPHR_CBUS_HI_P(p) | DSPHR_CBUS_HI_N(p) | DSPHR_CBUS_LO(p) | DSPHR_CBUS_LO_GND_MASK)
// DSPHR_CLK_SEL
#define DSPHR_SCB_CLK                     0x0000
// DSPHR_DMA_CTRL
#define DSPHR_DMA_CPU_ENABLE              0x0001
#define DSPHR_DMA_AUTOINC_LO              0x0002
#define DSPHR_DMA_AUTOINC_HI              0x0004
#define DSPHR_DMA_CTRL_INIT               0x0000


//---------------------------------------------------------------------------------------------------------------------
// PROTOTYPES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DRIVER CALLS
//---------------------------------------------------------------------------------------------------------------------
C_DRIVER_API IDRIVERS_API STISTATUS DspHrBoardInit            (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS DspHrLoadData             (UINT slot, UINT pin, ULONG address, ULONG points,
                                                                USHORT *data,
                                                                DSPHR_MARKERTYPE marker = DSPHR_MARKER_NONE,
                                                                BOOL inc = true);

void                                DspHrConnectAnalogBus     (UINT slot, UINT pin, DSPHR_CONNECTIONTYPE connection);
void                                DspHrConnectCalBus        (UINT slot, UINT pin, DSPHR_CONNECTIONTYPE connection);
void                                DspHrConnectDut           (UINT slot, UINT pin, DSPHR_CONNECTIONTYPE connection);
void                                DspHrDisconnect           (UINT slot, UINT pin);
void                                DspHrReadData             (UINT slot, UINT pin, ULONG address, ULONG points,
                                                                short *data, DSPHR_MARKERTYPE marker = DSPHR_MARKER_NONE);
void                                DspHrSetClock             (UINT slot, DSPHR_DDSTYPE dds, double frequency);
void                                DspHrSetDutClock          (UINT slot, DSPHR_PCLOCKMODE mode, double frequency);
void                                DspHrSyncBusMasterDisable (UINT slot, UINT pin, SYNCBUS_LINE line);
void                                DspHrSyncBusMasterEnable  (UINT slot, UINT pin, SYNCBUS_LINE line);

StiDspHRBoard*                      DspHrGetTestHeadBoard     (UINT slot);

//---------------------------------------------------------------------------------------------------------------------
// GENERIC CALLS
//---------------------------------------------------------------------------------------------------------------------
STEPREG                             GetReg                    (UINT slot, USHORT address, BOOL pre_read=TRUE);
void                                SetReg                    (UINT slot, USHORT address, USHORT data);


//---------------------------------------------------------------------------------------------------------------------
// ERROR HANDLING CALLS
//---------------------------------------------------------------------------------------------------------------------
STISTATUS                           DspHrError                (const char *function_name, const char *format, ...);
void                                LTX_DEBUG                 (char *format, ...);

#endif // DspHrIDriver_H


