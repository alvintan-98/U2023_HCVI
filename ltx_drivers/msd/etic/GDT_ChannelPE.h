#ifndef GDT_CHANNELPE_H
#define GDT_CHANNELPE_H

#ifndef GDT_INSTRUMENT_HXX
#include <GDT_Instrument.hxx>
#endif

#include "EVm_Include.h"
#include "rtls_bit_codes.h"
#include "CXPropertySet.h"


#include <EVm_TMU.h>
#include <FXInstrumentShadow.h>
#include <FXSystemShadow.h>
#include "GDT_FX1TMU.h"

// Example instrument code
class GDT_ChannelPE : public EVD_GDTInstrument
{
 public :
  GDT_ChannelPE() : PPMUMeasureResult(TR_NO_FLOAT), MeasureVoltage(0) {};
	int IsPinIdValid ( int resource );  // report if PinId resolves to a usable instrument
	virtual int Initialize() = 0;      // create properties, enumerations, operations, links
	virtual int ApplyProperties(const EVD_GDTPinIdArray &pins); // Properties have been updated with new data, do required actions
	virtual int GetProperties(const EVD_GDTPinIdArray &pins);   // capture the current state of the instrument
	virtual int DoOperation(int, const EVD_GDTPinIdArray &pins);     // perform requested operation
	virtual int PropertyCheck(const EVD_GDTPinIdArray &pins) = 0; // to evaluate apply settings are correct 
	virtual float GetIRange (int i_range_field) = 0; // convert the ppmucr irange field to a float
 protected:
	enum GDT_ChannelPEType
	{
	   GDT_FX1ChannelPEType,
	   GDT_FXHVChannelPEType,
	   GDT_FXHSChannelPEType
	};

	virtual GDT_ChannelPEType GetPEType() = 0;
        int PPMUMeasureAverages;
        float PPMUMeasureDelay;
        int PPMUMeasureMode;
	VFloatArray PPMUMeasureResult;
	VIntArray MeasureVoltage;

        enum relayRegisters {
            GDT_PERLY,
            GDT_PECAL
        };

        struct getRelayStruct {
            const char *propertyName;
            int relay;
            int32 registerMask;
        };

        struct setRelayStruct {
            const char *propertyName;
            ev_RTLS_relays relay;
        };

        static const char GDT_DRIVER_MODE_PRESET_LOW[];
        static const char GDT_DRIVER_MODE_PRESET_HIGH[];
        static const char GDT_DRIVER_MODE_PRESET_OFF[];
        static const char GDT_DRIVER_MODE_STATIC_LOW[];
        static const char GDT_DRIVER_MODE_STATIC_HIGH[];
        static const char GDT_DRIVER_MODE_STATIC_OFF[];
        static const char GDT_DRIVER_MODE_STATIC_ON[];
        static const char GDT_DRIVER_MODE_PATTERN[];
        static const char GDT_DRIVER_MODE_UNKNOWN[];

	static const char GDT_MUX_MODE_NOMUX[];
	static const char GDT_MUX_MODE_MUX[];
	static const char GDT_MUX_MODE_QUAD[];
	static const char GDT_MUX_MODE_NODIFF[];
	static const char GDT_MUX_MODE_DIFF[];

	static const char GDT_STROBE_MODE_NORMAL[];
	static const char GDT_STROBE_MODE_MASK[];
	static const char GDT_STROBE_MODE_FLOAT[];
	static const char GDT_STROBE_MODE_STATE[];

