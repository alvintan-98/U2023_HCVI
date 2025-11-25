
# ifndef CSTokenizerFile_H
# define CSTokenizerFile_H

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

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

#include "CSTypes.h"
#include "CSTokenizer.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSTokenizerFile : public CSTokenizer
{
public:

/*============================================================*
    Constructor
 *============================================================*/

    CSTokenizerFile(
        const CSChar* filename,
        CSTableBase& table = StandardTokenizer
    );

/*============================================================*
    Destructor
 *============================================================*/

    ~CSTokenizerFile();

/*============================================================*
    File was correctly loaded
 *============================================================*/

    CSBoolean GetSuccess() const 
    {
        return m_success;
    }

/*============================================================*
    Set up so that we throw errors
 *============================================================*/
    static CSBoolean GetThrowOnError
    (
    );

/*============================================================*
    Set up so that we throw errors
 *============================================================*/
    static void SetThrowOnError
    (
        CSBoolean throwOnError=true
    );

private:

    CSBoolean           m_success;
    static CSBoolean    m_throwOnError;

    CSTokenizerFile(const CSTokenizerFile& tkz);

};

# endif // CSTokenizerFile_H

