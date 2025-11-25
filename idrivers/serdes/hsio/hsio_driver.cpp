//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hsio_driver.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical SERDES (HSIO) instrument driver wrappers the CX libraries hsio instrumment driver.
// The strategy is to cache all properties and have one special execute property that uses the cached values.
// with CX (StiHsio) APIs.
//
// IMPLEMENTATION:
// HSIO_IDRIVER in managed by the UTL driver managers and used by the generic SERDES driver.
// Properties that implement generic property IDs.
// Execute property UTL_HSIO_PR_EXECUTE_M1.
//
// 2011-03-10 -jhanson
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------
#define HSIO_PHYSICAL_NAME   "hsio"
#define HSIO_GENERIC_NAME    "serdes"
#define HSIO_VERSION         BUILD_ID

// // StepTech Legacy IDrivers
// #include "Hsio/Hsio.h"
// #include "InitTester.h"

// Unison Header Files

#include "hsio.h"
#include "target_name.h"

// Physical driver Header Files
#include "hsio_waveform_manager.h"
#include "hsio_misc.h"
#include "hsio_eye.h"
#include "xseries_hsio/HSIOGlobals.h"
#include "testerbus/manager/TesterBusIf.h"

// Define to enable HSIO tracing,
//#define TRACE_HSIO 1

extern int ev_i_am_ghost;

namespace {
    // serdes property manager object pointer
    UTL_PROPERTY_MANAGER* serdesPM = NULL;

    class UTL_RESOURCE_HSIO_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR
    {
    public:
        UTL_RESOURCE_HSIO_DESCRIPTOR(std::string const &resource_type_name, int num_channels_per_board, int resources_per_channel, int instance_offset, evC_PinResourceType legacy_resource_type) :
            UTL_RESOURCE_DESCRIPTOR(resource_type_name, num_channels_per_board, resources_per_channel, instance_offset, legacy_resource_type, UTL::PINTYPE_SERDES_PIN) {
        }

        int GetChannelOffset() const { return 0; }  // Kludgy.  ChannelOffset is 0 for all calcs.  It is 1 for the channel naming.

        void Initialize(int the_res_type_id, int the_first_instance_id) {
            // Call the base class Initialize(), then patch in the HwType and Channel per instance.
            UTL_RESOURCE_DESCRIPTOR::Initialize(the_res_type_id, the_first_instance_id);
            for(int i(0); i < my_ResourceNum; ++i) {
                RESOURCE_DATA &rDat(my_Instances[i]);
                int rsrcPerBoard(GetNumChannelsPerBoard() * GetNumResourcesPerChannel());
                rDat.SetType(GetInitialLegacyResourceType(), GetHardwareID((i % 4) / 2)); // 0,1 = HSIO_TX, 2,3 = HSIO_RX
                rDat.SetSlotChan(rDat.GetSlot(), i % rsrcPerBoard);
            }
        } // end UTL_RESOURCE_HSIO_DESCRIPTOR::Initialize()

        void GetSlotAndAdapterChannel( int resource, int &slot, int &channel ) const {
            UTL_RESOURCE_DESCRIPTOR::GetSlotAndChannel( resource, slot, channel );
            channel /= GetNumResourcesPerChannel();
        }

    }; // class UTL_RESOURCE_HSIO_DESCRIPTOR
} // namespace

