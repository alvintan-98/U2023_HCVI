#include <UTL_TMBaseExec.h>
#include <UTL_BaseMid.h>
#include <TMFamily.h>
#include <VarSupport.h>
#include <UTL_ModelInterface.h>
#include <ExprFinderMetaData.h>

#include <RunTimeData.hxx>
#include <TestProg.hxx>
#include <BasicVarInterface.h>
#include <UTL_UTest.h>

#include <Profiler/Region_Timer.hxx>
#include <ErrorMgmt.hxx>

using namespace UTL;
using namespace std;


/////////////////////////////////////////////////////////////////////////////////
//
//                        class UTL_ResultsProcessingExec
//
/////////////////////////////////////////////////////////////////////////////////
UTL_ResultsProcessingExec::UTL_ResultsProcessingExec(BaseSymbol &parent, UTL_FuncDescriptor &func,
    int exprParentId, const SharedString *blockName, const SharedString *tagName
) : UTL_TMBaseExec(parent, func, exprParentId, blockName, RESULTS_PROCESSING_EXEC, tagName)
{
}

 
UTL_ResultsProcessingExec::~UTL_ResultsProcessingExec()
{
}


UTL_FuncDescriptor* UTL_ResultsProcessingExec::GetFuncDescriptor()
{
  return (UTL_FuncDescriptor *)midPtr.dref();
}


const UTL_FuncDescriptor* UTL_ResultsProcessingExec::GetFuncDescriptor() const
{
  return (UTL_FuncDescriptor *)midPtr.dref();
}


const ExprType& UTL_ResultsProcessingExec::GetReturnType__vtl() const
{
  return GetFuncDescriptor()->GetReturnExprType();
}


// There is no initialization, param checking, etc. that I know of for the functions.
//
// But I added these instead of defaulting it in the base class, because I don't
// want default implementations of these functions in the base class that 
// return false/true respectively.
bool UTL_ResultsProcessingExec::NeedsInitialized__vtl(int /*blockNumber*/) const
{
  return false;
}

bool UTL_ResultsProcessingExec::NeedsParamCheck__vtl(int /*blockNumber*/) const
{
  return false;
}

bool UTL_ResultsProcessingExec::ExecInitialize__vtl(int /*blockNum*/, bool /*force*/)
{
  return true;
}

bool UTL_ResultsProcessingExec::ExecParamCheck__vtl(int /*blockNum*/, bool /*force*/,
                                           bool /*isBeingCalledFromTool*/)
{
  return true;
}

bool UTL_ResultsProcessingExec::ExecPrepareOnLoad__vtl(int /*blockNum*/)
{
  return true;
}

bool UTL_ResultsProcessingExec::ExecPrepareOnDemand__vtl(int /*blockNum*/)
{
  return true;
}


void UTL_ResultsProcessingExec::Execute__vtl(int /*blockNum*/)
{
  ProfilerTimer pt1("Execute", __FILE__, __LINE__, GetName());

  UTL_FuncDescriptor *funcDesc = GetFuncDescriptor();
  if (funcDesc != NULL) {  
    SetReturnValue(funcDesc->Execute(GetParamArray(), GetNumParams()), 
                   funcDesc->ReturnTypeIsPlainBasicVar());
  }
}


boolean UTL_ResultsProcessingExec::Execute()
{
    boolean success = ev_False;

    if( (tr_sp->reset_flag == EVs_RUN_MODE) && is_site_enabled() )
    {
        LoadParamCache(false);
        SetVPtr();
        Execute__vtl(0);

        const BasicVar &functionCallReturnValue = GetReturnValue();
        if (functionCallReturnValue.Valid())
        {
            success = ev_True;
        }

        UnloadParamCache();
    }

    return success;
}

