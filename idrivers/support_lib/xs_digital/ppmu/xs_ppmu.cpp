///////////////////////////////////////////////////////
//
//      X-Series PPMU Base Class
//
///////////////////////////////////////////////////////
#include "xs_ppmu.h"
#include "FX1_tester_specific.hxx"
#include "tr_reg_bit_values.h" // for EVr_PPM_MEASURE_CMD
#include "string.h"
#include "ppmu_cache_props.h"
//#include "tester_config.h" // /vobs/src/include/tester_config.h has const int PINS_PER_PE = 32; but fails to compile
//#include <register_names.h>
#include <Profiler/Region_Timer.hxx>

#include <limits>

using namespace std;

static	UTL_PROPERTY_MANAGER	*ppmuPM		= NULL; //there should be only one property manager for all the ppmu drivers
static	UTL_DELAY_MANAGER		*DelayManager	= UTL_DELAY_MANAGER::GetDelayManager();
//static const int pinsPerLogicalSlot = 16; // For FX2, there are 32 physical pins and 16 logical pins per pe.  (the two halves are treated as separate as far as the databus is concerned.  need to find where I can get this. 


#if 0
const	bool DEBUG_FLAG	= true;
#else
//const	bool DEBUG_FLAG	= false;
#endif

void Clear_PPMU_HW_WRITE_READ_LIST(PPMU_HW_WRITE_READ_LIST *task)
{
	for  (PPMU_HW_WRITE_READ_LIST::iterator iter = task->begin(); iter != task->end(); iter++)
	{
		PPMU_HW_WRITE_READ* wr = *iter;
		if ( wr != NULL )
		{
			if ( (wr->intValues != NULL) && (wr->intValues->Valid()) )
			{
				delete wr->intValues;
			}
			if ( (wr->floatValues != NULL) && (wr->floatValues->Valid()) )
			{
				if ( wr->floatValues->GetSize(0) < 2 )		//	don't know why but seg fault w/o this (??)
					delete wr->floatValues;
			}
			if ( (wr->floatValue != NULL) && (wr->floatValue->Valid()) )
			{
				delete wr->floatValue;
			}
			delete wr;
		}
	}

	task->clear();
	delete task; 
}

//This file contains the 7 PPMU properties which actually write to hardware and the XS_PPMU_DRIVER class.
//  1. INITIALIZE
//  2. CONNECT_SETUP
//  3. FORCEV_SETUP
//  4. FORCEI_SETUP
//  5. MEASURE_INITIALIZE
//  6. MEASURE_SETUP
//  7. READ_MEASURE_AVERAGE
//
// If you are looking for any of the other VI properties the PPMU responds to, you will find them in ppmu_cache_props.cpp

// At the bottom of this file you will find the XS_PPMU_DRIVER which contains the state table and methods for safely changing
// the state of the ppmu (without blowing anything up) as well as the methods for writing and reading the hardware.
// In addition, the XS_PPMU_DRIVER has a pointer to the PPMU_DRIVER_UTILITY class (located in ppmu_lib.cpp)
// This file contains all of the code which is applicable to all types of PPMUs including the underlying engine for splitting
// register sequences into stages (splitIntoStages()) and controlling the writing of a stage to hardware (writeStage()).
//
// If you are creating a ppmu driver for a new class of instruments, e.g. HSIO or DPIN, I recommend you start by copying this
// file, and making the necessary changes for the new instrument family.



/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Initialization of Instrument for Unison
//
// This is a dummy property driver which is required to be here since the property VI_PR_INITIALIZE is a required property for the generic VI driver.
class XS_PPMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
	XS_PPMU_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}
};

// This is the the real property driver which will be called from the class in global_vi.cpp
// this class:
//   - determines what needs to be written ( in ::Write() ) 
//   - constructs sequences of HW interactions ( in ::Write() ) 
//   - executes the sequences of HW interactions one at a time ( in ::Write() ) 
XS_PPMU_PR_INITIALIZE_HW::XS_PPMU_PR_INITIALIZE_HW(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER *ppmuDriver)
  	: UTL_PROPERTY_INT_PINML(propertyId, usageFlags)

{
  xsPPMUDriver = ppmuDriver;
  constants = xsPPMUDriver->constants;
  properties = xsPPMUDriver->properties;
  SetNumStages(0); // initialize the numstages in the base class so first time through, will work.
  
  // create the vector that will be used to build all hw interactions prior to their being broken up into stages
  hwInteractionsList = new PPMU_HW_WRITE_READ_LIST;
  // takes data from UTL_GENERIC_STRUCT and puts it into a common form which can be passed by any sub-driver to the generic register bit filler function
  userData = new PPMU_USER_DATA; 
  
  //Create the register sequences necessary to perform the hw writes required by this driver
  // stateChange method will handle the disconnect
  // what's below is everything else
  PPMU_HW_WRITE_READ_LIST *task = new PPMU_HW_WRITE_READ_LIST;  // Have to write these first two since the prior state could be unknown and only appear to be off to the stateChange method
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PERLY     , new IntM1D(1, EVr_PPMU_RELAY_OFF | EVr_MEAS_RELAY_OFF),EVr_PPMU_RELAY_OFF | EVr_MEAS_RELAY_OFF, xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) );
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL, new IntM1D(1, EVr_PPMU_DISABLE), EVr_PPMU_DISABLE, xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) );  
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL    , new IntM1D(1, 0x80)                , 0x80                , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // disable the voltage clamps
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCH_INT, new IntM1D(1, 0xFFFF)              , 0xFFFF              , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) );
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCL_INT, new IntM1D(1, 0x0000)              , 0x0000              , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) );
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPMUFI  , new FloatM1D(1, 0.0)               , new FloatM(0.0)     , xsPPMUDriver->GENERIC_FLOAT_BIT_CONFIG ) ); // set FI to 0A
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL    , new IntM1D(1, EVr_PPMU_25MA_RANGE) , EVr_PPMU_25MA_RANGE , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // set Current Range to max value
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPMUFV  , new FloatM1D(1, 0.0)               , new FloatM(0.0)     , xsPPMUDriver->GENERIC_FLOAT_BIT_CONFIG ) ); // set FV to 0V
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL    , new IntM1D(1, EVr_PPMU_VFORCE_MODE & ~EVr_PPMU_ENABLE), EVr_PPMU_VFORCE_MODE & ~EVr_PPMU_ENABLE, xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // set to FV mode without enabling the ppmu
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL    , new IntM1D(1, EVr_PPMU_IMEAS_MODE) , EVr_PPMU_IMEAS_MODE , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // set to MI mode
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL    , new IntM1D(1, 0xC0)                , 0xC0                , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // enable the voltage clamps
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPAV   , new IntM1D(1, 0x0), 0x80000000,         xsPPMUDriver->PPAV_BIT_CONFIG ) );                                // Set to 2^0 = 1 measurement for consistent initialization.

  // ABUS1_RELAY and ABUS3_RELAY ?? where are these?

  taskTable[0] = task; // equivalent to stateTable in XS_PPMU_DRIVER.  Note: if there are different sub-states this partial driver has to deal with, taskTable will become 2-D instead of 1-D
}

XS_PPMU_PR_INITIALIZE_HW::~XS_PPMU_PR_INITIALIZE_HW()
{
	Clear_PPMU_HW_WRITE_READ_LIST(taskTable[0]);
	delete userData;
	delete hwInteractionsList;
}

// Creates the HW interactions which do not involve any of the major ppmu state changes, i.e. PPMUEnabled, PPMUConnected, DCLConnected
void XS_PPMU_PR_INITIALIZE_HW::createLocalHWInteractions(const utl_IPinML *pins, const int& value) {
  // Don't care about any user data other than the pins,
  // so just loop through the list of register data to write
  // and let the bit_config methods handle and add it to the list
  // if optimization is to be done, where we first check a cache before adding the register write, it is done in the bit config methods
  vector<PPMU_HW_WRITE_READ*>::iterator hwInteractionIter;
  PPMU_HW_WRITE_READ* tmpWR;
  for  (hwInteractionIter = taskTable[0]->begin();
		hwInteractionIter != taskTable[0]->end();
		hwInteractionIter++) {
	tmpWR = *hwInteractionIter;

	// call the function associated with the register which knows how to configure the pins and userData for an evWrite or evRead
	(tmpWR->pt2RegBitFunc) (pins, userData, tmpWR);
	// put this into the hw interactions list to be executed later
	hwInteractionsList->push_back(tmpWR);
  }  
}

// first time this is called, constructs the sequence of writes and assmbles them into stages
// called repeatedly until all of the stages are written
void XS_PPMU_PR_INITIALIZE_HW::Write (const utl_IPinML& pins, const int& value)  {
  Region_Timer rt("XS_PPMU_PR_INITIALIZE_HW::Write", __FILE__, __LINE__, 0);

  if (GetNumStages() == 0) { // figure out all the HW writes which are going to need to be done
	// first get the pins into the state expected by the user, i.e. the state where FORCEV will work
	// if the user interface design intent is not to put the pin(s) into the correct states, then this statement can be skipped
	xsPPMUDriver->createStateChangeHWInteractions(&pins, PPMUOff, userData, hwInteractionsList);

	// Now that all register writes to put the pin into the correct state,
	// add specific HW writes for this property, e.g voltage value
	createLocalHWInteractions(&pins, value);

	// All writes have been added to the list, now they need to be broken up into stages
	hwInteractionStages = xsPPMUDriver->ppmuUtil->splitIntoStages(hwInteractionsList);
	
	// get the number of stages from the HWInteraction info and tell the base class how many stages you have,
	// so the calling property will know how many times to call the Write() method for this instrument/property
	SetNumStages(hwInteractionStages->size());
	
	currentStage = 0; //can eliminate keeping track of which stage by always writing the 0th element of hwInteractionStages, then erasing it.

	//clean up the hwInteractionsList so it is ready for the next call
	hwInteractionsList->clear();
	return;
  }
  else { // do the HW interactions for one stage

	// send the set of HWInteractions for the current stage
	xsPPMUDriver->ppmuUtil->writeStage( hwInteractionStages->at(currentStage) );
	
	// check to see if this is the last stage
	if ((GetNumStages() - 1) != currentStage) {
	  currentStage++; // it isn't so increment the current stage number
	}
	
	else { // that was the last stage, so cleanup and set the caches
 	  SetNumStages(0);  // tell everyone you are done

	  // update the caches for all of the writes which just took place
	  if(DEBUG_FLAG) printf("\t\tInitialize  \n ");

	  const PinML	*myPin	= ppmuPM->GetCurrentPins();
	  utl_IPinMLIter   	pIter;
	  int		instance;
	  //float	delay = 0.0;
	  for (pIter = pins.Begin(); !pIter.End(); pIter++)
		{
		  instance = (*pIter).GetInstance();
#ifdef	SHOW_WORK
		  int		pinIndex = (*pIter).GetPinIndex();
		  SITE	site	 = (*pIter).GetSite();
		  printf( "\t\tIn Write, UTL_VI_PR_INITIALIZE : instance  %d : pgid  %d  : pin %2d  site %d\n", 
				  instance, pinPgid, pinIndex, site );
#endif
		  // Need to update the caches AFTER successful writes to the hardware:
		  
		  //--------Config
		  properties->common_ppmu_CONFIG_V->SetCache ( instance, constants->ppmu_MAX_VFORCE );
		  properties->common_ppmu_CONFIG_I->SetCache ( instance, constants->ppmu_MAX_IFORCE );
		  properties->common_ppmu_CONFIG_MODE->SetCache		( instance, VI_CONFIG_CONTINUOUS );		//	never changes
		  
		  //--------Connect - These are handled by createStateChangeHWInteractions method
		  //properties->common_ppmu_CONNECT_PATH->SetCache	( instance, VI_DISCONNECTED );
		  //properties->common_ppmu_HS_CONNECT_MODE->SetCache (instance, UTL::VI_MODE_VM); // ppmu disabled
		  properties->common_ppmu_LS_CONNECT_MODE->SetCache (instance, UTL::VI_MODE_LOCAL); // ppmu disabled
		  
		  properties->common_ppmu_SWITCH_MODE->SetCache		( instance, VI_SWITCH_AUTO );			//	never changes
		  properties->common_ppmu_GATE_STATE->SetCache		( instance, VI_GATE_ON );			//	no action
		  
		  //---------Force
		  //  VCLAMP_ENABLED - added to dpin, not here yet
		  properties->common_ppmu_VCLAMP_MIN->SetCache		( instance, constants->ppmu_MIN_VCLAMP_LO );
		  properties->common_ppmu_VCLAMP_MAX->SetCache		( instance, constants->ppmu_MAX_VCLAMP_HI );
		  properties->common_ppmu_ICLAMP_MAX->SetCache		( instance, constants->ppmu_MAX_ICLAMP );
		  properties->common_ppmu_ICLAMP_MIN->SetCache		( instance, constants->ppmu_MIN_ICLAMP );
		  properties->common_ppmu_IFORCE->SetCache			( instance, 0.0 );
		  properties->common_ppmu_IFORCE_RANGE->SetCache	( instance, constants->ppmu_DEFAULT_IRANGE );
		  properties->common_ppmu_FORCE_TYPE->SetCache      ( instance, UTL::VI_FORCE_V);
		  properties->common_ppmu_VFORCE->SetCache			( instance, 0.0 );
		  properties->common_ppmu_VFORCE_RANGE->SetCache	( instance, constants->ppmu_MAX_VRANGE );
		  
		  //---------Measure
		  properties->common_ppmu_MEASURE_TYPE->SetCache		( instance, UTL::VI_MEASURE_I ); //VI_MEASURE_UNDEFINED );
		  //                                            UTL::VI_MEASURE_I // from diamond
		  properties->common_ppmu_INVALID_MEASURE_VALUE->SetCache (instance, UTL_FAIL_VALUE );
		  properties->common_ppmu_MEASURE_SAMPLES->SetCache	( instance, 1 );
		  properties->common_ppmu_MEASURE_DELAY->SetCache		( instance, 0.0 );
		  properties->common_ppmu_MEASURE_FILTER_TYPE->SetCache	( instance, VI_FILTER_BYPASS );			//	never changes
		  properties->common_ppmu_MEASURE_FILTER_FREQUENCY->SetCache	( instance, 0.0 );						//	never changes
		  properties->common_ppmu_MEASURE_MODE->SetCache		( instance, VI_MEASURE_AVERAGE   );  	//	never changes

		  // not in DPIN driver
		  properties->common_ppmu_MEASURE_VRANGE->SetCache		( instance, constants->ppmu_MAX_VMEAS  );		//	never changes
		}	
	  properties->common_ppmu_MEASURE_METHOD->SetCache	( MEASURE_PARALLEL );
	  properties->common_ppmu_TIMEOUT->SetCache	(  1.0 );
	  // end not in DPIN driver
	  
#ifdef	SHOW_WORK
	  printf( "\n\n" );
#endif
	
	  // Now that the caches are updated, need to deal with any time remaining on the post timer of the last stage
	  // get the post timer from the last stage written
	  PPMU_TIMER *tmpTimer = hwInteractionStages->at(currentStage)->postTimer;
	  
	  if ( tmpTimer->getPolling() ) { // check to see if polling will help
		tmpTimer->wait(); // fire off the polling loop and wait until it is done before proceeding
	  }
	  else {
		DelayManager->QueueSystemDelay( tmpTimer->remaining() ); // polling will not help, we just have to wait, so move the time to the system Delay manager
		tmpTimer->clear(); // clear out the remaining time, so this timer can be re-used.
	  }
	  hwInteractionStages->clear(); // clear out the hwInteractionStages so there aren't any left over for next time around.	
	}
  }  
}



//
///////////////////////////////////////////////////////////////////////////////
//
//	connect setup
//
class XS_PPMU_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML { // dummy property required by UTL::VI
 public:
  XS_PPMU_PR_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) //add instrument type so can have correct XS_PPMU_ICLAMP_DIFF_MIN values
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
	{ }
};

XS_PPMU_PR_CONNECT_SETUP_HW::XS_PPMU_PR_CONNECT_SETUP_HW(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER *ppmuDriver)
  	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)

{
  xsPPMUDriver = ppmuDriver;
  constants = xsPPMUDriver->constants;
  properties = xsPPMUDriver->properties;
  SetNumStages(0); // initialize the numstages in the base class so first time through, will work.
  
  // create the vector that will be used to build all hw interactions prior to their being broken up into stages
  hwInteractionsList = new PPMU_HW_WRITE_READ_LIST;
  
  
  userData = new PPMU_USER_DATA; // takes data from UTL_GENERIC_STRUCT and puts it into a common form which can be passed by any sub-driver to the generic register bit filler function
  
  // This property only uses the main state changer in the xsPPMUDriver.  It's tasks only call that, so there is no
  // need for a task table for this property driver
  // What about switching between ForceI and ForceV.  Might we need to add something here for that case?
}

XS_PPMU_PR_CONNECT_SETUP_HW::~XS_PPMU_PR_CONNECT_SETUP_HW()
{
	delete userData;
	delete hwInteractionsList;
}

bool XS_PPMU_PR_CONNECT_SETUP_HW::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

	if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_CONNECT_SETUP::Validate called task\n" );

	bool isValid = true;
	switch (st.Task)
	{
		case	UTL_VI_CONNECT_TASK :
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n" );

			if ( ! ppmuPM->ValidateProperty( VI_PR_CONNECT_PATH, pins, st.Path ) )
			{
				if ( DEBUG_FLAG) printf("Invalid connection path for XS PPMU\n" );
				isValid = false;
			}
			if ( ! ppmuPM->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, st.HSMode) )
			{
				if ( DEBUG_FLAG) printf("High sense mode for XS PPMU can only be set to VI_MODE_LOCAL\n" );
				isValid = false;
			}
			break;
		}
		case	UTL_VI_CONNECT_DZ_TASK :
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n" );

			if ( ! ppmuPM->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, st.LSMode) )
			{
				if ( DEBUG_FLAG) printf("Low sense mode for XS PPMU can only be set to VI_MODE_LOCAL\n" );
				isValid = false;
			}
			break;
		}
		case	UTL_VI_DISCONNECT_TASK :
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_CONNECT_SETUP::Validate for a Disconnect task\n" );
			break;
		}
		default:
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (CONNECT_SETUP)", 
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
			isValid = false; 
		}
	}

	if ( DEBUG_FLAG ) printf( "\n" );

	return isValid;
}

bool XS_PPMU_PR_CONNECT_SETUP_HW::Validate( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const
{
	const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

	bool isValid = true;
	switch (st.Task)
	{
		case	UTL_VI_CONNECT_TASK :
		{
			if ( DEBUG_FLAG ) printf( "    XS_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n" );

			if ( ! properties->common_ppmu_CONNECT_PATH->Validate( VI_PR_CONNECT_PATH, st.Path[ pin_index ] ) )
			{
				if ( DEBUG_FLAG) printf("Invalid connection path for XS PPMU\n" );
				isValid = false;
			}
			if ( ! properties->common_ppmu_HS_CONNECT_MODE->Validate(VI_PR_HS_CONNECT_MODE, st.HSMode[ pin_index ] ) )
			{
				if ( st.HSMode != VI_MODE_REMOTE )
				{
					if ( DEBUG_FLAG) printf("High sense mode for XS PPMU can only be set to VI_MODE_LOCAL\n" );
					isValid = false;
				}
			}
			break;
		}
		case	UTL_VI_CONNECT_DZ_TASK :
		{
			if ( DEBUG_FLAG ) printf( "    XS_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n" );

			if ( ! properties->common_ppmu_LS_CONNECT_MODE->Validate(VI_PR_LS_CONNECT_MODE, st.LSMode[ pin_index ] ) )
			{
				if ( st.LSMode != VI_MODE_REMOTE )
				{
					if ( DEBUG_FLAG) printf("Low sense mode for XS PPMU can only be set to VI_MODE_LOCAL\n" );
					isValid = false;
				}
			}
			break;
		}
		case	UTL_VI_DISCONNECT_TASK :
		{
			if ( DEBUG_FLAG ) printf( "    XS_PPMU_PR_CONNECT_SETUP::Validate for a Disconnect task\n" );
			break;
		}
		default:
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (CONNECT_SETUP)", 
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
			isValid = false; 
		}
	}

	if ( DEBUG_FLAG ) printf( "\n" );

	return isValid;
}

void XS_PPMU_PR_CONNECT_SETUP_HW::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) {
  Region_Timer rt("XS_PPMU_PR_CONNECT_SETUP_HW::Write", __FILE__, __LINE__, 0);

  if (GetNumStages() == 0) {
	const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
	// first get the pins into the state expected by the user, i.e. the state where FORCEV will work
	// if the user interface design intent is not to put the pin(s) into the correct states, then this statement can be skipped
	switch ( st.Task )
	  {
	  case UTL_VI_CONNECT_TASK: {
		//userData->connectPath = st.Path; //some pins may say VI_TO_DUT, but other pins may say something else and should be ignored
		// however, since VI_TO_DUT is the only legal value, does not seem to be much point.  The validation should fail if anything other than VI_TO_DUT is asked for,
		// thus, you can't get here unless all pins say VI_TO_DUT
		userData->HSMode = st.HSMode;
		userData->Path = st.Path;
		xsPPMUDriver->createStateChangeHWInteractions(&pins, -1 , userData, hwInteractionsList); // use -1 to tell createStateChange... to use the information in userData 
		break;
	  }
	  case UTL_VI_CONNECT_DZ_TASK: {
		// nothing to do
		break;
	  }
	  case UTL_VI_DISCONNECT_TASK: {
		//note: when called with PPMUOff, cannot modify the DCLConnect
		xsPPMUDriver->createStateChangeHWInteractions(&pins, ( PPMUOff ) , userData, hwInteractionsList);
		break;
	  }
	  }

	// Now that all register writes to put the pin into the correct state,
	// add specific HW writes for this property, e.g voltage value
	//createLocalHWInteractions(&pins, value);  //There are none for this property

	// All writes have been added to the list, now they need to be broken up into stages
	hwInteractionStages = xsPPMUDriver->ppmuUtil->splitIntoStages(hwInteractionsList);
	
	// get the number of stages from the HWInteraction info and tell the base class how many stages you have,
	// so the calling property will know how many times to call the Write() method for this instrument/property
	SetNumStages(hwInteractionStages->size());
	
	currentStage = 0; //can eliminate keeping track of which stage by always writing the 0th element of hwInteractionStages, then erasing it.
	
	//clean up the hwInteractionsList so it is ready for the next call
	hwInteractionsList->clear();

	return;
  }
  else {
	// send the set of HWInteractions for the current stage
	xsPPMUDriver->ppmuUtil->writeStage( hwInteractionStages->at(currentStage) );
	
	// check to see if this is the last stage
	if ((GetNumStages() - 1) != currentStage) {
	  currentStage++; // it isn't so increment the current stage number
	  //DelayManager->QueueSystemDelay( 10e-5 );	//queue the delay required before the next stage starts its writes
	}
	
	else { // that was the last stage, so cleanup
	  //set the cache, cleanup, whatever
	  SetNumStages(0);  // tell everyone you are done

	  if ( DEBUG_FLAG ) printf( "\t\tWrite XS_PPMU_PR_CONNECT_SETUP\n " );
	  /* This is all handled by the XS_PPMU_DRIVER::createStateChangeHWInteractions.  No need to go through this again. */

	  // Now that the caches are updated, need to deal with any time remaining on the post timer of the last stage
	  // get the post timer from the last stage written
	  PPMU_TIMER *tmpTimer = hwInteractionStages->at(currentStage)->postTimer;
	  
	  if ( tmpTimer->getPolling() ) { // check to see if polling will help
		tmpTimer->wait(); // fire off the polling loop and wait until it is done before proceeding
	  }
	  else {
		DelayManager->QueueSystemDelay( tmpTimer->remaining() ); // polling will not help, we just have to wait, so move the time to the system Delay manager
		tmpTimer->clear(); // clear out the remaining time, so this timer can be re-used.
	  }
	  hwInteractionStages->clear(); // clear out the hwInteractionStages so there aren't any left over for next time around.
	}
  }
  
#ifdef	SHOW_WORK
  printf( "\n" );
#endif

  return;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	force voltage setup - called by GLOBAL_VI_PPMU_PR_FORCEV_SETUP in /vobs/idrivers/vi/common/global_vi.cpp
//

// this needs to be here to complete the suite of properties for a vi driver.
// this property is implemented in /vobs/idrivers/vi/common/global_vi.cpp.  
// the work is shifted to XS_PPMU_PR_FORCEV_SETUP_HW which is managed by GLOBAL_VI_DRIVER
class XS_PPMU_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML {
 public:
  XS_PPMU_PR_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) //add instrument type so can have correct XS_PPMU_ICLAMP_DIFF_MIN values
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
	{ }
};

