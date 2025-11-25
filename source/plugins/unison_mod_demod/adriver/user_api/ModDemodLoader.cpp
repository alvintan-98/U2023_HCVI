///////////////////////////////////////////////////////////////////
// Name:          ModDemodLoader.cpp
// Purpose:       DSP Dynamic Library Loader
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Aug 10, 2011   Created
///////////////////////////////////////////////////////////////////

#ifndef _DEMOD_PLUGIN_LOADER_H
#include "ModDemodLoader.h"
#endif
#include <stdio.h>


namespace UTL {
    namespace APPS {

RF_DSP::RF_DSP()
{
    // dsp_library_handle = NULL;
    dsp_libs.clear();
    dsp_libs_names.clear();
}

RF_DSP::RF_DSP(string plugin_path)
{
    // dsp_library_handle = NULL;
    dsp_libs.clear();

    //    printf("Loading DSP Plugins\n");
    // string plugin_load_path = "./";

    DIR *          dp;
    struct dirent *ep;

    dp = opendir(plugin_path.c_str());
    if (dp != NULL)
    {
        string libfilename = "";
        string searchname(LIBSEARCHNAME);
        size_t where_the_dsp_lives;

        while ((ep = readdir(dp)) != NULL) // search for .dsp.so
        {
            libfilename         = ep->d_name;
            where_the_dsp_lives = libfilename.find(searchname);
            string libpath      = "";
            if (where_the_dsp_lives != string::npos)
            {
                printf("\n**********************\n");
                printf("Found DSP library: %s\n", libfilename.c_str());

                libpath = plugin_path + "/" + libfilename;

                int index = dsp_libs.size();
                dsp_libs.resize(index + 1);

                int statuz = dsp_libs[index].OpenLibrary(libpath);

                if (statuz != ALL_IS_WELL) // Library Open Failed
                {
                    if (statuz == LIB_NOT_DSP)
                        printf("Library is missing the register function\n");
                    else
                        printf("Error Opening Lib\n");
                    dsp_libs.pop_back();
                }
                else // Library open worked
                {
                }

                printf("	The index is %i\n", index);
            }
        }
        (void)closedir(dp);
    }
    else
        printf("Couldn't open the directory: %s\n", plugin_path.c_str());

    // reset errors
    dlerror();
}

RF_DSP::~RF_DSP()
{
    // printf("Unloading DSP Plugins\n");
    unsigned long num_libs = dsp_libs.size();
    unsigned long indx;

    for (indx = 0; indx < num_libs; indx++)
        dsp_libs[indx].CloseLibrary();

    dsp_libs.clear();
}

void *RF_DSP::GetLibFunction(string function_name)
{
    int      i;
    void *   thefunction     = NULL;
    void *   thetempfunction = NULL;
    int      libindex        = 0;
    unsigned maxrev          = 0;
    unsigned rev             = 0;
    bool     function_found  = false;

    // printf("\nGetLibFunction\n");
    // printf("    Looking For: %s\n", function_name.c_str());

    for (i = 0; i < dsp_libs.size(); i++)
    {
        thetempfunction = dsp_libs[i].GetFunction(function_name);
        if (thetempfunction)
        {
            // Get the revision, we want the latest rev
            rev = dsp_libs[i].GetLibVersionNum();
            if (rev > maxrev)
            {
                libindex       = i;
                maxrev         = rev;
                function_found = true;
                // printf("    Function Found, version = %u, index = %i\n", rev,
                // libindex);
            }
        }
        else
        {
            thetempfunction = NULL;
        }
    }

    if ((dsp_libs.size() > libindex) && (function_found))
    {
        // printf("    Getting Function at index = %i\n",  libindex);

        thefunction = dsp_libs[libindex].GetFunction(function_name);
        if (thefunction)
            return (thefunction);
        else
            thefunction = NULL;
    }

    return (NULL);
}

// Find a symbol from a library with a specific version
void *RF_DSP::GetLibFunctionVer(string function_name, unsigned version)
{
    int      i;
    void *   thefunction = NULL;
    unsigned rev         = 0;

    printf("\nGetLibFunctionVer\n");
    printf("    Looking For: %s with version %u\n", function_name.c_str(), version);

    for (i = 0; i < dsp_libs.size(); i++)
    {
        thefunction = dsp_libs[i].GetFunction(function_name);
        if (thefunction)
        {
            // Get the revision, we want the latest rev
            rev = dsp_libs[i].GetLibVersionNum();
            if (rev == version)
            {
                printf("    Function Found, version = %u, index = %i\n", rev, i);
                return (thefunction);
            }
        }
        else
        {
            thefunction = NULL;
        }
    }

    return (NULL);
}

// Get a symbol from the library which is at least version "x"
void *RF_DSP::GetLibFunctionMinVer(string function_name, unsigned min_version)
{
    int      i;
    void *   thefunction = NULL;
    unsigned rev         = 0;

    printf("\nGetLibFunction\n");
    printf("    Looking For: %s with minimum rev %u\n", function_name.c_str(), min_version);

    for (i = 0; i < dsp_libs.size(); i++)
    {
        thefunction = dsp_libs[i].GetFunction(function_name);
        if (thefunction)
        {
            // Get the revision, we want at least min_version
            rev = dsp_libs[i].GetLibVersionNum();
            if (rev >= min_version)
            {
                printf("    Function Found, version = %u, index = %i\n", rev, i);
                return (thefunction);
            }
            thefunction = NULL;
        }
        else
        {
            thefunction = NULL;
        }
    }

    return (NULL);
}

void RF_DSP::UnloadAllPlugins()
{
    //    printf("Unloading DSP Plugins\n");

    unsigned long num_libs = dsp_libs.size();
    unsigned long indx;

    for (indx = 0; indx < num_libs; indx++)
        dsp_libs[indx].CloseLibrary();

    dsp_libs.clear();
    dsp_libs_names.clear();
}

// void RF_DSP::LoadPluginsDirectory(string plugin_path)
void RF_DSP::LoadPluginsDirectory(vector<string> plugin_paths)
{
    dsp_libs.clear();

    //    printf("Loading DSP Plugins\n");
    // string plugin_load_path = "./";
    int num_directories = 0;
    num_directories     = plugin_paths.size();
    int i;

    for (i = 0; i < num_directories; i++)
    {
        DIR *          dp;
        struct dirent *ep;

        // dp = opendir (plugin_path.c_str());
        dp = opendir(plugin_paths[i].c_str());
        if (dp != NULL)
        {
            string libfilename = "";
            string searchname(LIBSEARCHNAME);
            size_t where_the_dsp_lives;

            while ((ep = readdir(dp)) != NULL) // search for .undsp.so
            {
                libfilename         = ep->d_name;
                where_the_dsp_lives = libfilename.find(searchname);
                string libpath      = "";
                if (where_the_dsp_lives != string::npos)
                {
                    printf("\n**********************\n");
                    printf("Found DSP library: %s\n", libfilename.c_str());

                    // libpath=plugin_path+"/"+libfilename;
                    libpath = plugin_paths[i] + "/" + libfilename;

                    int index = dsp_libs.size();
                    dsp_libs.resize(index + 1);

                    int statuz = dsp_libs[index].OpenLibrary(libpath);

                    if (statuz != ALL_IS_WELL) // Library Open Failed
                    {
                        if (statuz == LIB_NOT_DSP)
                            printf("Library is missing the register function\n");
                        else
                            printf("Error Opening Lib\n");
                        dsp_libs.pop_back();
                    }
                    else // Library open worked
                    {
                    }

                    //	printf("	The index is %i\n", index);
                }
            }
            (void)closedir(dp);
        }
        else
            printf("Couldn't open the directory: %s\n", plugin_paths[i].c_str());

        // reset errors
        dlerror();
    }
}

    }; // namespace APPS
};     // namespace UTL         
