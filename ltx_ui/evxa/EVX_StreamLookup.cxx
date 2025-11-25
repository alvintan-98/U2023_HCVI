/*****************************************************************************************

  Copyright (C) LTX Corp. 1999-2003 ALL RIGHTS RESERVED

  Module : EVX_StreamLookup.cxx
  Purpose: Provides capability to build an EVX stream specifier list using a text string.

  Tabs   : 4 places.

  History:
	1999.11.30 - Michael Holman
		-Original
	2001.11.30 - Michael Holman
		-Made lookup case insensitive.
	2003.11.05 - Michael Holman
		-Fixed memory leak in LookupEvxStreamSpecifier (lacked delete).
		-Rewrote routine to use a neater algorithm without strtok & without buffer alloc.
		-Added a module test (see: .sqa.cxx)
*****************************************************************************************/

#include <cctype>
#include <cstring>
#include <strings.h>	// for strncasecmp
#include "EVX_StreamLookup.hxx"
using namespace std;


struct EVX_StreamTblEntry_t
{
	const char* 	name;
	unsigned int	value;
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
	{ "EXTVALIDATION",    EXTVALIDATION }, // Extended Validation
	{ "HWT", 	    HWT			}, // Hardware Tool
	{ "STDHDR",     STDHDR		}, // stdhdr
	{ "OCSOUT",     OCSOUT		}, // ocs display
	{ "STDIN",	    STDIN 		}, // stdin
	{ "EV_DLOG",    EV_DLOG		}, // Default datalog
	{ "RESERV7",    0x2000 		}, // reserved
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

