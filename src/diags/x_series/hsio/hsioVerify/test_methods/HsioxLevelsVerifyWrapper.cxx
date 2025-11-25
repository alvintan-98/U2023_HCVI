//******************************************************************************
//
//  Module : HsioxLevelsVerifyWrapper.cxx
//  Purpose: Source file for HsioxLevelsVerifyWrapper
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "HsioxLevelsVerifyWrapper.hxx"
#include "HsioxLevelsVerifyWrapper.mid"

#include "hsioRegistry_vrf.hxx"
#include "HsioLevels.hxx"
#include "HsioLevelInteraction.hxx"

//------------------------------------------------------------------------------
tm_rslt HsioxLevelsVerifyWrapper::Execute( void )
{
    HsioLevelCalSaver saver;

    HsioLevelsBase::TaskSet
        tset(localHsioRegistry_vrf, HsioPinGroup, DcvVerifyType, false, saver);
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
    case Voca      : 
        {
            HsioLevelsVoda task (tset);
            return DcvTask::convertStatus(task.runDcvTask());
        }
        break;
    case Vinteract :
        {
            HsioLevelInteraction task (tset);
            return DcvTask::convertStatus(task.runDcvTask());
        }
    }
    return NO_TEST;
} // HsioxLevelsVerifyWrapper::Execute */

//------------------------------------------------------------------------------
void HsioxLevelsVerifyWrapper::MakeReady( EVt_MethodStages  )
{
} // HsioxLevelsVerifyWrapper::MakeReady */

//------------------------------------------------------------------------------
void HsioxLevelsVerifyWrapper::StartUp( void )
{
} // HsioxLevelsVerifyWrapper::StartUp */

//------------------------------------------------------------------------------
boolean HsioxLevelsVerifyWrapper::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // HsioxLevelsVerifyWrapper::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue HsioxLevelsVerifyWrapper::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // HsioxLevelsVerifyWrapper::RTParamCheck */

//------------------------------------------------------------------------------
void HsioxLevelsVerifyWrapper::Reset( void )
{
} // HsioxLevelsVerifyWrapper::Reset */

//------------------------------------------------------------------------------
void HsioxLevelsVerifyWrapper::Release( void )
{
} // HsioxLevelsVerifyWrapper::Release */

//------------------------------------------------------------------------------
void HsioxLevelsVerifyWrapper::Help( void )
{
} // HsioxLevelsVerifyWrapper::Help */

//------------------------------------------------------------------------------
void HsioxLevelsVerifyWrapper::ProgramLoad( void )
{
} // HsioxLevelsVerifyWrapper::ProgramLoad */

//------------------------------------------------------------------------------
void HsioxLevelsVerifyWrapper::ProgramUnLoad( void )
{
} // HsioxLevelsVerifyWrapper::ProgramUnLoad */

//------------------------------------------------------------------------------
void HsioxLevelsVerifyWrapper::ProcessStart( void )
{
} // HsioxLevelsVerifyWrapper::ProcessStart */

//------------------------------------------------------------------------------
void HsioxLevelsVerifyWrapper::ProcessEnd( void )
{
} // HsioxLevelsVerifyWrapper::ProcessEnd */

//------------------------------------------------------------------------------
void HsioxLevelsVerifyWrapper::ResetRecover( void )
{
} // HsioxLevelsVerifyWrapper::ResetRecover */

//------------------------------------------------------------------------------
const char* HsioxLevelsVerifyWrapper::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // HsioxLevelsVerifyWrapper::CompileDate */