XS_PPMU_PR_FORCEV_SETUP_HW::XS_PPMU_PR_FORCEV_SETUP_HW ( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER* ppmuDriver) //add instrument type so can have correct XS_PPMU_ICLAMP_DIFF_MIN values
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  xsPPMUDriver = ppmuDriver;
  constants = xsPPMUDriver->constants;
  properties = xsPPMUDriver->properties;
  SetNumStages(0); // initialize the numstages in the base class so first time through, will work.
  userData = new PPMU_USER_DATA; // takes data from UTL_GENERIC_STRUCT and puts it into a common form which can be passed by any sub-driver to the generic register bit filler function
  
  // create the vector that will be used to build all hw interactions prior to their being broken up into stages
  hwInteractionsList = new PPMU_HW_WRITE_READ_LIST;
  
  //Create the register sequences necessary to perform the hw writes required by this driver

  // UTL_VI_FORCEV_TASK
  PPMU_HW_WRITE_READ_LIST *task = new PPMU_HW_WRITE_READ_LIST;
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL     , new IntM1D(1), 0x80                 , xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // disable Vclamp
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL     , new IntM1D(1), EVr_PPMU_VFORCE_MODE , xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL     , new IntM1D(1), EVr_PPMU_IMEAS_MODE  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCH_INT , new IntM1D(1), 0xFFFF               , xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCL_INT , new IntM1D(1), 0x0000               , xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPMUFV   ,                                       xsPPMUDriver->PEPPMUFV_BIT_CONFIG    ) ); // will always get utl_IPinML and FloatM1D objects from UTL_GENERIC_STRUCT
  taskTable[UTL_VI_FORCEV_TASK] = task; // equivalent to stateTable in XS_PPMU_DRIVER.  Note: if there are different sub-states this partial driver has to deal with, taskTable will become 2-D instead of 1-D
  
  // UTL_VI_FORCEV_WITH_RANGE_TASK
  taskTable[UTL_VI_FORCEV_WITH_RANGE_TASK] = task; // this is the same as FORCEV_TASK so just reuse it
  
  // UTL_VI_FORCEV_WITH_CLAMPS_TASK
  taskTable[UTL_VI_FORCEV_WITH_CLAMPS_TASK] = task; // this is the same as FORCEV_TASK so just reuse it
  
  // UTL_VI_SET_ICLAMPS_TASK - There are no iclamps on FX, so nothing to do.
  task = new PPMU_HW_WRITE_READ_LIST;
  taskTable[UTL_VI_SET_ICLAMPS_TASK] = task;
}

//
// Validate the VFORCE value against constraints.
//
bool XS_PPMU_PR_FORCEV_SETUP_HW::ValidateVForce(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  utl_IPinMLIter pIter;
  double Vforce;

  
  if (!properties->common_ppmu_VFORCE->Validate(pins, st.Vforce))
    return false;

  if ((st.Vforce.GetDataConfig() == SV_SCALAR_S)) {
    Vforce = st.Vforce.GetScalarValue();
    utl_IPinMLIter pIter;
    for ( pIter = pins.Begin(); !pIter.End(); pIter++ ) {
      int inst = (*pIter).GetInstance();
      if (properties->common_ppmu_CONNECT_PATH->GetCache(inst) != UTL::VI_DISCONNECTED &&
          properties->common_ppmu_HS_CONNECT_MODE->GetCache(inst) == UTL::VI_MODE_VM) { 
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Cannot force voltage if the connect mode is VM (Volt Meter).",
                        *pIter,                 // pin/site info
                        ppmuPM->GetPropertyName(VI_PR_VFORCE), FloatS(Vforce),
                        __FILE__, __LINE__);
        return false;
      }
    }
  } else {
    utl_IRFloatM1DIter  forceIter (st.Vforce, pIter);
    for ( pIter = pins.Begin(); !pIter.End(); pIter++ ) {
      Vforce = *forceIter;
      int inst = (*pIter).GetInstance();
      if (properties->common_ppmu_CONNECT_PATH->GetCache(inst) != UTL::VI_DISCONNECTED &&
          properties->common_ppmu_HS_CONNECT_MODE->GetCache(inst) == UTL::VI_MODE_VM) { 
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Cannot force voltage if the connect mode is VM (Volt Meter).",
                        *pIter,                 // pin/site info
                        ppmuPM->GetPropertyName(VI_PR_VFORCE), FloatS(Vforce),
                        __FILE__, __LINE__);

        return false;
      }
    }
  }
  return true;
}
XS_PPMU_PR_FORCEV_SETUP_HW::~XS_PPMU_PR_FORCEV_SETUP_HW()
{
	for (int i = 0; i < UTL_VI_FORCEV_NUM; i++)
	{
		if (i==UTL_VI_FORCEV_TASK || i==UTL_VI_SET_ICLAMPS_TASK)
			Clear_PPMU_HW_WRITE_READ_LIST(taskTable[i]);
	}
	delete userData;
	delete hwInteractionsList;
}
//
// Validate the VFORCE value against constraints and the Voltage Range value.
//
bool XS_PPMU_PR_FORCEV_SETUP_HW::ValidateVForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
    double Vforce;
    double Vrange;
  utl_IPinMLIter pIter;

    // First, validate Vforce and Vrange against their range constraints:

    if (!properties->common_ppmu_VFORCE->Validate(pins, st.Vforce) || 
        !properties->common_ppmu_VFORCE_RANGE->Validate(pins, st.Vrange))
      return false;

    // Check if Vforce and Vrange are single valued:

    if ((st.Vforce.GetDataConfig() == SV_SCALAR_S) && (st.Vrange.GetDataConfig() == SV_SCALAR_S)) {
        Vforce = st.Vforce.GetScalarValue();
        Vrange = st.Vrange.GetScalarValue();

        // Check the Vforce value against the Vrange value.

        if (fabs(Vforce) > (fabs(Vrange) + std::numeric_limits<double>::epsilon())) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage is out of range.",
                            UTL_VOID,                       // no pin
                            NO_SITES,                       // no sites
                            ppmuPM->GetPropertyName(VI_PR_VFORCE), FloatS(Vforce),
                            ppmuPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(Vrange),
                          __FILE__, __LINE__);
          return false;
      }
    for ( pIter = pins.Begin(); !pIter.End(); pIter++ ) {
      int inst = (*pIter).GetInstance();
      if (properties->common_ppmu_CONNECT_PATH->GetCache(inst) != UTL::VI_DISCONNECTED &&
          properties->common_ppmu_HS_CONNECT_MODE->GetCache(inst) == UTL::VI_MODE_VM) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Cannot force voltage if the connect mode is VM (Volt Meter).",
                        *pIter,                 // pin/site info
                        ppmuPM->GetPropertyName(VI_PR_VFORCE), FloatS(Vforce),
                        ppmuPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(Vrange),
                        __FILE__, __LINE__);

        return false;
      }
    }
  }
  else { // The vforce and vrange values are per pin / per-site, so we have to iterate:
        utl_IRFloatM1DIter  forceIter (st.Vforce, pIter);
        utl_IRFloatM1DIter  rangeIter (st.Vrange, pIter);

        for ( pIter = pins.Begin(); !pIter.End(); pIter++ ) {
            Vforce = *forceIter;
            Vrange = *rangeIter;

            // Check the Vforce value against the Vrange value.

            if (fabs(Vforce) > (fabs(Vrange) + std::numeric_limits<double>::epsilon())) {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage is out of range.",
                                *pIter,                 // pin/site info
                                ppmuPM->GetPropertyName(VI_PR_VFORCE), FloatS(Vforce),
                                ppmuPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(Vrange),
                                __FILE__, __LINE__);

                        return false;
                }
      int inst = (*pIter).GetInstance();
      if (properties->common_ppmu_CONNECT_PATH->GetCache(inst) != UTL::VI_DISCONNECTED &&
          properties->common_ppmu_HS_CONNECT_MODE->GetCache(inst) == UTL::VI_MODE_VM) { 
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Cannot force voltage if the connect mode is VM (Volt Meter).",
                        *pIter,                 // pin/site info
                        ppmuPM->GetPropertyName(VI_PR_VFORCE), FloatS(Vforce),
                        ppmuPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(Vrange),
                        __FILE__, __LINE__);

        return false;
      }
        }
  }
  return true;
}


//
// Validate the VFORCE value against constraints and the Voltage Range value.
//
bool XS_PPMU_PR_FORCEV_SETUP_HW::ValidateVForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
    double Vforce;
    double Vrange;

    // First, check Vforce and Vrange against their range constraints.

    if ( ! properties->common_ppmu_VFORCE->Validate(hw_type, st.Vforce[pin_index])
                 || ! properties->common_ppmu_VFORCE_RANGE->Validate(hw_type, st.Vrange[pin_index]))
          return false;

    // The vforce and vrange values may vary per site, so we have to iterate:

    SiteIter siter;

    for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        Vforce = st.Vforce[*siter][pin_index];
        Vrange = st.Vrange[*siter][pin_index];

        // Check the Vforce value against the Vrange value.

        if (fabs(Vforce) > (fabs(Vrange) + std::numeric_limits<double>::epsilon())) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage is out of range.",
                            hw_type,                     // Hardware Type
                            ppmuPM->GetPropertyName(VI_PR_VFORCE), FloatS(Vforce),
                            ppmuPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(Vrange),
                            __FILE__, __LINE__);

            return false;
        }
  }
  return true;
}


//
// Validate the IClamps against constraints
//
bool XS_PPMU_PR_FORCEV_SETUP_HW::ValidateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  double maxIClamp;
  double minIClamp;

  // Check whether the Iclamps have been properly disabled.

  if ((st.Iclampmin == UTL_VOID) || (st.Iclampmax == UTL_VOID))
  {
        if ((st.Iclampmin != UTL_VOID) || (st.Iclampmax != UTL_VOID))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_ICLAMP_MIN and VI_ICLAMP_MAX mismatch (both must set to either valid values or UTL_VOID).",
                            UTL_VOID, NO_SITES,
                            ppmuPM->GetPropertyName(VI_PR_ICLAMP_MIN), st.Iclampmin,
                            ppmuPM->GetPropertyName(VI_PR_ICLAMP_MAX), st.Iclampmax,
                            __FILE__, __LINE__);
            return false;
        }

        return true;
  }

  // Check the IClamps against their ranges constraints.

  if (!properties->common_ppmu_ICLAMP_MIN->Validate(pins, st.Iclampmin) || 
      !properties->common_ppmu_ICLAMP_MAX->Validate(pins, st.Iclampmax))
    return false;

  // Check if single-valued IClamps for improved performance:

  if (st.Iclampmin.GetDataConfig() == SV_SCALAR_S && st.Iclampmax.GetDataConfig() == SV_SCALAR_S)
  {
        maxIClamp = std::max(std::min(st.Iclampmax.GetScalarValue(), constants->ppmu_MAX_ICLAMP), constants->ppmu_MIN_ICLAMP);
        minIClamp = std::max(std::min(st.Iclampmin.GetScalarValue(), constants->ppmu_MAX_ICLAMP), constants->ppmu_MIN_ICLAMP);

        // Check the IClamps against their minimum separation constraint.

        if ((maxIClamp - minIClamp) < constants->ppmu_ICLAMP_DIFF_MIN )
        {
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,	"VI_MAX_ICLAMP - VI_MIN_ICLAMP difference out of range.",
						  UTL_VOID, NO_SITES,
						  ppmuPM->GetPropertyName( VI_PR_ICLAMP_MIN ), FloatS(maxIClamp),
						  ppmuPM->GetPropertyName( VI_PR_ICLAMP_MAX ), FloatS(minIClamp),
						  "Min separation constraint", FloatS( constants->ppmu_ICLAMP_DIFF_MIN ),
						  __FILE__, __LINE__);

		return false;
	}
  }
  else
  {       // The clamps are not single valued, we have to iterate:
	  utl_IPinMLIter      pIter;
	  utl_IRFloatM1DIter  maxiter (st.Iclampmax, pIter);
	  utl_IRFloatM1DIter  miniter (st.Iclampmin, pIter);

	  for ( pIter = pins.Begin(); !pIter.End(); pIter++ )
	  {
		maxIClamp = std::max(std::min(*maxiter, constants->ppmu_MAX_ICLAMP), constants->ppmu_MIN_ICLAMP);
		minIClamp = std::max(std::min(*miniter, constants->ppmu_MAX_ICLAMP), constants->ppmu_MIN_ICLAMP);

		// Check the IClamps against their minimum separation constraint.

		if ( (maxIClamp - minIClamp) < constants->ppmu_MIN_ICLAMP )
		{
			  UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_MAX_ICLAMP - VI_MIN_ICLAMP difference out of range.", *pIter,
							  ppmuPM->GetPropertyName( VI_PR_ICLAMP_MIN ), FloatS(minIClamp),
							  ppmuPM->GetPropertyName( VI_PR_ICLAMP_MAX ), FloatS(maxIClamp),
							  "Min separation constraint", FloatS( constants->ppmu_ICLAMP_DIFF_MIN ), __FILE__, __LINE__);
			  return false;
		}
	  }
  }

  if ( DEBUG_FLAG ) printf( "\n" );

  return true;
}

//
// Validate the IClamps against constraints
//
bool XS_PPMU_PR_FORCEV_SETUP_HW::ValidateIClamps(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  double maxIClamp;
  double minIClamp;

  // First, check whether the IClamps have been properly disabled.

  if ((st.Iclampmin == UTL_VOID) || (st.Iclampmax == UTL_VOID)) {
        if ((st.Iclampmin != UTL_VOID) || (st.Iclampmax != UTL_VOID)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_ICLAMP_MIN and VI_ICLAMP_MAX mismatch (both must set to either valid values or UTL_VOID).",
                            UTL_VOID, NO_SITES,
                            ppmuPM->GetPropertyName(VI_PR_ICLAMP_MIN), st.Iclampmin,
                            ppmuPM->GetPropertyName(VI_PR_ICLAMP_MAX), st.Iclampmax,
                            __FILE__, __LINE__);
            return false;
        }

        return true;
  }

  // Check the IClamps against their ranges constraints.

  if ( ! properties->common_ppmu_ICLAMP_MAX->Validate(hw_type, st.Iclampmax[pin_index])
             || ! properties->common_ppmu_ICLAMP_MIN->Validate(hw_type, st.Iclampmin[pin_index]))
      return false;

  // The clamps may not be single valued for all sites, we have to iterate:

  SiteIter siter;

  for (siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      maxIClamp = std::max(std::min(st.Iclampmax[*siter][pin_index], constants->ppmu_MAX_ICLAMP), constants->ppmu_MIN_ICLAMP);
      minIClamp = std::max(std::min(st.Iclampmin[*siter][pin_index], constants->ppmu_MAX_ICLAMP), constants->ppmu_MIN_ICLAMP);

      // Check the IClamps against their minimum separation constraint.

      if ( (maxIClamp - minIClamp) < constants->ppmu_ICLAMP_DIFF_MIN ) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.",
                          hw_type,                        // hardware type
                          ppmuPM->GetPropertyName(VI_PR_ICLAMP_MIN), FloatS(minIClamp),
                          ppmuPM->GetPropertyName(VI_PR_ICLAMP_MAX), FloatS(maxIClamp),
                          "Min separation constraint", FloatS( constants->ppmu_ICLAMP_DIFF_MIN ),
                          __FILE__, __LINE__);

          return false;
      }
  }

  if ( DEBUG_FLAG ) printf( "\n" );

  return true;
}


// 	The structure-based properties have no cache unless the developer implements one.
// 	The description needs also UTL_PROPERTY_WITHOUT_GLOBAL_SS if the system
// 	features a bus sequencer (X-series) and for some reason this particular instrument does
// 	not support it (X-series digital) or this property does read-modify-write.
//
// 	Validation against pins. The structure-based properties need to have this because the system does not know to which
// 	properties the structure members correspond.
//
bool XS_PPMU_PR_FORCEV_SETUP_HW::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st =(const UTL_VI_FORCEV_SETUP_STRUCT&) value;

  if ( DEBUG_FLAG ) printf("\t\tinside UTL_VI_FORCEV_SETUP_STRUCT Validate : Task %d\n", st.Task );

  // Call the validate methods of the atomic properties. Note that this should be done through the Property Manager so that it
  // can save the values into the property cache in the  event of data entry when the Write method will not be called.
  //
  switch( st.Task )
	{
	case	UTL_VI_FORCEV_TASK :
	  {
		return ValidateVForce(pins, st);
	  }
	case	UTL_VI_FORCEV_WITH_RANGE_TASK :
	  {
		return ValidateVForceAndRange(pins, st);
	  }
	case	UTL_VI_FORCEV_WITH_CLAMPS_TASK :
	  {
		// set clamps uses forceV setup so this
		//needs to be done inside the switch since set clamps doesn't have a range or voltage
		if (! ValidateVForceAndRange(pins, st)) {
		    return false;
		}

		return ValidateIClamps(pins, st);
	  }
	case	UTL_VI_SET_ICLAMPS_TASK :
	  {
		return ValidateIClamps(pins, st);
	  }
	default:
	  {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (FORCEV_SETUP)", 
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false; 
	  }
	}
	
  return false;
}

// Validation against hardware types. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.    
//
bool XS_PPMU_PR_FORCEV_SETUP_HW::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

  if ( DEBUG_FLAG ) printf("\t\tinside UTL_VI_FORCEV_SETUP_STRUCT Validate  hw_type : Task %d\n", st.Task );

  // Call the validate methods of the atomic properties, for which 
  // there have to be global references:
  //
  switch( st.Task )
	{
	case UTL_VI_FORCEV_TASK:
	  {
		return properties->common_ppmu_VFORCE->Validate(VI_PR_VFORCE, st.Vforce[ pin_index ] );
	  }
	case	UTL_VI_FORCEV_WITH_RANGE_TASK :
	  {
		return ValidateVForceAndRange(hw_type, pin_index, st);
	  }
	case	UTL_VI_FORCEV_WITH_CLAMPS_TASK :
	  {
		if (! ValidateVForceAndRange(hw_type, pin_index, st))
		    return false;

		return ValidateIClamps(hw_type, pin_index, st);

	  }
	case	UTL_VI_SET_ICLAMPS_TASK :
	  {
	        return ValidateIClamps(hw_type, pin_index, st);
	  }
	default:
	  {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (FORCEV_SETUP)", 
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false; 
	  }
	}
  return false;
}

// create the list of hardware interactions broken up into stages, which will be written to the hardware by successive calls to the write method
void XS_PPMU_PR_FORCEV_SETUP_HW::createLocalHWInteractions (const utl_IPinML* pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

  // move whatever data will be necessary from UTL_GENERIC_STRUCT to PPMU_USER_DATA struct
  userData->Vforce = st.Vforce;
  // NEED to set the boolean flag "Indicates if clamps have been programmed for the given pins"
  // create an iterator to run through whatever is in the taskTable for one task
  vector<PPMU_HW_WRITE_READ*>::iterator hwInteractionIter;
  PPMU_HW_WRITE_READ* tmpWR;

  for  (hwInteractionIter = taskTable[st.Task]->begin();
		hwInteractionIter != taskTable[st.Task]->end();
		hwInteractionIter++) {
	tmpWR = *hwInteractionIter;

	// call the function associated with the register which knows how to configure the pins and userData for an evWrite or evRead will
	(tmpWR->pt2RegBitFunc) (pins, userData, tmpWR);
	
	// put this into the hw interactions list to be executed later
	hwInteractionsList->push_back(tmpWR);
  }
  // note: did not do redundancy checks.  They could be done here or potentially in the bit_config methods
}

//
// Show the string for the FORCEV task
//
#define SHOW_FORCEV_TASK(task) \
  (((task) == UTL_VI_FORCEV_TASK) ? "UTL_VI_FORCEV_TASK": \
    (((task) == UTL_VI_FORCEV_WITH_RANGE_TASK) ? "UTL_VI_FORCEV_WITH_RANGE_TASK": \
      (((task) == UTL_VI_FORCEV_WITH_CLAMPS_TASK) ? "UTL_VI_FORCEV_WITH_CLAMPS_TASK": "")))

//
//      Update the Software Caches to put in sync with hardware.
//
void XS_PPMU_PR_FORCEV_SETUP_HW::WriteCache(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{

    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&) value;
    utl_IPinMLIter        pIter;
    double maxIClamp;
    double minIClamp;

    if ( DEBUG_FLAG ) printf("\t\tinside UTL_VI_FORCEV_SETUP_STRUCT WriteCache : Task %d\n", st.Task );

    switch ( st.Task ) {
        case UTL_VI_FORCEV_TASK :
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {          // This is similar to the above, just adding the clamp processing.

            utl_IRFloatM1DIter  vForceIter( st.Vforce, pIter );
            utl_IRFloatM1DIter  iClampMaxIter( st.Iclampmax, pIter );
            utl_IRFloatM1DIter  iClampMinIter( st.Iclampmin, pIter );

            if ( DEBUG_FLAG ) {
                cout << "\t\tinside UTL_VI_FORCEV_SETUP_STRUCT Write : case " << SHOW_FORCEV_TASK(st.Task) << endl;
            }

            for (pIter = pins.Begin(); !pIter.End(); pIter++)     {
                  int instance    = (*pIter).GetInstance();

                  properties->common_ppmu_FORCE_TYPE->SetCache( instance, VI_FORCE_V );
                  properties->common_ppmu_VFORCE->SetCache( instance, *vForceIter );
                  //properties->common_ppmu_VFORCE_RANGE->SetCache( instance, v_range );          //      range doesn't change

                  if (st.Task == UTL_VI_FORCEV_WITH_CLAMPS_TASK) {
                      if ((st.Iclampmax == UTL_VOID) && (st.Iclampmin == UTL_VOID)) {
                          maxIClamp = constants->ppmu_MAX_ICLAMP;
                          minIClamp = constants->ppmu_MIN_ICLAMP;
                      }
                      else {
                          maxIClamp = std::max(std::min(*iClampMaxIter, constants->ppmu_MAX_ICLAMP), constants->ppmu_MIN_ICLAMP);
                          minIClamp = std::max(std::min(*iClampMinIter, constants->ppmu_MAX_ICLAMP), constants->ppmu_MIN_ICLAMP);
                      }

                      properties->common_ppmu_ICLAMP_MAX->SetCache( instance, maxIClamp );        //      clamp is software only.
                      properties->common_ppmu_ICLAMP_MIN->SetCache( instance, minIClamp );        //      clamp is software only

#ifdef   SHOW_WORK
                      printf( "\t\tIn UTL_VI_FORCEV_WITH_CLAMPS_TASK : instance %d : clamp_lo  %.5f  clamp_hi  %.5f  vforce  %.5f  vrange  %.5f\n",
                              instance, minIClamp, maxIClamp, *vForceIter, v_range );
#endif
                  }
                  else {
#ifdef   SHOW_WORK
                      printf( "\t\tIn %s : instance %d : vforce  %.5f  vrange  %.5f\n",
                              SHOW_FORCEV_TASK(st.Task), instance, *vForceIter, v_range );
#endif
                  }
            }
            break;
        }
        case UTL_VI_SET_ICLAMPS_TASK: {
            utl_IRFloatM1DIter  iClampMaxIter( st.Iclampmax, pIter );
            utl_IRFloatM1DIter  iClampMinIter( st.Iclampmin, pIter );

            if ( DEBUG_FLAG ) printf("\t\tinside UTL_VI_FORCEV_SETUP_STRUCT Write : case UTL_VI_SET_ICLAMPS_TASK \n");

            for ( pIter = pins.Begin(); !pIter.End(); pIter++ ) {
                  int instance    = (*pIter).GetInstance();

                  if ((st.Iclampmax == UTL_VOID) && (st.Iclampmin == UTL_VOID)) {
                      maxIClamp = constants->ppmu_MAX_ICLAMP;
                      minIClamp = constants->ppmu_MIN_ICLAMP;
                  }
                  else {
                      maxIClamp = std::max(std::min(*iClampMaxIter, constants->ppmu_MAX_ICLAMP), constants->ppmu_MIN_ICLAMP);
                      minIClamp = std::max(std::min(*iClampMinIter, constants->ppmu_MAX_ICLAMP), constants->ppmu_MIN_ICLAMP);
                  }

                  properties->common_ppmu_ICLAMP_MAX->SetCache( instance, maxIClamp );        //      clamp is software only.
                  properties->common_ppmu_ICLAMP_MIN->SetCache( instance, minIClamp );        //      clamp is software only

#ifdef  SHOW_WORK
                  printf( "\t\tIn UTL_VI_SET_ICLAMPS_TASK : instance %d : clamp_lo  %.5f  clamp_hi  %.5f  iforce  %.5f  irange  %.5f\n",
                                  instance, minIClamp, maxIClamp, -999.0, v_range );
#endif
            }
            break;
        }
    }
}

