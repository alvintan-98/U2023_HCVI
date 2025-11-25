//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// vi.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic DC power (VI) instrument driver defines the APIs for all the VI physical instrument drivers.
// The strategy is to have the generic driver provide the superset of all VI functions, and have the physical 
// drivers ignore APIs that they cannot support.
// This module implements a set of VI properties that represent atomic parameters to a VI instrument,
// and a set of APIs that breakdown a users function into property values.  The physical driver then builds
// a hardware manipulation APIs from the properties.
// The scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
// 
// IMPLEMENTATION:
// Data classes:
// VI_PR is the set of VI properties which represent the values that define the state of any VI pin.
// VI parameter enums which work with the generic APIs.
// UTL_VI class contains the API for unison users.
// Initializes property names and IDs for generic and all physical drivers.
// All generic APIs.
// 
// 2007-11-15 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"
#include "UTL_ModelInterface.h" //For OwnershipResource

#define DEBUG_FLAG false

const   char *VI_VERSION    =   BUILD_ID;
static 	const char* tm1d    = "M1D";

namespace UTL {
  UTL_VI VI; // useless since all methods are static be still define for completeness
}

extern UTL_PROPERTY_MANAGER* viPropertyManager;
extern UTL_WAVEFORM_MANAGER* viWaveformManager;

namespace {
    UTL_DELAY_MANAGER *viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_CALIBRATION_MANAGER *viCalibrationManager(UTL_CALIBRATION_MANAGER::GetVIInstance());
}

PinML UTL_VI::CurrentRefPins  = UTL_VOID;


UTL_VI::UTL_VI( void )
{
    //  printf ( "    Found the ctor for UTL_VI\n" );
}

UTL_VI::~UTL_VI( void )
{
    //  printf ( "    Called the dtor for UTL_VI\n" );
}


//-------------------------------------------------------------------------------------------------
// *********************** Start of Generic API **************************************************
//-------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------
// initializes the measure setup with the default values
//-------------------------------------------------------------------------------------------------
void UTL_VI::Initialize (const PinML& pins)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_TIMEOUT, FloatS(1));
    viPropertyManager->WriteProperty(VI_PR_MEASURE_METHOD, MeasureMethodS(MEASURE_PARALLEL));
    viPropertyManager->WriteProperty(VI_PR_INITIALIZE, pins, 1); 
		viWaveformManager->UnselectAll();
		viWaveformManager->ClearPinsToPrepare();
		viWaveformManager->SetPrepared(false);
}


//-------------------------------------------------------------------------------------------------
// configures the selected pins to support the specified voltage and current in the
// given mode, grouping them with additional VI channels in parallel and/or serial mode if
// supported by the hardware
//-------------------------------------------------------------------------------------------------
void        UTL_VI::SetConfig       (const PinML& pins, const FloatM& maxV, const FloatM& maxI, const VIConfigModeM& config)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty(  VI_PR_CONFIG_SETUP, pins, UTL_VI_CONFIG_SETUP_STRUCT(UTL_VI_SET_CONFIG_WITH_MODE_TASK,  maxV, maxI, config));
}

void        UTL_VI::SetConfig       (const PinML& pins, const FloatM& maxV, const FloatM& maxI)
{
	IDRIVER_TRACE();
	viPropertyManager->WriteProperty(  VI_PR_CONFIG_SETUP, pins, UTL_VI_CONFIG_SETUP_STRUCT(UTL_VI_SET_CONFIG_NO_MODE_TASK,  maxV, maxI));
}

void        UTL_VI::SetConfig       (const PinML& pins, const VIConfigModeS& config, const FloatS& maxI, const FloatS& maxV, const FloatS& minI, const FloatS& minV, const FloatS& chanLimitI, const FloatS& chanLimitV)
{
    IDRIVER_TRACE();
    const VIConfigModeM configM(config);
    const FloatM maxIM(maxI);
    const FloatM maxVM(maxV);
    const FloatM minIM(minI);
    const FloatM minVM(minV);
    const FloatM chanLimitIM(chanLimitI);
    const FloatM chanLimitVM(chanLimitV);
    viPropertyManager->WriteProperty(  VI_PR_CONFIG_SETUP, pins, UTL_VI_CONFIG_SETUP_STRUCT(UTL_VI_SET_CONFIG_WITH_LIMITS_TASK, configM,  maxIM, maxVM, minIM, minVM, chanLimitIM, chanLimitVM));
}
//-------------------------------------------------------------------------------------------------
// This statement breaks apart groups of tester resources previously ganged with the SetConfig
// statement
//-------------------------------------------------------------------------------------------------
void        UTL_VI::SetConfigIndependent       (const PinML& pins)
{
	IDRIVER_TRACE();
	viPropertyManager->WriteProperty(  VI_PR_CONFIG_SETUP, pins, UTL_VI_CONFIG_SETUP_STRUCT(UTL_VI_SET_CONFIG_INDEPENDENT_TASK));
}


//-------------------------------------------------------------------------------------------------
// returns the maximum possible voltage for the given pins based on the setting
// passed to the VI.SetConfig statement
//-------------------------------------------------------------------------------------------------
FloatM 		UTL_VI::GetConfigV       (const PinM& pin)
{
    IDRIVER_TRACE();
	FloatM1D configVM1D  (1);
	viPropertyManager->GetProperty(VI_PR_CONFIG_V,  pin, configVM1D);
	return configVM1D[0];
}

FloatM1D 	UTL_VI::GetConfigV       (const PinML& pins)
{
    IDRIVER_TRACE();
	FloatM1D configVM1D  (pins.GetNumPins());
	viPropertyManager->GetProperty(VI_PR_CONFIG_V,  pins, configVM1D);
	return configVM1D;
}

void UTL_VI::GetConfigV (const PinM& pin, FloatM& maxV, FloatM& minV, FloatM& chanLimitV)
{
    PinML pins = pin;
    FloatM1D max(1);
    FloatM1D min(1);
    FloatM1D chanLimit(1);

    GetConfigV(pins, max, min, chanLimit);
    maxV = max[0];
    minV = min[0];
    chanLimitV = chanLimit[0];
}

void UTL_VI::GetConfigV (const PinML& pins, FloatM1D& maxV, FloatM1D& minV, FloatM1D& chanLimitV)
{
    IDRIVER_TRACE();

    const int numPins = pins.GetNumPins();
    if (maxV.GetSize(1) < numPins)
        maxV.Resize(numPins);
    if (minV.GetSize(1) < numPins)
        minV.Resize(numPins);
    if (chanLimitV.GetSize(1) < numPins)
        chanLimitV.Resize(numPins);

    viPropertyManager->GetProperty(VI_PR_CONFIG_V,  pins, maxV);
    viPropertyManager->GetProperty(VI_PR_CONFIG_V_MIN,  pins, minV);
    viPropertyManager->GetProperty(VI_PR_CONFIG_V_CHANNEL_LIMIT,  pins, chanLimitV);
}

//-------------------------------------------------------------------------------------------------
// returns the maximum possible current for the given pins based on the setting
// passed to the VI.SetConfig statement
//-------------------------------------------------------------------------------------------------
FloatM		UTL_VI::GetConfigI       (const PinM& pin)
{
	IDRIVER_TRACE();
	FloatM1D configIM1D  (1);
	viPropertyManager->GetProperty(VI_PR_CONFIG_I,  pin, configIM1D);
	return configIM1D[0];
}

FloatM1D	UTL_VI::GetConfigI       (const PinML& pins)
{
	IDRIVER_TRACE();
	FloatM1D configIM1D  (pins.GetNumPins());
	viPropertyManager->GetProperty(VI_PR_CONFIG_I,  pins, configIM1D);
	return configIM1D;
}

void UTL_VI::GetConfigI (const PinM& pin, FloatM& maxI, FloatM& minI, FloatM& chanLimitI)
{
    PinML pins = pin;
    FloatM1D max(1);
    FloatM1D min(1);
    FloatM1D chanLimit(1);

    GetConfigI(pins, max, min, chanLimit);
    maxI = max[0];
    minI = min[0];
    chanLimitI = chanLimit[0];
}

void UTL_VI::GetConfigI (const PinML& pins, FloatM1D& maxI, FloatM1D& minI, FloatM1D& chanLimitI)
{
    IDRIVER_TRACE();

    const int numPins = pins.GetNumPins();
    if (maxI.GetSize(1) < numPins)
        maxI.Resize(numPins);
    if (minI.GetSize(1) < numPins)
        minI.Resize(numPins);
    if (chanLimitI.GetSize(1) < numPins)
        chanLimitI.Resize(numPins);

    viPropertyManager->GetProperty(VI_PR_CONFIG_I,  pins, maxI);
    viPropertyManager->GetProperty(VI_PR_CONFIG_I_MIN,  pins, minI);
    viPropertyManager->GetProperty(VI_PR_CONFIG_I_CHANNEL_LIMIT,  pins, chanLimitI);
}
//-------------------------------------------------------------------------------------------------
// This statement returns the configuration mode (pulsed or continuous) for the given pins that has
// been set by VI.SetConfig. Note that pulsed mode is set by default for all pins.
//-------------------------------------------------------------------------------------------------
VIConfigModeM UTL_VI::GetConfigMode  (const PinM&  pin)
{
	IDRIVER_TRACE();
	VIConfigModeM1D configModeM1D  (1);
	viPropertyManager->GetProperty(VI_PR_CONFIG_MODE,  pin,  configModeM1D);
	return configModeM1D[0];
}

VIConfigModeM1D UTL_VI::GetConfigMode  (const PinML&  pins)
{
	IDRIVER_TRACE();
	VIConfigModeM1D configModeM1D  (pins.GetNumPins());
	viPropertyManager->GetProperty(VI_PR_CONFIG_MODE,  pins,  configModeM1D);
	return configModeM1D;
}

//-------------------------------------------------------------------------------------------------
// Enable/Disable dynamic ganging
//-------------------------------------------------------------------------------------------------
void UTL_VI::EnableDynamicGanging (const PinML& pins)
{
    IDRIVER_TRACE();
    BoolM1D enableStateM1D(pins.GetNumPins(), true);
    viPropertyManager->WriteProperty (VI_PR_DYNAMIC_GANGING_ENABLE, pins, enableStateM1D);
}

void UTL_VI::DisableDynamicGanging (const PinML& pins)
{
    IDRIVER_TRACE();
    BoolM1D enableStateM1D(pins.GetNumPins(), false);
    viPropertyManager->WriteProperty (VI_PR_DYNAMIC_GANGING_ENABLE, pins, enableStateM1D);
}

//-------------------------------------------------------------------------------------------------
// returns the dynamic ganging state
//-------------------------------------------------------------------------------------------------
BoolM UTL_VI::GetDynamicGangingEnable (const PinM& pin)
{
    IDRIVER_TRACE();
    BoolM1D stateM1D  (1);
    viPropertyManager->GetProperty(VI_PR_DYNAMIC_GANGING_ENABLE,  pin, stateM1D);
    return stateM1D[0];
}

BoolM1D UTL_VI::GetDynamicGangingEnable (const PinML& pins)
{
    IDRIVER_TRACE();
    BoolM1D stateM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_DYNAMIC_GANGING_ENABLE,  pins, stateM1D);
    return stateM1D;
}

//-------------------------------------------------------------------------------------------------
// establishes the connection of the VI pins to the DUT or system resources 
//-------------------------------------------------------------------------------------------------
void UTL_VI::Connect (const PinML& pins, const VIConnectPathM& path, const VIConnectModeM& mode)
{
	if(DEBUG_FLAG) printf(" Connect M \n");
    int num_pins = pins.GetNumPins();
    VIConnectPathM1D pathM1D (num_pins, path);
    VIConnectModeM1D modeM1D (num_pins, mode);
    Connect (pins, pathM1D, modeM1D);
}

void UTL_VI::Connect (const PinML& pins, const VIConnectPathM1D& path, const VIConnectModeM1D& mode)
{
	if(DEBUG_FLAG) printf(" Connect M1D \n");
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_CONNECT_SETUP, pins, UTL_VI_CONNECT_STRUCT (UTL_VI_CONNECT_TASK, path, mode, UTL_VOID));
}

//-------------------------------------------------------------------------------------------------
// disconnects the force and sense paths from their last connection
//-------------------------------------------------------------------------------------------------
void UTL_VI::Disconnect (const PinML& pins)
{  
	Disconnect(pins, false);
}

void UTL_VI::Disconnect (const PinML& pins, bool instrToMatrixOnly)
{  
    IDRIVER_TRACE();
    int num_pins = pins.GetNumPins();
    VIConnectPathM1D pathM1D   (num_pins, VI_DISCONNECTED);
    VIConnectModeM1D modeM1D (num_pins, VI_MODE_LOCAL);
    viPropertyManager->WriteProperty(VI_PR_CONNECT_SETUP, pins, UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID, instrToMatrixOnly));
}

//-------------------------------------------------------------------------------------------------
// establishes the connection of the VI pins to the DUT or system resources 
//-------------------------------------------------------------------------------------------------
void UTL_VI::ConnectDZ (const PinML& pins, const VIConnectModeM& mode)
{
	if(DEBUG_FLAG) printf(" ConnectDZ M \n");
    int num_pins = pins.GetNumPins();
    VIConnectModeM1D modeM1D (num_pins, mode);
    ConnectDZ (pins, modeM1D);
}

void UTL_VI::ConnectDZ (const PinML& pins, const VIConnectModeM1D& mode)
{
 	if(DEBUG_FLAG) printf(" ConnectDZ M1D \n");
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_CONNECT_SETUP, pins, UTL_VI_CONNECT_STRUCT (UTL_VI_CONNECT_DZ_TASK, UTL_VOID, UTL_VOID, mode));
}

//-------------------------------------------------------------------------------------------------
// connects the measure sense terminals for the instruments that support it. It is
// handled independently of the force and sense connection.
//-------------------------------------------------------------------------------------------------
void UTL_VI::ConnectMS (const PinML& pins)
{
    IDRIVER_TRACE();
    ConnectStateM1D modeM1D (pins.GetNumPins(), CONNECT_ON);
    viPropertyManager->WriteProperty(VI_PR_MS_CONNECT, pins, modeM1D);
}

void UTL_VI::ConnectMS (const PinML& pins, const VIConnectMSModeM& mode)
{
    VIConnectMSModeM1D msmodeM1D (pins.GetNumPins(), mode);
    ConnectMS (pins, msmodeM1D);
}

void UTL_VI::ConnectMS (const PinML& pins, const VIConnectMSModeM1D& mode)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_MS_CONNECT_MODE, pins, mode);
    ConnectMS(pins);
}


//-------------------------------------------------------------------------------------------------
// disconnects the measure sense terminals for the instruments that support it. It is
// handled independently of the force and sense connection
//-------------------------------------------------------------------------------------------------
void UTL_VI::DisconnectMS (const PinML& pins)
{
    IDRIVER_TRACE();
    ConnectStateM1D modeM1D (pins.GetNumPins(), CONNECT_OFF);
	viPropertyManager->WriteProperty(VI_PR_MS_CONNECT, pins, modeM1D);
}

//-------------------------------------------------------------------------------------------------
// statement sets the guard disconnect mode
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetGuardDisconnectMode (const PinML& pins, const VIGuardModeM& mode)
{
    VIGuardModeM1D modeM1D (pins.GetNumPins(), mode);
    SetGuardDisconnectMode (pins, modeM1D);
}

void UTL_VI::SetGuardDisconnectMode (const PinML& pins, const VIGuardModeM1D& mode)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_GUARD_DISCONNECT_MODE, pins, mode);
}

//-------------------------------------------------------------------------------------------------
// defines the switch control mode
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetSwitchMode (const PinML& pins, const VISwitchModeM& mode)
{
    VISwitchModeM1D modeM1D (pins.GetNumPins(), mode);
    SetSwitchMode (pins, modeM1D);
}

void UTL_VI::SetSwitchMode (const PinML& pins, const VISwitchModeM1D& mode)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty(VI_PR_SWITCH_MODE, pins, mode);
}

//-------------------------------------------------------------------------------------------------
// operates the output gate, it should be used in hot-switch mode
//-------------------------------------------------------------------------------------------------
void UTL_VI::Gate (const PinML& pins, const VIGateStateM& state)
{
    VIGateStateM1D stateM1D (pins.GetNumPins(), state);
    Gate (pins, stateM1D);
}

void UTL_VI::Gate (const PinML& pins, const VIGateStateM1D& state)
{
    IDRIVER_TRACE();
	viDelayManager->WaitForSystem(); // to prevent glitches after connect
    viPropertyManager->WriteProperty(VI_PR_GATE_STATE, pins, state);
}

//-------------------------------------------------------------------------------------------------
// statement sets the gate mode
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetGateMode (const PinML& pins, const VIGateModeM&    mode)
{
    VIGateModeM1D modeM1D (pins.GetNumPins(), mode);
    SetGateMode (pins, modeM1D);
}

void UTL_VI::SetGateMode (const PinML& pins, const VIGateModeM1D&  mode)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_GATE_MODE, pins, mode);
}

//-------------------------------------------------------------------------------------------------
// statement sets the gate on time
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetGateTime (const PinML& pins, const FloatM&    time)
{
   FloatM1D timeM1D ( pins.GetNumPins(), time);
   SetGateTime (pins, timeM1D);
}

void UTL_VI::SetGateTime (const PinML& pins, const FloatM1D&  time)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_GATE_TIME, pins, time);
}
 
//-------------------------------------------------------------------------------------------------
// connects the specified measure trigger of the VI pins to a Sync Reference.
//-------------------------------------------------------------------------------------------------
void UTL_VI::ConnectMeasureTrigger (const PinML& pins, const VITriggerTypeS& type, const StringS& syncRef)
{
    IDRIVER_TRACE();
	IntM1D line(pins.GetNumPins());
	bool status = UTL_GetSyncRefDestinationLine(syncRef, pins, line);
	if(!status) 
	{
		UTL_ErrorValueList errors;
		errors.push_back(UTL_ErrorValueInfo("SyncRef", syncRef));
		errors.push_back(UTL_ErrorValueInfo("Pins", pins));
		std::stringstream msg;
		msg << "Failed to find valid sync reference line for the supplied SyncRef and Pins to the VI.ConnectMeasureTrigger() API." << std::endl
		    << "Possible common cause include, missing or invalid SyncReferenceTable context, invalid SyncRef name definition, missing one or more Pins in the SyncRef definition, invalid PinType association for the pins, running out of sync line allocation.";
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, errors, __FILE__, __LINE__);
        return;
	}
    viPropertyManager->WriteProperty(VI_PR_TRIGGER_CONNECT, pins,
        UTL_VI_TRIGGER_CONNECT_STRUCT (UTL_VI_MEASURE_TRIGGER_CONNECT_TASK, type, syncRef, line));
}

//-------------------------------------------------------------------------------------------------
// disconnects the specified measure trigger from a previously connected Sync Reference
//-------------------------------------------------------------------------------------------------
void UTL_VI::DisconnectMeasureTrigger (const PinML& pins, const VITriggerTypeS& type)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_TRIGGER_CONNECT, pins,
        UTL_VI_TRIGGER_CONNECT_STRUCT (UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK, type));
}

//-------------------------------------------------------------------------------------------------
// connects the specified source trigger of the VI pins to a Sync Reference
//-------------------------------------------------------------------------------------------------
void UTL_VI::ConnectSourceTrigger (const PinML& pins, const VITriggerTypeS& type, const StringS& syncRef)
{
    IDRIVER_TRACE();
	IntM1D line(pins.GetNumPins());
	bool status = UTL_GetSyncRefDestinationLine(syncRef, pins, line);
	if(!status) 
	{
		UTL_ErrorValueList errors;
		errors.push_back(UTL_ErrorValueInfo("SyncRef", syncRef));
		errors.push_back(UTL_ErrorValueInfo("Pins", pins));
		std::stringstream msg;
		msg << "Failed to find valid sync reference line for the supplied SyncRef and Pins to the VI.ConnectSourceTrigger() API." << std::endl
		    << "Possible common cause include, missing or invalid SyncReferenceTable context, invalid SyncRef name definition, missing one or more Pins in the SyncRef definition, invalid PinType association for the pins, running out of sync line allocation.";
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, errors, __FILE__, __LINE__);
        return;
	}
    viPropertyManager->WriteProperty(VI_PR_TRIGGER_CONNECT, pins,
        UTL_VI_TRIGGER_CONNECT_STRUCT (UTL_VI_SOURCE_TRIGGER_CONNECT_TASK, type, syncRef, line));
}

//-------------------------------------------------------------------------------------------------
// disconnects the specified source trigger from a previously connected Sync Reference
//-------------------------------------------------------------------------------------------------
void UTL_VI::DisconnectSourceTrigger (const PinML& pins, const VITriggerTypeS& type)
{
    IDRIVER_TRACE();

    viPropertyManager->WriteProperty(VI_PR_TRIGGER_CONNECT, pins,
        UTL_VI_TRIGGER_CONNECT_STRUCT (UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK, type));
}

//-------------------------------------------------------------------------------------------------
// returns the current connection states as a one-dimensional multi-site array of
// enumerated values
//-------------------------------------------------------------------------------------------------
VIConnectPathM UTL_VI::GetConnectPath (const PinM& pin)
{
    IDRIVER_TRACE();
    VIConnectPathM1D connectPathM1D  (1);
    viPropertyManager->GetProperty(VI_PR_CONNECT_PATH,  pin,  connectPathM1D);
	if(DEBUG_FLAG) printf(" UTL_VI::GetConnectPath %d \n", (int) connectPathM1D[SITE_1][0]  );
    return connectPathM1D[0];
}

VIConnectPathM1D UTL_VI::GetConnectPath (const PinML& pins)
{
    IDRIVER_TRACE();
    VIConnectPathM1D connectPathM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_CONNECT_PATH,  pins,  connectPathM1D);
    return connectPathM1D;
}

//-------------------------------------------------------------------------------------------------
// return the current high sense connection modes as one-dimensional
// multi-site arrays of enumerated values.
//-------------------------------------------------------------------------------------------------
VIConnectModeM UTL_VI::GetConnectMode (const PinM& pin)
{
    IDRIVER_TRACE();
    VIConnectModeM1D connectModeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_HS_CONNECT_MODE,  pin,  connectModeM1D);
   return connectModeM1D[0];
}

VIConnectModeM1D UTL_VI::GetConnectMode (const PinML& pins)
{
    IDRIVER_TRACE();
    VIConnectModeM1D connectModeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_HS_CONNECT_MODE,  pins,  connectModeM1D);
   return connectModeM1D;
}

//-------------------------------------------------------------------------------------------------
// return the current low sense connection modes as one-dimensional
// multi-site arrays of enumerated values.
//-------------------------------------------------------------------------------------------------
VIConnectModeM UTL_VI::GetConnectDZMode (const PinM& pin)
{
    IDRIVER_TRACE();
    VIConnectModeM1D connectModeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_LS_CONNECT_MODE,  pin,  connectModeM1D);
   return connectModeM1D[0];
}

VIConnectModeM1D UTL_VI::GetConnectDZMode (const PinML& pins)
{
    IDRIVER_TRACE();
    VIConnectModeM1D connectModeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_LS_CONNECT_MODE,  pins,  connectModeM1D);
    return connectModeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the current guard disconnect mode
//-------------------------------------------------------------------------------------------------
VIGuardModeM UTL_VI::GetGuardDisconnectMode (const PinM& pin)
{
    IDRIVER_TRACE();
    VIGuardModeM1D guardModeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_GUARD_DISCONNECT_MODE,  pin, guardModeM1D);
    return guardModeM1D[0];
}

VIGuardModeM1D UTL_VI::GetGuardDisconnectMode (const PinML& pins)
{
    IDRIVER_TRACE();
    VIGuardModeM1D guardModeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_GUARD_DISCONNECT_MODE,  pins, guardModeM1D);
     return guardModeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the current connection of the measure sense path as a one-dimensional
// multi-site array of enumerated values.
//-------------------------------------------------------------------------------------------------
ConnectStateM UTL_VI::GetMSState (const PinM& pin)
{
    IDRIVER_TRACE();
    ConnectStateM1D connectStateM1D  (1);
    viPropertyManager->GetProperty(VI_PR_MS_CONNECT,  pin,  connectStateM1D);
   return connectStateM1D[0];
}

ConnectStateM1D UTL_VI::GetMSState (const PinML& pins)
{
    IDRIVER_TRACE();
    ConnectStateM1D connectStateM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_MS_CONNECT,  pins,  connectStateM1D);
    return connectStateM1D;
}

//-------------------------------------------------------------------------------------------------
// return the current measure sense connection modes as one-dimensional
// multi-site arrays of enumerated values.
//-------------------------------------------------------------------------------------------------
VIConnectMSModeM UTL_VI::GetConnectMSMode (const PinM& pin)
{
    IDRIVER_TRACE();
    VIConnectMSModeM1D connectModeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_MS_CONNECT_MODE,  pin,  connectModeM1D);
   return connectModeM1D[0];
}

VIConnectMSModeM1D UTL_VI::GetConnectMSMode (const PinML& pins)
{
    IDRIVER_TRACE();
    VIConnectMSModeM1D connectModeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_MS_CONNECT_MODE,  pins,  connectModeM1D);
    return connectModeM1D;
}

//-------------------------------------------------------------------------------------------------
// set the remote sense lines connection selection
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetRemoteSenseMode (const PinML& pins, const VIRemoteSenseModeM& mode)
{
    VIRemoteSenseModeM1D modeM1D (pins.GetNumPins(), mode);
    SetRemoteSenseMode(pins, modeM1D);
}

void UTL_VI::SetRemoteSenseMode (const PinML& pins, const VIRemoteSenseModeM1D& mode)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_REMOTE_SENSE_MODE, pins, mode);
}

//-------------------------------------------------------------------------------------------------
// returns the current remote sense lines mode
//-------------------------------------------------------------------------------------------------
VIRemoteSenseModeM UTL_VI::GetRemoteSenseMode (const PinM& pin)
{
    IDRIVER_TRACE();
    VIRemoteSenseModeM1D remoteSenseModeM1D (1);
    viPropertyManager->GetProperty(VI_PR_REMOTE_SENSE_MODE, pin, remoteSenseModeM1D);
    return remoteSenseModeM1D[0];
}

VIRemoteSenseModeM1D UTL_VI::GetRemoteSenseMode (const PinML& pins)
{
    IDRIVER_TRACE();
    VIRemoteSenseModeM1D remoteSenseModeM1D (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_REMOTE_SENSE_MODE, pins, remoteSenseModeM1D);
    return remoteSenseModeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the current switch control mode as a one-dimensional multi-site array of
// enumerated values.
//-------------------------------------------------------------------------------------------------
VISwitchModeM UTL_VI::GetSwitchMode (const PinM& pin)
{
    IDRIVER_TRACE();
    VISwitchModeM1D switchModeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_SWITCH_MODE,  pin,  switchModeM1D);
    return switchModeM1D[0];
}

VISwitchModeM1D UTL_VI::GetSwitchMode (const PinML& pins)
{
    IDRIVER_TRACE();
    VISwitchModeM1D switchModeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_SWITCH_MODE,  pins, switchModeM1D);
   return switchModeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the current gate state as a one-dimensional multi-site array of
// enumerated values.
//-------------------------------------------------------------------------------------------------
VIGateStateM UTL_VI::GetGateState (const PinM& pin)
{
    IDRIVER_TRACE();
    VIGateStateM1D gateStateM1D  (1);

    viPropertyManager->GetProperty(VI_PR_GATE_STATE,  pin, gateStateM1D);
	if(DEBUG_FLAG) printf("GetGateState");
	if(DEBUG_FLAG) gateStateM1D.Print();
	if(DEBUG_FLAG) printf("\n");
    return gateStateM1D[0];
}

