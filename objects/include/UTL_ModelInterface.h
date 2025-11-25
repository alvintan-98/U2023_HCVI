#ifndef UTLMODELINTERFACE_H
#define UTLMODELINTERFACE_H
// ***************************************************************************** 
// File:        UTL_ModelInterface.h
// Author:      Mark Deome
// Description: Definition of functions that are called from enVision to support the UTLDriver
//		based Model interfaces.

#include "UnisonVars.h"
#include "dev/UTLCommonBurstTypes.h"
#include "dev/UTLCommonPatTypes.h"
#include "user/UnisonDriversCommon.h"
#include "UTLCommonDigitalSupport.h"
#include "UnisonApplicationDrivers.h"   // To include all unison application driver header files
#include <vector>

class BaseSymbol;			// Forward Reference
class Expr;				// Forward Reference
class utl_IPinML;		// Forward Reference

enum UTL_DRIVER_INTF_EVENTS {
    UTL_PRE_LOAD_EVENT,
    UTL_POST_PINMAP_EVENT,
    UTL_POST_LOAD_EVENT,
    UTL_PRE_UNLOAD_EVENT,
    UTL_POST_UNLOAD_EVENT,
    UTL_START_TEST_EVENT,
    UTL_END_TEST_EVENT,
    UTL_TRANSIENT_DETECT_EVENT, // sbadalya 151182 12-16-2013
    UTL_START_FOCUS_CAL_EVENT, // SPR161095
    UTL_END_FOCUS_CAL_EVENT ,
    UTL_START_LOT_EVENT,
    UTL_SUSPEND_VIRTUAL_TEST,
    UTL_RESUME_VIRTUAL_TEST,
    UTL_RESET_TEST_EVENT
};

enum UTL_SITE_CHANGE_EVENTS {
    UTL_LOADED_SITE_CHANGE,
    UTL_SELECTED_SITE_CHANGE,
    UTL_ENABLED_SITE_CHANGE,
    UTL_ACTIVE_SITE_CHANGE,
    UTL_SUSPEND_SITE_CHANGE
};

enum UTL_DRV_MODE {
    UTL_DRV_MODE_PATTERN,
    UTL_DRV_MODE_HIGH,
    UTL_DRV_MODE_LOW,
    UTL_DRV_MODE_OFF,
    UTL_DRV_MODE_ON
};

enum UTL_CMP_MODE {
    UTL_CMP_MODE_PATTERN,
    UTL_CMP_MODE_MASK,
    UTL_CMP_MODE_ACTIVE,
    UTL_CMP_MODE_FLOAT
};

enum UTL_DIFF_MODE {
    UTL_DIFF_NONE,
    UTL_DIFF_INPUT,
    UTL_DIFF_OUTPUT,
    UTL_DIFF_BIDIRECT
};

enum UTL_MUX_MODE {
    UTL_MUX_NONE,
    UTL_MUX_INPUT,
    UTL_MUX_OUTPUT,
    UTL_MUX_BIDIRECT,
    UTL_MUX_QUAD
};

enum UTL_DigitalCalLevelID {
    UTL_DigitalCalID_Start = 50000,             // get it away from the register enum so it can be recognized
    UTL_DigitalCalID_VrefVih = UTL_DigitalCalID_Start,
    UTL_DigitalCalID_VrefVil,
    UTL_DigitalCalID_VihVref,
    UTL_DigitalCalID_VilVref,
    UTL_DigitalCalID_VilVih,
    UTL_DigitalCalID_VihVil,
    UTL_DigitalCalID_End
};

double UTL_GetDigitalCalLevel(UTL_DigitalCalLevelID which, int resource);

