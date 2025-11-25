///////////////////////////////////////////////////////////////////
// Name:          ModDemodPortExpManager.h
// Purpose:       Singleton class to keep track of PORTEXP features (PORTEXP split, user DSA) when using ModDemodHw
// Author:        Joao Mendes
// Copyright:     (c) COHU 2023
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Oct 5, 2023    Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "UTL_ModDemodLib.h"

namespace UTL {
    namespace APPS {
        //forward declarations
        class ModDemodHw;
        
        class ModDemodPortExpManager
        {
        
        public:
        
            static ModDemodPortExpManager& get();

            // PORTEXP present in the system?
            void SetPORTEXPInstalled(BoolS value);
            BoolS IsPORTEXPInstalled();

            // PORTEXP Split Mode
            BoolS GetPORTEXPSplitMode(const ModDemodHw* index);
            void SetPORTEXPSplitMode(const ModDemodHw* index, BoolS value);
            void DeletePORTEXPSplitModeEntry(const ModDemodHw* index);
    
            // PORTEXP User DSA
            FloatS GetAttenUser(const ModDemodHw* index, int portNumber, bool deleteEntry);
            void SetAttenUser(const ModDemodHw* index, int portNumber, FloatS userDSA); // used when set by user
            bool UsingAttenUser(const ModDemodHw* index);
            void DeleteAttenUserMap(const ModDemodHw* index);

            ModDemodPortExpManager(const ModDemodPortExpManager& other) = delete;
            ModDemodPortExpManager& operator=(ModDemodPortExpManager const& other) = delete;
            
            ModDemodPortExpManager(ModDemodPortExpManager&& other) = delete;
            ModDemodPortExpManager& operator=(ModDemodPortExpManager&& other) = delete;
            
            
        private:
            // private constructor for singleton
            ModDemodPortExpManager();
            ~ModDemodPortExpManager();

            BoolS _PortExpInstalled;

            // map of BoolS PORTEXP Split values, key is ModDemodHw pointer
            std::map<const ModDemodHw*, BoolS> _ModDemodHwPORTEXPSplit;
            
            // map of FloatS PORTEXP User DSA values, key is port number (retrieved from PinM)
            // each ModDemodHw obj has its own map
            std::map<const ModDemodHw*, std::map<int, FloatS>> _ModDemodHwPORTEXPUserDSA;
        };
    }; // namespace APPS
};     // namespace UTL
