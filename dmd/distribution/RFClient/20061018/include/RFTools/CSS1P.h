
#ifndef CSS1P_H
#define CSS1P_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

/*======================================================*
 |                                                      |
 | Copyright (C) 2004, Credence Systems Corp.           |
 | 7899 Lexington Drive, Suite 201                      |
 | Colorado Springs, CO 80920                           |
 |                                                      |
 | All rights reserved.                                 |
 | The source code contained in this file is a          |
 | proprietary trade secret of Credence Systems Corp.   |
 | No part of this program may be copied,               |
 | transmitted, or duplicated by any means without      |
 | prior written approval of Credence Systems Corp.     |
 |                                                      |
 *======================================================*/

 /*=======================================================*
  | Purpose:
  |     Object to contain/process S1P files
  |
  *=======================================================*/

#include "CSList.h"
#include "CSString.h"
#include "CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

static const CSUInt32 S1P_S11R_INDEX = 0;
static const CSUInt32 S1P_S11I_INDEX = 1;


struct S1PDataT : public CSLinkT<S1PDataT>
{
    CSFloat64 m_frequency_Hz;
    CSFloat32 m_data[2]; 
};

class CSS1P;

class RFTOOLS_LINKSPEC CSS1P : public CSLinkT<CSS1P>
{

public:

/*============================================================*
    Default Constructor
 *============================================================*/
    CSS1P
    (
        const CSChar* filename = 0
    );


/*============================================================*
    copy Constructor
 *============================================================*/
    CSS1P
    (
        const CSS1P& rhs
    );


/*============================================================*
    Destructor
 *============================================================*/
   ~CSS1P();


/*============================================================*
    Assignment (makes a shallow copy)
 *============================================================*/
    CSS1P& operator=
    (
        const CSS1P& rhs
    );


/*============================================================*
    remove all existing data
 *============================================================*/
    void ClearData();


    CSUInt32 GetCount() const;


    CSFloat64 GetFrequency
    (
        CSUInt32 index
    ) const;


    const CSChar* GetName() const;


    CSUInt32 GetIDNumber() const;


/*============================================================*
    Return various parts of the data
 *============================================================*/
    void GetS11Data
    (
        CSUInt32   index,
        CSFloat32& real,
        CSFloat32& imag
    );


    void GetS11Data
    (
        CSFloat64  frequency,
        CSFloat32& real,
        CSFloat32& imag
    );


    CSFloat32 GetS11Magnitude_dB
    (
        CSUInt32 index
    );


    CSFloat32 GetS11Magnitude_dB
    (
        CSFloat64 Frequency
    );


    CSFloat32 GetS11Phase_Deg
    (
        CSUInt32 index
    );


/*============================================================*
    Load an S1P file and calcuate the magnitudes
 *============================================================*/
    void Load
    (
        const CSString calFileName
    );


/*============================================================*
    Assign a name or id number to this object
 *============================================================*/
    void SetName
    ( 
        CSChar* name
    );


    void SetIDNumber
    (
        CSUInt32 id
    );




private:

    static CSFloat32 CalculateMagnitude_dB
    (
        CSFloat32 real,
        CSFloat32 imag
    );


    static CSFloat32 CalculatePhase_Deg
    (
        CSFloat32 real,
        CSFloat32 imag
    );

/*============================================================*
    Get the magnitude at the given frequency.
    Interpolate if necessary.
    Throw an exception if extrapolation is required.
    This function is optimized for magnitude, so that we don't
    have to keep converting back and forth between mag/phase and
    real/imag representations.
    This could also be implemented via GetData
 *============================================================*/
    CSFloat32 GetMagnitude_dB(
        CSUInt32   realIndex,
        CSUInt32   imagIndex,
        CSFloat64  frequency
    );

    void GetData
    (
        CSUInt32   index1,
        CSUInt32   index2,
        CSFloat64  frequency,
        CSFloat32& real,
        CSFloat32& imag
    );


    CSUInt32          m_idNumber;
    CSString          m_name;
    CSListT<S1PDataT> m_lS1PData;
};

#endif // CSS1P_H

