
// QTMU gdt interface to the GDT GUI

#ifndef GDT_QTMU_H
#include "GDT_Qtmu.h"
#endif

#include <time.h>
 
#define OLD_DEBUG false

const char XQtmuInstrument::GDT_MEASURE_FREQUENCY[]   = "Frequency"	;
const char XQtmuInstrument::GDT_MEASURE_PERIOD[] 	    = "Period"		;
const char XQtmuInstrument::GDT_MEASURE_PULSEWIDTH[]  = "Pulsewidth"	;
const char XQtmuInstrument::GDT_MEASURE_DELAY[] 	    = "Delay"		;
const char XQtmuInstrument::GDT_MEASURE_RISETIME[] 	  = "Risetime"	;
const char XQtmuInstrument::GDT_MEASURE_FALLTIME[] 	  = "Falltime"	;
const char XQtmuInstrument::GDT_MEASURE_DIGITIZE[] 	  = "Digitize"	;
const char XQtmuInstrument::GDT_MEASURE_DUTYCYCLE[]   = "DutyCycle"	;


const char XQtmuInstrument::GDT_CMP_HIGH[] = "HIGH";
const char XQtmuInstrument::GDT_CMP_LOW[]  = "LOW";

const char XQtmuInstrument::GDT_FALSE[] = "FALSE";
const char XQtmuInstrument::GDT_TRUE[]  = "TRUE";

const char XQtmuInstrument::GDT_RELATIVE[] = "RELATIVE";
const char XQtmuInstrument::GDT_ABSOLUTE[] = "ABSOLUTE";

const char XQtmuInstrument::GDT_RISING_EDGE[]  = "Rising";
const char XQtmuInstrument::GDT_FALLING_EDGE[] = "Falling";
//path options
const char XQtmuInstrument::GDT_DIRECT_PATH[]        = "Direct";
const char XQtmuInstrument::GDT_INDIRECT_PATH[]      = "Indirect";
const char XQtmuInstrument::GDT_BUFFERED_PATH[]      = "Buffered";
const char XQtmuInstrument::GDT_BYPASS[]             = "BYPASS";
const char XQtmuInstrument::GDT_FILTER_100KHZ[]      = "100KHz";
const char XQtmuInstrument::GDT_FILTER_1MHZ[]        = "1MHz";
const char XQtmuInstrument::GDT_FILTER_10MHZ[]       = "10MHz";
const char XQtmuInstrument::GDT_25V_BUFFERED_PATH[]  = "25V";
const char XQtmuInstrument::GDT_100V_BUFFERED_PATH[] = "100V";

//trigger modes
const char XQtmuInstrument::GDT_ARM_IMMEDIATELY[]    = "Immediate";
const char XQtmuInstrument::GDT_ARM_ON_START[]       = "Self Arm Start";
const char XQtmuInstrument::GDT_ARM_ON_STOP[]        = "Self Arm Stop";
const char XQtmuInstrument::GDT_ON_DIRECT_TRIGGER[]  = "Trigger Pin";
const char XQtmuInstrument::GDT_ARM_ON_SYNC[]        = "Sync Bus";


