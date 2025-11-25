#pragma once
/*************************************************************************\
*  (c) Copyright 2022-2023, Cohu Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// viVi100EUT.h
//-----------------------------------------------------------------------------

#include "../viVi100UT.h" // code shared by EUT and HUT
#include <sys/sysinfo.h>
#include <sys/utsname.h>

using namespace LTXC;
using namespace VI100_VI_UT;
using namespace LTXC::PHX_VI100;
using namespace SEG1::VIC;

using LTXC::VI100_SUP_LIB::constmax;
using LTXC::VI100_SUP_LIB::constmin;
using LTXC::VI100_SUP_LIB::GetIrngIndex;
using LTXC::VI100_SUP_LIB::WillMeasureAcquisitionBeOptimized;
using LTXC::VI100_SUP_LIB::ClampsV;
using LTXC::VI100_SUP_LIB::ClampsI;
using LTXC::VI100_SUP_LIB::Waveform;
using LTXC::VI100_SUP_LIB::HW_VRANGE;
using LTXC::VI100_SUP_LIB::HW_IRANGE;

// Test suite configuration
#define TEST_ALL_QUADRANTS 1 // FIXME: deferred until we get the forumla to determine limits of voltage and current in each quadrant
#define TEST_TRANSIENT     0 // FIXME: deferred until Transient sprint
#define DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND 1 // FIXME: this is a workaround for event processing of UTL_DRIVER_EVENT_PROGRAM_POST_LOAD and UTL_DRIVER_EVENT_RESET_TEST
// #define DBG_BACKDOOR // Uncomment this to enable backdoor debug with IDriver.

namespace VI100_VI_EUT
{
    //----------------------------------------------------------------------------
    // Configuration, setup
    double gangMultiplier(1.0);

    // Pins
    const PinML pinMainAB         ("MainPins_AB"      );
    const PinML pinMainA          ("MainPins_A"       );
    const PinML pinMainB          ("MainPins_B"       );
    const PinML pinGangableA      ("GangableMaster_A" );
    const PinML pinGangableB      ("GangableMaster_B" );
    const PinML pinGangableAB     ("GangableMaster_AB");
    const PinML pinDyanGangSlaveA ("GangableSlave_A"  );
    const PinML pinDyanGangSlaveB ("GangableSlave_B"  );
    const PinML pinDyanGangSlaveAB("GangableSlave_AB" );
    const int   expectedNumPinMainAB[4] = { 96, 48, 24, 24 }; // no ganged, and gang by, 2, 3, 4

    //----------------------------------------------------------------------------
    // Helper functions and classes
    //----------------------------------------------------------------------------

    //----------------------------------------------------------------------------
    struct SysInfo
    {
        const int slot;
        const int prefix;
        const int partNumber;
        const int variation;
        const int serialNumber;
        const char* partName;
    };

    struct pinConnectStatusS
    {
        const VISwitchModeS  switchMode;
        const VIGateStateS   gateState;
        const VIConnectModeS connectDZMode;
        const VIConnectModeS connectMode;
        const VIConnectPathS connectPath;
    };

    struct pinConnectStatusM1D
    {
        const VISwitchModeM1D  switchMode;
        const VIGateStateM1D   gateState;
        const VIConnectModeM1D connectDZMode;
        const VIConnectModeM1D connectMode;
        const VIConnectPathM1D connectPath;
    };

#ifdef DBG_BACKDOOR
extern "C" {
    struct DbgBackdoor {
        ~DbgBackdoor() { if (handle) dlclose(handle); }

        void Initialize(const char *so_path) {
            handle = dlopen(so_path, RTLD_LAZY);
            if (handle) {
                VERBOSE_TEXT(std::cout << "succeed to load libVI100_vi.so" << std::endl);

                vi100DbgPrt = (vi100DbgPrt_t)dlsym(handle,"vi100DbgPrt");
                vi100DbgAddTag    = (vi100DbgAddTag_t   )dlsym(handle,"vi100DbgAddTag");
                vi100DbgRemoveTag = (vi100DbgRemoveTag_t)dlsym(handle,"vi100DbgRemoveTag");

                if (vi100DbgPrt)
                    VERBOSE_TEXT(std::cout << "succeed to get vi100DbgPrt()" << std::endl);
                if (vi100DbgAddTag)
                    VERBOSE_TEXT(std::cout << "succeed to get vi100DbgAddTag()" << std::endl);
                if (vi100DbgRemoveTag)
                   VERBOSE_TEXT( std::cout << "succeed to get vi100DbgRemoveTag()" << std::endl);
            }
        }

        using vi100DbgPrt_t       = void (*)(const char *, const PinML&, const std::vector<int>&, const std::vector<const char *>& vectPrName);
        using vi100DbgAddTag_t    = void (*)(const char *);
        using vi100DbgRemoveTag_t = void (*)(const char *);
        void *handle = nullptr;
        vi100DbgPrt_t vi100DbgPrt = nullptr;
        vi100DbgAddTag_t    vi100DbgAddTag    = nullptr;
        vi100DbgRemoveTag_t vi100DbgRemoveTag = nullptr;

    } dbgBackdoor;

    TEST(DebugBackdoorInitialization) {
        const char* latestBuildPath = std::getenv("LATEST_BUILD");
        if (latestBuildPath) {
            std::string vi100LibPath = latestBuildPath;
            vi100LibPath.append("/plugins/idrivers/optional/vi/vi100/1.0.0/libVI100_vi.so");
            dbgBackdoor.Initialize(vi100LibPath.c_str());
        }
    }
} // extern "C"
#endif // DBG_BACKDOOR

    void checkPinStatusWithExpectedValue(const PinML& pins, const pinConnectStatusS& expectedValue)
    {
        IMPORT_UT_CONTEXT();

        VERBOSE_CHECK(checkEqual(pins, expectedValue.switchMode,    VI.GetSwitchMode   (pins)));
        VERBOSE_CHECK(checkEqual(pins, expectedValue.gateState,     VI.GetGateState    (pins)));
        VERBOSE_CHECK(checkEqual(pins, expectedValue.connectDZMode, VI.GetConnectDZMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, expectedValue.connectMode,   VI.GetConnectMode  (pins)));
        VERBOSE_CHECK(checkEqual(pins, expectedValue.connectPath,   VI.GetConnectPath  (pins)));
    }

    void checkPinStatusWithExpectedValue(const PinML& pins, const pinConnectStatusM1D& expectedValue)
    {
        IMPORT_UT_CONTEXT();

        VERBOSE_CHECK(checkEqual(pins, expectedValue.switchMode,    VI.GetSwitchMode   (pins)));
        VERBOSE_CHECK(checkEqual(pins, expectedValue.gateState,     VI.GetGateState    (pins)));
        VERBOSE_CHECK(checkEqual(pins, expectedValue.connectDZMode, VI.GetConnectDZMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, expectedValue.connectMode,   VI.GetConnectMode  (pins)));
        VERBOSE_CHECK(checkEqual(pins, expectedValue.connectPath,   VI.GetConnectPath  (pins)));
    }

    int gangFactor = 1;
    const int& GetGangFactor()
    {
        return gangFactor;
    }

    double GetGangCurrent(double current)
    {
        return VI100_VI_UT::GetGangCurrent(current, gangMultiplier);
    }

    double GetGeneralDynamicGangingMaxV()
    {
        return 2.5;
        // return 1.5;
    }

    double GetGeneralDynamicGangingMaxI()
    {
        return GetGangCurrent(VI100_MAX_CONFIG_I);
        // FIXME: revisit this value for dynamic ganging
        // return GetGangCurrent(0.3);
    }

    void UpdateGangFactor()
    {
        // Get gangMultiplier from OperatorVariable and it should be between 1.0 and 4.0.
        gangMultiplier = std::min(4.0, std::max(1.0, floatVar("GangMultiplier", 1.0)));
        gangFactor = std::max(1, int(std::round(gangMultiplier)));
        if (gangFactor < 2) {
            dprintf("Testing in non-ganged mode\n");
        } else {
            dprintf("Testing in gang by %d mode\n", gangFactor);
        }
    }

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: this is a workaround for event processing of UTL_DRIVER_EVENT_PROGRAM_POST_LOAD and UTL_DRIVER_EVENT_RESET_TEST
    void InitializeEntirePropertyCache()
    {
        UTL_PROPERTY_MANAGER* const propMgr(drvVi100->GetPropertyManager());
        if (NULL == propMgr) {
            VERBOSE_TEXT(std::cout << "Aborting - Failed to get the property manager for VI100 driver" << std::endl);
            return;
        }
        bool const originalPropertyValidation(propMgr->GetPropertyValidation());
        TestFinalizer finalizer([=] () {
            propMgr->SetPropertyValidation(originalPropertyValidation);
        });
        propMgr->SetPropertyValidation(false);

        // LTXC::Core::Resource vi100Rsrcs(UTL_PHX_BOARD_NAME_VI100_16);
        // vi100Rsrcs |= LTXC::Core::Resource(UTL_PHX_BOARD_NAME_VI100_32);
        // int const numVI100Rsrc(vi100Rsrcs.getArraySize());
        // int const maxResources(numVI100Rsrc);

        for (int idx(drvVi100->GetPropertiesNum()); --idx >= 0;) {
            UTL_PROPERTY* p(drvVi100->GetProperty(idx));
            if (NULL == p) continue;

            // if (p->GetID() == UTL::VI_PR::VI_PR_LS_CONNECT_MODE) {
            //     // for (int i = 0; i < maxResources; ++i) {
            //     //     if (IsPortAInstance(i)) p->InitializeCache(i);
            //     // }
            //     for (int i = 0; i < maxResources; i += 2) { // only initialize the resource port A for VI_PR_LS_CONNECT_MODE
            //         p->InitializeCache(i);
            //     }
            // } else {
            //     p->InitializeCache();
            // }
            if (p->GetID() == VI_PR_CONFIG_V)
                continue;
            if (p->GetID() == VI_PR_CONFIG_V_MIN)
                continue;
            if (p->GetID() == VI_PR_CONFIG_I)
                continue;
            if (p->GetID() == VI_PR_CONFIG_I_MIN)
                continue;
            p->InitializeCache();
        }

        {
            PinML const& pins   (pinMainAB        );
            int   const& numPins(pins.GetNumPins());

            propMgr->WriteProperty(VI_PR_VCLAMP_MAX         , pins, FloatM1D(numPins, VI100_DEF_CLAMPV_MAX                      ));
            propMgr->WriteProperty(VI_PR_VCLAMP_MIN         , pins, FloatM1D(numPins, VI100_DEF_CLAMPV_MIN                      ));
            propMgr->WriteProperty(VI_PR_ICLAMP_MAX         , pins, FloatM1D(numPins, VI100_DEF_CLAMPI_MAX * GetGangFactor()    ));
            propMgr->WriteProperty(VI_PR_ICLAMP_MIN         , pins, FloatM1D(numPins, VI100_DEF_CLAMPI_MIN * GetGangFactor()    ));
            propMgr->WriteProperty(VI_PR_IFORCE_RANGE       , pins, FloatM1D(numPins, VI100_DEF_FORCE_IRANGE * GetGangFactor()  ));
            propMgr->WriteProperty(VI_PR_MEASURE_IRANGE     , pins, FloatM1D(numPins, VI100_DEF_MEASURE_IRANGE * GetGangFactor()));
            propMgr->WriteProperty(VI_PR_COMPENSATIONV_CLOAD, pins, FloatM1D(numPins, VI100_DEF_COMPENSATION_VCLOAD));
        }
    }
#endif

    // SPR190605 - Some intermittent executions of EUT's abort due to exceeding execution time limit for non-Serial Phase tests.
    // In these cases, the EUT execution time is ~4x longer than typical EUT execution time. This method will report information
    // about the host being used to run the EUT so root cause of the excessive execution time can be determined.

    void ReportHostInfo()
    {
        time_t tm(time(NULL));

				double elapsedTime(0);
				TIME.StartTimer();
        char hostName[HOST_NAME_MAX] = "Unknown";
        struct utsname uts;
        struct sysinfo hostSysInfo;

        int rc = uname(&uts);
        if ( 0 != rc ) {
            perror("uname");
        } else {
            gethostname(hostName, HOST_NAME_MAX);

            rc = sysinfo(&hostSysInfo);
            if ( 0 != rc ) {
                perror("sysinfo");
            }
        }
        if ( 0 != rc ) {
            dprintf("Aborting ReportHostInfo() due to system call failures\n");
            elapsedTime = TIME.StopTimer();
            return;
        }
#if 0  // sysinfo contents
        long uptime;             /* Seconds since boot */
        unsigned long loads[3];  /* 1, 5, and 15 minute load averages */
        unsigned long totalram;  /* Total usable main memory size */
        unsigned long freeram;   /* Available memory size */
        unsigned long sharedram; /* Amount of shared memory */
        unsigned long bufferram; /* Memory used by buffers */
        unsigned long totalswap; /* Total swap space size */
        unsigned long freeswap;  /* swap space still available */
        unsigned short procs;    /* Number of current processes */
        unsigned long totalhigh; /* Total high memory size */
        unsigned long freehigh;  /* Available high memory size */
        unsigned int mem_unit;   /* Memory unit size in bytes */

        // confirm assumptions about sysinfo contents
        if ( 1 != hostSysInfo.mem_unit ) {
            dprintf("ReportHostInfo incorrect assumption: hostSysInfo.mem_unit = %u\n", hostSysInfo.mem_unit);
            rc = -1;
        }
        if ( 0 != hostSysInfo.sharedram ) {
            dprintf("ReportHostInfo incorrect assumption: hostSysInfo.sharedram = %ul\n", hostSysInfo.sharedram);
            rc = -1;
        }
        if ( 0 != hostSysInfo.totalhigh ) {
            dprintf("ReportHostInfo incorrect assumption: hostSysInfo.totalhigh = %ul\n", hostSysInfo.totalhigh);
            rc = -1;
        }
        if ( 0 != hostSysInfo.freehigh) {
            dprintf("ReportHostInfo incorrect assumption: hostSysInfo.freehigh = %ul\n", hostSysInfo.freehigh);
            rc = -1;
        }
        if ( 0 != rc ) {
            dprintf("Aborting ReportHostInfo() due to incorrect assumptions\n");
            return;
        }

        hostSysInfo.mem_unit = 1024;
        hostSysInfo.totalram /= hostSysInfo.mem_unit;
        hostSysInfo.freeram /= hostSysInfo.mem_unit;
        hostSysInfo.bufferram /= hostSysInfo.mem_unit;
        hostSysInfo.totalswap /= hostSysInfo.mem_unit;
        hostSysInfo.freeswap /= hostSysInfo.mem_unit;

        // avail Mem can be obtained from MemAvailable in /proc/meminfo
