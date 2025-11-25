// an example an gdt instrument

#include <time.h>
 
#ifndef GDT_INSTRUMENT_HXX
#endif


#include <EVm_TMU.h>
#include <FXInstrumentShadow.h>

#ifndef GDT_FX1TMU_H
#include "GDT_FX1TMU.h"
#endif
#define OLD_DEBUG false


// enumeration support, they can either be described statically, like this
// or build as necessary.

const char GDT_FX1TMU::GDT_MEASURE_FREQUENCY[]   = "Frequency"	;
const char GDT_FX1TMU::GDT_MEASURE_PERIOD[] 	 = "Period"		;
const char GDT_FX1TMU::GDT_MEASURE_PULSEWIDTH[]  = "Pulsewidth"	;
const char GDT_FX1TMU::GDT_MEASURE_DELAY[] 	     = "Delay"		;
const char GDT_FX1TMU::GDT_MEASURE_RISETIME[] 	 = "Risetime"	;
const char GDT_FX1TMU::GDT_MEASURE_FALLTIME[] 	 = "Falltime"	;
const char GDT_FX1TMU::GDT_MEASURE_DIGITIZE[] 	 = "Digitize"	;
const char GDT_FX1TMU::GDT_MEASURE_DUTYCYCLE[]   = "DutyCycle"	;


const char GDT_FX1TMU::GDT_CMP_HIGH[] = "HIGH";
const char GDT_FX1TMU::GDT_CMP_LOW[]  = "LOW";

const char GDT_FX1TMU::GDT_FALSE[] = "FALSE";
const char GDT_FX1TMU::GDT_TRUE[]  = "TRUE";

const char GDT_FX1TMU::GDT_RELATIVE[] = "RELATIVE";
const char GDT_FX1TMU::GDT_ABSOLUTE[] = "ABSOLUTE";

const char GDT_FX1TMU::GDT_PRESCALER_ONE[]      = "1";
const char GDT_FX1TMU::GDT_PRESCALER_TWO[]      = "2";
const char GDT_FX1TMU::GDT_PRESCALER_FOUR[]     = "4";
const char GDT_FX1TMU::GDT_PRESCALER_EIGHT[]    = "8";
const char GDT_FX1TMU::GDT_PRESCALER_SIXTEEN[]  = "16";

const char GDT_FX1TMU::GDT_RISING_EDGE[]  = "Rising";
const char GDT_FX1TMU::GDT_FALLING_EDGE[] = "Falling";

const char GDT_FX1TMU::GDT_DIRECT_PATH[]        = "Direct";
const char GDT_FX1TMU::GDT_INDIRECT_PATH[]      = "Indirect";
const char GDT_FX1TMU::GDT_BUFFERED_PATH[]      = "Buffered";
const char GDT_FX1TMU::GDT_BYPASS[]             = "BYPASS";
const char GDT_FX1TMU::GDT_FILTER_100KHZ[]      = "100KHz";
const char GDT_FX1TMU::GDT_FILTER_1MHZ[]        = "1MHz";
const char GDT_FX1TMU::GDT_FILTER_10MHZ[]       = "10MHz";
const char GDT_FX1TMU::GDT_25V_BUFFERED_PATH[]  = "25V";
const char GDT_FX1TMU::GDT_100V_BUFFERED_PATH[] = "100V";

//trigger modes
const char GDT_FX1TMU::GDT_ARM_IMMEDIATELY[]    = "Immediate";
const char GDT_FX1TMU::GDT_ARM_ON_START[]       = "Start";
const char GDT_FX1TMU::GDT_ARM_ON_STOP[]        = "Stop";
const char GDT_FX1TMU::GDT_ON_DIRECT_TRIGGER [] = "Direct Pin";
const char GDT_FX1TMU::GDT_ON_DIGITAL_CHANNEL[] = "Digital Pin";
const char GDT_FX1TMU::GDT_ON_PATTERN_TRIGGER[] = "Pattern";


