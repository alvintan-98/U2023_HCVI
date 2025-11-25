////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EVSOStatus.hxx
// Created:     Aug 15, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/15/05  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/tools/MethodCompiler/EVSOStatus.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVSOSTATUS_HXX)
#define EVSOSTATUS_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"
#include <VMemArray.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class MethodCompiler;
class MethodToBeCompiled;
template <template <class T> class A, class T>
class DLLApplication;
typedef DLLApplication<VMemArray, EV_RefString> EV_DLLAppl;


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class EVSOStatus
{
public:
    enum ErrorType
    {
        UnknownError,
        NoError,

        Finish, // Done compiling, status has been updated

        // This is the section where the error apply to all the target

        AppLibDepErr, // application library depends on lib error
        SyntaxErr,    // First line is not .evso
        Missing,      // source file is missing
        NoSource,     // no source given
        NoMakefile,   // unable to create makefile
        SkipCmpl,     // To skip the compilation

        NoRequest, // Interactive, not request to compile


        // This is the section depends on the target/tester and do compilation
        Failure,       // compilation failure
        NoMake,        // unable to do compilation
        AppLibDepFail, // application library depends on lib failed to build

        LAST_ERROR_TYPE
    };

    EVSOStatus(const EV_DLLAppl* the_application);

    ErrorType update_status(void);
    ErrorType change_status(ErrorType the_err);

    const EV_DLLAppl* application(void) const { return my_application; }

    EV_RefString getErrorResult(void) const;

    ErrorType    get_error(void) const { return my_status; }
    ErrorType    errResult() const;
    EV_RefString displayStatus() const;

    EV_RefString displayCompileStatus(bool               the_error,
                                      const EV_RefString the_head) const;

    bool ignoreNoMakefile();

    static EV_RefString getHeaderString(unsigned           the_numTst,
                                        bool               the_underline = false,
                                        const EV_RefString the_head      = "");
    static const char*  errorName(ErrorType the_error);
    static bool         hasError(ErrorType the_error)
    {
        return bool(the_error > Finish);
    }

    static bool isAllTgtError(ErrorType the_error)
    {
        return bool((AppLibDepErr <= the_error) && (the_error <= NoMakefile));
    }

    static ErrorType    StartErrorMsg(void);
    static ErrorType    NextErrorMsg(void);
    static EV_RefString ErrorMsgDscp(ErrorType the_error);
    static bool         MoreErrorMsg(void)
    {
        return bool(my_errCtrl < LAST_ERROR_TYPE);
    }

private:
    EV_RefString method_filename(bool the_resolved = false) const;
    bool         requestStatusStr(EVSOStatus::ErrorType the_status,
                                  bool                  the_error,
                                  EV_RefString&         the_str) const;

    const EV_DLLAppl* my_application;
    ErrorType         my_status;

    static ErrorType my_errCtrl;
};

#define EVSOKeeper PointerKeeper<EVSOStatus>


// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // EVSOSTATUS_HXX
