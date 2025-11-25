#pragma once
// ***************************************************************************** 
// File: utl_ParSearch.h
// API definition for parallel input search object.
//
// The current version of EVO_Search serializes the sites which is no longer
// acceptable in the massive multisite market. The reason EVO_Search was not
// converted to parallel was because the interface in enVision went to the TPA
// and required the expressions that were being manipulated were broken into
// multisite expressions including all expressions dependent upon them. This would
// have a large impact on the normal program execution.
//
// In Unison the TPA is no longer present and there is a common driver interface
// to all instruments in it's place. It is now probable to manage the Active sites
// and re-execute the Reduced MCL as needed to accomplish the desired behavior.
// For performance reasons we will want all sites that can be updated together
// are updated together. That means the execution must dynamically break sites
// apart during execution as it is determined that the sites are diverging.
//
// The intention is to support the same standard 6 algorithms that are supported
// by EVO_Search but drop the custom handlers for MicroFlows and Post Process
// actions that are enVision specific. EVO_Search is based in Shared Memory due
// legacy reasons. That is no longer required and it is preferred that the replacement
// is virtual memory based to give us access to standard tools. So a separate
// object structure is being created for this new solution.
// ***************************************************************************** 

#include "BaseObjSupport.h"
#include <vector>

// The utl_ParSearchGroup class stores the information for a group of sites
// that are currently at the same conditions in the search. At the beginning
// of the search there will be a single group representing Active sites at
// the start of the search. At each point of the search it is possible that the
// current group/s will break into two (one for pass and one for fail).
class utl_ParSearchGroup {
	public:
		utl_ParSearchGroup();
		utl_ParSearchGroup(const utl_ParSearchGroup &);
		~utl_ParSearchGroup();

		utl_ParSearchGroup &operator = (const utl_ParSearchGroup &);
		friend class utl_ParSearch;
	private:
		bool Active;		// When true this group will get executed
		UTL::SITE FSite;	// First site in group
		int Current;		// current execution point
		int LastPass;		// last passing point
		int LastFail;		// last failing point
		double CurrentVal;	// current execution point
		double LastPassVal;	// last passing point
		double LastFailVal;	// last failing point
		double CurrentFP;	// floating point current value
		UTL::Sites SiteGroup;	// current group of sites

		void SetPassFail(bool pf)
		{
			if (pf) {
				LastPass = Current;
				LastPassVal = CurrentVal;
			}
			else {
				LastFail = Current;
				LastFailVal = CurrentVal;
			}
		}
		void SetInitial(const UTL::Sites &sites, int val = 0)
		{
			Active = true;
			SiteGroup = sites;
			FSite = *(sites.Begin());
			SetCurrent(val);
			LastPass = LastFail = -1;
			LastPassVal = LastFailVal = UTL::UTL_VOID_VALUE;
		}
		void SetLastPassMinusOffset(int offset)
		{
			if (LastPass >= offset) {
				Current = LastPass - offset;
				CurrentFP = Current;
			}
			else if (LastPass >= 0) {
				Current = 0;
				CurrentFP = Current;
			}
			Active = true;
		}
		void SetLastFailMinusOffset(int offset)
		{
			if (LastFail >= offset) {
				Current = LastFail - offset;
				CurrentFP = Current;
			}
			else if (LastFail >= 0) {
				Current = 0;
				CurrentFP = Current;
			}
			Active = true;
		}
		void SetCurrent(double val)
		{
			CurrentFP = val;
			Current = int(val + 1e-12);
		}
};

class utl_ParSearch : public utl_BasicObj {
	public:
	// Definition
		utl_ParSearch();
		utl_ParSearch(const utl_ParSearch &);
		utl_ParSearch(const char *name);
		utl_ParSearch(const char *name, const utl_ParSearch &);
		virtual ~utl_ParSearch();

		utl_ParSearch &operator = (const utl_ParSearch &);
		bool operator == (const utl_ParSearch &) const;
		bool operator != (const utl_ParSearch &) const;
		// Setup services
		bool Ready() const;
		const char *GetName() const;
		UTL::Axis GetAxis() const;
		void SetAxis(const UTL::Axis &axis);
		int GetNumSteps() const;
		int GetNumDependents() const;
		int GetNumGroups() const;
		int GetAxisTC() const;
		bool HasSharedResources() const;
		// Algoritm based Search
		UTL::SearchErrorsM Execute(const UTL::SearchAlgorithmS& algorithm);
		// Application controlled Search 
		bool ReadySearch();
		UTL::SearchErrorsS ExecuteStep(int step);
		UTL::SearchErrorsM ExecuteStep(const UTL::IntM &step);
		void Restore(bool axis_only = false);
	// Results
		UTL::IntM GetPresentStep() const;
		UTL::IntM GetLastPassStep() const;
		UTL::IntM GetLastFailStep() const;
		UTL::FloatM GetValue() const;
		UTL::FloatM GetLastPass() const;
		UTL::FloatM GetLastFail() const;
	// Lookup
		static utl_ParSearch *FindSearch(const char *);
	// Misc
		virtual const UTL::StringS GetText() const;
		virtual void Print() const;
		virtual void CopyContent(const utl_BasicObj &ot);
		virtual void Reclaim();
		virtual bool VMEqual(const utl_BasicObj &) const;
		virtual const char *GetVMName() const;
	private:
		std::string Name;				// name of search object
		UTL::Axis ActiveAxis;				// Axis definition
		bool IsDirty;					// Dirty flag
		bool IsReady;					// Set to true when search is ready to execute
		bool NeedStart;					// Set to true when search is ready to start again
		bool DoSerialize;				// Set to true when searching shared resource parameters
		UTL::Sites RestoreSites;			// starting sites
		int NumGroups;					// current used number of groups
		std::vector<utl_ParSearchGroup> Groups;		// site groups
		int NumSteps;
		double StepDelta;
		double EndStep;
		UTL::BoolM InitState;				// state of first test
		void *Mcl;					// hidden implementation
		void *IAxis;					// hidden implementation
		int AxisTC;					// transaction count for axis - used for dirty system
                UTL::SearchErrorsM SearchResult;                // search result

		bool CheckAxis() const;
		bool Resolve() const;
		bool StartSearch();
		void LoadPoint();
		UTL::BoolM ExecPoint();
		void ProcessState(const UTL::BoolM &state);
		bool Split(const UTL::BoolM &state);
		void ExecBinary(UTL::SearchErrorsM &errors);
		void ExecLinear(UTL::SearchErrorsM &errors, int max_num_points, int phase = 0);
		void ExecLinearToState(bool state, UTL::SearchErrorsM &errors);
};

