#pragma once
// ***************************************************************************** 
// File: UTL_GenBurstExec.h
// API definition for Generic Burst Execution object
//
// As part of the UnisonDigital project we combined the VLSI and MSDI use models
// into a single model. The designed called out building out the MSDI use model
// to support the VLSI features. In that the EVO_Thread object was removed and
// the EV_PatternBurst object was put in to replace it. The MSDI Pattern execution
// supported execution of Patterns (not Pattern Bursts). The UnisonDigital design
// calls for both. The MSDI implementation of the PatternBurst used an object called
// EV_DmsdExec for the Pattern execution inteface to the Model Interface.
//
// For UnisonDigital the Pattern Exec functions were split into two, one for the
// use model validation and one for the interface to the Model Interface. The
// use model capabilities were put directly into the EV_PatternBurst and
// EV_PatternBurstRow classes. The interface to the Model Interface is put
// into the following objects which are all Virtual Memory based instead of
// Shared Memory as their predecessors were.
//
// The classes are composed of a Generic Burst Executive, a Pattern Setup scoped
// class, and a Global Manager class. The Generic Burst Executive  performs all
// run-time specific tasks that are common to the Physical drivers. The Pattern
// Setup scoped object manages the set of Generic Burst Executives for the 
// parent EVO_PatSetup object. The Global Manager class manages all the Pattern
// Setup scoped objects.
// ***************************************************************************** 

#include "dev/UTLCommonBurstTypes.h"
#include "PatSetup.hxx"

#include "UnisonInclude.h"
#include "UTLCommonDigitalSupport.h"
#include <vector>

class UTL_PatternBurstExec;
class UTL_PSBurstManager;
class UTL_BurstManager;
class UTL_JSRIManager;

// ***************************************************************************** 

struct UTLCycleInfo {
    unsigned int Cycle;
    int Vec;
    int64_t CycleStart;
    int64_t CycleEnd;
};

// ***************************************************************************** 
// UTL_PSBurstRTV class
// The UTL_PSBurstRTV caches and maintains a set of global fields that can change
// dynamically during execute (RTV) by the Pattern execution drivers. 

class UTL_PSBurstRTV {
	public:
		UTL_PB_RTVFlags GetFlags() const;		// flags indicating what has changed since last submittal to SetDriverFields
		unsigned int GetBurstId() const;
		int GetTask() const;
		unsigned int GetIgnoreCount(int slice_index = 0) const;
		unsigned int GetStopCount(int slice_index = 0) const;
		int GetPatternRow() const;
		UTL::DIGITAL_COLLECT_MODE GetDlogMode() const;
		int GetDlogCollectionSize() const;
		unsigned int GetKeepAlivePattern() const;
		bool GetCaptFirstFailCycle() const;
                int GetNumSlices() const;
                int GetRefSliceIndex() const;
                unsigned int GetMTDEndCycle(int slice_index, int cycle) const;
			// Get the ActiveSites at Activate call
                const UTL::Sites &GetBurstActiveSites() const;

		void DumpData(FILE *file, int indent) const;

		void Reset(EVO_PatSetup *setup = NULL);			// reset all parameters to default
			// SetKeepAlivePattern comes between Pattern Bursts
		void SetKeepAlivePattern(unsigned int pat_id);
			// SetDriverFields is submitted by Execute of Pattern Exec object - first
		bool SetDriverFields(unsigned int burst_id, int task, bool dlog_enable, bool has_scan);
		bool SetDriverFields(unsigned int burst_id, int task, bool dlog_enable, bool has_scan, unsigned int ignore_count, UTL::DIGITAL_COLLECT_MODE dlog_mode, int size);
			// SetExecFields is submitted by Execute method of Pattern Exec object - second
		bool SetExecFields(unsigned int ignore_count, unsigned int stop_count, int pat_row);
		void SetCaptFirstFailCycle(bool flag);
		int GetTransactionCount() const;

