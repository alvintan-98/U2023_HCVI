
//
// awghr_clock.cpp
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-06-02 kbasque
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
#include <cmath>

// unison
#include "UnisonDriver.h"
#include "awghr_clock.h"
#include "target_name.h"

// IDrivers
#include "DspHr/AwgHr.h"
#include "InitTester.h"

#include "xseries_awghr/AWGHRGlobals.h"
#include "testerbus/manager/TesterBusIf.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// Define to enable AWGHR_CLOCK tracing, 
//#define TRACE_AWGHR_CLOCK                                        1          

using namespace UTL;
using namespace LTXC;

namespace {
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VARIABLES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  AwgHR *awghr = NULL;

  // driver pointer
  AWGHR_CLOCK_DRIVER* AWGHR_CLOCKDriver = NULL;

  // property manager pointer
  UTL_PROPERTY_MANAGER* AWGHR_CLOCKPropertyManager = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	GDT CLASS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// Define the GDT class here to be used up by this physical driver
//

class AWGHR_CLOCK_GDT_Instrument : public CLOCK_GDT_Instrument
{
private:
    enum AWGHR_CLOCK_GDT_PANEL
    {
        AWGHR_CLOCK_GDT_PANEL_MAIN,
    };
    
public:
    
    AWGHR_CLOCK_GDT_Instrument( int hw_type )  : CLOCK_GDT_Instrument( hw_type )
	{ 
//         	printf( "\n *****     Created AWGHR_CLOCK_GDT_Instrument : hardware type %d\n", hw_type );
	}
    
    ~AWGHR_CLOCK_GDT_Instrument()
	{ }
    
    virtual	void 	InitializeSpecific( void );
    
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ATOMIC PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_CLOCK_PR_CONNECT_STATE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHR_CLOCK_PR_CONNECT_STATE : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    
    // constructor
    UTL_AWGHR_CLOCK_PR_CONNECT_STATE(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResourcesPerBucket, CONNECT_ON) 
        {
        // add valid connection states: on and off
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
        }
};

UTL_AWGHR_CLOCK_PR_CONNECT_STATE* AWGHR_CLOCKConnectState = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_CLOCK_PR_FREQUENCY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHR_CLOCK_PR_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    
    // constructor
    UTL_AWGHR_CLOCK_PR_FREQUENCY(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
        UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResourcesPerBucket, 1e6) 
        {
        }
    
    // get constraints
    void GetConstraints(double& mini, double& maxi) const
        {
        // set constraints: 0Hz to 25Mhz
        mini = 0.0;
        maxi = 25e6;
        }
};

