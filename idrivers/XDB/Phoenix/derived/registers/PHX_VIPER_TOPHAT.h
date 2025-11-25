#if !defined(_PHX_VIPER_TOPHAT_H_)
#define _PHX_VIPER_TOPHAT_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_VIPER_TOPHAT {
    namespace SPIBUS {
      namespace VTHAT { 
     // Begin Module SpiIP
        // Definitions for SpiIP::STATUS
        constexpr  XDB::REG_ADDR_TYPE STATUS = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_WG_BSY = 0x4000;
        constexpr   int STATUS_WG_BSY_OFFSET = 14;
        constexpr   int STATUS_WG_BSY_RESET = 0x0;
        // Definitions for SpiIP::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0x4;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xf000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xf00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
        // Definitions for SpiIP::SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSR = 0x8;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffff;
        constexpr   int SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSR_SEED_RESET = 0x0;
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
        // Definitions for SpiIP::RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P = 0x14;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0xe000;
        constexpr   int RSRC_MSK_P_MAXR_OFFSET = 13;
        constexpr   int RSRC_MSK_P_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x200;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 9;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
      // End Module SpiIP
      // Begin Module WAVEG
        // Definitions for WAVEG::WAVEG_CTRL
        constexpr  XDB::REG_ADDR_TYPE WAVEG_CTRL = 0x20;
        constexpr   XDB::REG_MASK_TYPE WAVEG_CTRL_TX2_RST = 0x80;
        constexpr   int WAVEG_CTRL_TX2_RST_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE WAVEG_CTRL_RX2_RST = 0x40;
        constexpr   int WAVEG_CTRL_RX2_RST_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE WAVEG_CTRL_TX1_RST = 0x20;
        constexpr   int WAVEG_CTRL_TX1_RST_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE WAVEG_CTRL_RX1_RST = 0x10;
        constexpr   int WAVEG_CTRL_RX1_RST_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE WAVEG_CTRL_TX2_XFER = 0x8;
        constexpr   int WAVEG_CTRL_TX2_XFER_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE WAVEG_CTRL_RX2_XFER = 0x4;
        constexpr   int WAVEG_CTRL_RX2_XFER_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE WAVEG_CTRL_TX1_XFER = 0x2;
        constexpr   int WAVEG_CTRL_TX1_XFER_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE WAVEG_CTRL_RX1_XFER = 0x1;
        constexpr   int WAVEG_CTRL_RX1_XFER_OFFSET = 0;
        // Definitions for WAVEG::RX1_WAVEG
        constexpr  XDB::REG_ADDR_TYPE RX1_WAVEG = 0x24;
        constexpr   XDB::REG_MASK_TYPE RX1_WAVEG_RW = 0x1000;
        constexpr   int RX1_WAVEG_RW_OFFSET = 12;
        constexpr   int RX1_WAVEG_RW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RX1_WAVEG_ADDR = 0xf00;
        constexpr   int RX1_WAVEG_ADDR_OFFSET = 8;
        constexpr   int RX1_WAVEG_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RX1_WAVEG_DATA = 0xff;
        constexpr   int RX1_WAVEG_DATA_OFFSET = 0;
        constexpr   int RX1_WAVEG_DATA_RESET = 0x0;
        // Definitions for WAVEG::TX1_WAVEG
        constexpr  XDB::REG_ADDR_TYPE TX1_WAVEG = 0x28;
        constexpr   XDB::REG_MASK_TYPE TX1_WAVEG_RW = 0x1000;
        constexpr   int TX1_WAVEG_RW_OFFSET = 12;
        constexpr   int TX1_WAVEG_RW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TX1_WAVEG_ADDR = 0xf00;
        constexpr   int TX1_WAVEG_ADDR_OFFSET = 8;
        constexpr   int TX1_WAVEG_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TX1_WAVEG_DATA = 0xff;
        constexpr   int TX1_WAVEG_DATA_OFFSET = 0;
        constexpr   int TX1_WAVEG_DATA_RESET = 0x0;
        // Definitions for WAVEG::RX2_WAVEG
        constexpr  XDB::REG_ADDR_TYPE RX2_WAVEG = 0x2c;
        constexpr   XDB::REG_MASK_TYPE RX2_WAVEG_RW = 0x1000;
        constexpr   int RX2_WAVEG_RW_OFFSET = 12;
        constexpr   int RX2_WAVEG_RW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RX2_WAVEG_ADDR = 0xf00;
        constexpr   int RX2_WAVEG_ADDR_OFFSET = 8;
        constexpr   int RX2_WAVEG_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RX2_WAVEG_DATA = 0xff;
        constexpr   int RX2_WAVEG_DATA_OFFSET = 0;
        constexpr   int RX2_WAVEG_DATA_RESET = 0x0;
        // Definitions for WAVEG::TX2_WAVEG
        constexpr  XDB::REG_ADDR_TYPE TX2_WAVEG = 0x30;
        constexpr   XDB::REG_MASK_TYPE TX2_WAVEG_RW = 0x1000;
        constexpr   int TX2_WAVEG_RW_OFFSET = 12;
        constexpr   int TX2_WAVEG_RW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TX2_WAVEG_ADDR = 0xf00;
        constexpr   int TX2_WAVEG_ADDR_OFFSET = 8;
        constexpr   int TX2_WAVEG_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TX2_WAVEG_DATA = 0xff;
        constexpr   int TX2_WAVEG_DATA_OFFSET = 0;
        constexpr   int TX2_WAVEG_DATA_RESET = 0x0;
        // Definitions for WAVEG::RX1_WAVEG_RD
        constexpr  XDB::REG_ADDR_TYPE RX1_WAVEG_RD = 0x34;
        constexpr   XDB::REG_MASK_TYPE RX1_WAVEG_RD_DATA = 0xff;
        constexpr   int RX1_WAVEG_RD_DATA_OFFSET = 0;
        constexpr   int RX1_WAVEG_RD_DATA_RESET = 0x0;
        // Definitions for WAVEG::TX1_WAVEG_RD
        constexpr  XDB::REG_ADDR_TYPE TX1_WAVEG_RD = 0x38;
        constexpr   XDB::REG_MASK_TYPE TX1_WAVEG_RD_DATA = 0xff;
        constexpr   int TX1_WAVEG_RD_DATA_OFFSET = 0;
        constexpr   int TX1_WAVEG_RD_DATA_RESET = 0x0;
        // Definitions for WAVEG::RX2_WAVEG_RD
        constexpr  XDB::REG_ADDR_TYPE RX2_WAVEG_RD = 0x3c;
        constexpr   XDB::REG_MASK_TYPE RX2_WAVEG_RD_DATA = 0xff;
        constexpr   int RX2_WAVEG_RD_DATA_OFFSET = 0;
        constexpr   int RX2_WAVEG_RD_DATA_RESET = 0x0;
        // Definitions for WAVEG::TX2_WAVEG_RD
        constexpr  XDB::REG_ADDR_TYPE TX2_WAVEG_RD = 0x40;
        constexpr   XDB::REG_MASK_TYPE TX2_WAVEG_RD_DATA = 0xff;
        constexpr   int TX2_WAVEG_RD_DATA_OFFSET = 0;
        constexpr   int TX2_WAVEG_RD_DATA_RESET = 0x0;
        // Definitions for WAVEG::RX1_SW
        constexpr  XDB::REG_ADDR_TYPE RX1_SW = 0x44;
        constexpr   XDB::REG_MASK_TYPE RX1_SW_SW_WE = 0xff00;
        constexpr   int RX1_SW_SW_WE_OFFSET = 8;
        constexpr   int RX1_SW_SW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RX1_SW_SW = 0xff;
        constexpr   int RX1_SW_SW_OFFSET = 0;
        constexpr   int RX1_SW_SW_RESET = 0x0;
        // Definitions for WAVEG::TX1_SW
        constexpr  XDB::REG_ADDR_TYPE TX1_SW = 0x48;
        constexpr   XDB::REG_MASK_TYPE TX1_SW_SW_WE = 0xff00;
        constexpr   int TX1_SW_SW_WE_OFFSET = 8;
        constexpr   int TX1_SW_SW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TX1_SW_SW = 0xff;
        constexpr   int TX1_SW_SW_OFFSET = 0;
        constexpr   int TX1_SW_SW_RESET = 0x0;
        // Definitions for WAVEG::RX2_SW
        constexpr  XDB::REG_ADDR_TYPE RX2_SW = 0x4c;
        constexpr   XDB::REG_MASK_TYPE RX2_SW_SW_WE = 0xff00;
        constexpr   int RX2_SW_SW_WE_OFFSET = 8;
        constexpr   int RX2_SW_SW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RX2_SW_SW = 0xff;
        constexpr   int RX2_SW_SW_OFFSET = 0;
        constexpr   int RX2_SW_SW_RESET = 0x0;
        // Definitions for WAVEG::TX2_SW
        constexpr  XDB::REG_ADDR_TYPE TX2_SW = 0x50;
        constexpr   XDB::REG_MASK_TYPE TX2_SW_SW_WE = 0xff00;
        constexpr   int TX2_SW_SW_WE_OFFSET = 8;
        constexpr   int TX2_SW_SW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TX2_SW_SW = 0xff;
        constexpr   int TX2_SW_SW_OFFSET = 0;
        constexpr   int TX2_SW_SW_RESET = 0x0;
        // End Module WAVEG
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("VTHAT");
            // Module SpiIP
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x200),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("STATUS", STATUS, 0, 0x0));
            // Module WAVEG
            myRegs.add(new XDB::RegisterInfo("RX1_SW", RX1_SW, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RX1_SW_SW_WE), static_cast<unsigned int>(RX1_SW_SW), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RX1_WAVEG", RX1_WAVEG, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("RX1_WAVEG_RD", RX1_WAVEG_RD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RX2_SW", RX2_SW, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RX2_SW_SW_WE), static_cast<unsigned int>(RX2_SW_SW), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RX2_WAVEG", RX2_WAVEG, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("RX2_WAVEG_RD", RX2_WAVEG_RD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TX1_SW", TX1_SW, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TX1_SW_SW_WE), static_cast<unsigned int>(TX1_SW_SW), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TX1_WAVEG", TX1_WAVEG, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("TX1_WAVEG_RD", TX1_WAVEG_RD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TX2_SW", TX2_SW, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TX2_SW_SW_WE), static_cast<unsigned int>(TX2_SW_SW), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TX2_WAVEG", TX2_WAVEG, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("TX2_WAVEG_RD", TX2_WAVEG_RD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("WAVEG_CTRL", WAVEG_CTRL, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(WAVEG_CTRL_TX2_RST), static_cast<unsigned int>(WAVEG_CTRL_TX2_RST),
                           "W", static_cast<unsigned int>(WAVEG_CTRL_RX2_RST), static_cast<unsigned int>(WAVEG_CTRL_RX2_RST),
                           "W", static_cast<unsigned int>(WAVEG_CTRL_TX1_RST), static_cast<unsigned int>(WAVEG_CTRL_TX1_RST),
                           "W", static_cast<unsigned int>(WAVEG_CTRL_RX1_RST), static_cast<unsigned int>(WAVEG_CTRL_RX1_RST), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End VTHAT

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        VTHAT::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SPIBUS
  } // namespace PHX_VIPER_TOPHAT
} // namespace LTXC

#endif   // end of file
