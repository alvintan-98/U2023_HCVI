///////////////////////////////////////////////////////////////////
// Name:          ModDemodLoader.h
// Purpose:       DSP Dynamic Library Loader
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Aug 10, 2011   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include <dirent.h>
#include <dlfcn.h>
#include <stdio.h>
#include <string>
#include <sys/types.h>
#include <vector>

#include "ModDemodDspPlugin.h"

namespace UTL {
    namespace APPS {

        #define LIBSEARCHNAME ".undsp.so"
        
        using namespace std;
        class RF_DSP
        {
          public:
            RF_DSP();
            RF_DSP(string plugin_path);
            ~RF_DSP();
        
            void UnloadAllPlugins();
            // void LoadPluginsDirectory(string plugin_path);
            void LoadPluginsDirectory(vector<string> plugin_paths);
            void AddPlugin(string full_plugin_path);
        
            void *GetLibFunction(string function_name); // Searches all the loaded libraries for a particular function
            void *GetLibFunctionVer(string function_name,
                                    unsigned version); // Find a symbol from a library with a specific version
            // Get a symbol from the library which is at least version "x"
            void *GetLibFunctionMinVer(string function_name, unsigned min_version);
        
          private:
            vector<DSPlib> dsp_libs;
            vector<string> dsp_libs_names;
        };

    }; // namespace APPS
};     // namespace UTL