UTL_AWGHR_CLOCK_PR_FREQUENCY* AWGHR_CLOCKFrequency = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_CLOCK_PR_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHR_CLOCK_PR_MODE : public UTL_PROPERTY_ENUM_PM1D<CLOCK_MODE>
{
public:
    
    // constructor
    UTL_AWGHR_CLOCK_PR_MODE(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
        UTL_PROPERTY_ENUM_PM1D<CLOCK_MODE> (property_id, description, maxResourcesPerBucket, CLOCK_MODE_OFF) 
        {
        // add valid output clock modes : off, sine and square
        AddConstraint(CLOCK_MODE_OFF);
        AddConstraint(CLOCK_MODE_SINE);
        AddConstraint(CLOCK_MODE_SQUARE);
        }
};

UTL_AWGHR_CLOCK_PR_MODE* AWGHR_CLOCKMode = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_CLOCK_PR_SET
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHR_CLOCK_PR_SET : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
    
        // constructor
        UTL_AWGHR_CLOCK_PR_SET(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
            UTL_PROPERTY_STRUCT_PINML(property_id, description) 
            {
            }
        
    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
        {
        // get reference to struct
        const UTL_CLOCK_SET_STRUCT& st =(const UTL_CLOCK_SET_STRUCT&) value;
        
        // check task
        if (st.Task == UTL_CLOCK_FREQ_MODE_LVL_TASK)
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Level not supported", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            return false;
            }

        // check task
        if (st.Task != UTL_CLOCK_FREQ_MODE_TASK)
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            return false;
            }

        // validate frequency
        double freq;
	utl_IPinMLIter     ipin;
	utl_IRFloatM1DIter freqIter( st.Frequency, ipin );
        for ( ipin = pins.Begin(); !ipin.End(); ipin++ )
            {
            freq = *freqIter;
            if ((freq > 25e6) || (freq < 0))
                {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of range", UTL_VOID, NO_SITES, "Frequency", FloatS(freq), __FILE__, __LINE__);
                return false;
                }
            }

        // validate mode
        ClockModeS mode;
	utl_IREnumM1DIter modeIter( st.Mode, ipin );
        for ( ipin = pins.Begin(); !ipin.End(); ipin++ )
            {
            mode = (CLOCK_MODE)(*modeIter);
            if ((mode != CLOCK_MODE_OFF) && (mode != CLOCK_MODE_SINE) && (mode != CLOCK_MODE_SQUARE))
                {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of range", UTL_VOID, NO_SITES, "Mode", mode, __FILE__, __LINE__);
                return false;
                }
            }
        return true;
        }
    
    // validate for hardware type
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
        {
        // get reference to struct
        const UTL_CLOCK_SET_STRUCT& st =(const UTL_CLOCK_SET_STRUCT&) value;
        
        // check task
        if (st.Task == UTL_CLOCK_FREQ_MODE_LVL_TASK)
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Level not supported", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            return false;
            }

        // check task
        if (st.Task != UTL_CLOCK_FREQ_MODE_TASK)
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            return false;
            }

        // validate frequency
        FloatM freq = st.Frequency[pin_index];
        if ((freq > 25e6) || (freq < 0))
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of range", UTL_VOID, NO_SITES, "Frequency", freq, __FILE__, __LINE__);
            return false;
            }

        // validate mode
        ClockModeM mode;
        mode = st.Mode[pin_index];
        if ((mode != CLOCK_MODE_OFF) && (mode != CLOCK_MODE_SINE) && (mode != CLOCK_MODE_SQUARE))
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of range", UTL_VOID, NO_SITES, "Mode", mode, __FILE__, __LINE__);
            return false;
            }
        return true;
        }
        
        // write
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
            {
            // get reference to struct
            const UTL_CLOCK_SET_STRUCT& st = (const UTL_CLOCK_SET_STRUCT&) value;
            
            // define clock mode
            DSPHR_PCLOCKMODE mode = DSPHR_PCLOCK_OFF;
            if (st.Mode == CLOCK_MODE_SINE)
                mode = DSPHR_PCLOCK_SINE;
            else if (st.Mode == CLOCK_MODE_SQUARE)
                mode = DSPHR_PCLOCK_SQUARE;
            
            // loop pins and data
            utl_IPinMLIter ipin;
            utl_IRFloatM1DIter ifrequency(st.Frequency, ipin);
            for (ipin = pins.Begin(); !ipin.End(); ipin++)
                {
                // get pin info
                int instance = (*ipin).GetInstance();
                SITE  site     = (*ipin).GetSite();
                int   pinIndex = (*ipin).GetPinIndex();
                
                // set clock mode and frequency
                awghr->SetPClock((*ipin).GetBoardSlot(), mode, *ifrequency);
                
                // save to cache
                AWGHR_CLOCKMode->SetCache(instance, st.Mode[site][pinIndex]);
                AWGHR_CLOCKFrequency->SetCache(instance, *ifrequency);
                }
            }
    };

UTL_AWGHR_CLOCK_PR_SET* AWGHR_CLOCKSet = NULL;
}

