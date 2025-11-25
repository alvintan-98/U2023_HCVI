////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Argument.hxx
// Created:     Aug 17, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/17/05  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/tools/MethodCompiler/Argument.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(ARGUMENT_HXX)
#define ARGUMENT_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <MethodToBeCompiled.hxx>
#include "EVSOStatus.hxx"
#include <DLLSearchPath.hxx>
#include <memory>
#include <vector>
#include "Source_Selection.hxx"

// CONSTANT DECLARATION ********************************************************
typedef DLLSearchPath<VMemArray, EV_RefString> DLLSrchPath;

class MethodCompiler;

namespace stgcore { namespace ProgramData {
    class BaseObject;
}}
// CLASS DECLARATION ***********************************************************
class Argument
{
public:
    Argument(const int argc, const char* argv[]);
    ~Argument(void);

    const char* program(void) const
    {
        return (my_program ? my_program : "");
    }

    const char* ltxpath(void) const
    {
        return (my_ltxpath.getSafeString());
    }

    const char* debug(int the_index) const
    {
        return (my_debugs[the_index] ? my_debugs[the_index] : "");
    }

    int total_debugs(void) const { return (my_debugs.get_last() + 1); }

    bool is_debug_given(void) const { return bool(total_debugs()); }
    bool is_ltxpath_given(void) const { return !my_ltxpath.isEmpty(); }
    bool is_individual_makefile(void) const { return my_individual_makefile; }

    int env_setting(void) const;

    int         total_x_targets(void) const { return (my_x_target.get_last() + 1); }
    const char* x_target(int the_index) const
    {
        return (my_x_target[the_index]
                    ? my_x_target[the_index]->getSafeString()
                    : "");
    }

    EV_RefString argument(void) const { return my_arguments; }
    bool         readApplAsciiFile(void);

    unsigned          numApplications(void) const { return my_appl.getTotal(); }
    bool              applAscii(unsigned the_index) const { return my_appl[the_index].my_ascii; }
    bool              applParse(unsigned the_index) const { return my_appl[the_index].my_parse; }
    const EV_DLLAppl& applLib(unsigned the_index) const
    {
        return my_appl[the_index].my_library;
    }

    unsigned     numExtRefs(void) const { return my_extRef.getTotal(); }
    bool         extRefOpen(unsigned the_index) const { return my_extRef[the_index].my_open; }
    bool         extRefFail(unsigned the_index) const { return my_extRef[the_index].my_fail; }
    EV_RefString extRef(unsigned the_index) const { return my_extRef[the_index].my_file; }

    DLLSrchPath&        srchPath() { return my_srchPath; }
    const EV_RefString& dfltPath() const { return my_dfltPath; }

    bool        libGiven(void) const { return bool(my_libraries.get_last() + 1); }
    int         numLibraries(void) const { return my_libraries.get_last() + 1; }
    const char* library(int the_index) const
    {
        return (my_libraries[the_index] ? my_libraries[the_index] : "");
    }

    bool        outputGiven(void) const { return bool(my_outputs.get_last() + 1); }
    int         numOutputs(void) const { return my_outputs.get_last() + 1; }
    const char* output(int the_index) const
    {
        return (my_outputs[the_index] ? my_outputs[the_index] : "");
    }
    bool save(void) const;

    bool        cflagsGiven(void) const { return bool(my_utlCFlags.get_last() + 1); }
    int         numCFlags(void) const { return my_utlCFlags.get_last() + 1; }
    const char* cflags(int the_index) const
    {
        return (my_utlCFlags[the_index] ? my_utlCFlags[the_index] : "");
    }

    bool        lflagsGiven(void) const { return bool(my_utlLFlags.get_last() + 1); }
    int         numLflags(void) const { return my_utlLFlags.get_last() + 1; }
    const char* lflags(int the_index) const
    {
        return (my_utlLFlags[the_index] ? my_utlLFlags[the_index] : "");
    }

    std::string getUnaPath() const { return my_unaPath; }
    bool        noTpra() const { return my_noTpra; }