VIGateStateM1D UTL_VI::GetGateState (const PinML& pins)
{
    IDRIVER_TRACE();
    VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	if(DEBUG_FLAG)	printf(" in here ML \n");
    viPropertyManager->GetProperty(VI_PR_GATE_STATE,  pins, gateStateM1D);
     return gateStateM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the current gate mode
//-------------------------------------------------------------------------------------------------
VIGateModeM UTL_VI::GetGateMode (const PinM& pin)
{
    IDRIVER_TRACE();
    VIGateModeM1D gateModeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_GATE_MODE,  pin, gateModeM1D);
    return gateModeM1D[0];
}

VIGateModeM1D UTL_VI::GetGateMode (const PinML& pins)
{
    IDRIVER_TRACE();
    VIGateModeM1D gateModeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_GATE_MODE,  pins, gateModeM1D);
     return gateModeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the gate on-time. It takes effect when the gate mode is set to
// VI_GATE_TRIGGERED.
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetGateTime (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D gateTimeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_GATE_TIME,  pin, gateTimeM1D);
    return gateTimeM1D[0];
}

FloatM1D UTL_VI::GetGateTime (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D gateTimeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_GATE_TIME,  pins, gateTimeM1D);
    return gateTimeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the connection state of the given measure trigger.
// Note that for the X-series instruments only one type of measure trigger (start or step) can be
// connected at a time.
//-------------------------------------------------------------------------------------------------
ConnectStateM UTL_VI::GetMeasureTriggerConnectState (const PinM& pin, const VITriggerTypeS& type)
{
    IDRIVER_TRACE();
    ConnectStateM1D stateM1D (1);
    if (type == VI_TRIGGER_START) {
        viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_STATUS_START, pin, stateM1D);
    } else {
        viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_STATUS_STEP, pin, stateM1D);
    }
    return stateM1D[0];
}

ConnectStateM1D UTL_VI::GetMeasureTriggerConnectState (const PinML& pins, const VITriggerTypeS& type)
{
    IDRIVER_TRACE();
    int numPins = pins.GetNumPins();
    ConnectStateM1D stateM1D (numPins, CONNECT_OFF);
    if (type == VI_TRIGGER_START) {
        viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_STATUS_START, pins, stateM1D);
    } else {
        viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_STATUS_STEP, pins, stateM1D);
    }
    return stateM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the Sync Reference connected to the specified measure trigger of the
// pin. The return value will be invalid if no such connection has been established
//-------------------------------------------------------------------------------------------------
StringS UTL_VI::GetMeasureTriggerSyncRef (const PinM& pin, const VITriggerTypeS& type)
{
    IDRIVER_TRACE();
    StringM1D syncRefM1D (1);
    if (type == VI_TRIGGER_START) {
        viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_START, pin, syncRefM1D);
    } else {
        viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP, pin, syncRefM1D);
    }
    StringS1D syncRefS1D;
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        const SITE site(*siteItr);
        syncRefS1D = syncRefM1D[site];
        break;
    }
    return syncRefS1D[0];
}

StringS1D UTL_VI::GetMeasureTriggerSyncRef (const PinML& pins, const VITriggerTypeS& type)
{
    IDRIVER_TRACE();
    int numPins = pins.GetNumPins();
    StringM1D syncRefM1D (numPins, "");
    if (type == VI_TRIGGER_START) {
        viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_START, pins, syncRefM1D);
    } else {
        viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP, pins, syncRefM1D);
    }
    StringS1D syncRefS1D;
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        const SITE site(*siteItr);
        syncRefS1D = syncRefM1D[site];
        break;
    }
    return syncRefS1D;
}

//-------------------------------------------------------------------------------------------------
// measure trigger delay
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetMeasureTriggerDelay(PinML const &pins, FloatM const &delay)
{
    FloatM1D delayM1D(pins.GetNumPins(), delay);
    SetMeasureTriggerDelay(pins, delayM1D);
}

void UTL_VI::SetMeasureTriggerDelay(PinML const &pins, FloatM1D const &delay)
{
    IDRIVER_TRACE();
    if(delay == UTL_VOID) { //if the delay is utl void then use the min constraint
        FloatS1D maxDelay, minDelay;
        GetConstraints(pins, VI_CONSTR_MEASURE_TRIGGER_DELAY, maxDelay, minDelay);
        viPropertyManager->WriteProperty(VI_PR_MEASURE_TRIGGER_DELAY, pins, minDelay);
    }
    else
        viPropertyManager->WriteProperty(VI_PR_MEASURE_TRIGGER_DELAY, pins, delay);
}

FloatM UTL_VI::GetMeasureTriggerDelay(PinM const &Pin)
{
    return GetMeasureTriggerDelay((PinML const) Pin)[0];
}

FloatM1D UTL_VI::GetMeasureTriggerDelay(PinML const &Pins)
{
    IDRIVER_TRACE();
    FloatM1D delay(Pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_DELAY, Pins, delay);
    return delay;
}

//-------------------------------------------------------------------------------------------------
// returns the connection state of the given source trigger
//-------------------------------------------------------------------------------------------------
ConnectStateM UTL_VI::GetSourceTriggerConnectState (const PinM& pin, const VITriggerTypeS& type)
{
    IDRIVER_TRACE();
    ConnectStateM1D stateM1D (1);
    if (type == VI_TRIGGER_START) {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_STATUS_START, pin, stateM1D);
    } else if (type == VI_TRIGGER_STEP) {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_STATUS_STEP, pin, stateM1D);
    } else {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_STATUS_GATE, pin, stateM1D);
    }

    return stateM1D[0];
}

ConnectStateM1D UTL_VI::GetSourceTriggerConnectState (const PinML& pins, const VITriggerTypeS& type)
{
    IDRIVER_TRACE();
    int numPins = pins.GetNumPins();
    ConnectStateM1D stateM1D (numPins, CONNECT_OFF);
    if (type == VI_TRIGGER_START) {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_STATUS_START, pins, stateM1D);
    } else if (type == VI_TRIGGER_STEP) {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_STATUS_STEP, pins, stateM1D);
    } else {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_STATUS_GATE, pins, stateM1D);
    }

    return stateM1D;
}


//-------------------------------------------------------------------------------------------------
// returns the Sync Reference connected to the specified source trigger of the pin.
// The return value will be invalid if no such connection has been established.
//-------------------------------------------------------------------------------------------------
StringS UTL_VI::GetSourceTriggerSyncRef (const PinM& pin, const VITriggerTypeS& type)
{
    IDRIVER_TRACE();
    StringM1D syncRefM1D (1);
    if (type == VI_TRIGGER_START) {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_START, pin, syncRefM1D);
    } else if (type == VI_TRIGGER_STEP) {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_STEP, pin, syncRefM1D);
    } else {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_GATE, pin, syncRefM1D);
    }
    StringS1D syncRefS1D;
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        const SITE site(*siteItr);
        syncRefS1D = syncRefM1D[site];
        break;
    }
    return syncRefS1D[0];
}

StringS1D UTL_VI::GetSourceTriggerSyncRef (const PinML& pins, const VITriggerTypeS& type)
{
    IDRIVER_TRACE();
    int numPins = pins.GetNumPins();
    StringM1D syncRefM1D (numPins, "");
    if (type == VI_TRIGGER_START) {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_START, pins, syncRefM1D);
    } else if (type == VI_TRIGGER_STEP) {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_STEP, pins, syncRefM1D);
    } else {
        viPropertyManager->GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_GATE, pins, syncRefM1D);
    }
    StringS1D syncRefS1D;
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        const SITE site(*siteItr);
        syncRefS1D = syncRefM1D[site];
        break;
    }
    return syncRefS1D;
}

//-------------------------------------------------------------------------------------------------
// used to set the current clamps of the VI pins
//-------------------------------------------------------------------------------------------------
BoolM UTL_VI::SetClampsI (const PinM& pin, const FloatM& clamp)
{
   FloatM1D clampM1D (1, clamp);
	if (clamp.GetDataConfig() == SV_SCALAR_S)
		SetClampsI (pin, clampM1D, FloatM1D(1, -clamp.GetScalarValue()));
	else
		SetClampsI (pin, clampM1D, -clampM1D);
	return UTL_VOID;
}

BoolM1D UTL_VI::SetClampsI (const PinML& pins, const FloatM& clamp)
{
    int num_pins = pins.GetNumPins();
    FloatM1D clampM1D (num_pins, clamp);
    if (clamp.GetDataConfig() == SV_SCALAR_S)
        SetClampsI (pins, clampM1D, FloatM1D(num_pins, -clamp.GetScalarValue()));
    else
        SetClampsI (pins, clampM1D, -clampM1D);
    return UTL_VOID;
}

BoolM1D UTL_VI::SetClampsI (const PinML& pins, const FloatM1D& clamp)
{
    if (clamp.GetDataConfig() == SV_SCALAR_S)
        SetClampsI (pins, clamp, FloatM1D(pins.GetNumPins(), -clamp.GetScalarValue()));
    else
        SetClampsI (pins, clamp, -clamp);
    return UTL_VOID;
}

BoolM UTL_VI::SetClampsI (const PinM& pin, const FloatM& clampMax, const FloatM& clampMin)
{
    FloatM1D clampMaxM1D (1, clampMax);
    FloatM1D clampMinM1D (1, clampMin);
    SetClampsI (pin, clampMaxM1D, clampMinM1D);
    return UTL_VOID;
}

BoolM1D UTL_VI::SetClampsI (const PinML& pins, const FloatM& clampMax, const FloatM& clampMin)
{
    int num_pins = pins.GetNumPins();
    FloatM1D clampMaxM1D (num_pins, clampMax);
    FloatM1D clampMinM1D (num_pins, clampMin);
    SetClampsI (pins, clampMaxM1D, clampMinM1D);
    return UTL_VOID;
}

BoolM1D UTL_VI::SetClampsI  (const PinML& pins, const FloatM1D& clampMax, const FloatM1D& clampMin)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty(  VI_PR_FORCEV_SETUP, pins, UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_SET_ICLAMPS_TASK, UTL_VOID, UTL_VOID, clampMax, clampMin));
    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// used to set the voltage clamps of the VI pins.
//-------------------------------------------------------------------------------------------------
/* //not in docs
BoolM UTL_VI::SetClampsV (const PinM& pin, const FloatM& clamp)
{
   FloatM1D clampM1D (1, clamp);
    return SetClampsV (pin, clampM1D)[0];
}

BoolM1D UTL_VI::SetClampsV (const PinML& pins, const FloatM& clamp)
{
   FloatM1D clampM1D (pins.GetNumPins(), clamp);
    return SetClampsV (pins, clampM1D);
}

BoolM1D UTL_VI::SetClampsV (const PinML& pins, const FloatM1D& clamp)
{
    return SetClampsV (pins, clamp, -clamp);
}
  */
BoolM UTL_VI::SetClampsV (const PinM& pin, const FloatM& clampMax, const FloatM& clampMin)
{
    FloatM1D clampMaxM1D (1, clampMax);
    FloatM1D clampMinM1D (1, clampMin);
    SetClampsV (pin, clampMaxM1D, clampMinM1D);
    return UTL_VOID;
}

BoolM1D UTL_VI::SetClampsV (const PinML& pins, const FloatM& clampMax, const FloatM& clampMin)
{
    int num_pins = pins.GetNumPins();
    FloatM1D clampMaxM1D (num_pins, clampMax);
    FloatM1D clampMinM1D (num_pins, clampMin);
    SetClampsV (pins, clampMaxM1D, clampMinM1D);
    return UTL_VOID;
}

BoolM1D UTL_VI::SetClampsV (const PinML& pins, const FloatM1D& clampMax, const FloatM1D& clampMin)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(  VI_PR_FORCEI_SETUP, pins, UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_SET_VCLAMPS_TASK, UTL_VOID, UTL_VOID, clampMax, clampMin));
    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// returns the source current clamp settings as a one-dimensional multi-site array
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetClampImax (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D clampM1D  (1);
    viPropertyManager->GetProperty(VI_PR_ICLAMP_MAX,  pin, clampM1D);
    return clampM1D[0];
}

FloatM1D UTL_VI::GetClampImax (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D clampM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_ICLAMP_MAX,  pins, clampM1D);
    return clampM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the sink current clamp settings as a one-dimensional multi-site array
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetClampImin (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D clampM1D  (1);
    viPropertyManager->GetProperty(VI_PR_ICLAMP_MIN,  pin, clampM1D);
    return clampM1D[0];
}

FloatM1D UTL_VI::GetClampImin (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D clampM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_ICLAMP_MIN,  pins, clampM1D);
    return clampM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the maximum voltage clamp settings as a one-dimensional multi-site array.
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetClampVmax (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D clampM1D  (1);
    viPropertyManager->GetProperty(VI_PR_VCLAMP_MAX,  pin, clampM1D);
    return clampM1D[0];
}

FloatM1D UTL_VI::GetClampVmax (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D clampM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_VCLAMP_MAX,  pins, clampM1D);
    return clampM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the minimum voltage clamp settings as a one-dimensional multi-site array.
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetClampVmin (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D clampM1D  (1);
    viPropertyManager->GetProperty(VI_PR_VCLAMP_MIN,  pin, clampM1D);
    return clampM1D[0];
}

FloatM1D UTL_VI::GetClampVmin (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D clampM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_VCLAMP_MIN,  pins, clampM1D);
    return clampM1D;
}

// Force Execute Sequence (M, M1D, PinML, PinM1D) 3 each
//-------------------------------------------------------------------------------------------------
// These composite statements allow all force parameters to be programmed with a single call.
//-------------------------------------------------------------------------------------------------
BoolM UTL_VI::Force (const PinM& pin, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& clamp)
{
    FloatM1D magnitudeM1D  (1, magnitude);
    FloatM1D rangeM1D      (1, range);
    FloatM1D clampM1D      (1, clamp);
    if (clamp.GetDataConfig() == SV_SCALAR_S)
        Force (pin, type, magnitudeM1D, rangeM1D, clampM1D, FloatM1D(1, -clamp.GetScalarValue()));
    else
        Force (pin, type, magnitudeM1D, rangeM1D, clampM1D, FloatM1D(1, -clamp));
    return UTL_VOID;
}

BoolM1D UTL_VI::Force (const PinML& pins, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& clamp)
{
    int num_pins = pins.GetNumPins();
    FloatM1D magnitudeM1D  (num_pins, magnitude);
    FloatM1D rangeM1D      (num_pins, range);
    FloatM1D clampM1D      (num_pins, clamp);
    if (clamp.GetDataConfig() == SV_SCALAR_S)
        Force (pins, type, magnitudeM1D, rangeM1D, clampM1D, FloatM1D(num_pins, -clamp.GetScalarValue()));
    else
        Force (pins, type, magnitudeM1D, rangeM1D, clampM1D, FloatM1D(num_pins, -clamp));
    return UTL_VOID;
}

BoolM1D UTL_VI::Force (const PinML& pins, const VIForceTypeS& type, const FloatM1D& magnitude, const FloatM1D& range, const FloatM1D& clamp)
{
    if (clamp.GetDataConfig() == SV_SCALAR_S)
        Force (pins, type, magnitude, range, clamp, FloatM1D(pins.GetNumPins(), -clamp.GetScalarValue()));
    else
        Force (pins, type, magnitude, range, clamp, -clamp);
    return UTL_VOID;
}


BoolM UTL_VI::Force (const PinM& pin, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& clampMax, const FloatM& clampMin)
{
    FloatM1D magnitudeM1D  (1, magnitude);
    FloatM1D rangeM1D      (1, range);
    FloatM1D clampMaxM1D   (1, clampMax);
    FloatM1D clampMinM1D   (1, clampMin);
    Force (pin, type, magnitudeM1D, rangeM1D, clampMaxM1D, clampMinM1D);
    return UTL_VOID;
}

BoolM1D UTL_VI::Force (const PinML& pins, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& clampMax, const FloatM& clampMin)
{
    int num_pins = pins.GetNumPins();
    FloatM1D magnitudeM1D  (num_pins, magnitude);
    FloatM1D rangeM1D      (num_pins, range);
    FloatM1D clampMaxM1D   (num_pins, clampMax);
    FloatM1D clampMinM1D   (num_pins, clampMin);
    Force (pins, type, magnitudeM1D, rangeM1D, clampMaxM1D, clampMinM1D);
    return UTL_VOID;
}

BoolM1D UTL_VI::Force (const PinML& pins, const VIForceTypeS& type, const FloatM1D& magnitude, const FloatM1D& range, const FloatM1D& clampMax, const FloatM1D& clampMin)
{
    IDRIVER_TRACE();
    FloatM  csmin, csmax;
    if (type == VI_FORCE_V)
    {
		viPropertyManager->WriteProperty(VI_PR_FORCEV_SETUP, pins, UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_WITH_CLAMPS_TASK, magnitude, range, clampMax, clampMin));
    }
    else
    {
		viPropertyManager->WriteProperty(VI_PR_FORCEI_SETUP, pins,  UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_WITH_CLAMPS_TASK, magnitude, range, clampMax, clampMin));
    }     
    return UTL_VOID;
}

BoolM UTL_VI::Force (const PinM& pin, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& measRange, const FloatM& clampMax, const FloatM& clampMin, const VIForceControlS& forceControl)
{
    FloatM1D magnitudeM1D  (1, magnitude);
    FloatM1D rangeM1D      (1, range);
    FloatM1D measRangeM1D  (1, measRange);
    FloatM1D clampMaxM1D   (1, clampMax);
    FloatM1D clampMinM1D   (1, clampMin);
    Force (pin, type, magnitudeM1D, rangeM1D, measRangeM1D, clampMaxM1D, clampMinM1D,forceControl);
    return UTL_VOID;

}

BoolM1D UTL_VI::Force (const PinML& pins, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& measRange, const FloatM& clampMax, const FloatM& clampMin, const VIForceControlS& forceControl)
{
    int num_pins = pins.GetNumPins();
    FloatM1D magnitudeM1D  (num_pins, magnitude);
    FloatM1D rangeM1D      (num_pins, range);
    FloatM1D measRangeM1D  (num_pins, measRange);
    FloatM1D clampMaxM1D   (num_pins, clampMax);
    FloatM1D clampMinM1D   (num_pins, clampMin);
    Force (pins, type, magnitudeM1D, rangeM1D, measRangeM1D, clampMaxM1D, clampMinM1D,forceControl);
    return UTL_VOID;
}

BoolM1D UTL_VI::Force (const PinML& pins, const VIForceTypeS& type, const FloatM1D& magnitude, const FloatM1D& range, const FloatM1D& measRange, const FloatM1D& clampMax, const FloatM1D& clampMin, const VIForceControlS& forceControl)
{
    IDRIVER_TRACE();
	if(forceControl == VI_FORCE_APPLY || forceControl == VI_FORCE_REMOVE ||forceControl == VI_FORCE_DISABLE )
	{//will gate off, connect, force and gate on
        viPropertyManager->WriteProperty(VI_PR_FORCE_CONTROL, pins, UTL_VI_FORCE_CONTROL_STRUCT (UTL_VI_FORCE_CONTROL_SET, forceControl ));
		Gate (pins, VIGateStateM(VI_GATE_OFF_LOZ) ); 
		viDelayManager->WaitForSystem();
		viDelayManager->WaitForUser();
	}

	if(forceControl == VI_FORCE_APPLY || forceControl == VI_FORCE_CONNECT)
	{
		Connect (pins, VIConnectPathM(VI_TO_DUT), VIConnectModeM(VI_MODE_REMOTE));	
		if( forceControl == VI_FORCE_CONNECT)  //wait for all delays
		{
			viDelayManager->WaitForSystem();
			viDelayManager->WaitForUser();
		}
	}

	//measure range

	if (type == VI_FORCE_V)
	{
		viPropertyManager->WriteProperty(VI_PR_FORCEV_SETUP, pins, UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_WITH_CLAMPS_TASK, magnitude, range, measRange, clampMax, clampMin ));
		SetMeasureIRange(pins, measRange);
	}
	else
	{
		viPropertyManager->WriteProperty(VI_PR_PREPARE_MEASURE_VRANGE, pins, UTL_VI_PREPARE_MEASURE_VRANGE_STRUCT (UTL_VI_PREPARE_MEASURE_VRANGE_TASK, measRange));
		viPropertyManager->WriteProperty(VI_PR_FORCEI_SETUP, pins, UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_WITH_CLAMPS_TASK, magnitude, range, clampMax, clampMin));
		SetMeasureVRange(pins, measRange);
	}

	if(forceControl == VI_FORCE_APPLY || forceControl == VI_FORCE_ENABLE)
	{
		Gate (pins, VIGateStateM(VI_GATE_ON) );
		//will Wait for all queued system delays  
	}
	if(forceControl == VI_FORCE_REMOVE)
	{
		Disconnect (pins);
	}

	return UTL_VOID;
}


//-------------------------------------------------------------------------------------------------
// These statements put the VI pins into force voltage mode. Two statements are provided. The
// first one chooses the best range based on the force value. The second one lets the user specify
// the range in terms of the maximum intended force value. This is useful when a smooth transition
// between force voltages is required and auto-ranging is not acceptable
//-------------------------------------------------------------------------------------------------
void UTL_VI::ForceV (const PinML& pins, const FloatM& voltage)
{
    FloatM1D voltageM1D (pins.GetNumPins(), voltage);
    ForceV (pins, voltageM1D);
}

void UTL_VI::ForceV (const PinML& pins, const FloatM1D& voltage)
{
    IDRIVER_TRACE();
	int num_pins = pins.GetNumPins(); 
    viPropertyManager->WriteProperty( VI_PR_FORCEV_SETUP, pins, UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_TASK, voltage, voltage ));
	//we never pass the cx driver a call without a range
	//here we are passing the voltage so it will auto range
}

void UTL_VI::ForceV (const PinML& pins, const FloatM& voltage, const FloatM& range)
{
    int num_pins = pins.GetNumPins();
    FloatM1D voltageM1D (num_pins, voltage);
    FloatM1D rangeM1D   (num_pins, range); 
    ForceV (pins, voltageM1D, rangeM1D);
}

void UTL_VI::ForceV (const PinML& pins, const FloatM1D& voltage, const FloatM1D& range)
{
    IDRIVER_TRACE();
    int num_pins = pins.GetNumPins();
     viPropertyManager->WriteProperty( VI_PR_FORCEV_SETUP, pins,  UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_WITH_RANGE_TASK, voltage, range ));
}

//-------------------------------------------------------------------------------------------------
// These statements put the VI pins into force current mode. Two statements are provided. The
// first one chooses the best range based on the force value. The second one lets the user specify
// the range in terms of the maximum intended force value. This is useful when a smooth transition
// between force currents is required and auto-ranging is not acceptable
//-------------------------------------------------------------------------------------------------
void UTL_VI::ForceI (const PinML& pins, const FloatM& current)
{
    FloatM1D currentM1D (pins.GetNumPins(), current);
    ForceI (pins, currentM1D);
}

void UTL_VI::ForceI (const PinML& pins, const FloatM1D& current) 
{
    IDRIVER_TRACE();
    int num_pins = pins.GetNumPins();
    viPropertyManager->WriteProperty( VI_PR_FORCEI_SETUP, pins, UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_TASK, current, current));
	//we never pass the cx driver a call without a range
	//here we are passing the current so it will auto range

}

void UTL_VI::ForceI (const PinML& pins, const FloatM& current, const FloatM& range)
{
    int num_pins = pins.GetNumPins();    
    FloatM1D currentM1D (num_pins, current);
    FloatM1D rangeM1D   (num_pins, range);
    ForceI (pins, currentM1D, rangeM1D);
}


void UTL_VI::ForceI (const PinML& pins, const FloatM1D& current, const FloatM1D& range)
{
    IDRIVER_TRACE();
    int num_pins = pins.GetNumPins();
    viPropertyManager->WriteProperty( VI_PR_FORCEI_SETUP, pins, UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_WITH_RANGE_TASK, current, range  ));
}

//-------------------------------------------------------------------------------------------------
// returns the force voltage settings as a one-dimensional multi-site array.
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetForceV (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D forceM1D  (1);
    viPropertyManager->GetProperty(VI_PR_VFORCE,  pin, forceM1D);
    return forceM1D[0];
}

FloatM1D UTL_VI::GetForceV (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D forceM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_VFORCE,  pins, forceM1D);
    return forceM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the force voltage range settings as a one-dimensional multi-site array
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetForceVRange (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D rangeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_VFORCE_RANGE,  pin, rangeM1D);
    return rangeM1D[0];
}

FloatM1D UTL_VI::GetForceVRange (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D rangeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_VFORCE_RANGE,  pins, rangeM1D);
    return rangeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the force current settings as a one-dimensional multi-site array
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetForceI (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D forceM1D  (1);
    viPropertyManager->GetProperty(VI_PR_IFORCE,  pin, forceM1D);
    return forceM1D[0];
}

FloatM1D UTL_VI::GetForceI (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D forceM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_IFORCE,  pins, forceM1D);
    return forceM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the force current range settings as a one-dimensional multi-site array
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetForceIRange (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D rangeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_IFORCE_RANGE,  pin, rangeM1D);
    return rangeM1D[0];
}

FloatM1D UTL_VI::GetForceIRange (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D rangeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_IFORCE_RANGE,  pins, rangeM1D);
    return rangeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the force type.
//-------------------------------------------------------------------------------------------------
VIForceTypeM UTL_VI::GetForceType (const PinM& pin)
{
    IDRIVER_TRACE();
	VIForceTypeM1D typeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_FORCE_TYPE,  pin, typeM1D);
    return typeM1D[0];
}

VIForceTypeM1D UTL_VI::GetForceType (const PinML& pins)
{
    IDRIVER_TRACE();
    VIForceTypeM1D typeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_FORCE_TYPE,  pins, typeM1D);
    return typeM1D;
}

//-------------------------------------------------------------------------------------------------
// defines a value to be passed back when reading results in the case of a timeout.
// It accepts up to a multi-site array of values, which allows each pin and site to return a different
// value. The default value is UTL_FAIL_VALUE. The VI.InitializeMeasure statement reinstates the default.
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetInvalidMeasureValue (const PinML& pins, const FloatM& value)
{
    FloatM1D valueM1D (pins.GetNumPins(), value);
    SetInvalidMeasureValue (pins, valueM1D);
}

void UTL_VI::SetInvalidMeasureValue (const PinML& pins, const FloatM1D& value)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty(VI_PR_INVALID_MEASURE_VALUE, pins, value);
}

//-------------------------------------------------------------------------------------------------
// sets the measure voltage range for the given VI pins
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetMeasureVRange (const PinML& pins, const FloatM&   range)
{
    FloatM1D rangeM1D (pins.GetNumPins(), range);
    SetMeasureVRange (pins, rangeM1D);
}

void UTL_VI::SetMeasureVRange (const PinML& pins, const FloatM1D& range)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins,
										UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_VRANGE_TASK, range ));
}

void UTL_VI::SetMeasureVRange (const PinML& pins, const PinML& refPins, const FloatM& range)
{
    FloatM1D rangeM1D (pins.GetNumPins(), range);
    SetMeasureVRange (pins, refPins, rangeM1D);
}

void UTL_VI::SetMeasureVRange (const PinML& pins, const PinML& refPins, const FloatM1D& range)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins,
										UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_VRANGE_TASK, refPins, range ));
}

//-------------------------------------------------------------------------------------------------
// sets the measure current range for the given VI pins
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetMeasureIRange (const PinML& pins, const FloatM&   range)
{
    FloatM1D rangeM1D (pins.GetNumPins(), range);
    SetMeasureIRange (pins, rangeM1D);
}

