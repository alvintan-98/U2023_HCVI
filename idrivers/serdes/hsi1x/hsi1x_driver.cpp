/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "support_lib/helios_sv3/manageHwRuntime.h"
#include "support_lib/helios_sv3/helios_timing.h"
#include "hsi1x_properties.h"
#include "testerbus/manager/TesterBusIf.h"
//#include "hsi1x_driver.h"
#include "target_name.h" // For Unison BUILD_ID

//-------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------
#define HELIOS_PHYSICAL_NAME   "HSI1x"
#define HELIOS_GENERIC_NAME    "serdes"
#define HELIOS_VERSION         BUILD_ID


//-------------------------------------------------------------------------------------------------

uint32_t verboseLevel()
{
#if 0
    static char *tmp = getenv("VERBOSE");
    int verboseLevel = 0;
    if (tmp)
        verboseLevel = strtol(tmp, 0, 10);
    return verboseLevel;
#else
    return 0;
#endif
}

#define dname if (verboseLevel() >= 1) std::cout<<__FILE__ << ":" << __LINE__ <<":" <<__FUNCTION__  << " "

#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL

// ------------------------------------------------------------------------------

using namespace LTXC;
using namespace LTXC::PHX_HSI1X;
namespace LTXC {
    UTL_PROPERTY_MANAGER *propMgr;
    namespace PHX_HSI1X { 
        HSI1x_Connect *hsi1x_Connect;
        HSI1x_ConnectPath *hsi1x_ConnectPath;
        HSI1xCommonMode *hsi1x_VcomMode;
        HSI1x_VIH *hsi1x_vih;
        HSI1x_VIL *hsi1x_vil;
        HSI1x_VOB *hsi1x_vob;
        HSI1x_VCOM *hsi1x_vcom;
        HSI1x_VREF *hsi1x_vref;
        HSI1x_VSWING *hsi1x_vswing;
        HSI1x_EMPHASIS *hsi1x_emphasis;
        HSI1x_EMPHASIS_POST_TAP1 *hsi1x_emphasis_post_tap1;
        HSI1x_EMPHASIS_POST_TAP2 *hsi1x_emphasis_post_tap2;
        HSI1x_EMPHASIS_WITH_CONTROL *hsi1x_emphasis_with_control;
        HSI1x_EQUALIZATION *hsi1x_equalization;
        HSI1x_EQUALIZATION_DCGAIN *hsi1x_equalization_dcgain;
        HSI1x_EQUALIZATION_SETUP *hsi1x_equalization_setup;
        HSI1x_VOD *hsi1x_vod;
    } // PHX_HSI1X
} // LTXC
namespace {

    // ------------------------------------------------------------------------------
    // Define the GDT class here to be used up by this physical driver  
    enum HSI1X_SERDES_GDT_PR
    {
        HSI1X_SERDES_GDT_PR_SPECIFIC = SERDES_GDT_PR_NUM,
        SERDES_GDT_PR_DATA_RATE
    };

    // ------------------------------------------------------------------------------
    // Define the GDT class here to be used up by this physical driver

    class HSI1x_TX_GDT_Instrument: public UTL_SERDES_GDT_Instrument {
    public:
        HSI1x_TX_GDT_Instrument(int hw_type):
            UTL_SERDES_GDT_Instrument(hw_type) { }

        ~HSI1x_TX_GDT_Instrument() { }

        virtual void InitializeSpecific() {
            HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(Hsi1xDriver));
            int HwTypeTx(heliosDriver->GetTxHWType());
            std::string tabName = heliosDriver->GetDriverName();

            // DATA RATE
            RegisterProperty (SERDES_GDT_PR_DATA_RATE, new UTL_GDT_PROPERTY ("DataRate", GDT_PROPERTY_TYPE_FLOAT, "Hz", WRITEABLE, "DataRate", true));
     