// ------------------------------------------------------------------------------
// Static pointers to manager instances
// ------------------------------------------------------------------------------
// driver object pointer
HSIO_DRIVER* HSIO_DRIVER::Instance = NULL;
// serdes waveform manager object pointer
UTL_WAVEFORM_MANAGER *serdesWMPtr = NULL;
// hsio waveform manager object pointer
HSIO_WAVEFORM_MANAGER *hsioWMPtr = NULL;
// hsio sequence manager object pointer
HSIO_SEQUENCE_MANAGER *hsioSMPtr = NULL;
// hsio eyeMeasure property pointer accessed by sequence manager
HSIO_PR_EYE_MEASURE_TIME  *hsioEyeMeasureTimePtr  = NULL;
// ------------------------------------------------------------------------------
// Initialization of statis members of class HSIO_DRIVER
// ------------------------------------------------------------------------------
int HSIO_DRIVER::HWTypeHSIOTx = -1;
int HSIO_DRIVER::HWTypeHSIORx = -1;

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//
//              GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class HSIO_TX_GDT_Instrument: public UTL_SERDES_GDT_Instrument
{

public:

    HSIO_TX_GDT_Instrument(int hw_type) : UTL_SERDES_GDT_Instrument(hw_type)
    {
    }

    ~HSIO_TX_GDT_Instrument()
    {
    }

    virtual void InitializeSpecific(void);
};

class HSIO_RX_GDT_Instrument: public UTL_SERDES_GDT_Instrument
{

public:

    HSIO_RX_GDT_Instrument(int hw_type) : UTL_SERDES_GDT_Instrument(hw_type)
    {
    }

    ~HSIO_RX_GDT_Instrument()
    {
    }

    virtual void InitializeSpecific(void);
};


void HSIO_TX_GDT_Instrument::InitializeSpecific(void)
{
    int HwTypeTx, HwTypeRx;
    HSIO_DRIVER::GetHSIOHWType (HwTypeTx, HwTypeRx);

    RegisterPanel("hsio", 0, new UTL_GDT_PANEL("GDT_HSIO_TX_Link", "HSIO_TX.xml", "HSIO_TX", HwTypeTx));
    RegisterPanel("hsio", 1, new UTL_GDT_PANEL("GDT_HSIO_SW_TX_Link", "HSIO_SEQ_WAVE_TX.xml", "HSIO_SW_TX", HwTypeTx));

    //CONNECT_STATE
    LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX,     0,  "OFF",  CONNECT_OFF);
    LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX,     1,  "ON",  CONNECT_ON);

    //DRIVER
    LoadEnum (SERDES_GDT_PR_DRIVER_TX,     0,  "PATTERN",   SERDES_TX_DRIVER_PATTERN);
    LoadEnum (SERDES_GDT_PR_DRIVER_TX,     1,  "LOW",       SERDES_TX_DRIVER_LOW);
    LoadEnum (SERDES_GDT_PR_DRIVER_TX,     2,  "HIGH",      SERDES_TX_DRIVER_HIGH);

    //COMMON_MODE
    LoadEnum (SERDES_GDT_PR_COMMON_MODE_TX,     0,  "OFF",  SERDES_TX_COMMON_MODE_OFF);
    LoadEnum (SERDES_GDT_PR_COMMON_MODE_TX,     1,  "ON",   SERDES_TX_COMMON_MODE_ON);

    //JITTER MODE
    LoadEnum (SERDES_GDT_PR_JITTER_MODE_TX,     0,  "OFF",  		SERDES_TX_JT_MODE_OFF);
    LoadEnum (SERDES_GDT_PR_JITTER_MODE_TX,     1,  "PATTERN",		SERDES_TX_JT_MODE_PATTERN);

    //WAVEFORM TYPE
    LoadEnum (SERDES_GDT_PR_WAVEFORM_TYPE_TX,     0,  "SINE_WAVE",  	SERDES_TX_JT_SINE_WAVE);
    LoadEnum (SERDES_GDT_PR_WAVEFORM_TYPE_TX,     1,  "TRIANGLE_WAVE",	SERDES_TX_JT_TRIANGLE_WAVE);
    LoadEnum (SERDES_GDT_PR_WAVEFORM_TYPE_TX,     2,  "SQUARE_WAVE",	SERDES_TX_JT_SQUARE_WAVE);

}