    static bool toCompileAll(void) { return my_compileAll; }
    static bool saveTmpFile(void) { return my_saveTmpFile; }
    static bool debug_flags(void) { return my_debug_flag; }
    static bool isEnVisionAsciiFile(const char* the_file);

private:
    int Parse(const int argc, const char* argv[]);
    int OpenNAdd(const int the_start, const int argc, const char* argv[]);
    int optionArgv(int the_index, const int argc, const char* argv[],
                   bool the_dashIgnore = false)
    {
        return ((the_index < argc) && (argv[the_index] && argv[the_index][0]) && (the_dashIgnore || (argv[the_index][0] != '-')) && !chk_extension(argv[the_index], EV_DLLAppl::EXTENSION));
    }

    bool updateApplLib(void);

    bool my_individual_makefile;

    EV_String my_cflags;
    EV_String my_ltxpath;

    const char*  my_program;
    EV_RefString my_arguments;

    StringKeeper my_debugs;

    EVRStrKeeper my_x_target;

    struct ExtRefInfo
    {
        ExtRefInfo(const char* the_file = NULL)
            : my_open(false)
            , my_fail(false)
            , my_file(the_file)
        {
        }
        ExtRefInfo(const EV_RefString& the_file)
            : my_open(false)
            , my_fail(false)
            , my_file(the_file)
        {
        }
        ExtRefInfo(const ExtRefInfo& the_info)
            : my_open(the_info.my_open)
            , my_fail(the_info.my_fail)
            , my_file(the_info.my_file)
        {
        }

        ExtRefInfo& operator=(const ExtRefInfo& the_info)
        {
            if (this != &the_info)
            {
                my_open = the_info.my_open;
                my_fail = the_info.my_fail;
                my_file = the_info.my_file;
            }
            return (*this);
        }

        bool operator==(const ExtRefInfo& the_info) const
        {
            return ((this == &the_info)
                        ? true
                        : (my_file == the_info.my_file));
        }

        ~ExtRefInfo(void) { }

        bool         my_open;
        bool         my_fail;
        EV_RefString my_file;
    };

    struct DLLInfo
    {
        DLLInfo(void)
            : my_ascii(false)
            , my_parse(true)
            , my_library()
        {
        }

        DLLInfo(const EV_DLLAppl& the_info)
            : my_ascii(false)
            , my_parse(true)
            , my_library(the_info)
        {
        }

        DLLInfo(const DLLInfo& the_info)
            : my_ascii(the_info.my_ascii)
            , my_parse(the_info.my_parse)
            , my_library(the_info.my_library)
        {
        }

        DLLInfo& operator=(const DLLInfo& the_info)
        {
            if (this != &the_info)
            {
                my_ascii   = the_info.my_ascii;
                my_parse   = the_info.my_parse;
                my_library = the_info.my_library;
            }
            return (*this);
        }

        ~DLLInfo(void) { }

        bool       my_ascii;
        bool       my_parse;
        EV_DLLAppl my_library;
    };

    const char*                       my_buildDir;
    StringKeeper                      my_utlCFlags;
    StringKeeper                      my_utlLFlags;
    EV_RefStrAry                      my_config;
    StringKeeper                      my_libraries;
    StringKeeper                      my_outputs;
    EV_AryBase<VMemArray, ExtRefInfo> my_extRef;
    EV_AryBase<VMemArray, DLLInfo>    my_appl;
    DLLSrchPath                       my_srchPath;
    EV_RefString                      my_dfltPath;
    std::string                       my_unaPath;
    bool                              my_noTpra;

    bool readAsciiFile(const EV_RefString& the_file);
    bool parseObjectList(const std::vector<std::shared_ptr<stgcore::ProgramData::BaseObject>> objects);
    bool yaccStringParse(const char* the_str, int the_line) const;
    bool trimTestProgStr(EV_RefString& syntaxStr) const;

    bool saveAsciiFile(const char* the_file) const;

    static bool my_debug_flag;
    static bool my_compileAll;
    static bool my_saveTmpFile; // save preprocessor output to a temporary file .ii
};                              // class Argument */


// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // ARGUMENT_HXX
