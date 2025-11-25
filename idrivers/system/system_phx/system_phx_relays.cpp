
#include <ostream>
#include "UnisonDriver.h"
#include "dev/UTLSystem.h"
#include "system_phx_relays.h"
// Include THCTL and SDU register definitions.
//#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "XDB/Phoenix/derived/registers/SDU.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info

#define DEBUG_PRINT 1
#undef  DEBUG_PRINT

using namespace LTXC;

//
// Phoenix System physical driver properties for diags / DCV.
//

// Diag driver properties.  By convention, the trailing "PHX" in the name
// indicates the Phoenix physical driver.


//
// Function definitions begin here.
//


// These functions are defined in system_phx_diag.cpp
extern void PhxWriteReg(LTXC::XDB::REG_ADDR_TYPE regAddr,
      unsigned int slot,
      unsigned int segment,
      unsigned int data);

extern unsigned int PhxReadReg(LTXC::XDB::REG_ADDR_TYPE regAddr,
      unsigned int slot,
      unsigned int segment);

// Diag driver functions start here
namespace {

static UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();


// This table is used to convert relay names (given as strings) to register
// addresses and bit field locations.
typedef struct {
   std::string               relayName;
   unsigned int              segment;
   LTXC::XDB::REG_ADDR_TYPE  regAddr;
   LTXC::XDB::REG_MASK_TYPE  writeEnable;
   unsigned int              relayBitOffset;
   unsigned int              closeValue;
   unsigned int              openValue;
}relayInfoType;
typedef std::map<const std::string, const relayInfoType> relayInfoMap_t;

// TODO:  Move the relay Info Array and the "using namespace" to a separte
// compilation unit (i.e. another .cpp file).  Otherwise, mixed usage of other
// namespaces later in this file is going to bite us.
  using namespace LTXC;

// This array contains selected relay data from the XDB header files, plus
// relay names.  The header files are register oriented, and contain info for
// all registers on the board.  The array here is organized by relay name,
// register address, and bit field location.
const relayInfoType relayInfoArray[] = {
   // The first group represents "sequenced configurations" of relays and
   // switches.  Changing a configuration actually results in multiple switch
   // state changes in hardware.  See the THC firmware spec for details.

   // For IHF_BHF, to understand why '4' is closed and '0' is open, you need
   // to refer to figure 7 (DCCAL SEQ1 State Flow) in the THC FPGA spec.
   { "IHF_BHF",   2, THCTL::SEG2::THC::TH_DC_S1CSR, THCTL::SEG2::THC::TH_DC_S1CSR_CFGREQ_WE,  THCTL::SEG2::THC::TH_DC_S1CSR_CFGREQ_OFFSET, 4, 0 },
   { "VHF_BHF",   2, THCTL::SEG2::THC::TH_DC_S4CSR, THCTL::SEG2::THC::TH_DC_S4CSR_VHF_BHF_WE, THCTL::SEG2::THC::TH_DC_S4CSR_VHF_BHF_OFFSET, 1, 0 },
   { "VHS_BHS_N", 2, THCTL::SEG2::THC::TH_DC_S4CSR, THCTL::SEG2::THC::TH_DC_S4CSR_VHS_BHS_WE, THCTL::SEG2::THC::TH_DC_S4CSR_VHS_BHS_OFFSET, 1, 0 },
   { "VHS_VHF_N", 2, THCTL::SEG2::THC::TH_DC_S4CSR, THCTL::SEG2::THC::TH_DC_S4CSR_VHS_VHF_WE, THCTL::SEG2::THC::TH_DC_S4CSR_VHS_VHF_OFFSET, 1, 0 },

   // IHF_GND is always in the opposite state of IHF_BHF (when the FPGA state
   // machine is in a legal, settled configuration).  Diags cannot change one
   // without changing the other.  Therefore, to avoid confusion, the driver
   // deliberately does not provide a relay control for IHF_GND.  Diags must
   // open IHF_BHF to close IHF_GND, and vice-versa.
   // { "IHF_GND",   2, 0, 0, 0 },

   // The remaining switches in the list operate as ordinary relays /
   // switches; that is, a write to one of these changes only a single switch
   // state.
   { "O_MHF_GND", 2, THCTL::SEG2::THC::TH_DC_VMTR, THCTL::SEG2::THC::TH_DC_VMTR_O_MHF_GND_WE, THCTL::SEG2::THC::TH_DC_VMTR_O_MHF_GND_OFFSET, 1, 0 },

   { "R_BHF_200K",  2, THCTL::SEG2::THC::TH_DC_GLBL, THCTL::SEG2::THC::TH_DC_GLBL_R_BHF_200K_WE, THCTL::SEG2::THC::TH_DC_GLBL_R_BHF_200K_OFFSET, 1, 0 },
   { "R_BHF_20K",   2, THCTL::SEG2::THC::TH_DC_GLBL, THCTL::SEG2::THC::TH_DC_GLBL_R_BHF_20K_WE, THCTL::SEG2::THC::TH_DC_GLBL_R_BHF_20K_OFFSET, 1, 0 },
   { "R_BLS_BLF",   2, THCTL::SEG2::THC::TH_DC_GLBL, THCTL::SEG2::THC::TH_DC_GLBL_R_BLS_BLF_WE, THCTL::SEG2::THC::TH_DC_GLBL_R_BLS_BLF_OFFSET, 1, 0 },
   { "R_BHS_BHF",   2, THCTL::SEG2::THC::TH_DC_GLBL, THCTL::SEG2::THC::TH_DC_GLBL_R_BHS_BHF_WE, THCTL::SEG2::THC::TH_DC_GLBL_R_BHS_BHF_OFFSET, 1, 0 },
   { "O_BHF_BLF_N", 2, THCTL::SEG2::THC::TH_DC_GLBL, THCTL::SEG2::THC::TH_DC_GLBL_O_BHF_BLF_WE, THCTL::SEG2::THC::TH_DC_GLBL_O_BHF_BLF_OFFSET, 1, 0 },
   { "R_BHF_BLF",   2, THCTL::SEG2::THC::TH_DC_GLBL, THCTL::SEG2::THC::TH_DC_GLBL_R_BHF_BLF_WE, THCTL::SEG2::THC::TH_DC_GLBL_R_BHF_BLF_OFFSET, 1, 0 },
   { "R_BHG_GND",   2, THCTL::SEG2::THC::TH_DC_GLBL, THCTL::SEG2::THC::TH_DC_GLBL_R_BHG_GND_WE, THCTL::SEG2::THC::TH_DC_GLBL_R_BHG_GND_OFFSET, 1, 0 },
   { "R_BLS_GND",   2, THCTL::SEG2::THC::TH_DC_GLBL, THCTL::SEG2::THC::TH_DC_GLBL_R_BLS_GND_WE, THCTL::SEG2::THC::TH_DC_GLBL_R_BLS_GND_OFFSET, 1, 0 },
   { "R_BLF_GND",   2, THCTL::SEG2::THC::TH_DC_GLBL, THCTL::SEG2::THC::TH_DC_GLBL_R_BLF_GND_WE, THCTL::SEG2::THC::TH_DC_GLBL_R_BLF_GND_OFFSET, 1, 0 },

   { "O_BLS_DLF_N", 2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_OFFSET, 1, 0 },
   { "O_BHS_DHF_N", 2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHF_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHF_OFFSET, 1, 0 },
   { "R_BHG_DHG",   2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_OFFSET, 1, 0 },
   { "R_BHF_DHI",   2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHI_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHI_OFFSET, 1, 0 },
   { "O_BLF_DLF_N", 2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_O_BLF_DLF_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BLF_DLF_OFFSET, 1, 0 },
   { "O_BHF_DHF_N", 2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_O_BHF_DHF_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BHF_DHF_OFFSET, 1, 0 },
   { "R_BLF_DLF",   2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_OFFSET, 1, 0 },
   { "R_BHF_DHF",   2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHF_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHF_OFFSET, 1, 0 },
   { "O_BLS_DLS_N", 2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLS_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLS_OFFSET, 1, 0 },
   { "O_BHS_DHS_N", 2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHS_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHS_OFFSET, 1, 0 },

   { "R_BAB4_DAB4", 2, THCTL::SEG2::THC::TH_DC_ABUS, THCTL::SEG2::THC::TH_DC_ABUS_R_BAB4_DAB4_WE, THCTL::SEG2::THC::TH_DC_ABUS_R_BAB4_DAB4_OFFSET, 1, 0 },
   { "R_BAB3_DAB3", 2, THCTL::SEG2::THC::TH_DC_ABUS, THCTL::SEG2::THC::TH_DC_ABUS_R_BAB3_DAB3_WE, THCTL::SEG2::THC::TH_DC_ABUS_R_BAB3_DAB3_OFFSET, 1, 0 },
   { "R_BAB2_DAB2", 2, THCTL::SEG2::THC::TH_DC_ABUS, THCTL::SEG2::THC::TH_DC_ABUS_R_BAB2_DAB2_WE, THCTL::SEG2::THC::TH_DC_ABUS_R_BAB2_DAB2_OFFSET, 1, 0 },
   { "R_BAB1_DAB1", 2, THCTL::SEG2::THC::TH_DC_ABUS, THCTL::SEG2::THC::TH_DC_ABUS_R_BAB1_DAB1_WE, THCTL::SEG2::THC::TH_DC_ABUS_R_BAB1_DAB1_OFFSET, 1, 0 },
   { "R_BHS_BAB4",  2, THCTL::SEG2::THC::TH_DC_ABUS, THCTL::SEG2::THC::TH_DC_ABUS_R_BHS_BAB4_WE, THCTL::SEG2::THC::TH_DC_ABUS_R_BHS_BAB4_OFFSET, 1, 0 },
   { "R_BHF_BAB3",  2, THCTL::SEG2::THC::TH_DC_ABUS, THCTL::SEG2::THC::TH_DC_ABUS_R_BHF_BAB3_WE, THCTL::SEG2::THC::TH_DC_ABUS_R_BHF_BAB3_OFFSET, 1, 0 },
   { "R_BLS_BAB2",  2, THCTL::SEG2::THC::TH_DC_ABUS, THCTL::SEG2::THC::TH_DC_ABUS_R_BLS_BAB2_WE, THCTL::SEG2::THC::TH_DC_ABUS_R_BLS_BAB2_OFFSET, 1, 0 },
   { "R_BHS_BAB2",  2, THCTL::SEG2::THC::TH_DC_ABUS, THCTL::SEG2::THC::TH_DC_ABUS_R_BHS_BAB2_WE, THCTL::SEG2::THC::TH_DC_ABUS_R_BHS_BAB2_OFFSET, 1, 0 },
   { "R_BHF_BAB1",  2, THCTL::SEG2::THC::TH_DC_ABUS, THCTL::SEG2::THC::TH_DC_ABUS_R_BHF_BAB1_WE, THCTL::SEG2::THC::TH_DC_ABUS_R_BHF_BAB1_OFFSET, 1, 0 },
   { "R_BLF_BAB1",  2, THCTL::SEG2::THC::TH_DC_ABUS, THCTL::SEG2::THC::TH_DC_ABUS_R_BLF_BAB1_WE, THCTL::SEG2::THC::TH_DC_ABUS_R_BLF_BAB1_OFFSET, 1, 0 },

   { "R_VLF_GND",   2, THCTL::SEG2::THC::TH_DC_VSRC, THCTL::SEG2::THC::TH_DC_VSRC_R_VLF_GND_WE, THCTL::SEG2::THC::TH_DC_VSRC_R_VLF_GND_OFFSET, 1, 0 },
   { "O_VLS_VLF_N", 2, THCTL::SEG2::THC::TH_DC_VSRC, THCTL::SEG2::THC::TH_DC_VSRC_O_VLS_VLF_WE, THCTL::SEG2::THC::TH_DC_VSRC_O_VLS_VLF_OFFSET, 1, 0 },
   { "R_VLF_BLF",   2, THCTL::SEG2::THC::TH_DC_VSRC, THCTL::SEG2::THC::TH_DC_VSRC_R_VLF_BLF_WE, THCTL::SEG2::THC::TH_DC_VSRC_R_VLF_BLF_OFFSET, 1, 0 },
   { "O_VLS_BLS_N", 2, THCTL::SEG2::THC::TH_DC_VSRC, THCTL::SEG2::THC::TH_DC_VSRC_O_VLS_BLS_WE, THCTL::SEG2::THC::TH_DC_VSRC_O_VLS_BLS_OFFSET, 1, 0 },

   { "O_IHG_BHG_N", 2, THCTL::SEG2::THC::TH_DC_ISRC, THCTL::SEG2::THC::TH_DC_ISRC_O_IHG_BHG_WE, THCTL::SEG2::THC::TH_DC_ISRC_O_IHG_BHG_OFFSET, 1, 0 },

   { "S_RES_VMTR_N", 2, THCTL::SEG2::THC::TH_DC_REFR, THCTL::SEG2::THC::TH_DC_REFR_S_RES_VMTR_WE, THCTL::SEG2::THC::TH_DC_REFR_S_RES_VMTR_OFFSET, 1, 0 },
   { "O_RHG_BHG_N",  2, THCTL::SEG2::THC::TH_DC_REFR, THCTL::SEG2::THC::TH_DC_REFR_O_RHG_BHG_WE, THCTL::SEG2::THC::TH_DC_REFR_O_RHG_BHG_OFFSET, 1, 0 },
   { "R_RLF_BLF",    2, THCTL::SEG2::THC::TH_DC_REFR, THCTL::SEG2::THC::TH_DC_REFR_R_RLF_BLF_WE, THCTL::SEG2::THC::TH_DC_REFR_R_RLF_BLF_OFFSET, 1, 0 },
   { "R_RHF_BHF",    2, THCTL::SEG2::THC::TH_DC_REFR, THCTL::SEG2::THC::TH_DC_REFR_R_RHF_BHF_WE, THCTL::SEG2::THC::TH_DC_REFR_R_RHF_BHF_OFFSET, 1, 0 },
   { "O_RLS_BLS_N",  2, THCTL::SEG2::THC::TH_DC_REFR, THCTL::SEG2::THC::TH_DC_REFR_O_RLS_BLS_WE, THCTL::SEG2::THC::TH_DC_REFR_O_RLS_BLS_OFFSET, 1, 0 },
   { "O_RHS_BHS_N",  2, THCTL::SEG2::THC::TH_DC_REFR, THCTL::SEG2::THC::TH_DC_REFR_O_RHS_BHS_WE, THCTL::SEG2::THC::TH_DC_REFR_O_RHS_BHS_OFFSET, 1, 0 },

   { "O_MHF_BHG_N", 2, THCTL::SEG2::THC::TH_DC_VMTR, THCTL::SEG2::THC::TH_DC_VMTR_O_MHF_BHG_WE, THCTL::SEG2::THC::TH_DC_VMTR_O_MHF_BHG_OFFSET, 1, 0 },
   { "O_MLF_GND_N", 2, THCTL::SEG2::THC::TH_DC_VMTR, THCTL::SEG2::THC::TH_DC_VMTR_O_MLF_GND_WE, THCTL::SEG2::THC::TH_DC_VMTR_O_MLF_GND_OFFSET, 1, 0 },
   { "O_MHF_GND_N", 2, THCTL::SEG2::THC::TH_DC_VMTR, THCTL::SEG2::THC::TH_DC_VMTR_O_MHF_GND_WE, THCTL::SEG2::THC::TH_DC_VMTR_O_MHF_GND_OFFSET, 1, 0 },
   { "O_MLF_BLF_N", 2, THCTL::SEG2::THC::TH_DC_VMTR, THCTL::SEG2::THC::TH_DC_VMTR_O_MLF_BLF_WE, THCTL::SEG2::THC::TH_DC_VMTR_O_MLF_BLF_OFFSET, 1, 0 },
   { "O_MHF_BHF_N", 2, THCTL::SEG2::THC::TH_DC_VMTR, THCTL::SEG2::THC::TH_DC_VMTR_O_MHF_BHF_WE, THCTL::SEG2::THC::TH_DC_VMTR_O_MHF_BHF_OFFSET, 1, 0 },

   //Begin SDU relays
   { "O_LHG_GND", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_O_LHG_GND_WE, SDU::SEG1::SDU::DC_CAL_CSR_O_LHG_GND_OFFSET, 1, 0 },
   { "O_LHS_LLS", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_O_LHS_LLS_WE, SDU::SEG1::SDU::DC_CAL_CSR_O_LHS_LLS_OFFSET, 1, 0 },
   { "O_LHF_LLF", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_O_LHF_LLF_WE, SDU::SEG1::SDU::DC_CAL_CSR_O_LHF_LLF_OFFSET, 1, 0 },

   { "R_SHG_LHG", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_SHG_LHG_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_SHG_LHG_OFFSET, 1, 0 },
   { "R_SLS_LLS", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_SLS_LLS_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_SLS_LLS_OFFSET, 1, 0 },
   { "R_SHS_LHS", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_SHS_LHS_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_SHS_LHS_OFFSET, 1, 0 },
   { "R_SLF_LLF", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_SLF_LLF_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_SLF_LLF_OFFSET, 1, 0 },
   { "R_SHF_LHF", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_SHF_LHF_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_SHF_LHF_OFFSET, 1, 0 },
   { "R_BHG_SHG", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_BHG_SHG_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_BHG_SHG_OFFSET, 1, 0 },
   { "R_BLS_SLS", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_BLS_SLS_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_BLS_SLS_OFFSET, 1, 0 },
   { "R_BHS_SHS", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_BHS_SHS_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_BHS_SHS_OFFSET, 1, 0 },
   { "R_BLF_SLF", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_BLF_SLF_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_BLF_SLF_OFFSET, 1, 0 },
   { "R_BHF_SHF", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_BHF_SHF_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_BHF_SHF_OFFSET, 1, 0 },

   { "O_SAB2_SAB4", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_O_SAB2_SAB4_WE, SDU::SEG1::SDU::ABUS_CSR_O_SAB2_SAB4_OFFSET, 1, 0 },
   { "O_SAB1_SAB3", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_O_SAB1_SAB3_WE, SDU::SEG1::SDU::ABUS_CSR_O_SAB1_SAB3_OFFSET, 1, 0 },

   { "R_BAB4_SAB4", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_R_BAB4_SAB4_WE, SDU::SEG1::SDU::ABUS_CSR_R_BAB4_SAB4_OFFSET, 1, 0 },
   { "R_BAB3_SAB3", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_R_BAB3_SAB3_WE, SDU::SEG1::SDU::ABUS_CSR_R_BAB3_SAB3_OFFSET, 1, 0 },
   { "R_BAB2_SAB2", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_R_BAB2_SAB2_WE, SDU::SEG1::SDU::ABUS_CSR_R_BAB2_SAB2_OFFSET, 1, 0 },
   { "R_BAB1_SAB1", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_R_BAB1_SAB1_WE, SDU::SEG1::SDU::ABUS_CSR_R_BAB1_SAB1_OFFSET, 1, 0 },
};

using namespace LTXC::PHX_VTAP::SEG2::VTREF;
using namespace LTXC::PHX_VTAP::SEG2::VTMC;

const relayInfoType relayInfoArrayVTap[] = {
   // The first group represents "sequenced configurations" of relays and
   // switches.  Changing a configuration actually results in multiple switch
   // state changes in hardware.  See the THC firmware spec for details.

   // For IHF_BHF, to understand why '4' is closed and '0' is open, you need
   // to refer to figure 7 (DCCAL SEQ1 State Flow) in the THC FPGA spec.
   { "IHF_BHF",   2, TH_DC_S1CSR, TH_DC_S1CSR_CFGREQ_WE,  TH_DC_S1CSR_CFGREQ_OFFSET, 4, 0 },
   { "VHF_BHF",   2, TH_DC_S4CSR, TH_DC_S4CSR_VHF_BHF_WE, TH_DC_S4CSR_VHF_BHF_OFFSET, 1, 0 },
   { "VHS_BHS_N", 2, TH_DC_S4CSR, TH_DC_S4CSR_VHS_BHS_WE, TH_DC_S4CSR_VHS_BHS_OFFSET, 1, 0 },
   { "VHS_VHF_N", 2, TH_DC_S4CSR, TH_DC_S4CSR_VHS_VHF_WE, TH_DC_S4CSR_VHS_VHF_OFFSET, 1, 0 },

   // IHF_GND is always in the opposite state of IHF_BHF (when the FPGA state
   // machine is in a legal, settled configuration).  Diags cannot change one
   // without changing the other.  Therefore, to avoid confusion, the driver
   // deliberately does not provide a relay control for IHF_GND.  Diags must
   // open IHF_BHF to close IHF_GND, and vice-versa.
   // { "IHF_GND",   2, 0, 0, 0 },

   // The remaining switches in the list operate as ordinary relays /
   // switches; that is, a write to one of these changes only a single switch
   // state.
   { "O_MHF_GND", 2, TH_DC_VMTR, TH_DC_VMTR_O_MHF_GND_WE, TH_DC_VMTR_O_MHF_GND_OFFSET, 1, 0 },

   { "R_BHF_200K",  2, TH_DC_GLBL, TH_DC_GLBL_R_BHF_200K_WE, TH_DC_GLBL_R_BHF_200K_OFFSET, 1, 0 },
   { "R_BHF_20K",   2, TH_DC_GLBL, TH_DC_GLBL_R_BHF_20K_WE, TH_DC_GLBL_R_BHF_20K_OFFSET, 1, 0 },
   { "R_BLS_BLF",   2, TH_DC_GLBL, TH_DC_GLBL_R_BLS_BLF_WE, TH_DC_GLBL_R_BLS_BLF_OFFSET, 1, 0 },
   { "R_BHS_BHF",   2, TH_DC_GLBL, TH_DC_GLBL_R_BHS_BHF_WE, TH_DC_GLBL_R_BHS_BHF_OFFSET, 1, 0 },
   { "O_BHF_BLF_N", 2, TH_DC_GLBL, TH_DC_GLBL_O_BHF_BLF_WE, TH_DC_GLBL_O_BHF_BLF_OFFSET, 1, 0 },
   { "R_BHF_BLF",   2, TH_DC_GLBL, TH_DC_GLBL_R_BHF_BLF_WE, TH_DC_GLBL_R_BHF_BLF_OFFSET, 1, 0 },
   { "R_BHG_GND",   2, TH_DC_GLBL, TH_DC_GLBL_R_BHG_GND_WE, TH_DC_GLBL_R_BHG_GND_OFFSET, 1, 0 },
   { "R_BLS_GND",   2, TH_DC_GLBL, TH_DC_GLBL_R_BLS_GND_WE, TH_DC_GLBL_R_BLS_GND_OFFSET, 1, 0 },
   { "R_BLF_GND",   2, TH_DC_GLBL, TH_DC_GLBL_R_BLF_GND_WE, TH_DC_GLBL_R_BLF_GND_OFFSET, 1, 0 },

   { "O_BLS_DLF_N", 2, TH_DC_DMM, TH_DC_DMM_O_BLS_DLF_WE, TH_DC_DMM_O_BLS_DLF_OFFSET, 1, 0 },
   { "O_BHS_DHF_N", 2, TH_DC_DMM, TH_DC_DMM_O_BHS_DHF_WE, TH_DC_DMM_O_BHS_DHF_OFFSET, 1, 0 },
   { "R_BHG_DHG",   2, TH_DC_DMM, TH_DC_DMM_R_BHG_DHG_WE, TH_DC_DMM_R_BHG_DHG_OFFSET, 1, 0 },
   { "R_BHF_DHI",   2, TH_DC_DMM, TH_DC_DMM_R_BHF_DHI_WE, TH_DC_DMM_R_BHF_DHI_OFFSET, 1, 0 },
   { "O_BLF_DLF_N", 2, TH_DC_DMM, TH_DC_DMM_O_BLF_DLF_WE, TH_DC_DMM_O_BLF_DLF_OFFSET, 1, 0 },
   { "O_BHF_DHF_N", 2, TH_DC_DMM, TH_DC_DMM_O_BHF_DHF_WE, TH_DC_DMM_O_BHF_DHF_OFFSET, 1, 0 },
   { "R_BLF_DLF",   2, TH_DC_DMM, TH_DC_DMM_R_BLF_DLF_WE, TH_DC_DMM_R_BLF_DLF_OFFSET, 1, 0 },
   { "R_BHF_DHF",   2, TH_DC_DMM, TH_DC_DMM_R_BHF_DHF_WE, TH_DC_DMM_R_BHF_DHF_OFFSET, 1, 0 },
   { "O_BLS_DLS_N", 2, TH_DC_DMM, TH_DC_DMM_O_BLS_DLS_WE, TH_DC_DMM_O_BLS_DLS_OFFSET, 1, 0 },
   { "O_BHS_DHS_N", 2, TH_DC_DMM, TH_DC_DMM_O_BHS_DHS_WE, TH_DC_DMM_O_BHS_DHS_OFFSET, 1, 0 },
   { "R_VLF_GND",   2, TH_DC_VSRC, TH_DC_VSRC_R_VLF_GND_WE, TH_DC_VSRC_R_VLF_GND_OFFSET, 1, 0 },
   { "O_VLS_VLF_N", 2, TH_DC_VSRC, TH_DC_VSRC_O_VLS_VLF_WE, TH_DC_VSRC_O_VLS_VLF_OFFSET, 1, 0 },
   { "R_VLF_BLF",   2, TH_DC_VSRC, TH_DC_VSRC_R_VLF_BLF_WE, TH_DC_VSRC_R_VLF_BLF_OFFSET, 1, 0 },
   { "O_VLS_BLS_N", 2, TH_DC_VSRC, TH_DC_VSRC_O_VLS_BLS_WE, TH_DC_VSRC_O_VLS_BLS_OFFSET, 1, 0 },

   { "O_IHG_BHG_N", 2, TH_DC_ISRC, TH_DC_ISRC_O_IHG_BHG_WE, TH_DC_ISRC_O_IHG_BHG_OFFSET, 1, 0 },

   { "S_RES_VMTR_N", 2, TH_DC_REFR, TH_DC_REFR_S_RES_VMTR_WE, TH_DC_REFR_S_RES_VMTR_OFFSET, 1, 0 },
   { "O_RHG_BHG_N",  2, TH_DC_REFR, TH_DC_REFR_O_RHG_BHG_WE, TH_DC_REFR_O_RHG_BHG_OFFSET, 1, 0 },
   { "R_RLF_BLF",    2, TH_DC_REFR, TH_DC_REFR_R_RLF_BLF_WE, TH_DC_REFR_R_RLF_BLF_OFFSET, 1, 0 },
   { "R_RHF_BHF",    2, TH_DC_REFR, TH_DC_REFR_R_RHF_BHF_WE, TH_DC_REFR_R_RHF_BHF_OFFSET, 1, 0 },
   { "O_RLS_BLS_N",  2, TH_DC_REFR, TH_DC_REFR_O_RLS_BLS_WE, TH_DC_REFR_O_RLS_BLS_OFFSET, 1, 0 },
   { "O_RHS_BHS_N",  2, TH_DC_REFR, TH_DC_REFR_O_RHS_BHS_WE, TH_DC_REFR_O_RHS_BHS_OFFSET, 1, 0 },

   { "O_MHF_BHG_N", 2, TH_DC_VMTR, TH_DC_VMTR_O_MHF_BHG_WE, TH_DC_VMTR_O_MHF_BHG_OFFSET, 1, 0 },
   { "O_MLF_GND_N", 2, TH_DC_VMTR, TH_DC_VMTR_O_MLF_GND_WE, TH_DC_VMTR_O_MLF_GND_OFFSET, 1, 0 },
   { "O_MHF_GND_N", 2, TH_DC_VMTR, TH_DC_VMTR_O_MHF_GND_WE, TH_DC_VMTR_O_MHF_GND_OFFSET, 1, 0 },
   { "O_MLF_BLF_N", 2, TH_DC_VMTR, TH_DC_VMTR_O_MLF_BLF_WE, TH_DC_VMTR_O_MLF_BLF_OFFSET, 1, 0 },
   { "O_MHF_BHF_N", 2, TH_DC_VMTR, TH_DC_VMTR_O_MHF_BHF_WE, TH_DC_VMTR_O_MHF_BHF_OFFSET, 1, 0 },

   //Begin SDU reg that moved into VTHCTL relays. The following relays exists in the VTHCTL board
   { "O_LHG_GND_VT", 2, DC_CAL_CSR, DC_CAL_CSR_O_LHG_GND_WE, DC_CAL_CSR_O_LHG_GND_OFFSET, 1, 0 },
   { "O_LHS_LLS_VT", 2, DC_CAL_CSR, DC_CAL_CSR_O_LHS_LLS_WE, DC_CAL_CSR_O_LHS_LLS_OFFSET, 1, 0 },
   { "O_LHF_LLF_VT", 2, DC_CAL_CSR, DC_CAL_CSR_O_LHF_LLF_WE, DC_CAL_CSR_O_LHF_LLF_OFFSET, 1, 0 },
   { "R_SHG_LHG_VT", 2, DC_CAL_CSR, DC_CAL_CSR_R_SHG_LHG_WE, DC_CAL_CSR_R_SHG_LHG_OFFSET, 1, 0 },
   { "R_SLS_LLS_VT", 2, DC_CAL_CSR, DC_CAL_CSR_R_SLS_LLS_WE, DC_CAL_CSR_R_SLS_LLS_OFFSET, 1, 0 },
   { "R_SHS_LHS_VT", 2, DC_CAL_CSR, DC_CAL_CSR_R_SHS_LHS_WE, DC_CAL_CSR_R_SHS_LHS_OFFSET, 1, 0 },
   { "R_SLF_LLF_VT", 2, DC_CAL_CSR, DC_CAL_CSR_R_SLF_LLF_WE, DC_CAL_CSR_R_SLF_LLF_OFFSET, 1, 0 },
   { "R_SHF_LHF_VT", 2, DC_CAL_CSR, DC_CAL_CSR_R_SHF_LHF_WE, DC_CAL_CSR_R_SHF_LHF_OFFSET, 1, 0 },

   //Begin SDU relays
   { "O_LHG_GND", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_O_LHG_GND_WE, SDU::SEG1::SDU::DC_CAL_CSR_O_LHG_GND_OFFSET, 1, 0 },
   { "O_LHS_LLS", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_O_LHS_LLS_WE, SDU::SEG1::SDU::DC_CAL_CSR_O_LHS_LLS_OFFSET, 1, 0 },
   { "O_LHF_LLF", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_O_LHF_LLF_WE, SDU::SEG1::SDU::DC_CAL_CSR_O_LHF_LLF_OFFSET, 1, 0 },

   { "R_SHG_LHG", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_SHG_LHG_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_SHG_LHG_OFFSET, 1, 0 },
   { "R_SLS_LLS", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_SLS_LLS_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_SLS_LLS_OFFSET, 1, 0 },
   { "R_SHS_LHS", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_SHS_LHS_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_SHS_LHS_OFFSET, 1, 0 },
   { "R_SLF_LLF", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_SLF_LLF_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_SLF_LLF_OFFSET, 1, 0 },
   { "R_SHF_LHF", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_SHF_LHF_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_SHF_LHF_OFFSET, 1, 0 },
   { "R_BHG_SHG", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_BHG_SHG_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_BHG_SHG_OFFSET, 1, 0 },
   { "R_BLS_SLS", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_BLS_SLS_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_BLS_SLS_OFFSET, 1, 0 },
   { "R_BHS_SHS", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_BHS_SHS_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_BHS_SHS_OFFSET, 1, 0 },
   { "R_BLF_SLF", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_BLF_SLF_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_BLF_SLF_OFFSET, 1, 0 },
   { "R_BHF_SHF", 1, SDU::SEG1::SDU::DC_CAL_CSR, SDU::SEG1::SDU::DC_CAL_CSR_R_BHF_SHF_WE, SDU::SEG1::SDU::DC_CAL_CSR_R_BHF_SHF_OFFSET, 1, 0 },

   { "O_SAB2_SAB4", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_O_SAB2_SAB4_WE, SDU::SEG1::SDU::ABUS_CSR_O_SAB2_SAB4_OFFSET, 1, 0 },
   { "O_SAB1_SAB3", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_O_SAB1_SAB3_WE, SDU::SEG1::SDU::ABUS_CSR_O_SAB1_SAB3_OFFSET, 1, 0 },

   { "R_BAB4_SAB4", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_R_BAB4_SAB4_WE, SDU::SEG1::SDU::ABUS_CSR_R_BAB4_SAB4_OFFSET, 1, 0 },
   { "R_BAB3_SAB3", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_R_BAB3_SAB3_WE, SDU::SEG1::SDU::ABUS_CSR_R_BAB3_SAB3_OFFSET, 1, 0 },
   { "R_BAB2_SAB2", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_R_BAB2_SAB2_WE, SDU::SEG1::SDU::ABUS_CSR_R_BAB2_SAB2_OFFSET, 1, 0 },
   { "R_BAB1_SAB1", 1, SDU::SEG1::SDU::ABUS_CSR, SDU::SEG1::SDU::ABUS_CSR_R_BAB1_SAB1_WE, SDU::SEG1::SDU::ABUS_CSR_R_BAB1_SAB1_OFFSET, 1, 0 },
};

static relayInfoMap_t relayInfoMap;
static bool relayInfoMapIsLoaded = false;

// An STL Map is used to contain the elements of the static relayInfoArray.
// This enables efficient lookup of relay info (e.g. address) using the relay
// name as the key.
static void loadRelayInfoMap(bool isVtap)
{
  unsigned int relayInfoArraySize = sizeof(relayInfoArray) / sizeof(relayInfoArray[0]);

  if (isVtap){
    relayInfoArraySize = sizeof(relayInfoArrayVTap) / sizeof(relayInfoArrayVTap[0]);
    for (unsigned int i=0; i < relayInfoArraySize; i++) {
      std::pair<std::string, relayInfoType> p1 =
        std::make_pair(relayInfoArrayVTap[i].relayName, relayInfoArrayVTap[i]);
      relayInfoMap.insert(p1);
   }
  }
  else{
   for (unsigned int i=0; i < relayInfoArraySize; i++) {
      std::pair<std::string, relayInfoType> p1 =
         std::make_pair(relayInfoArray[i].relayName, relayInfoArray[i]);
      relayInfoMap.insert(p1);
   }
  }// else

   relayInfoMapIsLoaded = true;
}

} //namespace

