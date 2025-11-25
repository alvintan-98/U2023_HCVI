
#ifndef CSPhase_H
#define CSPhase_H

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

#ifdef MSVC
#pragma warning( disable : 4514)  
#endif

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSPhase
{

public:

    static CSFloat32 tolerance;		// default is 1.0

/*============================================================*
    Constructor
 *============================================================*/

    CSPhase(
        CSFloat32 freq = 0.0
    )
    : m_Phase(freq)
	{
	}

/*============================================================*
    Copy Constructor
 *============================================================*/

    CSPhase(
        const CSPhase& source
	) : m_Phase(source.m_Phase)
	{
	}

/*============================================================*
    Destructor
 *============================================================*/

   ~CSPhase(){}

/*============================================================*
    Get the value
 *============================================================*/
    CSFloat32 GetFloat32() const {return m_Phase;}

/*============================================================*
    Assignment operator
 *============================================================*/

    CSPhase& operator=(const CSPhase& rhs)
	{
		m_Phase = rhs.m_Phase;
        return *this;
	}

    CSPhase& operator=(CSFloat32 rhs)
	{
		m_Phase = rhs;
        return *this;
	}



/*============================================================*
    Equality operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        const CSPhase& lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        CSFloat32 lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        const CSPhase& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    Inequality operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        const CSPhase& lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        CSFloat32 lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        const CSPhase& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    <= operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        const CSPhase& lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        CSFloat32 lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        const CSPhase& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    >= operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        const CSPhase& lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        CSFloat32 lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        const CSPhase& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    < operators
    All forms DO NOT use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        const CSPhase& lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        CSFloat32 lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        const CSPhase& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    >= operators
    All forms DO NOT use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        const CSPhase& lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        CSFloat32 lhs,
        const CSPhase& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        const CSPhase& lhs,
        CSFloat32 rhs
    );

/*============================================================*
    Addition operators
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSFloat32 operator+ (
        const CSPhase& lhs,
        const CSPhase& rhs
    )
    {
        return lhs.m_Phase + rhs.m_Phase ;
    }

    friend RFTOOLS_LINKSPEC CSFloat32 operator+ (
        const CSPhase& lhs,
              CSFloat32    rhs
    )
    {
        return lhs.m_Phase + rhs ;
    }

    friend RFTOOLS_LINKSPEC CSFloat32 operator+ (
              CSFloat32    lhs,
        const CSPhase& rhs
    )
    {
        return lhs + rhs.m_Phase ;
    }

    CSPhase& operator+= ( const CSPhase& rhs )
	{
        m_Phase += rhs.m_Phase ;
        return *this ;
	}

    CSPhase& operator+= ( CSFloat32 rhs )
	{
        m_Phase += rhs ;
        return *this ;
	}

/*============================================================*
    Subtraction operators
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSFloat32 operator- (
        const CSPhase& lhs,
        const CSPhase& rhs
    )
    {
        return lhs.m_Phase - rhs.m_Phase ;
    }

    friend RFTOOLS_LINKSPEC CSFloat32 operator- (
        const CSPhase& lhs,
              CSFloat32    rhs
    )
    {
        return lhs.m_Phase - rhs ;
    }

    friend RFTOOLS_LINKSPEC CSFloat32 operator- (
              CSFloat32    lhs,
        const CSPhase& rhs
    )
    {
        return lhs - rhs.m_Phase ;
    }

    CSPhase& operator-= ( const CSPhase& rhs )
	{
        m_Phase -= rhs.m_Phase ;
        return *this ;
	}

    CSPhase& operator-= ( CSFloat32 rhs )
	{
        m_Phase -= rhs ;
        return *this ;
	}

/*============================================================*
    Multiplication operators
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSFloat32 operator* (
        const CSPhase& lhs,
        const CSPhase& rhs
    )
    {
        return lhs.m_Phase * rhs.m_Phase;
    }

    friend RFTOOLS_LINKSPEC CSFloat32 operator* (
        const CSPhase& lhs,
              CSFloat32    rhs
    )
    {
        return lhs.m_Phase * rhs;
    }

    friend RFTOOLS_LINKSPEC CSFloat32 operator* (
              CSFloat32    lhs,
        const CSPhase& rhs
    )
    {
        return lhs * rhs.m_Phase;
    }

    CSPhase& operator*= ( const CSPhase& rhs )
	{
        m_Phase *= rhs.m_Phase ;
        return *this ;
	}

    CSPhase& operator*= ( CSFloat32 rhs )
	{
        m_Phase *= rhs ;
        return *this ;
	}

/*============================================================*
    Division operators
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSFloat32 operator/ (
        const CSPhase& lhs,
              CSFloat32    rhs
    )
    {
        return lhs.m_Phase / rhs;
    }

    friend RFTOOLS_LINKSPEC CSFloat32 operator/ (
        const CSPhase& lhs,
        const CSPhase& rhs
    )
    {
        return lhs.m_Phase / rhs.m_Phase;
    }

    friend RFTOOLS_LINKSPEC CSFloat32 operator/ (
              CSFloat32    lhs,
        const CSPhase& rhs
    )
    {
        return lhs / rhs.m_Phase;
    }

    CSPhase& operator/= ( const CSPhase& rhs )
	{
        m_Phase /= rhs.m_Phase ;
        return *this ;
	}

    CSPhase& operator/= ( CSFloat32 rhs )
	{
        m_Phase /= rhs ;
        return *this ;
	}

/*============================================================*
    conversion operator
 *============================================================*/

//    operator CSFloat32(){return m_Phase;}

private:

    CSFloat32   m_Phase;

};


#endif   // ifndef CSPhase_H