//
// First time through, figure out what you are going to do and create the HWInteractions structs
// Fill in the number of times you need to be called ( SetNumStages(x) )
// After the first time, the next calls to this method will actually perform the writes to the HW
//
void XS_PPMU_PR_FORCEV_SETUP_HW::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("XS_PPMU_PR_FORCEV_SETUP_HW::Write", __FILE__, __LINE__, 0);

  if (GetNumStages() == 0) {
	// first get the pins into the state expected by the user, i.e. the state where FORCEV will work
	// if the user interface design intent is not to put the pin(s) into the correct states, then this statement can be skipped
	//xsPPMUDriver->createStateChangeHWInteractions(&pins, PPMUEnabled, userData, hwInteractionsList);

	// Now that all register writes to put the pin into the correct state,
	// add specific HW writes for this property, e.g voltage value
	createLocalHWInteractions(&pins, value);

	// All writes have been added to the list, now they need to be broken up into stages
	hwInteractionStages = xsPPMUDriver->ppmuUtil->splitIntoStages(hwInteractionsList);
	
	// get the number of stages from the HWInteraction info and tell the base class how many stages you have,
	// so the calling property will know how many times to call the Write() method for this instrument/property
	SetNumStages(hwInteractionStages->size());
	
	currentStage = 0; //can eliminate keeping track of which stage by always writing the 0th element of hwInteractionStages, then erasing it.

	//clean up the hwInteractionsList so it is ready for the next call
	//all of the information has been moved into stages, so don't need this information anymore
	hwInteractionsList->clear();

	if (GetNumStages() == 0) {
	    // No hardware interactions necessary. Just write the cache.
	    WriteCache(pins, value);
	}

	return;
  }
  else {
	// send the set of HWInteractions for the current stage
	xsPPMUDriver->ppmuUtil->writeStage( hwInteractionStages->at(currentStage) );
	
	// check to see if this is the last stage
	if ((GetNumStages() - 1) != currentStage) {
	  currentStage++; // it isn't so increment the current stage number
	}
	else { // that was the last stage, so cleanup and set the caches
	  SetNumStages(0);  // tell everyone you are done

	  WriteCache(pins, value);
	
	  // Now that the caches are updated, need to deal with any time remaining on the post timer of the last stage
	  // get the post timer from the last stage written
	  PPMU_TIMER *tmpTimer = hwInteractionStages->at(currentStage)->postTimer;
	  
	  if ( tmpTimer->getPolling() ) { // check to see if polling will help
		tmpTimer->wait(); // fire off the polling loop and wait until it is done before proceeding
	  }
	  else {
		DelayManager->QueueSystemDelay( tmpTimer->remaining() ); // polling will not help, we just have to wait, so move the time to the system Delay manager
		tmpTimer->clear(); // clear out the remaining time, so this timer can be re-used.
	  }
	  hwInteractionStages->clear(); // clear out the hwInteractionStages so there aren't any left over for next time around.
	}
  }
  return;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	force CURRENT setup - called by GLOBAL_VI_PPMU_PR_FORCEI_SETUP in /vobs/idrivers/vi/common/global_vi.cpp
//

class XS_PPMU_PR_FORCEI_SETUP: public UTL_PROPERTY_STRUCT_PINML 		// This property implements the force voltage setup
{
public:
  XS_PPMU_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) 	{}
};


XS_PPMU_PR_FORCEI_SETUP_HW::XS_PPMU_PR_FORCEI_SETUP_HW (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER* ppmuDriver) 
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) 
{
  xsPPMUDriver = ppmuDriver;
  constants = xsPPMUDriver->constants;
  properties = xsPPMUDriver->properties;

  SetNumStages(0); // initialize the numstages in the base class so first time through, will work.
  
  // create the vector that will be used to build all hw interactions prior to their being broken up into stages
  hwInteractionsList = new PPMU_HW_WRITE_READ_LIST;
  
  
  userData = new PPMU_USER_DATA; // takes data from UTL_GENERIC_STRUCT and puts it into a common form which can be passed by any sub-driver to the generic register bit filler function
  
  for (int taskIdx = 0; taskIdx < UTL_VI_FORCEI_NUM; taskIdx++) {
      for (int variantIdx = 0; variantIdx < PPMU_FORCEI_TASK_VARIANT_NUM; variantIdx++ ) {
          for (int changeIdx = 0; changeIdx < PPMU_FORCEI_TASK_CHANGE_VARIANT_NUM; changeIdx++) {
              taskTable[taskIdx][variantIdx][changeIdx] = NULL;
          }
      }
  }
  //Create the register sequences necessary to perform the hw writes required by this driver

  // UTL_VI_FORCEI_TASK and UTL_VI_FORCEI_WITH_RANGE_TASK

  // IFORCE and IRANGE Unchanged
  PPMU_HW_WRITE_READ_LIST *task = new PPMU_HW_WRITE_READ_LIST;  //
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL, new IntM1D(1, EVr_PPMU_VMEAS_MODE),EVr_PPMU_VMEAS_MODE , xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // Set to Voltage Measure mode
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPMUFI                                                        , xsPPMUDriver->PEPPMUFI_BIT_CONFIG      ) ); // pins and values will always come from the user and will be stored in userData
  // what about current range dependent analog settling delay?  Do I need to add a method for calculating delay instead of using a fixed value in the register definition struct?
  taskTable[UTL_VI_FORCEI_TASK]			  [PPMU_FORCEI_TASK_DEFAULT][PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED] = task;
  taskTable[UTL_VI_FORCEI_WITH_RANGE_TASK][PPMU_FORCEI_TASK_DEFAULT][PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED] = task;

  // IFORCE and IRANGE Changed
  task = new PPMU_HW_WRITE_READ_LIST;
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), EVr_PPMU_DISABLE      , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Should this be moved to the XS_PPMU_DRIVER state manager?
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), EVr_PPMU_IFORCE_MODE  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); //
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR , new IntM1D(1)                        , xsPPMUDriver->PPMUCR_BIT_CONFIG_IRANGE ) ); // user's range
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPMUFI                                                        , xsPPMUDriver->PEPPMUFI_BIT_CONFIG      ) ); // pins and values will always come from the user and will be stored in userData
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), EVr_PPMU_ENABLE       , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Unison does not switch to HIZ mode if current is 0 like enVision does.  Instead the user explicitly must put it in that mode
  // what about current range dependent analog settling delay?  Do I need to add a method for calculating delay instead of using a fixed value in the register definition struct?
  taskTable[UTL_VI_FORCEI_TASK]			  [PPMU_FORCEI_TASK_DEFAULT][PPMU_FORCEI_TASK_MODE_RANGE_CHANGED] = task;
  taskTable[UTL_VI_FORCEI_WITH_RANGE_TASK][PPMU_FORCEI_TASK_DEFAULT][PPMU_FORCEI_TASK_MODE_RANGE_CHANGED] = task;

  // UTL_VI_FORCEI_WITH_CLAMPS_TASK

  // FORCEI with VCH and VCL set to values.

  // IFORCE and IRANGE Unchanged
  task = new PPMU_HW_WRITE_READ_LIST;  // the register sequence is the same as UTL_VI_FORCEI_TASK  so just use the same task
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL, new IntM1D(1, EVr_PPMU_VMEAS_MODE),EVr_PPMU_VMEAS_MODE , xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // Set to Voltage Measure mode
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), 0x80                  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // turn off the Vclamp
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPMUFI                                                        , xsPPMUDriver->PEPPMUFI_BIT_CONFIG      ) ); // pins and values will always come from the user and will be stored in userData
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCH                                                          , xsPPMUDriver->PEPPCH_BIT_CONFIG        ) ); // always use user values, or values from cache
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCL                                                          , xsPPMUDriver->PEPPCL_BIT_CONFIG        ) ); // always use user values, or values from cache
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), 0xC0                  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // turn on the Vclamp
  taskTable[UTL_VI_FORCEI_WITH_CLAMPS_TASK][PPMU_FORCEI_TASK_DEFAULT][PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED] = task; // if in the future, a different register sequence is required, just add it

  // IFORCE and IRANGE Changed
  task = new PPMU_HW_WRITE_READ_LIST;  // the register sequence is the same as UTL_VI_FORCEI_TASK  so just use the same task
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), 0x80                  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // turn off the Vclamp
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), EVr_PPMU_DISABLE      , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Should this be moved to the XS_PPMU_DRIVER state manager?
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), EVr_PPMU_IFORCE_MODE  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); //
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR , new IntM1D(1)                        , xsPPMUDriver->PPMUCR_BIT_CONFIG_IRANGE ) ); // user's range
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPMUFI                                                        , xsPPMUDriver->PEPPMUFI_BIT_CONFIG      ) ); // pins and values will always come from the user and will be stored in userData
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCH                                                          , xsPPMUDriver->PEPPCH_BIT_CONFIG        ) ); // always use user values, or values from cache
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCL                                                          , xsPPMUDriver->PEPPCL_BIT_CONFIG        ) ); // always use user values, or values from cache
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), 0xC0                  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // turn on the Vclamp
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), EVr_PPMU_ENABLE       , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Unison does not switch to HIZ mode if current is 0 like enVision does.  Instead the user explicitly must put it in that mode
  taskTable[UTL_VI_FORCEI_WITH_CLAMPS_TASK][PPMU_FORCEI_TASK_DEFAULT][PPMU_FORCEI_TASK_MODE_RANGE_CHANGED] = task; // if in the future, a different register sequence is required, just add it

  // FORCEI with VCH and VCL disabled

  // IFORCE and IRANGE Unchanged
  task = new PPMU_HW_WRITE_READ_LIST;
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL, new IntM1D(1, EVr_PPMU_VMEAS_MODE),EVr_PPMU_VMEAS_MODE , xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // Set to Voltage Measure mode
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), 0x80                  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // turn off the Vclamp
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPMUFI                                                        , xsPPMUDriver->PEPPMUFI_BIT_CONFIG      ) ); // pins and values will always come from the user and will be stored in userData
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCH_INT, new IntM1D(1, 0xFFFF), 0xFFFF              , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Set Disabled VCH to FS Max Value
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCL_INT, new IntM1D(1, 0x0000), 0x0000              , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Set Disabled VCL to FS Min Value

  taskTable[UTL_VI_FORCEI_WITH_CLAMPS_TASK][PPMU_FORCEI_TASK_CLAMPS_DISABLED][PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED] = task; // if in the future, a different register sequence is required, just add it

  // IFORCE and IRANGE Changed
  task = new PPMU_HW_WRITE_READ_LIST;
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), 0x80                  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // turn off the Vclamp
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), EVr_PPMU_DISABLE      , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Should this be moved to the XS_PPMU_DRIVER state manager?
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), EVr_PPMU_IFORCE_MODE  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); //
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR , new IntM1D(1)                        , xsPPMUDriver->PPMUCR_BIT_CONFIG_IRANGE ) ); // user's range
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPMUFI                                                        , xsPPMUDriver->PEPPMUFI_BIT_CONFIG      ) ); // pins and values will always come from the user and will be stored in userData
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCH_INT, new IntM1D(1, 0xFFFF), 0xFFFF              , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Set Disabled VCH to FS Max Value
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCL_INT, new IntM1D(1, 0x0000), 0x0000              , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Set Disabled VCL to FS Min Value
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), EVr_PPMU_ENABLE       , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Unison does not switch to HIZ mode if current is 0 like enVision does.  Instead the user explicitly must put it in that mode

  taskTable[UTL_VI_FORCEI_WITH_CLAMPS_TASK][PPMU_FORCEI_TASK_CLAMPS_DISABLED][PPMU_FORCEI_TASK_MODE_RANGE_CHANGED] = task; // if in the future, a different register sequence is required, just add it

  // UTL_VI_SET_VCLAMPS_TASK

  // Set Clamps to Value
  task = new PPMU_HW_WRITE_READ_LIST;  //
  // this doesn't seem like a good idea, but it is how enVision does it.  need to look at the feasibility of changing the vclamps without disabling them first.
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), 0x80                  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // turn off the Vclamp
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCH                                                          , xsPPMUDriver->PEPPCH_BIT_CONFIG        ) ); // always use user values, or values from cache
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCL                                                          , xsPPMUDriver->PEPPCL_BIT_CONFIG        ) ); // always use user values, or values from cache
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), 0xC0                  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // turn on the Vclamp
  taskTable[UTL_VI_SET_VCLAMPS_TASK][PPMU_FORCEI_TASK_DEFAULT][PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED] = task;

  // Disable VCH and VCL
  task = new PPMU_HW_WRITE_READ_LIST;  //
  // this doesn't seem like a good idea, but it is how enVision does it.  need to look at the feasibility of changing the vclamps without disabling them first.
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1), 0x80                  , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // turn off the Vclamp
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCH_INT, new IntM1D(1, 0xFFFF), 0xFFFF             , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Set Disabled VCH to FS Max Value
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPPCL_INT, new IntM1D(1, 0x0000), 0x0000             , xsPPMUDriver->GENERIC_INT_BIT_CONFIG   ) ); // Set Disabled VCL to FS Min Value
  taskTable[UTL_VI_SET_VCLAMPS_TASK][PPMU_FORCEI_TASK_CLAMPS_DISABLED][PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED] = task;
}

//
// Validate the IFORCE value against constraints.
//
bool XS_PPMU_PR_FORCEI_SETUP_HW::ValidateIForce(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  utl_IPinMLIter pIter;
  double Iforce;

  if (!properties->common_ppmu_IFORCE->Validate(pins, st.Iforce))
    return false;

  if ((st.Iforce.GetDataConfig() == SV_SCALAR_S)) {
    Iforce = st.Iforce.GetScalarValue();
    utl_IPinMLIter pIter;
    for ( pIter = pins.Begin(); !pIter.End(); pIter++ ) {
      int inst = (*pIter).GetInstance();
      if (properties->common_ppmu_CONNECT_PATH->GetCache(inst) != UTL::VI_DISCONNECTED &&
          properties->common_ppmu_HS_CONNECT_MODE->GetCache(inst) == UTL::VI_MODE_VM) { 
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Cannot force current if the connect mode is VM (Volt Meter).",
                        *pIter,                 // pin/site info
                        ppmuPM->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
                        __FILE__, __LINE__);
        return false;
      }
    }
  } else {
    utl_IRFloatM1DIter  forceIter (st.Iforce, pIter);
    for ( pIter = pins.Begin(); !pIter.End(); pIter++ ) {
      Iforce = *forceIter;
      int inst = (*pIter).GetInstance();
      if (properties->common_ppmu_CONNECT_PATH->GetCache(inst) != UTL::VI_DISCONNECTED &&
          properties->common_ppmu_HS_CONNECT_MODE->GetCache(inst) == UTL::VI_MODE_VM) { 
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Cannot force current if the connect mode is VM (Volt Meter).",
                        *pIter,                 // pin/site info
                        ppmuPM->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
                        __FILE__, __LINE__);

        return false;
      }
    }
  }
  return true;
}
XS_PPMU_PR_FORCEI_SETUP_HW::~XS_PPMU_PR_FORCEI_SETUP_HW()
{
	for (int taskIdx = 0; taskIdx < UTL_VI_FORCEI_NUM; taskIdx++) {
		for (int variantIdx = 0; variantIdx < PPMU_FORCEI_TASK_VARIANT_NUM; variantIdx++ ) {
			for (int changeIdx = 0; changeIdx < PPMU_FORCEI_TASK_CHANGE_VARIANT_NUM; changeIdx++) {
				if (  	taskIdx == UTL_VI_FORCEI_TASK 			  && variantIdx==PPMU_FORCEI_TASK_DEFAULT 		  && changeIdx==PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED
					||	taskIdx == UTL_VI_FORCEI_TASK 			  && variantIdx==PPMU_FORCEI_TASK_DEFAULT 		  && changeIdx==PPMU_FORCEI_TASK_MODE_RANGE_CHANGED
					||	taskIdx == UTL_VI_FORCEI_WITH_CLAMPS_TASK && variantIdx==PPMU_FORCEI_TASK_DEFAULT 		  && changeIdx==PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED
					||	taskIdx == UTL_VI_FORCEI_WITH_CLAMPS_TASK && variantIdx==PPMU_FORCEI_TASK_DEFAULT 		  && changeIdx==PPMU_FORCEI_TASK_MODE_RANGE_CHANGED
					||	taskIdx == UTL_VI_FORCEI_WITH_CLAMPS_TASK && variantIdx==PPMU_FORCEI_TASK_CLAMPS_DISABLED && changeIdx==PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED
					||	taskIdx == UTL_VI_FORCEI_WITH_CLAMPS_TASK && variantIdx==PPMU_FORCEI_TASK_CLAMPS_DISABLED && changeIdx==PPMU_FORCEI_TASK_MODE_RANGE_CHANGED
					||	taskIdx == UTL_VI_SET_VCLAMPS_TASK 		  && variantIdx==PPMU_FORCEI_TASK_DEFAULT 		  && changeIdx==PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED
					||	taskIdx == UTL_VI_SET_VCLAMPS_TASK 		  && variantIdx==PPMU_FORCEI_TASK_CLAMPS_DISABLED && changeIdx==PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED )
				{
					if ( taskTable[taskIdx][variantIdx][changeIdx] != NULL )
					{
						Clear_PPMU_HW_WRITE_READ_LIST(taskTable[taskIdx][variantIdx][changeIdx]);
						taskTable[taskIdx][variantIdx][changeIdx] = NULL;
					}
				}
			}
		}
	}
	delete userData;
	delete hwInteractionsList;
}

//
// Validate the IFORCE value using the constraints and the current range value.
//

bool XS_PPMU_PR_FORCEI_SETUP_HW::ValidateIForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
    double Iforce;
    double Irange;
  utl_IPinMLIter pIter;

    // First, validate Iforce and Irange against their range constraints

    if (!properties->common_ppmu_IFORCE->Validate(pins, st.Iforce) || 
        !properties->common_ppmu_IFORCE_RANGE->Validate(pins, st.Irange))
      return false;

    // Check whether the Iforce and Irange are single-valued for improved performance:

    if ((st.Iforce.GetDataConfig() == SV_SCALAR_S) && (st.Irange.GetDataConfig() == SV_SCALAR_S)) {
        Iforce = st.Iforce.GetScalarValue();
        Irange = st.Irange.GetScalarValue();

        // Validate the Iforce value against the Irange value.

        if (fabs(Iforce) > (fabs(Irange) + std::numeric_limits<double>::epsilon()))
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current is out of range.",
                            UTL_VOID,                       // no pin
                            NO_SITES,                       // no sites
                            ppmuPM->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
                            ppmuPM->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(Irange),
                          __FILE__, __LINE__);
          return false;
        }
    for ( pIter = pins.Begin(); !pIter.End(); pIter++ ) {
      int inst = (*pIter).GetInstance();
      if (properties->common_ppmu_CONNECT_PATH->GetCache(inst) != UTL::VI_DISCONNECTED &&
          properties->common_ppmu_HS_CONNECT_MODE->GetCache(inst) == UTL::VI_MODE_VM) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Cannot force current if the connect mode is VM (Volt Meter).",
                        *pIter,                 // pin/site info
                        ppmuPM->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
                        ppmuPM->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(Irange),
                        __FILE__, __LINE__);

        return false;
      }
    }
    }
    else { // The Iforce and Irange are not single valued, we have to iterate:
        utl_IRFloatM1DIter  forceIter (st.Iforce, pIter);
        utl_IRFloatM1DIter  rangeIter (st.Irange, pIter);

        for ( pIter = pins.Begin(); !pIter.End(); pIter++ )
        {
            Iforce = *forceIter;
            Irange = *rangeIter;

            // Validate the Iforce value against the Irange value.

            if (fabs(Iforce) > (fabs(Irange) + std::numeric_limits<double>::epsilon()))
            {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current is out of range.",
                                *pIter,                 // pin/site info
                                ppmuPM->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
                                ppmuPM->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(Irange),
                                __FILE__, __LINE__);

                return false;
            }
      int inst = (*pIter).GetInstance();
      if (properties->common_ppmu_CONNECT_PATH->GetCache(inst) != UTL::VI_DISCONNECTED &&
          properties->common_ppmu_HS_CONNECT_MODE->GetCache(inst) == UTL::VI_MODE_VM) { 
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Cannot force current if the connect mode is VM (Volt Meter).",
                        *pIter,                 // pin/site info
                        ppmuPM->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
                        ppmuPM->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(Irange),
                        __FILE__, __LINE__);

        return false;
      }
    }
  }
    return true;
}

//
// Validate the IFORCE value using the constraints and the current range value.
//

bool XS_PPMU_PR_FORCEI_SETUP_HW::ValidateIForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
    double Iforce;
    double Irange;

    // First validate against Iforce and Irange against their range constraints

    if ( ! properties->common_ppmu_IFORCE->Validate(hw_type, st.Iforce[pin_index])
                        || ! properties->common_ppmu_IFORCE_RANGE->Validate(hw_type, st.Irange[pin_index]))
                return false;

    // The Iforce and Irange may may vary per site, we have to iterate:
    SiteIter siter;

    for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        Iforce = st.Iforce[*siter][pin_index];
        Irange = st.Irange[*siter][pin_index];

        // Validate the Iforce value against the Irange value.

        if (fabs(Iforce) > (fabs(Irange) + std::numeric_limits<double>::epsilon()))
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current is out of range.",
                            hw_type,                 // hardware type
                            ppmuPM->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
                            ppmuPM->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(Irange),
                            __FILE__, __LINE__);

            return false;
        }
  }
  return true;
}

//
// Validate the VClamps against constraints.
//

bool XS_PPMU_PR_FORCEI_SETUP_HW::ValidateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st)const
{


  double maxVClamp;
  double minVClamp;

  // First, check whether the Vclamps are disabled properly

  if ((st.Vclampmin == UTL_VOID) || (st.Vclampmax == UTL_VOID)) {
        if ((st.Vclampmin != UTL_VOID) || (st.Vclampmax != UTL_VOID)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_VCLAMP_MIN and VI_VCLAMP_MAX mismatch (both must be set to either valid values or UTL_VOID).",
                            UTL_VOID,                       // no pin
                            NO_SITES,                       // no sites
                            ppmuPM->GetPropertyName(VI_PR_VCLAMP_MIN), st.Vclampmin,
                            ppmuPM->GetPropertyName(VI_PR_VCLAMP_MAX), st.Vclampmax,
                            __FILE__, __LINE__);
            return false;
        }
        return true;
  }

  // Validate VClamps against their range constraints

  if (!properties->common_ppmu_VCLAMP_MIN->Validate(pins, st.Vclampmin) || 
      !properties->common_ppmu_VCLAMP_MAX->Validate(pins, st.Vclampmax))
    return false;

  // Check if VClamps are single-valued for improved performance:

  if (st.Vclampmin.GetDataConfig() == SV_SCALAR_S && st.Vclampmax.GetDataConfig() == SV_SCALAR_S) {
	  maxVClamp = std::max(std::min(st.Vclampmax.GetScalarValue(), constants->ppmu_MAX_VCLAMP_HI), constants->ppmu_MIN_VCLAMP_HI);
	  minVClamp = std::max(std::min(st.Vclampmin.GetScalarValue(), constants->ppmu_MAX_VCLAMP_LO), constants->ppmu_MIN_VCLAMP_LO);

	  // Validate against VClamps against their minimum separation constraint.

	  if ( (maxVClamp - minVClamp) < constants->ppmu_VCLAMP_DIFF_MIN ) {
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,	"VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
				UTL_VOID,			// no pin
				NO_SITES,			// no sites
				ppmuPM->GetPropertyName(VI_PR_VCLAMP_MIN), FloatS(minVClamp),
				ppmuPM->GetPropertyName(VI_PR_VCLAMP_MAX), FloatS(maxVClamp),
				"Min separation constraint", FloatS( constants->ppmu_VCLAMP_DIFF_MIN ),
				__FILE__, __LINE__);

		return false;
	}
  }
  else {// The clamps are not single valued, we have to iterate:
	utl_IPinMLIter      pIter;
	utl_IRFloatM1DIter  maxIter (st.Vclampmax, pIter);
	utl_IRFloatM1DIter  minIter (st.Vclampmin, pIter);

	for ( pIter = pins.Begin(); !pIter.End(); pIter++ ) {
		maxVClamp = std::max(std::min(*maxIter, constants->ppmu_MAX_VCLAMP_HI), constants->ppmu_MIN_VCLAMP_HI);
		minVClamp = std::max(std::min(*minIter, constants->ppmu_MAX_VCLAMP_LO), constants->ppmu_MIN_VCLAMP_LO);

		// Validate against VClamps their against minimum separation constraint.

		if ((maxVClamp - minVClamp) < constants->ppmu_VCLAMP_DIFF_MIN ) {
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
					*pIter,			// pin/site info
					ppmuPM->GetPropertyName(VI_PR_VCLAMP_MIN), FloatS(minVClamp),
					ppmuPM->GetPropertyName(VI_PR_VCLAMP_MAX), FloatS(maxVClamp),
					"Min separation constraint", FloatS( constants->ppmu_VCLAMP_DIFF_MIN ),
					__FILE__, __LINE__);

			return false;
		}
	}
  }

  return true;
}

