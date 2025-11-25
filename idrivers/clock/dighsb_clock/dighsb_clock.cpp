////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Dighsb_clock.cpp - Implementation file for the DIGHSB_CLOCK Unison physical driver. 
//  Converted to plugin driver.  SetBoardID no longer used.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Unison Header Files
#include "UnisonDriver.h"
#include "dighsb_clock.h"
#include "target_name.h"

// StepTech Legacy IDrivers
#include "DigHsb/DigHsb.h"
#include "InitTester.h"

#include "xseries_dighsb/DIGHSBGlobals.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace UTL;
using namespace LTXC;

#define DIGHSB_CLOCK_PHYSICAL_NAME    	"dighsb_clock"
#define DIGHSB_CLOCK_GENERIC_NAME     	"dsp"
#define DIGHSB_CLOCK_VERSION          	BUILD_ID

//#define TRACE_DIGHSB_CLOCK				1               // Define to enable DIGHSB_CLOCK tracing, don't define to disable DIGHSB_CLOCK tracing

namespace {
// File Scope Statics
StiDigHsb*               DigHSBDriver = NULL;    // Ptr to legacy driver
DIGHSB_CLOCK_DRIVER*     DIGHSB_CLOCKDriver = NULL;    // Ptr to physical Unison driver
UTL_PROPERTY_MANAGER*    CLOCKPropertyManager = NULL;	
UTL_PROPERTY_MANAGER*    DSPPropertyManager = NULL;	
UTL_DELAY_MANAGER*       DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
UTL_RESOURCE_DESCRIPTOR* Dighsb_ClockResourceDescriptor;
UTL_RESOURCE_MANAGER*    DIGHSB_CLOCKRM = NULL;    

int dighsb_base_resource = 0;
int HWTypeDIGHSB = 0;

//-------------------------------------------------------------------------------
// UTL_DIGHSB_CLOCK_PR_CONNECT_STATE_DUT
//-------------------------------------------------------------------------------
class UTL_DIGHSB_CLOCK_PR_CONNECT_STATE_DUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_DIGHSB_CLOCK_PR_CONNECT_STATE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_ON)
    {
      // add valid connection paths: DUT, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

UTL_DIGHSB_CLOCK_PR_CONNECT_STATE_DUT* DIGHSB_CLOCKConnectStateDUT = NULL;
DIGHSB_CLKSEL legacyClockSource = DIGHSB_CLKSEL_NONE;


//=========================================================================================================================// 
// UNISON GDT CLASS 
//=========================================================================================================================// 
 
//------------------------------------------------------------------------------------------------- 
// Class used to create the DIGHSB_CLOCK GDT panels and enumerations. 
//------------------------------------------------------------------------------------------------- 
class DIGHSB_CLOCK_GDT_Instrument: public CLOCK_GDT_Instrument 
{ 
private:
    enum DIGHSB_CLOCK_GDT_PANEL
    {
        DIGHSB_CLOCK_GDT_PANEL_MAIN,
    };
  
public: 
    DIGHSB_CLOCK_GDT_Instrument(int hw_type) : CLOCK_GDT_Instrument(hw_type) 
    {
//     printf( "\n *****     Created DIGHSB_CLOCK_GDT_Instrument : hardware type %d\n", hw_type );
    } 

    ~DIGHSB_CLOCK_GDT_Instrument() 
    {
    } 
        
    virtual void InitializeSpecific(void);
    
}; 

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_CLOCK_PR_CONNECT_STATE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_CLOCK_PR_CONNECT_STATE : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    
    // constructor
    UTL_DIGHSB_CLOCK_PR_CONNECT_STATE(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResourcesPerBucket, CONNECT_OFF) 
        {
        // add valid connection states: on and off
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
        }
};

