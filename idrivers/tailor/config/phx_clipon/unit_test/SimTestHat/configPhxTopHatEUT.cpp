#include "include/unit_test/LtxEutMacros.h"

#include "tailor/config/infrastructure/TailorInstrModule.h"
#include "instrument_generic/fpga/JTagFpga.h"
using namespace LTXC;

namespace {

    //-------------------------------------------------------------------
    class TestHatInstrument : public Tailor::TailorInstrModule {
        Core::JTagFpga _myFpga;
    public:
        TestHatInstrument(const Core::InstrumentId &id, Tailor::TailorHwInterface &hwif):
            TailorInstrModule(id, hwif),
            _myFpga(getInstrInfo(), "TopHatFPGA") {
            registerFpga(_myFpga);
            _myFpga.setJTagDevice(*new Core::JTagDevice(hwif.getJTagPort(1), getName(), 1, Core::JTagDevice::getControl("XC6S")));
        }
        ~TestHatInstrument() { }

        // Our required methods to implement.
        static void identifyUnisonIDrivers() { }
        void instantiateDrivers() { }
        const std::string &getInstallDir() const;
        const std::string &getFactoryName() const;
        bool isAlive(Core::HWContext&, std::ostream *str=0) const {
            if (_state >= Configured) return true;
            return false;
        }

    private: //< Disallowed copies of any type.
        TestHatInstrument(const TestHatInstrument&);
        TestHatInstrument &operator=(const TestHatInstrument&);
    };
    //-------------------------------------------------------------------
    Tailor::TailorFactory<TestHatInstrument> myFac("LTXC_PHX_TESTHAT", Tailor::TailorFactoryItf::TopHat_V1);
}

const std::string &TestHatInstrument::getInstallDir() const {
    return myFac.findInstallDir();
}

const std::string &TestHatInstrument::getFactoryName() const {
    return myFac.name();
}

RUN_UTSO("configPhxTopHatLIB.utso");