            //CONNECT_STATE
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX,     0,  "OFF",  CONNECT_OFF);
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX,     1,  "ON",  CONNECT_ON);

            //DRIVER
            LoadEnum (SERDES_GDT_PR_DRIVER_TX,     0,  "PATTERN",   SERDES_TX_DRIVER_PATTERN);
            LoadEnum (SERDES_GDT_PR_DRIVER_TX,     1,  "LOW",       SERDES_TX_DRIVER_LOW);
            LoadEnum (SERDES_GDT_PR_DRIVER_TX,     2,  "HIGH",      SERDES_TX_DRIVER_HIGH);
            LoadEnum (SERDES_GDT_PR_DRIVER_TX,     3,  "LOOPBACK",  SERDES_TX_DRIVER_LOOPBACK);

            //COMMON_MODE
            LoadEnum (SERDES_GDT_PR_COMMON_MODE_TX,     0,  "OFF",  SERDES_TX_COMMON_MODE_OFF);
            LoadEnum (SERDES_GDT_PR_COMMON_MODE_TX,     1,  "ON",   SERDES_TX_COMMON_MODE_ON);

            //JITTER MODE
            LoadEnum (SERDES_GDT_PR_JITTER_MODE_TX,     0,  "OFF",              SERDES_TX_JT_MODE_OFF);
            LoadEnum (SERDES_GDT_PR_JITTER_MODE_TX,     1,  "ON",               SERDES_TX_JT_MODE_ON);

            //WAVEFORM TYPE
            LoadEnum (SERDES_GDT_PR_WAVEFORM_TYPE_TX,     0,  "SINE_WAVE",      SERDES_TX_JT_SINE_WAVE);

            RegisterPanel(heliosDriver->GetDriverName(), 0, new UTL_GDT_PANEL("GDT_HSI1x_TX_LINK", "HSI1x_TX.xml", (tabName + "_TX").c_str(), HwTypeTx));
            RegisterPanel(heliosDriver->GetDriverName(), 1, new UTL_GDT_PANEL("GDT_HSI1x_SEQ_WAVE_TX_Link", "HSI1x_SEQ_WAVE_TX.xml", (tabName + "_SEQ_WAVE_TX").c_str(), HwTypeTx));
        }
    protected:
        void GetProperties(PinML const &pins)
        {
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            UTL_SERDES_GDT_Instrument::GetProperties(pins);
            FloatM1D dataRate(pins.GetNumPins(), 0);
            HSI1x_DRIVER * hsi1xDriver(HSI1x_DRIVER::getInstance());
            hsi1xDriver->GetDataRate (ipins, dataRate);
            SetPropertyValueFloatM1D(SERDES_GDT_PR_DATA_RATE, pins, dataRate);
        }

        void ApplyProperties(const PinM &pin)
        {
            UTL_SERDES_GDT_Instrument::ApplyProperties(pin);            
            if (PropertyHasNewValue(SERDES_GDT_PR_DATA_RATE, pin)) {
                HSI1x_DRIVER * hsi1xDriver(HSI1x_DRIVER::getInstance());
                FloatS dataRate = GetPropertyValueFloatS(SERDES_GDT_PR_DATA_RATE, pin);
                utl_IPinML ipins(UTL_GetInternalPinML(pin));
                HeliosTiming *HeliosTimingPtr = HeliosTiming::GetInstance();
                const Core::Resource res(ipins.GetFilteredTesterBusResource());
                //SitesContext site_cxt(LOADED_SITES_TYPE);  
                //cout << "pin = " << pin.GetName() << " dataRate = " << dataRate << endl;          
                if (HeliosTimingPtr->ValidDataRate(res, dataRate))
                    hsi1xDriver->SetDataRate (ipins, GetPropertyValueFloatM1D(SERDES_GDT_PR_DATA_RATE, pin));
                else {
                    stringstream msg;
                    msg << "HSI1x: Unable to set data rate. "
                        << "Data rate = " << dataRate << "Gbps is out of range (" << HELIOS_MIN_DATA_RATE
                        << ", " << HELIOS_MAX_DATA_RATE << ").";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());            
                }
            }
        }

    };

    class HSI1x_RX_GDT_Instrument: public UTL_SERDES_GDT_Instrument {
    public:
        HSI1x_RX_GDT_Instrument(int hw_type):
            UTL_SERDES_GDT_Instrument(hw_type) { }

        ~HSI1x_RX_GDT_Instrument() { }

        void InitializeSpecific() {
            HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(Hsi1xDriver));
            int HwTypeRx(heliosDriver->GetRxHWType());
            std::string tabName = heliosDriver->GetDriverName();

            // DATA RATE
            RegisterProperty (SERDES_GDT_PR_DATA_RATE, new UTL_GDT_PROPERTY ("DataRate", GDT_PROPERTY_TYPE_FLOAT, "Hz", WRITEABLE, "DataRate", true));
             
            //CONNECT_STATE
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX,     0,  "OFF",  CONNECT_OFF);
            LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX,     1,  "ON",  CONNECT_ON);

            //LOAD
            LoadEnum (SERDES_GDT_PR_LOAD_RX,     0,  "OFF",  SERDES_RX_LOAD_OFF);
            LoadEnum (SERDES_GDT_PR_LOAD_RX,     1,  "VTT",  SERDES_RX_LOAD_VTT);

            //CMP_MODE
            LoadEnum (SERDES_GDT_PR_CMP_MODE_RX,     0,  "PATTERN",  SERDES_CMP_MODE_PATTERN);
            LoadEnum (SERDES_GDT_PR_CMP_MODE_RX,     1,  "OFF",  SERDES_CMP_MODE_OFF);

            RegisterPanel(heliosDriver->GetDriverName(), 0, new UTL_GDT_PANEL("GDT_HSI1x_RX_Link", "HSI1x_RX.xml", (tabName + "_RX").c_str(), HwTypeRx));
            RegisterPanel(heliosDriver->GetDriverName(), 1, new UTL_GDT_PANEL("GDT_HSI1x_SEQ_WAVE_RX_Link", "HSI1x_SEQ_WAVE_RX.xml", (tabName + "_SEQ_WAVE_RX").c_str(), HwTypeRx));
            RegisterPanel(heliosDriver->GetDriverName(), 2, new UTL_GDT_PANEL("GDT_HSI1x_EYEMEASURE_Link", "HSI1x_EYEMEASURE.xml", (tabName + "_EYEMEASURE").c_str(), HwTypeRx));

        }
    protected:
        void GetProperties(PinML const &pins)
        {
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            UTL_SERDES_GDT_Instrument::GetProperties(pins);
            FloatM1D dataRate(pins.GetNumPins(), 0);
            HSI1x_DRIVER * hsi1xDriver(HSI1x_DRIVER::getInstance());
            hsi1xDriver->GetDataRate (ipins, dataRate);
            SetPropertyValueFloatM1D(SERDES_GDT_PR_DATA_RATE, pins, dataRate);
        }

        void ApplyProperties(const PinM &pin)
        {
            UTL_SERDES_GDT_Instrument::ApplyProperties(pin);
            if (PropertyHasNewValue(SERDES_GDT_PR_DATA_RATE, pin)) {
                HSI1x_DRIVER * hsi1xDriver(HSI1x_DRIVER::getInstance());
                FloatS dataRate = GetPropertyValueFloatS(SERDES_GDT_PR_DATA_RATE, pin);
                utl_IPinML ipins(UTL_GetInternalPinML(pin));
                HeliosTiming *HeliosTimingPtr = HeliosTiming::GetInstance();
                //cout << "pin = " << pin.GetName() << " dataRate = " << dataRate << endl;          
                const Core::Resource res(ipins.GetFilteredTesterBusResource());
                //SitesContext site_cxt(LOADED_SITES_TYPE);            
                if (HeliosTimingPtr->ValidDataRate(res, dataRate))
                    hsi1xDriver->SetDataRate (ipins, GetPropertyValueFloatM1D(SERDES_GDT_PR_DATA_RATE, pin));
                else {
                    stringstream msg;
                    msg << "HSI1x: Unable to set data rate. "
                        << "Data rate = " << dataRate << "Gbps is out of range (" << HELIOS_MIN_DATA_RATE
                        << ", " << HELIOS_MAX_DATA_RATE << ").";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());            
                }
            }
        }
    };

    // ------------------------------------------------------------------------------
    // Private space:
    // ------------------------------------------------------------------------------
    HSI1x_DRIVER *_hsi1xDriver(NULL);

    const UTL_PROPERTY_PINBASE_INDEXER *_instIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    const UTL_PROPERTY_PINBASE_INDEXER *_laneIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    const UTL_PROPERTY_PINBASE_INDEXER *_txrxIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    const UTL_PROPERTY_PINBASE_INDEXER *_txrxInstIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());

    // ------------------------------------------------------------------------------
    // Special ResourceDescriptor needed to support separate HWTypes for the unique TX/RX DutChannels.
    class HSI1x_RESOURCE_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR {
    public:
        HSI1x_RESOURCE_DESCRIPTOR(const std::string &typeName, int lanesPerBrd, int itemsPerLane, int instOffs, evC_PinResourceType rsrcType):
            UTL_RESOURCE_DESCRIPTOR(typeName, lanesPerBrd, itemsPerLane, instOffs, rsrcType, UTL::PINTYPE_SERDES_PIN) { }
        ~HSI1x_RESOURCE_DESCRIPTOR() { }
       
        bool isValidRxLane(const int lane) const {
            static int validRxLanes[Helios::MAX_SERDES_LANES_PER_BOARD] = { 1,1,1,0,0,1,1,1,1,1,1,1,0,1,1,0,1,1,0,1,1,0,1,1,1,1,1,1,1,0,1,0 };
            if (lane < Helios::MAX_SERDES_LANES_PER_BOARD)
                return validRxLanes[lane];
            else
                return false;               
        }

        void Initialize(int the_res_type_id, int the_first_instance_id) {
            // Call the base class Initialize(), then fix the HWType reference.
            UTL_RESOURCE_DESCRIPTOR::Initialize(the_res_type_id, the_first_instance_id);
            HSI1x_DRIVER * hsi1xDriver(HSI1x_DRIVER::getInstance());
            for(int idx(0); idx < my_ResourceNum; ++idx) { // Point the HWType properly
                if (idx & 2) // 2,3 = HSI1x_RX
                    my_Instances[idx].SetType (my_InitialLegacyResourceType, 
                                               (isValidRxLane((idx/GetNumResourcesPerChannel()) % GetNumChannelsPerBoard())
                                                ? hsi1xDriver->GetRxHWType() : UTL_INVALID_HARDWARE_TYPE)); 
                else // 0,1 = HSI1x_TX
                    my_Instances[idx].SetType (my_InitialLegacyResourceType, hsi1xDriver->GetTxHWType()); 
            }
        }

    }; // class HSI1x_RESOURCE_DESCRIPTOR
    //------------------------------------------------------------------------------
    // Helios-Serdes is a plugin idriver.  It is loaded by our instrument ConfigDriver.
    //  This eliminates the "extern C get_<>_driver_instance() method.
    class HeliosSdFactory : public UTL_DRIVER_MANAGER::PluginFactory<HSI1x_DRIVER>
    {
    public:
        HeliosSdFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<HSI1x_DRIVER>(HELIOS_PHYSICAL_NAME) {
            _hsi1xDriver = static_cast<HSI1x_DRIVER*>(getDriver());
        }
        ~HeliosSdFactory() {}
    };
    HeliosSdFactory myFac; // Our load-time instantiator.  Replaces the extern C get_driver interface.
} // End of private namespace global section.

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
// Static method to return the HELIOS driver and instument hardware types
HSI1x_DRIVER *HSI1x_DRIVER::getInstance() { return _hsi1xDriver; }

