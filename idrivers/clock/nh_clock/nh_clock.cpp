//
// nh_clock.cpp
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-06-02 kbasque
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UnisonDriver.h"
#include "nh_clock.h"
#include "target_name.h"
#include "config/icpi_nighthawk/NightHawkGlobals.h"

using namespace LTXC;

#define LEVEL_HI_LIMIT 9.0
#define LEVEL_LO_LIMIT -20.0

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	GDT CLASS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// Define the GDT class here to be used up by this physical driver
//

class NH_CLOCK_GDT_Instrument : public CLOCK_GDT_Instrument
{
    
public:
    
    NH_CLOCK_GDT_Instrument( int hw_type )  : CLOCK_GDT_Instrument( hw_type )
	{
//         	printf( "\n *****     Created NH_CLOCK_GDT_Instrument : hardware type %d\n", hw_type );
	}
    
    ~NH_CLOCK_GDT_Instrument()
	{ }
    
    virtual	void 	InitializeSpecific( void );
    
};


void NH_CLOCK_GDT_Instrument::InitializeSpecific( void )
    {
    const	char	*xmlFile = "NH_Clock.xml" ;
    
    //	printf( "\n *****     Initialize Specific NH_CLOCK_GDT_Instrument\n" );
    
    //
    //	register the GDT panel for the hardware type
    //
    RegisterPanel( "nh_clock", DSP_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_NH_CLOCK_Link", xmlFile, "nh_clock", GetHardwareType() ) ); 
    
    
    //	output clock enums
    LoadEnum( CLOCK_GDT_PR_MODE,		0, "CLOCK_MODE_OFF",	CLOCK_MODE_OFF );
    LoadEnum( CLOCK_GDT_PR_MODE,		1, "CLOCK_MODE_SINE",	CLOCK_MODE_SINE );
    LoadEnum( CLOCK_GDT_PR_MODE,		2, "CLOCK_MODE_SQUARE",	CLOCK_MODE_SQUARE );
    
    }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VARIABLES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver pointer
static NH_CLOCK_DRIVER* NH_CLOCKDriver = NULL;

// property manager pointer
static UTL_PROPERTY_MANAGER* NH_CLOCKPropertyManager = NULL;
static UTL_PROPERTY_MANAGER* RFPropertyManager = NULL;
static UTL_RESOURCE_MANAGER* RFNHCLKRM = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ATOMIC PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_NH_CLOCK_PR_CONNECT_STATE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_NH_CLOCK_PR_CONNECT_STATE : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    
    // constructor
    UTL_NH_CLOCK_PR_CONNECT_STATE(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResourcesPerBucket, CONNECT_OFF) 
        {
        // add valid connection states: on and off
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
        }

    //----------------------------------------------------------------------
    //  UTL_NH_CLOCK_PR_CONNECT_STATE::Write
    //----------------------------------------------------------------------
    void Write (const utl_IPinML& pins, const ConnectStateM1D& value)
        {
        int nsites = LoadedSites.GetLargestSite();
        int instance = 0;
        std::string pinName;
        std::vector<int> rfnhIPinsV(nsites + 1, -1);
        int numpins = pins.GetNumPins();
        char pinchar[255];
        SITE site;                
        const PinML *tmpPinML = NH_CLOCKPropertyManager->GetCurrentPins();
        PinM  rfnh_pinm;
        bool release_ok = true;
        unsigned int slot;
 
        UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
        int ResTypeRF = mgr->GetResourceType("RFNH");  
        int firstRfnhInstance = mgr->GetFirstResource(ResTypeRF);
        // loop pins and data
        utl_IPinMLIter piter;
        utl_IREnumM1DIter iconn(value, piter);
        
        for (int pindex = 0; pindex < numpins; pindex++)
            {
            StringS tmpPinName = (*tmpPinML)[pindex].GetName();
            const char *thisPinName = tmpPinName;
            sprintf(pinchar, "%s_TMP_RFNH_PIN", thisPinName); 
            rfnhIPinsV.assign(nsites + 1, -1);  // New set of resources
            pinName.assign(pinchar);
            
            for (piter = pins.Begin(pindex); !piter.End(); piter++)
                {
                instance = (*piter).GetInstance();
                slot     = (*piter).GetBoardSlot();
                site     = (*piter).GetSite();
                int brick = instance + 1;
                int ochan = firstRfnhInstance + (instance * MAX_NH_RESOURCES_PER_BRICK);

//                 std::cout << "RF pin - slot: " << slot << " instance: " << instance << " site: " << site << " brick: " << brick << " RFNH chan: " << ochan << std::endl;
                
                // Set resource number
                rfnhIPinsV[site] = ochan;
                
                // save to cache
                this->SetCache(instance, *iconn);
                }
            
            rfnh_pinm = UTL_AllocateDynamicPin(pinName, rfnhIPinsV);
            
            if (value == CONNECT_OFF)
                {
                // turn LJC off
//                 std::cout << "Turning clock off" << std::endl;
                RFPropertyManager->WriteProperty (UTL_RF_PR_DUT_CLK_SETUP, rfnh_pinm, UTL_RF_DUT_CLK_STRUCT(UTL_RF_DUT_CLK_OFF_TASK));
                }
            else if (value == CONNECT_ON)
                {
                // turn LJC on
//                 std::cout << "Turning clock on" << std::endl;
                RFPropertyManager->WriteProperty (UTL_RF_PR_DUT_CLK_SETUP, rfnh_pinm, UTL_RF_DUT_CLK_STRUCT(UTL_RF_DUT_CLK_ON_TASK));
                }

            bool local_release_ok = UTL_DeallocDynamicPin(rfnh_pinm);
            if (!local_release_ok)
                release_ok = false;   // Can put a fault here if necessary
            }
        }
};

