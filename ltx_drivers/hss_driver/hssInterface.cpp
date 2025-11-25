#include <string>
#include "cosmlib/thread_support/Mutex.h"
#include "testerbus/instrument/InstrumentId.h"
#include "hssdev.h" // StepBus2 - HssBox Edt driver interface 

using namespace LTXC;

namespace {
    
    class Null_HssIf : public hssinterface {
        const char *_name;
        const char *name() const { return _name; }
        bool configDmaBuffer() { return false; }
        bool enableHugeBox()   { return false; }
        bool hwIsAvailable() const { return false; }
        const LTXC::Core::InstrumentId &getInterfaceId() const { 
            static LTXC::Core::InstrumentId nullId;
            return nullId; 
        }
        hssbigbox  &getBigBox()  { return hssdevice::nullBigBox(); }
        hsshugebox &getHugeBox() { return hssdevice::nullHugeBox(); }

        Null_HssIf(): _name("NullHss::Interface") {}
        ~Null_HssIf() {}
    public: 
        static hssinterface *nullHss() {
            static Null_HssIf *self(new Null_HssIf); // Compiler assures 1 time thread-safe instantiation.
            return self;
        }
    };

    Cosmos::Mutex _hssMu;
    hssinterface *_currInterface(0);
}

hssinterface &hssinterface::get() {
    Cosmos::Mutex::Lock lock(_hssMu);
    if (!_currInterface) {
        hssinterface &edt(HssInterface::edtHwDriver());
        if (edt.hwIsAvailable()) _currInterface = &edt;
        else _currInterface = Null_HssIf::nullHss();
    }
    return *_currInterface;        
}

bool hssinterface::registerInterface(hssinterface &itf) {
    Cosmos::Mutex::Lock lock(_hssMu);
    hssinterface *nif(&itf);
    if ((nif != 0) && (!_currInterface || _currInterface == Null_HssIf::nullHss())) {
        _currInterface = nif;
        return true;
    }
    return false;
}

hssinterface &LTXC::HssInterface::edtHwDriver() {
    return hssdevice::get();
}