const UTL_PROPERTY_PINBASE_INDEXER &HELIOS_DRIVER::GetLaneIndexer() { return *_laneIndexer; }
const UTL_PROPERTY_PINBASE_INDEXER &HELIOS_DRIVER::GetTxRxIndexer() { return *_txrxIndexer; }
const UTL_PROPERTY_PINBASE_INDEXER &HELIOS_DRIVER::GetTxRxInstIndexer() { return *_txrxInstIndexer; }

//-------------------------------------------------------------------------------
// HSI1x_DRIVER::HSI1x_DRIVER()
//-------------------------------------------------------------------------------
HSI1x_DRIVER::HSI1x_DRIVER() :
    HELIOS_DRIVER(HELIOS_PHYSICAL_NAME, HELIOS_GENERIC_NAME, HELIOS_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
{
    // register all supported hardware types
    _txHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI1x_TX);
    _rxHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI1x_RX);
    _heliosDriverType = Hsi1xDriver;
    HeliosDriverMrg::getInstance()->setHeliosDriver(Hsi1xDriver, this);
}

HSI1x_DRIVER::~HSI1x_DRIVER()
{
}

//-------------------------------------------------------------------------------
// We are only loaded if the PHX_HSI1X configDriver exists, so simply set our 
//  board name for the DriverManager to see what instrument we are associated with.
void HSI1x_DRIVER::SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, Helios::UTL_PHX_BOARD_NAME_HSI1x);
}

