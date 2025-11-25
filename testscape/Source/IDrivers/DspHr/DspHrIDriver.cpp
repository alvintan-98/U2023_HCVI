//---------------------------------------------------------------------------------------------------------------------
// DspHrIDriver.cpp
//---------------------------------------------------------------------------------------------------------------------
//
// 2004-10-18 jvf   SPR 92892      - fixed PLL code 
// 2003-10-06 jvf   SPR 70564      - fixed markers
// 2003-09-18 jvf   SPR 70935      - updated for checker
// 2003-02-28 jvf   SPR LTXun25827 - fix simulator mode
// 2003-02-18 jvf   SPR LTXun24888 - fix marker load
// 2003-02-17 jvf   SPR LTXun25723 - fix generic code
// 2003-01-08 jvf   SPR LTXun24890 - add connect marker syntax
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include <stdarg.h>


#include "DspHrIDriver.h"

#include "../StepBusIo.h"
#include "TraceMessage.h"



//---------------------------------------------------------------------------------------------------------------------
// GLOBAL
//---------------------------------------------------------------------------------------------------------------------
bool DEBUG_DSPHR = false;



//---------------------------------------------------------------------------------------------------------------------
// DRIVER CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DspHrBoardInit
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DspHrBoardInit(UINT slot)
{
  // local variables
  UINT    pin;
  short   i, bits[75] = { 0,0,2,0,2,0,2,0,2,0,2,0,2,1,3,0,2,0,2,0,2,0,2,0,2,1,3,1,3,0,4,0,0,2,0,2,0,2,
                          0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,1,3,0,2,1,3,0,2,0,2,0,2,0,4,0};

  // debug information
  LTX_DEBUG("DSPHR:   DspHrBoardInit(slot=%d)", slot);

  // set DDS A
  DspHrSetClock (slot, DSPHR_DDS_A, 0.0);

  // set DDS B
  DspHrSetClock (slot, DSPHR_DDS_B, 0.0);

  // set DDS P
  DspHrSetDutClock (slot, DSPHR_PCLOCK_OFF, 0.0);

  // wait for clock set
  WaituSec (100);

  // hardware reset
  SetReg (slot, DSPHR_CONTROL, DSPHR_RESET);

  // wait for hardware reset
  WaituSec (1000);

  // PLL config
  for (i = 0 ; i < 75 ; i++)
    SetReg (slot, DSPHR_PLL_CNFG, bits[i]);
  WaituSec (3000);

  // check PLL lock
  if (!IsHWEmulating())
    if (!(GetReg (slot, DSPHR_PLL_CNFG) & DSPHR_PLL_LOCK_DETECT))
      return DspHrError("DspHrBoardInit", "PLL Lock");

  // interrupts
  SetReg (slot, DSPHR_BD_IRQ_EN, 0x0000);
  SetReg (slot, DSPHR_SYN_DIR, 0x0000);

  // relays
  SetReg (slot, DSPHR_CONTROL, DSPHR_RLY_ENABLE);
  SetReg (slot, DSPHR_WFMC_CNFG, 0x0000);

  // rider board relay driver strobe timing
  SetReg (slot, DSPHR_WFMC_WAIT, DSPHR_WFMC_WAIT_INIT);

  // rider board registers
  for (pin = 1 ; pin <= DSPHR_NUM_CHANNELS ; pin++)
  {
    // clear DMA registers
    SetReg (slot, DSPHR_DMA_CTRL(pin), 0x0000);                       
    SetReg (slot, DSPHR_DMA_ADDR_L(pin), 0x0000);                     
    SetReg (slot, DSPHR_DMA_ADDR_H(pin), 0x0000);
    SetReg (slot, DSPHR_DMA_DATA_L(pin), 0x0000);
    SetReg (slot, DSPHR_DMA_DATA_H(pin), 0x0000);
    SetReg (slot, DSPHR_SYN_CTRL(pin), 0x0000);

    // select DDS A/B for channel A/B
    SetReg (slot, DSPHR_CLK_SEL(pin), pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);
  }

  // abus and cbus registers
  SetReg (slot, DSPHR_ABUS_RLY, DSPHR_ABUS_MASK(1) | DSPHR_ABUS_MASK(2));
  SetReg (slot, DSPHR_CBUS_RLY, DSPHR_CBUS_MASK(1) | DSPHR_CBUS_MASK(2));

  return STISTATUS_OK;
}

