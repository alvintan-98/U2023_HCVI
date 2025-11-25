
/*************************************************************************

                   Copyright (c) 1989-1992 LTX Corporation
                            ALL RIGHTS RESERVED
                   Printed in the United States of America

This software is protected by the copyright law as an unpublished work.

This software is proprietary, trade secrets and confidential information 
of LTX Corporation and may be disclosed and used only as authorized in a 
license agreement authorizing and controlling such use and disclosure. 

                        RESTRICTED RIGHTS LEGEND

Use, duplication or disclosure by the U.S. Government is subject to 
restrictions as set forth in subparagraph (c) (1) (ii) of the Rights in 
Technical Data and Computer Software clause at DFARS 252.227-7013 or 
subparagraphs (c) (1) and (2) of the Commercial Computer 
Software--Restricted Rights clause at 48 CFR 52.227-19 as applicable.

                     LTX Corporation,
                     LTX Park@University Avenue
                     Westwood, Massachusetts 02090-2306

*************************************************************************/
#ifndef EVC_RUNTIME_HXX
#define EVC_RUNTIME_HXX

#include <param_interchange.h>
#include <evc_Pgid.hxx>
#include <symtab.hxx>
#include <evxa/EVX_Types.hxx>

typedef enum 
{
    EVC_DATALOG_ON,
    EVC_DATALOG_FAIL_ONLY,
    EVC_DATALOG_AS_TRIG,
    EVC_DATALOG_OFF
}EVC_DATALOG_TYPE;

typedef enum
{
    EVC_VLSI_MODEL,				/* VLSI PWT digital */
    EVC_MSDI_MODEL,				/* MSDI PWT digital */
    EVC_MSD_MODEL,				/* procedural MSD model */
    EVC_UNKNOWN_MODEL				/* model not in scope */
} EVC_DIGITAL_MODEL_TYPE;

struct evR_CharPoint {
    unsigned int DepPoint	: 16;
    unsigned int IndepPoint	: 16;
};

class evc_Axis;
class evc_Search;

class evc_RunTime {
    public:
	static const char *GetTestObjectName ();		/* return Active Test object name */
	static const char *GetTestColTitle (int column);		/* return Test Title name */
								/* obtain user constraint information */


	static const char *GetEX2HFiAdapter(int &rev);

        static boolean ConnectedToTester();



  
	evc_RunTime ()				{ };
	~evc_RunTime ()				{ };

    private:
	int dummy;
};

#endif				/* #ifndef EVC_RUNTIME_HXX */