        static const char GDT_TERM_MODE_NOTERM[];
        static const char GDT_TERM_MODE_PULLUP[];
        static const char GDT_TERM_MODE_PULLDOWN[];
        static const char GDT_TERM_MODE_LOADON[];
        static const char GDT_TERM_MODE_LOADOFF[];
        static const char GDT_TERM_MODE_DRIVELOW[];
        static const char GDT_TERM_MODE_DRIVEHIGH[];
        static const char GDT_TERM_MODE_VTERM[];
        static const char GDT_TERM_MODE_HVTT[];
        static const char GDT_TERM_MODE_PULLUPNL[];
        static const char GDT_TERM_MODE_PULLDOWNNL[];
        static const char GDT_TERM_MODE_DRIVELOWNL[];
        static const char GDT_TERM_MODE_DRIVEHIGHNL[];
        static const char GDT_TERM_MODE_DRIVEONNL[];
        static const char GDT_TERM_MODE_UNKNOWN[];

        static const char GDT_LOAD_MODE_ON[];
        static const char GDT_LOAD_MODE_OFF[];
        static const char GDT_LOAD_MODE_NORMAL[];

	static const char GDT_VTT_MODE_HIGH[];
        static const char GDT_VTT_MODE_NORMAL[];
        static const char GDT_VTT_MODE_OFF[];

	static const char GDT_DRV_STATE_NONDIFF[];
	static const char GDT_DRV_STATE_DIFF[];
	static const char GDT_STROBE_MODE_NONDIFF[];
	static const char GDT_STROBE_MODE_DIFF[];

	static const char GDT_PPMU_FORCE_V[];
	static const char GDT_PPMU_FORCE_I[];
	static const char GDT_PPMU_FORCE_N[];

	static const char GDT_PPMU_MEASURE_V[];
	static const char GDT_PPMU_MEASURE_I[];
	static const char GDT_PPMU_MEASURE_GONOGO[];

	static const char GDT_PPMU_RANGE_2_uA[];
	static const char GDT_PPMU_RANGE_20_uA[];
	static const char GDT_PPMU_RANGE_200_uA[];
	static const char GDT_PPMU_RANGE_2_mA[];
	static const char GDT_PPMU_RANGE_25_mA[];

        static const char GDT_PPMU_ACTION_APPLY[];
        static const char GDT_PPMU_ACTION_REMOVE[];
        static const char GDT_PPMU_ACTION_CONN[];
        static const char GDT_PPMU_ACTION_DISCONN[];
        static const char GDT_PPMU_ACTION_POWER_UP[];
        static const char GDT_PPMU_ACTION_POWER_DOWN[];
        static const char GDT_PPMU_ACTION_OO_NC[];

//fxtmu
	static const char GDT_MEASURE_FREQUENCY[];
	static const char GDT_MEASURE_PERIOD[];
	static const char GDT_MEASURE_PULSEWIDTH[];
	static const char GDT_MEASURE_DELAY[];
	static const char GDT_MEASURE_RISETIME[];
	static const char GDT_MEASURE_FALLTIME[];
	static const char GDT_MEASURE_DIGITIZE[];
	static const char GDT_MEASURE_DUTYCYCLE[];
    
    static const char GDT_ARM_IMMEDIATELY[] ;
    static const char GDT_ARM_ON_START[];
    static const char GDT_ARM_ON_STOP[];
    static const char GDT_ON_DIRECT_TRIGGER [];
    static const char GDT_ON_DIGITAL_CHANNEL[];
    static const char GDT_ON_PATTERN_TRIGGER[];
    
	static const char GDT_CMP_HIGH[];
	static const char GDT_CMP_LOW[];
	static const char GDT_FALSE[];
	static const char GDT_TRUE[];
	static const char GDT_RELATIVE[];
	static const char GDT_ABSOLUTE[];

	static const char GDT_PRESCALER_ONE[];
	static const char GDT_PRESCALER_TWO[];
	static const char GDT_PRESCALER_FOUR[];
	static const char GDT_PRESCALER_EIGHT[];
	static const char GDT_PRESCALER_SIXTEEN[];


	static const char GDT_RISING_EDGE[];
	static const char GDT_FALLING_EDGE[];