StiDspHRBoard* DspHrGetTestHeadBoard (UINT slot)
{
  return (StiDspHRBoard*) GetTestHeadBoard (slot, TH_SLOT_DSPHR);
}

//---------------------------------------------------------------------------------------------------------------------
// DspHrConnectAnalogBus
//---------------------------------------------------------------------------------------------------------------------
void DspHrConnectAnalogBus(UINT slot, UINT pin, DSPHR_CONNECTIONTYPE connection)
{
  // local variables
  UINT bits;

  // debug information
  LTX_DEBUG("DSPHR:   DspHrConnectAnanlogBus(slot=%d, pin=%d, connection=%d)", slot, pin, connection);

  // define connection bits
  bits = 0;
  switch (connection)
  {
    case DSPHR_ABUS_SINGLE_ENDED_POS: bits = DSPHR_ABUS_P(pin);                     break;
    case DSPHR_ABUS_SINGLE_ENDED_NEG: bits = DSPHR_ABUS_N(pin);                     break;
    case DSPHR_ABUS_DIFFERENTIAL:     bits = DSPHR_ABUS_P(pin) | DSPHR_ABUS_N(pin); break;
  }

  // set connection bits
  SetReg (slot, DSPHR_ABUS_RLY, (GetReg (slot, DSPHR_ABUS_RLY) | DSPHR_ABUS_MASK(pin)) ^ bits);
}


//---------------------------------------------------------------------------------------------------------------------
// DspHrConnectCalBus
//---------------------------------------------------------------------------------------------------------------------
void DspHrConnectCalBus(UINT slot, UINT pin, DSPHR_CONNECTIONTYPE connection)
{
  // local variables
  UINT bits;

  // debug information
  LTX_DEBUG("DSPHR:   DspHrConnectCalBus(slot=%d, pin=%d, connection=%d)", slot, pin, connection);

  // define cbus connection bits 
  bits = 0;
  switch (connection)
  {
    case DSPHR_CBUS_HI_POS:           bits = DSPHR_CBUS_HI_P(pin);                                          break;
    case DSPHR_CBUS_HI_NEG:           bits = DSPHR_CBUS_HI_N(pin);                                          break;
    case DSPHR_CBUS_LO:               bits = DSPHR_CBUS_LO(pin);                                            break;
	 case DSPHR_CBUS_LO_GND:           bits = DSPHR_CBUS_LO(pin) | DSPHR_CBUS_LO_GND_MASK;                        break;
    case DSPHR_CBUS_HI_POS_LO:        bits = DSPHR_CBUS_HI_P(pin) | DSPHR_CBUS_LO(pin);                     break;
    case DSPHR_CBUS_HI_POS_LO_GND:    bits = DSPHR_CBUS_HI_P(pin) | DSPHR_CBUS_LO(pin) | DSPHR_CBUS_LO_GND_MASK; break;
  }

  // set connection bits
  SetReg (slot, DSPHR_CBUS_RLY, (GetReg (slot, DSPHR_CBUS_RLY) | DSPHR_CBUS_MASK(pin)) ^ bits);
}


//---------------------------------------------------------------------------------------------------------------------
// DspHrConnectDut
//---------------------------------------------------------------------------------------------------------------------
void DspHrConnectDut(UINT slot, UINT pin, DSPHR_CONNECTIONTYPE connection)
{
  // local variables
  USHORT bits;

  // debug information
  LTX_DEBUG("DSPHR:   DspHrConnectDut(slot=%d, pin=%d, connection=%d)", slot, pin, connection);

  // define connection bits
  bits = 0;
  switch (connection)
  {
    case DSPHR_SINGLE_ENDED_POS:      bits = DSPHR_DUT_P(pin);                    break;
    case DSPHR_SINGLE_ENDED_NEG:      bits = DSPHR_DUT_N(pin);                    break;
    case DSPHR_DIFFERENTIAL:          bits = DSPHR_DUT_P(pin) | DSPHR_DUT_N(pin); break;
  }

  // set dut connection
  SetReg (slot, DSPHR_DUT_RLY, (GetReg (slot, DSPHR_DUT_RLY) | DSPHR_DUT_MASK(pin)) ^ bits);
}


