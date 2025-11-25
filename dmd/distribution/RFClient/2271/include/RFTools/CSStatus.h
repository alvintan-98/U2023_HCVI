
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

#ifndef CSStatus_H
#define CSStatus_H

// Credence Headers
#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSString.h"
#include "CSTypes.h"

class CSTokenizer;

// Defines
#define CSS_INITIAL_STRING_LENGTH 128
#define CSS_INITIAL_STACK_LENGTH 256

// Enumerations
typedef enum  
{

// leave these in the front

    CS_ASSERTION_FAILED = -2,
    CS_NOT_SET = -1,
    CS_NO_ERR = 0,

// these should be alphabetized

    CS_ADC_OVERFLOW,
    CS_CANCELLED_BY_USER,
    CS_CLIENT_SERVER_VERSION_MISMATCH,
    CS_COMMAND_FAILURE,
    CS_CONFLICTING_STATE,
    CS_COULD_NOT_CONNECT,
    CS_COULD_NOT_FIND_OBJECT,
    CS_COULD_NOT_OPEN_FOR_READ,
    CS_COULD_NOT_OPEN_FOR_WRITE,
    CS_DISCONNECTED,    //  THIS IS RESERVED FOR RFSERVER - do not use anywhere else
    CS_EVENT_HANDLER,
    CS_EXCESSIVE_POWER,
    CS_GPIB_ERROR,
    CS_INVALID_COMMAND,
    CS_INVALID_FORMAT,
    CS_INVALID_LENGTH,
    CS_INVALID_OBJECT,
    CS_INVALID_PARAMETER,
    CS_INVALID_VALUE,
    CS_LOW_LEVEL_TI_ERROR,
    CS_MEMORY_ALLOCATION_FAILED,
    CS_MULTISITE_MISMATCH,
    CS_NOT_ATTEMPTED,
    CS_NOT_CONNECTED,
    CS_NOT_IMPLEMENTED,
    CS_NOT_READY,
    CS_NULL_POINTER,
    CS_ODBC_EXCEPTION,
    CS_OS_EXCEPTION,
    CS_OUT_OF_MEMORY,
    CS_PCI_ERROR,
    CS_PLATFORM_API_ERROR,
    CS_PROTOCOL_MISMATCH,
    CS_READ_ERROR,
    CS_SEEK_ERROR,
    CS_SELF_TEST_ERROR,
    CS_SOURCE_NOT_FOUND,
    CS_TIMEOUT,
    CS_WARNING,
    CS_WRITE_ERROR,

// new items

    CS_COULD_NOT_FIND_SHORT_SEQUENCE

} CSStatusCode;

