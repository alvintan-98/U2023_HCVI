////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2009-2018, Todor Petrov
// DCTEST APPS DRIVER
////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "dev/UTLDCTestSetupManager.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"

// The driver class:
class DCTEST_DRIVER : public UTL_DRIVER
{
public:
    DCTEST_DRIVER() :
		UTL_DRIVER (DCTEST_NAME, BUILD_ID, UTL_DRIVER_TYPE_GENERIC_APPS) {}

  
	// Register properties
	void Initialize( UTL_DRIVER_MODE driver_mode );

	// Initialization stuff                      
	void ProcessEvent(UTL_DRIVER_EVENT driver_event);
};

namespace UTL {
  // The User API instance:
  UTL_DCTEST DCTEST; // useless since all methods are static be still define for completeness
}

// The driver pointer:
static DCTEST_DRIVER *DCTestDriver = NULL;

// The manager pointers:
static UTL_DRIVER_MANAGER* drvMgr = NULL;
static UTL_PROPERTY_MANAGER* PropMan = NULL;
static UTL_PROPERTY_MANAGER* ViPropMan = NULL;

static bool isPHX = false;

void DCTEST_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode )
{
	// Register property names
	RegisterPropertyName (UTL_DCTEST_PR_EXECUTE, "EXECUTE",	"", 
    	UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
	RegisterPropertyName (UTL_DCTEST_PR_READ_MEASURE, "READ_MEASURE",	"", 
    	UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);

	// Save the managers that will be used:
	drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	PropMan = GetPropertyManager();
	ViPropMan = drvMgr->GetPropertyManager(VI_NAME);

    isPHX = !LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX");
}

void DCTEST_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
	switch (driver_event)
	{
		case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
		case UTL_DRIVER_EVENT_END_OF_TEST:
        	UTL_DCTEST_SETUP_MANAGER::GetInstance()->ClearSetups();
			break;
	}
}

// Get the driver instance:
extern "C" UTL_DRIVER* get_dc_test_driver_instance()
{
 	if (DCTestDriver == NULL)
		DCTestDriver = new DCTEST_DRIVER();
	return DCTestDriver;
}

////////////////////////////////////////////////////////////////////////////////
// Setup API

void		UTL_DCTEST::Setup	(const PinML&				Pins, 
							 	 const VIForceTypeS&		ForceType,
                             	 const FloatM1D&			ForceValue,
                             	 const FloatM1D&			ForceRange,
							 	 const VIMeasureTypeS&		MeasureType,
                             	 const FloatM1D&			MeasureRange,
                             	 const FloatM1D&			ClampMaxValue,
                             	 const FloatM1D&			ClampMinValue,
                             	 const FloatM1D&			HighLimit,
                             	 const FloatM1D&			LowLimit)
{
	IDRIVER_TRACE();
	UTL_DCTEST_SETUP_MANAGER::GetInstance()->AddSetup (Pins,
    												   ForceType,
                                                       ForceValue,
                                                       ForceRange,
                                                       MeasureType,
                                                       MeasureRange,
                                                       ClampMaxValue,
                                                       ClampMinValue,
                                                       HighLimit,
                                                       LowLimit);
}                                 

void		UTL_DCTEST::Setup	(const PinML&				Pins, 
							 	 const VIForceTypeS&		ForceType,
                             	 const FloatM1D&			ForceValue,
                             	 const FloatM1D&			ForceRange,
							 	 const VIMeasureTypeS&		MeasureType,
                             	 const FloatM1D&			MeasureRange,
                             	 const FloatM1D&			ClampMaxValue,
                             	 const FloatM1D&			ClampMinValue)
{
	IDRIVER_TRACE();
	UTL_DCTEST_SETUP_MANAGER::GetInstance()->AddSetup (Pins,
    												   ForceType,
                                                       ForceValue,
                                                       ForceRange,
                                                       MeasureType,
                                                       MeasureRange,
                                                       ClampMaxValue,
                                                       ClampMinValue,
                                                       UTL_VOID,
                                                       UTL_VOID);
}                                 

void		UTL_DCTEST::Setup	(const PinML&				Pins, 
								 const VIForceTypeS&		ForceType,
                            	 const FloatM&				ForceValue,
                            	 const FloatM&				ForceRange,
								 const VIMeasureTypeS&		MeasureType,
                            	 const FloatM&				MeasureRange,
                            	 const FloatM&				ClampMaxValue,
                            	 const FloatM&				ClampMinValue,
                            	 const FloatM&				HighLimit,
                            	 const FloatM&				LowLimit)
{
	IDRIVER_TRACE();
	UTL_DCTEST_SETUP_MANAGER::GetInstance()->AddSetup (Pins,
    												   ForceType,
                                                       ForceValue,
                                                       ForceRange,
                                                       MeasureType,
                                                       MeasureRange,
                                                       ClampMaxValue,
                                                       ClampMinValue,
                                                       HighLimit,
                                                       LowLimit);
}                                 

