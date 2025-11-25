
// interface to the GDT GUI


#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "assert.h"
#include "time.h"
#include "vector"
#include "set"
#include "string"
#include "GDTInstrument.h"
#if !defined(GDT_QTMU_H)
#define GDT_QTMU_H

#include "IDrivers.h"
#include "QtmuIDriver.h"
#include "InitTester.h"



//#include "tester_resource.h"
#ifndef TESTER_RESOURCE_H
#include <evx_include/tester_resource.h>
#endif


#define MAX_QTMU_CHANNELS 256


//extern CHANNEL_MAP  qtmu_map[QTMU_MAX_INPUTS];
//#define SLOT(x)   ((UINT)(qtmu_map[x-1].slot))
//#define PIN(x)    ((UINT)(qtmu_map[x-1].pin))


// Example instrument code
class XQtmuInstrument : public EVD_GDTInstrument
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
	static const char GDT_ARM_ON_SYNC[];

	static const char GDT_CMP_HIGH[];
	static const char GDT_CMP_LOW[];
	static const char GDT_FALSE[];
	static const char GDT_TRUE[];
	static const char GDT_RELATIVE[];
	static const char GDT_ABSOLUTE[];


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



	void 	GetConnectedTMUPins(int pinIndex, int pin_num );

	void SetRangeAndFilter( int pinIndex, UINT slot, int start_chan, int stop_chan, int trig_chan);
	void GetRangeAndFilter( int pinIndex, UINT slot, int start_chan, int stop_chan, int trig_chan);

	void SetMeasurementSetting (int pinIndex, UINT slot, UINT start_chan, UINT stop_chan, UINT trig_chan );
	void GetMeasurementSetting (int pinIndex, UINT slot, UINT start_chan, UINT stop_chan, UINT trig_chan );

	void SetTriggerSetting (int pinIndex, UINT slot, UINT start_chan, UINT stop_chan, UINT trig_chan);
	void GetTriggerSetting (int pinIndex, UINT slot, UINT start_chan, UINT stop_chan, UINT trig_chan);


	void SetProperty_Float     (int pinIndex, const char* propName, double value, STI_UNITS units);
	void SetProperty_Double    (int pinIndex, const char* propName, double value, STI_UNITS units);
	void SetProperty_Double    (int pinIndex, const char* propName, double value);
	void SetProperty_Integer   (int pinIndex, const char* propName, int value);
	void SetProperty_String    (int pinIndex, const char* propName, const char text[40]);
	void SetProperty_Boolean   (int pinIndex, const char* propName, unsigned32 value);

	double GetProperty_Double  (int pinIndex, const char* propName);
	int    GetProperty_Integer (int pinIndex, const char* propName);

  bool  PropertyToBoolean    (int pinIndex, const char* gdtVal);

  bool  isValidQtmuSlot      (int slot);

  void 	SetProperty_Threshold (int pinIndex,UINT slot, UINT chan, const char* propName, eQtmuThreshold threshold);
  void 	SetProperty_Hyst	    (int pinIndex, UINT slot, UINT chan, const char* propName, eQtmuThreshold threshold);
  void 	SetProperty_SlopeSel  (int pinIndex, const char* propName, eQtmuEdge edge);
  void  SetProperty_CmpSel    (int pinIndex, const char* propName, eQtmuThreshold cmp);
  void 	SetProperty_BoolEnum  (int pinIndex, const char* propName, bool value);

  eQtmuPath            PropertyToPath           (int pinIndex, const char* pathVal, const char* rangeVal);
  eQtmuFilter          PropertyToFilter         (int pinIndex, const char* filterVal);
  eQtmuEdge            PropertyToSlope          (int pinIndex, const char* slopeVal);
  eQtmuMeasurementMode PropertyToMeasurementType(int pinIndex);
  eQtmuArmingMode      PropertyToArmMode        (int pinIndex, const char* armMode);
  eQtmuTimeFormat      PropertyToDigType        (int pinIndex);

  void  GetQtmuResourceNameFromInstance (int the_instance, char name[16]  )const ;

  void  ReadTMUMeasurements  (UINT slot, UINT chan, int pinIndex);

  int OnLoad();
  int OnUnload();

  void ConvertToQtmuChan (int pinIndex, int gdtChan, int* start_chan, int* stop_chan, int* trig_chan);

    UINT    m_slots         [MAX_QTMU_CHANNELS]; // Per API
    UINT    m_channels      [MAX_QTMU_CHANNELS]; // Per API
    int     m_site          [MAX_QTMU_CHANNELS]; // Per API
    UINT    m_channelCount;    
};

#endif




