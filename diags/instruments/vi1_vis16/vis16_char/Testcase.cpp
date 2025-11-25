#include <Unison.h>
#include "registers/VIS16_instrument.h"
#include "registers/THCTL.h"
#include "registers/PHX_DADAPTER.h"
#include "SYSTEMDiag.h"

void close_relays(unsigned int slot);
void open_relays(unsigned int slot);

void TestCFM( PinML pins )
{
   const unsigned int slot = 9;   // in a real program, slot will not be hard-coded.

   close_relays(slot);

   //
   // Your application code goes here.
   //
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceV       (pins, 0.0);
    VI.SetClampsI(pins, 0.1); // 100mA clamps

    VI.Gate(pins, VI_GATE_ON);
//    for (int i = 0; i<10000; i++)
    for (int i = 0; i<5; i++)
    {
      VI.ForceV       (pins, 0.5);
//      TIME.Wait(10e-6);
      TIME.Wait(2.0);
      VI.ForceV       (pins, 0.2);
//      TIME.Wait(10e-6);
      TIME.Wait(2.0);
    }
    VI.ForceV       (pins, 0.0);
    VI.Gate(pins, VI_GATE_OFF_LOZ); // 0V
    VI.Disconnect(pins); // 0V
   //
   // Your application code ends here.
   //
    
   open_relays(slot);
}


void close_relays(unsigned int slot)
{
using namespace UTL; // For Unison data type
using namespace LTXC::PHX_VIS16::DMD::VIS16_BI;
using namespace LTXC::PHX_VIS16::DMD::VIS16_LS;


   const unsigned int segment1 = 1;
   const unsigned int segment2 = 2;
   const unsigned int thctl_slot = 31;   // This will work in IMA0 only.
   unsigned int relays_closed = 0;

   // Close the Adapter card cal bus relays.
   relays_closed = 0x3FF;
   UTL_SYSTEMDIAG::WriteRegister(LTXC::PHX_DADAPTER::SEG1::CPID::CAL_CSR,
      slot, segment1, relays_closed);
   {
      // Close the cal bus to DMM relays on the THCTL (in IMA0).  There are 5
      // relays to be closed.
      using namespace LTXC::THCTL::SEG2::THC;
      relays_closed = TH_DC_DMM_R_BHG_DHG_WE | (1 << TH_DC_DMM_R_BHG_DHG_OFFSET);
      UTL_SYSTEMDIAG::WriteRegister(TH_DC_DMM, thctl_slot, segment2, relays_closed);
      relays_closed = TH_DC_DMM_R_BLF_DLF_WE | (1 << TH_DC_DMM_R_BLF_DLF_OFFSET);
      UTL_SYSTEMDIAG::WriteRegister(TH_DC_DMM, thctl_slot, segment2, relays_closed);
      relays_closed = TH_DC_DMM_R_BHF_DHF_WE | (1 << TH_DC_DMM_R_BHF_DHF_OFFSET);
      UTL_SYSTEMDIAG::WriteRegister(TH_DC_DMM, thctl_slot, segment2, relays_closed);
      relays_closed = TH_DC_DMM_O_BLS_DLS_WE | (1 << TH_DC_DMM_O_BLS_DLS_OFFSET);
      UTL_SYSTEMDIAG::WriteRegister(TH_DC_DMM, thctl_slot, segment2, relays_closed);
      relays_closed = TH_DC_DMM_O_BHS_DHS_WE | (1 << TH_DC_DMM_O_BHS_DHS_OFFSET);
      UTL_SYSTEMDIAG::WriteRegister(TH_DC_DMM, thctl_slot, segment2, relays_closed);
   }


   // Close the Cal Bus to DMM relays.
   relays_closed = 0x3F;
   UTL_SYSTEMDIAG::WriteRegister(BI_CALS_DMM_RLYS,  slot, segment2, relays_closed);
   // Close the Cal Bus to internal Cal Bus relays.
   relays_closed = 0x3F;
   UTL_SYSTEMDIAG::WriteRegister(BI_CALS_CAL_RLYS,  slot, segment2, relays_closed);
   // Close the first Channel cal relays.  The register name and relay bit
   // pattern are completely different for each channel!  You can't just shift
   // the hex data bits left or right to control a different channel.  You
   // must consult the bit charts.
   // Note also, the VIS16 relay control registers do not have write-enable
   // bits.  Normally, a R-M-W approach is required with such registers.
   // Here, we make the assumption that only one channel may connect to the
   // cal bus at a time; therefore, it's okay to write zeroes to all other
   // register bits.
//   relays_closed = 0x7 << 8;  // channel 1 is controlled by bits 8:10
//   UTL_SYSTEMDIAG::WriteRegister(LS_CAL_RLYS2,  slot, segment1, relays_closed);   relays_closed = 0xc001;  // channel 1 is controlled by bits 8:10
   relays_closed = 0xe;  // channel 4 is controlled by bits 1:3
   UTL_SYSTEMDIAG::WriteRegister(LS_CAL_RLYS2,  slot, segment2, relays_closed);

}

