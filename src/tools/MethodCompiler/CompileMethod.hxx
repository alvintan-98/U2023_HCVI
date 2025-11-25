////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      CompileMethod.hxx
// Created:     Aug 08, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/08/05  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/tools/MethodCompiler/CompileMethod.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(COMPILEMETHOD_HXX)
#define COMPILEMETHOD_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <EVSOStatus.hxx>
#include <MethodToBeCompiled.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class CompiledStatus
{
public:
    CompiledStatus(const EV_RefString& the_path = "");
    ~CompiledStatus(void);

    int add(const EVSOStatus* the_status);

    const EV_RefString path(void) const { return my_path; }
    const EV_RefString makefilePath(void) const { return my_makefilePath; }

    int num_evsoStatus(void) const { return (my_evso.get_last() + 1); }

    const EVSOStatus* evsoStatus(int the_index) const
    {
        return my_evso[the_index];
    }
    EVSOStatus* evsoStatus(int the_index) { return my_evso[the_index]; }

    bool updateMakefile(bool        the_debug_flags,
                        const char* the_tester     = NULL,
                        bool        the_compileAll = false,
                        bool        keepMidCpp     = false);

    bool              update_error(EVSOStatus::ErrorType the_err);
    int               num_applications(void) const { return my_applications.get_last() + 1; }
    const EV_DLLAppl* application(int the_index) const
    {
        return my_applications[the_index];
    }
    const PointerKeeper<EV_DLLAppl>& applAry(void) const
    {
        return my_applications;
    }

    // for application library DependsOnLibrary support
    EVSOStatus* verifyApplDependsOnNames(EVSOStatus::ErrorType& err, char* msg);
    EVSOStatus* verifyApplCircularDep(EVSOStatus::ErrorType& err, char* msg);
    bool        searchApplDependsOn(std::vector<CompiledStatus*>& compArr) const;
    EVSOStatus* setApplDependsOnInfo(bool                   forceCompile,
                                     EVSOStatus::ErrorType& err, char* msg);

    int               numApplDependsOn() const { return my_applDependsOn.get_last() + 1; }
    const EV_DLLAppl* applDependsOn(int index) const { return my_applDependsOn[index]; }

private:
    bool isCircularDependsOn(const EV_DLLAppl* appl, const EV_DLLAppl* target) const;
    void setDependsOnIncPaths(EV_DLLAppl* root) const;
    bool isHeaderFileDirty(EV_DLLAppl* root) const;

    EV_RefString              my_path; // only those with same path can be added
    EV_RefString              my_makefilePath;
    PointerKeeper<EV_DLLAppl> my_applications;
    EVSOKeeper                my_evso;

    // for application library DependsOnLibrary support
    typedef std::vector<const char*> StringArr;
    PointerKeeper<EV_DLLAppl>        my_applDependsOn;
    StringArr                        my_unsoDependsOn;
};


// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // COMPILEMETHOD_HXX
