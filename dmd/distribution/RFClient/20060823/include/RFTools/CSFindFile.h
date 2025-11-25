
/*======================================================================*
 |                                                                      |
 | Copyright (C) 2004, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"

INTERNAL_USE_FILE

class CSFindFileInternal;

/*======================================================================*
    Load a library
 *======================================================================*/

class RFTOOLS_LINKSPEC CSFindFile
{
public:

/*======================================================================*
    Constructor
 *======================================================================*/
    CSFindFile();

/*======================================================================*
    Destructor
 *======================================================================*/
    ~CSFindFile();
    
/*======================================================================*
    Close the current search context
    You do not need to call this between calls to GetFirst
    This only needs to be called if you are leaving the object around
    for a long time, and would like to free the resources
 *======================================================================*/
    void Close();
    
/*======================================================================*
    Find the first file which matches the pattern
    Returns NULL if not found
 *======================================================================*/
    const CSChar* FindFirst
    (
        const CSChar* pattern       // pattern (including path)
    );
    
/*======================================================================*
    Find the first file which matches the pattern
    Returns NULL if not found
    This is another signature, both versions are followed by FindNext
 *======================================================================*/
    const CSChar* FindFirst
    (
        const CSChar* directory,
        const CSChar* pattern       // pattern within the directory
    );
    
/*======================================================================*
    Find the next file which matches the pattern specified in FindFirst
    Returns NULL when no more files available
 *======================================================================*/
    const CSChar* FindNext();

    
private:

    CSFindFileInternal*     m_pInternal;
};

