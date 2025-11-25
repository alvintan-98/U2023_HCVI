static char EVX_StreamLookup_cxx_Sccs_Id[80] = "@(#) EVX_StreamLookup.cxx 1.5 11/29/12 14:31:28   c TI";

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : EVX_StreamLookup.cxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 09/08/08 13:54:45
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.EVX_StreamLookup.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  EVX_StreamLookup.cxx             ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***  dvo   1.2     04/27/00    Unique name for SCCS string var      ***/
/***  wbb   1.3     11/12/03    Delete memory used by new            ***/
/***  msh   1.4     08/11/08    Pull in changes Holman made when he  ***/
/***                            debugged the memory leak on 11/5/2003***/
/***  dvo   1.5     09/08/08    Add include to EVX_Streams.hxx for   ***/
/***                            R15.2.0 compatibility                ***/
/***                                                                 ***/
/***********************************************************************/


#include <ctype.h>
#include <string.h>
#include <evxa/EVX_Streams.hxx>
#include <EVX_StreamLookup.hxx>


struct EVX_StreamTblEntry_t
{
	const char* 	name;
	unsigned long	value;
};

EVX_StreamTblEntry_t EVX_StreamTbl[] =
{
	{ "STDOUT",     STDOUT		}, // Test Method stdout
	{ "BOOTUP_MSG", BOOTUP_MSG	}, // tester boot-up messages
	{ "DLIST",	    DLIST 		}, // Cadence dlist
	{ "STDERR",     STDERR		}, // Test Method stderr
	{ "SUM", 	    SUM			}, // Summary
	{ "WMAP",	    WMAP		}, // WaferMap
	{ "CHRTZ",	    CHRTZ 		}, // Characterization
	{ "TRACE",	    TRACE 		}, // Trace
	{ "HWT", 	    HWT			}, // Hardware Tool
	{ "STDHDR",     STDHDR		}, // stdhdr
	{ "OCSOUT",     OCSOUT		}, // ocs display
	{ "STDIN",	    STDIN 		}, // stdin
	{ "EV_DLOG",    EV_DLOG		}, // Default datalog
	{ "RESERV7",    0x2000		}, // reserved
	{ "RESERV6",    0x4000		}, // reserved
	{ "RESERV5",    0x8000		}, // reserved
	{ "DFLT_STRM",  DFLT_STRM 	}, // Use client's default
	{ "RESERV4",    0x20000 	}, // reserved
	{ "RESERV3",    0x40000 	}, // reserved
	{ "RESERV2",    0x80000 	}, // reserved
	{ "RESERV1",    0x100000    }, // reserved
	{ "RESERV0",    0x200000    }, // reserved
	{ "DLUSER9",    DLUSER9		}, // user dlog 9
	{ "DLUSER8",    DLUSER8		}, // user dlog
	{ "DLUSER7",    DLUSER7		}, // user dlog
	{ "DLUSER6",    DLUSER6		}, // user dlog
	{ "DLUSER5",    DLUSER5		}, // user dlog
	{ "DLUSER4",    DLUSER4		}, // user dlog
	{ "DLUSER3",    DLUSER3		}, // user dlog
	{ "DLUSER2",    DLUSER2		}, // user dlog
	{ "DLUSER1",    DLUSER1		}, // user dlog
	{ "DLUSER0",    DLUSER0		}, // user dlog 0
	{ "",    0 }
};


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
*****************************************************************************/
unsigned long LookupEvxStreamSpecifier(const char* stream_list, unsigned long dflt_list)
{
	if (!stream_list) { return dflt_list; }

	unsigned long specifier = 0L;

	// copy list to local buffer for strtok
	char *listbuf = new char[strlen(stream_list)+1];
	strcpy(listbuf, stream_list);
	const char *token_list = " \t|,";
	const char *pszDest = strtok(listbuf, token_list);
	
	// evaluate the destination specifier
	while (pszDest)
	{	// Find the output stream for the named output in pszDest
		while (isspace(*pszDest) || ispunct(*pszDest)) { pszDest++; }	// skip white & punct
		// do a simple linear search
		for (int index = 0; EVX_StreamTbl[index].value; index++)
		{	if (0 == strcmp(pszDest, EVX_StreamTbl[index].name))
			{	specifier |= EVX_StreamTbl[index].value;
				break;
			}
		}
		pszDest = strtok(0, token_list);	// next
	}
        delete[] listbuf; 
	return specifier ? specifier : dflt_list;
}