#endif
        std::cout << "Date " << asctime(localtime(&tm))
                  << "Operating System { " << uts.sysname << " " << uts.release << " }"
                  << ", Host { " << hostName << " }"
                  << ", #Tasks { " << hostSysInfo.procs << " }"
                  << ", Load Average {";

        // display Load Average info from uptime(1)
        const char* displayLoadAverage("/usr/bin/uptime | /usr/bin/awk -F: '{ ORS=\"\"; print $NF }'");
        IO.Flush(0);  // flush buffered output before executing upTime
        rc = SYS.Command(displayLoadAverage);
        if ( 0 != rc ) {
            dprintf("\nReportHostInfo execution of '%s' failed, rc = %d\n", displayLoadAverage, rc);
        }
        std::cout << " }, Up Since ";

        // display Up Since info from uptime(1)
        const char* upSinceTime("/usr/bin/uptime -s");
        IO.Flush(0);  // flush buffered output before executing upTime
        rc = SYS.Command(upSinceTime);
        if ( 0 != rc ) {
            dprintf("\nReportHostInfo execution of '%s' failed, rc = %d\n", upSinceTime, rc);
        }
        elapsedTime = TIME.StopTimer();

        // Skip reporting more detailed information if the initial information was gathered in a suitable amount of time
        std::cout << "Elapsed time to gather initial information (sec) = " << elapsedTime << std::endl;
        if ( elapsedTime < 0.050 )
            return;