UTL_DIGHSB_CLOCK_PR_CONNECT_STATE* DIGHSB_CLOCKConnectState = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_CLOCK_PR_FREQUENCY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_CLOCK_PR_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    
    // constructor
    UTL_DIGHSB_CLOCK_PR_FREQUENCY(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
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

UTL_DIGHSB_CLOCK_PR_FREQUENCY* DIGHSB_CLOCKFrequency = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_CLOCK_PR_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_CLOCK_PR_MODE : public UTL_PROPERTY_ENUM_PM1D<CLOCK_MODE>
{
public:
    
    // constructor
    UTL_DIGHSB_CLOCK_PR_MODE(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
        UTL_PROPERTY_ENUM_PM1D<CLOCK_MODE> (property_id, description, maxResourcesPerBucket, CLOCK_MODE_OFF) 
        {
        // add valid output clock modes : off, sine and square
        AddConstraint(CLOCK_MODE_OFF);
        AddConstraint(CLOCK_MODE_SINE);
        AddConstraint(CLOCK_MODE_SQUARE);
        }
};

UTL_DIGHSB_CLOCK_PR_MODE* DIGHSB_CLOCKMode = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_CLOCK_PR_SET
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_CLOCK_PR_SET : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
    
        // constructor
        UTL_DIGHSB_CLOCK_PR_SET(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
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
            if ((freq > 400e6) || (freq < 0))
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
        if ((freq > 400e6) || (freq < 0))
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
        StiDigHsb* dighsb = (StiDigHsb*) GetIDriverPointer (TH_SLOT_DIGHSB);
        
        // loop pins and data
        utl_IPinMLIter ipin;
        utl_IRFloatM1DIter ifrequency(st.Frequency, ipin);
        int dig_instance = 0;
        
        // Assure DIGHSB propertyManager info is in context prior to requesting instance info.
        UTL_PROPERTY_MANAGER::StuffContext stuffer(DSPPropertyManager, UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, HWTypeDIGHSB);
        UTL_PROPERTY_FLOAT_PM1D* DIGHSBSampleRate    = (UTL_PROPERTY_FLOAT_PM1D *)(DSPPropertyManager->GetPropertyInstance(UTL_DSP_PR_SAMPLE_RATE));
        UTL_PROPERTY_FLOAT_PM1D* DIGHSBConverterRate = (UTL_PROPERTY_FLOAT_PM1D *)(DSPPropertyManager->GetPropertyInstance(UTL_DSP_PR_CONVERTER_RATE));
            
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
            {
            // get pin info
            int   instance = (*ipin).GetInstance();
            SITE  site     = (*ipin).GetSite();
            int   pinIndex = (*ipin).GetPinIndex();
            int   slot     = (*ipin).GetBoardSlot();
            dig_instance   = (instance * 4);  // All channels are the same, so use chan 0
            
            // set clock mode and frequency
            dighsb->SetClock(slot, DIGHSB_CLKSEL_DDS, *ifrequency);
            
            // Set the AWGHSB sample clock cache to make sure the GDTs are in sync
            
            // Need to do this for 4 consecutive awghsb channels on the board
            for (int chan_no = 0 ; chan_no <= 3 ; chan_no++)
                {
                dig_instance = (instance * 4) + chan_no;

//                 std::cout << "dig_instance: "  << dig_instance << "  clock instance: " << instance << std::endl;

//                 DIGHSBSampleRate->SetCache(dig_instance, new_sr);
                DIGHSBConverterRate->SetCache(dig_instance, *ifrequency);
                }
            // save to cache
            DIGHSB_CLOCKMode->SetCache(instance, st.Mode[site][pinIndex]);
            DIGHSB_CLOCKFrequency->SetCache(instance, *ifrequency);
            }
        }
    };

UTL_DIGHSB_CLOCK_PR_SET* DIGHSB_CLOCKSet = NULL;
}

void DIGHSB_CLOCK_GDT_Instrument::InitializeSpecific( void )
    {
    const	char	*xmlFile = "Dighsb_Clock.xml" ;
    
    printf( "\n *****     Initialize Specific DIGHSB_CLOCK_GDT_Instrument\n" );
    
    //
    //	register the GDT panel for the hardware type
    //
    RegisterPanel( "dighsb_clock",  DIGHSB_CLOCK_GDT_PANEL_MAIN,
                   new UTL_GDT_PANEL("GDT_DIGHSB_CLOCK_Link", xmlFile, "dighsb_clock", GetHardwareType() ) ); 
    }

//=========================================================================================================================//
//=========================================================================================================================//
// UNISON PHYSICAL DRIVER CLASS
//=========================================================================================================================//
//=========================================================================================================================//

//-------------------------------------------------------------------------------
// DIGHSB_CLOCK_DRIVER::DIGHSB_CLOCK_DRIVER()
//-------------------------------------------------------------------------------
DIGHSB_CLOCK_DRIVER::DIGHSB_CLOCK_DRIVER() : UTL_DRIVER("dighsb_clock", "clock", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
    {
    // register all supported hardware types
    HWTypeDIGHSBCLK     = RegisterHardwareType("DIGHSBCLK");
    }


// Informs driver manager if there are any boards (if so, keeps driver loaded)
void DIGHSB_CLOCK_DRIVER::SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool& OkayToUnload)
{
  LTXC::Core::Resource digRsrcs("DIGHSB");  // Awghsb is the basic type all boards support.
  OkayToUnload = digRsrcs.empty();
}

//--------------------------------------------------------------------------------------------------------------------------
//
// DIGHSB_CLOCK_DRIVER::Initialize()
//
//--------------------------------------------------------------------------------------------------------------------------
void DIGHSB_CLOCK_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
#ifdef TRACE_DIGHSB_CLOCK
        printf("TRACE[DIGHSB_CLOCK]=> Entering DIGHSB_CLOCK_DRIVER::Initialize\n");