//-------------------------------------------------------------------------------
// HSI1x_DRIVER::Initialize()
//-------------------------------------------------------------------------------
void HSI1x_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
{
    propMgr = GetPropertyManager();
    if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {

        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.Revision      = "";
        boardInfo.MinVariation  = 0;
        boardInfo.MaxVariation  = 255;
        boardInfo.BoardName  = Helios::UTL_PHX_BOARD_NAME_HSI1x;
        boardInfo.PartNumber = "969-1720";

        UTL_RESOURCE_DESCRIPTOR *rsrcs(new HSI1x_RESOURCE_DESCRIPTOR(
            Helios::UTL_INSTR_NAME_HSI1x, Helios::MAX_SERDES_LANES_PER_BOARD, 
            Helios::NUM_DUTCHANNELS_PER_LANE, 1, EVc_SerDesLoopBack));
        std::vector< std::string > typePrefix;
        typePrefix.push_back( "TX" ); // TX first, then RX
        typePrefix.push_back( "RX" );
        std::vector< std::string > diffSuffix;
        diffSuffix.push_back( "P" ); // Pos first, then Neg
        diffSuffix.push_back( "N" );
        rsrcs->SetPrefixes(typePrefix);
        rsrcs->SetSuffixes(diffSuffix);
        
        boardInfo.HardwareType = _txHWType;
        rsrcs->AddHardwareType( _txHWType, boardInfo );
        boardInfo.HardwareType = _rxHWType;
        rsrcs->AddHardwareType( _rxHWType, boardInfo );

        RegisterResource (rsrcs);

        _instIndexer = new HeliosInstrIndexer(*rsrcs);
        _laneIndexer = new HeliosLaneIndexer(*rsrcs);
        _txrxIndexer = new HeliosTxRxIndexer(*rsrcs);
        _txrxInstIndexer = new HeliosTxRxInstIndexer(*rsrcs);

        _hwAttr_TX   = _txHWType; // Trigger HWAttr's to init after Resource assignment.
        _hwAttr_All  = _txHWType;
        _hwAttr_RX   = _rxHWType;
        _hwAttr_All += _rxHWType;

    } // if (UTL_DRIVER_MODE_RUNTIME == driver_mode)

    RegisterGDTInstrument(new HSI1x_TX_GDT_Instrument(_txHWType));
    RegisterGDTInstrument(new HSI1x_RX_GDT_Instrument(_rxHWType));

    // Separate files used for each area.
    InitializeConnect();
    InitializePinModes();
    InitializeLevels();
    InitializeTiming();
    InitializeTrigger();
    InitializeJitter();
    InitializeEyeMeasure();
    InitializeMisc();
    InitializeDefineData();
    InitializeCaptureAccess(); // All errors for current firmware.
    InitializeRuntimeControl();

} // HSI1x_DRIVER::Initialize ()

