//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighr_clock.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-03-02 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDriver.h"
#include "dighr_clock.h"
#include "target_name.h"

// IDrivers
#include "DspHr/DigHr.h"
#include "InitTester.h"

#include "xseries_dighr/DIGHRGlobals.h"
#include "testerbus/manager/TesterBusIf.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define UTL_DIGHR_MAX_CHANNELS 128
#define DIGHR_CLOCK_NAME         "dighr_clock"
#define DIGHR_CLOCK_GENERIC_NAME "clock"
#define DIGHR_CLOCK_VERSION      BUILD_ID

using namespace UTL;
using namespace LTXC;

namespace {
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VARIABLES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver pointer
DIGHR_CLOCK_DRIVER* DIGHR_CLOCKDriver = NULL;

// property manager pointer
UTL_PROPERTY_MANAGER* DIGHR_CLOCKPropertyManager = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	GDT CLASS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// Define the GDT class here to be used up by this physical driver
//

class DIGHR_CLOCK_GDT_Instrument : public CLOCK_GDT_Instrument
{
    
private:
    enum DIGHR_CLOCK_GDT_PANEL
    {
        DIGHR_CLOCK_GDT_PANEL_MAIN,
    };

public:
    
    DIGHR_CLOCK_GDT_Instrument( int hw_type )  : CLOCK_GDT_Instrument( hw_type )
	{ 
//         printf( "\n *****     Created DIGHR_CLOCK_GDT_Instrument : hardware type %d\n", hw_type );
	}
    
    ~DIGHR_CLOCK_GDT_Instrument()
	{ }
    
    virtual	void 	InitializeSpecific( void );
    
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ATOMIC PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_CLOCK_PR_CONNECT_MODE_DUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_CLOCK_PR_CONNECT_MODE_DUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    
    // constructor
    UTL_DIGHR_CLOCK_PR_CONNECT_MODE_DUT(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, CONNECT_ON) 
        {
        // add valid connection modes: differential and single ended
        AddConstraint(CONNECT_OFF);
        AddConstraint(CONNECT_ON);
        }
};

UTL_DIGHR_CLOCK_PR_CONNECT_MODE_DUT* DIGHR_CLOCKConnectModeDUT = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_CLOCK_PR_CONNECT_STATE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_CLOCK_PR_CONNECT_STATE : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    
    // constructor
    UTL_DIGHR_CLOCK_PR_CONNECT_STATE(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, CONNECT_OFF) 
        {
        // add valid connection states: on and off
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
        }
};

UTL_DIGHR_CLOCK_PR_CONNECT_STATE* DIGHR_CLOCKConnectState = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_CLOCK_PR_FREQUENCY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_CLOCK_PR_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    
    // constructor
    UTL_DIGHR_CLOCK_PR_FREQUENCY(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_FLOAT_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, 1e6) 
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

UTL_DIGHR_CLOCK_PR_FREQUENCY* DIGHR_CLOCKFrequency = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_CLOCK_PR_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_CLOCK_PR_MODE : public UTL_PROPERTY_ENUM_PM1D<CLOCK_MODE>
{
public:
    
    // constructor
    UTL_DIGHR_CLOCK_PR_MODE(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_ENUM_PM1D<CLOCK_MODE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, CLOCK_MODE_OFF) 
        {
        // add valid output clock modes : off, sine and square
        AddConstraint(CLOCK_MODE_OFF);
        AddConstraint(CLOCK_MODE_SINE);
        AddConstraint(CLOCK_MODE_SQUARE);
        }
};

UTL_DIGHR_CLOCK_PR_MODE* DIGHR_CLOCKMode = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_CLOCK_PR_SET
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_CLOCK_PR_SET : public UTL_PROPERTY_STRUCT_PINML
{
public:
    
    // constructor
    UTL_DIGHR_CLOCK_PR_SET (UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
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
        
        // get driver pointer
        DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);
        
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
            dighr->SetPClock((*ipin).GetBoardSlot(), mode, *ifrequency);
            
            // save to cache
            DIGHR_CLOCKMode->SetCache(instance, st.Mode[site][pinIndex]);
            DIGHR_CLOCKFrequency->SetCache(instance, *ifrequency);
            }
        }
};

UTL_DIGHR_CLOCK_PR_SET* DIGHR_CLOCKSet = NULL;
}

