
/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments   |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments     |
 |                                                       |
 *=======================================================*/

#ifndef CSTkzTables_H
#define CSTkzTables_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

#include "CSTypes.h"

INTERNAL_USE_FILE

/*============================================================*
    All tables are derived from TableBase
    Do not use it directly
 *============================================================*/

class RFTOOLS_LINKSPEC CSTableBase 
{

public:

    CSTableBase(
        short*  classTable,
        int     classTableSize,
        short*  stateTable,
        int     stateRows,
        int     stateCols
    );

    int GetNextState(
        int currentState, 
        CSChar character
    ) const;

private:

    short*  m_classTable;
    int     m_classTableSize;
    short*  m_stateTable;
    int     m_stateRows;
    int     m_stateCols;
};



/*============================================================*
    Standard table breaks up tokens by all whitespace,
    as well as typical single char token: =,(){} etc
 *============================================================*/

class RFTOOLS_LINKSPEC TkzStandard : public CSTableBase
{
public:
    TkzStandard();
};

#if defined(RFTOOLS_SHARED)
#   ifdef RFTOOLS_PROJECT
        extern CS_EXPORT TkzStandard StandardTokenizer;
#   else
        extern CS_IMPORT TkzStandard StandardTokenizer;
#   endif
#else
    extern TkzStandard StandardTokenizer;
#endif

#endif 