void SYSTEM_PR_DCV_RELAY_CTRL_PHX::Write(UTL_GENERIC_STRUCT const &Value)
{
	SYSTEM_DCV_RELAY_STRUCT const &value = static_cast<SYSTEM_DCV_RELAY_STRUCT const &> (Value);
   unsigned int data = 0;

   // Only need to load the map once per driver load.
   if (! relayInfoMapIsLoaded) {
      loadRelayInfoMap(false);
   }

   relayInfoType relayInfo = { "", 0, 0, 0, 0, 0, 0 };
   //  Convert relay name to register address and bit-field location.
   if (relayInfoMap.find(value.getName()) == relayInfoMap.end()) {
      char buff[255];
      snprintf(buff, sizeof(buff), "%s", value.getName().c_str());
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown relay/switch requested.", NO_SITES, StringS(buff), __FILE__, __LINE__);
      return;
   }
   else {
      relayInfo = relayInfoMap.find(value.getName())->second;
   }

   unsigned int              segment        = relayInfo.segment;
   LTXC::XDB::REG_ADDR_TYPE  regAddr        = relayInfo.regAddr;
   LTXC::XDB::REG_MASK_TYPE  writeEnable    = relayInfo.writeEnable;
   unsigned int              relayBitOffset = relayInfo.relayBitOffset;
   unsigned int              closeValue     = relayInfo.closeValue;
   unsigned int              openValue      = relayInfo.openValue;

   //  Write 1 or 0 for "on" or "off" into bit field, and shift left into the
   //  appropriate position for that relay.
   unsigned int on_off = value.getState() ? closeValue : openValue;
   data = on_off << (relayBitOffset);

   //  Set the corresponding write-enable bit.
   data |= writeEnable;
   //  Write to register in the specified slot.

#if defined(DEBUG_PRINT)
   std::cout << "Write relay reg" << hex << "0x" << regAddr
             << " slot " << value.getSlot() << " seg " << segment 
             << " data " << hex << "0x" << data << std::endl;
#endif
   PhxWriteReg(regAddr, value.getSlot(), segment, data);

   // Post a relayWait condition into the HWContext. (SPR155102)
   // THCTL Relays switching time range is 0.03 - 0.5 ms;
   // Recommended adding additional 2 msec wait to insure discharge
   // so total delay is 2.5 ms
   Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
   Core::Register &reg(hwc.getRegister());
   hwc.usDelay() |= reg.getTag(2500).get();		// Use a 2.5 ms delay

}

