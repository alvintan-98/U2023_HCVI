/*****************************************************************************************

  Module      : PSCSetInfo.cxx
  Purpose     : UserFunction file PSCSetInfo
  History     : 980511 Rev0.1	nre	Original coding of program shell
              : 980515 Rev0.2	nre	Added ProgramLoad functionality
		980616 01.02	AWB	Cleanup for production release
		990113 01.03	AWB	More cleanup

 *****************************************************************************************/

#include	"PSCSetInfo.hxx"
#include	"PSCSetInfo.mid"

#include	"PSCConfig.h"

#include	"PSCCommon.ixx"		/* Common code; mainly debugging stuff	*/

EV_SCCS_STRINGS	(SCCS_PSCSetInfo_CXX, "%Z% %G% %I% %M% LTX") 

/*** Code section ------------------------------------------------------*/

void	PSCSetInfo::ProcessStart(void) 
{
}

void	PSCSetInfo::ProcessEnd(void) 
{
}

void	PSCSetInfo::ProgramLoad(void) 
{
}

void	PSCSetInfo::ProgramUnLoad(void) 
{
}

boolean	PSCSetInfo::Execute(void) 
{
	return(pscSetInfo(Item, Value));
}

void	PSCSetInfo::ResetRecover(void) 
{
}

const char*	PSCSetInfo::CompileDate() 
{
	return(__DATE__ " " __TIME__);
}