void		UTL_DCTEST::Setup	(const PinML&				Pins, 
								 const VIForceTypeS&		ForceType,
                            	 const FloatM&				ForceValue,
                            	 const FloatM&				ForceRange,
								 const VIMeasureTypeS&		MeasureType,
                            	 const FloatM&				MeasureRange,
                            	 const FloatM&				ClampMaxValue,
                            	 const FloatM&				ClampMinValue)
{
	IDRIVER_TRACE();
	UTL_DCTEST_SETUP_MANAGER::GetInstance()->AddSetup (Pins,
    												   ForceType,
                                                       ForceValue,
                                                       ForceRange,
                                                       MeasureType,
                                                       MeasureRange,
                                                       ClampMaxValue,
                                                       ClampMinValue,
                                                       UTL_VOID,
                                                       UTL_VOID);
}

////////////////////////////////////////////////////////////////////////////////
// Measure API

void		UTL_DCTEST::Measure		(const PinML&					Pins, 
							 		 const MeasureMethodS&			MeasureMethod, 
							 		 const OptimizationMethodS&		OptimizationMethod, 
							 		 const VIConnectSequenceS&		Sequence, 
							 		 const FloatS&					SettlingDelay, 
							 		 const FloatM1D&				MeasureDelay, 
							 		 const UnsignedM1D&				Average,
                                     	   FloatM1D&				Result,
									 const FloatM1D&				SimulatedValue)
{
	IDRIVER_TRACE();

	// Go do it:
	PropMan->WriteProperty (UTL_DCTEST_PR_EXECUTE, Pins,
    	UTL_DCTEST_EXECUTE_STRUCT (UTL_DCTEST_EXECUTE_TASK_MEASURE,
        						   MeasureMethod, OptimizationMethod, 
        						   Sequence, SettlingDelay, MeasureDelay, Average));
	// Get the measurements. This needs to be a separate call because of the simulated
    // value (sim database, etc.)
	if (!Result.GetSize())
    	Result.Resize(Pins.GetNumPins(), SV_CONTENT_LOSE);
	PropMan->ReadProperty (UTL_DCTEST_PR_READ_MEASURE, Pins, Result, SimulatedValue);

	// Set the units:
	Result.SetUnits(
    	(UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetLastMeasureType() == VI_MEASURE_V) ? 
        "V": "A"); 
}

void		UTL_DCTEST::Measure		(const PinML&				Pins, 
							 		 const MeasureMethodS&		MeasureMethod, 
							 		 const OptimizationMethodS&	Optimizationmethod, 
							 		 const VIConnectSequenceS&	Sequence, 
							 		 const FloatS&				SettlingDelay, 
							 		 const FloatM&				MeasureDelay, 
							 		 const UnsignedM&			Average,
                                     	   FloatM1D&			Result,
									 const FloatM1D&			SimulatedValue)
{
	int num_pins = Pins.GetNumPins();
    FloatM1D 	MeasureDelayArr;
    UnsignedM1D AverageArr (num_pins, Average);

    if (MeasureDelay.Valid())
    {
    	MeasureDelayArr.Resize (num_pins);
        MeasureDelayArr = MeasureDelay;
    }    
    else 
    	MeasureDelayArr = UTL_VOID;    

	Measure (Pins, MeasureMethod, Optimizationmethod, 
					Sequence, SettlingDelay, MeasureDelayArr, 
					AverageArr, Result, SimulatedValue);
}

void		UTL_DCTEST::Measure		(const PinML&				Pins, 
							 		 const MeasureMethodS&		MeasureMethod, 
							 		 const OptimizationMethodS&	Optimizationmethod, 
							 		 const VIConnectSequenceS&	Sequence, 
							 		 const FloatS&				SettlingDelay, 
							 		 const FloatM&				MeasureDelay, 
							 		 const UnsignedM&			Average,
                                     	   FloatM1D&			Result,
									 const FloatM&				SimulatedValue)
{
	int num_pins = Pins.GetNumPins();
    UnsignedM1D AverageArr (num_pins, Average);
    FloatM1D 	MeasureDelayArr;
    FloatM1D 	SimulatedValueArr;

    if (MeasureDelay.Valid())
    {
    	MeasureDelayArr.Resize (num_pins);
        MeasureDelayArr = MeasureDelay;
    }    
    else 
    	MeasureDelayArr = UTL_VOID;    

    if (SimulatedValue.Valid())
    {
    	SimulatedValueArr.Resize (num_pins);
        SimulatedValueArr = SimulatedValue;
    }    
    else 
    	SimulatedValueArr = UTL_VOID;    

	Measure (Pins, MeasureMethod, Optimizationmethod, 
					Sequence, SettlingDelay, MeasureDelayArr, 
					AverageArr, Result, SimulatedValueArr);
}