int GDT_FX1TMU::Initialize() 
{   

  if(OLD_DEBUG)fprintf( stderr, "GDT_FX1TMU::initialize()\n" );

 int ii = 0;
 // FXTMU
 //                                         Name of Property, data type,                unitstr ed,          tooltip,    
  insert_property ( ii++,  new EVD_GDTProperty ("MeasureFunction",        GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StartDigitalPathSelCmp", GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StopDigitalPathSelCmp",  GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StartDirectPathSelCmp",  GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));   
  insert_property ( ii++,  new EVD_GDTProperty ("StopDirectPathSelCmp",   GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("TMUMuxMode",             GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("prescalerValue",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("digitizeAbsRel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));

  insert_property ( ii++,  new EVD_GDTProperty ("trSlopeSel",             GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StopSlopeSel",           GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StartSlopeSel",          GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));


//Filter range settings
  insert_property ( ii++, new EVD_GDTProperty ("TrigFilterSel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StartFilterSel",        GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopFilterSel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TrigRangeSel",          GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StartRangeSel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopRangeSel",          GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopDirectPathSel",     GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StartDirectPathSel",    GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TrigDirectPathSel",     GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));


  insert_property ( ii++, new EVD_GDTProperty ("StartVHyst",             GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("VStart",                 GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopVHyst",              GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("VStop",                  GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TrigVHyst",              GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("VTrig",                  GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));

  insert_property ( ii++, new EVD_GDTProperty ("MyDigitalStartPin",     GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("MyDirectStartPin",      GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("MyDigitalStopPin",      GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("MyDirectStopPin",       GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("MyDigitalTrigPin",      GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("MyDirectTrigPin",       GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));

  insert_property ( ii++, new EVD_GDTProperty ("numSamples",            GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("numEvents",             GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));


  //set relays as not editable... the driver will set these according to the type of pin connected
  insert_property ( ii++, new EVD_GDTProperty ("StartDigitalSel",      GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StartDirectSel",       GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopDigitalSel",       GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopDirectSel",        GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TriggerPathSelDigital",GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TriggerPathSelDirect", GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));


  insert_property ( ii++, new EVD_GDTProperty ("MeasureResult",       GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("numEventSkip",        GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("numTimeDelay",        GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("ArmMode",             GDT_PROPERTY_TYPE_ENUM,     " ", 1,  NULL  ));



  // operations
  insert_operation( 0, new EVD_GDTOperation ("Start") );
  insert_operation( 1, new EVD_GDTOperation ("Read") );
  
  // links     
     insert_link ( 0, new EVD_GDTLink( "GDT_FXTMU_LINK1", "FX1_TMU.xml", "FX_TMU") );


  // enumerations
  EVD_GDTProperty *epropx = get_property ("MeasureFunction" );
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
      epropx->change_enum_int ( 1, GDT_MEASURE_FREQUENCY, 	1 ); 
      epropx->change_enum_int ( 2, GDT_MEASURE_PERIOD, 		2 );
      epropx->change_enum_int ( 3, GDT_MEASURE_PULSEWIDTH, 	3 ); 
	  epropx->change_enum_int ( 4, GDT_MEASURE_DELAY, 		4 );
      epropx->change_enum_int ( 5, GDT_MEASURE_RISETIME, 	5 );
      epropx->change_enum_int ( 6, GDT_MEASURE_FALLTIME, 	6 );
      epropx->change_enum_int ( 7, GDT_MEASURE_DIGITIZE, 	7 );
      epropx->change_enum_int ( 8, GDT_MEASURE_DUTYCYCLE, 	8 ); 
  }

  epropx = get_property ("ArmMode" );
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
      epropx->change_enum_int ( 1, GDT_ARM_IMMEDIATELY, 	1 ); 
      epropx->change_enum_int ( 2, GDT_ARM_ON_START, 	    2 );
      epropx->change_enum_int ( 3, GDT_ARM_ON_STOP, 	    3 ); 
	  epropx->change_enum_int ( 4, GDT_ON_DIRECT_TRIGGER, 	4 );
      epropx->change_enum_int ( 5, GDT_ON_DIGITAL_CHANNEL, 	5 );
      epropx->change_enum_int ( 6, GDT_ON_PATTERN_TRIGGER, 	6 );
  }
  
  epropx = get_property ("StartDigitalPathSelCmp");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_CMP_HIGH, 1 );
	  epropx->change_enum_int ( 2, GDT_CMP_LOW, 2 );
  }

  epropx = get_property ("StopDigitalPathSelCmp");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_CMP_HIGH, 1 );
	  epropx->change_enum_int ( 2, GDT_CMP_LOW, 2 );
  }
  epropx = get_property ("StartDirectPathSelCmp");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_CMP_HIGH, 1 );
	  epropx->change_enum_int ( 2, GDT_CMP_LOW, 2 );
  }

  epropx = get_property ("StopDirectPathSelCmp");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_CMP_HIGH, 1 );
	  epropx->change_enum_int ( 2, GDT_CMP_LOW, 2 ); 
  }

  epropx = get_property ("TMUMuxMode");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_FALSE, 0 );
	  epropx->change_enum_int ( 1, GDT_TRUE, 1 ); 
  }

  epropx = get_property ("prescalerValue");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_PRESCALER_ONE, 0 );
	  epropx->change_enum_int ( 1, GDT_PRESCALER_TWO, 1 ); 
	  epropx->change_enum_int ( 2, GDT_PRESCALER_FOUR, 2 );
	  epropx->change_enum_int ( 3, GDT_PRESCALER_EIGHT, 3 );
	  epropx->change_enum_int ( 4, GDT_PRESCALER_SIXTEEN, 4 );
  }

  epropx = get_property ("digitizeAbsRel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_RELATIVE, 1 );
	  epropx->change_enum_int ( 2, GDT_ABSOLUTE, 2 ); 
  }

  epropx = get_property ("trSlopeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_RISING_EDGE, 1 );
	  epropx->change_enum_int ( 2, GDT_FALLING_EDGE, 2 );  
  }

  epropx = get_property ("StartSlopeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_RISING_EDGE, 1 );
	  epropx->change_enum_int ( 2, GDT_FALLING_EDGE, 2 ); 
  }

  epropx = get_property ("StopSlopeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_RISING_EDGE, 1 );
	  epropx->change_enum_int ( 2, GDT_FALLING_EDGE, 2 ); 
  }

  epropx = get_property ("TrigFilterSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_FILTER_100KHZ, 1 );
	  epropx->change_enum_int ( 2, GDT_FILTER_1MHZ  , 2 );
	  epropx->change_enum_int ( 3, GDT_FILTER_10MHZ , 3 );
  }

//filter range path

  epropx = get_property ("StartFilterSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_FILTER_100KHZ, 1 );
	  epropx->change_enum_int ( 2, GDT_FILTER_1MHZ  , 2 );
	  epropx->change_enum_int ( 3, GDT_FILTER_10MHZ , 3 );
  }

  epropx = get_property ("StopFilterSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_FILTER_100KHZ, 1 );
	  epropx->change_enum_int ( 2, GDT_FILTER_1MHZ  , 2 );
	  epropx->change_enum_int ( 3, GDT_FILTER_10MHZ , 3 );
  }


  epropx = get_property ("TrigRangeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_25V_BUFFERED_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_100V_BUFFERED_PATH, 2 ); 
  }

  epropx = get_property ("StartRangeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_25V_BUFFERED_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_100V_BUFFERED_PATH, 2 ); 
  }

  epropx = get_property ("StopRangeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_25V_BUFFERED_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_100V_BUFFERED_PATH, 2 ); 
  }

  epropx = get_property ("TrigDirectPathSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_DIRECT_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_INDIRECT_PATH, 2 ); 
	  epropx->change_enum_int ( 3, GDT_BUFFERED_PATH, 3 );
  }

  epropx = get_property ("StartDirectPathSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_DIRECT_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_INDIRECT_PATH, 2 ); 
	  epropx->change_enum_int ( 3, GDT_BUFFERED_PATH, 3 );
  }

  epropx = get_property ("StopDirectPathSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_DIRECT_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_INDIRECT_PATH, 2 ); 
	  epropx->change_enum_int ( 3, GDT_BUFFERED_PATH, 3 );
  }
     
  return 1;
}

int GDT_FX1TMU::PropertyCheck(const EVD_GDTPinIdArray &pins ) 
{

    if ( pins.get_num() == 0 ) return 1; // take no action 114358


    return 0;   
} 

int GDT_FX1TMU::IsPinIdValid ( int pinid )  // report if PinId resolves to a usable instrument
{
  if(OLD_DEBUG)fprintf( stderr, "\nGDT_FX1TMU IsPinIdValid(%d) called\n", pinid );


  return 1; // return 1 if valid, 0 if invalid 
}

// Properties have been updated with new data, do required actions
int GDT_FX1TMU::ApplyProperties(const EVD_GDTPinIdArray &pins) 
{
  if(OLD_DEBUG)fprintf( stderr, "\nExampleInstrument ApplyProperties() called\n" );

  SetLevels(pins);
  SetRangeAndFilter(pins);
  SetComparatorSetting(pins);
  SetSlopeSetting(pins);
  SetMeasurementSetting(pins);
  /*
  	  SetConnectedTMUPins(pins);

	  SetMeasurementSetting(pins);  
  */

  if(OLD_DEBUG)report_changes(pins); // report new data

  return 0;
}

static int ecount = 0;

// method to capture the current state of the instrument
int GDT_FX1TMU::GetProperties(const EVD_GDTPinIdArray &pins)  
{

	if ( pins.get_num() == 0 ) return 1; // take no action 114358

	  GetConnectedTMUPins(pins);
	  GetLevels(pins);
	  GetRangeAndFilter(pins);
	  GetComparatorSetting(pins);
	  GetSlopeSetting(pins);
	  GetMeasurementSetting(pins);       
      return 0;  // get out
  if(OLD_DEBUG)op_dump_values(pins); // report state of the properties
  return 0;
}


 // perform requested operation
int GDT_FX1TMU::DoOperation( int which, const EVD_GDTPinIdArray &pins ) 
{
  
  if ( pins.get_num() == 0 ) return 1; // take no action 114358

  switch ( which ) {
  case 0:
	  if(OLD_DEBUG)fprintf( stderr, "\nGDT_FX1TMU DoOperation(%d) called \n", which ); 
	  EVm_TMUStart (); 
  break;
  case 1: 
	  if(OLD_DEBUG)fprintf( stderr, "\nGDT_FX1TMU DoOperation(%d) called \n", which );
	  ReadTMUMeasurements(pins); 
  break;
    default: break;
  }
  return 0;
} 


 #define MAX_NUM_DIG_PINS 2048
///displays connected pins on GDT panel
void GDT_FX1TMU::GetConnectedTMUPins(const EVD_GDTPinIdArray &pins )
{
	int numPins = pins.get_num();
	EVD_GDTProperty *propxdig = NULL;
	EVD_GDTProperty *propxdir = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();

	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
	pinx = pins.get_pin(pinIndex);
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr_dir[MAX_NUM_TMUS];
	int master_num;
    
	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);
    
    if(pinx)
    {
    
		SetProperty_Boolean(pinIndex, "StartDigitalSel", 0);
		SetProperty_Boolean(pinIndex, "StartDirectSel", 0);        
 		SetProperty_Boolean(pinIndex, "StopDigitalSel", 0);
		SetProperty_Boolean(pinIndex, "StopDirectSel", 0);       
		SetProperty_Boolean(pinIndex, "TriggerPathSelDigital", 0);
		SetProperty_Boolean(pinIndex, "TriggerPathSelDirect", 0);
        SetProperty_String(pinIndex, "MyDigitalStartPin", "" );
        SetProperty_String(pinIndex, "MyDirectStartPin", "" );
        SetProperty_String(pinIndex, "MyDigitalStopPin", "" );
        SetProperty_String(pinIndex, "MyDirectStopPin", "" );
        SetProperty_String(pinIndex, "MyDigitalTrigPin", "" );
        SetProperty_String(pinIndex, "MyDirectTrigPin", "" );
                
        for(master_num = 0; master_num < 4; master_num ++)
		{
			int tmu_chan;
			int resoure_num;
			tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
			resoure_num = pinx->get_resource();
			char pinString[20];
			//pgid pinx->get_pgid();

			//setting the relays to digital or direct pins
			if(master_pin_arr[master_num] && ((start_pin_arr[master_num] == resoure_num ||stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num)) )
			{	
			   if(start_pin_arr[master_num] < 2048)
			   {
				   if(start_pin_arr[master_num] > -1) SetProperty_Interger(pinIndex, "MyDigitalStartPin", start_pin_arr[master_num] );
				   else SetProperty_String(pinIndex, "MyDigitalStartPin", "" );
                   //connect digital path
				   if(start_pin_arr[master_num] > -1) SetProperty_Boolean(pinIndex, "StartDigitalSel", 1);
 				   //disconnect direct path   
				   SetProperty_Boolean(pinIndex, "StartDirectSel", 0);

			   }
			   else
			   {
				   convertAFEChanToString(start_pin_arr[master_num],pinString );
				   SetProperty_String(pinIndex, "MyDirectStartPin", pinString );
				   //disconnect digital path
				   SetProperty_Boolean(pinIndex, "StartDigitalSel", 0);
 				   //dconnect direct path   
				   SetProperty_Boolean(pinIndex, "StartDirectSel", 1);

				   
			   }
	
			   if(stop_pin_arr[master_num] < 2048)
			   {
				   if(stop_pin_arr[master_num] > -1) SetProperty_Interger(pinIndex, "MyDigitalStopPin", stop_pin_arr[master_num] );
				   else SetProperty_String(pinIndex, "MyDigitalStopPin", "" );
                   //connect digital path
				   if(stop_pin_arr[master_num] > -1) SetProperty_Boolean(pinIndex, "StopDigitalSel", 1);
 				   //disconnect direct path   
				   SetProperty_Boolean(pinIndex, "StopDirectSel", 0);

	
			   }
			   else
			   {
				   convertAFEChanToString(stop_pin_arr[master_num], pinString );
				   SetProperty_String(pinIndex, "MyDirectStopPin", pinString );
				   //disconnect digital path
				   SetProperty_Boolean(pinIndex, "StopDigitalSel", 0);
 				   //dconnect direct path   
				   SetProperty_Boolean(pinIndex, "StopDirectSel", 1);
				   
			   }

			   if(trig_pin_arr[master_num] < 2048)
			   {
				   if(trig_pin_arr[master_num] > -1) SetProperty_Interger(pinIndex, "MyDigitalTrigPin", trig_pin_arr[master_num] );
				   else SetProperty_String(pinIndex, "MyDigitalTrigPin", "" );
                   //connect digital path
				   if(trig_pin_arr [master_num] > -1 && shadow.System().GetTMUArmMode() != MSD_TMU_ARM_IMMEDIATELY) 
                       SetProperty_Boolean(pinIndex, "TriggerPathSelDigital", 1);
 				   //disconnect direct path   
				   SetProperty_Boolean(pinIndex, "TriggerPathSelDirect", 0);
			   }
			   else
			   {
				   convertAFEChanToString(trig_pin_arr[master_num],pinString ); 
				   SetProperty_String(pinIndex, "MyDirectTrigPin", pinString );
				   //disconnect digital path
				   SetProperty_Boolean(pinIndex, "TriggerPathSelDigital", 0);
				   //dconnect direct path   
				   SetProperty_Boolean(pinIndex, "TriggerPathSelDirect", 1);			   
			   } //else
			   //if analog pin				   
			}//if(master_pin_arr[master_num] .....
		}//for(master_num = 0;
    }//if pinx
	}///for (int pinIndex = 0
}//void GDT_FX1TMU::GetConnectedTMUPins(

//Read the measurements from hardware 
void GDT_FX1TMU::ReadTMUMeasurements(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	const EVD_GDTPinId *pinx = NULL;
	int sts = 0; 
	int samples, arraysize;
	sts = EVm_GetTMUSamples(&samples);
	FXInstrumentShadow& shadow = fx_inst_shadow();
	ev_multi_float *farr = NULL;


	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{		
		pinx = pins.get_pin(pinIndex);
		pinx = pins.get_pin(pinIndex);
		int start_pin_arr[MAX_NUM_TMUS];
		int stop_pin_arr[MAX_NUM_TMUS];
		int trig_pin_arr[MAX_NUM_TMUS];
		bool master_pin_arr[MAX_NUM_TMUS];
		bool master_pin_arr_dir[MAX_NUM_TMUS];
		int master_num;

		if (pinx)
		{

			for(master_num = 0; master_num < 4; master_num ++)
			{	
				int tmu_chan;
				int resoure_num;
				tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
				resoure_num = pinx->get_resource();


				GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);
			
				if(master_pin_arr[master_num] && ((start_pin_arr[master_num] == resoure_num ||stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num)) )
				{	
					switch (shadow.System().GetTMUMeasureType()) 
					{
					case MSD_TMU_RISETIME_MEASURE:
					case MSD_TMU_FALLTIME_MEASURE:
					case MSD_TMU_PULSEWIDTH_MEASURE:
					case MSD_TMU_DELAY_MEASURE:
					case MSD_TMU_FREQUENCY_MEASURE:
					case MSD_TMU_PERIOD_MEASURE:
					case MSD_TMU_DUTYCYCLE_MEASURE:
		
					//farr = new ev_multi_float [samples];

					if(start_pin_arr[master_num] < 2048)
						SetProperty_Float(pinIndex, "MeasureResult", (float)shadow.Channel(start_pin_arr[master_num]).GetTMUMeasurement()); 
					else
						SetProperty_Float(pinIndex, "MeasureResult", (float)shadow.Tmu(tmu_chan).GetMeasurementResult() );
		
					break;

					case MSD_TMU_DIGITIZED_MEASURE:
					sts = EVm_GetTMUEvents(&arraysize);

					//farr = new ev_multi_float [arraysize];

					for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
					{		
						pinx = pins.get_pin(pinIndex);
						if (pinx)
						{
							//sts =  EVm_GetTMUMeasurements(pinx->get_pgid(), farr );
						}
					}
			
					break;
			
					default:
						break;
					}
				}//if(master_pin_arr[master_num] && (
			}//for(master_num = 0; ma
		}//if(pinx)
	}//for(pin index

	delete [] farr;
}

void GDT_FX1TMU::SetLevels(const EVD_GDTPinIdArray &pins) 
{
	int numPins = pins.get_num();
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int master_num;
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];

	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

	for (int pin = 0; pin < numPins; pin++ )
	{
	// iterate thru pin-property data 
	    double StartVHyst =  get_property("StartVHyst")-> has_new_values(pin) ? GetProperty_Float(pin, "StartVHyst",  U_V) : TR_NO_FLOAT; 
	    double VStart     =  get_property("VStart")    -> has_new_values(pin) ? GetProperty_Float(pin, "VStart"    ,  U_V) : TR_NO_FLOAT;
	    double StopVHyst  =  get_property("StopVHyst") -> has_new_values(pin) ? GetProperty_Float(pin, "StopVHyst" ,  U_V) : TR_NO_FLOAT; 
	    double VStop      =  get_property("VStop")     -> has_new_values(pin) ? GetProperty_Float(pin, "VStop"     ,  U_V) : TR_NO_FLOAT;
	    double TrigVHyst  =  get_property("TrigVHyst") -> has_new_values(pin) ? GetProperty_Float(pin, "TrigVHyst" ,  U_V) : TR_NO_FLOAT; 
	    double VTrig      =  get_property("VTrig")     -> has_new_values(pin) ? GetProperty_Float(pin, "VTrig    " ,  U_V) : TR_NO_FLOAT;

	    pinx = pins.get_pin(pin);

		if (pinx) 
		{
			int tmu_chan;
			int resoure_num;
			tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
			resoure_num = pinx->get_resource();

			for(master_num = 0; master_num < 4; master_num ++)
			{
	
				if(master_pin_arr[master_num] && (start_pin_arr[master_num] == resoure_num || stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num))
				{ // the pin was used in a measurement we need to set that tmu up with the corresponding changes

					if(EVm_IsTMUSignal(start_pin_arr[master_num]))
					{
						//int startChanIdx;
						//GetTMUChan(start_pin_arr[master_num], &startChanIdx);
						if( get_property("StartVHyst")-> has_new_values(pin))
							shadow.Tmu(start_pin_arr[master_num]- FXTMU1_A).SetVohHyst(StartVHyst);
						if(get_property("VStart")    -> has_new_values(pin))
							shadow.Tmu(start_pin_arr[master_num]- FXTMU1_A).SetVoh(VStart);
						if( get_property("StartVHyst")-> has_new_values(pin) ||get_property("VStart") -> has_new_values(pin) )
							EVm_ApplyTMUSignalLevels(TCH(start_pin_arr[master_num]));
					}

					if(EVm_IsTMUSignal(stop_pin_arr[master_num]))
					{
						//int stopChanIdx;
						//GetTMUChan(stop_pin_arr[master_num], &stopChanIdx);
						if(get_property("StopVHyst") -> has_new_values(pin))
							shadow.Tmu(stop_pin_arr[master_num]- FXTMU1_A).SetVolHyst(StopVHyst);
						if(get_property("VStop")     -> has_new_values(pin))
							shadow.Tmu(stop_pin_arr[master_num]- FXTMU1_A).SetVol(VStop);
						if(get_property("StopVHyst") -> has_new_values(pin) ||get_property("VStop") -> has_new_values(pin) )
							EVm_ApplyTMUSignalLevels(TCH(stop_pin_arr[master_num]));
					}
			
					if(EVm_IsTMUSignal(trig_pin_arr[master_num]))
					{
						//int trigChanIdx;
						//GetTMUChan(trig_pin_arr[master_num], &trigChanIdx);
						if(get_property("TrigVHyst") -> has_new_values(pin))
							shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).SetVTrigHyst(TrigVHyst);
						if(get_property("VTrig")     -> has_new_values(pin))
							shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).SetVTrig(VTrig);
						if(get_property("TrigVHyst") -> has_new_values(pin) || get_property("VTrig") -> has_new_values(pin))
							EVm_ApplyTMUTriggerLevels(TCH(trig_pin_arr[master_num]));
					}
				}//if(master_pin_arr[master_num] &&
			}//for(master_num = 0; master_num < 4; master_num ++)	
		}//if (pinx)
	}//pinidx loop
}

//This function takes the new level settings from GDT and updates the driver 
void GDT_FX1TMU::GetLevels(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int master_num;
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];

	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ ){
		pinx = pins.get_pin(pinIndex);

		if(pinx)
		{
			int chanIndex = pinx->get_resource() - FXTMU1_A + 1;
			int resoure_num = pinx->get_resource();

			for(master_num = 0; master_num < 4; master_num ++)
			{
				if(master_pin_arr[master_num] && (start_pin_arr[master_num] == resoure_num || stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num))
				{			
					if(EVm_IsTMUTrigger(trig_pin_arr[master_num]))
					{
						double          VTrig 		= shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).GetVTrig();
						double  	    TrigVHyst 	= shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).GetVTrigHyst();
						SetProperty_Float(pinIndex, "TrigVHyst", TrigVHyst, U_V); 
						SetProperty_Float(pinIndex, "VTrig", VTrig, U_V); 

					}///if is tmu trigger

					if(EVm_IsTMUSignal(start_pin_arr[master_num]))
					{
						double  		VStart 		= shadow.Tmu(start_pin_arr[master_num]- FXTMU1_A).GetVoh();
						double  		StartVHyst 	= shadow.Tmu(start_pin_arr[master_num]- FXTMU1_A).GetVohHyst();			
						SetProperty_Float(pinIndex, "StartVHyst", StartVHyst, U_V); 
						SetProperty_Float(pinIndex, "VStart", VStart, U_V); 
					}///if is tmu start


					if(EVm_IsTMUSignal(stop_pin_arr[master_num]))
					{
						double  		VStop 		= shadow.Tmu(stop_pin_arr[master_num]- FXTMU1_A).GetVol();
						double  		StopVHyst 	= shadow.Tmu(stop_pin_arr[master_num]- FXTMU1_A).GetVolHyst();
						SetProperty_Float(pinIndex, "StopVHyst", StopVHyst, U_V); 
						SetProperty_Float(pinIndex, "VStop", VStop, U_V); 
					}///if is tmu stop
				}//if masterpin
			}//for master
		}
	}
}

