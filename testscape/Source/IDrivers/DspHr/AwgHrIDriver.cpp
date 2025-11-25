//---------------------------------------------------------------------------------------------------------------------
// AwgHrIDriver.cpp
//---------------------------------------------------------------------------------------------------------------------
// 
// 2011-02-23 ksa   ERT 133826     - fixed bug-variable 'bits' used without initialization in AwgHrDisable/EnableMarker funct
// 2004-12-08 DTM   SPR 91854      - Added AWGHR_CAL_SINGLE_ENDED_NEG.
// 2004-10-25 jvf   SPR 94011      - fixed offset DAC offset calfactor
// 2004-03-08 jvf   SPR 82470      - fixed trigger running status
// 2003-09-18 jvf   SPR 70935      - updated for checker
// 2003-09-12 jvf   SPR 77890      - changed status display handling
// 2003-02-18 jvf   SPR LTXun24888 - fixed marker load
// 2003-02-17 jvf   SPR LTXun25723 - fixed generic code
// 2003-01-20 jvf   SPR LTXun25253 - fixed dc output calibration
// 2003-01-20 jvf   SPR LTXun25252 - changed notch filter to bandpass
// 2003-01-08 jvf   SPR LTXun24890 - added connect marker syntax
// 2003-01-07 jvf   SPR LTXun25009 - added analog bus connections
// 2002-12-12 jvf   SPR LTXun24887 - fixed select clock to accept all sync lines
// 2002-12-12 jvf   SPR LTXun24891 - removed 32x from dut clock
// 2002-12-12 jvf   SPR LTXun24921 - fixed low sense remote connection
// 2002-12-12 jvf   SPR LTXun24920 - fixed start statement with undefined waveform
// 2002-12-12 jvf   SPR LTXun24919 - fixed negative gain in set statement
// 2002-12-12 jvf   SPR LTXun24889 - fixed multiple load statements
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include <sys/timeb.h>
#include <stdarg.h>
#include <math.h>


#include "AwgHrIDriver.h"

#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "TraceMessage.h"
#include "../Sba/SbaIDriver.h"

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_AWGHR);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

static int AwgHrPinValid (int slot, int pin)
{
    if ( !ValidAwgHrSlot(slot))
        return INVALIDPIN;
    
    if (pin <= 0 || pin > AWGHR_CHAN_2)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE5), pin);
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin; //  - 1;
}


//---------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//---------------------------------------------------------------------------------------------------------------------
extern bool DEBUG_DSPHR;



//---------------------------------------------------------------------------------------------------------------------
// GLOBAL
//---------------------------------------------------------------------------------------------------------------------
// AwgHrWaveform
AwgHrWaveform *awghrWaveform[OEM_TOTAL_SLOTS][AWGHR_CHANS_PER_SLOT];




//---------------------------------------------------------------------------------------------------------------------
// EXTERNAL CALLS
//---�-----------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DRIVER CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// AwgHrBoardInit
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrBoardInit(UINT slot, BOOL memory)
{
  // local variables
  USHORT initVal;
  UINT   pin;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrBoardInit(slot=%d, memory=%d)", slot, memory);

  // check slot
  if (!ValidAwgHrSlot (slot))
    return STISTATUS_ERROR;

  // init base board
  if (STISTATUS_OK != DspHrBoardInit (slot))
    return STISTATUS_ERROR;

  // initialize clock status information
  AwgHrBoard(slot)->ShadowMode(DSPHR_PCLOCK_OFF);
  AwgHrBoard(slot)->ShadowFrequency(DSPHR_DDS_A, 0.0);
  AwgHrBoard(slot)->ShadowFrequency(DSPHR_DDS_B, 0.0);
  AwgHrBoard(slot)->ShadowFrequency(DSPHR_DDS_P, 0.0);

  // init rider card registers
  initVal = 0x0000;
  for (pin = 1 ; pin <= AWGHR_CHANS_PER_SLOT ; pin++)
  {
    // set rider registers
    SetReg (slot, AWGHR_CTRL(pin),    0x0000); 
    SetReg (slot, AWGHR_ADDR_L(pin),  0x0000);
    SetReg (slot, AWGHR_ADDR_H(pin),  0x0000);
    SetReg (slot, AWGHR_LOOP(pin),    0x0000);
    SetReg (slot, AWGHR_FORCE_L(pin), 0x0000); 
    SetReg (slot, AWGHR_FORCE_H(pin), 0x0000);
    SetReg (slot, AWGHR_RELAYS(pin),  AWGHR_RELAYS_RESET);
    SetReg (slot, AWGHR_SYNC(pin),    0x0000);    
    SetReg (slot, AWGHR_ADD(pin),     0x0000);

    // stop channel
    if (STISTATUS_OK != AwgHrStop (slot, pin))
      return STISTATUS_ERROR;

    // disconnect channel
    if (STISTATUS_OK != AwgHrDisconnect (slot, pin))
      return STISTATUS_ERROR;

    // set offset DAC to 0V
    if (STISTATUS_OK != AwgHrSetOffset (slot, pin, 0.0))
      return STISTATUS_ERROR;

    // set gain to 1.0
    if (STISTATUS_OK != AwgHrSetGain (slot, pin, 1.0))
      return STISTATUS_ERROR;

    // set filters off
    if (STISTATUS_OK != AwgHrSetFilter (slot, pin , AWGHR_FILTER_BYPASS))
      return STISTATUS_ERROR;

    // disable markers
    if (STISTATUS_OK != AwgHrDisableMarker (slot, pin , DSPHR_MARKER_BOTH))
      return STISTATUS_ERROR;
    AwgHrBoard(slot)->ShadowMarker(pin, DSPHR_MARKER_NONE);

    // set to actual cal factors
    if (STISTATUS_OK != AwgHrSetNominalCalFactors(slot, pin, false))
      return STISTATUS_ERROR;

    // initialize status information
    AwgHrBoard(slot)->ShadowClock(pin, (pin == 1 ? DSPHR_CLOCK_A: DSPHR_CLOCK_B));
    AwgHrBoard(slot)->ShadowWaveform(pin, "");
    AwgHrBoard(slot)->ShadowWaveformNum(pin, -1);
    AwgHrBoard(slot)->ShadowMarkerPatternNum(pin, -1);
    AwgHrBoard(slot)->ShadowPoints(pin, 0);
    AwgHrBoard(slot)->ShadowLoop(pin, 0);
    AwgHrBoard(slot)->ShadowTrigger(pin, DSPHR_TRIGGER_CPU);
    AwgHrBoard(slot)->ShadowRange(pin, AWGHR_RANGE_6V);
  	AwgHrBoard(slot)->ShadowDCOutputRelay( pin, false );

    // init memory
    if (memory)
    {
      if (STISTATUS_OK != DspHrLoadData (slot, pin, 0, DSPHR_MEM_SIZE,  &initVal, DSPHR_MARKER_NONE, false))
        return STISTATUS_ERROR;
      if (STISTATUS_OK != AwgHrUnloadWaveform(slot, pin))
        return STISTATUS_ERROR;
    }
  }

  return STISTATUS_OK;
}

static int GetPinNumber (UINT slot, UINT pin)
{
    StiAwgHRBoard* testHeadBoard = AwgHrBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetPinNumber(pin);
    return 0;
}

static char* connectMode[4] = 
{
    "Differential",
    "Single Pos L",
    "Single Pos R",
    "Single Neg"
};

static void AnalogBusConnection (UINT slot, UINT pin, AWGHR_CONNECTIONTYPE mode)
{
	int pinNumber = GetPinNumber (slot, pin);
	AnalogBusConnectionState connection;
	connection.channel = pin;
	connection.slot    = slot;
	connection.channelType = TH_SLOT_AWGHR;
	if (mode >= AWGHR_ANA_DIFFERENTIAL && mode <= AWGHR_ANA_SINGLE_ENDED_NEG && pinNumber > 0)
		snprintf (connection.pinName, PIN_NAME_LENGTH, "AWGHR%d, %s", pinNumber, connectMode[mode - AWGHR_ANA_DIFFERENTIAL]);
	else
		connection.pinName[0] = '\0';

	switch( pin )
	{
		case 1 :
			SbaRemoveAnalogBusConnection (slot, ABUS_LINE_1, connection);
			SbaRemoveAnalogBusConnection (slot, ABUS_LINE_2, connection);
			if (mode == AWGHR_ANA_SINGLE_ENDED_POS_REM || mode == AWGHR_ANA_SINGLE_ENDED_POS_LOC || mode == AWGHR_ANA_DIFFERENTIAL)
				SbaAddAnalogBusConnection (slot, ABUS_LINE_1, connection);
			if (mode == AWGHR_ANA_SINGLE_ENDED_NEG || mode == AWGHR_ANA_DIFFERENTIAL)
				SbaAddAnalogBusConnection (slot, ABUS_LINE_2, connection);
			break;
		case 2 :
			SbaRemoveAnalogBusConnection (slot, ABUS_LINE_3, connection);
			SbaRemoveAnalogBusConnection (slot, ABUS_LINE_4, connection);
			if (mode == AWGHR_ANA_SINGLE_ENDED_POS_REM || mode == AWGHR_ANA_SINGLE_ENDED_POS_LOC || mode == AWGHR_ANA_DIFFERENTIAL)
				SbaAddAnalogBusConnection (slot, ABUS_LINE_3, connection);
			if (mode == AWGHR_ANA_SINGLE_ENDED_NEG || mode == AWGHR_ANA_DIFFERENTIAL)
				SbaAddAnalogBusConnection (slot, ABUS_LINE_4, connection);
			break;
	}
}

