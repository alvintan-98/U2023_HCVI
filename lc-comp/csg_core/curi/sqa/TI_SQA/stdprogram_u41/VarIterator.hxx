

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : VarIterator.hxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 07/20/12 19:39:58
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.VarIterator.hxx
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
/***   wbb  1.2     10/10/02    Added support for autoZ              ***/
/***   wbb  1.3     06/11/03    Added orignal row count to PinStart  ***/
/***   wbb  1.4     06/25/03    remove workaround                    ***/
/***   msh  1.5     11/13/03    Make recname declaration const char*.***/
/***                            Narrowed includes to those needed.   ***/
/***                            NOTE: This class has a very dangerous***/
/***                            and un-C++-ish interface and         ***/
/***                            implementation for string retrieval  ***/
/***                            and storage!!                        ***/
/***   dvo  1.6     07/20/12    Unison integration                   ***/
/***                                                                 ***/
/***********************************************************************/

#if !defined (UNISON)
#include <tr_typedefs.h>
#endif

#include <evxa/ProgramControl.hxx>

#if defined (UNISON)
#define EVXA_LOG_NO_SITE 0
#endif

class VarIterator {
    public:
	VarIterator (ProgramControl *program, const char *recname);
	~VarIterator ();

	int Start (int site);
	int Done ();
	int Next ();
	boolean GetVariables (char *&name, char *&data, char *&units);
	int PinStart (int site);
	int PinDone ();
	int PinNext ();
	boolean PinGetVariables (char *&PinName, char *&PinNum, char *&TCNum, char *&PFflag);

    private:
	ProgramControl *Program;
	const char *RecName;
	int NumVars;
	int Site;
	int VNum;
	int Valid;
};
