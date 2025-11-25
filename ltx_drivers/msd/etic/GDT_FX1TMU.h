#ifndef GDT_FX1TMU_H
#define GDT_FX1TMU_H


#ifndef GDT_INSTRUMENT_HXX
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "assert.h"
#include "time.h"
#include "vector"
#include "set"
#include "string"
#include "GDTInstrument.h"
#endif

#include "EVm_Include.h"
#include "CXPropertySet.h"
#define MAX_NUM_TMUS 4

// Example instrument code
class GDT_FX1TMU : public EVD_GDTInstrument
{
 public :
	int IsPinIdValid ( int resource );  // report if PinId resolves to a usable instrument
	int Initialize();      // create properties, enumerations, operations, links
	
	int ApplyProperties(const EVD_GDTPinIdArray &pins); // Properties have been updated with new data, do required actions
	int GetProperties(const EVD_GDTPinIdArray &pins);   // capture the current state of the instrument
	int DoOperation(int, const EVD_GDTPinIdArray &pins);     // perform requested operation
	int PropertyCheck(const EVD_GDTPinIdArray &pins); // to evaluate apply settings are correct 
	
private:
	//int PropertyCheckPinID;                  // Used to remember which pin was changed by PropertyCheck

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



	void 	GetConnectedTMUPins	 (const EVD_GDTPinIdArray &pins );

	void   	SetLevels		 	  (const EVD_GDTPinIdArray &pins); 
	void   	GetLevels        	  (const EVD_GDTPinIdArray &pins);

	void   	SetRangeAndFilter	  (const EVD_GDTPinIdArray &pins);
	void   	GetRangeAndFilter	  (const EVD_GDTPinIdArray &pins);

	void 	GetMeasurementSetting (const EVD_GDTPinIdArray &pins);
	void 	SetMeasurementSetting (const EVD_GDTPinIdArray &pins);

	void 	GetComparatorSetting  (const EVD_GDTPinIdArray &pins);
	void 	SetComparatorSetting  (const EVD_GDTPinIdArray &pins);

	void 	GetSlopeSetting		  (const EVD_GDTPinIdArray &pins);
	void 	SetSlopeSetting		  (const EVD_GDTPinIdArray &pins);

	void   	SetProperty_Float	  (int pinIndex, const char* propName, double value, STI_UNITS units);
	void 	SetProperty_Float	  (int pinIndex, const char* propName, double value);
	void 	SetProperty_Interger  (int pinIndex, const char* propName, int value);
	void 	SetProperty_String	  (int pinIndex, const char* propName, const char text[40]);
	void 	SetProperty_Boolean	  (int pinIndex, const char* propName, unsigned32 value);

	float  	GetProperty_Float	  (int pinIndex, const char* propName, STI_UNITS units);
	float 	GetProperty_Float	  (int pinIndex, const char* propName);
	int 	GetProperty_Integer	  (int pinIndex, const char* propName);

	bool 	PropertyToBoolean	  (const char* gdtVal);
	int 	PropertyToPrescaleInt (const char* gdtVal);

	MSD_TMU_PATH     	PropertyToPath		  		(const char* pathVal, const char* rangeVal);
	MSD_TMU_FILTER   	PropertyToFilter 	  		(const char* filterVal);
	MSD_TMU_EDGE     	PropertyToSlope       		(const char* slopeVal);
	MSD_TMU_INPUT 	 	PropertyToCmp		  		(const char* cmpVal);
	MSD_TMU_MEASURE  	PropertyToMeasurementType	(const char* MeasType);
    MSD_TMU_ARM         PropertyToArmMode           (const char* armMode);
	MSD_TMU_DIGITIZE 	PropertyToDigType     		(const char* gdtVal);

	void 				ReadTMUMeasurements	  		(const EVD_GDTPinIdArray &pins);
	void            	convertAFEChanToString		(int chan, char chanString[20]);
	void 				GetMasterArrays		  		(int start_pin_arr[MAX_NUM_TMUS], int stop_pin_arr[MAX_NUM_TMUS], int trig_pin_arr[MAX_NUM_TMUS], bool master_pin_arr[MAX_NUM_TMUS]);

	int OnLoad();
	int OnUnload();
	void GetTMUChan(int chan, int *tmu_chan);
	void ConnectTMUPath(int pin , MSD_TMU_PATH pathVal,MSD_TMU_FILTER filterVal );
	
};

#endif

