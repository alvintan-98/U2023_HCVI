/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#include <cmath>
#include <math.h>
#include <sys/time.h>
#include <iomanip>
#include <vector>

#include "testerbus/manager/TesterBusIf.h"
#include "vis72_tmu_lb.h"
#include "include/target_name.h"
#include "PHX_VIS72.h"
#include "vis72_tmu_lb_gdt.h"

#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_range.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_misc.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_levels.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_cmp.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_connect.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_trigger.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_startstop.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_measure.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_start.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_samples.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_readsamples.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_readavg.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_readstatus.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_readresolution.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_readfreqcnt.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_readgatetime.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_measure_setup.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_measure_cnt_setup.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_init.h"

// Enable threading use UTL_PROPERTY_THREAD_SAFE
// Disable threading use 0
#define PROPERTY_THREAD 0

namespace
{
    std::vector<UTL_PROPERTY*>          InternalPropertyPtrs;

    UTL_DRIVER*                         TheDriverInstance           = NULL;
    UTL_DELAY_MANAGER*                  TheDelayManager             = UTL_DELAY_MANAGER::GetDelayManager();

    VIS72_TMU_PR_INITIALIZE*            PrVis72TmuInitialize            = NULL;
    VIS72_TMU_PR_ILEVELS_SETUP*         PrVis72TmuILevelSetup           = NULL;
    VIS72_TMU_PR_RANGE_IMAX*            PrVis72TmuRangeIMax             = NULL;
    VIS72_TMU_PR_RANGE_IMIN*            PrVis72TmuRangeIMin             = NULL;
    VIS72_TMU_PR_START*                 PrVis72TmuStart                 = NULL;
}


using namespace VIS72;
using namespace VIS72_TMU_LB;

// VIS72_TMU_LB_DRIVER class
// driver name is the unique driver directory name
VIS72_TMU_LB_DRIVER::VIS72_TMU_LB_DRIVER() :
  UTL_DRIVER(VIS72::TMU_LB::PHYSICAL_DRIVERNAME_PMVIx, VIS72::TMU_LB::GENERIC_DRIVERNAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // At this point, the resource for PMVIx hardware types are not created yet since this function
    // is called before calling the config createSpecialGroups(). Since we cannot check if one or both types exist,
    // need to register both but the function Initialize() will check and set hwTypePMVIx to 
    // invalid hardware type appropriately.
    hwTypePMVIx = RegisterHardwareType(VIS72::TMU_LB::HARDWARE_TYPENAME_PMVIx);
    // Set Hardware Type for mapping TypeName in vis72_tmu_lb_pr_misc.cpp
    VIS72_TMU_SUPPORT::ReportHardwareType(hwTypePMVIx, VIS72::TMU_LB::HARDWARE_TYPENAME_PMVIx);
}



////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// VIS72_TMU_LB_DRIVER
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int VIS72_TMU_LB_DRIVER::hwTypePMVIx = UTL_INVALID_HARDWARE_TYPE;

