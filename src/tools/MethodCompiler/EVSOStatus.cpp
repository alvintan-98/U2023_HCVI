////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EVSOStatus.cxx
// Created:     Aug 15, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/15/05  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <sys/stat.h>
#include <unistd.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "vector"
#include "iostream"
#include "MethodToBeCompiled.hxx"
#include "EVSOStatus.hxx"
#include "DLLSearchPath.hxx"
#include "Source_Selection.hxx"

extern EV_TesterName* gtester;


using namespace std;

// CONSTANT DECLARATION ********************************************************

EV_RefString WORK_DIR(expanding_path("."));
EV_RefString HOME_DIR(expanding_path("$HOME"));
EV_RefString TST_HEAD(10, '~');

// GLOBAL VARIABLE DECLARATION *************************************************

EVSOStatus::ErrorType EVSOStatus::my_errCtrl = EVSOStatus::AppLibDepErr;

// CLASS IMPLEMENTATION ********************************************************

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//------------------------------------------------------------------------------
EVSOStatus::EVSOStatus(const EV_DLLAppl* the_application)
    : my_application(the_application)
    , my_status(UnknownError)
{
}


//------------------------------------------------------------------------------
bool EVSOStatus::ignoreNoMakefile()
{
    // if unso dependsOn files are defined without appl dependsOn
    // return true if the lib file is newer than unso files

    // I don't understand this check ??
    if (!my_application || my_application->getNumDependsOnNamesUnso() <= 0 || my_application->getNumDependsOnNames() > 0)
        return false;

    struct stat tmpStat;

    // lib file does not exist
    if (stat(my_application->getLibraryNameFullname().getSafeString(), &tmpStat) < 0)
        return false;

    time_t libTime = tmpStat.st_mtime;

    // check if any unso is newer than lib file
    int numUnso = my_application->getNumDependsOnNamesUnso();
    for (int idx = 0; idx < numUnso; ++idx)
    {
        if (stat(my_application->getDependsOnNameUnso(idx), &tmpStat) >= 0 && tmpStat.st_mtime > libTime)
            return false;
    }

    // check if any source file is newer than lib file
    int numSrc = my_application->getNumSourceFiles();
    for (int idx = 0; idx < numSrc; ++idx)
    {
        if (stat(my_application->getSourceFileFullname(idx), &tmpStat) >= 0 && tmpStat.st_mtime > libTime)
            return false;
    }

    // check if any include file is newer than lib file
    int numInc = my_application->getNumIncludeFiles();
    for (int idx = 0; idx < numInc; ++idx)
    {
        if (stat(my_application->getIncludeFileFullname(idx), &tmpStat) >= 0 && tmpStat.st_mtime > libTime)
            return false;
    }

    change_status(SkipCmpl); // to skip compile
    return true;
}

//------------------------------------------------------------------------------
EVSOStatus::ErrorType EVSOStatus::update_status(void)
{
    static EV_RefString str("STATIC");

    ErrorType err = UnknownError;

    if (my_application->isLinkOnlyLib())
        err = SkipCmpl;
    else if (my_application->getNumSourceFiles() <= 0)
        err = NoSource;
    else if (my_application->missingSource())
        err = Missing;
    else if (!my_application->accessLibraryPath())
        err = NoMakefile;

    if (err != UnknownError)
        change_status(err);
    return err;
}

//------------------------------------------------------------------------------
EVSOStatus::ErrorType EVSOStatus::change_status(EVSOStatus::ErrorType the_err)
{
    my_status = the_err;

    return the_err;
}


//------------------------------------------------------------------------------
EV_RefString EVSOStatus::getErrorResult(void) const
{
    EV_RefString file;
    if (my_application)
        file = EV_DLLAppl::PREFIX + my_application->getLibraryNameString() + EV_DLLAppl::EXTENSION;
    switch (my_status)
    {
    case SyntaxErr:
        return ("   The file has wrong syntax.\n    " + file);

    case NoSource:
        return ("   No source given for the " + file);

    case Missing: {
        EV_RefString miss;
        if (my_application)
            miss = my_application->listMissingFile();
        return ("   At least one of the source is missing.\n" + miss);
    }

    case NoMakefile:
        return ("   Unable to create makefile for compiling...\n    " + file);

    case NoMake:
        return ("  Unable to invoke make...\n    " + file);

    case AppLibDepErr:
        return ("  Unable to build due to DependsOnLibrary error:\n    ");

    default:
        break;
    }

    return "";
}

