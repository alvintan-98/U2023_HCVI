// ***************************************************************************** 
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

#include "TestProg.hxx"
#include "MasterCellList.hxx"
#include "Axis.hxx"
#include "RunTimeData.hxx"

#include "UTL_ParSearch.h"
#include "include/user/UnisonInclude.h"
#include "UTL_TestInterfaceSupport.h"
#include "utl_ObjectAccessor.h"
#include "UTL_UTest.h"
#include "UnisonErrors.h"

// ***************************************************************************** 

utl_ParSearchGroup::utl_ParSearchGroup(): 
	Active(true), FSite(NO_SITES), Current(-1), LastPass(-1), LastFail(-1), CurrentVal(0.0), LastPassVal(0.0), LastFailVal(0.0), CurrentFP(0.0), SiteGroup()
{
}

utl_ParSearchGroup::utl_ParSearchGroup(const utl_ParSearchGroup &ot) :
	Active(ot.Active), FSite(ot.FSite), Current(ot.Current), LastPass(ot.LastPass), LastFail(ot.LastFail), CurrentVal(ot.CurrentVal), 
	LastPassVal(ot.LastPassVal), LastFailVal(ot.LastFailVal), CurrentFP(ot.CurrentFP), SiteGroup(ot.SiteGroup)
{
}

utl_ParSearchGroup::~utl_ParSearchGroup()
{
	Active = false;
}

utl_ParSearchGroup &utl_ParSearchGroup::operator = (const utl_ParSearchGroup &ot)
{
	Active = ot.Active;
	FSite = ot.FSite;
	Current = ot.Current;
	LastPass = ot.LastPass;
	LastFail = ot.LastFail;
	CurrentVal = ot.CurrentVal;
	LastPassVal = ot.LastPassVal;
	LastFailVal = ot.LastFailVal;
	CurrentFP = ot.CurrentFP;
	SiteGroup = ot.SiteGroup;
	return *this;
}

// ***************************************************************************** 

utl_ParSearch::utl_ParSearch() : utl_BasicObj(UTL::OBJ_SEARCH),
	Name(), ActiveAxis(), IsDirty(true), IsReady(false), NeedStart(true), RestoreSites(), DoSerialize(false),
	NumGroups(0), Groups(), NumSteps(0), StepDelta(0), EndStep(0.0), InitState(false), IAxis(NULL), Mcl(NULL), AxisTC(-1), SearchResult(UTL::SEARCH_NO_ERRORS)
{
}

utl_ParSearch::utl_ParSearch(const utl_ParSearch &ot) : utl_BasicObj(UTL::OBJ_SEARCH),
	Name(), ActiveAxis(ot.ActiveAxis), IsDirty(true), IsReady(false), NeedStart(true), RestoreSites(), DoSerialize(false),
	NumGroups(0), Groups(), NumSteps(0), StepDelta(0), EndStep(0.0), InitState(false), IAxis(NULL), Mcl(NULL), AxisTC(-1), SearchResult(UTL::SEARCH_NO_ERRORS)
{
	CheckAxis();
}

utl_ParSearch::utl_ParSearch(const char *name) : utl_BasicObj(UTL::OBJ_SEARCH),
	Name((name != NULL) ? name : ""), ActiveAxis(), IsDirty(true), IsReady(false), NeedStart(true), RestoreSites(), DoSerialize(false),
	NumGroups(0), Groups(), NumSteps(0), StepDelta(0), EndStep(0.0), InitState(false), IAxis(NULL), Mcl(NULL), AxisTC(-1), SearchResult(UTL::SEARCH_NO_ERRORS)
{
	if ((name != NULL) && (strlen(name) > 0)) {
		utl_BasicObj *obj = utl_BasicObj::FindObj(name);
		if (obj != NULL) {
			char buff[8192];
			sprintf(buff, "Error. Attempt to create Search object named %s. There is already a %s object by that name.", name, utl_GetObjectTypeStruct(obj -> GetType()).my_name);
			UTL_ReportCriticalError(buff);
		}
		else
			utl_BasicObj::UpdateObjLookup(name, this);	
	}
}