//
// Validate the VClamps against constraints
//

bool XS_PPMU_PR_FORCEI_SETUP_HW::ValidateVClamps(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  double maxVClamp;
  double minVClamp;

  // First, check whether clamps are disabled properly

  if ((st.Vclampmin == UTL_VOID) || (st.Vclampmax == UTL_VOID)) {
        if ((st.Vclampmin != UTL_VOID) || (st.Vclampmax != UTL_VOID)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_VCLAMP_MIN and VI_VCLAMP_MAX mismatch (both must be set to either valid values or UTL_VOID).",
                            hw_type,                        // hardware type
                            ppmuPM->GetPropertyName(VI_PR_VCLAMP_MIN), st.Vclampmin,
                            ppmuPM->GetPropertyName(VI_PR_VCLAMP_MAX), st.Vclampmax,
                            __FILE__, __LINE__);
            return false;
        }

        return true;
  }

  // Validate VClamps against their range constraints

  if (! properties->common_ppmu_VCLAMP_MIN->Validate(hw_type, st.Vclampmin[pin_index])
            || ! properties->common_ppmu_VCLAMP_MAX->Validate(hw_type, st.Vclampmax[pin_index])) {
      return false;
  }

  // The clamps may not be single valued for all sites, we have to iterate:

  SiteIter siter;

  for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
  {
      maxVClamp = std::max(std::min(st.Vclampmax[*siter][pin_index], constants->ppmu_MAX_VCLAMP_HI), constants->ppmu_MIN_VCLAMP_HI);
      minVClamp = std::max(std::min(st.Vclampmin[*siter][pin_index], constants->ppmu_MAX_VCLAMP_LO), constants->ppmu_MIN_VCLAMP_LO);

      // Validate against VClamps against minimum separation constraint.

      if ((maxVClamp - minVClamp) < constants->ppmu_VCLAMP_DIFF_MIN )
      {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
                          hw_type,                        // hardware type
                          ppmuPM->GetPropertyName(VI_PR_VCLAMP_MIN), FloatS(minVClamp),
                          ppmuPM->GetPropertyName(VI_PR_VCLAMP_MAX), FloatS(maxVClamp),
                          "Min separation constraint", FloatS( constants->ppmu_VCLAMP_DIFF_MIN ),
                          __FILE__, __LINE__);

          return false;
      }
  }

  return true;
}


bool XS_PPMU_PR_FORCEI_SETUP_HW::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_FORCEI_SETUP_STRUCT& st =(const UTL_VI_FORCEI_SETUP_STRUCT&) value;

	if ( DEBUG_FLAG ) printf("\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Validate : Task %d\n", st.Task );

	//	Call the validate methods of the atomic properties. Note that this should be done through the Property Manager so that it
	//	can save the values into the property cache in the  event of data entry when the Write method will not be called.      
	//
	switch( st.Task )
	{
		case	UTL_VI_FORCEI_TASK :
		{
			return ValidateIForce(pins, st);;
		}
		case	UTL_VI_FORCEI_WITH_RANGE_TASK :
		{

			return ValidateIForceAndRange(pins, st);
		}
		case	UTL_VI_FORCEI_WITH_CLAMPS_TASK :
		{
			//	set clamps uses forceV setup so this
			//	needs to be done inside the switch since set clamps doesnt have a range or voltage
			//
			if ( ! ValidateIForceAndRange(pins, st)) {
				return false;
			}

			return ValidateVClamps(pins, st);
		}
		case	UTL_VI_SET_VCLAMPS_TASK :
		{
			return ValidateVClamps(pins, st);
		}
		default:
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (FORCEI_SETUP)", 
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false; 
		}
	}
	return false;
}



bool XS_PPMU_PR_FORCEI_SETUP_HW::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

	if ( DEBUG_FLAG ) printf("\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Validate  hw_type : Task %d\n", st.Task );

	// Call the validate methods of the atomic properties, for which 
	// there have to be global references:
	//
	switch( st.Task )
	{
		case UTL_VI_FORCEI_TASK:
		{
			return properties->common_ppmu_VFORCE->Validate(VI_PR_IFORCE, st.Iforce[ pin_index ] );
		}
		case	UTL_VI_FORCEI_WITH_RANGE_TASK :
		{
			return ValidateIForceAndRange(hw_type, pin_index, st);
		}
		case	UTL_VI_FORCEI_WITH_CLAMPS_TASK :
		{
			if (! ValidateIForceAndRange(hw_type, pin_index, st)) {
				return false;
			}

			return ValidateVClamps(hw_type, pin_index, st);

		}
		case	UTL_VI_SET_VCLAMPS_TASK :
		{
		        return ValidateVClamps(hw_type, pin_index, st);
		}
		default:
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (FORCEI_SETUP)", 
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false; 
		}
	}
	return false;
}

void XS_PPMU_PR_FORCEI_SETUP_HW::createLocalHWInteractions(const utl_IPinML *pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
  int variantIdx = PPMU_FORCEI_TASK_DEFAULT;                   // Default to default behavior
  int changeIdx = PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED;        // Default to mode and range unchanged.

  // move whatever data will be necessary from UTL_GENERIC_STRUCT to PPMU_USER_DATA struct
  userData->constants = constants;  // this is a pointer to the constants in xs_ppmu_driver.  They are needed to figure out the IRange
  userData->Iforce = st.Iforce;
  userData->Irange = st.Irange;

  if ((st.Task == UTL_VI_FORCEI_TASK) || (st.Task == UTL_VI_FORCEI_WITH_RANGE_TASK) || st.Task == UTL_VI_FORCEI_WITH_CLAMPS_TASK) {
      utl_IPinMLIter         pIter;
      utl_IRFloatM1DIter     rangeIter (userData->Irange, pIter);
      const PPMU_IRANGE_CONSTANTS* irangeConstants = NULL;

      for ( pIter = pins->Begin(); !pIter.End(); pIter++ ) {
          int   instance = (*pIter).GetInstance();
          irangeConstants = userData->constants->getIrangeConstants(*rangeIter);

          if ((properties->common_ppmu_FORCE_TYPE->GetCache( instance ) != UTL::VI_FORCE_I) ||
                          (properties->common_ppmu_IFORCE_RANGE->GetCache( instance ) != irangeConstants->ppmu_IRANGE)) {
              changeIdx = PPMU_FORCEI_TASK_MODE_RANGE_CHANGED;
              break;
          }
      }
  }
  if ((st.Task == UTL_VI_FORCEI_WITH_CLAMPS_TASK) || (st.Task == UTL_VI_SET_VCLAMPS_TASK)) {

      if ((st.Vclampmax == UTL_VOID) && (st.Vclampmin == UTL_VOID)) {
          variantIdx = PPMU_FORCEI_TASK_CLAMPS_DISABLED;      // Use the Disable Clamps Variant
      }
      else if ((st.Vclampmin.GetDataConfig() == SV_SCALAR_S) && (st.Vclampmax.GetDataConfig() == SV_SCALAR_S)) {

          // SPR 142489: If the VClamp value is outside of VClamp range. Set the Clamp to the nearest range limit value.
          int numPins = st.Vclampmax.GetSize();
          userData->VclampHi = FloatM1D(numPins, std::max(std::min(st.Vclampmax.GetScalarValue(), constants->ppmu_MAX_VCLAMP_HI), constants->ppmu_MIN_VCLAMP_HI));
          userData->VclampLo = FloatM1D(numPins, std::max(std::min(st.Vclampmin.GetScalarValue(), constants->ppmu_MAX_VCLAMP_LO), constants->ppmu_MIN_VCLAMP_LO));
      }
      else {
          double trunc_max;
          double trunc_min;

          // SPR 142489: If the VClamp value is outside of the VClamp range. Set the VClamp to the nearest range limit value.

          userData->VclampHi = st.Vclampmax;
          userData->VclampLo = st.Vclampmin;

          utl_IPinMLIter       pIter;
          utl_IRWFloatM1DIter  hiIter (userData->VclampHi, pIter);
          utl_IRWFloatM1DIter  loIter (userData->VclampLo, pIter);

          for ( pIter = pins->Begin(); !pIter.End(); pIter++ ) {
              trunc_max = std::max(std::min(*hiIter, constants->ppmu_MAX_VCLAMP_HI), constants->ppmu_MIN_VCLAMP_HI);
              trunc_min = std::max(std::min(*loIter, constants->ppmu_MAX_VCLAMP_LO), constants->ppmu_MIN_VCLAMP_LO);

              if (!((*hiIter == trunc_max) && (*loIter == trunc_min))) {
                  // At least one clamp value has been truncated.
                  *hiIter = trunc_max;
                  *loIter = trunc_min;
              }
          }
      }
  }

  userData->MeasureType = VI_MEASURE_V; // bit_config_irange will use this
  
  // create an iterator to run through whatever is in the taskTable for one task
  vector<PPMU_HW_WRITE_READ*>::iterator hwInteractionIter;
  PPMU_HW_WRITE_READ* tmpWR;

  for  (hwInteractionIter = taskTable[st.Task][variantIdx][changeIdx]->begin();
		hwInteractionIter != taskTable[st.Task][variantIdx][changeIdx]->end();
		hwInteractionIter++) {
	tmpWR = *hwInteractionIter;

	// call the function associated with the register which knows how to configure the pins and userData for an evWrite or evRead will
	(tmpWR->pt2RegBitFunc) (pins, userData, tmpWR);

	// put this into the hw interactions list to be executed later
	hwInteractionsList->push_back(tmpWR);
  }

  // note: did not do redundancy checks.  They could be done here or potentially in the bit_config methods
}


//
// Show the string for the FORCEV task
//
#define SHOW_FORCEI_TASK(task) \
  (((task) == UTL_VI_FORCEI_TASK) ? "UTL_VI_FORCEI_TASK": \
    (((task) == UTL_VI_FORCEI_WITH_RANGE_TASK) ? "UTL_VI_FORCEI_WITH_RANGE_TASK": \
      (((task) == UTL_VI_FORCEI_WITH_CLAMPS_TASK) ? "UTL_VI_FORCEI_WITH_CLAMPS_TASK": "")))

//
// First time through, figure out what you are going to do and create the HWInteractions structs
// Fill in the number of times you need to be called ( SetNumStages(x) )
// After the first time, the next calls to this method will actually perform the writes to the HW
//
void XS_PPMU_PR_FORCEI_SETUP_HW::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  Region_Timer rt("XS_PPMU_PR_FORCEI_SETUP_HW::Write", __FILE__, __LINE__, 0);

  if (GetNumStages() == 0) {
	// first get the pins into the state expected by the user, i.e. the state where FORCEV will work
	// if the user interface design intent is not to put the pin(s) into the correct states, then this statement can be skipped
	//xsPPMUDriver->createStateChangeHWInteractions(&pins, PPMUEnabled, userData, hwInteractionsList);

	// Now that all register writes to put the pin into the correct state,
	// add specific HW writes for this property, e.g voltage value
	createLocalHWInteractions(&pins, value);

	// All writes have been added to the list, now they need to be broken up into stages
	hwInteractionStages = xsPPMUDriver->ppmuUtil->splitIntoStages(hwInteractionsList);
	
	// get the number of stages from the HWInteraction info and tell the base class how many stages you have,
	// so the calling property will know how many times to call the Write() method for this instrument/property
	int numStages = hwInteractionStages->size();
	SetNumStages(hwInteractionStages->size());
	
	currentStage = 0; //can eliminate keeping track of which stage by always writing the 0th element of hwInteractionStages, then erasing it.

	//clean up the hwInteractionsList so it is ready for the next call
	//all of the information has been moved into stages, so don't need this information anymore
	if (numStages > 0)
	  hwInteractionsList->clear();

	return;
  }
  else {
	
	// send the set of HWInteractions for the current stage
	xsPPMUDriver->ppmuUtil->writeStage( hwInteractionStages->at(currentStage) );
	
	// check to see if this is the last stage
	if ((GetNumStages() - 1) != currentStage) {
	  currentStage++; // it isn't so increment the current stage number
	}

	else { // that was the last stage, so cleanup and set the caches
	  SetNumStages(0);  // tell everyone you are done
	  
	  const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
	  
	  if ( DEBUG_FLAG ) printf("\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Write : Task %d\n", st.Task );
	  
	  utl_IPinMLIter   	pIter;
	  
	  const PinML			*myPins	 = ppmuPM->GetCurrentPins();
	  const PPMU_IRANGE_CONSTANTS*  IrangeConstants = NULL;
	  double			i_range	 = TR_NO_FLOAT;
	  double			clamp_lo = TR_NO_FLOAT;
	  double			clamp_hi = TR_NO_FLOAT;
	  double			delay	 = 0;
	  
	  switch ( st.Task )
		{          
		case UTL_VI_FORCEI_TASK:
		case UTL_VI_FORCEI_WITH_RANGE_TASK:
		case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
		  {
		        if ( DEBUG_FLAG ) {
		            cout << "\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Write : case " << SHOW_FORCEI_TASK(st.Task) << endl;
		        }

			//
			//	do the deed a pin at a time and update the cache
			//
			int lastPgid = -1;
			int nextPin  =  0;
			delay = 0.0;                                                           // Need to calc max delay per pin / per site.
			double maxVClamp;
			double minVClamp;
			utl_IRFloatM1DIter      iForceIter      (st.Iforce,    pIter);
			utl_IRFloatM1DIter      iRangeIter      (st.Irange,    pIter);
			utl_IRFloatM1DIter      vClampMaxIter  (st.Vclampmax, pIter);
			utl_IRFloatM1DIter      vClampMinIter  (st.Vclampmin, pIter);

			for (pIter = pins.Begin(); !pIter.End(); pIter++)
			  {
				int	pinPgid	 = (*pIter).GetPgid();
				if ( lastPgid != pinPgid )
				  {
#ifdef	SHOW_WORK
					printf( "\n\t\tIn UTL_VI_FORCEI_WITH_CLAMPS_TASK : writing out Pgid %d\n", pinPgid );
#endif
					//current_ppmu( pinPgid, f_value[ nextPin ], i_range, clamp_lo, clamp_hi, state, delay );
					lastPgid = pinPgid;
					nextPin++;
				  }
				int instance 	= (*pIter).GetInstance();

				IrangeConstants = userData->constants->getIrangeConstants(*iRangeIter);
				i_range = IrangeConstants->ppmu_IRANGE;                      // Get Irange of HW per pin / per site.
				delay = std::max(delay, IrangeConstants->ppmu_IFORCE_DELAY);    // Use maximum delay of all i_ranges per pin / per site.

				//
				//      Need to update the cache AFTER a successful  write to the hardware:
				//
				properties->common_ppmu_FORCE_TYPE->SetCache( instance, VI_FORCE_I );
				properties->common_ppmu_MEASURE_TYPE->SetCache( instance, VI_MEASURE_V );
				properties->common_ppmu_IFORCE->SetCache( instance, *iForceIter );
				properties->common_ppmu_IFORCE_RANGE->SetCache( instance, i_range );

				if (st.Task == UTL_VI_FORCEI_WITH_CLAMPS_TASK) {
				    if ((st.Vclampmax == UTL_VOID) && (st.Vclampmin == UTL_VOID)) {
				        maxVClamp = constants->ppmu_MAX_VCLAMP_HI;
				        minVClamp = constants->ppmu_MIN_VCLAMP_LO;
				    }
				    else {
	                                maxVClamp = std::max(std::min(*vClampMaxIter, constants->ppmu_MAX_VCLAMP_HI), constants->ppmu_MIN_VCLAMP_HI);
				        minVClamp = std::max(std::min(*vClampMinIter, constants->ppmu_MAX_VCLAMP_LO), constants->ppmu_MIN_VCLAMP_LO);
				    }

                                    properties->common_ppmu_VCLAMP_MAX->SetCache( instance, maxVClamp );
                                    properties->common_ppmu_VCLAMP_MIN->SetCache( instance, minVClamp );
#ifdef  SHOW_WORK
                                    printf( "\t\tIn UTL_VI_FORCEI_WITH_CLAMPS_TASK : instance %d : clamp_lo  %.6f  clamp_hi  %.6f  iforce  %.5f  irange  %.5f\n",
                                            instance, minVClamp, maxVClamp, *iForceIter, i_range );
#endif
				}
				else {
#ifdef  SHOW_WORK
                                    printf( "\t\tIn %s : instance %d :  iforce  %.6f  irange  %.6f\n",
                                          SHOW_FORCEI_TASK(st.Task), instance, *iForceIter, i_range );
#endif
				}
			  }
			break;
		  }
		case UTL_VI_SET_VCLAMPS_TASK:
		  {


			if ( DEBUG_FLAG ) printf("\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Write : case UTL_VI_SET_VCLAMPS_TASK \n");
			

			//
			//	do the deed a pin at a time and update the cache
			//
			int    lastPgid = -1;
	                double maxVClamp;
	                double minVClamp;
	                utl_IRFloatM1DIter      vClampMaxIter(st.Vclampmax, pIter);
	                utl_IRFloatM1DIter      vClampMinIter(st.Vclampmin, pIter);

			for ( pIter = pins.Begin(); !pIter.End(); pIter++ )
			  {
				int	pinPgid		= (*pIter).GetPgid();
				if ( lastPgid != pinPgid ) {
#ifdef	SHOW_WORK
					printf( "\n\t\tIn UTL_VI_SET_VCLAMPS_TASK : writing out Pgid %d\n", pinPgid );
#endif
					//current_ppmu( pinPgid, null_val, i_range, clamp_lo, clamp_hi, state, delay );
					lastPgid = pinPgid;
				}

				int instance 	= (*pIter).GetInstance();
                                if ((st.Vclampmax == UTL_VOID) && (st.Vclampmin == UTL_VOID)) {
                                    maxVClamp = constants->ppmu_MAX_VCLAMP_HI;
                                    minVClamp = constants->ppmu_MIN_VCLAMP_LO;
                                }
                                else {
                                    maxVClamp = std::max(std::min(*vClampMaxIter, constants->ppmu_MAX_VCLAMP_HI), constants->ppmu_MIN_VCLAMP_HI);
                                    minVClamp = std::max(std::min(*vClampMinIter, constants->ppmu_MAX_VCLAMP_LO), constants->ppmu_MIN_VCLAMP_LO);
                                }

                                properties->common_ppmu_VCLAMP_MAX->SetCache( instance, maxVClamp );
				properties->common_ppmu_VCLAMP_MIN->SetCache( instance, minVClamp );
#ifdef	SHOW_WORK
				printf( "\t\tIn UTL_VI_SET_VCLAMPS_TASK : instance %d : clamp_lo  %.6f  clamp_hi  %.6f  iforce  %.6f  irange  %.5f\n",
						instance, minVClamp, maxVClamp, -999.0, i_range );
#endif
			  }
			break;
		  }
		}
	
			  
	  // Now that the caches are updated, need to deal with any time remaining on the post timer of the last stage
	  // get the post timer from the last stage written
	  PPMU_TIMER *tmpTimer = hwInteractionStages->at(currentStage)->postTimer;
	  
	  if ( tmpTimer->getPolling() ) { // check to see if polling will help
		tmpTimer->wait(); // fire off the polling loop and wait until it is done before proceeding
	  }
	  else {
		DelayManager->QueueSystemDelay( tmpTimer->remaining() + delay ); // polling will not help, we just have to wait, so move the time to the system Delay manager
		tmpTimer->clear(); // clear out the remaining time, so this timer can be re-used.
	  }
	  hwInteractionStages->clear(); // clear out the hwInteractionStages so there aren't any left over for next time around.
	}
  }
}


// *********************** END FORCEI SECTION *******************************



/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	MEASURE INITIALIZE  - called by GLOBAL_VI_PPMU_PR_MEASURE_INITIALIZE in /vobs/idrivers/vi/common/global_vi.cpp
//

class XS_PPMU_PR_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
	XS_PPMU_PR_MEASURE_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}
};

XS_PPMU_PR_MEASURE_INITIALIZE_HW::XS_PPMU_PR_MEASURE_INITIALIZE_HW ( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER* ppmuDriver) 
  : UTL_PROPERTY_INT_PINML(propertyId, usageFlags )
{
  xsPPMUDriver = ppmuDriver;
  constants = xsPPMUDriver->constants;
  properties = xsPPMUDriver->properties;
  SetNumStages(0); // initialize the numstages in the base class so first time through, will work.
  userData = new PPMU_USER_DATA; // takes data from UTL_GENERIC_STRUCT and puts it into a common form which can be passed by any sub-driver to the generic register bit filler function
  
  // create the vector that will be used to build all hw interactions prior to their being broken up into stages
  hwInteractionsList = new PPMU_HW_WRITE_READ_LIST;
  

  for (int variantIdx = 0; variantIdx < PPMU_INITALIZE_MEASURE_TASK_VARIANT_NUM; variantIdx++ ) {
      taskTable[0][variantIdx] = NULL;
  }

  // Create the register sequences necessary to perform the hw writes when in force voltage mode.
  PPMU_HW_WRITE_READ_LIST *task = new PPMU_HW_WRITE_READ_LIST;
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL , new IntM1D(1, EVr_PPMU_25MA_RANGE), EVr_PPMU_25MA_RANGE, xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // set the current range to the maximum value
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPAV   , new IntM1D(1, 0x0), 0x80000000,         xsPPMUDriver->PPAV_BIT_CONFIG ) ); // Set to 2^0 = 1 measurement
  taskTable[0][PPMU_INITIALIZE_MEASURE_TASK_FORCEV] = task;

  // Create the register sequences necessary to perform the hw writes when in force current mode.
  // Cannot change the current range here as keeping FI to DUT at same state takes precedence.
  task = new PPMU_HW_WRITE_READ_LIST;
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPAV   , new IntM1D(1, 0x0), 0x80000000,         xsPPMUDriver->PPAV_BIT_CONFIG ) ); // Set to 2^0 = 1 measurement
  taskTable[0][PPMU_INITIALIZE_MEASURE_TASK_FORCEI] = task;
}

XS_PPMU_PR_MEASURE_INITIALIZE_HW::~XS_PPMU_PR_MEASURE_INITIALIZE_HW()
{
	for (int variantIdx = 0; variantIdx < PPMU_INITALIZE_MEASURE_TASK_VARIANT_NUM; variantIdx++ ) 
		Clear_PPMU_HW_WRITE_READ_LIST(taskTable[0][variantIdx]);

	delete userData;
	delete hwInteractionsList;
}

