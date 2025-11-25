/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// CTime extension class
// 
// This class adds micro seconds to CTime, and provides some extra services.
// It is meant to be used interchangably with CTime.
//
// Extra services:
// 1. A constructor that converts from a CString time representation, which was 
//    previously formatted with our "default" format.  Allows UTC and local times.
// 2. Double operators that allow the time to be manipulated as seconds.microseconds.
// 3. A Format that provides a "default" format, and also formats the microseconds.
//    Allows UTC and local times.
// 4. asIsoString that formats strings with a format compatible with databases
//    and timestamps. Allows UTC and local times.
// 5. A stream dump.
// 6. String Comparision operators that compare "default" formatted strings to StiTimes.
//---------------------------------------------------------------------------

#include "stdafx.h"

#include "StiTime.h"
#define MICROSECONDS 1000000.0

StiTime::StiTime ()
{
//---------------------------------------------------------------------------
// This constructor constructs a new time equal to now.
//---------------------------------------------------------------------------
    m_cTime = CTime::GetCurrentTime();
	SetMicroSeconds (0);
}

StiTime::StiTime (const CTime& t)
{
//---------------------------------------------------------------------------
// Copy constructor, time part.
//---------------------------------------------------------------------------
    m_cTime = t;
	SetMicroSeconds (0);
} 

StiTime::StiTime (const StiTime& source)
{
//---------------------------------------------------------------------------
// Copy constructor.
//---------------------------------------------------------------------------
    *this = source;
}

StiTime::StiTime (time_t t)
{
//---------------------------------------------------------------------------
// Copy constructor, time part.
//---------------------------------------------------------------------------
    m_cTime = t;
	SetMicroSeconds (0);
} 

StiTime::StiTime (int year, int month, int day, int hour, int minute, int second, 
                  int microSecond, int dst, BOOL utc)
{
//---------------------------------------------------------------------------
// Time constructor from all the component parts.
//---------------------------------------------------------------------------
	SetMicroSeconds (microSecond);
	if (year < 39)      // Assume 2 digit year before 39 is year 2000.
        year += 100;
    if (year < 1900)	// year is expected to be 4 digit.  Minimum is 1900.
		year += 1900;

	m_cTime = CTime (year, month, day, hour, minute, second, dst);
    if (utc)
    {
    	m_cTime = CTime (year, month, day, hour, minute, second, 0);
        m_cTime -= _timezone;
    }
}

StiTime::StiTime (const CString& source, BOOL utc)
{
//---------------------------------------------------------------------------
// Time constructor from a string that was formatted with the "default" 
// format specifications.
//---------------------------------------------------------------------------
	SetMicroSeconds (0);
    int month, day, year, hour, minute, second;
    CString modified = source;

    while (modified.GetLength() - modified.Find('.') <= 6)// Make sure there are 6 digits
        modified += '0';                                // behind the decimal point. (microseconds)
    
    sscanf(modified,"%d/%d/%d %d:%d:%d.%ld",
          &month,
          &day,
          &year,
          &hour,
          &minute,
          &second,
          &m_microSeconds);

	if (year < 39)      // Assume 2 digit year before 39 is year 2000.
        year += 100;
    if (year < 1900)	// year is expected to be 4 digit.  Minimum is 1900.
		year += 1900;

	m_cTime = CTime (year, month, day, hour, minute, second);
    if (utc)
    {
    	m_cTime = CTime (year, month, day, hour, minute, second, 0);
        m_cTime -= _timezone;
    }
}

StiTime::StiTime (double dd)
{
//---------------------------------------------------------------------------
// Time contructor from a double (Seconds.MicroSeconds).
//---------------------------------------------------------------------------
	*this = dd;
} 


StiTime::~StiTime() 
{
} 

StiTime& StiTime::operator = (const StiTime& source)
{
//---------------------------------------------------------------------------
// Time assignment operator.
//---------------------------------------------------------------------------
    m_cTime = source.GetTime();
    SetMicroSeconds  (source.GetMicroSeconds());
    
    return *this;
}

StiTime& StiTime::operator = (const double& dd)
{
//---------------------------------------------------------------------------
// Time assigment from a double (Seconds.MicroSeconds).
//---------------------------------------------------------------------------
    if (dd >= 0.0)
    {
    	long secondsPart = (long) dd;
	    m_cTime = secondsPart;
        SetMicroSeconds( (long) (( dd - (double) secondsPart ) * MICROSECONDS) );
    }
    return *this;
}

BOOL StiTime::operator == (const CString& str) const
{
//---------------------------------------------------------------------------
// Time comparison operator with "default" formatted string.
//---------------------------------------------------------------------------
    StiTime sourceTime (str, false);    
    return *this == sourceTime;
}

BOOL StiTime::operator == (const StiTime& source) const
{
//---------------------------------------------------------------------------
// Time comparison operator.
//---------------------------------------------------------------------------
    return (GetTime()         == source.GetTime() &&
            GetMicroSeconds() == source.GetMicroSeconds());
}

BOOL StiTime::operator < (const CString& str) const    // Doble time - string comparison.
{
//---------------------------------------------------------------------------
// Time comparison operator with "default" formatted string.
//---------------------------------------------------------------------------
    StiTime sourceTime (str, false);    
    return *this < sourceTime;
}

BOOL StiTime::operator < (const StiTime& source) const    // Doble time comparison.
{
//---------------------------------------------------------------------------
// Time comparison operator.
//---------------------------------------------------------------------------
    if (GetTime() == source.GetTime())
        return GetMicroSeconds() < source.GetMicroSeconds();
    else
        return GetTime() < source.GetTime();
}