void HSIO_RX_GDT_Instrument::InitializeSpecific(void)
{
    int HwTypeTx, HwTypeRx;
    HSIO_DRIVER::GetHSIOHWType (HwTypeTx, HwTypeRx);

    RegisterPanel("hsio", 0, new UTL_GDT_PANEL("GDT_HSIO_RX_Link", "HSIO_RX.xml", "HSIO_RX", HwTypeRx));
    RegisterPanel("hsio", 1, new UTL_GDT_PANEL("GDT_HSIO_EYEMEASURE_Link", "HSIO_EYEMEASURE.xml", "HSIO_EYEMEASURE", HwTypeRx));
    RegisterPanel("hsio", 2, new UTL_GDT_PANEL("GDT_HSIO_SW_RX_Link", "HSIO_SEQ_WAVE_RX.xml", "HSIO_SW_RX", HwTypeRx));

    //CONNECT_STATE
    LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX,     0,  "OFF",  CONNECT_OFF);
    LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX,     1,  "ON",  CONNECT_ON);

    //LOAD
    LoadEnum (SERDES_GDT_PR_LOAD_RX,     0,  "OFF",  SERDES_RX_LOAD_OFF);
    LoadEnum (SERDES_GDT_PR_LOAD_RX,     1,  "VTT",  SERDES_RX_LOAD_VTT);

    //CMP_MODE
    LoadEnum (SERDES_GDT_PR_CMP_MODE_RX,     0,  "PATTERN",  SERDES_CMP_MODE_PATTERN);
    LoadEnum (SERDES_GDT_PR_CMP_MODE_RX,     1,  "OFF",  SERDES_CMP_MODE_OFF);
}

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


//-------------------------------------------------------------------------------
// HSIO_DRIVER::HSIO_DRIVER()
//-------------------------------------------------------------------------------

HSIO_DRIVER::HSIO_DRIVER() :
    UTL_DRIVER(HSIO_PHYSICAL_NAME, HSIO_GENERIC_NAME, HSIO_VERSION, UTL_DRIVER_TYPE_PHYSICAL),
    maxResources(0), maxResourcesPerModule(0), firstResource(0), lastResource(0)
{
    Instance = this;
#ifdef TRACE_HSIO
    cout << "TRACE[HSIO] =====> Entering HSIO_DRIVER::HSIO_DRIVER" << endl;
#endif
    // register all supported hardware types
    HSIO_DRIVER::HWTypeHSIOTx = RegisterHardwareType(LTXC::UTL_HWTYPE_HSIO_TX);
    HSIO_DRIVER::HWTypeHSIORx = RegisterHardwareType(LTXC::UTL_HWTYPE_HSIO_RX);

    extern void UpdateHsioSupportLibHwType (int HsioHwTypeTx, int HsioHwTypeRx);   /* Defined in HSIO SupportLib */
    UpdateHsioSupportLibHwType (HSIO_DRIVER::HWTypeHSIOTx, HSIO_DRIVER::HWTypeHSIORx);

#ifdef TRACE_HSIO
    printf("TRACE[HSIO] =====> Leaving HSIO_DRIVER::HSIO_DRIVER\n");
#endif
}

//-------------------------------------------------------------------------------
// HSIO_DRIVER::~HSIO_DRIVER()
//-------------------------------------------------------------------------------
HSIO_DRIVER::~HSIO_DRIVER()
{
    // SPR 153940 leaving it blank was a mistake - needs to remove stuff else memory leaks
    //
#if 0
    if ( serdesWMPtr != NULL )             // removed by UTL_DRIVER_MANAGER dtor
    {
        delete serdesWMPtr;
        serdesWMPtr = NULL;
    }
#endif
    if ( hsioWMPtr != NULL )
    {
        delete hsioWMPtr;
        hsioWMPtr = NULL;
    }
    if ( hsioSMPtr != NULL )
    {
        delete hsioSMPtr;
        hsioSMPtr = NULL;
    }
}