void XS_PPMU_PR_MEASURE_INITIALIZE_HW::createLocalHWInteractions(const utl_IPinML *pins, const int& value) {
  // Don't care about any user data other than the pins,
  // so just loop through the list of register data to write
  // and let the bit_config methods handle and add it to the list
  // if optimization is to be done, where we first check a cache before adding the register write, it is done in the bit config methods
  vector<PPMU_HW_WRITE_READ*>::iterator hwInteractionIter;
  PPMU_HW_WRITE_READ* tmpWR;
  int varientIdx = PPMU_INITIALIZE_MEASURE_TASK_FORCEV;   // Initialize to the more aggressive PPMU_INITIALIZE_MEASURE_TASK_FORCEI variant

  utl_IPinMLIter         pIter;

  for ( pIter = pins->Begin(); !pIter.End(); pIter++ )
  {
      int instance = (*pIter).GetInstance();

      // SPR 143607: When any pins are forcing current, use the PMU_INITIALIZE_MEASURE_TASK_FORCEI
      // variant to avoid changing the force value.

      if (properties->common_ppmu_FORCE_TYPE->GetCache( instance ) == UTL::VI_FORCE_I)
      {
              varientIdx = PPMU_INITIALIZE_MEASURE_TASK_FORCEI;
              break;
      }
  }

  for  (hwInteractionIter = taskTable[0][varientIdx]->begin();
		hwInteractionIter != taskTable[0][varientIdx]->end();
		hwInteractionIter++)
  {
	tmpWR = *hwInteractionIter;

	// call the function associated with the register which knows how to configure the pins and userData for an evWrite or evRead
	(tmpWR->pt2RegBitFunc) (pins, userData, tmpWR);
	// put this into the hw interactions list to be executed later
	hwInteractionsList->push_back(tmpWR);
  }  
}

void XS_PPMU_PR_MEASURE_INITIALIZE_HW::Write (const utl_IPinML& pins, const int& value) 
{
  Region_Timer rt("XS_PPMU_PR_MEASURE_INITIALIZE_HW::Write", __FILE__, __LINE__, 0);

  if (GetNumStages() == 0) {
	// first get the pins into the state expected by the user, i.e. the state where FORCEV will work
	// if the user interface design intent is not to put the pin(s) into the correct states, then this statement can be skipped
	//xsPPMUDriver->createStateChangeHWInteractions(&pins, PPMUEnabled, userData, hwInteractionsList);

	// Now that all register writes to put the pin into the correct state,
	// add specific HW writes for this property, e.g voltage value
	createLocalHWInteractions(&pins, value);

	// All writes have been added to the list, now they need to be broken up into stages
	hwInteractionStages = xsPPMUDriver->ppmuUtil->splitIntoStages(hwInteractionsList);
	
	// get the number of stages from the HWInteraction info and tell the base class how many stages you have,
	// so the calling property will know how many times to call the Write() method for this instrument/property
	SetNumStages(hwInteractionStages->size());
	
	currentStage = 0; //can eliminate keeping track of which stage by always writing the 0th element of hwInteractionStages, then erasing it.

	//clean up the hwInteractionsList so it is ready for the next call
	//all of the information has been moved into stages, so don't need this information anymore
	hwInteractionsList->clear();

	return;
  }
  else {
	// send the set of HWInteractions for the current stage
	xsPPMUDriver->ppmuUtil->writeStage( hwInteractionStages->at(currentStage) );
	
	// check to see if this is the last stage
	if ((GetNumStages() - 1) != currentStage) {
	  currentStage++; // it isn't so increment the current stage number
	}
	else { // that was the last stage, so cleanup and set the caches
	  SetNumStages(0);  // tell everyone you are done

	  // update the caches
	  if(DEBUG_FLAG) printf("\t\tMeasure Init  \n ");

	  const PinML	*myPin	= ppmuPM->GetCurrentPins();

	  int	           instance;
	  utl_IPinMLIter   pIter;
	  bool             okToChangeCurrentRange = true;

	  for (pIter = pins.Begin(); !pIter.End(); pIter++) {
	      instance = (*pIter).GetInstance();
	      if (properties->common_ppmu_FORCE_TYPE->GetCache( instance ) == UTL::VI_FORCE_I)
	      {
	          okToChangeCurrentRange = false;
	          break;
	      }
	  }

	  for (pIter = pins.Begin(); !pIter.End(); pIter++) {
		instance = (*pIter).GetInstance();
#ifdef	SHOW_WORK
		printf( "\t\tIn Write, UTL_VI_PR_MEASURE_INITIALIZE : instance  %d : pgid  %d\n", instance, pinPgid );
#endif
		
		properties->common_ppmu_MEASURE_TYPE->SetCache		    ( instance, VI_MEASURE_UNDEFINED );  
		properties->common_ppmu_MEASURE_VRANGE->SetCache		( instance, constants->ppmu_MAX_VMEAS  );		//	never changes

		// SPR 143607: Don't change MEASURE_IRANGE cache value if forcing current
		if (okToChangeCurrentRange)
		    properties->common_ppmu_MEASURE_IRANGE->SetCache		( instance, constants->ppmu_MAX_IMEAS  );

		properties->common_ppmu_MEASURE_MODE->SetCache		    ( instance, VI_MEASURE_AVERAGE   );  	//	never changes
		properties->common_ppmu_INVALID_MEASURE_VALUE->SetCache	( instance, UTL_FAIL_VALUE );

		properties->common_ppmu_MEASURE_FILTER_TYPE->SetCache	( instance, VI_FILTER_BYPASS );		//	never changes

		properties->common_ppmu_MEASURE_SAMPLES->SetCache	( instance, 1 );
		properties->common_ppmu_MEASURE_DELAY->SetCache		( instance, 0.0 );
	  }
	  properties->common_ppmu_MEASURE_METHOD->SetCache	( MEASURE_PARALLEL );
	  properties->common_ppmu_TIMEOUT->SetCache	(  1.0 );
	  
	  // Now that the caches are updated, need to deal with any time remaining on the post timer of the last stage
	  // get the post timer from the last stage written
	  PPMU_TIMER *tmpTimer = hwInteractionStages->at(currentStage)->postTimer;
	  
	  if ( tmpTimer->getPolling() ) { // check to see if polling will help
		tmpTimer->wait(); // fire off the polling loop and wait until it is done before proceeding
	  }
	  else {
		DelayManager->QueueSystemDelay( tmpTimer->remaining() ); // polling will not help, we just have to wait, so move the time to the system Delay manager
		tmpTimer->clear(); // clear out the remaining time, so this timer can be re-used.
	  }
	  hwInteractionStages->clear(); // clear out the hwInteractionStages so there aren't any left over for next time around.
	}
  } 
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	MEASURE setup - called by GLOBAL_VI_PPMU_PR_MEASURE_SETUP in /vobs/idrivers/vi/common/global_vi.cpp
//

class XS_PPMU_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML {
 public:
  XS_PPMU_PR_MEASURE_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) //add instrument type so can have correct XS_PPMU_ICLAMP_DIFF_MIN values
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
	{ }
};


XS_PPMU_PR_MEASURE_SETUP_HW::XS_PPMU_PR_MEASURE_SETUP_HW (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER* ppmuDriver) 
        : UTL_PROPERTY_STRUCT_PINML (propertyId, usageFlags ) 
{
  xsPPMUDriver = ppmuDriver;
  constants = xsPPMUDriver->constants;
  properties = xsPPMUDriver->properties;
  SetNumStages(0); // initialize the numstages in the base class so first time through, will work.
  
  // create the vector that will be used to build all hw interactions prior to their being broken up into stages
  hwInteractionsList = new PPMU_HW_WRITE_READ_LIST;

  // May want to move userData to the base class XS_PPMU_DRIVER and only have one copy for all the properties.
  // Don't see a benefit to each property having its own copy.  Perhaps there is a benefit for multi-threading?
  userData = new PPMU_USER_DATA; // takes data from UTL_GENERIC_STRUCT and puts it into a common form which can be passed by any sub-driver to the generic register bit filler function
  userData->constants = constants; // needed by ppmucr_bit_config_irange
  userData->properties = properties; // needed by ppmucr_bit_config_irange
  // need for a task table for this property driver
  
  memset(taskTable, 0, UTL_VI_MEASURE_NUM * sizeof(PPMU_HW_WRITE_READ_LIST *));
  
  //Create the register sequences necessary to perform the hw writes required by this driver
  // Setup the number of samples for the measurement separately from making a measurement.
  PPMU_HW_WRITE_READ_LIST *task = new PPMU_HW_WRITE_READ_LIST;
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPAV   , new IntM1D(1, 0x0),                   xsPPMUDriver->PPAV_BIT_CONFIG ) ); // Set to 2^0 = 1 measurement
  taskTable[UTL_VI_MEASURE_SAMPLES_TASK] = task;
  
  // Voltage Measure with either UTL_VI_MEASURE_START_TASK and UTL_VI_ATOMIC_MEASURE_START_TASK
  task = new PPMU_HW_WRITE_READ_LIST;  //                                                                                          
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL     , new IntM1D(1, EVr_PPMU_VMEAS_MODE), EVr_PPMU_VMEAS_MODE, xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // set the current range to the maximum value
  taskTable[UTL_VI_MEASURE_START_TASK] = task;
  
  // Current Measure with either UTL_VI_MEASURE_START_TASK and UTL_VI_ATOMIC_MEASURE_START_TASK
  task = new PPMU_HW_WRITE_READ_LIST;                                                                                        
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR , new IntM1D(1, 0x0), xsPPMUDriver->PPMUCR_BIT_CONFIG_IRANGE ) ); // set the current range to the maximum value
  taskTable[UTL_VI_ATOMIC_MEASURE_START_TASK] = task;

  // Not sure if this is supposed to setup for measure current or not.  If its not, then need to add the information to PPMU_USER_DATA
  task = new PPMU_HW_WRITE_READ_LIST;                                                                                        
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR , new IntM1D(1, 0x0), xsPPMUDriver->PPMUCR_BIT_CONFIG_IRANGE ) ); // set the current range to the maximum value
  taskTable[UTL_VI_MEASURE_IRANGE_TASK] = task;

  // single or average measurement with UTL_VI_MEASURE_VAVERAGE_TASK
  task = new PPMU_HW_WRITE_READ_LIST;
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR_ONE_VAL, new IntM1D(1, EVr_PPMU_VMEAS_MODE),EVr_PPMU_VMEAS_MODE , xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_CBALL  ,                                  0x3,                  xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // There is never a need for an IntM1D for a fmt0 register, so just use a simple int
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEMINH_ALL_PIN , new IntM1D(1, 0x1FFFF),  0x1FFFF           , xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_CBALL  ,                                  0x2,                  xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEMINH , new IntM1D(1, 0x0),                  xsPPMUDriver->PEMINH_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPBUG  , new IntM1D(1, EVr_PPMU_MEASURE_CMD),EVr_PPMU_MEASURE_CMD, xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // start the measurement 
  // these last three seem potentially unnecesary.  It would require adding a write to PEMINH with the Atomic and Measure start tasks
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_CBALL  ,                                  0x3,                  xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEMINH_ALL_PIN , new IntM1D(1, 0x10000),    0x10000         , xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_CBALL  ,                                  0x2,                  xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  taskTable[UTL_VI_MEASURE_VAVERAGE_TASK] = task;

  // single or average measurement with  UTL_VI_MEASURE_IAVERAGE_TASK
  task = new PPMU_HW_WRITE_READ_LIST;
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPMUCR , new IntM1D(1, 0x0),                  xsPPMUDriver->PPMUCR_BIT_CONFIG_IRANGE ) ); // set the current range to the maximum value
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_CBALL  ,                                  0x3,                  xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEMINH_ALL_PIN , new IntM1D(1, 0x1FFFF), 0x1FFFF             ,xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_CBALL  ,                                  0x2,                  xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEMINH , new IntM1D(1, 0x0),                  xsPPMUDriver->PEMINH_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PPBUG  , new IntM1D(1, EVr_PPMU_MEASURE_CMD),EVr_PPMU_MEASURE_CMD ,xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // start the measurement 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_CBALL  ,                                  0x3,                  xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEMINH_ALL_PIN , new IntM1D(1, 0x10000),   0x10000           ,xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_CBALL  ,                                  0x2,                  xsPPMUDriver->GENERIC_INT_BIT_CONFIG ) ); // 
  taskTable[UTL_VI_MEASURE_IAVERAGE_TASK] = task;
  
}

XS_PPMU_PR_MEASURE_SETUP_HW::~XS_PPMU_PR_MEASURE_SETUP_HW()
{
	for (int i = 0; i < UTL_VI_MEASURE_NUM; i++ ) 
	{
		PPMU_HW_WRITE_READ_LIST *task = taskTable[i];

		if (task)
			Clear_PPMU_HW_WRITE_READ_LIST(task);
	}
	delete userData;
	delete hwInteractionsList;
}

bool XS_PPMU_PR_MEASURE_SETUP_HW::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate called\n" );

	const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;

	utl_IPinMLIter   		pIter;

	//	utl_IPinMLIter		refPinsIter   	( st.RefPins,		pIter );
	//	utl_IREnumM1DIter	filterTypeIter	( st.FilterType,	pIter );
	//	utl_IREnumM1DIter	measTypeIter	( st.MeasType, 		pIter );

	bool isValid = true;
	switch (st.Task)
	{
		case	UTL_VI_MEASURE_START_TASK			 :
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for Start task\n" );

#ifdef	SHOW_WORK
			printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for Start task\n" );
#endif

			VIMeasureTypeM1D  measType( pins.GetNumPins(), VIMeasureTypeM(st.MeasType) );

			if (   ! ppmuPM->ValidateProperty( VI_PR_MEASURE_TYPE,		pins,	measType )
				|| ! ppmuPM->ValidateProperty( VI_PR_MEASURE_MODE,		pins,	st.MeasMode )	//	samples or average
				|| ! ppmuPM->ValidateProperty( VI_PR_MEASURE_SAMPLES,	pins,	st.Samples )
				|| ! ppmuPM->ValidateProperty( VI_PR_MEASURE_DELAY,		pins,	st.Delay ) )
			{
				isValid = false;
			}

			for ( pIter = pins.Begin(); ! pIter.End(); pIter++ )
			{
				switch( st.MeasType )
				{
					case	VI_MEASURE_I		:		// Measure current.
					{
						if ( ! ppmuPM->ValidateProperty( VI_PR_MEASURE_IRANGE, pins,	st.Range ) )
						{
							isValid = false;
						}
						break;
					}
					case	VI_MEASURE_V		:		// Measure voltage.
					{
						if ( ! ppmuPM->ValidateProperty( VI_PR_MEASURE_VRANGE, pins,	st.Range ) )
						{
							isValid = false;
						}
						break;
					}
					case	VI_MEASURE_VDIFF	:		// Measure diffential voltage.
					case	VI_MEASURE_V_I		:		// Measure voltage and current.
					case	VI_MEASURE_RAIL_MAX	:		// Measure high rail voltage.
					case	VI_MEASURE_RAIL_MIN	:		// Measure high low voltage.
					case	VI_MEASURE_MS_HS	:		// Measure MS-HS difference.
					case	VI_MEASURE_MS_LS	:		// Measure MS-LS difference.
					case	VI_MEASURE_VCHARGE 	:		// Measure charge voltage.
					default	:
					{
						isValid = false;
						break;
					}
				}
			}
			break;
		}
		case	UTL_VI_ATOMIC_MEASURE_START_TASK		 :
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for Atomic Start task\n" );

#ifdef	SHOW_WORK
			printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for Atomic Start task\n" );
#endif

			VIMeasureTypeM1D  measType( pins.GetNumPins(), VIMeasureTypeM(st.MeasType) );

			if (   ! ppmuPM->ValidateProperty( VI_PR_MEASURE_TYPE,		pins,	measType )
				|| ! ppmuPM->ValidateProperty( VI_PR_MEASURE_MODE,		pins,	st.MeasMode ) )	//	samples or average
			{
				isValid = false;
			}

			break;
		}
		case	UTL_VI_MEASURE_VRANGE_TASK			:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for VRange task\n" );

			if ( ! ppmuPM->ValidateProperty( VI_PR_MEASURE_VRANGE, pins,	st.Range ) )
			{
				isValid = false;
			}
			break;
		}
		case	UTL_VI_MEASURE_IRANGE_TASK			:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for IRange task\n" );

			if ( ! ppmuPM->ValidateProperty( VI_PR_MEASURE_IRANGE, pins,	st.Range ) )
			{
				isValid = false;
			}
			break;
		}
		case	UTL_VI_MEASURE_SAMPLES_TASK			:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for Samples task\n" );

			if ( ! ppmuPM->ValidateProperty( VI_PR_MEASURE_SAMPLES, pins, st.Samples ) )
			{
				isValid = false;
			}
			break;
		}
		case	UTL_VI_MEASURE_DELAY_TASK			:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for Delay task\n" );

			if ( ! ppmuPM->ValidateProperty( VI_PR_MEASURE_DELAY, pins, st.Delay ) )
			{
				isValid = false;
			}
			break;
		}
		case	UTL_VI_MEASURE_VAVERAGE_TASK		:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for VAverage task\n" );

#if 0
			if ( ! ppmuPM->ValidateProperty( VI_PR_MEASURE_SAMPLES, pins, st.Samples ) )
			{
				isValid = false;
			}
#endif
			break;
		}
		case	UTL_VI_MEASURE_IAVERAGE_TASK		:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for IAverage task\n" );

#if 0
			if ( ! ppmuPM->ValidateProperty( VI_PR_MEASURE_SAMPLES, pins, st.Samples ) )
			{
				isValid = false;
			}
#endif
			break;
		}
		case	UTL_VI_MEASURE_FILTER_TASK		:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for Filter task\n" );

#ifdef	SHOW_WORK
			printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Validate for Filter task\n" );
#endif

#if 0
			VIFilterTypeM1D  filterType( pins.GetNumPins(), VIFilterTypeM(st.FilterType) );

			if ( ! ppmuPM->ValidateProperty( VI_PR_MEASURE_FILTER_TYPE, 		pins, filterType )
			  || ! ppmuPM->ValidateProperty( VI_PR_MEASURE_FILTER_FREQUENCY, pins, st.FilterFrequency ) )
			{
				isValid = false;
			}
#endif
			break;
		}
		default:
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (MEASURE_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
			isValid = false; 
		}
	}

	if ( DEBUG_FLAG ) printf( "\n" );
	return isValid;
}

