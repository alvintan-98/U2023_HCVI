
#ifndef Qfvi_H
#define Qfvi_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "QfviBoard.h"
#include <map>

enum QFVI_WFC_STATE {
    QFVI_WFC_INIT             = 0x0000,
    QFVI_WFC_TIMED_OUT        = 0x0001,
    QFVI_WFC_REQS_RECHARGE    = 0x0002,
    QFVI_WFC_REQS_GATE_OFF    = 0x0004,
    QFVI_WFC_REQS_CLEAR       = 0x0008,
    QFVI_WFC_AUTO_RAILS       = 0x0010,
    QFVI_WFC_STAGES           = (QFVI_WFC_REQS_RECHARGE | QFVI_WFC_REQS_GATE_OFF | QFVI_WFC_REQS_CLEAR | QFVI_WFC_AUTO_RAILS)
};

struct QfviWFCState
{
    private:
    QFVI_WFC_STATE  state_flags;
    int             master_channel;

    public:
    QfviWFCState () : state_flags(QFVI_WFC_INIT), master_channel(-1) { }
    void InitFlags ()            { state_flags = QFVI_WFC_INIT; }
    void SetFlags (int flags)    { state_flags = (QFVI_WFC_STATE)(state_flags | flags); }
    void ClearFlags (int flags)  { state_flags = (QFVI_WFC_STATE)(state_flags & ~flags); }
    bool AnyFlagSet (int flags)  const { return ((state_flags & flags) != 0) ? true : false; }

    void SetMasterChannel (int ch) { master_channel = ch; }
    int GetMasterChannel () { return master_channel; }
};

struct QfviChannelMultiplier //! This structure is used with interconnect mode
{
	QFVI_CHANNEL_MODE mode;
	double range;
	double multiplier;
};


class IDRIVERS_API StiQfvi : public StiIDriver
{
    friend class QfviPropertySet;
    public:
    // General API
    static BOOL     IsQfvi   (UINT slot);
//    static UINT      ChannelCount   (UINT slot);
//    static int       GetProgrammedSamples (UINT slot, UINT pin);

    StiQfvi() {};
    ~StiQfvi() {};
    // Required overrides.
    STISTATUS BoardInit        (UINT slot);
    STISTATUS ChannelInit      (UINT* slots, UINT* pins, UINT cnt);
    BOOL SyncShadow            (UINT slot);
    BOOL IsThis                (UINT slot);
    StiQfviBoard* GetBoard     (UINT slot);
    const char* GetTraceModule (void) {return "Qfvi Driver API";}
    const char* GetTraceId     (void) {return "Qfvi Driver";}
//////////////////////////
    virtual STISTATUS FPGARev   (UINT slot, UINT FPGA, char* name, int* rev);
    STISTATUS CPLDRev (UINT slot, UINT pin, int& rev);
      // Initialization APIs - in overrides

      // set APIs

    QFVI_CLAMP_ALARM_STATE ClampAlarms  (UINT slot, UINT pin);
    STISTATUS ClearClampAlarms          (UINT slot, UINT pin);
    QFVI_GATE_ALARM_STATE GateAlarms    (UINT slot, UINT pin);
    STISTATUS ClearGateAlarms           (UINT slot, UINT pin);
    QFVI_TRANSIENT_ALARM_STATE TransientDetectAlarms (UINT slot, UINT pin);
    STISTATUS ClearTransientDetectAlarms (UINT slot, UINT pin, QFVI_TRANSIENT_ALARM_STATE mask = QFVI_TRANSIENT_ALARM_BOTH);
    double    ReadDutyCycleCredit       (UINT slot, UINT pin);

       // Connect/disconnect
    STISTATUS Connect                   (UINT slot, UINT pin, QFVI_CONNECTION_MODE mode, QFVI_SWITCH_MODE gate = QFVI_GATE_SWITCH);
    STISTATUS ConnectM                  (const unsigned short * chan, const unsigned short cnt, QFVI_CONNECTION_MODE mode, QFVI_SWITCH_MODE gate = QFVI_GATE_SWITCH, const unsigned short * slot = NULL);

