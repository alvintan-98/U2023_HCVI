#include <RunTimeData.hxx>
#include <tester_struct.h>
#include <mutex>

/* ***************************************************************************** */
/* return Active Test object name */

static std::mutex rt_mutex;
typedef std::unique_lock<std::mutex> lock_type;

const char *evc_RunTime::
GetTestObjectName ()
{
    ev_exec_thread_only eto("evc_RunTime::GetTestObjectName()");
    return ev_RunTime.GetTestName ();
}




/* ***************************************************************************** */

/* ***************************************************************************** */
/* return Active Test object name */

const char *evc_RunTime::
GetTestColTitle (int column)
{
    ev_exec_thread_only eto("evc_RunTime::GetTestColTitle()");
//    FlowNode *fn      = ev_RunTime.GetFlowNode ();
    EVO_FlowNode *nfn = ev_RunTime.GetEVOFlowNode ();
//    if (fn != NULL)
//    {
//	BaseSymbol *b = fn->GetExecPtr();
//	return (char *)((EVO_Test *)b)->GetColTitle(column);
//    }
//    else
    if (nfn != NULL && column >= 0)
    {
	BaseSymbol* symbol = nfn->GetExecuteObj();
	if ((symbol != NULL) && EVT_OBJ_IS_TEST(symbol))
	    return ((EVO_Test*)symbol)->GetTitle(column);
    }
    return NULL;
}

/* ***************************************************************************** */

const char * evc_RunTime::
GetEX2HFiAdapter(int &rev)
{
    lock_type rtm(rt_mutex);
    rev = ev_ts->TesterHWConfig.tester_config.EX2HFi_adapter_rev;
    return  (ev_ts->TesterHWConfig.tester_config.EX2HFi_adapter_name);
  
}
boolean evc_RunTime::
ConnectedToTester()
{
    return tr_sp->hwp_to_hw;
}