//applys news range and filter settings to the driver
void GDT_FX1TMU::SetRangeAndFilter(const EVD_GDTPinIdArray &pins) 
{
	int numPins = pins.get_num();
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int master_num, pin;
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];

	//this function may need to change based on which connection is made:
	// start A stop A 
	// start A stop B
	// start B stop A
	// start B stop B

	for ( pin = 0; pin < numPins; pin++ )
	{
	// iterate thru pin-property data 
		pinx = pins.get_pin(pin);
		int chanIndex = pinx->get_resource() - FXTMU1_A + 1;
		int resoure_num = pinx->get_resource();
		MSD_TMU_PATH trigRange, StartRange,StopRange;
		MSD_TMU_FILTER trigFilter = MSD_TMU_FILTER_NONE;
        MSD_TMU_FILTER StartFilter = MSD_TMU_FILTER_NONE;
        MSD_TMU_FILTER StopFilter= MSD_TMU_FILTER_NONE;

		GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

    	for(master_num = 0; master_num < 4; master_num ++)
    	{
    		if(master_pin_arr[master_num] && (start_pin_arr[master_num] == resoure_num || stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num))
    		{

    			if(get_property("TrigFilterSel")-> has_new_values(pin))
    			{
    				const char* TrigFilterSel = get_property("TrigFilterSel")->get_property_enum(pin);
    				trigFilter = PropertyToFilter(TrigFilterSel);
    				shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).SetFilter(trigFilter);
    			}
    	
    			if(get_property("TrigRangeSel")-> has_new_values(pin) || get_property("TrigDirectPathSel")-> has_new_values(pin))
    			{
    				const char* TrigRangeSel = get_property("TrigRangeSel")->get_property_enum(pin);
    				const char* TrigDirectPathSel = get_property("TrigDirectPathSel")->get_property_enum(pin);
    				trigRange = PropertyToPath(TrigDirectPathSel, TrigRangeSel);
					shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).SetConnectedPath(trigRange );
                    ConnectTMUPath((trig_pin_arr[master_num]- FXTMU1_A) , trigRange,trigFilter);
				}


    			if(get_property("StartFilterSel")-> has_new_values(pin))
    			{
    				const char* StartFilterSel = get_property("StartFilterSel")->get_property_enum(pin);
    				StartFilter = PropertyToFilter(StartFilterSel);
    				shadow.Tmu(start_pin_arr[master_num] - FXTMU1_A).SetFilter(StartFilter);
    			}
    	
    	
    			if(get_property("StartRangeSel")-> has_new_values(pin) || get_property("StartDirectPathSel")-> has_new_values(pin))
    			{
    				const char* StartRangeSel = get_property("StartRangeSel")->get_property_enum(pin);
    				const char* StartDirectPathSel = get_property("StartDirectPathSel")->get_property_enum(pin);
    				StartRange = PropertyToPath(StartDirectPathSel, StartRangeSel);	
					shadow.Tmu(start_pin_arr[master_num]- FXTMU1_A).SetConnectedPath(StartRange );
					ConnectTMUPath((start_pin_arr[master_num]- FXTMU1_A) , StartRange,StartFilter);
    			}

    			if(get_property("StopFilterSel")-> has_new_values(pin))
    			{
    				const char* StopFilterSel = get_property("StopFilterSel")->get_property_enum(pin);
    				StopFilter = PropertyToFilter(StopFilterSel);
    				shadow.Tmu(stop_pin_arr[master_num] - FXTMU1_A).SetFilter(StopFilter);
    			}
    	
    			if(get_property("StopRangeSel")-> has_new_values(pin) || get_property("StopDirectPathSel")-> has_new_values(pin))
    			{
    				const char* StopRangeSel = get_property("StopRangeSel")->get_property_enum(pin);
    				const char* StopDirectPathSel = get_property("StopDirectPathSel")->get_property_enum(pin);
    				StopRange = PropertyToPath(StopDirectPathSel, StopRangeSel);
					shadow.Tmu(stop_pin_arr[master_num]- FXTMU1_A).SetConnectedPath(StopRange );
					ConnectTMUPath((stop_pin_arr[master_num]- FXTMU1_A) , StopRange,StopFilter);
    			}
			}//if(master
			//EVm_ConnectTMUBufferedPath(const EV_Pgid& pgid, MSD_TMU_FILTER filterValue, float minVolt, float maxVolt

		}//for master_num
	
      }//pinx loop
}//set range and filter