//---------------------------------------------------------------------------------------------------------------------
// AwgHrConnect
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrConnect(UINT slot, UINT pin, AWGHR_CONNECTIONTYPE connection)
{
  // local variables
  DSPHR_CONNECTIONTYPE        dut, abus, cbus;
  STEPREG                     bits;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrConnect(slot=%d, pin=%d, connection=%d)", slot, pin, connection);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrConnect(slot, AWGHR_CHAN_1, connection) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrConnect(slot, AWGHR_CHAN_2, connection);
  }

  // check connection type
  if (AWGHR_CONNECTIONTYPE_MAX <= connection)
    return AwgHrError ("AwgHrConnect", "Invalid Connection (%d)", connection);

  // define connections
  bits = 0;
  dut = abus = cbus = DSPHR_CONNECTIONTYPE_MAX;
  switch (connection)
  {
    case AWGHR_DIFFERENTIAL:              bits = AWGHR_DIF;             dut = DSPHR_DIFFERENTIAL;           break;
    case AWGHR_SINGLE_ENDED_POS_LOC:      bits = AWGHR_SEP_LS_LOC;      dut = DSPHR_SINGLE_ENDED_POS;       break;
    case AWGHR_SINGLE_ENDED_POS_REM:      bits = AWGHR_SEP_LS_REM;      dut = DSPHR_DIFFERENTIAL;           break;
    case AWGHR_SINGLE_ENDED_NEG:          bits = AWGHR_SEN;             dut = DSPHR_SINGLE_ENDED_NEG;       break;
    case AWGHR_AUX_DIFFERENTIAL:          bits = AWGHR_AUX_DIF;                                             break;
    case AWGHR_AUX_SINGLE_ENDED_POS_LOC:  bits = AWGHR_AUX_SEP_LS_LOC;                                      break;
    case AWGHR_AUX_SINGLE_ENDED_POS_REM:  bits = AWGHR_AUX_SEP_LS_REM;                                      break;
    case AWGHR_AUX_SINGLE_ENDED_NEG:      bits = AWGHR_AUX_SEN;                                             break;
    case AWGHR_ANA_DIFFERENTIAL:          bits = AWGHR_DIF;             abus = DSPHR_ABUS_DIFFERENTIAL;     break;
    case AWGHR_ANA_SINGLE_ENDED_POS_LOC:  bits = AWGHR_SEP_LS_LOC;      abus = DSPHR_ABUS_SINGLE_ENDED_POS; break;
    case AWGHR_ANA_SINGLE_ENDED_POS_REM:  bits = AWGHR_SEP_LS_REM;      abus = DSPHR_ABUS_SINGLE_ENDED_POS; break;
    case AWGHR_ANA_SINGLE_ENDED_NEG:      bits = AWGHR_SEN;             abus = DSPHR_ABUS_SINGLE_ENDED_NEG; break;
    case AWGHR_CAL_DIFFERENTIAL:          bits = AWGHR_DIF;             cbus = DSPHR_CBUS_HI_POS_LO;        break;
    case AWGHR_CAL_SINGLE_ENDED_POS_LOC:  bits = AWGHR_SEP_LS_LOC;      cbus = DSPHR_CBUS_HI_POS_LO_GND;    break;
    case AWGHR_CAL_SINGLE_ENDED_POS_REM:  bits = AWGHR_SEP_LS_REM;      cbus = DSPHR_CBUS_HI_POS_LO;        break;
    case AWGHR_CAL_SINGLE_ENDED_NEG:      bits = AWGHR_SEN;             cbus = DSPHR_CBUS_HI_NEG;           break;
  }    

  // set connectios for rider card
  SetReg (slot, AWGHR_RELAYS(pin), (GetReg(slot, AWGHR_RELAYS(pin)) & AWGHR_CONN_MASK) | bits);

  // set base board dut connections
  if (dut != DSPHR_CONNECTIONTYPE_MAX)
    DspHrConnectDut (slot, pin, dut);

  // set base board analog bus connections
  if (abus != DSPHR_CONNECTIONTYPE_MAX)
    DspHrConnectAnalogBus (slot, pin, abus);

  // set base board cal bus connections
  if (cbus != DSPHR_CONNECTIONTYPE_MAX)
    DspHrConnectCalBus (slot, pin, cbus);

  // store information
  AwgHrBoard(slot)->ShadowConnection(pin, connection);
  AnalogBusConnection (slot, pin, connection);

  return STISTATUS_OK;
}

static char* syncMasterMode[DSPHR_MARKER_BOTH + 1] = 
{
    "None",
    "Marker 1",
    "Marker 2",
    "Markers 1 and 2"
};