int XQtmuInstrument::Initialize() 
{   
  if(OLD_DEBUG)fprintf( stderr, "XQtmuInstrument::initialize()\n" );

 int ii = 0;
 // FXTMU
 //                                         Name of Property, data type,                unitstr ed,          tooltip,    
  insert_property ( ii++,  new EVD_GDTProperty ("MeasureFunction",      GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("MuxMode",              GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("digitizeAbsRel",       GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));

  insert_property ( ii++,  new EVD_GDTProperty ("StartSlopeSel",        GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StopSlopeSel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StartPathSelCmp",      GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StopPathSelCmp",       GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));

  insert_property ( ii++,  new EVD_GDTProperty ("TrigSlopeSel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));

//Filter range settings
  insert_property ( ii++, new EVD_GDTProperty ("StartFilterSel",        GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopFilterSel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TrigFilterSel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StartRangeSel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopRangeSel",          GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TrigRangeSel",          GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StartPathSel",    			GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopPathSel",     			GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TrigPathSel",     			GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));

  insert_property ( ii++, new EVD_GDTProperty ("StartVHyst",            GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("VStart",                GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopVHyst",             GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("VStop",                 GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TrigVHyst",             GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("VTrig",                 GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));

  insert_property ( ii++, new EVD_GDTProperty ("MyStartPin",      			GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("MyStopPin",       			GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("MyTrigPin",       			GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));

  insert_property ( ii++, new EVD_GDTProperty ("numSamples",            GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("numEvents",             GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));

  //set relays as not editable... the driver will set these according to the type of pin connected
  insert_property ( ii++, new EVD_GDTProperty ("StartRelaySel",          GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopRelaySel",           GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TriggerRelaySel", 		   GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));

  insert_property ( ii++, new EVD_GDTProperty ("numEventSkip",          GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("numTimeDelay",          GDT_PROPERTY_TYPE_STRING,   "s", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("ArmMode",               GDT_PROPERTY_TYPE_ENUM,     " ", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TMUResult",         	  GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));

  // operations
  insert_operation( 0, new EVD_GDTOperation ("Start") );
  insert_operation( 1, new EVD_GDTOperation ("Read") );
  
  // links     
  insert_link ( 0, new EVD_GDTLink( "GDT_QTMU_LINK1", "QtmuChannel.xml", "QTMU") );


  // enumerations
  EVD_GDTProperty *epropx = get_property ("MeasureFunction" );
  if (epropx) 
  {
      epropx->change_enum_int ( 0, GDT_MEASURE_FREQUENCY, 0 ); 
      epropx->change_enum_int ( 1, GDT_MEASURE_PERIOD, 		1 );
      epropx->change_enum_int ( 2, GDT_MEASURE_PULSEWIDTH,2 ); 
	    epropx->change_enum_int ( 3, GDT_MEASURE_DELAY, 		3 );
      epropx->change_enum_int ( 4, GDT_MEASURE_RISETIME, 	4 );
      epropx->change_enum_int ( 5, GDT_MEASURE_FALLTIME, 	5 );
      epropx->change_enum_int ( 6, GDT_MEASURE_DIGITIZE, 	6 );
      epropx->change_enum_int ( 7, GDT_MEASURE_DUTYCYCLE, 7 ); 

  }

  epropx = get_property ("ArmMode" );
  if (epropx) 
  {
	    epropx->change_enum_int ( 0, GDT_BYPASS,            0 );
      epropx->change_enum_int ( 1, GDT_ARM_IMMEDIATELY, 	1 ); 
      epropx->change_enum_int ( 2, GDT_ARM_ON_START, 	    2 );
      epropx->change_enum_int ( 3, GDT_ARM_ON_STOP, 	    3 ); 
	    epropx->change_enum_int ( 4, GDT_ON_DIRECT_TRIGGER, 4 );
	    epropx->change_enum_int ( 5, GDT_ARM_ON_SYNC, 			5 );
  }
  
  epropx = get_property ("StartPathSelCmp");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,   0 );
	  epropx->change_enum_int ( 1, GDT_CMP_HIGH, 1 );
	  epropx->change_enum_int ( 2, GDT_CMP_LOW,  2 );
  }

  epropx = get_property ("StopPathSelCmp");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,   0 );
	  epropx->change_enum_int ( 1, GDT_CMP_HIGH, 1 );
	  epropx->change_enum_int ( 2, GDT_CMP_LOW,  2 ); 
  }

  epropx = get_property ("MuxMode");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_FALSE, 0 );
	  epropx->change_enum_int ( 1, GDT_TRUE,  1 ); 
  }


  epropx = get_property ("digitizeAbsRel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,   0 );
	  epropx->change_enum_int ( 1, GDT_RELATIVE, 1 );
	  epropx->change_enum_int ( 2, GDT_ABSOLUTE, 2 ); 
  }

  epropx = get_property ("TrigSlopeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,       0 );
	  epropx->change_enum_int ( 1, GDT_RISING_EDGE,  1 );
	  epropx->change_enum_int ( 2, GDT_FALLING_EDGE, 2 );  
  }

  epropx = get_property ("StartSlopeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,       0 );
	  epropx->change_enum_int ( 1, GDT_RISING_EDGE,  1 );
	  epropx->change_enum_int ( 2, GDT_FALLING_EDGE, 2 ); 
  }

  epropx = get_property ("StopSlopeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,       0 );
	  epropx->change_enum_int ( 1, GDT_RISING_EDGE,  1 );
	  epropx->change_enum_int ( 2, GDT_FALLING_EDGE, 2 ); 
  }

  epropx = get_property ("TrigFilterSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,        0 );
	  epropx->change_enum_int ( 1, GDT_FILTER_100KHZ, 1 );
	  epropx->change_enum_int ( 2, GDT_FILTER_1MHZ  , 2 );
	  epropx->change_enum_int ( 3, GDT_FILTER_10MHZ , 3 );
  }

  epropx = get_property ("StartFilterSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,        0 );
	  epropx->change_enum_int ( 1, GDT_FILTER_100KHZ, 1 );
	  epropx->change_enum_int ( 2, GDT_FILTER_1MHZ  , 2 );
	  epropx->change_enum_int ( 3, GDT_FILTER_10MHZ , 3 );
  }

  epropx = get_property ("StopFilterSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,        0 );
	  epropx->change_enum_int ( 1, GDT_FILTER_100KHZ, 1 );
	  epropx->change_enum_int ( 2, GDT_FILTER_1MHZ  , 2 );
	  epropx->change_enum_int ( 3, GDT_FILTER_10MHZ , 3 );
  }

  epropx = get_property ("TrigRangeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,             0 );
	  epropx->change_enum_int ( 1, GDT_25V_BUFFERED_PATH,  1 );
	  epropx->change_enum_int ( 2, GDT_100V_BUFFERED_PATH, 2 ); 
  }

  epropx = get_property ("StartRangeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,             0 );
	  epropx->change_enum_int ( 1, GDT_25V_BUFFERED_PATH,  1 );
	  epropx->change_enum_int ( 2, GDT_100V_BUFFERED_PATH, 2 ); 
  }

  epropx = get_property ("StopRangeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,             0 );
	  epropx->change_enum_int ( 1, GDT_25V_BUFFERED_PATH,  1 );
	  epropx->change_enum_int ( 2, GDT_100V_BUFFERED_PATH, 2 ); 
  }

  epropx = get_property ("TrigPathSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,        0 );
	  epropx->change_enum_int ( 1, GDT_DIRECT_PATH,   1 );
	  epropx->change_enum_int ( 2, GDT_INDIRECT_PATH, 2 ); 
	  epropx->change_enum_int ( 3, GDT_BUFFERED_PATH, 3 );
  }

  epropx = get_property ("StartPathSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,        0 );
	  epropx->change_enum_int ( 1, GDT_DIRECT_PATH,   1 );
	  epropx->change_enum_int ( 2, GDT_INDIRECT_PATH, 2 ); 
	  epropx->change_enum_int ( 3, GDT_BUFFERED_PATH, 3 );
  }

  epropx = get_property ("StopPathSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS,        0 );
	  epropx->change_enum_int ( 1, GDT_DIRECT_PATH,   1 );
	  epropx->change_enum_int ( 2, GDT_INDIRECT_PATH, 2 ); 
	  epropx->change_enum_int ( 3, GDT_BUFFERED_PATH, 3 );
  }
     
  return 1;
}

int XQtmuInstrument::PropertyCheck(const EVD_GDTPinIdArray &pins ) 
{

    if ( pins.get_num() == 0 ) return 1; // take no action 114358
    return 0;   
} 

int XQtmuInstrument::IsPinIdValid ( int pinid )  // report if PinId resolves to a usable instrument
{
  if(OLD_DEBUG)fprintf( stderr, "\nGDT_QTMU IsPinIdValid(%d) called\n", pinid );
  return 1; // return 1 if valid, 0 if invalid 
}

// Properties have been updated with new data, do required actions
int XQtmuInstrument::ApplyProperties(const EVD_GDTPinIdArray &pins) 
{
  if(OLD_DEBUG)fprintf( stderr, "\nExampleInstrument ApplyProperties() called\n" );

  const EVD_GDTPinId *pinx = NULL;
  int pinIndex = 0, pinmax = pins.get_num(); 
  int start_chan, stop_chan, trig_chan;

    for ( pinIndex = 0 ; pinIndex < pinmax ; pinIndex++) 
    { 
	    pinx = pins.get_pin(pinIndex);
		if(pinx){
			Qtmu* qtmu;
			if (qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU)){
				UINT slot = qtmu->GetSlotFromPin((pinx->get_resource() - QTMU1_A + 1), TH_SLOT_QTMU);
				ConvertToQtmuChan(pinIndex, pinx->get_resource() , &start_chan, &stop_chan, &trig_chan);

				if(isValidQtmuSlot(slot))
				{
					SetMeasurementSetting( pinIndex, slot, start_chan, stop_chan, trig_chan);
					SetTriggerSetting    ( pinIndex, slot, start_chan ,stop_chan, trig_chan);   
					SetRangeAndFilter    ( pinIndex, slot, start_chan, stop_chan, trig_chan);  

				}//if(isValidQtmuSlot(slot))
			}//if (qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU))
		}//if(pinx)
	}//for ( pinIndex = 0 ; pinIndex < pinmax ; pinIndex++)

  if(OLD_DEBUG)report_changes(pins); // report new data

  //	report_changes(pins); // report new data

  return 0;
}//ApplyProperties

// method to capture the current state of the instrument
int XQtmuInstrument::GetProperties(const EVD_GDTPinIdArray &pins)  
{
	if ( pins.get_num() == 0 )
	{
		return 1; // take no action 114358
	}
	const EVD_GDTPinId *pinx = NULL;
	int pinIndex = 0, pinmax = pins.get_num(); 
	int start_chan, stop_chan, trig_chan;

    for ( pinIndex = 0 ; pinIndex < pinmax ; pinIndex++) 
    { 
	    pinx = pins.get_pin(pinIndex);
		if(pinx)
		{
			Qtmu* qtmu;
			//convert from pin to slot and channel
			if ( (qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU)) )
			{
				// slot and chan
				UINT slot = qtmu->GetSlotFromPin((pinx->get_resource() - QTMU1_A + 1), TH_SLOT_QTMU);
				ConvertToQtmuChan(pinIndex, pinx->get_resource(), &start_chan, &stop_chan, &trig_chan);

				if(isValidQtmuSlot(slot))
				{
					GetMeasurementSetting( pinIndex, slot, start_chan, stop_chan, trig_chan);  
          GetTriggerSetting    ( pinIndex, slot, start_chan, stop_chan, trig_chan);
					GetRangeAndFilter    ( pinIndex, slot, start_chan, stop_chan, trig_chan);
					//ReadTMUMeasurements( slot,  start_chan, pinIndex);   //.reading here causes bogus values to be put into the gdt
					//get pin names
					//display measurement result
				}//if(isValidQtmuSlot(slot))
			}//if qtmu	

		}//if pinx
	}//for pinx

	return 0;  // get out

  if(OLD_DEBUG)op_dump_values(pins); // report state of the properties
  return 0;
}//GetProperties


 // perform requested operation
int XQtmuInstrument::DoOperation( int which, const EVD_GDTPinIdArray &pins ) 
{
	if ( pins.get_num() == 0 ) return 1; // take no action 114358

	const EVD_GDTPinId *pinx = NULL;
	int pinIndex = 0, pinmax = pins.get_num(); 
	int start_chan, stop_chan, trig_chan;

    for ( pinIndex = 0 ; pinIndex < pinmax ; pinIndex++) 
    { 
		pinx = pins.get_pin(pinIndex);
		if(pinx)
		{
		  Qtmu* qtmu;
		  if (qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU))
		  {
				UINT slot = qtmu->GetSlotFromPin((pinx->get_resource() - QTMU1_A + 1), TH_SLOT_QTMU);
				ConvertToQtmuChan(pinIndex, pinx->get_resource(), &start_chan, &stop_chan, &trig_chan);
       
				int controlChan = start_chan;
				if(DelayMode == Shadow(slot)->getMeasurementMode(start_chan)) controlChan = stop_chan;

			  switch ( which ) 
			  {
			  case 0:
				  if(OLD_DEBUG)fprintf( stderr, "\nGDT_QTMU DoOperation(%d) called \n", which ); 
				  if(OLD_DEBUG)fprintf( stderr, "\tGDT_QTMU DoOperation(%d) called : QtmuStart \n", which ); 
				  QtmuStart(slot, controlChan); 
			  break;
			  case 1: 
				  if(OLD_DEBUG)fprintf( stderr, "\nGDT_QTMU DoOperation(%d) called \n", which );
				  if(OLD_DEBUG)fprintf( stderr, "\tGDT_QTMU DoOperation(%d) called : ReadTMUMeasurements \n", which ); 
				  ReadTMUMeasurements(slot, controlChan, pinIndex); 
			  break;
				default: break;
			  }
		  }
		}//if pinx
	}//for pinx
  return 0;
} 





//Read the measurements from hardware 
void XQtmuInstrument::ReadTMUMeasurements(UINT slot, UINT chan, int pinIndex)
{
	double result = Shadow(slot)->geResult(chan);
	if(OLD_DEBUG)printf("result = %7.3f \n" , result);
	if ( result != TR_NO_FLOAT )
	{
		//SetProperty_String(pinIndex, "TMUResult", "n/a" );
		switch(Shadow(slot)->getMeasurementMode(chan))
		{
			case FrequencyMode:  SetProperty_Double(pinIndex, "TMUResult", result, U_Hz      );  break;
			case DutyCycleMode:  SetProperty_Double(pinIndex, "TMUResult", result, U_PERCENT );  break;
			default:             SetProperty_Double(pinIndex, "TMUResult", result       );  break;
		}
	}
	else
	{
		SetProperty_Double(pinIndex, "TMUResult", 0.0, U_s );
	}
}




//applys news range and filter settings to the driver
void XQtmuInstrument::SetRangeAndFilter( int pinIndex, UINT slot, int start_chan, int stop_chan, int trig_chan) 

{
	if(OLD_DEBUG) printf("\t####  SetRangeAndFilter : slot %d pinIndex %d : start %d  stop %d  trig %d\n", 
			slot, pinIndex, start_chan, stop_chan, trig_chan );

	const char* path ;//= get_property("StartPathSel")->get_property_enum(pinIndex);
	const char* range ; //= get_property("StartRangeSel")->get_property_enum(pinIndex); ;
	if(get_property("StartFilterSel")->has_new_values(pinIndex))
		Shadow(slot)->SelectedFilter(start_chan, PropertyToFilter(pinIndex,get_property("StartFilterSel")->get_property_enum(pinIndex)));

	if(get_property("StartRangeSel")->has_new_values(pinIndex) || get_property("StartPathSel")->has_new_values(pinIndex))
	{
			path = get_property("StartPathSel")->get_property_enum(pinIndex);
			range =  get_property("StartRangeSel")->get_property_enum(pinIndex);
			Shadow(slot)->ConnectedPath(start_chan, PropertyToPath(pinIndex,path ,range));
	}


	// if( Shadow(slot)->getMeasurementMode(start_chan) == DelayMode)
	{
		if(get_property("StopFilterSel")->has_new_values(pinIndex))
			Shadow(slot)->SelectedFilter(stop_chan, PropertyToFilter(pinIndex,get_property("StopFilterSel")->get_property_enum(pinIndex)));

		if(get_property("StopRangeSel")->has_new_values(pinIndex) || get_property("StopPathSel")->has_new_values(pinIndex))
		{
			path = get_property("StopPathSel")->get_property_enum(pinIndex);
			range =  get_property("StopRangeSel")->get_property_enum(pinIndex);
			Shadow(slot)->ConnectedPath(stop_chan, PropertyToPath(pinIndex,path ,range));
		}
	}


	//	if( Shadow(slot)->getArmMode(start_chan) == ArmTriggerPath)
	{
		if(get_property("TrigFilterSel")->has_new_values(pinIndex))
			Shadow(slot)->SelectedFilter(stop_chan, PropertyToFilter(pinIndex,get_property("TrigFilterSel")->get_property_enum(pinIndex)));

		if(get_property("TrigRangeSel")->has_new_values(pinIndex) || get_property("TrigPathSel")->has_new_values(pinIndex))
		{
			path = get_property("TrigRangeSel")->get_property_enum(pinIndex);
			range =  get_property("TrigPathSel")->get_property_enum(pinIndex);
			Shadow(slot)->ConnectedPath(stop_chan, PropertyToPath(pinIndex, path, range));
		}

	}

}//set range and filter

//This function updates GDT with the driver values

void XQtmuInstrument::GetRangeAndFilter( int pinIndex, UINT slot, int start_chan, int stop_chan, int trig_chan)
{

#if 0
	printf("\t####  GetRangeAndFilter : slot %d pinIndex %d : start %d  stop %d  trig %d\n", 
			slot, pinIndex, start_chan, stop_chan, trig_chan );

	printf("\t\tstart chan %3d :: Filter %3d  :: ConnPath %3d  :: MeasMode %3d :: ArmMode %3d\n", start_chan,
				Shadow(slot)->SelectedFilter(start_chan), Shadow(slot)->ConnectedPath(start_chan), 
				Shadow(slot)->getMeasurementMode(start_chan), Shadow(slot)->getArmMode(start_chan) );
	printf("\t\tstop  chan %3d :: Filter %3d  :: ConnPath %3d  :: MeasMode %3d :: ArmMode %3d\n", stop_chan,
				Shadow(slot)->SelectedFilter(stop_chan), Shadow(slot)->ConnectedPath(stop_chan),
				Shadow(slot)->getMeasurementMode(stop_chan), Shadow(slot)->getArmMode(stop_chan) );
	printf("\t\ttrig  chan %3d :: Filter %3d  :: ConnPath %3d  :: MeasMode %3d :: ArmMode %3d\n", trig_chan,
				Shadow(slot)->SelectedFilter(trig_chan), Shadow(slot)->ConnectedPath(trig_chan),
				Shadow(slot)->getMeasurementMode(trig_chan), Shadow(slot)->getArmMode(trig_chan) );
#endif



	EVD_GDTProperty *propx = NULL;
	propx = get_property("StartFilterSel");
	if(propx)
		switch(Shadow(slot)->SelectedFilter(start_chan))
		{
			case Filter1MHz: 		  propx->change_property_enum(pinIndex, GDT_FILTER_1MHZ  ); break; 
			case Filter10MHz: 		propx->change_property_enum(pinIndex, GDT_FILTER_10MHZ ); break; 
			case Filter100KHz: 		propx->change_property_enum(pinIndex, GDT_FILTER_100KHZ); break; 
			default:             	propx->change_property_enum(pinIndex, GDT_BYPASS       ); break;
		}
	propx = get_property("StartPathSel");
	if(propx)
		switch(Shadow(slot)->ConnectedPath(start_chan))
		{
			case DirectPath: 		    propx->change_property_enum(pinIndex, GDT_DIRECT_PATH  ); break; 
			case IndirectPath: 		  propx->change_property_enum(pinIndex, GDT_INDIRECT_PATH); break; 
			case BufferedPath_25V:
			case BufferedPath_100V: propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH); break; 
			default:             	  propx->change_property_enum(pinIndex, GDT_BYPASS       ); break;
		}
	propx = get_property("StartRangeSel");
	if(propx)
		switch(Shadow(slot)->ConnectedPath(start_chan))
		{
			case BufferedPath_25V:	propx->change_property_enum(pinIndex, GDT_25V_BUFFERED_PATH); break; 
			case BufferedPath_100V: propx->change_property_enum(pinIndex, GDT_100V_BUFFERED_PATH); break; 
			default:             	  propx->change_property_enum(pinIndex, GDT_BYPASS       ); break;
		}
	switch(Shadow(slot)->ConnectedPath(start_chan))
	{
		case DirectPath:
		case IndirectPath:
		case BufferedPath_25V:
		case BufferedPath_100V: SetProperty_Boolean(pinIndex, "StartRelaySel", 1); break; 
		default:             	  SetProperty_Boolean(pinIndex, "StartRelaySel", 0); break;
	}


	propx = get_property("StopFilterSel");
	if(propx)
	{
		switch(Shadow(slot)->SelectedFilter(stop_chan))
		{
			case Filter1MHz: 		  propx->change_property_enum(pinIndex, GDT_FILTER_1MHZ  ); break; 
			case Filter10MHz: 		propx->change_property_enum(pinIndex, GDT_FILTER_10MHZ ); break; 
			case Filter100KHz: 		propx->change_property_enum(pinIndex, GDT_FILTER_100KHZ); break; 
			default:             	propx->change_property_enum(pinIndex, GDT_BYPASS       ); break;
		}
	}
	propx = get_property("StopPathSel");
	if(propx)
	{
		switch(Shadow(slot)->ConnectedPath(stop_chan))
		{
			case DirectPath: 		propx->change_property_enum(pinIndex, GDT_DIRECT_PATH  ); break; 
			case IndirectPath: 		propx->change_property_enum(pinIndex, GDT_INDIRECT_PATH); break; 
			case BufferedPath_25V:
			case BufferedPath_100V: propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH); break; 
			default:             	propx->change_property_enum(pinIndex, GDT_BYPASS       ); break;
		}
	}
	propx = get_property("StopRangeSel");
	if(propx)
	{
		switch(Shadow(slot)->ConnectedPath(stop_chan))
		{
			case BufferedPath_25V:	propx->change_property_enum(pinIndex, GDT_25V_BUFFERED_PATH); break; 
			case BufferedPath_100V: propx->change_property_enum(pinIndex, GDT_100V_BUFFERED_PATH); break; 
			default:             	propx->change_property_enum(pinIndex, GDT_BYPASS       ); break;
		}
	}

//trig
	switch ( Shadow(slot)->getArmMode(start_chan) )
	{
		case	ArmTriggerPath :
		{
			SetProperty_Boolean(pinIndex, "TriggerRelaySel", 1);
			break;
		}
		default :
		{
			SetProperty_Boolean(pinIndex, "TriggerRelaySel", 0);
			break;
		}
	}

	propx = get_property("TrigFilterSel");
	if(propx)
	{
		switch(Shadow(slot)->SelectedFilter(trig_chan))
		{
			case Filter1MHz: 		propx->change_property_enum(pinIndex, GDT_FILTER_1MHZ  ); break; 
			case Filter10MHz: 		propx->change_property_enum(pinIndex, GDT_FILTER_10MHZ ); break; 
			case Filter100KHz: 		propx->change_property_enum(pinIndex, GDT_FILTER_100KHZ); break; 
			default:             	propx->change_property_enum(pinIndex, GDT_BYPASS       ); break;
		}
	}
	propx = get_property("TrigPathSel");
	if(propx)

	{
		switch(Shadow(slot)->ConnectedPath(trig_chan))
		{
			case DirectPath: 		propx->change_property_enum(pinIndex, GDT_DIRECT_PATH  ); break; 
			case IndirectPath: 		propx->change_property_enum(pinIndex, GDT_INDIRECT_PATH); break; 
			case BufferedPath_25V:
			case BufferedPath_100V: propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH); break; 
			default:             	propx->change_property_enum(pinIndex, GDT_BYPASS       ); break;
		}
	}
	propx = get_property("TrigRangeSel");
	if(propx)

	{
		switch(Shadow(slot)->ConnectedPath(trig_chan))
		{
			case BufferedPath_25V:	propx->change_property_enum(pinIndex, GDT_25V_BUFFERED_PATH); break; 
			case BufferedPath_100V: propx->change_property_enum(pinIndex, GDT_100V_BUFFERED_PATH); break; 
			default:             	propx->change_property_enum(pinIndex, GDT_BYPASS       ); break;
		}
	}

}//GetRangeAndFilter



void 	XQtmuInstrument::GetTriggerSetting ( int pinIndex, UINT slot, UINT start_chan, UINT stop_chan, UINT trig_chan )
{

#if 0
	printf("\t#### GetTriggerSetting : slot %d trig_chan %d pinIndex %d\n", slot, trig_chan, pinIndex );

	printf("\t\tslot %d start_chan %3d :: ArmingMode %3d :: ArmingEdge %d ::  Voh/Vol %.3f / %.3f :: Voh/VolHyst %.3f / %.3f :: EventDelay %4d :: TimeDelay %.3f\n", 
			slot, start_chan, 
			Shadow(slot)->getArmMode(start_chan),
			Shadow(slot)->ArmParameters(start_chan)->ArmingParameters.ArmSelfParameters.ArmingEdge,
			Shadow(slot)->voh(start_chan),
			Shadow(slot)->vol(start_chan),
			Shadow(slot)->voh_hyst(start_chan),
			Shadow(slot)->vol_hyst(start_chan),
			Shadow(slot)->ArmParameters(start_chan)->EventDelay,
			Shadow(slot)->ArmParameters(start_chan)->TimeDelay );

	printf("\t\tslot %d stop_chan  %3d :: ArmingMode %3d :: ArmingEdge %d ::  Voh/Vol %.3f / %.3f :: Voh/VolHyst %.3f / %.3f :: EventDelay %4d :: TimeDelay %.3f\n", 
			slot, stop_chan, 
			Shadow(slot)->getArmMode(stop_chan),
			Shadow(slot)->ArmParameters(stop_chan)->ArmingParameters.ArmSelfParameters.ArmingEdge,
			Shadow(slot)->voh(stop_chan),
			Shadow(slot)->vol(stop_chan),
			Shadow(slot)->voh_hyst(stop_chan),
			Shadow(slot)->vol_hyst(stop_chan),
			Shadow(slot)->ArmParameters(stop_chan)->EventDelay,
			Shadow(slot)->ArmParameters(stop_chan)->TimeDelay );

	printf("\t\tslot %d trig_chan  %3d :: ArmingMode %3d :: ArmingEdge %d ::  VTrig %.3f :: TrigHyst %.3f :: EventDelay %4d :: TimeDelay %.3f\n", 
			slot, trig_chan, 
			Shadow(slot)->getArmMode(trig_chan),
			Shadow(slot)->ArmParameters(trig_chan)->ArmingParameters.ArmSelfParameters.ArmingEdge,
			Shadow(slot)->vtrig(trig_chan),
			Shadow(slot)->trig_hyst(trig_chan),
			Shadow(slot)->ArmParameters(trig_chan)->EventDelay,
			Shadow(slot)->ArmParameters(trig_chan)->TimeDelay );

#endif

	EVD_GDTProperty *propx = NULL;
	propx = get_property("ArmMode");
	//eQtmuArmingMode			   arm_mode = Shadow(slot)->getArmMode(start_chan);
	if(propx)
	{
		SetProperty_Integer(pinIndex, "numEventSkip", Shadow(slot)->ArmParameters(start_chan)->EventDelay);
		SetProperty_Float  (pinIndex, "numTimeDelay", Shadow(slot)->ArmParameters(start_chan)->TimeDelay, U_s );

		switch(Shadow(slot)->getArmMode(start_chan))
		{
			case ArmSelf:     	
			  propx->change_property_enum(pinIndex, GDT_ARM_ON_START );   
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", Shadow(slot)->ArmParameters(trig_chan)->ArmingParameters.ArmSelfParameters.ArmingEdge);
			case ArmStartPath: 	 
				propx->change_property_enum(pinIndex, GDT_ARM_ON_START ); 
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", Shadow(slot)->ArmParameters(trig_chan)->ArmingParameters.ArmStartParameters.ArmingEdge);
			break;
			case ArmStopPath:    
				propx->change_property_enum(pinIndex, GDT_ARM_ON_STOP ); 
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", Shadow(slot)->ArmParameters(trig_chan)->ArmingParameters.ArmStopParameters.ArmingEdge);
			break;
			case ArmTriggerPath:
        propx->change_property_enum(pinIndex, GDT_ON_DIRECT_TRIGGER );  
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", Shadow(slot)->ArmParameters(trig_chan)->ArmingParameters.ArmTriggerParameters.ArmingEdge);

				if(OLD_DEBUG)fprintf( stderr, "VTrig= %f \n", Shadow(slot)->vtrig(trig_chan) );  //SPR 161389
				SetProperty_Double	(pinIndex, 	"VTrig", 	   Shadow(slot)->vtrig(trig_chan), U_V );
				if(OLD_DEBUG)fprintf( stderr, "VHyst= %7.3f \n", Shadow(slot)->trig_hyst(trig_chan) );
				SetProperty_Double	(pinIndex,  "TrigVHyst",   Shadow(slot)->trig_hyst(trig_chan), U_V );

			break;
			case ArmSyncBus: 
        propx->change_property_enum(pinIndex, GDT_ARM_ON_SYNC); 
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", Shadow(slot)->ArmParameters(trig_chan)->ArmingParameters.ArmSyncBusParameters.ArmingEdge);
			break;
			case ArmImmediate:    
 					propx->change_property_enum(pinIndex, GDT_ARM_IMMEDIATELY );
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", EdgeNotSelected);
			break;
		   default:      
 				propx->change_property_enum(pinIndex, GDT_BYPASS);         
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", EdgeNotSelected);
		   break;

		}
	}
}




void XQtmuInstrument::SetTriggerSetting ( int pinIndex, UINT slot, UINT start_chan, UINT stop_chan, UINT trig_chan )
{
	if(OLD_DEBUG) printf("\t####  SetTriggerSetting : slot %d pinIndex %d start %d  stop %d  trig %d\n", slot, pinIndex, start_chan, stop_chan, trig_chan  );

//if (Shadow(slot)->vtrig(pin) < Shadow(slot)->MaxVoltage(pin) && Shadow(slot)->vtrig(pin) < Shadow(slot)->MinVoltage(pin))

	EVD_GDTProperty *propx = NULL;
	propx = get_property("ArmMode");
	eQtmuArmingMode arm_mode = Shadow(slot)->getArmMode(trig_chan);
	if(propx)
    {
		if(OLD_DEBUG) printf( "    Arm Mode = %d <%d>\n", arm_mode, trig_chan );
		if(get_property("ArmMode")-> has_new_values(pinIndex))
		{
			Shadow(slot)->setArmMode(trig_chan, PropertyToArmMode(pinIndex, get_property("ArmMode")->get_property_enum(pinIndex) ) );
			arm_mode = Shadow(slot)->getArmMode(trig_chan);
			if(OLD_DEBUG) printf( "       ####### Arm Mode now = %d <%d>\n", arm_mode, trig_chan );
		}

		SetProperty_Integer(pinIndex, "numEventSkip", Shadow(slot)->ArmParameters(trig_chan)->EventDelay);
		SetProperty_Float  (pinIndex, "numTimeDelay", Shadow(slot)->ArmParameters(trig_chan)->TimeDelay, U_s );

		switch(Shadow(slot)->getArmMode(trig_chan))
		{
			case ArmSelf:
				propx->change_property_enum(pinIndex, GDT_ARM_ON_START);
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", Shadow(slot)->ArmParameters(trig_chan)->ArmingParameters.ArmSelfParameters.ArmingEdge);
			break;
			case ArmStartPath:
				propx->change_property_enum(pinIndex, GDT_ARM_ON_START);
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", Shadow(slot)->ArmParameters(trig_chan)->ArmingParameters.ArmStartParameters.ArmingEdge);
			break;
			case ArmStopPath:
				propx->change_property_enum(pinIndex, GDT_ARM_ON_STOP);
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", Shadow(slot)->ArmParameters(trig_chan)->ArmingParameters.ArmStopParameters.ArmingEdge);
			break;
			case ArmTriggerPath: 
				propx->change_property_enum(pinIndex, GDT_ON_DIRECT_TRIGGER);
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", Shadow(slot)->ArmParameters(trig_chan)->ArmingParameters.ArmTriggerParameters.ArmingEdge);
				//Shadow(slot)->vtrig(pin)
				if(OLD_DEBUG)fprintf( stderr, "VTrig= %f \n", Shadow(slot)->vtrig(trig_chan) ); //SPR 161389
				SetProperty_Double(pinIndex, "VTrig", Shadow(slot)->vtrig(trig_chan), U_V );
				if(OLD_DEBUG)fprintf( stderr, "VHyst= %7.3f \n", Shadow(slot)->trig_hyst(trig_chan) );
				SetProperty_Double(pinIndex, "TrigVHyst", Shadow(slot)->trig_hyst(trig_chan), U_V );
			break;
			case ArmSyncBus:
				propx->change_property_enum(pinIndex, GDT_ARM_ON_SYNC);
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", Shadow(slot)->ArmParameters(trig_chan)->ArmingParameters.ArmSyncBusParameters.ArmingEdge);
			break;
			case ArmImmediate:
				propx->change_property_enum(pinIndex, GDT_ARM_IMMEDIATELY );
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", EdgeNotSelected);
			break;
			default:
				propx->change_property_enum(pinIndex, GDT_BYPASS);
				SetProperty_SlopeSel(pinIndex, "TrigSlopeSel", EdgeNotSelected);
			break;
		}
	}
}

//This function takes the new measurement settings from the driver shadow and updates the GDT  

void 	XQtmuInstrument::GetMeasurementSetting ( int pinIndex, UINT slot, UINT start_chan, UINT stop_chan, UINT trig_chan )
{

#if 0
	printf("\t####  GetMeasurementSetting : slot %d pinIndex %d start %d  stop %d  trig %d\n", slot, pinIndex, start_chan, stop_chan, trig_chan  );

	chan = start_chan;
	printf("\t\tslot %d start chan %3d :: MeasMode %3d :: Samples %5d ::  StartEdge %d :: StopEdge %d :: StartThresh %d :: StopThresh %d :: RefChan %4d\n", 
			slot, start_chan, Shadow(slot)->getMeasurementMode(start_chan),
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->Samples,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StartEdge,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StopEdge,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StartThreshold,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StopThreshold,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->ReferenceChannel );

	chan = stop_chan;
	printf("\t\tslot %d stop  chan %3d :: MeasMode %3d :: Samples %5d ::  StartEdge %d :: StopEdge %d :: StartThresh %d :: StopThresh %d :: RefChan %4d\n", 
			slot, start_chan, Shadow(slot)->getMeasurementMode(start_chan),
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->Samples,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StartEdge,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StopEdge,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StartThreshold,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StopThreshold,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->ReferenceChannel );

	chan = trig_chan;
	printf("\t\tslot %d trig  chan %3d :: MeasMode %3d :: Samples %5d ::  StartEdge %d :: StopEdge %d :: StartThresh %d :: StopThresh %d :: RefChan %4d\n", 
			slot, start_chan, Shadow(slot)->getMeasurementMode(chan),
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->Samples,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StartEdge,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StopEdge,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StartThreshold,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StopThreshold,
			Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->ReferenceChannel );

#endif

	EVD_GDTProperty *propx = NULL;
	propx = get_property("MeasureFunction");
	if(propx)
		switch(Shadow(slot)->getMeasurementMode(start_chan))
		{
			case FrequencyMode:  propx->change_property_enum(pinIndex, GDT_MEASURE_FREQUENCY  );  break;
			case PeriodMode:     propx->change_property_enum(pinIndex, GDT_MEASURE_PERIOD     );  break;
			case PulseWidthMode: propx->change_property_enum(pinIndex, GDT_MEASURE_PULSEWIDTH );  break;
			case DelayMode:      propx->change_property_enum(pinIndex, GDT_MEASURE_DELAY      );  break;
			case RiseMode:   	 propx->change_property_enum(pinIndex, GDT_MEASURE_RISETIME   );  break;
			case FallMode:   	 propx->change_property_enum(pinIndex, GDT_MEASURE_FALLTIME   );  break;
			case TEDMode :  	 propx->change_property_enum(pinIndex, GDT_MEASURE_DIGITIZE   );  break;
			case DutyCycleMode:  propx->change_property_enum(pinIndex, GDT_MEASURE_DUTYCYCLE  );  break;
			default:             propx->change_property_enum(pinIndex, GDT_BYPASS             );  break;
		}

 	switch(Shadow(slot)->getMeasurementMode(start_chan))
	{
	case PulseWidthMode:
		SetProperty_Integer		(pinIndex, 				"numSamples",      Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(start_chan)->Samples);
		SetProperty_SlopeSel	(pinIndex, 				"StartSlopeSel",   Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(start_chan)->StartEdge);
		SetProperty_CmpSel	  (pinIndex, 				"StartPathSelCmp", Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(start_chan)->StartThreshold);

	  SetProperty_Threshold	(pinIndex, slot, start_chan, 	"VStart", 		  Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(start_chan)->StartThreshold);
	  SetProperty_Hyst		   (pinIndex, slot, start_chan, "StartVHyst",   Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(start_chan)->StartThreshold);

	  SetProperty_Threshold	(pinIndex, slot, stop_chan, 	"VStop",  		  Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(stop_chan)->StopThreshold);
	  SetProperty_Hyst		  (pinIndex, slot, stop_chan, 	"StopVHyst",   	Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(stop_chan)->StopThreshold);

		//Default unused parameters
		SetProperty_BoolEnum	(pinIndex, 				"MuxMode" , 	false);
		SetProperty_Integer		(pinIndex, 				"numEvents",    1);
		propx = get_property("digitizeAbsRel");
    SetProperty_Boolean   (pinIndex,        "StopRelaySel" ,   0);
    SetProperty_Boolean   (pinIndex,        "StartRelaySel" ,   1);

		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );		
	  break;

	case DelayMode:
		SetProperty_Integer		(pinIndex, 				"numSamples",      Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->Samples);
		SetProperty_SlopeSel	(pinIndex, 				"StartSlopeSel",   Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StartEdge);
		SetProperty_SlopeSel	(pinIndex, 				"StopSlopeSel",    Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StopEdge);
		SetProperty_CmpSel	  (pinIndex, 				"StartPathSelCmp", Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StartThreshold);
		SetProperty_CmpSel	  (pinIndex, 				"StopPathSelCmp",  Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StopThreshold);
	  SetProperty_Boolean   (pinIndex,        "StopRelaySel" ,   1);
	  SetProperty_Boolean   (pinIndex,        "StartRelaySel" ,   1);

	  SetProperty_Threshold	(pinIndex, slot, start_chan, 	"VStart", 		  Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StartThreshold);
	  SetProperty_Hyst		   (pinIndex, slot, start_chan, "StartVHyst",   Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(start_chan)->StartThreshold);

	  SetProperty_Threshold	(pinIndex, slot, stop_chan, 	"VStop",  		  Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(stop_chan)->StopThreshold);
	  SetProperty_Hyst		  (pinIndex, slot, stop_chan, 	"StopVHyst",   	Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(stop_chan)->StopThreshold);


		//Default unused parameters
		SetProperty_BoolEnum	(pinIndex, 				"MuxMode" , 	false);
		SetProperty_Integer		(pinIndex, 				"numEvents",    1);
		propx = get_property("digitizeAbsRel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
	  break;

	case RiseMode:
		SetProperty_Integer		(pinIndex, 				"numSamples",    Shadow(slot)->MeasurementParameters<QtmuRiseParameters>(start_chan)->Samples);
		SetProperty_SlopeSel	(pinIndex, 				"StartSlopeSel", RisingEdge);
    SetProperty_Boolean   (pinIndex,        "StopRelaySel" ,   0);
    SetProperty_Boolean   (pinIndex,        "StartRelaySel" ,   1);

	  SetProperty_Threshold	(pinIndex, slot, start_chan, 	"VStart", 		  Vol);
	  SetProperty_Hyst		   (pinIndex, slot, start_chan, "StartVHyst",   Vol);

		//Default unused parameters
		SetProperty_BoolEnum	(pinIndex, 				"MuxMode" , 	false);
		SetProperty_Integer		(pinIndex, 				"numEvents",    1);
		propx = get_property("StopSlopeSel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
		propx = get_property("digitizeAbsRel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
		propx = get_property("StopPathSelCmp");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
		propx = get_property("StartPathSelCmp");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_CMP_LOW );
		break;

	case FallMode:
		SetProperty_Integer		(pinIndex, 				"numSamples",    Shadow(slot)->MeasurementParameters<QtmuFallParameters>(start_chan)->Samples);
		SetProperty_SlopeSel	(pinIndex, 				"StartSlopeSel", FallingEdge);
    SetProperty_Boolean   (pinIndex,        "StopRelaySel" ,   0);
    SetProperty_Boolean   (pinIndex,        "StartRelaySel" ,   1);
	  SetProperty_Threshold	(pinIndex, slot, start_chan, 	"VStart", 		  Voh);
	  SetProperty_Hyst		   (pinIndex, slot, start_chan, "StartVHyst",   Voh);

		//Default unused parameters
		SetProperty_BoolEnum	(pinIndex, 				"MuxMode" , 	false);
		SetProperty_Integer		(pinIndex, 				"numEvents",    1);
		propx = get_property("StopSlopeSel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );	
		propx = get_property("digitizeAbsRel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
		propx = get_property("StopPathSelCmp");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
		propx = get_property("StartPathSelCmp");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_CMP_HIGH );
		break;

	case PeriodMode:
		SetProperty_Integer		(pinIndex, 				"numSamples",   Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(start_chan)->Samples);
		SetProperty_SlopeSel	(pinIndex, 				"StartSlopeSel",Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(start_chan)->StartEdge);
    SetProperty_CmpSel	  (pinIndex, 				"StartPathSelCmp", Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(start_chan)->StartThreshold);

		SetProperty_Integer		(pinIndex, 				"numEvents",    Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(start_chan)->EventsPerSample);
		SetProperty_BoolEnum	(pinIndex,				"MuxMode" , 	Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(start_chan)->MuxMode);
    SetProperty_Boolean   (pinIndex,        "StopRelaySel" ,   0);
    SetProperty_Boolean   (pinIndex,        "StartRelaySel" ,   1);

	  SetProperty_Threshold	(pinIndex, slot, start_chan, 	"VStart", 		  Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(start_chan)->StartThreshold);
	  SetProperty_Hyst		   (pinIndex, slot, start_chan, "StartVHyst",   Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(start_chan)->StartThreshold);


		//Default unused parameters
		SetProperty_Integer		(pinIndex, 				"numSamples",   1);
		propx = get_property("StopSlopeSel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );	
		propx = get_property("digitizeAbsRel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
		propx = get_property("StopPathSelCmp");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );

	  break;

	case DutyCycleMode:
		SetProperty_Integer		(pinIndex, 				"numSamples",   Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(start_chan)->Samples);
		SetProperty_SlopeSel	(pinIndex, 				"StartSlopeSel",Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(start_chan)->StartEdge);
    SetProperty_CmpSel	  (pinIndex, 				"StartPathSelCmp", Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(start_chan)->StartThreshold);

		SetProperty_Integer		(pinIndex, 				"numEvents",    Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(start_chan)->EventsPerSample);
		SetProperty_BoolEnum	(pinIndex, 				"MuxMode" , 	Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(start_chan)->MuxMode);
    SetProperty_Boolean   (pinIndex,        "StopRelaySel" ,   0);
    SetProperty_Boolean   (pinIndex,        "StartRelaySel" ,   1);

	  SetProperty_Threshold	(pinIndex, slot, start_chan, 	"VStart", 		  Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(start_chan)->StartThreshold);
	  SetProperty_Hyst		   (pinIndex, slot, start_chan, "StartVHyst",   Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(start_chan)->StartThreshold);

		//Default unused parameters
		SetProperty_Integer		(pinIndex, 				"numSamples",   1);
		propx = get_property("StopSlopeSel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );	
		propx = get_property("digitizeAbsRel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
		propx = get_property("StopPathSelCmp");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
	  break;

	case TEDMode:
		SetProperty_SlopeSel	(pinIndex, 				"StartSlopeSel",   Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(start_chan)->StartEdge);
    SetProperty_CmpSel	  (pinIndex, 				"StartPathSelCmp", Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(start_chan)->Threshold);
		SetProperty_Integer		(pinIndex, 				"numEvents",       Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(start_chan)->Events);
		SetProperty_BoolEnum	(pinIndex, 				"MuxMode" , 	     Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(start_chan)->MuxMode);
    SetProperty_Boolean   (pinIndex,        "StopRelaySel" ,   0);
    SetProperty_Boolean   (pinIndex,        "StartRelaySel" ,   1);
		propx = get_property("digitizeAbsRel");

	  SetProperty_Threshold	(pinIndex, slot, start_chan, 	"VStart", 		  Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(start_chan)->Threshold);
	  SetProperty_Hyst		   (pinIndex, slot, start_chan, "StartVHyst",   Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(start_chan)->Threshold);


		if(propx)
			if( TimeRelative ==  Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(start_chan)->TimeFormat)
				propx->change_property_enum(pinIndex, GDT_RELATIVE );
			else
				propx->change_property_enum(pinIndex, GDT_ABSOLUTE );

		//Default unused parameters
		SetProperty_Integer		(pinIndex, 				"numSamples",    1);
		propx = get_property("StopSlopeSel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );	
		propx = get_property("StopPathSelCmp");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );	
		propx = get_property("StopPathSelCmp");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
		propx = get_property("StartPathSelCmp");


	  break;
	default://frequency
		SetProperty_Integer		(pinIndex, 				"numSamples",	Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(start_chan)->Samples);
		SetProperty_SlopeSel	(pinIndex, 				"StartSlopeSel",Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(start_chan)->StartEdge);
		SetProperty_Integer		(pinIndex, 				"numEvents",    Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(start_chan)->EventsPerSample);
		SetProperty_BoolEnum	(pinIndex, 				"MuxMode" , 	Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(start_chan)->MuxMode);
    SetProperty_CmpSel	  (pinIndex, 				"StartPathSelCmp", Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(start_chan)->StartThreshold);
    SetProperty_Boolean   (pinIndex,        "StopRelaySel" ,   0);
    SetProperty_Boolean   (pinIndex,        "StartRelaySel" ,   1);

	  SetProperty_Threshold	(pinIndex, slot, start_chan, 	"VStart", 		  Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(start_chan)->StartThreshold);
	  SetProperty_Hyst		   (pinIndex, slot, start_chan, "StartVHyst",   Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(start_chan)->StartThreshold);

		//Default unused parameters
		SetProperty_Integer		(pinIndex, 				"numSamples",   1);
		propx = get_property("StopSlopeSel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );		
		propx = get_property("digitizeAbsRel");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
		propx = get_property("MeasureFunction");
		if(propx)	
			propx->change_property_enum(pinIndex, GDT_MEASURE_FREQUENCY  );
		propx = get_property("StopPathSelCmp");
		if(propx)
			propx->change_property_enum(pinIndex, GDT_BYPASS );
	  break;

	}

}//GetMeasurementSetting



//This function takes the new measurement settings from the GDT and updates the driver shadow

void 	XQtmuInstrument::SetMeasurementSetting ( int pinIndex, UINT slot, UINT start_chan, UINT stop_chan, UINT trig_chan )

{
	if(OLD_DEBUG) printf("\t####  SetMeasurementSetting : slot %d pinIndex %d start %d  stop %d  trig %d\n", slot, pinIndex, start_chan, stop_chan, trig_chan  );

	UINT	chan = start_chan;
	if(get_property("MeasureFunction")-> has_new_values(pinIndex))
	{
		Shadow(slot)->MeasurementMode(chan, PropertyToMeasurementType(pinIndex));
	}

  QtmuPulseWidthParameters 	pulse_width_parameters {};
  QtmuFrequencyParameters 	frequency_parameters {};
  QtmuDutyCycleParameters 	duty_cycle_parameters {};
  QtmuDelayParameters 		delay_parameters {};
  QtmuTEDParameters 		TED_parameters {};
  QtmuRiseParameters 		rise_mode_parameters {};
  QtmuFallParameters 		fall_mode_parameters {};
  QtmuPeriodParameters 		period_parameters {};

  switch(PropertyToMeasurementType(pinIndex)){

  case PulseWidthMode:
	  //pulse_width_parameters = Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(chan)->;
	  if(get_property("numSamples")-> has_new_values(pinIndex))
		  pulse_width_parameters.Samples = GetProperty_Integer(pinIndex, "numSamples" );
	  else
		  pulse_width_parameters.Samples = Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(chan)->Samples;
	  if(get_property("StartSlopeSel")-> has_new_values(pinIndex))
		  pulse_width_parameters.StartEdge = PropertyToSlope(pinIndex, get_property("StartSlopeSel" )->get_property_enum(pinIndex));
	  else
		  pulse_width_parameters.StartEdge = Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(chan)->StartEdge;

 // These are weird because StartThreshold is vol or voh then from that we need to get the value from GetInputState
	  if(get_property("VStart")-> has_new_values(pinIndex))
	      if( Vol == pulse_width_parameters.StartThreshold)
			Shadow(slot)->vol(chan,GetProperty_Double(pinIndex,"VStart" ) );
		  else
			Shadow(slot)->voh(chan,GetProperty_Double(pinIndex,"VStart" ) );
	  else 
		  pulse_width_parameters.StartThreshold = Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(chan)->StartThreshold;

	  if(get_property("VStop")-> has_new_values(pinIndex))
 	      if( Vol == pulse_width_parameters.StopThreshold)
			Shadow(slot)->vol(chan,GetProperty_Double(pinIndex,"VStop" ) );
		  else
  			Shadow(slot)->voh(chan,GetProperty_Double(pinIndex,"VStop" ) ); 
	  else
		 pulse_width_parameters.StopThreshold = Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(chan)->StopThreshold;

	  if(get_property("StartVHyst")-> has_new_values(pinIndex))
		  if( Vol == pulse_width_parameters.StartThreshold)
			Shadow(slot)->vol_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );
		  else
			Shadow(slot)->voh_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );
	  else 
		  pulse_width_parameters.StartThreshold = Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(chan)->StartThreshold;

	  if(get_property("StopVHyst")-> has_new_values(pinIndex))
		  if( Vol == pulse_width_parameters.StopThreshold)
			Shadow(slot)->vol_hyst(chan,GetProperty_Double(pinIndex,"StopVHyst" ) );
		  else
			Shadow(slot)->voh_hyst(chan,GetProperty_Double(pinIndex,"StopVHyst" ) ); 
	  else
		 pulse_width_parameters.StopThreshold = Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(chan)->StopThreshold;



	  Shadow(slot)->MeasurementParameters<QtmuPulseWidthParameters>(chan, &pulse_width_parameters);
	  break;
  case DelayMode:
	  //delay_parameters = Shadow(slot)->MeasurementParametersQtmu<DelayParameters>(chan);
	  if(get_property("numSamples")-> has_new_values(pinIndex))
		  delay_parameters.Samples = GetProperty_Integer(pinIndex, "numSamples" );
	  else
		  delay_parameters.Samples = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(chan)->Samples;

	  if(get_property("StartSlopeSel")-> has_new_values(pinIndex))
		  delay_parameters.StartEdge = PropertyToSlope(pinIndex, get_property("StartSlopeSel" )->get_property_enum(pinIndex));
	  else
		  delay_parameters.StartEdge = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(chan)->StartEdge;

	  if(get_property("StopSlopeSel")-> has_new_values(pinIndex))
		  delay_parameters.StopEdge = PropertyToSlope(pinIndex, get_property("StopSlopeSel" )->get_property_enum(pinIndex));
	  else
		  delay_parameters.StopEdge = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(chan)->StopEdge;

 // These are weird because StartThreshold is vol or voh then from that we need to get the value from GetInputState
	  if(get_property("VStart")-> has_new_values(pinIndex))
	      if( Vol == delay_parameters.StartThreshold)
			Shadow(slot)->vol(chan,GetProperty_Double(pinIndex,"VStart" ) );
		  else
			Shadow(slot)->voh(chan,GetProperty_Double(pinIndex,"VStart" ) );
	  else 
		  delay_parameters.StartThreshold = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(chan)->StartThreshold;

	  if(get_property("VStop")-> has_new_values(pinIndex))
 	      if( Vol == delay_parameters.StopThreshold)
			Shadow(slot)->vol(chan,GetProperty_Double(pinIndex,"VStop" ) );
		  else
  			Shadow(slot)->voh(chan,GetProperty_Double(pinIndex,"VStop" ) ); 
	  else
		 delay_parameters.StopThreshold = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(chan)->StopThreshold;


	  if(get_property("StartVHyst")-> has_new_values(pinIndex))
		  if( Vol == delay_parameters.StartThreshold)
			Shadow(slot)->vol_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );
		  else
			Shadow(slot)->voh_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );
	  else 
		  delay_parameters.StartThreshold = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(chan)->StartThreshold;

	  if(get_property("StopVHyst")-> has_new_values(pinIndex))
		  if( Vol == delay_parameters.StopThreshold)
			Shadow(slot)->vol_hyst(chan,GetProperty_Double(pinIndex,"StopVHyst" ) );
		  else
			Shadow(slot)->voh_hyst(chan,GetProperty_Double(pinIndex,"StopVHyst" ) ); 
	  else
		 delay_parameters.StopThreshold = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(chan)->StopThreshold;

	  delay_parameters.ReferenceChannel = Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(chan)->ReferenceChannel;


	  Shadow(slot)->MeasurementParameters<QtmuDelayParameters>(chan, &delay_parameters);
	  break;
  case RiseMode:
	  //rise_mode_parameters = Shadow(slot)->MeasurementParameters<QtmuRiseParameters>(chan);
	  if(get_property("numSamples")-> has_new_values(pinIndex))
		  rise_mode_parameters.Samples = GetProperty_Integer(pinIndex, "numSamples" );
	  else
		  rise_mode_parameters.Samples = Shadow(slot)->MeasurementParameters<QtmuRiseParameters>(chan)->Samples;

	  if(get_property("VStart")-> has_new_values(pinIndex))
			Shadow(slot)->vol(chan,GetProperty_Double(pinIndex,"VStart" ) );

	  if(get_property("StartVHyst")-> has_new_values(pinIndex))
			Shadow(slot)->vol_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );

	  if(get_property("VStop")-> has_new_values(pinIndex))
			Shadow(slot)->voh(chan,GetProperty_Double(pinIndex,"VStop" ) );

	  if(get_property("StopVHyst")-> has_new_values(pinIndex))
			Shadow(slot)->voh_hyst(chan,GetProperty_Double(pinIndex,"StopVHyst" ) );



	  Shadow(slot)->MeasurementParameters<QtmuRiseParameters>(chan, &rise_mode_parameters);
	  break;
  case FallMode:
	  //fall_mode_parameters = Shadow(slot)->MeasurementParameters<QtmuFallParameters>(chan);
	  if(get_property("numSamples")-> has_new_values(pinIndex))
		  fall_mode_parameters.Samples = GetProperty_Integer(pinIndex, "numSamples" );
	  else
		  fall_mode_parameters.Samples = Shadow(slot)->MeasurementParameters<QtmuFallParameters>(chan)->Samples;

	  if(get_property("VStop")-> has_new_values(pinIndex))
			Shadow(slot)->vol(chan,GetProperty_Double(pinIndex,"VStop" ) );

	  if(get_property("StopVHyst")-> has_new_values(pinIndex))
			Shadow(slot)->vol_hyst(chan,GetProperty_Double(pinIndex,"StopVHyst" ) );

	  if(get_property("VStart")-> has_new_values(pinIndex))
			Shadow(slot)->voh(chan,GetProperty_Double(pinIndex,"VStart" ) );

	  if(get_property("StartVHyst")-> has_new_values(pinIndex))
			Shadow(slot)->voh_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );

	  Shadow(slot)->MeasurementParameters<QtmuFallParameters>(chan, &fall_mode_parameters);
	  break;
  case FrequencyMode:
	  //frequency_parameters = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(chan);

	  //Autoretrigger (num samples) is not valid for Frequency but the structure has it
	  frequency_parameters.Samples = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(chan)->Samples;

	  if(get_property("StartSlopeSel")-> has_new_values(pinIndex))
		  frequency_parameters.StartEdge = PropertyToSlope(pinIndex, get_property("StartSlopeSel")->get_property_enum(pinIndex));
	  else
		  frequency_parameters.StartEdge = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(chan)->StartEdge;

	  // These are weird because StartThreshold is vol or voh then from that we need to get the value from GetInputState
	  if(get_property("VStart")-> has_new_values(pinIndex))
		  if( Vol == frequency_parameters.StartThreshold)
			Shadow(slot)->vol(chan,GetProperty_Double(pinIndex,"VStart" ) );
		  else
			Shadow(slot)->voh(chan,GetProperty_Double(pinIndex,"VStart" ) );


	  if(get_property("StartVHyst")-> has_new_values(pinIndex))
		  if( Vol == frequency_parameters.StartThreshold)
			Shadow(slot)->vol_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );
		  else
			Shadow(slot)->voh_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );


	  if(get_property("MuxMode")-> has_new_values(pinIndex))	  
		  frequency_parameters.MuxMode =  PropertyToBoolean(pinIndex, get_property("MuxMode")->get_property_enum(pinIndex));	  
	  else
		  frequency_parameters.MuxMode = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(chan)->MuxMode;

	  if(get_property("numEvents")-> has_new_values(pinIndex))	  
		  frequency_parameters.EventsPerSample = GetProperty_Integer(pinIndex, "numEvents");	  
	  else
		  frequency_parameters.EventsPerSample = Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(chan)->EventsPerSample;

	  Shadow(slot)->MeasurementParameters<QtmuFrequencyParameters>(chan, &frequency_parameters);
	  break;
  case PeriodMode:
	  //period_parameters = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(chan);
	  //Autoretrigger (num samples) is not valid for Period but the structure has it
	  period_parameters.Samples = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(chan)->Samples;

	  if(get_property("StartSlopeSel")-> has_new_values(pinIndex))
		  period_parameters.StartEdge = PropertyToSlope(pinIndex, get_property("StartSlopeSel" )->get_property_enum(pinIndex));
	  else
		  period_parameters.StartEdge = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(chan)->StartEdge;

 // These are weird because StartThreshold is vol or voh then from that we need to get the value from GetInputState
	  if(get_property("VStart")-> has_new_values(pinIndex))
		  if( Vol == period_parameters.StartThreshold)
			Shadow(slot)->vol(chan,GetProperty_Double(pinIndex,"VStart" ) );
		  else
			Shadow(slot)->voh(chan,GetProperty_Double(pinIndex,"VStart" ) );


	  if(get_property("StartVHyst")-> has_new_values(pinIndex))
		  if( Vol == period_parameters.StartThreshold)
			Shadow(slot)->vol_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );
		  else
			Shadow(slot)->voh_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );

	  if(get_property("MuxMode")-> has_new_values(pinIndex))	  
		  period_parameters.MuxMode =  PropertyToBoolean(pinIndex, get_property("MuxMode")->get_property_enum(pinIndex));  
	  else
		  period_parameters.MuxMode = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(chan)->MuxMode;

	  if(get_property("numEvents")-> has_new_values(pinIndex))	  
		  period_parameters.EventsPerSample = GetProperty_Integer(pinIndex, "numEvents");	  
	  else
		  period_parameters.EventsPerSample = Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(chan)->EventsPerSample;


	  Shadow(slot)->MeasurementParameters<QtmuPeriodParameters>(chan, &period_parameters);
	  break;
  case DutyCycleMode:
	  //duty_cycle_parameters = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(chan);
	  //Autoretrigger (num samples) is not valid for Period but the structure has it
	  duty_cycle_parameters.Samples = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(chan)->Samples;

	  if(get_property("StartSlopeSel")-> has_new_values(pinIndex))
		  duty_cycle_parameters.StartEdge = PropertyToSlope(pinIndex, get_property("StartSlopeSel" )->get_property_enum(pinIndex));
	  else
		  duty_cycle_parameters.StartEdge = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(chan)->StartEdge;

 // These are weird because StartThreshold is vol or voh then from that we need to get the value from GetInputState
	  if(get_property("VStart")-> has_new_values(pinIndex))
		  if( Vol == duty_cycle_parameters.StartThreshold)
			Shadow(slot)->vol(chan,GetProperty_Double(pinIndex,"VStart" ) );
		  else
			Shadow(slot)->voh(chan,GetProperty_Double(pinIndex,"VStart" ) );

	  if(get_property("StartVHyst")-> has_new_values(pinIndex))
		  if( Vol == duty_cycle_parameters.StartThreshold)
			Shadow(slot)->vol_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );
		  else
			Shadow(slot)->voh_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );

	  if(get_property("MuxMode")-> has_new_values(pinIndex))	  
		  duty_cycle_parameters.MuxMode =  PropertyToBoolean(pinIndex, get_property("MuxMode")->get_property_enum(pinIndex));  
	  else
		  duty_cycle_parameters.MuxMode = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(chan)->MuxMode;

	  if(get_property("numEvents")-> has_new_values(pinIndex))	  
		  duty_cycle_parameters.EventsPerSample = GetProperty_Integer(pinIndex, "numEvents");	  
	  else
		  duty_cycle_parameters.EventsPerSample = Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(chan)->EventsPerSample;

	  Shadow(slot)->MeasurementParameters<QtmuDutyCycleParameters>(chan, &duty_cycle_parameters);
	  break;
  case TEDMode:
	  //TED_parameters = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(chan);

	  if(get_property("StartSlopeSel")-> has_new_values(pinIndex))
		  TED_parameters.StartEdge = PropertyToSlope(pinIndex, get_property("StartSlopeSel" )->get_property_enum(pinIndex));
	  else
		  TED_parameters.StartEdge = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(chan)->StartEdge;


 // These are weird because StartThreshold is vol or voh then from that we need to get the value from GetInputState
	  if(get_property("VStart")-> has_new_values(pinIndex))
		  if( Vol == TED_parameters.Threshold)
			Shadow(slot)->vol(chan,GetProperty_Double(pinIndex,"VStart" ) );
		  else
			Shadow(slot)->voh(chan,GetProperty_Double(pinIndex,"VStart" ) );

	  if(get_property("StartVHyst")-> has_new_values(pinIndex))
		  if( Vol == TED_parameters.Threshold)
			Shadow(slot)->vol_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );
		  else
			Shadow(slot)->voh_hyst(chan,GetProperty_Double(pinIndex,"StartVHyst" ) );


	  if(get_property("MuxMode")-> has_new_values(pinIndex))	  
		  TED_parameters.MuxMode =  PropertyToBoolean(pinIndex, get_property("MuxMode")->get_property_enum(pinIndex));	  
	  else
		  TED_parameters.MuxMode = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(chan)->MuxMode;

	  if(get_property("numEvents")-> has_new_values(pinIndex))	  
		  TED_parameters.Events = GetProperty_Integer(pinIndex, "numEvents");	  
	  else
		  TED_parameters.Events = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(chan)->Events;

	  if(get_property("digitizeAbsRel")-> has_new_values(pinIndex))	  
		   TED_parameters.TimeFormat = PropertyToDigType(pinIndex);	  
	   else
		   TED_parameters.TimeFormat = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(chan)->TimeFormat;

	  //not supported by hdwr at this time..
	  TED_parameters.SynchronousMode = Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(chan)->SynchronousMode;

	  Shadow(slot)->MeasurementParameters<QtmuTEDParameters>(chan, &TED_parameters);
	  break;

  }
}//SetMeasurementSetting

