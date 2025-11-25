
#ifndef CalRange_H
#define CalRange_H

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

#include "RFAPI/RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSList.h"
#include "RFTools/CSString.h"
#include <stdio.h>

class CSTokenizer;
class CSDataTree;

INTERNAL_USE_FILE

typedef enum
{
    CAL_RANGE_ELECTRONIC = 0,
    CAL_RANGE_MECHANICAL = 1
} CalRangeType;

/*======================================================================*
    CalRange describes a cal setup
    This is used for both the specification of calibration,
    as well as for the set point when running correction
 *======================================================================*/
class RFAPI_LINKSPEC CalRange : public CSLinkT<CalRange>
{

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    CalRange
    (
        const CSChar* name      // [in] name of range
    );

/*======================================================================*
    Copy Constructor
 *======================================================================*/
    CalRange
    (
        const CalRange& cr      // [in] range
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~CalRange();

/*======================================================================*
    Get the step power
 *======================================================================*/
    CSFloat32 GetStepPower() const;   

/*======================================================================*
    Get the max power level
    This is the SetPoint for electonic attenuation
 *======================================================================*/
    CSFloat32 GetMaxPower() const;

/*======================================================================*
    Get the minimum power
    This is the lowest power to cal at
 *======================================================================*/
    CSFloat32 GetMinPower() const;

/*======================================================================*
    Get the key (for CSList)
 *======================================================================*/
    virtual const CSChar* GetKey();
    
/*======================================================================*
    Get the name
 *======================================================================*/
    const CSChar* GetName() const;

/*======================================================================*
    Get the type
 *======================================================================*/
    CalRangeType GetType() const;

/*======================================================================*
    Load from a tokenizer
 *======================================================================*/
    void Load
    (
        CSTokenizer tkz         // [in] tokenizer to load from
    );

/*======================================================================*
    Load from a tokenizer
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree       // [in] datatree to load from
    );

/*======================================================================*
    save to a file
 *======================================================================*/
    void Save
    (
        FILE* fp,
        const CSChar* indent
    );

/*======================================================================*
    Set the step power
 *======================================================================*/
    void SetStepPower
    (
        CSFloat32 stepPower
    );   

/*======================================================================*
    Set the max power level
    This is the SetPoint for electonic attenuation
 *======================================================================*/
    void SetMaxPower
    (
        CSFloat32 maxPower
    );

/*======================================================================*
    Set the minimum power
    This is the lowest power to cal at
 *======================================================================*/
    void SetMinPower
    (
        CSFloat32 minPower
    );

/*======================================================================*
    Set the name
 *======================================================================*/
    void SetName
    (
        const CSChar* name
    );

/*======================================================================*
    Set the type
 *======================================================================*/
    void SetType
    (
        CalRangeType type 
    );

private:

    CSString        m_name;
    CalRangeType    m_type;
    CSFloat32       m_maxPower;     // set point for electronic
    CSFloat32       m_minPower;     // lowest power to cal at
    CSFloat32       m_stepPower;   // stepping for callibration
};

#endif   // ifndef CalRange_H