bool XS_PPMU_PR_MEASURE_SETUP_HW::Validate( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const
{
	if(DEBUG_FLAG) printf( "OVI_PR_MEASURE_SETUP Validate hdw type \n " );

	const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;

	switch(st.Task)
	{
		case UTL_VI_MEASURE_START_TASK:
		{
			// st.MeasType can only be VI_MEASURE_I or VI_MEASURE_V
			if (st.MeasType != VI_MEASURE_I && st.MeasType != VI_MEASURE_V)
				return false;

			if ( !properties->common_ppmu_MEASURE_TYPE->Validate( hw_type, VIMeasureTypeM(st.MeasType) )  )  return false; 
			if ( !properties->common_ppmu_MEASURE_MODE->Validate(hw_type, st.MeasMode[pin_index] )  ) 	return false; 		
			if ( st.MeasType == VI_MEASURE_I )   
			{
				if ( !properties->common_ppmu_MEASURE_IRANGE->Validate( hw_type, st.Range[pin_index] ) ) return false;
			}
			else
			{
				if ( !properties->common_ppmu_MEASURE_VRANGE->Validate( hw_type, st.Range[pin_index] ) ) return false;
			}
			if ( !properties->common_ppmu_MEASURE_SAMPLES->Validate(hw_type, st.Samples[pin_index] ) )	return false; 	
			if ( !properties->common_ppmu_MEASURE_DELAY->Validate(hw_type, st.Delay[pin_index] )     )	return false; 	

			break;
		}
		case UTL_VI_ATOMIC_MEASURE_START_TASK:
		{
			// st.MeasType can only be VI_MEASURE_I or VI_MEASURE_V
			if (st.MeasType != VI_MEASURE_I && st.MeasType != VI_MEASURE_V)
				return false;

			if ( !properties->common_ppmu_MEASURE_TYPE->Validate( hw_type, VIMeasureTypeM(st.MeasType) )  ) 				return false; 
			if ( !properties->common_ppmu_MEASURE_MODE->Validate( hw_type, st.MeasMode[pin_index] ) ) 	return false; 		

			break;
		}
		case UTL_VI_MEASURE_VRANGE_TASK:
		{
			if ( !properties->common_ppmu_MEASURE_VRANGE->Validate(hw_type, st.Range[pin_index] ) ) return false;
			break;
		}
		case UTL_VI_MEASURE_IRANGE_TASK:
		{
			if ( !properties->common_ppmu_MEASURE_IRANGE->Validate(hw_type, st.Range[pin_index] ) ) return false;
			break;
		}
		case UTL_VI_MEASURE_SAMPLES_TASK:
		{
			if ( !properties->common_ppmu_MEASURE_SAMPLES->Validate(hw_type, st.Samples[pin_index] ) ) return false;
			break;
		}
		case UTL_VI_MEASURE_DELAY_TASK:
		{
			if ( !properties->common_ppmu_MEASURE_DELAY->Validate(hw_type, st.Delay[pin_index] ) ) return false;
			break;
		}
		case UTL_VI_MEASURE_VAVERAGE_TASK:
		case UTL_VI_MEASURE_IAVERAGE_TASK:
		{
			break;
		}
		default:
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (OVI_PR_MEASURE_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false; 
		}

	}

	if ( DEBUG_FLAG ) printf( "\n" );

	return true;
}

void XS_PPMU_PR_MEASURE_SETUP_HW::createLocalHWInteractions(const utl_IPinML *pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
  //debugdump(st.Range);
  // move whatever data will be necessary from UTL_GENERIC_STRUCT to PPMU_USER_DATA struct
  userData->Irange = st.Range; // need the user's irange value if we are going to measure current
  userData->Samples = st.Samples; // The number of averages to make.  Will get stuffed into PPAV for some of the tasks.
  // if we are measuring voltage, this will be ignored anyway
  
  // massage it if necessary to deal with the measureI/measureV stuff
  switch (st.Task) {
  case UTL_VI_MEASURE_START_TASK : 
  case UTL_VI_ATOMIC_MEASURE_START_TASK : {
	//userData->MeasureType(pins->GetNumPins(), st.MeasType);
	userData->MeasureType = st.MeasType;
	break;
  }
  case UTL_VI_MEASURE_IRANGE_TASK :	break;
  case UTL_VI_MEASURE_VAVERAGE_TASK: break;
  case UTL_VI_MEASURE_IAVERAGE_TASK: break;
  case UTL_VI_MEASURE_SAMPLES_TASK: break; // set the samples in PPAV but nothing else
  default: return; // If it wasn't one of the tasks above, this is not a task which we have HW writes for, so just leave
  }
	
  // create an iterator to run through whatever is in the taskTable for one task
  vector<PPMU_HW_WRITE_READ*>::iterator hwInteractionIter;
  PPMU_HW_WRITE_READ* tmpWR;

  for  (hwInteractionIter = taskTable[st.Task]->begin();
		hwInteractionIter != taskTable[st.Task]->end();
		hwInteractionIter++) {
	tmpWR = *hwInteractionIter;

	// call the function associated with the register which knows how to configure the pins and userData for an evWrite or evRead will
	(tmpWR->pt2RegBitFunc) (pins, userData, tmpWR);

	// put this into the hw interactions list to be executed later
	hwInteractionsList->push_back(tmpWR);
  }  
}
															
void XS_PPMU_PR_MEASURE_SETUP_HW::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("XS_PPMU_PR_MEASURE_SETUP_HW::Write", __FILE__, __LINE__, 0);

  if (GetNumStages() == 0) {
	// first get the pins into the state expected by the user, i.e. the state where FORCEV will work
	// if the user interface design intent is not to put the pin(s) into the correct states, then this statement can be skipped
	//xsPPMUDriver->createStateChangeHWInteractions(&pins, PPMUEnabled, userData, hwInteractionsList);

	// Now that all register writes to put the pin into the correct state,
	// add specific HW writes for this property, e.g voltage value
	createLocalHWInteractions(&pins, value);

	// All writes have been added to the list, now they need to be broken up into stages
	hwInteractionStages = xsPPMUDriver->ppmuUtil->splitIntoStages(hwInteractionsList);
	
	// get the number of stages from the HWInteraction info and tell the base class how many stages you have,
	// so the calling property will know how many times to call the Write() method for this instrument/property
	int numStages = hwInteractionStages->size();
	SetNumStages(hwInteractionStages->size());
	
	currentStage = 0; //can eliminate keeping track of which stage by always writing the 0th element of hwInteractionStages, then erasing it.

	//clean up the hwInteractionsList so it is ready for the next call
	//all of the information has been moved into stages, so don't need this information anymore
	if (numStages > 0)
	  hwInteractionsList->clear();

	return;
  }
  else {
	
	// send the set of HWInteractions for the current stage
	xsPPMUDriver->ppmuUtil->writeStage( hwInteractionStages->at(currentStage) );
	
	// check to see if this is the last stage
	if ((GetNumStages() - 1) != currentStage) {
	  currentStage++; // it isn't so increment the current stage number
	}
	else { // that was the last stage, so cleanup and set the caches
	  SetNumStages(0);  // tell everyone you are done
  
	  if ( DEBUG_FLAG ) printf( "\t\tWrite XS_PPMU_PR_MEASURE_SETUP_HW\n " );

	  const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;

	  const PinML	*myPin	= ppmuPM->GetCurrentPins();
	  //EV_Pgid		myPgid	= UTL_GetPgidFromPinML( *myPin );
	  
	  utl_IPinMLIter   		pIter;
	  	  
	  //	utl_IREnumM1DIter		measTypeIter	( st.MeasType, 			pIter );
	  //	utl_IRFloatM1DIter		refPinsIter   	( st.RefPins,		pIter );
	  //	utl_IRFloatM1DIter		filterTypeIter	( st.FilterType,		pIter );
	  
	  bool redundant = true;
	  switch (st.Task)
		{
		case	UTL_VI_MEASURE_START_TASK :
		  {
			if ( DEBUG_FLAG ) printf( "\t\tIn Write, UTL_VI_MEASURE_START_TASK\n" );
			
			utl_IREnumM1DIter		measModeIter	( st.MeasMode,			pIter );
	  		utl_IRFloatM1DIter		rangeIter   	( st.Range,				pIter );
	  		utl_IRUnsignedM1DIter	samplesIter 	( st.Samples,			pIter );
	  		utl_IRFloatM1DIter		delayIter   	( st.Delay,				pIter );
			for (pIter = pins.Begin(); !pIter.End(); pIter++)
			  {
				//int	pinPgid	 = (*pIter).GetPgid();
				int instance = (*pIter).GetInstance();
				
				if ( DEBUG_FLAG ) printf( "\t\tIn Write, UTL_VI_MEASURE_START_TASK : instance  %d\n", instance );
				
				VI_MEASURE_TYPE	measType = (VI_MEASURE_TYPE)(st.MeasType);
				VI_MEASURE_MODE	measMode = (VI_MEASURE_MODE)(*measModeIter);
				unsigned int	samples = *samplesIter;
				double			delay = *delayIter;                                                       
				double			range = *rangeIter;

				//
				//	Need to update the cache AFTER a successful  write to the hardware:
				//
				properties->common_ppmu_MEASURE_TYPE->SetCache	 ( instance, measType );
				properties->common_ppmu_MEASURE_MODE->SetCache	 ( instance, measMode );
				properties->common_ppmu_MEASURE_SAMPLES->SetCache ( instance, samples );
				properties->common_ppmu_MEASURE_DELAY->SetCache	 ( instance, delay );
				if ( measType == VI_MEASURE_I )
				{
					properties->common_ppmu_MEASURE_IRANGE->SetCache( instance, range );  
				}
				else
				{
					properties->common_ppmu_MEASURE_VRANGE->SetCache( instance, range );  
				}
			}

			break;	//	UTL_VI_MEASURE_START_TASK
		}
		case	UTL_VI_ATOMIC_MEASURE_START_TASK		 :
		{
			if ( DEBUG_FLAG ) printf( "\t\tIn Write, UTL_VI_ATOMIC_MEASURE_START_TASK\n" );

			utl_IREnumM1DIter measModeIter ( st.MeasMode, pIter );

			for (pIter = pins.Begin(); !pIter.End(); pIter++)
			{
			  //int	pinPgid	 = (*pIter).GetPgid();
				int instance = (*pIter).GetInstance();

				if ( DEBUG_FLAG ) printf( "\t\tIn Write, UTL_VI_MEASURE_START_TASK : instance  %d\n", instance );

				VI_MEASURE_TYPE	measType = (VI_MEASURE_TYPE)(st.MeasType);
				VI_MEASURE_MODE	measMode = (VI_MEASURE_MODE)(*measModeIter);

				//
				//	Need to update the cache AFTER a successful  write to the hardware:
				//
				properties->common_ppmu_MEASURE_TYPE->SetCache	 ( instance, measType );
				properties->common_ppmu_MEASURE_MODE->SetCache	 ( instance, measMode );
			}

			break;	//	UTL_VI_ATOMIC_MEASURE_START_TASK
		}
		case	UTL_VI_MEASURE_VRANGE_TASK			:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Write for VRange task\n" );

	  		utl_IRFloatM1DIter rangeIter ( st.Range, pIter );
			for (pIter = pins.Begin(); !pIter.End(); pIter++)
			{
				int instance = (*pIter).GetInstance();

				properties->common_ppmu_MEASURE_VRANGE->SetCache( instance, *rangeIter );  
			}
			break;	//	UTL_VI_MEASURE_VRANGE_TASK
		}
		case	UTL_VI_MEASURE_IRANGE_TASK			:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Write for IRange task\n" );

	  		utl_IRFloatM1DIter rangeIter ( st.Range,	pIter );

			const PPMU_IRANGE_CONSTANTS* IrangeConstants = NULL;
			double i_range = TR_NO_FLOAT;

			for (pIter = pins.Begin(); !pIter.End(); pIter++)
			{
				int instance = (*pIter).GetInstance();

				IrangeConstants = userData->constants->getIrangeConstants(*rangeIter); // SPR 162621
				i_range = IrangeConstants->ppmu_IRANGE;                      // Get Irange of HW per pin / per site.
				properties->common_ppmu_MEASURE_IRANGE->SetCache( instance, i_range );

			}
			break;	//	UTL_VI_MEASURE_IRANGE_TASK
		}
		case	UTL_VI_MEASURE_SAMPLES_TASK			:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Write for Samples Diff task\n" );

	  		utl_IRUnsignedM1DIter samplesIter ( st.Samples, pIter );
			for (pIter = pins.Begin(); !pIter.End(); pIter++)
			{
				int instance = (*pIter).GetInstance();

				properties->common_ppmu_MEASURE_SAMPLES->SetCache( instance, *samplesIter );  
			}
			break;	//	UTL_VI_MEASURE_SAMPLES_TASK
		}
		case	UTL_VI_MEASURE_DELAY_TASK			:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Write for Delay Diff task\n" );

	  		utl_IRFloatM1DIter delayIter ( st.Delay, pIter );
			for (pIter = pins.Begin(); !pIter.End(); pIter++)
			{
				int instance = (*pIter).GetInstance();

				properties->common_ppmu_MEASURE_DELAY->SetCache( instance, *delayIter );  
			}
			break;	//	UTL_VI_MEASURE_DELAY_TASK
		}
		case	UTL_VI_MEASURE_VAVERAGE_TASK		:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Write for VAverage Diff task\n" );

			for (pIter = pins.Begin(); !pIter.End(); pIter++)
			{
				int instance = (*pIter).GetInstance();

				properties->common_ppmu_MEASURE_TYPE->SetCache( instance, VI_MEASURE_V );  
			}
			break;
		}
		case	UTL_VI_MEASURE_IAVERAGE_TASK		:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Write for IAverage Diff task\n" );

			for (pIter = pins.Begin(); !pIter.End(); pIter++)
			{
				int instance = (*pIter).GetInstance();

				properties->common_ppmu_MEASURE_TYPE->SetCache( instance, VI_MEASURE_I );  
			}
			break;
		}
		case	UTL_VI_MEASURE_FILTER_TASK		:
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_MEASURE_SETUP_HW::Write for Filter task\n" );

			break;
		}
		default:
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (MEASURE_SETUP)", 
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return; 
		}
		} // end of switch
	  // Now that the caches are updated, need to deal with any time remaining on the post timer of the last stage
	  // get the post timer from the last stage written
	  PPMU_TIMER *tmpTimer = hwInteractionStages->at(currentStage)->postTimer;
	  
	  if ( tmpTimer->getPolling() ) { // check to see if polling will help
		tmpTimer->wait(); // fire off the polling loop and wait until it is done before proceeding
	  }
	  else {	   
		DelayManager->QueueSystemDelay( tmpTimer->remaining() ); // polling will not help, we just have to wait, so move the time to the system Delay manager
		tmpTimer->clear(); // clear out the remaining time, so this timer can be re-used.
	  }
	  hwInteractionStages->clear(); // clear out the hwInteractionStages so there aren't any left over for next time around.
	}
  }

  return; 
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	READ MEASURE AVERAGE - called by GLOBAL_VI_PPMU_PR_READ_MEASURE_AVERAGE in /vobs/idrivers/vi/common/global_vi.cpp
//

class XS_PPMU_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    XS_PPMU_PR_READ_MEASURE_AVERAGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, XS_NUM_DIGITAL_CHANNELS, 0.0 )  {}
  void Read (const utl_IPinML& pins,   FloatM1D& retValue  ) { }
};

XS_PPMU_PR_READ_MEASURE_AVERAGE_HW::XS_PPMU_PR_READ_MEASURE_AVERAGE_HW(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER* ppmuDriver)
  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, XS_NUM_DIGITAL_CHANNELS, 0.0 )
{
  xsPPMUDriver = ppmuDriver;
  constants = xsPPMUDriver->constants;
  properties = xsPPMUDriver->properties;
  SetNumStages(0); // initialize the numstages in the base class so first time through, will work.
  
  // create the vector that will be used to build all hw interactions prior to their being broken up into stages
  hwInteractionsList = new PPMU_HW_WRITE_READ_LIST;
  
  userData = new PPMU_USER_DATA; // takes data from UTL_GENERIC_STRUCT and puts it into a common form which can be passed by any sub-driver to the generic register bit filler function
  userData->constants = constants; // needed by ppmucr_bit_config_irange
  // need for a task table for this property driver
  
  //Create the register sequences necessary to perform the hw writes required by this driver
  PPMU_HW_WRITE_READ_LIST *task = new PPMU_HW_WRITE_READ_LIST;
  task->push_back( new PPMU_HW_WRITE_READ( xsPPMUDriver->xs_ppmu_PEPMEM_READ     , (FloatM1D *)0, xsPPMUDriver->PEPMEM_BIT_CONFIG ) ); // set the current range to the maximum value
  taskTable[0] = task;
} 

XS_PPMU_PR_READ_MEASURE_AVERAGE_HW::~XS_PPMU_PR_READ_MEASURE_AVERAGE_HW()
{
	Clear_PPMU_HW_WRITE_READ_LIST(taskTable[0]);
	delete userData;
	delete hwInteractionsList;
}

void XS_PPMU_PR_READ_MEASURE_AVERAGE_HW::createLocalHWInteractions(const utl_IPinML *pins, FloatM1D& retValue  )	{

  // store the storage location for the values read from the hw in the PPMU_USER_DATA struct.
  // the appropriate reg_bit_func will connect this storage location to the appropriate PPMU_HW_WRITE_READ::floatValues
  userData->MeasureValue = &retValue;
  // need to know whether we are reading voltage or current and what range somehow
  vector<PPMU_HW_WRITE_READ*>::iterator hwInteractionIter;
  PPMU_HW_WRITE_READ* tmpWR;
  for  (hwInteractionIter = taskTable[0]->begin();
		hwInteractionIter != taskTable[0]->end();
		hwInteractionIter++) {
	tmpWR = *hwInteractionIter;

	// call the function associated with the register which knows how to configure the pins and userData for an evWrite or evRead
	(tmpWR->pt2RegBitFunc) (pins, userData, tmpWR);
	// put this into the hw interactions list to be executed later
	hwInteractionsList->push_back(tmpWR);
  }  
}

void XS_PPMU_PR_READ_MEASURE_AVERAGE_HW::Read (const utl_IPinML& pins,   FloatM1D& retValue  )	{

  if (GetNumStages() == 0) {
	// first get the pins into the state expected by the user, i.e. the state where FORCEV will work
	// if the user interface design intent is not to put the pin(s) into the correct states, then this statement can be skipped
	//xsPPMUDriver->createStateChangeHWInteractions(&pins, PPMUEnabled, userData, hwInteractionsList);

	// Now that all register writes to put the pin into the correct state,
	// add specific HW writes for this property, e.g voltage value
	createLocalHWInteractions(&pins, retValue);

	// All writes have been added to the list, now they need to be broken up into stages
	hwInteractionStages = xsPPMUDriver->ppmuUtil->splitIntoStages(hwInteractionsList);
	
	// get the number of stages from the HWInteraction info and tell the base class how many stages you have,
	// so the calling property will know how many times to call the Write() method for this instrument/property
	SetNumStages(hwInteractionStages->size());
	
	currentStage = 0; //can eliminate keeping track of which stage by always writing the 0th element of hwInteractionStages, then erasing it.

	//clean up the hwInteractionsList so it is ready for the next call
	//all of the information has been moved into stages, so don't need this information anymore
	hwInteractionsList->clear();

	return;
  }
  else {
	// send the set of HWInteractions for the current stage
	//debugdump(retValue);
	xsPPMUDriver->ppmuUtil->writeStage( hwInteractionStages->at(currentStage) );
	//debugdump(retValue);
	// check to see if this is the last stage
	if ((GetNumStages() - 1) != currentStage) {
	  currentStage++; // it isn't so increment the current stage number
	}
	else { // that was the last stage, so cleanup and set the caches
	  SetNumStages(0);  // tell everyone you are done

	  int					numPins = pins.GetNumPins();
	  float				delay	= 0.0;
	  float				range	= 0.0;
	  //ev_RTLS_on_off	 	state( OO_NC );
	  //ev_RTLS_meas_method	measureMethod = PARALLEL;
	  
	  FloatM1D	measValue( numPins );
	  
	  //	parallel or serial	(used for current mode only though)
	  //
	  int	measMethod = properties->common_ppmu_MEASURE_METHOD->GetCache();
	  if ( measMethod == MEASURE_SERIAL )
		{
		  //measureMethod = SERIAL;
		}
	  
	  utl_IPinMLIter			pIter;
	  utl_IRWFloatM1DIter		viterValue ( measValue, pIter );
	  
	  //
	  //	don't worry about mode because we can only average, not provide multiple samples
	  //

	  int		numSamples = 1;
	  float	measRange  = 0.0;
	  int		measType;
	  for (pIter = pins.Begin() ; !pIter.End() ; pIter++)
		{
		  int	instance = (*pIter).GetInstance();
		  measType = properties->common_ppmu_MEASURE_TYPE->GetCache( instance );		//	measure v or measure i only
		  
		  if ( properties->common_ppmu_MEASURE_SAMPLES->GetCache( instance ) > numSamples )
			{
			  numSamples = properties->common_ppmu_MEASURE_SAMPLES->GetCache( instance );
			}
		  if ( properties->common_ppmu_MEASURE_DELAY->GetCache( instance ) > delay )
			{
			  delay = properties->common_ppmu_MEASURE_DELAY->GetCache( instance );
			}
		  switch( measType )
			{
			case VI_MEASURE_V : 
					if ( properties->common_ppmu_MEASURE_VRANGE->GetCache( instance ) > measRange )
					  {
						measRange = properties->common_ppmu_MEASURE_VRANGE->GetCache( instance );
					  }
					break;
			case VI_MEASURE_I : 
			  if ( properties->common_ppmu_MEASURE_IRANGE->GetCache( instance ) > measRange )
				{
				  measRange = properties->common_ppmu_MEASURE_IRANGE->GetCache( instance );
				}
			  break;
			default :
			  break;
			}
		  *viterValue = properties->common_ppmu_INVALID_MEASURE_VALUE->GetCache( instance );
        }
	  // Now that the caches are updated, need to deal with any time remaining on the post timer of the last stage
	  // get the post timer from the last stage written
	  PPMU_TIMER *tmpTimer = hwInteractionStages->at(currentStage)->postTimer;
	  
	  if ( tmpTimer->getPolling() ) { // check to see if polling will help
		tmpTimer->wait(); // fire off the polling loop and wait until it is done before proceeding
	  }
	  else {
		DelayManager->QueueSystemDelay( tmpTimer->remaining() ); // polling will not help, we just have to wait, so move the time to the system Delay manager
		tmpTimer->clear(); // clear out the remaining time, so this timer can be re-used.
	  }
	  hwInteractionStages->clear(); // clear out the hwInteractionStages so there aren't any left over for next time around.
	}
  }
}

// ******************* END MEASURE SECTION *************************

// ******************* END UTL PROPERTY CLASS SECTION *************************