//this function converts the channel returned by get resource to a qtmu channel number
//the problem is that the qtmu pins are defined as Qtmu1_A, Qtmu1_B,  Qtmu2_A....Qtmu1_Trig....
void XQtmuInstrument::ConvertToQtmuChan (int pinIndex, int gdtChan, int* start_chan, int* stop_chan, int* trig_chan)
{
	char resource_name[16], st_resource_name[16], sp_resource_name[16];
	Qtmu* qtmu;
	qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

	UINT slot = qtmu->GetSlotFromPin(gdtChan - QTMU1_A + 1, TH_SLOT_QTMU);
	UINT chan = qtmu->GetChanFromPin(gdtChan - QTMU1_A + 1, TH_SLOT_QTMU);

	*start_chan = Shadow(slot)->GDTStartPin(chan); 
	*stop_chan = Shadow(slot)->GDTStopPin (chan);

	int ChannelNumber = 0;
	if(gdtChan < QTMU128_B) {
		ChannelNumber = ((gdtChan - QTMU1_A)/2 + 1);
	}
	
	switch(*start_chan)
	{
	case 1:
		snprintf(st_resource_name, sizeof(st_resource_name), "%s%d_A", "QTMU",ChannelNumber);
		*trig_chan = 8;
	break;
	case 2:
		snprintf(st_resource_name, sizeof(st_resource_name), "%s%d_B", "QTMU",ChannelNumber);
		*trig_chan = 8;
	break;
	case 3:
		snprintf(st_resource_name, sizeof(st_resource_name), "%s%d_A", "QTMU",ChannelNumber);
		*trig_chan = 9;
	break;
	case 4:
		snprintf(st_resource_name, sizeof(st_resource_name), "%s%d_B", "QTMU", ChannelNumber);
		*trig_chan = 9;
	break;
	case 5:
		snprintf(st_resource_name, sizeof(st_resource_name), "%s%d_A", "QTMU", ChannelNumber);
		*trig_chan = 10;
	break;
	case 6:
		snprintf(st_resource_name, sizeof(st_resource_name), "%s%d_B", "QTMU", ChannelNumber);
		*trig_chan = 10;
	break;
	case 7:
		snprintf(st_resource_name, sizeof(st_resource_name), "%s%d_A", "QTMU", ChannelNumber);
		*trig_chan = 11;
	break;
	case 8:
		snprintf(st_resource_name, sizeof(st_resource_name), "%s%d_B", "QTMU", ChannelNumber);
		*trig_chan = 11;
	break;
  default:
		snprintf(st_resource_name, sizeof(st_resource_name), "%s%d_B", "QTMU", ChannelNumber);
	break;
  }

	SetProperty_String(pinIndex, "MyStartPin" ,st_resource_name);

  if(DelayMode == Shadow(slot)->getMeasurementMode(chan)){
			if(*stop_chan == *start_chan) {SetProperty_String(pinIndex, "MyStopPin" ,st_resource_name);}
			else {
				if(*stop_chan %2 == 0) snprintf(sp_resource_name, sizeof(sp_resource_name), "%s%d_B", "QTMU",ChannelNumber);
				else snprintf(sp_resource_name, sizeof(sp_resource_name), "%s%d_A", "QTMU",ChannelNumber);
		    SetProperty_String(pinIndex, "MyStopPin" ,sp_resource_name);
			}
  }

  if(Shadow(slot)->getArmMode(*start_chan) == ArmTriggerPath){
		snprintf(resource_name, sizeof(resource_name), "%s%d_TRIG", "QTMU",ChannelNumber );
		SetProperty_String(pinIndex, "MyTrigPin" ,resource_name);
  }
  
 
}