//---------------------------------------------------------------------------------------------------------------------
// DspHrDisconnect
//---------------------------------------------------------------------------------------------------------------------
void DspHrDisconnect(UINT slot, UINT pin)
{
  // debug information
  LTX_DEBUG("DSPHR:   DspHrDisconnect(slot=%d, pin=%d)", slot, pin);

  // reset dut connections
  DspHrConnectDut(slot, pin, DSPHR_CONNECTIONTYPE_MAX);

  // reset abus connections
  DspHrConnectAnalogBus(slot, pin, DSPHR_CONNECTIONTYPE_MAX);

  // reset cbus connections
  DspHrConnectCalBus(slot, pin, DSPHR_CONNECTIONTYPE_MAX);
}


//---------------------------------------------------------------------------------------------------------------------
// DspHrLoadData
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DspHrLoadData(UINT slot, UINT pin, ULONG address, ULONG points, USHORT *data, DSPHR_MARKERTYPE marker,
                        BOOL inc)
{
  // local variables
  STEPREG clk;
  SHORT   *wave_data = NULL, *marker_data = NULL;
  ULONG   idx;

  // debug information
  LTX_DEBUG("DSPHR:   DspHrLoadData(slot=%d, pin=%d, address=%d, points=%d, marker=%d, inc=%d)", slot, pin,
            address, points, marker, inc);

  // check type of data to load (low/waveform or hi/marker)
  if (marker != DSPHR_MARKER_NONE)
  {
    // allocate memory for waveform data
    if (!(wave_data = (SHORT *) malloc (points * sizeof (SHORT))))
      return DspHrError("DspHrLoadData", "Out of Memory");

    // read waveform data
    DspHrReadData(slot, pin, address, points, wave_data);

    // allocate memory for marker data
    if (!(marker_data = (SHORT *) malloc (points * sizeof (SHORT))))
    {
      free (wave_data);
      return DspHrError("DspHrLoadData", "Out of Memory");
    }

    // read marker data if not BOTH
    if ((marker == DSPHR_MARKER_1) || (marker == DSPHR_MARKER_2))
      DspHrReadData(slot, pin, address, points, marker_data, marker);

    // calculate marker data
    for (idx = 0; idx < points; idx++)
      switch (marker)
      {
        case DSPHR_MARKER_1:    marker_data[idx] = (marker_data[idx] & 0x2) | (data[idx] & 0x1);        break;
        case DSPHR_MARKER_2:    marker_data[idx] = (marker_data[idx] & 0x1) | ((data[idx] & 0x1) << 1); break;
        case DSPHR_MARKER_BOTH: marker_data[idx] = (data[idx] & 0x3);                                 break;
      }
  }

  // save clock and set to SCB
  clk = GetReg (slot, DSPHR_CLK_SEL(pin));
  SetReg (slot, DSPHR_CLK_SEL(pin), DSPHR_SCB_CLK);

  // set data address
  SetReg (slot, DSPHR_DMA_ADDR_L(pin), (USHORT)(address & 0x0000FFFF));
  SetReg (slot, DSPHR_DMA_ADDR_H(pin), (USHORT)((address >> 16) & 0x00000007));

  // enable CPU to read data
  SetReg (slot, DSPHR_DMA_CTRL(pin), DSPHR_DMA_CPU_ENABLE | DSPHR_DMA_AUTOINC_LO);

  // check type of data to load (low/waveform or hi/marker)
  if (marker != DSPHR_MARKER_NONE)
  {
    // write waveform and marker data
    for (idx = 0 ; idx < points ; idx++)
    {
      // write marker data
      SetReg (slot, DSPHR_DMA_DATA_H(pin), (USHORT)marker_data[idx]);

      // write waveform data
      SetReg (slot, DSPHR_DMA_DATA_L(pin), (USHORT)wave_data[idx]);
    }

    // free memory
	if ( wave_data )
		free (wave_data);
	if ( marker_data )
		free (marker_data);
  }
  else
  {
    // clear marker data
    SetReg (slot, DSPHR_DMA_DATA_H(pin), 0x0000);

    // write waveform data
    WriteBlock(slot, DSPHR_DMA_DATA_L(pin), points, data, inc);
  }

  // disable CPU access to the channel memory
  SetReg (slot, DSPHR_DMA_CTRL(pin), DSPHR_DMA_CTRL_INIT);

  // restore clock
  SetReg (slot, DSPHR_CLK_SEL(pin), clk);

  return STISTATUS_OK;
}

