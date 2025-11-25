
#ifndef CSTolerance_H
#define CSTolerance_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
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

#include "CSTypes.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSTolerance32
{

public:

/*============================================================*
    Constructor
 *============================================================*/

    CSTolerance32(
        const CSFloat32 value = 0.0
    )
    : m_value(value)
	{
	}

/*============================================================*
    Copy Constructor
 *============================================================*/

    CSTolerance32(
        const CSTolerance& source
	) : m_value(source.m_value)
	{
	}

/*============================================================*
    Destructor
 *============================================================*/

   ~CSTolerance(){}

/*============================================================*
    Assignment operator
 *============================================================*/

    CSTolerance& operator=(const CSTolerance& rhs)
	{
		m_tolerance = rhs.m_tolerance;
        return *this;
	}

    CSTolerance& operator=(CSFloat32 rhs)
	{
		m_tolerance = rhs;
        return *this;
	}



/*============================================================*
    Equality operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        const CSTolerance& lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        CSFloat32 lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        const CSTolerance& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    Inequality operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        const CSTolerance& lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        CSFloat32 lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        const CSTolerance& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    <= operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        const CSTolerance& lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        CSFloat32 lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        const CSTolerance& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    >= operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        const CSTolerance& lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        CSFloat32 lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        const CSTolerance& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    < operators
    All forms DO NOT use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        const CSTolerance& lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        CSFloat32 lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        const CSTolerance& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    >= operators
    All forms DO NOT use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        const CSTolerance& lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        CSFloat32 lhs,
        const CSTolerance& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        const CSTolerance& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    conversion operator
 *============================================================*/

    operator CSFloat32(){return m_tolerance;}

private:

    CSFloat32   m_value;

};


#endif   // ifndef CSTolerance_H