//-------------------------------------------------------------------------------
// HSIO_DRIVER::Initialize()
//-------------------------------------------------------------------------------
void HSIO_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
{
#ifdef TRACE_HSIO
    printf("TRACE[HSIO] => Entering HSIO_DRIVER::Initialize\n");
#endif

    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || (testerType.compare("Xseries") && testerType.compare("PHX"))) {
        testerType = "Xseries"; // TODO TestDriver.ut does not call bootTP to initialize TesterBus thus no tester type
        //return; // no tester type found (when no user_config)
    }

    // Get pointer to legacy StepTech driver as file scope pointer
    // and it'll be referenced by many other entities in file scope
    //LegacyDriver = (StiHsio*)GetIDriverPointer(TH_SLOT_HSIO);
    //   if (NULL == LegacyDriver)
    //      return;
    //

    if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {
        // Register the resource descriptor:
        UTL_RESOURCE_DESCRIPTOR *HSIO_RESOURCE(new UTL_RESOURCE_HSIO_DESCRIPTOR(LTXC::UTL_HWTYPE_HSIO, LTXC::MAX_CHANNELS_PER_BOARD_HSIO, LTXC::MAX_RESOURCES_PER_CHANNEL_HSIO, 1, EVc_SerDesLoopBack));

        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.Revision      = "";
        boardInfo.MinVariation  = 0;
        boardInfo.MaxVariation  = 255;

        if (!testerType.compare("Xseries")) { // legacy tester
            maxResourcesPerModule = LTXC::MAX_BOARDS_XSERIES_HSIO * LTXC::MAX_RESOURCES_PER_BOARD_HSIO;
            _testerType = HSIO_DRIVER_TESTER_TYPE_XSERIES;

            // Add TX HardwareType befoe the RX HardwareType, since the ResourceDescriptor Initialize method relies on that order
            boardInfo.BoardName = "HSIO";
            boardInfo.PartNumber = "974-1253";
            boardInfo.HardwareType = HSIO_DRIVER::HWTypeHSIOTx;
            HSIO_RESOURCE->AddHardwareType( HSIO_DRIVER::HWTypeHSIOTx, boardInfo );
            boardInfo.HardwareType = HSIO_DRIVER::HWTypeHSIORx;
            HSIO_RESOURCE->AddHardwareType( HSIO_DRIVER::HWTypeHSIORx, boardInfo );
        }
        else if (!testerType.compare("PHX")) { // PHX tester
            LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
            maxResourcesPerModule = translator.getMaxPhysicalSlotsPerCage() * LTXC::MAX_RESOURCES_PER_BOARD_HSIO;
            _testerType = HSIO_DRIVER_TESTER_TYPE_PHX;

            // Add TX HardwareType befoe the RX HardwareType, since the ResourceDescriptor Initialize method relies on that order
            boardInfo.BoardName = "PHX_HSIO";
            boardInfo.PartNumber = "979-1363";
            boardInfo.HardwareType = HSIO_DRIVER::HWTypeHSIOTx;
            HSIO_RESOURCE->AddHardwareType( HSIO_DRIVER::HWTypeHSIOTx, boardInfo );
            boardInfo.HardwareType = HSIO_DRIVER::HWTypeHSIORx;
            HSIO_RESOURCE->AddHardwareType( HSIO_DRIVER::HWTypeHSIORx, boardInfo );

            boardInfo.PartNumber = "974-1363";
            boardInfo.HardwareType = HSIO_DRIVER::HWTypeHSIOTx;
            HSIO_RESOURCE->AddHardwareType( HSIO_DRIVER::HWTypeHSIOTx, boardInfo );
            boardInfo.HardwareType = HSIO_DRIVER::HWTypeHSIORx;
            HSIO_RESOURCE->AddHardwareType( HSIO_DRIVER::HWTypeHSIORx, boardInfo );
        }

        std::vector< std::string > hsioPrefixes;
        hsioPrefixes.push_back( "TX" );
        hsioPrefixes.push_back( "RX" );
        HSIO_RESOURCE->SetPrefixes( hsioPrefixes );

        std::vector< std::string > hsioSuffixes;
        hsioSuffixes.push_back( "P" );
        hsioSuffixes.push_back( "N" );
        HSIO_RESOURCE->SetSuffixes( hsioSuffixes );

        RegisterResource (HSIO_RESOURCE);

        firstResource = HSIO_RESOURCE -> GetFirstResource ();
        maxResources = HSIO_RESOURCE -> GetResourceNum ();
        lastResource  = firstResource + maxResources - 1;

        HSIOSupport::SetHardwareConstraint ("HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM", maxResources/HSIO_NUM_RESOURCE_PER_INSTRUMENT);
        HSIOSupport::SetHardwareConstraint ("HSIO_MAX_SD_PER_SYSTEM", (maxResources/HSIO_NUM_RESOURCE_PER_INSTRUMENT)*HSIO_NUM_SD_PER_INSTRUMENT);
        HSIOSupport::SetHardwareConstraint ("HSIO_MAX_LAPIS_PER_SYSTEM", (maxResources/HSIO_NUM_RESOURCE_PER_INSTRUMENT)*HSIO_NUM_SD_PER_INSTRUMENT);
        HSIOSupport::SetHardwareConstraint ("HSIO_MAX_RESOURCE_PER_MODULE", maxResourcesPerModule);
        HSIOSupport::SetHardwareConstraint ("HSIO_MAX_RESOURCE_PER_SYSTEM", maxResources);

        // Update the HSIO hardware primitives driver with its resource min/max limits
        extern void tr_set_hsio_resource_offset (int offset, int num_resources); // Defined in /vobs/src/hw_primitives/tpa_primitives/FX1/FX1_hwp.cxx
        tr_set_hsio_resource_offset (HSIO_RESOURCE -> GetFirstResource (), HSIO_RESOURCE -> GetResourceNum ());
        HSIOSupport::UpdateHsioResources (HSIO_RESOURCE -> GetFirstResource (), HSIO_RESOURCE -> GetResourceNum ());
    } // if (UTL_DRIVER_MODE_RUNTIME == driver_mode)

    // cache the global object instances used by various hsio drivers
    //
    serdesWMPtr = UTL_WAVEFORM_MANAGER::GetSERDESInstance ();
    if (serdesWMPtr == NULL) {
        UTL_ReportError (UTL_ERR_INVALID_SETUP, "Internal error : Invalid serdes waveform manager.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (serdesWMPtr == NULL)
    hsioWMPtr = HSIO_WAVEFORM_MANAGER::getInstance ();
    if (hsioWMPtr == NULL) {
        UTL_ReportError (UTL_ERR_INTERNAL, "Internal error : Invalid hsio waveform manager.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (hsioWMPtr == NULL)
    hsioSMPtr = HSIO_SEQUENCE_MANAGER::getInstance ();
    if (hsioSMPtr == NULL) {
        UTL_ReportError (UTL_ERR_INTERNAL, "Internal error : Invalid hsio sequence manager.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (hsioSMPtr == NULL)

    // register apps properties
    //
    InitializeConnect ();
    InitializePinModes ();
    InitializeLevels ();
    InitializeSequencer ();
    InitializeWaveform ();
    InitializeTrigger ();
    InitializeJitter ();
    InitializeEyeMeasure();
    InitializeMisc ();
    InitializeDataset ();

#ifdef TRACE_HSIO
    printf("TRACE[HSIO] => Leaving HSIO_DRIVER::Initialize\n");
#endif

    RegisterGDTInstrument(new HSIO_TX_GDT_Instrument(HSIO_DRIVER::HWTypeHSIOTx));
    RegisterGDTInstrument(new HSIO_RX_GDT_Instrument(HSIO_DRIVER::HWTypeHSIORx));

} // HSIO_DRIVER::Initialize ()


//-------------------------------------------------------------------------------
// HSIO_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------
void HSIO_DRIVER::InitializeEntirePropertyCache ()
{
    for (int idx = 0; idx < GetPropertiesNum (); idx++) {
        if (GetProperty (idx)) {
            GetProperty (idx) -> InitializeCache ();
        } // if (GetProperty (idx))
    } // for (int idx = 0; ...)
} // HSIO_DRIVER::InitializeEntirePropertyCache ()


//-------------------------------------------------------------------------------
// HSIO_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------
void HSIO_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{

    switch (driver_event) {
        case UTL_DRIVER_EVENT_PROGRAM_START:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
        case UTL_DRIVER_EVENT_POWER_CYCLED:
            InitializeEntirePropertyCache();
            HsioSystemReset(driver_event);
//          InitializeAllBoards();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            InitializeEntirePropertyCache();
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST: {
//          InitializeAllBoards();
            InitializeEntirePropertyCache();
            HsioSystemReset(driver_event);
            break;
        }
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
            break;
        default:
            break;
    }
} // HSIO_DRIVER::ProcessEvent ()

//-------------------------------------------------------------------------------
// HSIO_DRIVER::SetBoardIDs()
//-------------------------------------------------------------------------------
// This is called by the driver manager to set OkayToUnload to false
// in the case of HSIO boards; the input value for OkayToUnload is true
void HSIO_DRIVER::SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    std::string boardName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (!boardName.compare("PHX"))
        boardName += '_'; // PHX tester
    else if (!boardName.compare("Xseries"))
        boardName.clear(); // legacy tester
    else
        return; // // no tester type found or not supported system
    boardName += LTXC::UTL_HWTYPE_HSIO;
    UTL_DRIVER::SetBoardIDs (crate_board_info, OkayToUnload, BoardIDs, boardName.c_str());
} // HSIO_DRIVER::SetBoardIDs ()


//-------------------------------------------------------------------------------
// HSIO_DRIVER::InitializeAllBoards()
//-------------------------------------------------------------------------------
//void HSIO_DRIVER::InitializeAllBoards()
//{
//
//    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
//    {
//        if (LegacyDriver->IsThis(i))
//        {
//            STISTATUS status = LegacyDriver->BoardInit(i);
//                if (status != STISTATUS_OK)
//                        {
//                            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL,
//                                            "Call to BoardInit in legacy driver failed",
//                                            UTL_VOID,
//                                            NO_SITES,
//                                            "Board #",
//                                            IntS(i),
//                                            __FILE__,
//                                            __LINE__);
//                        }
//        }
//    }
//}


//-------------------------------------------------------------------------------
// HSIO_DRIVER::GetHSIOHWType ()
//-------------------------------------------------------------------------------
// Static method to return the HSIO instument hardware type
void HSIO_DRIVER::GetHSIOHWType (int &HwTypeTx, int &HwTypeRx)
{
    HwTypeTx = HSIO_DRIVER::HWTypeHSIOTx;
    HwTypeRx = HSIO_DRIVER::HWTypeHSIORx;
} // HSIO_DRIVER::GetHSIOHWType ()

//-------------------------------------------------------------------------------
// HSIO_DRIVER::GetHSIOHWTypes ()
//-------------------------------------------------------------------------------
// Static method to return the HSIO instument hardware type
std::vector<int> HSIO_DRIVER::GetHSIOHWTypes ()
{
    std::vector<int> HwTypes (2);
    HwTypes[0] = HSIO_DRIVER::HWTypeHSIOTx;
    HwTypes[1] = HSIO_DRIVER::HWTypeHSIORx;
    return (HwTypes);
} // HSIO_DRIVER::GetHSIOHWTypes ()


//-------------------------------------------------------------------------------
// get_hsio_driver_instance ()
//-------------------------------------------------------------------------------
extern "C" UTL_DRIVER* get_hsio_driver_instance ()
{
    if (HSIO_DRIVER::GetInstance() == NULL) {
        new HSIO_DRIVER ();
        serdesPM = HSIO_DRIVER::GetInstance() -> GetPropertyManager ();
    } 
    return (HSIO_DRIVER::GetInstance());
} // get_hsio_driver_instance ()
