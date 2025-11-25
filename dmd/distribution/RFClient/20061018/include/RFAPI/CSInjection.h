
#ifndef CSInjection_H
#define CSInjection_H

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

#include "RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSTypes.h"

INTERNAL_USE_FILE

/*======================================================================*
    CSInjection manages loading/saving of CREDENCE INJECTION files
 *======================================================================*/
class RFAPI_LINKSPEC CSInjection
{

public:

/*======================================================================*
    Default Constructor
 *======================================================================*/
    CSInjection();

/*======================================================================*
    Destructor
 *======================================================================*/
   ~CSInjection();

/*======================================================================*
    Get the length of one buffer
 *======================================================================*/
    CSUInt32 GetBufferLength() const;

/*======================================================================*
    Get the data
 *======================================================================*/
    const CSFloat32* GetData() const;

/*======================================================================*
    Get the number of buffers
 *======================================================================*/
    CSUInt32 GetNBuffers() const;

/*======================================================================*
    Load from a file
 *======================================================================*/
    void Load
    (
        const CSChar* filename              // [in] file to load from
    );

/*======================================================================*
    Save to a file
 *======================================================================*/
    void Save
    (
        const CSChar* filename              // [in] file to save to
    ) const;

/*======================================================================*
    Set the data
    (data is copied - the caller is responsible for deletion of the original)
    total data length should be nBuffers*nElementsPerBuffer
 *======================================================================*/
    void SetData
    (
        const CSFloat32* pData,             // [in] pointer to data
        CSUInt32 nElementsPerBuffer,        // [in] number of elements in one buffer
        CSUInt32 nBuffers=1                 // [in] number of buffers
    );
    
private:

    CSUInt32    m_nBuffers;
    CSUInt32    m_nElementsPerBuffer;
    CSFloat32*  m_pData;    
};

#endif
