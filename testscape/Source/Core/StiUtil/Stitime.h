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
#ifndef StiTime_H
#define StiTime_H
                                                // Control DLL class exportation.
class StiTime
{
public:
//------------------- Inline Get Set functions --------------------------------
    const CTime& GetTime (void) const {return m_cTime;}
    void SetTime (const CTime& in) {m_cTime = in;}
    long GetMicroSeconds (void) const {return m_microSeconds;}
    void SetMicroSeconds (long in) {m_microSeconds = in;}
//-----------------------------------------------------------------------------
    StiTime ();               	    // Time = now with 0 microseconds.
    StiTime (const CTime&);         // Constructs a copy with 0 microseconds.
    StiTime (const StiTime&);       // Constructs a copy.
    StiTime (int, int, int, int, int ,int, int mSec = 0, int nDST = -1, BOOL utc = false);
    StiTime (time_t);
    StiTime (double dd);   
    StiTime (const CString&, BOOL utc = false);
	~StiTime();
    StiTime& operator = (const StiTime&);
	StiTime& operator = (const double&);
	operator double() const;
    BOOL isValid  (void) const;
    BOOL operator == (const StiTime&) const;
    BOOL operator == (const CString&) const;
    BOOL operator  < (const StiTime&) const;
    BOOL operator  < (const CString&) const;
	StiTime operator -= (long l);
	StiTime operator += (long l);
	StiTime operator -= (double);
	StiTime operator += (double);
    CString Format      (const CString& format = "", BOOL utc = false) const;
    CString FormatTrunc (const CString& format = "", int behind = 0) const;
	CString asIsoString (BOOL utc = true) const;
	void SetFromIsoString (const CString&, BOOL utc = true);
    
    friend StiTime operator+(const StiTime& s1, const double s2);
    private:
    CTime m_cTime;
    long m_microSeconds;
};
 
#endif