utl_ParSearch::utl_ParSearch(const char *name, const utl_ParSearch &ot) : utl_BasicObj(UTL::OBJ_SEARCH),
	Name((name != NULL) ? name : ""), ActiveAxis(ot.ActiveAxis), IsDirty(true), IsReady(false), NeedStart(true), RestoreSites(), 
	NumGroups(0), Groups(), NumSteps(0), StepDelta(0), EndStep(0.0), InitState(false), IAxis(NULL), Mcl(NULL), DoSerialize(false), AxisTC(-1), SearchResult(UTL::SEARCH_NO_ERRORS)
{
	CheckAxis();
	if ((name != NULL) && (strlen(name) > 0)) {
		utl_BasicObj *obj = utl_BasicObj::FindObj(name);
		if (obj != NULL) {
			char buff[8192];
			UTL_ReportCriticalError(buff);
			sprintf(buff, "Error. Attempt to create Search object named %s. There is already a %s object by that name.", name, utl_GetObjectTypeStruct(obj -> GetType()).my_name);
		}
		else
			utl_BasicObj::UpdateObjLookup(name, this);	
	}
}

utl_ParSearch::~utl_ParSearch()
{
	if (Mcl != NULL) {
		delete ((::EV_Mcl *)Mcl);
		Mcl = NULL;
	}
	IAxis = NULL;
	if (Name.size() > 0)
		utl_BasicObj::UpdateObjLookup(Name.c_str(), NULL);
}

utl_ParSearch &utl_ParSearch::operator = (const utl_ParSearch &ot)
{
	ActiveAxis = ot.ActiveAxis;
	CheckAxis();
	IsDirty = true;
	NeedStart = true;
	NumSteps = 0;
	StepDelta = 0;
	return *this;
}

bool utl_ParSearch::operator == (const utl_ParSearch &ot) const
{
	return ActiveAxis == ot.ActiveAxis;
}

bool utl_ParSearch::operator != (const utl_ParSearch &ot) const
{
	return ActiveAxis != ot.ActiveAxis;
}

// Setup services
bool utl_ParSearch::Ready() const
{
	return IsReady;
}

const char *utl_ParSearch::GetName() const
{
	return Name.c_str();
}

UTL::Axis utl_ParSearch::GetAxis() const
{
	return ActiveAxis;
}

void utl_ParSearch::SetAxis(const UTL::Axis &axis)
{
	ActiveAxis = axis;
	AxisTC = -1;
	CheckAxis();
}

int utl_ParSearch::GetNumSteps() const
{
	if (IsReady == false)
		CheckAxis();
	return NumSteps;
}

int utl_ParSearch::GetNumDependents() const
{
	if (IsDirty)
		Resolve();
	int ncells = 0;
	if (Mcl != NULL) {
		ncells = ((EV_Mcl *)Mcl) -> NumOfRCells() - 1;
		if (ncells < 0)
			ncells = 0;
	}
	return ncells;
}

int utl_ParSearch::GetNumGroups() const
{
	return NumGroups;
}

int utl_ParSearch::GetAxisTC() const
{
	CheckAxis();
	return AxisTC;
}

bool utl_ParSearch::HasSharedResources() const
{
	return DoSerialize;
}

