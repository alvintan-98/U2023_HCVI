#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, have no license to use or exploit this               *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <map>
#include <vector>
#include "testerbus/resource/Resource.h"
#include "PD3xCalDumper.h"

namespace LTXC {
    class PD3xCalDumperMrg
    {
    private:
        const Core::Resource rsrc;

    public:
        static PD3xCalDumperMrg *getInstance(void);
        void dump(); //dump for all channels
        void dump(Core::HWContext& hwc); // dump for the specified rsrc
        // slotId is a 0 based number
        void dump(const int slotId); // dump for the specifed slot
        // rail is a string paramater, use PHX_PD3x::rail_0 and PHX_PD3x::rail_1
        void dump(const std::string& rail);
        // slotId is a 0 based number rail is a string paramater, use PHX_PD3x::rail_0 and PHX_PD3x::rail_1
        void dump(const int slotId, const std::string& rail);
        // rail is a string paramater, use PHX_PD3x::rail_0 and PHX_PD3x::rail_1 and chanNum is a 1 based number
//        void dump(const std::string& rail, const int& chanNum);
        // slotId is a 0 based number and chanNum is a 1 based number
        void dump(const int slotId, const int chanNum); // dump for the specified slot and channel
        // slotId is a 0 based number rail is a string paramater, use PHX_PD3x::rail_0 and PHX_PD3x::rail_1 and chanNum is a 1 based number
        void dump(const int slotId, const std::string& rail, const int chanNum);
        
        void dumpChannelDac(const int channel);
        void dumpChannelDac(const int slotId, const int channel);
        
    private:
        // Key is instrument adc index number
        typedef std::map<int, PHX_PD3x::PD3xCalDumper *> CalDumperAdcMap;

        // Key is instrument slot number
        typedef std::map<int, CalDumperAdcMap> CalDumperSlotMap;
        CalDumperSlotMap calDumperSlotMap;

        static PD3xCalDumperMrg *instance;
        // Singleton constructor is private.
        PD3xCalDumperMrg(const Core::Resource & rsrc);
        void initialize();
        
        void dumpMasterDacAndResistors();

        PD3xCalDumperMrg(PD3xCalDumperMrg const &);
        PD3xCalDumperMrg &operator=(PD3xCalDumperMrg const &);
        ~PD3xCalDumperMrg();
    };
}
