#include "include/unit_test/LtxEutMacros.h"

#include "tailor/config/infrastructure/TailorInstrModule.h"
#include "instrument_generic/fpga/JTagFpga.h"
using namespace LTXC;

namespace {

    //-------------------------------------------------------------------
    class NegBtInstrument : public Tailor::TailorInstrModule {
        Core::JTagFpga _myFpga1;
        Core::JTagFpga _myFpga2;
        Core::JTagFpga _myFpga3;
    public:
        NegBtInstrument(const Core::InstrumentId &id, Tailor::TailorHwInterface &hwif):
            TailorInstrModule(id, hwif),
            _myFpga1(getInstrInfo(), "BT_FPGA1"),
            _myFpga2(getInstrInfo(), "BT_FPGA2"),
            _myFpga3(getInstrInfo(), "BT_FPGA3") {
            registerFpga(_myFpga1);
            registerFpga(_myFpga2);
            registerFpga(_myFpga3);

            _myFpga1.setJTagDevice(*new Core::JTagDevice(hwif.getJTagPort(1), _myFpga1.getName(), 1, Core::JTagDevice::getControl("XC6S")));
            // Leave out device 2 so chain in invalid and FPGA2 is non-programmable.
            _myFpga3.setJTagDevice(*new Core::JTagDevice(hwif.getJTagPort(1), _myFpga3.getName(), 3, Core::JTagDevice::getControl("XC6S")));
        }
        ~NegBtInstrument() { }

        // Our required methods to implement.
        static void identifyUnisonIDrivers() { }
        void instantiateDrivers() { }
        int getResourceSpaceSize() const { return 640; } // Larger than the 512 limit to create a error Config.
        const std::string &getInstallDir() const;
        const std::string &getFactoryName() const;
        bool isAlive(Core::HWContext&, std::ostream *str=0) const {
            if (_state >= Configured) return true;
            return false;
        }

    private: //< Disallowed copies of any type.
        NegBtInstrument(const NegBtInstrument&);
        NegBtInstrument &operator=(const NegBtInstrument&);
    };
    //-------------------------------------------------------------------
    Tailor::TailorFactory<NegBtInstrument> myFac("LTXC_PHX_NEGHAT", Tailor::TailorFactoryItf::TopHat_V1);
}

const std::string &NegBtInstrument::getInstallDir() const {
    return myFac.findInstallDir();
}

const std::string &NegBtInstrument::getFactoryName() const {
    return myFac.name();
}

RUN_UTSO("configNegBtLIB.utso");
