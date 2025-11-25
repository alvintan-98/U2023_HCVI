/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver                                                *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include <cmath>
#include "testerbus/manager/TesterBusIf.h"   // for TesterBusIf
#include "testerbus/resource/SlotRsrcIter.h"
#include "vis72_vi.h"
#include "vis72_vi_gdt.h"
#include "vi/support/pmvi/idriver/vis72_vi_support.h"   // for support functions
#include "vi/support/pmvi/idriver/vis72_vi_config.h"
#include "vi/support/pmvi/idriver/vis72_vi_connect.h"
#include "vi/support/pmvi/idriver/vis72_vi_clamp.h"
#include "vi/support/pmvi/idriver/vis72_vi_force.h"
#include "vi/support/pmvi/idriver/vis72_vi_measure.h"
#include "vi/support/pmvi/idriver/vis72_vi_comp.h"
#include "vi/support/pmvi/idriver/vis72_vi_wave.h"
#include "vi/support/pmvi/idriver/vis72_vi_model.h"
#include "vi/support/pmvi/idriver/vis72_vi_cfm.h"
#include "vi/support/pmvi/idriver/vis72_vi_misc.h"

// Make USE_CUSTOM_DISPATCHER 1 if you want to include an example of creating custom dispatcher
// The provided example uses the same dispatching way implemented in the inernal standard dispatcher.
// This allows us to use the same diagnostics library example for both cases.
#define USE_CUSTOM_DISPATCHER 0

#if USE_CUSTOM_DISPATCHER
    #include "vi_custom_dispatch_template.h"
#endif

// Enable threading use UTL_PROPERTY_THREAD_SAFE
// Disable threading use 0
#define PROPERTY_THREAD 0

using namespace VIS72_VI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

namespace
{
    // Pointers directly to needed TMU properties
    UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* PrVis72TmuMeasureMode    = NULL;
    VIS72_VI_PR_NUM_SLAVES*        PrNumSlaves         = NULL;//vis72 internal
    VIS72_VI_PR_FORCE_MODE*        PrForceMode         = NULL;//vis72 internal
    // connect
    VIS72_VI_CONNECT_PATH*         PrConnectPath       = NULL;
    VIS72_VI_CONNECT_SETUP*        PrConnectSetup      = NULL;
    // Measure
    VIS72_VI_MEASURE_SETUP*        PrMeasureSetup      = NULL;
    VIS72_VI_MEASURE_INITIALIZE*   PrMeasureInitialize = NULL; 

    VIS72_VI_INITIALIZE*           PrInitialize        = NULL;
    VIS72_VI_CONFIG_SETUP*         PrConfigSetup       = NULL;
    VIS72_VI_FORCEV_SETUP*         PrVForceSetup       = NULL;
    // cfm
    VIS72_VI_CFM*                  PrCFM               = NULL;

    const char *VIS72_VI_VERSION      = "Rev0.1"; // change this to your own version number for your drivers
    VIS72_VI_DRIVER *VIS72_VIDriver = NULL;

    std::vector<UTL_PROPERTY*>          InternalPropertyPtrs;

    class UTL_RESOURCE_VIS72_DESCRIPTOR : public UTL_RESOURCE_ANALOG_DESCRIPTOR {
    public:
        UTL_RESOURCE_VIS72_DESCRIPTOR():
            UTL_RESOURCE_ANALOG_DESCRIPTOR(VIS72::VI::HARDWARE_TYPENAME_PMVIx, VIS72::MAX_CHANNELS_PER_BOARD,
                                           1, 1, EVc_AnalogPin, UTL::PINTYPE_VI_PIN) {
        }
      
        virtual ~UTL_RESOURCE_VIS72_DESCRIPTOR() {
        }

        void Initialize(int the_res_type_id, int the_first_instance_id) {
            PerSegmentInitialize(the_res_type_id, the_first_instance_id); // VIS72 supports per segment MIU instances.
        }

        UTL_RESOURCE_VIS72_DESCRIPTOR(const UTL_RESOURCE_VIS72_DESCRIPTOR&) = delete; // No copies
        UTL_RESOURCE_VIS72_DESCRIPTOR &operator=(const UTL_RESOURCE_VIS72_DESCRIPTOR&) = delete; // No assignment
    };
}

int VIS72_VI_DRIVER::HWTypePMVIx_VI = UTL_INVALID_HARDWARE_TYPE;

// constructor creates single object
VIS72_VI_DRIVER::VIS72_VI_DRIVER()
    : UTL_DRIVER( VIS72::VI::PHYSICAL_DRIVERNAME_PMVIx, VIS72::VI::GENERIC_DRIVERNAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL )
{
    // register all supported hardware types

    // At this point, the resource for PMVIx hardware types are not created yet since this function
    // is called before calling the config createSpecialGroups(). Since we cannot check if one or both types exist,
    // need to register both but the function Initialize() will check and set HWTypePMVIx_VI to 
    // invalid hardware type appropriately. 
    HWTypePMVIx_VI = RegisterHardwareType( VIS72::VI::HARDWARE_TYPENAME_PMVIx );
    VIS72_VI_SUPPORT::ReportHardwareType(HWTypePMVIx_VI, VIS72::VI::HARDWARE_TYPENAME_PMVIx);

    m_pVis72Admin = new VIS72_VI_ADMIN();
    VIS72_VI_SUPPORT::ReportAdmin(HWTypePMVIx_VI, m_pVis72Admin);
}

VIS72_VI_DRIVER::~VIS72_VI_DRIVER( void  )
{
    delete m_pVis72Admin;
};

utl_HWAttr& VIS72_VI_DRIVER::GetPMVIHWAttrFilter()
{
    static utl_HWAttr hwAttrFilter;

    if (hwAttrFilter.GetNumHWTypes() == 0) {
        if (HWTypePMVIx_VI != UTL_INVALID_HARDWARE_TYPE) 
            hwAttrFilter.Add(HWTypePMVIx_VI);
        hwAttrFilter.DisableInvalidPins(); // Filter out NULL PinType
    }

    return hwAttrFilter;
}