void UTL_VI::SetMeasureIRange (const PinML& pins, const FloatM1D& range)
{
    IDRIVER_TRACE();
    if (UTL_DRIVER_MANAGER::IsExtendedValidation())
    {
        VIForceTypeM1D force_type = GetForceType(pins);
        utl_IPinML ipins = UTL_GetInternalPinML (pins);
        ipins.DisableInvalidPins(); // to exclude NULL pins from the iteration
        utl_IPinMLIter piter;
        utl_IREnumM1DIter viter(force_type, piter);
        for (piter = ipins.Begin(); !piter.End(); ++piter)
            if ((*viter) == VI_FORCE_I)
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                                "Changing the measure range in force current mode will be ignored for instruments that share the range circuitry between force and measure.",
                                (*piter), UTL_VOID, __FILE__, __LINE__);
                break;
            }
    }

    viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins,
										UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_IRANGE_TASK, range ));
}

//-------------------------------------------------------------------------------------------------
// sets the number of samples in a measurement
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetMeasureSamples (const PinML& pins, const UnsignedM& samples)
{
    UnsignedM1D samplesM1D (pins.GetNumPins(), samples);
    SetMeasureSamples (pins, samplesM1D);
}

void UTL_VI::SetMeasureSamples (const PinML& pins, const UnsignedM1D& samples)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins,
        UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_SAMPLES_TASK, samples ));
}

//-------------------------------------------------------------------------------------------------
// sets the samples average count in a measurement
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetSamplesAverageCount (const PinML& pins, const UnsignedM& count)
{
    UnsignedM1D countM1D (pins.GetNumPins(), count);
    SetSamplesAverageCount (pins, countM1D);
}

void UTL_VI::SetSamplesAverageCount (const PinML& pins, const UnsignedM1D& count)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins,
        UTL_VI_MEASURE_SETUP_STRUCT(count, UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK ));
}

//-------------------------------------------------------------------------------------------------
// sets the delay between each two samples in a multi-sample measurement
//-------------------------------------------------------------------------------------------------

void UTL_VI::SetMeasureDelay (const PinML& pins, const FloatM& delay)
{
    FloatM1D delayM1D    (pins.GetNumPins(), delay);
    FloatM1D minDelayM1D (pins.GetNumPins(), UTL_VOID);
    SetMeasureDelay (pins, delayM1D, minDelayM1D);
}

void UTL_VI::SetMeasureDelay (const PinML& pins, const FloatM1D& delay)
{
    FloatM1D minDelayM1D (pins.GetNumPins(), UTL_VOID);
    SetMeasureDelay (pins, delay, minDelayM1D);
}

void UTL_VI::SetMeasureDelay (const PinML& pins, const FloatM& delay, const FloatM& minDelay)
{
    FloatM1D delayM1D    (pins.GetNumPins(), delay);
    FloatM1D minDelayM1D (pins.GetNumPins(), minDelay);
    SetMeasureDelay (pins, delayM1D, minDelayM1D);
}


void UTL_VI::SetMeasureDelay (const PinML& pins, const FloatM1D& delay, const FloatM& minDelay)
{
    FloatM1D minDelayM1D (pins.GetNumPins(), minDelay);
    SetMeasureDelay (pins, delay, minDelayM1D);
}


void UTL_VI::SetMeasureDelay (const PinML& pins, const FloatM& delay, const FloatM1D& minDelay)
{
    FloatM1D delayM1D    (pins.GetNumPins(), delay);
    SetMeasureDelay (pins, delayM1D, minDelay);
}


void UTL_VI::SetMeasureDelay (const PinML& pins, const FloatM1D& delay, const FloatM1D& minDelay)
{
    IDRIVER_TRACE();
    BoolM1D autoMeasureDelay(pins.GetNumPins(), delay == UTL_VOID ? true : false);
    viPropertyManager->WriteProperty(VI_PR_SET_AUTO_MEASURE_DELAY, pins, autoMeasureDelay);

    if(delay == UTL_VOID) //if the delay is utl void then use the minimum constraint
    {
        FloatS1D maximumDelay, minimumDelay;
        GetConstraints  (pins, VI_CONSTR_MEASURE_DELAY, maximumDelay, minimumDelay);
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_DELAY_TASK,
                UTL_VOID,
                UTL_VOID,
                UTL_VOID,
                UTL_VOID,
                minimumDelay,
                minDelay));
    }
    else
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_DELAY_TASK,
                UTL_VOID,
                UTL_VOID,
                UTL_VOID,
                UTL_VOID,
                delay,
                minDelay));
}

void UTL_VI::SetMeasureDelay (const PinML& pins, const FloatM& delay, const FloatM& minDelay, const VIMeasureTypeS& measType)
{
    FloatM1D delayM1D    (pins.GetNumPins(), delay);
    FloatM1D minDelayM1D (pins.GetNumPins(), minDelay);
    SetMeasureDelay (pins, delayM1D, minDelayM1D, measType);
}

void UTL_VI::SetMeasureDelay (const PinML& pins, const FloatM1D& delay, const FloatM& minDelay, const VIMeasureTypeS& measType)
{
    FloatM1D minDelayM1D (pins.GetNumPins(), minDelay);
    SetMeasureDelay (pins, delay, minDelayM1D, measType);
}

void UTL_VI::SetMeasureDelay (const PinML& pins, const FloatM& delay, const FloatM1D& minDelay, const VIMeasureTypeS& measType)
{
    FloatM1D delayM1D    (pins.GetNumPins(), delay);
    SetMeasureDelay (pins, delayM1D, minDelay, measType);
}

void UTL_VI::SetMeasureDelay (const PinML& pins, const FloatM1D& delay, const FloatM1D& minDelay, const VIMeasureTypeS& measType)
{
    IDRIVER_TRACE();
    BoolM1D autoMeasureDelay(pins.GetNumPins(), delay == UTL_VOID ? true : false);
    viPropertyManager->WriteProperty(VI_PR_SET_AUTO_MEASURE_DELAY, pins, autoMeasureDelay);
    viPropertyManager->WriteProperty (
        VI_PR_MEASURE_SETUP,
        pins,
        UTL_VI_MEASURE_SETUP_STRUCT(
            UTL_VI_MEASURE_DELAY_TASK,
            measType,
            UTL_VOID,
            UTL_VOID,
            UTL_VOID,
            delay,
            minDelay));
}

//-------------------------------------------------------------------------------------------------
// sets the measure filter mode and bandwidth.
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetMeasureFilter (const PinML& pins, const VIFilterTypeS& type, const FloatM& frequency )
{
    FloatM1D freqM1D (pins.GetNumPins(), frequency);
    SetMeasureFilter (pins, type, freqM1D);
}

void UTL_VI::SetMeasureFilter (const PinML& pins, const VIFilterTypeS& type, const FloatM1D& frequency )
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins,
										UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_FILTER_TASK, type, frequency ));
}

//-------------------------------------------------------------------------------------------------
// initializes the measure setup with the default values
//-------------------------------------------------------------------------------------------------
void UTL_VI::InitializeMeasure (const PinML& pins)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_MEASURE_METHOD, MeasureMethodS(MEASURE_PARALLEL));
    viPropertyManager->WriteProperty(VI_PR_MEASURE_INITIALIZE, pins, 1);
}


//-------------------------------------------------------------------------------------------------
// This statement clears the measurement FIFO. It should be used with VI.StartMeasure and
// VI.StartMeasureDiff to start a new series of measurements
//-------------------------------------------------------------------------------------------------
void UTL_VI::ClearMeasurements (const PinML& pins)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_MEASURE_CLEAR, pins, 1 );
}

//-------------------------------------------------------------------------------------------------
// These statements allow for triggered measurements when the VI instrument needs to be armed
// first, then a trigger needs to be produced, and the results can be read after that.
//-------------------------------------------------------------------------------------------------
void UTL_VI::StartMeasure (
    const PinML& pins, 
    const VIMeasureTypeS& type,
    const VIMeasureModeM& mode)
{
    int num_pins = pins.GetNumPins();
    VIMeasureModeM1D modeM1D    (num_pins, mode);
    StartMeasure (pins, type, modeM1D);
}

void UTL_VI::StartMeasure (
    const PinML& pins, 
    const VIMeasureTypeS& type,
    const VIMeasureModeM1D& mode)
{
    IDRIVER_TRACE();
    //Wait for system delays
    viDelayManager->WaitForSystem();
    viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins,
        UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_ATOMIC_MEASURE_START_TASK, type, mode )); 
}


void UTL_VI::StartMeasure (
    const PinML& pins, 
    const VIMeasureTypeS& type,
    const VIMeasureModeM& mode,
    const FloatM& range, 
    const UnsignedM& samples,
    const FloatM& delay)
{
    int num_pins = pins.GetNumPins();
    VIMeasureModeM1D modeM1D    (num_pins, mode);
    FloatM1D         rangeM1D   (num_pins, range);
    UnsignedM1D      samplesM1D (num_pins, samples);
    FloatM1D         delayM1D   (num_pins, delay);
    StartMeasure (pins, type, modeM1D, rangeM1D, samplesM1D, delayM1D);
}

void UTL_VI::StartMeasure (
    const PinML& pins, 
    const VIMeasureTypeS& type,
    const VIMeasureModeM1D& mode,
    const FloatM1D& range,
    const UnsignedM1D& samples,
    const FloatM1D& delay)
{
    IDRIVER_TRACE();
    //Wait for system delays	
    viDelayManager->WaitForSystem();
    BoolM1D autoMeasureDelay(pins.GetNumPins(), delay == UTL_VOID ? true : false);
    viPropertyManager->WriteProperty(VI_PR_SET_AUTO_MEASURE_DELAY, pins, autoMeasureDelay);
    if(delay == UTL_VOID) //if the delay is utl void then use the min constraint
    {
        FloatS1D maxDelay, minDelay;
        GetConstraints  (pins, VI_CONSTR_MEASURE_DELAY, maxDelay, minDelay);
    	viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_TASK,
                type,
                mode,
                range,
                samples,
                minDelay));
    }
    else
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_TASK,
                type,
                mode,
                range,
                samples,
                delay,
                delay));
}

void UTL_VI::StartMeasure (
    const PinML& pins, 
    const VIMeasureTypeS& type,
    const VIMeasureModeM& mode,
    const FloatM& range, 
    const UnsignedM& samples,
    const FloatM& delay,
    const UnsignedM& samplesAverageCount)
{
    int num_pins = pins.GetNumPins();
    VIMeasureModeM1D modeM1D    (num_pins, mode);
    FloatM1D         rangeM1D   (num_pins, range);
    UnsignedM1D      samplesM1D (num_pins, samples);
    FloatM1D         delayM1D   (num_pins, delay);
    UnsignedM1D      samplesAverageCountM1D  (num_pins, samplesAverageCount);
    StartMeasure (pins, type, modeM1D, rangeM1D, samplesM1D, delayM1D, samplesAverageCountM1D);
}

void UTL_VI::StartMeasure (
    const PinML& pins, 
    const VIMeasureTypeS& type,
    const VIMeasureModeM1D& mode,
    const FloatM1D& range,
    const UnsignedM1D& samples,
    const FloatM1D& delay,
    const UnsignedM1D& samplesAverageCount)
{
    IDRIVER_TRACE();
    //Wait for system delays	
    viDelayManager->WaitForSystem();
    BoolM1D autoMeasureDelay(pins.GetNumPins(), delay == UTL_VOID ? true : false);
    viPropertyManager->WriteProperty(VI_PR_SET_AUTO_MEASURE_DELAY, pins, autoMeasureDelay);
    if(delay == UTL_VOID) //if the delay is utl void then use the min constraint
    {
        FloatS1D maxDelay, minDelay;
        GetConstraints  (pins, VI_CONSTR_MEASURE_DELAY, maxDelay, minDelay);
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_TASK,
                type,
                mode,
                range,
                samples,
                minDelay,
                samplesAverageCount));
    }
    else
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_TASK,
                type,
                mode,
                range,
                samples,
                delay,
                samplesAverageCount,
                delay)); 
}

//-------------------------------------------------------------------------------------------------
// These statements allow for triggered differential measurements when the VI instrument needs
// to be armed first, then a trigger needs to be produced, and the results can be read after that.
//-------------------------------------------------------------------------------------------------
void UTL_VI::StartMeasureDiff (
    const PinML& pins,
    const PinML& refPins,
    const VIMeasureTypeS& type,
    const VIMeasureModeM& mode)
{
    int num_pins = pins.GetNumPins();
    VIMeasureModeM1D modeM1D    (num_pins, mode); 
    StartMeasureDiff (pins, refPins, type, modeM1D);
}

void UTL_VI::StartMeasureDiff (
    const PinML& pins,
    const PinML& refPins,
    const VIMeasureTypeS& type,
    const VIMeasureModeM1D& mode)
{
    IDRIVER_TRACE();
     //Wait for system delays
    viDelayManager->WaitForSystem();   
    UTL_VI::SetCurrentRefPins(refPins);

    viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins,
        UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK, type, mode, refPins )); 
}


void UTL_VI::StartMeasureDiff (
    const PinML& pins,
    const PinML& refPins,
    const VIMeasureTypeS& type,
    const VIMeasureModeM& mode,
    const FloatM& range,
    const UnsignedM& samples,
    const FloatM& delay)
{
    int num_pins = pins.GetNumPins();
    VIMeasureModeM1D modeM1D    (num_pins, mode); 
    FloatM1D         rangeM1D   (num_pins, range);
    UnsignedM1D      samplesM1D (num_pins, samples);
    FloatM1D         delayM1D   (num_pins, delay);
    StartMeasureDiff (pins, refPins, type, modeM1D, rangeM1D, samplesM1D, delayM1D);
}

void UTL_VI::StartMeasureDiff (
    const PinML& pins,
    const PinML& refPins,
    const VIMeasureTypeS& type,
    const VIMeasureModeM1D& mode,
    const FloatM1D& range,
    const UnsignedM1D& samples,
    const FloatM1D& delay)
{
    IDRIVER_TRACE();
    //Wait for system delays
    viDelayManager->WaitForSystem();
    UTL_VI::SetCurrentRefPins(refPins);

    BoolM1D autoMeasureDelay(pins.GetNumPins(), delay == UTL_VOID ? true : false);
    viPropertyManager->WriteProperty(VI_PR_SET_AUTO_MEASURE_DELAY, pins, autoMeasureDelay);

    if(delay == UTL_VOID) //if the delay is utl void then use the min constraint
    {
        FloatS1D maxDelay, minDelay;
        GetConstraints  (pins, VI_CONSTR_MEASURE_DELAY, maxDelay, minDelay);
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_DIFF_TASK,
                type,
                mode,
                range,
                samples,
                minDelay,
                refPins)); 
    }
    else
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_DIFF_TASK,
                type,
                mode,
                range,
                samples,
                delay,
                refPins,
                delay)); 
}

void UTL_VI::StartMeasureDiff (
    const PinML& pins,
    const PinML& refPins,
    const VIMeasureTypeS& type,
    const VIMeasureModeM& mode,
    const FloatM& range,
    const UnsignedM& samples,
    const FloatM& delay,
    const UnsignedM& samplesAverageCount)
{
    int num_pins = pins.GetNumPins();
    VIMeasureModeM1D modeM1D    (num_pins, mode); 
    FloatM1D         rangeM1D   (num_pins, range);
    UnsignedM1D      samplesM1D (num_pins, samples);
    FloatM1D         delayM1D   (num_pins, delay);
    UnsignedM1D      samplesAverageCountM1D  (num_pins, samplesAverageCount);
    StartMeasureDiff (pins, refPins, type, modeM1D, rangeM1D, samplesM1D, delayM1D, samplesAverageCountM1D);
}

void UTL_VI::StartMeasureDiff (
    const PinML& pins,
    const PinML& refPins,
    const VIMeasureTypeS& type,
    const VIMeasureModeM1D& mode,
    const FloatM1D& range,
    const UnsignedM1D& samples,
    const FloatM1D& delay,
    const UnsignedM1D& samplesAverageCount)
{
    IDRIVER_TRACE();
    //Wait for system delays
    viDelayManager->WaitForSystem();
    UTL_VI::SetCurrentRefPins(refPins);
		
    BoolM1D autoMeasureDelay(pins.GetNumPins(), delay == UTL_VOID ? true : false);
    viPropertyManager->WriteProperty(VI_PR_SET_AUTO_MEASURE_DELAY, pins, autoMeasureDelay);

    if(delay == UTL_VOID) //if the delay is utl void then use the min constraint
    {
        FloatS1D maxDelay, minDelay;
        GetConstraints  (pins, VI_CONSTR_MEASURE_DELAY, maxDelay, minDelay);
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_DIFF_TASK,
                type,
                mode,
                range,
                samples,
                minDelay,
                refPins,
                samplesAverageCount)); 
    }
    else
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_DIFF_TASK,
                type,
                mode,
                range,
                samples,
                delay,
                refPins,
                samplesAverageCount,
                delay)); 
}


//-------------------------------------------------------------------------------------------------
// returns the value that is to be passed back when reading results in the case of a timeout
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetInvalidMeasureValue (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D iValueM1D  (1);
    viPropertyManager->GetProperty(VI_PR_INVALID_MEASURE_VALUE,  pin, iValueM1D);
    return iValueM1D[0];
}

FloatM1D UTL_VI::GetInvalidMeasureValue (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D iValueM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_INVALID_MEASURE_VALUE,  pins, iValueM1D);
    return iValueM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the measure voltage range settings as a one-dimensional multi-site array
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetMeasureVRange (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D rangeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_MEASURE_VRANGE,  pin, rangeM1D);
    return rangeM1D[0];
}

FloatM1D UTL_VI::GetMeasureVRange (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D rangeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_MEASURE_VRANGE,  pins, rangeM1D);
    return rangeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the measure current range settings as a one-dimensional multi-site array.
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetMeasureIRange (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D rangeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_MEASURE_IRANGE,  pin, rangeM1D);
    return rangeM1D[0];
}

FloatM1D UTL_VI::GetMeasureIRange (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D rangeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_MEASURE_IRANGE,  pins, rangeM1D);
    return rangeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the number of requested samples in a measurement.
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_VI::GetMeasureSamples (const PinM& pin)
{
    IDRIVER_TRACE();
    UnsignedM1D samplesM1D  (1);
    viPropertyManager->GetProperty(VI_PR_MEASURE_SAMPLES, pin, samplesM1D);
    return samplesM1D[0];
}

UnsignedM1D UTL_VI::GetMeasureSamples (const PinML& pins)
{
    IDRIVER_TRACE();
    UnsignedM1D samplesM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_MEASURE_SAMPLES, pins, samplesM1D);
    return samplesM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the requested samples average count in a measurement.
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_VI::GetSamplesAverageCount (const PinM& pin)
{
    IDRIVER_TRACE();
    UnsignedM1D countM1D  (1);
    viPropertyManager->GetProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, pin, countM1D);
    return countM1D[0];
}

UnsignedM1D UTL_VI::GetSamplesAverageCount (const PinML& pins)
{
    IDRIVER_TRACE();
    UnsignedM1D countM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, pins, countM1D);
    return countM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the delay between each two samples in a multi-sample measurement
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetMeasureDelay (const PinM& pin)
{
    IDRIVER_TRACE();
    return GetMeasureDelay(pin, false);
}

FloatM1D UTL_VI::GetMeasureDelay (const PinML& pins)
{
    IDRIVER_TRACE();
    return GetMeasureDelay(pins, false);
}


FloatM UTL_VI::GetMeasureDelay (const PinM& pin, bool isMinDelay)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D  (1);
    if (isMinDelay)
        viPropertyManager->GetProperty(VI_PR_MEASURE_MIN_DELAY, pin, valueM1D);
    else
        viPropertyManager->GetProperty(VI_PR_MEASURE_DELAY, pin, valueM1D);
 
    return valueM1D[0];
}

FloatM1D UTL_VI::GetMeasureDelay (const PinML& pins, bool isMinDelay)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D  (pins.GetNumPins());
    if (isMinDelay)
        viPropertyManager->GetProperty(VI_PR_MEASURE_MIN_DELAY, pins, valueM1D);
    else
        viPropertyManager->GetProperty(VI_PR_MEASURE_DELAY, pins, valueM1D);
    return valueM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the measure filter type
//-------------------------------------------------------------------------------------------------
VIFilterTypeM  UTL_VI::GetMeasureFilterType (const PinM& pin)
{
    IDRIVER_TRACE();
    VIFilterTypeM1D typeM1D(1);
    viPropertyManager->GetProperty(VI_PR_MEASURE_FILTER_TYPE, pin, typeM1D );
    return typeM1D[0];
}

VIFilterTypeM1D UTL_VI::GetMeasureFilterType (const PinML& pins)
{
    IDRIVER_TRACE();
    VIFilterTypeM1D typeM1D(pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_MEASURE_FILTER_TYPE, pins, typeM1D );
    return typeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the measure filter frequency
//-------------------------------------------------------------------------------------------------
FloatM  UTL_VI::GetMeasureFilterFrequency (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D frequencyM1D(1);
    viPropertyManager->GetProperty(VI_PR_MEASURE_FILTER_FREQUENCY, pin, frequencyM1D );
    return frequencyM1D[0];
}

FloatM1D UTL_VI::GetMeasureFilterFrequency (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D frequencyM1D(pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_MEASURE_FILTER_FREQUENCY, pins, frequencyM1D );
    return frequencyM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the last measure type
//-------------------------------------------------------------------------------------------------
VIMeasureTypeM  UTL_VI::GetMeasureType (const PinM& pin)
{
    IDRIVER_TRACE();
    VIMeasureTypeM1D typeM1D(1);
    viPropertyManager->GetProperty(VI_PR_MEASURE_TYPE, pin, typeM1D);
    return typeM1D[0];
}

VIMeasureTypeM1D UTL_VI::GetMeasureType (const PinML& pins)
{
    IDRIVER_TRACE();
    VIMeasureTypeM1D typeM1D(pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_MEASURE_TYPE, pins, typeM1D);
    return typeM1D;
}

//-------------------------------------------------------------------------------------------------
// sets the measure method. It affects the following statements:
// VI.MeasureVAverage, VI.MeasureVSamples, VI.MeasureVdiffAverage,
// VI.MeasureVdiffSamples, VI.MeasureIAverage, VI.MeasureISamples
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetMeasureMethod (const MeasureMethodS& mode)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_MEASURE_METHOD, mode);
}

MeasureMethodS UTL_VI::GetMeasureMethod ()
{
    IDRIVER_TRACE();
	MeasureMethodS methodS;
    viPropertyManager->GetProperty(VI_PR_MEASURE_METHOD, methodS);
	return methodS;
}

//-------------------------------------------------------------------------------------------------
// This statement returns the last measure mode. The result is irrelevant if no measurement has
// been performed yet.
//-------------------------------------------------------------------------------------------------
VIMeasureModeM UTL_VI::GetMeasureMode (const PinM& pin)
{
    IDRIVER_TRACE();
    VIMeasureModeM1D modeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_MEASURE_MODE, pin,  modeM1D);
    return modeM1D[0];
}

VIMeasureModeM1D UTL_VI::GetMeasureMode (const PinML& pins)
{
    IDRIVER_TRACE();
    VIMeasureModeM1D modeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_MEASURE_MODE, pins,  modeM1D);
    return modeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the reference pins used in the last differential measurement.
//-------------------------------------------------------------------------------------------------
const PinML& UTL_VI::GetMeasureRefPins   (void)
{
    IDRIVER_TRACE();
 //we do not have a property here we just take the refPin from a stored variable
	return UTL_VI::GetCurrentRefPins();
}

//-------------------------------------------------------------------------------------------------
// This statement measures the average voltage on the given pins and returns the result. It
// requires all measurement setup parameters (range, samples, delay, etc.) to be set prior to the
// measurement. The VI.InitializeMeasure method can be used to establish the default settings.
//-------------------------------------------------------------------------------------------------
void UTL_VI::MeasureVAverage (const PinM& pin, FloatM& Results  ,const FloatM& simValue)
{
	//for performance reasons we call the floatM1D version
    FloatM1D sim_arr (1, simValue);
    FloatM1D ResultsM1D (1);	
    MeasureVAverage (pin, ResultsM1D, sim_arr);
	Results = ResultsM1D[0];
}

void UTL_VI::MeasureVAverage (const PinML& pins, FloatM1D& Results, const FloatM& simValue)

{
    FloatM1D sim_arr (pins.GetNumPins(), simValue);
    MeasureVAverage (pins, Results, sim_arr);
}

void UTL_VI::MeasureVAverage (const PinML& pins, FloatM1D& Results, const FloatM1D& simValue)
{
    IDRIVER_TRACE();
    ClearMeasurements (pins);
	int arraySize = Results.GetSize(1);
	if(arraySize == 0 )
	{
		Results.Resize(pins.GetNumPins());	
	}
	// Wait for the system delays to expire. If the user has had a  wait previously, that has 
	// already caused the queued system delays to expire before waiting for the user wait.
	viDelayManager->WaitForSystem();
    
	// Tell it to start the measure. This structure-based property does all kinds of measure 
	// setups and measures with more or less arguments.
	viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins, UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_VAVERAGE_TASK));

	// Define a variable to hold the result. Make sure you set the units
	// if you know them:
	viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_AVERAGE, pins, Results, simValue);
	Results.SetUnits("V"); 


}

//-------------------------------------------------------------------------------------------------
// this function is used by MeasureSamples to create a 2-D array to be passed back
//-------------------------------------------------------------------------------------------------
static int GetMaxM2DSize (const PinML& pins)
{
    unsigned int maxSamples = 0;
    UnsignedM1D samplesM1D = UTL_VI::GetMeasureSamples (pins);

    for (int i = 0; i < pins.GetNumPins(); i++)
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
           unsigned int sample = samplesM1D[*siter][i];
           if (sample > maxSamples)
               maxSamples = sample;
        }
    return (int) maxSamples;
}

//-------------------------------------------------------------------------------------------------
// this function is used by ReadMeasureSamples to create a 2-D array to be passed back
//-------------------------------------------------------------------------------------------------
static int GetMaxM2DComplexSize (const PinML& pins)
{
    const int numPins(pins.GetNumPins());
    int maxSamples(GetMaxM2DSize(pins));

    VIMeasureTypeM1D typeM1D(numPins);
    viPropertyManager->GetProperty(VI_PR_MEASURE_TYPE, pins, typeM1D);

    SiteIter siter(ActiveSites.Begin());
    const VIMeasureTypeS mtype(typeM1D[*siter][0]);
    //const BoolM1D equal = typeM1D.Equal(mtype);  // error: call of overloaded 'Equal(const VIMeasureTypeS&)' is ambiguous
    BoolM1D equal = typeM1D.Equal(typeM1D[*siter][0]);
    if (equal.AnyEqual(false))
    {
        // Non-scalar measurement type
        bool done(false);
        for (int i(0); !done && (i < numPins); ++i)
        {
            for (; !done && !siter.End(); ++siter)
            {
               switch ( typeM1D[*siter][i] ) {
               case VI_MEASURE_V_I :
               case VI_MEASURE_I_VDIFF :
                  maxSamples *= 2;
                  done = true;
                  break;
               default :
                  break;
               }
            }
        }
    } else {
        // Scalar measurement type
        switch ( mtype ) {
        case VI_MEASURE_V_I :
        case VI_MEASURE_I_VDIFF :
           maxSamples *= 2;
           break;
        default :
           break;
        }
    }

    return maxSamples;
}