static UTL_NH_CLOCK_PR_CONNECT_STATE* NH_CLOCKConnectState = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_NH_CLOCK_PR_FREQUENCY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_NH_CLOCK_PR_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    
    // constructor
    UTL_NH_CLOCK_PR_FREQUENCY(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
        UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResourcesPerBucket, 1e6) 
        {
        }
    
    // get constraints
    void GetConstraints(double& mini, double& maxi) const
        {
        // set constraints: 10MHz to 200Mhz
        mini = 10.0e6;
        maxi = 200.0e6;
        }
};

static UTL_NH_CLOCK_PR_FREQUENCY* NH_CLOCKFrequency = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_NH_CLOCK_PR_LEVEL
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_NH_CLOCK_PR_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    
    // constructor
    UTL_NH_CLOCK_PR_LEVEL(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
        UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResourcesPerBucket, 0.0) 
        {
        }
    // get constraints
    void GetConstraints(double& mini, double& maxi) const
        {
        // set constraints: 9dB to -15dB
        mini = LEVEL_LO_LIMIT;
        maxi = LEVEL_HI_LIMIT;
        }
};

static UTL_NH_CLOCK_PR_LEVEL* NH_CLOCKLevel = NULL;




//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_NH_CLOCK_PR_SET
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_NH_CLOCK_PR_SET : public UTL_PROPERTY_STRUCT_PINML
{
public:
    
    // constructor
    UTL_NH_CLOCK_PR_SET(UTL_CLOCK_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(property_id, description) 
        {
        }
    
    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        // get reference to struct
        const UTL_CLOCK_SET_STRUCT& st =(const UTL_CLOCK_SET_STRUCT&) value;
        
        // check task
        if ((st.Task != UTL_CLOCK_FREQ_MODE_TASK) && (st.Task != UTL_CLOCK_FREQ_MODE_LVL_TASK))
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
            if ((freq > 200e6) || (freq < 10e6))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of range", UTL_VOID, NO_SITES, "Frequency", FloatS(freq), __FILE__, __LINE__);
                return false;
            }
        }

        // validate level
        if(st.Task == UTL_CLOCK_FREQ_MODE_LVL_TASK)
        {
            double level;
	        utl_IRFloatM1DIter levelIter( st.Level, ipin );
            for ( ipin = pins.Begin(); !ipin.End(); ipin++ )
            {
                level = *levelIter;
                if ((level > LEVEL_HI_LIMIT) || (level < LEVEL_LO_LIMIT))
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of range", UTL_VOID, NO_SITES, "Level", FloatS(level), __FILE__, __LINE__);
                    return false;
                }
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
        if ((st.Task != UTL_CLOCK_FREQ_MODE_TASK) && (st.Task != UTL_CLOCK_FREQ_MODE_LVL_TASK))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            return false;
        }
        
        // validate frequency
        FloatM freq = st.Frequency[pin_index];
        if ((freq > 200e6) || (freq < 10e6))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of range", UTL_VOID, NO_SITES, "Frequency", freq, __FILE__, __LINE__);
            return false;
        }
        
        // validate level
        if(st.Task == UTL_CLOCK_FREQ_MODE_LVL_TASK)
        {
            FloatM level = st.Level[pin_index];
		    if ((level > LEVEL_HI_LIMIT) || (level < LEVEL_LO_LIMIT))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of range", UTL_VOID, NO_SITES, "Level", level, __FILE__, __LINE__);
                return false;
            }
        }
              
        return true;
    }
    
    //----------------------------------------------------------------------
    //  UTL_RFNH_PR_DUT_CLK_SETUP::Write
    //----------------------------------------------------------------------
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
        {
        int nsites = LoadedSites.GetLargestSite();
        int instance = 0;
        std::string pinName;
        std::vector<int> rfnhIPinsV(nsites + 1, -1);
        int numpins = pins.GetNumPins();
        char pinchar[255];
        SITE site;                
        const PinML *tmpPinML = NH_CLOCKPropertyManager->GetCurrentPins();
        PinM  rfnh_pinm;
        bool release_ok = true;
        unsigned int slot;

        // get reference to struct
        const UTL_CLOCK_SET_STRUCT& st = (const UTL_CLOCK_SET_STRUCT&) value;
        UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
        int ResTypeRF = mgr->GetResourceType("RFNH");  
        int firstRfnhInstance = mgr->GetFirstResource(ResTypeRF);
        switch (st.Task)
            {
            case UTL_CLOCK_FREQ_MODE_LVL_TASK:
                {
                // loop pins and data
                utl_IPinMLIter piter;
                utl_IRFloatM1DIter ifreq(st.Frequency, piter);
                utl_IRFloatM1DIter ilevel(st.Level, piter);
                for (int pindex = 0; pindex < numpins; ++pindex)
                    {
                    StringS tmpPinName = (*tmpPinML)[pindex].GetName();
                    const char *thisPinName = tmpPinName;
                    sprintf(pinchar, "%s_TMP_RFNH_PIN", thisPinName); 
                    rfnhIPinsV.assign(nsites + 1, -1);  // New set of resources
                    pinName.assign(pinchar);
                    
                    for (piter = pins.Begin(pindex); !piter.End(); ++piter)
                        {
                        instance = (*piter).GetInstance();
                        slot     = (*piter).GetBoardSlot();
                        site     = (*piter).GetSite();
                        int brick = instance + 1;
                        int ochan = firstRfnhInstance + (instance * MAX_NH_RESOURCES_PER_BRICK);

//                         std::cout << "RF pin - slot: " << slot << " instance: " << instance << " site: " << site << " brick: " << brick << " RFNH chan: " << ochan << std::endl;

                        // Set resource number
                        rfnhIPinsV[site] = ochan;

                        // save to cache
                        NH_CLOCKFrequency->SetCache(instance, *ifreq);
                        NH_CLOCKConnectState->SetCache(instance, CONNECT_ON);
                        NH_CLOCKLevel->SetCache(instance, *ilevel);
                       }

                    rfnh_pinm = UTL_AllocateDynamicPin(pinName, rfnhIPinsV);
                    FloatM1D tmpFrequency(1, st.Frequency[pindex]);
                    FloatM1D tmpLevel(1, st.Level[pindex]);
                        

                    RFPropertyManager->WriteProperty (UTL_RF_PR_DUT_CLK_SETUP, rfnh_pinm, UTL_RF_DUT_CLK_STRUCT(UTL_RF_DUT_CLK_TASK, tmpLevel, tmpFrequency));

                    bool local_release_ok = UTL_DeallocDynamicPin(rfnh_pinm);
                    if (!local_release_ok)
                        release_ok = false;   // Can put a fault here if necessary
                   }
                }
                break; 

            case UTL_CLOCK_FREQ_MODE_TASK:
                {
                // loop pins and data
                utl_IPinMLIter piter;
                utl_IRFloatM1DIter ifreq(st.Frequency, piter);

                for (int pindex = 0; pindex < numpins; pindex++)
                    {
                    StringS tmpPinName = (*tmpPinML)[pindex].GetName();
                    const char *thisPinName = tmpPinName;
                    sprintf(pinchar, "%s_TMP_RFNH_PIN", thisPinName); 
                    rfnhIPinsV.assign(nsites + 1, -1);  // New set of resources
                    pinName.assign(pinchar);
                    
                    for (piter = pins.Begin(pindex); !piter.End(); piter++)
                        {
                        instance = (*piter).GetInstance();
                        slot     = (*piter).GetBoardSlot();
                        site     = (*piter).GetSite();
                        int brick = instance;
                        int ochan = firstRfnhInstance + (instance * MAX_NH_RESOURCES_PER_BRICK);
                        
//                         cout << "RF pin - slot: " << slot << " instance: " << instance << " site: " << site << " brick: " << brick << " RFNH chan: " << ochan << endl;

                        // Set resource number
                        rfnhIPinsV[site] = ochan;

                        // save to cache
                        NH_CLOCKFrequency->SetCache(instance, *ifreq);
                        NH_CLOCKConnectState->SetCache(instance, CONNECT_ON);
                       }

                    rfnh_pinm = UTL_AllocateDynamicPin(pinName, rfnhIPinsV);
                    FloatM1D tmpFrequency(1, st.Frequency[pindex]);
                    FloatM1D tmpLevel(1, NH_CLOCKLevel->GetCache(instance));

                    RFPropertyManager->WriteProperty (UTL_RF_PR_DUT_CLK_SETUP, rfnh_pinm, UTL_RF_DUT_CLK_STRUCT(UTL_RF_DUT_CLK_TASK, tmpLevel, tmpFrequency));

                    bool local_release_ok = UTL_DeallocDynamicPin(rfnh_pinm);
                    if (!local_release_ok)
                        release_ok = false;   // Can put a fault here if necessary
                   }
                }
                break; 
            } //switch
        }
    
};
    
    static UTL_NH_CLOCK_PR_SET* NH_CLOCKSet = NULL;
    

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NH_CLOCK_DRIVER CLASS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NH_CLOCK_DRIVER::NH_CLOCK_DRIVER()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
NH_CLOCK_DRIVER::NH_CLOCK_DRIVER() : UTL_DRIVER("nh_clock", "clock", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // register all supported hardware types
    HWTypeNHCLK = RegisterHardwareType(UTL_NH_HWTYPE_RFNHCLK);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NH_CLOCK_DRIVER::Initialize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void NH_CLOCK_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
    //printf("TRACE[RFNHCLK] => IN: NH_CLOCK_DRIVER::Initialize driver_mode =%d HW type=%d\n", driver_mode, HWTypeNHCLK);

    if (UTL_DRIVER_MODE_RUNTIME == driver_mode)
    {
        // Register the resource descriptor:
        //printf("TRACE[RFNHCLK] =>    inside initialize is Xseries or Generic\n");
        UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_RESOURCE_DESCRIPTOR(UTL_NH_HWTYPE_RFNHCLK, 1, 1, 1, EVc_AnalogPin, PINTYPE_RF_PIN );
        UTL_RESOURCE_BOARD_INFO	boardInfo;
        boardInfo.HardwareType 	= HWTypeNHCLK;
        boardInfo.BoardName 	= BOARD_NAME_NIGHTHAWK;
        boardInfo.PartNumber 	= "979-1455";
        boardInfo.Revision   	= "";
        boardInfo.MinVariation  = 0;
        boardInfo.MaxVariation  = 255;
        rsrc->SetPrefix("CLK");
        rsrc->AddHardwareType(HWTypeNHCLK, boardInfo);
        RegisterResource(rsrc);
        //printf("TRACE[RFNHCLK] =>     resc: name=%s num=%d type=%d \n",rsrc->GetResourceTypeName(),rsrc->GetResourceNum(),rsrc->GetRDType());
    }

    int maxResourcesPerBucket(MAX_NH_BRICK_PER_BUCKET);
    // register atomic properties
    RegisterProperty (NH_CLOCKSet          = new UTL_NH_CLOCK_PR_SET          (UTL_CLOCK_PR_SET,       static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ)));
    RegisterProperty (NH_CLOCKConnectState = new UTL_NH_CLOCK_PR_CONNECT_STATE(UTL_CLOCK_PR_CONNECT,   static_cast<UTL_PROPERTY_DESCRIPTION>(NULL), maxResourcesPerBucket));
    RegisterProperty (NH_CLOCKFrequency    = new UTL_NH_CLOCK_PR_FREQUENCY    (UTL_CLOCK_PR_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty (NH_CLOCKLevel        = new UTL_NH_CLOCK_PR_LEVEL        (UTL_CLOCK_PR_LEVEL,     static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    
    RFNHCLKRM = UTL_RESOURCE_MANAGER::instance();

    // get instance of property manager
    //
    NH_CLOCKPropertyManager = ::NH_CLOCKDriver->GetPropertyManager();
    RFPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("rf");
    //	register the GDT instrument for the hardware type
    //
    //RegisterGDTInstrument( new NH_CLOCK_GDT_Instrument( HWTypeNHCLK ) );
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NH_CLOCK_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void NH_CLOCK_DRIVER::InitializeEntirePropertyCache ()
    {
    for (short id = 0 ; id < GetPropertiesNum() ; id++)
        if (GetProperty (id))
            GetProperty(id)->InitializeCache();
    }

//-------------------------------------------------------------------------------
// NH_CLOCK_DRIVER::SetBoardIDs()
//-------------------------------------------------------------------------------
// This is called by the driver manager to set OkayToUnload to false 
// in the case of NH_CLOCK boards; the input value for OkayToUnload is true

void NH_CLOCK_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload) 
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_NIGHTHAWK);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NH_CLOCK_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void NH_CLOCK_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        {
            InitializeEntirePropertyCache ();
        }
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
// get_nh_clock_driver_instance()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
extern "C" UTL_DRIVER* get_nh_clock_driver_instance()
{
    if ( ! NH_CLOCKDriver )
	{
        NH_CLOCKDriver = new NH_CLOCK_DRIVER();
	}
    return NH_CLOCKDriver;
}
