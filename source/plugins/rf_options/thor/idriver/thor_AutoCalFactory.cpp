//-------------------------------------------------------------------------------------
//-  Thor AutoCal loadboard factory = Implemented as a system level overlay factory 
//-   Registers to the AutoCalFactory silo upon Idriver load.
//-   Factory determines if Thor is present and loadboard is present,
//-    and creates a AutoCal_RF32_8G AutoCal driver if present.
//-------------------------------------------------------------------------------------
#include "support_lib/rf/rfAutoCal_CommonLbrds.h"
#include "instrument_generic/usb/USB_Device.h"
#include "testerbus/resource/Resource.h"

namespace {
    //-----------------------------------------------------------------------------------------------------------------
    // Create an explicit ThorAutoCal factory to support simulation default and default setup when no loadboard exists.
    enum { RS_VENDOR_ID = 0x0aad, // Rohde & Schwarz Vendor id defined by PC industry.
           RS_NRP33S_ID = 0x0145 }; // Rohde & Schwarz NRP33S PowerSensor device ID.

    // This is the ThorAutoCal loadboard factory when Thor driver is initialized
    class THOR_AutoCalFac : public RFS::LoadboardFactory<RFS::RF32AutoCal_8G_Lbrd> {
        int priority() { 
            static LTXC::Core::Resource thorExist("THOR_RF");
            if (thorExist.empty()) return -1; // Thor does not exist, system default not defined by thor.
            if (LTXC::Core::USB_DevInfo::findDevices(RS_VENDOR_ID, RS_NRP33S_ID).empty()) return -1; // Autocal loadboard not installed.
            return 2;  // Only return priority if AutoCal detected and Thor is actually installed.
        }
    public:
        THOR_AutoCalFac(const char *lbName, const char *lbPartNum, UTL::RF_AUTOCAL_TYPE lbType):
            RFS::LoadboardFactory<RFS::RF32AutoCal_8G_Lbrd>(lbName, lbPartNum, lbType) {}
        ~THOR_AutoCalFac() {}
    };

    // Register THOR autocal factory interface: This instantiates a RF32AutoCal 8G loadboard when requested.
    RFS::LoadboardFactory<RFS::RF32AutoCal_8G_Lbrd> ThorAutoCalFac("THOR_AUTOCAL_8G_X", "DefaultThorLB", UTL::RF_AUTOCAL_32);
}