//-------------------------------------------------------------------------------

void HSI1x_DRIVER::InitializePinModes()
{
    RegisterProperty(new HSI1xDrvMode(this, GetLaneIndexer()));
    RegisterProperty(new HSI1xCmpMode(this, GetLaneIndexer()));
    RegisterProperty(new HSI1xLoadMode(GetLaneIndexer()));
    RegisterProperty(hsi1x_VcomMode = new HSI1xCommonMode(GetLaneIndexer()));
    HSI1xJitterControlOnly *pJitterControlOnly(new HSI1xJitterControlOnly(GetLaneIndexer()));
    HSI1xJitterMode *pJitterMode(new HSI1xJitterMode(this, GetLaneIndexer(), pJitterControlOnly));
    RegisterProperty(pJitterMode);
    RegisterProperty(new HSI1xJitterWithControl(this, pJitterMode, pJitterControlOnly));
}


//-------------------------------------------------------------------------------
void HSI1x_DRIVER::InitializeLevels()
{
    // I.  Structure Proporties
    RegisterProperty(new HSI1x_VIHVIL_SETUP());

    // II.  Individual Properties.
    // Tx
    RegisterProperty(hsi1x_vih = new HSI1x_VIH (GetLaneIndexer()) );
    RegisterProperty(hsi1x_vil = new HSI1x_VIL (GetLaneIndexer()) ); 
    RegisterProperty(hsi1x_vob = new HSI1x_VOB (GetLaneIndexer()) );
    RegisterProperty(hsi1x_vcom = new HSI1x_VCOM (GetLaneIndexer()) );
    RegisterProperty(hsi1x_vswing = new HSI1x_VSWING (GetLaneIndexer()) );
    RegisterProperty(hsi1x_emphasis = new HSI1x_EMPHASIS (GetLaneIndexer()) );
    RegisterProperty(hsi1x_emphasis_post_tap1 = new HSI1x_EMPHASIS_POST_TAP1 (GetLaneIndexer()) );
    RegisterProperty(hsi1x_emphasis_post_tap2 = new HSI1x_EMPHASIS_POST_TAP2 (GetLaneIndexer()) );
    RegisterProperty(hsi1x_emphasis_with_control = new HSI1x_EMPHASIS_WITH_CONTROL() );

    // Rx
    RegisterProperty(hsi1x_vref = new HSI1x_VREF (GetLaneIndexer()) ); 
    RegisterProperty(hsi1x_equalization = new HSI1x_EQUALIZATION (GetLaneIndexer()) );
    RegisterProperty(hsi1x_equalization_dcgain = new HSI1x_EQUALIZATION_DCGAIN (GetLaneIndexer()) );
    RegisterProperty(hsi1x_equalization_setup = new HSI1x_EQUALIZATION_SETUP () );
    RegisterProperty(hsi1x_vod = new HSI1x_VOD (GetLaneIndexer()) );   

    // Mcl
    RegisterProperty(new HSI1x_LVL_INTR ());
}