//-------------------------------------------------------------------------------------------------
// this function is used by MeasureWaveform to create a 2-D array to be passed back
//-------------------------------------------------------------------------------------------------
static int GetMaxMWF2DSize (const PinML& pins)
{
    UnsignedM1D mwfcM1D;
    UTL_VI::ReadMeasureWaveformCount (pins, mwfcM1D, 0);

    unsigned int maxMWFC = 0;
    for (int i = 0; i < pins.GetNumPins(); i++) {
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
           unsigned int mwfc = mwfcM1D[*siter][i];
           if (mwfc > maxMWFC)
               maxMWFC = mwfc;
        }
    }
    return (int) maxMWFC;
}

//-------------------------------------------------------------------------------------------------
// This statement takes multiple voltage samples on the given pins and returns them in a twodimensional
// multi-site array. The first dimension corresponds to the pin index and the second
// one is the sample index. It requires all measurement setup parameters (range, samples, delay,
// trigger, etc.) to be set prior to the measurement. The VI.InitializeMeasure method can be used
// to establish the default settings.
//-------------------------------------------------------------------------------------------------
void UTL_VI::MeasureVSamples (const PinM& pin, FloatM1D& Results, const FloatM& simValue)
{
    PinML pins = pin;
	int numPins = pins.GetNumPins();
    int arraySize = Results.GetSize(1);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DSize (pins);
		Results.Resize(arraySize);	
	}
    FloatM2D ResultsM2D (numPins, arraySize);
    FloatM2D simValueM2D (numPins, arraySize, simValue);    
    MeasureVSamples (pins, ResultsM2D, simValueM2D);
    Results = ResultsM2D[0];  
}

void UTL_VI::MeasureVSamples (const PinM& pin, FloatM1D& Results, const FloatM1D& simValue)
{
    PinML pins = pin;
	int numPins = pins.GetNumPins();
    int arraySize = Results.GetSize(1);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DSize (pins);
		Results.Resize(arraySize);	
	}	
    FloatM2D ResultsM2D (numPins, arraySize);
    FloatM2D simValueM2D(simValue);  //does this destroy the UTL_VOID if passed?
    MeasureVSamples (pins, ResultsM2D, simValueM2D);
    Results = ResultsM2D[0];
}

void UTL_VI::MeasureVSamples (const PinML& pins, FloatM2D& Results, const  FloatM&  simValue)
{    
	int numPins = pins.GetNumPins();
    int arraySize = Results.GetSize(1);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DSize (pins);
		Results.Resize(numPins, arraySize);
	}
  	FloatM2D simValueM2D ( numPins, arraySize, simValue);
    MeasureVSamples (pins, Results, simValueM2D);
}

void UTL_VI::MeasureVSamples (const PinML& pins, FloatM2D& Results, const FloatM2D& simValue)
{
    IDRIVER_TRACE();
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(Results.GetSize(1) == 0 )
	{
		Results.Resize(pins.GetNumPins(), GetMaxM2DSize (pins));	
	}
    ClearMeasurements (pins);
    SITE firstSite = ActiveSites.Begin().GetValue();    

	FloatM2D	locValue = simValue;		//	can't modify passed in array as it is const
	if ( LTXC::Core::TesterBusIf::isSimMode() )		//	don't waste time on a tester
	{
		UnsignedM1D measSamples = GetMeasureSamples( pins );
		if ( (locValue.GetSize( 1 ) > 0) && (locValue.GetSize( 1 ) > measSamples) )
		{
			int		origSize = locValue.GetSize( 1 );
			locValue.Resize( pins.GetNumPins(), measSamples[ firstSite ][ 0 ] );
			locValue.Resize( pins.GetNumPins(), origSize );
		}
	}

	// Wait for the system delays to expire. If the user has had a  wait previously, that has 
	// already caused the queued system delays to expire before waiting for the user wait.
	viDelayManager->WaitForSystem();
    
	// Tell it to start the measure. This structure-based property does all kinds of measure 
	// setups and measures with more or less arguments.
	viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins, UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_VSAMPLES_TASK));
    viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_SAMPLES, pins, Results, locValue);  

}

//-------------------------------------------------------------------------------------------------
// This statement measures the average differential voltage between the given pairs of pins and
// returns the result. Each pair of pins has to belong to the same board. The statement requires all
// measurement setup parameters (range, samples, delay, trigger, etc.) to be set for the first pin
// group (Pins) prior to the measurement. The VI.InitializeMeasure method can be used to
// establish the default settings. Both pin lists have to have the same length.
//-------------------------------------------------------------------------------------------------
void UTL_VI::MeasureVdiffAverage (const PinM& pin, const PinM& refPin, FloatM& Results, const FloatM& simValue)
{
    PinML pins    = pin;
    PinML refPins = refPin;
	int numPins = pins.GetNumPins();	
    FloatM1D resultsM1D (numPins);
    FloatM1D simValueM1D (numPins, simValue);
    MeasureVdiffAverage (pins, refPins, resultsM1D, simValueM1D);
	Results = resultsM1D[0];
}

void UTL_VI::MeasureVdiffAverage (const PinML& pins, const PinML& refPins, FloatM1D& Results, const FloatM& simValue)
{
    FloatM1D simValueM1D (pins.GetNumPins(), simValue);
    MeasureVdiffAverage (pins, refPins, Results, simValueM1D);
}

void UTL_VI::MeasureVdiffAverage (const PinML& pins, const PinML& refPins, FloatM1D& Results, const FloatM1D& simValue)
{
    IDRIVER_TRACE();
	UTL_VI::SetCurrentRefPins(refPins);
	int arraySize = Results.GetSize(1);
	if(arraySize == 0 )
	{
		Results.Resize(pins.GetNumPins());	
	}

	// Wait for the system delays to expire. If the user has had a  wait previously, that has 
	// already caused the queued system delays to expire before waiting for the user wait.
	viDelayManager->WaitForSystem();
    
	// Tell it to start the measure. This structure-based property does all kinds of measure 
	// setups and measures with more or less arguments.
	viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins, UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_VDIFF_AVERAGE_TASK, refPins));

	Results.SetUnits("V");
    viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_AVERAGE, pins, Results, simValue);

}

//-------------------------------------------------------------------------------------------------
// This statement takes multiple differential voltage samples on the given pairs of pins and returns
// them in a two-dimensional multi-site array. The first dimension corresponds to the pin index and
// the second one is the sample index. Each pair of pins has to belong to the same board. The
// statement requires all measurement setup parameters (range, samples, delay, trigger, etc.) to
// be set for the first pin group (Pins) prior to the measurement. The VI.InitializeMeasure method
// can be used to establish the default settings. Both pin lists have to have the same length.
//-------------------------------------------------------------------------------------------------
void UTL_VI::MeasureVdiffSamples (const PinM& pin, const PinM& refPin, FloatM1D& Results, const FloatM& simValue)
{
    PinML pins = pin;
    PinML refPins = refPin;
	int numPins = pins.GetNumPins();
    int arraySize = Results.GetSize(1);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DSize (pins);
		Results.Resize(arraySize);
	}
    FloatM2D resultsM2D (numPins, arraySize);
    FloatM2D simValueM2D (numPins, arraySize, simValue);   
    MeasureVdiffSamples (pins, refPins, resultsM2D, simValueM2D);
	Results =  resultsM2D[0];
}

void UTL_VI::MeasureVdiffSamples (const PinM& pin, const PinM& refPin, FloatM1D& Results, const FloatM1D& simValue)
{
    PinML pins = pin;
    PinML refPins = refPin;
	int numPins = pins.GetNumPins();
    int arraySize = Results.GetSize(1);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DSize (pins);
		Results.Resize(arraySize);
	}
    FloatM2D resultsM2D (numPins, arraySize);
    FloatM2D simValueM2D (simValue);  
    MeasureVdiffSamples (pins, refPins, resultsM2D, simValueM2D);
	Results =  resultsM2D[0];	
}

void UTL_VI::MeasureVdiffSamples (const PinML& pins, const PinML& refPins, FloatM2D& Results, const FloatM&  simValue)
{
	int numPins = pins.GetNumPins();
    int arraySize = Results.GetSize(1);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DSize (pins);
		Results.Resize(numPins, arraySize);
	}
    FloatM2D simValueM2D (numPins, arraySize, simValue);  
    MeasureVdiffSamples (pins, refPins, Results, simValueM2D);
}

void UTL_VI::MeasureVdiffSamples (const PinML& pins, const PinML& refPins, FloatM2D& Results, const FloatM2D& simValue)
{
    IDRIVER_TRACE();
    ClearMeasurements (pins);
	UTL_VI::SetCurrentRefPins(refPins);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(Results.GetSize(1) == 0 )
	{
		Results.Resize(pins.GetNumPins(), GetMaxM2DSize (pins));	
	}
	// Wait for the system delays to expire. If the user has had a  wait previously, that has 
	// already caused the queued system delays to expire before waiting for the user wait.
	viDelayManager->WaitForSystem();
    
	// Tell it to start the measure. This structure-based property does all kinds of measure 
	// setups and measures with more or less arguments.
	viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins,
		UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_VDIFF_SAMPLES_TASK, refPins));

    viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_SAMPLES, pins, Results, simValue);
}

//-------------------------------------------------------------------------------------------------
// This statement measures the average current through the given pins and returns the result. It
// requires all measurement setup parameters (range, samples, delay, trigger, etc.) to be set prior
// to the measurement.
//-------------------------------------------------------------------------------------------------
void UTL_VI::MeasureIAverage (const PinM& pin, FloatM& Results, const FloatM& simValue)
{
    PinML pins = pin;
	int numPins = pins.GetNumPins();
    FloatM1D resultsM1D (numPins);
    FloatM1D simValueM1D (numPins, simValue);
    MeasureIAverage (pins, resultsM1D, simValueM1D);
    Results = resultsM1D[0];
}

void UTL_VI::MeasureIAverage (const PinML& pins, FloatM1D& Results, const FloatM& simValue)
{
   int num_pins = pins.GetNumPins();
    FloatM1D simValueM1D (num_pins, simValue);
    MeasureIAverage (pins, Results, simValueM1D);
}

void UTL_VI::MeasureIAverage (const PinML& pins, FloatM1D& Results, const FloatM1D& simValue)
{
    IDRIVER_TRACE();
    PinML refPins;      // Used to clear previous reference pin property.
    ClearMeasurements (pins);
	int arraySize = Results.GetSize(1);
	if(arraySize == 0 )
	{
		Results.Resize(pins.GetNumPins());	
	}
	// Wait for the system delays to expire. If the user has had a  wait previously, that has 
	// already caused the queued system delays to expire before waiting for the user wait.
	viDelayManager->WaitForSystem();
    
	// Tell it to start the measure. This structure-based property does all kinds of measure 
	// setups and measures with more or less arguments.
	viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins,
		UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_IAVERAGE_TASK));

	Results.SetUnits("A"); 
    viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_AVERAGE, pins, Results, simValue);
}

//-------------------------------------------------------------------------------------------------
// This statement takes multiple current samples on the given pins and returns them in a twodimensional
// multi-site array. The first dimension corresponds to the pin index and the second
// one is the sample index. It requires all measurement setup parameters (range, samples, delay,
// trigger, etc.) to be set prior to the measurement. The VI.InitializeMeasure method can be used
// to establish the default settings.
//-------------------------------------------------------------------------------------------------


void UTL_VI::MeasureISamples (const PinM& pin, FloatM1D& Results, const FloatM& simValue)
{
    PinML pins = pin;
	int numPins = pins.GetNumPins();
    int arraySize = Results.GetSize(1);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DSize (pins);
		Results.Resize(arraySize);
	}
    FloatM2D resultsM2D (numPins, arraySize);
    FloatM2D simValueM2D (numPins, arraySize, simValue);   
    MeasureISamples (pins, resultsM2D, simValueM2D);
    Results = resultsM2D[0];
}


void UTL_VI::MeasureISamples (const PinM& pin, FloatM1D& Results, const FloatM1D& simValue)
{
    PinML pins = pin;
	int numPins = pins.GetNumPins();
    int arraySize = Results.GetSize(1);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DSize (pins);
		Results.Resize(arraySize);
	}
    FloatM2D resultsM2D (numPins, arraySize);
    FloatM2D simValueM2D (simValue);   
    MeasureISamples ((PinML)pins, resultsM2D, simValueM2D);
	Results = resultsM2D[0];
}

void UTL_VI::MeasureISamples (const PinML& pins, FloatM2D& Results, const FloatM& simValue)
{
	int numPins = pins.GetNumPins();
    int arraySize = Results.GetSize(1);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DSize (pins);
		Results.Resize(numPins, arraySize);
	}
    FloatM2D simValueM2D (numPins, arraySize, simValue);   
    MeasureISamples (pins, Results, simValueM2D);
}


void UTL_VI::MeasureISamples (const PinML& pins, FloatM2D& Results, const FloatM2D& simValue)
{
    IDRIVER_TRACE();
    PinML refPins;      // Used to clear previous reference pin property.
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(Results.GetSize(1) == 0 )
	{
		Results.Resize(pins.GetNumPins(), GetMaxM2DSize (pins));	
	}
    ClearMeasurements (pins);

	FloatM2D	locValue = simValue;		//	can't modify passed in array as it is const
    SITE firstSite = ActiveSites.Begin().GetValue();    
	if ( LTXC::Core::TesterBusIf::isSimMode() )		//	don't waste time on a tester
	{
		UnsignedM1D measSamples = GetMeasureSamples( pins );
		if ( (locValue.GetSize( 1 ) > 0) && (locValue.GetSize( 1 ) > measSamples) )
		{
			int		origSize = locValue.GetSize( 1 );
			locValue.Resize( pins.GetNumPins(), measSamples[ firstSite ][ 0 ] );
			locValue.Resize( pins.GetNumPins(), origSize );
		}
	}

	// Wait for the system delays to expire. If the user has had a  wait previously, that has 
	// already caused the queued system delays to expire before waiting for the user wait.
	viDelayManager->WaitForSystem();
    
	// Tell it to start the measure. This structure-based property does all kinds of measure 
	// setups and measures with more or less arguments.
	viPropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins,
		UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_ISAMPLES_TASK));
    viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_SAMPLES, pins, Results, locValue);
}

//-------------------------------------------------------------------------------------------------
// This statement must be used in conjunction with VI.StartMeasure and VI.StartMeasureDiff to
// wait for the measurement to complete and return an average value for each pin/site.
//-------------------------------------------------------------------------------------------------

void UTL_VI::ReadMeasureAverage (const PinM& pin, FloatM& Results, const FloatM& simValue)
{
	PinML pins = pin;
	FloatM1D ResultsM1D  (1);
	FloatM1D simValueM1D (1, simValue);
    ReadMeasureAverage(pins, ResultsM1D, simValueM1D);
	Results = ResultsM1D[0];

}

void UTL_VI::ReadMeasureAverage (const PinML& pins, FloatM1D& Results, const FloatM& simValue)
{
	int num_pins = pins.GetNumPins();
	FloatM1D simValueM1D (num_pins, simValue);
    ReadMeasureAverage(pins, Results, simValueM1D);
}


void UTL_VI::ReadMeasureAverage (const PinML& pins, FloatM1D& Results, const FloatM1D& simValue)
{
    IDRIVER_TRACE();
	int arraySize = Results.GetSize(1); 		
	if(arraySize == 0 ) 						
	{											
		Results.Resize(pins.GetNumPins());		
	}											
	
    viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_AVERAGE, pins, Results, simValue);
}

//-------------------------------------------------------------------------------------------------
// This statement must be used in conjunction with VI.StartMeasure and VI.StartMeasureDiff to
// wait for the measurement to complete and return a ganged value for each site, i.e. a sum of the
// values for all pins.
//-------------------------------------------------------------------------------------------------
void UTL_VI::ReadMeasureGanged (const PinML& pins, FloatM& Results, const FloatM& simValue)
{
    IDRIVER_TRACE();
    int num_pins = pins.GetNumPins();

    VIMeasureTypeM1D typeM1D(num_pins);
    viPropertyManager->GetProperty(VI_PR_MEASURE_TYPE, pins, typeM1D);

    SITE firstSite = ActiveSites.Begin().GetValue();
    BoolM1D equal = typeM1D.Equal(typeM1D[firstSite][0]);
    if (equal.AnyEqual(false))
    {
        std::stringstream errorStr;
        errorStr << "Error detected by VI::ReadMeasureGanged(); Pins must be the same measurement type.";
        UTL_ReportError (UTL_ERR_TYPE_MISMATCH, errorStr.str().c_str(), UTL_VOID, NO_SITES, "Measure Types", typeM1D, "Pins", pins, __FILE__, __LINE__); 
        return;
    }

    if (viPropertyManager->GetSimulation() && (simValue != UTL_VOID)) {
        Results = simValue;
        return;
    }

    FloatM1D simValueM1D(num_pins);
    if (!simValue.Valid())
        simValueM1D = UTL_VOID;
    else
        simValueM1D = simValue / num_pins;

    FloatM1D iValueM1D(num_pins);
    viPropertyManager->GetProperty(VI_PR_INVALID_MEASURE_VALUE, pins, iValueM1D);

    FloatM1D ResultsM1D(num_pins);
    viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_AVERAGE, pins, ResultsM1D, simValueM1D);

    Results = 0.0;
    // If no measure error occurred, then the result for the site is the accumulation of the average values for the requested pins in the site.
    // If a measure error occurred, then the result for the site is the invalid measure value of the first pin in the site that had a measure error.
    for ( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter ) {
        SITE const site(*siter);
        for ( int i(0); i < num_pins; ++i ) {
            double const imv(iValueM1D[site][i]);  // the invalid measure value for the pin:site
            double const res(ResultsM1D[site][i]);  // the read measure average result value for the pin:site
            if ( imv == res ) {
                Results[site] = imv;
                break;
            } else {
                Results[site] += res;
            }
        }
    }
}

//-------------------------------------------------------------------------------------------------
// This statement must be used in conjunction with VI.StartMeasure and VI.StartMeasureDiff to
// wait for the measurement to complete and return an array of values for each pin/site
//-------------------------------------------------------------------------------------------------

void UTL_VI::ReadMeasureSamples (const PinM& pin, FloatM1D& Results, const FloatM& simValue)
{
    PinML pins = pin;
    int arraySize = Results.GetSize(1);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DComplexSize (pins);
		Results.Resize(arraySize);
	}
    FloatM2D resultsM2D (1, arraySize);
    FloatM2D simValueM2D (1, arraySize, simValue);   
    ReadMeasureSamples (pins, resultsM2D,simValueM2D);
    Results = resultsM2D[0];
}

void UTL_VI::ReadMeasureSamples (const PinM& pin, FloatM1D& Results, const FloatM1D& simValue)
{
    PinML pins = pin;
    int arraySize = Results.GetSize(1);
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DComplexSize (pins);
		Results.Resize(arraySize);
	}
    FloatM2D resultsM2D (1, arraySize);
    FloatM2D simValueM2D (1, arraySize, simValue[0]);   
    ReadMeasureSamples (pins, resultsM2D, simValueM2D);
    Results = resultsM2D[0];
}


void UTL_VI::ReadMeasureSamples (const PinML& pins, FloatM2D& Results, const FloatM& simValue)
{
    int arraySize = Results.GetSize(1);
	int numPins = pins.GetNumPins();
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(arraySize == 0 )
	{
    	arraySize = GetMaxM2DComplexSize (pins);
		Results.Resize(numPins, arraySize);
	}
    FloatM2D simValueM2D (numPins, arraySize, simValue); 
    ReadMeasureSamples (pins, Results, simValueM2D);
}


void UTL_VI::ReadMeasureSamples (const PinML& pins, FloatM2D& Results, const FloatM2D& simValue)
{
    IDRIVER_TRACE();
	// if the user passes in a unsized results lets size it here, otherwise we will check the size in the
	// physical driver.
	if(Results.GetSize(1) == 0 )
	{
		Results.Resize(pins.GetNumPins(), GetMaxM2DComplexSize (pins));	
	}
    //FloatM2D results   (pins.GetNumPins(), arraySize);
    viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_SAMPLES, pins, Results, simValue);
}

//-------------------------------------------------------------------------------------------------
// used to obtain the number of samples collected for each pin/site
//-------------------------------------------------------------------------------------------------
void UTL_VI::ReadMeasureCount (const PinM& pin,  UnsignedM& Results, const UnsignedM& simValue)
{
    PinML pins = pin;
    UnsignedM1D resultsM1D  (1);
    UnsignedM1D simValueM1D (pins.GetNumPins(), simValue);
    ReadMeasureCount (pins, resultsM1D, simValueM1D);
    Results = resultsM1D[0];
}

void UTL_VI::ReadMeasureCount (const PinML& pins,  UnsignedM1D& Results, const UnsignedM& simValue)
{
    UnsignedM1D simValueM1D (pins.GetNumPins(), simValue);
    ReadMeasureCount (pins, Results, simValueM1D);
}

void UTL_VI::ReadMeasureCount (const PinML& pins,  UnsignedM1D& Results, const UnsignedM1D& simValue)
{
    IDRIVER_TRACE();
	//printf("  ReadMeasureCount UnsignedM1D \n ");
	int arraySize = Results.GetSize(1); 		
	if(arraySize == 0 ) 						
	{											
		Results.Resize(pins.GetNumPins());		
	}											
    viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_COUNT, pins, Results, simValue);

}

//-------------------------------------------------------------------------------------------------
// This statement must be used in conjunction with waveform measurement acquired by StartSequence() and
// return an array of waveform measurement values for each pin/site.
//-------------------------------------------------------------------------------------------------

void UTL_VI::ReadMeasureWaveform (const PinM& pin, FloatS& DataSampleRate, FloatM1D& Results, const FloatM& simValue)
{
    PinML pins = pin;
    if (viPropertyManager->GetSimulation() && simValue != UTL_VOID) {
        Results = FloatM1D(pins.GetNumPins(), simValue);
    }
    else {
        int arraySize = Results.GetSize(1);
        // if the user passes in a unsized results lets size it here, otherwise we will check the size in the physical driver.
        if (arraySize == 0) {
            // wait for measurement to finish before getting real number of samples
            BoolM1D statusM1D(1);
            viPropertyManager->ReadProperty(VI_PR_WAIT, pins, statusM1D, UTL_VOID);

            arraySize = GetMaxMWF2DSize (pins);
            Results.Resize(arraySize);
        }
        FloatM2D resultsM2D (1, arraySize);
        FloatM2D simValueM2D (1, arraySize, simValue);   
        ReadMeasureWaveform (pins, DataSampleRate, resultsM2D, simValueM2D);
        Results = resultsM2D[0];
    }
}

void UTL_VI::ReadMeasureWaveform (const PinM& pin, FloatS& DataSampleRate, FloatM1D& Results, const FloatM1D& simValue)
{
    PinML pins = pin;
    if (viPropertyManager->GetSimulation() && simValue != UTL_VOID) {
        Results = simValue;
    }
    else {
        int arraySize = Results.GetSize(1);
        // if the user passes in a unsized results lets size it here, otherwise we will check the size in the
        // physical driver.
        if (arraySize == 0) {
            // wait for measurement to finish before getting real number of samples
            BoolM1D statusM1D(1);
            viPropertyManager->ReadProperty(VI_PR_WAIT, pins, statusM1D, UTL_VOID);

            arraySize = GetMaxMWF2DSize (pins);
            Results.Resize(arraySize);
        }
        FloatM2D resultsM2D (1, arraySize);
        FloatM2D simValueM2D (1, arraySize, simValue[0]);   
        ReadMeasureWaveform (pins, DataSampleRate, resultsM2D, simValueM2D);
        Results = resultsM2D[0];
    }
}

void UTL_VI::ReadMeasureWaveform (const PinML& pins, FloatS& DataSampleRate, FloatM2D& Results, const FloatM& simValue)
{
    if (viPropertyManager->GetSimulation() && simValue != UTL_VOID) {
        Results = FloatM1D(pins.GetNumPins(), simValue);
    }
    else {
        int arraySize = Results.GetSize(1);
        int numPins = pins.GetNumPins();
        // if the user passes in a unsized results lets size it here, otherwise we will check the size in the physical driver.
        if (arraySize == 0) {
            // wait for measurement to finish before getting real number of samples
            BoolM1D statusM1D(numPins);
            viPropertyManager->ReadProperty(VI_PR_WAIT, pins, statusM1D, UTL_VOID);

            arraySize = GetMaxMWF2DSize (pins);
            Results.Resize(numPins, arraySize);
        }
        FloatM2D simValueM2D (numPins, arraySize, simValue); 
        ReadMeasureWaveform (pins, DataSampleRate, Results, simValueM2D);
    }
}

void UTL_VI::ReadMeasureWaveform (const PinML& pins, FloatS& DataSampleRate, FloatM2D& Results, const FloatM2D& simValue)
{
    IDRIVER_TRACE();
    if (viPropertyManager->GetSimulation() && simValue != UTL_VOID) {
        Results = simValue;
    }
    else {
        // Step 1 : Check and presize the result if its empty before sending down to physical driver to fill
        int arraySize = Results.GetSize(1);
        int numPins = pins.GetNumPins();
        // if the user passes in a unsized results lets size it here, otherwise we will check the size in the physical driver.
        if (arraySize == 0) {
            // wait for measurement to finish before getting real number of samples
            BoolM1D statusM1D(numPins);
            viPropertyManager->ReadProperty(VI_PR_WAIT, pins, statusM1D, UTL_VOID);

            arraySize = GetMaxMWF2DSize (pins);
            Results.Resize(numPins, arraySize);
        }
        // Step 2 : Call physical driver to fill the Results information
        UTL_VI_READ_WAVEFORM_MEASURE_STRUCT paramsStruct(UTL_VI_READ_WAVEFORM_MEASURE_TASK, DataSampleRate, Results);
        viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_WAVEFORM, pins, paramsStruct);
    }
}

//-------------------------------------------------------------------------------------------------
// This statement must be used in conjunction with waveform measurement acquired by StartSequence() to
// obtain the number of waveform measurement values collected for each pin/site.
//-------------------------------------------------------------------------------------------------
void UTL_VI::ReadMeasureWaveformCount (const PinM& pin,  UnsignedM& Results, const UnsignedM& simValue)
{
    PinML pins = pin;
    UnsignedM1D resultsM1D (1);
    UnsignedM1D simValueM1D (pins.GetNumPins(), simValue);
    ReadMeasureWaveformCount (pins, resultsM1D, simValueM1D);
    Results = resultsM1D[0];
}

void UTL_VI::ReadMeasureWaveformCount (const PinML& pins,  UnsignedM1D& Results, const UnsignedM& simValue)
{
    UnsignedM1D simValueM1D (pins.GetNumPins(), simValue);
    ReadMeasureWaveformCount (pins, Results, simValueM1D);
}

void UTL_VI::ReadMeasureWaveformCount (const PinML& pins,  UnsignedM1D& Results, const UnsignedM1D& simValue)
{
    IDRIVER_TRACE();
    // Step 1 : Check and presize the result if its empty before sending down to physical driver to fill
    int arraySize = Results.GetSize(1);
    if (arraySize == 0) {
        Results.Resize(pins.GetNumPins());
    }
    // Step 2 : Call physical driver to fill the Results information
    viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_WAVEFORM_COUNT, pins, Results, simValue);
}

