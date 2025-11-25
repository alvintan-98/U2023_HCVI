
#ifndef CorrectionVector_H
#define CorrectionVector_H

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

#include "RFAPI/RFAPILibrary.h"     // This MUST be FIRST include file in headers!
#include "RFTools/CSTypes.h"
#include "RFTools/CSList.h"
#include "RFTools/CSString.h"

INTERNAL_USE_FILE

class PowerCorrection;

class RFAPI_LINKSPEC CorrectionVector : public CSLinkT<CorrectionVector>
{

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    CorrectionVector
    (
        const CSChar* name = ""
    );

/*======================================================================*
    Copy Constructor
 *======================================================================*/
    CorrectionVector
    (
        const CorrectionVector& vector
    );

/*======================================================================*
    assignment operator
 *======================================================================*/
    CorrectionVector& operator=
    (
        const CorrectionVector& rhs
    );

/*======================================================================*
    Destructor
 *======================================================================*/
    ~CorrectionVector();

/*======================================================================*
    Set the correction to the new list of values. 
    If the list is not in order we will order it.
 *======================================================================*/
    void SetCorrection
    (
        const PowerCorrection* pCorrection,    // [in] vector of corrections
              CSUInt32         correctionCount // [in] length of vector
    );

/*======================================================================*
    Merge an new array of correction values with the current list of
    correction values. If the new array of correction values is not in order
    we will order it.
 *======================================================================*/
    void MergeCorrection
    (
        const PowerCorrection* pCorrection, // [in] vector of corrections
        CSUInt32 correctionCount            // [in] length of vector
    );

/*======================================================================*
    Get the first correction for the specified frequency
    Throws: CSStatus* if out of range, or uncalibrated
 *======================================================================*/
    CSFloat32 GetCorrection
    (
        CSFloat64 frequency_Hz,             // [in] frequency to find
        CSFloat32 power_dB=0                // [in] power level to find
    ) const;

/*======================================================================*
    Get the correction for the specified frequency
    Throws: CSStatus* if out of range
 *======================================================================*/
    CSFloat32 GetCorrectionInterpolated
    (
        CSFloat64 frequency_Hz,             // [in] frequency to find
        CSFloat32 power_dB=0                // [in] power level to find
    ) const;

/*======================================================================*
    Get the count of items
 *======================================================================*/
    CSUInt32 GetCorrectionCount() const;

/*======================================================================*
    Get the pointer to the correction array
 *======================================================================*/
    const PowerCorrection* GetCorrection() const;

/*======================================================================*
    Get the key (for CSList)
 *======================================================================*/
    virtual const CSChar* GetKey();
    
/*======================================================================*
    Set the name of this correction
 *======================================================================*/
    void SetName
    (
        const CSChar* name
    );

/*======================================================================*
    Get the name of this correction
 *======================================================================*/
    const CSChar* GetName() const;

private:

    void FindEntriesAtThisFreqOrLess
    (
        CSFloat64 frequency_Hz, // [in] frequency to find
        CSInt32 &low,           // [out]
        CSInt32 &high           // [out]
    ) const;

    void FindEntriesAtThisFreqOrHigher
    (
        CSFloat64 frequency_Hz, // [in] frequency to find
        CSInt32 &low,           // [out]
        CSInt32 &high           // [out]
    ) const;

    void FindEntriesBoundingThisPower
    (
        CSFloat32 power_dB,     // [in]
        CSInt32 &low,           // [out]
        CSInt32 &high           // [out]
    ) const;

    static CSUInt32 RemoveDuplicates
    (
        PowerCorrection* correctionArray,
        CSUInt32         correctionCount
    );

    CSString         m_name;            // unique name - only used in source correction
    PowerCorrection* m_pCorrection;
    CSInt32          m_correctionCount;
};

#endif