void open_relays(unsigned int slot)
{
using namespace UTL; // For Unison data type
using namespace LTXC::PHX_VIS16::DMD::VIS16_BI;
using namespace LTXC::PHX_VIS16::DMD::VIS16_LS;


   const unsigned int segment1 = 1;
   const unsigned int segment2 = 2;
   const unsigned int thctl_slot = 31;   // This will work in IMA0 only.
   unsigned int relays_open   = 0;

   // Open the channel to cal bus relays.  See comments above for
   // close_relays().
   relays_open = 0;
   UTL_SYSTEMDIAG::WriteRegister(LS_CAL_RLYS2,  slot, segment2, relays_open);
   // Open the Cal Bus to internal Cal Bus relays.
   relays_open   = 0x00;
   UTL_SYSTEMDIAG::WriteRegister(BI_CALS_CAL_RLYS,  slot, segment2, relays_open);
   // Open the Cal Bus to DMM relays.
   relays_open   = 0x00;
   UTL_SYSTEMDIAG::WriteRegister(BI_CALS_DMM_RLYS,  slot, segment2, relays_open);

   {
      // Open the cal bus to DMM relays on the THCTL (in IMA0).  There are 5
      // relays to be opened.
      using namespace LTXC::THCTL::SEG2::THC;
      relays_open = TH_DC_DMM_R_BHG_DHG_WE | (0 << TH_DC_DMM_R_BHG_DHG_OFFSET);
      UTL_SYSTEMDIAG::WriteRegister(TH_DC_DMM, thctl_slot, segment2, relays_open);
      relays_open = TH_DC_DMM_R_BLF_DLF_WE | (0 << TH_DC_DMM_R_BLF_DLF_OFFSET);
      UTL_SYSTEMDIAG::WriteRegister(TH_DC_DMM, thctl_slot, segment2, relays_open);
      relays_open = TH_DC_DMM_R_BHF_DHF_WE | (0 << TH_DC_DMM_R_BHF_DHF_OFFSET);
      UTL_SYSTEMDIAG::WriteRegister(TH_DC_DMM, thctl_slot, segment2, relays_open);
      relays_open = TH_DC_DMM_O_BLS_DLS_WE | (0 << TH_DC_DMM_O_BLS_DLS_OFFSET);
      UTL_SYSTEMDIAG::WriteRegister(TH_DC_DMM, thctl_slot, segment2, relays_open);
      relays_open = TH_DC_DMM_O_BHS_DHS_WE | (0 << TH_DC_DMM_O_BHS_DHS_OFFSET);
      UTL_SYSTEMDIAG::WriteRegister(TH_DC_DMM, thctl_slot, segment2, relays_open);
   }

   // Open the Adapter card cal bus relays.
   relays_open = 0x2AA;
   UTL_SYSTEMDIAG::WriteRegister(LTXC::PHX_DADAPTER::SEG1::CPID::CAL_CSR,
      slot, segment1, relays_open);

}