//-------------------------------------------------------------------------------------------------
// It can only be used after a call to StartSequence() on leakage sequence for the given pins.
//-------------------------------------------------------------------------------------------------
void UTL_VI::ReadLeakageResults (const PinML& Pins, VILeakageResultStruct& Results, const VILeakageResultStruct& simResult)
{
    // Step 1 : Check and presize the result if its empty before sending down to physical driver to fill
    if (viPropertyManager->GetSimulation()) {
        Results = simResult;
        // If simulation values are valid, skip calling the physical driver
        // Call physical driver, only if simulated value passed is UTL_VOID
        if (Results.TestResult != UTL_VOID) return;
    }
    // Step 2 : Presize the return Results, if required
    int numPins = Pins.GetNumPins();
    // Presize the output array, if its empty (checking only TestResult for performance improvement)
    if ((numPins > 0) && (Results.TestResult.GetSize() == 0) /* &&
        (Results.LeakageCurrent.GetSize() == 0) && (Results.ForcedVoltage.GetSize() == 0) && (Results.LeakageTime.GetSize() == 0) &&
        (Results.PeakCurrent.GetSize() == 0) && (Results.PeakCurrentVoltage.GetSize() == 0) && (Results.PeakCurrentTime.GetSize() == 0) */)
    {
        Results.TestResult.Resize(numPins);
        Results.LeakageCurrent.Resize(numPins); Results.ForcedVoltage.Resize(numPins); Results.LeakageTime.Resize(numPins);
        Results.PeakCurrent.Resize(numPins); Results.PeakCurrentVoltage.Resize(numPins); Results.PeakCurrentTime.Resize(numPins);
    }
    // Step 3 : Call physical driver to fill the Results information
    UTL_VI_SLMS_RESULT ResultStruct(Results);
    viPropertyManager->ReadProperty(VI_PR_READ_LEAKAGE_RESULT, Pins, ResultStruct);
}

//-------------------------------------------------------------------------------------------------
// connects the VI pins ripple input
//-------------------------------------------------------------------------------------------------
void UTL_VI::ConnectRipple (const PinML& pins, const VIRippleConnectPathM&   path, const VIRippleModeM&   mode)
{
    int num_pins = pins.GetNumPins();
    VIRippleConnectPathM1D pathM1D (num_pins, path);
    VIRippleModeM1D        modeM1D (num_pins, mode);
    ConnectRipple (pins, pathM1D, modeM1D);
}

void UTL_VI::ConnectRipple (const PinML& pins, const VIRippleConnectPathM1D& path, const VIRippleModeM1D& mode)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty(VI_PR_CONNECT_RIPPLE_SETUP, pins, UTL_VI_CONNECT_RIPPLE_STRUCT( UTL_VI_CONNECT_RIPPLE_TASK, path , mode));
}

//-------------------------------------------------------------------------------------------------
// disconnects the VI pins from the ripple source
//-------------------------------------------------------------------------------------------------
void UTL_VI::DisconnectRipple (const PinML& pins)
{
    IDRIVER_TRACE();
    int num_pins = pins.GetNumPins();
	viPropertyManager->WriteProperty(VI_PR_CONNECT_RIPPLE_SETUP, pins, UTL_VI_CONNECT_RIPPLE_STRUCT( UTL_VI_DISCONNECT_RIPPLE_TASK));

}

//-------------------------------------------------------------------------------------------------
// sets the gain for the modulation input
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetRippleGain (const PinML& pins, const FloatM& value)
{
    FloatM1D valueM1D (pins.GetNumPins(), value);
    SetRippleGain (pins, valueM1D);
}

void UTL_VI::SetRippleGain (const PinML& pins, const FloatM1D& value)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_RIPPLE_GAIN, pins, value);
}

//-------------------------------------------------------------------------------------------------
// returns the current ripple input connection.
//-------------------------------------------------------------------------------------------------
VIRippleConnectPathM UTL_VI::GetRippleConnectPath (const PinM& pin)
{
    IDRIVER_TRACE();
    VIRippleConnectPathM1D pathM1D  (1);
    viPropertyManager->GetProperty(VI_PR_RIPPLE_CONNECT_PATH,  pin,  pathM1D);
    return pathM1D[0];
}

VIRippleConnectPathM1D UTL_VI::GetRippleConnectPath (const PinML& pins)
{
    IDRIVER_TRACE();
    VIRippleConnectPathM1D pathM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_RIPPLE_CONNECT_PATH,  pins,  pathM1D);
    return pathM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the current ripple mode.
//-------------------------------------------------------------------------------------------------
VIRippleModeM1D UTL_VI::GetRippleMode (const PinML& pins)
{
    IDRIVER_TRACE();
    VIRippleModeM1D modeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_RIPPLE_MODE,  pins,  modeM1D);
    return modeM1D;
}

VIRippleModeM UTL_VI::GetRippleMode (const PinM& pin)
{
    IDRIVER_TRACE();
    VIRippleModeM1D modeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_RIPPLE_MODE,  pin,  modeM1D);
    return modeM1D[0];
}

//-------------------------------------------------------------------------------------------------
// returns the ripple gain settings as a one-dimensional multi-site array
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetRippleGain (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D gainM1D  (1);
    viPropertyManager->GetProperty(VI_PR_RIPPLE_GAIN,  pin, gainM1D);
    return gainM1D[0];
}

FloatM1D UTL_VI::GetRippleGain (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D gainM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_RIPPLE_GAIN,  pins, gainM1D);
    return gainM1D;
}

//-------------------------------------------------------------------------------------------------
// establishes the default bandwidth for the specified pins. If any compensation
// settings are specified in the Pin Type definition (see Package Tool) for these pins, they will be
// applied. Otherwise the loop will be configured for a minimum overshoot
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetDefaultBandwidth (const PinML& pins)
{
	/*
    This statement establishes the default bandwidth for the specified pins. If any compensation 
	settings are specified in the Pin Type definition (see Package Tool) for these pins, they will be applied. 
	Otherwise the loop will be configured for a minimum overshoot.
    */
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty(VI_PR_DEFAULT_BANDWIDTH, pins, 1);
}

//-------------------------------------------------------------------------------------------------
// programs the voltage loop bandwidth for the specified pins
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetBandwidthV (const PinML& pins, const VICompensationTypeM& type, const FloatM& capacitance)
{
    int num_pins = pins.GetNumPins();
    VICompensationTypeM1D typeM1D (num_pins, type);
    FloatM1D capM1D (num_pins, capacitance);
    SetBandwidthV (pins, typeM1D, capM1D);
}

void UTL_VI::SetBandwidthV (const PinML& pins, const VICompensationTypeM1D& type, const FloatM1D& capacitance)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty(VI_PR_BANDWIDTHV_SETUP, pins, UTL_VI_BANDWIDTH_SETUP_STRUCT( UTL_VI_BANDWIDTHV_TASK, type, capacitance));
}

//-------------------------------------------------------------------------------------------------
// programs the loop bandwidth for the specified pins in terms of frequency
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetBandwidth (const PinML& pins, const FloatM& frequency)
{
    FloatM1D freqM1D (pins.GetNumPins(), frequency);
    SetBandwidth (pins, freqM1D);
}

void UTL_VI::SetBandwidth (const PinML& pins, const FloatM1D& frequency)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty(VI_PR_BANDWIDTH_FREQUENCY, pins, frequency);
}

//-------------------------------------------------------------------------------------------------
// Gets the the actual programmed loop bandwidth for the specified pins in terms of frequency  
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetBandwidth (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D  (1);
    viPropertyManager->GetProperty(VI_PR_BANDWIDTH_FREQUENCY, pin, valueM1D);
    return valueM1D[0];
}

FloatM1D UTL_VI::GetBandwidth (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_BANDWIDTH_FREQUENCY, pins, valueM1D);
    return valueM1D;
}


//-------------------------------------------------------------------------------------------------
// connects or disconnects a capacitor across the current sense resistors to
// improve the settling time for low-current ranges
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetAmmeterCompensation (const PinML& pins, const BoolM& ammeterComp)
{
    BoolM1D ammeterCompM1D (pins.GetNumPins(), ammeterComp);
    SetAmmeterCompensation (pins, ammeterCompM1D);
}
void UTL_VI::SetAmmeterCompensation (const PinML& pins, const BoolM1D& ammeterComp)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_AMMETER_COMPENSATION, pins, ammeterComp);
}

//-------------------------------------------------------------------------------------------------
// returns the state of the ammeter compensation capacitor
//-------------------------------------------------------------------------------------------------
BoolM UTL_VI::GetAmmeterCompensationState (const PinM& pin)
{
    IDRIVER_TRACE();
    BoolM1D ammeterCompM1D  (1);
    viPropertyManager->GetProperty(VI_PR_AMMETER_COMPENSATION,  pin,  ammeterCompM1D);
   return ammeterCompM1D[0];
}

BoolM1D UTL_VI::GetAmmeterCompensationState (const PinML& pins)
{
    IDRIVER_TRACE();
    BoolM1D ammeterCompM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_AMMETER_COMPENSATION,  pins,  ammeterCompM1D);
   return ammeterCompM1D;
}

//-------------------------------------------------------------------------------------------------
// This statement is intended for low-level programming of the compensation factors.
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetBandwidthFactors (const PinML& pins, const FloatM& time1, const FloatM& time2, const FloatM& gain)
{
    int num_pins = pins.GetNumPins();
    FloatM1D time1M1D (num_pins, time1);
    FloatM1D time2M1D (num_pins, time2);
    FloatM1D gainM1D  (num_pins, gain);
    SetBandwidthFactors (pins, time1M1D, time2M1D, gainM1D);
}

void UTL_VI::SetBandwidthFactors (const PinML& pins, const FloatM1D& time1, const FloatM1D& time2, const FloatM1D& gain)
{
    IDRIVER_TRACE();	
	viPropertyManager->WriteProperty(VI_PR_BANDWIDTH_FACTORS_SETUP, pins, UTL_VI_BANDWIDTH_SETUP_STRUCT( UTL_VI_BANDWIDTH_FACTORS_TASK, time1, time2, gain));
}

//-------------------------------------------------------------------------------------------------
// This statement is intended for obtaining the low-level compensation factors
//-------------------------------------------------------------------------------------------------
void UTL_VI::GetBandwidthFactors (const PinML& pins, FloatM1D& time1, FloatM1D& time2, FloatM1D& gain)
{
    IDRIVER_TRACE();
    int num_pins = pins.GetNumPins();

	if(time1.GetSize() == 0)
		time1.Resize (num_pins);	
	if(time2.GetSize() == 0)
		time2.Resize (num_pins);	
	if(gain.GetSize() == 0)
		gain.Resize (num_pins);	

    viPropertyManager->GetProperty(VI_PR_BANDWIDTH_T1, pins, time1);
    viPropertyManager->GetProperty(VI_PR_BANDWIDTH_T2, pins, time2);
    viPropertyManager->GetProperty(VI_PR_BANDWIDTH_GAIN,  pins, gain);	
}

//-------------------------------------------------------------------------------------------------
// Gets the  voltage loop compensation type 
//-------------------------------------------------------------------------------------------------
VICompensationTypeM UTL_VI::GetCompensationVType (const PinM& pin)
{
    IDRIVER_TRACE();
    VICompensationTypeM1D typeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_COMPENSATIONV_TYPE, pin, typeM1D);
    return typeM1D[0];
}

VICompensationTypeM1D UTL_VI::GetCompensationVType (const PinML& pins)
{
    IDRIVER_TRACE();
    VICompensationTypeM1D typeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_COMPENSATIONV_TYPE, pins,  typeM1D);
    return typeM1D;
}



//-------------------------------------------------------------------------------------------------
// Gets the load capacitance for the voltage loop compensation 
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetCompensationVCload (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D  (1);
    viPropertyManager->GetProperty(VI_PR_COMPENSATIONV_CLOAD, pin, valueM1D);
    return valueM1D[0];
}

FloatM1D UTL_VI::GetCompensationVCload (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_COMPENSATIONV_CLOAD, pins, valueM1D);
    return valueM1D;
}


// Waveform Execute
/////////////////////////////////////////////////////////////////////////////////////////////
//  WAVEFORM BASED METHODS - The set interfaces must support "M" arguments that pertain to 
//  settings which are in common to all Pins defined in the Waveform. The get interfaces must 
//  support returning "M" settings which pertain to the Waveform as a whole once again.
/////////////////////////////////////////////////////////////////////////////////////////////
    
//-------------------------------------------------------------------------------------------------
// Creates a named arbitrary waveform that will contain real data (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_VI::DefineWaveform(const StringS& Waveform, const PinML& Pins)
{
    IDRIVER_TRACE();
    UTL_WAVEFORM* wave = viWaveformManager->FindWaveform(Waveform);
    if (wave && Pins.HasIntersection(wave->GetPins()))
    {
        UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(wave);
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_DELETE, Pins, 
            UTL_VI_WAVEFORM_DELETE_STRUCT (UTL_VI_WAVEFORM_DELETE_TASK, waveform));
    }
    // Default ForceType to VI_FORCE_V
    viWaveformManager->Add(new UTL_DSP_ARBITRARY_WAVEFORM(Waveform, Pins, UTL_REAL));
}

//-------------------------------------------------------------------------------------------------
// Creates a named arbitrary waveform that will contain real data (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_VI::DefineWaveform(const StringS& Waveform, const PinML& Pins, const VIForceTypeS& ForceType)
{
    IDRIVER_TRACE();
    UTL_WAVEFORM* wave = viWaveformManager->FindWaveform(Waveform);
    if (wave && Pins.HasIntersection(wave->GetPins()))
    {
        UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(wave);
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_DELETE, Pins, 
            UTL_VI_WAVEFORM_DELETE_STRUCT (UTL_VI_WAVEFORM_DELETE_TASK, waveform));
    }
    viWaveformManager->Add(new UTL_DSP_ARBITRARY_WAVEFORM(Waveform, Pins, UTL_REAL, ForceType));
}

//-------------------------------------------------------------------------------------------------
// Creates a sine waveform (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_VI::DefineSineWaveform(
    const StringS& Waveform,
    const PinML& Pins,
    const FloatM& Amplitude, 
    const FloatM& Offset,
    const FloatM& Frequency,
    const FloatM& Phase, 
    const UnsignedM& Samples)
{
    IDRIVER_TRACE();
    UTL_WAVEFORM* wave = viWaveformManager->FindWaveform(Waveform);
    if (wave && Pins.HasIntersection(wave->GetPins()))
    {
        UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(wave);
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_DELETE, Pins, 
            UTL_VI_WAVEFORM_DELETE_STRUCT (UTL_VI_WAVEFORM_DELETE_TASK, waveform));
    }
    // Default ForceType to VI_FORCE_V
    viWaveformManager->Add(new UTL_DSP_SINE_WAVEFORM(
        Waveform,
        Pins,
        Amplitude,
        Offset,
        Frequency,
        Phase,
        Samples));
}

//-------------------------------------------------------------------------------------------------
// Creates a sine waveform (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_VI::DefineSineWaveform(
    const StringS& Waveform,
    const PinML& Pins,
    const FloatM& Amplitude, 
    const FloatM& Offset,
    const FloatM& Frequency,
    const FloatM& Phase, 
    const UnsignedM& Samples,
    const VIForceTypeS& ForceType)
{
    IDRIVER_TRACE();
    UTL_WAVEFORM* wave = viWaveformManager->FindWaveform(Waveform);
    if (wave && Pins.HasIntersection(wave->GetPins()))
    {
        UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(wave);
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_DELETE, Pins, 
            UTL_VI_WAVEFORM_DELETE_STRUCT (UTL_VI_WAVEFORM_DELETE_TASK, waveform));
    }
    viWaveformManager->Add(new UTL_DSP_SINE_WAVEFORM(
        Waveform,
        Pins,
        Amplitude,
        Offset,
        Frequency,
        Phase,
        Samples,
        ForceType));
}
    
//-------------------------------------------------------------------------------------------------
// Creates a ramp waveform (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_VI::DefineRampWaveform(
    const StringS& Waveform,
    const PinML& Pins,
    const FloatM& StartLevel, 
    const FloatM& StopLevel,
    const UnsignedM& Samples)
{
    IDRIVER_TRACE();
    UTL_WAVEFORM* wave = viWaveformManager->FindWaveform(Waveform);
    if (wave && Pins.HasIntersection(wave->GetPins()))
    {
        UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(wave);
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_DELETE, Pins, 
            UTL_VI_WAVEFORM_DELETE_STRUCT (UTL_VI_WAVEFORM_DELETE_TASK, waveform));
    }
    // Default ForceType to VI_FORCE_V
    viWaveformManager->Add(new UTL_DSP_RAMP_WAVEFORM(
        Waveform,
        Pins,
        StartLevel,
        StopLevel,
        Samples));
}

//-------------------------------------------------------------------------------------------------
// Creates a ramp waveform (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_VI::DefineRampWaveform(
    const StringS& Waveform,
    const PinML& Pins,
    const FloatM& StartLevel, 
    const FloatM& StopLevel,
    const UnsignedM& Samples,
    const VIForceTypeS& ForceType)
{
    IDRIVER_TRACE();
    UTL_WAVEFORM* wave = viWaveformManager->FindWaveform(Waveform);
    if (wave && Pins.HasIntersection(wave->GetPins()))
    {
        UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(wave);
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_DELETE, Pins, 
            UTL_VI_WAVEFORM_DELETE_STRUCT (UTL_VI_WAVEFORM_DELETE_TASK, waveform));
    }
    viWaveformManager->Add(new UTL_DSP_RAMP_WAVEFORM(
        Waveform,
        Pins,
        StartLevel,
        StopLevel,
        Samples,
        ForceType));
}

//-------------------------------------------------------------------------------------------------
// Creates a triangle waveform (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_VI::DefineTriangleWaveform(
    const StringS& Waveform,
    const PinML& Pins,
    const FloatM& StartLevel, 
    const FloatM& PeakLevel,
    const UnsignedM& Samples)
{
    IDRIVER_TRACE();
    UTL_WAVEFORM* wave = viWaveformManager->FindWaveform(Waveform);
    if (wave && Pins.HasIntersection(wave->GetPins()))
    {
        UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(wave);
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_DELETE, Pins, 
            UTL_VI_WAVEFORM_DELETE_STRUCT (UTL_VI_WAVEFORM_DELETE_TASK, waveform));
    }
    // Default ForceType to VI_FORCE_V
    viWaveformManager->Add(new UTL_DSP_TRIANGLE_WAVEFORM(
        Waveform,
        Pins,
        StartLevel,
        PeakLevel,
        Samples));
}

//-------------------------------------------------------------------------------------------------
// Creates a triangle waveform (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_VI::DefineTriangleWaveform(
    const StringS& Waveform,
    const PinML& Pins,
    const FloatM& StartLevel, 
    const FloatM& PeakLevel,
    const UnsignedM& Samples,
    const VIForceTypeS& ForceType)
{
    IDRIVER_TRACE();
    UTL_WAVEFORM* wave = viWaveformManager->FindWaveform(Waveform);
    if (wave && Pins.HasIntersection(wave->GetPins()))
    {
        UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(wave);
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_DELETE, Pins, 
            UTL_VI_WAVEFORM_DELETE_STRUCT (UTL_VI_WAVEFORM_DELETE_TASK, waveform));
    }
    viWaveformManager->Add(new UTL_DSP_TRIANGLE_WAVEFORM(
        Waveform,
        Pins,
        StartLevel,
        PeakLevel,
        Samples,
        ForceType));
}

//-------------------------------------------------------------------------------------------------
// Gets the Waveform type for named Waveform
//-------------------------------------------------------------------------------------------------
VIWaveformTypeS UTL_VI::GetWaveformType(const StringS& Waveform)
{
    IDRIVER_TRACE();
    VIWaveformTypeS returnValue;
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform)
        returnValue = (VIWaveformTypeS)waveform->GetType();
    return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Gets the Waveform force type for named Waveform
//-------------------------------------------------------------------------------------------------
VIForceTypeS UTL_VI::GetWaveformForceType(const StringS& Waveform)
{
    IDRIVER_TRACE();
    VIForceTypeS returnValue;
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform)
        returnValue = (VIForceTypeS)waveform->GetForceType();
    return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Gets the Waveform samples (or points) for named Waveform
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_VI::GetWaveformSamples(const StringS& Waveform)
{
    IDRIVER_TRACE();
    UnsignedM returnValue; 
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform) {
        const UnsignedM samplesM(waveform->GetPoints());
        for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
            const SITE site(*siteItr);
            returnValue[site] = samplesM[site];
        }
    }
    return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Sets the sample rate for waveform (sent to physical driver on Start)
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetWaveformSampleRate(const StringS& Waveform, const FloatM& SampleRate)
{
    IDRIVER_TRACE();

    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform)
    {
        waveform->SetSampleRate(SampleRate);
    }
}

//-------------------------------------------------------------------------------------------------
// Gets the sample rate for waveform  (comes from physical driver, but only if started?)
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_VI::GetWaveformSampleRate(const StringS& Waveform, const PinML& Pins)
{
    IDRIVER_TRACE();    
    const int numPins(Pins.GetNumPins());
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform)
    {
        FloatM1D sampleRateM1D (numPins);
        FloatM1D rangeM1D; // dummy declaration

        // Get values for specified pins in the waveform. Could possibly be a subset of the pins defined in
        // the waveform. For pin/site combinations that are started, return the value from the physical 
        // driver otherwise we just return UTL_VOID.
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_SETUP_READ, Pins, 
            UTL_VI_WAVEFORM_SETUP_READ_STRUCT (UTL_VI_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK, 
                waveform, sampleRateM1D, rangeM1D));

        utl_IPinML pins = UTL_GetInternalPinML(Pins);
        pins.DisableInvalidPins();
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
          for (int pinIndex = 0; pinIndex < numPins; pinIndex++)
          {
            UTL_WAVEFORM_STATUS status = waveform->GetStatus(pins.GetPinRec(*siter, pinIndex).GetPgid(), *siter);
            if (status != UTL_WAVEFORM_STATUS_LOADED && status != UTL_WAVEFORM_STATUS_PREPARED)
                return UTL_VOID;
          }
        return sampleRateM1D;
    }
    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Sets the voltage range for waveform (set in physical driver on Start)
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetWaveformRange(const StringS& Waveform, const FloatM& Range)
{
    IDRIVER_TRACE();

    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform) {
        waveform->SetRange(Range);
        waveform->SetIsRangeSetByUser(true);
    }
}

//-------------------------------------------------------------------------------------------------
// Gets the voltage range for waveform (comes from physical driver, but only if started?)
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_VI::GetWaveformRange(const StringS& Waveform, const PinML& Pins)
{
    IDRIVER_TRACE();
    const int numPins(Pins.GetNumPins());
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform)
    {
        FloatM1D sampleRateM1D; // dummy declaration
        FloatM1D rangeM1D (numPins);

        // Get values for specified pins in the waveform. Could possibly be a subset of the pins defined in
        // the waveform. For pin/site combinations that are started, return the value from the physical 
        // driver otherwise we just return UTL_VOID.
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_SETUP_READ, Pins, 
            UTL_VI_WAVEFORM_SETUP_READ_STRUCT (UTL_VI_WAVEFORM_SETUP_READ_RANGE_TASK, 
                waveform, sampleRateM1D, rangeM1D));

        utl_IPinML pins = UTL_GetInternalPinML(Pins);
        pins.DisableInvalidPins();
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
          for (int pinIndex = 0; pinIndex < numPins; pinIndex++)
          {
            UTL_WAVEFORM_STATUS status = waveform->GetStatus(pins.GetPinRec(*siter, pinIndex).GetPgid(), *siter);
            if (status != UTL_WAVEFORM_STATUS_LOADED && status != UTL_WAVEFORM_STATUS_PREPARED)
                return UTL_VOID;
          }
        return rangeM1D;
    }
    return UTL_VOID;
}  

//-------------------------------------------------------------------------------------------------
// Sets loop count for waveform (retained in generic driver)
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetWaveformLoopCount(const StringS& Waveform, const UnsignedM& Count)
{
    IDRIVER_TRACE();

    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform)
        waveform->SetLoopCount(Count);
}

