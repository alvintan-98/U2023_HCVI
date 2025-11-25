#pragma once
// Internal hdd device interface.  
//  Originally derived from hssbox.h and hss_tag.h
#include "instrument_generic/pci/PciDevice.h"
#include "hssbox.h"

namespace LTXC {

    class StepBus3Hss : public hssinterface {
        
        Core::PciDevice *_pciDev;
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

        StepBus3Hss();
        ~StepBus3Hss();
        hssbigbox  &nullBigBox();
        hsshugebox &nullHugeBox();
	static StepBus3Hss &getBus();
    public:
   	static bool checkForStepBus3();
	static void recoverBus(); // recover/unlock from DEADBAD 
    };

} // End of LTXC namespace