//This function updates GDT with the driver values
void GDT_FX1TMU::GetRangeAndFilter(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	const EVD_GDTPinId *pinx = NULL;
	EVD_GDTProperty *propx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int master_num;
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];	 

	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if(pinx)
		{
			
            //initialize
            propx = get_property("TrigFilterSel");    
            propx->change_property_enum(pinIndex, GDT_BYPASS    );    
            propx = get_property("StartFilterSel");   
            propx->change_property_enum(pinIndex, GDT_BYPASS    );     
            propx = get_property("StopFilterSel");  
            propx->change_property_enum(pinIndex, GDT_BYPASS    );      
            propx = get_property("TrigRangeSel");  
            propx->change_property_enum(pinIndex, GDT_BYPASS    );    
            propx = get_property("StartRangeSel"); 
            propx->change_property_enum(pinIndex, GDT_BYPASS    );    
            propx = get_property("StopRangeSel");  
            propx->change_property_enum(pinIndex, GDT_BYPASS    );              
            propx = get_property("TrigDirectPathSel"); 
            propx->change_property_enum(pinIndex, GDT_BYPASS    );     
            propx = get_property("StartDirectPathSel");  
            propx->change_property_enum(pinIndex, GDT_BYPASS    );       
            propx = get_property("StopDirectPathSel");               
            propx->change_property_enum(pinIndex, GDT_BYPASS    );
            
            
            int chanIndex = pinx->get_resource() - FXTMU1_A + 1;
			int chan = pinx->get_resource();

			for(master_num = 0; master_num < 4; master_num ++)
			{
				int tmu_chan;
				int resoure_num;
				tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
				resoure_num = pinx->get_resource();
				char pinString[20];
		
				if(master_pin_arr[master_num] && (start_pin_arr[master_num] == resoure_num || stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num))
				{
					propx = get_property("TrigFilterSel");
					if(EVm_IsTMUTrigger(trig_pin_arr[master_num]))
					{
						int trigChanIdx;
						GetTMUChan(trig_pin_arr[master_num], &trigChanIdx);
						switch (shadow.Tmu(trigChanIdx).GetFilter()) 
						{
						case MSD_TMU_FILTER_100KHZ:   propx->change_property_enum(pinIndex, GDT_FILTER_100KHZ   );  break;
						case MSD_TMU_FILTER_1MHZ:     propx->change_property_enum(pinIndex, GDT_FILTER_1MHZ     );  break;
						case MSD_TMU_FILTER_10MHZ:    propx->change_property_enum(pinIndex, GDT_FILTER_10MHZ    );  break;
						default:                      propx->change_property_enum(pinIndex, GDT_BYPASS          );  break;
						}
		
						propx = get_property("TrigRangeSel");
						switch (shadow.Tmu(trigChanIdx).GetConnectedPath())
						{
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_25V_BUFFERED_PATH     );  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_100V_BUFFERED_PATH    );  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS    			);  break;
						}
					
	
						propx = get_property("TrigDirectPathSel");
						switch (shadow.Tmu(trigChanIdx).GetConnectedPath())
						{
						case MSD_TMU_DIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_DIRECT_PATH   		);  break;
						case MSD_TMU_INDIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_INDIRECT_PATH   		);  break;
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH     	);  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						case MSD_TMU_BUFFERED_PATH:    		propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS    			);  break;
						}
					}//if(EVm_IsTMUTrigger(trig_pin_arr[])[master_num])

					if(EVm_IsTMUSignal(start_pin_arr[master_num]))
					{
						int startChanIdx;
						GetTMUChan(start_pin_arr[master_num], &startChanIdx);
						propx = get_property("StartFilterSel");
						switch (shadow.Tmu(startChanIdx).GetFilter()) 
						{
						case MSD_TMU_FILTER_100KHZ:   propx->change_property_enum(pinIndex, GDT_FILTER_100KHZ   );  break;
						case MSD_TMU_FILTER_1MHZ:     propx->change_property_enum(pinIndex, GDT_FILTER_1MHZ     );  break;
						case MSD_TMU_FILTER_10MHZ:    propx->change_property_enum(pinIndex, GDT_FILTER_10MHZ    );  break;
						default:                      propx->change_property_enum(pinIndex, GDT_BYPASS          );  break;
						}
			
						propx = get_property("StartRangeSel");
						switch (shadow.Tmu(startChanIdx).GetConnectedPath())
						{
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_25V_BUFFERED_PATH     );  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_100V_BUFFERED_PATH    );  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS    			);  break;
						}
			
						propx = get_property("StartDirectPathSel");
						switch (shadow.Tmu(startChanIdx).GetConnectedPath())
						{
						case MSD_TMU_DIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_DIRECT_PATH   		);  break;
						case MSD_TMU_INDIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_INDIRECT_PATH   		);  break;
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH     	);  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						case MSD_TMU_BUFFERED_PATH:    		propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS    			);  break;
						}
					}//if(EVm_IsTMUSignal(start_pin_arr[])[master_num]

					if(EVm_IsTMUSignal(stop_pin_arr[master_num]))
					{
						int stopChanIdx;
						GetTMUChan(stop_pin_arr[master_num], &stopChanIdx);
						propx = get_property("StopFilterSel");
						switch (shadow.Tmu(stopChanIdx).GetFilter()) 
						{
						case MSD_TMU_FILTER_100KHZ:   propx->change_property_enum(pinIndex, GDT_FILTER_100KHZ   );  break;
						case MSD_TMU_FILTER_1MHZ:     propx->change_property_enum(pinIndex, GDT_FILTER_1MHZ     );  break;
						case MSD_TMU_FILTER_10MHZ:    propx->change_property_enum(pinIndex, GDT_FILTER_10MHZ    );  break;
						default:                      propx->change_property_enum(pinIndex, GDT_BYPASS          );  break;
						}
			
						propx = get_property("StopRangeSel");
						switch (shadow.Tmu(stopChanIdx).GetConnectedPath()) 
						{
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_25V_BUFFERED_PATH     );  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_100V_BUFFERED_PATH    );  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS			    );  break;
						}
			
						propx = get_property("StopDirectPathSel");
						switch (shadow.Tmu(stopChanIdx).GetConnectedPath()) 
						{
						case MSD_TMU_DIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_DIRECT_PATH   		);  break;
						case MSD_TMU_INDIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_INDIRECT_PATH   		);  break;
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH     	);  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						case MSD_TMU_BUFFERED_PATH:    		propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS			    );  break;
						}
					}//if(EVm_IsTMUSignal(stop_pin_arr[])[master_num])
				}//if the pin is in the master array
				
			}//master loop
		}//if pinx
	}//for pinindex
}//GetRangeAndFilter

