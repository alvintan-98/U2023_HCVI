/*****************************************************************************************

  Module      : PSCCmpInfo.cxx
  Purpose     : Check whether an Item from the philips.info dataspace has given content
  History     : 980511 Rev0.1	nre	Original coding of program shell
		980616 01.02	AWB	Cleanup for production release
		990113 01.03	AWB	More cleanup

 *****************************************************************************************/

#include	"PSCCmpInfo.hxx"
#include	"PSCCmpInfo.mid"

#include	"PSCConfig.h"

#include	"PSCCommon.ixx"		/* Common code; mainly debugging stuff	*/

EV_SCCS_STRINGS	(SCCS_PSCCmpInfo_CXX, "%Z% %G% %I% %M% LTX") 

/*** Code section ------------------------------------------------------*/

void	PSCCmpInfo::ProcessStart(void) 
{
}

void	PSCCmpInfo::ProcessEnd(void) 
{
}

void	PSCCmpInfo::ProgramLoad(void) 
{
}

void	PSCCmpInfo::ProgramUnLoad(void) 
{
}

boolean	PSCCmpInfo::Execute(void)
{
	return(pscCmpInfo(Item, Value));
}

void	PSCCmpInfo::ResetRecover(void) 
{
}

const char	*PSCCmpInfo::CompileDate()
{
	return(__DATE__ " " __TIME__);
}