//-------------------------------------------------------------------------------------------------
// Gets loop count for waveform (comes from generic driver, not physical driver)
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_VI::GetWaveformLoopCount(const StringS& Waveform)
{
    IDRIVER_TRACE();

    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform)
        return waveform->GetLoopCount();

    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Gets the amplitude of a sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetSineWaveformAmplitude(const StringS& Waveform)
{
    IDRIVER_TRACE();

    UTL_DSP_SINE_WAVEFORM* sineWaveform = FindSineWaveform(viWaveformManager, Waveform);
    if (sineWaveform)
        return sineWaveform->GetAmplitude();

    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Gets the offset of a sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetSineWaveformOffset(const StringS& Waveform)
{
    IDRIVER_TRACE();

    UTL_DSP_SINE_WAVEFORM* sineWaveform = FindSineWaveform(viWaveformManager, Waveform);
    if (sineWaveform)
        return sineWaveform->GetOffset();

    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Gets the phase of a sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetSineWaveformPhase(const StringS& Waveform)
{
    IDRIVER_TRACE();

    UTL_DSP_SINE_WAVEFORM* sineWaveform = FindSineWaveform(viWaveformManager, Waveform);
    if (sineWaveform)
        return sineWaveform->GetPhase();

    return UTL_VOID;
}


//-------------------------------------------------------------------------------------------------
// Gets the frequency of a sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetSineWaveformFrequency(const StringS& Waveform)
{
    IDRIVER_TRACE();

    UTL_DSP_SINE_WAVEFORM* sineWaveform = FindSineWaveform(viWaveformManager, Waveform);
    if (sineWaveform)
        return sineWaveform->GetFrequency();

    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Gets the start level of a ramp sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetRampWaveformStartLevel(const StringS& Waveform)
{
    IDRIVER_TRACE();
	
    UTL_DSP_RAMP_WAVEFORM* rampWaveform = FindRampWaveform(viWaveformManager, Waveform);
    if (rampWaveform)
        return rampWaveform->GetStartLevel();

    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Gets the stop level of a ramp sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetRampWaveformStopLevel(const StringS& Waveform)
{
    IDRIVER_TRACE();
	
    UTL_DSP_RAMP_WAVEFORM* rampWaveform = FindRampWaveform(viWaveformManager, Waveform);
    if (rampWaveform)
        return rampWaveform->GetStopLevel();

    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Gets the start level of a triangle sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetTriangleWaveformStartLevel(const StringS& Waveform)
{
    IDRIVER_TRACE();
	
    UTL_DSP_TRIANGLE_WAVEFORM* triangleWaveform = FindTriangleWaveform(viWaveformManager, Waveform);
    if (triangleWaveform)
        return triangleWaveform->GetStartLevel();

    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Gets the peak level of a triangle sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetTriangleWaveformPeakLevel(const StringS& Waveform)
{
    IDRIVER_TRACE();
	
    UTL_DSP_TRIANGLE_WAVEFORM* triangleWaveform = FindTriangleWaveform(viWaveformManager, Waveform);
    if (triangleWaveform)
        return triangleWaveform->GetPeakLevel();

    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Loads Waveform data on a predefined waveform (sine, ramp, or triangle)
//-------------------------------------------------------------------------------------------------
void UTL_VI::LoadWaveform(const StringS& Waveform)
{
    IDRIVER_TRACE();
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform) {
        const VIWaveformTypeS type((VIWaveformTypeS)waveform->GetType());
        if (type == VI_WAVEFORM_ARBITRARY)
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Arbitrary Waveform must be loaded with Data", UTL_VOID, NO_SITES, StringS(Waveform), __FILE__, __LINE__); 

        const FloatM1D Data(waveform->GenerateData());
        // physical driver must call SetStatus to UTL_WAVEFORM_STATUS_LOADED on the waveform
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_LOAD, waveform->GetPins(), 
            UTL_VI_WAVEFORM_LOAD_STRUCT (UTL_VI_WAVEFORM_LOAD_TASK, waveform, Data));
    }
}

//-------------------------------------------------------------------------------------------------
// Loads Waveform data on a arbitrary waveform
//-------------------------------------------------------------------------------------------------
void UTL_VI::LoadWaveform(const StringS& Waveform, const FloatS1D& Data)
{
    IDRIVER_TRACE();
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform) {
        waveform->SetIsSameDataForAllSites(true);
        // physical driver must call SetPoints and SetStatus to UTL_WAVEFORM_STATUS_LOADED on the waveform
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_LOAD, waveform->GetPins(), 
            UTL_VI_WAVEFORM_LOAD_STRUCT (UTL_VI_WAVEFORM_LOAD_TASK, waveform, Data));
    }
}

//-------------------------------------------------------------------------------------------------
// Loads Waveform data on a arbitrary waveform
//-------------------------------------------------------------------------------------------------
void UTL_VI::LoadWaveform(const StringS& Waveform, const FloatM1D& Data)
{
    IDRIVER_TRACE();
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform) {
        waveform->SetIsSameDataForAllSites(false);
        // physical driver must call SetPoints and SetStatus to UTL_WAVEFORM_STATUS_LOADED on the waveform
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_LOAD, waveform->GetPins(), 
            UTL_VI_WAVEFORM_LOAD_STRUCT (UTL_VI_WAVEFORM_LOAD_TASK, waveform, Data));
    }
}

//-------------------------------------------------------------------------------------------------
// Selects a Waveform into instrument. The physical drivers will take all of the selected 
// waveforms and prepare each one as required, marking the waveforms as "prepared".
//-------------------------------------------------------------------------------------------------
void UTL_VI::SelectWaveform(const StringS& Waveform, const PinML& Pins)
{
    IDRIVER_TRACE();
    UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (!waveform)
        return;

#ifdef DSP_TRACE
    std::cout << "TRACE[DSP]=> Selecting waveform " << waveform->GetName() << " for " << Pins.GetNumPins() << " pins {";
    for (PinMLIter pinItr(Pins.Begin()); !pinItr.End(); ++pinItr)
        std::cout << (*pinItr).GetName() << ", ";
    std::cout << "}" << std::endl;
#endif

    viWaveformManager->Select(waveform, Pins);
}

//-------------------------------------------------------------------------------------------------
// Selects a Waveform into instrument. The physical drivers will take all of the selected 
// waveforms and prepare each one as required, marking the waveforms as "prepared".  This variant
// accepts a start offset and number of samples to allow selection of a subset of waveform for HDVI use.
//-------------------------------------------------------------------------------------------------
void UTL_VI::SelectWaveform(
    const StringS& Waveform,
    const PinML& Pins,
    const UnsignedM& Offset,
    const UnsignedM& Samples)
{
    IDRIVER_TRACE();
    UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (!waveform)
        return;

#ifdef DSP_TRACE
    std::cout << "TRACE[DSP]=> Selecting waveform " << waveform->GetName() << " for " << Pins.GetNumPins() << " pins {";
    for (PinMLIter pinItr(Pins.Begin()); !pinItr.End(); ++pinItr)
        std::cout << (*pinItr).GetName() << ", ";
    std::cout << "}" << std::endl;
#endif

    waveform->SetSelection(Offset, Samples);
    viWaveformManager->Select(waveform, Pins);
}

//-------------------------------------------------------------------------------------------------
// Prepares hardware for execution on a set of pins established by previous waveform selections.  
//-------------------------------------------------------------------------------------------------
void UTL_VI::PrepareWaveform()
{
    IDRIVER_TRACE();

#ifdef DSP_TRACE
    printf("TRACE[VI]=> Entering PrepareWaveform()\n");
#endif

		if (viWaveformManager->GetPrepared())
			return;
	
    const PinML& pins = viWaveformManager->GetPinsToPrepare();
    int const numPins(pins.GetNumPins());
    if (!numPins) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP, "No Selected Waveform(s)", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

#ifdef DSP_TRACE
    printf("TRACE[VI]=> There are %u pins to prepare {", numPins);
    for (PinMLIter pinIter = pins.Begin(); !pinIter.End(); pinIter++)
    {
        printf("%s, ", (const char*)((*pinIter).GetName()));
    }
    printf("}\n");
#endif
	
    viPropertyManager->WriteProperty(VI_PR_WAVEFORM_PREPARE, pins, 1);
		viWaveformManager->SetPrepared();
	
    #ifdef DSP_TRACE
        printf("TRACE[VI]=> Leaving PrepareWaveform()\n");
    #endif
}

//-------------------------------------------------------------------------------------------------
// Starts or trigger a waveform execution on specified waveform name and Pins 
//-------------------------------------------------------------------------------------------------
void UTL_VI::StartWaveform(const PinML& Pins)
{
    IDRIVER_TRACE();

		if (viWaveformManager->GetPrepared())
			viPropertyManager->WriteProperty(VI_PR_WAVEFORM_START, Pins, 1);
		else
			UTL_ReportError(UTL_ERR_INVALID_SETUP, "Waveform(s) not Prepared", Pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
}

//-------------------------------------------------------------------------------------------------
// Stops a waveform execution on specified Pins  
//-------------------------------------------------------------------------------------------------
void UTL_VI::StopWaveform(const PinML& Pins)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_WAVEFORM_STOP, Pins, 1);
}

//-------------------------------------------------------------------------------------------------
// Deletes a waveform and unload from the memory for a given named Waveform 
//-------------------------------------------------------------------------------------------------
void UTL_VI::DeleteWaveform(const StringS& Waveform)
{
    IDRIVER_TRACE();
	
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(viWaveformManager, Waveform);
    if (waveform)
    {
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_DELETE, waveform->GetPins(), 
            UTL_VI_WAVEFORM_DELETE_STRUCT (UTL_VI_WAVEFORM_DELETE_TASK, waveform));
        viWaveformManager->Delete(waveform);
    }
}

//-------------------------------------------------------------------------------------------------
// Deletes all Waveforms
//-------------------------------------------------------------------------------------------------
void UTL_VI::DeleteAllWaveforms()
{
    IDRIVER_TRACE();
    UTL_CONST_WAVEFORM_MAP_ITERATOR iter;
    UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(viWaveformManager->GetFirstWaveform(iter));
    while (waveform)
    {
        viPropertyManager->WriteProperty(VI_PR_WAVEFORM_DELETE, waveform->GetPins(), 
            UTL_VI_WAVEFORM_DELETE_STRUCT (UTL_VI_WAVEFORM_DELETE_TASK, waveform));
        viWaveformManager->Delete(waveform);
        waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(viWaveformManager->GetNextWaveform(iter));
    }
}

//-------------------------------------------------------------------------------------------------
// Gets all Waveform names associated with a single Pin
//-------------------------------------------------------------------------------------------------
StringS1D UTL_VI::GetWaveformNames(const PinM& Pin)
{
    IDRIVER_TRACE();

    UTL_CONST_WAVEFORM_MAP_ITERATOR iter;
    // get the number of waveforms for this pin
    int numOfWaveforms(0);
    UTL_WAVEFORM* waveform = viWaveformManager->GetFirstWaveform(iter);
    while (waveform) {
        const PinML& pins(waveform->GetPins());
        if (pins >= Pin) // check if Pin is included in the PinML of this waveform
            ++numOfWaveforms;
        waveform = viWaveformManager->GetNextWaveform(iter);
    }

    // update the waveform names
    StringS1D names(numOfWaveforms);
    if (numOfWaveforms) {
        waveform = viWaveformManager->GetFirstWaveform(iter);
        int idx(0);
        while (waveform) {
            const PinML& pins(waveform->GetPins());
            if (pins >= Pin) // check if Pin is included in the PinML of this waveform
                names[idx++] = waveform->GetName();
            waveform = viWaveformManager->GetNextWaveform(iter);
        }
    }
    return names;
}

// Transient Detect section
//-------------------------------------------------------------------------------------------------
// sets the Transient detect mode, type, and limits
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetTransientLimits (const PinML& pins, const VIMeasureTypeS& VIMode,
								const VITransientStatusS& LimMode,
								const FloatM& HighLimit, const FloatM& LowLimit )
{
    FloatM1D HighLimitM1D (pins.GetNumPins(), HighLimit);
    FloatM1D LowLimitM1D (pins.GetNumPins(), LowLimit);
    SetTransientLimits (pins, VIMode, LimMode, HighLimitM1D, LowLimitM1D );
}

void UTL_VI::SetTransientLimits (const PinML& pins, const VIMeasureTypeS& VIMode,
								const VITransientStatusS& LimMode,
								const FloatM1D& HighLimit, const FloatM1D& LowLimit )
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty (VI_PR_TRANSIENTDETECT_SETUP, pins,
										UTL_VI_TRANSIENTDETECT_SETUP_STRUCT( UTL_TRANSIENTDETECT_TASK, VIMode, LimMode,
																			HighLimit, LowLimit	) );
}

//-------------------------------------------------------------------------------------------------
// Enable/Disable transient detection
//-------------------------------------------------------------------------------------------------
void UTL_VI::EnableTransientDetect (const PinML& pins)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty (VI_PR_TRANSIENTDETECT_SETUP, pins,
										UTL_VI_TRANSIENTDETECT_SETUP_STRUCT( UTL_TRANSIENTDETECT_ENABLE_TASK, true	) );
}

void UTL_VI::DisableTransientDetect (const PinML& pins)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty (VI_PR_TRANSIENTDETECT_SETUP, pins,
										UTL_VI_TRANSIENTDETECT_SETUP_STRUCT( UTL_TRANSIENTDETECT_ENABLE_TASK, false	) );
}

//-------------------------------------------------------------------------------------------------
// returns the transient detection state
//-------------------------------------------------------------------------------------------------
BoolM UTL_VI::GetTransientEnable (const PinM& pin)
{
    IDRIVER_TRACE();
    BoolM1D stateM1D  (1);
    viPropertyManager->GetProperty(VI_PR_TRANSIENTDETECT_ENABLE,  pin, stateM1D);
    return stateM1D[0];
}

BoolM1D UTL_VI::GetTransientEnable (const PinML& pins)
{
    IDRIVER_TRACE();
    BoolM1D stateM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_TRANSIENTDETECT_ENABLE,  pins, stateM1D);
    return stateM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the transient detection Mode
//-------------------------------------------------------------------------------------------------
VITransientStatusM  UTL_VI::GetTransientMode (const PinM& pin)
{
    IDRIVER_TRACE();
    VITransientStatusM1D modeM1D(1);
    viPropertyManager->GetProperty(VI_PR_TRANSIENTDETECT_MODE, pin, modeM1D);
    return modeM1D[0];
}

VITransientStatusM1D UTL_VI::GetTransientMode (const PinML& pins)
{
    IDRIVER_TRACE();
    VITransientStatusM1D modeM1D(pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_TRANSIENTDETECT_MODE, pins, modeM1D);
    return modeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the transient detection type
//-------------------------------------------------------------------------------------------------
VIMeasureTypeM  UTL_VI::GetTransientType (const PinM& pin)
{
    IDRIVER_TRACE();
    VIMeasureTypeM1D typeM1D(1);
    viPropertyManager->GetProperty(VI_PR_TRANSIENTDETECT_TYPE, pin, typeM1D);
    return typeM1D[0];
}

VIMeasureTypeM1D UTL_VI::GetTransientType (const PinML& pins)
{
    IDRIVER_TRACE();
    VIMeasureTypeM1D typeM1D(pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_TRANSIENTDETECT_TYPE, pins, typeM1D);
    return typeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the transient detection upper limit
//-------------------------------------------------------------------------------------------------
FloatM  UTL_VI::GetTransientHighLimit (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D highLimitM1D(1);
    viPropertyManager->GetProperty(VI_PR_TRANSIENTDETECT_HILIM, pin, highLimitM1D);
    return highLimitM1D[0];
}

FloatM1D UTL_VI::GetTransientHighLimit (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D highLimitM1D(pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_TRANSIENTDETECT_HILIM, pins, highLimitM1D);
    return highLimitM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the transient detection lower limit
//-------------------------------------------------------------------------------------------------
FloatM  UTL_VI::GetTransientLowLimit (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D lowLimitM1D(1);
    viPropertyManager->GetProperty(VI_PR_TRANSIENTDETECT_LOLIM, pin, lowLimitM1D);
    return lowLimitM1D[0];
}

FloatM1D UTL_VI::GetTransientLowLimit (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D lowLimitM1D(pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_TRANSIENTDETECT_LOLIM, pins, lowLimitM1D);
    return lowLimitM1D;
}

// ---------------------------------------------------------------------------
// Sub-system: Sequence Definition
// ---------------------------------------------------------------------------

/// Create a named sequence that will act as a container for multiple
/// wavelets. This statement must precede any AddWavelet(), EndSequence()
/// statements.
void UTL_VI::DefineSequence(const StringS& Sequence, const PinML& Pins)
{
    IDRIVER_TRACE();
    // Step 1 : Validate the Sequence and Pins are valid
    if ((Sequence.Valid() == false) || (Sequence.Length() == 0)) {
        std::stringstream errorStr;
        errorStr << "Error detected by \"VI::DefineSequence()\": Invalid Sequence name: \"" << Sequence << "\". Expected valid non-zero length sequence name for \"VI::DefineSequence()\".";
        UTL_ReportError (UTL_ERR_INVALID_NAME, errorStr.str().c_str(), UTL_VOID, NO_SITES, "Sequence", Sequence, "Pins", Pins, __FILE__, __LINE__);
        return;
    }
    if ((Pins.Valid() == false) || (Pins.GetNumPins() == 0)) {
        std::stringstream errorStr;
        errorStr << "Error detected by \"VI::DefineSequence()\": Invalid Pins: \"" << Pins << "\". Expected valid non-zero pins for \"VI::DefineSequence()\".";
        UTL_ReportError (UTL_ERR_INVALID_PIN, errorStr.str().c_str(), UTL_VOID, NO_SITES, "Sequence", Sequence, "Pins", Pins, __FILE__, __LINE__);
        return;
    }
    // Step 2 : Check whether the sequence is available or not (do not give user error, if sequence is not found)
    UTL_VI_SLMS_SEQUENCE* slms_seq = FindVISLMSSequence (viWaveformManager, Sequence, "VI::DefineSequence()", false);
    if (slms_seq != NULL) {
        // Step 2a : If sequence is already found, notify the physical driver to remove its reference as its getting re-defined
        viPropertyManager->WriteProperty(VI_PR_SEQUENCE_CONTROL, slms_seq->GetPins(), UTL_VI_SLMS_SEQUENCE_STRUCT (UTL_VI_SEQUENCE_DELETE_TASK, slms_seq));
    }
    // Step 3 : Create a new sequence and add it to waveform manager at generic layer. Waveform manager ensure there are no duplicate sequences as part Add().
    viWaveformManager->Add(slms_seq = new UTL_VI_SLMS_SEQUENCE(Sequence, Pins));
    // Step 4 : [Optional] Notify the physical driver of addition of sequence
    // viPropertyManager->WriteProperty(VI_PR_SEQUENCE_CONTROL, slms_seq->GetPins(), UTL_VI_SLMS_SEQUENCE_STRUCT (UTL_VI_SEQUENCE_DEFINE_TASK, slms_seq));
}

/// Adds a wavelet (a wavelet is a waveform used within a sequence) to
/// the named sequence using the settings passed as an argument to this
/// statement. Multiple wavelets can be added to a sequence.
void UTL_VI::AddWavelet(const StringS& Sequence, const VILeakageWavelet& Setup)
{
    IDRIVER_TRACE();
    // Step 1 : Check whether the sequence is available or not (give user error, if sequence is not found)
    UTL_VI_SLMS_SEQUENCE* slms_seq = FindVISLMSSequence (viWaveformManager, Sequence, "VI::AddWavelet()", true);
    if (slms_seq != NULL) {
        // Step 2 : Check whether the sequence definition is completed before using VI.EndSequence(). If yes, no new wavelet are allowed to be added.
        if (slms_seq->GetValidDefine()) {
            std::stringstream errorStr;
            errorStr << "Error detected by \"VI::AddWavelet()\": Failed to add a new wavelet outside of sequence definition context for sequence \"" << Sequence << "\". Use of \"VI::AddWavelet()\" to add a new wavelets is only permitted within the sequence definition context (between \"VI::DefineSequence()\" and \"VI::EndSequence()\" usage).";
            UTL_ReportError (UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "Sequence", Sequence, __FILE__, __LINE__);
            return;
        }
        // Step 3 : Create a new wavelet and add it to sequence managed by waveform manager at generic layer
        slms_seq->Add(new UTL_VI_SLMS_WAVELET(Setup));
        // Step 4 : [Optional] Notify the physical driver of addition of wavelet to sequence
        // viPropertyManager->WriteProperty(VI_PR_SEQUENCE_CONTROL, slms_seq->GetPins(), UTL_VI_SLMS_SEQUENCE_STRUCT (UTL_VI_SEQUENCE_ADD_WAVELET_TASK, slms_seq));
    }
}

/// Ends the definition of the named sequence. Any AddWavelet() that
/// occured between the DefineSequence() and EndSequence() statements will be
/// applied to the Sequence. Sequence gets validated once its defined.
void UTL_VI::EndSequence(const StringS& Sequence)
{
    IDRIVER_TRACE();
    // Step 1 : Check whether the sequence is available or not (give user error, if sequence is not found)
    UTL_VI_SLMS_SEQUENCE* slms_seq = FindVISLMSSequence (viWaveformManager, Sequence, "VI::EndSequence()", true);
    if (slms_seq != NULL) {
        // Step 2 : Check whether duplicate call to EndSequence() is made
        if (slms_seq->GetValidDefine()) {
            std::stringstream errorStr;
            errorStr << "Error detected by \"VI::EndSequence()\": Multiple call of \"VI::EndSequence()\" usage for a sequence \"" << Sequence << "\" is not supported.";
            UTL_ReportError (UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "Sequence", Sequence, __FILE__, __LINE__);
            return;
        }
        // Step 3 : Check whether sequence definition is empty (no wavelet added)
        int waveletCount = slms_seq->GetWaveletCount();
        if (waveletCount <= 0) {
            std::stringstream errorStr;
            errorStr << "Error detected by \"VI::EndSequence()\": Sequence \"" << Sequence << "\" with " << waveletCount << " wavelets is not supported. Use VI::AddWavelet() to add one or more wavelet to the sequence.";
            UTL_ReportError (UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "Sequence", Sequence, __FILE__, __LINE__);
            return;
        }
        // Step 4 : Notify the physical driver of closing of sequence definition (to perform necessary validation, allocation etc)
        UTL_VI_SLMS_SEQUENCE_STRUCT slms_seq_struct (UTL_VI_SEQUENCE_END_TASK, slms_seq);
        viPropertyManager->WriteProperty(VI_PR_SEQUENCE_CONTROL, slms_seq->GetPins(), slms_seq_struct);
        // Step 5 : Update the generic sequence definition in waveform manager as complete / valid, if there were no error encountered
        slms_seq->SetValidDefine(slms_seq_struct.GetErrorStatus() == false);
    }
}

/// Deletes the Sequence, if found.
/// No error reported, if the Sequence is not found.
void UTL_VI::DeleteSequence(const StringS& Sequence)
{
    IDRIVER_TRACE();
    // Step 1 : Check whether the sequence is available or not (do not give user error, if sequence is not found)
    UTL_VI_SLMS_SEQUENCE* slms_seq = FindVISLMSSequence (viWaveformManager, Sequence, "VI::DeleteSequence()", false);
    if (slms_seq != NULL) {
        // Step 2 : Notify the physical driver of deletion of sequence
        viPropertyManager->WriteProperty(VI_PR_SEQUENCE_CONTROL, slms_seq->GetPins(), UTL_VI_SLMS_SEQUENCE_STRUCT (UTL_VI_SEQUENCE_DELETE_TASK, slms_seq));
        // Step 3 : Remove the reference of sequence from the waveform manager at generic layer
        viWaveformManager->Delete(slms_seq);
    }
}

/// Deletes the definition of all named sequences.
void UTL_VI::DeleteAllSequences()
{
    IDRIVER_TRACE();
    // Step 1 : Iterate over all the sequences defined in the waveform manager and delete them one at a time
    UTL_CONST_SEQUENCE_MAP_ITERATOR iter;
    UTL_SEQUENCE* sequence = viWaveformManager->GetFirstSequence(iter);
    while (sequence) {
        UTL_VI_SLMS_SEQUENCE* slms_seq = dynamic_cast<UTL_VI_SLMS_SEQUENCE*>(sequence);
        // Step 2 : Notify the physical driver of deletion of sequence
        viPropertyManager->WriteProperty(VI_PR_SEQUENCE_CONTROL, slms_seq->GetPins(), UTL_VI_SLMS_SEQUENCE_STRUCT (UTL_VI_SEQUENCE_DELETE_TASK, slms_seq));
        // Step 3 : Get the next sequence
        sequence = viWaveformManager->GetNextSequence(iter);
    }
    // Step 4 : Remove all the sequences from the waveform manager at generic layer
    viWaveformManager->DeleteAllSequences();
}

/// Get the list of sequence names for a given Pin
StringS1D UTL_VI::GetSequenceNames(const PinM& Pin)
{
    IDRIVER_TRACE();
    StringS1D names;
    // Step 1 : Iterate over all the sequences defined in the waveform manager and look for the ones which contain the given Pin
    UTL_CONST_SEQUENCE_MAP_ITERATOR iter;
    UTL_SEQUENCE* sequence = viWaveformManager->GetFirstSequence(iter);
    while (sequence) {
        const PinML& seqPins(sequence->GetPins());
        // Step 2 : check if Pin is included in the PinML of sequence
        if (seqPins >= Pin) { // 
            // Step 2a : Presize the return array and add the name of sequence containing given Pin
            names.Resize(names.GetSize()+1);
            names[names.GetSize()-1] = sequence->GetName();
        }
        // Step 3 : Get the next sequence
        sequence = viWaveformManager->GetNextSequence(iter);
    }
    // Step 4 : Return the list of sequence containing given Pin
    return names;
}

/// Get the number of wavelet defined for a given sequence
UnsignedS UTL_VI::GetWaveletCount(const StringS& Sequence)
{
    IDRIVER_TRACE();
    UnsignedS count(0);
    // Step 1 : Check whether the sequence is available or not (give user error, if sequence is not found)
    UTL_VI_SLMS_SEQUENCE* slms_seq = FindVISLMSSequence (viWaveformManager, Sequence, "VI::GetWaveletCount()", false);
    if (slms_seq != NULL) {
        // Step 2 : Get the wavelet count from the sequence definition at generic layer waveform manager
        count = slms_seq->GetWaveletCount();
    }
    // Step 3 : Return the wavelet count
    return count;
}

/// Get the index'th wavelet setting for a given sequence
void UTL_VI::GetWaveletSettings(const StringS& Sequence, const UnsignedS& Index, VILeakageWavelet& Setup)
{
    IDRIVER_TRACE();
    // Step 1 : Check whether the sequence is available or not (give user error, if sequence is not found)
    UTL_VI_SLMS_SEQUENCE* slms_seq = FindVISLMSSequence (viWaveformManager, Sequence, "VI::GetWaveletSettings()", true);
    if (slms_seq != NULL) {
        // Step 2 : Give user error for incorrect wavelet index
        int waveletIndex = (int)Index;
        int waveletCount = slms_seq->GetWaveletCount();
        if ((waveletIndex < 0) || (waveletIndex >= waveletCount)) {
            std::stringstream errorStr;
            errorStr << "Error detected by \"VI::GetWaveletSettings()\": Invalid wavelet index " << Index << " for sequence \"" << Sequence << "\". Sequence \"" << Sequence << "\" contains " << waveletCount << " wavelet(s).";
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, errorStr.str().c_str(), UTL_VOID, NO_SITES, "Sequence", Sequence, "Invalid Index", Index, "First available Wavelet Index",  IntS(0), "Last  available Wavelet Index",  IntS(waveletCount - 1), __FILE__, __LINE__);
            return;
        }
        // Step 3 : Ensure that the given wavelet Index exists
        UTL_WAVELET* wavelet = slms_seq->GetWavelet(waveletIndex);
        if (wavelet) {
            // Step 4 : Update the return Setup from the wavelet definition
            UTL_VI_SLMS_WAVELET* slms_wavelet = dynamic_cast<UTL_VI_SLMS_WAVELET*>(wavelet);
            Setup = slms_wavelet->GetSettings();
        }
    }
}

// ---------------------------------------------------------------------------
// Sub-system: Sequence Control
// ---------------------------------------------------------------------------

/// Start execution of a given sequence
/// Trigger started if trigger setup defined, else CPU started
/// Driver will issue error for combination of CPU and triggered start
/// Supports starting execution of sequence for sub-set of pins
/// User uses VI.Wait() for the exeuction of a given sequence to complete
void UTL_VI::StartSequence(const StringS& Sequence, const PinML& Pins)
{
    IDRIVER_TRACE();
   //Wait for system delays	
    viDelayManager->WaitForSystem();

    // Step 1 : Check whether the sequence is available or not (give user error, if sequence is not found)
    UTL_VI_SLMS_SEQUENCE* slms_seq = FindVISLMSSequence (viWaveformManager, Sequence, "VI::StartSequence()", true);
    if (slms_seq != NULL) {
        if ((Pins.Valid() == false) || (Pins.GetNumPins() == 0)) {
            std::stringstream errorStr;
            errorStr << "Error detected by \"VI::StartSequence()\": Failed to start execution of Sequence \"" << Sequence << "\" for pins \"" << Pins << "\", due to invalid pins.";
            UTL_ReportError (UTL_ERR_INVALID_PIN, errorStr.str().c_str(), UTL_VOID, NO_SITES, "Sequence", Sequence, "Pins", Pins, __FILE__, __LINE__);
            return;
        }
        // Step 2 : Check whether sequence definition is complete or not
        if (slms_seq->GetValidDefine() == false) {
            std::stringstream errorStr;
            errorStr << "Error detected by \"VI::StartSequence()\": Failed to start execution of Sequence \"" << Sequence << "\" for pins \"" << Pins << "\", due to incomplete sequence definition. Sequence definition must be completed using \"VI::EndSequence()\" prior to \"VI::StartSequence()\".";
            UTL_ReportError (UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "Sequence", Sequence, "Pins", Pins, __FILE__, __LINE__);
            return;
        }
        // Step 3 : Check the given Pins are sub-set of the sequence definition
        const PinML& seqPins(slms_seq->GetPins());
        if ((Pins <= seqPins) == false) {
            std::stringstream errorStr;
            errorStr << "Error detected by \"VI::StartSequence()\": Failed to start execution of Sequence \"" << Sequence << "\" for pins \"" << Pins << "\". All supplied pins to \"VI::StartSequence()\" must be subset or equal to the sequence definition pins. One or more given pins are found missing from the sequence definition.";
            UTL_ReportError (UTL_ERR_INVALID_PIN, errorStr.str().c_str(), UTL_VOID, NO_SITES, "Sequence", Sequence, "Pins", Pins, "Sequence definition Pins", seqPins, __FILE__, __LINE__);
            return;
        }
        // Step 4 : Notify the physical driver of start of sequence
        viPropertyManager->WriteProperty(VI_PR_SEQUENCE_CONTROL, Pins, UTL_VI_SLMS_SEQUENCE_STRUCT (UTL_VI_SEQUENCE_START_TASK, slms_seq));
    }
}

/// Stop/Abort the exeuction of a given sequence
/// Supports stopping execution of sequence for sub-set of pins
/// For shared SLMS source on AT1x, stopping one pin will also stop others
void UTL_VI::StopSequence (const PinML& Pins)
{
    IDRIVER_TRACE();
    // Step 1 : Notify the physical driver to stop sequence execution for given pins
    viPropertyManager->WriteProperty(VI_PR_SEQUENCE_CONTROL, Pins, UTL_VI_SLMS_SEQUENCE_STRUCT (UTL_VI_SEQUENCE_STOP_TASK, NULL));
}

// ---------------------------------------------------------------------------
// Miscellaneous Execute
//-------------------------------------------------------------------------------------------------
// Sets the timeout for the vi measurement
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetTimeout (const FloatS& time)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_TIMEOUT, time);
}

