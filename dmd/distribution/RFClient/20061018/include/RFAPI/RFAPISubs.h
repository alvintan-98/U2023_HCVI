
#ifndef RFAPISubs_H
#define RFAPISubs_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2003, Credence Systems Corp.                           |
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

class CSTokenizer;
class CSComplex32;

/*======================================================================*
    Various support functions for RFAPI
 *======================================================================*/

/*======================================================================*
    Check that the array is large enough, and reallocate
    as necessary
 *======================================================================*/
void RFAPI_LINKSPEC CheckAndReallocate
(
    CSUInt32  newSize,              // [in] number of points required
    CSUInt32& m_nPointsAllocated,   // [in, out] number of points allocated
    CSFloat32*& pData,              // [in, out] data array
    CSBoolean copyOldArray=false    // [in] copy the data from the old array if true
);

/*======================================================================*
    Check that the array is large enough, and reallocate
    as necessary
 *======================================================================*/
void RFAPI_LINKSPEC CheckAndReallocate
(
    CSUInt32  newSize,              // [in] number of points required
    CSUInt32& m_nPointsAllocated,   // [in, out] number of points allocated
    CSComplex32*& pData,            // [in, out] data array
    CSBoolean copyOldArray=false    // [in] copy the data from the old array if true
);

/*======================================================================*
    Check that the array is large enough, and reallocate
    as necessary (uses 2 arrays, such as I and Q)
 *======================================================================*/
void RFAPI_LINKSPEC CheckAndReallocate
(
    CSUInt32  newSize,              // [in] number of points required
    CSUInt32& m_nPointsAllocated,   // [in, out] number of points allocated
    CSFloat32*& pIData,             // [in, out] data array
    CSFloat32*& pQData,             // [in, out] data array
    CSBoolean copyOldArray=false    // [in] copy the data from the old array if true
);

/*======================================================================*
    Check that the array is large enough, and reallocate
    as necessary
 *======================================================================*/
void RFAPI_LINKSPEC CheckAndReallocate
(
    CSUInt32  newSize,              // [in] number of points required
    CSUInt32& m_nPointsAllocated,   // [in, out] number of points allocated
    CSFloat64*& pData,              // [in, out] data array
    CSBoolean copyOldArray=false    // [in] copy the data from the old array if true
);

/*======================================================================*
    Load an array of complex numbers from a tokenizer
    this handles formats such as LEHEX 
    trailing } is not consumed
 *======================================================================*/
void RFAPI_LINKSPEC LoadComplex32Array
(
    CSTokenizer& tkz,               // [in] tokenizer to load from
    CSUInt32 length,                // [in] length of the passed array (#complex)
    CSComplex32* pArray             // [out] where to put the results
);

/*======================================================================*
    Load an array of float32 numbers from a tokenizer
    this handles formats such as LEHEX 
    trailing } is not consumed
 *======================================================================*/
void RFAPI_LINKSPEC LoadFloat32Array
(
    CSTokenizer& tkz,               // [in] tokenizer to load from
    CSUInt32 length,                // [in] length of the passed array (#floats)
    CSFloat32* pArray               // [out] where to put the results
);

/*======================================================================*
    Load an array of float32 I & Q interleaved numbers from a tokenizer
    this handles formats such as LEHEX 
    trailing } is not consumed
 *======================================================================*/
void RFAPI_LINKSPEC LoadFloat32Array
(
    CSTokenizer& tkz,               // [in] tokenizer to load from
    CSUInt32 length,                // [in] length of the passed array (#floats)
    CSFloat32* pIArray,             // [out] where to put the I results
    CSFloat32* pQArray              // [out] where to put the Q results
);

/*======================================================================*
    Load an array of float32 numbers from a tokenizer
    this handles formats such as LEHEX 
    trailing } is not consumed
 *======================================================================*/
void RFAPI_LINKSPEC LoadFloat64Array
(
    CSTokenizer& tkz,               // [in] tokenizer to load from
    CSUInt32 length,                // [in] length of the passed array (#floats)
    CSFloat64* pArray               // [out] where to put the results
);


#endif
