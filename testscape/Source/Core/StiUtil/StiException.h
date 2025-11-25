/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Exception class to be used with try/catch by OEM system software.
//---------------------------------------------------------------------------

#ifndef StiException_H
#define StiException_H

//#ifdef WIN32 // Exceptions could not be used under Solaris

//---------------------------------------------------------------------------
// General exception class that can be used as a base class.
//---------------------------------------------------------------------------
class StiException
{
public:
    const char * GetMessage (void) const {return m_message;}
    void SetMessage (const char*    in); 
    //void SetMessage (const CString& in) {m_message = in;}
    int  GetErrorCode (void) const {return m_errorCode;}
    void SetErrorCode (int in) {m_errorCode = in;}

	StiException();
	//StiException(const CString&);
	StiException(const char *);
    StiException (const StiException&);
    StiException& operator = (const StiException&);
	virtual ~StiException();

    int m_errorCode;
    char m_message[512];
};

//---------------------------------------------------------------------------
// File version specific exception class which is used by the OEM file
// serialization scheme.
//---------------------------------------------------------------------------
class StiFileVersionException : public StiException
{
public:
    int  GetFileFileVersion (void) const {return m_fileFileVersion;}
    void SetFileFileVersion (int in) {m_fileFileVersion = in;}
    int  GetProgramFileVersion (void) const {return m_programFileVersion;}
    void SetProgramFileVersion (int in) {m_programFileVersion = in;}

	StiFileVersionException();
    StiFileVersionException (const StiFileVersionException&);
    StiFileVersionException& operator = (const StiFileVersionException&);
	virtual ~StiFileVersionException();

    int m_fileFileVersion;
    int m_programFileVersion;
};

//#endif // WIN32

#endif