		friend class UTL_BurstManager;
	private:
		UTL_PB_RTVFlags Flags;
		unsigned int BurstId;
		int Task;
		std::vector<unsigned int> IgnoreCount;			// one per slice
		std::vector<unsigned int> StopCount;			// one per slice
		int PatRow;
		UTL::DIGITAL_COLLECT_MODE DlogMode;
		int DlogSize;
		unsigned int ActiveKAP;
		bool CaptFirstFailCycleValid;
		bool CaptFirstFailCycle;

		unsigned int DriverQueuedKAP;
		std::vector<unsigned int> DriverIgnoreCount;		// one per slice
		bool QueuedCaptFirstFailCycle;
                int RefSliceIndex;					// Reference slice index
                std::vector<double> SliceMulti;				// array of multipliers per slice
                std::vector<int> SliceDomainRatio;			// array of domain ratios per slice
                std::vector<int> SliceDataRatio;			// array of data ratios per slice
                UTL::Sites BurstActiveSites;				// Captured at Activate
		int TransactionCount;


                void ConfigureMTD(EVO_PatSetup *setup);
		void SetDatalogFields(bool enable, bool has_scan, UTL::DIGITAL_COLLECT_MODE mode = UTL::DIGITAL_COLLECT_MODE(-1), int size = 0);
		UTL_PSBurstRTV();					// private
		~UTL_PSBurstRTV();					// private
		UTL_PSBurstRTV(const UTL_PSBurstRTV &);			// private
		UTL_PSBurstRTV &operator = (const UTL_PSBurstRTV &);	// private
};


// ***************************************************************************** 
// UTL_GenBurstExec class
// The UTL_GenBurstExec represents the a single Slice of the Patterns that are
// being executed in the Burst. The UTL_GenBurstExec is called to interchange
// with it's specific DigitalType driver to execute setup and result processing
// tasks as well as supply the correct contextual data to the driver tasks.

class UTL_GenBurstExec {
	public:
		UTL_GenBurstExec();
		~UTL_GenBurstExec();
	private:

		UTL_GenBurstExec(const UTL_GenBurstExec &);			// disable
		UTL_GenBurstExec &operator = (const UTL_GenBurstExec &);	// disable
};

// ***************************************************************************** 
// UTL_PatternBurstExec class. 
// A UTL_PatternBurstExec represents all the Burst setups within a Pattern. There
// can be multiple Execs per Pattern based off:
// - Digital Type
// - Data Ratio
// - Multi Time Domains
// The UTL_PatternBurstExec is composed of 1 to n instances of UTL_GenBurstExec classes
// that are used to supply use model setups and services for setting up a Pattern/Burst
// execution. Typically the UTL_PatternBurstExec class deals with the infrastructure setup 
// and result tasks as well as sequencing the UTL_GenBurstExec to do their tasks.

typedef std::map<unsigned int, std::pair<int, std::map<short, std::pair<int, std::set<std::pair<short, int> > > > > > UTL_ScanFailSortInfo;

class UTL_PatternBurstExec {
	public:
		enum ExecType {
			InvalidType,			// Undefined
			BurstType,			// EV_PatternBurst
			PatternType,			// EV_PatternListRow
			LabelType			// Pattern Label
		};
		UTL_PatternBurstExec(UTL_PSBurstManager &parent, const char *name, int id);
		virtual ~UTL_PatternBurstExec();

		const char *GetExecStr() const;
		EVO_PatSetup *GetPatSetup() const;
		unsigned int GetGlobalID() const;		// this will return ExecID and PatSetupID in a single number
		int GetTransactionCount() const;
		UTL_PSBurstManager *GetParent() const;
		void SetExecType(ExecType type);
		ExecType GetExecType() const;