//Set and get Property types
void XQtmuInstrument::SetProperty_Float(int pinIndex, const char* propName, double value, STI_UNITS units)
{
	char text[40];
	CXProperty::MakeFloatString (text, value, units, 1, 1);  	

	EVD_GDTProperty *propx = get_property(propName);
	propx->change_property_string(pinIndex, text);
	propx->change_property_applied(pinIndex, 1);
}


void XQtmuInstrument::SetProperty_Double(int pinIndex, const char* propName, double value, STI_UNITS units)
{
	char text[40];
	CXProperty::MakeFloatString (text, value, units, 1, 1);  	
	EVD_GDTProperty *propx = get_property(propName);
	if(propx)
	{
		propx->change_property_string(pinIndex, text);
		propx->change_property_applied(pinIndex, 1);
	}
}

void XQtmuInstrument::SetProperty_Double(int pinIndex, const char* propName, double value)
{
	char text[40];
	CXProperty::MakeFloatString (text, (float)value );  	
	EVD_GDTProperty *propx = get_property(propName);
	if(propx)
	{
		propx->change_property_string(pinIndex, text);
		propx->change_property_applied(pinIndex, 1);
	}
}

void XQtmuInstrument::SetProperty_Integer(int pinIndex, const char* propName, int value)
{
	char text[40];
	CXProperty::MakeIntString(text, value );
	EVD_GDTProperty *propx = get_property(propName);
	if(propx)
	{
		propx->change_property_string(pinIndex, text);
		propx->change_property_applied(pinIndex, 1);
	}
}