XS_PPMU_DRIVER::XS_PPMU_DRIVER( PPMU_CONSTANTS *ppmuConstants )
  : UTL_DRIVER( ppmuConstants->ppmu_NAME, ppmuConstants->ppmu_GENERIC_NAME,
				ppmuConstants->ppmu_VERSION, UTL_DRIVER_TYPE_PHYSICAL, UTL_DRIVER_NOT_SELF_SUFFICIENT )
{
  properties = NULL;

  constants = ppmuConstants;
  ppmuUtil = new PPMU_DRIVER_UTILITY();
  cardCages = 4;
  physicalDigitalSlotsPerCardCage = 8;
  
  float maxDataBusPipelineTime = 100e-6; // the maximum length of the data pipeline if all the fifos are full
  float unspecedTime = 1e-6;
  // 100 samples on 8 channels takes ~28.6ms, one channel on measurement ~35.8us
  float minADCconvertTime = 40e-6; // this is a swag, and needs to be confirmed by HW engineer
  float maxADCconvertTime = minADCconvertTime * 128 * 16; // 128 samples, one ADC for 16 pins
  float maxPERLYWriteTime = 0;

  // define any value differences between instrument types
  if (strcmp(ppmuConstants->ppmu_NAME, "fx1_ppmu") == 0) {// silly string compare
	maxPERLYWriteTime = 260e-6 + maxDataBusPipelineTime + 300e-6 + 260e-6 * 1; // ... + relay settling + serialDatatransfertime * max number of transfers
	logicalDigitalSlotsPerCardCage = physicalDigitalSlotsPerCardCage; // = 8
  }
  else if (strcmp(ppmuConstants->ppmu_NAME, "fx2_ppmu") == 0) {// on FX2 writes to PERLY PP bit can cause 1 range, 1 level, 1 gain and 1 offset values.  Including the PP bit itself, that is 5 260e-6 transfers
	maxPERLYWriteTime = 260e-6 + maxDataBusPipelineTime + 300e-6 + 260e-6 * 5 + 1e-3; // ... + relay settling + serialDatatransfertime * max number of transfers + not sure why
	logicalDigitalSlotsPerCardCage = physicalDigitalSlotsPerCardCage * 2; // = 16
  }
  else if (strcmp(ppmuConstants->ppmu_NAME, "fxhs_ppmu") == 0) {// on FXHS writes to PERLY PP bit can cause 1 range, 1 level, 1 gain and 1 offset values.  Including the PP bit itself, that is 5 260e-6 transfers
	maxPERLYWriteTime = 260e-6 + maxDataBusPipelineTime + 300e-6 + 260e-6 * 5 + 1e-3; // ... + relay settling + serialDatatransfertime * max number of transfers
	logicalDigitalSlotsPerCardCage = physicalDigitalSlotsPerCardCage; // = 8
  }
  else if (strcmp(ppmuConstants->ppmu_NAME, "fxhv_ppmu") == 0) {// on FXHV writes to PERLY PP bit can cause 1 range, 1 level, 1 gain and 1 offset values.  Including the PP bit itself, that is 5 260e-6 transfers
	maxPERLYWriteTime = 260e-6 + maxDataBusPipelineTime + 300e-6 + 260e-6 * 5; // ... + relay settling + serialDatatransfertime * max number of transfers
	logicalDigitalSlotsPerCardCage = physicalDigitalSlotsPerCardCage; // = 8
  }

  logicalDigitalSlots = logicalDigitalSlotsPerCardCage * cardCages; // = 64 for FX2, 32 for other instrument types
  
  float maxPPMUCRWriteTime = 2e-3; // don't know why it takes so long but it does.
  
  UTL_DRIVER_MANAGER *drvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  if (drvrMgr->isSimulator()) {
      maxPPMUCRWriteTime = 0.0; // No wait for simulator
      maxADCconvertTime = 0.0;
      maxDataBusPipelineTime = 0.0;
      maxPERLYWriteTime = 0.0;
  }
	
  // Define the characteristics of each register used by the XS_PPMU driver
  // If necessary, may need to add extra fields, e.g. separate out poll before and after write, or conditionally wait or poll (change boolean to enum and let property driver figure these out)
  // can make multiple versions of xs_ppmu_REG if it sometimes needs to be written to float, sometimes to int
  // need to make additional versions for read where necessary

  //                                         reg       format   min            max                                       analog         wait   poll   bit config                register write
  //                                         name               write          write                                     settling       after  after  function ptr              function pointer
  //                                                            time           time                                      time           write  write
  xs_ppmu_PECAL       = new PPMU_REG_INFO  ( (int)PECAL,   (int)16, (float)260e-6, (float)(260e-6 + maxDataBusPipelineTime), (float)      0, true , false, GENERIC_INT_BIT_CONFIG,   XS_PPMU_WRITE_INT_SINGLE_VAL ); // relay settling time required before doing the next thing
  xs_ppmu_PEPPCH      = new PPMU_REG_INFO  ( (int)PEPPCH,  (int) 1, (float) 80e-9, (float)( 80e-6 + maxDataBusPipelineTime), (float) 320e-6, false, false, PEPPCH_BIT_CONFIG,        XS_PPMU_WRITE_FLOAT          ); // nothing bad happens if you don't wait for the levels to settle, so it is safe to just move on
  xs_ppmu_PEPPCH_INT    = new PPMU_REG_INFO( (int)PEPPCH,  (int) 1, (float) 80e-9, (float)( 80e-6 + maxDataBusPipelineTime), (float) 320e-6, false, false, GENERIC_INT_BIT_CONFIG,   XS_PPMU_WRITE_INT_SINGLE_VAL ); // sometimes the clamps just need to be programmed out of the way, e.g. 0xFFFF
  xs_ppmu_PEPPCL      = new PPMU_REG_INFO  ( (int)PEPPCL,  (int) 1, (float) 80e-9, (float)( 80e-6 + maxDataBusPipelineTime), (float) 320e-6, false, false, PEPPCL_BIT_CONFIG,        XS_PPMU_WRITE_FLOAT          ); // nothing bad happens if you don't wait for the levels to settle, so it is safe to just move on
  xs_ppmu_PEPPCL_INT    = new PPMU_REG_INFO( (int)PEPPCL,  (int) 1, (float) 80e-9, (float)( 80e-6 + maxDataBusPipelineTime), (float) 320e-6, false, false, GENERIC_INT_BIT_CONFIG,   XS_PPMU_WRITE_INT_SINGLE_VAL ); // sometimes the clamps just need to be programmed out of the way, e.g. 0x0000
  xs_ppmu_PEPPMUFI    = new PPMU_REG_INFO  ( (int)PEPPMUFI,(int) 1, (float) 80e-9, (float)( 80e-6 + maxDataBusPipelineTime), (float) 320e-6, false, false, PEPPMUFI_BIT_CONFIG,      XS_PPMU_WRITE_FLOAT          ); // not sure if you need to wait when changing a current or not
  xs_ppmu_PEPPMUFV    = new PPMU_REG_INFO  ( (int)PEPPMUFV,(int) 1, (float) 80e-9, (float)( 80e-6 + maxDataBusPipelineTime), (float) 320e-6, true , false, PEPPMUFV_BIT_CONFIG,      XS_PPMU_WRITE_FLOAT          ); //if you change a voltage, need to wait so glitches don't occur
  xs_ppmu_PERLY       = new PPMU_REG_INFO  ( (int)PERLY,   (int) 1, (float)260e-6, maxPERLYWriteTime                       , (float)      0, false, true , GENERIC_INT_BIT_CONFIG,   XS_PPMU_WRITE_INT_SINGLE_VAL ); // need to wait since a write will do a sequence of internal operations which need to happen in a particular sequence
  xs_ppmu_PERLY_CHANS   = new PPMU_REG_INFO( (int)PERLY,   (int) 1, (float)260e-6, maxPERLYWriteTime                       , (float)      0, false, true , GENERIC_INT_BIT_CONFIG,   XS_PPMU_WRITE_INT_CHANS      ); // need to wait since a write will do a sequence of internal operations which need to happen in a particular sequence
  xs_ppmu_PPMUCR      = new PPMU_REG_INFO  ( (int)PPMUCR,  (int) 1, (float)2e-9, maxPPMUCRWriteTime                      , (float) 320e-6, false, true , PPMUCR_BIT_CONFIG_IRANGE, XS_PPMU_WRITE_INT            ); // need to wait since a write will do a sequence of internal operations which need to happen in a particular sequence
  xs_ppmu_PPMUCR_ONE_VAL= new PPMU_REG_INFO( (int)PPMUCR,  (int) 1, (float)2e-9, maxPPMUCRWriteTime                      , (float) 320e-6, false, true , GENERIC_INT_BIT_CONFIG,   XS_PPMU_WRITE_INT_SINGLE_VAL ); // need to wait since a write will do a sequence of internal operations which need to happen in a particular sequence
  xs_ppmu_PPMUCR_CHANS  = new PPMU_REG_INFO( (int)PPMUCR,  (int) 1, (float)2e-9, maxPPMUCRWriteTime                      , (float) 320e-6, false, true , PPMUCR_BIT_CONFIG_IRANGE, XS_PPMU_WRITE_INT_CHANS      ); // need to wait since a write will do a sequence of internal operations which need to happen in a particular sequence
  xs_ppmu_PEPMEM      = new PPMU_REG_INFO  ( (int)PEPMEM,  (int) 1, (float)2e-9, (float)( 80e-6 + maxDataBusPipelineTime), (float) 320e-6, true , true , GENERIC_INT_BIT_CONFIG,   XS_PPMU_WRITE_INT_SINGLE_VAL ); // writing to this triggers a measurement, so need to wait until it is done.  May as well delay and eliminate excess noise before you start polling
  xs_ppmu_PEPMEM_READ   = new PPMU_REG_INFO( (int)PEPMEM,  (int) 1, (float)2e-6,   (float)( 2e-6 + maxADCconvertTime     ) , (float) 320e-6, false, false, PEPMEM_BIT_CONFIG,        XS_PPMU_READ_FLOAT           ); // 
  xs_ppmu_PEMINH      = new PPMU_REG_INFO  ( (int)PEMINH,  (int)16, unspecedTime , (unspecedTime + maxDataBusPipelineTime) , (float)      0, false, false, PEMINH_BIT_CONFIG,        XS_PPMU_WRITE_INT            );
  xs_ppmu_PEMINH_ALL_PIN= new PPMU_REG_INFO( (int)PEMINH,  (int) 0, unspecedTime , (unspecedTime + maxDataBusPipelineTime) , (float)      0, false, false, GENERIC_INT_BIT_CONFIG,   XS_PPMU_WRITE_INT_FMT0       ); // after turning on all pin write with CBALL, this register gets written.  There is no need to loop through the pins, so it can be treated as a fmt0 in these cases
  xs_ppmu_CBALL       = new PPMU_REG_INFO  ( (int)CBALL,   (int) 0, unspecedTime , (unspecedTime + maxDataBusPipelineTime) , (float)      0, false, false, GENERIC_INT_BIT_CONFIG,   XS_PPMU_WRITE_INT_FMT0       );
  xs_ppmu_PPAV        = new PPMU_REG_INFO  ( (int)PPAV,    (int) 0, unspecedTime , (unspecedTime + maxDataBusPipelineTime) , (float)      0, false, false, PPAV_BIT_CONFIG,          XS_PPMU_WRITE_INT_FMT0       );
  xs_ppmu_PPBUG       = new PPMU_REG_INFO  ( (int)PPBUG,   (int)16, minADCconvertTime , maxADCconvertTime                  , (float)      0, true , true , GENERIC_INT_BIT_CONFIG,   XS_PPMU_WRITE_INT_SINGLE_VAL ); // this one can take up to 11 seconds to complete according to the old driver.  Really?

  /* May want to do more sophisticated estimates of time based on the information below from the register manual
                         Busy for <= 100uS + ((N-1)*D) after setting the "C" field in this 
                         register or writing to the "SB" field in the PPBUG register.  
                         100uS is the time it takes to measure all 16 channels on the board.
                         Where: N = number of samples
                                D = delay between samples    Note:

  */
  // fill in the state change table.  Note: the derived classes for the instrument types can overwrite these values if necessary
  // state changes from-to themselves are NULL
  memset(stateTable, 0, numPPMUStates * numPPMUStates * sizeof(PPMU_HW_WRITE_READ_LIST *));

  // OFF                 to OFF                 - 0x000 to 0x000  SPR 141842: Used to force complete setup for initial state.
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  PPMU_CHAN_LIST *chans = new PPMU_CHAN_LIST;
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PERLY_CHANS,  chans, EVr_PPMU_RELAY_OFF  | EVr_MEAS_RELAY_OFF                    ) );
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR_CHANS, chans, EVr_PPMU_DISABLE                                            ) );
  stateTable[PPMUOff][PPMUOff] = stateChange;

  // OFF                 to Enabled             - 0x000 to 0x001  (Not used yet.  Is this ever needed?)
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR_CHANS, chans, EVr_PPMU_ENABLE                                             ) );
  stateTable[PPMUOff][PPMUEnabled] = stateChange;

  // OFF                 to Connected           - 0x000 to 0x010  (Voltmeter Mode)
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR_CHANS, chans, EVr_PPMU_VMEAS_MODE | EVr_PPMU_DISABLE                      ) ); // 0x300C | 0x0020 - there is a bug in the fpga such that if these two
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PERLY_CHANS,  chans, EVr_PPMU_RELAY_ON   | EVr_MEAS_RELAY_ON                     ) ); // 0xC0 | 0x0C     - are done in the reverse order, it will not work.  always measure 2.5V in the HUT for the HW test using FVLB2 
  stateTable[PPMUOff][PPMUConnected] = stateChange;

  // OFF                 to Connected | Enabled - 0x000 to 0x011  (PPMU Force mode, either FI or FV)
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PERLY_CHANS,  chans, EVr_PPMU_RELAY_ON   | EVr_MEAS_RELAY_ON                     ) );
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR_CHANS, chans, EVr_PPMU_ENABLE                                             ) );
  stateTable[PPMUOff][PPMUConnected | PPMUEnabled] = stateChange;

  // Enabled             to OFF                 - 0x001 to 0x000  (since off to enabled isn't used, this isn't used either)
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR_CHANS, chans, EVr_PPMU_DISABLE                                            ) );
  stateTable[PPMUEnabled][PPMUOff] = stateChange;

  // Enabled             to Connected           - 0x001 to 0x010  (since off to enabled isn't used, this isn't used either)
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  //stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR_CHANS, chans, EVr_PPMU_VMEAS_MODE | EVr_PPMU_DISABLE | EVr_DUT_RELAY_OFF  ) ); // don't mess with the DUT relay
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR_CHANS, chans, EVr_PPMU_VMEAS_MODE | EVr_PPMU_DISABLE ) );
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PERLY_CHANS,  chans, EVr_PPMU_RELAY_ON   | EVr_MEAS_RELAY_ON                     ) );
  stateTable[PPMUEnabled][PPMUConnected] = stateChange;

  // Enabled             to Connected | Enabled - 0x001 to 0x011  (since off to enabled isn't used, this isn't used either)
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PERLY_CHANS, chans, EVr_PPMU_RELAY_ON    | EVr_MEAS_RELAY_ON                     ) );
  stateTable[PPMUEnabled][PPMUConnected | PPMUEnabled] = stateChange;

  // Connected           to OFF                 - 0x010 to 0x000  (from voltmeter mode to off.  Don't think a write to ppmucr is necessary here since the ppmu is already high impedance)
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PERLY_CHANS,  chans, EVr_PPMU_RELAY_OFF  | EVr_MEAS_RELAY_OFF                    ) );
  stateTable[PPMUConnected][PPMUOff] = stateChange;

  // Connected           to Enabled             - 0x010 to 0x001  (since off to enabled isn't used, this isn't used either)
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PERLY_CHANS,  chans, EVr_PPMU_RELAY_OFF  | EVr_MEAS_RELAY_OFF                    ) );
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR_CHANS, chans, EVr_PPMU_ENABLE                                             ) );
  stateTable[PPMUConnected][PPMUEnabled] = stateChange;

  // Connected           to Enabled | Connected - 0x010 to 0x011  (from voltmeter mode to ppmu force mode)
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR_CHANS, chans, EVr_PPMU_ENABLE                                             ) );
  stateTable[PPMUConnected][PPMUEnabled | PPMUConnected] = stateChange;

  // Enabled | Connected to Off                 - 0x011 to 0x000  (from force mode to off.  Should the order of these be switched?  Seems like it may make sense to disable the ppmu prior to opening the relay)
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PERLY_CHANS,  chans, EVr_PPMU_RELAY_OFF  | EVr_MEAS_RELAY_OFF                    ) );
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR_CHANS, chans, EVr_PPMU_DISABLE                                            ) );
  stateTable[PPMUEnabled | PPMUConnected][PPMUOff] = stateChange;

  // Enabled | Connected to Enabled             - 0x011 to 0x001  (since off to enabled isn't used, this isn't used either)
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PERLY_CHANS,  chans, EVr_PPMU_RELAY_OFF  | EVr_MEAS_RELAY_OFF                    ) );
  stateTable[PPMUEnabled | PPMUConnected][PPMUEnabled] = stateChange;

  // Enabled | Connected to Connected           - 0x011 to 0x010  (from force mode to voltmeter mode
  stateChange = new PPMU_HW_WRITE_READ_LIST;
  chans = new PPMU_CHAN_LIST;
  //stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR, chans, EVr_PPMU_DISABLE) );
  //stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PERLY_CHANS,  chans, EVr_PPMU_RELAY_ON   | EVr_MEAS_RELAY_ON | EVr_DUT_RELAY_OFF ) ); // don't mess with the DUT relay.  
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PERLY_CHANS,  chans, EVr_PPMU_RELAY_ON   | EVr_MEAS_RELAY_ON ) );
  stateChange->push_back( new PPMU_HW_WRITE_READ( xs_ppmu_PPMUCR_CHANS, chans, EVr_PPMU_VMEAS_MODE | EVr_PPMU_DISABLE                      ) );
  stateTable[PPMUEnabled | PPMUConnected][PPMUConnected] = stateChange;
}
XS_PPMU_DRIVER::~XS_PPMU_DRIVER( )
{
	delete xs_ppmu_PECAL;
	delete xs_ppmu_PEPPCH;
	delete xs_ppmu_PEPPCH_INT;
	delete xs_ppmu_PEPPCL;
	delete xs_ppmu_PEPPCL_INT;
	delete xs_ppmu_PEPPMUFI;
	delete xs_ppmu_PEPPMUFV;
	delete xs_ppmu_PERLY;
	delete xs_ppmu_PERLY_CHANS;
	delete xs_ppmu_PPMUCR;
	delete xs_ppmu_PPMUCR_ONE_VAL;
	delete xs_ppmu_PPMUCR_CHANS;
	delete xs_ppmu_PEPMEM;
	delete xs_ppmu_PEPMEM_READ;
	delete xs_ppmu_PEMINH;
	delete xs_ppmu_PEMINH_ALL_PIN;
	delete xs_ppmu_CBALL;
	delete xs_ppmu_PPAV;
	delete xs_ppmu_PPBUG;

  if (properties)
    delete properties;

  delete ppmuUtil;

  for (int i = 0; i < numPPMUStates; i++)
    for (int j = 0; j < numPPMUStates; j++)
	{
		stateChange = stateTable[i][j];

		if (stateChange)
		{
			// Since the same PPMU_CHAN_LIST object which has been created in XS_PPMU_DRIVER::XS_PPMU_DRIVER() 
			// and assigned to  the two adjacent PPMU_HW_WRITE_READ objects then the tmp variable is needed 
			// to not delete the same PPMU_CHAN_LIST object twice
			PPMU_CHAN_LIST * tmp = NULL;
			for (PPMU_HW_WRITE_READ_LIST::iterator iter = stateChange->begin(); iter != stateChange->end(); iter++)
			{
				PPMU_HW_WRITE_READ *pWR = *iter;

				if (tmp != pWR->chanList)
				{
					tmp = pWR->chanList;
					delete pWR->chanList;
				}
				delete pWR;
			}
			delete stateChange;
		}
	}

	delete constants;
}