	// Model Support
		virtual unsigned int GetLoader() const = 0;
		unsigned int GetNameSpace() const;
		// Slice support
		UTLDigitalSliceIter GetDigitalSliceIter() const;
		int GetNumDigitalSlices() const;
		int GetNumDomains() const;
		int GetDomainId(int domainIdx) const;
		UTL::StringS GetDomainName(int domainIdx) const;
		UTL::StringS GetDomainGroupName(int domainIdx) const;
		int GetPeriodRatio(int domainIdx) const;
		int GetDomainRatio(int domainIdx) const;
		int GetNumDataRatio(int domainIdx) const;
		int GetDataRatio(int domainIdx, int dataRatioIdx) const;
		// Burst / Pattern information
		const UTL::PinML GetPins() const;
		const UTL::PinML GetPins(const UTLDigitalSlice& digSlice) const;
		const UTL::PinML GetScanPins(const UTLDigitalSlice& digSlice) const;
		const UTL::PinML GetDspPins(const UTLDigitalSlice& digSlice, const UTL_DSP_TYPE dsp_type) const;
		UTLDigitalSlice GetPinContext(int pin) const;
		bool HasJSRIUsage() const;
		virtual int GetNumRows() const = 0;
		virtual unsigned int GetPattern(int row) const = 0;
		virtual unsigned int GetPatternCycles(int row) const = 0;
		virtual UTL_PB_ROW_STATUS_FLAGS GetFlags(int row) const = 0;
		virtual unsigned int GetEntryLabel(int row) const = 0;
		virtual unsigned int GetExitLabel(int row) const = 0;
		virtual int GetReferenceDomainId() const = 0;
		virtual int GetNumPatternRow() const = 0;
		virtual int GetPatternRow() const = 0;
		virtual unsigned int GetIgnoreCount(const UTLDigitalSlice& digSlice) const = 0;
		virtual unsigned int GetStopOnCount(const UTLDigitalSlice& digSlice) const = 0;
		virtual bool GetCaptFirstFailCycle() const = 0;
		virtual bool GetUserInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, unsigned int& Pat, unsigned int& vec, double& time, int& scanBit, int& scanRegister) const = 0;
		virtual bool GetUserInfo(const UTLDigitalSlice& digSlice, const double time, unsigned int& Pat, unsigned int& vec, unsigned int& cycle) const = 0;
		virtual bool GetMTDInfo(const UTLDigitalSlice& digSlice, const std::vector<unsigned int> &cycles, std::vector<UTLCycleInfo> &values) const = 0;
		virtual bool GetScanInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, int& scanBit, int& scanRegister) const = 0;
		virtual UTL_PB_STATUS_FLAGS GetBurstStatus() const = 0;
		// support for the generic layer
		virtual bool GetSegmentInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, EV_VSegData &Data) const = 0;
                virtual bool GetSegmentInfo(const UTLDigitalSlice& digSlice, EV_Plid plid, EV_VSegData &Data) const = 0;
		virtual bool GetSegmentInfo(const UTLDigitalSlice& digSlice, int64_t refTime, EV_VSegData &Data) const = 0;
		virtual int64 FindStringInField(int domainId, const char *str, ev_FindInField field, int64 reftime, int forward, int case_sensitive) const = 0;
		virtual bool GetSegmentVectorMap(const UTLDigitalSlice& digSlice, int64 start_tic, int64 end_tic, EV_VSegVectorMap &VectorMap) const = 0;	
		virtual bool GetSegmentErrorData(const UTLDigitalSlice& digSlice, EV_SegErrorData &ErrData) const = 0;
		virtual int GetSegmentPeriodInfo(const UTLDigitalSlice& digSlice, int64 &MinPer, int64 &MaxPer) const = 0;
                virtual bool ScanFailSimulate(const UTLDigitalSlice &slice, int len, const UTL_ScanFailSortInfo &trans_lu, std::vector<int> &pid_lu, std::vector<int> &vec_lu, std::vector<int> &sreg_lu, std::vector<int> &sbit_lu) const = 0;
                virtual bool SimulateExecution(const UTLDigitalSlice& digSlice, int pat_row, unsigned int &cycles, UTL::Pattern &pat, int &offset) const = 0;

                bool ProcessScanFails(const UTLDigitalScanFailCache &fails, UTL::DigitalScanInfoStruct &rec) const;

		bool HasKeepAliveReference() const;
		unsigned int GetKeepAlivePattern() const;
		bool GetFullExecutionInfo(unsigned int& numCycles, UTL::Pattern& pat, unsigned int& vec) const;		// return ReferenceSlice information
		bool GetFullExecutionInfo(const UTLDigitalSlice &slice, unsigned int& numCycles, UTL::Pattern& pat, unsigned int& vec) const;
		void SetLastBurstCycleCount(UTL::SITE site, unsigned int count);
		unsigned int GetLastBurstCycleCount(UTL::SITE site) const;
		void SetErrorStatus(UTL_PB_EventType event);

		// Events going down
		bool Evaluate();						// Evaluate memory needs
		bool Allocate();						// Allocate any memory to execute the burst
		bool ExecPrep();						// Get ready to execute
		bool Execute(int task, bool dlog_enable);			// Execute
		bool Execute(int task, bool dlog_enable, unsigned int ignore_count, UTL::DIGITAL_COLLECT_MODE dlog_mode, int size);
		void DebugDump(FILE *file, int indent);				// Dump my data to specified file
	protected:
		std::string Name;						// PatternBurst name, Pattern name, or Pattern.Label name
		UTL_PSBurstManager *Parent;					// pointer back to Parent.
		EVO_PatSetup *PatSetup;						// pointer to parent PatternSetup
		int ExecID;							// my index in PatSetup lookup
		ExecType Type;							// type of burst
		int RefPatID;							// reference Pattern identifier
		unsigned int NCycles;						// total number cycles in the burst
		EVO_TIPattern *EndPattern;					// ending Pattern object
		std::vector<int> EndVec;					// ending vector of Pattern per slice
                std::vector<unsigned int> EndCycles;				// ending cycles per slice
		int TransactionCount;						// Transaction count of use model object
		EVO_TIPattern *CachedKAP;					// Last value of the Keep Alive Pattern
		std::vector<UTL_GenBurstExec *> Slice;				// indexed by Slice index
		UTL::UnsignedM LastCycleCount;					// should this be by slice?
		bool HasScan;							// true if scan patterns are being executed by burst
		bool HasJSRI;							// true if patterns with JSRI or CJSRI are being executed by burst

		bool ExecValid() const;
		virtual bool ValidSetup() = 0;
		virtual void DumpData(FILE *file, int indent) = 0;
		virtual bool CheckModifierSetup() = 0;

		UTL_PatternBurstExec();						// disable
		UTL_PatternBurstExec(const UTL_PatternBurstExec &);		// disable
		UTL_PatternBurstExec &operator = (const UTL_PatternBurstExec &);// disable
};