static void SyncBusConnection (UINT slot, UINT pin, DSPHR_MARKERTYPE mode, SYNCBUS_LINE line)
{
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_AWGHR;
    connection.master = TRUE;
    connection.slave  = FALSE;
    connection.usageMode = mode;

    if (pinNumber > 0)
        snprintf (connection.pinName, PIN_NAME_LENGTH, "AWGHR%d, %s", pinNumber, syncMasterMode[mode]);
    else
        connection.pinName[0] = '\0';

    if (mode == DSPHR_MARKER_NONE)
        SbaRemoveSyncBusConnection (slot, line, connection);
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

//---------------------------------------------------------------------------------------------------------------------
// AwgHrConnectMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrConnectMarker(UINT slot, UINT pin, DSPHR_MARKERTYPE marker, SYNCBUS_LINE line)
{
  // local variables
  STEPREG reg;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrConnectMarker(slot=%d, pin=%d, line=%d, marker=%d)", slot, pin, line, marker);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrConnectMarker(slot, AWGHR_CHAN_1, marker, line) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrConnectMarker(slot, AWGHR_CHAN_2, marker, line);
  }

  // check marker
  if ((marker < DSPHR_MARKER_1) || (marker > DSPHR_MARKER_2))
    return AwgHrError ("AwgHrConnectMarker", "Invalid Marker (%d)", marker);

  // check line
  if ((line < SYNCBUS_LINE_1) || (line > SYNCBUS_LINE_8))
    return AwgHrError ("AwgHrConnectMarker", "Invalid SyncBus Line (%d)", line);

  // enable line at baseboard
  DspHrSyncBusMasterEnable(slot, pin, line);
  SyncBusConnection   (slot, pin, DSPHR_MARKER_NONE, line);

  // enable trigger
  reg = GetReg (slot, AWGHR_SYNC(pin));
  if (marker == DSPHR_MARKER_1)
    reg &= (~(1 << line));
  else
    reg |= (1 << line);
  SetReg (slot, AWGHR_SYNC(pin), reg | (0x0100 << line));

  // store information
  SyncBusConnection   (slot, pin, marker, line);
	
  AwgHrBoard(slot)->ShadowMarkerSyncConn(pin, marker, line );

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrDisableMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrDisableMarker(UINT slot, UINT pin, DSPHR_MARKERTYPE marker)
{
  // local variables
	USHORT  bits = 0;//ERT 133826 - initialization to zero added

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrDisableMarker(slot=%d, pin=%d, marker=%d)", slot, pin, marker);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrDisableMarker(slot, AWGHR_CHAN_1, marker) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrDisableMarker(slot, AWGHR_CHAN_2, marker);
  }
  
  DSPHR_MARKERTYPE markerMode = AwgHrBoard(slot)->GetMarker(pin);
  unsigned int  iMarkerMode = (unsigned int)markerMode;

  // check marker
  if ((DSPHR_MARKER_1 != marker) && (DSPHR_MARKER_2 != marker) && (DSPHR_MARKER_BOTH != marker))
    return AwgHrError ("AwgHrDisableMarker", "Invalid Marker Type (%d)", marker);

  // define bits
  switch (marker)
  {
    case DSPHR_MARKER_1:    
		bits = DSPHR_MARKER_1_ENABLE; 
		iMarkerMode &= ~marker;
		break;
    case DSPHR_MARKER_2:    
		bits = DSPHR_MARKER_2_ENABLE; 
		iMarkerMode &= ~marker;
		break;
    case DSPHR_MARKER_BOTH: 
		bits = DSPHR_MARKER_1_ENABLE | DSPHR_MARKER_2_ENABLE; 	
		iMarkerMode &= ~marker;
		break;
  }
  markerMode = (DSPHR_MARKERTYPE)iMarkerMode;

  // clear marker bits
  //ERT 133826 - we are using intermediate variables, both for readability
  //and to make it easier to see what the code is doing, in the debugger
  unsigned short pinCtrlReg= AWGHR_CTRL(pin);
  unsigned short oldCtrl = GetReg(slot, pinCtrlReg);
  unsigned short newCtrl = (oldCtrl & (~bits));
  SetReg(slot, pinCtrlReg, newCtrl);

  // store information
  AwgHrBoard(slot)->ShadowMarker(pin, markerMode);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrDisconnect
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrDisconnect(UINT slot, UINT pin)
{
  // debug information
  LTX_DEBUG("AWGHR:   AwgHrDisconnect(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrDisconnect(slot, AWGHR_CHAN_1) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrDisconnect(slot, AWGHR_CHAN_2);
  }

  // open all rider card connections
  SetReg (slot, AWGHR_RELAYS(pin), GetReg (slot, AWGHR_RELAYS(pin)) & AWGHR_CONN_MASK);

  // open all base board connections
  DspHrDisconnect (slot, pin);

  // disable the sync line on the baseboard
  SetReg (slot, DSPHR_SYN_CTRL(pin), 0x0000);

  // remove marker connections
  SetReg (slot, AWGHR_SYNC(pin), 0x0000);

  for ( int sline = 0; sline < NUM_SYNCBUS_LINES; sline++ )
  {
	  AwgHrBoard(slot)->ClearMarkerSyncConn(pin, DSPHR_MARKER_1, (SYNCBUS_LINE)sline );
	  AwgHrBoard(slot)->ClearMarkerSyncConn(pin, DSPHR_MARKER_2, (SYNCBUS_LINE)sline );
  }

  // store information
  AwgHrBoard(slot)->ShadowConnection(pin, AWGHR_CONNECTIONTYPE_MAX);
  AnalogBusConnection (slot, pin, AWGHR_CONNECTIONTYPE_MAX);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrEnableMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrEnableMarker(UINT slot, UINT pin, DSPHR_MARKERTYPE marker)
{
  // local variables
  USHORT bits = 0;//ERT 133826 - initialization to zero added

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrEnableMarker(slot=%d, pin=%d, marker=%d)", slot, pin, marker);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrEnableMarker(slot, AWGHR_CHAN_1, marker) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrEnableMarker(slot, AWGHR_CHAN_2, marker);
  }

  // check marker
  if ((DSPHR_MARKER_1 != marker) && (DSPHR_MARKER_2 != marker) && (DSPHR_MARKER_BOTH != marker))
    return AwgHrError ("AwgHrEnableMarker", "Invalid Marker Type (%d)", marker);

  DSPHR_MARKERTYPE markerMode = AwgHrBoard(slot)->GetMarker(pin);
  unsigned int  iMarkerMode = (unsigned int)markerMode;

  // define bits
  switch (marker)
  {
    case DSPHR_MARKER_1:    
		bits = DSPHR_MARKER_1_ENABLE;
		iMarkerMode |= marker;
		break;
    case DSPHR_MARKER_2:    
		bits = DSPHR_MARKER_2_ENABLE;
		iMarkerMode |= marker;
		break;
    case DSPHR_MARKER_BOTH: 
		bits = DSPHR_MARKER_1_ENABLE | DSPHR_MARKER_2_ENABLE;
		iMarkerMode |= marker;
		break;
  }
  markerMode = (DSPHR_MARKERTYPE)iMarkerMode;

  // set marker bits
  //ERT 133826 - we are using intermediate variables, both for readability
  //and to make it easier to see what the code is doing, in the debugger
  unsigned short pinCtrlReg= AWGHR_CTRL(pin);
  unsigned short oldCtrl = GetReg(slot, pinCtrlReg);
  unsigned short newCtrl = (oldCtrl &  DSPHR_MARKER_ENA_MASK) | bits;
  SetReg(slot, pinCtrlReg, newCtrl);

  // store information
  AwgHrBoard(slot)->ShadowMarker(pin, markerMode);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrLoadData
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrLoadData(UINT slot, UINT pin, const char *waveform, ULONG points, ULONG *data)
{
  // local variables
  AwgHrWaveform *wave;
  USHORT        *dac_data;
  ULONG         i;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrLoadData(slot=%d, pin=%d, waveform=%s, points=%ld)", slot, pin, waveform, points);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrLoadData(slot, AWGHR_CHAN_1, waveform, points, data) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrLoadData(slot, AWGHR_CHAN_2, waveform, points, data);
  }

  // check waveform
  if (!waveform)
    return AwgHrError ("AwgHrLoadData", "Null Waveform Name");

  // check number of points
  if (points == 0 || points > AWGHR_MEM_SIZE)
    return AwgHrError ("AwgHrLoadData", "Invalid Number of Points (%d)", points);

  // check data
  if (!data)
    return AwgHrError ("AwgHrLoadData", "Null Data Array");

  // stop waveform
  if (STISTATUS_OK != AwgHrStop (slot, pin))
    return STISTATUS_ERROR;

  // create waveform
  if (!(wave = WaveformCreate(slot, pin, waveform, points)))
    return AwgHrError ("AwgHrLoadData", "Out of Memory");

  // alloc memory for data conversion
  if (!(dac_data = (USHORT *) malloc(points * 2 * sizeof (USHORT))))
  {
    WaveformDelete(slot, pin, waveform);
    return AwgHrError("AwgHrLoadData", "Out of Memory");
  }

  // convert 32 bit data to 16 bit
  for (i = 0 ; i < points ; i++)
  {
    dac_data[i*2] = (USHORT)((data[i] >> 8) & 0x0000FFFF);
    dac_data[i*2+1] = (USHORT)(data[i] & 0x000000FF);
  }

  // load data
  if (STISTATUS_OK != DspHrLoadData (slot, pin, wave->address, points * 2,  dac_data))
  {
    WaveformDelete(slot, pin, waveform);
    if ( dac_data )
		free (dac_data);
    return STISTATUS_ERROR;
  }

  // free memory
  if ( dac_data )
	  free (dac_data);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrLoadMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrLoadMarker (UINT slot, UINT pin, DSPHR_MARKERTYPE marker, const char *pattern, ULONG points,
                           USHORT *data)
{
  // local variables
  AwgHrWaveform *patt;
  USHORT        *marker_data;
  ULONG         i;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrLoadMarker(slot=%d, pin=%d, marker=%d, pattern=%s, points=%ld)", slot, pin, marker, pattern,
        points);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrLoadMarker(slot, AWGHR_CHAN_1, marker, pattern, points, data) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrLoadMarker(slot, AWGHR_CHAN_2, marker, pattern, points, data);
  }

  // check marker
  if ((DSPHR_MARKER_1 != marker) && (DSPHR_MARKER_2 != marker) && (DSPHR_MARKER_BOTH != marker))
    return AwgHrError ("AwgHrLoadMarker", "Invalid Marker Type (%d)", marker);

  // check pattern name
  if (!pattern)
    return AwgHrError ("AwgHrLoadMarker", "Null Pattern Name");

  // check number of points
  if ((0 == points) || (AWGHR_MEM_SIZE <= points))
    return AwgHrError ("AwgHrLoadMarker", "Invalid Number of Points (%d)", points);

  // check data array
  if (!data)
    return AwgHrError ("AwgHrLoadMarker", "Null Data Array");

  // stop waveform
  if (STISTATUS_OK != AwgHrStop (slot, pin))
    return STISTATUS_ERROR;

  // create pattern
  if (!(patt = WaveformCreate(slot, pin, pattern, points)))
    return AwgHrError ("AwgHrLoadMarker", "Out of Memory");

  // alloc memory for data conversion
  if (!(marker_data = (USHORT *) malloc(points * 2 * sizeof (USHORT))))
  {
    WaveformDelete(slot, pin, pattern);
    return AwgHrError("AwgHrLoadMarker", "Out of Memory");
  }

  // convert marker data to use 2 words 
  for (i = 0 ; i < points ; i++)
  {
    marker_data[i*2] = 0;
    marker_data[i*2+1] = data[i];
  }

  // load marker data
  if (STISTATUS_OK != DspHrLoadData(slot, pin, patt->address, points * 2, marker_data, marker))
  {
    WaveformDelete(slot, pin, pattern);
    if ( marker_data )
		free (marker_data);
    return STISTATUS_ERROR;
  }

  // free memory
  if ( marker_data )
	  free (marker_data);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrLoadWaveform
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrLoadWaveform(UINT slot, UINT pin, const char *waveform, ULONG points, double *data, float maxvolt)
{
  // local variables
  AwgHrWaveform *wave;
  USHORT        *dac_data;
  ULONG         digital_value, i;
  float         range, maxvalue, minvalue;
  bool          maxvolt_input;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrLoadWaveform(slot=%d, pin=%d, waveform=%s, points=%ld, maxvolt=%f)", slot, pin, waveform,
        points, maxvolt);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrLoadWaveform(slot, AWGHR_CHAN_1, waveform, points, data, maxvolt) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrLoadWaveform(slot, AWGHR_CHAN_2, waveform, points, data, maxvolt);
  }

  // check waveform name
  if (!waveform)
    return AwgHrError ("AwgHrLoadWaveform", "Null Waveform Name");

  // check number of points
  if (points == 0 || points > AWGHR_MEM_SIZE)
    return AwgHrError ("AwgHrLoadWaveform", "Invalid Number of Points (%d)", points);

  // check data array
  if (!data)
    return AwgHrError ("AwgHrLoadWaveform", "Null Data Array");

  // check maxvolt
  if (maxvolt < 0.0)
    return AwgHrError ("AwgHrLoadWaveform", "Invalid Maxvolt (%f)", maxvolt);

  // stop waveform
  if (STISTATUS_OK != AwgHrStop (slot, pin))
    return STISTATUS_ERROR;

  // check maxvolt input
  maxvolt_input = true;
  if (maxvolt == 0.0)
  {
    // look for maximum and minimum voltages
    maxvalue = -1e6;
    minvalue = 1e6;
    for (i = 0 ; i < points ; i++)
    {
      // look for maximum voltage
      if (data[i] > maxvalue)
        maxvalue = (float)data[i];

      // look for minimum voltage
      if (data[i] < minvalue)
        minvalue = (float)data[i];
    }

    // calculate maxvolt
    maxvolt = (float)(fabs(maxvalue) >= fabs(minvalue) ? fabs(maxvalue) : fabs(minvalue));
  }

  // calculate range
  if (maxvolt <= 0.375)
    range = 0.375;
  else if (maxvolt <= 0.75)
    range = 0.75;
  else if (maxvolt <= 1.5)
    range = 1.5;
  else if (maxvolt <= 3.0)
    range = 3.0;
  else
    range = 6.0;
  
  // clip data to range and get new max and min voltages
  maxvalue = -1e6;
  minvalue = 1e6;
  for (i = 0 ; i < points ; i++)
  {
    // clip data to range
    data[i] = (data[i] > range ? range : (data[i] < -range ? -range : data[i]));

    // look for maximum voltage
    if (data[i] > maxvalue)
      maxvalue = (float)data[i];

    // look for minimum voltage
    if (data[i] < minvalue)
      minvalue = (float)data[i];
  }

  // create waveform
  if (!(wave = WaveformCreate(slot, pin, waveform, points, maxvolt_input, range, maxvalue, minvalue)))
    return AwgHrError ("AwgHrLoadWaveform", "Out of Memory");

  // alloc memory for data conversion
  if (!(dac_data = (USHORT *) malloc (points * 2 * sizeof (USHORT))))
  {
    WaveformDelete (slot, pin, waveform);
    return AwgHrError("AwgHrLoadWaveform", "Out of Memory");
  }

  // convert data
  for (i = 0 ; i < points ; i++)
  {
    // convert to 32bit word
    digital_value  = (ULONG)(data[i] * AWGHR_GAIN(range) * AWGHR_SOURCE_DAC_FACTOR);
    // split 32bit value into 2 16bit values
    dac_data[i*2] = (USHORT)((digital_value >> 8) & 0x0000FFFF);
    dac_data[i*2+1] = (USHORT)(digital_value & 0x000000FF);
  }

  // load data
  if (STISTATUS_OK != DspHrLoadData (slot, pin, wave->address, points * 2, dac_data))
  {
    WaveformDelete (slot, pin, waveform);
    if ( dac_data )
		free (dac_data);
    return STISTATUS_ERROR;
  }

  // free waveform
  if ( dac_data )
	  free (dac_data);

  return STISTATUS_OK;
}

static char* syncSlaveMode[4] = 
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
    connection.channelType = TH_SLOT_AWGHR;
    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = mode;

    if (pinNumber > 0)
        snprintf (connection.pinName, PIN_NAME_LENGTH, "AWGHR%d, %s", pinNumber, syncSlaveMode[mode]);
    else
        connection.pinName[0] = '\0';

    if (mode == 0)
        SbaRemoveSyncBusConnection (slot, line, connection);
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

