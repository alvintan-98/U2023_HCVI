///////////////////////////////////////////////////////////////////
//Name:          UTL_ModDemodLib.h
//Purpose:       Top Level Modulation and Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Aug 10, 2011   Created
///////////////////////////////////////////////////////////////////
#pragma once

#ifndef _MOD_DEMOD_H_
#define _MOD_DEMOD_H_

#include "Unison.h"
#include <string>
#include <map>
#include <list>

namespace UTL {
    namespace APPS {

        class RF_DSP;
        
        enum DEMOD_EXECUTE_MODE
        {
            MODE_PARALLEL, 
            MODE_SERIAL,
            MODE_PARALLEL_STATIC
        };
        
        class ModDemodLib
        {
        
        public:
            ModDemodLib();
            ModDemodLib(bool clear);
           ~ModDemodLib();
        
            ///////////////////////////////////
            //Dynamic Library control
            ///////////////////////////////////
            static void         AddLibPath(StringS library_path); //Adds a directory to the list
            static void         ClearLibPaths();   //Clear the library paths, this will kick off a lib-reload on next run
            static void         ClearLibPathsFirstRun(); //Clear the library paths on first run only
            static StringS1D    GetLibPaths();
            static void         LoadLibraries();
            static BoolS        GetLibsLoaded() {return(libs_loaded);};
            static void        *GetLibFunction(StringS functname);
            static UnsignedS    GetNumProcessors();
            static void         SetExecutionMode(DEMOD_EXECUTE_MODE mode);
            static DEMOD_EXECUTE_MODE GetExecutionMode();
            ////////////////////////////////////
              
         
        private:
            static DEMOD_EXECUTE_MODE mMode;
            static  int GetAbsPath(std::string pathstring, std::string &abspathstring);
            static  BoolS libs_loaded;
            static  RF_DSP DemodLibrary;
            static  std::map<std::string, std::string> library_paths;
            static  std::map<std::string, void *> function_handle_cache;
         
           // static std::set<std::string> m_IqCorrectorNames; 
           
        
            static  int num_proc_cores;
        };
    }; // namespace APPS
};     // namespace UTL

#endif