//This function takes the new measurement settings from the driver shadow and updates the GDT  
void GDT_FX1TMU::GetMeasurementSetting(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	EVD_GDTProperty *propx2 = NULL;    
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();

		 //		EVm_ReadPinState(pinx->get_pgid(), &drvState, &strobeState, &loadState, &isStatic);
	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{
			MSD_TMU_MEASURE meas_type = shadow.System().GetTMUMeasureType();
			propx = get_property("MeasureFunction");
			switch (meas_type) 
			{
			case MSD_TMU_FREQUENCY_MEASURE:  propx->change_property_enum(pinIndex, GDT_MEASURE_FREQUENCY  );  break;
			case MSD_TMU_PERIOD_MEASURE:     propx->change_property_enum(pinIndex, GDT_MEASURE_PERIOD     );  break;
			case MSD_TMU_PULSEWIDTH_MEASURE: propx->change_property_enum(pinIndex, GDT_MEASURE_PULSEWIDTH );  break;
			case MSD_TMU_DELAY_MEASURE:      propx->change_property_enum(pinIndex, GDT_MEASURE_DELAY      );  break;
			case MSD_TMU_RISETIME_MEASURE:   propx->change_property_enum(pinIndex, GDT_MEASURE_RISETIME   );  break;
			case MSD_TMU_FALLTIME_MEASURE:   propx->change_property_enum(pinIndex, GDT_MEASURE_FALLTIME   );  break;
			case MSD_TMU_DIGITIZED_MEASURE:  propx->change_property_enum(pinIndex, GDT_MEASURE_DIGITIZE   );  break;
			case MSD_TMU_DUTYCYCLE_MEASURE:  propx->change_property_enum(pinIndex, GDT_MEASURE_DUTYCYCLE  );  break;
			default:                         propx->change_property_enum(pinIndex, GDT_BYPASS             );  break;
			}

            MSD_TMU_ARM arm_type = shadow.System().GetTMUArmMode();
			propx = get_property("ArmMode");
			switch (arm_type) 
			{
			case MSD_TMU_ARM_IMMEDIATELY:         propx->change_property_enum(pinIndex, GDT_ARM_IMMEDIATELY    );  break;
			case MSD_TMU_ARM_ON_START:            propx->change_property_enum(pinIndex, GDT_ARM_ON_START       );  break;
			case MSD_TMU_ARM_ON_STOP:             propx->change_property_enum(pinIndex, GDT_ARM_ON_STOP        );  break;
			case MSD_TMU_ARM_ON_DIRECT_TRIGGER:   propx->change_property_enum(pinIndex, GDT_ON_DIRECT_TRIGGER  );  break;
			case MSD_TMU_ARM_ON_DIGITAL_CHANNEL:  propx->change_property_enum(pinIndex, GDT_ON_DIGITAL_CHANNEL );  break;
			case MSD_TMU_ARM_ON_PATTERN_TRIGGER:  propx->change_property_enum(pinIndex, GDT_ON_PATTERN_TRIGGER );  break;
			default:                              propx->change_property_enum(pinIndex, GDT_BYPASS             );  break;
			}
			
			propx = get_property("TMUMuxMode");
			propx2 = get_property("prescalerValue");			
            switch(meas_type)
            {
            case MSD_TMU_FREQUENCY_MEASURE:
			case MSD_TMU_DUTYCYCLE_MEASURE: 
            case MSD_TMU_PERIOD_MEASURE:
			case MSD_TMU_DIGITIZED_MEASURE:                                   
                if(shadow.System().GetTMUMuxMode())            
			        propx->change_property_enum(pinIndex, GDT_TRUE  );		
			    else
			        propx->change_property_enum(pinIndex, GDT_FALSE  );
 			    switch (shadow.System().GetTMUPrescaler())
			    {
			    case 2  : propx2->change_property_enum(pinIndex, GDT_PRESCALER_TWO      );  break;
			    case 4  : propx2->change_property_enum(pinIndex, GDT_PRESCALER_FOUR     );  break;
			    case 8  : propx2->change_property_enum(pinIndex, GDT_PRESCALER_EIGHT    );  break;
			    case 16 : propx2->change_property_enum(pinIndex, GDT_PRESCALER_SIXTEEN  );  break;
			    default : propx2->change_property_enum(pinIndex, GDT_PRESCALER_ONE      );  break;
			    }               
                
            break;
            default:  
                    propx->change_property_enum(pinIndex, GDT_BYPASS  ); 
                    propx2->change_property_enum(pinIndex, GDT_PRESCALER_ONE );
             break;
            }

			propx = get_property("digitizeAbsRel");
			switch(shadow.System().GetTMUDigType())
			{
			case MSD_TMU_RELATIVE: 
				if(MSD_TMU_DIGITIZED_MEASURE == meas_type) propx->change_property_enum(pinIndex, GDT_RELATIVE  ); 
				else propx->change_property_enum(pinIndex, GDT_BYPASS); 
				break;
			case MSD_TMU_ABSOLUTE: 
				if(MSD_TMU_DIGITIZED_MEASURE == meas_type)  propx->change_property_enum(pinIndex, GDT_ABSOLUTE  );  
				else propx->change_property_enum(pinIndex, GDT_BYPASS);
				break;
 			default : propx->change_property_enum(pinIndex, GDT_BYPASS);  break;   			 
			}

			switch(meas_type)
			{
			case MSD_TMU_DIGITIZED_MEASURE: 
				SetProperty_Interger(pinIndex, "numEvents", shadow.System().GetTMUTEDEvents()); 
				SetProperty_Interger(pinIndex, "numSamples", 1);
				break;
 
			case MSD_TMU_DUTYCYCLE_MEASURE:
			case MSD_TMU_FREQUENCY_MEASURE:
			case MSD_TMU_PERIOD_MEASURE:
				SetProperty_Interger(pinIndex, "numEvents", shadow.System().GetTMUFrequencyPeriods());
				SetProperty_Interger(pinIndex, "numSamples", 1);
				break;
			default: 
				SetProperty_Interger(pinIndex, "numEvents",1);
				SetProperty_Interger(pinIndex, "numSamples", shadow.System().GetTMUSamples());//auto retrigger singleshot measurements only
				break;
			}//switch meas_type


			//unsigned GetTMUEventDelay()
			SetProperty_Interger(pinIndex, "numEventSkip", shadow.System().GetTMUEventDelay());
			SetProperty_Float   (pinIndex, "numTimeDelay", shadow.System().GetTMUTimeDelay());
        }//if pinx
	}//pinindex loop
}//GetMeasurementSetting