void VIS72_TMU_LB_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    // Connect
    VIS72_TMU_PR_RANGE_VMAX*            PrVis72TmuRangeVMax             = NULL;
    VIS72_TMU_PR_RANGE_VMIN*            PrVis72TmuRangeVMin             = NULL;
    VIS72_TMU_PR_LEVEL_STATE*           PrVis72TmuLevelState            = NULL;
    VIS72_TMU_PR_SYNCREF_LINE_INTRNL*   PrVis72TmuSyncRefLineInternal   = NULL;

    // Levels
    VIS72_TMU_PR_VOH*                   PrVis72TmuVoh                   = NULL;
    VIS72_TMU_PR_VOH_HYST*              PrVis72TmuVohHyst               = NULL;
    VIS72_TMU_PR_VOL*                   PrVis72TmuVol                   = NULL;
    VIS72_TMU_PR_VOL_HYST*              PrVis72TmuVolHyst               = NULL;
    VIS72_TMU_PR_IOH*                   PrVis72TmuIoh                   = NULL;
    VIS72_TMU_PR_IOH_HYST*              PrVis72TmuIohHyst               = NULL;
    VIS72_TMU_PR_IOL*                   PrVis72TmuIol                   = NULL;
    VIS72_TMU_PR_IOL_HYST*              PrVis72TmuIolHyst               = NULL;
    VIS72_TMU_PR_TEST_STATE*            PrVis72TmuTestState             = NULL;
    VIS72_TMU_PR_VLEVELS_SETUP*         PrVis72TmuVLevelSetup           = NULL;

    // Triggers
    VIS72_TMU_PR_TRIGGER_TYPE*          PrVis72TmuTriggerType           = NULL;
    VIS72_TMU_PR_TRIGGER_EDGE*          PrVis72TmuTriggerEdge           = NULL;
    VIS72_TMU_PR_TRIGGER_SYNC*          PrVis72TmuTriggerSync           = NULL;
    VIS72_TMU_PR_TRIGGER_TIME_DELAY*    PrVis72TmuTriggerTimeDelay      = NULL;
    VIS72_TMU_PR_TRIGGER_EVENT_DELAY*   PrVis72TmuTriggerEventDelay     = NULL;

    //  Measure
    VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid        = NULL;
    VIS72_TMU_PR_MEASURE_TYPE*          PrVis72TmuMeasureType           = NULL;
    VIS72_TMU_PR_DIGITIZE_MODE*         PrVis72TmuDigitizeMode          = NULL;
    VIS72_TMU_PR_MEASURE_MODE*          PrVis72TmuMeasureMode           = NULL;
    VIS72_TMU_PR_SAMPLES*               PrVis72TmuSamples               = NULL;
    VIS72_TMU_PR_HARDWARE_SAMPLES*      PrVis72TmuHardwareSamples       = NULL;
    VIS72_TMU_PR_HARDWARE_TSU_LB_MODE*  PrVis72TmuHardwareTSUMode       = NULL;
    VIS72_TMU_PR_HARDWARE_REC_MODE*     PrVis72TmuHardwareRecMode       = NULL;
    VIS72_TMU_PR_START_COMPARATOR*      PrVis72TmuStartComparator       = NULL;
    VIS72_TMU_PR_STOP_COMPARATOR*       PrVis72TmuStopComparator        = NULL;
    VIS72_TMU_PR_START_EDGE*            PrVis72TmuStartEdge             = NULL;
    VIS72_TMU_PR_STOP_EDGE*             PrVis72TmuStopEdge              = NULL;
    VIS72_TMU_PR_MEASURE_TRIGGER_MODE*  PrVis72TmuMeasureTriggerMode    = NULL;
    VIS72_TMU_PR_DIGITAL_FREQ_COUNT*    PrVis72TmuPulseCount            = NULL;
    VIS72_TMU_PR_READ_GATE_TIME*        PrVis72TmuGateTime              = NULL;
    VIS72_TMU_PR_READ_RESOLUTION*       PrVis72TmuResolution            = NULL;
    
    //  Miscellaneous
    VIS72_TMU_PR_TIMEOUT*               PrVis72TmuTimeout               = NULL;
    VIS72_TMU_PR_MUX_MODE*              PrVis72TmuMuxMode               = NULL;
    VIS72_TMU_PR_TIMEOUT_BOOL*          PrVis72TmuTimeOutBool           = NULL;
    
    VIS72_TMU_PR_MEASUREDELAY_REF_PGID* PrVis72TmuMeasureDelayRefPgid   = NULL;
    VIS72_TMU_PR_MEASUREDELAY_REFPIN*   PrVis72TmuMeasureDelayRefPin    = NULL;

    // Others
    VIS72_TMU_PR_TEST_CMP_SETUP*        PrVis72TmuTestCmpSetup          = NULL;  
    VIS72_TMU_PR_MEASURE_COUNT_SETUP*   PrVis72TmuMeasureCountSetup     = NULL; 
    VIS72_TMU_PR_MEASURE_SETUP*         PrVis72TmuMeasureSetup          = NULL; 
    VIS72_TMU_PR_READ_AVERAGE*          PrVis72TmuReadAverage           = NULL; 
    VIS72_TMU_PR_READ_SAMPLES*          PrVis72TmuReadSamples           = NULL; 
    VIS72_TMU_PR_READ_STATUS*           PrVis72TmuReadStatus            = NULL; 
    VIS72_TMU_PR_TRIGGER_DELAY_SETUP*   PrVis72TmuTriggerDelaySetup     = NULL; 
    VIS72_TMU_PR_TRIGGER_SETUP*         PrVis72TmuTriggerSetup          = NULL; 

    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    if (testerType.empty())
    {
        //return; // no tester type found (when no user_config)
        testerType = "PHX"; // TODO getSystemConfiguratorName() does not work with all unit tests
    }

    int maxChannels(0);
    if (!testerType.compare("PHX")) // PHX tester
    {
        maxChannels = MAX_CHANNELS_PER_IMA_PHX;
    }
    else                    // this idriver does not support this tester type
    {
        return;
    }

    // PMVIx board
    LTXC::Core::Resource pmvixRsrc(VIS72::VI::HARDWARE_TYPENAME_PMVIx);
    if (!pmvixRsrc.any()) {
        // since no resource created for this PMVIx hardware type, set it to invalid
        hwTypePMVIx = UTL_INVALID_HARDWARE_TYPE;
    }

    // ------- levels ------------------------------------------------------------------------
    RegisterProperty( PrVis72TmuVoh =
            new VIS72_TMU_PR_VOH(
                TMU_PR_VOH,
                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                maxChannels
            )
        );

    RegisterProperty( PrVis72TmuVol =
            new VIS72_TMU_PR_VOL(
                TMU_PR_VOL,
                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                maxChannels
            )
        );

    RegisterProperty( PrVis72TmuRangeVMin =
        new VIS72_TMU_PR_RANGE_VMIN(
            TMU_PR_RANGE_VMIN,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | PROPERTY_THREAD),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuRangeIMax =
        new VIS72_TMU_PR_RANGE_IMAX(
            TMU_PR_RANGE_IMAX,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS | PROPERTY_THREAD),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuRangeIMin =
        new VIS72_TMU_PR_RANGE_IMIN(
            TMU_PR_RANGE_IMIN,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS | PROPERTY_THREAD),
            maxChannels
        )
    );

    PrVis72TmuLevelState =
            new VIS72_TMU_PR_LEVEL_STATE(
            (TMU_PR)0,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE),
            maxChannels
        );
    InternalPropertyPtrs.push_back(PrVis72TmuLevelState);

    RegisterProperty( PrVis72TmuGateTime =
        new VIS72_TMU_PR_READ_GATE_TIME(
            TMU_READ_GATE_TIME,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | PROPERTY_THREAD),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuMeasureMode =
        new VIS72_TMU_PR_MEASURE_MODE(
            TMU_PR_MEASURE_MODE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_NORMAL | PROPERTY_THREAD),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuIoh =
        new VIS72_TMU_PR_IOH(
            TMU_PR_IOH,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuIol =
        new VIS72_TMU_PR_IOL(
            TMU_PR_IOL,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );


    RegisterProperty( PrVis72TmuTriggerTimeDelay =
        new VIS72_TMU_PR_TRIGGER_TIME_DELAY(
            TMU_PR_TRIGGER_TIME_DELAY,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );


    PrVis72TmuSyncRefLineInternal =
            new VIS72_TMU_PR_SYNCREF_LINE_INTRNL(
            (TMU_PR)0,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
            maxChannels
        );
    InternalPropertyPtrs.push_back(PrVis72TmuSyncRefLineInternal);


    RegisterProperty( PrVis72TmuSamples =
        new VIS72_TMU_PR_SAMPLES(
            TMU_PR_SAMPLES,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
            maxChannels
        )
    );
    
    PrVis72TmuHardwareSamples =
        new VIS72_TMU_PR_HARDWARE_SAMPLES(
            (TMU_PR)0,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
            maxChannels
        );
    InternalPropertyPtrs.push_back(PrVis72TmuHardwareSamples);
    
    PrVis72TmuHardwareTSUMode =
        new VIS72_TMU_PR_HARDWARE_TSU_LB_MODE(
            (TMU_PR)0,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
            maxChannels
        );
    InternalPropertyPtrs.push_back(PrVis72TmuHardwareTSUMode);
    
    PrVis72TmuHardwareRecMode =
        new VIS72_TMU_PR_HARDWARE_REC_MODE(
            (TMU_PR)0,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
            maxChannels
        );
    InternalPropertyPtrs.push_back(PrVis72TmuHardwareRecMode);
    
    PrVis72TmuMeasureDelayRefPgid =
        new VIS72_TMU_PR_MEASUREDELAY_REF_PGID(
            (TMU_PR)0,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
            maxChannels
        );
    InternalPropertyPtrs.push_back(PrVis72TmuMeasureDelayRefPgid);

    PrVis72TmuMeasureDelayRefPin =
        new VIS72_TMU_PR_MEASUREDELAY_REFPIN(
            (TMU_PR)0,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
            maxChannels
        );
    InternalPropertyPtrs.push_back(PrVis72TmuMeasureDelayRefPin);
        
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Misc

    RegisterProperty(
        PrVis72TmuInitialize = new VIS72_TMU_PR_INITIALIZE(
            TMU_PR_INITIALIZE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)
        )
    );

    RegisterProperty( PrVis72TmuTimeout =
        new VIS72_TMU_PR_TIMEOUT(
            TMU_PR_TIMEOUT,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)
        )
    );

    RegisterProperty( PrVis72TmuMuxMode =
        new VIS72_TMU_PR_MUX_MODE(
            TMU_PR_MUX_MODE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Connect

    RegisterProperty(
        new VIS72_TMU_PR_CONNECT_PATH(
            TMU_PR_CONNECT_PATH,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuRangeVMax =
        new VIS72_TMU_PR_RANGE_VMAX(
            TMU_PR_RANGE_VMAX,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | PROPERTY_THREAD),
            maxChannels
        )
    );



    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Levels
    RegisterProperty( PrVis72TmuVohHyst =
        new VIS72_TMU_PR_VOH_HYST(
            TMU_PR_VOH_HYST,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );



    RegisterProperty( PrVis72TmuVolHyst =
        new VIS72_TMU_PR_VOL_HYST(
            TMU_PR_VOL_HYST,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );



    RegisterProperty( PrVis72TmuIohHyst =
        new VIS72_TMU_PR_IOH_HYST(
            TMU_PR_IOH_HYST,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );



    RegisterProperty( PrVis72TmuIolHyst =
        new VIS72_TMU_PR_IOL_HYST(
            TMU_PR_IOL_HYST,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuTestState =
        new VIS72_TMU_PR_TEST_STATE(
            TMU_PR_TEST_STATE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty(
        new VIS72_TMU_PR_CMP_VSTATE(
            TMU_PR_CMP_VSTATE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | PROPERTY_THREAD),
            maxChannels
        )
    );

    RegisterProperty(
        new VIS72_TMU_PR_CMP_ISTATE(
        TMU_PR_CMP_ISTATE,
        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | PROPERTY_THREAD),
        maxChannels
        )
    );


    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Triggers

    RegisterProperty( PrVis72TmuTriggerType =
        new VIS72_TMU_PR_TRIGGER_TYPE(
            TMU_PR_TRIGGER_TYPE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuTriggerEdge =
        new VIS72_TMU_PR_TRIGGER_EDGE(
            TMU_PR_TRIGGER_EDGE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuTriggerSync =
        new VIS72_TMU_PR_TRIGGER_SYNC(
            TMU_PR_TRIGGER_SYNC,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );


    RegisterProperty( PrVis72TmuTriggerEventDelay =
        new VIS72_TMU_PR_TRIGGER_EVENT_DELAY(
            TMU_PR_TRIGGER_EVENT_DELAY,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Measure

    RegisterProperty( PrVis72TmuMeasureInvalid =
        new VIS72_TMU_PR_INVALID_MEASURE_VALUE(
            TMU_PR_INVALID_MEASURE_VALUE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuDigitizeMode =
        new VIS72_TMU_PR_DIGITIZE_MODE(
            TMU_PR_DIGITIZE_MODE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuMeasureType =
        new VIS72_TMU_PR_MEASURE_TYPE(
            TMU_PR_MEASURE_TYPE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );


    RegisterProperty( PrVis72TmuStartComparator =
        new VIS72_TMU_PR_START_COMPARATOR(
            TMU_PR_START_COMPARATOR,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuStopComparator =
        new VIS72_TMU_PR_STOP_COMPARATOR(
            TMU_PR_STOP_COMPARATOR,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuStartEdge =
        new VIS72_TMU_PR_START_EDGE(
            TMU_PR_START_EDGE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuStopEdge =
        new VIS72_TMU_PR_STOP_EDGE(
            TMU_PR_STOP_EDGE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty( PrVis72TmuMeasureTriggerMode =
        new VIS72_TMU_PR_MEASURE_TRIGGER_MODE(
            TMU_PR_MEASURE_TRIGGER_MODE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
            maxChannels
        )
    );

    RegisterProperty(
        PrVis72TmuStart = new VIS72_TMU_PR_START(
            TMU_PR_START,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD)
        )
    );


    RegisterProperty(
        PrVis72TmuReadSamples = new VIS72_TMU_PR_READ_SAMPLES(
            TMU_PR_READ_SAMPLES,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD)
        )
    );

    RegisterProperty(
        PrVis72TmuReadAverage = new VIS72_TMU_PR_READ_AVERAGE(
            TMU_PR_READ_AVERAGE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD),
            maxChannels
        )
    );

    RegisterProperty(
        PrVis72TmuReadStatus = new VIS72_TMU_PR_READ_STATUS(
            TMU_PR_READ_STATUS,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD),
            maxChannels
        )
    );


    RegisterProperty(
        PrVis72TmuTimeOutBool = new VIS72_TMU_PR_TIMEOUT_BOOL(
            TMU_PR_TIMEOUT_BOOL,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | PROPERTY_THREAD),
            maxChannels
        )
    );


    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Frequency measurement by count

    RegisterProperty( PrVis72TmuPulseCount =
        new VIS72_TMU_PR_DIGITAL_FREQ_COUNT(
            TMU_PR_DIGITAL_FREQ_COUNT,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | PROPERTY_THREAD),
            maxChannels
        )
    );


    RegisterProperty( PrVis72TmuResolution =
        new VIS72_TMU_PR_READ_RESOLUTION(
            TMU_PR_READ_RESOLUTION,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | PROPERTY_THREAD),
            maxChannels
        )
    );
    
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Structured properties

    RegisterProperty(
        new VIS72_TMU_PR_CONNECT_SETUP(
            TMU_PR_CONNECT_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD)
        )
    );



    RegisterProperty(
        PrVis72TmuVLevelSetup = new VIS72_TMU_PR_VLEVELS_SETUP(
            TMU_PR_VLEVELS_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD)
        )
    );

    RegisterProperty(
        PrVis72TmuILevelSetup = new VIS72_TMU_PR_ILEVELS_SETUP(
            TMU_PR_ILEVELS_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD)
        )
    );

    RegisterProperty(
        PrVis72TmuTestCmpSetup = new VIS72_TMU_PR_TEST_CMP_SETUP(
            TMU_PR_TEST_CMP_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD)
        )
    );

    RegisterProperty(
        PrVis72TmuTriggerSetup = new VIS72_TMU_PR_TRIGGER_SETUP(
            TMU_PR_TRIGGER_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD)
        )
    );

    RegisterProperty(
        PrVis72TmuTriggerDelaySetup = new VIS72_TMU_PR_TRIGGER_DELAY_SETUP(
            TMU_PR_TRIGGER_DELAY_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD)
        )
    );

    RegisterProperty(
        PrVis72TmuMeasureSetup = new VIS72_TMU_PR_MEASURE_SETUP(
            TMU_PR_MEASURE_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD)
        )
    );

    RegisterProperty(
        PrVis72TmuMeasureCountSetup = new VIS72_TMU_PR_MEASURE_COUNT_SETUP(
            TMU_PR_MEASURE_COUNT_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | PROPERTY_THREAD)
        )
    );
    
    //Assign to the related classes
    PrVis72TmuTestCmpSetup->setProperties(PrVis72TmuMeasureMode, PrVis72TmuTestState);
    PrVis72TmuInitialize->setProperties(PrVis72TmuMeasureInvalid, PrVis72TmuVLevelSetup, PrVis72TmuVol, PrVis72TmuVoh, PrVis72TmuILevelSetup, PrVis72TmuIol, PrVis72TmuIoh, this, InternalPropertyPtrs);
    PrVis72TmuVLevelSetup->setPropertiesAndCriteria(PrVis72TmuVoh, PrVis72TmuVol);
    PrVis72TmuILevelSetup->setPropertiesAndCriteria(PrVis72TmuIoh, PrVis72TmuIol);
    PrVis72TmuMeasureCountSetup->setPropertiesAndCriteria(PrVis72TmuMeasureType, PrVis72TmuGateTime, PrVis72TmuPulseCount, PrVis72TmuStart);
    PrVis72TmuMeasureSetup->setProperties(PrVis72TmuSamples, PrVis72TmuTriggerEventDelay, PrVis72TmuHardwareTSUMode, PrVis72TmuStartComparator, PrVis72TmuStartEdge, PrVis72TmuStopComparator, PrVis72TmuStopEdge, 
                                          PrVis72TmuSyncRefLineInternal, PrVis72TmuMeasureDelayRefPin, PrVis72TmuDigitizeMode, PrVis72TmuMeasureType, PrVis72TmuMeasureDelayRefPgid);
    PrVis72TmuTimeOutBool->setProperties(PrVis72TmuTimeout);
    PrVis72TmuReadAverage->setProperties(PrVis72TmuMeasureType, PrVis72TmuMeasureDelayRefPgid, PrVis72TmuSamples, PrVis72TmuTriggerEventDelay, PrVis72TmuMeasureInvalid, PrVis72TmuStartEdge, PrVis72TmuStartComparator,
                                         PrVis72TmuDigitizeMode, PrVis72TmuPulseCount, PrVis72TmuGateTime, PrVis72TmuTimeOutBool);
    PrVis72TmuResolution->setProperties(PrVis72TmuGateTime);
    PrVis72TmuReadSamples->setProperties(PrVis72TmuSamples, PrVis72TmuMeasureType, PrVis72TmuMeasureDelayRefPgid, PrVis72TmuSyncRefLineInternal, PrVis72TmuTimeOutBool, PrVis72TmuTriggerEventDelay, 
                                         PrVis72TmuMeasureInvalid, PrVis72TmuStartEdge, PrVis72TmuStartComparator, PrVis72TmuDigitizeMode);
    PrVis72TmuReadStatus->setProperties(PrVis72TmuMeasureType);
    PrVis72TmuStart->setPropertiesAndCriteria(PrVis72TmuHardwareSamples, PrVis72TmuHardwareTSUMode, PrVis72TmuHardwareRecMode, PrVis72TmuMeasureType, PrVis72TmuMeasureDelayRefPgid, PrVis72TmuSyncRefLineInternal, 
                                              PrVis72TmuTriggerType, PrVis72TmuMeasureMode, PrVis72TmuSamples, PrVis72TmuTriggerEventDelay);
    PrVis72TmuTriggerDelaySetup->setPropertiesAndCriteria(PrVis72TmuTriggerTimeDelay, PrVis72TmuMeasureType, PrVis72TmuSamples, PrVis72TmuTriggerEventDelay);
    PrVis72TmuTriggerSetup->setProperties(PrVis72TmuTriggerType, PrVis72TmuTriggerEdge, PrVis72TmuTriggerSync, PrVis72TmuHardwareRecMode, PrVis72TmuSyncRefLineInternal, PrVis72TmuMeasureType, PrVis72TmuStartComparator, 
                                          PrVis72TmuStartEdge, PrVis72TmuStopComparator);

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // register the GDT instrument for the hardware type
    static VIS72_TMU_GDT_Instrument *pGdtPmvix=0;
    if (hwTypePMVIx != UTL_INVALID_HARDWARE_TYPE) {
        RegisterGDTInstrument( pGdtPmvix = new VIS72_TMU_GDT_Instrument( hwTypePMVIx ) );
        pGdtPmvix->setProperties(PrVis72TmuMeasureType, PrVis72TmuPulseCount, PrVis72TmuGateTime);
    }
}

void VIS72_TMU_LB_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    if (hwTypePMVIx != UTL_INVALID_HARDWARE_TYPE)
        UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_PMVIx );
}

void VIS72_TMU_LB_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event)
    {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: {
            PrVis72TmuInitialize->InitCache();
            break;
        }
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD: {
            PrVis72TmuInitialize->InitCache();
            LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
            utl_HWAttr hwTypes(hwTypePMVIx);
            LTXC::Core::Resource all_res = hwTypes.getTesterBusResource();
            LTXC::Core::HWContext::ResourcePusher pushit(hwc, all_res);
            PrVis72TmuInitialize->Unload();
            break;
        }
        case UTL_DRIVER_EVENT_POST_INITIALIZE:
        {
            UTL_DRIVER* vi_driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(VIS72::VI::PHYSICAL_DRIVERNAME_PMVIx);
            // Pointers directly to needed VI properties
            UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>*   PrVis72ViForceType     = NULL;
            UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>* PrVis72ViConnectPath   = NULL;
            UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>* PrVis72ViConnectMode   = NULL;
            UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>*   PrVis72ViGateState     = NULL;
            UTL_PROPERTY_FLOAT_PM1D*                 PrVis72ViVForceRange   = NULL;
            UTL_PROPERTY_FLOAT_PM1D*                 PrVis72ViMeasureIRange = NULL;

            if(NULL != vi_driver)
            {
                try
                {
                    PrVis72ViForceType = 
                        dynamic_cast<UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>*>(vi_driver->GetProperty(VI_PR_FORCE_TYPE));
                    PrVis72ViConnectPath = 
                        dynamic_cast<UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>*>(vi_driver->GetProperty(VI_PR_CONNECT_PATH));
                    PrVis72ViConnectMode = 
                        dynamic_cast<UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>*>(vi_driver->GetProperty(VI_PR_HS_CONNECT_MODE));
                    PrVis72ViGateState = 
                        dynamic_cast<UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>*>(vi_driver->GetProperty(VI_PR_GATE_STATE));
                    PrVis72ViVForceRange =
                        dynamic_cast<UTL_PROPERTY_FLOAT_PM1D*>(vi_driver->GetProperty(VI_PR_VFORCE_RANGE));
                    PrVis72ViMeasureIRange =
                        dynamic_cast<UTL_PROPERTY_FLOAT_PM1D*>(vi_driver->GetProperty(VI_PR_MEASURE_IRANGE));
                }
                catch(std::exception &e)
                {
                    std::stringstream s;
                    s << GetHardwareTypeName() << ": " << e.what();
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
            
            if(     (NULL == vi_driver)             ||
                    (NULL == PrVis72ViForceType)    ||
                    (NULL == PrVis72ViConnectPath)  ||
                    (NULL == PrVis72ViConnectMode)  ||
                    (NULL == PrVis72ViGateState)    ||
                    (NULL == PrVis72ViVForceRange)  ||
                    (NULL == PrVis72ViMeasureIRange))
            {
                // Error, failed to get a pointer to the VI driver!
                std::stringstream s;
                s << GetHardwareTypeName() << ": Failed to get the PMVI vi driver properties";
                UTL_ReportError(
                    UTL_ERR_INTERNAL,
                    s.str().c_str(),
                    UTL_VOID,
                    NO_SITES,
                    UTL_VOID,
                    __FILE__,
                    __LINE__);
            }
            else
            {
                PrVis72TmuILevelSetup->setProperties(PrVis72ViMeasureIRange);
                PrVis72TmuRangeIMax->setProperties(PrVis72ViVForceRange);
                PrVis72TmuRangeIMin->setProperties(PrVis72ViVForceRange);
                PrVis72TmuStart->setProperties(PrVis72ViForceType, PrVis72ViConnectPath, PrVis72ViConnectMode, PrVis72ViGateState);
            }
            break;
        }
        default:
            break;
    }
}

int VIS72_TMU_LB_DRIVER::GetHardwareType()
{
    return hwTypePMVIx;
}

const char *VIS72_TMU_LB_DRIVER::GetHardwareTypeName()
{
    if ((hwTypePMVIx != UTL_INVALID_HARDWARE_TYPE)) {
        return "PMVIx";
    }
    return "Unknown";
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_pmvix_tmu_lb_driver_instance()
{
    if (static_cast<VIS72_TMU_LB_DRIVER*>(NULL) == TheDriverInstance)
    {
        TheDriverInstance = new VIS72_TMU_LB_DRIVER();
    }
    return TheDriverInstance;
}