// Execution services
UTL::SearchErrorsM utl_ParSearch::Execute(const UTL::SearchAlgorithmS& algorithm)
{
	if (IsReady) {
		if (StartSearch()) {
			int ii;
                        SearchResult = UTL::SEARCH_NO_ERRORS;
			switch(algorithm) {
			case UTL::SEARCH_BINARY: {
				StepDelta = NumSteps;				// start to end is first transition
				EndStep = 0.5;					// make sure it goes to the minimum step
				ExecBinary(SearchResult);
				RunTime.SetActiveSites(RestoreSites);		// insure original sites are restored
				Restore(false);					// always restore the setup
				return SearchResult;
			}
			case UTL::SEARCH_LINEAR: {
				StepDelta = 1.0;				// step one step at a time
				ExecLinear(SearchResult, NumSteps, 0);
				RunTime.SetActiveSites(RestoreSites);		// insure original sites are restored
				Restore(false);					// always restore the setup
				return SearchResult;
			}
			case UTL::SEARCH_BIN_LIN: {
			// Binary / Linear search will search to 5% of the range using a binary algorithm
			// and then step back towards the starting condition and do a linear search in by
			// the minimum step. This is provides as a faster linear search for DUTs that have
			// histerisis.
				StepDelta = NumSteps;				// first step is the full range
				EndStep = (double)NumSteps / 20.0;		// 5% of range
				ExecBinary(SearchResult);
				for (ii = 0; ii < NumGroups; ii++) {		// back up to last state towards starting minus 3 steps for noise guardband
					if (InitState[Groups[ii].FSite] == true)
						Groups[ii].SetLastPassMinusOffset(3);	
					else
						Groups[ii].SetLastFailMinusOffset(3);	
				}
				StepDelta = 1.0;
				int nfine = ((NumSteps + 19) / 20) + 3 + 6;	// integer 5% + 3 for backup and 6 extra for extension on other side as a noise guardband
				ExecLinear(SearchResult, nfine, 1);
				RunTime.SetActiveSites(RestoreSites);		// insure original sites are restored
				Restore(false);					// always restore the setup
				return SearchResult;
			}
			case UTL::SEARCH_LIN_LIN: {
			// Linear / Linear search will search to 5% of the range using a linear algorithm
			// and then step back towards the starting condition and do a linear search in by
			// the minimum step. This is provides as a faster linear search for DUTs can only
			// change in a single direction.
				StepDelta = (double)NumSteps / 20.0;
				EndStep = NumSteps;
				ExecLinear(SearchResult, 21, 0);				// 20 + 1 for the final end point
				for (ii = 0; ii < NumGroups; ii++) {		// back up to last state towards starting minus 3 steps for noise guardband
					if (Groups[ii].Active) {
						if (InitState[Groups[ii].FSite] == true)
							Groups[ii].SetLastPassMinusOffset(3);	
						else
							Groups[ii].SetLastFailMinusOffset(3);	
					}
				}
				StepDelta = 1.0;
				RunTime.SetActiveSites(RestoreSites);		// insure original sites are restored
				int nfine = ((NumSteps + 19) / 20) + 3 + 6;	// integer 5% + 3 for backup and 6 extra for extension on other side as a noise guardband
				ExecLinear(SearchResult, nfine, 1);
				Restore(false);					// always restore the setup
				return SearchResult;
			}
			case UTL::SEARCH_PASS_TO_FAIL: {
				StepDelta = 1.0;
				EndStep = NumSteps;
				ExecLinearToState(false, SearchResult);		// search for first transition to fail
				RunTime.SetActiveSites(RestoreSites);		// insure original sites are restored
				Restore(false);					// always restore the setup
				return SearchResult;
			}
			case UTL::SEARCH_FAIL_TO_PASS: {
				StepDelta = 1.0;
				EndStep = NumSteps;
				ExecLinearToState(true, SearchResult);		// search for first transition to pass
				RunTime.SetActiveSites(RestoreSites);		// insure original sites are restored
				Restore(false);					// always restore the setup
				return SearchResult;
			}
			default:
				break;
			}
		}
		SearchResult = UTL::SEARCH_BAD_MEASURE;
		return SearchResult;
	}
	SearchResult = UTL::SEARCH_BAD_INPUT;
	return SearchResult;
}

bool utl_ParSearch::ReadySearch()
{
	return StartSearch();							// supplied for users of ExecuteStep.
}

UTL::SearchErrorsS utl_ParSearch::ExecuteStep(int step)
{
	// The ExecuteStep method is provided so application level code can define the algorithm and test sequence
	// but the Search object can provide the update of the Axis parameters and the loading of it's effect into
	// the hardware. This verision runs all Active sites the same.
	if (IsReady) {
		if (NeedStart)
			if (StartSearch() == false) {
				SearchResult = UTL::SEARCH_BAD_MEASURE;
				return SearchResult.GetScalarValue();
			}

		if ((step < 0) || (step > NumSteps)) {
			SearchResult = UTL::SEARCH_BAD_AXIS;
			return SearchResult.GetScalarValue();
		}

		if ((IAxis != NULL) && (Mcl != NULL)) {
			((EVO_Axis *)IAxis) -> Execute(step);
			((EV_Mcl *)Mcl) -> Execute(FALSE, FALSE);
			SearchResult = UTL::SEARCH_NO_ERRORS;
			return SearchResult.GetScalarValue();
		}
	}
	SearchResult = UTL::SEARCH_BAD_INPUT;
	return SearchResult.GetScalarValue();
}