static void DspHrReadBurst (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, DSPHR_MARKERTYPE marker)
{   
    // Uses SB2 burst transfer
  // program address
    SetReg (slot, DSPHR_DMA_ADDR_L(pin), (STEPREG)(startAddress & 0x0000FFFF));
    SetReg (slot, DSPHR_DMA_ADDR_H(pin), (STEPREG)(startAddress >> 16) & 0x00000007);
    STEPREG regValue = (STEPREG) ((numPoints - 1) >> 16);
    WriteRegister(slot, DSPHR_BD_BCNT_H, regValue);
    regValue = (STEPREG) ((numPoints - 1) & 0xffff);
    WriteRegister(slot, DSPHR_BD_BCNT_L, regValue);
    ReadBurst (slot, marker == DSPHR_MARKER_NONE ? DSPHR_DMA_DATA_L(pin) : DSPHR_DMA_DATA_H(pin), numPoints, waveArray);
}

static void DspHrReadBurstLoop (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, DSPHR_MARKERTYPE marker)
{
    ULONG point = startAddress;
    int blockSize;
    int pointsLeft = numPoints;
    USHORT* block = waveArray;
    while (pointsLeft)
    {
        blockSize = min (pointsLeft, (int) MAX_BURST_SAMPLES);
        pointsLeft -= blockSize;
        DspHrReadBurst (slot, pin, point, blockSize, block, marker);
        point += MAX_BURST_SAMPLES;
        block += blockSize;
    }
}


static BOOL DspHrGoodForBurst (UINT slot)
{
    BOOL burst = FALSE;
    if (GetBusType() == STEPBUS_2)
    {
        burst = TRUE;
        StiTestHeadBoard* testHeadBoard = GetTestHeadBoard(slot);
        if (testHeadBoard)
            if (testHeadBoard->GetInterfaceFPGARev() < 0x03)
                burst = FALSE;
        STEPREG wfcFpgaRev;
        ReadRegister (slot, 0x100 /*DSP_DIG_VER_A */ , &wfcFpgaRev);

        if (wfcFpgaRev < 0x20)
            burst = FALSE;
    }
    return burst;
}

//---------------------------------------------------------------------------------------------------------------------
// DspHrReadBlock
//---------------------------------------------------------------------------------------------------------------------
static void DspHrReadBlock(UINT slot, UINT pin, ULONG address, ULONG points, SHORT *data, DSPHR_MARKERTYPE marker)
{
  // local variables
  STEPREG clk;
  ULONG   i;

  // debug information
  LTX_DEBUG("DSPHR:   DspHrReadData(slot=%d, pin=%d, address=%d, points=%d, marker=%d)", slot, pin, address,
            points, marker);

  // save clock and set to SCB
  clk = GetReg (slot, DSPHR_CLK_SEL(pin));
  SetReg (slot, DSPHR_CLK_SEL(pin), DSPHR_SCB_CLK);

  // program address
  SetReg (slot, DSPHR_DMA_ADDR_L(pin), (STEPREG)(address & 0x0000FFFF));
  SetReg (slot, DSPHR_DMA_ADDR_H(pin), (STEPREG)(address >> 16) & 0x00000007);

  // enable CPU to read data
  SetReg (slot, DSPHR_DMA_CTRL(pin), DSPHR_DMA_CPU_ENABLE | 
          (marker == DSPHR_MARKER_NONE ? DSPHR_DMA_AUTOINC_LO : DSPHR_DMA_AUTOINC_HI));

  // do a pre read
  ClearPipeLine(slot, marker == DSPHR_MARKER_NONE ? DSPHR_DMA_DATA_L(pin) : DSPHR_DMA_DATA_H(pin));

  // read data
  if (DspHrGoodForBurst(slot))
    DspHrReadBurstLoop (slot, pin, address, points, (USHORT*) data, marker);
  else
    ReadBlock(slot, marker == DSPHR_MARKER_NONE ? DSPHR_DMA_DATA_L(pin) : DSPHR_DMA_DATA_H(pin), points, (USHORT *)data);

  // process data for marker
  if (marker != DSPHR_MARKER_NONE)
    for (i = 0; i < points; i++)
      switch (marker)
      {
        case DSPHR_MARKER_1:    data[i] &= 0x1;                 break;
        case DSPHR_MARKER_2:    data[i] = (data[i] >> 1) & 0x1; break;
        case DSPHR_MARKER_BOTH: data[i] &= 0x3;                 break;
      }

  // disable CPU from read data
  SetReg (slot, DSPHR_DMA_CTRL(pin), DSPHR_DMA_CTRL_INIT);

  // restore clock
  SetReg (slot, DSPHR_CLK_SEL(pin), clk);
}

