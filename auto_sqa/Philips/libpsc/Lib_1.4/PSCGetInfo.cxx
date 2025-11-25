/*****************************************************************************************

  Module      : PSCGetInfo.cxx
  Purpose     : Retrieve content for an Item from the philips.info dataspace
  History     : 980511 Rev0.1	nre	Original coding of program shell
		980616 01.02	AWB	Cleanup for production release
		990113 01.03	AWB	More cleanup

 *****************************************************************************************/

#include	"PSCGetInfo.hxx"
#include	"PSCGetInfo.mid"

#include	"PSCConfig.h"

#include	"PSCCommon.ixx"		/* Common code; mainly debugging stuff	*/

EV_SCCS_STRINGS	(SCCS_PSCGetInfo_CXX, "%Z% %G% %I% %M% LTX") 

/*** Code section ------------------------------------------------------*/

void	PSCGetInfo::ProcessStart(void) 
{
}

void	PSCGetInfo::ProcessEnd(void) 
{
}

void	PSCGetInfo::ProgramLoad(void) 
{
}

void	PSCGetInfo::ProgramUnLoad(void) 
{
}

char	*PSCGetInfo::Execute(void)
{
	return(pscGetInfo(Item));
}

void	PSCGetInfo::ResetRecover(void) 
{
}

const char	*PSCGetInfo::CompileDate () 
{
	return(__DATE__ " " __TIME__);
}