UTL::SearchErrorsM utl_ParSearch::ExecuteStep(const UTL::IntM &step)
{
	// The ExecuteStep method is provided so application level code can define the algorithm and test sequence
	// but the Search object can provide the update of the Axis parameters and the loading of it's effect into
	// the hardware. This verision allows each site to be different but all sites with the same value are grouped
	// together and executed together.
	if (IsReady) {
		if (NeedStart)
			if (StartSearch() == false) {
				SearchResult = UTL::SEARCH_BAD_MEASURE;
				return SearchResult;
			}
		NumGroups = 0;
		SearchResult = UTL::SEARCH_NO_ERRORS;
		for (UTL::SiteIter s1 = UTL::ActiveSites.Begin(); !s1.End(); ++s1) {
			UTL::SITE site = s1.GetValue();
			int next_val = step[site];
			if ((next_val >= 0) && (next_val <= NumSteps)) {
				int which = -1;
				for (int ii = 0; ii < NumGroups; ii++) {
					if (Groups[ii].Current == next_val) {
						which = ii;
						Groups[ii].SiteGroup += site;
						break;
					}
				}
				if (which < 0) {
					which = NumGroups++;
					if (which >= Groups.size())
						Groups.resize(which + 1);
					Groups[which].Current = Groups[which].LastPass = Groups[which].LastFail = next_val;
					Groups[which].SiteGroup = site;
				}
			}
			else
				SearchResult[site] = UTL::SEARCH_BAD_AXIS;
		}
		if ((IAxis != NULL) && (Mcl != NULL)) {
			UTL::Sites save_sites = UTL::ActiveSites;
			for (int ii = 0; ii < NumGroups; ii++) {
				UTL::RunTime.SetActiveSites(Groups[ii].SiteGroup);
				((EVO_Axis *)IAxis) -> Execute(Groups[ii].Current);
				Groups[ii].CurrentVal = ((EVO_Axis *)IAxis)->GetVariance(0)->GetValue(ev_SiteNumber(Groups[ii].FSite));
				Groups[ii].LastPassVal = Groups[ii].LastFailVal = Groups[ii].CurrentVal;
				((EV_Mcl *)Mcl) -> Execute(FALSE, FALSE);
			}
			UTL::RunTime.SetActiveSites(save_sites);
			return SearchResult;
		}
	}
	SearchResult = UTL::SEARCH_BAD_INPUT;
	return SearchResult;
}

void utl_ParSearch::Restore(bool axis_only)
{
	if (IsReady && (IAxis != NULL)) {
		((EVO_Axis *)IAxis) -> Cleanup();		// Axis cleanup
		((EVO_Axis *)IAxis) -> RestoreState();		// Restores the Parameter or Expression
		if ((axis_only == false) && (Mcl != NULL))
			((EV_Mcl *)Mcl) -> Execute();		// loads update to hardware
	}
	NeedStart = true;					// So ExecuteStep gets properly reset
}

// Results
UTL::IntM utl_ParSearch::GetPresentStep() const
{
	// Each Group contains a shared result for every site within it. Go to each and distribute
	// the result to the sites within the Group.
	UTL::IntM ret(-1);
	if (IsReady && (IsDirty == false)) {
		for (int ii = 0; ii < NumGroups; ii++) {
			if (Groups[ii].Active)
				for (UTL::SiteIter s1 = Groups[ii].SiteGroup.Begin(); !s1.End(); ++s1)
					ret[*s1] = Groups[ii].Current;
		}
	}
	return ret;
}

UTL::IntM utl_ParSearch::GetLastPassStep() const
{
	// Each Group contains a shared result for every site within it. Go to each and distribute
	// the result to the sites within the Group.
	UTL::IntM ret(-1);
	if (IsReady && (IsDirty == false)) {
		for (int ii = 0; ii < NumGroups; ii++) {
			if (Groups[ii].Active)
				for (UTL::SiteIter s1 = Groups[ii].SiteGroup.Begin(); !s1.End(); ++s1)
					ret[*s1] = Groups[ii].LastPass;
		}
	}
	return ret;
}

UTL::IntM utl_ParSearch::GetLastFailStep() const
{
	// Each Group contains a shared result for every site within it. Go to each and distribute
	// the result to the sites within the Group.
	UTL::IntM ret(-1);
	if (IsReady && (IsDirty == false)) {
		for (int ii = 0; ii < NumGroups; ii++) {
			if (Groups[ii].Active)
				for (UTL::SiteIter s1 = Groups[ii].SiteGroup.Begin(); !s1.End(); ++s1)
					ret[*s1] = Groups[ii].LastFail;
		}
	}
	return ret;
}

UTL::FloatM utl_ParSearch::GetValue() const
{
	// Each Group contains a shared result for every site within it. Go to each and distribute
	// the result to the sites within the Group.
	UTL::FloatM ret(UTL_VOID_VALUE);
	if (IsReady && (IsDirty == false)) {
		for (int ii = 0; ii < NumGroups; ii++) {
			if (Groups[ii].Active)
				for (UTL::SiteIter s1 = Groups[ii].SiteGroup.Begin(); !s1.End(); ++s1)
					ret[*s1] = Groups[ii].LastPassVal;
		}
	}

	for (UTL::SiteIter s1 = UTL::ActiveSites.Begin(); !s1.End(); ++s1)
		if (SearchResult[*s1] != UTL::SEARCH_NO_ERRORS)
			ret[*s1] = UTL::UTL_FAIL_VALUE;
	return ret;
}