#endif
	
    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || (testerType.compare("Xseries") && testerType.compare("PHX")))
        return; // no tester type found (when no user_config)

    int maxResourcesPerBucket(0);

    if (UTL_DRIVER_MODE_RUNTIME == driver_mode)
        {
        UTL_RESOURCE_BOARD_INFO	boardInfo;
        if (!testerType.compare("Xseries")) 
            { // legacy tester
            maxResourcesPerBucket = MAX_BOARDS_XSERIES_DIGHSB;
            boardInfo.BoardName 	= "DIGHSB";
            boardInfo.PartNumber 	= "974-1004";
            }
        else if (!testerType.compare("PHX")) 
            { // PHX tester
            Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
            maxResourcesPerBucket = translator.getMaxPhysicalSlotsPerCage();

            boardInfo.BoardName 	= "PHX_DIGHSB";
            boardInfo.PartNumber 	= "982-1004";
            }

        // Register the resource descriptor:
        UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_RESOURCE_DSP_DESCRIPTOR("DIGHSBCLK", 1, 1, 1, EVc_AnalogPin );
        boardInfo.HardwareType 	= HWTypeDIGHSBCLK;
        boardInfo.Revision   	= "";
        boardInfo.MinVariation  = 0;
        boardInfo.MaxVariation  = 255;
        rsrc->AddHardwareType(HWTypeDIGHSBCLK, boardInfo);
        
        std::vector< std::string >	digPrefixes;
        digPrefixes.push_back( "CLK" );
        rsrc->SetPrefixes( digPrefixes );
        
        RegisterResource(rsrc);
    }
    
    // Get pointer to legacy StepTech driver as file scope pointer and it'll be referenced by many other entities in file scope
    DigHSBDriver = (StiDigHsb*)GetIDriverPointer(TH_SLOT_DIGHSB);

    // Create singleton property instances
    // register atomic properties
    RegisterProperty (DIGHSB_CLOCKSet               = new UTL_DIGHSB_CLOCK_PR_SET               (UTL_CLOCK_PR_SET,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), maxResourcesPerBucket));
    RegisterProperty (DIGHSB_CLOCKConnectState      = new UTL_DIGHSB_CLOCK_PR_CONNECT_STATE     (UTL_CLOCK_PR_CONNECT,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty (DIGHSB_CLOCKFrequency         = new UTL_DIGHSB_CLOCK_PR_FREQUENCY         (UTL_CLOCK_PR_FREQUENCY,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty (DIGHSB_CLOCKMode              = new UTL_DIGHSB_CLOCK_PR_MODE              (UTL_CLOCK_PR_MODE,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    
    // Register the GDT instrument for the hardware type 
    RegisterGDTInstrument(new DIGHSB_CLOCK_GDT_Instrument(HWTypeDIGHSBCLK)); 
    
    // Get instance of property manager
    CLOCKPropertyManager = ::DIGHSB_CLOCKDriver->GetPropertyManager();
    DSPPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dighsb")->GetPropertyManager();
    
    // Get instance of resource manager and dighsb hwtype
    DIGHSB_CLOCKRM = UTL_RESOURCE_MANAGER::instance();
    dighsb_base_resource = DIGHSB_CLOCKRM->GetFirstResource(DIGHSB_CLOCKRM->GetResourceType("DIGHSB"));
    HWTypeDIGHSB = DIGHSB_CLOCKRM->GetHardwareType("DIGHSB");  
    
#ifdef TRACE_DIGHSB
    printf("TRACE[DIGHSB]=> Leaving DIGHSB_DRIVER::Initialize\n");
#endif
}

//--------------------------------------------------------------------------------------------------------------------------
// DIGHSB_CLOCK_DRIVER::InitializeCache()
//--------------------------------------------------------------------------------------------------------------------------
void DIGHSB_CLOCK_DRIVER::InitializeCache()
{
    for (int i = 0; i < GetPropertiesNum(); i++)
    {
        if (GetProperty(i))
        {
            GetProperty(i)->InitializeCache();
        }
    }
}

//--------------------------------------------------------------------------------------------------------------------------
// DIGHSB_CLOCK_DRIVER::ProcessEvent()
//--------------------------------------------------------------------------------------------------------------------------
void DIGHSB_CLOCK_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
    case UTL_DRIVER_EVENT_PROGRAM_START:                                            
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        
    case UTL_DRIVER_EVENT_POWER_CYCLED:
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       
        InitializeCache();  
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    
        break;
    case UTL_DRIVER_EVENT_END_OF_TEST: 
        break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     
        break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   
        break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     
        break;
    default:                                                                        
        break;
    }
}

#ifdef DIGHSB_PLUGIN
//**************************************************************************************************
namespace {
    // DIGHSB changed to a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    class DIGHSBClkFactory : public UTL_DRIVER_MANAGER::PluginFactory<DIGHSB_CLOCK_DRIVER> {
    public:
        DIGHSBClkFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<DIGHSB_CLOCK_DRIVER>("dighsb_clock") {
            DIGHSB_CLOCKDriver = static_cast<DIGHSB_CLOCK_DRIVER*>(getDriver());
        }
        ~DIGHSBClkFactory() {}
    };
    DIGHSBClkFactory dighsbclkFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
//**************************************************************************************************
#else
//--------------------------------------------------------------------------------------------------------------------------
// get_awghsb_driver_instance()
//--------------------------------------------------------------------------------------------------------------------------
extern "C" UTL_DRIVER* get_dighsb_clock_driver_instance()
{
    if (!DIGHSB_CLOCKDriver)
    {
        DIGHSB_CLOCKDriver = new DIGHSB_CLOCK_DRIVER();
    }
    return DIGHSB_CLOCKDriver;
}
#endif
