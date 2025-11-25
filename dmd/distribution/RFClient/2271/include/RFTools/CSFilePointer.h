
#ifndef CSFilePointer_H
#define CSFilePointer_H

/*=======================================================*
                                                        |
   Copyright (C) 2000, Modulation Instruments, Inc.     |
   7606 N Union Blvd                                    |
   Colorado Springs, CO 80920                           |
                                                        |
   All rights reserved.                                 |
   The source code contained in this file is a          |
   proprietary trade secret of Modulation Instruments   |
   No part of this program may be copied,               |
   transmitted, or duplicated by any means without      |
   prior written approval of Modulation Instruments     |
                                                        |
 *=======================================================*/

/*============================================================*
    This manages file pointers
    When the CSFilePointer goes out of scope, the file is closed
    automatically. Typical use:

    {
        CSFilePointer CSFP = fopen("phlegm.dat", "r");
        ...
        fread(CSFP, ....);
    }

    upon exit from scope, the file will be closed.

 *============================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include <stdio.h>

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSFilePointer
{

public:

/*============================================================*
    Constructor
 *============================================================*/

    CSFilePointer(
        FILE* fp = 0
    ) : m_fp(fp)
    {
    }

/*============================================================*
    Destructor
 *============================================================*/

    ~CSFilePointer()
    {
        if (m_fp != 0)
        {
            fclose(m_fp);
        }
    }

/*============================================================*
    return true if file is opened
 *============================================================*/

    bool IsOpen(){return m_fp != 0;}

/*============================================================*
    return true if file is opened
 *============================================================*/

    bool NotOpen(){return m_fp == 0;}

/*============================================================*
    Get the underlying object
 *============================================================*/

    FILE* GetFP(){return m_fp;}

/*============================================================*
    cast operator to a FILE*
 *============================================================*/

    operator FILE* (){return m_fp;}

/*============================================================*
    Assignment operator
    note that there is not an assignment operator from an CSFilePointer
    this would make 2 CSFPs point to the same file, then when the second
    one closed, it would cause an error
 *============================================================*/

    CSFilePointer& operator = (FILE* fp)
    {
        if ((m_fp != 0) && (m_fp != fp))
        {
            fclose(m_fp);
        }

        m_fp = fp;
        
        return *this;
    }

private:

    FILE*   m_fp;
};

#endif

