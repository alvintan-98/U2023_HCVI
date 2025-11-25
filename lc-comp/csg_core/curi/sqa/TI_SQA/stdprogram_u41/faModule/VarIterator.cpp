

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : VarIterator.cxx                
        VERSION NO.     : 1.15
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 07/20/12 19:39:58
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.VarIterator.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  VarIterator.cxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/31/02    Added VarIterator for TWPDL support  ***/
/***   dvo  1.2     02/04/02    Add EV_NS to program-> char* calls   ***/
/***   wbb  1.3     10/10/02    add code for AutoZ                   ***/
/***   wbb  1.4     10/16/02    add workaround for rec var count     ***/
/***   wbb  1.5     06/11/03    fix workaround,add origrowcount      ***/
/***   wbb  1.6     06/25/03    remove workaround                    ***/
/***   msh  1.7     11/13/03    Remove bogus casts to char* in 2nd   ***/
/***                            arg of strcpys.                      ***/
/***                            Remove redundant NULL pointer checks.***/
/***                            Make recname declaration const char*.***/
/***                            Tidy up a few things.                ***/
/***                            Narrowed includes to those needed.   ***/
/***                            NOTE: This class has a very dangerous***/
/***                            and un-C++-ish interface and         ***/
/***                            implementation for string retrieval  ***/
/***                            and storage!!                        ***/
/***   dvo  1.8    09/09/07     Increase size of StrBuff to support  ***/
/***                            up to 4096 P Message data            ***/
/***   dvo  1.9    09/04/08     Changes for R15.2.0 compatibility    ***/
/***   dvo  1.10   10/14/08     Get Name and Units from ev_NoSite    ***/
/***                            location                             ***/
/***   dvo  1.11   09/01/09     If Name in ev_NoSite is empty, it may***/
/***                            be from LTX's Cadence TWPDLDataLog   ***/
/***                            calls that run the old way, so get it***/
/***                            from the Site                        ***/
/***   phb  1.12   03/16/12     Coverty - fix string overruns in     ***/
/***                            PinsGetVariables                     ***/
/***   phb  1.13   04/04/12     Add StrBuffSize and use it to for len***/
/***                            of strncpy of PinName.               ***/
/***   dvo  1.14   04/04/12     Use StrBuffSize for all char* in     ***/
/***                            PinGetVariables                      ***/
/***   dvo  1.15   07/20/12     Unison integration                   ***/
/***                                                                 ***/
/***********************************************************************/


#include <ev_ns.hxx>
#include "VarIterator.hxx"
#include "TWPDLTypes.hxx"
#include "PinMakeArrayTypes.hxx"

#if !defined(UNISON_FAMODULE) || defined(ENVISION)
#include "PinMakeArray.hxx"
#endif

#if defined(UNISON_FAMODULE) || !defined(ENVISION)
    int NO_TEST = -1;
#endif


VarIterator::VarIterator(ProgramControl *program, const char *recname) : Program (program), RecName (recname), Valid (0),
						 Site (1), NumVars (0), VNum (0)
{
    if (Program != NULL && Program->isLogDefined(RecName)) { Valid = 1; }
}

VarIterator::~VarIterator()
{
}

int VarIterator::Start(int site)
{
    if (Valid) {
    	Site = site;
		NumVars = Program->LogNumRows (RecName, evLogDataName);
		VNum = 0;
    }
    return 0;
}

int VarIterator::Done()
{
    return (Valid && (VNum < NumVars)) ? 0 : 1;
}

int VarIterator::Next()
{
    return ++VNum;
}

int VarIterator::PinStart(int site)
{
    if (Valid) {
        Site = site;
        NumVars = Program->LogNumRows (RecName, evLogPinName);
        VNum = 0;
    }
    return 0;
}

int VarIterator::PinDone()
{
    return (Valid && (VNum < NumVars)) ? 0 : 1;
}

int VarIterator::PinNext()
{
    return ++VNum;
}

#define SBMask	0x1F
const  int  StrBuffSize = 4096;
static char StrBuff[SBMask + 1][StrBuffSize];
static int SBCount = 0;
static char NullStr[] = "";

boolean VarIterator::GetVariables(char *&name, char *&data, char *&units)
{
    name = NullStr;
    data = NullStr;
    units = NullStr;
    if (Valid && (VNum < NumVars) &&
		(Program->LogGetIntData (RecName, evLogDataTWDataType, VNum, Site) != NO_TEST))
	{
        const char* str;
#if defined(UNISON_FAMODULE) || !defined(ENVISION)
	    str = EV_NS(Program->LogGetStringData(RecName, evLogDataName, VNum, EVXA_LOG_NO_SITE));
#else   
        str = EV_NS(Program->LogGetStringData(RecName, evLogDataName, VNum, ev_NoSite));
#endif
        if (strlen(str) == 0)                                                             // Must be a Cadence datalog, done the old way
        {
          str = EV_NS(Program->LogGetStringData(RecName, evLogDataName, VNum, Site));
          name = StrBuff[SBCount++ & SBMask];
          strcpy(name, str);
          str = EV_NS(Program->LogGetStringData(RecName, evLogDataUnits, VNum, Site));
          units = StrBuff[SBCount++ & SBMask];
          strcpy(units, str);
        }
        else
        {
          name = StrBuff[SBCount++ & SBMask];
          strcpy(name, str);
#if defined(UNISON_FAMODULE) || !defined(ENVISION)
          str = EV_NS(Program->LogGetStringData(RecName, evLogDataUnits, VNum, EVXA_LOG_NO_SITE));
#else
          str = EV_NS(Program->LogGetStringData(RecName, evLogDataUnits, VNum, ev_NoSite));
#endif
          units = StrBuff[SBCount++ & SBMask];
          strcpy(units, str);
        }
        str = EV_NS(Program->LogGetStringData(RecName, evLogDataValue, VNum, Site));
        data = StrBuff[SBCount++ & SBMask];
        strcpy(data, str);
        return TRUE;
    }
    return FALSE;
}

boolean VarIterator::PinGetVariables(char *&PinName, char *&PinNum, char *&TCNum, char *&PFflag)
{
    PinName = NullStr;
    PinNum = NullStr;
    TCNum = NullStr;
    PFflag = NullStr;

    if (Valid && (VNum < NumVars))
    {
        const char *str = EV_NS(Program->LogGetStringData(RecName, evLogPinName, VNum, Site));
	    PinName = StrBuff[SBCount++ & SBMask];
	    strncpy(PinName, str,StrBuffSize);
        str = EV_NS(Program->LogGetStringData(RecName, evLogPinNum, VNum, Site));
	    PinNum = StrBuff[SBCount++ & SBMask];
	    strncpy(PinNum, str,StrBuffSize);
        str = EV_NS(Program->LogGetStringData(RecName, evLogTCNum, VNum, Site));
	    TCNum = StrBuff[SBCount++ & SBMask];
	    strncpy(TCNum, str,StrBuffSize);
        str = EV_NS(Program->LogGetStringData(RecName, evLogPFflag, VNum, Site));
	    PFflag = StrBuff[SBCount++ & SBMask];
	    strncpy(PFflag, str,StrBuffSize);
		return TRUE;
    }
    return FALSE;
}