UTL::FloatM utl_ParSearch::GetLastPass() const
{
	// Each Group contains a shared result for every site within it. Go to each and distribute
	// the result to the sites within the Group.
	UTL::FloatM ret(UTL::UTL_VOID_VALUE);
	if (IsReady && (IsDirty == false)) {
		for (int ii = 0; ii < NumGroups; ii++) {
			if (Groups[ii].Active)
				for (UTL::SiteIter s1 = Groups[ii].SiteGroup.Begin(); !s1.End(); ++s1)
					ret[*s1] = Groups[ii].LastPassVal;
		}
	}

	for (UTL::SiteIter s1 = UTL::ActiveSites.Begin(); !s1.End(); ++s1)
		if (SearchResult[*s1] != UTL::SEARCH_NO_ERRORS)
			ret[*s1] = UTL::UTL_FAIL_VALUE;
	return ret;
}

UTL::FloatM utl_ParSearch::GetLastFail() const
{
	// Each Group contains a shared result for every site within it. Go to each and distribute
	// the result to the sites within the Group.
	UTL::FloatM ret(UTL::UTL_VOID_VALUE);
	if (IsReady && (IsDirty == false)) {
		for (int ii = 0; ii < NumGroups; ii++) {
			if (Groups[ii].Active)
				for (UTL::SiteIter s1 = Groups[ii].SiteGroup.Begin(); !s1.End(); ++s1)
					ret[*s1] = Groups[ii].LastFailVal;
		}
	}

	for (UTL::SiteIter s1 = UTL::ActiveSites.Begin(); !s1.End(); ++s1)
		if (SearchResult[*s1] != UTL::SEARCH_NO_ERRORS)
			ret[*s1] = UTL::UTL_FAIL_VALUE;
	return ret;
}

// Lookup
utl_ParSearch *utl_ParSearch::FindSearch(const char *name)
{
	// Search objects can be named so they can be cached by the end usage and looked up later.
	if ((name != NULL) && (strlen(name) > 0)) {
        utl_BasicObj *obj = utl_BasicObj::FindObj(name);
        if ((obj != NULL) && (obj -> GetType() == OBJ_SEARCH))
			return (utl_ParSearch *)obj;
	}
	return NULL;
}

bool utl_ParSearch::CheckAxis() const
{
	// verify the Axis hasn't changed under us.
	utl_ParSearch *nc_ptr = (utl_ParSearch *)this;
	nc_ptr -> NumSteps = 0;
	nc_ptr -> IsReady = false;
	if (ActiveAxis.Valid()) {
		nc_ptr -> IAxis = (EVO_Axis *)utl_ObjectAccessor::instance().GetSymbol(ActiveAxis);
		nc_ptr -> NumSteps = ActiveAxis.GetNumberOfSteps();
		if (NumSteps > 0)
			nc_ptr -> IsReady = true;
		int TC = (IAxis != NULL) ? ((EVO_Axis *)IAxis) -> GetTransactionCount() : -1;
		if (TC != AxisTC) {
			if (Mcl != NULL)
				((EV_Mcl *)Mcl) -> UnReduce();
			nc_ptr -> AxisTC = TC;
		}
	}
	return IsReady;
}