	static const char GDT_DIRECT_PATH[];
	static const char GDT_INDIRECT_PATH[];
	static const char GDT_BUFFERED_PATH[];
	static const char GDT_BYPASS[];
	static const char GDT_FILTER_100KHZ[];
	static const char GDT_FILTER_1MHZ[];
	static const char GDT_FILTER_10MHZ[];
	static const char GDT_25V_BUFFERED_PATH[];
	static const char GDT_100V_BUFFERED_PATH[];

//end fxtmu
        void InitDriverModeEnum (EVD_GDTProperty *epropx);
        void InitVTTModeEnum (EVD_GDTProperty *epropx);
        void InitCmpModeEnum (EVD_GDTProperty *epropx);
        void InitTerminationModeEnum (EVD_GDTProperty *epropx);
        void InitLoadModeEnum (EVD_GDTProperty *epropx);
        void InitPPMUForceModeEnum (EVD_GDTProperty *epropx);
        void InitPPMUMeasureModeEnum (EVD_GDTProperty *epropx);
        void InitPPMUIRangeEnum (EVD_GDTProperty *epropx, bool isHV);
        void InitConnectionModeEnum (EVD_GDTProperty *epropx);
        void InitPPMUActionEnum (EVD_GDTProperty *epropx);

        ev_RTLS_driver_mode PropertyToDriverMode(const char* driverModeValue);
        const char *StrobeModeToProperty(ev_RTLS_strobe_mode);
	static ev_RTLS_strobe_mode PropertyToStrobeMode(const char* cmpModeValue);
        const char *TerminationModeToProperty(ev_RTLS_pin_mode load_mode);
        ev_RTLS_pin_mode PropertyToTerminationMode(const char* terminationModeValue);
        ev_RTLS_on_off PropertyToAction(const char* actionString);
	
	virtual void SetLevels(const EVD_GDTPinIdArray& pins);
	virtual void SetRelays(const EVD_GDTPinIdArray& pins) = 0;
	virtual void SetPinState(const EVD_GDTPinIdArray& pins) = 0;
	virtual void SetPPMUState(const EVD_GDTPinIdArray& pins) = 0;

    
	virtual void GetLevels(const EVD_GDTPinIdArray& pins);
	virtual void GetRelays(const EVD_GDTPinIdArray& pins) = 0;
	virtual void GetPinState(const EVD_GDTPinIdArray& pins) = 0;
	virtual void GetPPMUState(const EVD_GDTPinIdArray& pins) = 0;
	//virtual void UpdateFXTMURelay(const EVD_GDTPinIdArray &pins) = 0;
	
        void GetRelays_Common(const EVD_GDTPinIdArray & pins, const getRelayStruct *relays, int relayCount);
        void SetRelays_Common(const EVD_GDTPinIdArray & pins, const setRelayStruct *relays, int relayCount);
	void SetPinState_Common(const EVD_GDTPinIdArray& pins);
	void GetPinState_Common(const EVD_GDTPinIdArray& pins);
	void SetPPMUState_Common(const EVD_GDTPinIdArray& pins);
	void GetPPMUState_Common(const EVD_GDTPinIdArray& pins);
	void SetProperty_PPMUForceMode(int pinIndex, int forceMode);
	void SetProperty_PPMUMeasureMode(int pinIndex, int measureMode);
	void SetProperty_PPMUIRange(int pinIndex, float range);

	int GetProperty_PPMUForceMode(int pinIndex);
	int GetProperty_PPMUMeasureMode(int pinIndex);
	FX1_PPMU_I_RANGE GetProperty_PPMUIRange(int pinIndex);

        void SetProperty_Editable(const char* propName, bool value);
        void SetProperty_Float(int pinIndex, const char* propName, double value, STI_UNITS units);
	float GetProperty_Float(int pinIndex, const char* propName, STI_UNITS units);
        int get_property_enum_int (const EVD_GDTProperty *epropx, int pin_index);
        void set_property_enum_int (EVD_GDTProperty *epropx, int pin_index, int value);
        float get_property_enum_float (const EVD_GDTProperty *epropx, int pin_index);