// ***************************************************************************** 
// UTL_PSBurstManager class
// The UTL_PSBurstManager class represents all Pattern and PatternBurst based
// executions for a single PatternSetup. Once a PatternSetup is made active,
// all burst Activation and Validation goes through this class. Each instance
// of this class contains a string based lookup of a UTL_PatternBurstExec
// class based on:
// - PatternBurst name
// - Pattern name (execute from first vector)
// - Pattern.Label (execute for Label within Pattern)

class UTL_PSBurstManager {
	public:
		UTL_PSBurstManager(const char *setup_name = NULL);
		~UTL_PSBurstManager();

		void SetPS(const char *name);
		const char *GetName() const;					// get parent PatternSetup name

		UTL_PatternBurstExec *GetExec(int ExecID) const;		// get the BurstExec from the ExecId
		UTL_PatternBurstExec *GetExec(const char *ExecStr) const;	// get the BurstExec from the exec string
		UTL_PatternBurstExec *GetActiveExec() const;			// get the last executed BurstExec
		unsigned int  Activate(const char *ExecStr, const char *method_name, int task, bool dlog_enable);
		unsigned int  Activate(const char *ExecStr, const char *method_name, int task, bool dlog_enable, unsigned int ignore_count, UTL::DIGITAL_COLLECT_MODE dlog_mode, int size);
		unsigned int  Validate(const char *ExecStr, const char *MethodName);
		unsigned int SetKeepAlivePat(const UTL::Pattern &pattern);	// will return ID of UTLPatternSupport class
		UTL::Pattern GetKeepAlivePat() const;
		void SetCaptFirstFailCycle(bool flag);
		bool GetCaptFirstFailCycle() const;
		void SetJSRIAddressAndLabelId(const UTL::StringM& labelM, const UTL::IntM &labelIdM);
		UTL::StringM GetJSRIAddress() const;
		bool IsSingleValueJSRI() const;
		UTL::StringS GetJSRILabel() const;
		UTL::IntS    GetJSRILabelId() const;
		UTL::StringS GetJSRILabel(UTL::SITE site) const;
		UTL::IntS    GetJSRILabelId(UTL::SITE site) const;
		void SetActive();						// will do any setup needed to start a new PatSetup
		const EVO_PatSetup *GetPatSetup() const;

