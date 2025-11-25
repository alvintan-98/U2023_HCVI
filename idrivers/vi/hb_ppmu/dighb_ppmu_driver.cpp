//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb_ppmu_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//**************************************************************************************************
#include "hb_ppmu_driver.h"
namespace {
  // DIGHB-PPMU is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.

    class DIGHB_PPMU_DRIVER : public HB_PPMU_DRIVER {
    public:
        DIGHB_PPMU_DRIVER(): HB_PPMU_DRIVER("DIGHB_PPMU", "dighb_ppmu") { }
        ~DIGHB_PPMU_DRIVER() { }
    };

    class DIGHB_PPmuFactory : public UTL_DRIVER_MANAGER::PluginFactory<DIGHB_PPMU_DRIVER> {
    public:
        DIGHB_PPmuFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<DIGHB_PPMU_DRIVER>("dighb_ppmu") {
        }
        ~DIGHB_PPmuFactory() {}
    };
    DIGHB_PPmuFactory digFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
