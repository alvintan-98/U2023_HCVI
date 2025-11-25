/*****************************************************************************************

  Module : SmartBin.cxx
  Purpose:
  	UserFunction file SmartBin to provide automatic binning based on test column results.
  	It uses the name of the first failing test column to match with the appropriate bin.
	It can do this based on the following modes:
		Exact match 	- bin name is the same as test column (no less & no more text)
		Contains string - bin name contains the test column name
	It can also make the match based on a case sensitive comparison (default) or case
	insensitive comparison.
	Further, the comparison can be with the bin name or the bin comment.

  History:
	2002.03.11 - 1.00 - Michael Holman
		-Original

 *****************************************************************************************/

#include "SmartBin.hxx"
#include "SmartBin.mid"
#include "debug_goodies.hxx"


extern ev_SiteNumber ev_ExprSite;

#if defined (ERROR)
#	undef ERROR
#endif

#define ERRORINTRO	"\n***** ERROR: module: " << __FILE__ << " line: " << __LINE__ << " *****\n\t"


const char *MSG_HELP =
"SmartBin:\n"
"\n\n";

const char	STR_VERBOSE_MODE_ENVVAR_NAME[] = "EV_VERBOSE_MODE";
const char	METHOD_NAME[]                  = "SmartBin";
const int	MAX_BIN_INDEX = 2000;


enum CompareMode
{
	CONTAINS		= 0x0001,	// default is exact match
	CASE_INSENS		= 0x0002,	// default is case sensitive
	MATCH_NAME		= 0x0004,	// default is bin name
	MATCH_COMMENT	= 0x0008	// default is bin name
};

// static members
boolean SmartBin::VerboseMode = FALSE;



////////////////////////////////////////////////////////////////////////////////
// EVENT FUNCTIONS
////////////////////////////////////////////////////////////////////////////////


void SmartBin::init_local_member_data()
{
	if (VerboseMode) { cerr << METHOD_NAME << "::init_local_member_data()\n"; }
}

//------------------------------------------------------------------------------
void SmartBin::free_local_member_data()
{
	if (VerboseMode) { cerr << METHOD_NAME << "::free_local_member_data()\n"; }
}



////////////////////////////////////////////////////////////////////////////////
// UserFunction routine executed when the function's expression is evaluated.
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
// return value to exit out port number, if defined and expr is a bin port expression
int SmartBin::Execute() 
{
	if (VerboseMode) { cerr << METHOD_NAME << "::Execute()\n"; }

	const char* ANONYMOUS = "<no name>";
	const char* failing_test_name = ANONYMOUS;

	DBG_VAL(evc_RunTime::GetTestObjectName());
	DBG_VAL(ev_RunTime.GetActiveSite());
	ev_RunTime.SetActiveSite(ev_ExprSite);
	DBG_VAL(ev_RunTime.GetActiveSite());
	DBG_VAL(ev_RunTime.GetTestName());
	DBG_VAL(evc_RunTime::GetTestObjectName());
//    EVO_FlowNode * rtevfn = ev_RunTime.GetEVOFlowNode();
//	DBG_VAL(rtevfn);

//DBG_VAL(EV_CURTP->GetDisplayableSite());
//    void		SetDisplayableSite(ev_SiteNumber);

	ev_SiteNumber site = ev_ExprSite; // the currently executing site
	DBG_VAL(ev_ExprSite);
	ASSERT(ValidSite(site));

	// make sure there was a failure. if not, exit port 0
//EVt_global_result

//ev_TestId& tid = EV_CURTP->GetTestIdObj();
//DBG_STR(tid.GetTestId());
//DBG_STR(tid.GetMinorId());

	// If function is executing within a test node we will get an ActiveEVOFlowNode.
	// Otherwise (i.e. expr in a bin object) we get NULL pointer.
	EVO_FlowNode *pnodepar = 0, *pnode = EV_CURTP->GetActiveEVOFlowNode();
	if (pnode)
	{
		DBG_MSG2("GetActiveEVOFlowNode = ", pnode->GetExecuteObjName());
		DBG_VAL(pnode->AnyParents());
		DBG_VAL(pnode->NumOfParents());
		if (pnode->AnyParents())
		{	for (int parix = 0; parix < pnode->NumOfParents(); ++parix)
			{	pnodepar = pnode->GetParent(parix); // object-n
				if (pnodepar)
				{	DBG_MSG4("GetActiveEVOFlowNode parent ", parix , " = ", pnodepar->GetExecuteObjName());
					DBG_VAL(pnodepar->GetFailingMinorID(site));
				}
			}
		}
		else
		{
			DBG_MSG("No Parent");
		}
	}

//	else
	{
		// get the previous test object and search for the first failing sub-test (column)
		DBG_MSG("No node");
//#if defined (EV_TARGET_NUM) && EV_TARGET_NUM >= 110000000
		EVO_OldTest *ptest = static_cast<EVO_OldTest*>(EV_CURTP->GetActiveTest());	// last active test; cast from BaseSymbol*
//#else
//		EVO_Test *ptest = static_cast<EVO_Test*>(EV_CURTP->GetActiveTest());	// last active test; cast from BaseSymbol*
//#endif
		if (ptest)
		{
			const char* test_name = ptest->GetName();
			if (!test_name)
			{	DBG_MSG("No test name");
				return PortNumber;
			}
			DBG_MSG2("ActiveTest = ", test_name);
// EVO_Test
//    const char *GetColTitle(int which) const;
//    int GetNumColTitles() { return Title.LargestDefined() + 1; }
//    BaseSharedObject *GetActiveFlowNode()  { return ActiveFlowNode; }
//    const char *GetArgName(int which);
//    const char *GetArgObjName(int which);
//    Expr *GetArgExprPtr(int which);
//    Expr *GetArrayArgExprPtr(int arg, int index);
//    const char *GetArrayArgObjName(int arg, int index);
//    int GetNumOfArgs();
			for (int subtest_index = 0; subtest_index < ptest->GetNumColTitles(); ++subtest_index)
			{
				const int TEST_ENABLE_ARGNUM = 0;
				const int TEST_RESULT_ARGNUM = 2;
				ASSERT(ptest->GetNumOfArgs() > TEST_RESULT_ARGNUM);
				Expr *pargex = ptest->GetArrayArgExprPtr(TEST_RESULT_ARGNUM, subtest_index);
				if (!pargex)
				{	DBG_MSG("Cannot get ArrayArgExprPtr");
					continue;
				}
				int test_result = pargex->GetIntValue(site);
				const char * subtest_title = ptest->GetColTitle(subtest_index);
				if (!subtest_title) { subtest_title = ANONYMOUS; }
				DBGV_MSG9("Test[", subtest_index, "]: ", subtest_title, " result = ", pargex->GetValue(NATURAL_FORMAT, 0, site), " (", test_result, ")");
				if (test_result != PASS && test_result != NO_TEST)
				{	DBG_MSG9("Failure in Test[", subtest_index, "]: ", subtest_title, ": result = ", pargex->GetValue(NATURAL_FORMAT, 0, site), " (", test_result, ")");
					failing_test_name = subtest_title;
					break;
				}
			} // for
		} // if ptest
	} // else pnode

//EVO_FlowNode functions
//    BaseSymbol* GetExecuteObj();// Return pointer to the ExecuteObj.
//    const Expr* GetTestIDExpr() const; // Return TestIDExpr.
//    const Expr* GetPortSelectExpr() const; // Return LastExitedPort[site]
//    int GetPortSelect(ev_SiteNumber site) const;



	// associate the failing sub-test (column) name with a bin
	EVO_BinMap* BinMap = static_cast<EVO_BinMap*>(EV_CURTP->GetActiveBinMap());
	if (BinMap)
	{
		for (int i = 0; i < MAX_BIN_INDEX; ++i)
		{	EVO_Bin * pb = BinMap->GetBin(i);
// EVO_Bin
//    Expr* GetExecResultExpr();
//    void IncCount();
//    void SetCount(int value);
//    void IncPerSiteCount(ev_SiteNumber site = 1);
//    void DecPerSiteCount(ev_SiteNumber site = ev_AllSites);
//	pb->GetSoftBinNumber();
			if (!pb)
			{	// No match found. This can happen if the hardware bin is not defined even if a
				// bin exists with a matching name.
				DBG_MSG2("No matching bin found for ", failing_test_name);
				break;
			}
			const char *bin_name = EV_NS(pb->GetName());
			if (strstr(bin_name, failing_test_name))
			{	// set this bin
    			EVO_Flow *flow = static_cast<EVO_Flow*>(EV_CURTP->GetActiveNewFlow());
    			if (flow)
		    	{   flow->PutBin(pb, site);
					pb->IncPerSiteCount(site);
					PortNumber = pb->GetSoftBinNumber(); // !!!MULTSITE
				}
				DBG_MSG4("Found a bin match: ", failing_test_name, " => Bin:", bin_name);
				break;
			}
		}
	}
	else
	{	cerr << METHOD_NAME << ": No Active Bin Map!\n";
		return PortNumber;
	}
	return PortNumber;
} // SmartBin::Execute