void XQtmuInstrument::SetProperty_String(int pinIndex, const char* propName, const char text[40])
{
	EVD_GDTProperty *propx = get_property(propName);

	if(OLD_DEBUG) printf( "    Name %s : propx %p : %s\n", propName, propx, text );
	if(propx)
	{
		propx->change_property_string(pinIndex, text);
		propx->change_property_applied(pinIndex, 1);
	}
}

//i think this is used for the relays
void XQtmuInstrument::SetProperty_Boolean(int pinIndex, const char* propName, unsigned32 value)
{
	EVD_GDTProperty *propx = get_property(propName);
	if(propx)
	{
		propx->change_property_boolean(pinIndex, value);
		propx->change_property_applied(pinIndex, 1);
	}
}


void XQtmuInstrument::SetProperty_SlopeSel(int pinIndex, const char* propName, eQtmuEdge edge)
{
	EVD_GDTProperty *propx = get_property(propName);
	switch (edge) 
	{
	case RisingEdge:   propx->change_property_enum(pinIndex, GDT_RISING_EDGE  );  break;
	case FallingEdge:  propx->change_property_enum(pinIndex, GDT_FALLING_EDGE );  break;
	default:           propx->change_property_enum(pinIndex, GDT_BYPASS       );  break;
	}//switch

	propx->change_property_applied(pinIndex, 1);
}

