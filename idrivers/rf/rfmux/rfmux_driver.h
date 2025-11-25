/*
 * @file rfmux_driver.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022-2023, Cohu,  Inc.
 *
 *  Xseries RFMUX  RF Driver.
 *  Driver implemented as a natural RF-Driver utilizing
 *  all the system plug-in-play capabilities.
 *
 *  It implements all the required RF-APIs.
 *  It is a overlay driver in many respects.
 *  Modifing the user parameters based on the PortmuxHw capabilities
 *  before passing the modified parameter onto the overlaid RF-Port.
 *
 *  The RFMUX HW and IDriver is expected to overlay any existing RF-port.
 *  The config driver registers as an overlay instrument to the RFSystem::HwConfigTable
 *  It maps the Hw implemented modules based on what modules are in the RFMUX brick.
 *  This driver utilizes this information for how it registers UTL_Resources
 *  and how it maps value to the underlying drivers.
 *
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Joao Mendes                2/1/2023            Added HARDWARE,BRICK,and MODULE classes
 *@author Venkat Kandasamy          12/13/2022           Created skeleton Idriver based on RFMUX.
 *
 */

#pragma once
#include "dev/UnisonDriver.h"
#include "UTLXferProperty.h"
#include "rfmux_overlay_callback.h" // first include to assure can build standalone

namespace RFMUX
{
    // Private helper objects:
    //---------------------------------------------------------------------------------------------
    // RFMUX ResourceMap: Used before TestProgram / PinMap are setup.
    class RFMuxResourceMap
    { // RFMUX ResourceMap is static-const.  It is built upon access (1st time).
        typedef std::map<int, int> URsrcMap;
        URsrcMap m_map;                     // UTL::Resource to UTL::Resource.  Both ways [rfmux] = base, [base] = rfmux.
        LTXC::Cosmos::BitMask m_rfmuxRsrcs; // These are the RFMUX UTL::Resource's

        int m_baseHwType;         // HwType of base RF resource the RFMUX overlays.  CANNOT mix types.
        std::string m_baseHardwareName;
        
        UTL_DRIVER *m_baseDriver; //  The driver.
        UTL_RESOURCE_MANAGER *m_resourceManager;

        RFMuxResourceMap();
        ~RFMuxResourceMap() {}

    public:
        static const RFMuxResourceMap &get()
        {
            static RFMuxResourceMap *self(new RFMuxResourceMap); // Compiler assures one time thread-safe instantiation.
            return *self;
        }

        int baseHwType() const { return m_baseHwType; }
        UTL_DRIVER *baseDriver() const { return m_baseDriver; }
        bool isRFMuxId(int rsrcId) const { return m_rfmuxRsrcs[rsrcId]; }
        int getMappedRsrcId(int rsrcId) const
        {
            URsrcMap::const_iterator itr(m_map.find(rsrcId));
            return itr != m_map.end() ? itr->second : -1;
        }
        
        std::string GetBaseHWName() const { return m_baseHardwareName; }
        

        UTL_RESOURCE_MANAGER *utlResourceMananger() const { return m_resourceManager; }

        RFMuxResourceMap(const RFMuxResourceMap &) = delete;
        RFMuxResourceMap &operator=(const RFMuxResourceMap &) = delete;
    };

    class RFMUX_DRIVER : public UTL_DRIVER
	{
        private:
        RFMUXInsertionLossLookup* insertionLossCallBack;
        
	public:
		static int GetHardwareType();
		static UTL_PROPERTY_MANAGER *GetRFPropManager();
		static UTL_DRIVER *GetBaseRFPinDriver();

		static RFMUX_DRIVER &get();

		static const UTL_PROPERTY_PINBASE_INDEXER &PerBrickIndexer();
		static const UTL_PROPERTY_PINBASE_INDEXER &PerPortModIndexer();
		static const UTL_PROPERTY_PINBASE_INDEXER &PerChannelIndexer();
		static const int channelToInstance(const RF_PORT chan);

		static bool IsDebugActive(int f = 0xffff);
		static bool IsDebugPrintActive();
		static void SetDebugActive(const int f = 0xffff);
		static std::ostream &GetDebugLog();

