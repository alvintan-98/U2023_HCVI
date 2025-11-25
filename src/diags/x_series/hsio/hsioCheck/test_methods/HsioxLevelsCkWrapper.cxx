//******************************************************************************
//
//  Module : HsioxLevelsCkWrapper.cxx
//  Purpose: Source file for HsioxLevelsCkWrapper
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "HsioxLevelsCkWrapper.hxx"
#include "HsioxLevelsCkWrapper.mid"

#include "hsioRegistry_ck.hxx"
#include "HsioLevels.hxx"

//------------------------------------------------------------------------------
tm_rslt HsioxLevelsCkWrapper::Execute( void )
{
    HsioLevelCalSaver saver;

    HsioLevelsBase::TaskSet
       tset(localHsioRegistry_ck, HsioPinGroup, DcvCheckType, false, saver);
    switch (HsioLevelSelected) 
    {
    case Vih       : 
        {
               HsioLevelsVih task (tset);
               return DcvTask::convertStatus(task.runDcvTask());
        }
        break;
    case Vswing    : 
        {
            HsioLevelsVswing task (tset);
            return DcvTask::convertStatus(task.runDcvTask());
        }
        break;
    case VshiftPos : 
        {
            HsioLevelsVshiftPos task (tset);
            return DcvTask::convertStatus(task.runDcvTask());
        }
        break;
    case VshiftNeg : 
        {
            HsioLevelsVshiftNeg task (tset);
            return DcvTask::convertStatus(task.runDcvTask());
        }
        break;
    case Vterm     : 
        {
            HsioLevelsVterm task (tset);
            return DcvTask::convertStatus(task.runDcvTask());
        }
        break;
    case Voda      : 
        {
            HsioLevelsVoda task (tset);
            return DcvTask::convertStatus(task.runDcvTask());
        }
        break;
    }
    return NO_TEST;
} // HsioxLevelsCkWrapper::Execute */

//------------------------------------------------------------------------------
void HsioxLevelsCkWrapper::MakeReady( EVt_MethodStages  )
{
} // HsioxLevelsCkWrapper::MakeReady */

//------------------------------------------------------------------------------
void HsioxLevelsCkWrapper::StartUp( void )
{
} // HsioxLevelsCkWrapper::StartUp */

//------------------------------------------------------------------------------
boolean HsioxLevelsCkWrapper::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // HsioxLevelsCkWrapper::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue HsioxLevelsCkWrapper::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // HsioxLevelsCkWrapper::RTParamCheck */

//------------------------------------------------------------------------------
void HsioxLevelsCkWrapper::Reset( void )
{
} // HsioxLevelsCkWrapper::Reset */

//------------------------------------------------------------------------------
void HsioxLevelsCkWrapper::Release( void )
{
} // HsioxLevelsCkWrapper::Release */

//------------------------------------------------------------------------------
void HsioxLevelsCkWrapper::Help( void )
{
} // HsioxLevelsCkWrapper::Help */

//------------------------------------------------------------------------------
void HsioxLevelsCkWrapper::ProgramLoad( void )
{
} // HsioxLevelsCkWrapper::ProgramLoad */

//------------------------------------------------------------------------------
void HsioxLevelsCkWrapper::ProgramUnLoad( void )
{
} // HsioxLevelsCkWrapper::ProgramUnLoad */

//------------------------------------------------------------------------------
void HsioxLevelsCkWrapper::ProcessStart( void )
{
} // HsioxLevelsCkWrapper::ProcessStart */

//------------------------------------------------------------------------------
void HsioxLevelsCkWrapper::ProcessEnd( void )
{
} // HsioxLevelsCkWrapper::ProcessEnd */

//------------------------------------------------------------------------------
void HsioxLevelsCkWrapper::ResetRecover( void )
{
} // HsioxLevelsCkWrapper::ResetRecover */

//------------------------------------------------------------------------------
const char* HsioxLevelsCkWrapper::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // HsioxLevelsCkWrapper::CompileDate */

