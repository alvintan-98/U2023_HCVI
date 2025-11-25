
/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments   |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments     |
 |                                                       |
 *=======================================================*/

#ifndef CSTokenizer_H
#define CSTokenizer_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

#include "CSTypes.h"
#include "CSString.h"
#include "CSTkzTables.h"

#include <stdio.h>

#ifdef MSVC
#pragma warning( disable : 4512)  
#endif

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSTokenizer  
{

public:


/*============================================================*
    Constructor
 *============================================================*/
    CSTokenizer
    (
        CSTableBase& table = StandardTokenizer
    );

/*============================================================*
    Destructor
 *============================================================*/
    virtual ~CSTokenizer();

/*============================================================*
    Get the next token
    Returns: Pointer to token, or NULL if no more tokens
    Note: this points to an internal buffer, so the next
    Get() will overwrite the value
 *============================================================*/
    const CSChar* Get();

/*============================================================*
    Get a buffer full of bytes
    This returns the next n bytes of data available
 *============================================================*/
    virtual void GetBytes
    (
        CSUInt32 bytesRequested,    // [in] number of bytes requested
        CSByte*  buffer             // [out] pointer buffer where data will be stored
    );

/*============================================================*
    Get the next character
    This should generally not be used by apps
 *============================================================*/
    virtual CSChar GetChar();

/*============================================================*
    Get the next token as a float64
    This throws CSStatus* if there is an error
 *============================================================*/
    CSFloat64 GetFloat64
    (
        CSFloat64 min = -9e40,      // [in] minimum allowed value
        CSFloat64 max = 9e40        // [in] maximum allowed value
    );

/*============================================================*
    Get the next token as a float32
    This throws CSStatus* if there is an error
 *============================================================*/
    CSFloat32 GetFloat32
    (
        CSFloat32 min = -9e30,      // [in] minimum allowed value
        CSFloat32 max = 9e30        // [in] maximum allowed value
    );

/*============================================================*
    Get the next token as a UInt32
    This throws CSStatus* if there is an error
 *============================================================*/
    CSUInt32 GetUInt32
    (
        CSUInt32 min = 0,           // [in] minimum allowed value
        CSUInt32 max = 0xffffffff   // [in] maximum allowed value
    );

/*============================================================*
    Get the next token as a UInt32
    This throws CSStatus* if there is an error
 *============================================================*/
    CSInt32 GetInt32
    (
        CSInt32 min = 0x80000000,   // [in] minimum allowed value
        CSInt32 max = 0x7fffffff    // [in] maximum allowed value
    );

/*============================================================*
    Get the next token as a boolean
    This throws CSStatus* if there is an error
 *============================================================*/
    bool GetBoolean();

/*============================================================*
    Get the next token, and make sure it matches the input
    Throws: CSStatus* if token does notmatch tokenToSkip
 *============================================================*/
    void SkipToken
    (
        const char* tokenToSkip
    );

/*============================================================*
    An invalid token was encounter, throw a CSStatus that
    includes the filename, path, expected, found, etc
 *============================================================*/
    void InvalidToken
    (
        const char* expected
    );

/*============================================================*
    Tests the validity of the file header, and returns the version number
    Throws CSStatus* if version is out of range, or invalid header.

    Note: Returns version of 0.0 if not throwing and invalid format
 *============================================================*/
    CSFloat32 ValidateHeader
    (
        const char* expectedName,   // [in] name, such as "Credence"
        const char* expectedType,   // [in] file type, such as "Calibration"
        CSFloat32 minVersion,       // [in] lowest acceptable version
        CSFloat32 maxVersion,       // [in] highest acceptable version
        CSBoolean throwIfInvalid=1  // [in] true to throw on invalid format
    );

/*============================================================*
    Return true if there are no more tokens
 *============================================================*/
    bool Done();

/*============================================================*
    push a token back
    (It will be returned on the next call)
 *============================================================*/
    void Push
    (
        const CSChar* token        // [in] pointer to token to push (copied)
    );

/*============================================================*
    Set the input buffer pointer (must be NULL terminated)
 *============================================================*/
    void SetBuffer
    (
        CSChar* sourceBuffer,        // (Input) source buffer pointer
        bool takeOwnershipOfBuffer = false  // (If TRUE, CSTokenizer will deallocate it)
    );

/*============================================================*
    Set the log file
    All token are written to the log file if non-zero
 *============================================================*/
    void SetLogFile
    (
        FILE* fp
    );

/*============================================================*
    Set the name of the tokenizer
 *============================================================*/
    void SetName
    (
        const CSChar* newName
    ) {m_name = newName;}

/*============================================================*
    get the current line number
 *============================================================*/
    CSUInt32 GetLineNumber() const {return m_lineNumber;}


    static int  maxTokenSize;       // must be set before constructor is called
    bool        m_removeQuotes;     // true to remove quotes
    bool        m_removeEquals;     // true to remove equal signs before numbers on GetFloat(), etc

/*============================================================*
    Get error string
    "Error at line x of 'name'"
 *============================================================*/
    CSString GetErrorString();

/*============================================================*
    Get name as CSString
 *============================================================*/
    const CSString& GetName() const {return m_name;}

/*============================================================*
    Get name as CSChar*
 *============================================================*/
    const CSChar* GetNameString() const {return m_name.GetString();}

protected:


    CSString    m_name;             // filename or buffer name

private:

    CSBoolean   m_pushed;
    CSChar      m_currentChar;
    CSUInt32    m_lineNumber;

    CSChar*     m_sourceBuffer;
    CSChar*     m_sourcePtr;
    CSBoolean   m_ownBuffer;

    CSChar*     m_destBuffer;
    CSUInt32    m_destBufferLength;
    FILE*       m_logFP;

    const CSTableBase&  m_pTableBase;

// The copy constructor and assignment operator should never be used
// always pass by reference (or pointer)

    CSTokenizer(const CSTokenizer& tkz);

    CSTokenizer& operator=(const CSTokenizer& tkz);
};

#endif