class RFTOOLS_LINKSPEC CSStatus
{

public:

/*============================================================*
    Constructor
 *============================================================*/
    CSStatus();

/*============================================================*
    Copy Constructor
 *============================================================*/
    CSStatus
    (
        const CSStatus& source
    );

/*============================================================*
    Constructor
 *============================================================*/
    CSStatus
    (
        CSStatusCode code,                  // [in] error code (See enum)
        const CSChar* errorString,          // [in] error string
        const CSChar* callStackFormat,      // [in] printf style format string
        ...                                 // [in] printf style arguments
    )
#ifdef GCC
    __attribute__((format(printf, 3, 5)))
#endif
;

/*============================================================*
    destructor
 *============================================================*/
    ~CSStatus(){}

/*============================================================*
    add to the callstack when propagating an error
    This is typically used:
        if (status.HasError())
        {
            status.AddToCallStack("ThisFunction(%s, %d)", arg1, arg2);
            return;
        }
    The more detail you can put into the callstack,
    the better off the user will be
 *============================================================*/
    void AddToCallStack
    (
        const char* formatString,           // [in] printf style format string
        ...                                 // [in] printf style arguments
    )
#ifdef GCC
    __attribute__((format(printf, 2, 3)))
#endif
    ;

/*============================================================*
    add to the error when propagating an error
    This is typically used:
        catch (CSStatus* pStatus)
        {
            pStatus->AddToCallStack("More error information %d %f", arg1, arg2);
            throw;
        }
 *============================================================*/
    void AddToError
    (
        const char* formatString,           // [in] printf style format string
        ...                                 // [in] printf style arguments
    );

/*============================================================*
    This function creates a status message suitable for a
    server to send to a client.  The client can call
    ParseStatusMessage when it receives the message.
 *============================================================*/
    void FormatStatusMessage(
        CSString& message           // [out] message to send to clients
    );

/*============================================================*
    clear the status code of any errors
    Note that the string is not valid when there is no error
 *============================================================*/
    void Clear();

/*============================================================*
    Return the callstack string
 *============================================================*/
    const CSString& GetCallStack() const;

/*============================================================*
    Return the callstack string
 *============================================================*/
    const CSChar* GetCallStackString() const;

/*============================================================*
    Return the status code
 *============================================================*/
    CSStatusCode GetCode() const;

/*============================================================*
    Return the status string
 *============================================================*/
    const CSString& GetCSString() const;

/*============================================================*
    Returns the help text for status
 *============================================================*/
    const CSChar* GetHelpText() const;

/*============================================================*
    Return the status string
 *============================================================*/
    const CSChar* GetString() const;

/*============================================================*
    Return true if status has an error
 *============================================================*/
    CSBoolean HasError() const;

/*============================================================*
    assignment operator
 *============================================================*/
    CSStatus& operator=
    (
        const CSStatus& rhs
    );

/*============================================================*
    This function parses a status message received from a 
    server that was created by FormatStatusMessage.  It will
    consume all tokens from the tokenizer until it either runs
    out of tokens or consumes a "<".
 *============================================================*/
    void ParseStatusMessage(
        CSTokenizer* pTkz
    );

/*============================================================*
    reset the status code to NOT_SET
 *============================================================*/
    void Reset();

/*============================================================*
    set the status code
 *============================================================*/
    void Set
    (
        CSStatusCode code,                  // [in] error code (See enum)
        const CSChar* location,             // [in] function/object where this occured
        const CSChar* string                // [in] error string
    );

/*============================================================*
    set the status code (using a CSString)
 *============================================================*/
    void Set
    (
        CSStatusCode code,                  // [in] error code (See enum)
        const CSChar* location,             // [in] function/object where this occured
        const CSString& string              // [in] error string
    );

/*============================================================*
    Set the error string
	Note: this does not modify the call stack
	This is useful for adding additional information to the error string
 *============================================================*/
	void SetErrorString
	(
		const CSString& string
	);

/*============================================================*
    Sets the help text for status
 *============================================================*/
	void SetHelpText
	(
		const CSChar*       helpText    // [in] Help text
	);

/*============================================================*
    set the status code (using a CSString)
    Typical use:
        SetWithCallStack(CS_TRAUMA, "I had a trauma",
            "MyClass::MyFunc(%d, %s), arg1, arg2);
 *============================================================*/
    void SetWithCallStack
    (
        CSStatusCode code,                  // [in] error code (See enum)
        const CSChar* errorString,          // [in] error string
        const CSChar* callStackFormat,      // [in] printf style format string
        ...                                 // [in] printf style arguments
    );

/*============================================================*
    Throw if the the status has an error
    This avoids the:
        if (status.HasError())
        {
            throw new CSStatus(status);
        }

    instead, write:

        pStatus->ThrowIfError();

 *============================================================*/
    void ThrowIfError();

/*============================================================*
    Terminates the call stack with text *** Call Stack Dumped ***
 *============================================================*/
    void TerminateCallStack();

/*======================================================================*
    Registers CSStatus as the structured exception translator.  This 
    allows CSStatus to catch OS exceptions and treat them as any other
    C++ typed exception.  This should be called at the very start
    of every thread (main, OnInit, OnInitInstance, CreateThread, etc.)
 *======================================================================*/
    static void RegisterStructuredExceptionTranslator();

/*======================================================================*
    Restores the default structured exception handler.
 *======================================================================*/
    static void UnregisterStructuredExceptionTranslator();

private:

    CSString        m_string;
    CSString        m_helpText;
    CSString        m_callStack;
    CSStatusCode    m_code;

};

#endif 