void AWGHR_CLOCK_GDT_Instrument::InitializeSpecific( void )
    {
    const	char	*xmlFile = "Awghr_Clock.xml" ;
    
    //	printf( "\n *****     Initialize Specific AWGHR_CLOCK_GDT_Instrument\n" );
    
    //
    //	register the GDT panel for the hardware type
    //
    RegisterPanel( "awghr_clock", AWGHR_CLOCK_GDT_PANEL_MAIN, 
                   new UTL_GDT_PANEL( "GDT_AWGHR_CLOCK_Link", xmlFile, "awghr_clock", GetHardwareType() ) ); 
    
    
    //	output clock enums
    LoadEnum( CLOCK_GDT_PR_MODE,		0, "CLOCK_MODE_OFF",	CLOCK_MODE_OFF );
    LoadEnum( CLOCK_GDT_PR_MODE,		1, "CLOCK_MODE_SINE",	CLOCK_MODE_SINE );
    LoadEnum( CLOCK_GDT_PR_MODE,		2, "CLOCK_MODE_SQUARE",	CLOCK_MODE_SQUARE );
    
    }


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AWGHR_CLOCK_DRIVER CLASS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AWGHR_CLOCK_DRIVER::AWGHR_CLOCK_DRIVER()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
AWGHR_CLOCK_DRIVER::AWGHR_CLOCK_DRIVER() : UTL_DRIVER("awghr_clock", "clock", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
    {
    // register all supported hardware types
    HWTypeAWGHRCLK = RegisterHardwareType("AWGHRCLK");
    
    }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AWGHR_CLOCK_DRIVER::Initialize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AWGHR_CLOCK_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
    {
    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || (testerType.compare("Xseries") && testerType.compare("PHX")))
        return; // no tester type found (when no user_config)
    
    int maxResourcesPerBucket(0);

    // if runtime 
    //
    if (UTL_DRIVER_MODE_RUNTIME == driver_mode) 
        {
        UTL_RESOURCE_BOARD_INFO	boardInfo;
        if (!testerType.compare("Xseries")) 
            { // legacy tester
            maxResourcesPerBucket  = MAX_BOARDS_XSERIES_AWGHR;
            boardInfo.BoardName    = "AWGHR";
            boardInfo.PartNumber   = "974-0239";
            }
        else if (!testerType.compare("PHX")) 
            { // PHX tester
            Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
            maxResourcesPerBucket  = translator.getMaxPhysicalSlotsPerCage();
            boardInfo.BoardName    = "PHX_AWGHR";
            boardInfo.PartNumber   = "982-0239";
            }
        
        // Register the resource descriptor:
        UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_RESOURCE_DSP_DESCRIPTOR("AWGHRCLK", 1, 1, 1, EVc_AnalogPin );
        boardInfo.HardwareType = HWTypeAWGHRCLK;
        boardInfo.Revision   	 = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        rsrc->AddHardwareType(HWTypeAWGHRCLK, boardInfo);
        
        std::vector< std::string > awgPrefixes;
        awgPrefixes.push_back( "CLK" );
        rsrc->SetPrefixes( awgPrefixes );

        // register descriptor with resource manager
        //
        RegisterResource(rsrc);
        }
    
    // Get pointer to legacy StepTech driver as file scope pointer and it'll be referenced by many other entities in file scope
    awghr = (AwgHR*) GetIDriverPointer(TH_SLOT_AWGHR);
    
    // register atomic properties
    RegisterProperty (AWGHR_CLOCKSet               = new UTL_AWGHR_CLOCK_PR_SET               (UTL_CLOCK_PR_SET,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), maxResourcesPerBucket));
    RegisterProperty (AWGHR_CLOCKConnectState      = new UTL_AWGHR_CLOCK_PR_CONNECT_STATE     (UTL_CLOCK_PR_CONNECT,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty (AWGHR_CLOCKFrequency         = new UTL_AWGHR_CLOCK_PR_FREQUENCY         (UTL_CLOCK_PR_FREQUENCY,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty (AWGHR_CLOCKMode              = new UTL_AWGHR_CLOCK_PR_MODE              (UTL_CLOCK_PR_MODE,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    
    // get instance of property manager
    //
    AWGHR_CLOCKPropertyManager = ::AWGHR_CLOCKDriver->GetPropertyManager();
    
    //	register the GDT instrument for the hardware type
    //
    RegisterGDTInstrument( new AWGHR_CLOCK_GDT_Instrument( HWTypeAWGHRCLK ) );
    
    }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AWGHR_CLOCK_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AWGHR_CLOCK_DRIVER::InitializeEntirePropertyCache ()
    {
    for (short id = 0 ; id < GetPropertiesNum() ; id++)
        if (GetProperty (id))
            GetProperty(id)->InitializeCache();
    }

//-------------------------------------------------------------------------------
// AWGHR_CLOCK_DRIVER::SetBoardIDs()
//-------------------------------------------------------------------------------
// This is called by the driver manager to set OkayToUnload to false 
// in the case of AWGHR_CLOCK boards; the input value for OkayToUnload is true

void AWGHR_CLOCK_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
    {
    OkayToUnload = true;
    std::string boardName(Core::TesterBusIf().getSystemConfiguratorName());
    if (boardName.empty())
        return; // no tester type found
    else if (!boardName.compare("PHX"))
        boardName += '_'; // PHX tester
    else if (!boardName.compare("Xseries"))
        boardName.clear(); // legacy tester
    else
        return; // not supported system
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, (boardName + UTL_HWTYPE_AWGHR).c_str());
//     std::cout << "Returning from awghr_clock SetBoardIDs with OkayToUnload = " << OkayToUnload << std::endl;
    }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AWGHR_CLOCK_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AWGHR_CLOCK_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
    {
    AwgHR* awghr_clock = (AwgHR*) GetIDriverPointer (TH_SLOT_AWGHR);
    
    switch (driver_event)
        {
    	case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
            InitializeEntirePropertyCache (); 
            
    	case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    
        case UTL_DRIVER_EVENT_PROGRAM_START:
    	case UTL_DRIVER_EVENT_END_OF_TEST:            
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
        default:
            break;
        }
    }




//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// get_awghr_clock_driver_instance()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
extern "C" UTL_DRIVER* get_awghr_clock_driver_instance()
    {
    if ( ! AWGHR_CLOCKDriver )
	{
        AWGHR_CLOCKDriver = new AWGHR_CLOCK_DRIVER();
	}
    return AWGHR_CLOCKDriver;
    }
