///////////////////////////////////////////////////////////////////
// Name:          ModDemodLib.cpp
// Purpose:       Top Level Modulation and Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Aug 10, 2011   Created
// 1.1           Nov 14, 2012   Changed the default path from
// ProgramLoadPath/DSP_LIBS to ProgramLoadPath/ModDemodLib/DSP_LIBS
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodLib.h"
#include "ModDemodLoader.h"
#include <map>
#include <pthread.h>
#include <stdio.h>
#include <string>
#include <unistd.h>
#include <vector>


namespace UTL {
    namespace APPS {

#define USE_THREAD 1

BoolS               ModDemodLib::libs_loaded = false;
RF_DSP              ModDemodLib::DemodLibrary;
map<string, string> ModDemodLib::library_paths;
map<string, void *> ModDemodLib::function_handle_cache;
int                 ModDemodLib::num_proc_cores = 1;
DEMOD_EXECUTE_MODE  ModDemodLib::mMode          = MODE_SERIAL;

ModDemodLib::ModDemodLib()
{
    // printf("    Initializing ModDemodLib Generic Library\n");

    mMode = MODE_SERIAL;
    // mMode = MODE_PARALLEL;
    libs_loaded = false;
    library_paths.clear();
    function_handle_cache.clear();

    num_proc_cores = sysconf(_SC_NPROCESSORS_ONLN);
    // m_IqCorrectorNames.clear();
}
ModDemodLib::ModDemodLib(bool clear)
{
    if (clear)
        ModDemodLib();
}
ModDemodLib::~ModDemodLib()
{
    // printf("Des\n");
    DemodLibrary.UnloadAllPlugins();
    library_paths.clear();
    function_handle_cache.clear();
}

// void    ModDemodLib::AddIqCorrectorName(std::string name)
//{
//    m_IqCorrectorNames.insert(name);
//}
// void   ModDemodLib::RemoveIqCorrectorName(std::string name)
//{
//    m_IqCorrectorNames.erase(name);
//}

UnsignedS ModDemodLib::GetNumProcessors() { return (sysconf(_SC_NPROCESSORS_ONLN)); }

void ModDemodLib::SetExecutionMode(DEMOD_EXECUTE_MODE mode)
{
    mMode = mode;

    // mMode = MODE_SERIAL;
}

DEMOD_EXECUTE_MODE ModDemodLib::GetExecutionMode() { return (mMode); }
void               ModDemodLib::LoadLibraries()
{

    function_handle_cache.clear();
    DemodLibrary.UnloadAllPlugins();
    map<string, string>::iterator path_iterator;
    vector<string>                load_paths;

    if (library_paths.size() == 0) // we havent set a library, set the default
    {
        // printf("Havent Set a Library!\n");
        AddLibPath(SYS.GetProgramPath() + "ModDemodLib/DSP_LIBS");
    }

    for (path_iterator = library_paths.begin(); path_iterator != library_paths.end(); path_iterator++)
        load_paths.push_back((*path_iterator).second);

    DemodLibrary.LoadPluginsDirectory(load_paths);
    libs_loaded = true;
}

void ModDemodLib::AddLibPath(StringS library_path)
{
    unsigned long initial_num_paths = 0;
    unsigned long final_num_paths   = 0;
    initial_num_paths               = library_paths.size();
    // printf("Path = %s\n", ((std::string)library_path).c_str());
    string abspathstring;
    int    status = GetAbsPath((string)library_path, abspathstring);
    if (status != 0)
    {
        return;
    }
    // printf("Abs Path = %s\n", abspathstring.c_str());
    if (library_paths.count(abspathstring) == 0) // This key doesnt exist
    {
        library_paths[abspathstring] = (string)library_path;
        final_num_paths              = library_paths.size();

        //   printf("Initial Paths = %lu   Final Paths %lu \n", initial_num_paths,
        //   final_num_paths);

        if (final_num_paths != initial_num_paths) // We added a new path, kick off a lib re-load
        {
            libs_loaded = false;
            //  printf("Libs loaded = false\n");
        }
    }
    else
    {
        // printf("Path Key already exists\n");
    }
}

void ModDemodLib::ClearLibPaths()
{
    function_handle_cache.clear();
    DemodLibrary.UnloadAllPlugins();
    library_paths.clear();
    libs_loaded = false;
}

void ModDemodLib::ClearLibPathsFirstRun()
{

    static bool first_run = true;

    if (first_run)
    {
        function_handle_cache.clear();
        DemodLibrary.UnloadAllPlugins();
        library_paths.clear();
        libs_loaded = false;
        first_run   = false;
    }
}

StringS1D ModDemodLib::GetLibPaths()
{

    map<string, string>::iterator path_iterator;
    StringS1D                     return_paths(library_paths.size());
    int                           i;
    for (path_iterator = library_paths.begin(), i = 0; path_iterator != library_paths.end(); path_iterator++, i++)
        return_paths[i] = StringS(((*path_iterator).second).c_str());

    return (return_paths);
}

// Map a string key to s string element.
// String key will be the absolute path, there will be a function to get a key
// froma relative path
// if the map increases by 1, then we intiate a "load libraries" by setting the
// flag false....
int ModDemodLib::GetAbsPath(string pathstring, string &abspathstring)
{
    // First get the working directory, we want to restore this later on
    char original_working_dir[FILENAME_MAX + 1];
    getcwd(original_working_dir, sizeof(original_working_dir));
    // printf("Original Working Directory is = %s\n", original_working_dir);

    // Now cd to the path
    int cdstatus = 0;
    cdstatus     = chdir(pathstring.c_str());
    if (cdstatus != 0)
    {
        // printf("Error retrieving directory path: %s\n", pathstring.c_str());
        //   fprintf(stderr, "Warning - Unable to retrieve directory path: %s\n",
        //   pathstring.c_str());
        //   fprintf(stderr, "   consider adding the correct path with
        //   AddLibPath()\n");
        return (cdstatus);
    }

    char new_dir[FILENAME_MAX + 1];
    getcwd(new_dir, sizeof(new_dir));
    // printf("New directory path is %s\n", new_dir);
    abspathstring = new_dir; // setit

    cdstatus = 0;
    cdstatus = chdir(original_working_dir);
    if (cdstatus != 0)
    {
        printf("Error resetting path. Very bad things are about to happen\n");
        return (cdstatus);
    }

    return (0);
}

void *ModDemodLib::GetLibFunction(StringS functname)
{
    string   the_name  = (string)functname;
    unsigned the_count = 0;
    the_count          = function_handle_cache.count(the_name);

    if (the_count == 0)
    {
        void *the_function = NULL;
        the_function       = DemodLibrary.GetLibFunction((string)functname);
        if (the_function)
        {
            function_handle_cache[the_name] = the_function;
        }
        return (the_function);
    }
    else
    {
        return (function_handle_cache[the_name]);
    }
}

    }; // namespace APPS
};     // namespace UTL         