//-------------------------------------------------------------------------------------------------
// Sets the voltage for the rails
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetRailsV (const PinML& pins, const FloatM& VMax, const FloatM& VMin)
{
    int num_pins = pins.GetNumPins();
    FloatM1D VMaxM1D (num_pins, VMax);
    FloatM1D VMinM1D (num_pins, VMin);
    SetRailsV (pins, VMaxM1D, VMinM1D);
}

void UTL_VI::SetRailsV (const PinML& pins, const FloatM& VMax, const FloatM& VMin, const VIRailsModeM& RailMode)
{
    int num_pins = pins.GetNumPins();
    FloatM1D VMaxM1D (num_pins, VMax);
    FloatM1D VMinM1D (num_pins, VMin);
	VIRailsModeM1D RailModeM1D(num_pins, RailMode);
    SetRailsV (pins, VMaxM1D, VMinM1D, RailModeM1D);
}

void UTL_VI::EnableAutomaticRails (const PinML& pins)
{
	IDRIVER_TRACE();
	viPropertyManager->WriteProperty(VI_PR_RAILSV_SETUP, pins, UTL_VI_RAILS_SETUP_STRUCT( UTL_AUTO_RAILS_TASK, UTL_VOID, UTL_VOID));
}

void UTL_VI::SetRailsV (const PinML& pins, const FloatM1D& VMax, const FloatM1D& VMin)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty(VI_PR_RAILSV_SETUP, pins, UTL_VI_RAILS_SETUP_STRUCT( UTL_RAILSV_TASK, VMax, VMin));
}

void UTL_VI::SetRailsV (const PinML& pins, const FloatM1D& VMax, const FloatM1D& VMin, const VIRailsModeM1D& RailMode)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty(VI_PR_RAILSV_SETUP, pins, UTL_VI_RAILS_SETUP_STRUCT( UTL_RAILSV_TASK, VMax, VMin, RailMode));
}

//-------------------------------------------------------------------------------------------------
// Waits for the measurement to complete
//-------------------------------------------------------------------------------------------------
BoolM UTL_VI::Wait (const PinM& pin)
{   
    IDRIVER_TRACE();
    BoolM1D statusM1D (1);
    viPropertyManager->ReadProperty(VI_PR_WAIT, pin, statusM1D, UTL_VOID);
    return statusM1D[0];
}

BoolM1D UTL_VI::Wait (const PinML& pins)
{   
    IDRIVER_TRACE();
    BoolM1D statusM1D (pins.GetNumPins());
    viPropertyManager->ReadProperty(VI_PR_WAIT, pins, statusM1D, UTL_VOID);
    return statusM1D;
}

//-------------------------------------------------------------------------------------------------
// Waits for the charge to complete
//-------------------------------------------------------------------------------------------------
BoolM UTL_VI::WaitForCharge (const PinM& pin)
{
    IDRIVER_TRACE();
    BoolM1D statusM1D (1);
    viPropertyManager->ReadProperty(VI_PR_WAIT_FOR_CHARGE, pin, statusM1D, UTL_VOID);
    return statusM1D[0];
}

BoolM1D UTL_VI::WaitForCharge (const PinML& pins)
{
    IDRIVER_TRACE();
    BoolM1D statusM1D (pins.GetNumPins());
    viPropertyManager->ReadProperty(VI_PR_WAIT_FOR_CHARGE, pins, statusM1D, UTL_VOID);
    return statusM1D;
}

//-------------------------------------------------------------------------------------------------
// Sets the charge wait threshold
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetChargeWaitThreshold (const PinML& pins, const FloatM& threshold)
{
    FloatM1D threshM1D (pins.GetNumPins(), threshold);
    SetChargeWaitThreshold (pins, threshM1D);
}

void UTL_VI::SetChargeWaitThreshold (const PinML& pins, const FloatM1D& threshold)
{
    IDRIVER_TRACE();
	viPropertyManager->WriteProperty(VI_PR_CHARGE_WAIT_THRESHOLD, pins, threshold);
}

//-------------------------------------------------------------------------------------------------
// Gets the Charge Wait Threshold
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetChargeWaitThreshold (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D  (1);
    viPropertyManager->GetProperty(VI_PR_CHARGE_WAIT_THRESHOLD, pin, valueM1D);
    return valueM1D[0];
}

FloatM1D UTL_VI::GetChargeWaitThreshold (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_CHARGE_WAIT_THRESHOLD, pins, valueM1D);
    return valueM1D;
}

//-------------------------------------------------------------------------------------------------
// Gets the Timeout value
//-------------------------------------------------------------------------------------------------
FloatS UTL_VI::GetTimeout (void)
{
    IDRIVER_TRACE();
    FloatS time;
    viPropertyManager->GetProperty(VI_PR_TIMEOUT, time);
    return time;
}

//-------------------------------------------------------------------------------------------------
// Gets the Alarm Status
//-------------------------------------------------------------------------------------------------
IntM UTL_VI::ReadAlarms (const PinM& pin)
{
    return ReadAlarms( pin, VI_ALARM_ALLBITS );
}

IntM1D UTL_VI::ReadAlarms (const PinML& pins)
{
    return ReadAlarms( pins, VI_ALARM_ALLBITS );
}

IntM UTL_VI::ReadAlarms (const PinM& pin, const IntS alarmsToClear )
{
    IDRIVER_TRACE();
    IntM1D alarmsM1D  (1);
    UTL_VI_READALARM_STRUCT alarmStruct( alarmsToClear, alarmsM1D );
    viPropertyManager->ReadProperty(VI_PR_ALARM_STATUS, pin,  alarmStruct );
    return alarmsM1D[0];
}

IntM1D UTL_VI::ReadAlarms (const PinML& pins, const IntS alarmsToClear )
{
    IDRIVER_TRACE();
    IntM1D alarmsM1D  (pins.GetNumPins());
    UTL_VI_READALARM_STRUCT alarmStruct( alarmsToClear, alarmsM1D );
    viPropertyManager->ReadProperty(VI_PR_ALARM_STATUS, pins,  alarmStruct);
    return alarmsM1D;
}

//-------------------------------------------------------------------------------------------------
// Gets max voltage value for the Rails
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetRailVmax (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D (1);
    viPropertyManager->GetProperty(VI_PR_VRAIL_MAX, pin, valueM1D);
    return valueM1D[0];
}

FloatM1D UTL_VI::GetRailVmax (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_VRAIL_MAX, pins, valueM1D);
    return valueM1D;
}

//-------------------------------------------------------------------------------------------------
// Gets miv voltage value for the Rails
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetRailVmin (const PinM& pin)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D (1);
    viPropertyManager->GetProperty(VI_PR_VRAIL_MIN, pin, valueM1D);
    return valueM1D[0];
}

FloatM1D UTL_VI::GetRailVmin (const PinML& pins)
{
    IDRIVER_TRACE();
    FloatM1D valueM1D (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_VRAIL_MIN, pins, valueM1D);
    return valueM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the rails mode.
//-------------------------------------------------------------------------------------------------
VIRailsModeM UTL_VI::GetRailsMode (const PinM& pin)
{
    IDRIVER_TRACE();
	VIRailsModeM1D modeM1D  (1);
    viPropertyManager->GetProperty(VI_PR_RAILS_MODE,  pin, modeM1D);
    return modeM1D[0];
}

VIRailsModeM1D UTL_VI::GetRailsMode (const PinML& pins)
{
    IDRIVER_TRACE();
    VIRailsModeM1D modeM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_RAILS_MODE,  pins, modeM1D);
    return modeM1D;
}

//-------------------------------------------------------------------------------------------------
// returns the auto rails state.
//-------------------------------------------------------------------------------------------------
BoolM UTL_VI::GetAutoRailsState (const PinM& pin)
{
    IDRIVER_TRACE();
    BoolM1D stateM1D  (1);
    viPropertyManager->GetProperty(VI_PR_RAILS_AUTO_ENABLED,  pin, stateM1D);
    return stateM1D[0];
}

BoolM1D UTL_VI::GetAutoRailsState (const PinML& pins)
{
    IDRIVER_TRACE();
    BoolM1D stateM1D  (pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_RAILS_AUTO_ENABLED,  pins, stateM1D);
    return stateM1D;
}


//-------------------------------------------------------------------------------------------------
// reads the amount of current-on duty cycle that is curently available to the user
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::ReadDutyCycleCredit (const PinM& Pin)
{
    IDRIVER_TRACE();
    FloatM1D dutyCycleCreditM1D (1);
    viPropertyManager->GetProperty(VI_PR_DUTY_CYCLE_CREDIT, Pin, dutyCycleCreditM1D);
    return dutyCycleCreditM1D[0];
}

FloatM1D UTL_VI::ReadDutyCycleCredit (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D dutyCycleCreditM1D (Pins.GetNumPins());
    viPropertyManager->GetProperty(VI_PR_DUTY_CYCLE_CREDIT, Pins, dutyCycleCreditM1D);
    return dutyCycleCreditM1D;
}

//-------------------------------------------------------------------------------------------------
// selects an HDVI source circuit
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetSource (const PinML& Pins, const VISourceS& Source)
{
    IDRIVER_TRACE();
    VISourceM const sourceM (Source);
    VISourceM1D const sourceM1D (Pins.GetNumPins(), sourceM);
    viPropertyManager->WriteProperty(VI_PR_SOURCE, Pins, sourceM1D);
}

//-------------------------------------------------------------------------------------------------
// Gets the HDVI source circuit selection
//-------------------------------------------------------------------------------------------------
VISourceM UTL_VI::GetSource (const PinM& Pin)
{
    IDRIVER_TRACE();
    VISourceM1D sourceM1D (1, VI_SOURCE_VIS);
    viPropertyManager->GetProperty(VI_PR_SOURCE, Pin, sourceM1D);
    return sourceM1D[0];
}

VISourceM1D UTL_VI::GetSource (const PinML& Pins)
{
    IDRIVER_TRACE();
    VISourceM1D sourceM1D (Pins.GetNumPins(), VI_SOURCE_VIS);
    viPropertyManager->GetProperty(VI_PR_SOURCE, Pins, sourceM1D);
    return sourceM1D;
}

//-------------------------------------------------------------------------------------------------
//  sets the accuracy for HDVI this affects only the VIS force voltage accuracy. In high accuracy 
//  mode the hardware measures and corrects each set point at the cost of test time
//-------------------------------------------------------------------------------------------------
void UTL_VI::SetAccuracy (const PinML& Pins, const VIAccuracyS& Accuracy)
{
    IDRIVER_TRACE();
    VIAccuracyM const accuracyM (Accuracy);
    VIAccuracyM1D const accuracyM1D (Pins.GetNumPins(), accuracyM); 
    viPropertyManager->WriteProperty(VI_PR_ACCURACY, Pins, accuracyM1D);
}

//-------------------------------------------------------------------------------------------------
// gets the accuracy
//-------------------------------------------------------------------------------------------------
VIAccuracyM UTL_VI::GetAccuracy (const PinM& Pin)
{
    IDRIVER_TRACE();
    VIAccuracyM1D accuracyM1D (1, VI_ACCURACY_HIGH);
    viPropertyManager->GetProperty(VI_PR_ACCURACY, Pin, accuracyM1D);
    return accuracyM1D[0];
}

VIAccuracyM1D UTL_VI::GetAccuracy (const PinML& Pins)
{
    IDRIVER_TRACE();
    VIAccuracyM1D accuracyM1D (Pins.GetNumPins(), VI_ACCURACY_HIGH);
    viPropertyManager->GetProperty(VI_PR_ACCURACY, Pins, accuracyM1D);
    return accuracyM1D;
}

FloatM UTL_VI::ReadOutputResistance (const PinM&  Pin)
{
	PinML pins = Pin;
	FloatM1D ResultsM1D (1);
	ResultsM1D = ReadOutputResistance(pins);
	return ResultsM1D[0];
}

FloatM1D UTL_VI::ReadOutputResistance (const PinML& Pins)
{
	IDRIVER_TRACE();
	FloatM1D ResultsM1D (Pins.GetNumPins(), 0.0);
	viPropertyManager->ReadProperty(VI_PR_READ_OUTPUT_RESISTANCE, Pins, ResultsM1D, UTL_VOID);
	return ResultsM1D;
}

//-------------------------------------------------------------------------------------------------
// Set the kelvin alarm threshold of the VI pins
//-------------------------------------------------------------------------------------------------
BoolM UTL_VI::SetKelvinAlarmThreshold (const PinM& pin, const FloatM& threshold)
{
  PinML pins = pin;
  FloatM1D thresholdM1D (1, threshold);
  return SetKelvinAlarmThreshold (pins, thresholdM1D)[0];
}

BoolM1D UTL_VI::SetKelvinAlarmThreshold (const PinML& pins, const FloatM& threshold)
{
  FloatM1D thresholdM1D (pins.GetNumPins(), threshold);
  return SetKelvinAlarmThreshold (pins, thresholdM1D);
}

BoolM1D UTL_VI::SetKelvinAlarmThreshold (const PinML& pins, const FloatM1D& threshold)
{
  IDRIVER_TRACE();
  int num_pins = pins.GetNumPins();
  BoolM1D success (num_pins);
  success = false;
  UTL_VI_KELVIN_ALARM_SETUP_STRUCT kelvinalarmStruct( UTL_SET_KELVIN_ALARM_THRESHOLD_TASK, threshold, success );
  viPropertyManager->WriteProperty(VI_PR_KELVIN_ALARM_SETUP, pins, kelvinalarmStruct);
  return success;
}

//-------------------------------------------------------------------------------------------------
// Get the kelvin alarm threshold of the VI pins
//-------------------------------------------------------------------------------------------------
FloatM UTL_VI::GetKelvinAlarmThreshold (const PinM& Pin)
{
  IDRIVER_TRACE();
  FloatM1D thresholdM1D (1);
  viPropertyManager->GetProperty(VI_PR_KELVIN_ALARM_THRESHOLD, Pin, thresholdM1D);
  return thresholdM1D[0];
}

FloatM1D UTL_VI::GetKelvinAlarmThreshold (const PinML& Pins)
{
  IDRIVER_TRACE();
  FloatM1D thresholdM1D (Pins.GetNumPins());
  viPropertyManager->GetProperty(VI_PR_KELVIN_ALARM_THRESHOLD, Pins, thresholdM1D);
  return thresholdM1D;
}

//-------------------------------------------------------------------------------------------------
// Test the Kelvin connection of the VI pins
//-------------------------------------------------------------------------------------------------
void UTL_VI::TestKelvin(const PinML& pins, VITestKelvinResultStruct& Results, const FloatM2D& SimulatedMeasureVoltage, const FloatM1D& Iforce, const FloatM1D& Rload, const FloatS& SettlingDelay, const VITestKelvinPathS& TestKelvinPath)
{
    IDRIVER_TRACE();
    constexpr int MAX_VALID_PATH(2); // the valid paths are VI_TEST_KELVIN_HIGHLOW and VI_TEST_KELVIN_HIGH
    int num_pins(pins.GetNumPins());
    if (Results.TestResultHigh.GetSize(1) < num_pins)
        Results.TestResultHigh.Resize(num_pins);
    if (Results.TestResultLow.GetSize(1) < num_pins)
        Results.TestResultLow.Resize(num_pins);
    if (Results.MeasureVoltage.GetSize(1) < num_pins || Results.MeasureVoltage.GetSize(2) < MAX_VALID_PATH)
        Results.MeasureVoltage.Resize(MAX_VALID_PATH, num_pins); // Kelvin high and low measure voltages.
    UTL_VI_TEST_KELVIN_STRUCT testKelvinStruct(Results, SimulatedMeasureVoltage, Iforce, Rload, SettlingDelay, TestKelvinPath);
    viPropertyManager->WriteProperty(VI_PR_TEST_KELVIN, pins, testKelvinStruct);
}

//-------------------------------------------------------------------------------------------------
// Test the Kelvin connection of the VI pins
//-------------------------------------------------------------------------------------------------
void UTL_VI::GetTestKelvinLimits(const PinML &Pins, FloatM2D &LowLimit, FloatM2D &HighLimit, const FloatM1D &Iforce, const FloatM1D &Rload, const VITestKelvinPathS &TestKelvinPath)
{
    UTL_VI_TEST_KELVIN_LIMITS_STRUCT testKelvinLimtsStruct(LowLimit, HighLimit, Iforce, Rload, TestKelvinPath);
    viPropertyManager->ReadProperty(VI_PR_TEST_KELVIN_LIMITS, Pins, testKelvinLimtsStruct);
}

//-------------------------------------------------------------------------------------------------
// used to convert the user level constraints to the proper driver level names
//-------------------------------------------------------------------------------------------------
static VI_PR ConvertConstrProp(VI_CONSTR property)
{
    switch(property)
    {
    case VI_CONSTR_VFORCE:
        return VI_PR_VFORCE_RANGE;

    case VI_CONSTR_IFORCE:
        return VI_PR_IFORCE_RANGE;

    case VI_CONSTR_VCLAMP_MAX:
        return VI_PR_VCLAMP_MAX;

    case VI_CONSTR_VCLAMP_MIN:
        return VI_PR_VCLAMP_MIN;

    case VI_CONSTR_ICLAMP_MAX:
        return VI_PR_ICLAMP_MAX;

    case VI_CONSTR_ICLAMP_MIN:
        return VI_PR_ICLAMP_MIN;

    case VI_CONSTR_VMEASURE: 
        return VI_PR_MEASURE_VRANGE;

    case VI_CONSTR_IMEASURE: 
        return VI_PR_MEASURE_IRANGE;

    case VI_CONSTR_MEASURE_SAMPLES: 
        return VI_PR_MEASURE_SAMPLES;

    case VI_CONSTR_MEASURE_DELAY: 
        return VI_PR_MEASURE_DELAY;

    case VI_CONSTR_MEASURE_TRIGGER_DELAY: 
        return VI_PR_MEASURE_TRIGGER_DELAY;

    case VI_CONSTR_GATE_TIME: 
        return VI_PR_GATE_TIME;

    case VI_CONSTR_RIPPLE_GAIN: 
        return VI_PR_RIPPLE_GAIN;

    case VI_CONSTR_CLOAD: 
        return VI_PR_COMPENSATIONV_CLOAD;

    case VI_CONSTR_COMP_T1: 
        return VI_PR_BANDWIDTH_T1;

    case VI_CONSTR_COMP_T2: 
        return VI_PR_BANDWIDTH_T2;

    case VI_CONSTR_COMP_GAIN: 
        return VI_PR_BANDWIDTH_GAIN;

    case VI_CONSTR_CONFIG_V:
        return VI_PR_CONFIG_V;

    case VI_CONSTR_CONFIG_I:
        return VI_PR_CONFIG_I;

    case VI_CONSTR_WAVEFORM_SAMPLE_RATE:
        return VI_PR_WAVEFORM_SAMPLE_RATE;

    case VI_CONSTR_WAVEFORM_LOOP_COUNT:
        return VI_PR_WAVEFORM_LOOP_COUNT;

    case VI_CONSTR_WAVEFORM_SAMPLES:
        return VI_PR_WAVEFORM_SAMPLES;

    case VI_CONSTR_CHARGE_WAIT_THRESHOLD:
        return VI_PR_CHARGE_WAIT_THRESHOLD;

    case VI_CONSTR_BANDWIDTH_FREQUENCY:
        return VI_PR_BANDWIDTH_FREQUENCY;

    case VI_CONSTR_KELVIN_ALARM_THRESHOLD:
        return VI_PR_KELVIN_ALARM_THRESHOLD;

    case VI_CONSTR_TRANSIENT_VOLTAGE:
        return VI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT;

    case VI_CONSTR_TRANSIENT_CURRENT:
        return VI_PR_TRANSIENTDETECT_CURRENT_LIMIT;
    }//switch
    //if we get here then there is an error.
    return VI_PR_NUM;
}

//-------------------------------------------------------------------------------------------------
// Gets the contraints
//-------------------------------------------------------------------------------------------------
void UTL_VI::GetConstraints  (const PinML& pins, VI_CONSTR property, IntS1D& maxConstraint, IntS1D& minConstraint)
{
    IDRIVER_TRACE();
	VI_PR vi_property = ConvertConstrProp(property);
    if(vi_property != VI_PR_NUM )viPropertyManager->GetPropertyConstraints (vi_property, pins, minConstraint, maxConstraint);
}

void UTL_VI::GetConstraints  (const PinML& pins, VI_CONSTR property, UnsignedS1D& maxConstraint, UnsignedS1D& minConstraint)
{
    IDRIVER_TRACE();
	VI_PR vi_property = ConvertConstrProp(property);
	if(vi_property != VI_PR_NUM )viPropertyManager->GetPropertyConstraints (vi_property, pins, minConstraint, maxConstraint);
}

void UTL_VI::GetConstraints  (const PinML& pins, VI_CONSTR property, FloatS1D& maxConstraint, FloatS1D& minConstraint)
{
    IDRIVER_TRACE();
	VI_PR vi_property = ConvertConstrProp(property);
	if(vi_property != VI_PR_NUM )viPropertyManager->GetPropertyConstraints (vi_property, pins, minConstraint, maxConstraint);
}

//-------------------------------------------------------------------------------------------------
//  Modify or Query the Alarm Masks
//-------------------------------------------------------------------------------------------------
void UTL_VI::ManageAlarms(const PinM& pin, const VIAlarmsActionS& action, UnsignedM& alarmMask, UnsignedM& alarmUnmask)
{
    PinML pins = pin;
    UnsignedM1D alarmMaskM1D  (1, alarmMask);
    UnsignedM1D alarmUnmaskM1D(1, alarmUnmask);
    ManageAlarms(pins, action, alarmMaskM1D, alarmUnmaskM1D);
    alarmMask = alarmMaskM1D[0];
    alarmUnmask = alarmUnmaskM1D[0];
}

void UTL_VI::ManageAlarms(const PinML& pins, const VIAlarmsActionS& action, UnsignedM1D& alarmMask, UnsignedM1D& alarmUnmask)
{
    IDRIVER_TRACE();
    if (action == VI_ALARM_ACTION_ALTER_MASKING) {
        viPropertyManager->WriteProperty(VI_PR_MANAGE_ALARM, pins, UTL_VI_MANAGE_ALARM_STRUCT(UTL_VI_MANAGE_ALARM_ALTER_MASKING_TASK, action, alarmMask, alarmUnmask));
    }
    else if (action == VI_ALARM_ACTION_GET_MASKING) {
        int num_pins = pins.GetNumPins();
        if (alarmMask.GetSize(1) < num_pins)
            alarmMask.Resize(num_pins);
        if (alarmUnmask.GetSize(1) < num_pins)
            alarmUnmask.Resize(num_pins);
        UTL_VI_MANAGE_ALARM_STRUCT manageAlarmStruct(UTL_VI_MANAGE_ALARM_GET_MASKING_TASK, action, alarmMask, alarmUnmask);
        viPropertyManager->ReadProperty(VI_PR_MANAGE_ALARM, pins, manageAlarmStruct);
    }
    else {
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                         "Error detected by \"VI::ManageAlarms(const PinML& pins, const VIAlarmsActionS& action, UnsignedM1D& alarmMask, UnsignedM1D& alarmUnmask)\": only supports VI_ALARM_ACTION_ALTER_MASKING and VI_ALARM_ACTION_GET_MASKING.",
                         NO_SITES, VIAlarmsActionS(action), __FILE__, __LINE__);
    }
}

//-------------------------------------------------------------------------------------------------
//  Query the additional info about the conditions that caused the particular alarm
//-------------------------------------------------------------------------------------------------
void UTL_VI::ManageAlarms(const PinM& pin, const VIAlarmsActionS& action, const IntM& alarmType, UnsignedM& alarmConditions)
{
    PinML pins = pin;
    IntM1D alarmTypeM1D(1, alarmType);
    UnsignedM1D alarmConditionsM1D(1, alarmConditions);
    ManageAlarms(pins, action, alarmTypeM1D, alarmConditionsM1D);
    alarmConditions = alarmConditionsM1D[0];
}

void UTL_VI::ManageAlarms(const PinML& pins, const VIAlarmsActionS& action, const IntM1D& alarmType, UnsignedM1D& alarmConditions)
{
    IDRIVER_TRACE();
    if (action == VI_ALARM_ACTION_GET_CONDITION) {
        int num_pins = pins.GetNumPins();
        if (alarmConditions.GetSize(1) < num_pins)
            alarmConditions.Resize(num_pins);
        UTL_VI_MANAGE_ALARM_STRUCT manageAlarmStruct(UTL_VI_MANAGE_ALARM_GET_CONDITION_TASK, action, alarmType, alarmConditions);
        viPropertyManager->ReadProperty(VI_PR_MANAGE_ALARM, pins, manageAlarmStruct);
    }
    else {
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                         "Error detected by \"VI::ManageAlarms(const PinML& pins, const VIAlarmsActionS& action, const IntM1D& alarmType, UnsignedM1D& alarmConditions)\": only supports VI_ALARM_ACTION_GET_CONDITION.",
                         NO_SITES, VIAlarmsActionS(action), __FILE__, __LINE__);
    }
}

//-------------------------------------------------------------------------------------------------
// Obtain a string to use for datalogging of a particular alarm type
//-------------------------------------------------------------------------------------------------
void UTL_VI::ManageAlarms(const PinM& pin, const VIAlarmsActionS& action, const IntM& alarmType, StringM& alarmDlog)
{
    PinML pins = pin;
    IntM1D alarmTypeM1D(1, alarmType);
    StringM1D alarmDlogM1D(1, alarmDlog);
    ManageAlarms(pins, action, alarmTypeM1D, alarmDlogM1D);
    alarmDlog = alarmDlogM1D[0];
}

void UTL_VI::ManageAlarms(const PinML& pins, const VIAlarmsActionS& action, const IntM1D& alarmType, StringM1D& alarmDlog)
{
    IDRIVER_TRACE();
    if (action == VI_ALARM_ACTION_GET_DLOG_STR) {
        int num_pins = pins.GetNumPins();
        if (alarmDlog.GetSize(1) < num_pins)
            alarmDlog.Resize(num_pins);
        UTL_VI_MANAGE_ALARM_STRUCT manageAlarmStruct(UTL_VI_MANAGE_ALARM_GET_DLOG_STR_TASK, action, alarmType, alarmDlog);
        viPropertyManager->ReadProperty(VI_PR_MANAGE_ALARM, pins, manageAlarmStruct);
    }
    else {
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                         "Error detected by \"VI::ManageAlarms(const PinML& pins, const VIAlarmsActionS& action, const IntM1D& alarmType, StringM1D& alarmDlog)\": only supports VI_ALARM_ACTION_GET_DLOG_STR.",
                         NO_SITES, VIAlarmsActionS(action), __FILE__, __LINE__);
    }
}

//-------------------------------------------------------------------------------------------------
// Generate a datalog of the alarms that were detected
//-------------------------------------------------------------------------------------------------
void UTL_VI::ManageAlarms(const PinM& pin, const VIAlarmsActionS& action, const UnsignedS& testId)
{
    PinML pins = pin;
    ManageAlarms(pins, action, testId);
}

