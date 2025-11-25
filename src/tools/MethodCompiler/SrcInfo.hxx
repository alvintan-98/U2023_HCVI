////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      SrcInfo.hxx
// Created:     May 08, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/05/08       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/tools/MethodCompiler/MCParse.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(SRCINFO_HXX)
#define SRCINFO_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

#include <DLLFileStatus.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class SourceInfo
{
public:
    SourceInfo(const char* the_name, void* the_obj = 0)
    {
        my_name = the_name;
        my_obj  = the_obj;
    }

    ~SourceInfo(void)
    {
        my_name = 0;
        my_obj  = 0;
    }
    static void*       getObject(void) { return my_obj; }
    static const char* get(void) { return (my_name ? my_name : ""); }
    static int         getObjLineNo(void) { return -1; }

private:
    static const char* my_name;
    static void*       my_obj;
};

class EVO_ExternalRef
{
public:
    EVO_ExternalRef(void)
        : my_path()
        , my_type()
        , my_file()
    {
    }

    EVO_ExternalRef(const EVO_ExternalRef& the_ext)
        : my_path(the_ext.my_path)
        , my_type(the_ext.my_type)
        , my_file(the_ext.my_file)
    {
    }

    ~EVO_ExternalRef(void) { }

    void SetLoaded(void) { }
    void set_source_path(const char* the_path) { my_path = the_path; }
    void set_external_type(const char* the_type) { my_type = the_type; }
    void add_source_file(const char* the_file) { my_file.add(the_file); }
    void set_cache_file(const char*) { }
    void set_cache_path(const char*) { }
    void set_special_info(const char*) { }
    void set_autobin_state(bool) { }

    EV_RefString path(void) const { return my_path; }
    EV_RefString type(void) const { return my_type; }
    unsigned     total(void) const { return my_file.getTotal(); }
    EV_RefString file(unsigned the_index) const { return my_file[the_index]; }

    EV_RefString fullResolvedFilename(unsigned            the_index,
                                      const EV_RefString& the_from) const
    {
        EV_RefString file;
        if (my_file[the_index].hasString())
        {
            file = (expandingPath(my_path, the_from));
            file += "/" + my_file[the_index];
        }
        return file;
    }

private:
    EV_RefString my_path;
    EV_RefString my_type;
    EV_RefStrAry my_file;
};

class TestProg
{
public:
    TestProg() { }
    TestProg(const TestProg& tp)
        : _site(tp._site)
        , _searchPaths(tp._searchPaths)
    {
    }
    ~TestProg() { }

    void setSiteConfigName(const char* site) { _site = site; }
    void addSearchPath(const char* path) { _searchPaths.add(path); }

    const EV_RefString& site() const { return _site; }
    unsigned            numPaths() const { return _searchPaths.getTotal(); }
    const EV_RefString& path(unsigned index) const { return _searchPaths[index]; }

private:
    EV_RefString _site;
    EV_RefStrAry _searchPaths;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // SRCINFO_HXX