bool utl_ParSearch::Resolve() const
{
	utl_ParSearch *nc_ptr = (utl_ParSearch *)this;
	if (CheckAxis()) {
		bool AllGood = true;
		if (Mcl == NULL)
			nc_ptr -> Mcl = new(BASE_SHMINFO) EV_Mcl();
		if (IsDirty || (((EV_Mcl *)Mcl) -> NeedsReduce())) {
			if (((EV_Mcl *)Mcl) -> NumOfCells() < 1) {
				// Need to build up the Master Cell List
				EVO_FlowNode* nfn = ev_RunTime.GetEVOFlowNode();
				if (nfn != NULL) {
					((EV_Mcl *)Mcl) -> Reset();
					((EV_Mcl *)Mcl) -> AddChild(EV_CURTP->GetPTRanges());
					((EV_Mcl *)Mcl) -> AddChild(nfn->GetEntryMcl());
					EV_Mcl *OptMcl = ev_RunTime.GetDigitalMcl();        /* PSeq or MSD */
					if (OptMcl != NULL)
						((EV_Mcl *)Mcl) -> AddChild(*OptMcl);
					OptMcl = ev_RunTime.GetColumnSetupMcl();            /* Column or Block levels */
					if (OptMcl != NULL)
						((EV_Mcl *)Mcl) -> AddChild(*OptMcl);
				}
				else
					AllGood = false;
			}
			if ((IAxis != NULL) && AllGood) {
				// Need to Reduce the Master Cell List to the hardware records affected by the Axis
				((EV_Mcl *)Mcl) -> ReadyForReduce();
				((EVO_Axis *)IAxis) -> Reduce(*((EV_Mcl *)Mcl));
				((EV_Mcl *)Mcl) -> RemoveRPinFilter();
				((EV_Mcl *)Mcl) -> CloseReduce();
				nc_ptr -> DoSerialize = ((EV_Mcl *)Mcl) -> HasSharedResources();
			}
			else
				AllGood = false;
			if (AllGood)
				nc_ptr -> IsDirty = false;
		}
	}
	return IsDirty ? false : true;
}

bool utl_ParSearch::StartSearch()
{
	if (Resolve()) {
		RestoreSites = UTL::ActiveSites;
		NumGroups = 1;
		if (Groups.size() < 1) 
			Groups.resize(1);
		Groups[0].SetInitial(RestoreSites, 0);
		if (IAxis != NULL) {
			((EVO_Axis *)IAxis) -> SaveState();	// save restore state
			((EVO_Axis *)IAxis) -> Setup();		// needed for Expression Variance
		}
		NeedStart = false;
	}
	return IsDirty ? false : true;
}

static UTL::BoolM ExecTest()
{
	UUT_Block *block = ev_RunTime.GetActiveTestBlock();
	if (block)
		block -> LoadParamsIntoExecObj();		// Axis may point to expressions that input into Block
	return UTL_CallbackFunctionStack::CallCallbackTF();	// Execute posted callback function
}

UTL::BoolM utl_ParSearch::ExecPoint()
{
	if ((IAxis != NULL) && (Mcl != NULL)) {
		if (DoSerialize && (NumGroups > 1)) {
// If DoSerialize is set then only groups that are present at the same step can execute together. The
// time to execute is usually much larger than the time to load and much longer than the time to calculate
// this information so it is a worthwhile effort to group everything together possible for the execution.
			Sites save_sites = UTL::ActiveSites;
			int num_steps = 0, ii = 0;
			int GroupSets[UTL::MAX_SUPPORTED_SITES * 2];
			UTL::BoolM ret;
			// walk through the groups and sort by current step
			for (ii = 0; ii < NumGroups; ii++) {
				if (Groups[ii].Active) {
					int current = Groups[ii].Current;
					GroupSets[num_steps++] = ii;
					Groups[ii].Active = false;
					for (int zz = ii + 1; zz < NumGroups; zz++) {
						if (Groups[zz].Current == current) {
							GroupSets[num_steps++] = zz;
							Groups[zz].Active = false;
						}
					}
					GroupSets[num_steps++] = -1;	// identifies end of a set
				}
			}
			// walk through the unique sets, load, execute, and accumulate the results
			for (ii = 0; ii < num_steps; ii++) {
				int start = ii;
				int end = ii + 1;
				Groups[GroupSets[ii]].Active = true;
				Sites sites = Groups[GroupSets[ii++]].SiteGroup;
				while(GroupSets[ii] >= 0) {
					end = ii + 1;
					Groups[GroupSets[ii]].Active = true;
					sites += Groups[GroupSets[ii++]].SiteGroup;
				}
				UTL::RunTime.SetActiveSites(sites);
				LoadPoint();			// load
				BoolM local_res = ExecTest();	// execute
				// accumulate results
				for (SiteIter s1 = sites.Begin(); !s1.End(); ++s1)
					ret[*s1] = local_res[*s1];		// accumulate results
				// restore setup
				for (int zz = start; zz < end; zz++)
					Groups[GroupSets[zz]].Active = false;
			}
			// restore overall setup
			for (ii = 0; ii < num_steps; ii++)
				if (GroupSets[ii] >= 0)
					Groups[GroupSets[ii]].Active = true;
			UTL::RunTime.SetActiveSites(save_sites);
			return ret;
		}
		else {
			LoadPoint();
			return ExecTest();
		}
	}
	return false;
}

