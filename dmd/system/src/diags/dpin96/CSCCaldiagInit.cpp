/**********************************************************************
 *  Module:     caldiag_init.cpp
 *  Purpose:    This file contains the initialization procedure
 *              for both OMNIs on all DPIN96 boards found in a 
 *              Diamond tester. This is intended to be used for 
 *              calibration and diagnostics which is for OMNI. 
 *
 **********************************************************************/

#include "CDiagController.h"
#include <vector>
#include "CSCCaldiagInit.h"
#include "testerbus/manager/TesterBusIf.h"
#include "UtilImpl.h"
#include <string>

using namespace LTXC;

CSC::Diag::teDiagResult 
CSCCaldiagInit::init_one_board(unsigned int slot,
   Core::InstrumentInfo const * instInfo)
{
   BOOL dsim_flag = FALSE;
   RtTgOutMxSrc tg_out_mux_src[1]={RT_TG_OUT_MX_IN_A};

   CSCKalosRT  *pRT = new CSCKalosRT(slot);
   pRT->setInstrumentInfo(instInfo);

   dsim_flag = Core::TesterBusIf().isSimMode();

#if 0
   //std::cout << std::endl << "Running CaldiagInit for DPIN96 (slot:" << slot << ")" << std::endl;
   std::cout << std::endl << "Running CaldiagInit for DPIN96 (slot:" << slot << ")" << std::endl;
#endif

   if (!dsim_flag) {
      // Board reset.
      pRT->w_K2write(BI, R_BI_RST, 0x1);
      for (int i = 0; i < 10; i++)  {
         pRT->w_K2read(BI, R_BI_SCOP_MUX_A);
      }
   }

   pRT->w_K2write(IC0, R_IC_RST, 1);
   CSCUtilImpl::DMD_wait(10.0E-06);   // 10 usec
   pRT->w_K2write(IC0, R_IC_RST, 0);
   CSCUtilImpl::DMD_wait(10.0E-06);   // 10 usec
   pRT->w_K2write(IC0, R_IC_SF_BRD_LOOP_EN, 1);	//loop back inside BPM          

   pRT->w_rt_vp_init(0);
   //pRT->w_rt_vp_init(board_offset);
   //board_offset++;

   pRT->w_rt_tg_init();

   pRT->w_rt_pg_init();

   // Set up OMNI port D to take fail capture data from edge A.
   pRT->w_rt_tg_set_tg_out_mx(OMNI, RT_TG_OUT_MX_D, tg_out_mux_src);

   if (!dsim_flag) {

      /*
       * For BI_TRG_ADD,
       * Bit 31 of BI_TRG_ADD is enabled if there are more instrunctions following the current one.
       * Bit 30 of BI_TRG_ADD is enabled.
       * Bit 27 to 29 of BI_TRG_ADD is 0 since the chip type of OM_PG_STRT is OMNI.
       * Bit 22 to 23 are both 1's since we want to trigger OM_PG_STRT on both OMNIs of the DPIN96 board.
       * 
       * For both BI_TRG_ADD and BI_TRG_DAT,
       * Address bit 7 to 9 select the trigger. 
       * Address bit 2 to 6 select one out of the 32 possible instructions.
       */
      /* trigger 0 is for pg start */
      pRT->w_K2writeOffset(BI, R_BI_TRG_ADD, 0 << (7 - DB_TO_PCI_ADDR),
			   (A_OM_PG_STRT >> DB_TO_PCI_ADDR) | (1 << 30) | (0
									   <<
									   27)
			   | (3 << 22));
      pRT->w_K2writeOffset(BI, R_BI_TRG_DAT, 0 << (7 - DB_TO_PCI_ADDR), 0x1);

      /* trigger 1 is for period oscillator */
      pRT->w_K2writeOffset(BI, R_BI_TRG_ADD, 1 << (7 - DB_TO_PCI_ADDR),
			   (A_TG_STRT_PER >> DB_TO_PCI_ADDR) | (1 << 30) | (0
									    <<
									    27)
			   | (3 << 22));
      pRT->w_K2writeOffset(BI, R_BI_TRG_DAT, 1 << (7 - DB_TO_PCI_ADDR), 0x1);

      /* trigger 2 is for OMNI and IC pg reset */
      /* instruction 0 */
      pRT->w_K2writeOffset(BI, R_BI_TRG_ADD, 2 << (7 - DB_TO_PCI_ADDR),
			   (A_OM_RST >> DB_TO_PCI_ADDR) | (3 << 30) | (7 <<
								       27) |
			   (3 << 22));
      pRT->w_K2writeOffset(BI, R_BI_TRG_DAT, 2 << (7 - DB_TO_PCI_ADDR), 0x4);
      /* instruction 1 */
      pRT->w_K2writeOffset(BI, R_BI_TRG_ADD, (2 << (7 - DB_TO_PCI_ADDR)) | 1,
			   (A_OM_RST >> DB_TO_PCI_ADDR) | (1 << 30) | (7 <<
								       27) |
			   (3 << 22));
      pRT->w_K2writeOffset(BI, R_BI_TRG_DAT, (2 << (7 - DB_TO_PCI_ADDR)) | 1,
			   0x0);

   }

   pRT->w_rt_mc_reset(MCFPGA);

   {
      // Leave the driver enabled, and drive 0V using VTT as the reference,
      // for ESD protection purposes.
      pRT->w_K2write(IC0, R_IC_CH_REG, dpin96::SIG_SysAll);

      // 1.  Set Driver mode to 1 (3-level driver with no HiZ).
      pRT->w_K2write(IC0, R_PE_DRV_CNTL, PATE_DR_MODE_0_1);
      // 2.  Select CPU control of driver enable / disable.
      pRT->w_K2write(IC0, R_PE_DRV_CNTL, PATE_SEL_RT_EN_1_CPU_MODE);
      // 3.  Set CPU control value to "enable".
      pRT->w_K2write(IC0, R_PE_CPU_FORCE, PATE_CPU_EN_0_ENABLE);
      // 0x2000 = 0V on the VR1 range.  -1.0 <= V <= +8.0 
      pRT->w_K2write(IC0, R_PE_LVL_VTT, 0x2000);

      pRT->w_K2write(IC0, R_IC_CH_REG, dpin96::IC_VPM_SYS_NULL);
   }

#if 0
   // Harmful for VMC memory controller.
   pRT->w_rt_mc_set_rld_cnt(MCFPGA, 0);

   pRT->w_rt_mc_set_dma_dpth(MCFPGA, S_SRAM);

   pRT->w_rt_mc_dram_init(MCFPGA);
#endif

   delete pRT;

   return(CSC::Diag::keCalDiagPass);
}


// This flavor of init_one_board does not require a InstrumentInfo 
// pointer as input.  It obtains the pointer, and calls the actual
// init function.
CSC::Diag::teDiagResult 
CSCCaldiagInit::init_one_board(unsigned int slot)
{
   CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
   CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
   for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
      if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96) {
         if (slot == itr->second.get_m_slot()) {
            return this->init_one_board(slot, itr->second.get_m_instInfoPtr());
         }
      }
   }
   return(CSC::Diag::keCalDiagFail);
}
