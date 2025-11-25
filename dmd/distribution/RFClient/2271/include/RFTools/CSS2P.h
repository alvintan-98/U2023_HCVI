
#ifndef CSS2P_H
#define CSS2P_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

/*======================================================*
 |                                                      |
 | Copyright (C) 2002, Credence Systems Corp.           |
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
  |     Object to contain/process S2P files
  |
  *=======================================================*/

#include "CSList.h"
#include "CSString.h"
#include "CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

static const CSUInt32 S2P_S11R_INDEX = 0;
static const CSUInt32 S2P_S11I_INDEX = 1;
static const CSUInt32 S2P_S12R_INDEX = 2;
static const CSUInt32 S2P_S12I_INDEX = 3;
static const CSUInt32 S2P_S21R_INDEX = 4;
static const CSUInt32 S2P_S21I_INDEX = 5;
static const CSUInt32 S2P_S22R_INDEX = 6;
static const CSUInt32 S2P_S22I_INDEX = 7;

struct S2PDataT : public CSLinkT<S2PDataT>
{
    CSFloat64 m_frequency_Hz;
    CSFloat32 m_data[8]; 
};

class CSS2P;

class RFTOOLS_LINKSPEC CSS2P : public CSLinkT<CSS2P>
{

public:

/*============================================================*
    Default Constructor
 *============================================================*/
    CSS2P
    (
        const CSChar* filename = 0
    );


/*============================================================*
    copy Constructor
 *============================================================*/
    CSS2P
    (
        const CSS2P& rhs
    );


/*============================================================*
    Destructor
 *============================================================*/
   ~CSS2P();


/*============================================================*
    Assignment (makes a shallow copy)
 *============================================================*/
    CSS2P& operator=
    (
        const CSS2P& rhs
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


    void GetS12Data
    (
        CSUInt32   index,
        CSFloat32& real,
        CSFloat32& imag
    );


    void GetS12Data
    (
        CSFloat64  frequency,
        CSFloat32& real,
        CSFloat32& imag
    );


    CSFloat32 GetS12Magnitude_dB
    (
        CSUInt32 index
    );


    CSFloat32 GetS12Magnitude_dB
    (
        CSFloat64 Frequency
    );


    CSFloat32 GetS12Phase_Deg
    (
        CSUInt32 index
    );


    void GetS21Data
    (
        CSUInt32   index,
        CSFloat32& real,
        CSFloat32& imag
    );


    void GetS21Data
    (
        CSFloat64  frequency,
        CSFloat32& real,
        CSFloat32& imag
    );


    CSFloat32 GetS21Magnitude_dB
    (
        CSUInt32 index
    );


    CSFloat32 GetS21Magnitude_dB
    (
        CSFloat64 Frequency
    );


    CSFloat32 GetS21Phase_Deg
    (
        CSUInt32 index
    );


    void GetS22Data
    (
        CSUInt32   index,
        CSFloat32& real,
        CSFloat32& imag
    );


    void GetS22Data
    (
        CSFloat64  frequency,
        CSFloat32& real,
        CSFloat32& imag
    );


    CSFloat32 GetS22Magnitude_dB
    (
        CSUInt32 index
    );


    CSFloat32 GetS22Magnitude_dB
    (
        CSFloat64 Frequency
    );


    CSFloat32 GetS22Phase_Deg
    (
        CSUInt32 index
    );


/*============================================================*
    Load an S2P file and calcuate the magnitudes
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
    CSListT<S2PDataT> m_lS2PData;
};

#endif // CSS2P_H