void UTL_VI::ManageAlarms(const PinML& pins, const VIAlarmsActionS& action, const UnsignedS& testId)
{
    IDRIVER_TRACE();
    if (action == VI_ALARM_ACTION_DISPLAY_REPORT) {
        UTL_VI_MANAGE_ALARM_STRUCT manageAlarmStruct(UTL_VI_MANAGE_ALARM_DISPLAY_REPORT_TASK, action, testId);
        viPropertyManager->ReadProperty(VI_PR_MANAGE_ALARM, pins, manageAlarmStruct);
    }
    else {
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                         "Error detected by \"VI::ManageAlarms(const PinML& pins, const VIAlarmsActionS& action, const UnsignedS& testId)\": only supports VI_ALARM_ACTION_DISPLAY_REPORT.",
                         NO_SITES, VIAlarmsActionS(action), __FILE__, __LINE__);
    }
}

//-------------------------------------------------------------------------------------------------
// Get the alarm mask for the pin
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_VI::GetAlarmMask(const PinM& pin)
{
    PinML pins = pin;
    const UnsignedM1D& retM1D = GetAlarmMask(pins);
    return retM1D[0];
}

UnsignedM1D UTL_VI::GetAlarmMask(const PinML& pins)
{
    int num_pins = pins.GetNumPins();
    UnsignedM1D dummyM1D (pins.GetNumPins(), 0); //a placeholder, a dummy variable
    UnsignedM1D alarmMask(pins.GetNumPins(), 0);
    UTL_VI_MANAGE_ALARM_STRUCT manageAlarmStruct(UTL_VI_MANAGE_ALARM_GET_MASKING_TASK, VI_ALARM_ACTION_GET_MASKING, alarmMask, dummyM1D);
    //This overload of GetProperty(), that has UTL_GENERIC_STRUCT as the last parameter type, is just a wrapper. The underlying is calling UTL_PropertyManager::ReadGeneric<>() and PROPERTY::Read().
    //For consistency between GetXXX APIs, here is using GetProperty() instead of ReadProperty().
    viPropertyManager->GetProperty(VI_PR_MANAGE_ALARM, pins, manageAlarmStruct); 
    return alarmMask;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------

namespace UTL {

// Default constructor
VILeakageWavelet::
VILeakageWavelet() :
    ForceV(), StepTime(), ILimit(), PeakDetect(), NumSamples()
{
    // Intentionally left blank
}

// Constructor for creation of Sequenced Leakage Measurement System (SLMS) Wavelet
VILeakageWavelet::
VILeakageWavelet(const FloatS &FV, const FloatS &ST, const FloatS &IL, const BoolS &PD, const UnsignedS &NS) :
    ForceV(FV), StepTime(ST), ILimit(IL), PeakDetect(PD), NumSamples(NS)
{
    // Intentionally left blank
}

//-------------------------------------------------------------------------------------------------

/// Default constructor for returning Results using ReadLeakageResults() API
VILeakageResultStruct::
VILeakageResultStruct() :
    TestResult(),
    LeakageCurrent(), ForcedVoltage(), LeakageTime(),
    PeakCurrent(), PeakCurrentVoltage(), PeakCurrentTime()
{
    // Intentionally left blank
}

/// Constructor for VILeakageResultStruct for creating simulated results structure under simulation mode
VILeakageResultStruct::
VILeakageResultStruct(const UnsignedS& NumPins, const TMResultM &simTR, const FloatM &simBDI, const FloatM &simBDV, const FloatM &simBDT, const FloatM &simPC,  const FloatM &simPCV, const FloatM &simPCT) :
    TestResult(NumPins, simTR),
    LeakageCurrent(NumPins, simBDI), ForcedVoltage(NumPins, simBDV), LeakageTime(NumPins, simBDT),
    PeakCurrent(NumPins, simPC), PeakCurrentVoltage(NumPins, simPCV), PeakCurrentTime(NumPins, simPCT)
{
    // Intentionally left blank
}

/// Constructor for VILeakageResultStruct for creating per-pin simulated results structure under simulation mode
VILeakageResultStruct::
VILeakageResultStruct(const TMResultM1D &simTR, const FloatM1D &simBDI, const FloatM1D &simBDV, const FloatM1D &simBDT, const FloatM1D &simPC, const FloatM1D &simPCV, const FloatM1D &simPCT) :
    TestResult(simTR),
    LeakageCurrent(simBDI), ForcedVoltage(simBDV), LeakageTime(simBDT),
    PeakCurrent(simPC), PeakCurrentVoltage(simPCV), PeakCurrentTime(simPCT)
{
    // Intentionally left blank
}

//-------------------------------------------------------------------------------------------------
// Default constructor
VITestKelvinResultStruct::
VITestKelvinResultStruct() :
    TestResultHigh(), TestResultLow(), MeasureVoltage()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
// Sub-system: Focus Calibration
// ---------------------------------------------------------------------------
namespace {
    UTL_CALIBRATION_MODE convertMode(VICalibrationModeS const &mode, StringS const &calibrationContext) {
        switch (mode) {
        case VI_CALIBRATION_MODE_FV : return UTL_CALIBRATION_MODE_FV;
        case VI_CALIBRATION_MODE_MV : return UTL_CALIBRATION_MODE_MV;
        case VI_CALIBRATION_MODE_MVD: return UTL_CALIBRATION_MODE_MVD;
        default:
            std::ostringstream errorStr;
            errorStr << "Error detected by VI::AddCalibrationRow(): Calibration Mode \"" << mode << "\" is invalid. Valid Modes are VI_CALIBRATION_MODE_FV, VI_CALIBRATION_MODE_MV and VI_CALIBRATION_MODE_MVD.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", calibrationContext, "Mode", mode, __FILE__, __LINE__);
            return UTL_CALIBRATION_MODE_FV; // bogus value, unreachable in user apps (don't care for UT run)
        };
    }
}

// VICalibrationRow Default constructor
VICalibrationRow::VICalibrationRow() :
    Pins(UTL_VOID), RefPins(UTL_VOID), Mode(UTL_VOID), ValueMin(UTL_VOID), ValueMax(UTL_VOID),
    TriggerOnLotChange(UTL_VOID), TriggerOnThermalDrift(UTL_VOID),
    TriggerOnExpirationDuration(UTL_VOID), TriggerOnDeviation(UTL_VOID),
    TriggerOnCallCount(UTL_VOID)
{
    // Intentionally left blank
}

// Create a named CalibrationContext that will act as a container for multiple CalibrationRows.
// This statement must precede any AddCalibrationRow(), EndCalibration() statements.
void UTL_VI::DefineCalibration(const StringS &CalibrationContext, const PinM &DMMPin)
{
    IDRIVER_TRACE();

    // Step 1 : Validate the CalibrationContext and DMMPin are valid
    if (!CalibrationContext.Valid() || CalibrationContext.Length() == 0) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::DefineCalibration(): CalibrationContext name \"" << CalibrationContext << "\" is invalid. Valid CalibrationContext name is expected.";
        UTL_ReportError (UTL_ERR_INVALID_NAME, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, "DMMPin", DMMPin, __FILE__, __LINE__);
        return;
    }
    if (!DMMPin.Valid()) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::DefineCalibration(): DMMPin \"" << DMMPin << "\" is invalid. Valid DMMPin is expected.";
        UTL_ReportError (UTL_ERR_INVALID_PIN, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, "DMMPin", DMMPin, __FILE__, __LINE__);
        return;
    }
    if (viCalibrationManager->IsStandardCal(CalibrationContext)) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::DefineCalibration(): CalibrationContext name \"" << CalibrationContext << "\" is invalid. CalibrationContext name \"" << CalibrationContext << "\" is reserved.";
        UTL_ReportError (UTL_ERR_INVALID_NAME, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, "DMMPin", DMMPin, __FILE__, __LINE__);
        return;
    }
    // TODO validate DMMPin against system DMM pin? how (tb slot, label...)?

    // Step 2 : Check whether the CalibrationContext already exists
    if (viCalibrationManager->Find(CalibrationContext)) { // TODO error or delete,define?
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::DefineCalibration(): Failed to define already defined CalibrationContext name \"" << CalibrationContext << "\". Please use another name or call VI.DeleteCalibration() first to reuse the CalibrationContext name.";
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, "DMMPin", DMMPin, __FILE__, __LINE__);
        return;
    }

    // Step 3 : Create a new CalibrationContext and add it to viCalibrationManager at generic layer. viCalibrationManager ensures there are no duplicate CalibrationContexts as part add().
    viCalibrationManager->Add(std::make_unique<UTL_CALIBRATION>(CalibrationContext, DMMPin));
}

void UTL_VI::AddCalibrationRow(const StringS &CalibrationContext, const PinML &Pins, const VICalibrationModeS &Mode, const FloatS &ValueMin, const FloatS &ValueMax, const BoolS &TriggerOnLotChange, const FloatS &TriggerOnThermalDrift, const UnsignedS &TriggerOnExpirationDuration, const FloatS &TriggerOnDeviation, const UnsignedS &TriggerOnCallCount)
{
    AddCalibrationRow(CalibrationContext, Pins, UTL_VOID, Mode, ValueMin, ValueMax, TriggerOnLotChange, TriggerOnThermalDrift, TriggerOnExpirationDuration, TriggerOnDeviation, TriggerOnCallCount);
}

void UTL_VI::AddCalibrationRow(const StringS &CalibrationContext, const PinML &Pins, const PinML &RefPins, const VICalibrationModeS &Mode, const FloatS &ValueMin, const FloatS &ValueMax, const BoolS &TriggerOnLotChange, const FloatS &TriggerOnThermalDrift, const UnsignedS &TriggerOnExpirationDuration, const FloatS &TriggerOnDeviation, const UnsignedS &TriggerOnCallCount)
{
    IDRIVER_TRACE();
    if (viCalibrationManager->IsStandardCal(CalibrationContext)) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::AddCalibrationRow(): CalibrationContext name \"" << CalibrationContext << "\" is invalid. CalibrationContext name \"" << CalibrationContext << "\" is reserved.";
        UTL_ReportError(UTL_ERR_INVALID_NAME, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, __FILE__, __LINE__);
        return;
    }

    UTL_CALIBRATION_MODE const mode(convertMode(Mode, CalibrationContext)); // validate and convert
    UTL_CALIBRATION *calContext(viCalibrationManager->Find(CalibrationContext));
    if (!calContext) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::AddCalibrationRow(): Failed to find defined CalibrationContext name \"" << CalibrationContext << "\". Please call VI.DefineCalibration() first.";
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, __FILE__, __LINE__);
        return;
    }
    if (calContext->IsWellDefined()) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::AddCalibrationRow(): CalibrationContext name \"" << CalibrationContext << "\" is already fully defined. VI.AddCalibrationRow() must be call after VI.DefineCalibration() and before VI.EndCalibration().";
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, __FILE__, __LINE__);
        return;
    }

    calContext->AddRow(std::make_unique<UTL_CALIBRATION_ROW>(Pins, RefPins, mode, ValueMin, ValueMax, TriggerOnLotChange, TriggerOnThermalDrift, TriggerOnExpirationDuration, TriggerOnDeviation, TriggerOnCallCount));
}

void UTL_VI::EndCalibration(const StringS &CalibrationContext)
{
    IDRIVER_TRACE();
    if (viCalibrationManager->IsStandardCal(CalibrationContext)) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::EndCalibration(): CalibrationContext name \"" << CalibrationContext << "\" is invalid. CalibrationContext name \"" << CalibrationContext << "\" is reserved.";
        UTL_ReportError(UTL_ERR_INVALID_NAME, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, __FILE__, __LINE__);
        return;
    }
    UTL_CALIBRATION *calContext(viCalibrationManager->Find(CalibrationContext));
    if (!calContext) {
        return; // not defined: Notes from Niraj: just silently return, do not error nor care about extendedvalidation
    }
    if (calContext->IsWellDefined()) {
        return; // fully defined context: just silently return, do not error nor care about extendedvalidation
    }
    if (!calContext->GetRowCount()) {
        return; // no row: Notes from Niraj: just silently return, do not error nor care about extendedvalidation
    }
    // physical driver must call UTL_CALIBRATION_ROW::setStatus to UTL_CALIBRATION_STATUS_DEFINED on the calibration row
    // and also UTL_CALIBRATION_STATUS_VERIFY as necessary
    UTL_VI_CALIBRATION_STRUCT calStruct(UTL_CALIBRATION_DEFINE_TASK, calContext);
    viPropertyManager->WriteProperty(VI_PR_CALIBRATION, calContext->GetPins(), calStruct);
    calContext->Finalize();
}

void UTL_VI::DeleteCalibration(const StringS &CalibrationContext)
{
    IDRIVER_TRACE();
    if (viCalibrationManager->IsStandardCal(CalibrationContext)) {
        std::ostringstream errorStr;
        errorStr << "In VI::DeleteCalibration(): Reserved CalibrationContext named \"" << CalibrationContext << "\" cannot be deleted. Deletion is skipped.";
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, __FILE__, __LINE__);
        return;
    }
    UTL_CALIBRATION *calContext(viCalibrationManager->Find(CalibrationContext));
    if (!calContext)
        return; // nothing to do to an unknown CalibrationContext
    struct Deleter {
        Deleter(UTL_CALIBRATION_MANAGER *const viCalibrationManager, UTL_CALIBRATION *const calContext) :
          viCalibrationManager(viCalibrationManager), calContext(calContext), savedSites(ActiveSites) {
          RunTime.SetActiveSites(LoadedSites); // write calfactors to registers in pr must be for LoadedSites
        }
        ~Deleter() {
            viCalibrationManager->Erase(calContext); // also set active cal context to StandardCal if needed
            RunTime.SetActiveSites(savedSites);
        }
    private:
        UTL_CALIBRATION_MANAGER *const viCalibrationManager;
        UTL_CALIBRATION *calContext;
        Sites const savedSites;
    };
    Deleter deleter(viCalibrationManager, calContext);
    PinML const &definedPins(calContext->GetPins());
    if (!definedPins.Valid()) {
        // no row: Notes from Niraj: just silently return, do not error nor care about extendedvalidation
        return; // ~Deleter() cleans up viCalibrationManager
    }

    // allow physical drivers to clean internal caches for fully well defined CalibrationContext
    // physical drivers must not throw any errors. Only accepted error is Property not found for unsupported pins
    // if calContext is the active context, physical drivers must switch to StandardCal
    UTL_CALIBRATION_NO_PIN_STRUCT calStruct(UTL_CALIBRATION_DELETE_TASK, calContext);
    viPropertyManager->WriteProperty(VI_PR_CALIBRATION_NO_PIN, calStruct);
    // ~Deleter() cleans up viCalibrationManager
}

bool UTL_VI::IsCalibrationValid(const StringS &CalibrationContext)
{
    IDRIVER_TRACE();
    if (viCalibrationManager->IsStandardCal(CalibrationContext)) {
      return true; // allow to be called with StandardCal which is always valid
    }
    UTL_CALIBRATION *calContext(viCalibrationManager->Find(CalibrationContext));
    if (!calContext) {
        return false;// not defined: Notes from Niraj: just silently return, do not error nor care about extendedvalidation
    }
    return calContext->IsWellDefined();
}

TMResultM UTL_VI::SetActiveCalibration(const StringS &CalibrationContext, const VICalibrationTypeS &CalType)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::AnalogCalBus) == false)
        UTL_GenInstanceContextError("VI.SetActiveCalibration", OwnershipResource::AnalogCalBus);

    if (viCalibrationManager->IsStandardCal(CalibrationContext)) {
        std::ostringstream errorStr;
        errorStr << "In VI::SetActiveCalibration(): Reserved CalibrationContext named \"" << CalibrationContext << "\" is not allowed. Call VI.SelectStandardCalibration() instead.";
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, __FILE__, __LINE__);
        return TM_NOTEST;
    }

    UTL_CALIBRATION *calContext(viCalibrationManager->Find(CalibrationContext));
    // case3: switching to user focus cal (from StandardCal or another user focus cal or itself)
    if (!calContext) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::SetActiveCalibration(): Failed to find defined CalibrationContext name \"" << CalibrationContext << "\". Please call VI.DefineCalibration() first.";
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, "CalType", CalType, __FILE__, __LINE__);
        return TM_NOTEST;
    }
    if (!calContext->IsWellDefined()) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::SetActiveCalibration(): CalibrationContext name \"" << CalibrationContext << "\" has not been fully defined. Please call VI.EndCalibration() first.";
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, "CalType", CalType, __FILE__, __LINE__);
        return TM_NOTEST;
    }

    PinML const &definedPins(calContext->GetPins());
    calContext->ClearResult();

    // now ready for pr CALIBRATION to perform task with
    // case3: UsrFocusCal: calContext=usrCal,name; definedPins=   usrCal.definedPins
    switch (CalType) {
    case VI_CALIBRATION_CHECK: {
        // checks triggers for Focus Calibration validity
        // currently active CalibrationContext and calfactors are undisturbed
        // returns TM_NOTEST if user pre-setup does not match setup of CalibrationContext
        // returns TM_FAIL if Calibration is needed (triggers are not all satisfied)
        // returns TM_PASS if Calibration is not needed (all triggers are satisfied)

        // physical driver must report result by calling UTL_CALIBRATION.SetResult(TM_*)
        UTL_VI_CALIBRATION_STRUCT calStruct(UTL_CALIBRATION_VERIFY_TASK, calContext, CalType);
        viPropertyManager->WriteProperty(VI_PR_CALIBRATION, definedPins, calStruct);
        break;
    }
    case VI_CALIBRATION_EXECUTE: {
        // force execution of the Focus Calibration
        // update active CalibrationContext and calfactors if pass
        // currently active CalibrationContext and calfactors are undisturbed if not pass
        // returns TM_NOTEST if user pre-setup does not match setup of CalibrationContext
        // returns TM_FAIL if calibration or verify fail
        // returns TM_PASS if calibration and verify pass

        // 1. Calibrate
        // physical driver must report result by calling UTL_CALIBRATION.SetResult(TM_*)
        UTL_VI_CALIBRATION_STRUCT calStruct(UTL_CALIBRATION_CALIBRATE_TASK, calContext, CalType);
        viPropertyManager->WriteProperty(VI_PR_CALIBRATION, definedPins, calStruct);

        // 2. if all pass, verify if needed
        if (calContext->IsResultAllEqual(TM_PASS) && calContext->IsNeedVerify()) {
            // physical driver acts on verify pins and must report result by calling UTL_CALIBRATION.SetResult(TM_*)
            calStruct.Task = UTL_CALIBRATION_VERIFY_TASK;
            viPropertyManager->WriteProperty(VI_PR_CALIBRATION, definedPins, calStruct);
        }

        // 3. if pass apply new CalibrationContext else cleanup by reverting back to previous active CalibrationContext
        if (!calContext->IsResultAllEqual(TM_PASS)) { // revert to previous active CalibrationContext
            calStruct.Task = UTL_CALIBRATION_REVERT_TASK;
            viPropertyManager->WriteProperty(VI_PR_CALIBRATION, definedPins, calStruct);
        }
        else { // apply new CalibrationContext
            UTL_CALIBRATION_NO_PIN_STRUCT calStruct(UTL_CALIBRATION_APPLY_TASK, calContext);
            viPropertyManager->WriteProperty(VI_PR_CALIBRATION_NO_PIN, calStruct);
            viCalibrationManager->SetNameActive(CalibrationContext); // store active context
        }
        break;
    }
    case VI_CALIBRATION_CHECK_AND_EXECUTE: {
        // currently active CalibrationContext and calfactors are undisturbed
        // returns TM_NOTEST if user pre-setup does not match setup of CalibrationContext
        // returns TM_FAIL if Calibration is needed (triggers are not all satisfied)
        // returns TM_PASS if Calibration is not needed (all triggers are satisfied)

        // 1. checks triggers for Focus Calibration validity
        // physical driver must report result by calling UTL_CALIBRATION.SetResult(TM_*)
        UTL_VI_CALIBRATION_STRUCT calStruct(UTL_CALIBRATION_VERIFY_TASK, calContext, CalType);
        viPropertyManager->WriteProperty(VI_PR_CALIBRATION, definedPins, calStruct);
        if (calContext->IsResultAllEqual(TM_PASS)) {
            viCalibrationManager->SetNameActive(CalibrationContext); // store active context          
            break; // no need to recal
        }
        if (calContext->GetResource(TM_NOTEST).any()) {
            break; // failed pre-setup validation, no need to cal
        }
        // else need cal

        // 2. Calibrate
        // physical driver acts on verify pins and must report result by calling UTL_CALIBRATION.SetResult(TM_*)
        calStruct.Task = UTL_CALIBRATION_CALIBRATE_TASK;
        viPropertyManager->WriteProperty(VI_PR_CALIBRATION, definedPins, calStruct);

        // 3. if pass, verify if needed
        if (calContext->IsResultAllEqual(TM_PASS) && calContext->IsNeedVerify()) {
            // physical driver acts on verify pins and must report result by calling UTL_CALIBRATION.SetResult(TM_*)
            // VERIFY_TASK with CalType EXECUTE has different flow then previous call VERIFY_TASK with CHECK_AND_EXECUTE
            viPropertyManager->WriteProperty(VI_PR_CALIBRATION, definedPins, UTL_VI_CALIBRATION_STRUCT(UTL_CALIBRATION_VERIFY_TASK, calContext, VI_CALIBRATION_EXECUTE));
        }

        // 4. if pass apply new CalibrationContext else cleanup by reverting back to previous active CalibrationContext
        if (!calContext->IsResultAllEqual(TM_PASS)) { // revert to previous active CalibrationContext
            calStruct.Task = UTL_CALIBRATION_REVERT_TASK;
            viPropertyManager->WriteProperty(VI_PR_CALIBRATION, definedPins, calStruct);
        }
        else { // apply new CalibrationContext
            UTL_CALIBRATION_NO_PIN_STRUCT calStruct(UTL_CALIBRATION_APPLY_TASK, calContext);
            viPropertyManager->WriteProperty(VI_PR_CALIBRATION_NO_PIN, calStruct);
            viCalibrationManager->SetNameActive(CalibrationContext); // store active context
        }
      break;
    }
    default: break;
    }

    // fill in result
    TMResultM resultM(TM_PASS);
    LTXC::Core::ResourceManager::SiteGroups const &siteGrps(LTXC::Core::ResourceManager::Reference().getSiteGroups());
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
        SITE const site(*str);
        LTXC::Core::ResourceGroup const &siteRsrc(*(siteGrps.at(site)));
        if (calContext->GetResource(TM_NOTEST).hasIntersect(siteRsrc))
            resultM[site] = TM_NOTEST;
        if (calContext->GetResource(TM_FAIL).hasIntersect(siteRsrc))
            resultM[site] = TM_FAIL;
    }
    return resultM;
}

void UTL_VI::SetStandardCalibration()
{
    IDRIVER_TRACE();
    StringM const &calCxtActiveM(viCalibrationManager->GetNameActive());
    StringS1D calCxtActiveS1D;
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
        StringS const calCxtActive(calCxtActiveM[*str]);
        if (viCalibrationManager->IsStandardCal(calCxtActive))
            continue; // case1: already using StandardCal: nothing else to do: skip
        if (!calCxtActiveS1D.AnyEqual(calCxtActive))
            calCxtActiveS1D.Resize(calCxtActiveS1D.GetSize() + 1, calCxtActive);
    }

    // case2: switching from user focus cal to StandardCal
    // now ready for pr CALIBRATION to perform UTL_CALIBRATION_SET_TASK with
    // case2: StandardCal: calContext=nullptr    ; definedPins=activeCal.definedPins
    for (RWStringS1DIter str = calCxtActiveS1D.Begin(); !str.End(); ++str) {
        // physical driver must switch from last active user Calibration Context to StandardCal
        UTL_CALIBRATION *activeCalContext(viCalibrationManager->Find(*str));
        UTL_CALIBRATION_NO_PIN_STRUCT calStruct(UTL_CALIBRATION_STANDARD_CAL_TASK, activeCalContext);
        viPropertyManager->WriteProperty(VI_PR_CALIBRATION_NO_PIN, calStruct);
    }
    viCalibrationManager->SetNameActive(); // set StandardCal as active context
}

StringM UTL_VI::GetActiveCalibration()
{
    IDRIVER_TRACE();
    return viCalibrationManager->GetNameActive();
}

StringS1D UTL_VI::GetCalibrationNames()
{
    IDRIVER_TRACE();
    return viCalibrationManager->GetNames();
}

PinM UTL_VI::GetCalibrationDMMPin(const StringS &CalibrationContext)
{
    IDRIVER_TRACE();
    UTL_CALIBRATION *calContext(viCalibrationManager->Find(CalibrationContext));
    if (!calContext) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::GetCalibrationDMMPin(): Failed to find defined CalibrationContext name \"" << CalibrationContext << "\". Please call VI.DefineCalibration() first.";
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, __FILE__, __LINE__);
        return UTL_VOID;
    }
    return calContext->GetDmmPin();
}

UnsignedS UTL_VI::GetCalibrationRowCount(const StringS &CalibrationContext)
{
    IDRIVER_TRACE();
    UTL_CALIBRATION *calContext(viCalibrationManager->Find(CalibrationContext));
    if (!calContext) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::GetCalibrationRowCount(): Failed to find defined CalibrationContext name \"" << CalibrationContext << "\". Please call VI.DefineCalibration() first.";
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, __FILE__, __LINE__);
        return 0;
    }

    return calContext->GetRowCount();
}

void UTL_VI::GetCalibrationRow(const StringS &CalibrationContext, const UnsignedS &Index, VICalibrationRow &CalibrationRow)
{
    IDRIVER_TRACE();
    UTL_CALIBRATION *calContext(viCalibrationManager->Find(CalibrationContext));
    if (!calContext) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::GetCalibrationRow(): Failed to find defined CalibrationContext name \"" << CalibrationContext << "\". Please call VI.DefineCalibration() first.";
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, __FILE__, __LINE__);
        return;
    }
    if (Index >= calContext->GetRowCount()) {
        std::ostringstream errorStr;
        errorStr << "Error detected by VI::GetCalibrationRow(): Index is out of range. Index must be less than the RowCount.";
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errorStr.str().c_str(), UTL_VOID, NO_SITES, "CalibrationContext", CalibrationContext, "Index", IntS(Index), "RowCount", IntS(calContext->GetRowCount()), __FILE__, __LINE__);
        return;
    }
    UTL_CALIBRATION_ROW const &row(calContext->GetRow(Index));
    CalibrationRow.Pins    = row.GetPins();
    CalibrationRow.RefPins = row.GetRefPins();
    switch (row.GetMode()) {
    default:
    case UTL_CALIBRATION_MODE_FV : CalibrationRow.Mode = VI_CALIBRATION_MODE_FV; break;
    case UTL_CALIBRATION_MODE_MV : CalibrationRow.Mode = VI_CALIBRATION_MODE_MV; break;
    case UTL_CALIBRATION_MODE_MVD: CalibrationRow.Mode = VI_CALIBRATION_MODE_MVD; break;
    };
    CalibrationRow.ValueMin                    = row.GetValueMin();
    CalibrationRow.ValueMax                    = row.GetValueMax();
    CalibrationRow.TriggerOnLotChange          = row.GetTriggerOnLotChange();
    CalibrationRow.TriggerOnThermalDrift       = row.GetTriggerOnThermalDrift();
    CalibrationRow.TriggerOnExpirationDuration = row.GetTriggerOnExpirationDuration();
    CalibrationRow.TriggerOnDeviation          = row.GetTriggerOnDeviation();
    CalibrationRow.TriggerOnCallCount          = row.GetTriggerOnCallCount();
}

} // namespace UTL

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