		friend class UTL_PatternBurstExec;
		friend class UTL_PBExec;
		friend class UTL_PRExec;
	private:
		std::string ParentName;						// So we can look it up and see it got deleted or renamed under us
		EVO_PatSetup *Parent;						// Pointer to parent EVO_PatSetup
		std::vector<UTL_PatternBurstExec *> Execs;			// List of execs sorted by ExecID
		std::map<std::string, int> ExecLU;				// Lookup of UTL_PatternBurstExec name to ExecID
		UTL_PatternBurstExec *ActiveBurst;				// Currently active exec for callback
		int TransactionCount;
		UTL_JSRIManager *JSRIManager;

		UTL_PatternBurstExec *ResolveBurst(const char *ExecStr, const char *MethodName);
		void UpdateJSRISingleValue();
		void Zap();
		UTL_PSBurstManager(const UTL_PSBurstManager &);			// disable
		UTL_PSBurstManager &operator = (const UTL_PSBurstManager &);	// disable
};

// ***************************************************************************** 
// UTL_BurstManager class
// The UTL_BurstManager class is a singleton that contains all PatternBurst interfaces
// to the driver layer for the complete program. This class is composed of an array of
// UTL_PSBurstManager classes indexed by the PatternSetupID.

class UTL_BurstManager {
	public:
		static UTL_BurstManager *instance();
		static void ResetOnProgramStart();				// reset all UTL_BurstManager's run-time parameters to default

		void SetActive(unsigned int setup_id);
		UTL_PSBurstManager *GetActivePatSetup() const;
		UTL_PSBurstManager *GetPatSetup(unsigned int exec_id) const;
		UTL_PatternBurstExec *GetBurstExec(unsigned int exec_id) const;

		bool EvaluateBurst(const EVO_PatSetup &setup, const char *burst_name);
		bool AllocateBurst(const EVO_PatSetup &setup, const char *burst_name);
		bool PrepareBurst(const EVO_PatSetup &setup, const char *burst_name);
		void DumpBurst(const EVO_PatSetup &setup, const char *burst_name, FILE *file, int indent);
		void DumpActiveBurst(FILE *file, int indent);

		UTL_PSBurstRTV &GetRTVCache();
	private:
		UTL_PSBurstManager *ActivePatSetup;				// Currently active PatSetup for callback
		int BMIndex;							// Index into BM array
		UTL_PSBurstRTV RTVs;						// Burst RTV variables

		UTL_PSBurstManager *AllocatePatSetup(unsigned int setup_id);
		void Reset();							// reset all run-time parameters to default
		UTL_BurstManager(int index = 0);				// private
		~UTL_BurstManager();						// private
		UTL_BurstManager(const UTL_BurstManager &);			// disable
		UTL_BurstManager &operator = (const UTL_BurstManager &);	// disable
		friend class UTL_PSBurstManager;
};


