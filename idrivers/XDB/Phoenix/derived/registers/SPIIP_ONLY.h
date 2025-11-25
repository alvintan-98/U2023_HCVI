#if !defined(_SPIIP_ONLY_H_)
#define _SPIIP_ONLY_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace SPIIP_ONLY {
    namespace SPIBUS {
      namespace SMTX { 
     // Begin Module SpiIP
        // Definitions for SpiIP::STATUS
        constexpr  XDB::REG_ADDR_TYPE STATUS = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_ERROR = 0x4000;
        constexpr   int STATUS_ERROR_OFFSET = 14;
        constexpr   int STATUS_ERROR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_BUSY = 0x2000;
        constexpr   int STATUS_BUSY_OFFSET = 13;
        constexpr   int STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DELAY = 0x1000;
        constexpr   int STATUS_DELAY_OFFSET = 12;
        constexpr   int STATUS_DELAY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_F_ERR = 0x800;
        constexpr   int STATUS_F_ERR_OFFSET = 11;
        constexpr   int STATUS_F_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_F_OVF = 0x400;
        constexpr   int STATUS_F_OVF_OFFSET = 10;
        constexpr   int STATUS_F_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_F_50 = 0x200;
        constexpr   int STATUS_F_50_OFFSET = 9;
        constexpr   int STATUS_F_50_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_F_25 = 0x100;
        constexpr   int STATUS_F_25_OFFSET = 8;
        constexpr   int STATUS_F_25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_UNDEFINED = 0xff;
        constexpr   int STATUS_UNDEFINED_OFFSET = 0;
        constexpr   int STATUS_UNDEFINED_RESET = 0x0;
        // Definitions for SpiIP::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0x4;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xf000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xf00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
        // Definitions for SpiIP::SPI_LFSR
        constexpr  XDB::REG_ADDR_TYPE SPI_LFSR = 0x8;
        constexpr   XDB::REG_MASK_TYPE SPI_LFSR_SEED = 0xffff;
        constexpr   int SPI_LFSR_SEED_OFFSET = 0;
        constexpr   int SPI_LFSR_SEED_RESET = 0x0;
        // Definitions for SpiIP::FPGA_DIAG
        constexpr  XDB::REG_ADDR_TYPE FPGA_DIAG = 0xc;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        constexpr   int FPGA_DIAG_B1_OFFSET = 8;
        constexpr   int FPGA_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        constexpr   int FPGA_DIAG_N1_OFFSET = 4;
        constexpr   int FPGA_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        constexpr   int FPGA_DIAG_N0_OFFSET = 0;
        constexpr   int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for SpiIP::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0x10;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for SpiIP::RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P = 0x14;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0xe000;
        constexpr   int RSRC_MSK_P_MAXR_OFFSET = 13;
        constexpr   int RSRC_MSK_P_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_UNUSED = 0x1c00;
        constexpr   int RSRC_MSK_P_UNUSED_OFFSET = 10;
        constexpr   int RSRC_MSK_P_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SPI_LFSR_ERR = 0x200;
        constexpr   int RSRC_MSK_P_SPI_LFSR_ERR_OFFSET = 9;
        constexpr   int RSRC_MSK_P_SPI_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x100;
        constexpr   int RSRC_MSK_P_CLR_OFFSET = 8;
        constexpr   int RSRC_MSK_P_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x80;
        constexpr   int RSRC_MSK_P_ADR_WE_OFFSET = 7;
        constexpr   int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x7f;
        constexpr   int RSRC_MSK_P_ADR_OFFSET = 0;
        constexpr   int RSRC_MSK_P_ADR_RESET = 0x0;
        // End Module SpiIP
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("SMTX");
            // Module SpiIP
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffff),
                       new XDB::MemHydrant(64,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_SPI_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_SPI_LFSR_ERR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_CLR), static_cast<unsigned int>(RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_LFSR", SPI_LFSR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("STATUS", STATUS, 0, 0xc00),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(STATUS_F_ERR), static_cast<unsigned int>(STATUS_F_ERR),
                           "RC", static_cast<unsigned int>(STATUS_F_OVF), static_cast<unsigned int>(STATUS_F_OVF), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End SMTX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        SMTX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SPIBUS
  } // namespace SPIIP_ONLY
} // namespace LTXC

#endif   // end of file