	//connect qfvi ripple bus
    STISTATUS ConnectModulation         (UINT slot, UINT pin);

    STISTATUS Disconnect                (UINT slot, UINT pin);
    STISTATUS DisconnectModulation      (UINT slot, UINT pin);

    STISTATUS GateOff                   (QFVI_GATEOFF_MODE mode = QFVI_GATEOFF_DEFAULT);
    STISTATUS GateOff                   (UINT slot, UINT pin, QFVI_GATEOFF_MODE mode = QFVI_GATEOFF_DEFAULT);
    STISTATUS GateOn                    (void);
    STISTATUS GateOn                    (UINT slot, UINT pin);
    BOOL      IsGatedOff                (UINT slot, UINT pin);
    BOOL      IsGatedOn                 (UINT slot, UINT pin);

    // MEASURE
// set qfvi to measure 
    STISTATUS SetMeasure                (UINT slot, UINT pin, QFVI_CHANNEL_MODE measureMode, float measureRange=TR_NO_FLOAT, BOOL measureFilter = TRUE);
    double    MeasureAverage            (UINT slot, UINT pin, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    
    STISTATUS Measure                   (UINT slot, UINT pin, double* results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    Measure                   (UINT slot, UINT pin);
    STISTATUS MeasureSetup              (UINT slot, UINT pin, QFVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);

    STISTATUS ReadMeasured              (UINT slot, UINT pin, double* results, int samples);
    STISTATUS ReadMeasuredM             (UINT *slot, UINT *pin, const unsigned short cnt, double** results, int* samples);       // added   SPR UTLX142117
    double    ReadMeasuredAverage       (UINT slot, UINT pin, int samples = 0);
    int       ReadSampleCount           (UINT slot, UINT pin);
    STISTATUS ClearSampleMemory         (UINT slot, UINT pin);

       // Set current/voltage/relays/clamps
//  	STISTATUS ReadMeasuredM             (const unsigned short * chan, const unsigned short cnt, double** results, int* samples);
	STISTATUS SetCurrent            (UINT slot, UINT pin, double forceCurrent, double iRange = TR_NO_FLOAT, BOOL ampMeterCompensation = FALSE);

	//////////////////////////////////////
	//
	//	NOTE : for DCV use only
	//
	STISTATUS SetCurrentRangeDCV    (UINT slot, UINT pin, double range );
	//
	//////////////////////////////////////
	STISTATUS SetForceM             (UINT * inputSlots, UINT * inputPins, const unsigned short cnt, QFVI_CHANNEL_MODE channelMode, double* force,
										 double* range = NULL,
										 BOOL* ampMeterCompensation = NULL, BOOL* voltageSupplyMode = NULL);

        STISTATUS SetIClamps            (UINT slot, UINT pin,
                                                    double iClampHi, double iClampLo,
                                                    double clampRange = TR_NO_FLOAT);
        STISTATUS SetPowerRails         (UINT slot, UINT pin, double minRail=TR_NO_FLOAT, double maxRail=TR_NO_FLOAT, QFVI_POWER_RAIL switch_mode = QFVI_RAIL_AUTO);
        STISTATUS SetPowerRailsMode     (UINT slot, UINT pin, BOOL automatic );


        STISTATUS SetVClamps            (UINT slot, UINT pin,
                                                    double vClampHi, double vClampLo,
                                                    double clampRange = TR_NO_FLOAT);
        STISTATUS SetRelays             (UINT slot, UINT pin, QFVI_RELAY_COMMAND command, QFVI_RELAY_SET relays);

        STISTATUS SetVoltage            (UINT slot, UINT pin, double forceVoltage,
                                                    double range = TR_NO_FLOAT,
                                                    BOOL ampMeterCompensation = FALSE,
                                                    BOOL voltageSupplyMode = FALSE);

        STISTATUS SetVoltageM           (const unsigned short * chan, const unsigned short cnt, double* forceVoltage,
										 double* vRange = NULL,
										 BOOL* ampMeterCompensation = NULL);
	//////// AUX

    STISTATUS PulseSetup                (UINT slot, UINT pin, double gateOnTime,
                                         QFVI_GATE_SOURCE source = QFVI_CPU, QFVI_GATE_TRIG_MODE mode = QFVI_EDGE,
                                         SYNCBUS_LINE line = SYNCBUS_LINE_1);


    STISTATUS WaitForPulseReady         (UINT slot, UINT pin);
    STISTATUS WaitForRailsReady         (UINT slot, UINT pin);
    STISTATUS WaitForFifoCount          (UINT slot, UINT pin, double timeout); //SPR160038
    BOOL      IsWaitForFifo             (UINT slot, UINT pin); //SPR160038

        STISTATUS ConnectLocalGroundSense (UINT slot, QFVI_RELAY_COMMAND command);

    /// Transient Detect
	STISTATUS SetTransientDetect		(UINT slot, UINT pin,
										 QFVI_CHANNEL_MODE VImode, QFVI_TRANSIENT_STATUS limMode,
										 double highlimit, double lowlimit);
	STISTATUS DisableTransientDetect 	(UINT slot, UINT pin);

/*
	STISTATUS ConnectCalibrationBus (UINT slot, UINT pin); 
	STISTATUS DisconnectCalibrationBus (UINT slot, UINT pin); 
	STISTATUS ConnectCalibrationResistor (UINT slot); 
	STISTATUS ConnectHighCurrentCalibration (UINT slot, UINT pin); 
*/
        STISTATUS UseCalibrationBus (UINT slot); 

	/// Calibration

    STISTATUS SetForceGain     (UINT slot, UINT pin, QFVI_RANGES range, double gain);
    STISTATUS SetForceOffset   (UINT slot, UINT pin, QFVI_RANGES range, double offset);
    STISTATUS SetMeasureGain   (UINT slot, UINT pin, QFVI_RANGES range, double gain)  ;
    STISTATUS SetMeasureOffset (UINT slot, UINT pin, QFVI_RANGES range, double offset);
    STISTATUS SetTransientDetectHighGain  (UINT slot, UINT pin, QFVI_RANGES range, double gain);
    STISTATUS SetTransientDetectHighOffset(UINT slot, UINT pin, QFVI_RANGES range, double offset);
    STISTATUS SetTransientDetectLowGain  (UINT slot, UINT pin, QFVI_RANGES range, double gain);
    STISTATUS SetTransientDetectLowOffset(UINT slot, UINT pin, QFVI_RANGES range, double offset);
    STISTATUS SetPowerSupplyGain (UINT slot, UINT pin, QFVI_POWER_RAIL rail, double gain);
    STISTATUS SetPowerSupplyOffset (UINT slot, UINT pin, QFVI_POWER_RAIL rail, double offset);
    double    GetPowerSupplyProgrammedVoltage (UINT slot, UINT pin, QFVI_POWER_RAIL rail);
    QFVI_POWER_RAIL  GetPowerSupplyProgrammedMode (UINT slot, UINT pin);
//    STISTATUS SetLowZOffset    (UINT slot, UINT pin, double range, STEPREG offset);
//    STISTATUS SetHighZOffset   (UINT slot, UINT pin, double range, STEPREG offset);

	STISTATUS SetBandWidth	   (UINT slot, UINT pin, double bandWidth, double gain = 0);
	STISTATUS SetCompensation  (UINT slot, UINT pin, double capLoad);
	STISTATUS SetCompensation  (UINT chan, double capLoad);
	STISTATUS SetCompensationParams  (UINT slot, UINT pin, double range, double gain, double timeconstant);
	STISTATUS SetCompensationParams  (UINT chan, double range, double gain, double timeconstant);
	STISTATUS SetInterconnectMode  (UINT slot, UINT pin, double vmax, double imax, bool continuous );
	double    RangeMaximum (QFVI_RANGES in); // translate QFVI_RANGES into double
        STISTATUS WaitForPulseReadyPinGrp  (std::map<int, std::map<int, QfviWFCState> > &channel_map);

	protected:
/// Interconnect mode functions
// All P0 functions work with 0-based pin numbers
//	QfviChannelMultiplier GetChannelForceMultiplier (const char* connection, QFVI_CHANNEL_MODE mode, int channel);
//	double  GetChannelMeasureMultiplier (const char* connection, QFVI_CHANNEL_MODE mode, int channel);
	double  GetChannelClampsMultiplier (const char* connection, QFVI_CHANNEL_MODE mode, int channel);
	QfviChannelMultiplier GetChannelForceMultiplierP0 (UINT pin, const char* connection, QFVI_CHANNEL_MODE mode, int channel);
	double  GetChannelMeasureMultiplierP0 (UINT pin, const char* connection, QFVI_CHANNEL_MODE mode, int channel);
	QfviChannelMultiplier GetChannelTransientDetectMultiplierP0 (UINT pin, const char* connection, QFVI_CHANNEL_MODE mode, int channel);
	UINT GetNumberOfInterconnectChannels(const char* connection);
	const char * GetInterconnectModeP0 (UINT slot, UINT pin);
	STISTATUS SetInterconnectModeP0 (UINT slot, UINT pin, const char* mode);
	UINT GetMasterChannelP0(UINT slot, UINT pin);
	UINT GetInterconnectChannelNumberP0(UINT slot, UINT pin);
	UINT GetInterconnectChannelMaskP0(const char* connection, UINT pin);
	UINT GetTDInterconnectChannelMaskP0(const char* connection, UINT slot, UINT pin);
///
	double GetRangeFromEnum(QFVI_RANGES in); // for force ranges and measure current ranges
	QFVI_RANGES GetCurrentRange (UINT slot, UINT pin, double in);
	QFVI_RANGES GetVoltageRange (UINT slot, UINT pin, double in); // translate range into enum 
	QFVI_RANGES GetMeasureVoltageRange (UINT slot, UINT pin, double in);


	STISTATUS GotoStoredState (UINT slot, UINT pin, const QfviChannelState& storedState);

protected:
	static int TranslateSlot (UINT slot);
	static int TranslatePin (int slot, int pin);

	static const QfviChannelState& GetChannelHsState (UINT slot, UINT channel); // 1-based pin
	static const QfviChannelState& GetChannelHsStateP0 (UINT slot, UINT channel);// 0-based pin
	static QfviChannelState& ModChannelHsStateP0 (UINT slot, UINT channel);	
	static BOOL PowerUp (UINT slot, UINT channel, const QfviChannelState& storedState);

	void GoToCompensation (UINT slot, UINT pin, const QfviChannelState& storedState);
	void GoToPowerRails  (UINT slot, UINT pin, const QfviChannelState& storedState);
	void GoToConnect     (UINT slot, UINT pin, const QfviChannelState& storedState);
	void GoToClamps      (UINT slot, UINT pin, const QfviChannelState& storedState);
	void GoToForce       (UINT slot, UINT pin, const QfviChannelState& storedState);
	void GoToGate        (UINT slot, UINT pin, const QfviChannelState& storedState);
	void GoToSetMeasure  (UINT slot, UINT pin, const QfviChannelState& storedState);
	void GoToMeasureSetup (UINT slot, UINT pin, const QfviChannelState& storedState);
	void UpdateGDTInterconnectShadowP0(UINT slot, UINT pin);
	
//	QFVI_RANGES GetRangeFromString (const char* rangeString);
};

#endif // Qfvi_H