		RFMUX_DRIVER();
		virtual ~RFMUX_DRIVER();

		bool IsDiagMode() const;

		void Initialize(UTL_DRIVER_MODE driver_mode);
		void ProcessEvent(UTL_DRIVER_EVENT driver_event);
		void InitializeEntirePropertyCache(); // initialize properties cache
		void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);

		void RegisterDiagProperties();

		void SetNewSelectSetup (bool newSelectSetup); // set to true when SelectSetup is called
		bool IsNewSelectSetup(); // is this the first call after SelectSetup()?

		RFMUX_DRIVER(const RFMUX_DRIVER &) = delete;			// No copies;
		RFMUX_DRIVER &operator=(const RFMUX_DRIVER &) = delete; // No assignment;

        RFMUXInsertionLossLookup::OverlayResourceMapping& GetOverlayResourceMap()
        {
            return insertionLossCallBack->GetOverlayMapping();
        }
    private:
        bool _isNewSelectSetup;
	};

	enum RFMUX_DEBUG
	{
		RFMUX_DEBUG_OFF = 0x0,
		RFMUX_DEBUG_TRACE = 0x1,
		RFMUX_DEBUG_HARDWARE = 0x2,
		RFMUX_DEBUG_INFO = 0x4,
		RFMUX_DEBUG_REGISTERS = 0x8,
		RFMUX_DEBUG_GENERATORS = 0x10,
		RFMUX_DEBUG_AUTOCAL = 0x20,
		RFMUX_DEBUG_FILE = 0x40,
		RFMUX_DEBUG_DUMP = 0x80,
		RFMUX_DEBUG_MODULE = 0x100,
		RFMUX_DEBUG_TIME = 0x200
	};
	
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // RFMUXTimer
    // If RFMUX_DEBUG_TRACE is set & trace = true, prints trace output at beginning & end
    // If RFMUX_DEBUG_TIME is set, prints timing info
    // Times a specific scope (instantiate RFMUXTimer wherever you want timing to start, timing will end when scope ends)
    // Sprinkle these timers anywhere in driver code for easy future debugging, they should not add overhead if the flag is not set
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //
    // Example:
    //
    // void exampleFunction() {
    //     RFMUXTimer timer1("exampleFunction trace and timing", 0, true); // timer1 starts here
    //
    //     if (x) {
    //         RFMUXTimer timer2("Timer 2", 1); // timer2 starts here
    //         RFMUXTimer timer3("Timer 3", 1); // timer3 starts here
    //
    //         doSomething();
    //         timer2.endTimer(); // timer2 ends here
    //
    //         doSomethingElse();
    //
    //         if (y) {
    //             RFMUXTimer timer4("Timer 4", 2); // timer4 starts here
    //             doAnotherThing();
    //         } // timer4 ends here
    //
    //     } // timer3 ends here
    //      
    //     return; // timer1 ends here
    // }
    //
    // Output:
    //
    // If RFMUX_DEBUG_TRACE is turned on:
    //     Start: exampleFunction trace and timing
    //     End:   exampleFunction trace and timing
    //
    // If RFMUX_DEBUG_TIME is turned on:
    //       End:   Timer 2 [Total time = 0.0008]
    //         End:   Timer 4 [Total time = 0.00003]
    //       End:   Timer 3 [Total time = 0.002]
    //     End:   exampleFunction trace and timing [Total time = 0.01]
    //
    // If RFMUX_DEBUG_TRACE and REDDRAGON_DEBUG_TIME are turned on:
    //     Start: exampleFunction trace and timing
    //       End:   Timer 2 [Total time = 0.0008]
    //         End:   Timer 4 [Total time = 0.00003]
    //       End:   Timer 3 [Total time = 0.002]
    //     End:   exampleFunction trace and timing [Total time = 0.01]
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class RFMUXTimer
    {
    public:
        RFMUXTimer(const std::string &desc, const unsigned int level = 0, const bool trace = false) :
            _description(desc), _indentLevel(level), _endedEarly(false), _trace(trace)
        {
            if (RFMUX_DRIVER::IsDebugActive(RFMUX_DEBUG_TRACE))
                RFMUX_DRIVER::GetDebugLog() << "*RFMUX*_Start: " << desc.c_str() << std::endl;

            if (RFMUX_DRIVER::IsDebugActive(RFMUX_DEBUG_TIME))
            { 
                _time = new LTXC::Cosmos::CpuTickTime(); // start timer
            }
        }

        ~RFMUXTimer()
        {
            if (!_endedEarly) {
                if (RFMUX_DRIVER::IsDebugActive(RFMUX_DEBUG_TIME))
                {
                    double execTime(LTXC::Cosmos::CpuTickTime().time(*_time));
                    std::string padding("");

                    // If this is an intermediate debug timer, not a function trace, only track time
                    if (!_trace) {
                        for (unsigned i(0); i < _indentLevel; ++i) padding += "  ";
                        RFMUX_DRIVER::GetDebugLog() << padding.c_str() << "*RFMUX*_Total time [" << _description.c_str() << "] = " << execTime << std::endl;
                    }
                    // Otherwise, end trace & track time
                    else if (RFMUX_DRIVER::IsDebugActive(RFMUX_DEBUG_TRACE))
                        RFMUX_DRIVER::GetDebugLog() << "*RFMUX*_End:   " << _description.c_str() << " [Total time = " << execTime << "]\n";
                       
                    delete _time;
                }
                // If not tracking time, just end trace
                else {
                    if (RFMUX_DRIVER::IsDebugActive() && _trace)
                         RFMUX_DRIVER::GetDebugLog() << "*RFMUX*_End:   " << _description.c_str() << std::endl;
                }
            }
        }

        // Option to end the timer early. If this is called the timer ends here, and it
        // is not limited to only end when the scope ends. This turns the destructor into a do-nothing.
        void endTimer()
        {
            if (RFMUX_DRIVER::IsDebugActive(RFMUX_DEBUG_TIME)) {
                double execTime(LTXC::Cosmos::CpuTickTime().time(*_time));
                std::string padding("");

                for (unsigned i(0); i < _indentLevel; ++i) padding += "  ";
                RFMUX_DRIVER::GetDebugLog() << padding.c_str() << "*RFMUX*_Total time [" << _description.c_str() << "] = " << execTime << std::endl;

                delete _time;
                _endedEarly = true;
            }
        }

    private:
        LTXC::Cosmos::CpuTickTime *_time;
        std::string _description;
        unsigned int _indentLevel; // how much to indent (0 if general function trace)
        bool _endedEarly;          // keeps track if need to end in destructor
        bool _trace;               // if true, this is treated as a function trace (beginning & end info)
    };

