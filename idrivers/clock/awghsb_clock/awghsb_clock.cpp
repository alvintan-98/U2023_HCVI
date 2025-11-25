//	
// ------------------------------------------------------------------------------
// awghsb_clock.cpp - Implementation file for the AWGHSB_CLOCK Unison physical driver.
// ------------------------------------------------------------------------------
//  Converted tp plugin driver.  SetBoardID no longer used.

//-------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------
#include <cmath>
#include <vector>

// Unison Header Files
#include "UnisonDriver.h"
#include "awghsb_clock.h"
#include "target_name.h"

// StepTech Legacy IDrivers
#include "AwgHsb/AwgHsb.h"
#include "InitTester.h"

#include "xseries_awghsb/AWGHSBGlobals.h"
#include "testerbus/manager/TesterBusIf.h"

// Define to enable AWGHSB_CLOCK tracing, 
//#define TRACE_AWGHSB_CLOCK                                        1

extern bool LtxSoftwareUnitTest;

namespace
{
    UTL_PROPERTY_MANAGER *CLOCKPropertyManager = NULL;
    UTL_PROPERTY_MANAGER *DSPPropertyManager = NULL;
    StiAwgHsb            *AwgHSBDriver = NULL; // Ptr to legacy driver
    AWGHSB_CLOCK_DRIVER  *AWGHSB_CLOCKDriver = NULL; // Ptr to Unison Driver
    UTL_DELAY_MANAGER    *DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_RESOURCE_MANAGER  *AWGHSB_CLOCKRM = NULL;    

int HWTypeAWGHSB = 0;
}

using namespace UTL;
using namespace LTXC;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_CLOCK_PR_CONNECT_STATE_DUT
//-------------------------------------------------------------------------------
class UTL_AWGHSB_CLOCK_PR_CONNECT_STATE_DUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_CLOCK_PR_CONNECT_STATE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF)
    {
      // add valid connection paths: DUT, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

AWGHSB_CLKSEL legacyClockSource = AWGHSB_CLKSEL_NONE;


//=========================================================================================================================// 
// UNISON GDT CLASS 
//=========================================================================================================================// 
 
//------------------------------------------------------------------------------------------------- 
// Class used to create the AWGHSB_CLOCK GDT panels and enumerations. 
//------------------------------------------------------------------------------------------------- 
class AWGHSB_CLOCK_GDT_Instrument: public CLOCK_GDT_Instrument 
{ 
private:
    enum AWGHSB_CLOCK_GDT_PANEL
    {
        AWGHSB_CLOCK_GDT_PANEL_MAIN,
    };
    
public: 
    AWGHSB_CLOCK_GDT_Instrument(int hw_type) : CLOCK_GDT_Instrument(hw_type) 
        {
//         printf( "\n *****     Created AWGHSB_CLOCK_GDT_Instrument : hardware type %d\n", hw_type );
        } 
    
    ~AWGHSB_CLOCK_GDT_Instrument() 
        { } 
    
    virtual	void 	InitializeSpecific( void );

}; 
void AWGHSB_CLOCK_GDT_Instrument::InitializeSpecific( void )
    {
    const	char	*xmlFile = "Awghsb_Clock.xml" ;
    
printf( "\n *****     Initialize Specific AWGHSB_CLOCK_GDT_Instrument\n" );
    
    //
    //	register the GDT panel for the hardware type
    //
    RegisterPanel( "awghsb_clock", AWGHSB_CLOCK_GDT_PANEL_MAIN, 
                   new UTL_GDT_PANEL( "GDT_AWGHSB_CLOCK_Link", xmlFile, "awghsb_clock", GetHardwareType() ) ); 
    
    
    }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHSB_CLOCK_PR_CONNECT_STATE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHSB_CLOCK_PR_CONNECT_STATE : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    
    // constructor
    UTL_AWGHSB_CLOCK_PR_CONNECT_STATE(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResourcesPerBucket, CONNECT_ON) 
        {
        // add valid connection states: on and off
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
        }
};