void DspHrReadData (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, SHORT *waveArray, DSPHR_MARKERTYPE marker)
{
    DspHrReadBlock (slot, pin, startAddress, numPoints, waveArray, marker);
}

//---------------------------------------------------------------------------------------------------------------------
// DspHrSetClock
//---------------------------------------------------------------------------------------------------------------------
void DspHrSetClock(UINT slot, DSPHR_DDSTYPE dds, double frequency)
{
  // local variables
  USHORT  ddsUpdateReg, ddsDataReg;
  ULONG   ddsNI, w0, w1, w2, w3, w4;
  double  ddsStep, ddsN;

  // debug information
  LTX_DEBUG("DSPHR:   DspHrSetClock(slot=%d, dds=%d, frequency=%lf)", slot, dds, frequency);

  // select dds
  switch (dds)
  {
    case DSPHR_DDS_A: ddsUpdateReg = DSPHR_DDS_A_FUD; ddsDataReg = DSPHR_DDS_A_SND; break;
    case DSPHR_DDS_B: ddsUpdateReg = DSPHR_DDS_B_FUD; ddsDataReg = DSPHR_DDS_B_SND; break;
    case DSPHR_DDS_P: ddsUpdateReg = DSPHR_DDS_P_FUD; ddsDataReg = DSPHR_DDS_P_SND; break;
  }

  // calculate and program
  ddsStep = 65536.0*65536.0/100e6; /* 2^32/100MHz */
  ddsN = frequency * ddsStep;
  ddsNI = (unsigned int) ddsN;
  w0 = 0x0000;
  w4 = ddsNI & 0x000000ff;
  w3 = (ddsNI & 0x0000ff00) >> 8;
  w2 = (ddsNI & 0x00ff0000) >> 16;
  w1 = (ddsNI & 0xff000000) >> 24;
  SetReg (slot, ddsUpdateReg, DSPHR_DDS_FUD_ENABLE);
  SetReg (slot, ddsDataReg,  (unsigned short)w0);
  SetReg (slot, ddsDataReg,  (unsigned short)w1);
  SetReg (slot, ddsDataReg,  (unsigned short)w2);
  SetReg (slot, ddsDataReg,  (unsigned short)w3);
  SetReg (slot, ddsDataReg,  (unsigned short)w4);
  SetReg (slot, ddsUpdateReg, DSPHR_DDS_FUD_ENABLE);
}


//---------------------------------------------------------------------------------------------------------------------
// DspHrSetDutClock
//---------------------------------------------------------------------------------------------------------------------
void DspHrSetDutClock(UINT slot, DSPHR_PCLOCKMODE mode, double frequency)
{
  // local variables
  USHORT bits;

  // debug information
  LTX_DEBUG("DSPHR:   DspHrSetDutClock(slot=%d, mode=%d, frequency=%lf)", slot, mode, frequency);

  // define clock bits
  switch (mode)
  {
    case DSPHR_PCLOCK_SINE:   bits = DSPHR_PCLK_SINE_WAVE; break; 
    case DSPHR_PCLOCK_SQUARE: bits = DSPHR_PCLK_SQUA_WAVE; break; 
    case DSPHR_PCLOCK_OFF:    bits = 0x0000;               break; 
  }

  // set the clock mode
  SetReg (slot, DSPHR_DUT_RLY, (GetReg (slot, DSPHR_DUT_RLY) | 
                                       (DSPHR_PCLK_SINE_WAVE | DSPHR_PCLK_SQUA_WAVE)) ^ bits);

  // set the frequency
  DspHrSetClock (slot, DSPHR_DDS_P, frequency);
}


