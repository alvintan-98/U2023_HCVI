
#ifndef CSComplex32_H
#define CSComplex32_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2001, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments.  |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments.    |
 |                                                       |
 *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include <math.h>
#include "CSDefs.h"
#include "CSTypes.h"


class RFTOOLS_LINKSPEC CSComplex32
{

public:

    static CSBoolean hardLimitTo200dB;        // hard limit DB to -200 ( you wont get NAN or other funny numbers)

/*============================================================*
    Constructor
 *============================================================*/
    CSComplex32(
        CSFloat32 real=0, 
        CSFloat32 imag=0
    );

/*============================================================*
    Copy Constructor
 *============================================================*/
    CSComplex32(
        const CSComplex32& source
    );

/*============================================================*
    Destructor
 *============================================================*/
   ~CSComplex32();

/*============================================================*
    Assignment operator
 *============================================================*/
    CSComplex32& operator=(
        const CSComplex32& source
    );

/*============================================================*
    Assignment operator
 *============================================================*/
    CSComplex32& operator=(
        CSFloat32 source
    );

/*============================================================*
    Complex Abs (magnitude)
 *============================================================*/
    CSFloat32 Abs() const;


/*============================================================================*
    "Straight-Line" interpolation between two complex's. "Percentage" is the
    percent of the second point to use in the interpolation.
 *============================================================================*/
    CSComplex32 Interpolate
    (
        const CSComplex32& secondPoint, // [in]
              CSFloat32    percentage   // [in] Percentage of secondPoint to use
    ) const;


/*============================================================================*
    "Straight-Line" interpolation between two complex's. "Percentage" is the
    percent of the second point to use in the interpolation.
 *============================================================================*/
    void Interpolate
    (
        const CSComplex32& complex1,  // [in]
        const CSComplex32& complex2,  // [in]
              CSFloat32    percentage // [in] Percentage of secondPoint to use
    );


/*============================================================================*
    "Phase/Magnitude" interpolation between two complex's. "Percentage" is
    the percent of the second point to use in the interpolation.
 *============================================================================*/
    CSComplex32 InterpolatePM
    (
        const CSComplex32& secondPoint, // [in]
              CSFloat32    percentage   // [in] Percentage of secondPoint to use
    ) const;

/*============================================================================*
    "Phase/Magnitude" interpolation between two complex's. "Percentage" is
    the percent of the second point to use in the interpolation.
 *============================================================================*/
    void InterpolatePM
    (
        const CSComplex32& complex1,  // [in]
        const CSComplex32& complex2,  // [in]
              CSFloat32    percentage // [in] Percentage of secondPoint to use
    );

/*============================================================*
    magnitude in dB
 *============================================================*/
    CSFloat32 MagDB() const;

/*============================================================*
    magnitude
 *============================================================*/
    CSFloat32 Magnitude() const;

/*============================================================*
    magnitude squared
 *============================================================*/
    CSFloat32 MagSqr() const;

/*============================================================*
    Phase (radians)
 *============================================================*/
    CSFloat32 Phase() const;

 /*============================================================*
    Phase (degrees)
 *============================================================*/
    CSFloat32 PhaseD() const;

/*============================================================*
    Polar conversions
    Returns a complex where 
        Real = mag
        Imag = phase
 *============================================================*/
    CSComplex32 Polar() const;

/*============================================================*
    Convert from polar to rectangular
 *============================================================*/
    CSComplex32 Rectangular() const;

/*============================================================*
    Set the real and imaginary.
 *============================================================*/
    void Set(
        CSFloat32 real,
        CSFloat32 imag = 0.0f
    );

/*============================================================*
    Return the complex sqrt
 *============================================================*/
    CSComplex32 Sqrt() const;

/*============================================================*
    Addition operators
 *============================================================*/
    CSComplex32 operator+=(
        const CSComplex32& rhs
    );

    CSComplex32 operator+=(
        CSFloat32 rhs
    );

    friend RFTOOLS_LINKSPEC CSComplex32 operator+(
        const CSComplex32& lhs, 
        const CSComplex32& rhs
    );

    friend RFTOOLS_LINKSPEC CSComplex32 operator+(
        const CSComplex32& lhs, 
              CSFloat32    rhs
    );

    friend RFTOOLS_LINKSPEC CSComplex32 operator+(
              CSFloat32    lhs, 
        const CSComplex32& rhs
    );

/*============================================================*
    Subtraction operators
 *============================================================*/
    CSComplex32 operator-=(
        const CSComplex32& rhs
    );

    CSComplex32 operator-=(
        CSFloat32 rhs
    );

    friend RFTOOLS_LINKSPEC CSComplex32 operator-(
        const CSComplex32& lhs, 
        const CSComplex32& rhs
    );

    friend RFTOOLS_LINKSPEC CSComplex32 operator-(
        const CSComplex32& lhs, 
              CSFloat32    rhs
    );