void SmartBin::ProgramLoad() 
{
	if (VerboseMode) { cerr << METHOD_NAME << "::ProgramLoad()\n"; }
//    EV_FAIL_STOP,	/* Test program stop when first fail occurred */
//    EV_FAIL_CONTINUE	/* Test program continue whenever fail occurred */
//cerr << "Fail Mode = " << EV_CURTP->GetFail() << endl;
//EV_CURTP->SetFail(EV_FAIL_CONTINUE);
//cerr << "Fail Mode = " << EV_CURTP->GetFail() << endl;

//!!! check mode opvar
	boolean   PrintBinMap = TRUE;

	EVO_BinMap* BinMap = static_cast<EVO_BinMap*>(EV_CURTP->GetActiveBinMap());
	if (BinMap)
	{
		if (PrintBinMap)
		{
			cerr << "Active Bin Map = " << BinMap->GetName() << endl;
		}
		for (int i = 0; i < MAX_BIN_INDEX; ++i)
		{	EVO_Bin * pb = BinMap->GetBin(i);
			if (!pb) { break; }
			if (PrintBinMap)
			{	cerr << "Bin[" << i << "]: Name=" << pb->GetName() << ", SwBin=" << pb->GetSoftBinNumber() << ", HwBin=" << pb->GetHWBin() << endl;
			}
		}
	}
	else
	{	cerr << METHOD_NAME << ": No Active Bin Map!\n";
	}
}



void SmartBin::ProgramUnLoad() 
{
}



void SmartBin::ProcessStart() 
{
	const char* env_str = getenv(STR_VERBOSE_MODE_ENVVAR_NAME);
	VerboseMode = (env_str && strstr(env_str, METHOD_NAME)) ? TRUE : FALSE;
	DBG( VerboseMode = TRUE; );
	if (VerboseMode) { cerr << METHOD_NAME << "::ProcessStart()\n"; }
}



void SmartBin::ProcessEnd() 
{
}



void SmartBin::ResetRecover() 
{
	if (VerboseMode) { cerr << METHOD_NAME << "::ResetRecover()\n"; }
//!!! check mode opvar
}



const char* SmartBin::CompileDate()
{
	return __DATE__ " " __TIME__;
}


/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