//---------------------------------------------------------------------------------------------------------------------
// DspHrSyncBusMasterDisable
//---------------------------------------------------------------------------------------------------------------------
void DspHrSyncBusMasterDisable(UINT slot, UINT pin, SYNCBUS_LINE line)
{
  // debug information
  LTX_DEBUG("DSPHR:   DspHrSyncBusMasterDisable(slot=%d, pin=%d, line=%d)", slot, pin, line);

  // set sync bus bits
  SetReg (slot, DSPHR_SYN_DIR, GetReg (slot, DSPHR_SYN_DIR) & (~(1 << line)));
  SetReg (slot, DSPHR_SYN_CTRL(pin), GetReg (slot, DSPHR_SYN_CTRL(pin)) & (~(1 << line)));
}


//---------------------------------------------------------------------------------------------------------------------
// DspHrSyncBusMasterEnable
//---------------------------------------------------------------------------------------------------------------------
void DspHrSyncBusMasterEnable(UINT slot, UINT pin, SYNCBUS_LINE line)
{
  // debug information
  LTX_DEBUG("DSPHR:   DspHrSyncBusMasterEnable(slot=%d, pin=%d, line=%d)", slot, pin, line);

  // set sync bus bits
  SetReg (slot, DSPHR_SYN_DIR, GetReg (slot, DSPHR_SYN_DIR) | (1 << line));
  SetReg (slot, DSPHR_SYN_CTRL(pin), GetReg (slot, DSPHR_SYN_CTRL(pin)) | (1 << line));
}




//---------------------------------------------------------------------------------------------------------------------
// GENERIC CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// GetReg
//---------------------------------------------------------------------------------------------------------------------
STEPREG GetReg(UINT slot, USHORT address, BOOL pre_read)
{
  // local variables
  STEPREG data;

  // read register
  ReadRegister(slot, address, &data, pre_read);

  // debug information
  LTX_DEBUG("DSPHR:     %02d:%04X->%04X %s", slot, address, data, pre_read ? "(pre-read)" : "");

  // return value
  return data;
}


//---------------------------------------------------------------------------------------------------------------------
// SetReg
//---------------------------------------------------------------------------------------------------------------------
void SetReg(UINT slot, USHORT address, USHORT data)
{
  // read register
  WriteRegister(slot, address, data);

  // debug information
  LTX_DEBUG("DSPHR:     %02d:%04X<-%04X", slot, address, data);
}




//---------------------------------------------------------------------------------------------------------------------
// ERROR HANDLING CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DspHrError
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DspHrError(const char *function_name, const char *format, ...)
{
  // local variables
  va_list args;
  char    str[1000];
  char    msg[1000];

  // prepare string
  va_start(args, format);
  vsprintf(str, format, args);
  va_end(args);
  snprintf(msg, sizeof(msg), "%s [%s()]", str, function_name);

  // show message
  #ifdef WIN32
    TraceIDriver(msg, TH_SLOT_DSPHR);
  #else
    StiTraceForEnvision (msg, STITRACE_DRIVER_DSPHR, STITRACE_STATUS_ERROR);
  #endif

  return STISTATUS_ERROR;
}


//---------------------------------------------------------------------------------------------------------------------
// LTX_DEBUG CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// LTX_DEBUG
//---------------------------------------------------------------------------------------------------------------------
void LTX_DEBUG(char *format, ...)
{
  // local variables
  va_list args;
  char    str[200];

  // check if debug is on
  if (DEBUG_DSPHR)
  {
    va_start(args, format);
    vsprintf(str, format, args);
    va_end(args);

    // show debug message
    #ifdef WIN32
      TraceIDriver(str, TH_SLOT_DSPHR);
    #else
      StiTraceForEnvision (str);
    #endif
  }
}