void DIGHR_CLOCK_GDT_Instrument::InitializeSpecific( void )
    {
    const	char	*xmlFile = "Dighr_Clock.xml" ;
    
    //	printf( "\n *****     Initialize Specific DIGHR_CLOCK_GDT_Instrument\n" );
    
    //
    //	register the GDT panel for the hardware type
    //
    RegisterPanel( "dighr_clock", DIGHR_CLOCK_GDT_PANEL_MAIN, 
                   new UTL_GDT_PANEL( "GDT_DIGHR_CLOCK_Link", xmlFile, "dighr_clock", GetHardwareType() ) ); 
    
    
    //	output clock enums
    LoadEnum( CLOCK_GDT_PR_MODE,		0, "CLOCK_MODE_OFF",	CLOCK_MODE_OFF );
    LoadEnum( CLOCK_GDT_PR_MODE,		1, "CLOCK_MODE_SINE",	CLOCK_MODE_SINE );
    LoadEnum( CLOCK_GDT_PR_MODE,		2, "CLOCK_MODE_SQUARE",	CLOCK_MODE_SQUARE );
    
    }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHR_CLOCK_DRIVER CLASS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHR_CLOCK_DRIVER::DIGHR_CLOCK_DRIVER()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DIGHR_CLOCK_DRIVER::DIGHR_CLOCK_DRIVER() : UTL_DRIVER(DIGHR_CLOCK_NAME, DIGHR_CLOCK_GENERIC_NAME, DIGHR_CLOCK_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
    {
    // register all supported hardware types
    HWTypeDIGHRCLK = RegisterHardwareType("DIGHRCLK");
    }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHR_CLOCK_DRIVER::Initialize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHR_CLOCK_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
    {
    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || (testerType.compare("Xseries") && testerType.compare("PHX")))
        return; // no tester type found (when no user_config)

    int maxResourcesPerBucket(0);
    // if runtime 
    if (UTL_DRIVER_MODE_RUNTIME == driver_mode)
        {
        // create new resource descriptor

        UTL_RESOURCE_DESCRIPTOR *dighrResource = new UTL_RESOURCE_DSP_DESCRIPTOR("DIGHRCLK", 1, 1, 1, EVc_AnalogPin );
        UTL_RESOURCE_BOARD_INFO	boardInfo;
        
        if (testerType.compare("Xseries") == 0) // legacy tester
            {
            maxResourcesPerBucket =MAX_BOARDS_XSERIES_DIGHR;
            boardInfo.BoardName    = "DIGHR";
            boardInfo.PartNumber   = "974-0240";
            }
        else
            {
            Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
            maxResourcesPerBucket = translator.getMaxPhysicalSlotsPerCage();
            boardInfo.BoardName    = "PHX_DIGHR";
            boardInfo.PartNumber   = "982-0240";
            }
        
        boardInfo.HardwareType = HWTypeDIGHRCLK;
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        dighrResource->AddHardwareType(HWTypeDIGHRCLK, boardInfo);
        
        std::vector< std::string > digPrefixes;
        digPrefixes.push_back( "CLK" );
        dighrResource->SetPrefixes( digPrefixes );
        
        // register descriptor with resource manager
        RegisterResource(dighrResource);
        }
    
    // get instance of property manager
    DIGHR_CLOCKPropertyManager = ::DIGHR_CLOCKDriver->GetPropertyManager();
    
    // register atomic properties
    RegisterProperty (DIGHR_CLOCKSet               = new UTL_DIGHR_CLOCK_PR_SET               (UTL_CLOCK_PR_SET,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ)));
    RegisterProperty (DIGHR_CLOCKConnectState      = new UTL_DIGHR_CLOCK_PR_CONNECT_STATE     (UTL_CLOCK_PR_CONNECT,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty (DIGHR_CLOCKFrequency         = new UTL_DIGHR_CLOCK_PR_FREQUENCY         (UTL_CLOCK_PR_FREQUENCY,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty (DIGHR_CLOCKMode              = new UTL_DIGHR_CLOCK_PR_MODE              (UTL_CLOCK_PR_MODE,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
    
    //	register the GDT instrument for the hardware type
    //
    RegisterGDTInstrument( new DIGHR_CLOCK_GDT_Instrument( HWTypeDIGHRCLK ) );
    
    }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHR_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHR_CLOCK_DRIVER::InitializeEntirePropertyCache ()
    {
    for (short id = 0 ; id < GetPropertiesNum() ; id++)
        if (GetProperty (id))
            GetProperty(id)->InitializeCache();
    }

//-------------------------------------------------------------------------------
// DIGHR_CLOCK_DRIVER::SetBoardIDs()
//-------------------------------------------------------------------------------
// This is called by the driver manager to set OkayToUnload to false 
// in the case of DIGHR_CLOCK boards; the input value for OkayToUnload is true

void DIGHR_CLOCK_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload) 
    {
    OkayToUnload = true;
    std::string boardName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (boardName.empty())
        return; // no tester type found
    else if (!boardName.compare("PHX"))
        boardName += '_'; // PHX tester
    else if (!boardName.compare("Xseries"))
        boardName.clear(); // legacy tester
    else
        return; // not supported system
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, (boardName +UTL_HWTYPE_DIGHR).c_str());
    }


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHR_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHR_CLOCK_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
    {
    DigHR* dighr = (DigHR*)GetIDriverPointer(TH_SLOT_DIGHR);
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
// get_dighr_driver_instance()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern "C" UTL_DRIVER* get_dighr_clock_driver_instance()
    {
    if (!DIGHR_CLOCKDriver)
        {
        DIGHR_CLOCKDriver = new DIGHR_CLOCK_DRIVER();
        }
    return DIGHR_CLOCKDriver;
    }