#if 0   // display excerpted sysinfo contents
        std::cout << "KB Mem : " << std::setw(8)
                                 << hostSysInfo.totalram << " total, " << hostSysInfo.freeram << " free, "
                                 << (hostSysInfo.totalram - hostSysInfo.freeram - hostSysInfo.bufferram) << " used, " << hostSysInfo.bufferram << " buff/cache" << std::endl;

        std::cout << "KB Swap: " << std::setw(8)
                                 << hostSysInfo.totalswap << " total, " << hostSysInfo.freeswap << " free, "
                                 << (hostSysInfo.totalswap - hostSysInfo.freeswap) << " used, "  << hostSysInfo.freehigh << " avail Mem" << std::endl;
#else   // display info from free(1)
        std::cout << "\nMemory & Swap Overview:" << std::endl;
        const char* showFree("/usr/bin/free -t");
        IO.Flush(0);  // flush buffered output before executing showFree
        rc = SYS.Command(showFree);
        if ( 0 != rc ) {
            dprintf("ReportHostInfo execution of '%s' failed, rc = %d\n", showFree, rc);
        }
#endif

        // display network usage info from ss(1)
        std::cout << "\nNetwork Usage Overview:" << std::endl;
        const char* ss("/sbin/ss -s");
        IO.Flush(0);  // flush buffered output before executing ss
        rc = SYS.Command(ss);
        if ( 0 != rc ) {
            dprintf("ReportHostInfo execution of '%s' failed, rc = %d\n", ss, rc);
        }

        // pstree causes Valgrind to report a LeakDefinetlyLost issue and Valgrind executions are expected to be slow; so skip the pstree if running a Valgrind build.
				if ( !isValgrind() ) {
            // display process tree to get an idea what else was happening on the host
            std::cout << "Process Tree Overview:" << std::endl;
            const char* psTree("/usr/bin/pstree -A");
            IO.Flush(0);  // flush buffered output before executing ss
            rc = SYS.Command(psTree);
            if ( 0 != rc ) {
                dprintf("ReportHostInfo execution of '%s' failed, rc = %d\n", psTree, rc);
            }
        }
    }
}

namespace {  // anonymous namespace
    class Vi100EUTSetup
    {
    public:
        Vi100EUTSetup()
        {
            VI100_VI_EUT::ReportHostInfo();
            VI100_VI_EUT::UpdateGangFactor();
        }
    };

    Vi100EUTSetup eutSetup;
} // anonymous namespace