//This function takes the new measurement settings from the driver shadow and updates GDT
void GDT_FX1TMU::SetMeasurementSetting(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();

		 //		EVm_ReadPinState(pinx->get_pgid(), &drvState, &strobeState, &loadState, &isStatic);
	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{

			if(get_property("MeasureFunction")-> has_new_values(pinIndex))
			{
				const char* measFunc = get_property("MeasureFunction")->get_property_enum(pinIndex);
				shadow.System().SetTMUMeasureType(PropertyToMeasurementType(measFunc  ));
			}

			if(get_property("TMUMuxMode")-> has_new_values(pinIndex))
			{
				const char* muxVal = get_property("TMUMuxMode")->get_property_enum(pinIndex);
				shadow.System().SetTMUMuxMode(PropertyToBoolean(muxVal));
			}

			if(get_property("prescalerValue")-> has_new_values(pinIndex))
			{
				const char* prescaleVal = get_property("prescalerValue")->get_property_enum(pinIndex);
				shadow.System().SetTMUPrescaler(PropertyToPrescaleInt(prescaleVal  ));
			}

			if(get_property("digitizeAbsRel")-> has_new_values(pinIndex))
			{
				const char* digitizeRead = get_property("digitizeAbsRel")->get_property_enum(pinIndex);
				shadow.System().SetTMUDigType(PropertyToDigType(digitizeRead  ));
			}

			if(get_property("numEventSkip")-> has_new_values(pinIndex))
			{
				shadow.System().SetTMUEventDelay(GetProperty_Integer(pinIndex, "numEventSkip" ));
			}

			if(get_property("numTimeDelay")-> has_new_values(pinIndex))
			{
				shadow.System().SetTMUTimeDelay(GetProperty_Float(pinIndex, "numTimeDelay" ));
			}


			switch(shadow.System().GetTMUMeasureType())
			{
				case MSD_TMU_FREQUENCY_MEASURE:
				case MSD_TMU_PERIOD_MEASURE:
				case MSD_TMU_DUTYCYCLE_MEASURE:
					if(get_property("numEvents")-> has_new_values(pinIndex))
					{
						shadow.System().SetTMUFrequencyPeriods(GetProperty_Integer(pinIndex, "numEvents" ));
					}
				break;


				case  MSD_TMU_DIGITIZED_MEASURE:
					if(get_property("numEvents")-> has_new_values(pinIndex))
					{
						shadow.System().SetTMUTEDEvents(GetProperty_Integer(pinIndex, "numEvents" ));
					}
					break;
				case MSD_TMU_RISETIME_MEASURE:    
				case MSD_TMU_FALLTIME_MEASURE:
				case MSD_TMU_DELAY_MEASURE:
				case MSD_TMU_PULSEWIDTH_MEASURE:
					if(get_property("numSamples")-> has_new_values(pinIndex))
					{
						shadow.System().SetTMUSamples(GetProperty_Integer(pinIndex, "numSamples" ));
					}
					break;
			}//switch MeasureType()
			
            if(get_property("ArmMode")-> has_new_values(pinIndex))
			{
				const char* armMode = get_property("ArmMode")->get_property_enum(pinIndex);
				shadow.System().SetTMUArmMode(PropertyToArmMode(armMode ));
			}                
        }//if pinx
	}//pinindex loop
}//SetMeasurementSetting




//updaates the GDT panel with the driver comparater settings
void GDT_FX1TMU::GetComparatorSetting(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];	 
	int master_num;

	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{
                //initialize values
            propx = get_property("StartDigitalPathSelCmp");
            propx->change_property_enum(pinIndex, GDT_BYPASS    );
            propx = get_property("StopDigitalPathSelCmp");
            propx->change_property_enum(pinIndex, GDT_BYPASS    );    
            propx = get_property("StartDirectPathSelCmp");
            propx->change_property_enum(pinIndex, GDT_BYPASS    );        
            propx = get_property("StopDirectPathSelCmp"); 
            propx->change_property_enum(pinIndex, GDT_BYPASS    );    
  
			GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);


			for(master_num = 0; master_num < 4; master_num ++)
			{
				int tmu_chan;
				int resoure_num;
				tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
				resoure_num = pinx->get_resource();
				char pinString[20];
		
				if( (stop_pin_arr[master_num] == resoure_num || start_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num))
				{			
					if(start_pin_arr[master_num] < 2048)
					{
						propx = get_property("StartDigitalPathSelCmp");
						switch (shadow.System().GetTMUStartCmp()) 
						{
						case MSD_TMU_CMPHI_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_HIGH  );  break;
						case MSD_TMU_CMPLO_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_LOW   );  break;
						default:                   propx->change_property_enum(pinIndex, GDT_BYPASS    );  break;
						}

						propx = get_property("StartDirectPathSelCmp");
						propx->change_property_enum(pinIndex, GDT_BYPASS    );
					}//if(start_pin_arr[master_num] < 2048)
					else
					{
						propx = get_property("StartDirectPathSelCmp");
						switch (shadow.System().GetTMUStartCmp()) 
						{
						case MSD_TMU_CMPHI_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_HIGH  );  break;
						case MSD_TMU_CMPLO_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_LOW   );  break;
						default:                   propx->change_property_enum(pinIndex, GDT_BYPASS    );  break;
						}

						propx = get_property("StartDigitalPathSelCmp");
						propx->change_property_enum(pinIndex, GDT_BYPASS    );
					}//else
				//stop pin
					if( MSD_TMU_DELAY_MEASURE ==   shadow.System().GetTMUMeasureType())
						if(stop_pin_arr[master_num] < 2048)
						{
							propx = get_property("StopDigitalPathSelCmp");
							switch (shadow.System().GetTMUStopCmp()) 
							{
							case MSD_TMU_CMPHI_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_HIGH  );  break;
							case MSD_TMU_CMPLO_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_LOW   );  break;
							default:                   propx->change_property_enum(pinIndex, GDT_BYPASS    );  break;
							}
	
							propx = get_property("StopDirectPathSelCmp");
							propx->change_property_enum(pinIndex, GDT_BYPASS    );
						}// if(stop_pin_arr[master_num] < 2048)  		
						else
						{
							propx = get_property("StopDirectPathSelCmp");
							switch (shadow.System().GetTMUStopCmp()) 
							{
							case MSD_TMU_CMPHI_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_HIGH  );  break;
							case MSD_TMU_CMPLO_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_LOW   );  break;
							default:                   propx->change_property_enum(pinIndex, GDT_BYPASS    );  break;
							}//switch
	
							propx = get_property("StopDigitalPathSelCmp");
							propx->change_property_enum(pinIndex, GDT_BYPASS    );
						}//else
				}//if(master_pin_arr[master_num] && (start_pin_arr[master_num] ))               
			}//for(master_num = 0; master_num < 4; master_num ++)
		}//if (pinx)
	}//for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
}//GetComparatorSetting



//This function takes the new cmp settings from GDT and updates the driver shadow
void GDT_FX1TMU::SetComparatorSetting(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr_dir[MAX_NUM_TMUS];
	int master_num;

	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{

			GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);


			for(master_num = 0; master_num < 4; master_num ++)
			{
				int tmu_chan;
				int resoure_num;
				tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
				resoure_num = pinx->get_resource();
				char pinString[20];
				MSD_TMU_INPUT comparaterSel;

				if(master_pin_arr[master_num] && ((start_pin_arr[master_num] == resoure_num ||stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num)) )
				{			
					const char* StartDigitalPathSelCmp = get_property("StartDigitalPathSelCmp")->get_property_enum(pinIndex);
					const char* StartDirectPathSelCmp = get_property("StartDirectPathSelCmp")->get_property_enum(pinIndex);
					
					if(start_pin_arr[master_num] < 2048)
					{
						if(get_property("StartDigitalPathSelCmp")-> has_new_values(pinIndex))
						{
							comparaterSel = PropertyToCmp(StartDigitalPathSelCmp);
							shadow.System().SetTMUStartCmp(comparaterSel);
						}
					}
					else
					{
						if(get_property("StartDirectPathSelCmp")-> has_new_values(pinIndex))
						{
							comparaterSel = PropertyToCmp(StartDirectPathSelCmp);
							shadow.System().SetTMUStartCmp(comparaterSel);
						}//if get_property("StartDirectPathSelCmp")-> has_new_values(pinIndex))
					}//else

					if( MSD_TMU_DELAY_MEASURE ==   shadow.System().GetTMUMeasureType())
					{

						const char* StopDigitalPathSelCmp = get_property("StopDigitalPathSelCmp")->get_property_enum(pinIndex);
						const char* StopDirectPathSelCmp  = get_property("StopDirectPathSelCmp")->get_property_enum(pinIndex);
	
						if(stop_pin_arr[master_num] < 2048)
						{
							if(get_property("StopDigitalPathSelCmp")-> has_new_values(pinIndex))
							{
								comparaterSel = PropertyToCmp(StopDigitalPathSelCmp);
								shadow.System().SetTMUStopCmp(comparaterSel);
							}
						}
						else
						{
							if(get_property("StopDirectPathSelCmp")-> has_new_values(pinIndex))
							{
								comparaterSel = PropertyToCmp(StopDirectPathSelCmp);
								shadow.System().SetTMUStopCmp(comparaterSel);
							}//if get_property("StopDigitalPathSelCmp")-> has_new_values(pinIndex))
						}//else

					}//if( MSD_TMU_DELAY_MEASURE ==   shadow.System().GetTMUMeasureType())
				}//if(master_pin_arr[master_num
			}//for(master_num = 0; master_num < 4; master_num ++)
        } //if (pinx)
	}//for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
}//SetComparatorSetting


