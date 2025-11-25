/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Exception class to be used with try/catch by OEM system software.
//---------------------------------------------------------------------------

#include "StiException.h"
#include "string.h"

//---------------------------------------------------------------------------
// General exception class that can be used as a base class.
//---------------------------------------------------------------------------
void StiException::SetMessage (const char*    in) 
{strcpy(m_message, in);}

StiException::StiException(const char * message)
{
    SetMessage(message);
    SetErrorCode (0);
}

StiException::StiException()
{
    SetErrorCode (0);
}

StiException::StiException (const StiException& source)
{
    *this = source;
}

StiException& StiException::operator = (const StiException& source)
{
    SetErrorCode (source.GetErrorCode());
    SetMessage   (source.GetMessage());
    return *this;
}

StiException::~StiException()
{
}

//---------------------------------------------------------------------------
// File version specific exception class which is used by the OEM file
// serialization scheme.
//---------------------------------------------------------------------------
StiFileVersionException::StiFileVersionException()
{
    SetFileFileVersion    (0);
    SetProgramFileVersion (0);
}

StiFileVersionException::StiFileVersionException (const StiFileVersionException& source)
{
    *this = source;
}

StiFileVersionException& StiFileVersionException::operator = (const StiFileVersionException& source)
{
    SetFileFileVersion (source.GetFileFileVersion());
    SetProgramFileVersion (source.GetProgramFileVersion());
    SetErrorCode (source.GetErrorCode());
    SetMessage (source.GetMessage());
    return *this;
}

StiFileVersionException::~StiFileVersionException()
{
}





