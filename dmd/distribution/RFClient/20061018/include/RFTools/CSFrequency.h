
#ifndef CSFrequency_H
#define CSFrequency_H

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

class RFTOOLS_LINKSPEC CSFrequency
{

public:

    static CSFloat64 tolerance;		// default is 1.0

/*============================================================*
    Constructor
 *============================================================*/

    CSFrequency(
        CSFloat64 freq = 0.0
    )
    : m_frequency(freq)
	{
	}

/*============================================================*
    Copy Constructor
 *============================================================*/

    CSFrequency(
        const CSFrequency& source
	) : m_frequency(source.m_frequency)
	{
	}

/*============================================================*
    Destructor
 *============================================================*/

   ~CSFrequency(){}

/*============================================================*
    Get the value
 *============================================================*/
    CSFloat64 GetFloat64() const {return m_frequency;}

/*============================================================*
    Assignment operator
 *============================================================*/

    CSFrequency& operator=(const CSFrequency& rhs)
	{
		m_frequency = rhs.m_frequency;
        return *this;
	}

    CSFrequency& operator=(CSFloat64 rhs)
	{
		m_frequency = rhs;
        return *this;
	}



/*============================================================*
    Equality operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        const CSFrequency& lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        CSFloat64 lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator==(
        const CSFrequency& lhs,
        CSFloat64 rhs
    );

/*============================================================*
    Inequality operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        const CSFrequency& lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        CSFloat64 lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator!=(
        const CSFrequency& lhs,
        CSFloat64 rhs
    );

/*============================================================*
    <= operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        const CSFrequency& lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        CSFloat64 lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<=(
        const CSFrequency& lhs,
        CSFloat64 rhs
    );

/*============================================================*
    >= operators
    All forms use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        const CSFrequency& lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        CSFloat64 lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>=(
        const CSFrequency& lhs,
        CSFloat64 rhs
    );

/*============================================================*
    < operators
    All forms DO NOT use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        const CSFrequency& lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        CSFloat64 lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator<(
        const CSFrequency& lhs,
        CSFloat64 rhs
    );

/*============================================================*
    >= operators
    All forms DO NOT use tolerance
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        const CSFrequency& lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        CSFloat64 lhs,
        const CSFrequency& rhs
    );

    friend RFTOOLS_LINKSPEC CSBoolean operator>(
        const CSFrequency& lhs,
        CSFloat64 rhs
    );

/*============================================================*
    Addition operators
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSFloat64 operator+ (
        const CSFrequency& lhs,
        const CSFrequency& rhs
    )
    {
        return lhs.m_frequency + rhs.m_frequency ;
    }

    friend RFTOOLS_LINKSPEC CSFloat64 operator+ (
        const CSFrequency& lhs,
              CSFloat64    rhs
    )
    {
        return lhs.m_frequency + rhs ;
    }

    friend RFTOOLS_LINKSPEC CSFloat64 operator+ (
              CSFloat64    lhs,
        const CSFrequency& rhs
    )
    {
        return lhs + rhs.m_frequency ;
    }

    CSFrequency& operator+= ( const CSFrequency& rhs )
	{
        m_frequency += rhs.m_frequency ;
        return *this ;
	}

    CSFrequency& operator+= ( CSFloat64 rhs )
	{
        m_frequency += rhs ;
        return *this ;
	}

/*============================================================*
    Subtraction operators
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSFloat64 operator- (
        const CSFrequency& lhs,
        const CSFrequency& rhs
    )
    {
        return lhs.m_frequency - rhs.m_frequency ;
    }

    friend RFTOOLS_LINKSPEC CSFloat64 operator- (
        const CSFrequency& lhs,
              CSFloat64    rhs
    )
    {
        return lhs.m_frequency - rhs ;
    }

    friend RFTOOLS_LINKSPEC CSFloat64 operator- (
              CSFloat64    lhs,
        const CSFrequency& rhs
    )
    {
        return lhs - rhs.m_frequency ;
    }

    CSFrequency& operator-= ( const CSFrequency& rhs )
	{
        m_frequency -= rhs.m_frequency ;
        return *this ;
	}

    CSFrequency& operator-= ( CSFloat64 rhs )
	{
        m_frequency -= rhs ;
        return *this ;
	}

/*============================================================*
    Multiplication operators
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSFloat64 operator* (
        const CSFrequency& lhs,
        const CSFrequency& rhs
    )
    {
        return lhs.m_frequency * rhs.m_frequency;
    }

    friend RFTOOLS_LINKSPEC CSFloat64 operator* (
        const CSFrequency& lhs,
              CSFloat64    rhs
    )
    {
        return lhs.m_frequency * rhs;
    }

    friend RFTOOLS_LINKSPEC CSFloat64 operator* (
              CSFloat64    lhs,
        const CSFrequency& rhs
    )
    {
        return lhs * rhs.m_frequency;
    }

    CSFrequency& operator*= ( const CSFrequency& rhs )
	{
        m_frequency *= rhs.m_frequency ;
        return *this ;
	}

    CSFrequency& operator*= ( CSFloat64 rhs )
	{
        m_frequency *= rhs ;
        return *this ;
	}

/*============================================================*
    Division operators
 *============================================================*/

    friend RFTOOLS_LINKSPEC CSFloat64 operator/ (
        const CSFrequency& lhs,
              CSFloat64    rhs
    )
    {
        return lhs.m_frequency / rhs;
    }

    friend RFTOOLS_LINKSPEC CSFloat64 operator/ (
        const CSFrequency& lhs,
        const CSFrequency& rhs
    )
    {
        return lhs.m_frequency / rhs.m_frequency;
    }

    friend RFTOOLS_LINKSPEC CSFloat64 operator/ (
              CSFloat64    lhs,
        const CSFrequency& rhs
    )
    {
        return lhs / rhs.m_frequency;
    }

    CSFrequency& operator/= ( const CSFrequency& rhs )
	{
        m_frequency /= rhs.m_frequency ;
        return *this ;
	}

    CSFrequency& operator/= ( CSFloat64 rhs )
	{
        m_frequency /= rhs ;
        return *this ;
	}

/*============================================================*
    conversion operator
 *============================================================*/

//    operator CSFloat64(){return m_frequency;}

private:

    CSFloat64   m_frequency;

};


#endif   // ifndef CSFrequency_H