//This function gets the slope settings from the driver and updates GDT
void GDT_FX1TMU::GetSlopeSetting(const EVD_GDTPinIdArray &pins)
{
    int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr_dir[MAX_NUM_TMUS];
	int master_num,pinIndex,  resoure_num;

	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

	for (pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{
			resoure_num = pinx->get_resource();
			for(master_num = 0; master_num < 4; master_num ++)
			{
				propx = get_property("StartSlopeSel");
				switch (shadow.System().GetTMUStartEdge()) 
				{
				case MSD_TMU_RISING_EDGE:   propx->change_property_enum(pinIndex, GDT_RISING_EDGE  );  break;
				case MSD_TMU_FALLING_EDGE:  propx->change_property_enum(pinIndex, GDT_FALLING_EDGE );  break;
				default:                    propx->change_property_enum(pinIndex, GDT_BYPASS       );  break;
				}//switch

				if( MSD_TMU_DELAY_MEASURE ==   shadow.System().GetTMUMeasureType())
				{
					propx = get_property("StopSlopeSel");
					switch (shadow.System().GetTMUStopEdge()) 
					{
					case MSD_TMU_RISING_EDGE:   propx->change_property_enum(pinIndex, GDT_RISING_EDGE  );  break;
					case MSD_TMU_FALLING_EDGE:  propx->change_property_enum(pinIndex, GDT_FALLING_EDGE );  break;
					default:                    propx->change_property_enum(pinIndex, GDT_BYPASS       );  break;
					}

				}//if( MSD_TMU_DELAY_MEASURE ==   shadow.System().GetTMUMeasureType())
				else
				{
					propx = get_property("StopSlopeSel");
					propx->change_property_enum(pinIndex, GDT_BYPASS ); 
				}

				propx = get_property("trSlopeSel");
				if( MSD_TMU_ARM_ON_DIRECT_TRIGGER ==  shadow.System().GetTMUArmMode() || MSD_TMU_ARM_ON_DIGITAL_CHANNEL ==  shadow.System().GetTMUArmMode())
				{
					switch (shadow.System().GetTMUArmEdge()) 
					{
					case MSD_TMU_RISING_EDGE:   propx->change_property_enum(pinIndex, GDT_RISING_EDGE  );  break;
					case MSD_TMU_FALLING_EDGE:  propx->change_property_enum(pinIndex, GDT_FALLING_EDGE );  break;
					default:                    propx->change_property_enum(pinIndex, GDT_BYPASS       );  break;
					}
				}
				else
				{
					propx->change_property_enum(pinIndex, GDT_BYPASS);
				}
			}//for(master_num = 0; master_num < 4; master_num ++
		}//	if (pinx)
	}//	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
}//GetSlopeSetting


//This function takes the new slope settings from GDT and updates the driver shadow
//the actual slope doesnt get set until tmu start
void GDT_FX1TMU::SetSlopeSetting(const EVD_GDTPinIdArray &pins)
{
    int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr_dir[MAX_NUM_TMUS];
	int master_num,pinIndex,  resoure_num;

	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

	for (pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{
			resoure_num = pinx->get_resource();
			for(master_num = 0; master_num < 4; master_num ++)
			{
				if(  get_property("StartSlopeSel")-> has_new_values(pinIndex))
				{
					//check to see if its start pin 			
					 const char* startSlopeSetting = get_property("StartSlopeSel")->get_property_enum(pinIndex);
					 MSD_TMU_EDGE startSlope = PropertyToSlope(startSlopeSetting);
					 shadow.System().SetTMUStartEdge(startSlope);
				}
				if(  get_property("StopSlopeSel")-> has_new_values(pinIndex))
				{
					//check to see if its stop pin 
					 const char* stopSlopeSetting = get_property("StopSlopeSel")->get_property_enum(pinIndex);
					 MSD_TMU_EDGE stopSlope = PropertyToSlope(stopSlopeSetting);
					 shadow.System().SetTMUStopEdge(stopSlope); 
				}

				if(  get_property("trSlopeSel")-> has_new_values(pinIndex))
				{
					//check to see if its trig pin 
					 const char* trigSlopeSetting = get_property("trSlopeSel")->get_property_enum(pinIndex);
					 MSD_TMU_EDGE trigSlope = PropertyToSlope(trigSlopeSetting);
					 shadow.System().SetTMUArmEdge(trigSlope);
				}
			}//for(master_num = 0; master_
		}//if (pinx)
	}//for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
}//SetSlopeSetting



//Set and get Property types
void GDT_FX1TMU::SetProperty_Float(int pinIndex, const char* propName, double value, STI_UNITS units)
{
	char text[40];
	CXProperty::MakeFloatString (text, value, units, 1, 1);  	

	EVD_GDTProperty *propx = get_property(propName);
	propx->change_property_string(pinIndex, text);
	propx->change_property_applied(pinIndex, 1);
}

void GDT_FX1TMU::SetProperty_Float(int pinIndex, const char* propName, double value)
{
	char text[40];
	CXProperty::MakeFloatString (text, value );  	

	EVD_GDTProperty *propx = get_property(propName);
	propx->change_property_string(pinIndex, text);
	propx->change_property_applied(pinIndex, 1);
}

void GDT_FX1TMU::SetProperty_Interger(int pinIndex, const char* propName, int value)
{
	char text[40];
	CXProperty::MakeIntString(text, value );
	EVD_GDTProperty *propx = get_property(propName);
	propx->change_property_string(pinIndex, text);
	propx->change_property_applied(pinIndex, 1);
}

void GDT_FX1TMU::SetProperty_String(int pinIndex, const char* propName, const char text[40])
{
	EVD_GDTProperty *propx = get_property(propName);
	propx->change_property_string(pinIndex, text);
	propx->change_property_applied(pinIndex, 1);
}

void GDT_FX1TMU::SetProperty_Boolean(int pinIndex, const char* propName, unsigned32 value)
{
	EVD_GDTProperty *propx = get_property(propName);
	propx->change_property_boolean(pinIndex, value);
	propx->change_property_applied(pinIndex, 1);

	/*
                if (is_property_checked())
            {
                if (! property.IsApplied())
                    propx->change_property_applied (pinIndex, 1); 
                else
                    propx->change_property_applied (pinIndex, 0); 
            }
    */
}

//gets 
float GDT_FX1TMU::GetProperty_Float(int pinIndex, const char* propName, STI_UNITS units)
{
	EVD_GDTProperty *propx = get_property (propName);
	const char* strValue = propx->get_property_string(pinIndex);
	double result = CXProperty::ConvertFloatString(strValue, units);
	
	return result;
}

float GDT_FX1TMU::GetProperty_Float(int pinIndex, const char* propName)
{
	EVD_GDTProperty *propx = get_property (propName);
	const char* strValue = propx->get_property_string(pinIndex);
	double result = CXProperty::ConvertFloatString(strValue);
	
	return result;
}

int GDT_FX1TMU::GetProperty_Integer(int pinIndex, const char* propName)
{
	EVD_GDTProperty *propx = get_property (propName);
	const char* strValue = propx->get_property_string(pinIndex);
	int result = CXProperty::ConvertIntString(strValue, U_NULL);
	
	return result;
}

//property to ennumeration
MSD_TMU_FILTER GDT_FX1TMU::PropertyToFilter(const char* filterVal)
{
	if (strcmp(GDT_FILTER_100KHZ, filterVal) == 0)
		return MSD_TMU_FILTER_100KHZ;
	else if (strcmp(GDT_FILTER_1MHZ, filterVal) == 0)
		return MSD_TMU_FILTER_1MHZ;
	else if (strcmp(GDT_FILTER_10MHZ, filterVal) == 0)
		return MSD_TMU_FILTER_10MHZ;
	else 
		return MSD_TMU_FILTER_NOT_SPECIFIED;
}

MSD_TMU_PATH GDT_FX1TMU::PropertyToPath(const char* pathVal, const char* rangeVal)
{
	if (strcmp(GDT_25V_BUFFERED_PATH, rangeVal) == 0 && strcmp(GDT_BUFFERED_PATH, pathVal) == 0 )
		return MSD_TMU_BUFFERED_PATH_25V;
	else if (strcmp(GDT_100V_BUFFERED_PATH, rangeVal) == 0 && strcmp(GDT_BUFFERED_PATH, pathVal) == 0 )
		return MSD_TMU_BUFFERED_PATH_100V;
	else if (strcmp(GDT_DIRECT_PATH, pathVal) == 0 )
		return MSD_TMU_DIRECT_PATH;
	else if (strcmp(GDT_INDIRECT_PATH, pathVal) == 0)
		return MSD_TMU_INDIRECT_PATH;
	else 
		return MSD_TMU_DISCONNECTED_PATH;
}