// MCL id contains an embedded MCL type. The physical driver is responsible for setting the MCL
// type before adding it the the MCL. The type is interpreted by UTL_ExecHwCell to determine
// which MCL property to call upon MCL execution.
//
// +-----------------------------------+-----------------------------+-----------------------------+
// |   UTL_MCL_ATTR_MASK   |                    UTL_MCL_HWID_MASK                                  |
// +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
//  31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
#define UTL_MCL_HWID_SHIFT              0     // hardware type identifier is located at bit 0
#define UTL_MCL_HWID_MASK      0x00ffffff     // 24 bits of hardware type
#define UTL_MCL_ATTR_SHIFT             24     // mcl attr is located at bit 24
#define UTL_MCL_ATTR_MASK             0xf     // 4 bits of mcl attr
#define UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT	0x10000000  // Bypass CCTEST pin validation for section overlap.
#define UTL_MCL_THREAD_SAFE_BIT   				0x20000000  // Identifies a multithreading-cabable MCL
#define UTL_MCL_GLOBAL_RES_BIT    				0x40000000  // Identifies a shared resource - checked parallel searches
#define UTL_MCL_NO_PIN_FILTER_BIT 				0x80000000  // Driver HWType filter won't be applied, i.e. all pins can be seen.


enum UTL_MCL_ATTR {
    UTL_MCL_NO_ATTR                           // UTL_MCL_NO_ATTR must remain as value 0
};

typedef void (*HwCellCallback)(int pgid, int resource, const UTL::FloatM& value, int modifier, int hwType, int property_id, intptr_t driver_id, unsigned int flags);

		// Call from enVision to Unison to update site content
                // force is to set active sites regardless of loaded/selected/enabled sites
void UTL_UpdateUnisonSites(); // update Selected, Active and Enabled
void UTL_UpdateUnisonSites(UTL_SITE_CHANGE_EVENTS which, const unsigned int *bits, int nbit_words, bool forceActive = false);
                // Sync Unison sites from enVision sites
void UTL_ResyncUnisonSites();
                // Call to System driver to create Signal Maps, called from Adapterboard Resolve.
void UTL_CreateSignalResMap(const BaseSymbol *id);
		// Call to DriverManager to distribute the ProcessEvent entry into the Physical Drivers
void UTL_ProcessEvent(UTL_DRIVER_INTF_EVENTS event);
		// Call to System driver to indicate that sites have changed
void UTL_ChangeSites(UTL_SITE_CHANGE_EVENTS event);
		// Reset Unison pinmap before programming a new pinmap
void UTL_ResetPinMap();
		// Add a DUT pin to the pinmap
void UTL_AddPinToPinMap(const char *name, int pgid, int *resources, int num_resources, int *validation_hwtypes = 0, int num_hwtypes = 0);
		// end or finish pinmap, passing in pointer to Loadboard object
void UTL_FinishPinMap(const BaseSymbol *, bool if_changed = false);
		// Update drivers with PinMap's PinType usage
void UTL_ReportPinType(int pgid, unsigned int objectId, bool do_reset = false);
		// Generate hardware pintype expressions
void UTLCreateHWConstraintsExpr();
		// get overall driver self sufficiency settings
void UTL_GetSelfSufficency(bool has_self_sufficient_drivers, bool &has_non_self_sufficient_drivers);
		// get the test head type defined by the system driver
const char *UTL_GetTestHeadType();

bool UTL_UpdateLevelsMCL(int pgid , unsigned int objectId, int columnIndex, int type);

void UTL_SetHwCellCallback(HwCellCallback callback);

bool UTL_ExecHwCell(int pgid, int id, const UTL::FloatM &value, int modifier, int hwType, int property_id, intptr_t driver_id, unsigned int flags);

void UTL_ExecPinFilter(int pgid, bool undo = false, bool undo_all = false);

        // sends the master clock value to the SYSTEM driver
void UTL_ExecMasterClock(const UTL::FloatS &value);

        // relevent to programs that utilizes Instancing, this method ensures the Unison cache of ClkRef50 is in sync with the actual HW value
void UTL_SyncMasterClockCache();

        // interfaces with Levels optimization executive
bool UTL_OptimizeLevels(int levels_id, bool exec_always = false);