void utl_ParSearch::LoadPoint()
{
	if ((IAxis != NULL) && (Mcl != NULL)) {
		Sites save_sites = UTL::ActiveSites;
		for (int ii = 0; ii < NumGroups; ii++) {
			if (Groups[ii].Active) {
				UTL::RunTime.SetActiveSites(Groups[ii].SiteGroup);
				((EVO_Axis *)IAxis) -> Execute(Groups[ii].Current);
				Groups[ii].CurrentVal = ((EVO_Axis *)IAxis)->GetVariance(0)->GetValue(ev_SiteNumber(Groups[ii].FSite));
				((EV_Mcl *)Mcl) -> Execute(FALSE, FALSE);
			}
		}
		UTL::RunTime.SetActiveSites(save_sites);
	}
}

bool utl_ParSearch::Split(const BoolM &state)
{
	// Split will separate out any Sites from a previous Group that have different results from this execution.
	// This always grows because there is a history in the Groups that is important (LastPass and LastFail).
	int ngroups = NumGroups;
	bool split_done = false;
	for (int ii = 0; ii < ngroups; ii++) {
		if (Groups[ii].Active) {
			bool first = true, ex1 = false, ex2 = false;
			int split_index = -1;
			for (UTL::SiteIter s1 = Groups[ii].SiteGroup.Begin(); !s1.End(); ++s1) {
				UTL::SITE site = s1.GetValue();
				bool state1 = InitState[site];
				bool state2 = state[site];
				if (first) {
					ex1 = state1;
					ex2 = state2;
					first = false;
				}
				if ((state1 != ex1) || (state2 != ex2)) {		// valid split condition
					if (split_index < 0) {
						split_index = NumGroups++;
						if (Groups.size() <= split_index)
							Groups.resize(split_index + 1);
						Groups[split_index] = Groups[ii];
						Groups[split_index].SiteGroup = site;
						Groups[split_index].FSite = site;
						split_done = true;
					}
					else
						Groups[split_index].SiteGroup += site;
					Groups[ii].SiteGroup -= site;
				}
			}
		}
	}
	return split_done;
}

void utl_ParSearch::ProcessState(const BoolM &state)
{
	// Transfer a result to the appropriate groups. First site (FSite) of Group is used for the decision.
	// This method has to be preceeded by the Split method to insure that assumption is true.
	for (int ii = 0; ii < NumGroups; ii++)
		if (Groups[ii].Active)
			Groups[ii].SetPassFail(state[Groups[ii].FSite]);
}

void utl_ParSearch::ExecBinary(UTL::SearchErrorsM &errors)
{
	int ii = 0;
			// first point, zero
	InitState = ExecPoint();		// loads and calls user callback to get P/F
	Split(InitState);			// splits Groups based on results, should only be 1
	ProcessState(InitState);		// updates LastPass and LastFail
			// second point, NumSteps
	for (ii = 0; ii < NumGroups; ii++) {
		Groups[ii].SetCurrent(NumSteps);
	}
	BoolM current = ExecPoint();		// loads and calls user callback to get P/F
	Split(current);				// splits Groups based on results

	bool hasActive = false;
	for (ii = 0; ii < NumGroups; ii++) {	// check for valid transition between zero and NumSteps
		UTL::SiteIter s1 = Groups[ii].SiteGroup.Begin();
// cout << "  Site " << (*s1) << ": InitState = " << InitState << ", current = " << current << endl;
		if (InitState[*s1] == current[*s1]) {		// no transition
			Groups[ii].Active = false;		// disable the group
			UTL::SEARCH_ERRORS serr = (InitState[*s1] == true) ? UTL::SEARCH_NO_FAIL : UTL::SEARCH_NO_PASS;
			for (; !s1.End(); ++s1)
				errors[*s1] = serr;
		}
		if (Groups[ii].Active)
		    hasActive = true;
	}
	if (!hasActive)
	    return;

	ProcessState(current);			// updates LastPass and LastFail

						// Do the binary algorithm
	StepDelta = (double)NumSteps / 2.0;
	while(StepDelta > EndStep) {
	        hasActive = false;
		for (ii = 0; ii < NumGroups; ii++) {
			if (!Groups[ii].Active)
			    continue;
			hasActive = true;
			if (InitState[Groups[ii].FSite] == current[Groups[ii].FSite]) {
				double next = Groups[ii].CurrentFP + StepDelta;
				if (next > NumSteps)
					next = NumSteps;
				Groups[ii].SetCurrent(next);
			}
			else {
				double next = Groups[ii].CurrentFP - StepDelta;
				if (next < 0.0)
					next = 0.0;
				Groups[ii].SetCurrent(next);
			}
		}
		if (!hasActive)
		    break;
		current = ExecPoint();		// loads and calls user callback to get P/F
		Split(current);			// splits Groups based on results
		ProcessState(current);		// updates LastPass and LastFail
		StepDelta /= 2.0;
	}
}

