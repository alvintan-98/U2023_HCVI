//******************************************************************************
//
//  Module : HsioxLevelsCalWrapper.cxx
//  Purpose: Source file for HsioxLevelsCalWrapper
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "HsioxLevelsCalWrapper.hxx"
#include "HsioxLevelsCalWrapper.mid"

#include "hsioRegistry_cal.hxx"
#include "HsioLevels.hxx"
#include "HsioLevelsCal.hxx"

//------------------------------------------------------------------------------
tm_rslt HsioxLevelsCalWrapper::Execute( void )
{

    HsioTrueLevelCalSaver saver;
    HsioLevelsBase::TaskSet 
        tset(localHsioRegistry_cal, HsioPinGroup, DcvCalibrationType, HsioDlogCalValues, saver);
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
} // HsioxLevelsVerifyWrapper::Execute */
//------------------------------------------------------------------------------
void HsioxLevelsCalWrapper::MakeReady( EVt_MethodStages  )
{
    SetCalMethod();
} // HsioxLevelsCalWrapper::MakeReady */

//------------------------------------------------------------------------------
void HsioxLevelsCalWrapper::StartUp( void )
{
} // HsioxLevelsCalWrapper::StartUp */

//------------------------------------------------------------------------------
boolean HsioxLevelsCalWrapper::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // HsioxLevelsCalWrapper::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue HsioxLevelsCalWrapper::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // HsioxLevelsCalWrapper::RTParamCheck */

//------------------------------------------------------------------------------
void HsioxLevelsCalWrapper::Reset( void )
{
} // HsioxLevelsCalWrapper::Reset */

//------------------------------------------------------------------------------
void HsioxLevelsCalWrapper::Release( void )
{
} // HsioxLevelsCalWrapper::Release */

//------------------------------------------------------------------------------
void HsioxLevelsCalWrapper::Help( void )
{
} // HsioxLevelsCalWrapper::Help */

//------------------------------------------------------------------------------
void HsioxLevelsCalWrapper::ProgramLoad( void )
{
} // HsioxLevelsCalWrapper::ProgramLoad */

//------------------------------------------------------------------------------
void HsioxLevelsCalWrapper::ProgramUnLoad( void )
{
} // HsioxLevelsCalWrapper::ProgramUnLoad */

//------------------------------------------------------------------------------
void HsioxLevelsCalWrapper::ProcessStart( void )
{
} // HsioxLevelsCalWrapper::ProcessStart */

//------------------------------------------------------------------------------
void HsioxLevelsCalWrapper::ProcessEnd( void )
{
} // HsioxLevelsCalWrapper::ProcessEnd */

//------------------------------------------------------------------------------
void HsioxLevelsCalWrapper::ResetRecover( void )
{
} // HsioxLevelsCalWrapper::ResetRecover */

//------------------------------------------------------------------------------
const char* HsioxLevelsCalWrapper::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // HsioxLevelsCalWrapper::CompileDate */

