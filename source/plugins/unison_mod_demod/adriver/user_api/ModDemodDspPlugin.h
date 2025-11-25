///////////////////////////////////////////////////////////////////
// Name:          ModDemodDspPlugin.h
// Purpose:       DSP Dynamic Library Manager
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Aug 10, 2011   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include <string>
#include <time.h>

namespace UTL {
    namespace APPS {
        #define ALL_IS_WELL 0
        #define LIB_OPEN_ERROR -1
        #define LIB_NOT_DSP -2
        
        class DSPlib
        {
          public:
            DSPlib();
            ~DSPlib();
        
            int      OpenLibrary(std::string library_pathname);
            void     CloseLibrary();
            void *   GetFunction(std::string function_name);
            unsigned GetLibVersionNum() { return (lib_version_num); };
        
          private:
            void *      handle;
            unsigned    lib_version_num;
            std::string lib_build_date;
            std::string lib_build_time;
        
            std::string lib_notes;
            std::string lib_name;
            std::string lib_pathname;
        };

    }; // namespace APPS
};     // namespace UTL
