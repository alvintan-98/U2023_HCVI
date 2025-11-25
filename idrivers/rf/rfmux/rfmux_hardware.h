 #pragma once
/*************************************************************************\
* (c) Copyright 2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/   

#include "support_lib/rf_config/RFConfigManager.h"
#include "rfmux_config.h"
#include "rfmux_brick.h"
#include "rfmux_cal_object.h"
#include "rfmux_driver.h"

namespace RFMUX 
{
    class RFMUX_HARDWARE : public LTXC::RFSystem::AreaHardware { // RFS::HARDWARE
    
    public:
        static RFMUX_HARDWARE& get();

        virtual void initialize(LTXC::Core::HWContext&); // For program startup.
	    virtual void shutdown(LTXC::Core::HWContext&); // For program shutdown.

        // returns a pointer to the module object 1...8
        RFMUX_MODULE *GetModule(UTL::RF_MODULE) const;

        RFMUX_BRICK *GetBrick() const;

        bool isSourceRFDualBrick(); //  is the source RF system dual brick / do we have 2 or 4 modules installed
        
        //used to translate PORTMUX pin to base RF system pin
        int GetReferencePort (int portMuxPort);

        // dump
        void dump();
        RFMUX_CAL_OBJECT *GetCalObj() const { return _rfMUXCalObj; }
        UTL::UTL_CAL_OBJECT* GetBaseCalObj() 
        { 
            if (!_baseInstrumentCalObj)
            {
                std::string calObjectName = RFMuxResourceMap::get().GetBaseHWName();
                _baseInstrumentCalObj = UTL::UTL_CAL_OBJECTS_LIST::GetCalObject(calObjectName);
            }
            return _baseInstrumentCalObj; 
        }

        
     private:
        //singleton, so private constructor
        RFMUX_HARDWARE();
        ~RFMUX_HARDWARE();

        RFMUX_BRICK * _rfmuxBrick;

        //map of translation of PORTMUX port to RF base system reference port;
        std::map<int, int> _portToRefPortMap;
        RFMUX_CAL_OBJECT *_rfMUXCalObj;
        UTL::UTL_CAL_OBJECT* _baseInstrumentCalObj;   
        int _variationId;     
    };
    
    extern UTL::UTL_CAL_OBJECT* RFMUXCAL;
}