//------------------------------------------------------------------------------
EV_RefString EVSOStatus::getHeaderString(unsigned           the_numTst,
                                         bool               the_underline,
                                         const EV_RefString the_head)
{
    EV_RefString str("      ");
    if (!the_head.isEmpty())
        str += ((the_underline
                     ? EV_RefString(the_head.length(), '~')
                     : the_head)
                + "  ");

    if (the_numTst > (unsigned)1)
    {
        for (int tt = 0; tt < 1; tt++)
            if (the_underline)
                str += TST_HEAD + "  ";
            else
                str += EV_RefString(CENTER, TST_HEAD.length(), "FX1") + "  ";
    }
    else
    {
        if (the_underline)
            str += TST_HEAD + "  ";
        else
            str += EV_RefString(CENTER, TST_HEAD.length(),
                                "Error Type")
                   + "  ";
    }

    return (str + (the_underline ? "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" : "Application Method Files"));
}

//------------------------------------------------------------------------------
EV_RefString EVSOStatus::method_filename(bool the_resolved) const
{
    EV_RefString file("");
    if (my_application)
        file = my_application->getLibraryNameFullname();
    if (!the_resolved)
        return file;

    if (file.locate(WORK_DIR) >= 0)
    {
        file.removeHead(WORK_DIR.length());
        file.insert(0, ".");
    }

    if (file.locate(HOME_DIR) >= 0)
    {
        file.removeHead(HOME_DIR.length());
        file.insert(0, "$HOME");
    }
    return file;
}

//------------------------------------------------------------------------------
bool EVSOStatus::requestStatusStr(EVSOStatus::ErrorType the_status,
                                  bool                  the_error,
                                  EV_RefString&         the_str) const
{
    bool         errFound = hasError(the_status);
    EV_RefString err(errFound ? errorName(the_status) : "");
    the_str += EV_RefString(CENTER, TST_HEAD.length(), err) + "  ";
    return bool((the_error && errFound) || (!the_error && !errFound));
}


//------------------------------------------------------------------------------
EVSOStatus::ErrorType EVSOStatus::errResult() const
{
    if (my_status > Finish)
        return my_status;

    return NoError;
}

//------------------------------------------------------------------------------
EV_RefString EVSOStatus::displayStatus() const
{
    EV_RefString result;
    EV_RefString file = method_filename(true);

    EV_RefString str("      ");
    if (requestStatusStr(my_status, true, str))
        result += str + file + "\n";

    return result;
}

//------------------------------------------------------------------------------
EV_RefString EVSOStatus::displayCompileStatus(bool               the_error,
                                              const EV_RefString the_head) const
{
    EV_RefString result;
    EV_RefString file = method_filename(true);

    bool         found = false;
    EV_RefString str("      ");
    if (!the_head.isEmpty())
        str += the_head + "  ";

    if (((false) || (true)) && ((the_error && ((Failure <= my_status) && (my_status < LAST_ERROR_TYPE))) || (!the_error && (my_status < Finish))))
        found = true;

    if (found)
    {
        if ((false) || (true))
            requestStatusStr((((Failure <= my_status) && (my_status < LAST_ERROR_TYPE))
                                  ? my_status
                                  : NoError),
                             the_error, str);
        result += str + file + "\n";
    }

    return result;
}

//------------------------------------------------------------------------------
const char* EVSOStatus::errorName(ErrorType the_error)
{
    switch (the_error)
    {
    case NoError: return "No Error";
    case Finish: return "Finish";

    case SyntaxErr: return "Syntax Err";
    case Missing: return "MissingCXX";
    case NoSource: return "No CXX";
    case NoMakefile: return "No Mkfile";

    case NoRequest: return "NoRequest";

    case Failure: return "Fail";
    case NoMake: return "Cant Make";

    case AppLibDepErr: return "DepnsOnErr";
    case AppLibDepFail: return "DpnsOnFail";

    default: break;
    }
    return "";
}

//------------------------------------------------------------------------------
EVSOStatus::ErrorType EVSOStatus::StartErrorMsg(void)
{
    my_errCtrl = AppLibDepErr;
    return my_errCtrl;
}

//------------------------------------------------------------------------------
EVSOStatus::ErrorType EVSOStatus::NextErrorMsg(void)
{
    my_errCtrl = ErrorType((unsigned)my_errCtrl + 1);
    return my_errCtrl;
}

//------------------------------------------------------------------------------
EV_RefString EVSOStatus::ErrorMsgDscp(EVSOStatus::ErrorType the_error)
{
    EV_RefString str(LEFT, 12, errorName(the_error));

    switch (the_error)
    {
    case NoError: return str + "- compile successful";
    case Finish: return "";

    case SyntaxErr: return str + "- .tmk has a syntax error";
    case Missing: return str + "- source file is missing";
    case NoSource: return str + "- no source file given";
    case NoMakefile: return str + "- no makefile in the path for compiling";

    case NoRequest: return str + "- request not to compile (interactive mode only)";

    case Failure: return str + "- failure to compile";
    case NoMake: return str + "- unable to invoke make system";

    case AppLibDepErr: return str + "- ApplicationLibrary has DependsOnLibrary error";
    case AppLibDepFail: return str + "- DependsOnLibrary failed to build";

    default: break;
    }
    return "";
}


//==============================================================================
