///////////////////////////////////////////////////////////////////
// Name:          ModDemodDspPlugin.cpp
// Purpose:       DSP Dynamic Library Manager
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Aug 10, 2011   Created
///////////////////////////////////////////////////////////////////

#ifndef _DSP_PLUGIN_H
#include "ModDemodDspPlugin.h"
#endif
#include <dlfcn.h>
#include <stdio.h>

using namespace std;

namespace UTL {
    namespace APPS {

DSPlib::DSPlib()
{
    handle         = NULL;
    lib_name       = "";
    lib_pathname   = "";
    lib_build_date = "";
    lib_build_time = "";
}

DSPlib::~DSPlib()
{
    lib_name       = "";
    lib_pathname   = "";
    lib_build_date = "";
    lib_build_time = "";
}

void DSPlib::CloseLibrary()
{
    //  printf("	CloseLibrary: %s\n", lib_name.c_str());

    if (handle)
    {
        //      printf("		Unloading library %s\n", lib_name.c_str());
        dlclose(handle);
        handle = NULL;
    }
    lib_name     = "";
    lib_pathname = "";
}

int DSPlib::OpenLibrary(string library_pathname)
{
    handle = dlopen(library_pathname.c_str(), RTLD_LAZY);
    if (!handle)
    {
        printf("DSPlib-->Cannot open library: %s\n", dlerror());
        return (LIB_OPEN_ERROR);
    }
    else
    {
        lib_pathname      = library_pathname;
        size_t last_slash = lib_pathname.find_last_of("/");
        lib_name          = lib_pathname.substr(last_slash + 1);
        printf("Registering Library: %s\n", lib_name.c_str());
        typedef void (*RegisterFunction_t)(string &, string &, unsigned &, string &);

        dlerror();
        RegisterFunction_t registerfunction = (RegisterFunction_t)dlsym(handle, "UnisonDspInfo");
        const char *       dlsym_error      = dlerror();
        if (dlsym_error)
        {
            fprintf(stderr, "Cannot Register Library %s\n", dlsym_error);
            dlclose(handle);
            return (LIB_NOT_DSP);
        }

        registerfunction(lib_build_date, lib_build_time, lib_version_num, lib_notes);

        printf("    Build Date= %s\n", lib_build_date.c_str());
        printf("    Build Time= %s\n", lib_build_time.c_str());
        printf("    version = %u\n", lib_version_num);
        printf("    Notes = %s\n", lib_notes.c_str());
    }

    return (ALL_IS_WELL);
}

void *DSPlib::GetFunction(string function_name)
{
    dlerror();
    void *      function    = dlsym(handle, function_name.c_str());
    const char *dlsym_error = dlerror();
    if (dlsym_error)
    {
        // printf("Cannot FindFunction %s\n", dlsym_error);

        return (NULL);
    }
    else
        return (function);
}

    }; // namespace APPS
};     // namespace UTL         