void		UTL_DCTEST::Measure		(const PinM&				Pin, 
							 		 const MeasureMethodS&		MeasureMethod, 
							 		 const OptimizationMethodS&	Optimizationmethod, 
							 		 const VIConnectSequenceS&	Sequence, 
							 		 const FloatS&				SettlingDelay, 
							 		 const FloatM&				MeasureDelay, 
							 		 const UnsignedM&			Average,
                                     	   FloatM&				Result,
									 const FloatM&				SimulatedValue)
{
    UnsignedM1D AverageArr (1, Average);
    FloatM1D 	MeasureDelayArr;
    FloatM1D 	SimulatedValueArr;
    FloatM1D 	ResultArr (1);

    if (MeasureDelay.Valid())
    {
    	MeasureDelayArr.Resize (1);
        MeasureDelayArr = MeasureDelay;
    }    
    else 
    	MeasureDelayArr = UTL_VOID;    

    if (SimulatedValue.Valid())
    {
    	SimulatedValueArr.Resize (1);
        SimulatedValueArr = SimulatedValue;
    }    
    else 
    	SimulatedValueArr = UTL_VOID;    

	Measure ((PinML)Pin, MeasureMethod, Optimizationmethod, 
					Sequence, SettlingDelay, MeasureDelayArr, 
					AverageArr, ResultArr, SimulatedValueArr);
    Result = ResultArr[0];                
}

void        UTL_DCTEST::Measure     (const PinML&               Pins,
                                     const VI_FORCE_TYPE        ForceType,
                                     const double               ForceValue,
                                     const double               ForceRange,
                                     const double               ClampMaxValue,
                                     const double               ClampMinValue,
                                     const VI_MEASURE_TYPE      MeasureType,
                                     const double               MeasureRange,
                                     const unsigned             Samples,
                                     const double               SettlingDelay,
                                     const VI_CONNECT_SEQUENCE  Sequence,
                                           FloatM1D&            Result,
                                     const FloatM&              SimulatedValue)
{
    IDRIVER_TRACE();
    if ( !Pins.Valid() ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DCTEST.Measure(PinML Pins, ...) : Invalid Pins argument.", Pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    int num_pins = Pins.GetNumPins();
    if ( 0 == num_pins ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DCTEST.Measure(PinML Pins, ...) : Empty Pins argument.", Pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    if (!isPHX) {
        UTL_ErrorValueList errors;
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "DCTEST.Measure() is not supported on Diamond or X-Series testers.", NO_SITES, errors, __FILE__, __LINE__);
        return;
    }

    if ( UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() ) {
        UTL_ErrorValueList errors;
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "DCTEST.Measure() is not supported in bus sequences.", NO_SITES, errors, __FILE__, __LINE__);
        return;
    }

    if ( 0 == Result.GetSize() )
        Result.Resize(num_pins, SV_CONTENT_LOSE);

    FloatM1D SimulatedValueArr(num_pins);
    if ( SimulatedValue.Valid() ) {
        SimulatedValueArr = ( SimulatedValue == UTL_VOID ) ? 0.0 : SimulatedValue;
    } else {
        SimulatedValueArr = 0.0;
    }

    // The instrument driver CFM implementation needs to care about potentially queued system delays
    // prior to executing the force since e.g. the test programmer may have performed a connect
    // before calling this API and that connect needs to settle before forcing to avoid hot switching.

    ViPropMan->WriteProperty(VI_PR_CFM, Pins, UTL_VI_CFM_STRUCT(UTL_VI_CFM_SETUP_AND_START_TASK,
        ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue,
        MeasureType, MeasureRange, Samples, SettlingDelay, Sequence));

    ViPropMan->ReadProperty(VI_PR_READ_MEASURE_AVERAGE, Pins, Result, SimulatedValueArr);
    // Set the units:
    Result.SetUnits((VI_MEASURE_I == MeasureType) ? "A": "V");

    if ( (VI_DISCONNECT_AFTER == Sequence) || (VI_CONNECT_AND_DISCONNECT == Sequence) ) {
        // Perform the UTL_VI_CFM_DISCONNECT_TASK
        ViPropMan->WriteProperty(VI_PR_CFM, Pins, UTL_VI_CFM_STRUCT());
    }
}

////////////////////////////////////////////////////////////////////////////////
// GetInfo API

DCTESTInfoStruct UTL_DCTEST::GetInfo (const PinML& Pins) 
{
	IDRIVER_TRACE();

	DCTESTInfoStruct info;
	UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetInfo (Pins, info);
	return info;
}

////////////////////////////////////////////////////////////////////////////////
// GetLowLimits API

FloatM1D UTL_DCTEST::GetLowLimits (const PinML& Pins)
{
	IDRIVER_TRACE();

	FloatM1D limits;
	UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetLowLimits (Pins, limits);
	return limits;
}

FloatM UTL_DCTEST::GetLowLimits	(const PinM& Pin)
{
	return GetLowLimits((PinML)Pin)[0];
}

////////////////////////////////////////////////////////////////////////////////
// GetHighLimits API

FloatM1D UTL_DCTEST::GetHighLimits (const PinML& Pins)
{
	IDRIVER_TRACE();

	FloatM1D limits;
	UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetHighLimits (Pins, limits);
	return limits;
}

FloatM UTL_DCTEST::GetHighLimits (const PinM& Pin)
{
	return GetHighLimits((PinML)Pin)[0];
}