// -------------------------------------------------------------------------------------
// RFMUX_DEBUG_TRACE() and RFMUX_TIME_SCOPE(text, level)
// Macros defined for cleaner driver usage
// -------------------------------------------------------------------------------------
//
// Example:
//
// void exampleFunction() {
//     RFMUX_DEBUG_TRACE(); // prints function beginning & end if trace flag is turned on
//     doSomething1();
//     doSomething2();
//
//     if (x) {
//         RFMUX_TIME_SCOPE("exampleFunction inner scope", 1);
//         doSomething3();
//         doSomething4();
//     } // scope timer ends here
//
//     return; // trace timer ends here, prints time if timing flag is turned on
// }
//
// Output:
//
// If RFMUX_DEBUG_TRACE is turned on:
//     Start: void exampleFunction()
//     End:   void exampleFunction()
//
// If RFMUX_DEBUG_TIME is turned on:
//       End:   exampleFunction inner scope [Total time = 0.002]
//     End:   void exampleFunction() [Total time = 0.01]
//
// If RFMUX_DEBUG_TRACE and RFMUX_DEBUG_TIME are turned on:
//     Start: void exampleFunction()
//       End:   exampleFunction inner scope [Total time = 0.002]
//     End:   void exampleFunction() [Total time = 0.01]
// -------------------------------------------------------------------------------------
#define RFMUX_DEBUG_TRACE(); \
    RFMUXTimer tracer(__PRETTY_FUNCTION__, 0, true); \

#define RFMUX_TIME_SCOPE(text, level); \
    RFMUXTimer tracer(text, level); \
	
	
}
