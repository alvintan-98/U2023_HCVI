////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      MethodCompiler.hxx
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
// Source: /vobs/src/tools/MethodCompiler/MethodCompiler.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(METHODCOMPILER_HXX)
#define METHODCOMPILER_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <vector>
#include <iostream>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Argument.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class EnVisionSetup;
class CompiledStatus;

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class MethodCompiler
{
public:
    static MethodCompiler* instance(void) { return my_mc; }
    static MethodCompiler* instance(const char* the_ltxpath,
                                    bool        the_optimized_flags_removal,
                                    bool        the_individual_makefile);

    void add_target();

    void compileMethod();
    bool debug_flags(void) const { return my_debug_flags; }

    int num_compiled(void) const
    {
        return (my_compiled.get_last() + 1);
    }

    CompiledStatus*       compileStatus(int the_index) { return my_compiled[the_index]; }
    const CompiledStatus* compileStatus(int the_index) const { return my_compiled[the_index]; }

    const char* ltxpath(void) const { return (my_ltxpath ? my_ltxpath : ""); }
    bool        individual_makefile(void) const { return my_individual_makefile; }

    void setIndividualMakefile(bool set) { my_individual_makefile = set; }

    int num_status(void) const
    {
        return (my_statuses.get_last() + 1);
    }
    const EVSOStatus* evsoStatus(int the_index) const
    {
        return (my_statuses[the_index]);
    }

    bool         displayStatus(std::ostream& os) const;
    EV_RefString getTargetTesterHeader(void) const;

    int add_application(const EV_DLLAppl& the_appl,
                        bool              the_syntaxError = false);

    DLLSrchPath& srchPath() { return my_srchPath; }
    void         setSrchPath(const DLLSrchPath& srchPath) { my_srchPath = srchPath; }
    void         setDfltPath(const EV_RefString& dfltPath) { my_dfltPath = dfltPath; }

    EV_DLLAppl*     findAppLib(const char* name) const;
    CompiledStatus* findCompiledStatus(const EV_DLLAppl* appl);
    EV_RefString    getFromSrchPath(const char* unsoFile, const EV_DLLAppl* appl);
    void            getSrchLibError(const char* unsoFile, char* msg) const;
    void            verifyAppLibDependsOn();

    void displayMethodsSem(const EVSOStatus*     the_status,
                           EVSOStatus::ErrorType the_err,
                           const char*           msg = 0) const;

protected:
    MethodCompiler(const char* the_ltxpath,
                   bool        the_optimized_flags_removal,
                   bool        the_individual_makefile);


private:
    typedef std::vector<CompiledStatus*> CompileStatusArr;

    void         systemHeader(EVRStrKeeper& the_keeper) const;
    EV_RefString getTgtTstOnSysAry(const EVRStrKeeper& the_keeper,
                                   int                 the_tstLen,
                                   int                 the_osLength) const;
    void         displayHeader4Method(const char* the_path,
                                      bool        the_individual_method = false,
                                      const char* the_evso              = NULL) const;
    void         displayMethodsA(const EV_DLLAppl* the_application) const;

    bool displayStatusFailure(std::ostream& os,
                              bool**        the_displayed) const;
    bool displayStatusResult4Target(std::ostream&       os,
                                    bool                the_hdrDisplay,
                                    const EV_RefString& the_header,
                                    unsigned            the_numTst,
                                    const EV_RefString& the_string,
                                    bool                the_system = false) const;

    const char* my_ltxpath;
    bool        my_debug_flags;
    bool        my_individual_makefile;
    EVSOKeeper  my_statuses;

    PointerKeeper<CompiledStatus> my_compiled;

    unsigned my_maxSysString;

    CompiledStatus* lookupStatus(const EV_RefString& the_path);
    void            systemLookupNadd();

    EV_AryBase<VMemArray, EV_DLLAppl> my_appl;
    DLLSrchPath                       my_srchPath;
    bool                              my_srchPathLoaded;
    EV_RefString                      my_dfltPath;

    static MethodCompiler* my_mc;
};


// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // METHODCOMPILER_HXX