	bool PinLevelsChanged(int pinIndex);

	void PPMUMeasure(const EVD_GDTPinIdArray& pins);
	void SetProperty_AllRelays(int pinIndex, unsigned32 relayValue, unsigned32 relayMask);
	unsigned32 GetProperty_AllRelays(int pinIndex);
	void GetTiming(const EVD_GDTPinIdArray& pins);
	void GetTimingFromPatSetup(const EVD_GDTPinIdArray& pinsi, const EVO_PatSetup *patSetup);
	void GetTimingFromPatSeq(const EVD_GDTPinIdArray& pinsi, const EVO_PSeq *patSeq);
        void SetTiming(const EVD_GDTPinIdArray& pins);

//FXTMU
    void             initializeFXTMU_GDT        (int ii);
	MSD_TMU_EDGE 	 PropertyToSlope			(const char* slopeVal);
	MSD_TMU_INPUT 	 PropertyToCmp				(const char* cmpVal);
	MSD_TMU_MEASURE  PropertyToMeasurementType	(const char* MeasType);
	MSD_TMU_DIGITIZE PropertyToDigType			(const char* gdtVal);
	MSD_TMU_FILTER 	 PropertyToFilter			(const char* filterVal);
	MSD_TMU_PATH 	 PropertyToPath				(const char* pathVal, const char* rangeVal);    
    bool 			 PropertyToBoolean			(const char* gdtVal);
	int 			 PropertyToPrescaleInt		(const char* MeasType);  
    MSD_TMU_ARM      PropertyToArmMode          (const char* armMode);
      
	void 			 convertAFEChanToString		(int chan, char chanString[20]);		
	void 			 SetProperty_Float			(int pinIndex, const char* propName, double value);
	void 			 SetProperty_Interger		(int pinIndex, const char* propName, int value);
	void 			 SetProperty_String			(int pinIndex, const char* propName, const char text[40]);
	void 			 SetProperty_Boolean		(int pinIndex, const char* propName, unsigned32 value);
	float 			 GetProperty_Float			(int pinIndex, const char* propName);
	int   			 GetProperty_Integer		(int pinIndex, const char* propName);
    void 			 GetTMUChan					(int chan, int *tmu_chan);
	
    void 	 		 ConnectTMUPath				(int pin , MSD_TMU_PATH pathVal,MSD_TMU_FILTER filterVal );

	//void            UpdateFXTMURelay            (const EVD_GDTPinIdArray &pins);  //checks to see if the digital pin is connected to the FXTMU
	void            GetMasterArrays             (int start_pin_arr[MAX_NUM_TMUS],int stop_pin_arr[MAX_NUM_TMUS], int trig_pin_arr[MAX_NUM_TMUS], bool master_pin_arr[MAX_NUM_TMUS]);

	void            GetConnectedTMUPins         (const EVD_GDTPinIdArray &pins );
	void            TMUSetLevels                (const EVD_GDTPinIdArray &pins);
	void            TMUGetLevels                (const EVD_GDTPinIdArray &pins);
	void            TMUSetRangeAndFilter        (const EVD_GDTPinIdArray &pins);
	void            TMUGetRangeAndFilter        (const EVD_GDTPinIdArray &pins);
	void            TMUGetMeasurementSetting    (const EVD_GDTPinIdArray &pins);
	void            TMUSetMeasurementSetting    (const EVD_GDTPinIdArray &pins);
	void            TMUGetComparatorSetting     (const EVD_GDTPinIdArray &pins);
	void            TMUSetComparatorSetting     (const EVD_GDTPinIdArray &pins);
	void            TMUGetSlopeSetting          (const EVD_GDTPinIdArray &pins);
	void            TMUSetSlopeSetting          (const EVD_GDTPinIdArray &pins);
    void            ReadTMUMeasurements         (const EVD_GDTPinIdArray &pins);

};

#endif

