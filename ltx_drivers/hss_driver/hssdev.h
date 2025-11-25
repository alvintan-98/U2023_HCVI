#pragma once
// Internal hdd device interface.  
//  Originally derived from hssbox.h and hss_tag.h

#include "hssbox.h"
#include <sys/types.h> //for caddr_t

namespace LTXC {

    class edtDevHelper;
    class hssdevice : public hssinterface {
        
        edtDevHelper *_edtInfo;

        hssbigbox  *_bigRegBus;
        hsshugebox *_hugeRegBus;

        const char* name() const;
        bool        hwIsAvailable() const;
        bool        configDmaBuffer();
        bool        enableHugeBox();

        const LTXC::Core::InstrumentId &getInterfaceId() const;

        // These interfaces are handled by testerBus for sim-trace logging support.
        //  python regTalk & bringup tools will have consistent support capability.
        hsshugebox &getHugeBox();
        hssbigbox  &getBigBox();
	Core::RegisterBus *getEdtBus(const std::string&);
        hssdevice();
        ~hssdevice();

    public:
        static hssdevice &get();
        static hssbigbox  &nullBigBox();
        static hsshugebox &nullHugeBox();
    };

} // End of LTXC namespace