void UTL_PostMCLExec(int exec_type);

void UTL_CalibrationEvent(int event, int id);
void UTL_CalibrationEvent(int event, int id, const std::vector<int> &comp_ids);

		// Calls an Expression callback function
double UTL_ExecDriverExpr(int hwtype, int driver_function, int site, const std::vector<double> &values);
double UTL_ExecWFCDriverExpr(int hwtype, int driver_function, int lookup_id, int site, const std::vector<double> &values);

// This constructor of this class does active site context switching and any other
// setup needed while expressions are executing UserFunctions. The destructor
// restores the context.
class UTL_UserFunctionContextSetup {
public:
  UTL_UserFunctionContextSetup(int site_number);

  ~UTL_UserFunctionContextSetup();
private: // Variables to keep track of previous site value
    int PreviousSite;
private: // Variables to keep track of stack
    static bool InUserFunc;
    static int CurrentSite;
};

// ***************************************************************************** 
// PatternSetup interface functions
		// disable model driver calls for SUT support
void UTL_GateModelDriverCalls(bool disable);
bool UTL_GetGateModelDriverCalls();
		// Figure out SelfSufficiency of installed digital drivers
void UTL_GetDigitalSelfSufficiency(bool &has_self_sufficient_drivers, bool &has_non_self_sufficient_drivers);
		// Report WFCompiler events to driver
void UTL_WaveformCompileEvent(int event, unsigned int id, int data1 = -1, int data2 = -1);
		// Report InstrumentRows processing event to the physical drivers
bool UTL_ProcessInstrumentRows (int wrapper_type, int id);
		// Report Burst Loader event to driver
bool UTL_BurstLoaderEvent(int event, int id, unsigned int burst_loader);

		// UTL driver property for Speed License events
void UTL_SpeedLicenseEvent (int param);

		// UTL driver property for Segment Context change notifications
void UTL_SegmentContextEvent (int event, unsigned int param);

		// UTL driver property for Program Section notifications
bool UTL_ProgramSectionPropertyEvent (int event, int param1, int param2 = 0);

		// UDIG PatternExec driver events
bool UTL_PatternBurstEvent(int event, unsigned int burst_id, FILE *file = NULL, int indent = 0);

                // Stored State methods
bool UTL_CreateStoredState(UTL_StoredStateType type, unsigned int storedStateId);
bool UTL_DeleteStoredState(unsigned int storedStateId);
bool UTL_OpenStoredState(unsigned int storedStateId);
bool UTL_CloseStoredState();
bool UTL_ExecuteStoredState(unsigned int storedStateId);

               // Sync Reference methods
bool UTL_SyncReference_ExecPrep(unsigned int syncRefId, int contextId); // called by EVO_SyncReference::ExecPrep
bool UTL_SyncReference_Execute(unsigned int syncRefId, int contextId); // called by EVO_SyncReference::Execute
bool UTL_SyncReference_SubmitThread(int loaderId, int syncRefId); // called by UTL_BurstLoader.cpp
bool UTL_SyncReference_UnsubmitThread(int loaderId); // called by UTL_BurstLoader.cpp
void UTL_SyncReference_ChangeNotifyResolver(int loaderId); // called by UTL_BurstLoader.cpp
bool UTL_SyncReference_ConnectPattern(int loaderId); // called by digital driver
void UTL_SyncReference_DisconnectPattern(); // called by digital driver
void UTL_SyncReference_GlobalResolve(); // called by PWTResolver
bool UTL_SyncReference_LineAllocationReport(unsigned int syncRefId);
bool UTL_SyncReference_PatternTriggerReport(const UTL::StringS& onStartSubFlowName);

void UTL_NotifySyncRefMapping(int patid, int syncrefid, const std::vector<UTL_PatternTrigger>& trigger);
void UTL_TimesetLookupDebugDump(unsigned int cpgid, FILE* file, int indent);