// Sub-classes decide if they are going to use the standard XS_Property class, or implement their own.  Therefor in this base class method, the property classes are just created, not registered.
// RegisterProperty must be called from the derived class.  The derived class can either use the property object created below, or create its own
// There are two types of standard property classes,
//    xs_ppmu_... which are defined in this file and are specific to x-series instruments.
//    common_ppmu_...  which are defined in the ppmu_cache_props.cpp file, it is conceivable there could be a common hardware property, in that case it would go in the ppmu_lib.cpp file.
// As other instrument families are converted to this driver design, they can use the common_ppmu_... for all the cache only properties.  For the hardware specifics, another class similar to
// XS_PPMU_DRIVER will need to be created, e.g. HSIO_PPMU_DRIVER.
void XS_PPMU_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode)
{
  properties = new PPMU_PROPERTIES(); // create the container for all the generic versions of x-series ppmu property drivers that this base class will instantiate
  
  // SPR 143517: Add UTL_PROPERTY_WITHOUT_GLOBAL_SS to cause error if property is accessed during sequence recording.

  properties->common_ppmu_CONNECT_PATH     = new PPMU_PR_CONNECT_PATH     (VI_PR_CONNECT_PATH,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_HS_CONNECT_MODE  = new PPMU_PR_HS_CONNECT_MODE  (VI_PR_HS_CONNECT_MODE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_LS_CONNECT_MODE  = new PPMU_PR_LS_CONNECT_MODE  (VI_PR_LS_CONNECT_MODE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));

  //new ones for the PR_INITIALIZE iteration 2/??/11
  properties->common_ppmu_VCLAMP_MIN   	   = new PPMU_PR_VCLAMP_MIN	 (VI_PR_VCLAMP_MIN,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  properties->common_ppmu_VCLAMP_MAX       = new PPMU_PR_VCLAMP_MAX      (VI_PR_VCLAMP_MAX,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  properties->common_ppmu_ICLAMP_MIN   	   = new PPMU_PR_ICLAMP_MIN      (VI_PR_ICLAMP_MIN,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  properties->common_ppmu_ICLAMP_MAX   	   = new PPMU_PR_ICLAMP_MAX   	 (VI_PR_ICLAMP_MAX,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  properties->common_ppmu_CONFIG_MODE      = new XS_PPMU_PR_CONFIG_MODE	 (VI_PR_CONFIG_MODE, 	 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_CONFIG_V	       = new PPMU_PR_CONFIG_V 		 (VI_PR_CONFIG_V,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  properties->common_ppmu_CONFIG_I     	   = new PPMU_PR_CONFIG_I 	 	 (VI_PR_CONFIG_I, 		 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  properties->common_ppmu_SWITCH_MODE      = new PPMU_PR_SWITCH_MODE 	 (VI_PR_SWITCH_MODE, 	 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_GATE_STATE       = new PPMU_PR_GATE_STATE 	 (VI_PR_GATE_STATE, 	 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->xs_ppmu_INITIALIZE           = new XS_PPMU_PR_INITIALIZE   (VI_PR_INITIALIZE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->xs_ppmu_INITIALIZE_HW        = new XS_PPMU_PR_INITIALIZE_HW(VI_PR_INITIALIZE_HW,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this);
  properties->common_ppmu_FORCE_TYPE       = new PPMU_PR_FORCE_TYPE 	 (VI_PR_FORCE_TYPE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));

  // SPR 140879:  VFORCE_RANGE has non-constant constraints so Property manager will call
  // GetConstraints(utl_IPinML) to get constraints at runtime if vforveRange differ from VClamps.
  int vforceRangePropDesc(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS);
  if (this->constants->ppmu_MIN_VRANGE != this->constants->ppmu_MIN_VCLAMP_LO ||
      this->constants->ppmu_MAX_VRANGE != this->constants->ppmu_MAX_VCLAMP_HI)
    vforceRangePropDesc |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
  properties->common_ppmu_VFORCE_RANGE     = new PPMU_PR_VFORCE_RANGE 	 (VI_PR_VFORCE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(vforceRangePropDesc), this->constants);

  properties->common_ppmu_IFORCE_RANGE     = new PPMU_PR_IFORCE_RANGE 	 (VI_PR_IFORCE_RANGE,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  // end new ones for this iteration 2/10/11
  
  // new ones for the fillout iteration 2/10/11
  properties->common_ppmu_CONFIG_SETUP          = new PPMU_PR_CONFIG_SETUP	       (VI_PR_CONFIG_SETUP,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->xs_ppmu_MEASURE_INITIALIZE    = new XS_PPMU_PR_MEASURE_INITIALIZE    (VI_PR_MEASURE_INITIALIZE,	 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->xs_ppmu_MEASURE_INITIALIZE_HW = new XS_PPMU_PR_MEASURE_INITIALIZE_HW (VI_PR_MEASURE_INITIALIZE_HW, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this);
  properties->common_ppmu_MEASURE_TYPE 	        = new PPMU_PR_MEASURE_TYPE	       (VI_PR_MEASURE_TYPE,  	     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_MEASURE_MODE          = new PPMU_PR_MEASURE_MODE		   (VI_PR_MEASURE_MODE,  		 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_INVALID_MEASURE_VALUE = new PPMU_PR_INVALID_MEASURE_VALUE(VI_PR_INVALID_MEASURE_VALUE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_MEASURE_FILTER_TYPE   = new PPMU_PR_MEASURE_FILTER_TYPE  (VI_PR_MEASURE_FILTER_TYPE,	 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  //properties->common_ppmu_MEASURE_SAMPLES       = new PPMU_PR_MEASURE_SAMPLES	   (VI_PR_MEASURE_SAMPLES,  	 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_MEASURE_SAMPLES       = new PPMU_PR_MEASURE_SAMPLES	   (VI_PR_MEASURE_SAMPLES,  	 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_MEASURE_DELAY         = new PPMU_PR_MEASURE_DELAY	  	   (VI_PR_MEASURE_DELAY,		 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_MEASURE_METHOD        = new PPMU_PR_MEASURE_METHOD 	   (VI_PR_MEASURE_METHOD,		 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_TIMEOUT               = new PPMU_PR_TIMEOUT			   (VI_PR_TIMEOUT,				 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  // end new ones for the fillout iteration 2/11/11

  // Measure Iteration 2/11/11
  properties->xs_ppmu_MEASURE_SETUP    = new XS_PPMU_PR_MEASURE_SETUP    (VI_PR_MEASURE_SETUP,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->xs_ppmu_MEASURE_SETUP_HW = new XS_PPMU_PR_MEASURE_SETUP_HW (VI_PR_MEASURE_SETUP_HW,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this);
  properties->common_ppmu_MEASURE_VRANGE   = new PPMU_PR_MEASURE_VRANGE   (VI_PR_MEASURE_VRANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  properties->common_ppmu_MEASURE_IRANGE   = new PPMU_PR_MEASURE_IRANGE   (VI_PR_MEASURE_IRANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  //properties->xs_ppmu_READ_MEASURE_AVERAGE    = new XS_PPMU_PR_READ_MEASURE_AVERAGE    (VI_PR_READ_MEASURE_AVERAGE,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS) );
  properties->xs_ppmu_READ_MEASURE_AVERAGE    = new XS_PPMU_PR_READ_MEASURE_AVERAGE    (VI_PR_READ_MEASURE_AVERAGE,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->xs_ppmu_READ_MEASURE_AVERAGE_HW = new XS_PPMU_PR_READ_MEASURE_AVERAGE_HW (VI_PR_READ_MEASURE_AVERAGE_HW, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this);

  // end Measure Iteration
  
  // forceI iteration 2/15/11
  properties->xs_ppmu_FORCEI_SETUP     = new XS_PPMU_PR_FORCEI_SETUP    (VI_PR_FORCEI_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->xs_ppmu_FORCEI_SETUP_HW  = new XS_PPMU_PR_FORCEI_SETUP_HW (VI_PR_FORCEI_SETUP_HW,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this);
  properties->common_ppmu_IFORCE 		   = new PPMU_PR_IFORCE 		    (VI_PR_IFORCE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);

  properties->common_ppmu_ACCURACY          = new PPMU_PR_ACCURACY         	(VI_PR_ACCURACY,  					(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_DEFAULT_BANDWIDTH = new PPMU_PR_DEFAULT_BANDWIDTH	(VI_PR_DEFAULT_BANDWIDTH,   		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_WAIT			  = new PPMU_PR_WAIT					(VI_PR_WAIT,		 				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_WAIT_FOR_CHARGE	  = new PPMU_PR_WAIT_FOR_CHARGE		(VI_PR_WAIT_FOR_CHARGE,		 		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_RAILSV_SETUP      = new PPMU_PR_RAILSV_SETUP			(VI_PR_RAILSV_SETUP,      			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_VRAIL_MAX	      = new PPMU_PR_VRAIL_MAX	        (VI_PR_VRAIL_MAX,    				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  properties->common_ppmu_VRAIL_MIN		  = new PPMU_PR_VRAIL_MIN	        (VI_PR_VRAIL_MIN,    				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  properties->common_ppmu_ALARM_STATUS 	  = new PPMU_PR_ALARM_STATUS			(VI_PR_ALARM_STATUS, 				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_DUTY_CYCLE_CREDIT = new PPMU_PR_DUTY_CYCLE_CREDIT	(VI_PR_DUTY_CYCLE_CREDIT, 			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));

  properties->common_ppmu_MEASURE_CLEAR = new PPMU_PR_MEASURE_CLEAR 	 	(VI_PR_MEASURE_CLEAR,		 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->common_ppmu_READ_MEASURE_COUNT =  new PPMU_PR_READ_MEASURE_COUNT 	(VI_PR_READ_MEASURE_COUNT,	(UTL_PROPERTY_DESCRIPTION) 	(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->properties);
  properties->common_ppmu_MEASURE_FILTER_FREQUENCY = new PPMU_PR_MEASURE_FILTER_FREQUENCY	(VI_PR_MEASURE_FILTER_FREQUENCY,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));

  // end forceI iteration
  
  properties->xs_ppmu_CONNECT_SETUP    = new XS_PPMU_PR_CONNECT_SETUP    (VI_PR_CONNECT_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->xs_ppmu_CONNECT_SETUP_HW = new XS_PPMU_PR_CONNECT_SETUP_HW (VI_PR_CONNECT_SETUP_HW,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this);
  properties->xs_ppmu_FORCEV_SETUP     = new XS_PPMU_PR_FORCEV_SETUP	 (VI_PR_FORCEV_SETUP,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS));
  properties->xs_ppmu_FORCEV_SETUP_HW  = new XS_PPMU_PR_FORCEV_SETUP_HW	 (VI_PR_FORCEV_SETUP_HW, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this);

  properties->common_ppmu_VFORCE           = new PPMU_PR_VFORCE           (VI_PR_VFORCE,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), this->constants);
  // add the rest here, alternatively these could be put in the constructor for the properties object but I think it is clearer if they are here.

  properties->common_ppmu_PPMU_STATE = new PPMU_PR_PPMU_STATE (VI_PR_PPMU_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), properties, HWType);
  
  if (strcmp(constants->ppmu_NAME, "fx1_ppmu") == 0) {   // FX1 does not have combo style relays.
      properties->common_ppmu_DCL_STATE = new PPMU_PR_DCL_STATE (VI_PR_DCL_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), properties, HWType, false);
  }
  else {
      properties->common_ppmu_DCL_STATE = new PPMU_PR_DCL_STATE (VI_PR_DCL_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), properties, HWType, true);
      properties->common_ppmu_COMBO_DCL_PPMU_RELAY = new PPMU_PR_COMBO_DCL_PPMU_RELAY (VI_PR_COMBO_DCL_PPMU_RELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), properties, HWType);
  }

  properties->common_ppmu_TRIGGER_CONNECT = new PPMU_PR_TRIGGER_CONNECT (VI_PR_TRIGGER_CONNECT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), properties, HWType);



  ppmuPM = this->GetPropertyManager();
}

// this is called prior to making the specific HW writes associated with the property if that property driver requires pins to be in a particular state prior to executing
// if the property is only a state change, then only this needs to be called.
//THIS CAN ONLY BE CALLED ONCE FOR EACH PROPERTY because it uses the utl_IPinML in the struct, not one passed in from the calling property
void XS_PPMU_DRIVER::createStateChangeHWInteractions (const utl_IPinML *pins, int newState, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ_LIST *hwInteractionsList)
{
  // get the current state of the ppmu for all the pins in the pin group
  
  // the simplest example of the utility of this is the case where you wish to connect and enable the PPMU for a group of pins
  // some of the pins in the group are off (not connected or enabled) and some are connected but not enabled.
  // in order to avoid unecessary databus transactions, it is necessary to determine which are connected so they can just be enabled
  // and which are off, so they can get two things done, connect and enable.
  // by doing this it saves one register write * the number of pins in the group which are already connected.
  int numResources[numPPMUStates][numPPMUStates]; // the number of resources for each pre-post state combination
  for (int i = 0; i < numPPMUStates; i++) {
    for (int j = 0; j < numPPMUStates; j++) {
	  PPMU_HW_WRITE_READ_LIST *tmpList = stateTable[i][j];
	  if (tmpList) { // not all state changes are used.  The unused ones don't have a sequence associated with them, therefor they are NULL
		tmpList->front()->chanList->numChans = 0; // they all use the same chan list so only need one of them.
	  }
	  //numResources[i][j] = 0;
	}
  }
  
  utl_IPinMLIter   	pIter;
  utl_IREnumM1DIter	pathIter	(userData->Path, 	pIter);
  utl_IREnumM1DIter	modeIter	(userData->HSMode, 	pIter);
  int instance = -1;
  int pinPreState = 0x0; // the pre-state derived from the property caches
  int pinPostState = 0x0; // used when cycling through the userData to keep the state each pin, one at a time

  //ConnectStateM1D connectStates (pins->GetNumPins()); // code from dpin96_ppmu.cpp if we need to know the state of the DCL relay from the drivers perspective
  //ppmuPM->GetProperty (DIGITAL_PR_DCL_PATH, *pins, connectStates);

  for (pIter = pins->Begin(); !pIter.End(); pIter++) {
	instance = (*pIter).GetInstance();

	// first get the existing state from the cache(s)
	//if (connectStates[instance] == UTL::CONNECT_ON)
	//  pinPreState |= 0x4; // even if we are disconnecting the ppmu, if the driver is still connected, don't open the DCL relay
	
	if (properties->common_ppmu_CONNECT_PATH->GetCache(instance) == UTL::VI_TO_DUT)
	  pinPreState |= PPMUConnected;

	if (properties->common_ppmu_HS_CONNECT_MODE->GetCache(instance) == UTL::VI_MODE_LOCAL) // not VI_MODE_VM
	  pinPreState |= (PPMUEnabled | PPMUConnected);

	if ( newState < 0 ) { // need to use the info from userData
	  if ( (VI_CONNECT_PATH)(*pathIter) == VI_TO_DUT )
		pinPostState |= PPMUConnected;
	  if ( ( (VI_CONNECT_MODE)(*modeIter) == VI_MODE_LOCAL ) || ( (VI_CONNECT_MODE)(*modeIter) == VI_MODE_REMOTE ) )
		pinPostState |= (PPMUEnabled | PPMUConnected);  // VI_MODE_REMOTE behaves like VI_MODE_LOCAL for FX PPMUs.
	}
	else
	  pinPostState = newState;
	// VI_PR_GATE_STATE property is not supported on PPMUs
	//if (properties->common_ppmu_GATE_STATE->GetCache(instance) == VI_GATE_ON)
	//  pinPreState |= 0x1;

	// update the cache with the correct information
	// don't mess with setting the cache for the digital pin, it will be done there.
	switch (pinPostState) // 0x1 PPMUEnabled, 0x2 PPMUConnected, 0x4 DCLConnected
	  {
	  case PPMUOff: // the VI is disconnected and FI/FV are off, i.e. in voltmeter mode
		properties->common_ppmu_CONNECT_PATH->SetCache(instance, UTL::VI_DISCONNECTED);
		//properties->common_ppmu_LS_CONNECT_MODE->SetCache(instance, UTL::VI_MODE_VM);		
		properties->common_ppmu_HS_CONNECT_MODE->SetCache(instance, UTL::VI_MODE_VM);		
		break;
	  case PPMUEnabled: // the VI is disconnected but FI/FV are on
		properties->common_ppmu_CONNECT_PATH->SetCache(instance, UTL::VI_DISCONNECTED);
		//properties->common_ppmu_LS_CONNECT_MODE->SetCache(instance, UTL::VI_MODE_LOCAL);
		properties->common_ppmu_HS_CONNECT_MODE->SetCache(instance, UTL::VI_MODE_LOCAL);
		break;
	  case PPMUConnected: // the VI is connected, FI/FV are off, the VI is in voltmeter mode
		properties->common_ppmu_CONNECT_PATH->SetCache(instance, UTL::VI_TO_DUT);
		//properties->common_ppmu_LS_CONNECT_MODE->SetCache(instance, UTL::VI_MODE_VM);		
		properties->common_ppmu_HS_CONNECT_MODE->SetCache(instance, UTL::VI_MODE_VM);		
		break;
	  case (PPMUEnabled | PPMUConnected): // the VI is connected, FI/VF are on.  Will make measurements while forcing current or voltage
		properties->common_ppmu_CONNECT_PATH->SetCache(instance, UTL::VI_TO_DUT);
		//properties->common_ppmu_LS_CONNECT_MODE->SetCache(instance, UTL::VI_MODE_LOCAL);		
		properties->common_ppmu_HS_CONNECT_MODE->SetCache(instance, UTL::VI_MODE_LOCAL);		
		break;
	  default: break;
	  }
	
	// don't do anything if it is already in the correct state
	// SPR 141842: Force PPMUOff state writes always.
	if ( (pinPreState != pinPostState) || (pinPreState == PPMUOff) ) { // put the pin instance into the resource array
	  //resourceArray[pinPreState][pinPostState][numResources[pinPreState][pinPostState]] = instance; 	//add them to the resourceArray in the correct location
	  //numResources[pinPreState][pinPostState]++; 	// increment the numResources
	  
	  PPMU_CHAN_LIST *tmpList = stateTable[pinPreState][pinPostState]->front()->chanList; // they all use the same chan list so only need one of them.
	  tmpList->chans[tmpList->numChans] = instance;
	  tmpList->numChans++;
	  //connectState[instance] = newState; // change this now, incase another call to this is made by the same driver wanting to change it again
	}
	pinPreState = 0x0;
	pinPostState = 0x0;
  }
  
  //utl_IPinML tmpPins;
  //PPMU_HW_WRITE_READ *tmpWR;
  vector<PPMU_HW_WRITE_READ*>::iterator hwInteractionIter;

  for (int i = 0; i < numPPMUStates; i++) {  // run through the 8 possiblities
	for (int j = 0; j < numPPMUStates; j++ ) { // run through the 8 possibilities, 8x8=64 different possible pre/post state combinations
	  PPMU_HW_WRITE_READ_LIST *tmpList = stateTable[i][j];
	  if (tmpList) { // not all state changes are used.  The unused ones don't have a sequence associated with them, therefor they are NULL
		if (tmpList->front()->chanList->numChans != 0) {// they all use the same chan list so only need one of them.
	  
	  
		  //if (numResources[i][j]) {   // if numResource is > 0
		  // create a pin group for the set of instances
		  //tmpPins = UTL_GetIPinMLFromResources(resourceArray[i][j], numResources[i][j]); //it would be better to do this directly into the memory which already exists
		  
		  //debugdump(tmpPins);
		  
		  // do the iteration below to create the HWInteractions
		  // for each pin group, create the hw sequence to move from the current state to the new state
		  for (hwInteractionIter = stateTable[i][j]->begin();
			   hwInteractionIter != stateTable[i][j]->end();
			   hwInteractionIter++) {
			//*hwInteractionIter->pins = pins;
			//(PPMU_HW_WRITE_READ*)hwInteractionIter->pins = pins;
			//tmpWR = *hwInteractionIter;
			// call the function associated with the register which knows how to configure the pins and userData
			// Don't need to call a bit_config method since the channel setup is already done, and it is writing a simple int, so no data manipulation is necessary.
			//(tmpWR->pt2RegBitFunc) (&tmpPins, userData, tmpWR);
			// add this to the list of hw interactions to be executed later
			hwInteractionsList->push_back(*hwInteractionIter);
		  }
		}
	  }
	}
  }
}
/*
utl_IPinML XS_PPMU_DRIVER::reducePinList(utl_IPinML *inPins, int registerFormat) {
  // note: this has only been made to work with format 16 registers.  If you want to apply it to another format please enhance it.
  utl_IPinML pins;
  utl_IPinMLIter pi;
  utl_PinSRec psr;
  int resource;
  int slot;
  int logicalBd;
  int pinArray[XS_NUM_DIGITAL_CHANNELS / registerFormat];
  int maxBoards = XS_NUM_DIGITAL_CHANNELS / registerFormat;
  bool boardArray[maxBoards];
  for (int i=0; i < maxBoards; i++) {
	boardArray[i] = false;
  }
  int numPins = 0;
  for (pi = inPins->Begin(); !pi.End(); pi++) {
	psr = *pi;
	resource = psr.GetResource();
	logicalBd = resource / pinsPerLogicalSlot;	    // not slot, since for FX2, pin 512 is the same slot as pin 0, but for fmt16 registers, it behaves as two separate "slots".  
	if (!boardArray[logicalBd]) {
	  pinArray[numPins] = resource;
	  boardArray[logicalBd] = true;
	  numPins++;
	}
	//boardChannel = psr.GetBoardChannel();
	//pgid = psr.GetPgid();
	//pinIndex = psr.GetPinIndex();
	//printf("valid: %d, resource: %d, hwType: %d, instance: %d, slot: %d, boardChannel: %d, pgid: %d, pinIndex: %d \n", valid, resource, hwType, instance, slot, boardChannel, pgid, pinIndex );
  }
  pins = UTL_GetIPinMLFromResources(pinArray, numPins);
  //debugdump(pins);
  return pins;
}
*/

// Takes a simple integer value, not dependent on user values, and stuffs it to the register on whatever pins provided
// always used the int intValue; from PPMU_HW_WRITE_READ, and fills out the IntM1D for non fmt 0 registers with that value
void XS_PPMU_DRIVER::GENERIC_INT_BIT_CONFIG(const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead) {

  int value = writeRead->intValue;
  int newSize;
  
  switch (writeRead->regInfo->format) {
  case 0 : {
	// there is no need to do anything here for fmt0 registers. they use the XS_PPMU_WRITE_INT_FMT0 method which uses no pins and the simple int value in PPMU_HW_WRITE_READ
	break;
  }
  case 1 : {
	writeRead->pins = pins;
	//newSize = writeRead->pins->GetNumPins();
	//writeRead->intValues->Resize(newSize);  //note, if we need to recover memory space, resize this back to 1 at the end.
	//for (int i = 0; i < newSize; i++)
	//  writeRead->intValues->SetValue(i, value);
	/*
	printf("reg %d \n",writeRead->regInfo->name);
	debugdump(*(writeRead->pins));
	debugdump(*(writeRead->intValues));
	*/
	break;
  }
  case 16 : {
	// cut the utl_IPinML down to only the necessary pins
	//*(writeRead->pins) = reducePinList(pins, writeRead->regInfo->format); // fix this up later if necessary to strip down the pin list
	writeRead->pins = pins;
	//newSize = writeRead->pins->GetNumPins();
	//writeRead->intValues->Resize(newSize);  //note, if we need to recover memory space, resize this back to 1 at the end.
	//for (int i = 0; i < newSize; i++)
	//  writeRead->intValues->SetValue(i, value);
	/*
	printf("\n reg %d",writeRead->regInfo->name);
	debugdump(*(writeRead->pins));
	debugdump(*(writeRead->intValues));
	*/
	break;
  }
  //writeRead->intValues->Resize(pins->GetNumPins(), SV_CONTENT_KEEP); // doesn't work.  even though the first location has a value, the others do not get the value in the 1st location
  }
}

void XS_PPMU_DRIVER::GENERIC_FLOAT_BIT_CONFIG(const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead) {
  //(*writeRead->pins) = *pins; // stuff the pin data into the memory which was reserved in the constructor.
  writeRead->pins = pins;
  int newSize = pins->GetNumPins();
  writeRead->floatValues->Resize(newSize);
  //writeRead->floatValues->Resize(pins->GetNumPins(), value);  //note, if we need to recover memory space, resize this back to 1 at the end.  
  //writeRead->intValues->Resize(pins->GetNumPins(), SV_CONTENT_KEEP); // doesn't work.  even though the first location has a value, the others do not get the value in the 1st location
  for (int i = 0; i < newSize; i++) {
	writeRead->floatValues->SetValue(i, *(writeRead->floatValue));
  }
}

void XS_PPMU_DRIVER::PEPPMUFV_BIT_CONFIG(const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead)
{
  writeRead->pins = pins;
  writeRead->floatValues = &userData->Vforce;
}

void XS_PPMU_DRIVER::PEPPCH_BIT_CONFIG(const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead)
{
  // do I need to get this info from cache if it is not in userData?
  writeRead->pins = pins;
  writeRead->floatValues = &userData->VclampHi;
}

void XS_PPMU_DRIVER::PEPPCL_BIT_CONFIG(const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead)
{
  // do I need to get this info from cache if it is not in userData?
  writeRead->pins = pins;
  writeRead->floatValues = &userData->VclampLo;
}

void XS_PPMU_DRIVER::PEPPMUFI_BIT_CONFIG(const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead)
{
  writeRead->pins = pins;
  writeRead->floatValues = &userData->Iforce;
}

void XS_PPMU_DRIVER::PPMUCR_BIT_CONFIG_IRANGE(const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead)
{
  // do I need to get range info from cache if it is not in userData?
  
  writeRead->pins = pins;
  int measureModeBit;
  int measureIrangeBits = 0;
  boolean allSameTypeValues = false;
  boolean allSameRangeValues = false;
  boolean noRangeValues = false;
  int newSize = pins->GetNumPins();
  
  // first of all, see if we have scalar information so can avoid the pin iteration loop
  // Check the measure mode, V or I
  if (userData->MeasureType.GetDataConfig() == SV_SCALAR_S) {
	if (userData->MeasureType == VI_MEASURE_V)
	  measureModeBit = EVr_PPMU_VMEAS_MODE;
	else
	  measureModeBit = EVr_PPMU_IMEAS_MODE;
	allSameTypeValues = true;
  }

  // Check the current Range
  if (userData->Irange.GetDataConfig() == SV_SCALAR_S) {
	measureIrangeBits = getIrangeBits(userData->Irange.GetScalarValue(), userData);
	allSameRangeValues = true;
  }
  else if (userData->Irange.GetSize() == 0)
	noRangeValues = true;

  if (allSameTypeValues && allSameRangeValues) {
	writeRead->intValues->Resize( newSize );
	for (int i = 0; i < newSize; i++)
	  writeRead->intValues->SetValue(i, (measureModeBit | measureIrangeBits) );
	/*
	printf("\n reg %d",writeRead->regInfo->name);
	debugdump(*(writeRead->pins));
	debugdump(*(writeRead->intValues));
	*/
	return;  // we are done, going to write mode and range
  }
  
  if (allSameTypeValues && noRangeValues){
	writeRead->intValues->Resize( newSize );
	for (int i = 0; i < newSize; i++)
	  writeRead->intValues->SetValue(i, (measureModeBit) );
	/*
	printf("\n reg %d",writeRead->regInfo->name);
	debugdump(*(writeRead->pins));
	debugdump(*(writeRead->intValues));
	*/
	return;  // we are done, going to write mode only
}
  // make enough room for the values we are going to stuff

  writeRead->intValues->Resize( newSize );  //note, if we need to recover memory space, resize this back to 1 at the end.
 
  utl_IPinMLIter   		pIter;
  utl_IRFloatM1DIter    floatRangeIter (userData->Irange, pIter);
  utl_IRWIntM1DIter     intValuesIter  (*(writeRead->intValues), pIter);

  //debugdump(userData->Irange);
  //utl_IRIntM1DIter   intRangeIter   (*(writeRead->intValues), pIter);
  
  float IrangeValue = -999.0;
  //int instance = -1;
  for ( pIter = pins->Begin(); ! pIter.End(); pIter++ ) {
	// convert the range float value to an integer which can be stuffed into the register
	//instance = (*pIter).GetInstance();
	IrangeValue = *floatRangeIter;
	(*intValuesIter) = getIrangeBits (IrangeValue, userData) | measureModeBit;
  }
  /*
  printf("\n reg %d",writeRead->regInfo->name);
  debugdump(*(writeRead->pins));
  debugdump(*(writeRead->intValues));
  */
}

int XS_PPMU_DRIVER::getIrangeBits(double currentValue, PPMU_USER_DATA *userData) {
    const PPMU_IRANGE_CONSTANTS* IrangeConstants = userData->constants->getIrangeConstants(currentValue);
    return(IrangeConstants->ppmu_IRANGE_BITS);
}

void XS_PPMU_DRIVER::PEPMEM_BIT_CONFIG(const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead)
{
  writeRead->pins = pins;
  writeRead->floatValues = userData->MeasureValue;
}
void XS_PPMU_DRIVER::PEMINH_BIT_CONFIG(const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead)
{
  // this is a format 16, so make an appropriate pin group
  // then do this from FX1_EVe_Utilities_formatted.cxx
  const IntM enableAll(0x10000);
  //*(writeRead->pins) = reducePinList(pins, writeRead->regInfo->format);
  writeRead->pins = pins; // since reducePinList doesn't work with IPinML pin filters, just use the pins.  This will result in 15 extra writes per board, for now
  
  // don't inhibit anything for now.  Switch over to use the commented out method below.
  int newSize = writeRead->pins->GetNumPins();
  writeRead->intValues->Resize(newSize);
  // set the new value in the IntM1D
  for (int i = 0; i < newSize; i++) {
	writeRead->intValues->SetValue(i, enableAll);
  }
  int FX1_512PIN_MASK = 0x1FF;
  utl_IPinMLIter   		pIter;
  int channel;
  int inh_bd;
  //int bd;
  int InhMask[(FX1_MAX_TESTER_PINS*2)/pinsPerLogicalSlot]; // SPR125632, Big enough for 32 pins on FX2
  for (int i = 0; i < (FX1_MAX_TESTER_PINS*2)/pinsPerLogicalSlot; i++){
	InhMask[i] = 0;
  }
  //memset(InhMask, char(0), sizeof(InhMask)); // SPR125632, only measure pins being used
  //TPAPinIterator PinLoop(PinDef);
  //while ((Pin = PinLoop.Next()) != TR_NULL_PIN) {
  //TPASinglePinIterator SLoop(Pin);
  //while(( Channel = SLoop.Next()) != TR_NULL_PIN) {
  for (pIter = pins->Begin(); !pIter.End(); pIter++ ) {
	channel = (*pIter).GetInstance();
	inh_bd = channel / pinsPerLogicalSlot;	    // For the PEM inhibit mask, need to handle upper reg on FX2
	//bd = (channel & FX1_512PIN_MASK) / pinsPerLogicalSlot;		// only poll lower pins on FX2
	InhMask[inh_bd] |= (1 << (channel % pinsPerLogicalSlot)); // SPR125632, Set the pins in the board array
	// the part below is taken care of when polling is setup
	//if (bd < 32) {
	// if ((BdFlag[bd >> 5] & (0x1 << (bd & 0x1F))) == 0) {
	//	  PollChans[NumPollChans++] = bd * pinsPerLogicalSlot;
	//	  BdFlag[bd >> 5] |= (0x1 << (bd & 0x1F));
	//	}
	//  }
	//}
  }
  // stuff the correct data into the correct pin  instance
  utl_IRWIntM1DIter intValuesIter (*(writeRead->intValues), pIter);
  for (pIter = writeRead->pins->Begin(); !pIter.End(); pIter++ ) {
	channel = (*pIter).GetInstance();
	inh_bd = channel / pinsPerLogicalSlot;
	if (InhMask[inh_bd] == 1 || InhMask[inh_bd] == 256) // Workaround for SPR125925, remove when FPGA fixed
	  InhMask[inh_bd] = 257; // Workaround for SPR125925, remove when FPGA fixed
	(*intValuesIter) = (~InhMask[inh_bd] & 0xFFFF) | 0x10000;
  }
  /*
  printf("\n reg %d",writeRead->regInfo->name);
  debugdump(*(writeRead->pins));
  debugdump(*(writeRead->intValues));
  */
}

void XS_PPMU_DRIVER::PPAV_BIT_CONFIG(const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead)
{
  // loop through the pins, and find the max
  unsigned maxValue = 1;
  UnsignedM mValue;
  UnsignedS sValue;
  unsigned int tmpValue;
  utl_IPinMLIter pIter;
  utl_IRWUnsignedM1DIter valueIter( userData->Samples, pIter );
  
  SiteIter site_iter;
  SITE site;
  if ( userData->Samples.GetSize() > 0 ) {
	for( pIter = pins->Begin() ; !pIter.End() ; pIter++ ) {
	  int	instance = (*pIter).GetInstance();
	  mValue = *valueIter;
	  
	  for ( site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
		site = site_iter.GetValue();
		sValue = mValue[site]; //.GetScalarValue();
		tmpValue = (unsigned int)sValue;
		
		//tmpValue = userData->properties->common_ppmu_MEASURE_SAMPLES->GetCache( instance );
		
		if (tmpValue > maxValue)
		  maxValue = tmpValue;
	  }
	}
  }
  if (maxValue <= 1) {
	writeRead->intValue = 0x80000000; // 0x 1x000... , 2^0
	return;
  }
  if (maxValue <= 2) {
	writeRead->intValue = 0x88000000; // 0x 1x001... , 2^1
	return;
  }
  if (maxValue <= 4) {
	writeRead->intValue = 0x90000000; // 0x 1x010... , 2^2
	return;
  }
  if (maxValue <= 8) {
	writeRead->intValue = 0x98000000; // 0x 1x011... , 2^3
	return;
  }
  if (maxValue <= 16) {
	writeRead->intValue = 0xA0000000; // 0x 1x100... , 2^4
	return;
  }
  if (maxValue <= 32) {
	writeRead->intValue = 0xA8000000; // 0x 1x101... , 2^5
	return;
  }
  if (maxValue <= 64) {
	writeRead->intValue = 0xB0000000; // 0x 1x110... , 2^6
	return;
  }
  writeRead->intValue = 0xB8000000;	  // 0x 1x111... , 2^7
}

// can get rid of this extra function in gcc-4.4.  These are to work around a bug in gcc-3.4
// refer to http://stackoverflow.com/questions/2861497/c-boost-function-overloaded-template for more information
void XS_PPMU_DRIVER::XS_PPMU_WRITE_FLOAT(PPMU_HW_WRITE_READ *writeRead)
{
  //reg_names name = writeRead->regInfo->name;
  //utl_IPinML pins = *writeRead->pins;
  //FloatM1D values = *writeRead->floatValues;

    evWrite((reg_names)(writeRead->regInfo->name), *writeRead->pins, *writeRead->floatValues);
}

void XS_PPMU_DRIVER::XS_PPMU_WRITE_INT(PPMU_HW_WRITE_READ *writeRead)
{
  evWrite((reg_names)(writeRead->regInfo->name), *writeRead->pins, *writeRead->intValues);
}
void XS_PPMU_DRIVER::XS_PPMU_WRITE_INT_SINGLE_VAL(PPMU_HW_WRITE_READ *writeRead)
{
  utl_IPinMLIter   	pIter;
  reg_names reg = (reg_names)(writeRead->regInfo->name);
  int value = writeRead->intValue;
  for (pIter = writeRead->pins->Begin(); !pIter.End(); pIter++) {
	evReg.Write(reg, (*pIter).GetInstance(), value);
  }
}
void XS_PPMU_DRIVER::XS_PPMU_WRITE_INT_FMT0(PPMU_HW_WRITE_READ *writeRead)
{
  evWrite((reg_names)(writeRead->regInfo->name), writeRead->intValue);
}
void XS_PPMU_DRIVER::XS_PPMU_READ_FLOAT(PPMU_HW_WRITE_READ *writeRead)
{
  //debugdump(*(writeRead->floatValues));
  evRead((reg_names)(writeRead->regInfo->name), *writeRead->pins, *writeRead->floatValues);
  //debugdump(*(writeRead->floatValues));
}
void XS_PPMU_DRIVER::XS_PPMU_WRITE_INT_CHANS(PPMU_HW_WRITE_READ *writeRead)
{
  int numChans = writeRead->chanList->numChans;
  reg_names reg = (reg_names)(writeRead->regInfo->name);
  int value = writeRead->intValue;
  for (int i = 0; i < numChans; i++) {
	evReg.Write(reg,  writeRead->chanList->chans[i], value);
  }
}
/*
void XS_PPMU_DRIVER::XS_PPMU_READ_INT(PPMU_HW_WRITE_READ *writeRead)
{
  evRead(writeRead->regInfo->name, writeRead->pins, writeRead->intValues);
}
*/