void XQtmuInstrument::SetProperty_CmpSel(int pinIndex, const char* propName, eQtmuThreshold cmp)
{
	EVD_GDTProperty *propx = get_property(propName);
	switch (cmp) 
	{
	case Voh:   propx->change_property_enum(pinIndex, GDT_CMP_HIGH  );  break;
	case Vol:   propx->change_property_enum(pinIndex, GDT_CMP_LOW   );  break;
	default:    propx->change_property_enum(pinIndex, GDT_BYPASS    );  break;
	}//switch

	propx->change_property_applied(pinIndex, 1);
}


void XQtmuInstrument::SetProperty_Threshold(int pinIndex, UINT slot, UINT chan, const char* propName, eQtmuThreshold threshold)
{
	switch (threshold) 
	{
	case Vol:    SetProperty_Double(pinIndex, propName, Shadow(slot)->vol(chan), U_V   );  break;
	case Voh:    SetProperty_Double(pinIndex, propName, Shadow(slot)->voh(chan), U_V   );  break;
	default:     SetProperty_Double(pinIndex, propName, Shadow(slot)->voh(chan), U_V   );  break;
	}//switch
}

void XQtmuInstrument::SetProperty_Hyst(int pinIndex, UINT slot, UINT chan, const char* propName, eQtmuThreshold threshold)
{
	switch (threshold) 
	{
	case Vol:    SetProperty_Double(pinIndex, propName, Shadow(slot)->vol_hyst(chan), U_V   );  break;
	case Voh:    SetProperty_Double(pinIndex, propName, Shadow(slot)->voh_hyst(chan), U_V   );  break;
	default:     SetProperty_Double(pinIndex, propName, Shadow(slot)->voh_hyst(chan), U_V   );  break;
	}//switch
}

