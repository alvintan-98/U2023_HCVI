//---------------------------------------------------------------------------------------------------------------------
// DigHrIDriver.cpp
//---------------------------------------------------------------------------------------------------------------------
//
// 2005-09-14 jvf   SPR 103545     - added waveform support
// 2004-10-19 slm   SPR 93833      - added support for ReadMarker API call
// 2004-05-17 jvf   SPR 86951      - fixed timeout return from data read
// 2003-09-18 jvf   SPR 70935      - updated for checker
// 2003-09-12 jvf   SPR 77890      - changed status display handling
// 2003-02-18 jvf   SPR LTXun24888 - fixed marker load
// 2003-02-17 jvf   SPR LTXun25723 - fixed generic code
// 2003-01-07 jvf   SPR LTXun25009 - added analog bus connections
// 2002-12-17 jvf   SPR LTXun24969 - added notch filter 32x gain for read waveform
// 2002-12-12 jvf   SPR LTXun24891 - removed 32x from dut clock
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include <math.h>
#include <sys/timeb.h>
#include <stdarg.h>


#include "DigHrIDriver.h"
#include "DigHr.h"
#include "../InitTester.h"

#include "../StepBusIo.h"
#include "../Sba/SbaIDriver.h"


//---------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//---------------------------------------------------------------------------------------------------------------------
extern bool DEBUG_DSPHR;


//---------------------------------------------------------------------------------------------------------------------
// DRIVERS CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DigHrBoardInit
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrBoardInit(UINT slot, BOOL memory)
{
  // local variables
  USHORT  initVal;
  UINT    pin;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrBoardInit(slot=%d, memory=%d)", slot, memory);

  // check slot
  if (!ValidDigHrSlot (slot))
    return STISTATUS_ERROR;

  // init the base board
  if (STISTATUS_OK != DspHrBoardInit (slot))
    return STISTATUS_ERROR;

  // initialize clock status information
  DigHrBoard(slot)->ShadowFrequency(DSPHR_DDS_A, 0.0);
  DigHrBoard(slot)->ShadowFrequency(DSPHR_DDS_B, 0.0);
  DigHrBoard(slot)->ShadowFrequency(DSPHR_DDS_P, 0.0);
  DigHrBoard(slot)->ShadowMode(DSPHR_PCLOCK_OFF);

  // init rider card registers
  initVal = 0x0000;
  for (pin = 1 ; pin <= DIGHR_CHANS_PER_SLOT ; pin++)
  {
    // stop channel
    if (STISTATUS_OK != DigHrStop (slot, pin))
      return STISTATUS_ERROR;

    // disconnect channel
    if (STISTATUS_OK != DigHrDisconnect (slot, pin))
      return STISTATUS_ERROR;

    // set offset DAC to 0V
    if (STISTATUS_OK != DigHrSetOffset (slot, pin, 0.0))
      return STISTATUS_ERROR;

    // set range to 6V (0dB)
    if (STISTATUS_OK != DigHrSetRange (slot, pin , 6.0))
      return STISTATUS_ERROR;

    // set filters off
    if (STISTATUS_OK != DigHrSetFilter (slot, pin , DIGHR_FILTER_LP_BYPASS_BR_BYPASS))
      return STISTATUS_ERROR;

    // disable markers
    if (STISTATUS_OK != DigHrDisableMarker (slot, pin , DSPHR_MARKER_BOTH))
      return STISTATUS_ERROR;
    DigHrBoard(slot)->ShadowMarker(pin, DSPHR_MARKER_NONE); // have to fix marker status

    // set to actual cal factors
    if (STISTATUS_OK != DigHrSetNominalCalFactors(slot, pin, false))
      return STISTATUS_ERROR;

    // set rider registers
    SetReg (slot, DIGHR_CTRL(pin), 0x0006);
    SetReg (slot, DIGHR_ADDR_L(pin), 0x0000);
    SetReg (slot, DIGHR_ADDR_H(pin), 0x0000);
    SetReg (slot, DIGHR_LEN_L(pin), 0x0000);
    SetReg (slot, DIGHR_LEN_H(pin), 0x0000);

    // initialize status information
    DigHrBoard(slot)->ShadowClock(pin, pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);
    DigHrBoard(slot)->ShadowTrigger(pin, DSPHR_TRIGGER_CPU);
    timeval t; t.tv_sec = 0; t.tv_usec = 0; DigHrBoard(slot)->ShadowStartTime(pin, t);

    // init memory
    if (memory)
      if (STISTATUS_OK != DspHrLoadData (slot, pin, 0, DSPHR_MEM_SIZE,  &initVal, DSPHR_MARKER_NONE, false))
        return STISTATUS_ERROR;

    // init waveforms
    DigHrClearWaveforms(slot, pin);
  }

  return STISTATUS_OK;
}

static int GetPinNumber (UINT slot, UINT pin)
{
    StiDigHRBoard* testHeadBoard = DigHrBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetPinNumber(pin);
    return 0;
}

static const char* connectMode[3] = 
{
    "Single Pos",
    "Single Neg",
    "Differential"
};

static void AnalogBusConnection (UINT slot, UINT pin, DIGHR_CONNECTIONTYPE mode)
{
    int pinNumber = GetPinNumber (slot, pin);
    AnalogBusConnectionState connection;
    connection.channel = pin;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_DIGHR;

    if (mode >= DIGHR_ANA_SINGLE_ENDED_POS && mode <= DIGHR_ANA_DIFFERENTIAL && pinNumber > 0)
        snprintf (connection.pinName, PIN_NAME_LENGTH, "DIGHR%d, %s", pinNumber, connectMode[mode - DIGHR_ANA_SINGLE_ENDED_POS]);
    else
        connection.pinName[0] = '\0';

    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_2, connection);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_4, connection);
    if (mode == DIGHR_ANA_SINGLE_ENDED_POS || mode == DIGHR_ANA_DIFFERENTIAL)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_2, connection);
    if (mode == DIGHR_ANA_SINGLE_ENDED_NEG || mode == DIGHR_ANA_DIFFERENTIAL)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_4, connection);
}