bool UTL_PatternTask(int task, unsigned int id, int data=0); // task is UTL_PatternTask

           // DCV support
int UTL_Execute3rdPartyDiag(int action, const char *lib_name, const char *task_name, const char *hw_type_name, const utl_IPinML& ipins);

void UTL_ExecuteHardwareTool(const char *name);

bool UTL_GetDigitalBurstSelfSufficiency();	// Indicated is Burst is executed self-sufficiently or not
bool UTL_ExecMsdiBurst(const char *pat_name_str, const char* start_label_str,  int ignore_count,  bool enable_dlog);

struct UTL_PDFailsStruct {

    std::vector<unsigned *> Data;			// packed data sorted by pin or fail cycle index
    std::vector<int> DataLen;				// length of packed data array in four byte words
    std::vector<unsigned> WordSize;			// number of four byte words per element (pins or cycles)
    std::vector<unsigned> CycleCount;			// number of fail cycles collected
    std::vector<unsigned *> FailCycles;			// array of fail cycles
    std::vector<int> FailLen;				// length of fail cycle array in four byte words
    std::vector<UTLDigitalSlice> FailSlice;             // array of digital slice

    void clear()
    {
	Data.clear();
	DataLen.clear();
	WordSize.clear();
	CycleCount.clear();
	FailCycles.clear();
	FailLen.clear();
        FailSlice.clear();
    }
    void resize(int num_slice)
    {
	Data.resize(num_slice, NULL);
	DataLen.resize(num_slice, 0);
	WordSize.resize(num_slice, 0);
	CycleCount.resize(num_slice, 0);
	FailCycles.resize(num_slice, NULL);
	FailLen.resize(num_slice, 0);
        FailSlice.resize(num_slice, UTLDigitalSlice(-1,0));
    }
};




bool UTL_GetPinModes(int pgid, int site, UTL_DRV_MODE &drv_mode, UTL_CMP_MODE &cmp_mode, UTL_DIFF_MODE &diff_mode, UTL_MUX_MODE &mux_mode);
bool UTL_PatDebugFails(int pgid, int site, const char *thread, int max_execs, bool pin_pack, unsigned start_cycle, unsigned nfails, UTL_PDFailsStruct &info, unsigned int ignore_count);


enum UTL_DebugToolCmd {
    UTL_DebugToolNone,
    UTL_DebugToolCollectOnly,
    UTL_DebugToolColectAndExecute,
    UTL_DebugToolGetCellId,
};

void UTL_PatDebugDigitalSetFlag(const UTL::DigitalFlagS& Flag, const UTL::BoolM& Value);
void UTL_PatDebugDigitalReadFlag(const UTL::DigitalFlagS& Flag, UTL::BoolM &Value, const UTL::BoolM& SimulatedValue);

						// Control of the UTLDriverManager DriverMode
void UTL_SetDriversToValidate();
void UTL_SetDriversToExecute();

// Capture tool support
bool UTL_WFCaptureSave(int pgid, unsigned int id);
bool UTL_WFCaptureRestore(unsigned int id);
bool UTL_WFCaptureExecResponse(int pgid, unsigned int id);
bool UTL_WFCaptureExecScope(int pgid, unsigned int id);
bool UTL_WFCalcProgress(int pgid, unsigned int id);

// Concurrent Test methods
void UTL_CTestValidationContext(const bool isValidationContext, const int CTestId=-1, const char *cTestName="", const int sectionCount=0, const std::vector<const char *> &sectionNames=std::vector<const char*>());
bool UTL_CTestStartOfTestGroup(const char *testGroupName, int pgid);
void UTL_CTestEndOfTestGroup();
void UTL_CTestSetActiveSection(int activeSectionIndex);
bool UTL_CTestValidatePins(int pgid, std::string debugInfo="", bool suppress_error=false);
bool UTL_CTestValidatePins(UTL::PinML Pins, std::string debugInfo="", bool suppress_error=false);
bool UTL_CTestIsPinInContext(int pgid);