    friend RFTOOLS_LINKSPEC CSComplex32 operator-(
              CSFloat32    lhs, 
        const CSComplex32& rhs
    );

//  Unary minus. Ex: - m_complex
    CSComplex32 operator-(
    );

/*============================================================*
    Multiplication operators
 *============================================================*/
    friend RFTOOLS_LINKSPEC CSComplex32 operator*(
        const CSComplex32& lhs, 
        const CSComplex32& rhs
    );

    friend RFTOOLS_LINKSPEC CSComplex32 operator*(
        const CSComplex32& lhs, 
              CSFloat32    rhs
    );

    friend RFTOOLS_LINKSPEC CSComplex32 operator*(
              CSFloat32    lhs, 
        const CSComplex32& rhs
    );

/*============================================================*
    Division operators
 *============================================================*/
    friend RFTOOLS_LINKSPEC CSComplex32 operator/(
        const CSComplex32& lhs, 
        const CSComplex32& rhs
    );

    friend RFTOOLS_LINKSPEC CSComplex32 operator/(
        const CSComplex32& lhs, 
              CSFloat32    rhs
    );

    friend RFTOOLS_LINKSPEC CSComplex32 operator/(
              CSFloat32    lhs, 
        const CSComplex32& rhs
    );

    CSComplex32 operator/=
    (
        CSFloat32 rhs
    );

/*============================================================*
    equality operators
 *============================================================*/

    friend RFTOOLS_LINKSPEC int operator==(
        const CSComplex32& lhs, 
        const CSComplex32& rhs
    );

    friend RFTOOLS_LINKSPEC int operator==(
        const CSComplex32& lhs, 
              CSFloat32    rhs
    );

    friend RFTOOLS_LINKSPEC int operator==(
              CSFloat32    lhs,
        const CSComplex32& rhs
    );

/*============================================================*
    inequality operators
 *============================================================*/

    friend RFTOOLS_LINKSPEC int operator!=(
        const CSComplex32& lhs, 
        const CSComplex32& rhs
    );

    friend RFTOOLS_LINKSPEC int operator!=(
        const CSComplex32& lhs, 
              CSFloat32    rhs
    );

    friend RFTOOLS_LINKSPEC int operator!=(
              CSFloat32    lhs,
        const CSComplex32& rhs
    );


// this is the data

    CSFloat32   m_real;
    CSFloat32   m_imag;

};



//   C S C o m p l e x 6 4

class RFTOOLS_LINKSPEC CSComplex64
{
BEGIN_INTERNAL_USE

public:

    static CSBoolean hardLimitTo200dB; // hard limit DB to -200
                                   // ( you wont get NAN or other funny numbers)


//   C o n s t r u c t o r s

/*============================================================*
    Constructor
 *============================================================*/
    CSComplex64
    (
        CSFloat64 real=0, 
        CSFloat64 imag=0
    );


/*============================================================*
    Copy Constructor
 *============================================================*/
    CSComplex64
    (
        const CSComplex64& source
    );


//   D e s t r u c t o r

/*============================================================*
    Destructor
 *============================================================*/
   ~CSComplex64();


//   O p e r a t o r s

/*============================================================*
    Assignment operator
 *============================================================*/
    CSComplex64& operator=
    (
        const CSComplex64& source
    );


/*============================================================*
    Assignment operator
 *============================================================*/
    CSComplex64& operator=
    (
        CSFloat64 source
    );


/*============================================================*
    Addition operators
 *============================================================*/
    CSComplex64 operator+=
    (
        const CSComplex64& rhs
    );


    CSComplex64 operator+=
    (
        CSFloat64 rhs
    );


    friend RFTOOLS_LINKSPEC CSComplex64 operator+
    (
        const CSComplex64& lhs, 
        const CSComplex64& rhs
    );


    friend RFTOOLS_LINKSPEC CSComplex64 operator+
    (
        const CSComplex64& lhs, 
              CSFloat64    rhs
    );


    friend RFTOOLS_LINKSPEC CSComplex64 operator+
    (
              CSFloat64    lhs, 
        const CSComplex64& rhs
    );


/*============================================================*
    Subtraction operators
 *============================================================*/
    CSComplex64 operator-=
    (
        const CSComplex64& rhs
    );


    CSComplex64 operator-=
    (
        CSFloat64 rhs
    );


    friend RFTOOLS_LINKSPEC CSComplex64 operator-
    (
        const CSComplex64& lhs, 
        const CSComplex64& rhs
    );


    friend RFTOOLS_LINKSPEC CSComplex64 operator-
    (
        const CSComplex64& lhs, 
              CSFloat64    rhs
    );


    friend RFTOOLS_LINKSPEC CSComplex64 operator-
    (
              CSFloat64    lhs, 
        const CSComplex64& rhs
    );


//  Unary minus. Ex: - m_complex
    CSComplex64 operator-();


/*============================================================*
    Multiplication operators
 *============================================================*/
    friend RFTOOLS_LINKSPEC CSComplex64 operator*
    (
        const CSComplex64& lhs, 
        const CSComplex64& rhs
    );