//---------------------------------------------------------------------------------------------------------------------
// AwgHrSelectClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSelectClock(UINT slot, UINT pin, DSPHR_CLOCKSELECT clock)
{
  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSelectClock(slot=%d, pin=%d, clock=%d)", slot, pin, clock);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrSelectClock(slot, AWGHR_CHAN_1, clock) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrSelectClock(slot, AWGHR_CHAN_2, clock);
  }

  // check clock
  if ((clock < DSPHR_CLOCK_A) || (clock > DSPHR_CLOCK_SYNC_8) || ((clock > DSPHR_CLOCK_B) && (clock < DSPHR_CLOCK_SYNC_1)))
    return AwgHrError ("AwgHrSelectClock", "Invalid Clock Mode (%d)", clock);

  // select clock
  SetReg (slot, DSPHR_CLK_SEL(pin), clock);

  // store information
  AwgHrBoard(slot)->ShadowClock(pin, clock);
  if (clock >= DSPHR_CLOCK_SYNC_1 && clock <= DSPHR_CLOCK_SYNC_8)
      SyncBusConnection (slot, pin, 3, (SYNCBUS_LINE) (clock - DSPHR_CLOCK_SYNC_1));
  else
      SyncBusConnection (slot, pin, 0, SYNCBUS_LINE_1);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetClock (UINT slot, DSPHR_DDSTYPE dds, double frequency)
{
  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSetClock(slot=%d, dds=%d, frequency=%lf)", slot, dds, frequency);

  // check slot
  if (!ValidAwgHrSlot (slot))
    return STISTATUS_ERROR;

  // check clock
  if ((dds != DSPHR_DDS_A) && (dds != DSPHR_DDS_B))
    return AwgHrError ("AwgHrSetClock", "Invalid DDS (%d)", dds);

  // check frequency
  if ((frequency <= 0.0) || (frequency > AWGHR_MAX_FREQUENCY))
    return AwgHrError ("AwgHrSetClock", "Invalid Frequency Value (%lfHz)", frequency);

  // set clock
  DspHrSetClock (slot, dds, frequency * AWGHR_CLOCK_FACTOR);

  // store information
  AwgHrBoard(slot)->ShadowFrequency(dds, frequency);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetDCOutput
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetDCOutput(UINT slot, UINT pin, double value)
{
  // local variables
  AWGHR_RANGETYPE range;
  AwgHrCalFactors cal;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSetDCOutput(slot=%d, pin=%d, value=%lf)", slot, pin, value);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrSetDCOutput(slot, AWGHR_CHAN_1, value) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrSetDCOutput(slot, AWGHR_CHAN_2, value);
  }

  // check value
  if (value < -AWGHR_SOURCE_DAC_LIMIT || value > AWGHR_SOURCE_DAC_LIMIT)
    return AwgHrError ("AwgHrSetDCOutput", "Invalid Force Value (%lfV)", value);

  // stop measure
  if (STISTATUS_OK != AwgHrStop (slot, pin))
    return STISTATUS_ERROR;

  // set offset to 0V
  if (STISTATUS_OK != AwgHrSetOffset (slot, pin, 0.0))
    return STISTATUS_ERROR;

  // calculate range bit
  if (fabs(value) <= 0.375)
    range = AWGHR_RANGE_0_375V;
  else if (fabs(value) <= 0.75)
    range = AWGHR_RANGE_0_75V;
  else if (fabs(value) <= 1.5)
    range = AWGHR_RANGE_1_5V;
  else if (fabs(value) <= 3.0)
    range = AWGHR_RANGE_3V;
  else
    range = AWGHR_RANGE_6V;

  // program the range
  SetReg (slot, AWGHR_RELAYS(pin), (GetReg (slot, AWGHR_RELAYS(pin)) & AWGHR_ATTEN_MASK) | 
          (1 << ((AWGHR_ATTEN_SHIFT + 4) - range)));

  // store range information
  AwgHrBoard(slot)->ShadowRange(pin, range);
  AwgHrBoard(slot)->ShadowDCOutput(pin, static_cast<float>(value));
  AwgHrBoard(slot)->ShadowDCOutputRelay(pin, true);

  // adjust value for range
  value *= (double)(1 << range);

  // get calibration factors
  AwgHrGetCalibration(slot, pin, &cal);

  // apply cal factors
  value = (value - cal.source_offset) / cal.source_gain;

  // set gain to 1.0
  AwgHrBoard(slot)->ShadowGain(pin, 1.0f);

  // clear adder and multiplier
  SetReg (slot, AWGHR_ADD(pin), 0x0000);
  SetReg (slot, AWGHR_MULT(pin), 0x8000);

  // force the value
  SetReg (slot, AWGHR_FORCE_L(pin), (USHORT)((ULONG)(value * AWGHR_SOURCE_DAC_FACTOR) & 0x0000FF));
  SetReg (slot, AWGHR_FORCE_H(pin), (USHORT)(((ULONG)(value * AWGHR_SOURCE_DAC_FACTOR) >> 8) & 0x00FFFF));
  SetReg (slot, AWGHR_FORCE(pin), 0x0000);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetDutClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetDutClock(UINT slot, DSPHR_PCLOCKMODE mode, double frequency)
{
  // debug information
  LTX_DEBUG("AWGHR:   AwgSetDutClock(slot=%d, mode=%d, frequency=%lf)", slot, mode, frequency);

  // check slot
  if (!ValidAwgHrSlot (slot))
    return STISTATUS_ERROR;

  // check mode
  if ((DSPHR_PCLOCK_SINE != mode) && (DSPHR_PCLOCK_SQUARE != mode) && (DSPHR_PCLOCK_OFF != mode))
    return AwgHrError ("AwgHrSetDutClock", "Invalid PClock Mode (%d)", mode);

  // check frequency
  if ((frequency <= 0.0) || (frequency > 25e6))
    return AwgHrError ("AwgHrSetDutClock", "Frequency Value (%lfHz)", frequency);

  // set dut clock
  DspHrSetDutClock (slot, mode, frequency);

  // store information
  AwgHrBoard(slot)->ShadowMode(mode);
  AwgHrBoard(slot)->ShadowFrequency(DSPHR_DDS_P, frequency);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetFilter
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetFilter(UINT slot, UINT pin, AWGHR_FILTERTYPE filter)
{
  // local variables
  USHORT bit;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSetFilter(slot=%d, pin=%d, filter=%d)", slot, pin, filter);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrSetFilter(slot, AWGHR_CHAN_1, filter) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrSetFilter(slot, AWGHR_CHAN_2, filter);
  }

  // check filter type
  if (AWGHR_FILTERTYPE_MAX <= filter)
    return AwgHrError ("AwgHrSetFilter", "Invalid Filter Type (%d)", filter);

  // define filter bit
  switch (filter)
  {
    case AWGHR_FILTER_RECONSTRUCTION:  bit = AWGHR_FLTR_RECONSTRUCTION;  break;
    case AWGHR_FILTER_NOISE_REDUCTION: bit = AWGHR_FLTR_NOISE_REDUCTION; break;                
    case AWGHR_FILTER_BANDPASS:        bit = AWGHR_FLTR_BANDPASS;        break;
    case AWGHR_FILTER_BYPASS:          bit = AWGHR_FLTR_BYPASS;          break;
  }

  // set filter bit
  SetReg (slot, AWGHR_RELAYS(pin), (GetReg (slot, AWGHR_RELAYS(pin)) & AWGHR_FILTER_MASK) | bit);

  // store information
  AwgHrBoard(slot)->ShadowFilter(pin, filter);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetGain
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetGain(UINT slot, UINT pin, float gain)
{
  // local variables
  AwgHrWaveform  *wave;
  AwgHrCalFactors cal;
  float           cal_gain, max_gain;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSetGain(slot=%d, pin=%d, gain=%f)", slot, pin, gain);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrSetGain(slot, AWGHR_CHAN_1, gain) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrSetGain(slot, AWGHR_CHAN_2, gain);
  }

  // check gain
  if ((gain < 0.0) || (gain > AWGHR_MAX_GAIN))
    return AwgHrError ("AwgHrSetGain", "Invalid Gain Value (%f)", gain);
  
  // check if it is running
  if (AwgHrBoard(slot)->GetRunning(pin))
  {
    // get calibration factors
    AwgHrGetCalibration(slot, pin , &cal);

    // get running waveform information
	int waveNum = -1;
    if (!(wave = WaveformGet(slot, pin, AwgHrBoard(slot)->GetWaveform(pin),waveNum)))
      return AwgHrError ("AwgHrSetGain", "Undefined Waveform (%s)", AwgHrBoard(slot)->GetWaveform(pin));

    // calculate max gain
    if (fabs(wave->maxvalue) == 0.0 && fabs(wave->minvalue) == 0.0)
      max_gain = AWGHR_MAX_GAIN;
    else
      max_gain = (float)(wave->range / (fabs(wave->maxvalue) >= fabs(wave->minvalue) ? fabs(wave->maxvalue) :
                 fabs(wave->minvalue)));

    // check gain for overange 
    if (gain > max_gain)
    {
      gain = max_gain;
      AwgHrError("AwgHrSetGain", "Gain Overange (set to %f)", wave->range / wave->maxvalue);
    }

    // calculate calibrated gain
    cal_gain = gain / (float)cal.source_gain;

    // debug information
    LTX_DEBUG("AWGHR:     [gain=%f, calibrated gain=%f maximum gain=%f]", gain, cal_gain, max_gain);
  }
  else
    cal_gain = gain;

  // write to multiplier
  SetReg (slot, AWGHR_MULT(pin), (USHORT)(cal_gain * 0x8000));

  // store information
  AwgHrBoard(slot)->ShadowGain(pin, gain);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetMarker(UINT slot, UINT pin, DSPHR_MARKERTYPE marker, const char *pattern, USHORT data)
{
  // local variables
  AwgHrWaveform *wave = NULL;
  USHORT        *marker_data = NULL;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSetMarker(slot=%d, pin=%d, marker=%d, pattern=%s)", slot, pin, marker, pattern);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrSetMarker(slot, AWGHR_CHAN_1, marker, pattern, data) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrSetMarker(slot, AWGHR_CHAN_2, marker, pattern, data);
  }

  // check marker
  if ((DSPHR_MARKER_1 != marker) && (DSPHR_MARKER_2 != marker) && (DSPHR_MARKER_BOTH != marker))
    return AwgHrError ("AwgHrSetMarker", "Invalid Marker Type (%d)", marker);

  // check pattern name
  if (!pattern)
    return AwgHrError ("AwgHrSetMarker", "Null Pattern Name");

  // check data
  if (data != 0 && data != 1)
    return AwgHrError ("AwgHrSetMarker", "Invalid Data (%d)", data);

  // get pattern
  int waveNum = -1;
  wave = WaveformGet(slot, pin, pattern, waveNum);
  if ( NULL == wave )
    return AwgHrError ("AwgHrSetMarker", "Undefined Pattern (%s)", pattern);

  if ( data )
  {
	  AwgHrBoard(slot)->ShadowMarkerPatternNum(pin, waveNum);
	  AwgHrBoard(slot)->ShadowMarkerSelect(pin, marker);
  }
  else
  {
	  AwgHrBoard(slot)->ShadowMarkerPatternNum(pin, -1);
	  AwgHrBoard(slot)->ShadowMarkerSelect(pin, DSPHR_MARKER_NONE);
  }

  // alloc memory for data conversion
  marker_data = (USHORT *) malloc (wave->points * 2 * sizeof (USHORT));
  if ( NULL == marker_data )
    return AwgHrError("AwgHrSetMarker", "Out of Memory");

  // prepare marker data
  ULONG idx;
  for (idx = 0 ; idx < wave->points; idx++)
  {
    marker_data[idx*2] = 0;
    marker_data[idx*2+1] = (marker == DSPHR_MARKER_BOTH ? 0x3 : (marker == DSPHR_MARKER_1 ? 0x1 : 0x2));
  }

  // set marker data
  if (STISTATUS_OK != DspHrLoadData(slot, pin, wave->address, wave->points * 2, marker_data, marker))
  {
    if ( marker_data )
		free (marker_data);
    return STISTATUS_ERROR;
  }

  // free memory
  if ( marker_data )
	  free (marker_data);


  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetOffset
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetOffset(UINT slot, UINT pin, float offset)
{
  // local variables
  AwgHrCalFactors cal;
  AwgHrWaveform  *wave;
  float           cal_offset;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSetOffset(slot=%d, pin=%d, offset=%f)", slot, pin, offset);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrSetOffset(slot, AWGHR_CHAN_1, offset) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrSetOffset(slot, AWGHR_CHAN_2, offset);
  }

  // check offset
  if (offset > AWGHR_OFFSET_DAC_LIMIT || offset < -AWGHR_OFFSET_DAC_LIMIT)
    return AwgHrError ("AwgHrSetOffset", "Invalid Offset Value (%fV)", offset);

  // get calibration factors
  AwgHrGetCalibration(slot, pin, &cal);

  // calculate calibrated offset
  cal_offset = (offset - (float)cal.offset_offset) / (float)cal.offset_gain;

  // debug information
  LTX_DEBUG("AWGHR:     [calibrated offset=%10.7f]", cal_offset);

  // check if it is running
  if (AwgHrBoard(slot)->GetRunning(pin))
  {
    // get running waveform information
	int waveNum = -1;
    if (!(wave = WaveformGet(slot, pin, AwgHrBoard(slot)->GetWaveform(pin),waveNum)))
      return AwgHrError ("AwgHrSetOffset", "Undefined Waveform (%s)", AwgHrBoard(slot)->GetWaveform(pin));

    // check offset for +6/-6V limit
    if (((wave->maxvalue + cal_offset) > 6.0) || ((wave->minvalue + cal_offset) < -6.0))
      AwgHrError("AwgHrSetOffset", "Output over +6V/-6V limit");
  }

  // set offset
  SetReg (slot, AWGHR_OFFSET(pin), (USHORT)((cal_offset + AWGHR_OFFSET_DAC_FS) * AWGHR_OFFSET_DAC_FACTOR));

  // store information
  AwgHrBoard(slot)->ShadowOffset(pin, offset);

  return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// AwgHrStart
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrStart(UINT slot, UINT pin, const char *waveform, DSPHR_TRIGGERSRC trigger, USHORT loop, bool sync)
{
  // local variables
  AWGHR_RANGETYPE range;
  AwgHrCalFactors cal;
  AwgHrWaveform  *wave;
  USHORT          bit, mask;
  float           gain, max_gain;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrStart(slot=%d, pin=%d, waveform=%s, trigger=%d, loop=%d, sync=%d)", slot, pin, waveform,
        trigger, loop, sync);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    // channel 2 first with sync
    if (AwgHrStart(slot, AWGHR_CHAN_2, waveform, trigger, loop, true) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrStart(slot, AWGHR_CHAN_1, waveform, trigger, loop, false);
  }

  // check waveform name
  if (!waveform)
    return AwgHrError ("AwgHrLoadWaveform", "Null Waveform Name");

  // check trigger
  if ((trigger < DSPHR_TRIGGER_CPU) || (trigger > DSPHR_TRIGGER_SW))
    return AwgHrError ("AwgHrStart", "Invalid Trigger (%d)", trigger);

  // get waveform info
  int waveNum = -1;
  if (!(wave = WaveformGet(slot, pin, waveform,waveNum)))
    return AwgHrError ("AwgHrStart", "Undefined Waveform (%s)", waveform);
  AwgHrBoard(slot)->ShadowWaveformNum(pin, waveNum);

  // calculate range bit
  if (wave->range <= 0.375)
    range = AWGHR_RANGE_0_375V;
  else if (wave->range <= 0.75)
    range = AWGHR_RANGE_0_75V;
  else if (wave->range <= 1.5)
    range = AWGHR_RANGE_1_5V;
  else if (wave->range <= 3.0)
    range = AWGHR_RANGE_3V;
  else
    range = AWGHR_RANGE_6V;

  // program the range
  SetReg (slot, AWGHR_RELAYS(pin), (GetReg (slot, AWGHR_RELAYS(pin)) & AWGHR_ATTEN_MASK) | 
          (1 << ((AWGHR_ATTEN_SHIFT + 4) - range)));

  // store information
  AwgHrBoard(slot)->ShadowRange(pin, range);

  // debug information
  LTX_DEBUG("AWGHR:     [range=%f]", wave->range);

  // get current gain
  gain = AwgHrBoard(slot)->GetGain(pin);

  // calculate max gain
  if (fabs(wave->maxvalue) == 0.0 && fabs(wave->minvalue) == 0.0)
    max_gain = AWGHR_MAX_GAIN;
  else
    max_gain = (float)(wave->range / (fabs(wave->maxvalue) >= fabs(wave->minvalue) ? fabs(wave->maxvalue) :
               fabs(wave->minvalue)));

  // check if current gain exceeds max gain
  if (gain > max_gain)
  {
    // adjust gain
    gain = max_gain;

    // show warning
    AwgHrError("AwgHrStart", "Gain Overange (set to %f)", wave->range / wave->maxvalue);

    // store new gain
    AwgHrBoard(slot)->ShadowGain(pin, gain);
  }

  // debug information
  LTX_DEBUG("AWGHR:     [gain=%f max gain=%f]", gain, max_gain);

  // get calibration factors
  AwgHrGetCalibration(slot, pin , &cal);

  // calibrate the Source DAC (offset)
  SetReg (slot, AWGHR_ADD(pin), (USHORT)(-cal.source_offset * AWGHR_ADD_FACTOR));

  // calibrate the Source DAC (gain)
  SetReg (slot, AWGHR_MULT(pin), (USHORT)(gain / cal.source_gain * (float)0x8000));

  // program address
  SetReg (slot, AWGHR_ADDR_L(pin), (USHORT)(wave->address & 0x00FFFF));
  SetReg (slot, AWGHR_ADDR_H(pin), (USHORT)((wave->address >> 16) & 0x00FFFF));

  // program length
  SetReg (slot, AWGHR_LEN_L(pin), (USHORT)((wave->points-1) & 0x00FFFF));
  SetReg (slot, AWGHR_LEN_H(pin), (USHORT)(((wave->points-1)>>16) & 0x00FFFF));

  // define trigger bit
  if (DSPHR_TRIGGER_SW == trigger)
    bit = 0;
  else if (DSPHR_TRIGGER_CPU == trigger)
    bit = AWGHR_CPU_TRIGGER;
  else if ((DSPHR_TRIGGER_SYNC_1 <= trigger) && (DSPHR_TRIGGER_SYNC_8 >= trigger))
    bit = ((trigger - DSPHR_TRIGGER_SYNC_1) << AWGHR_SYNCBUS_TRIGGER_SHIFT) | AWGHR_SYNCBUS_TRIGGER_ENABLE;

  // define loop condition
  if (loop)
  {
    SetReg (slot, AWGHR_LOOP(pin), (loop-1) & 0xFFFF);
    bit |= AWGHR_LOOP_COUNT_ENABLE;  
  }

  // define dual channel bit
  if (sync)
    bit |= AWGHR_EXT_SYNC_ENABLE;

  // start measure
  bit |= AWGHR_IMMED_TRIGGER_MODE;
  mask = AWGHR_LOOP_COUNT_ENABLE | AWGHR_SYNCBUS_TRIGGER_MASK | AWGHR_STOP_TRIGGER_MODE |
         AWGHR_IMMED_TRIGGER_MODE | AWGHR_SYNCBUS_TRIGGER_ENABLE | AWGHR_EXT_SYNC_ENABLE;
  SetReg (slot, AWGHR_CTRL(pin), (GetReg (slot, AWGHR_CTRL(pin)) & (~mask)) | bit);

  // store information
  AwgHrBoard(slot)->ShadowRange(pin, range);
  if (trigger == DSPHR_TRIGGER_CPU)
    AwgHrBoard(slot)->ShadowRunning(pin, true);
  AwgHrBoard(slot)->ShadowWaveform(pin, (char *)waveform);
  AwgHrBoard(slot)->ShadowPoints(pin, wave->points);
  AwgHrBoard(slot)->ShadowLoop(pin, loop);
  AwgHrBoard(slot)->ShadowTrigger(pin, trigger);
  if (trigger >= DSPHR_TRIGGER_SYNC_1 && trigger <= DSPHR_TRIGGER_SYNC_8)
      SyncBusConnection (slot, pin, 2, (SYNCBUS_LINE) (trigger - DSPHR_TRIGGER_SYNC_1));
  else
      SyncBusConnection (slot, pin, 0, SYNCBUS_LINE_1);
  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrStop
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrStop(UINT slot, UINT pin)
{
  // debug information
  LTX_DEBUG("AWGHR:   AwgHrStop(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrStop(slot, AWGHR_CHAN_1) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrStop(slot, AWGHR_CHAN_2);
  }

  // stop waveform
  SetReg (slot, AWGHR_CTRL(pin), GetReg (slot, AWGHR_CTRL(pin)) | 
          (AWGHR_IMMED_TRIGGER_MODE | AWGHR_STOP_TRIGGER_MODE | AWGHR_CPU_TRIGGER));

  // store information
  AwgHrBoard(slot)->ShadowRunning(pin, false);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrTrigger
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrTrigger(UINT slot, UINT pin)
{
  // local variables
  USHORT  mask;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrTrigger(slot=%d, pin=%d)", slot, pin);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel (trigger only channel 1)
  if (pin == AWGHR_DUAL_CHAN)
    return AwgHrTrigger(slot, AWGHR_CHAN_1);

  // set trigger bits
  mask = AWGHR_SYNCBUS_TRIGGER_MASK | AWGHR_CPU_TRIGGER | AWGHR_SYNCBUS_TRIGGER_ENABLE | AWGHR_EXT_SYNC_ENABLE;
  SetReg (slot, AWGHR_CTRL(pin), (GetReg (slot, AWGHR_CTRL(pin)) & (~mask)) | AWGHR_CPU_TRIGGER);

  // store information
  AwgHrBoard(slot)->ShadowRunning(pin, true);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrUnloadWaveform
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrUnloadWaveform (UINT slot, UINT pin, const char *waveform)
{
  // debug information
  LTX_DEBUG("AWGHR:   AwgHrUnloadWaveform(slot=%d, pin=%d, waveform=%s)", slot, pin, waveform);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrUnloadWaveform(slot, AWGHR_CHAN_1, waveform) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrUnloadWaveform(slot, AWGHR_CHAN_2, waveform);
  }

  // check waveform
  if ( waveform )
    WaveformDelete(slot, pin, waveform);
  else
    WaveformDeleteAll(slot, pin);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrWait
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrWait(UINT slot, UINT pin, float timeout)
{
  // local variables
  STISTATUS     status;
  double        timeF1, timeE;
  bool          awgDone;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrWait(slot=%d, pin=%d, timeout=%f)", slot, pin, timeout);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if ((status = AwgHrWait(slot, AWGHR_CHAN_1, timeout)) != STISTATUS_OK)
      return status;
    return AwgHrWait(slot, AWGHR_CHAN_2, timeout);
  }

  // wait for measure finish

  timeF1 = GetSystemTimeInSeconds();
  timeE = 0;
  awgDone = false;
  while (!awgDone && (timeE < timeout))
  {
    if (GetReg (slot, AWGHR_STATUS(pin)) & AWGHR_RUNNING)
    {
      timeE = GetSystemTimeInSeconds() - timeF1;
    }
    else
    {
      awgDone = true;
    }
  }

  // test timeout
  if (!awgDone)
    return STISTATUS_WARNING;

  return STISTATUS_OK;
}




//---�-----------------------------------------------------------------------------------------------------------------
// CALIBRATION CALLS
//---�-----------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetOffsetGain
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetOffsetGain (UINT slot, UINT pin, UINT connection, double gain)
{
  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSetOffsetGain(slot=%d, pin=%d, connection=%d, gain=%lf)", slot, pin, connection, gain);

  // check slot and pin (no dual)
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check for calibration handle
  if (!AwgHrBoard(slot)->GetCalibration())
    return AwgHrError("AwgHrSetOffsetGain", "Invalid Calibration Handle");

  // set calibration factor
  AwgHrBoard(slot)->GetCalibration()->SetOffsetGain (pin, connection, gain);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetOffsetOffset
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetOffsetOffset (UINT slot, UINT pin, UINT connection, double offset)
{
  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSetOffsetOffset(slot=%d, pin=%d, connection=%d, offset=%lf)", slot, pin, connection, offset);

  // check slot and pin (no dual)
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check for calibration handle
  if (!AwgHrBoard(slot)->GetCalibration())
    return AwgHrError("AwgHrSetOffsetOffset", "Invalid Calibration Handle");

  // set calibration factor
  AwgHrBoard(slot)->GetCalibration()->SetOffsetOffset (pin, connection, offset);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetSourceOffset
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetSourceOffset (UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double offset)
{
  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSetSourceOffset(slot=%d, pin=%d, range=%d, filter=%d, connection=%d, offset=%lf)", slot, pin,
        range, filter, connection, offset);

  // check slot and pin (no dual)
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check for calibration handle
  if (!AwgHrBoard(slot)->GetCalibration())
    return AwgHrError("AwgHrSetSourceOffset", "Invalid Calibration Handle");

  // set calibration factor
  AwgHrBoard(slot)->GetCalibration()->SetSourceOffset (pin, range, filter, connection, offset);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetSourceGain
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetSourceGain (UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double gain)
{
  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSetSourceGain(slot=%d, pin=%d, range=%d, filter=%d, connection=%d, gain=%lf)", slot, pin, range,
        filter, connection, gain);

  // check slot and pin (no dual)
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin, false)))
    return STISTATUS_ERROR;

  // check for calibration handle
  if (!AwgHrBoard(slot)->GetCalibration())
    return AwgHrError("AwgHrSetSourceGain", "Invalid Calibration Handle");

  // set calibration factor
  AwgHrBoard(slot)->GetCalibration()->SetSourceGain (pin, range, filter, connection, gain);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrGetCalibration
//---------------------------------------------------------------------------------------------------------------------
void AwgHrGetCalibration(UINT slot, UINT pin, AwgHrCalFactors* cal)
{
  // local variables
  AWGHR_CONNECTIONTYPE  connection=AWGHR_DIFFERENTIAL;
  AWGHR_FILTERTYPE      filter;
  AWGHR_RANGETYPE       range;
  bool                  calibrated_path;

  // debug information
  LTX_DEBUG("AWGHR:   AwgHrGetCalibration(slot=%d, pin=%d)", slot, pin);

  // set nominal calibration factors
  cal->offset_offset = 0.0;
  cal->offset_gain   = 1.0;
  cal->source_offset = 0.0;
  cal->source_gain   = 1.0;

  // check if board is calibrated
  calibrated_path = true;
  if (AwgHrBoard(slot)->GetCalibrated() == CCV_PASSED)
  {
    if (!AwgHrBoard(slot)->GetCalibration())
      AwgHrError("AwgHrGetCalibration", "Invalid Calibration Handle");
    else
    {
      if (!AwgHrBoard(slot)->GetNominal(pin))
      {
        // connection
        switch(AwgHrBoard(slot)->GetConnection(pin))
        {
          case AWGHR_DIFFERENTIAL:
          case AWGHR_AUX_DIFFERENTIAL:
          case AWGHR_CAL_DIFFERENTIAL:         connection = AWGHR_DIFFERENTIAL;         break;
          case AWGHR_SINGLE_ENDED_POS_LOC:
          case AWGHR_AUX_SINGLE_ENDED_POS_LOC:
          case AWGHR_CAL_SINGLE_ENDED_POS_LOC: connection = AWGHR_SINGLE_ENDED_POS_LOC; break;
          case AWGHR_SINGLE_ENDED_POS_REM:
          case AWGHR_AUX_SINGLE_ENDED_POS_REM:
          case AWGHR_CAL_SINGLE_ENDED_POS_REM: connection = AWGHR_SINGLE_ENDED_POS_REM; break;
          case AWGHR_SINGLE_ENDED_NEG:
          case AWGHR_AUX_SINGLE_ENDED_NEG:
          case AWGHR_CAL_SINGLE_ENDED_NEG:     connection = AWGHR_SINGLE_ENDED_NEG;     break;

          default:                             calibrated_path = false;                 break; 
        }

        // range
        range = AwgHrBoard(slot)->GetRange(pin);

        // filter
        filter = AwgHrBoard(slot)->GetFilter(pin);
        if (filter > AWGHR_FILTER_NOISE_REDUCTION)
          calibrated_path = false;

        // debug information
        LTX_DEBUG("AWGHR:     [range=%d filter=%d connection=%d]", (short)range, (short)filter, (short)connection);

        if (calibrated_path)
        {
          // get cal factors
          cal->offset_offset = AwgHrBoard(slot)->GetCalibration()->GetOffsetOffset(pin, connection);
          cal->offset_gain = AwgHrBoard(slot)->GetCalibration()->GetOffsetGain(pin, connection);
          cal->source_offset = AwgHrBoard(slot)->GetCalibration()->GetSourceOffset(pin, range, filter, connection);
          cal->source_gain = AwgHrBoard(slot)->GetCalibration()->GetSourceGain(pin, range, filter, connection);

          // debug information
          LTX_DEBUG("AWGHR:     [offset DAC: offset=%8.5lf gain=%8.5lf]", cal->offset_offset, cal->offset_gain);
          LTX_DEBUG("AWGHR:     [source DAC: offset=%8.5lf gain=%8.5lf]", cal->source_offset, cal->source_gain);
        }
      }
    }
  }
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetNominalCalFactors
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrSetNominalCalFactors(UINT slot, UINT pin, bool nominal)
{
  // debug information
  LTX_DEBUG("AWGHR:   AwgHrSetNominalCalFactors(slot=%d, pin=%d, nominal=%d)", slot, pin, nominal);

  // check slot and pin
  if ((!ValidAwgHrSlot (slot)) || (!ValidAwgHrPin (pin)))
    return STISTATUS_ERROR;

  // check for dual channel
  if (pin == AWGHR_DUAL_CHAN)
  {
    if (AwgHrSetNominalCalFactors(slot, AWGHR_CHAN_1, nominal) != STISTATUS_OK)
      return STISTATUS_ERROR;
    return AwgHrSetNominalCalFactors(slot, AWGHR_CHAN_2, nominal);
  }

  // check for calibration handle
  if (!AwgHrBoard(slot)->GetCalibration())
    return AwgHrError("AwgHrSetNominalCalFactors", "Invalid Calibration Handle");

  // set to nominal/actual factors
  AwgHrBoard(slot)->ShadowNominal(pin, nominal);

  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrBoard
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRBoard* AwgHrBoard (UINT slot)
{
  return(StiAwgHRBoard*) GetTestHeadBoard (slot, TH_SLOT_AWGHR);
}


//---�-----------------------------------------------------------------------------------------------------------------
// LOCAL CALLS
//---�-----------------------------------------------------------------------------------------------------------------
//---�-----------------------------------------------------------------------------------------------------------------
// MEMORY MANAGEMENT CALLS
//---�-----------------------------------------------------------------------------------------------------------------
//---�-----------------------------------------------------------------------------------------------------------------
// WaveformCreate
//---�-----------------------------------------------------------------------------------------------------------------
AwgHrWaveform *WaveformCreate(UINT slot, UINT pin, const char *name, unsigned int points, bool maxvolt, float range,
                              float maxvalue, float minvalue)
{
  // local variables
  AwgHrWaveform *wave, *last_mem;
  unsigned int  start_address, available_points;
  bool          done;

  // debug information
  LTX_DEBUG("AWGHR:     WaveformCreate(slot=%d, pin=%d, name=%s, points=%ld, range=%f, maxvalue=%f, minvalue=%f)",
            slot, pin, name, points, range, maxvalue, minvalue);

  // set done flag
  done = false;

  // first try
  // look for pattern/waveform
  int waveNum = -1;
  if (wave = WaveformGet(slot, pin, name,waveNum))
  {
    // if found
    // check number of points
    if (points <= wave->points)
    {
      // if equal or smaller
      // reuse same space
      done = true;
    }
    else
    {
      // if bigger
      // delete current waveform
      WaveformDelete(slot, pin, name);
    }
  }

  // second try
  // look for empty space for new waveform
  if (!done)
  {
    wave = awghrWaveform[slot][pin-1];
    last_mem = NULL;
    while (wave && !done)
    {
      // check number of points available
      if ((0 == wave->points) && (points <= wave->available_points))
      {
        // if enough space
        // reuse spot
        strcpy(wave->name, name);
        done = true;
      }

      if (!done)
      {
        // if not enough space
        // go to the next waveform
        last_mem = wave;
        wave = wave->next;
      }
    }
  }

  // third try
  // create new waveform
  if (!done)
  {
    start_address = 0x00000;
    available_points = 0x80000;
    if (last_mem)
    {
      start_address = last_mem->address + last_mem->points * 2;
      available_points = last_mem->available_points - last_mem->points;
    }

    if (points > available_points)
      return NULL;

    // create new space for waveform
    if (!(wave = (AwgHrWaveform *) malloc (sizeof (AwgHrWaveform))))
      return NULL;

    // check if it is the first waveform
    if (last_mem)
    {
      // not first
      // create link from last one
      last_mem->available_points = last_mem->points;
      last_mem->next = wave;
    }
    else
    {
      // first one
      // link from global pointer
      awghrWaveform[slot][pin-1] = wave;
    }
    strcpy(wave->name, name);
    wave->address = start_address;
    wave->available_points = available_points;
    wave->next = NULL;
  }

  if (maxvolt)
  {
    // fill waveform info
    wave->points = points;
    wave->maxvolt = maxvolt;
    wave->range = range;
    wave->maxvalue = maxvalue;
    wave->minvalue = minvalue;
  }

  // return waveform
  return wave;

}


//---�-----------------------------------------------------------------------------------------------------------------
// WaveformGet
//---�-----------------------------------------------------------------------------------------------------------------
AwgHrWaveform *WaveformGet(UINT slot, UINT pin, const char *name, int &waveNum )
{
  // local variables
  AwgHrWaveform *wave = awghrWaveform[slot][pin-1];

  // debug information
  LTX_DEBUG("AWGHR:     WaveformGet(slot=%d, pin=%d, name=%s)", slot, pin, name);

  // look each wave module
  waveNum = -1;
  while (wave)
  {
    // check name
    if (!strcmp(name, wave->name))
    {
      // debug information
      LTX_DEBUG("AWGHR:       [waveform=%s address=0x%X points=%ld range=%f maxvalue=%f minvalue=%f]", wave->name,
            wave->address, wave->points, wave->range, wave->maxvalue, wave->minvalue);
	  waveNum++;
      // if same
      // return pointer
      return wave;
    }

    // go to next
    wave = wave->next;
	waveNum++;
  }

  // if not found
  // return error
  return NULL;
}


//---�-----------------------------------------------------------------------------------------------------------------
// WaveformDeleteAll
//---�-----------------------------------------------------------------------------------------------------------------
void WaveformDeleteAll(UINT slot, UINT pin)
{
  // local variables
  AwgHrWaveform *wave, *next_wave;

  // debug information
  LTX_DEBUG("AWGHR:     WaveformDeleteAll(slot=%d, pin=%d)", slot, pin);

  // loop all waveforms/patterns
  wave = awghrWaveform[slot][pin-1];
  next_wave = NULL;
  while (wave)
  {
    // save pointer to next
    next_wave = wave->next;

	//	clear out memory 
	memset( wave, 0, sizeof( AwgHrWaveform ) );

    // free memory
    free(wave);

    // go to next
    wave = next_wave;
  }

  AwgHrBoard( slot )->ShadowWaveformNum( pin, -1 );
  AwgHrBoard( slot )->ShadowMarkerPatternNum( pin, -1 );

  // update main pointer
  awghrWaveform[slot][pin-1] = NULL;
}


//---�-----------------------------------------------------------------------------------------------------------------
// WaveformDelete
//---�-----------------------------------------------------------------------------------------------------------------
void WaveformDelete(UINT slot, UINT pin, const char *name)
{
  // local variables
  AwgHrWaveform *wave, *last_mem;

  // debug information
  LTX_DEBUG("AWGHR:     WaveformDelete(slot=%d, pin=%d, name=%s)", slot, pin, name);

  last_mem = NULL;

  // look for wave module
  int waveNum = -1;
  if (wave = WaveformGet(slot, pin, name, waveNum))
  {
    // if found
    // clean info
    strcpy(wave->name, "");
    wave->points = 0;
	if ( waveNum == AwgHrBoard( slot )->GetWaveformNum( pin ) )
	{
		AwgHrBoard( slot )->ShadowWaveformNum( pin, -1 );
	}
	if ( waveNum == AwgHrBoard( slot )->GetMarkerPatternNum( pin ) )
	{
		AwgHrBoard( slot )->ShadowMarkerPatternNum( pin, -1 );
	}

    // optimize memory
    /*wave = awghrWaveform[slot][pin-1];   
    while (wave)
    {
      if (0 == wave->points)
      {
        if (wave->next)
        {
          if (0 == (wave->next)->points)
          {
            wave->available_points += (wave->next)->available_points;
            wave->next = (wave->next)->next;
            free(wave->next);
          }
          else
          {
            last_mem = wave;
            wave = wave->next;
          }
        }
        else
        {
          if (last_mem)
            last_mem->next = NULL;
          else
            awghrWaveform[slot][pin-1] = NULL;
          free(wave);
          wave = NULL;
        }
      }
      else
      {
        last_mem = wave;
        wave = wave->next;
      }
    }*/
  }
}


//---�-----------------------------------------------------------------------------------------------------------------
// WaveformCount
//---�-----------------------------------------------------------------------------------------------------------------
short WaveformCount(UINT slot, UINT pin)
{
  // local variables
  AwgHrWaveform *wave;
  short         count;

  // debug information
  LTX_DEBUG("AWGHR:     WaveformCount(slot=%d, pin=%d)", slot, pin);

  // loop all waveforms
  count = 0;
  wave = awghrWaveform[slot][pin-1];
  while (wave)
  {
    // increment only if non-empty
	if ( wave->points > 0 ) count++;

    // go to next
    wave = wave->next;
  }

  // return number of waveforms
  return count;
}

//
//---�-----------------------------------------------------------------------------------------------------------------
//---�-----------------------------------------------------------------------------------------------------------------
//
static const AwgHRChannelState& GetChannelHsState (UINT slot, UINT pin)
{
    StiAwgHRBoard* board = AwgHrBoard (slot);
    return board->GetShadow().GetChannel(pin - 1);
}

STISTATUS AwgHrGotoStoredState (UINT slot, UINT pin, const AwgHRChannelState& storedState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = AwgHrPinValid (slot, pin);
    if (pin != INVALIDPIN)
    {
		const AwgHRChannelState &hardwareState = GetChannelHsState( slot, pin );

#if 0
	printf( "  =====>>> AwgHrGotoStoredState( slot %d, pin %d, state %p)\n", slot, pin, storedState );
	printf( "\n" );
#if 0
	printf( "        hrdwState.running          %d\n", hardwareState.running);
	printf( "        hrdwState.waveformNum      %d\n", hardwareState.waveformNum );
	printf( "        hrdwState.trigger          %d\n", hardwareState.trigger );
	printf( "        hrdwState.loop             %d\n", hardwareState.loop );
	printf( "        hrdwState.marker           %d\n", hardwareState.marker );
	printf( "  *************************\n" );
	printf( "        hrdwState.markerEna1       %d\n", hardwareState.marker1Enabled );
	printf( "        hrdwState.markerEna2       %d\n", hardwareState.marker2Enabled );
	printf( "        hrdwState.markerPatternNum %d\n", hardwareState.markerPatternNum );
	printf( "        hrdwState.markerSync       %d\n", hardwareState.markerSync );
	printf( "        hrdwState.markerSel        %d\n", hardwareState.markerSelect );
	printf( "  *************************\n" );
#endif
	printf( "        hrdwState.gdtClock         %d\n", hardwareState.gdtClock     );
	printf( "        hrdwState.clock            %d\n", hardwareState.clock     );
	printf( "        hrdwState.sampleRate       %.3g\n", hardwareState.sampleRate );
#if 0
	printf( "        hrdwState.dutClkMode       %d\n", hardwareState.dutClkMode );
	printf( "        hrdwState.dutClkRate       %.3g\n", hardwareState.dutClkRate );
	printf( "\n" );
	printf( "        storState.running          %d\n", storedState.running);
	printf( "        storState.waveformNum      %d\n", storedState.waveformNum );
	printf( "        storState.trigger          %d\n", storedState.trigger );
	printf( "        storState.loop             %d\n", storedState.loop );
	printf( "        storState.marker           %d\n", storedState.marker );
	printf( "  *************************\n" );
	printf( "        storState.markerEna1       %d\n", storedState.marker1Enabled );
	printf( "        storState.markerEna2       %d\n", storedState.marker2Enabled );
	printf( "        storState.markerPatternNum %d\n", storedState.markerPatternNum );
	printf( "        storState.markerSync       %d\n", storedState.markerSync );
	printf( "        storState.markerSel        %d\n", storedState.markerSelect );
	printf( "  *************************\n" );
#endif
	printf( "        storState.gdtClock         %d\n", storedState.gdtClock     );
	printf( "        storState.clock            %d\n", storedState.clock     );
	printf( "        storState.sampleRate       %.3g\n", storedState.sampleRate );
#if 0
	printf( "        storState.dutClkMode       %d\n", storedState.dutClkMode );
	printf( "        storState.dutClkRate       %.3g\n", storedState.dutClkRate );
#endif
	printf( "\n" );
#endif

		if ( storedState.offset != hardwareState.offset )
		{
			AwgHrSetOffset( slot, pin, storedState.offset );
		}

		if ( storedState.gain != hardwareState.gain )
		{
			AwgHrSetGain( slot, pin, storedState.gain );
		}

		if ( storedState.dcOutput != hardwareState.dcOutput )
		{
			AwgHrSetDCOutput( slot, pin, storedState.dcOutput );
		}

		if ( storedState.filter != hardwareState.filter )
		{
			AwgHrSetFilter( slot, pin, storedState.filter );
		}

		if ( (storedState.dutClkMode != hardwareState.dutClkMode) 
			|| (fabs(storedState.dutClkRate - hardwareState.dutClkRate) > 1.0e-9)  )
		{
			AwgHrSetDutClock( slot, storedState.dutClkMode, storedState.dutClkRate );
		}

		if ( storedState.trigger != hardwareState.trigger )
		{
			AwgHrBoard(slot)->ShadowTrigger(pin, storedState.trigger );
		}

		if ( storedState.gdtClock != hardwareState.gdtClock )
		{
			switch ( storedState.gdtClock )
			{
				case DSPHR_GDT_INTERNAL_CLOCK :
					if ( 1 == pin )
					{
						DSPHR_CLOCKSELECT  chanBClk = AwgHrBoard(slot)->GetClock(2);
						double  freqDDSB = AwgHrBoard(slot)->GetFrequency(DSPHR_DDS_B);

						AwgHrSetClock( slot, DSPHR_DDS_A, hardwareState.sampleRate );
						AwgHrSelectClock( slot, pin, DSPHR_CLOCK_A );
						if ( (DSPHR_CLOCK_B == chanBClk) && (fabs(freqDDSB - hardwareState.sampleRate) < 1.0e-6) )
						{
							AwgHrSelectClock( slot, pin + 1, DSPHR_CLOCK_A );
						}
						else if ( DSPHR_CLOCK_A == chanBClk )
						{
							AwgHrSelectClock( slot, pin + 1, DSPHR_CLOCK_A );
						}
					}
					else
					{
						DSPHR_CLOCKSELECT  chanAClk = AwgHrBoard(slot)->GetClock(1);
						double  freqDDSA = AwgHrBoard(slot)->GetFrequency(DSPHR_DDS_A);

						AwgHrSetClock( slot, DSPHR_DDS_B, hardwareState.sampleRate );
						if ( (DSPHR_CLOCK_A == chanAClk) && (fabs(freqDDSA - hardwareState.sampleRate) < 1.0e-6) )
						{
							AwgHrSelectClock( slot, pin, DSPHR_CLOCK_A );
						}
						else
						{
							AwgHrSelectClock( slot, pin, DSPHR_CLOCK_B );
						}
					}
					break;
				case DSPHR_GDT_CLOCK_SYNC_1 :
				case DSPHR_GDT_CLOCK_SYNC_2 :
				case DSPHR_GDT_CLOCK_SYNC_3 :
				case DSPHR_GDT_CLOCK_SYNC_4 :
				case DSPHR_GDT_CLOCK_SYNC_5 :
				case DSPHR_GDT_CLOCK_SYNC_6 :
				case DSPHR_GDT_CLOCK_SYNC_7 :
				case DSPHR_GDT_CLOCK_SYNC_8 :
					AwgHrSelectClock( slot, pin, (DSPHR_CLOCKSELECT)(storedState.gdtClock + 7) );
					break;
			}
		}
		else if ( storedState.sampleRate != hardwareState.sampleRate )
		{
			if ( 1 == pin )
			{
				DSPHR_CLOCKSELECT  chanBClk = AwgHrBoard(slot)->GetClock(2);
				double  freqDDSB = AwgHrBoard(slot)->GetFrequency(DSPHR_DDS_B);

				AwgHrSetClock( slot, DSPHR_DDS_A, storedState.sampleRate );
				AwgHrSelectClock( slot, pin, DSPHR_CLOCK_A );
				if ( (DSPHR_CLOCK_B == chanBClk) && (fabs(freqDDSB - storedState.sampleRate) < 1.0e-6) )
				{
					AwgHrSelectClock( slot, pin + 1, DSPHR_CLOCK_A );
				}
				else if ( DSPHR_CLOCK_A == chanBClk )
				{
					AwgHrSelectClock( slot, pin + 1, DSPHR_CLOCK_A );
				}
			}
			else
			{
				DSPHR_CLOCKSELECT  chanAClk = AwgHrBoard(slot)->GetClock(1);
				double  freqDDSA = AwgHrBoard(slot)->GetFrequency(DSPHR_DDS_A);

				AwgHrSetClock( slot, DSPHR_DDS_B, storedState.sampleRate );
				if ( (DSPHR_CLOCK_A == chanAClk) && (fabs(freqDDSA - storedState.sampleRate) < 1.0e-6) )
				{
					AwgHrSelectClock( slot, pin, DSPHR_CLOCK_A );
				}
				else
				{
					AwgHrSelectClock( slot, pin, DSPHR_CLOCK_B );
				}
			}
		}

		if ( storedState.loop != hardwareState.loop )
		{
			AwgHrBoard(slot)->ShadowLoop(pin, storedState.loop );
		}

		if ( (storedState.marker1Enabled != hardwareState.marker1Enabled)
				|| (storedState.marker2Enabled != hardwareState.marker2Enabled))
		{
			if ( storedState.marker1Enabled )
			{
				if ( storedState.marker2Enabled )
				{
					AwgHrBoard(slot)->ShadowMarker(pin, DSPHR_MARKER_BOTH );
				}
				else
				{
					AwgHrBoard(slot)->ShadowMarker(pin, DSPHR_MARKER_1 );
				}
			}
			else if ( storedState.marker2Enabled )
			{
				AwgHrBoard(slot)->ShadowMarker(pin, DSPHR_MARKER_2 );
			}
			else
			{
				AwgHrBoard(slot)->ShadowMarker(pin, DSPHR_MARKER_NONE );
			}
		}
		for ( int syncLine = 0; syncLine < NUM_SYNCBUS_LINES; syncLine++ )
		{
			//
			//	changes to marker1Sync could possibly affect marker2Sync hardwareState
			//	so save off a copy before making any changes
			//
			BOOL	hwMarker2Sync = hardwareState.marker2Sync[ syncLine ];

			if ( storedState.marker1Sync[ syncLine ] != hardwareState.marker1Sync[ syncLine ] )
			{
				if ( storedState.marker1Sync[ syncLine ] )
				{
					AwgHrConnectMarker( slot, pin, DSPHR_MARKER_1, (SYNCBUS_LINE)syncLine );
				}
			}

			if ( storedState.marker2Sync[ syncLine ] != hwMarker2Sync )
			{
				if ( storedState.marker2Sync[ syncLine ] )
				{
					AwgHrConnectMarker( slot, pin, DSPHR_MARKER_2, (SYNCBUS_LINE)syncLine );
				}
			}
		}

		if ( storedState.waveformNum != hardwareState.waveformNum )
		{
			AwgHrWaveform *wave 	= awghrWaveform[ slot ][ pin - 1 ];  

			int count = 0;
			while (wave)
			{
				if ( count == storedState.waveformNum )
				{
					strcpy( (char *)(storedState.waveform), (char *)(wave->name) );
					AwgHrBoard(slot)->ShadowWaveform(pin, (char *)(storedState.waveform) );
					AwgHrBoard(slot)->ShadowWaveformNum(pin, storedState.waveformNum );
					break;
				}
				wave = wave->next;
				count++;
			}
		}

		if ( storedState.markerPatternNum != hardwareState.markerPatternNum )
		{
			AwgHrWaveform *wave 	= awghrWaveform[ slot ][ pin - 1 ];  

			int count = 0;
			while (wave)
			{
				if ( count == storedState.markerPatternNum )
				{
					strcpy( (char *)(storedState.markerPattern), (char *)(wave->name) );
					AwgHrBoard(slot)->ShadowMarkerPattern(pin, (char *)(storedState.markerPattern) );
					AwgHrBoard(slot)->ShadowMarkerPatternNum(pin, storedState.markerPatternNum );
					break;
				}
				wave = wave->next;
				count++;
			}
		}

		if ( storedState.markerSelect != hardwareState.markerSelect )
		{
			AwgHrBoard(slot)->ShadowMarkerSelect(pin, storedState.markerSelect );
		}

		if ( storedState.connection != hardwareState.connection )
		{
			if ( storedState.connection == AWGHR_CONNECTIONTYPE_MAX )
			{
				AwgHrDisconnect( slot, pin );
			}
			else
			{
				AwgHrConnect( slot, pin, storedState.connection );
			}
		}

    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

static void SetTestState (UINT slot, UINT pin, AwgHRChannelState* testState)
{
    StiAwgHRBoard* board = AwgHrBoard(slot);
    if (board)
        board->ModShadow().SetTestState (pin, testState);
}

STISTATUS AwgHrTestAndUpdateState (UINT slot, UINT pin, AwgHRChannelState& testState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = AwgHrPinValid  (slot, pin);
    if (pin != INVALIDPIN)
    {
		//	SuppressRegisterIO (TRUE);
		SetTestState (slot, pin, &testState);

	  	//	testState.sampleRate = AwgHrBoard(slot)->GetSampleRate(pin);

		SetTestState (slot, pin, NULL);
		//	SuppressRegisterIO (FALSE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

//---------------------------------------------------------------------------------------------------------------------
// ERROR HANDLING CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// AwgHrError
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrError (const char *function_name, const char *format, ...)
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
    TraceIDriver(msg, TH_SLOT_AWGHR);
  #else
    StiTraceForEnvision (msg, STITRACE_DRIVER_AWGHR, STITRACE_STATUS_ERROR);
  #endif

  return STISTATUS_ERROR;
}


//---------------------------------------------------------------------------------------------------------------------
// ValidAwgHrPin
//---------------------------------------------------------------------------------------------------------------------
bool ValidAwgHrPin (UINT pin, bool dual)
{
  // debug information
  LTX_DEBUG("AWGHR:     ValidAwgHrPin(pin=%d)", pin);

  // check dual channel
  if (!dual && (pin == AWGHR_DUAL_CHAN))
  {
    AwgHrError ("ValidAwgHrPin", "Invalid Dual Channel", pin);
    return false;
  }

  // check pin
  if ((pin < AWGHR_CHAN_1) || (pin > AWGHR_DUAL_CHAN))
  {
    AwgHrError ("ValidAwgHrPin", "Invalid Pin Number (%d)", pin);
    return false;
  }

  return true;
}


//---------------------------------------------------------------------------------------------------------------------
// ValidAwgHrSlot
//---------------------------------------------------------------------------------------------------------------------
bool ValidAwgHrSlot (UINT slot)
{
  // local variables
  UINT cageAddress;
  UINT slotAddress;

  // debug information
  LTX_DEBUG("AWGHR:     ValidAwgHrSlot(slot=%d)", slot);

  // check cage
  cageAddress = (slot & 0x00FF0000) >> 16;
  if (OEM_CAGES < cageAddress)
  {
    AwgHrError ("ValidAwgHrSlot", "Invalid Slot Number %d", slot);
    return false;
  }

  // check slot
  slotAddress = slot & 0x0000FFFF;
  if (OEM_TOTAL_SLOTS < slotAddress)
  {
    AwgHrError ("ValidAwgHrSlot", "Invalid Slot Number %d", slot);
    return false;
  }

  // check board
  if (!AwgHrBoard(slot))
  {
    AwgHrError ("ValidAwgHrSlot", "Invalid Board Handle (slot=%d)", slot);
    return false;
  }

  return true;
}



//---------------------------------------------------------------------------------------------------------------------
// LTX_DEBUG CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// AwgHrSetDebug
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHrDebug(bool debug)
{
  // set debug flag
  DEBUG_DSPHR = debug;

  return STISTATUS_OK;
}
