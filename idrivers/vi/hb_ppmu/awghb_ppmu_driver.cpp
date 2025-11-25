//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// awghb_ppmu_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//**************************************************************************************************
#include "hb_ppmu_driver.h"
namespace {
  // AWGHB-PPMU is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.

    class AWGHB_PPMU_DRIVER : public HB_PPMU_DRIVER {
    public:
        AWGHB_PPMU_DRIVER(): HB_PPMU_DRIVER("AWGHB_PPMU", "awghb_ppmu") { }
        ~AWGHB_PPMU_DRIVER() { }
    };

    class AWGHB_PPmuFactory : public UTL_DRIVER_MANAGER::PluginFactory<AWGHB_PPMU_DRIVER> {
    public:
        AWGHB_PPmuFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<AWGHB_PPMU_DRIVER>("awghb_ppmu") { 
        }
        ~AWGHB_PPmuFactory() {}
    };
    AWGHB_PPmuFactory awgFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}