void SYSTEM_PR_DCV_RELAY_CTRL_PHX_VTAP::Write(UTL_GENERIC_STRUCT const &Value) // for Vtap
{
	SYSTEM_DCV_RELAY_STRUCT const &value = static_cast<SYSTEM_DCV_RELAY_STRUCT const &> (Value);
   unsigned int data = 0;

   // Only need to load the map once per driver load.
   if (! relayInfoMapIsLoaded) {
     loadRelayInfoMap(true); // Vtap
   }

   relayInfoType relayInfo = { "", 0, 0, 0, 0, 0, 0 };
   //  Convert relay name to register address and bit-field location.
   if (relayInfoMap.find(value.getName()) == relayInfoMap.end()) {
      char buff[255];
      snprintf(buff, sizeof(buff), "%s", value.getName().c_str());
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown relay/switch requested.", NO_SITES, StringS(buff), __FILE__, __LINE__);
      return;
   }
   else {
      relayInfo = relayInfoMap.find(value.getName())->second;
   }

   unsigned int              segment        = relayInfo.segment;
   LTXC::XDB::REG_ADDR_TYPE  regAddr        = relayInfo.regAddr;
   LTXC::XDB::REG_MASK_TYPE  writeEnable    = relayInfo.writeEnable;
   unsigned int              relayBitOffset = relayInfo.relayBitOffset;
   unsigned int              closeValue     = relayInfo.closeValue;
   unsigned int              openValue      = relayInfo.openValue;

   //  Write 1 or 0 for "on" or "off" into bit field, and shift left into the
   //  appropriate position for that relay.
   unsigned int on_off = value.getState() ? closeValue : openValue;
   data = on_off << (relayBitOffset);

   //  Set the corresponding write-enable bit.
   data |= writeEnable;
   //  Write to register in the specified slot.

#if defined(DEBUG_PRINT)
   std::cout << "Write relay reg" << hex << "0x" << regAddr
             << " slot " << value.getSlot() << " seg " << segment 
             << " data " << hex << "0x" << data << std::endl;
#endif

   int slot (value.getSlot());
     
   PhxWriteReg(regAddr, slot, segment, data);

   // Post a relayWait condition into the HWContext. (SPR155102)
   // THCBP Relays switching time range is 0.03 - 0.5 ms;
   // Recommended adding additional 2 msec wait to insure discharge
   // so total delay is 2.5 ms
   Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
   Core::Register &reg(hwc.getRegister());
   hwc.usDelay() |= reg.getTag(2500).get();		// Use a 2.5 ms delay

}