void XQtmuInstrument::SetProperty_BoolEnum(int pinIndex, const char* propName, bool value)
{
	EVD_GDTProperty *propx = get_property(propName);
	if(value)
		propx->change_property_enum(pinIndex, GDT_TRUE  );	
	else
		propx->change_property_enum(pinIndex, GDT_FALSE  );

}


double XQtmuInstrument::GetProperty_Double(int pinIndex, const char* propName)
{
	EVD_GDTProperty *propx = get_property (propName);
	double result = 0.0;
	if(propx)
	{
		const char* strValue = propx->get_property_string(pinIndex);
		result = CXProperty::ConvertDoubleString(strValue);
	}
	
	return result;
}

int XQtmuInstrument::GetProperty_Integer(int pinIndex, const char* propName)
{
	EVD_GDTProperty *propx = get_property (propName);
	int result = 0;
	if(propx)
	{
		const char* strValue = propx->get_property_string(pinIndex);
		result = CXProperty::ConvertIntString(strValue, U_NULL);
	}
	
	return result;
}

//convert gdt property to ennumeration
eQtmuFilter XQtmuInstrument::PropertyToFilter(int pinIndex, const char* filterVal)
{
	if (strcmp(GDT_FILTER_100KHZ, filterVal) == 0)
		return Filter100KHz;
	else if (strcmp(GDT_FILTER_1MHZ, filterVal) == 0)
		return Filter1MHz;
	else if (strcmp(GDT_FILTER_10MHZ, filterVal) == 0)
		return Filter10MHz;
	else 
		return FilterNotSpecified;
}

