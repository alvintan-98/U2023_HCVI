
#ifndef CSPower_H
#define CSPower_H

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

class RFTOOLS_LINKSPEC CSPower
{

public:

    static CSFloat32 tolerance;

/*============================================================*
    Constructor
 *============================================================*/

    CSPower(
        const CSFloat32 power = 0.0
    )
    : m_power(power)
	{
	}

/*============================================================*
    Copy Constructor
 *============================================================*/

    CSPower(
        const CSPower& source
	) : m_power(source.m_power)
	{
	}

/*============================================================*
    Destructor
 *============================================================*/

   ~CSPower(){}

    CSFloat32 GetFloat32() const {return m_power;}

/*============================================================*
    Assignment operator
 *============================================================*/

    CSPower& operator=(const CSPower& rhs)
	{
		m_power = rhs.m_power;
        return *this;
	}

    CSPower& operator=(CSFloat32 rhs)
	{
		m_power = rhs;
        return *this;
	}



/*============================================================*
    Equality operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        const CSPower& lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        CSFloat32 lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        const CSPower& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    Inequality operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        const CSPower& lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        CSFloat32 lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        const CSPower& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    <= operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        const CSPower& lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        CSFloat32 lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        const CSPower& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    >= operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        const CSPower& lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        CSFloat32 lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        const CSPower& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    < operators
    All forms DO NOT use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        const CSPower& lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        CSFloat32 lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        const CSPower& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    >= operators
    All forms DO NOT use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        const CSPower& lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        CSFloat32 lhs,
        const CSPower& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        const CSPower& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    conversion operator
 *============================================================*/

    operator CSFloat32() const {return m_power;}

private:

    CSFloat32   m_power;

};


#endif   // ifndef CSPower_H

