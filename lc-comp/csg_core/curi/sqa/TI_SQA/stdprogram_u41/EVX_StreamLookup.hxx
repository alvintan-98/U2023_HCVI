
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : EVX_StreamLookup.hxx                
        VERSION NO.     : 1.7
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 08/11/08 18:00:41
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.EVX_StreamLookup.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  EVX_StreamLookup.hxx             ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***   dvo  1.2     04/27/00    Unique name for SCCS string var      ***/
/***   dvo  1.3     07/25/00    Add define VX250 for R10.5.2         ***/
/***   dvo  1.4     07/25/00    Remove define in R10.6.1, change     ***/
/***                            tm_globals to std_globs              ***/
/***   dvo  1.5     10/07/00    Eliminate static char SCCS line      ***/
/***   dvo  1.6     12/12/00    Change DeltaFlex_Serial to TIHandler ***/
/***   msh  1.7     08/11/08    Pull in changes Holman made when he  ***/
/***                            debugged the memory leak on 11/5/2003***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Module : EVX_StreamLookup.hxx
  Purpose: Get stream bit fields from text list of streams. For use with EVX readln,
  writeln functions etc. when run-time configurability is desired.

  Tabs set to 4

  History:
	1.00 - 1999.11.30 - Michael Holman
		Original
 *****************************************************************************************/

#if !defined(_EVX_StreamLookup_HXX_)
#define _TIHandler_HXX_

#include "std_globs.hxx"



/*****************************************************************************
* *** LookupEvxStreamSpecifier ***
*
*  DESCRIPTION:
*	Returns a value that is the bitwise OR of the stream specifiers denoted
*	in the stream_list string. This string can contain a list of streams
*	separated by spaces. If the stream_list is null or has no text that
*	matches the available choices the default value dflt_list is returned.
*	Also accepts an input string with comma or fence (|) separators.
*	Example inputs: "STDOUT EV_DLOG" "STDOUT | EV_DLOG" "STDOUT,EV_DLOG"
*	Valid stream names for stream_list:
*		"STDOUT"		- Test Method stdout
*		"BOOTUP_MSG"	- tester boot-up messages
*		"DLIST"			- Cadence dlist
*		"STDERR"		- Test Method stderr
*		"SUM"			- Summary
*		"WMAP"			- WaferMap
*		"CHRTZ"			- Characterization
*		"TRACE"			- Trace
*		"HWT"			- Hardware Tool
*		"STDHDR"		- stdhdr
*		"OCSOUT"		- ocs display
*		"STDIN"			- stdin
*		"EV_DLOG"		- Default datalog
*		"RESERV7"		- reserved
*		"RESERV6"		- reserved
*		"RESERV5"		- reserved
*		"DFLT_STRM"		- Use client's default
*		"RESERV4"		- reserved
*		"RESERV3"		- reserved
*		"RESERV2"		- reserved
*		"RESERV1"		- reserved
*		"RESERV0"		- reserved
*		"DLUSER9"		- user dlog 9
*		"DLUSER8"		- user dlog
*		"DLUSER7"		- user dlog
*		"DLUSER6"		- user dlog
*		"DLUSER5"		- user dlog
*		"DLUSER4"		- user dlog
*		"DLUSER3"		- user dlog
*		"DLUSER2"		- user dlog
*		"DLUSER1"		- user dlog
*		"DLUSER0"		- user dlog 0
*****************************************************************************/
unsigned long LookupEvxStreamSpecifier(const char* stream_list, unsigned long dflt_list = DFLT_STRM);

#endif // _EVX_StreamLookup_HXX_
