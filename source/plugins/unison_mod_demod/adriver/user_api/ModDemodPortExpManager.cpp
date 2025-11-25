///////////////////////////////////////////////////////////////////
// Name:          ModDemodPortExpManager.cpp
// Purpose:       Singleton class to keep track of PORTEXP features (PORTEXP split, user DSA) when using ModDemodHw
// Author:        Joao Mendes
// Copyright:     (c) COHU 2023
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Oct 5, 2023  Created
///////////////////////////////////////////////////////////////////

#include "ModDemodPortExpManager.h"
#include "DemodBase.h"
#include <stdlib.h>

namespace UTL {
    namespace APPS {

        // singleton
        ModDemodPortExpManager& ModDemodPortExpManager::get()
        {
            static ModDemodPortExpManager manager;
            return manager;
        }

        ModDemodPortExpManager::ModDemodPortExpManager()
        : _PortExpInstalled(false)
        {
        }

        ModDemodPortExpManager::~ModDemodPortExpManager()
        {
        }

        /////////////////////
        // PORTEXP Installed
        void ModDemodPortExpManager::SetPORTEXPInstalled(BoolS value)
        {
            if (value != UTL_VOID)
                _PortExpInstalled = value;
            else
                _PortExpInstalled = false;
        }
        
        BoolS ModDemodPortExpManager::IsPORTEXPInstalled()
        {
            return _PortExpInstalled;
        }
        
        /////////////////////
        // PORTEXP Split Mode
        BoolS ModDemodPortExpManager::GetPORTEXPSplitMode(const ModDemodHw* index)
        {   
            if (_ModDemodHwPORTEXPSplit.find(index) != _ModDemodHwPORTEXPSplit.end())
                return _ModDemodHwPORTEXPSplit[index];
            else
                return false;
        }

        void ModDemodPortExpManager::SetPORTEXPSplitMode(const ModDemodHw* index, BoolS value)
        {
            _ModDemodHwPORTEXPSplit[index] = value;
        }

        void ModDemodPortExpManager::DeletePORTEXPSplitModeEntry(const ModDemodHw* index)
        {
            _ModDemodHwPORTEXPSplit.erase(index);
        }
        
        /////////////////////
        // PORTEXP User DSA
        FloatS ModDemodPortExpManager::GetAttenUser(const ModDemodHw* index, int portNumber, bool deleteEntry)
        {   
            if (_ModDemodHwPORTEXPUserDSA.find(index) != _ModDemodHwPORTEXPUserDSA.end())
            {
                if (_ModDemodHwPORTEXPUserDSA[index].find(portNumber) != _ModDemodHwPORTEXPUserDSA[index].end())
                {
                    FloatS result = _ModDemodHwPORTEXPUserDSA[index][portNumber];
                    
                    if (deleteEntry)
                        _ModDemodHwPORTEXPUserDSA[index].erase(portNumber);

                    return result;
                    
                }
                else
                    return 0.0;
            }
            else
                return 0.0;
        }

        void ModDemodPortExpManager::SetAttenUser(const ModDemodHw* index, int portNumber, FloatS value)
        {
            _ModDemodHwPORTEXPUserDSA[index][portNumber] = value;
        }

        bool ModDemodPortExpManager::UsingAttenUser(const ModDemodHw* index)
        {
            return _ModDemodHwPORTEXPUserDSA.find(index) != _ModDemodHwPORTEXPUserDSA.end();
        }

        void ModDemodPortExpManager::DeleteAttenUserMap(const ModDemodHw* index)
        {
            _ModDemodHwPORTEXPUserDSA.erase(index);
        }
    }; // namespace APPS
};     // namespace UTL         