//---------------------------------------------------------------------------------------------------------------------
// DigHrConnect
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrClearWaveforms(UINT slot, UINT pin)
{
  // debug information
  LTX_DEBUG("DIGHR:   DigHrClearWaveforms(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if (DigHrClearWaveforms(slot, DIGHR_CHAN_1) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrClearWaveforms(slot, DIGHR_CHAN_2);
  }

  // clear waveforms
  DigHrBoard(slot)->ClearWaveforms(pin);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrConnect
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrConnect(UINT slot, UINT pin, DIGHR_CONNECTIONTYPE connection)
{
  // local variables
  DSPHR_CONNECTIONTYPE  dut, abus, cbus;
  USHORT                bits;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrConnect(slot=%d, pin=%d, connection=%d)", slot, pin, connection);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if (DigHrConnect(slot, DIGHR_CHAN_1, connection) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrConnect(slot, DIGHR_CHAN_2, connection);
  }

  // check connection
  if (connection > DIGHR_CONNECTIONTYPE_MAX)
    return DigHrError ("DigHrConnect", "Connection Type");

  // define connection bits
  dut = abus = cbus = DSPHR_CONNECTIONTYPE_MAX;
  switch (connection)
  {
    case DIGHR_SINGLE_ENDED_POS:      bits = DIGHR_DUT_P;               dut =  DSPHR_SINGLE_ENDED_POS;      break;
    case DIGHR_SINGLE_ENDED_NEG:      bits = DIGHR_DUT_N;               dut =  DSPHR_SINGLE_ENDED_NEG;      break;
    case DIGHR_DIFFERENTIAL:          bits = DIGHR_DUT_P | DIGHR_DUT_N; dut =  DSPHR_DIFFERENTIAL;          break;
    case DIGHR_AUX_SINGLE_ENDED_POS:  bits = DIGHR_AUX_P;                                                   break;                                                           
    case DIGHR_AUX_SINGLE_ENDED_NEG:  bits = DIGHR_AUX_N;                                                   break;
    case DIGHR_AUX_DIFFERENTIAL:      bits = DIGHR_AUX_P | DIGHR_AUX_N;                                     break;                          
    case DIGHR_ANA_SINGLE_ENDED_POS:  bits = DIGHR_DUT_P;               abus = DSPHR_ABUS_SINGLE_ENDED_POS; break;                                                       
    case DIGHR_ANA_SINGLE_ENDED_NEG:  bits = DIGHR_DUT_N;               abus = DSPHR_ABUS_SINGLE_ENDED_NEG; break;
    case DIGHR_ANA_DIFFERENTIAL:      bits = DIGHR_DUT_P | DIGHR_DUT_N; abus = DSPHR_ABUS_DIFFERENTIAL;     break;                          
    case DIGHR_CAL_SINGLE_ENDED_POS:  bits = DIGHR_DUT_P;               cbus = DSPHR_CBUS_HI_POS;           break;
    case DIGHR_CAL_SINGLE_ENDED_NEG:  bits = DIGHR_DUT_N;               cbus = DSPHR_CBUS_HI_NEG;           break;
    case DIGHR_CAL_DIFFERENTIAL:      bits = DIGHR_DUT_P | DIGHR_DUT_N; cbus = DSPHR_CBUS_HI_POS_LO;        break;
  }                                                                                                              

  // set connection bits
  SetReg (slot, DIGHR_RELAYS(pin), (GetReg (slot, DIGHR_RELAYS(pin)) & DIGHR_CONN_MASK) | bits);

  // set baseboard dut connections
  DspHrConnectDut (slot, pin, dut);

  // set base board analog bus connections
  DspHrConnectAnalogBus (slot, pin, abus);

  // set base board cal bus connections
  DspHrConnectCalBus (slot, pin, cbus);

  // store information
  DigHrBoard(slot)->ShadowConnection(pin, connection);
  AnalogBusConnection (slot, pin, connection);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrDisableMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrDisableMarker(UINT slot, UINT pin, DSPHR_MARKERTYPE marker)

{
  // local variables
  USHORT    bits;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrDisableMarker(slot=%d, pin=%d, marker=%d)", slot, pin, marker);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if (DigHrDisableMarker(slot, DIGHR_CHAN_1, marker) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrDisableMarker(slot, DIGHR_CHAN_1, marker);
  }

  // test marker type
  if (marker < DSPHR_MARKER_1 || marker > DSPHR_MARKER_BOTH)
    return DigHrError ("DigHrDisableMarker", "Marker Type");

  // define marker bits
  switch (marker)
  {
    case DSPHR_MARKER_1:    bits = DIGHR_MARKER_1_ENABLE;                         break;
    case DSPHR_MARKER_2:    bits = DIGHR_MARKER_2_ENABLE;                         break;
    case DSPHR_MARKER_BOTH: bits = DIGHR_MARKER_1_ENABLE | DIGHR_MARKER_2_ENABLE; break;
  }

  // reset marker bits
  SetReg (slot, DIGHR_CTRL(pin), GetReg (slot, DIGHR_CTRL(pin)) & (~bits));

  // store information
  DigHrBoard(slot)->ShadowMarker(pin, marker);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrDisconnect
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrDisconnect(UINT slot, UINT pin)
{
  // debug information
  LTX_DEBUG("DIGHR:   DigHrDisconnect(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if (DigHrDisconnect(slot, DIGHR_CHAN_1) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrDisconnect(slot, DIGHR_CHAN_1);
  }

  // reset connection bits
  SetReg (slot, DIGHR_RELAYS(pin), GetReg (slot, DIGHR_RELAYS(pin)) & DIGHR_CONN_MASK);

  // reset base board connections
  DspHrDisconnect(slot, pin);

  // store information
  DigHrBoard(slot)->ShadowConnection(pin, DIGHR_CONNECTIONTYPE_MAX);
  AnalogBusConnection (slot, pin, DIGHR_CONNECTIONTYPE_MAX);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrEnableMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrEnableMarker(UINT slot, UINT pin, DSPHR_MARKERTYPE marker)
{
  // local variables
  USHORT    bits;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrEnableMarker(slot=%d, pin=%d, marker=%d)", slot, pin, marker);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if (DigHrEnableMarker(slot, DIGHR_CHAN_1, marker) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrEnableMarker(slot, DIGHR_CHAN_1, marker);
  }

  // test marker type
  if (marker < DSPHR_MARKER_1 || marker > DSPHR_MARKER_BOTH)
    return DigHrError ("DigHrEnableMarker", "Marker Type");

  // define marker bits
  switch (marker)
  {
    case DSPHR_MARKER_1:    bits = DIGHR_MARKER_1_ENABLE;                         break;
    case DSPHR_MARKER_2:    bits = DIGHR_MARKER_2_ENABLE;                         break;
    case DSPHR_MARKER_BOTH: bits = DIGHR_MARKER_1_ENABLE | DIGHR_MARKER_2_ENABLE; break;
  }

  // set marker bits 
  SetReg (slot, DIGHR_CTRL(pin), GetReg (slot, DIGHR_CTRL(pin)) | bits);

  // store information
  DigHrBoard(slot)->ShadowMarker(pin, marker);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// DigHrSetMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetMarker (UINT slot, UINT pin, DSPHR_MARKERTYPE marker)
{ 
  STISTATUS retCode = STISTATUS_ERROR;
  
  switch (marker)
  {
    case DSPHR_MARKER_NONE:
        retCode = DigHrDisableMarker( slot,  pin,  DSPHR_MARKER_BOTH);
        //if ( (retCode = DigHrDisableMarker( slot,  pin,  DSPHR_MARKER_1)) == STISTATUS_OK )
        //    retCode = DigHrDisableMarker( slot,  pin,  DSPHR_MARKER_2);
        break;
        
    case DSPHR_MARKER_1:
        if ( (retCode = DigHrDisableMarker( slot,  pin,  DSPHR_MARKER_2)) == STISTATUS_OK )
            retCode = DigHrEnableMarker( slot,  pin,  DSPHR_MARKER_1);
        break;
        
    case DSPHR_MARKER_2:
        if ( (retCode = DigHrDisableMarker( slot,  pin,  DSPHR_MARKER_1)) == STISTATUS_OK )
            retCode = DigHrEnableMarker( slot,  pin,  DSPHR_MARKER_2);
        break;
            
    default:
        retCode = DigHrEnableMarker( slot,  pin,  DSPHR_MARKER_BOTH);
        break;
    break;
  }            
    
  return retCode;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrReadData
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrReadData(UINT slot, UINT pin, ULONG points, SHORT *data, float timeout, const char *waveform)
{
  // local variables
  STISTATUS status;
  short     index;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrReadData(slot=%d, pin=%d, points=%ld, timeout=%f, waveform=%s)", slot, pin, points, timeout,
            waveform ? waveform : "n/a");

  // check slot and pin (no dual)
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check number of points
  if (!waveform && (points == 0 || points > DIGHR_MEM_SIZE))
    return DigHrError ("DigHrReadData", "Number of Points");

  // check data array
  if (!data)
    return DigHrError ("DigHrReadData", "Data Array");

  // look for waveform
  if (waveform)
  {
    if ((index = DigHrBoard(slot)->GetWaveform(pin, waveform)) == -1)
      return DigHrError ("DigHrReadData", "Invalid Waveform");
    points = DigHrBoard(slot)->GetWaveformPoints(pin, index);
  }

  // wait for measure
  if ((status = DigHrWait (slot, pin, timeout)) != STISTATUS_OK)
  {
    // clear data
    memset((void *)data, 0, points * sizeof(SHORT));

    // return timeout
    return status;
  }
    
  // read data
  DspHrReadData (slot, pin, (waveform ? DigHrBoard(slot)->GetWaveformAddress(pin, index) : 0), points, data);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// DigHrReadBinaryData
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrReadBinaryData(UINT slot, UINT pin, ULONG startAddress, ULONG points, SHORT *data, float timeout)
{
  // local variables
  STISTATUS status;

  // check slot and pin (no dual)
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check number of points
  if ((points == 0 || points > DIGHR_MEM_SIZE))
    return DigHrError ("DigHrReadBinaryData", "Number of Points");

  // check data array
  if (!data)
    return DigHrError ("DigHrReadData", "Data Array");

  // wait for measure
  if ((status = DigHrWait (slot, pin, timeout)) != STISTATUS_OK)
  {
    // clear data
    memset((void *)data, 0, points * sizeof(SHORT));

    // return timeout
    return status;
  }
    
  // read data
  DspHrReadData (slot, pin, startAddress, points, data);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// DigHrReadMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrReadMarker(UINT slot, UINT pin, ULONG points, SHORT *data, DSPHR_MARKERTYPE marker, float timeout,
                          const char *waveform)
{
  // local variables
  STISTATUS status;
  short     index;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrReadMarker(slot=%d, pin=%d, points=%ld, marker=%d, timeout=%f, waveform=%s)", slot, pin, 
            points, marker, timeout, waveform ? waveform : "n/a");

  // check slot and pin (no dual)
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check number of points
  if (!waveform && (points == 0 || points > DIGHR_MEM_SIZE))
    return DigHrError ("DigHrReadMarker", "Number of Points");

  // check data array
  if (!data)
    return DigHrError ("DigHrReadMarker", "Data Array");

  // check marker type
  if (marker == DSPHR_MARKER_NONE || marker > DSPHR_MARKER_BOTH)
    return DigHrError ("DigHrReadMarker","Marker Type");

  // look for waveform
  if (waveform)
  {
    if ((index = DigHrBoard(slot)->GetWaveform(pin, waveform)) == -1)
      return DigHrError ("DigHrReadData", "Invalid Waveform");
    points = DigHrBoard(slot)->GetWaveformPoints(pin, index);
  }

  // wait for measure
  if ((status = DigHrWait (slot, pin, timeout)) != STISTATUS_OK)
  {
    // clear data
    memset((void *)data, 0, points * sizeof(SHORT));

    // return timeout
    return status;
  }

  // read data
  DspHrReadData (slot, pin, (waveform ? DigHrBoard(slot)->GetWaveformAddress(pin, index) : 0), points, data, marker); 

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrReadWaveform
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrReadWaveform(UINT slot, UINT pin, ULONG points, float* data, float timeout, const char *waveform)
{
  // local variables
  DigHrCalFactors cal;
  STISTATUS       status;
  SHORT           *read_data;
  ULONG           i;
  short           index;
  float           factor, maxvolt;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrReadWaveform(slot=%d, pin=%d, points=%ld, timeout=%f, waveform=%s)", slot, pin, points,
            timeout, waveform ? waveform : "n/a");

  // check slot and pin (no dual)
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check number of points
  if (!waveform && (points == 0 || points > DIGHR_MEM_SIZE))
    return DigHrError ("DigHrReadWaveform", "Number of Points");

  // check data array
  if (!data)
    return DigHrError ("DigHrReadWaveform", "Data Array");

  // look for waveform
  if (waveform)
  {
    if ((index = DigHrBoard(slot)->GetWaveform(pin, waveform)) == -1)
      return DigHrError ("DigHrReadData", "Invalid Waveform");
    points = DigHrBoard(slot)->GetWaveformPoints(pin, index);
  }

  // wait for measure
  if ((status = DigHrWait (slot, pin, timeout)) != STISTATUS_OK)
  {
    // clear data
    memset((void *)data, 0, points * sizeof(SHORT));

    // return timeout
    return status;
  }

  // alloc memory for raw data
  if (!(read_data = (SHORT *)malloc (points * sizeof(short))))
    return DigHrError ("DigHrReadWaveform", "Out of Memory");

  // read data
  DspHrReadData (slot, pin, (waveform ? DigHrBoard(slot)->GetWaveformAddress(pin, index) : 0), points, read_data);

  // check signature
  unsigned short signature[4] = {0x1111, 0x7777, 0x3333, 0x5555};
  bool started = false;
  for (i = 0 ; i < (points < 4 ? points : 4) ; i++)
    if (read_data[i] != signature[i])
    {
      started = true;
      break;
    }
  if (!started)
    return STISTATUS_WARNING;

  // define max voltage 
  maxvolt = 0.375f * ((GetReg (slot, DIGHR_RELAYS(pin)) & (~DIGHR_ATTEN_MASK)) >> DIGHR_ATTEN_SHIFT);

  // define the ADC factor
  factor = DIGHR_SOURCE_DAC_FACTOR / maxvolt * (GetReg (slot, DIGHR_RELAYS(pin)) & DIGHR_BRF_BYPASS ? 1.0f : 32.0f);

  // get calibration factors
  DigHrGetCalibration(slot, pin, &cal);

  // convert from raw data to volts
  for (i = 0 ; i < points ; i++)
    data[i] = (read_data[i] / factor - (float)cal.measure_offset) / (float)cal.measure_gain;

  // free memory
  free (read_data);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// DigHrReadWaveform
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrReadWaveformDouble(UINT slot, UINT pin, ULONG points, double* data, float timeout, const char *waveform)
{
  // local variables
  DigHrCalFactors cal;
  STISTATUS       status;
  SHORT           *read_data;
  ULONG           i;
  short           index;
  double          factor, maxvolt;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrReadWaveform(slot=%d, pin=%d, points=%ld, timeout=%f, waveform=%s)", slot, pin, points,
            timeout, waveform ? waveform : "n/a");

  // check slot and pin (no dual)
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check number of points
  if (!waveform && (points == 0 || points > DIGHR_MEM_SIZE))
    return DigHrError ("DigHrReadWaveform", "Number of Points");

  // check data array
  if (!data)
    return DigHrError ("DigHrReadWaveform", "Data Array");

  // look for waveform
  if (waveform)
  {
    if ((index = DigHrBoard(slot)->GetWaveform(pin, waveform)) == -1)
      return DigHrError ("DigHrReadData", "Invalid Waveform");
    points = DigHrBoard(slot)->GetWaveformPoints(pin, index);
  }

  // wait for measure
  if ((status = DigHrWait (slot, pin, timeout)) != STISTATUS_OK)
  {
    // clear data
    memset((void *)data, 0, points * sizeof(SHORT));

    // return timeout
    return status;
  }

  // alloc memory for raw data
  if (!(read_data = (SHORT *)malloc (points * sizeof(short))))
    return DigHrError ("DigHrReadWaveform", "Out of Memory");

  // read data
  DspHrReadData (slot, pin, (waveform ? DigHrBoard(slot)->GetWaveformAddress(pin, index) : 0), points, read_data);

  // define max voltage 
  maxvolt = 0.375f * ((GetReg (slot, DIGHR_RELAYS(pin)) & (~DIGHR_ATTEN_MASK)) >> DIGHR_ATTEN_SHIFT);

  // define the ADC factor
  factor = DIGHR_SOURCE_DAC_FACTOR / maxvolt * (GetReg (slot, DIGHR_RELAYS(pin)) & DIGHR_BRF_BYPASS ? 1.0f : 32.0f);

  // get calibration factors
  DigHrGetCalibration(slot, pin, &cal);

  // convert from raw data to volts
  for (i = 0 ; i < points ; i++)
    data[i] = (read_data[i] / factor - (double)cal.measure_offset) / (double)cal.measure_gain;

  // free memory
  free (read_data);

  return STISTATUS_OK;
}

static const char* syncSlaveMode[4] = 
{
    "Remove",
    "Arm",
    "Start",
    "Clock"
};

static void SyncBusConnection (UINT slot, UINT pin, int mode, SYNCBUS_LINE line)
{
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_DIGHR;
    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = mode;

    if (pinNumber > 0)
        snprintf (connection.pinName, PIN_NAME_LENGTH, "DIGHR%d, %s", pinNumber, syncSlaveMode[mode]);
    else
        connection.pinName[0] = '\0';

    if (mode == 0)
        SbaRemoveSyncBusConnection (slot, line, connection);
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

//---------------------------------------------------------------------------------------------------------------------
// DiHrSelectClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSelectClock(UINT slot, UINT pin, DSPHR_CLOCKSELECT clock)
{
  // debug information
  LTX_DEBUG("DIGHR:   DigHrSelectClock(slot=%d, pin=%d, clock=%d)", slot, pin, clock);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if (DigHrSelectClock(slot, DIGHR_CHAN_1, clock) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrSelectClock(slot, DIGHR_CHAN_2, clock);
  }

  // check clock
  if (clock < DSPHR_CLOCK_A || clock > DSPHR_CLOCK_SYNC_8 || ((clock > DSPHR_CLOCK_B) && (clock < DSPHR_CLOCK_SYNC_1)))
    return DigHrError ("DigHrSelectClock",  "Invalid Clock Mode (%d)", clock);

  // select clock
  SetReg (slot, DSPHR_CLK_SEL(pin), clock);

  // store information
  DigHrBoard(slot)->ShadowClock(pin, clock);
  if (clock >= DSPHR_CLOCK_SYNC_1 && clock <= DSPHR_CLOCK_SYNC_8)
      SyncBusConnection (slot, pin, 3, (SYNCBUS_LINE) (clock - DSPHR_CLOCK_SYNC_1));
  else
      SyncBusConnection (slot, pin, 0, SYNCBUS_LINE_1);
  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrSetClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetClock(UINT slot, DSPHR_DDSTYPE dds, double frequency)
{
  // debug information
  LTX_DEBUG("DIGHR:   DigHrSetClock(slot=%d, dds=%d, frequency=%lf)", slot, dds, frequency);

  // check slot
  if (!ValidDigHrSlot (slot))
    return STISTATUS_ERROR;

  // check dds
  if ((dds != DSPHR_DDS_A) && (dds != DSPHR_DDS_B))
    return DigHrError("DigHrSetClock", "Clock Mode %d is invalid, not %d nor %d", dds, DSPHR_DDS_A, DSPHR_DDS_B );

  // check frequency
  if (frequency <= 0.0 || frequency > DIGHR_MAX_FREQUENCY)
    return DigHrError("DigHrSetClock", "Frequency Value %f out of range 0.0 to %f", frequency, DIGHR_MAX_FREQUENCY );

  // set frequency
  DspHrSetClock (slot, dds, frequency * DIGHR_CLOCK_FACTOR);

  // store information
  DigHrBoard(slot)->ShadowFrequency(dds, frequency);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrSetDutClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetDutClock(UINT slot, DSPHR_PCLOCKMODE mode, double frequency)
{
  // debug information
  LTX_DEBUG("DIGHR:   DigHrSetDutClock(slot=%d, mode=%d, frequency=%lf)", slot, mode, frequency);

  // check slot
  if (!ValidDigHrSlot (slot))
    return STISTATUS_ERROR;

  // check mode
  if (mode != DSPHR_PCLOCK_SINE && mode != DSPHR_PCLOCK_SQUARE && mode != DSPHR_PCLOCK_OFF)
    return DigHrError ("DigHrSetDutClock", "PClock Mode");

  // check frequency
  if (frequency <= 0.0 || frequency > 25e6)
    return DigHrError ("DigHrSetDutClock", "Frequency Value");

  // set dut clock
  DspHrSetDutClock (slot, mode, frequency);

  // store information
  DigHrBoard(slot)->ShadowFrequency(DSPHR_DDS_P, frequency);
  DigHrBoard(slot)->ShadowMode(mode);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrSetFilter
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetFilter(UINT slot, UINT pin, DIGHR_FILTERTYPE filter)
{
  // local variables
  USHORT bits;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrSetFilter(slot=%d, pin=%d, filter=%d)", slot, pin, filter);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if (DigHrSetFilter(slot, DIGHR_CHAN_1, filter) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrSetFilter(slot, DIGHR_CHAN_2, filter);
  }

  // check start address
  if (filter >= DIGHR_FILTERTYPE_MAX)
    return DigHrError ("DigHrSetFilter", "Filter Type");

  // define filter bits
  switch (filter)
  {
    case DIGHR_FILTER_LP_BYPASS_BR_BYPASS:    
      bits = (DIGHR_LPF_BYPASS | DIGHR_BRF_BYPASS);                                
      break;
    case DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS: 
      bits = (DIGHR_LPF_ANTIALIAS | DIGHR_BRF_BYPASS);                                
      break;
    case DIGHR_FILTER_LP_NOISE_BR_BYPASS:     
      bits = (DIGHR_LPF_NOISE | DIGHR_BRF_BYPASS);                                
      break;
    case DIGHR_FILTER_LP_BYPASS_BR_NOTCH:     
      bits = (DIGHR_LPF_BYPASS | DIGHR_BRF_NOTCH_BEFORE | DIGHR_BRF_NOTCH_AFTER);  
      break;
    case DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH:  
      bits = (DIGHR_LPF_ANTIALIAS | DIGHR_BRF_NOTCH_BEFORE | DIGHR_BRF_NOTCH_AFTER);  
      break;
    case DIGHR_FILTER_LP_NOISE_BR_NOTCH:      
      bits = (DIGHR_LPF_NOISE | DIGHR_BRF_NOTCH_BEFORE | DIGHR_BRF_NOTCH_AFTER);  
      break;
  }

  // set filter bits
  SetReg (slot, DIGHR_RELAYS(pin), (GetReg (slot, DIGHR_RELAYS(pin)) & DIGHR_FILTER_MASK) | bits);

  // store information
  DigHrBoard(slot)->ShadowFilter(pin, filter);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrSetOffset
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetOffset(UINT slot, UINT pin, float offset)
{
  // local variables
  DigHrCalFactors cal;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrSetOffset(slot=%d, pin=%d, offset=%f)", slot, pin, offset);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if (DigHrSetOffset(slot, DIGHR_CHAN_1, offset) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrSetOffset(slot, DIGHR_CHAN_2, offset);
  }

  // check offset
  if (offset < -DIGHR_OFFSET_DAC_LIMIT || offset > DIGHR_OFFSET_DAC_LIMIT)
    return DigHrError ("DigHrSetOffset", "Offset Value");

  // get offset DAC calibration factors
  DigHrGetCalibration(slot, pin, &cal);

  // calculate offset with cal factors
  SetReg (slot, DIGHR_OFFSET(pin), (USHORT)((offset / cal.offset_gain + DIGHR_OFFSET_DAC_FS) * 
          DIGHR_OFFSET_DAC_FACTOR));

  // store information
  DigHrBoard(slot)->ShadowOffset(pin, offset);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// SetPoints
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetPoints (UINT slot, UINT pin, ULONG points)
{ 
  // store information
  DigHrBoard(slot)->ShadowPoints(pin, points);
  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// DigHrSetTrigger
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetTrigger (UINT slot, UINT pin, DSPHR_TRIGGERSRC trigger)
{
  // store information
  DigHrBoard(slot)->ShadowTrigger(pin, trigger);
  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// DigHrSetTrigger
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetMode( UINT slot, UINT pin, DSPHR_PCLOCKMODE mode )
{
  // store information
  DigHrBoard(slot)->ShadowMode(mode);
  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// DigHrSetRange
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetRange(UINT slot, UINT pin, float range)
{
  // local variables
  DIGHR_RANGETYPE arange;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrSetRange(slot=%d, pin=%d, range=%f)", slot, pin, range);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if (DigHrSetRange(slot, DIGHR_CHAN_1, range) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrSetRange(slot, DIGHR_CHAN_2, range);
  }

  // define range bit
  arange = FLOAT_TO_DIGHR_RANGETYPE( range );
  
  // set range bit
  SetReg (slot, DIGHR_RELAYS(pin), (GetReg (slot, DIGHR_RELAYS(pin)) & DIGHR_ATTEN_MASK) | 
          (1 << ((DIGHR_ATTEN_SHIFT + 4) - arange)));

  // store information
  DigHrBoard(slot)->ShadowRange(pin, arange);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// DigHrStart
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrStart(UINT slot, UINT pin, ULONG points, DSPHR_TRIGGERSRC trigger, bool sync, const char *waveform)
{
  // local variables
  USHORT        bits, mask;
  ULONG         address;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrStart(slot=%d, pin=%d, points=%d, trigger=%d, sync=%d, waveform=%s)", slot, pin, points, 
            trigger, sync, waveform ? waveform : "n/a");

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    // channel 2 first with sync
    if (DigHrStart(slot, DIGHR_CHAN_2, points, trigger, true, waveform) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrStart(slot, DIGHR_CHAN_1, points, trigger, false, waveform);
  }

  // check number of points
  if ((0 == points) || (DIGHR_MEM_SIZE < points))
    return DigHrError ("DigHrStart", "Number of Points");

  // check trigger
  if ((trigger < DSPHR_TRIGGER_CPU) || (trigger > DSPHR_TRIGGER_SW))
    DigHrError("DigHrStart", "Trigger (%d)", trigger);
  
  // check sync
  if (sync && (pin == DIGHR_CHAN_1))
    DigHrError("DigHrStart", "Trigger Sync (only for Channel 2)");

  // get waveform info
  address = 0;
  if (waveform)
    address = DigHrBoard(slot)->AddWaveform(pin, waveform, points);

  // reset control register
  mask = DIGHR_CPU_TRIGGER | DIGHR_SYNCBUS_TRIGGER_ENABLE | DIGHR_EXT_SYNC_ENABLE;
  SetReg (slot, DIGHR_CTRL(pin), GetReg (slot, DIGHR_CTRL(pin)) & (~mask));

  // write signature
  STEPREG clk = GetReg (slot, DSPHR_CLK_SEL(pin));
  SetReg (slot, DSPHR_CLK_SEL(pin), DSPHR_SCB_CLK);
  SetReg (slot, DSPHR_DMA_ADDR_L(pin), (STEPREG)(address & 0x0000FFFF));
  SetReg (slot, DSPHR_DMA_ADDR_H(pin), (STEPREG)(address >> 16) & 0x00000007);
  SetReg (slot, DSPHR_DMA_CTRL(pin), DSPHR_DMA_CPU_ENABLE | DSPHR_DMA_AUTOINC_LO);
  SetReg (slot, DSPHR_DMA_DATA_H(pin), 0x0000);
  SetReg (slot, DSPHR_DMA_DATA_L(pin), 0x1111);
  SetReg (slot, DSPHR_DMA_DATA_H(pin), 0x0000);
  SetReg (slot, DSPHR_DMA_DATA_L(pin), 0x7777);
  SetReg (slot, DSPHR_DMA_DATA_H(pin), 0x0000);
  SetReg (slot, DSPHR_DMA_DATA_L(pin), 0x3333);
  SetReg (slot, DSPHR_DMA_DATA_H(pin), 0x0000);
  SetReg (slot, DSPHR_DMA_DATA_L(pin), 0x5555);
  SetReg (slot, DSPHR_DMA_CTRL(pin), DSPHR_DMA_CTRL_INIT);
  SetReg (slot, DSPHR_CLK_SEL(pin), clk);

  // set address 
  SetReg (slot, DIGHR_ADDR_L(pin), (USHORT) address);
  SetReg (slot, DIGHR_ADDR_H(pin), (USHORT) address);

  // set len
  SetReg (slot, DIGHR_LEN_L(pin), (USHORT)((points-1) & 0x00FFFF));
  SetReg (slot, DIGHR_LEN_H(pin), (USHORT)(((points-1)>>16) & 0x000007));

  // define trigger bits
  switch (trigger)
  {
    case DSPHR_TRIGGER_SW:
      bits = 0;
      break;
    case DSPHR_TRIGGER_CPU:
      bits = DIGHR_CPU_TRIGGER;
      break;
    case DSPHR_TRIGGER_SYNC_1:
    case DSPHR_TRIGGER_SYNC_2:
    case DSPHR_TRIGGER_SYNC_3:
    case DSPHR_TRIGGER_SYNC_4:
    case DSPHR_TRIGGER_SYNC_5:
    case DSPHR_TRIGGER_SYNC_6:
    case DSPHR_TRIGGER_SYNC_7:
    case DSPHR_TRIGGER_SYNC_8:
      bits = (STEPREG)(((trigger - DSPHR_TRIGGER_SYNC_1) << DIGHR_SYNCBUS_TRIGGER_SHIFT) | 
                       DIGHR_SYNCBUS_TRIGGER_ENABLE);
      break;
  }

  // set channel synchro bit
  if (sync)
    bits = (STEPREG)(bits | DIGHR_EXT_SYNC_ENABLE);

  // set immediate start bit
  bits = (STEPREG)(bits | DIGHR_IMMED_TRIGGER_MODE);

  // set start bits
  mask = DIGHR_SYNCBUS_TRIGGER_MASK | DIGHR_CPU_TRIGGER | DIGHR_IMMED_TRIGGER_MODE |
         DIGHR_STOP_TRIGGER_MODE | DIGHR_SYNCBUS_TRIGGER_ENABLE | DIGHR_EXT_SYNC_ENABLE;
  SetReg (slot, DIGHR_CTRL(pin), (GetReg (slot, DIGHR_CTRL(pin)) & (~mask)) | bits);

  // store information
  if (trigger == DSPHR_TRIGGER_CPU)
  {
    timeval t0; 
    gettimeofday(&t0, NULL); 
    DigHrBoard(slot)->ShadowStartTime(pin, t0); 
    DigHrBoard(slot)->ShadowRunning(pin, DSP_STATE_RUNNING);
  }
  DigHrBoard(slot)->ShadowPoints(pin, points);
  DigHrBoard(slot)->ShadowTrigger(pin, trigger);
  if (trigger >= DSPHR_TRIGGER_SYNC_1 && trigger <= DSPHR_TRIGGER_SYNC_8)
      SyncBusConnection (slot, pin, 2, (SYNCBUS_LINE) (trigger - DSPHR_TRIGGER_SYNC_1));
  else
      SyncBusConnection (slot, pin, 0, SYNCBUS_LINE_1);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrStop
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrStop(UINT slot, UINT pin)
{
  // debug information
  LTX_DEBUG("DIGHR:   DigHrStop(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if (DigHrStop(slot, DIGHR_CHAN_1) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrStop(slot, DIGHR_CHAN_2);
  }

  // set stop bits
  SetReg (slot, DIGHR_CTRL(pin), GetReg (slot, DIGHR_CTRL(pin)) |
          (DIGHR_IMMED_TRIGGER_MODE | DIGHR_STOP_TRIGGER_MODE | DIGHR_CPU_TRIGGER));

  // store information
  DigHrBoard(slot)->ShadowRunning(pin, DSP_STATE_IDLE);
  SyncBusConnection (slot, pin, 0, SYNCBUS_LINE_1);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrTrigger
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrTrigger(UINT slot, UINT pin)
{
  // local variables
  USHORT bits, mask;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrTrigger(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel (trigger only channel 1)
  if (pin == DIGHR_DUAL_CHAN)
    return DigHrTrigger(slot, DIGHR_CHAN_1);

  // set trigger bits
  bits = DIGHR_SYNCBUS_TRIGGER_MASK | DIGHR_CPU_TRIGGER;
  mask = DIGHR_CPU_TRIGGER | DIGHR_SYNCBUS_TRIGGER_ENABLE | DIGHR_EXT_SYNC_ENABLE;
  SetReg (slot, DIGHR_CTRL(pin), (GetReg (slot, DIGHR_CTRL(pin)) & (~mask)) | bits);

  // store information
  timeval t0; 
  gettimeofday(&t0, NULL); 
  DigHrBoard(slot)->ShadowStartTime(pin, t0);
  DigHrBoard(slot)->ShadowRunning(pin, DSP_STATE_RUNNING);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrWait
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrWait(UINT slot, UINT pin, float timeout)
{
  // local variables
  STISTATUS status;
  struct    timeb timebuffer;
  double    time1, timeE;
  bool      digDone;

  // debug information
  LTX_DEBUG("DIGHR:   DigHrWait(slot=%d, pin=%d, timeout=%f)", slot, pin, timeout);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if ((status = DigHrStop(slot, DIGHR_CHAN_1)) != STISTATUS_OK)
      return status;
    return DigHrStop(slot, DIGHR_CHAN_2);
  }

  // check timeout value
  if (timeout <= 0.0)
    return DigHrError ("DigHrWait", "Timeout Value");

  // wait some time before checking the running bit (SPR 114256)
  double delay = 0.0;
  if (DigHrBoard(slot)->GetChannelFrequency(pin) > 0.0)
    delay = 1.0 / (DigHrBoard(slot)->GetChannelFrequency(pin) * 4.0);
  timeval t0 = DigHrBoard(slot)->GetStartTime(pin);
  timeval t1; 
  gettimeofday(&t1, NULL);
  if (t0.tv_sec == 0 && t0.tv_usec == 0)
    t0 = t1;
  double elapsed = double(t1.tv_sec - t0.tv_sec) + double(t1.tv_usec - t0.tv_usec) / 1e6;
  if (elapsed < delay)
    WaituSec((int)((delay - elapsed) * 1e6));
  timeval t; 
  t.tv_sec = 0; 
  t.tv_usec = 0; 
  DigHrBoard(slot)->ShadowStartTime(pin, t);

  // wait for measure or timeout
  ftime( &timebuffer );
  time1 = double(timebuffer.time) +  double(timebuffer.millitm) / 1e3;
  timeE = 0;
  digDone = false;
  while (!digDone && (timeE < timeout))
  {
    if (GetReg (slot, DIGHR_STATUS(pin)) & DIGHR_RUNNING)
    {
      ftime( &timebuffer );
      timeE = double(timebuffer.time) +  double(timebuffer.millitm) / 1e3 - time1;
    }
    else
    {
      digDone = true;
      WaituSec(2);		// SPR 99618, 104042
    }
  }
  
  // store information
  DigHrBoard(slot)->ShadowRunning(pin, DSP_STATE_IDLE);

  // test timeout
  if (!digDone)
  {
    DigHrError ("DigHrWait", "Measure Timeout");
    return STISTATUS_WARNING;
  }

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// CALIBRATION CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DigHrSetOffsetGain
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetOffsetGain (UINT slot, UINT pin, double gain)
{
  // debug information
  LTX_DEBUG("DIGHR:   DigHrSetOffsetGain(slot=%d, pin=%d, gain=%lf)", slot, pin, gain);

  // check slot and pin (no dual)
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check for calibration handle
  if (!DigHrBoard(slot)->GetCalibration())
    return DigHrError("DigHrSetOffsetGain", "Calibration Handle");

  // set cal factor
  DigHrBoard(slot)->GetCalibration()->SetOffsetGain (pin, gain);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrSetMeasureOffset
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetMeasureOffset (UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double offset)
{
  // debug information
  LTX_DEBUG("DIGHR:   DigHrSetMeasureOffset(slot=%d, pin=%d, range=%d, filter=%d, connection=%d, offset=%lf)", slot, pin,
        range, filter, connection ,offset);

  // check slot and pin (no dual)
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check for calibration handle
  if (!DigHrBoard(slot)->GetCalibration())
    return DigHrError("DigHrSetOffsetOffset", "Calibration Handle");

  // set cal factor
  DigHrBoard(slot)->GetCalibration()->SetMeasureOffset (pin, range, filter, connection, offset);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrSetMeasureGain
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetMeasureGain (UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double gain)
{
  // debug information
  LTX_DEBUG("DIGHR:   DigHrSetMeasureGain(slot=%d, pin=%d, range=%d, filter=%d, connection=%d, gain=%lf)", slot, pin, range,
        filter, connection ,gain);

  // check slot and pin (no dual)
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check connection
  if (connection > DIGHR_DIFFERENTIAL)
    return STISTATUS_ERROR;

  // check for calibration handle
  if (!DigHrBoard(slot)->GetCalibration())
    return DigHrError("DigHrSetMeasureGain", "Calibration Handle");

  // set cal factor
  DigHrBoard(slot)->GetCalibration()->SetMeasureGain (pin, range, filter, connection, gain);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrGetCalibration
//---------------------------------------------------------------------------------------------------------------------
void DigHrGetCalibration(UINT slot, UINT pin, DigHrCalFactors *cal)
{
  // local variables
  DIGHR_CONNECTIONTYPE  connection;
  DIGHR_FILTERTYPE      filter;
  DIGHR_RANGETYPE       range;
  bool                  calibrated_path;

  // debug information
  LTX_DEBUG("DIGHR:     DigHrGetCalibration(slot=%d, pin=%d)", slot, pin);

  // set nominal calibration factors
  cal->offset_gain = 1.0;
  cal->measure_offset = 0.0;
  cal->measure_gain = 1.0;

  // debug information
  LTX_DEBUG("DIGHR:     Calibrations status = %d", DigHrBoard(slot)->GetCalibrated());

  // check if calibration was done
  calibrated_path = true;
  if (DigHrBoard(slot)->GetCalibrated() == CCV_PASSED)
  {
    // check for a valid calibration handle
    if (!DigHrBoard(slot)->GetCalibration())
      DigHrError("DigHrGetCalibration", "Calibration Handle");
    else
    {
      // debug information
      LTX_DEBUG("DIGHR:     Load %s cal factors", DigHrBoard(slot)->GetNominal(pin) ? "NOMINAL" : "ACTUAL");

      // check if nominal cal factors were not requested
      if (!DigHrBoard(slot)->GetNominal(pin))
      {
        // connection
        switch(DigHrBoard(slot)->GetConnection(pin))
        {
          case DIGHR_SINGLE_ENDED_POS:
          case DIGHR_AUX_SINGLE_ENDED_POS:
          case DIGHR_CAL_SINGLE_ENDED_POS:  connection = DIGHR_SINGLE_ENDED_POS;  break;
          case DIGHR_SINGLE_ENDED_NEG:
          case DIGHR_AUX_SINGLE_ENDED_NEG:
          case DIGHR_CAL_SINGLE_ENDED_NEG:  connection = DIGHR_SINGLE_ENDED_NEG;  break;
          case DIGHR_DIFFERENTIAL:
          case DIGHR_AUX_DIFFERENTIAL:
          case DIGHR_CAL_DIFFERENTIAL:      
          case DIGHR_CONNECTIONTYPE_MAX:    connection = DIGHR_DIFFERENTIAL;      break;
          default:                          calibrated_path = false;              break;
        }

        // range
        range = DigHrBoard(slot)->GetRange(pin);

        // filter
        filter = DigHrBoard(slot)->GetFilter(pin);
        if (filter > DIGHR_FILTER_LP_NOISE_BR_BYPASS)
          calibrated_path = false;

        if (calibrated_path)
        {
          // debug information
          LTX_DEBUG("DIGHR:     range=%d filter=%d connection=%d", (short)range, (short)filter, (short)connection);

          // get cal factors
          cal->offset_gain = (float)(DigHrBoard(slot)->GetCalibration()->GetOffsetGain(pin));
          cal->measure_offset = (float)(DigHrBoard(slot)->GetCalibration()->GetMeasureOffset(pin, range, filter,
                                                                                             connection));
          cal->measure_gain = (float)(DigHrBoard(slot)->GetCalibration()->GetMeasureGain(pin, range, filter,
                                                                                         connection));
          // debug information
          LTX_DEBUG("DIGHR:     og=%8.5lf mo=%8.5lf mg=%8.5lf", cal->offset_gain, cal->measure_offset, cal->measure_gain);
        }
      }
    }
  }
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrSetNominalCalFactors
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrSetNominalCalFactors(UINT slot, UINT pin, bool nominal)
{
  // debug information
  LTX_DEBUG("DIGHR:   DigHrSetNominalCalFactors(slot=%d, pin=%d, nominal=%d)", slot, pin, nominal);

  // check slot and pin
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == DIGHR_DUAL_CHAN)
  {
    if (DigHrSetNominalCalFactors(slot, DIGHR_CHAN_1, nominal) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return DigHrSetNominalCalFactors(slot, DIGHR_CHAN_2, nominal);
  }

  // set to nominal/actual factors
  DigHrBoard(slot)->ShadowNominal(pin, nominal);

  return STISTATUS_OK;
}




//---------------------------------------------------------------------------------------------------------------------
// GENERIC CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DigHrBoard
//---------------------------------------------------------------------------------------------------------------------
StiDigHRBoard* DigHrBoard (UINT slot)
{
  return(StiDigHRBoard*) GetTestHeadBoard (slot, TH_SLOT_DIGHR);
}



//---------------------------------------------------------------------------------------------------------------------
// ERROR HANDLING CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DigHrError
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrError (const char *function_name, const char *format, ...)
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

  // call trace function
  #ifdef WIN32
    TraceIDriver(msg, TH_SLOT_DIGHR);
  #else
    StiTraceForEnvision (msg, STITRACE_DRIVER_DIGHR, STITRACE_STATUS_ERROR);
  #endif

  return STISTATUS_ERROR;
}


//---------------------------------------------------------------------------------------------------------------------
// ValidDigHrPin
//---------------------------------------------------------------------------------------------------------------------
bool ValidDigHrPin (UINT pin, bool dual)
{
  // debug information
  LTX_DEBUG("DIGHR:     ValidDigHrPin(pin=%d, dual=%d)", pin, dual);

  // check dual channel
  if (!dual && (pin == DIGHR_DUAL_CHAN))
  {
    DigHrError ("ValidDigHrPin", "Invalid Dual Channel", pin);
    return false;
  }

  // check pin
  if ((pin < DIGHR_CHAN_1) || (pin > DIGHR_DUAL_CHAN))
  {
    DigHrError ("ValidDigHrPin", "Invalid Pin Number (%d)", pin);
    return false;
  }

  return true;
}


//---------------------------------------------------------------------------------------------------------------------
// ValidDigHrSlot
//---------------------------------------------------------------------------------------------------------------------
bool ValidDigHrSlot (UINT slot)
{
  // local variables
  UINT slotAddress;
  UINT cageAddress;

  // debug information
  LTX_DEBUG("DIGHR:     ValidDigHrSlot(slot=%d)", slot);

  // check slot
  slotAddress = (short) (slot & 0x0000FFFF);
  if (slotAddress < 0 || slotAddress > OEM_TOTAL_SLOTS)
  {
    DigHrError ("ValidDigHrSlot", "Invalid Slot Number (%d)", slot);
    return false;
  }

  // check cage
  cageAddress = (char) ((slot & 0x00FF0000) >> 16);
  if (cageAddress < 0 || cageAddress > OEM_CAGES)
  {
    DigHrError ("ValidDigHrSlot", "Invalid Slot Number (%d)", slot);
    return false;
  }

  // check board
  if (!DigHrBoard(slot))
  {
    DigHrError ("ValidDigHrSlot", "Invalid Board Handle");
    return false;
  }

  return true;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrGotoStoredState
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrGotoStoredState (UINT slot, UINT pin, DigHRChannelState& storedState)  
{
    if (!ValidDigHrPin (pin))
        return STISTATUS_ERROR;
        
    if (!ValidDigHrSlot (slot))
        return STISTATUS_ERROR;

    DigHR* pDigHr = (DigHR*) GetIDriverPointer(TH_SLOT_DIGHR);   
    StiDigHRBoard* pDigHrBoard = pDigHr->GetBoard(slot);
    DigHRHardwareStatus* pDigHrHwStatus = pDigHrBoard->GetHs();
    
    DigHRChannelState& hardwareState = pDigHrHwStatus->channelStates[pin-1];
    
    if ( storedState.points != hardwareState.points )
    {
        DigHrSetPoints( slot, pin, storedState.points );
    }
    
    if ( storedState.connection == DIGHR_DISCONNECTED && hardwareState.connection == DIGHR_CONNECTIONTYPE_MAX )
        DigHrDisconnect( slot, pin );
    else if ( storedState.connection != hardwareState.connection )
        DigHrConnect( slot, pin,  storedState.connection );
               
    // uses attached "else if" because SelectClock() changes hardwareState.sampleFrequency
    if ( storedState.clock != hardwareState.clock )
    {
        DigHrSelectClock( slot, pin, storedState.clock );
        
    }
    else if ( storedState.sampleFrequency != hardwareState.sampleFrequency ) 
    {
        if ( hardwareState.clock == DSPHR_CLOCK_A || hardwareState.clock == DSPHR_CLOCK_B )
            DigHrSetClock( 
                slot, 
                hardwareState.clock == DSPHR_CLOCK_A ? DSPHR_DDS_A : DSPHR_DDS_B, 
                storedState.sampleFrequency 
            );
    }
    
    if ( storedState.dutClkMode != hardwareState.dutClkMode )
    {
        DigHrSetMode( slot, pin, storedState.dutClkMode ); 
    }

    if ( storedState.dutClkFrequency != hardwareState.dutClkFrequency ) 
    {
        DigHrSetDutClock( slot, hardwareState.dutClkMode, storedState.dutClkFrequency);
    }
    
    // set storedState.filter as a function of storedState.lpFilter and storedState.brFilter 
    switch ( storedState.lpFilter )
    {
        case DIGHR_LP_FILTER_BYPASS:
            switch ( storedState.brFilter )
            {   
                case DIGHR_BR_FILTER_NOTCH:
                storedState.filter = DIGHR_FILTER_LP_BYPASS_BR_NOTCH;
                break;
                
                case DIGHR_BR_FILTER_BYPASS:
                storedState.filter = DIGHR_FILTER_LP_BYPASS_BR_BYPASS;
                break;
                
                default:
                // do nothing here
                break;        
            }
        break;

        case DIGHR_LP_FILTER_ANTIALIAS:
            switch ( storedState.brFilter )
            {   
                case DIGHR_BR_FILTER_NOTCH:
                storedState.filter = DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH;
                break;
                
                case DIGHR_BR_FILTER_BYPASS:
                storedState.filter = DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS;
                break;
                
                default:
                // do nothing here
                break;        
            }
        break;
        
        case DIGHR_LP_FILTER_NOISE:
            switch ( storedState.brFilter )
            {   
                case DIGHR_BR_FILTER_NOTCH:
                storedState.filter = DIGHR_FILTER_LP_NOISE_BR_NOTCH;
                break;
                
                case DIGHR_BR_FILTER_BYPASS:
                storedState.filter = DIGHR_FILTER_LP_NOISE_BR_BYPASS;
                break;
                
                default:
                // do nothing here
               break;        
            }
        break;
        
        default:
        // do nothing here
        break;        
    }
    if ( storedState.filter != hardwareState.filter ||
         (storedState.filter == DIGHR_FILTER_LP_BYPASS_BR_BYPASS && hardwareState.filter == DIGHR_FILTER_LP_BYPASS_BR_BYPASS) )
    {
        DigHrSetFilter( slot, pin, storedState.filter );
    }
       
    if ( storedState.marker != hardwareState.marker )
    {
        DigHrSetMarker( slot, pin, storedState.marker );
    }

    if ( storedState.range != hardwareState.range || 
         (storedState.range==DIGHR_RANGE_6V && hardwareState.range==DIGHR_RANGE_6V) ) 
    {
        DigHrSetRange( slot, pin, DIGHR_RANGETYPE_TO_FLOAT( storedState.range ) );
    }
    
    if ( storedState.trigger != hardwareState.trigger || 
         (storedState.trigger==DSPHR_TRIGGER_CPU && hardwareState.trigger==DSPHR_TRIGGER_CPU) )
    {
        DigHrSetTrigger( slot, pin, storedState.trigger );
    }
    
    double eps = DIGHR_RANGETYPE_TO_FLOAT( storedState.range )/65535.0;
    double ss_offset_eps = storedState.offset / eps;
    double hs_offset_eps = hardwareState.offset / eps;
    if ( fabs(ss_offset_eps - hs_offset_eps) > 0.5 ) 
    {
        DigHrSetOffset( slot, pin, static_cast<float>(storedState.offset) );
    }
    
    return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// SetTestState
//---------------------------------------------------------------------------------------------------------------------
static void SetTestState (UINT slot, UINT pin, DigHRChannelState* testState)
{
    StiDigHRBoard* board = DigHrBoard(slot);
    if (board)
        board->SetTestState (pin, testState);
}

//---------------------------------------------------------------------------------------------------------------------
// DigHrTestAndUpdateState
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrTestAndUpdateState (UINT slot, UINT pin, DigHRChannelState& testState)
{
  if ((!ValidDigHrSlot (slot)) || (!ValidDigHrPin (pin, false)))
  {
     //TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
     return STISTATUS_ERROR;
  }
  
  SuppressRegisterIO (TRUE);
  SetTestState (slot, pin, &testState);
    
/*   tbd  
  
  HCOVI_CONNECTION_MODE amode = testState.analogConnection;
  if (testState.connection == HCOVI_DISCONNECTED)
  {   // if the connection and analog connection are different, 
      // then the disconnected on must go first due to shared relays.
      HcoviConnect       (slot, pin + 1, testState.connection, HCOVI_HOT_SWITCH);
      HcoviConnectAnalog (slot, pin + 1, amode, HCOVI_HOT_SWITCH);
  }
  else
  {
      HcoviConnectAnalog (slot, pin + 1, amode, HCOVI_HOT_SWITCH);
      HcoviConnect       (slot, pin + 1, testState.connection, HCOVI_HOT_SWITCH);
  }
//        GoToRelays    (slot, pin, storedState);
//        GoToGate      (slot, pin, storedState);
  HcoviGetTestHeadBoard(slot)->ModShadow().SwitchModeIndex(pin);
  HcoviGetTestHeadBoard(slot)->ModShadow().SwitchMeasureModeIndex(pin);
  if (testState.mode == HCOVI_MODE_CURRENT)
      HcoviSetCurrent(slot, pin + 1, testState.forceDacParallel, testState.clampHiDacParallel, testState.clampLoDacParallel, testState.range);
  else
      HcoviSetVoltage(slot, pin + 1, testState.forceDacParallel, testState.clampHiDacParallel, testState.clampLoDacParallel, testState.currentMeasureRange, testState.range);
//        HcoviSetCompensationUser(slot, pin + 1, testState.compensationCapGain, testState.compensationCapTime);
//        HcoviSetCompensationByCapOnly(slot, pin + 1, testState.compensationCap);
//        HCOVI_RANGES measureRange = testState.currentMeasureRange;
//        if (testState.measureMode == HCOVI_MODE_VOLTAGE || testState.measureMode == HCOVI_MODE_DIFFERENTIAL)
//            measureRange = testState.voltageMeasureRange;
//        HcoviSetMeasure (slot, pin + 1, testState.measureMode, measureRange, FALSE);
//        HcoviMeasureSetup (slot, pin + 1, 0, testState.measureSetupMode, testState.measureSamples, testState.measurePeriod, testState.measureSyncbusLine, TRUE);

*/

  SetTestState (slot, pin, NULL);
  SuppressRegisterIO (FALSE);
  
  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// LTX_DEBUG CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DigHrSetDebug
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHrDebug(bool debug)
{
  // set debug flag
  DEBUG_DSPHR = debug;

  return STISTATUS_OK;
}