void utl_ParSearch::ExecLinear(UTL::SearchErrorsM &errors, int max_num_points, int phase)
{
	int ii = 0, num_active = 0;
	for (int stepn = 0; stepn < max_num_points; stepn++) {
		BoolM current = ExecPoint();		// loads and calls user callback to get P/F
		if ((stepn == 0) && (phase == 0))
			InitState = current;		// need initial state to compare against
		Split(current);				// splits Groups based on results
		ProcessState(current);			// updates LastPass and LastFail
		num_active = 0;
		for (ii = 0; ii < NumGroups; ii++) {
			if (Groups[ii].Active) {
				if (InitState[Groups[ii].FSite] != current[Groups[ii].FSite])
					Groups[ii].Active = false;	// transition found
				else {
					num_active++;
					if (Groups[ii].Current < NumSteps)
						Groups[ii].SetCurrent(Groups[ii].CurrentFP + StepDelta);
				}
			}
		}
		if (num_active < 1)			// done with all groups
			break;
	}
	for (ii = 0; ii < NumGroups; ii++) {
		if (Groups[ii].Active) {
			UTL::SiteIter s1 = Groups[ii].SiteGroup.Begin();
			Groups[ii].Active = false;
			UTL::SEARCH_ERRORS serr = (InitState[*s1] == true) ? UTL::SEARCH_NO_FAIL : UTL::SEARCH_NO_PASS;
			for (; !s1.End(); ++s1)
				errors[*s1] = serr;
		}
		else
			Groups[ii].Active = true;
	}
}

void utl_ParSearch::ExecLinearToState(bool state, UTL::SearchErrorsM &errors)
{
	int ii = 0, num_active = 0;
	for (int stepn = 0; stepn < NumSteps; stepn++) {
		BoolM current = ExecPoint();		// loads and calls user callback to get P/F
		if (stepn == 0)
			InitState = current;		// need initial state to compare against
		Split(current);				// splits Groups based on results
		ProcessState(current);			// updates LastPass and LastFail
		num_active = 0;
		for (ii = 0; ii < NumGroups; ii++) {
			if (Groups[ii].Active) {
				if ((InitState[Groups[ii].FSite] != state) && (current[Groups[ii].FSite] == state))
					Groups[ii].Active = false;	// transition found
				else {
					num_active++;
					if (Groups[ii].Current < NumSteps)
						Groups[ii].SetCurrent(Groups[ii].CurrentFP + StepDelta);
				}
			}
		}
		if (num_active < 1)			// done with all groups
			break;
		InitState = current;			// for next compare
	}
	for (ii = 0; ii < NumGroups; ii++) {
		if (Groups[ii].Active) {
			UTL::SEARCH_ERRORS serr = (InitState[Groups[ii].FSite] == true) ? UTL::SEARCH_NO_FAIL : UTL::SEARCH_NO_PASS;
			Groups[ii].Active = false;
			for (UTL::SiteIter s1 = Groups[ii].SiteGroup.Begin(); !s1.End(); ++s1)
				errors[*s1] = serr;
		}
		else
			Groups[ii].Active = true;
	}
}

const StringS utl_ParSearch::GetText() const
{
	StringS ret("Search");
	if (Name.size() > 0) {
		ret += "(";
		ret += Name.c_str();
		ret += ")";
	}
	return ret;
}

void utl_ParSearch::Print() const
{
	StringS str = GetText();
	std::cout << str;
}

void utl_ParSearch::CopyContent(const utl_BasicObj &ot)
{
	if (ot.GetType() == UTL::OBJ_SEARCH) {
		utl_ParSearch *ptr = ((utl_ParSearch *)&ot);
		*this = *ptr;
	}
}

void utl_ParSearch::Reclaim()
{
	delete this;
}

const char *utl_ParSearch::GetVMName() const
{
	return Name.c_str();
}

bool utl_ParSearch::VMEqual(const utl_BasicObj &ot) const
{
	if ((this != NULL) && (GetType() == OBJ_SEARCH) && (ot.GetType() == OBJ_SEARCH))
		return (*this) == ((const utl_ParSearch &)ot);
	return false;
}


// ***************************************************************************** 