StiTime StiTime::operator -= (long l) 
{
//---------------------------------------------------------------------------
// CTime seconds manipulation.
//---------------------------------------------------------------------------
	return m_cTime -= l;
}

StiTime StiTime::operator += (long l) 
{
//---------------------------------------------------------------------------
// CTime seconds manipulation.
//---------------------------------------------------------------------------
	return m_cTime += l;
}

StiTime StiTime::operator -= (double duration) 
{
//---------------------------------------------------------------------------
// StiTime manipulation as a double.
//---------------------------------------------------------------------------
    if (duration != 0)
        *this = (double) *this - duration;
    return *this;
}

StiTime StiTime::operator += (double duration) 
{
//---------------------------------------------------------------------------
// StiTime manipulation as a double.
//---------------------------------------------------------------------------
    if (duration != 0)
        *this = (double) *this + duration;
    return *this;
}

StiTime operator+(const StiTime& s1, const double s2)
{
//---------------------------------------------------------------------------
// StiTime manipulation as a double.
//---------------------------------------------------------------------------
    return StiTime ((double) s1 + s2);
}

StiTime::operator double() const 
{
//---------------------------------------------------------------------------
// StiTime manipulation as a double.
//---------------------------------------------------------------------------
//#if _MSC_VER >= 1300
//    __time64_t seconds = m_cTime.GetTime();
//#else
    time_t seconds = m_cTime.GetTime();
//#endif
	double dd = (double)( (double)seconds + (double)( (double)GetMicroSeconds() / MICROSECONDS ) );
	return dd; 
}

CString StiTime::Format (const CString& format, BOOL utc) const
{
//---------------------------------------------------------------------------
// Format the time into a string using either the given format specification,
// or the default format specification.  Append the microseconds.
// NOT internationalized.
//---------------------------------------------------------------------------
    CString timeFormat;
    CString userFormat = format;
    if (userFormat == "")
        userFormat = "%m/%d/%y %H:%M:%S";
    char numberString [32];
    if (utc)
        timeFormat = m_cTime.FormatGmt (userFormat);
    else
        timeFormat = m_cTime.Format (userFormat);
   	// use locale based double-to-string converter: 
   	// precision == 6, show-decimal-point == TRUE
	// convert the 'long' m_microSeconds (e.g. 100000) to a double (e.g. 0.100000) by
	// dividing by the MICROSECONDS-per-second constant
//	CString strMicroSeconds = locale.asString( 
//		(double)( (double)GetMicroSeconds() / MICROSECONDS ), 
//		6, 
//		TRUE );
    sprintf (numberString, "%1.6lf", (double)( (double)GetMicroSeconds() / MICROSECONDS ));
	CString strMicroSeconds = numberString;
	// removing any leading '0' from "0.nnnnnn"
    timeFormat += strMicroSeconds.Mid (strMicroSeconds.Find ('.'));
    return timeFormat;
}

CString StiTime::FormatTrunc (const CString& format, int behind) const
{
//---------------------------------------------------------------------------
// Format the time into a string using either the given format specification,
// or the default format specification.  Append the microseconds.
// Local time only, uses parameters to format microseconds part.
//---------------------------------------------------------------------------
    CString timeFormat = Format (format);
    if (behind == 0)
        timeFormat = timeFormat.Left (timeFormat.GetLength() - 7);
    else
    {
        int trunc = 6 - behind;
        if (trunc > 0)
            timeFormat = timeFormat.Left (timeFormat.GetLength() - trunc);
    }
    return timeFormat;
}

CString StiTime::asIsoString (BOOL utc) const
{
//---------------------------------------------------------------------------
// Format the time into a string using a fixed ISO format specification,
// Append the microseconds.  For use with dbmslib and sybase.
//---------------------------------------------------------------------------
	// ISO date format: YYYY-MM-DD HH:MM:SS.nnnnnn
	CString strIso;
    CString format = "%Y-%m-%d %H:%M:%S";
    char numberString [32];

    if (utc)
       	strIso = m_cTime.FormatGmt (format);
    else
       	strIso = m_cTime.Format (format);

    sprintf (numberString, "%1.6lf", (double)( (double)GetMicroSeconds() / MICROSECONDS ));
	CString strMicroSeconds = numberString;
	// removing any leading '0' from "0.nnnnnn"
    strIso += strMicroSeconds.Mid (strMicroSeconds.Find ('.'));
	return strIso;
								 
}                        

void StiTime::SetFromIsoString (const CString& source, BOOL utc)
{
//---------------------------------------------------------------------------
// Set the time by interpreting an iso string.
// For use with dbmslib and sybase.
//---------------------------------------------------------------------------
	// ISO date format: YYYY-MM-DD HH:MM:SS.nnn   
	SetMicroSeconds (0);
    int month, day, year, hour, minute, second;
    CString modified = source;

    while (modified.GetLength() - modified.Find('.') <= 6)// Make sure there are 6 digits
        modified += '0';                                // behind the decimal point. (microseconds)
    
    sscanf(modified,"%d-%d-%d %d:%d:%d.%ld",
          &year,
          &month,
          &day,
          &hour,
          &minute,
          &second,
          &m_microSeconds);

    // Four digit year assumed.
	m_cTime = CTime (year, month, day, hour, minute, second);
    if (utc)
    {
    	m_cTime = CTime (year, month, day, hour, minute, second, 0);
        m_cTime -= _timezone;
    }
}                        

BOOL StiTime::isValid () const
{
//---------------------------------------------------------------------------
// Validation.
//---------------------------------------------------------------------------
    BOOL bValid = (m_cTime != -1);
	if( bValid )
    	if (m_microSeconds < 0 || m_microSeconds > 999999L) 
        	bValid = false;
    return bValid;
}