static const LTXC::Core::Resource & GetPMVIXResources()
{
    static bool buildResource = true;
    
    static LTXC::Core::Resource allResource;
    if (buildResource == true) {
	allResource = VIS72_VI_DRIVER::GetPMVIHWAttrFilter().getTesterBusResource();
    }
    return (allResource);
}



void VIS72_VI_DRIVER::Initialize( const UTL_DRIVER_MODE driver_mode )
{
    //lint --e{429} Unison is responsible for cleanup here
    // Determine tester type.
    // This must be done only after board inventory in UTLDriverManager::bootTP()
    std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty())
    {
        //return; // no tester type found (when no user_config)
        testerType = "PHX"; // TODO getSystemConfiguratorName() does not work with all unit tests
    }

    if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode )
    {
        // PHX infrastructure
        // args : Resource Type Name, IU Name, Number of Resources (per IMA), Number Channels per Board, first Instance Offset, Legacy Type, pin type, IMA mode, hwInstalled flag

        // PMVIx board
        LTXC::Core::Resource pmvixRsrc(VIS72::VI::HARDWARE_TYPENAME_PMVIx);
        if (!pmvixRsrc.any()) {
            // since no resource created for this PMVIx hardware type, set it to invalid
            HWTypePMVIx_VI = UTL_INVALID_HARDWARE_TYPE;
        }

        if (HWTypePMVIx_VI != UTL_INVALID_HARDWARE_TYPE) {
            UTL_RESOURCE_ANALOG_DESCRIPTOR *pmvixViRsrc = new UTL_RESOURCE_VIS72_DESCRIPTOR();
            pmvixViRsrc->setSupportedPinType (UTL::PINTYPE_TMU_PIN);

            UTL_RESOURCE_BOARD_INFO boardInfo;
            boardInfo.HardwareType = HWTypePMVIx_VI;
            boardInfo.BoardName    = VIS72::BOARD_NAME_PMVIx;
            boardInfo.PartNumber   = "979-1534";
            boardInfo.Revision     = "";
            boardInfo.MinVariation = 0;
            boardInfo.MaxVariation = 255;

            pmvixViRsrc->AddHardwareType( HWTypePMVIx_VI, boardInfo );

            std::vector< std::string > pmviPrefixes;
            pmviPrefixes.push_back( "VI" );
            pmvixViRsrc->SetPrefixes( pmviPrefixes );

            RegisterResource( pmvixViRsrc );
        }
    }

    // register all required properties.

    // Register properties here.
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * VIS72::MAX_CHANNELS_PER_BOARD);

    //lint --e{656} allow add of this enum
    //Individual Properties
    // Config/Connect

    // force
    VIS72_VI_VFORCE*                   PrVForce             = NULL;
    VIS72_VI_VFORCE_RANGE*             PrVForceRange        = NULL;
    VIS72_VI_ICLAMP_MIN*               PrIClampMin          = NULL;
    VIS72_VI_ICLAMP_MAX*               PrIClampMax          = NULL;
    VIS72_VI_IFORCE*                   PrIForce             = NULL;
    VIS72_VI_IFORCE_RANGE*             PrIForceRange        = NULL;
    VIS72_VI_VCLAMP_MIN*               PrVClampMin          = NULL;
    VIS72_VI_VCLAMP_MAX*               PrVClampMax          = NULL;
    VIS72_VI_FORCE_TYPE*               PrForceType          = NULL;
    VIS72_VI_MODEL_FORCE_TYPE*         PrModelForceType     = NULL;
    VIS72_VI_MODEL_MEASI_RANGE*        PrModelMeasureIRange = NULL;

    // bandwidth
    VIS72_VI_COMPENSATIONV_CLOAD*      PrCompensationVCLoad = NULL;
    VIS72_VI_COMPENSATIONV_TYPE*       PrCompensationVType  = NULL;
    VIS72_VI_BANDWIDTHV_SETUP*         PrBandwidthVSetup    = NULL;
    VIS72_VI_DEFAULT_BANDWIDTH*        PrDefaultBandwidth   = NULL;

    // connect
    VIS72_VI_CONFIG_V*                 PrConfigV            = NULL;
    VIS72_VI_CONFIG_I*                 PrConfigI            = NULL;
    VIS72_VI_CONFIG_MODE*              PrConfigMode         = NULL;
    VIS72_VI_GATE_STATE*               PrGateState          = NULL;
    VIS72_VI_HS_CONNECT_MODE*          PrHSConnectMode      = NULL;
    VIS72_VI_LS_CONNECT_MODE*          PrLSConnectMode      = NULL;
    VIS72_VI_SWITCH_MODE*              PrSwitchMode         = NULL;
    VIS72_VI_GATE_BACKUP*              PrGateBackup         = NULL;//vis72 internal

    VIS72_VI_TRIGGER_STATUS*           PrMeasureTrigStatusStart = NULL;
    VIS72_VI_TRIGGER_STATUS*           PrMeasureTrigStatusStep  = NULL;
    VIS72_VI_TRIGGER_SYNCREF*          PrMeasureTrigSyncRefStart = NULL;
    VIS72_VI_TRIGGER_SYNCREF*          PrMeasureTrigSyncRefStep  = NULL;
    VIS72_VI_TRIGGER_STATUS*           PrSourceTrigStatusStart  = NULL;
    VIS72_VI_TRIGGER_STATUS*           PrSourceTrigStatusStep   = NULL;
    VIS72_VI_TRIGGER_SYNCREF*          PrSourceTrigSyncRefStart = NULL;
    VIS72_VI_TRIGGER_SYNCREF*          PrSourceTrigSyncRefStep  = NULL;

    //misc
    VIS72_VI_TIMEOUT*                  PrTimeout            = NULL;
    VIS72_VI_VRAIL_MAX*                PrRailMax            = NULL;
    VIS72_VI_VRAIL_MIN*                PrRailMin            = NULL;
    VIS72_VI_MEASURE_I_BOOL*           PrMeasureIBool       = NULL;//vis72 internal

    // Measure
    VIS72_VI_MEASURE_CONFIG*           PrMeasureConfig      = NULL;//vis72 internal
    VIS72_VI_MEASURE_TYPE*             PrMeasureType        = NULL;
    VIS72_VI_MEASURE_VRANGE*           PrMeasureVRange      = NULL;
    VIS72_VI_MEASURE_VRANGE_ADC*       PrMeasureVRangeADC   = NULL;
    VIS72_VI_MEASURE_VRANGE_PVM*       PrMeasureVRangePVM   = NULL;
    VIS72_VI_MEASURE_IRANGE*           PrMeasureIRange      = NULL;
    VIS72_VI_MEASURE_MODE*             PrMeasureMode        = NULL;
    VIS72_VI_MEASURE_SAMPLES*          PrMeasureSamples     = NULL;
    VIS72_VI_MEASURE_DELAY*            PrMeasureDelay       = NULL;
    VIS72_VI_MEASURE_METHOD*           PrMeasureMethod      = NULL;
    VIS72_VI_MEASURE_FILTER_TYPE*      PrMeasureFilterType  = NULL;
    VIS72_VI_MEASURE_FILTER_FREQUENCY* PrMeasureFilterFreq  = NULL;
    VIS72_VI_INVALID_MEASURE_VALUE*    PrInvalidMeasureValue= NULL;
    VIS72_VI_MEASURE_CLEAR*            PrMeasureClearSamples= NULL;
    VIS72_VI_READ_MEASURE_COUNT*       PrMeasureCount       = NULL;
    VIS72_VI_READ_MEASURE_AVERAGE*     PrReadMeasureAverage = NULL;
    VIS72_VI_READ_MEASURE_SAMPLES*     PrReadMeasureSamples = NULL;
    VIS72_VI_ACCURACY*                 PrVIAccuracy         = NULL;
    VIS72_VI_MEASURE_SAMPLES_AVGCOUNT* PrMeasureAvgCount    = NULL;

    //waveform
    VIS72_VI_WAVEFORM_LOAD*             PrWaveformLoad       = NULL;
    VIS72_VI_WAVEFORM_PREPARE*          PrWaveformPrepare    = NULL;
    VIS72_VI_WAVEFORM_START*            PrWaveformStart      = NULL;
    VIS72_VI_WAVEFORM_SAMPLES*          PrWaveformSamples    = NULL;
    VIS72_VI_WAVEFORM_RANGE*            PrWaveformRange      = NULL;
    VIS72_VI_WAVEFORM_SAMPLE_RATE*      PrWaveformSampleRate = NULL;
    VIS72_VI_WAVEFORM_STOP*             PrWaveformStop       = NULL;
    VIS72_VI_WAVEFORM_START_POS*        PrWaveformStartPos   = NULL;//vis72 internal

    VIS72_VI_TRIGGER_CONNECT*           PrTriggerConnect    = NULL;
    VIS72_VI_ABUS_CONNECT_SETUP*        PrAbusConnectSetup  = NULL;
    VIS72_VI_FORCEI_SETUP*              PrIForceSetup       = NULL;

    VIS72_VI_WAIT*                      PrWait              = NULL;
    VIS72_VI_WAIT_FOR_CHARGE*           PrWaitForCharge     = NULL;
    VIS72_VI_ALARM_STATUS*              PrAlarmStatus       = NULL;


    PrNumSlaves = new VIS72_VI_PR_NUM_SLAVES ((VI_PR)0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_NORMAL | PROPERTY_THREAD), maxResourcesPerBucket);
    InternalPropertyPtrs.push_back(PrNumSlaves);
    PrForceMode = new VIS72_VI_PR_FORCE_MODE ((VI_PR)0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_NORMAL | PROPERTY_THREAD), maxResourcesPerBucket);
    InternalPropertyPtrs.push_back(PrForceMode);
    PrMeasureConfig = new VIS72_VI_MEASURE_CONFIG ((VI_PR)0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_NORMAL | PROPERTY_THREAD), maxResourcesPerBucket);
    InternalPropertyPtrs.push_back(PrMeasureConfig);
    PrMeasureVRangeADC = new VIS72_VI_MEASURE_VRANGE_ADC    ((VI_PR)0,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket);
    InternalPropertyPtrs.push_back(PrMeasureVRangeADC);
    PrMeasureVRangePVM = new VIS72_VI_MEASURE_VRANGE_PVM    ((VI_PR)0,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket);
    InternalPropertyPtrs.push_back(PrMeasureVRangePVM);
    PrWaveformStartPos = new VIS72_VI_WAVEFORM_START_POS ((VI_PR)0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket);
    InternalPropertyPtrs.push_back(PrWaveformStartPos);
    PrGateBackup = new VIS72_VI_GATE_BACKUP ((VI_PR)0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_NORMAL | PROPERTY_THREAD), maxResourcesPerBucket);
    InternalPropertyPtrs.push_back(PrGateBackup);
    PrModelForceType = new VIS72_VI_MODEL_FORCE_TYPE((VI_PR)0,             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket);
    InternalPropertyPtrs.push_back(PrModelForceType);
    PrModelMeasureIRange = new VIS72_VI_MODEL_MEASI_RANGE((VI_PR)0,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket);
    InternalPropertyPtrs.push_back(PrModelMeasureIRange);
    PrMeasureIBool = new VIS72_VI_MEASURE_I_BOOL((VI_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE));
    InternalPropertyPtrs.push_back(PrMeasureIBool);

    RegisterProperty( PrConfigV = new VIS72_VI_CONFIG_V (VI_PR_CONFIG_V, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrConfigI = new VIS72_VI_CONFIG_I (VI_PR_CONFIG_I, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrConfigMode = new VIS72_VI_CONFIG_MODE       (VI_PR_CONFIG_MODE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrConnectPath = new VIS72_VI_CONNECT_PATH (VI_PR_CONNECT_PATH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
    RegisterProperty( PrHSConnectMode = new VIS72_VI_HS_CONNECT_MODE (VI_PR_HS_CONNECT_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
    RegisterProperty( PrLSConnectMode = new VIS72_VI_LS_CONNECT_MODE (VI_PR_LS_CONNECT_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
    RegisterProperty( PrSwitchMode = new VIS72_VI_SWITCH_MODE (VI_PR_SWITCH_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));

    // Force is necessary before gate
    RegisterProperty( PrVForce =new VIS72_VI_VFORCE            (VI_PR_VFORCE,            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrMeasureIRange = new VIS72_VI_MEASURE_IRANGE    (VI_PR_MEASURE_IRANGE,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
    RegisterProperty( PrGateState = new VIS72_VI_GATE_STATE (VI_PR_GATE_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_NORMAL | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( PrMeasureTrigStatusStart = new VIS72_VI_TRIGGER_STATUS   (VI_PR_MEASURE_TRIGGER_STATUS_START,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrMeasureTrigStatusStep = new VIS72_VI_TRIGGER_STATUS   (VI_PR_MEASURE_TRIGGER_STATUS_STEP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
    RegisterProperty( PrMeasureTrigSyncRefStart = new VIS72_VI_TRIGGER_SYNCREF   (VI_PR_MEASURE_TRIGGER_SYNCREF_START,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
    RegisterProperty( PrMeasureTrigSyncRefStep = new VIS72_VI_TRIGGER_SYNCREF   (VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
    RegisterProperty( PrSourceTrigStatusStart = new VIS72_VI_TRIGGER_STATUS   (VI_PR_SOURCE_TRIGGER_STATUS_START,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrSourceTrigStatusStep = new VIS72_VI_TRIGGER_STATUS   (VI_PR_SOURCE_TRIGGER_STATUS_STEP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrSourceTrigSyncRefStart = new VIS72_VI_TRIGGER_SYNCREF   (VI_PR_SOURCE_TRIGGER_SYNCREF_START,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
    RegisterProperty( PrSourceTrigSyncRefStep = new VIS72_VI_TRIGGER_SYNCREF   (VI_PR_SOURCE_TRIGGER_SYNCREF_STEP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));

    // Force
    RegisterProperty( PrVForceRange = new VIS72_VI_VFORCE_RANGE      (VI_PR_VFORCE_RANGE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrIForce =new VIS72_VI_IFORCE            (VI_PR_IFORCE,            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
    RegisterProperty( PrIForceRange = new VIS72_VI_IFORCE_RANGE      (VI_PR_IFORCE_RANGE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
    RegisterProperty( PrForceType = new VIS72_VI_FORCE_TYPE        (VI_PR_FORCE_TYPE,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( new VIS72_VI_VCLAMP_MIN        (VI_PR_VCLAMP_MIN,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
    RegisterProperty( new VIS72_VI_VCLAMP_MAX        (VI_PR_VCLAMP_MAX,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
    RegisterProperty( PrIClampMin = new VIS72_VI_ICLAMP_MIN        (VI_PR_ICLAMP_MIN,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
    RegisterProperty( PrIClampMax = new VIS72_VI_ICLAMP_MAX        (VI_PR_ICLAMP_MAX,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));

    // Measure
    RegisterProperty( PrVIAccuracy = new VIS72_VI_ACCURACY (VI_PR_ACCURACY,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
    RegisterProperty( PrMeasureCount = new VIS72_VI_READ_MEASURE_COUNT (VI_PR_READ_MEASURE_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY  | UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD), maxResourcesPerBucket));
    RegisterProperty( PrInvalidMeasureValue = new VIS72_VI_INVALID_MEASURE_VALUE (VI_PR_INVALID_MEASURE_VALUE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrReadMeasureSamples = new VIS72_VI_READ_MEASURE_SAMPLES (VI_PR_READ_MEASURE_SAMPLES, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( PrMeasureAvgCount = new VIS72_VI_MEASURE_SAMPLES_AVGCOUNT (VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrMeasureClearSamples = new VIS72_VI_MEASURE_CLEAR     (VI_PR_MEASURE_CLEAR,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE  | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( PrMeasureType = new VIS72_VI_MEASURE_TYPE      (VI_PR_MEASURE_TYPE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrMeasureVRange = new VIS72_VI_MEASURE_VRANGE    (VI_PR_MEASURE_VRANGE,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
    RegisterProperty( PrMeasureMode = new VIS72_VI_MEASURE_MODE      (VI_PR_MEASURE_MODE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrMeasureSamples = new VIS72_VI_MEASURE_SAMPLES   (VI_PR_MEASURE_SAMPLES,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | PROPERTY_THREAD ), maxResourcesPerBucket));
    RegisterProperty( PrMeasureDelay = new VIS72_VI_MEASURE_DELAY     (VI_PR_MEASURE_DELAY,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrMeasureFilterType = new VIS72_VI_MEASURE_FILTER_TYPE (VI_PR_MEASURE_FILTER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS | PROPERTY_THREAD), maxResourcesPerBucket));
    RegisterProperty( new VIS72_VI_MEASURE_FILTER_FREQUENCY (VI_PR_MEASURE_FILTER_FREQUENCY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS | PROPERTY_THREAD ), maxResourcesPerBucket));
    RegisterProperty( PrMeasureMethod = new VIS72_VI_MEASURE_METHOD    (VI_PR_MEASURE_METHOD,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrReadMeasureAverage = new VIS72_VI_READ_MEASURE_AVERAGE (VI_PR_READ_MEASURE_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin, true));

    // Compensation
    RegisterProperty( PrCompensationVCLoad = new VIS72_VI_COMPENSATIONV_CLOAD  (VI_PR_COMPENSATIONV_CLOAD,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrCompensationVType = new VIS72_VI_COMPENSATIONV_TYPE   (VI_PR_COMPENSATIONV_TYPE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrDefaultBandwidth = new VIS72_VI_DEFAULT_BANDWIDTH (VI_PR_DEFAULT_BANDWIDTH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD ), maxResourcesPerBucket, m_pVis72Admin));

    // Waveform
    RegisterProperty( PrWaveformSamples = new VIS72_VI_WAVEFORM_SAMPLES   (VI_PR_WAVEFORM_SAMPLES,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrWaveformRange = new VIS72_VI_WAVEFORM_RANGE   (VI_PR_WAVEFORM_RANGE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY  | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
    RegisterProperty( PrWaveformSampleRate = new VIS72_VI_WAVEFORM_SAMPLE_RATE   (VI_PR_WAVEFORM_SAMPLE_RATE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( new VIS72_VI_WAVEFORM_LOOP_COUNT   (VI_PR_WAVEFORM_LOOP_COUNT,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrWaveformStop = new VIS72_VI_WAVEFORM_STOP   (VI_PR_WAVEFORM_STOP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD ), maxResourcesPerBucket, m_pVis72Admin));

    // Misc
    RegisterProperty( PrTimeout = new VIS72_VI_TIMEOUT (VI_PR_TIMEOUT,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty( PrWait = new VIS72_VI_WAIT              (VI_PR_WAIT,              (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | PROPERTY_THREAD ), maxResourcesPerBucket));
    RegisterProperty( PrWaitForCharge = new VIS72_VI_WAIT_FOR_CHARGE   (VI_PR_WAIT_FOR_CHARGE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | PROPERTY_THREAD ), maxResourcesPerBucket));
    RegisterProperty( PrAlarmStatus = new VIS72_VI_ALARM_STATUS      (VI_PR_ALARM_STATUS,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | PROPERTY_THREAD ), m_pVis72Admin));
    RegisterProperty( PrRailMax = new VIS72_VI_VRAIL_MAX (VI_PR_VRAIL_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | PROPERTY_THREAD ), maxResourcesPerBucket));
    RegisterProperty( PrRailMin = new VIS72_VI_VRAIL_MIN (VI_PR_VRAIL_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | PROPERTY_THREAD ), maxResourcesPerBucket));
    RegisterProperty( PrInitialize = new VIS72_VI_INITIALIZE           (VI_PR_INITIALIZE,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( new VIS72_VI_DUTY_CYCLE_CREDIT (VI_PR_DUTY_CYCLE_CREDIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS | PROPERTY_THREAD), maxResourcesPerBucket));

    static VI_LEVELS_INTERPRETER *pLevelsPmvix=0;
    static VIS72_VI_PT_INTR      *pPtIntrPmvix=0;
    static VI_MCL_EXECUTIVE      *pMclExecPmvix=0;
    if (HWTypePMVIx_VI != UTL_INVALID_HARDWARE_TYPE) {
        RegisterProperty (pLevelsPmvix  = new VI_LEVELS_INTERPRETER(this, HWTypePMVIx_VI));
        RegisterProperty (pPtIntrPmvix  = new VIS72_VI_PT_INTR     (this, HWTypePMVIx_VI, m_pVis72Admin));
        RegisterProperty (pMclExecPmvix = new VI_MCL_EXECUTIVE     (this, HWTypePMVIx_VI));  

        pPtIntrPmvix->setPropertiesAndCriteria(PrConnectPath, PrGateState, PrForceMode, PrNumSlaves, PrCompensationVCLoad, PrCompensationVType, PrConfigV, PrConfigI, PrForceType, PrModelForceType, PrIClampMin, PrIClampMax, PrVForceRange, PrIForceRange, PrIForce, PrVIAccuracy, PrMeasureVRange, PrMeasureVRangeADC, PrMeasureVRangePVM, PrMeasureIRange, PrModelMeasureIRange);
    }

    // Structured property (should be done after the individual because the setups depends on them)
    // Config/Setup
    RegisterProperty( PrConfigSetup = new VIS72_VI_CONFIG_SETUP      (VI_PR_CONFIG_SETUP,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( PrConnectSetup = new VIS72_VI_CONNECT_SETUP        (VI_PR_CONNECT_SETUP,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( PrTriggerConnect = new VIS72_VI_TRIGGER_CONNECT      (VI_PR_TRIGGER_CONNECT,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY| PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));
    // Do not enable threading on the ABUS properties!
    RegisterProperty( new VIS72_VI_ABUS_CONNECT_QUERY      (VI_PR_ABUS_CONNECT_QUERY,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY| 0), maxResourcesPerBucket ));
    RegisterProperty( PrAbusConnectSetup = new VIS72_VI_ABUS_CONNECT_SETUP      (VI_PR_ABUS_CONNECT_SETUP,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | 0), maxResourcesPerBucket, m_pVis72Admin));

    // Force
    RegisterProperty( PrVForceSetup = new VIS72_VI_FORCEV_SETUP         (VI_PR_FORCEV_SETUP,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( PrIForceSetup = new VIS72_VI_FORCEI_SETUP         (VI_PR_FORCEI_SETUP,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));

    // Measure
    RegisterProperty( PrMeasureSetup = new VIS72_VI_MEASURE_SETUP        (VI_PR_MEASURE_SETUP,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( PrMeasureInitialize = new VIS72_VI_MEASURE_INITIALIZE   (VI_PR_MEASURE_INITIALIZE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));

    // Compensation
    RegisterProperty( PrBandwidthVSetup = new VIS72_VI_BANDWIDTHV_SETUP     (VI_PR_BANDWIDTHV_SETUP,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));

    // Waveform
    RegisterProperty( PrWaveformLoad = new VIS72_VI_WAVEFORM_LOAD     (VI_PR_WAVEFORM_LOAD,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( PrWaveformPrepare = new VIS72_VI_WAVEFORM_PREPARE     (VI_PR_WAVEFORM_PREPARE,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( PrWaveformStart = new VIS72_VI_WAVEFORM_START     (VI_PR_WAVEFORM_START,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( new VIS72_VI_WAVEFORM_DELETE     (VI_PR_WAVEFORM_DELETE,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD), maxResourcesPerBucket, m_pVis72Admin));
    RegisterProperty( new VIS72_VI_WAVEFORM_SETUP_READ     (VI_PR_WAVEFORM_SETUP_READ,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD ), maxResourcesPerBucket));

    // Misc
    RegisterProperty( new VIS72_VI_RAILSV_SETUP      (VI_PR_RAILSV_SETUP,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD), maxResourcesPerBucket));

    // CFM : Connect, Force, Measure
    RegisterProperty (PrCFM = new VIS72_VI_CFM(VI_PR_CFM, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS), m_pVis72Admin));

    // Assign the related classes
    PrWaveformLoad->setPropertiesAndCriteria(PrForceMode, PrNumSlaves, PrForceType, PrMeasureType, PrVForceRange, PrIForceRange);
    PrWaveformPrepare->setProperties(PrForceType, PrVForceRange, PrIForceRange, PrNumSlaves, PrHSConnectMode, PrWaveformSampleRate, PrWaveformStartPos);
    PrWaveformStart->setProperties(PrSourceTrigStatusStart, PrSourceTrigStatusStep, PrWaveformSampleRate, PrWaveformStartPos);
    PrWaveformRange->setProperties(PrForceType, PrNumSlaves);
    PrWaveformStop->setProperties(PrVForce);
    
    PrWait->setProperties(PrTimeout);
    PrAlarmStatus->setProperties(PrForceType, PrConnectPath, PrGateState);
    PrVIAccuracy->setProperties(PrMeasureVRange, PrMeasureVRangePVM, PrMeasureVRangeADC);

    PrInitialize->setProperties(this, PrNumSlaves, PrForceMode, PrConnectSetup, PrGateState, PrTriggerConnect, PrModelForceType, PrModelMeasureIRange, PrLSConnectMode, PrConfigMode, PrRailMax, PrRailMin, PrSwitchMode, PrCompensationVType, PrCompensationVCLoad, PrMeasureFilterType, PrInvalidMeasureValue, PrVForce, PrVForceRange, PrForceType, PrMeasureIRange, PrIForce, PrIForceRange, PrMeasureConfig, PrIClampMin, PrIClampMax, PrMeasureSamples, PrMeasureAvgCount, PrMeasureDelay, PrVIAccuracy, PrMeasureType, PrMeasureVRange, PrMeasureVRangePVM, PrMeasureVRangeADC);
    PrMeasureSetup->setProperties(PrForceType, PrForceMode, PrMeasureIRange, PrNumSlaves, PrVIAccuracy, PrIForceRange, PrVForceRange, PrMeasureSamples, PrMeasureDelay, PrMeasureAvgCount, PrMeasureTrigStatusStart, PrMeasureTrigStatusStep, PrMeasureVRange, PrMeasureConfig, PrMeasureMode, PrMeasureVRangePVM, PrMeasureVRangeADC, PrMeasureType, PrMeasureCount, PrVForce, PrMeasureIBool, PrIClampMin, PrIClampMax, PrCompensationVCLoad, PrCompensationVType, PrGateState, PrConnectPath, PrHSConnectMode);
    PrMeasureInitialize->setProperties(PrForceMode, PrNumSlaves, PrForceType, PrMeasureIRange, PrInvalidMeasureValue, PrMeasureSamples, PrMeasureAvgCount, PrMeasureDelay, PrMeasureVRange, PrMeasureVRangePVM, PrMeasureVRangeADC, PrMeasureIBool, PrCompensationVType, PrCompensationVCLoad);
    PrMeasureClearSamples->setProperties(PrMeasureCount, PrNumSlaves, PrMeasureIBool);
    PrMeasureVRange->setProperties(PrMeasureVRangeADC, PrMeasureVRangePVM, PrVIAccuracy);
    PrMeasureIRange->setProperties(PrForceType, PrNumSlaves);
    PrReadMeasureAverage->setProperties(PrMeasureCount, PrNumSlaves, PrForceMode, PrMeasureIRange, PrMeasureConfig, PrInvalidMeasureValue, PrMeasureIBool);
    PrReadMeasureSamples->setProperties(PrMeasureCount, PrMeasureSamples, PrNumSlaves, PrForceMode, PrMeasureIRange, PrMeasureConfig, PrInvalidMeasureValue, PrMeasureIBool);
    PrIClampMin->setProperties(PrNumSlaves);
    PrIClampMax->setProperties(PrNumSlaves);
    PrBandwidthVSetup->setPropertiesAndCriteria(PrForceMode, PrNumSlaves, PrCompensationVType, PrCompensationVCLoad);
    PrDefaultBandwidth->setPropertiesAndCriteria(PrForceMode, PrNumSlaves, PrCompensationVType, PrCompensationVCLoad);
    PrConnectSetup->setPropertiesAndCriteria(PrConnectPath, PrHSConnectMode, PrLSConnectMode, PrGateState, PrForceMode, PrGateBackup, PrNumSlaves, PrCompensationVCLoad, PrCompensationVType, PrMeasureIRange, PrVForce);
    PrTriggerConnect->setPropertiesAndCriteria(PrSourceTrigStatusStart, PrSourceTrigStatusStep, PrMeasureTrigStatusStart, PrMeasureTrigStatusStep, PrNumSlaves, PrMeasureTrigSyncRefStart, PrMeasureTrigSyncRefStep, PrSourceTrigSyncRefStart, PrSourceTrigSyncRefStep);
    PrAbusConnectSetup->setProperties(PrForceMode, PrGateState, PrHSConnectMode, PrConnectPath);
    PrGateState->setPropertiesAndCriteria(PrForceMode, PrNumSlaves, PrVForce, PrHSConnectMode, PrConnectPath, PrMeasureIRange, PrCompensationVCLoad, PrCompensationVType);
    PrIForceSetup->setPropertiesAndCriteria(PrForceType, PrGateState, PrConnectPath, PrHSConnectMode, PrForceMode, PrNumSlaves, PrMeasureIRange, PrIForce, PrIForceRange);
    PrIForce->setProperties(PrNumSlaves);
    PrIForceRange->setProperties(PrNumSlaves);
    PrConfigSetup->setProperties(PrConnectPath, PrGateState, PrForceMode, PrForceType, PrNumSlaves, PrConfigV, PrConfigI, PrCompensationVCLoad, PrCompensationVType, PrIClampMin, PrIClampMax, PrMeasureIRange, PrIForceRange, PrIForce, PrVForce, PrVForceRange, PrVIAccuracy, PrMeasureVRange, PrMeasureVRangeADC, PrMeasureVRangePVM);
    PrVForceSetup->setProperties(PrForceType, PrVForce, PrVForceRange, PrIClampMin, PrIClampMax, PrGateState, PrConnectPath, PrHSConnectMode, PrForceMode, PrNumSlaves, PrCompensationVCLoad, PrCompensationVType, PrMeasureIRange);
    PrCFM->setProperties(PrForceType, PrVForce, PrVForceRange, PrIClampMin, PrIClampMax, PrGateState, PrConnectPath, PrHSConnectMode, PrForceMode, PrNumSlaves, PrCompensationVCLoad, PrCompensationVType, PrMeasureIRange, PrIForce, PrIForceRange, PrGateBackup, PrLSConnectMode, PrVIAccuracy, PrMeasureVRange, PrMeasureConfig, PrMeasureMode, PrMeasureSamples, PrMeasureDelay, PrMeasureAvgCount, PrMeasureTrigStatusStart, PrMeasureTrigStatusStep, PrVForceSetup, PrIForceSetup, PrConnectSetup, PrMeasureSetup, PrMeasureType, PrMeasureCount, PrMeasureVRangeADC, PrMeasureVRangePVM, PrMeasureClearSamples);

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // register the GDT instrument for the hardware type
    static VIS72_VI_GDT_Instrument *pGdtPmvix=0;
    if (HWTypePMVIx_VI != UTL_INVALID_HARDWARE_TYPE)
    {
        RegisterGDTInstrument( pGdtPmvix = new VIS72_VI_GDT_Instrument( HWTypePMVIx_VI ) );
        pGdtPmvix->setProperties(PrMeasureType);
    }

    VIS72_VI_SUPPORT::CreatePowerOverload(HWTypePMVIx_VI, PrForceMode);
}

void VIS72_VI_DRIVER::ProcessEvent(const UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP: {
            m_pVis72Admin->Wave()->ClearWaveformTable();
            // Write properties to default
            for (int idx = GetPropertiesNum(); --idx >= 0;)
            {
                if (GetProperty(idx) != 0)
                {
                    GetProperty(idx)->InitializeCache();
                }
            }
            //Reset internal properties
            for (std::vector<UTL_PROPERTY*>::iterator it = InternalPropertyPtrs.begin(); it != InternalPropertyPtrs.end(); it++)
            {
                (*it)->InitializeCache();
            }
            //Initialize Hardware
            LTXC::Core::Resource rsrc = GetPMVIXResources();
            VIS72_VI_SUPPORT::HwInitialize(rsrc);
            break;
        }
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        {
            //Initialize Hardware
            LTXC::Core::Resource rsrc = GetPMVIXResources();
            VIS72_VI_SUPPORT::HwInitialize(rsrc);
            break;
        }
        case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
        {
            //Check if Channels are turned of 
            LTXC::Core::Resource rsrc = GetPMVIXResources();
            LTXC::Core::HWContext hwc;

            for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
            {
                // Push resource into the context for access. 
                LTXC::Core::HWContext::ResourcePusher pushit(hwc, *segItr); 
                LTXC::Core::Register &reg(hwc.getRegister()); 
                reg.setResource(*segItr); // Assure HWC references our instrument. 
                LTXC::Core::RegisterBus &regBus((*segItr).getRegisterBus()); 

                // a work around a bug in simulator, check for simMode
                if (!hwc.isSimMode())
                {
                    LTXC::Core::HwStatus::ItemPtr pcl_alarm_ptr(regBus.getStatusItem("HAWK_PCL_ALARM").get()); 
                    
                    if (pcl_alarm_ptr->isSet())
                    {
                        // need to clear any alarm
                        reg.write(PCL_STATUS, PCL_STATUS_ALM      | PCL_STATUS_ALM_WE      |
                                              PCL_STATUS_PCL_OVLD | PCL_STATUS_PCL_OVLD_WE |
                                              PCL_STATUS_TSD_HI   | PCL_STATUS_TSD_HI_WE   |
                                              PCL_STATUS_TSD_LO   | PCL_STATUS_TSD_LO_WE   );
                    }

                    LTXC::Core::HwStatus::ItemPtr main_error_ptr(regBus.getStatusItem("HAWK_MAIN_ERROR").get()); 
                    if (main_error_ptr->isSet())
                    {
                        // need to clear any alarm
                        reg.write(MEASURE_EVENTS_CONFIG, MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE |
                                                         MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE |
                                                         MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE);
                        reg.write(FPGA_STATUS, FPGA_STATUS_EVNT_OVLD_WE);
                    }
                    
                    // clear event skipped counter
                    reg.write(EVENTS_SKIPPED, 0x0);
                }
            }
            break;
        }
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
        {
            LTXC::Core::Resource rsrc = GetPMVIXResources();
            if (VIS72_VI_SUPPORT::isPowerOverload(rsrc))
            {
                std::map<int,unsigned int> resultsFPGAStatus;
                std::map<int,unsigned int> resultsCalcPwr;
                std::map<int,unsigned int> resultsPwrLimit;
                
                VIS72_VI_SUPPORT::ReadDMA(rsrc, FPGA_STATUS, resultsFPGAStatus);
                VIS72_VI_SUPPORT::ReadDMA(rsrc, TOTAL_CALCULATED_POWER, resultsCalcPwr);
                VIS72_VI_SUPPORT::ReadDMA(rsrc, PWR_LIMIT, resultsPwrLimit);
                
                for(LTXC::Core::SlotRsrcIter slotiter(rsrc); !slotiter.atEnd(); ++slotiter)
                {
                    int index(slotiter.getFirstResourceItem().getRsrcNum());
                    int slot = (slotiter.getSlotId());
                    IntS FpgaStatus(resultsFPGAStatus[index]);
                    IntS CalcPwr(resultsCalcPwr[index]);
                    IntS PwrLimit(resultsPwrLimit[index]);
                    if (FPGA_STATUS_PWR_OVLD_LATCHED == (FpgaStatus & FPGA_STATUS_PWR_OVLD_LATCHED))
                    {
                        if (CalcPwr > PwrLimit)
                        {
                            /* Power overload is still active. Try to lower the calculated power
                             * by disconnecting all pins which are connected on this slot
                             */
                            UTL::PinML pinML;
                            for(LTXC::Core::RsrcItemIter rsrciter(rsrc); !rsrciter.atEnd(); ++rsrciter)
                            {
                                int instance(VIS72_VI_SUPPORT::GetInstanceFromRsrcIter(rsrciter));
                                VI_CONNECT_PATH path(PrConnectPath->GetCache(instance));
                                if (VI_TO_DUT == path)
                                {
                                    // add pin to pinML if channels is connected currently
                                    int pgId(VIS72_VI_SUPPORT::GetPgIdFromRsrcIter(rsrciter)); 
                                    pinML += UTL_GetPinMLFromPgid(pgId);
                                }
                            }
                            utl_IPinML pins(UTL_GetInternalPinML(pinML));
                            VIConnectPathM1D pathM1D (pins.GetNumPins(), VI_DISCONNECTED);
                            VIConnectModeM1D modeM1D (pins.GetNumPins(), VI_MODE_LOCAL);
                            // Disconnect pins
                            PrConnectSetup->Write(pins, UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));
                            
                            // reset the power overload latched flag over all board, so be sure both segments
                            // are reseted.
                            LTXC::Core::Resource rsrc= GetPMVIXResources();
                            VIS72_VI_SUPPORT::RegWrite(rsrc, FPGA_STATUS, FPGA_STATUS_PWR_OVLD_LATCHED_WE);

                            std::ostringstream messageStream;
                            messageStream << VIS72_VI_SUPPORT::GetHardwareTypeName(VIS72_VI_DRIVER::GetPMVIHWAttrFilter()) << ": ";
                            messageStream << "Power overload during : sequencer. Maximum power exceeded. (" << pinML.GetText() << ", Slot/*" << slot << "*/ disconnected now.)" << std::endl;
                            const std::string tmpString = messageStream.str();
                            const char* cstr = tmpString.c_str();

                            // Overload is still active
                            UTL_ReportError(
                                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                cstr,
                                UTL_VOID,
                                NO_SITES,
                                "Calculated power (W)", (CalcPwr/10.0) - VIS72::VI::PWR_CONSUMPTION_INIT, 
                                "Maximal power (W)", (PwrLimit/10.0) - VIS72::VI::PWR_CONSUMPTION_INIT,
                                __FILE__,
                                __LINE__);
                        }
                        else
                        {
                            // reset the power overload latched flag over all board, so be sure both segments
                            // are reseted.
                            LTXC::Core::Resource rsrc=GetPMVIXResources();
                            VIS72_VI_SUPPORT::RegWrite(rsrc, FPGA_STATUS, FPGA_STATUS_PWR_OVLD_LATCHED_WE);

                            // Overload is already gone
                            std::stringstream s;
                            s << VIS72_VI_SUPPORT::GetHardwareTypeName(VIS72_VI_DRIVER::GetPMVIHWAttrFilter()) << ": Power overload has occurred during sequencer. (Currently no overload.) Slot/*" << slot << "*/";
                            UTL_ReportError(
                                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                s.str().c_str(),
                                NO_SITES,
                                UTL_VOID,
                                __FILE__,
                                __LINE__);
                            
                        }
                    }
                }
            }
            break;
        }
        case UTL_DRIVER_EVENT_POST_INITIALIZE:
        {
            UTL_DRIVER* tmu_driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(VIS72::TMU_LB::PHYSICAL_DRIVERNAME_PMVIx);
            if(NULL != tmu_driver)
            {
                try
                {
                    PrVis72TmuMeasureMode = 
                        dynamic_cast<UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>*>(tmu_driver->GetProperty(TMU_PR_MEASURE_MODE));
                }
                catch(std::exception &e)
                {
                    std::stringstream s;
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(VIS72_VI_DRIVER::GetPMVIHWAttrFilter()) << ": " << e.what();
                    UTL_ReportError(
                        UTL_ERR_INTERNAL,
                        s.str().c_str(),
                        UTL_VOID,
                        NO_SITES,
                        UTL_VOID,
                        __FILE__,
                        __LINE__);                
                }
            }
            
            if(     (NULL == tmu_driver)              ||
                    (NULL == PrVis72TmuMeasureMode))
            {
                // Error, failed to get a pointer to the VI driver!
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(VIS72_VI_DRIVER::GetPMVIHWAttrFilter()) << ": Failed to get the PMVI tmu driver properties";
                UTL_ReportError(
                    UTL_ERR_INTERNAL,
                    s.str().c_str(),
                    UTL_VOID,
                    NO_SITES,
                    UTL_VOID,
                    __FILE__,
                    __LINE__);
            }
    
            // These properies have criteria that depend on the TMU property so init them after the pointer to the TMU property is set
            PrInitialize->setProperties(PrVis72TmuMeasureMode);
            PrMeasureSetup->setPropertiesAndCriteria(PrVis72TmuMeasureMode);
            PrMeasureInitialize->setPropertiesAndCriteria(PrVis72TmuMeasureMode);
            PrConfigSetup->setPropertiesAndCriteria(PrVis72TmuMeasureMode);
            PrVForceSetup->setPropertiesAndCriteria(PrVis72TmuMeasureMode);
            PrCFM->setPropertiesAndCriteria(PrVis72TmuMeasureMode);
            
            break;
        }
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
        case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
        case UTL_DRIVER_MESSAGE_SYNCBUS_FREE:
        default:
            break;
    }
}

void VIS72_VI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    // BoardIDs is defined in the driver base class.
    if (HWTypePMVIx_VI != UTL_INVALID_HARDWARE_TYPE)
        UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, VIS72::BOARD_NAME_PMVIx);
}

VIS72_VI_MEASURE_DELAY::VIS72_VI_MEASURE_DELAY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags , maxChannels, VIS72_VI_SUPPORT::MEAS_DELAY_DPS(1))
{
}

void VIS72_VI_MEASURE_DELAY::GetConstraints (double& _min, double& _max) const
{
    _min = VIS72_VI_SUPPORT::MEAS_DELAY_DPS(1);
    _max = VIS72::VI::MAX_MEAS_DELAY;
}

// This is declared as extern "C" , because the driver manager searches for
// this function by symbol name.
extern "C" UTL_DRIVER* get_pmvix_vi_driver_instance()
{
    if ( VIS72_VIDriver == NULL )
    {
        VIS72_VIDriver = new VIS72_VI_DRIVER();
    }

    return VIS72_VIDriver;
}

