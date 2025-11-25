#if !defined(_Xseries_HMM_H_)
#define _Xseries_HMM_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace Xseries_HMM {
    namespace BIG {
      namespace MSB { 
     // Begin Module MSB
        // Definitions for MSB::BDID
        constexpr  XDB::REG_ADDR_TYPE BDID = 0x0;
        constexpr   XDB::REG_MASK_TYPE BDID_MANUFACTURER = 0x4000;
        constexpr   int BDID_MANUFACTURER_OFFSET = 14;
        constexpr   int BDID_MANUFACTURER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BDID_ID = 0x3fff;
        constexpr   int BDID_ID_OFFSET = 0;
        constexpr   int BDID_ID_RESET = 0x4eb;
        // Definitions for MSB::EEPROM
        constexpr  XDB::REG_ADDR_TYPE EEPROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE EEPROM_REV = 0xff00;
        constexpr   int EEPROM_REV_OFFSET = 8;
        constexpr   int EEPROM_REV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_I2C_RD_DAT = 0x80;
        constexpr   int EEPROM_I2C_RD_DAT_OFFSET = 7;
        constexpr   int EEPROM_I2C_RD_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_I2C_WR_EN = 0x4;
        constexpr   int EEPROM_I2C_WR_EN_OFFSET = 2;
        constexpr   int EEPROM_I2C_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_I2C_SCLK = 0x2;
        constexpr   int EEPROM_I2C_SCLK_OFFSET = 1;
        constexpr   int EEPROM_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_I2C_WR_DAT = 0x1;
        constexpr   int EEPROM_I2C_WR_DAT_OFFSET = 0;
        constexpr   int EEPROM_I2C_WR_DAT_RESET = 0x0;
        // Definitions for MSB::CSR
        constexpr  XDB::REG_ADDR_TYPE CSR = 0x9;
        constexpr   XDB::REG_MASK_TYPE CSR_FPGA_RST = 0x8000;
        constexpr   int CSR_FPGA_RST_OFFSET = 15;
        constexpr   int CSR_FPGA_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CSR_ALL_MOD_RST = 0x1;
        constexpr   int CSR_ALL_MOD_RST_OFFSET = 0;
        constexpr   int CSR_ALL_MOD_RST_RESET = 0x0;
        // Definitions for MSB::M1_EEPROM
        constexpr  XDB::REG_ADDR_TYPE M1_EEPROM = 0x11;
        constexpr   XDB::REG_MASK_TYPE M1_EEPROM_I2C_RD_DAT = 0x80;
        constexpr   int M1_EEPROM_I2C_RD_DAT_OFFSET = 7;
        constexpr   int M1_EEPROM_I2C_RD_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE M1_EEPROM_I2C_SCLK = 0x2;
        constexpr   int M1_EEPROM_I2C_SCLK_OFFSET = 1;
        constexpr   int M1_EEPROM_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE M1_EEPROM_I2C_WR_DAT = 0x1;
        constexpr   int M1_EEPROM_I2C_WR_DAT_OFFSET = 0;
        constexpr   int M1_EEPROM_I2C_WR_DAT_RESET = 0x0;
        // Definitions for MSB::M2_EEPROM
        constexpr  XDB::REG_ADDR_TYPE M2_EEPROM = 0x12;
        constexpr   XDB::REG_MASK_TYPE M2_EEPROM_I2C_RD_DAT = 0x80;
        constexpr   int M2_EEPROM_I2C_RD_DAT_OFFSET = 7;
        constexpr   int M2_EEPROM_I2C_RD_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE M2_EEPROM_I2C_SCLK = 0x2;
        constexpr   int M2_EEPROM_I2C_SCLK_OFFSET = 1;
        constexpr   int M2_EEPROM_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE M2_EEPROM_I2C_WR_DAT = 0x1;
        constexpr   int M2_EEPROM_I2C_WR_DAT_OFFSET = 0;
        constexpr   int M2_EEPROM_I2C_WR_DAT_RESET = 0x0;
        // Definitions for MSB::M3_EEPROM
        constexpr  XDB::REG_ADDR_TYPE M3_EEPROM = 0x14;
        constexpr   XDB::REG_MASK_TYPE M3_EEPROM_I2C_RD_DAT = 0x80;
        constexpr   int M3_EEPROM_I2C_RD_DAT_OFFSET = 7;
        constexpr   int M3_EEPROM_I2C_RD_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE M3_EEPROM_I2C_SCLK = 0x2;
        constexpr   int M3_EEPROM_I2C_SCLK_OFFSET = 1;
        constexpr   int M3_EEPROM_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE M3_EEPROM_I2C_WR_DAT = 0x1;
        constexpr   int M3_EEPROM_I2C_WR_DAT_OFFSET = 0;
        constexpr   int M3_EEPROM_I2C_WR_DAT_RESET = 0x0;
        // Definitions for MSB::M4_EEPROM
        constexpr  XDB::REG_ADDR_TYPE M4_EEPROM = 0x15;
        constexpr   XDB::REG_MASK_TYPE M4_EEPROM_I2C_RD_DAT = 0x80;
        constexpr   int M4_EEPROM_I2C_RD_DAT_OFFSET = 7;
        constexpr   int M4_EEPROM_I2C_RD_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE M4_EEPROM_I2C_SCLK = 0x2;
        constexpr   int M4_EEPROM_I2C_SCLK_OFFSET = 1;
        constexpr   int M4_EEPROM_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE M4_EEPROM_I2C_WR_DAT = 0x1;
        constexpr   int M4_EEPROM_I2C_WR_DAT_OFFSET = 0;
        constexpr   int M4_EEPROM_I2C_WR_DAT_RESET = 0x0;
        // Definitions for MSB::TEST
        constexpr  XDB::REG_ADDR_TYPE TEST = 0x20;
        constexpr   XDB::REG_MASK_TYPE TEST_TST = 0xffff;
        constexpr   int TEST_TST_OFFSET = 0;
        constexpr   int TEST_TST_RESET = 0x0;
        // Definitions for MSB::JTAG_OVER
        constexpr  XDB::REG_ADDR_TYPE JTAG_OVER = 0x38;
        constexpr   XDB::REG_MASK_TYPE JTAG_OVER_ENA = 0x80;
        constexpr   int JTAG_OVER_ENA_OFFSET = 7;
        constexpr   int JTAG_OVER_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_OVER_TDI = 0x8;
        constexpr   int JTAG_OVER_TDI_OFFSET = 3;
        constexpr   int JTAG_OVER_TDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_OVER_TDO = 0x4;
        constexpr   int JTAG_OVER_TDO_OFFSET = 2;
        constexpr   int JTAG_OVER_TDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_OVER_TMS = 0x2;
        constexpr   int JTAG_OVER_TMS_OFFSET = 1;
        constexpr   int JTAG_OVER_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_OVER_TCK = 0x1;
        constexpr   int JTAG_OVER_TCK_OFFSET = 0;
        constexpr   int JTAG_OVER_TCK_RESET = 0x0;
        // Definitions for MSB::TEST_REG2
        constexpr  XDB::REG_ADDR_TYPE TEST_REG2 = 0x51;
        constexpr   XDB::REG_MASK_TYPE TEST_REG2_TR2 = 0xffff;
        constexpr   int TEST_REG2_TR2_OFFSET = 0;
        constexpr   int TEST_REG2_TR2_RESET = 0x0;
        // Definitions for MSB::TEST_REG3
        constexpr  XDB::REG_ADDR_TYPE TEST_REG3 = 0x52;
        constexpr   XDB::REG_MASK_TYPE TEST_REG3_TR3 = 0xffff;
        constexpr   int TEST_REG3_TR3_OFFSET = 0;
        constexpr   int TEST_REG3_TR3_RESET = 0x0;
        // Definitions for MSB::TEST_REG4
        constexpr  XDB::REG_ADDR_TYPE TEST_REG4 = 0x54;
        constexpr   XDB::REG_MASK_TYPE TEST_REG4_TR4 = 0xffff;
        constexpr   int TEST_REG4_TR4_OFFSET = 0;
        constexpr   int TEST_REG4_TR4_RESET = 0x0;
        // Definitions for MSB::TEST_REG5
        constexpr  XDB::REG_ADDR_TYPE TEST_REG5 = 0x58;
        constexpr   XDB::REG_MASK_TYPE TEST_REG5_TR5 = 0xffff;
        constexpr   int TEST_REG5_TR5_OFFSET = 0;
        constexpr   int TEST_REG5_TR5_RESET = 0x0;
        // Definitions for MSB::M1_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE M1_CLKCNTV = 0xc1;
        constexpr   XDB::REG_MASK_TYPE M1_CLKCNTV_CNTV = 0xffff;
        constexpr   int M1_CLKCNTV_CNTV_OFFSET = 0;
        constexpr   int M1_CLKCNTV_CNTV_RESET = 0x1964;
        // Definitions for MSB::M2_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE M2_CLKCNTV = 0xc2;
        constexpr   XDB::REG_MASK_TYPE M2_CLKCNTV_CNTV = 0xffff;
        constexpr   int M2_CLKCNTV_CNTV_OFFSET = 0;
        constexpr   int M2_CLKCNTV_CNTV_RESET = 0x1964;
        // Definitions for MSB::M3_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE M3_CLKCNTV = 0xc4;
        constexpr   XDB::REG_MASK_TYPE M3_CLKCNTV_CNTV = 0xffff;
        constexpr   int M3_CLKCNTV_CNTV_OFFSET = 0;
        constexpr   int M3_CLKCNTV_CNTV_RESET = 0x1964;
        // Definitions for MSB::M4_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE M4_CLKCNTV = 0xc5;
        constexpr   XDB::REG_MASK_TYPE M4_CLKCNTV_CNTV = 0xffff;
        constexpr   int M4_CLKCNTV_CNTV_OFFSET = 0;
        constexpr   int M4_CLKCNTV_CNTV_RESET = 0x1964;
        // Definitions for MSB::M1_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE M1_CLKCNTS = 0xc9;
        constexpr   XDB::REG_MASK_TYPE M1_CLKCNTS_CNTS = 0xffff;
        constexpr   int M1_CLKCNTS_CNTS_OFFSET = 0;
        constexpr   int M1_CLKCNTS_CNTS_RESET = 0x0;
        // Definitions for MSB::M2_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE M2_CLKCNTS = 0xca;
        constexpr   XDB::REG_MASK_TYPE M2_CLKCNTS_CNTS = 0xffff;
        constexpr   int M2_CLKCNTS_CNTS_OFFSET = 0;
        constexpr   int M2_CLKCNTS_CNTS_RESET = 0x0;
        // Definitions for MSB::M3_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE M3_CLKCNTS = 0xcc;
        constexpr   XDB::REG_MASK_TYPE M3_CLKCNTS_CNTS = 0xffff;
        constexpr   int M3_CLKCNTS_CNTS_OFFSET = 0;
        constexpr   int M3_CLKCNTS_CNTS_RESET = 0x0;
        // Definitions for MSB::M4_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE M4_CLKCNTS = 0xcd;
        constexpr   XDB::REG_MASK_TYPE M4_CLKCNTS_CNTS = 0xffff;
        constexpr   int M4_CLKCNTS_CNTS_OFFSET = 0;
        constexpr   int M4_CLKCNTS_CNTS_RESET = 0x0;
        // Definitions for MSB::MOD_ALL_STAT
        constexpr  XDB::REG_ADDR_TYPE MOD_ALL_STAT = 0xd0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_M4_CLK = 0x20;
        constexpr   int MOD_ALL_STAT_M4_CLK_OFFSET = 5;
        constexpr   int MOD_ALL_STAT_M4_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_M3_CLK = 0x10;
        constexpr   int MOD_ALL_STAT_M3_CLK_OFFSET = 4;
        constexpr   int MOD_ALL_STAT_M3_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_M2_CLK = 0x4;
        constexpr   int MOD_ALL_STAT_M2_CLK_OFFSET = 2;
        constexpr   int MOD_ALL_STAT_M2_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_M1_CLK = 0x2;
        constexpr   int MOD_ALL_STAT_M1_CLK_OFFSET = 1;
        constexpr   int MOD_ALL_STAT_M1_CLK_RESET = 0x0;
        // Definitions for MSB::MOD_BWR_CFG
        constexpr  XDB::REG_ADDR_TYPE MOD_BWR_CFG = 0xdf;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_M4_SEL = 0x20;
        constexpr   int MOD_BWR_CFG_M4_SEL_OFFSET = 5;
        constexpr   int MOD_BWR_CFG_M4_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_M3_SEL = 0x10;
        constexpr   int MOD_BWR_CFG_M3_SEL_OFFSET = 4;
        constexpr   int MOD_BWR_CFG_M3_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_M2_SEL = 0x4;
        constexpr   int MOD_BWR_CFG_M2_SEL_OFFSET = 2;
        constexpr   int MOD_BWR_CFG_M2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_M1_SEL = 0x2;
        constexpr   int MOD_BWR_CFG_M1_SEL_OFFSET = 1;
        constexpr   int MOD_BWR_CFG_M1_SEL_RESET = 0x0;
        // End Module MSB
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("MSB");
            // Module MSB
            myRegs.add(new XDB::RegisterInfo("BDID", BDID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CSR", CSR, 0, 0x8001),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CSR_FPGA_RST), static_cast<unsigned int>(CSR_FPGA_RST),
                           "W", static_cast<unsigned int>(CSR_ALL_MOD_RST), static_cast<unsigned int>(CSR_ALL_MOD_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EEPROM", EEPROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("JTAG_OVER", JTAG_OVER, 0, 0x8b));
            myRegs.add(new XDB::RegisterInfo("M1_CLKCNTS", M1_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("M1_CLKCNTV", M1_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("M1_EEPROM", M1_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("M2_CLKCNTS", M2_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("M2_CLKCNTV", M2_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("M2_EEPROM", M2_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("M3_CLKCNTS", M3_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("M3_CLKCNTV", M3_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("M3_EEPROM", M3_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("M4_CLKCNTS", M4_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("M4_CLKCNTV", M4_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("M4_EEPROM", M4_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD_ALL_STAT", MOD_ALL_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MOD_BWR_CFG", MOD_BWR_CFG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TEST", TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TEST_REG2", TEST_REG2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TEST_REG3", TEST_REG3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TEST_REG4", TEST_REG4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TEST_REG5", TEST_REG5, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End MSB
      namespace PORT { 
     // Begin Module PORT
        // Definitions for PORT_rev0::TEST_BCAST
        constexpr  XDB::REG_ADDR_TYPE TEST_BCAST = 0xe0;
        constexpr   XDB::REG_MASK_TYPE TEST_BCAST_TEST = 0xffff;
        constexpr   int TEST_BCAST_TEST_OFFSET = 0;
        constexpr   int TEST_BCAST_TEST_RESET = 0x0;
        // Definitions for PORT_rev0::REV_RST_BCAST
        constexpr  XDB::REG_ADDR_TYPE REV_RST_BCAST = 0xe1;
        constexpr   XDB::REG_MASK_TYPE REV_RST_BCAST_RESET = 0x8000;
        constexpr   int REV_RST_BCAST_RESET_OFFSET = 15;
        constexpr   int REV_RST_BCAST_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_BCAST_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_BCAST_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_BCAST_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_BCAST_UFMCLK = 0x2000;
        constexpr   int REV_RST_BCAST_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_BCAST_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_BCAST_MODTYPE = 0x700;
        constexpr   int REV_RST_BCAST_MODTYPE_OFFSET = 8;
        constexpr   int REV_RST_BCAST_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_BCAST_REV = 0xff;
        constexpr   int REV_RST_BCAST_REV_OFFSET = 0;
        constexpr   int REV_RST_BCAST_REV_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_CSR_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_CSR_BCAST = 0xe2;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_BCAST_UFM_BUSY = 0x8000;
        constexpr   int UFM_CSR_BCAST_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_CSR_BCAST_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_BCAST_UFM_DV = 0x4000;
        constexpr   int UFM_CSR_BCAST_UFM_DV_OFFSET = 14;
        constexpr   int UFM_CSR_BCAST_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_BCAST_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_CSR_BCAST_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_CSR_BCAST_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_BCAST_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_CSR_BCAST_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_CSR_BCAST_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_BCAST_UFM_ER_REQ = 0x800;
        constexpr   int UFM_CSR_BCAST_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_CSR_BCAST_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_BCAST_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_CSR_BCAST_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_CSR_BCAST_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_BCAST_UFM_ADDR = 0x1ff;
        constexpr   int UFM_CSR_BCAST_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_CSR_BCAST_UFM_ADDR_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_WR_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_WR_BCAST = 0xe3;
        constexpr   XDB::REG_MASK_TYPE UFM_WR_BCAST_UFM_WDAT = 0xffff;
        constexpr   int UFM_WR_BCAST_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WR_BCAST_UFM_WDAT_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_RD_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_RD_BCAST = 0xe4;
        constexpr   XDB::REG_MASK_TYPE UFM_RD_BCAST_RDAT = 0xffff;
        constexpr   int UFM_RD_BCAST_RDAT_OFFSET = 0;
        constexpr   int UFM_RD_BCAST_RDAT_RESET = 0x0;
        // Definitions for PORT_rev0::ATTEN_BCAST
        constexpr  XDB::REG_ADDR_TYPE ATTEN_BCAST = 0xe5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN2_LE = 0x200;
        constexpr   int ATTEN_BCAST_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_BCAST_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN1_LE = 0x100;
        constexpr   int ATTEN_BCAST_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_BCAST_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_BCAST_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_BCAST_ATEN_DAT_RESET = 0x0;
        // Definitions for PORT_rev0::DET_ENA_BCAST
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_BCAST = 0xe6;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_BCAST_DET_WE = 0x20;
        constexpr   int DET_ENA_BCAST_DET_WE_OFFSET = 5;
        constexpr   int DET_ENA_BCAST_DET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_BCAST_DET_2 = 0x10;
        constexpr   int DET_ENA_BCAST_DET_2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_BCAST_DET_1 = 0x1;
        constexpr   int DET_ENA_BCAST_DET_1_OFFSET = 0;
        constexpr   int DET_ENA_BCAST_DET_1_RESET = 0x0;
        // Definitions for PORT_rev0::PWR_ENA_BCAST
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_BCAST = 0xe8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_10V_CH2_IF_WE = 0x80;
        constexpr   int PWR_ENA_BCAST_10V_CH2_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_BCAST_10V_CH2_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_10V_CH2_IF = 0x40;
        constexpr   int PWR_ENA_BCAST_10V_CH2_IF_OFFSET = 6;
        constexpr   int PWR_ENA_BCAST_10V_CH2_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_4P5V_CH2_WE = 0x20;
        constexpr   int PWR_ENA_BCAST_4P5V_CH2_WE_OFFSET = 5;
        constexpr   int PWR_ENA_BCAST_4P5V_CH2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_4P5V_CH2 = 0x10;
        constexpr   int PWR_ENA_BCAST_4P5V_CH2_OFFSET = 4;
        constexpr   int PWR_ENA_BCAST_4P5V_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_10V_CH1_IF_WE = 0x8;
        constexpr   int PWR_ENA_BCAST_10V_CH1_IF_WE_OFFSET = 3;
        constexpr   int PWR_ENA_BCAST_10V_CH1_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_10V_CH1_IF = 0x4;
        constexpr   int PWR_ENA_BCAST_10V_CH1_IF_OFFSET = 2;
        constexpr   int PWR_ENA_BCAST_10V_CH1_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_4P5V_CH1_WE = 0x2;
        constexpr   int PWR_ENA_BCAST_4P5V_CH1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_BCAST_4P5V_CH1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_4P5V_CH1 = 0x1;
        constexpr   int PWR_ENA_BCAST_4P5V_CH1_OFFSET = 0;
        constexpr   int PWR_ENA_BCAST_4P5V_CH1_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_CSR_BCAST
        constexpr  XDB::REG_ADDR_TYPE ADC_CSR_BCAST = 0xe9;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_BCAST_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CSR_BCAST_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CSR_BCAST_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_BCAST_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CSR_BCAST_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CSR_BCAST_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_BCAST_CHAN_SEL = 0x380;
        constexpr   int ADC_CSR_BCAST_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CSR_BCAST_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_BCAST_BANDWIDTH = 0x40;
        constexpr   int ADC_CSR_BCAST_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CSR_BCAST_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_BCAST_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CSR_BCAST_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CSR_BCAST_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_BCAST_SEQUENCER = 0x6;
        constexpr   int ADC_CSR_BCAST_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CSR_BCAST_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_BCAST_READ_CONFIG = 0x1;
        constexpr   int ADC_CSR_BCAST_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CSR_BCAST_READ_CONFIG_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_DATA_BCAST
        constexpr  XDB::REG_ADDR_TYPE ADC_DATA_BCAST = 0xea;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_BCAST_SOFTINIT = 0x8000;
        constexpr   int ADC_DATA_BCAST_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DATA_BCAST_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_BCAST_DATVAL = 0x4000;
        constexpr   int ADC_DATA_BCAST_DATVAL_OFFSET = 14;
        constexpr   int ADC_DATA_BCAST_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_BCAST_DATA = 0x3fff;
        constexpr   int ADC_DATA_BCAST_DATA_OFFSET = 0;
        constexpr   int ADC_DATA_BCAST_DATA_RESET = 0x0;
        // Definitions for PORT_rev0::FILT_SEL_BCAST
        constexpr  XDB::REG_ADDR_TYPE FILT_SEL_BCAST = 0xf7;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_BCAST_IF1_WE = 0x200;
        constexpr   int FILT_SEL_BCAST_IF1_WE_OFFSET = 9;
        constexpr   int FILT_SEL_BCAST_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_BCAST_P2_AV2 = 0x100;
        constexpr   int FILT_SEL_BCAST_P2_AV2_OFFSET = 8;
        constexpr   int FILT_SEL_BCAST_P2_AV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_BCAST_P2_AV1 = 0x80;
        constexpr   int FILT_SEL_BCAST_P2_AV1_OFFSET = 7;
        constexpr   int FILT_SEL_BCAST_P2_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_BCAST_P2_BV2 = 0x40;
        constexpr   int FILT_SEL_BCAST_P2_BV2_OFFSET = 6;
        constexpr   int FILT_SEL_BCAST_P2_BV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_BCAST_P2_BV1 = 0x20;
        constexpr   int FILT_SEL_BCAST_P2_BV1_OFFSET = 5;
        constexpr   int FILT_SEL_BCAST_P2_BV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_BCAST_IF0_WE = 0x10;
        constexpr   int FILT_SEL_BCAST_IF0_WE_OFFSET = 4;
        constexpr   int FILT_SEL_BCAST_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_BCAST_P1_AV2 = 0x8;
        constexpr   int FILT_SEL_BCAST_P1_AV2_OFFSET = 3;
        constexpr   int FILT_SEL_BCAST_P1_AV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_BCAST_P1_AV1 = 0x4;
        constexpr   int FILT_SEL_BCAST_P1_AV1_OFFSET = 2;
        constexpr   int FILT_SEL_BCAST_P1_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_BCAST_P1_BV2 = 0x2;
        constexpr   int FILT_SEL_BCAST_P1_BV2_OFFSET = 1;
        constexpr   int FILT_SEL_BCAST_P1_BV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_BCAST_P1_BV1 = 0x1;
        constexpr   int FILT_SEL_BCAST_P1_BV1_OFFSET = 0;
        constexpr   int FILT_SEL_BCAST_P1_BV1_RESET = 0x1;
        // Definitions for PORT_rev0::DIGIPOT0_BCAST
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0_BCAST = 0xf8;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_BCAST_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_BCAST_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_BCAST_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_BCAST_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_BCAST_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_BCAST_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_BCAST_SCALE = 0xff;
        constexpr   int DIGIPOT0_BCAST_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_BCAST_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::DIGIPOT1_BCAST
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1_BCAST = 0xf9;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_BCAST_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_BCAST_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_BCAST_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_BCAST_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_BCAST_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_BCAST_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_BCAST_SCALE = 0xff;
        constexpr   int DIGIPOT1_BCAST_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_BCAST_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::ANA_MUX_BCAST
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_BCAST = 0xfa;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_C_WE = 0x4000;
        constexpr   int ANA_MUX_BCAST_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_BCAST_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_ENA_C = 0x2000;
        constexpr   int ANA_MUX_BCAST_ENA_C_OFFSET = 13;
        constexpr   int ANA_MUX_BCAST_ENA_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_A_C = 0x1c00;
        constexpr   int ANA_MUX_BCAST_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_BCAST_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_B_WE = 0x200;
        constexpr   int ANA_MUX_BCAST_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_BCAST_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_ENA_B = 0x100;
        constexpr   int ANA_MUX_BCAST_ENA_B_OFFSET = 8;
        constexpr   int ANA_MUX_BCAST_ENA_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_A_B = 0xe0;
        constexpr   int ANA_MUX_BCAST_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_BCAST_A_B_RESET = 0x0;
        // Definitions for PORT_rev0::EEPROM_BCAST
        constexpr  XDB::REG_ADDR_TYPE EEPROM_BCAST = 0xff;
        constexpr   XDB::REG_MASK_TYPE EEPROM_BCAST_SCL = 0x2;
        constexpr   int EEPROM_BCAST_SCL_OFFSET = 1;
        constexpr   int EEPROM_BCAST_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_BCAST_SDA = 0x1;
        constexpr   int EEPROM_BCAST_SDA_OFFSET = 0;
        constexpr   int EEPROM_BCAST_SDA_RESET = 0x0;
      // End Module PORT
      // Begin Module PORT
        // Definitions for PORT_rev0::TEST_1
        constexpr  XDB::REG_ADDR_TYPE TEST_1 = 0x120;
        constexpr   XDB::REG_MASK_TYPE TEST_1_TEST = 0xffff;
        constexpr   int TEST_1_TEST_OFFSET = 0;
        constexpr   int TEST_1_TEST_RESET = 0x0;
        // Definitions for PORT_rev0::REV_RST_1
        constexpr  XDB::REG_ADDR_TYPE REV_RST_1 = 0x121;
        constexpr   XDB::REG_MASK_TYPE REV_RST_1_RESET = 0x8000;
        constexpr   int REV_RST_1_RESET_OFFSET = 15;
        constexpr   int REV_RST_1_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_1_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_1_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_1_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_1_UFMCLK = 0x2000;
        constexpr   int REV_RST_1_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_1_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_1_MODTYPE = 0x700;
        constexpr   int REV_RST_1_MODTYPE_OFFSET = 8;
        constexpr   int REV_RST_1_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_1_REV = 0xff;
        constexpr   int REV_RST_1_REV_OFFSET = 0;
        constexpr   int REV_RST_1_REV_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_CSR_1
        constexpr  XDB::REG_ADDR_TYPE UFM_CSR_1 = 0x122;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_1_UFM_BUSY = 0x8000;
        constexpr   int UFM_CSR_1_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_CSR_1_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_1_UFM_DV = 0x4000;
        constexpr   int UFM_CSR_1_UFM_DV_OFFSET = 14;
        constexpr   int UFM_CSR_1_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_1_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_CSR_1_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_CSR_1_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_1_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_CSR_1_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_CSR_1_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_1_UFM_ER_REQ = 0x800;
        constexpr   int UFM_CSR_1_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_CSR_1_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_1_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_CSR_1_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_CSR_1_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_1_UFM_ADDR = 0x1ff;
        constexpr   int UFM_CSR_1_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_CSR_1_UFM_ADDR_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_WR_1
        constexpr  XDB::REG_ADDR_TYPE UFM_WR_1 = 0x123;
        constexpr   XDB::REG_MASK_TYPE UFM_WR_1_UFM_WDAT = 0xffff;
        constexpr   int UFM_WR_1_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WR_1_UFM_WDAT_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_RD_1
        constexpr  XDB::REG_ADDR_TYPE UFM_RD_1 = 0x124;
        constexpr   XDB::REG_MASK_TYPE UFM_RD_1_RDAT = 0xffff;
        constexpr   int UFM_RD_1_RDAT_OFFSET = 0;
        constexpr   int UFM_RD_1_RDAT_RESET = 0x0;
        // Definitions for PORT_rev0::ATTEN_1
        constexpr  XDB::REG_ADDR_TYPE ATTEN_1 = 0x125;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN2_LE = 0x200;
        constexpr   int ATTEN_1_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_1_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN1_LE = 0x100;
        constexpr   int ATTEN_1_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_1_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_1_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_1_ATEN_DAT_RESET = 0x0;
        // Definitions for PORT_rev0::DET_ENA_1
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_1 = 0x126;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_1_DET_WE = 0x20;
        constexpr   int DET_ENA_1_DET_WE_OFFSET = 5;
        constexpr   int DET_ENA_1_DET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_1_DET_2 = 0x10;
        constexpr   int DET_ENA_1_DET_2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_1_DET_1 = 0x1;
        constexpr   int DET_ENA_1_DET_1_OFFSET = 0;
        constexpr   int DET_ENA_1_DET_1_RESET = 0x0;
        // Definitions for PORT_rev0::PWR_ENA_1
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_1 = 0x128;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_10V_CH2_IF_WE = 0x80;
        constexpr   int PWR_ENA_1_10V_CH2_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_1_10V_CH2_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_10V_CH2_IF = 0x40;
        constexpr   int PWR_ENA_1_10V_CH2_IF_OFFSET = 6;
        constexpr   int PWR_ENA_1_10V_CH2_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4P5V_CH2_WE = 0x20;
        constexpr   int PWR_ENA_1_4P5V_CH2_WE_OFFSET = 5;
        constexpr   int PWR_ENA_1_4P5V_CH2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4P5V_CH2 = 0x10;
        constexpr   int PWR_ENA_1_4P5V_CH2_OFFSET = 4;
        constexpr   int PWR_ENA_1_4P5V_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_10V_CH1_IF_WE = 0x8;
        constexpr   int PWR_ENA_1_10V_CH1_IF_WE_OFFSET = 3;
        constexpr   int PWR_ENA_1_10V_CH1_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_10V_CH1_IF = 0x4;
        constexpr   int PWR_ENA_1_10V_CH1_IF_OFFSET = 2;
        constexpr   int PWR_ENA_1_10V_CH1_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4P5V_CH1_WE = 0x2;
        constexpr   int PWR_ENA_1_4P5V_CH1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_1_4P5V_CH1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4P5V_CH1 = 0x1;
        constexpr   int PWR_ENA_1_4P5V_CH1_OFFSET = 0;
        constexpr   int PWR_ENA_1_4P5V_CH1_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_CSR_1
        constexpr  XDB::REG_ADDR_TYPE ADC_CSR_1 = 0x129;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_1_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CSR_1_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CSR_1_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_1_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CSR_1_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CSR_1_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_1_CHAN_SEL = 0x380;
        constexpr   int ADC_CSR_1_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CSR_1_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_1_BANDWIDTH = 0x40;
        constexpr   int ADC_CSR_1_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CSR_1_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_1_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CSR_1_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CSR_1_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_1_SEQUENCER = 0x6;
        constexpr   int ADC_CSR_1_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CSR_1_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_1_READ_CONFIG = 0x1;
        constexpr   int ADC_CSR_1_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CSR_1_READ_CONFIG_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_DATA_1
        constexpr  XDB::REG_ADDR_TYPE ADC_DATA_1 = 0x12a;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_1_SOFTINIT = 0x8000;
        constexpr   int ADC_DATA_1_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DATA_1_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_1_DATVAL = 0x4000;
        constexpr   int ADC_DATA_1_DATVAL_OFFSET = 14;
        constexpr   int ADC_DATA_1_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_1_DATA = 0x3fff;
        constexpr   int ADC_DATA_1_DATA_OFFSET = 0;
        constexpr   int ADC_DATA_1_DATA_RESET = 0x0;
        // Definitions for PORT_rev0::FILT_SEL_1
        constexpr  XDB::REG_ADDR_TYPE FILT_SEL_1 = 0x137;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_1_IF1_WE = 0x200;
        constexpr   int FILT_SEL_1_IF1_WE_OFFSET = 9;
        constexpr   int FILT_SEL_1_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_1_P2_AV2 = 0x100;
        constexpr   int FILT_SEL_1_P2_AV2_OFFSET = 8;
        constexpr   int FILT_SEL_1_P2_AV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_1_P2_AV1 = 0x80;
        constexpr   int FILT_SEL_1_P2_AV1_OFFSET = 7;
        constexpr   int FILT_SEL_1_P2_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_1_P2_BV2 = 0x40;
        constexpr   int FILT_SEL_1_P2_BV2_OFFSET = 6;
        constexpr   int FILT_SEL_1_P2_BV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_1_P2_BV1 = 0x20;
        constexpr   int FILT_SEL_1_P2_BV1_OFFSET = 5;
        constexpr   int FILT_SEL_1_P2_BV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_1_IF0_WE = 0x10;
        constexpr   int FILT_SEL_1_IF0_WE_OFFSET = 4;
        constexpr   int FILT_SEL_1_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_1_P1_AV2 = 0x8;
        constexpr   int FILT_SEL_1_P1_AV2_OFFSET = 3;
        constexpr   int FILT_SEL_1_P1_AV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_1_P1_AV1 = 0x4;
        constexpr   int FILT_SEL_1_P1_AV1_OFFSET = 2;
        constexpr   int FILT_SEL_1_P1_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_1_P1_BV2 = 0x2;
        constexpr   int FILT_SEL_1_P1_BV2_OFFSET = 1;
        constexpr   int FILT_SEL_1_P1_BV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_1_P1_BV1 = 0x1;
        constexpr   int FILT_SEL_1_P1_BV1_OFFSET = 0;
        constexpr   int FILT_SEL_1_P1_BV1_RESET = 0x1;
        // Definitions for PORT_rev0::DIGIPOT0_1
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0_1 = 0x138;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_1_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_1_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_1_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_1_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_1_SCALE = 0xff;
        constexpr   int DIGIPOT0_1_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_1_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::DIGIPOT1_1
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1_1 = 0x139;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_1_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_1_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_1_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_1_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_1_SCALE = 0xff;
        constexpr   int DIGIPOT1_1_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_1_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::ANA_MUX_1
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_1 = 0x13a;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_C_WE = 0x4000;
        constexpr   int ANA_MUX_1_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_1_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_ENA_C = 0x2000;
        constexpr   int ANA_MUX_1_ENA_C_OFFSET = 13;
        constexpr   int ANA_MUX_1_ENA_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_A_C = 0x1c00;
        constexpr   int ANA_MUX_1_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_1_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_B_WE = 0x200;
        constexpr   int ANA_MUX_1_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_1_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_ENA_B = 0x100;
        constexpr   int ANA_MUX_1_ENA_B_OFFSET = 8;
        constexpr   int ANA_MUX_1_ENA_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_A_B = 0xe0;
        constexpr   int ANA_MUX_1_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_1_A_B_RESET = 0x0;
        // Definitions for PORT_rev0::EEPROM_1
        constexpr  XDB::REG_ADDR_TYPE EEPROM_1 = 0x13f;
        constexpr   XDB::REG_MASK_TYPE EEPROM_1_SCL = 0x2;
        constexpr   int EEPROM_1_SCL_OFFSET = 1;
        constexpr   int EEPROM_1_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_1_SDA = 0x1;
        constexpr   int EEPROM_1_SDA_OFFSET = 0;
        constexpr   int EEPROM_1_SDA_RESET = 0x0;
      // End Module PORT
      // Begin Module PORT
        // Definitions for PORT_rev0::TEST_2
        constexpr  XDB::REG_ADDR_TYPE TEST_2 = 0x140;
        constexpr   XDB::REG_MASK_TYPE TEST_2_TEST = 0xffff;
        constexpr   int TEST_2_TEST_OFFSET = 0;
        constexpr   int TEST_2_TEST_RESET = 0x0;
        // Definitions for PORT_rev0::REV_RST_2
        constexpr  XDB::REG_ADDR_TYPE REV_RST_2 = 0x141;
        constexpr   XDB::REG_MASK_TYPE REV_RST_2_RESET = 0x8000;
        constexpr   int REV_RST_2_RESET_OFFSET = 15;
        constexpr   int REV_RST_2_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_2_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_2_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_2_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_2_UFMCLK = 0x2000;
        constexpr   int REV_RST_2_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_2_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_2_MODTYPE = 0x700;
        constexpr   int REV_RST_2_MODTYPE_OFFSET = 8;
        constexpr   int REV_RST_2_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_2_REV = 0xff;
        constexpr   int REV_RST_2_REV_OFFSET = 0;
        constexpr   int REV_RST_2_REV_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_CSR_2
        constexpr  XDB::REG_ADDR_TYPE UFM_CSR_2 = 0x142;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_2_UFM_BUSY = 0x8000;
        constexpr   int UFM_CSR_2_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_CSR_2_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_2_UFM_DV = 0x4000;
        constexpr   int UFM_CSR_2_UFM_DV_OFFSET = 14;
        constexpr   int UFM_CSR_2_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_2_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_CSR_2_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_CSR_2_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_2_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_CSR_2_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_CSR_2_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_2_UFM_ER_REQ = 0x800;
        constexpr   int UFM_CSR_2_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_CSR_2_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_2_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_CSR_2_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_CSR_2_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_2_UFM_ADDR = 0x1ff;
        constexpr   int UFM_CSR_2_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_CSR_2_UFM_ADDR_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_WR_2
        constexpr  XDB::REG_ADDR_TYPE UFM_WR_2 = 0x143;
        constexpr   XDB::REG_MASK_TYPE UFM_WR_2_UFM_WDAT = 0xffff;
        constexpr   int UFM_WR_2_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WR_2_UFM_WDAT_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_RD_2
        constexpr  XDB::REG_ADDR_TYPE UFM_RD_2 = 0x144;
        constexpr   XDB::REG_MASK_TYPE UFM_RD_2_RDAT = 0xffff;
        constexpr   int UFM_RD_2_RDAT_OFFSET = 0;
        constexpr   int UFM_RD_2_RDAT_RESET = 0x0;
        // Definitions for PORT_rev0::ATTEN_2
        constexpr  XDB::REG_ADDR_TYPE ATTEN_2 = 0x145;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN2_LE = 0x200;
        constexpr   int ATTEN_2_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_2_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN1_LE = 0x100;
        constexpr   int ATTEN_2_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_2_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_2_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_2_ATEN_DAT_RESET = 0x0;
        // Definitions for PORT_rev0::DET_ENA_2
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_2 = 0x146;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_2_DET_WE = 0x20;
        constexpr   int DET_ENA_2_DET_WE_OFFSET = 5;
        constexpr   int DET_ENA_2_DET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_2_DET_2 = 0x10;
        constexpr   int DET_ENA_2_DET_2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_2_DET_1 = 0x1;
        constexpr   int DET_ENA_2_DET_1_OFFSET = 0;
        constexpr   int DET_ENA_2_DET_1_RESET = 0x0;
        // Definitions for PORT_rev0::PWR_ENA_2
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_2 = 0x148;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_10V_CH2_IF_WE = 0x80;
        constexpr   int PWR_ENA_2_10V_CH2_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_2_10V_CH2_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_10V_CH2_IF = 0x40;
        constexpr   int PWR_ENA_2_10V_CH2_IF_OFFSET = 6;
        constexpr   int PWR_ENA_2_10V_CH2_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4P5V_CH2_WE = 0x20;
        constexpr   int PWR_ENA_2_4P5V_CH2_WE_OFFSET = 5;
        constexpr   int PWR_ENA_2_4P5V_CH2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4P5V_CH2 = 0x10;
        constexpr   int PWR_ENA_2_4P5V_CH2_OFFSET = 4;
        constexpr   int PWR_ENA_2_4P5V_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_10V_CH1_IF_WE = 0x8;
        constexpr   int PWR_ENA_2_10V_CH1_IF_WE_OFFSET = 3;
        constexpr   int PWR_ENA_2_10V_CH1_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_10V_CH1_IF = 0x4;
        constexpr   int PWR_ENA_2_10V_CH1_IF_OFFSET = 2;
        constexpr   int PWR_ENA_2_10V_CH1_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4P5V_CH1_WE = 0x2;
        constexpr   int PWR_ENA_2_4P5V_CH1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_2_4P5V_CH1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4P5V_CH1 = 0x1;
        constexpr   int PWR_ENA_2_4P5V_CH1_OFFSET = 0;
        constexpr   int PWR_ENA_2_4P5V_CH1_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_CSR_2
        constexpr  XDB::REG_ADDR_TYPE ADC_CSR_2 = 0x149;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_2_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CSR_2_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CSR_2_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_2_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CSR_2_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CSR_2_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_2_CHAN_SEL = 0x380;
        constexpr   int ADC_CSR_2_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CSR_2_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_2_BANDWIDTH = 0x40;
        constexpr   int ADC_CSR_2_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CSR_2_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_2_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CSR_2_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CSR_2_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_2_SEQUENCER = 0x6;
        constexpr   int ADC_CSR_2_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CSR_2_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_2_READ_CONFIG = 0x1;
        constexpr   int ADC_CSR_2_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CSR_2_READ_CONFIG_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_DATA_2
        constexpr  XDB::REG_ADDR_TYPE ADC_DATA_2 = 0x14a;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_2_SOFTINIT = 0x8000;
        constexpr   int ADC_DATA_2_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DATA_2_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_2_DATVAL = 0x4000;
        constexpr   int ADC_DATA_2_DATVAL_OFFSET = 14;
        constexpr   int ADC_DATA_2_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_2_DATA = 0x3fff;
        constexpr   int ADC_DATA_2_DATA_OFFSET = 0;
        constexpr   int ADC_DATA_2_DATA_RESET = 0x0;
        // Definitions for PORT_rev0::FILT_SEL_2
        constexpr  XDB::REG_ADDR_TYPE FILT_SEL_2 = 0x157;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_2_IF1_WE = 0x200;
        constexpr   int FILT_SEL_2_IF1_WE_OFFSET = 9;
        constexpr   int FILT_SEL_2_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_2_P2_AV2 = 0x100;
        constexpr   int FILT_SEL_2_P2_AV2_OFFSET = 8;
        constexpr   int FILT_SEL_2_P2_AV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_2_P2_AV1 = 0x80;
        constexpr   int FILT_SEL_2_P2_AV1_OFFSET = 7;
        constexpr   int FILT_SEL_2_P2_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_2_P2_BV2 = 0x40;
        constexpr   int FILT_SEL_2_P2_BV2_OFFSET = 6;
        constexpr   int FILT_SEL_2_P2_BV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_2_P2_BV1 = 0x20;
        constexpr   int FILT_SEL_2_P2_BV1_OFFSET = 5;
        constexpr   int FILT_SEL_2_P2_BV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_2_IF0_WE = 0x10;
        constexpr   int FILT_SEL_2_IF0_WE_OFFSET = 4;
        constexpr   int FILT_SEL_2_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_2_P1_AV2 = 0x8;
        constexpr   int FILT_SEL_2_P1_AV2_OFFSET = 3;
        constexpr   int FILT_SEL_2_P1_AV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_2_P1_AV1 = 0x4;
        constexpr   int FILT_SEL_2_P1_AV1_OFFSET = 2;
        constexpr   int FILT_SEL_2_P1_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_2_P1_BV2 = 0x2;
        constexpr   int FILT_SEL_2_P1_BV2_OFFSET = 1;
        constexpr   int FILT_SEL_2_P1_BV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_2_P1_BV1 = 0x1;
        constexpr   int FILT_SEL_2_P1_BV1_OFFSET = 0;
        constexpr   int FILT_SEL_2_P1_BV1_RESET = 0x1;
        // Definitions for PORT_rev0::DIGIPOT0_2
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0_2 = 0x158;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_2_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_2_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_2_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_2_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_2_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_2_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_2_SCALE = 0xff;
        constexpr   int DIGIPOT0_2_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_2_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::DIGIPOT1_2
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1_2 = 0x159;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_2_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_2_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_2_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_2_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_2_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_2_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_2_SCALE = 0xff;
        constexpr   int DIGIPOT1_2_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_2_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::ANA_MUX_2
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_2 = 0x15a;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_C_WE = 0x4000;
        constexpr   int ANA_MUX_2_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_2_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_ENA_C = 0x2000;
        constexpr   int ANA_MUX_2_ENA_C_OFFSET = 13;
        constexpr   int ANA_MUX_2_ENA_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_A_C = 0x1c00;
        constexpr   int ANA_MUX_2_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_2_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_B_WE = 0x200;
        constexpr   int ANA_MUX_2_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_2_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_ENA_B = 0x100;
        constexpr   int ANA_MUX_2_ENA_B_OFFSET = 8;
        constexpr   int ANA_MUX_2_ENA_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_A_B = 0xe0;
        constexpr   int ANA_MUX_2_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_2_A_B_RESET = 0x0;
        // Definitions for PORT_rev0::EEPROM_2
        constexpr  XDB::REG_ADDR_TYPE EEPROM_2 = 0x15f;
        constexpr   XDB::REG_MASK_TYPE EEPROM_2_SCL = 0x2;
        constexpr   int EEPROM_2_SCL_OFFSET = 1;
        constexpr   int EEPROM_2_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_2_SDA = 0x1;
        constexpr   int EEPROM_2_SDA_OFFSET = 0;
        constexpr   int EEPROM_2_SDA_RESET = 0x0;
      // End Module PORT
      // Begin Module PORT
        // Definitions for PORT_rev0::TEST_4
        constexpr  XDB::REG_ADDR_TYPE TEST_4 = 0x180;
        constexpr   XDB::REG_MASK_TYPE TEST_4_TEST = 0xffff;
        constexpr   int TEST_4_TEST_OFFSET = 0;
        constexpr   int TEST_4_TEST_RESET = 0x0;
        // Definitions for PORT_rev0::REV_RST_4
        constexpr  XDB::REG_ADDR_TYPE REV_RST_4 = 0x181;
        constexpr   XDB::REG_MASK_TYPE REV_RST_4_RESET = 0x8000;
        constexpr   int REV_RST_4_RESET_OFFSET = 15;
        constexpr   int REV_RST_4_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_4_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_4_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_4_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_4_UFMCLK = 0x2000;
        constexpr   int REV_RST_4_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_4_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_4_MODTYPE = 0x700;
        constexpr   int REV_RST_4_MODTYPE_OFFSET = 8;
        constexpr   int REV_RST_4_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_4_REV = 0xff;
        constexpr   int REV_RST_4_REV_OFFSET = 0;
        constexpr   int REV_RST_4_REV_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_CSR_4
        constexpr  XDB::REG_ADDR_TYPE UFM_CSR_4 = 0x182;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_4_UFM_BUSY = 0x8000;
        constexpr   int UFM_CSR_4_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_CSR_4_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_4_UFM_DV = 0x4000;
        constexpr   int UFM_CSR_4_UFM_DV_OFFSET = 14;
        constexpr   int UFM_CSR_4_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_4_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_CSR_4_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_CSR_4_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_4_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_CSR_4_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_CSR_4_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_4_UFM_ER_REQ = 0x800;
        constexpr   int UFM_CSR_4_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_CSR_4_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_4_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_CSR_4_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_CSR_4_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_4_UFM_ADDR = 0x1ff;
        constexpr   int UFM_CSR_4_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_CSR_4_UFM_ADDR_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_WR_4
        constexpr  XDB::REG_ADDR_TYPE UFM_WR_4 = 0x183;
        constexpr   XDB::REG_MASK_TYPE UFM_WR_4_UFM_WDAT = 0xffff;
        constexpr   int UFM_WR_4_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WR_4_UFM_WDAT_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_RD_4
        constexpr  XDB::REG_ADDR_TYPE UFM_RD_4 = 0x184;
        constexpr   XDB::REG_MASK_TYPE UFM_RD_4_RDAT = 0xffff;
        constexpr   int UFM_RD_4_RDAT_OFFSET = 0;
        constexpr   int UFM_RD_4_RDAT_RESET = 0x0;
        // Definitions for PORT_rev0::ATTEN_4
        constexpr  XDB::REG_ADDR_TYPE ATTEN_4 = 0x185;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN2_LE = 0x200;
        constexpr   int ATTEN_4_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_4_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN1_LE = 0x100;
        constexpr   int ATTEN_4_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_4_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_4_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_4_ATEN_DAT_RESET = 0x0;
        // Definitions for PORT_rev0::DET_ENA_4
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_4 = 0x186;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_4_DET_WE = 0x20;
        constexpr   int DET_ENA_4_DET_WE_OFFSET = 5;
        constexpr   int DET_ENA_4_DET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_4_DET_2 = 0x10;
        constexpr   int DET_ENA_4_DET_2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_4_DET_1 = 0x1;
        constexpr   int DET_ENA_4_DET_1_OFFSET = 0;
        constexpr   int DET_ENA_4_DET_1_RESET = 0x0;
        // Definitions for PORT_rev0::PWR_ENA_4
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_4 = 0x188;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_10V_CH2_IF_WE = 0x80;
        constexpr   int PWR_ENA_4_10V_CH2_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_4_10V_CH2_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_10V_CH2_IF = 0x40;
        constexpr   int PWR_ENA_4_10V_CH2_IF_OFFSET = 6;
        constexpr   int PWR_ENA_4_10V_CH2_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_4P5V_CH2_WE = 0x20;
        constexpr   int PWR_ENA_4_4P5V_CH2_WE_OFFSET = 5;
        constexpr   int PWR_ENA_4_4P5V_CH2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_4P5V_CH2 = 0x10;
        constexpr   int PWR_ENA_4_4P5V_CH2_OFFSET = 4;
        constexpr   int PWR_ENA_4_4P5V_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_10V_CH1_IF_WE = 0x8;
        constexpr   int PWR_ENA_4_10V_CH1_IF_WE_OFFSET = 3;
        constexpr   int PWR_ENA_4_10V_CH1_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_10V_CH1_IF = 0x4;
        constexpr   int PWR_ENA_4_10V_CH1_IF_OFFSET = 2;
        constexpr   int PWR_ENA_4_10V_CH1_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_4P5V_CH1_WE = 0x2;
        constexpr   int PWR_ENA_4_4P5V_CH1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_4_4P5V_CH1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_4P5V_CH1 = 0x1;
        constexpr   int PWR_ENA_4_4P5V_CH1_OFFSET = 0;
        constexpr   int PWR_ENA_4_4P5V_CH1_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_CSR_4
        constexpr  XDB::REG_ADDR_TYPE ADC_CSR_4 = 0x189;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_4_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CSR_4_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CSR_4_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_4_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CSR_4_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CSR_4_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_4_CHAN_SEL = 0x380;
        constexpr   int ADC_CSR_4_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CSR_4_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_4_BANDWIDTH = 0x40;
        constexpr   int ADC_CSR_4_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CSR_4_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_4_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CSR_4_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CSR_4_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_4_SEQUENCER = 0x6;
        constexpr   int ADC_CSR_4_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CSR_4_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_4_READ_CONFIG = 0x1;
        constexpr   int ADC_CSR_4_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CSR_4_READ_CONFIG_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_DATA_4
        constexpr  XDB::REG_ADDR_TYPE ADC_DATA_4 = 0x18a;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_4_SOFTINIT = 0x8000;
        constexpr   int ADC_DATA_4_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DATA_4_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_4_DATVAL = 0x4000;
        constexpr   int ADC_DATA_4_DATVAL_OFFSET = 14;
        constexpr   int ADC_DATA_4_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_4_DATA = 0x3fff;
        constexpr   int ADC_DATA_4_DATA_OFFSET = 0;
        constexpr   int ADC_DATA_4_DATA_RESET = 0x0;
        // Definitions for PORT_rev0::FILT_SEL_4
        constexpr  XDB::REG_ADDR_TYPE FILT_SEL_4 = 0x197;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_4_IF1_WE = 0x200;
        constexpr   int FILT_SEL_4_IF1_WE_OFFSET = 9;
        constexpr   int FILT_SEL_4_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_4_P2_AV2 = 0x100;
        constexpr   int FILT_SEL_4_P2_AV2_OFFSET = 8;
        constexpr   int FILT_SEL_4_P2_AV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_4_P2_AV1 = 0x80;
        constexpr   int FILT_SEL_4_P2_AV1_OFFSET = 7;
        constexpr   int FILT_SEL_4_P2_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_4_P2_BV2 = 0x40;
        constexpr   int FILT_SEL_4_P2_BV2_OFFSET = 6;
        constexpr   int FILT_SEL_4_P2_BV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_4_P2_BV1 = 0x20;
        constexpr   int FILT_SEL_4_P2_BV1_OFFSET = 5;
        constexpr   int FILT_SEL_4_P2_BV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_4_IF0_WE = 0x10;
        constexpr   int FILT_SEL_4_IF0_WE_OFFSET = 4;
        constexpr   int FILT_SEL_4_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_4_P1_AV2 = 0x8;
        constexpr   int FILT_SEL_4_P1_AV2_OFFSET = 3;
        constexpr   int FILT_SEL_4_P1_AV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_4_P1_AV1 = 0x4;
        constexpr   int FILT_SEL_4_P1_AV1_OFFSET = 2;
        constexpr   int FILT_SEL_4_P1_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_4_P1_BV2 = 0x2;
        constexpr   int FILT_SEL_4_P1_BV2_OFFSET = 1;
        constexpr   int FILT_SEL_4_P1_BV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_4_P1_BV1 = 0x1;
        constexpr   int FILT_SEL_4_P1_BV1_OFFSET = 0;
        constexpr   int FILT_SEL_4_P1_BV1_RESET = 0x1;
        // Definitions for PORT_rev0::DIGIPOT0_4
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0_4 = 0x198;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_4_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_4_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_4_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_4_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_4_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_4_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_4_SCALE = 0xff;
        constexpr   int DIGIPOT0_4_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_4_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::DIGIPOT1_4
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1_4 = 0x199;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_4_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_4_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_4_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_4_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_4_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_4_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_4_SCALE = 0xff;
        constexpr   int DIGIPOT1_4_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_4_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::ANA_MUX_4
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_4 = 0x19a;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_C_WE = 0x4000;
        constexpr   int ANA_MUX_4_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_4_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_ENA_C = 0x2000;
        constexpr   int ANA_MUX_4_ENA_C_OFFSET = 13;
        constexpr   int ANA_MUX_4_ENA_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_A_C = 0x1c00;
        constexpr   int ANA_MUX_4_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_4_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_B_WE = 0x200;
        constexpr   int ANA_MUX_4_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_4_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_ENA_B = 0x100;
        constexpr   int ANA_MUX_4_ENA_B_OFFSET = 8;
        constexpr   int ANA_MUX_4_ENA_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_A_B = 0xe0;
        constexpr   int ANA_MUX_4_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_4_A_B_RESET = 0x0;
        // Definitions for PORT_rev0::EEPROM_4
        constexpr  XDB::REG_ADDR_TYPE EEPROM_4 = 0x19f;
        constexpr   XDB::REG_MASK_TYPE EEPROM_4_SCL = 0x2;
        constexpr   int EEPROM_4_SCL_OFFSET = 1;
        constexpr   int EEPROM_4_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_4_SDA = 0x1;
        constexpr   int EEPROM_4_SDA_OFFSET = 0;
        constexpr   int EEPROM_4_SDA_RESET = 0x0;
      // End Module PORT
      // Begin Module PORT
        // Definitions for PORT_rev0::TEST_5
        constexpr  XDB::REG_ADDR_TYPE TEST_5 = 0x1a0;
        constexpr   XDB::REG_MASK_TYPE TEST_5_TEST = 0xffff;
        constexpr   int TEST_5_TEST_OFFSET = 0;
        constexpr   int TEST_5_TEST_RESET = 0x0;
        // Definitions for PORT_rev0::REV_RST_5
        constexpr  XDB::REG_ADDR_TYPE REV_RST_5 = 0x1a1;
        constexpr   XDB::REG_MASK_TYPE REV_RST_5_RESET = 0x8000;
        constexpr   int REV_RST_5_RESET_OFFSET = 15;
        constexpr   int REV_RST_5_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_5_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_5_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_5_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_5_UFMCLK = 0x2000;
        constexpr   int REV_RST_5_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_5_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_5_MODTYPE = 0x700;
        constexpr   int REV_RST_5_MODTYPE_OFFSET = 8;
        constexpr   int REV_RST_5_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_5_REV = 0xff;
        constexpr   int REV_RST_5_REV_OFFSET = 0;
        constexpr   int REV_RST_5_REV_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_CSR_5
        constexpr  XDB::REG_ADDR_TYPE UFM_CSR_5 = 0x1a2;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_5_UFM_BUSY = 0x8000;
        constexpr   int UFM_CSR_5_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_CSR_5_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_5_UFM_DV = 0x4000;
        constexpr   int UFM_CSR_5_UFM_DV_OFFSET = 14;
        constexpr   int UFM_CSR_5_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_5_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_CSR_5_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_CSR_5_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_5_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_CSR_5_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_CSR_5_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_5_UFM_ER_REQ = 0x800;
        constexpr   int UFM_CSR_5_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_CSR_5_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_5_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_CSR_5_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_CSR_5_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_5_UFM_ADDR = 0x1ff;
        constexpr   int UFM_CSR_5_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_CSR_5_UFM_ADDR_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_WR_5
        constexpr  XDB::REG_ADDR_TYPE UFM_WR_5 = 0x1a3;
        constexpr   XDB::REG_MASK_TYPE UFM_WR_5_UFM_WDAT = 0xffff;
        constexpr   int UFM_WR_5_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WR_5_UFM_WDAT_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_RD_5
        constexpr  XDB::REG_ADDR_TYPE UFM_RD_5 = 0x1a4;
        constexpr   XDB::REG_MASK_TYPE UFM_RD_5_RDAT = 0xffff;
        constexpr   int UFM_RD_5_RDAT_OFFSET = 0;
        constexpr   int UFM_RD_5_RDAT_RESET = 0x0;
        // Definitions for PORT_rev0::ATTEN_5
        constexpr  XDB::REG_ADDR_TYPE ATTEN_5 = 0x1a5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN2_LE = 0x200;
        constexpr   int ATTEN_5_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_5_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN1_LE = 0x100;
        constexpr   int ATTEN_5_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_5_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_5_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_5_ATEN_DAT_RESET = 0x0;
        // Definitions for PORT_rev0::DET_ENA_5
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_5 = 0x1a6;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_5_DET_WE = 0x20;
        constexpr   int DET_ENA_5_DET_WE_OFFSET = 5;
        constexpr   int DET_ENA_5_DET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_5_DET_2 = 0x10;
        constexpr   int DET_ENA_5_DET_2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_5_DET_1 = 0x1;
        constexpr   int DET_ENA_5_DET_1_OFFSET = 0;
        constexpr   int DET_ENA_5_DET_1_RESET = 0x0;
        // Definitions for PORT_rev0::PWR_ENA_5
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_5 = 0x1a8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_10V_CH2_IF_WE = 0x80;
        constexpr   int PWR_ENA_5_10V_CH2_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_5_10V_CH2_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_10V_CH2_IF = 0x40;
        constexpr   int PWR_ENA_5_10V_CH2_IF_OFFSET = 6;
        constexpr   int PWR_ENA_5_10V_CH2_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_4P5V_CH2_WE = 0x20;
        constexpr   int PWR_ENA_5_4P5V_CH2_WE_OFFSET = 5;
        constexpr   int PWR_ENA_5_4P5V_CH2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_4P5V_CH2 = 0x10;
        constexpr   int PWR_ENA_5_4P5V_CH2_OFFSET = 4;
        constexpr   int PWR_ENA_5_4P5V_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_10V_CH1_IF_WE = 0x8;
        constexpr   int PWR_ENA_5_10V_CH1_IF_WE_OFFSET = 3;
        constexpr   int PWR_ENA_5_10V_CH1_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_10V_CH1_IF = 0x4;
        constexpr   int PWR_ENA_5_10V_CH1_IF_OFFSET = 2;
        constexpr   int PWR_ENA_5_10V_CH1_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_4P5V_CH1_WE = 0x2;
        constexpr   int PWR_ENA_5_4P5V_CH1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_5_4P5V_CH1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_4P5V_CH1 = 0x1;
        constexpr   int PWR_ENA_5_4P5V_CH1_OFFSET = 0;
        constexpr   int PWR_ENA_5_4P5V_CH1_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_CSR_5
        constexpr  XDB::REG_ADDR_TYPE ADC_CSR_5 = 0x1a9;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_5_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CSR_5_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CSR_5_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_5_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CSR_5_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CSR_5_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_5_CHAN_SEL = 0x380;
        constexpr   int ADC_CSR_5_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CSR_5_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_5_BANDWIDTH = 0x40;
        constexpr   int ADC_CSR_5_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CSR_5_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_5_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CSR_5_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CSR_5_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_5_SEQUENCER = 0x6;
        constexpr   int ADC_CSR_5_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CSR_5_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_5_READ_CONFIG = 0x1;
        constexpr   int ADC_CSR_5_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CSR_5_READ_CONFIG_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_DATA_5
        constexpr  XDB::REG_ADDR_TYPE ADC_DATA_5 = 0x1aa;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_5_SOFTINIT = 0x8000;
        constexpr   int ADC_DATA_5_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DATA_5_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_5_DATVAL = 0x4000;
        constexpr   int ADC_DATA_5_DATVAL_OFFSET = 14;
        constexpr   int ADC_DATA_5_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_5_DATA = 0x3fff;
        constexpr   int ADC_DATA_5_DATA_OFFSET = 0;
        constexpr   int ADC_DATA_5_DATA_RESET = 0x0;
        // Definitions for PORT_rev0::FILT_SEL_5
        constexpr  XDB::REG_ADDR_TYPE FILT_SEL_5 = 0x1b7;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_5_IF1_WE = 0x200;
        constexpr   int FILT_SEL_5_IF1_WE_OFFSET = 9;
        constexpr   int FILT_SEL_5_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_5_P2_AV2 = 0x100;
        constexpr   int FILT_SEL_5_P2_AV2_OFFSET = 8;
        constexpr   int FILT_SEL_5_P2_AV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_5_P2_AV1 = 0x80;
        constexpr   int FILT_SEL_5_P2_AV1_OFFSET = 7;
        constexpr   int FILT_SEL_5_P2_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_5_P2_BV2 = 0x40;
        constexpr   int FILT_SEL_5_P2_BV2_OFFSET = 6;
        constexpr   int FILT_SEL_5_P2_BV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_5_P2_BV1 = 0x20;
        constexpr   int FILT_SEL_5_P2_BV1_OFFSET = 5;
        constexpr   int FILT_SEL_5_P2_BV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_5_IF0_WE = 0x10;
        constexpr   int FILT_SEL_5_IF0_WE_OFFSET = 4;
        constexpr   int FILT_SEL_5_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_5_P1_AV2 = 0x8;
        constexpr   int FILT_SEL_5_P1_AV2_OFFSET = 3;
        constexpr   int FILT_SEL_5_P1_AV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_5_P1_AV1 = 0x4;
        constexpr   int FILT_SEL_5_P1_AV1_OFFSET = 2;
        constexpr   int FILT_SEL_5_P1_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_5_P1_BV2 = 0x2;
        constexpr   int FILT_SEL_5_P1_BV2_OFFSET = 1;
        constexpr   int FILT_SEL_5_P1_BV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_5_P1_BV1 = 0x1;
        constexpr   int FILT_SEL_5_P1_BV1_OFFSET = 0;
        constexpr   int FILT_SEL_5_P1_BV1_RESET = 0x1;
        // Definitions for PORT_rev0::DIGIPOT0_5
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0_5 = 0x1b8;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_5_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_5_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_5_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_5_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_5_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_5_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_5_SCALE = 0xff;
        constexpr   int DIGIPOT0_5_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_5_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::DIGIPOT1_5
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1_5 = 0x1b9;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_5_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_5_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_5_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_5_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_5_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_5_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_5_SCALE = 0xff;
        constexpr   int DIGIPOT1_5_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_5_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::ANA_MUX_5
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_5 = 0x1ba;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_C_WE = 0x4000;
        constexpr   int ANA_MUX_5_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_5_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_ENA_C = 0x2000;
        constexpr   int ANA_MUX_5_ENA_C_OFFSET = 13;
        constexpr   int ANA_MUX_5_ENA_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_A_C = 0x1c00;
        constexpr   int ANA_MUX_5_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_5_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_B_WE = 0x200;
        constexpr   int ANA_MUX_5_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_5_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_ENA_B = 0x100;
        constexpr   int ANA_MUX_5_ENA_B_OFFSET = 8;
        constexpr   int ANA_MUX_5_ENA_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_A_B = 0xe0;
        constexpr   int ANA_MUX_5_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_5_A_B_RESET = 0x0;
        // Definitions for PORT_rev0::EEPROM_5
        constexpr  XDB::REG_ADDR_TYPE EEPROM_5 = 0x1bf;
        constexpr   XDB::REG_MASK_TYPE EEPROM_5_SCL = 0x2;
        constexpr   int EEPROM_5_SCL_OFFSET = 1;
        constexpr   int EEPROM_5_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_5_SDA = 0x1;
        constexpr   int EEPROM_5_SDA_OFFSET = 0;
        constexpr   int EEPROM_5_SDA_RESET = 0x0;
        // End Module PORT
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("PORT");
            // Module PORT_BCAST
            myRegs.add(new XDB::RegisterInfo("ADC_CSR_BCAST", ADC_CSR_BCAST, 0, 0x3fbf));
            myRegs.add(new XDB::RegisterInfo("ADC_DATA_BCAST", ADC_DATA_BCAST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_BCAST", ANA_MUX_BCAST, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_BCAST_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_BCAST_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN_BCAST", ATTEN_BCAST, 0, 0x37f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_BCAST", DET_ENA_BCAST, 0, 0x21),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_BCAST_DET_WE), static_cast<unsigned int>(DET_ENA_BCAST_DET_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0_BCAST", DIGIPOT0_BCAST, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1_BCAST", DIGIPOT1_BCAST, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("EEPROM_BCAST", EEPROM_BCAST, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("FILT_SEL_BCAST", FILT_SEL_BCAST, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FILT_SEL_BCAST_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(FILT_SEL_BCAST_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_BCAST", PWR_ENA_BCAST, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_BCAST_10V_CH2_IF_WE), static_cast<unsigned int>(PWR_ENA_BCAST_10V_CH2_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_BCAST_4P5V_CH2_WE), static_cast<unsigned int>(PWR_ENA_BCAST_4P5V_CH2),
                           "WE", static_cast<unsigned int>(PWR_ENA_BCAST_10V_CH1_IF_WE), static_cast<unsigned int>(PWR_ENA_BCAST_10V_CH1_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_BCAST_4P5V_CH1_WE), static_cast<unsigned int>(PWR_ENA_BCAST_4P5V_CH1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RST_BCAST", REV_RST_BCAST, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_BCAST_RESET), static_cast<unsigned int>(REV_RST_BCAST_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_BCAST_UFMCLK_WE), static_cast<unsigned int>(REV_RST_BCAST_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_BCAST", TEST_BCAST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_CSR_BCAST", UFM_CSR_BCAST, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_CSR_BCAST_UFM_RD_REQ), static_cast<unsigned int>(UFM_CSR_BCAST_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_BCAST_UFM_WR_REQ), static_cast<unsigned int>(UFM_CSR_BCAST_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_BCAST_UFM_ER_REQ), static_cast<unsigned int>(UFM_CSR_BCAST_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_BCAST_UFM_ADDR_WE), static_cast<unsigned int>(UFM_CSR_BCAST_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RD_BCAST", UFM_RD_BCAST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_WR_BCAST", UFM_WR_BCAST, 0, 0xffff));
            // Module PORT_1
            myRegs.add(new XDB::RegisterInfo("ADC_CSR_1", ADC_CSR_1, 0, 0x3fbf));
            myRegs.add(new XDB::RegisterInfo("ADC_DATA_1", ADC_DATA_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_1", ANA_MUX_1, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_1_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_1_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN_1", ATTEN_1, 0, 0x37f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_1", DET_ENA_1, 0, 0x21),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_1_DET_WE), static_cast<unsigned int>(DET_ENA_1_DET_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0_1", DIGIPOT0_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1_1", DIGIPOT1_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("EEPROM_1", EEPROM_1, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("FILT_SEL_1", FILT_SEL_1, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FILT_SEL_1_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(FILT_SEL_1_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_1", PWR_ENA_1, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_1_10V_CH2_IF_WE), static_cast<unsigned int>(PWR_ENA_1_10V_CH2_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_4P5V_CH2_WE), static_cast<unsigned int>(PWR_ENA_1_4P5V_CH2),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_10V_CH1_IF_WE), static_cast<unsigned int>(PWR_ENA_1_10V_CH1_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_4P5V_CH1_WE), static_cast<unsigned int>(PWR_ENA_1_4P5V_CH1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RST_1", REV_RST_1, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_1_RESET), static_cast<unsigned int>(REV_RST_1_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_1_UFMCLK_WE), static_cast<unsigned int>(REV_RST_1_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_1", TEST_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_CSR_1", UFM_CSR_1, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_CSR_1_UFM_RD_REQ), static_cast<unsigned int>(UFM_CSR_1_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_1_UFM_WR_REQ), static_cast<unsigned int>(UFM_CSR_1_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_1_UFM_ER_REQ), static_cast<unsigned int>(UFM_CSR_1_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_1_UFM_ADDR_WE), static_cast<unsigned int>(UFM_CSR_1_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RD_1", UFM_RD_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_WR_1", UFM_WR_1, 0, 0xffff));
            // Module PORT_2
            myRegs.add(new XDB::RegisterInfo("ADC_CSR_2", ADC_CSR_2, 0, 0x3fbf));
            myRegs.add(new XDB::RegisterInfo("ADC_DATA_2", ADC_DATA_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_2", ANA_MUX_2, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_2_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_2_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN_2", ATTEN_2, 0, 0x37f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_2", DET_ENA_2, 0, 0x21),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_2_DET_WE), static_cast<unsigned int>(DET_ENA_2_DET_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0_2", DIGIPOT0_2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1_2", DIGIPOT1_2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("EEPROM_2", EEPROM_2, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("FILT_SEL_2", FILT_SEL_2, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FILT_SEL_2_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(FILT_SEL_2_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_2", PWR_ENA_2, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_2_10V_CH2_IF_WE), static_cast<unsigned int>(PWR_ENA_2_10V_CH2_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_4P5V_CH2_WE), static_cast<unsigned int>(PWR_ENA_2_4P5V_CH2),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_10V_CH1_IF_WE), static_cast<unsigned int>(PWR_ENA_2_10V_CH1_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_4P5V_CH1_WE), static_cast<unsigned int>(PWR_ENA_2_4P5V_CH1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RST_2", REV_RST_2, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_2_RESET), static_cast<unsigned int>(REV_RST_2_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_2_UFMCLK_WE), static_cast<unsigned int>(REV_RST_2_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_2", TEST_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_CSR_2", UFM_CSR_2, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_CSR_2_UFM_RD_REQ), static_cast<unsigned int>(UFM_CSR_2_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_2_UFM_WR_REQ), static_cast<unsigned int>(UFM_CSR_2_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_2_UFM_ER_REQ), static_cast<unsigned int>(UFM_CSR_2_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_2_UFM_ADDR_WE), static_cast<unsigned int>(UFM_CSR_2_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RD_2", UFM_RD_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_WR_2", UFM_WR_2, 0, 0xffff));
            // Module PORT_4
            myRegs.add(new XDB::RegisterInfo("ADC_CSR_4", ADC_CSR_4, 0, 0x3fbf));
            myRegs.add(new XDB::RegisterInfo("ADC_DATA_4", ADC_DATA_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_4", ANA_MUX_4, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_4_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_4_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN_4", ATTEN_4, 0, 0x37f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_4", DET_ENA_4, 0, 0x21),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_4_DET_WE), static_cast<unsigned int>(DET_ENA_4_DET_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0_4", DIGIPOT0_4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1_4", DIGIPOT1_4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("EEPROM_4", EEPROM_4, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("FILT_SEL_4", FILT_SEL_4, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FILT_SEL_4_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(FILT_SEL_4_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_4", PWR_ENA_4, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_4_10V_CH2_IF_WE), static_cast<unsigned int>(PWR_ENA_4_10V_CH2_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_4_4P5V_CH2_WE), static_cast<unsigned int>(PWR_ENA_4_4P5V_CH2),
                           "WE", static_cast<unsigned int>(PWR_ENA_4_10V_CH1_IF_WE), static_cast<unsigned int>(PWR_ENA_4_10V_CH1_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_4_4P5V_CH1_WE), static_cast<unsigned int>(PWR_ENA_4_4P5V_CH1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RST_4", REV_RST_4, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_4_RESET), static_cast<unsigned int>(REV_RST_4_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_4_UFMCLK_WE), static_cast<unsigned int>(REV_RST_4_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_4", TEST_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_CSR_4", UFM_CSR_4, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_CSR_4_UFM_RD_REQ), static_cast<unsigned int>(UFM_CSR_4_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_4_UFM_WR_REQ), static_cast<unsigned int>(UFM_CSR_4_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_4_UFM_ER_REQ), static_cast<unsigned int>(UFM_CSR_4_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_4_UFM_ADDR_WE), static_cast<unsigned int>(UFM_CSR_4_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RD_4", UFM_RD_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_WR_4", UFM_WR_4, 0, 0xffff));
            // Module PORT_5
            myRegs.add(new XDB::RegisterInfo("ADC_CSR_5", ADC_CSR_5, 0, 0x3fbf));
            myRegs.add(new XDB::RegisterInfo("ADC_DATA_5", ADC_DATA_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_5", ANA_MUX_5, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_5_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_5_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN_5", ATTEN_5, 0, 0x37f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_5", DET_ENA_5, 0, 0x21),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_5_DET_WE), static_cast<unsigned int>(DET_ENA_5_DET_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0_5", DIGIPOT0_5, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1_5", DIGIPOT1_5, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("EEPROM_5", EEPROM_5, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("FILT_SEL_5", FILT_SEL_5, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FILT_SEL_5_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(FILT_SEL_5_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_5", PWR_ENA_5, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_5_10V_CH2_IF_WE), static_cast<unsigned int>(PWR_ENA_5_10V_CH2_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_5_4P5V_CH2_WE), static_cast<unsigned int>(PWR_ENA_5_4P5V_CH2),
                           "WE", static_cast<unsigned int>(PWR_ENA_5_10V_CH1_IF_WE), static_cast<unsigned int>(PWR_ENA_5_10V_CH1_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_5_4P5V_CH1_WE), static_cast<unsigned int>(PWR_ENA_5_4P5V_CH1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RST_5", REV_RST_5, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_5_RESET), static_cast<unsigned int>(REV_RST_5_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_5_UFMCLK_WE), static_cast<unsigned int>(REV_RST_5_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_5", TEST_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_CSR_5", UFM_CSR_5, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_CSR_5_UFM_RD_REQ), static_cast<unsigned int>(UFM_CSR_5_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_5_UFM_WR_REQ), static_cast<unsigned int>(UFM_CSR_5_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_5_UFM_ER_REQ), static_cast<unsigned int>(UFM_CSR_5_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_5_UFM_ADDR_WE), static_cast<unsigned int>(UFM_CSR_5_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RD_5", UFM_RD_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_WR_5", UFM_WR_5, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End PORT

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        MSB::installRegTable(tbl);

        PORT::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
    namespace MOD_ONLY {
      namespace PORT { 
     // Begin Module PORT
        // Definitions for PORT_rev0::TEST
        constexpr  XDB::REG_ADDR_TYPE TEST = 0x0;
        constexpr   XDB::REG_MASK_TYPE TEST_TEST = 0xffff;
        constexpr   int TEST_TEST_OFFSET = 0;
        constexpr   int TEST_TEST_RESET = 0x0;
        // Definitions for PORT_rev0::REV_RST
        constexpr  XDB::REG_ADDR_TYPE REV_RST = 0x1;
        constexpr   XDB::REG_MASK_TYPE REV_RST_RESET = 0x8000;
        constexpr   int REV_RST_RESET_OFFSET = 15;
        constexpr   int REV_RST_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_UFMCLK = 0x2000;
        constexpr   int REV_RST_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_MODTYPE = 0x700;
        constexpr   int REV_RST_MODTYPE_OFFSET = 8;
        constexpr   int REV_RST_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_REV = 0xff;
        constexpr   int REV_RST_REV_OFFSET = 0;
        constexpr   int REV_RST_REV_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_CSR
        constexpr  XDB::REG_ADDR_TYPE UFM_CSR = 0x2;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_UFM_BUSY = 0x8000;
        constexpr   int UFM_CSR_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_CSR_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_UFM_DV = 0x4000;
        constexpr   int UFM_CSR_UFM_DV_OFFSET = 14;
        constexpr   int UFM_CSR_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_CSR_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_CSR_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_CSR_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_CSR_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_UFM_ER_REQ = 0x800;
        constexpr   int UFM_CSR_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_CSR_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_CSR_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_CSR_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_CSR_UFM_ADDR = 0x1ff;
        constexpr   int UFM_CSR_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_CSR_UFM_ADDR_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_WR
        constexpr  XDB::REG_ADDR_TYPE UFM_WR = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WR_UFM_WDAT = 0xffff;
        constexpr   int UFM_WR_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WR_UFM_WDAT_RESET = 0x0;
        // Definitions for PORT_rev0::UFM_RD
        constexpr  XDB::REG_ADDR_TYPE UFM_RD = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RD_RDAT = 0xffff;
        constexpr   int UFM_RD_RDAT_OFFSET = 0;
        constexpr   int UFM_RD_RDAT_RESET = 0x0;
        // Definitions for PORT_rev0::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN2_LE = 0x200;
        constexpr   int ATTEN_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN1_LE = 0x100;
        constexpr   int ATTEN_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_ATEN_DAT_RESET = 0x0;
        // Definitions for PORT_rev0::DET_ENA
        constexpr  XDB::REG_ADDR_TYPE DET_ENA = 0x6;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DET_WE = 0x20;
        constexpr   int DET_ENA_DET_WE_OFFSET = 5;
        constexpr   int DET_ENA_DET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DET_2 = 0x10;
        constexpr   int DET_ENA_DET_2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DET_1 = 0x1;
        constexpr   int DET_ENA_DET_1_OFFSET = 0;
        constexpr   int DET_ENA_DET_1_RESET = 0x0;
        // Definitions for PORT_rev0::PWR_ENA
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA = 0x8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_10V_CH2_IF_WE = 0x80;
        constexpr   int PWR_ENA_10V_CH2_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_10V_CH2_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_10V_CH2_IF = 0x40;
        constexpr   int PWR_ENA_10V_CH2_IF_OFFSET = 6;
        constexpr   int PWR_ENA_10V_CH2_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4P5V_CH2_WE = 0x20;
        constexpr   int PWR_ENA_4P5V_CH2_WE_OFFSET = 5;
        constexpr   int PWR_ENA_4P5V_CH2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4P5V_CH2 = 0x10;
        constexpr   int PWR_ENA_4P5V_CH2_OFFSET = 4;
        constexpr   int PWR_ENA_4P5V_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_10V_CH1_IF_WE = 0x8;
        constexpr   int PWR_ENA_10V_CH1_IF_WE_OFFSET = 3;
        constexpr   int PWR_ENA_10V_CH1_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_10V_CH1_IF = 0x4;
        constexpr   int PWR_ENA_10V_CH1_IF_OFFSET = 2;
        constexpr   int PWR_ENA_10V_CH1_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4P5V_CH1_WE = 0x2;
        constexpr   int PWR_ENA_4P5V_CH1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_4P5V_CH1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4P5V_CH1 = 0x1;
        constexpr   int PWR_ENA_4P5V_CH1_OFFSET = 0;
        constexpr   int PWR_ENA_4P5V_CH1_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_CSR
        constexpr  XDB::REG_ADDR_TYPE ADC_CSR = 0x9;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CSR_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CSR_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CSR_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CSR_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_CHAN_SEL = 0x380;
        constexpr   int ADC_CSR_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CSR_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_BANDWIDTH = 0x40;
        constexpr   int ADC_CSR_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CSR_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CSR_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CSR_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_SEQUENCER = 0x6;
        constexpr   int ADC_CSR_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CSR_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_READ_CONFIG = 0x1;
        constexpr   int ADC_CSR_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CSR_READ_CONFIG_RESET = 0x0;
        // Definitions for PORT_rev0::ADC_DATA
        constexpr  XDB::REG_ADDR_TYPE ADC_DATA = 0xa;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_SOFTINIT = 0x8000;
        constexpr   int ADC_DATA_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DATA_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_DATVAL = 0x4000;
        constexpr   int ADC_DATA_DATVAL_OFFSET = 14;
        constexpr   int ADC_DATA_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_DATA = 0x3fff;
        constexpr   int ADC_DATA_DATA_OFFSET = 0;
        constexpr   int ADC_DATA_DATA_RESET = 0x0;
        // Definitions for PORT_rev0::FILT_SEL
        constexpr  XDB::REG_ADDR_TYPE FILT_SEL = 0x17;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_IF1_WE = 0x200;
        constexpr   int FILT_SEL_IF1_WE_OFFSET = 9;
        constexpr   int FILT_SEL_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_P2_AV2 = 0x100;
        constexpr   int FILT_SEL_P2_AV2_OFFSET = 8;
        constexpr   int FILT_SEL_P2_AV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_P2_AV1 = 0x80;
        constexpr   int FILT_SEL_P2_AV1_OFFSET = 7;
        constexpr   int FILT_SEL_P2_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_P2_BV2 = 0x40;
        constexpr   int FILT_SEL_P2_BV2_OFFSET = 6;
        constexpr   int FILT_SEL_P2_BV2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_P2_BV1 = 0x20;
        constexpr   int FILT_SEL_P2_BV1_OFFSET = 5;
        constexpr   int FILT_SEL_P2_BV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_IF0_WE = 0x10;
        constexpr   int FILT_SEL_IF0_WE_OFFSET = 4;
        constexpr   int FILT_SEL_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_P1_AV2 = 0x8;
        constexpr   int FILT_SEL_P1_AV2_OFFSET = 3;
        constexpr   int FILT_SEL_P1_AV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_P1_AV1 = 0x4;
        constexpr   int FILT_SEL_P1_AV1_OFFSET = 2;
        constexpr   int FILT_SEL_P1_AV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_P1_BV2 = 0x2;
        constexpr   int FILT_SEL_P1_BV2_OFFSET = 1;
        constexpr   int FILT_SEL_P1_BV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FILT_SEL_P1_BV1 = 0x1;
        constexpr   int FILT_SEL_P1_BV1_OFFSET = 0;
        constexpr   int FILT_SEL_P1_BV1_RESET = 0x1;
        // Definitions for PORT_rev0::DIGIPOT0
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0 = 0x18;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_SCALE = 0xff;
        constexpr   int DIGIPOT0_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::DIGIPOT1
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1 = 0x19;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_SCALE = 0xff;
        constexpr   int DIGIPOT1_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_SCALE_RESET = 0x0;
        // Definitions for PORT_rev0::ANA_MUX
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX = 0x1a;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_C_WE = 0x4000;
        constexpr   int ANA_MUX_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_ENA_C = 0x2000;
        constexpr   int ANA_MUX_ENA_C_OFFSET = 13;
        constexpr   int ANA_MUX_ENA_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_A_C = 0x1c00;
        constexpr   int ANA_MUX_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_B_WE = 0x200;
        constexpr   int ANA_MUX_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_ENA_B = 0x100;
        constexpr   int ANA_MUX_ENA_B_OFFSET = 8;
        constexpr   int ANA_MUX_ENA_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_A_B = 0xe0;
        constexpr   int ANA_MUX_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_A_B_RESET = 0x0;
        // Definitions for PORT_rev0::EEPROM
        constexpr  XDB::REG_ADDR_TYPE EEPROM = 0x1f;
        constexpr   XDB::REG_MASK_TYPE EEPROM_SCL = 0x2;
        constexpr   int EEPROM_SCL_OFFSET = 1;
        constexpr   int EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_SDA = 0x1;
        constexpr   int EEPROM_SDA_OFFSET = 0;
        constexpr   int EEPROM_SDA_RESET = 0x0;
        // End Module PORT
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("PORT");
            // Module PORT
            myRegs.add(new XDB::RegisterInfo("ADC_CSR", ADC_CSR, 0, 0x3fbf));
            myRegs.add(new XDB::RegisterInfo("ADC_DATA", ADC_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX", ANA_MUX, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x37f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA", DET_ENA, 0, 0x21),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_DET_WE), static_cast<unsigned int>(DET_ENA_DET_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0", DIGIPOT0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1", DIGIPOT1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("EEPROM", EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("FILT_SEL", FILT_SEL, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FILT_SEL_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(FILT_SEL_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA", PWR_ENA, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_10V_CH2_IF_WE), static_cast<unsigned int>(PWR_ENA_10V_CH2_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_4P5V_CH2_WE), static_cast<unsigned int>(PWR_ENA_4P5V_CH2),
                           "WE", static_cast<unsigned int>(PWR_ENA_10V_CH1_IF_WE), static_cast<unsigned int>(PWR_ENA_10V_CH1_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_4P5V_CH1_WE), static_cast<unsigned int>(PWR_ENA_4P5V_CH1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RST", REV_RST, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_RESET), static_cast<unsigned int>(REV_RST_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_UFMCLK_WE), static_cast<unsigned int>(REV_RST_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST", TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_CSR", UFM_CSR, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_CSR_UFM_RD_REQ), static_cast<unsigned int>(UFM_CSR_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_UFM_WR_REQ), static_cast<unsigned int>(UFM_CSR_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_UFM_ER_REQ), static_cast<unsigned int>(UFM_CSR_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_CSR_UFM_ADDR_WE), static_cast<unsigned int>(UFM_CSR_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RD", UFM_RD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_WR", UFM_WR, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End PORT

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        PORT::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace MOD_ONLY
  } // namespace Xseries_HMM
} // namespace LTXC

#endif   // end of file