    friend RFTOOLS_LINKSPEC CSComplex64 operator*
    (
        const CSComplex64& lhs, 
              CSFloat64    rhs
    );


    friend RFTOOLS_LINKSPEC CSComplex64 operator*
    (
              CSFloat64    lhs, 
        const CSComplex64& rhs
    );


/*============================================================*
    Division operators
 *============================================================*/
    friend RFTOOLS_LINKSPEC CSComplex64 operator/
    (
        const CSComplex64& lhs, 
        const CSComplex64& rhs
    );


    friend RFTOOLS_LINKSPEC CSComplex64 operator/
    (
        const CSComplex64& lhs, 
              CSFloat64    rhs
    );


    friend RFTOOLS_LINKSPEC CSComplex64 operator/
    (
              CSFloat64    lhs, 
        const CSComplex64& rhs
    );


    CSComplex64 operator/=
    (
        CSFloat64 rhs
    );


/*============================================================*
    equality operators
 *============================================================*/
    friend RFTOOLS_LINKSPEC int operator==
    (
        const CSComplex64& lhs, 
        const CSComplex64& rhs
    );


    friend RFTOOLS_LINKSPEC int operator==
    (
        const CSComplex64& lhs, 
              CSFloat64    rhs
    );


    friend RFTOOLS_LINKSPEC int operator==
    (
              CSFloat64    lhs,
        const CSComplex64& rhs
    );


/*============================================================*
    inequality operators
 *============================================================*/
    friend RFTOOLS_LINKSPEC int operator!=
    (
        const CSComplex64& lhs, 
        const CSComplex64& rhs
    );


    friend RFTOOLS_LINKSPEC int operator!=
    (
        const CSComplex64& lhs, 
              CSFloat64    rhs
    );


    friend RFTOOLS_LINKSPEC int operator!=
    (
              CSFloat64    lhs,
        const CSComplex64& rhs
    );


//   P u b l i c   F u n c t i o n s

/*============================================================*
    Complex Abs (magnitude)
 *============================================================*/
    CSFloat64 Abs() const;


/*============================================================*
    Interpolate between two complex's. "Percentage" is the
    percent of the second point to use in the interpolation.
 *============================================================*/
    CSComplex64 Interpolate
    (
        const CSComplex64& secondPoint, // [in]
              CSFloat64    percentage   // [in]
    ) const;


/*============================================================*
    Interpolate between two complex's. "Percentage" is the
    percent of the second point to use in the interpolation.
 *============================================================*/
    void Interpolate
    (
        const CSComplex64& complex1,  // [in]
        const CSComplex64& complex2,  // [in]
              CSFloat64    percentage // [in]
    );


/*============================================================*
    Magnitude in dB
 *============================================================*/
    CSFloat64 MagDB() const;


/*============================================================*
    Magnitude
 *============================================================*/
    CSFloat64 Magnitude() const;


/*============================================================*
    Magnitude squared
 *============================================================*/
    CSFloat64 MagSqr() const;

/*============================================================*
    Phase in radians
 *============================================================*/
    CSFloat64 CSComplex64::Phase() const
    {
        CSFloat64 phase = 0.0;

        if (m_real == 0.0)
        {
            if (m_imag > 0.0)
            {
                phase = CSDefs::PI / 2.0;
            }
            else if (m_imag < 0.0)
            {
                phase = -CSDefs::PI / 2.0;
            }
        }
        else
        {
            phase = atan2(m_imag, m_real);
        }

        return phase;
    }

/*============================================================*
    Phase in degrees
 *============================================================*/
    CSFloat64 CSComplex64::PhaseD() const
    {
        return Phase() * CSDefs::RAD_TO_DEG;
    }

/*============================================================*
    Polar conversions
    Returns a complex where 
        Real = mag
        Imag = phase
 *============================================================*/
    CSComplex64 Polar() const;


/*============================================================*
    Convert from polar to rectangular
 *============================================================*/
    CSComplex64 Rectangular() const;


/*============================================================*
    Set the real and imaginary
 *============================================================*/
    void Set
    (
        CSFloat64 real,
        CSFloat64 imag = 0.0
    );


/*============================================================*
    Return the complex sqrt
 *============================================================*/
    CSComplex64 Sqrt() const;


//   A t t r i b u t e s   -   p u b l i c

    CSFloat64 m_real;
    CSFloat64 m_imag;

END_INTERNAL_USE

};


/*============================================================*
    compute the average of a vector
    This is a hybrid method which uses the average magnitude,
    and the average phase. 
    The phase is the phase of the sum of the vectors
    Returns: complex average
 *============================================================*/
extern RFTOOLS_LINKSPEC CSComplex32 Average
(
    CSComplex32* pComplex,
    CSUInt32 nElements
);

#endif   // ifndef CSComplex32_H