// serdes
const char *UTL_GetSerdesPinSyncWord(int pgid);

// AliasMap driver events
bool UTL_AliasGroupAvailabilityCheck(int amId, int grpIdx, std::string &grpAvailStr);

// Enable/Disable Capture First Fail Cycle at runtime.  Currently called by PlotTool runtime support.
void UTL_SetCaptFirstFailCycle(bool flag);

struct UTL_LoadBoardStruct 
{
    UTL_LoadBoardStruct() : Prefix(0), PartNumber(0), Variation(0) {}

    unsigned int Prefix;
    unsigned int PartNumber;
    unsigned int Variation;
    std::string Revision;
    std::string SerialNumber;
    std::string Date;
};

UTL_LoadBoardStruct UTL_ReadLoadBoardInfo();

// Support function for obtaining partner pins supplied by the physical driver
bool UTL_GetMuxPartnerPins(UTL::PinM pin, UTL::SITE site, std::vector<UTL::PinM>& partnerPinsVector, UTL::PinM& masterPin); 

/// Return true if VT is enabled and not suspended
bool UTL_IsVirtualTestActive();

// Support function for validating test pins to have digital drivers associated with them
bool UTL_ValidateTestPins(const UTL::PinML &pins);

// class forward declaration (/vobs/idrivers/include/dev/UTLDeviceSetupSupport.h)
class UTL_DeviceSetupStruct;

bool UTL_DeviceSetup_PinLevels   (const UTL::PinML& pins, const UTL_DeviceSetupStruct& setupData);
bool UTL_DeviceSetup_PinModes    (const UTL::PinML& pins, const UTL_DeviceSetupStruct& setupData);
bool UTL_DeviceSetup_Pattern     (const UTL::PinML& pins, const UTL_DeviceSetupStruct& setupData);
bool UTL_DeviceSetup_ForceV      (const UTL::PinML& pins, const UTL_DeviceSetupStruct& setupData);
bool UTL_DeviceSetup_CBit        (const UTL::PinML& pins, const UTL_DeviceSetupStruct& setupData);
bool UTL_DeviceSetup_Delay       (const UTL::PinML& pins, const UTL_DeviceSetupStruct& setupData);
bool UTL_DeviceSetup_FunctionCall(const UTL::PinML& pins, const UTL_DeviceSetupStruct& setupData);
bool UTL_DeviceSetup_Connect     (const UTL::PinML& pins, const UTL_DeviceSetupStruct& setupData);

// Fixture calibraation 
UTL::TMResultM UTL_CalibrateFixture(const UTL::PinML& pins, const UTL::StringS& FileName, const UTL::BoolS& LoadFromFile);

// ---------------------------------------------------------------------------

// Simple safe context to set/clear the ProtectSureTestAPI variable in case of exceptions.
class UTL_ProtectSureTestAPIContext
{
public:
    UTL_ProtectSureTestAPIContext();
    ~UTL_ProtectSureTestAPIContext();
};

// ---------------------------------------------------------------------------

// Used to track if this instance is in serial execution mode 
void UTL_SetWithinInstanceBlock(const std::string& label, const bool isWithinBlock);
bool UTL_GetWithinInstanceBlock();

// Use to track whether the instance has access to the resource type
enum class OwnershipResource {
    GPIB,
    SDUPower,
    DUTBus,
    DMM,
    EEPROM,
    AnalogCalBus,
    _MoonAlignment,
    _UpdateMasterClock,
    _GxTraining
};

void UTL_SetOwnershipContext(std::set<OwnershipResource> const & resources);
void UTL_ResetOwnershipContext(std::set<OwnershipResource> const & resources);
bool UTL_HaveOwnership(OwnershipResource resource);
bool UTL_ValidateInstanceContext(OwnershipResource resource);
void UTL_GenInstanceContextError(const std::string& api, OwnershipResource resource);

#endif		//  UTLMODELINTERFACE_H