//-------------------------------------------------------------------------------
void HSI1x_DRIVER::InitializeConnect()
{   
    RegisterProperty(hsi1x_ConnectPath = new HSI1x_ConnectPath(GetLaneIndexer()));
    RegisterProperty(hsi1x_Connect = new HSI1x_Connect());    
}

//-------------------------------------------------------------------------------
void HSI1x_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event) {
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP: {
            InitializeEntirePropertyCache();
            UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
            const UTL::PinML &allPins = ab.GetPinList();
            if (allPins.Valid()) {
                CheckLaneLicense(allPins);
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
                utl_IPinML iPins = UTL_GetInternalPinML(allPins);
                iPins.SetFilter(getHWAttrAll());
                if (iPins.GetFilteredTesterBusResource().any()) {
                    // Since PropertyManager not in context 
                    // Need to stuff the PropertyManager in context before using it.
                    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, this, &allPins);
                    propMgr->WriteProperty(UTL_SERDES_PR_INITIALIZE, iPins, 1);
                    Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
                    rMngr.adapterboardChange();
                }
                // DCV checks cal will be expired within 6 months
                CheckCalWarning(allPins);
            }
        }
        break;

        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: {
            InitializeEntirePropertyCache();
            UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
            const UTL::PinML &allPins = ab.GetPinList();
            if (allPins.Valid()) {
                CheckLaneLicense(allPins);
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
                utl_IPinML iPins = UTL_GetInternalPinML(allPins);
                iPins.SetFilter(getHWAttrAll());
                if (iPins.GetFilteredTesterBusResource().any()) { 
                    // Since PropertyManager not in context 
                    // Need to stuff the PropertyManager in context before using it.
                    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, this, &allPins);
                    propMgr->WriteProperty(UTL_SERDES_PR_INITIALIZE, iPins, 1);
                }
            }
        }
        break;

        case UTL_DRIVER_EVENT_END_OF_TEST: {
            // clear EyeMeasure setup for all pins. 
            UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
            const UTL::PinML &allPins = ab.GetPinList();
            if (allPins.Valid()) {
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
                utl_IPinML iPins = UTL_GetInternalPinML(allPins);
                iPins.SetFilter(getHWAttrAll());
                if (iPins.GetFilteredTesterBusResource().any()) { 
                    Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
                    rMngr.clearEyeMeasureSetup(iPins);
                }
            }
        }
        break;

        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD: {
            // Return the instrument to a known state. The init routine also causes the 
            // pattern subsystem to stop running. This is requirement for the serdes
            // module as it does not respond well to a subsequent hard reset if busy.
            UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
            const UTL::PinML &allPins = ab.GetPinList();
            if (allPins.Valid()) {
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
                utl_IPinML iPins = UTL_GetInternalPinML(allPins);
                iPins.SetFilter(getHWAttrAll());
                if (iPins.GetFilteredTesterBusResource().any()) { 
                    // Since PropertyManager not in context 
                    // Need to stuff the PropertyManager in context before using it.
                    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, this, &allPins);
                    propMgr->WriteProperty(UTL_SERDES_PR_INITIALIZE, iPins, 1);
                }
            }
        }
        break;

        default:
            break;
    }
}