eQtmuPath XQtmuInstrument::PropertyToPath(int pinIndex, const char* pathVal, const char* rangeVal)
{
	if (strcmp(GDT_25V_BUFFERED_PATH, rangeVal) == 0 && strcmp(GDT_BUFFERED_PATH, pathVal) == 0 )
		return BufferedPath_25V;
	else if (strcmp(GDT_100V_BUFFERED_PATH, rangeVal) == 0 && strcmp(GDT_BUFFERED_PATH, pathVal) == 0 )
		return BufferedPath_100V;
	else if (strcmp(GDT_DIRECT_PATH, pathVal) == 0 )
		return DirectPath;
	else if (strcmp(GDT_INDIRECT_PATH, pathVal) == 0)
		return BufferedPath;
	else 
		return PathDisconnected;
}

eQtmuArmingMode XQtmuInstrument::PropertyToArmMode(int pinIndex, const char* armMode)
{
	if (strcmp(GDT_ARM_IMMEDIATELY, armMode) == 0)
		return ArmImmediate;
    
	else if (strcmp(GDT_ARM_ON_START, armMode) == 0)
		return ArmStartPath;
    
	else if (strcmp(GDT_ARM_ON_STOP, armMode) == 0)
		return ArmStopPath;
    
	else if (strcmp(GDT_ON_DIRECT_TRIGGER, armMode) == 0)
		return ArmTriggerPath;
	else 
		return ArmImmediate;
}


eQtmuEdge XQtmuInstrument::PropertyToSlope(int pinIndex, const char* slopeVal)
{
	if (strcmp(GDT_RISING_EDGE, slopeVal) == 0)
		return RisingEdge;
	else if (strcmp(GDT_FALLING_EDGE, slopeVal) == 0)
		return FallingEdge;
	else 
		return RisingEdge;
}

eQtmuMeasurementMode XQtmuInstrument::PropertyToMeasurementType(int pinIndex)
{
	const char* MeasType = get_property("MeasureFunction")->get_property_enum(pinIndex);

	if (strcmp(GDT_MEASURE_FREQUENCY, MeasType) == 0)
		return FrequencyMode;
    
	else if (strcmp(GDT_MEASURE_PERIOD, MeasType) == 0)
		return PeriodMode;
    
	if (strcmp(GDT_MEASURE_PULSEWIDTH, MeasType) == 0)
		return PulseWidthMode;
    
	else if (strcmp(GDT_MEASURE_DELAY, MeasType) == 0)
		return DelayMode;
    
	if (strcmp(GDT_MEASURE_RISETIME, MeasType) == 0)
		return RiseMode;
    
	else if (strcmp(GDT_MEASURE_FALLTIME, MeasType) == 0)
		return FallMode;
    
	if (strcmp(GDT_MEASURE_DIGITIZE, MeasType) == 0)
		return TEDMode;
    
	else if (strcmp(GDT_MEASURE_DUTYCYCLE, MeasType) == 0)
		return DutyCycleMode;
	else 
		return FrequencyMode;
}

bool XQtmuInstrument::PropertyToBoolean(int pinIndex, const char* gdtVal)
{
	if (strcmp(GDT_FALSE, gdtVal) == 0)
		return false;
	else
		return true;
}


eQtmuTimeFormat XQtmuInstrument::PropertyToDigType(int pinIndex)
{
	const char* gdtVal = get_property("digitizeAbsRel")->get_property_enum(pinIndex);
	if (strcmp(GDT_RELATIVE, gdtVal) == 0)
		return TimeRelative;
	else
		return TimeAbsolute;
}



int XQtmuInstrument::OnLoad() 
{
	//dont spam the console... 

	if(OLD_DEBUG)fprintf( stderr, "XQtmuInstrument::OnLoad() called\n" );
  
  return 0;
}

int XQtmuInstrument::OnUnload() 
{
  //dont spam the console... 
  if(OLD_DEBUG)fprintf( stderr, "XQtmuInstrument::OnUnload() called\n" );

  return 0;
}

bool XQtmuInstrument::isValidQtmuSlot(int slot)
{
	bool isValid = false;
	switch (slot) 
	{
	//original
	case   9: case  10: case  11: case  12: case  13: case  21:  //crate 0
	case  41: case  42: case  43: case  44: case  45: case  53:  //crate 1
	case  73: case  74: case  75: case  76: case  77: case  85:  //crate 2
	case 105: case 106: case 107: case 108: case 109: case 117:  //crate 3
   //additional slots 
	case  3: case   4: case   5: case   6: //crate 0  
	case 35: case  36: case  37: case  38: //crate 1  
	case 67: case  68: case  69: case  70: //crate 2
	case 99: case 100: case 101: case 102: //crate 3	
		isValid = true;
		break;

	default: 
		isValid = false; 
	break;
	}

	return isValid;

}


 C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* qtmu_gdt_instance()
{
    EVD_GDTInstrument* qtmuGdt = new XQtmuInstrument;
    return qtmuGdt;
}