static UTL_AWGHSB_CLOCK_PR_CONNECT_STATE* AWGHSB_CLOCKConnectState = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHSB_CLOCK_PR_FREQUENCY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHSB_CLOCK_PR_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    
    // constructor
    UTL_AWGHSB_CLOCK_PR_FREQUENCY(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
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

static UTL_AWGHSB_CLOCK_PR_FREQUENCY* AWGHSB_CLOCKFrequency = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHSB_CLOCK_PR_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHSB_CLOCK_PR_MODE : public UTL_PROPERTY_ENUM_PM1D<CLOCK_MODE>
{
public:
    
    // constructor
    UTL_AWGHSB_CLOCK_PR_MODE(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
        UTL_PROPERTY_ENUM_PM1D<CLOCK_MODE> (property_id, description, maxResourcesPerBucket, CLOCK_MODE_OFF) 
        {
        // add valid output clock modes : off, sine and square
        AddConstraint(CLOCK_MODE_OFF);
        AddConstraint(CLOCK_MODE_SINE);
        AddConstraint(CLOCK_MODE_SQUARE);
        }
};

static UTL_AWGHSB_CLOCK_PR_MODE* AWGHSB_CLOCKMode = NULL;




//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHSB_CLOCK_PR_SET
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHSB_CLOCK_PR_SET : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
    
        // constructor
        UTL_AWGHSB_CLOCK_PR_SET(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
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
        StiAwgHsb* awghsb = (StiAwgHsb*) GetIDriverPointer (TH_SLOT_AWGHSB);
        
        // loop pins and data
        utl_IPinMLIter ipin;
        utl_IRFloatM1DIter ifrequency(st.Frequency, ipin);
        int awg_instance = 0;

        UTL_PROPERTY_FLOAT_PM1D* AWGHSBClkFrequency  = (UTL_PROPERTY_FLOAT_PM1D *)(DSPPropertyManager->GetPropertyInstance(UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY));
        UTL_PROPERTY_FLOAT_PM1D* AWGHSBSampleRate    = (UTL_PROPERTY_FLOAT_PM1D *)(DSPPropertyManager->GetPropertyInstance(UTL_DSP_PR_SAMPLE_RATE));

        for (ipin = pins.Begin(); !ipin.End(); ipin++)
            {
            // get pin info
            int   instance = (*ipin).GetInstance();
            SITE  site     = (*ipin).GetSite();
            int   pinIndex = (*ipin).GetPinIndex();
            int   slot     = (*ipin).GetBoardSlot();
            awg_instance = (instance * 4);  // All channels are the same, so use chan 0

            double init_clk = AWGHSBClkFrequency->GetCache(awg_instance);
            
            // set clock mode and frequency
            awghsb->SetClock(slot, AWGHSB_CLKSEL_DDS, *ifrequency);
            
//             // Set the AWGHSB sample clock cache to make sure the GDTs are
//             // in sync
//             DSPPropertyManager->SetDriver(UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, HWTypeAWGHSB);
            
            // Need to do this for 4 consecutive awghsb channels on the board
            for (int chan_no = 0 ; chan_no <= 3 ; chan_no++)
                {
                awg_instance = (instance * 4) + chan_no;
                double init_sr = AWGHSBSampleRate->GetCache(awg_instance);
                double ratio = init_clk/(*ifrequency);
                double new_sr = init_sr / ratio;
//                 double init_cr = AWGHSBConverterRate->GetCache(awg_instance);
//                 double new_cr = init_cr / ratio;

                std::cout << "awg_instance: "  << awg_instance << "  clock instance: " << instance << std::endl;
                std::cout << "current_clk:"  << init_clk << " Prog_clock: " << *ifrequency << std::endl;
                std::cout << "current_sr:"  << init_sr << " Adj sr: " << new_sr << std::endl;
//                 std::cout << "current_cr:"  << init_cr << " Adj cr: " << new_cr << std::endl;

                AWGHSBClkFrequency->SetCache(awg_instance, *ifrequency);
                AWGHSBSampleRate->SetCache(awg_instance, new_sr);
//                 AWGHSBConverterRate->SetCache(awg_instance, new_cr);
                
                }
            // save to cache
            AWGHSB_CLOCKMode->SetCache(instance, st.Mode[site][pinIndex]);
            AWGHSB_CLOCKFrequency->SetCache(instance, *ifrequency);
            }
        }
    };

static UTL_AWGHSB_CLOCK_PR_SET* AWGHSB_CLOCKSet = NULL;



//-------------------------------------------------------------------------------
// AWGHSB_CLOCK_DRIVER::AWGHSB_CLOCK_DRIVER()
//-------------------------------------------------------------------------------
AWGHSB_CLOCK_DRIVER::AWGHSB_CLOCK_DRIVER() : UTL_DRIVER("awghsb_clock", "clock", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
    {
    // register all supported hardware types
    HWTypeAWGHSBCLK     = RegisterHardwareType("AWGHSBCLK");
    HWTypeSWGHSBCLK     = RegisterHardwareType("SWGHSBCLK");
    }

//-------------------------------------------------------------------------------
// AWGHSB_CLOCK_DRIVER::Initialize()
//-------------------------------------------------------------------------------
void AWGHSB_CLOCK_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
    {
#ifdef TRACE_AWGHSB_CLOCK
    printf("TRACE[AWGHSB_CLOCK] => Entering AWGHSB_CLOCK_DRIVER::Initialize\n");
#endif
    
    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || (testerType.compare("Xseries") && testerType.compare("PHX")))
        return; // no tester type found (when no user_config)
    
    LTXC::Core::Resource awgRsrcs("AWGHSB");  // Awghsb is the basic type all boards support.
    LTXC::Core::Resource swgRsrcs("SWGHSB");
    if (awgRsrcs.empty())
        return; // no resources found.  Should never happen since we are a plugin driver only loaded when the ConfigDriver loads us.

    int maxResourcesPerBucket(0);
    if (UTL_DRIVER_MODE_RUNTIME == driver_mode) 
        {
        // Register the resource descriptor:
        UTL_RESOURCE_DESCRIPTOR *rsrcAWG = new UTL_RESOURCE_DSP_DESCRIPTOR("AWGHSBCLK", 1, 1, 1, EVc_AnalogPin );
        UTL_RESOURCE_DESCRIPTOR *rsrcSWG(0);
        if (swgRsrcs.any())
            rsrcSWG = new UTL_RESOURCE_DSP_DESCRIPTOR("SWGHSBCLK", 1, 1, 1, EVc_AnalogPin );
        UTL_RESOURCE_BOARD_INFO	boardInfo;
        boardInfo.Revision   	= "";
        boardInfo.MinVariation  = 0;
        boardInfo.MaxVariation  = 255;
        if (!testerType.compare("Xseries"))
            { // legacy tester
            maxResourcesPerBucket = MAX_BOARDS_XSERIES_AWGHSB;
            boardInfo.HardwareType 	= HWTypeAWGHSBCLK;
            boardInfo.BoardName 	= "AWGHSB";
            boardInfo.PartNumber 	= "974-1005";
            rsrcAWG->AddHardwareType( HWTypeAWGHSBCLK, boardInfo );
            
            boardInfo.HardwareType 	= HWTypeSWGHSBCLK;
            boardInfo.BoardName 	= "SWGHSB";
            boardInfo.PartNumber 	= "974-1157";
            rsrcAWG->AddHardwareType( HWTypeSWGHSBCLK, boardInfo );
            if (swgRsrcs.any())
                rsrcSWG->AddHardwareType( HWTypeSWGHSBCLK, boardInfo );
            }
        else if (!testerType.compare("PHX"))
            { // PHX tester
            Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
            maxResourcesPerBucket = translator.getMaxPhysicalSlotsPerCage();
            boardInfo.HardwareType 	= HWTypeAWGHSBCLK;
            boardInfo.BoardName 	= "PHX_AWGHSB";
            boardInfo.PartNumber 	= "982-1005";
            rsrcAWG->AddHardwareType( HWTypeAWGHSBCLK, boardInfo );
            
            boardInfo.HardwareType 	= HWTypeSWGHSBCLK;
            boardInfo.BoardName 	= "PHX_SWGHSB";
            boardInfo.PartNumber 	= "982-1157";
            rsrcAWG->AddHardwareType( HWTypeSWGHSBCLK, boardInfo );
            if (swgRsrcs.any())
                rsrcSWG->AddHardwareType( HWTypeSWGHSBCLK, boardInfo );
            }

        std::vector< std::string >	awgPrefixes;
        awgPrefixes.push_back( "CLK" );
        rsrcAWG->SetPrefixes( awgPrefixes );
        
        //	create the SWGHSB (if it exists) ahead of the AWGHSB to give it priority
        //
        if ( swgRsrcs.any()) {
            rsrcSWG->SetPrefixes( awgPrefixes );
            RegisterResource(rsrcSWG);
        }
        RegisterResource(rsrcAWG);
        }
    
    // register atomic properties
    maxResourcesPerBucket *= GetResourceManager()->GetCagesPerTester();
    
    // register atomic properties
    RegisterProperty (AWGHSB_CLOCKSet               = new UTL_AWGHSB_CLOCK_PR_SET               (UTL_CLOCK_PR_SET,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), maxResourcesPerBucket));
    RegisterProperty (AWGHSB_CLOCKConnectState      = new UTL_AWGHSB_CLOCK_PR_CONNECT_STATE     (UTL_CLOCK_PR_CONNECT,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty (AWGHSB_CLOCKFrequency         = new UTL_AWGHSB_CLOCK_PR_FREQUENCY         (UTL_CLOCK_PR_FREQUENCY,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty (AWGHSB_CLOCKMode              = new UTL_AWGHSB_CLOCK_PR_MODE              (UTL_CLOCK_PR_MODE,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    
    // Register the GDT instrument for the hardware type 
    RegisterGDTInstrument(new AWGHSB_CLOCK_GDT_Instrument(HWTypeSWGHSBCLK)); 
    RegisterGDTInstrument(new AWGHSB_CLOCK_GDT_Instrument(HWTypeAWGHSBCLK)); 
    
    // Get instance of property manager
    CLOCKPropertyManager = ::AWGHSB_CLOCKDriver->GetPropertyManager();
    DSPPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("awghsb")->GetPropertyManager();

    // Get instance of resource manager and awghsb hwtype
    AWGHSB_CLOCKRM = UTL_RESOURCE_MANAGER::instance();
    HWTypeAWGHSB = AWGHSB_CLOCKRM->GetHardwareType("AWGHSB");  

    // Get pointer to legacy StepTech driver as file scope pointer 
    // and it'll be referenced by many other entities in file scope
    AwgHSBDriver = (StiAwgHsb*)GetIDriverPointer(TH_SLOT_AWGHSB);
    if (!AwgHSBDriver)
        return;
    
#ifdef TRACE_AWGHSB
    printf("TRACE[AWGHSB] => Leaving AWGHSB_DRIVER::Initialize\n");
#endif
    }



//-------------------------------------------------------------------------------
// AWGHSB_CLOCK_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------
void AWGHSB_CLOCK_DRIVER::InitializeEntirePropertyCache()
{
    for (int idx = 0; idx < GetPropertiesNum(); idx++)
    {
        if (GetProperty(idx))
        {
            GetProperty(idx)->InitializeCache();
        }
    }
}


//-------------------------------------------------------------------------------
// AWGHSB_CLOCK_DRIVER::SetBoardIDs()
//-------------------------------------------------------------------------------
// Informs driver manager if there are any boards (if so, keeps driver loaded)
void AWGHSB_CLOCK_DRIVER::SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool& OkayToUnload)
{
  LTXC::Core::Resource awgRsrcs("AWGHSB");  // Awghsb is the basic type all boards support.
  OkayToUnload = awgRsrcs.empty();
}

//-------------------------------------------------------------------------------
// AWGHSB_CLOCK_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------
void AWGHSB_CLOCK_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
    case UTL_DRIVER_EVENT_PROGRAM_START:                                            
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        
    case UTL_DRIVER_EVENT_POWER_CYCLED:     
        InitializeEntirePropertyCache();
        break; 
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    
        InitializeEntirePropertyCache(); 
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

#ifdef AWGHSB_PLUGIN
//**************************************************************************************************
namespace {
    // AWGHSB changed to a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    class AWGHSBClkFactory : public UTL_DRIVER_MANAGER::PluginFactory<AWGHSB_CLOCK_DRIVER> {
    public:
        AWGHSBClkFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<AWGHSB_CLOCK_DRIVER>("awghsb_clock") {
            AWGHSB_CLOCKDriver = static_cast<AWGHSB_CLOCK_DRIVER*>(getDriver());
        }
        ~AWGHSBClkFactory() {}
    };
    AWGHSBClkFactory awghsbclkFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
//**************************************************************************************************
#else
//-------------------------------------------------------------------------------
// get_awghsb_clock_driver_instance()
//-------------------------------------------------------------------------------
extern "C" UTL_DRIVER* get_awghsb_clock_driver_instance()
{
    if (!AWGHSB_CLOCKDriver)
    {
        AWGHSB_CLOCKDriver = new AWGHSB_CLOCK_DRIVER();
    }
    return AWGHSB_CLOCKDriver;
}
#endif
