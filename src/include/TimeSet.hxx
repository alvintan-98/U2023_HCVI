#ifndef  EVO_TIMESET_HXX
#define EVO_TIMESET_HXX

/*
  Confidential and Proprietary.  Copyright 2006 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file is the header file for the EVO_TimeSet class
  Created:      11/1/06 Henk Zantman
  Source:       /vobs/src/4gl/class/TimeSet/TimeSet.cxx

*/

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif // SYMTAB_HXX

#ifndef EV_DIGITALBASE_HXX
#include <EV_DigitalBase.hxx>
#endif

#ifndef STATUSDATA_HXX
#include <StatusData.hxx>
#endif

class VFlatArray;
#define EV_T0ExprName     "T0"
#define EV_T0PerExprName  "T0Per"
#define EV_T0FreqExprName "T0Freq"
#define EV_C0ExprName     "C0"
#define EV_C0PerExprName  "C0Per"
#define EV_C0FreqExprName "C0Freq"
#define EV_TIMESETROW_PREFIX "TSR"
#define EV_TS_PINS_EXPR_NAME "Pins"

#define EV_TSMAX_EDGES 8
#define EV_TS_RESERVED_INDEX 0

#define EV_INVALID_TSRID -1

enum EV_TS_Flags {
    EV_TS_Virgin          = 0x00000000,     // virgin setting, hence no dirty bits
    EV_TS_FMT_Dirty       = 0x00000001,     // format selection changed
    EV_TS_TMG_Dirty       = 0x00000002,     // timing selection changed
    EV_TS_NumSec_Dirty    = 0x00000004,     // a change in the number of sections
    EV_TS_Pins_Dirty      = 0x00000008,     // pin selection changed
    EV_TS_T0_Dirty        = 0x00000010,     // T0 selection changed
    EV_TS_C0_Dirty        = 0x00000020,     // C0 selection changed
    EV_TS_RESOLVE_ERROR   = 0x00000040,     // used by EVO_TimeSet to indicate that one or more sub objects contains a user error.
    EV_TS_REQUIRES_IO     = 0x00000080,     // time set row has an IO requirement (this bit is only used the TimeSetRow)
    EV_TS_IO_BITS         = EV_TS_REQUIRES_IO,
    EV_TS_NumRow_Dirty    = 0x00000100      // a change in the number of time set rows
};

enum EV_TS_Component {    // used to identify the section type of the time set container object
    EV_TS_FIRST_FMT,
    EV_TS_DRV = EV_TS_FIRST_FMT,
    EV_TS_CMP,
    EV_TS_LAST_FMT
};

enum EV_TS_DataFields {   // used to identify the different data fields of the time set container object
    EV_TS_T0,             // addresses the T0 user's expression
    EV_TS_T0_FREQ,        // addresses the T0 expression in terms of frequency
    EV_TS_T0_PERIOD,      // addresses the T0 expression in terms of time
    EV_TS_C0,             // addresses the C0 user's expression
    EV_TS_C0_FREQ,        // addresses the C0 expression in terms of frequency
    EV_TS_C0_PERIOD,      // addresses the C0 expression in terms of time
    EV_TS_C1,             // addresses the C1 user's expression
    EV_TS_C1_FREQ,        // addresses the C1 expression in terms of frequency
    EV_TS_C1_PERIOD,      // addresses the C1 expression in terms of time
    EV_TS_C2,             // addresses the C2 user's expression
    EV_TS_C2_FREQ,        // addresses the C2 expression in terms of frequency
    EV_TS_C2_PERIOD,      // addresses the C2 expression in terms of time
    EV_TS_C3,             // addresses the C3 user's expression
    EV_TS_C3_FREQ,        // addresses the C3 expression in terms of frequency
    EV_TS_C3_PERIOD,      // addresses the C3 expression in terms of time
    EV_TS_PINS,           // addresses the Pins expression 
    EV_TS_FORMAT,         // addresses the Format selection
    EV_TS_TIMING,         // addresses the user timing expression from the UI's view point
    EV_TS_TIMING_INTER,   // addresses the user timing expression from the format definition's view point
    EV_TS_ROW_NAME,       // addresses the row name
    EV_TS_LAST_FIELD
};

enum EV_TS_CellType {     // used to identify the cell type as either label or data
    EV_TS_LABEL,
    EV_TS_DATA,
    EV_TS_LAST_TYPE
};


//-------------------------------------------------------------------------------------------------------------------
// EVO_TimeSet class 
//-------------------------------------------------------------------------------------------------------------------
class EVO_TimeSet : public BaseSymbol
{
public: 
    EVO_TimeSet ();
    EVO_TimeSet (const char* name );
    EVO_TimeSet (const EVO_TimeSet & other);
    virtual ~EVO_TimeSet ();                           // Destructor
};
#endif