MSD_TMU_ARM GDT_FX1TMU::PropertyToArmMode(const char* armMode)
{
	if (strcmp(GDT_ARM_IMMEDIATELY, armMode) == 0)
		return MSD_TMU_ARM_IMMEDIATELY;
    
	else if (strcmp(GDT_ARM_ON_START, armMode) == 0)
		return MSD_TMU_ARM_ON_START;
    
	else if (strcmp(GDT_ARM_ON_STOP, armMode) == 0)
		return MSD_TMU_ARM_ON_STOP;
    
	else if (strcmp(GDT_ON_DIRECT_TRIGGER, armMode) == 0)
		return MSD_TMU_ARM_ON_DIRECT_TRIGGER;
    
	else if (strcmp(GDT_ON_DIGITAL_CHANNEL, armMode) == 0)
		return MSD_TMU_ARM_ON_DIGITAL_CHANNEL;
    
	else if (strcmp(GDT_ON_PATTERN_TRIGGER, armMode) == 0)
		return MSD_TMU_ARM_ON_PATTERN_TRIGGER;
    
	else 
		return MSD_TMU_ARM_IMMEDIATELY;
}

void GDT_FX1TMU::ConnectTMUPath(int pin , MSD_TMU_PATH pathVal,MSD_TMU_FILTER filterVal )
{
//EVm_DisconnectTMUPath //do i need to disconnect 
	//SetMaxVolt(double maxVolt)
	switch( pathVal)
	{
		case MSD_TMU_BUFFERED_PATH_25V:
			EVm_ConnectTMUBufferedPath(TCH(pin), filterVal, -5.0, 25.0);  //TMP_MIN_BUFFERED_PATH_25V_VOLTAGE, TMP_MAX_BUFFERED_PATH_25V_VOLTAGE);
		break;
		case MSD_TMU_BUFFERED_PATH_100V:
			EVm_ConnectTMUBufferedPath(TCH(pin), filterVal, -15.0, 100.0);//TMP_MIN_BUFFERED_PATH_100V_VOLTAGE, TMP_MAX_BUFFERED_PATH_100V_VOLTAGE);
		break;
		case MSD_TMU_DIRECT_PATH:
			EVm_ConnectTMUDirectPath(TCH(pin), filterVal, -2.5, 2.5); //TMP_MIN_DIRECT_PATH_VOLTAGE,TMP_MAX_DIRECT_PATH_VOLTAGE);
		break;
		case MSD_TMU_INDIRECT_PATH:
			EVm_ConnectTMUBufferedPath(TCH(pin), filterVal, -2.5, 2.5); //TMP_MIN_DIRECT_PATH_VOLTAGE, TMP_MAX_DIRECT_PATH_VOLTAGE);

		break;
	default:
		break;
	}
}




MSD_TMU_EDGE GDT_FX1TMU::PropertyToSlope(const char* slopeVal)
{
	if (strcmp(GDT_RISING_EDGE, slopeVal) == 0)
		return MSD_TMU_RISING_EDGE;
	else if (strcmp(GDT_FALLING_EDGE, slopeVal) == 0)
		return MSD_TMU_FALLING_EDGE;
	else 
		return MSD_TMU_RISING_EDGE;
}

MSD_TMU_INPUT GDT_FX1TMU::PropertyToCmp(const char* cmpVal)
{
	if (strcmp(GDT_CMP_HIGH, cmpVal) == 0)
		return MSD_TMU_CMPHI_INPUT;
	else if (strcmp(GDT_CMP_LOW, cmpVal) == 0)
		return MSD_TMU_CMPLO_INPUT;
	else 
		return MSD_TMU_CMPHI_INPUT;
}

MSD_TMU_MEASURE GDT_FX1TMU::PropertyToMeasurementType(const char* MeasType)
{
	if (strcmp(GDT_MEASURE_FREQUENCY, MeasType) == 0)
		return MSD_TMU_FREQUENCY_MEASURE;
    
	else if (strcmp(GDT_MEASURE_PERIOD, MeasType) == 0)
		return MSD_TMU_PERIOD_MEASURE;
    
	if (strcmp(GDT_MEASURE_PULSEWIDTH, MeasType) == 0)
		return MSD_TMU_PULSEWIDTH_MEASURE;
    
	else if (strcmp(GDT_MEASURE_DELAY, MeasType) == 0)
		return MSD_TMU_DELAY_MEASURE;
    
	if (strcmp(GDT_MEASURE_RISETIME, MeasType) == 0)
		return MSD_TMU_RISETIME_MEASURE;
    
	else if (strcmp(GDT_MEASURE_FALLTIME, MeasType) == 0)
		return MSD_TMU_FALLTIME_MEASURE;
    
	if (strcmp(GDT_MEASURE_DIGITIZE, MeasType) == 0)
		return MSD_TMU_DIGITIZED_MEASURE;
    
	else if (strcmp(GDT_MEASURE_DUTYCYCLE, MeasType) == 0)
		return MSD_TMU_DUTYCYCLE_MEASURE;
	else 
		return MSD_TMU_FREQUENCY_MEASURE;
}

bool GDT_FX1TMU::PropertyToBoolean(const char* gdtVal)
{
	if (strcmp(GDT_FALSE, gdtVal) == 0)
		return false;
	else
		return true;
}


int GDT_FX1TMU::PropertyToPrescaleInt(const char* MeasType)
{
	if (strcmp(GDT_PRESCALER_ONE, MeasType) == 0)
		return 1;

	else if (strcmp(GDT_PRESCALER_TWO, MeasType) == 0)
		return 2;

	if (strcmp(GDT_PRESCALER_FOUR, MeasType) == 0)
		return 4;

	else if (strcmp(GDT_PRESCALER_EIGHT, MeasType) == 0)
		return 8;

	if (strcmp(GDT_PRESCALER_SIXTEEN, MeasType) == 0)
		return 16;

  return 0;
}

MSD_TMU_DIGITIZE GDT_FX1TMU::PropertyToDigType(const char* gdtVal)
{
	if (strcmp(GDT_RELATIVE, gdtVal) == 0)
		return MSD_TMU_RELATIVE;
  else
	  return MSD_TMU_ABSOLUTE;
}


//other local functions
void GDT_FX1TMU::convertAFEChanToString(int chan, char chanString[20])
{

    strcpy(chanString , "Unknown");
    
    if(chan == FXTMU1_A) 
       strcpy(chanString , "FXTMU1_A");        
    if(chan == FXTMU1_B) 
        strcpy(chanString , "FXTMU1_B");      
    if(chan == FXTMU1_TRIG)
        strcpy(chanString , "FXTMU1_TRIG");
    if(chan == FXTMU2_A) 
         strcpy(chanString , "FXTMU2_A");     
    if(chan == FXTMU2_B) 
         strcpy(chanString , "FXTMU2_B");       
    if(chan == FXTMU2_TRIG)       
        strcpy(chanString , "FXTMU2_TRIG");
    if(chan == FXTMU3_A)   
        strcpy(chanString , "FXTMU3_A");   
    if(chan == FXTMU3_B)  
        strcpy(chanString , "FXTMU3_B");   
    if( chan == FXTMU3_TRIG)
        strcpy(chanString , "FXTMU3_TRIG");
    if(chan == FXTMU4_A) 
        strcpy(chanString , "FXTMU4_A");      
    if(chan == FXTMU4_B)  
        strcpy(chanString , "FXTMU4_B");      
    if( chan == FXTMU4_TRIG)
        strcpy(chanString , "FXTMU4_TRIG");
}

void GDT_FX1TMU::GetMasterArrays(int start_pin_arr[MAX_NUM_TMUS],int stop_pin_arr[MAX_NUM_TMUS], int trig_pin_arr[MAX_NUM_TMUS], bool master_pin_arr[MAX_NUM_TMUS])
{
	FXInstrumentShadow& shadow = fx_inst_shadow();

	shadow.System().GetTMUMasterPinArrayTrig(trig_pin_arr);
	shadow.System().GetTMUMasterPinArray(start_pin_arr);
	shadow.System().GetTMUMasterPinArrayStop(stop_pin_arr);
	shadow.System().GetTMUMasterArray(master_pin_arr);
}


int GDT_FX1TMU::OnLoad() 
{
	//dont spam the console... 

	if(OLD_DEBUG)fprintf( stderr, "GDT_FX1TMU::OnLoad() called\n" );
  
  return 0;
}

int GDT_FX1TMU::OnUnload() 
{
  //dont spam the console... 
  if(OLD_DEBUG)fprintf( stderr, "GDT_FX1TMU::OnUnload() called\n" );

  return 0;
}

void GDT_FX1TMU::GetTMUChan(int chan, int *tmu_chan)
{
    if(tmu_chan != NULL)
    {
        if(chan == FXTMU1_A || chan == FXTMU1_B || chan == FXTMU1_TRIG)
            *tmu_chan = 0;
        else if(chan == FXTMU2_A || chan == FXTMU2_B || chan == FXTMU2_TRIG)
            *tmu_chan = 1;
        else if(chan == FXTMU3_A || chan == FXTMU3_B || chan == FXTMU3_TRIG)
            *tmu_chan = 2;
        else if(chan == FXTMU4_A || chan == FXTMU4_B || chan == FXTMU4_TRIG)
            *tmu_chan = 3;  
    }
    return ;
}






