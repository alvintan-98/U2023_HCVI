#if !defined(_PHX_HSI2x_H_)
#define _PHX_HSI2x_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_HSI2x {
    namespace SEG0 {
      namespace CPIN4 { 
     // Begin Module CPI_Seg0_Event
        // Definitions for CPI_Seg0_Event::EV3RATE0
        constexpr  XDB::REG_ADDR_TYPE EV3RATE0 = 0x2e0;
        constexpr   XDB::REG_MASK_TYPE EV3RATE0_FRC_WE = 0x80;
        constexpr   int EV3RATE0_FRC_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EV3RATE0_FRC = 0x40;
        constexpr   int EV3RATE0_FRC_OFFSET = 6;
        constexpr   int EV3RATE0_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV3RATE0_XDAT = 0x30;
        constexpr   int EV3RATE0_XDAT_OFFSET = 4;
        constexpr   int EV3RATE0_XDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV3RATE0_MSYNC_WE = 0x8;
        constexpr   int EV3RATE0_MSYNC_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE EV3RATE0_MSYNC = 0x4;
        constexpr   int EV3RATE0_MSYNC_OFFSET = 2;
        constexpr   int EV3RATE0_MSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV3RATE0_EN_WE = 0x2;
        constexpr   int EV3RATE0_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE EV3RATE0_EN = 0x1;
        constexpr   int EV3RATE0_EN_OFFSET = 0;
        constexpr   int EV3RATE0_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV4RATE0
        constexpr  XDB::REG_ADDR_TYPE EV4RATE0 = 0x2e4;
        constexpr   XDB::REG_MASK_TYPE EV4RATE0_FRC_WE = 0x80;
        constexpr   int EV4RATE0_FRC_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EV4RATE0_FRC = 0x40;
        constexpr   int EV4RATE0_FRC_OFFSET = 6;
        constexpr   int EV4RATE0_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV4RATE0_XDAT = 0x30;
        constexpr   int EV4RATE0_XDAT_OFFSET = 4;
        constexpr   int EV4RATE0_XDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV4RATE0_MSYNC_WE = 0x8;
        constexpr   int EV4RATE0_MSYNC_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE EV4RATE0_MSYNC = 0x4;
        constexpr   int EV4RATE0_MSYNC_OFFSET = 2;
        constexpr   int EV4RATE0_MSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV4RATE0_EN_WE = 0x2;
        constexpr   int EV4RATE0_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE EV4RATE0_EN = 0x1;
        constexpr   int EV4RATE0_EN_OFFSET = 0;
        constexpr   int EV4RATE0_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV3FRMCTR
        constexpr  XDB::REG_ADDR_TYPE EV3FRMCTR = 0x2e8;
        constexpr   XDB::REG_MASK_TYPE EV3FRMCTR_DAT = 0xffff;
        constexpr   int EV3FRMCTR_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EV4FRMCTR
        constexpr  XDB::REG_ADDR_TYPE EV4FRMCTR = 0x2ec;
        constexpr   XDB::REG_MASK_TYPE EV4FRMCTR_DAT = 0xffff;
        constexpr   int EV4FRMCTR_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EFAILXP
        constexpr  XDB::REG_ADDR_TYPE EFAILXP = 0x2f0;
        constexpr   XDB::REG_MASK_TYPE EFAILXP_FAIL3_MSK_WE = 0x10000000;
        constexpr   int EFAILXP_FAIL3_MSK_WE_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE EFAILXP_FAIL3_MSK = 0xf000000;
        constexpr   int EFAILXP_FAIL3_MSK_OFFSET = 24;
        constexpr   int EFAILXP_FAIL3_MSK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EFAILXP_FAIL2_MSK_WE = 0x100000;
        constexpr   int EFAILXP_FAIL2_MSK_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EFAILXP_FAIL2_MSK = 0xf0000;
        constexpr   int EFAILXP_FAIL2_MSK_OFFSET = 16;
        constexpr   int EFAILXP_FAIL2_MSK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EFAILXP_FAIL1_MSK_WE = 0x1000;
        constexpr   int EFAILXP_FAIL1_MSK_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE EFAILXP_FAIL1_MSK = 0xf00;
        constexpr   int EFAILXP_FAIL1_MSK_OFFSET = 8;
        constexpr   int EFAILXP_FAIL1_MSK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EFAILXP_FAIL0_MSK_WE = 0x10;
        constexpr   int EFAILXP_FAIL0_MSK_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE EFAILXP_FAIL0_MSK = 0xf;
        constexpr   int EFAILXP_FAIL0_MSK_OFFSET = 0;
        constexpr   int EFAILXP_FAIL0_MSK_RESET = 0xf;
        // Definitions for CPI_Seg0_Event::EFAILRTD
        constexpr  XDB::REG_ADDR_TYPE EFAILRTD = 0x2f4;
        constexpr   XDB::REG_MASK_TYPE EFAILRTD_RTD_WE = 0x8;
        constexpr   int EFAILRTD_RTD_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE EFAILRTD_RTD = 0x7;
        constexpr   int EFAILRTD_RTD_OFFSET = 0;
        constexpr   int EFAILRTD_RTD_RESET = 0x2;
        // Definitions for CPI_Seg0_Event::EV3DBG
        constexpr  XDB::REG_ADDR_TYPE EV3DBG = 0x2f8;
        constexpr   XDB::REG_MASK_TYPE EV3DBG_ALGN_EN = 0x80000000;
        constexpr   int EV3DBG_ALGN_EN_OFFSET = 31;
        constexpr   int EV3DBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV3DBG_FRC_WE = 0x40000000;
        constexpr   int EV3DBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EV3DBG_FRC = 0x20000000;
        constexpr   int EV3DBG_FRC_OFFSET = 29;
        constexpr   int EV3DBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV3DBG_XDAT = 0x1f800000;
        constexpr   int EV3DBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EV3DBG_FAIL = 0x300000;
        constexpr   int EV3DBG_FAIL_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EV3DBG_OPC = 0xf0000;
        constexpr   int EV3DBG_OPC_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EV3DBG_OPR = 0xff00;
        constexpr   int EV3DBG_OPR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EV3DBG_EV = 0xff;
        constexpr   int EV3DBG_EV_OFFSET = 0;
        constexpr   int EV3DBG_EV_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV4DBG
        constexpr  XDB::REG_ADDR_TYPE EV4DBG = 0x2fc;
        constexpr   XDB::REG_MASK_TYPE EV4DBG_ALGN_EN = 0x80000000;
        constexpr   int EV4DBG_ALGN_EN_OFFSET = 31;
        constexpr   int EV4DBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV4DBG_FRC_WE = 0x40000000;
        constexpr   int EV4DBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EV4DBG_FRC = 0x20000000;
        constexpr   int EV4DBG_FRC_OFFSET = 29;
        constexpr   int EV4DBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV4DBG_XDAT = 0x1f800000;
        constexpr   int EV4DBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EV4DBG_FAIL = 0x300000;
        constexpr   int EV4DBG_FAIL_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EV4DBG_OPC = 0xf0000;
        constexpr   int EV4DBG_OPC_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EV4DBG_OPR = 0xff00;
        constexpr   int EV4DBG_OPR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EV4DBG_EV = 0xff;
        constexpr   int EV4DBG_EV_OFFSET = 0;
        constexpr   int EV4DBG_EV_RESET = 0x0;
        // End Module CPI_Seg0_Event
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIN4");
            // Module CPI_Seg0_Event
            myRegs.add(new XDB::RegisterInfo("EFAILRTD", EFAILRTD, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EFAILRTD_RTD_WE), static_cast<unsigned int>(EFAILRTD_RTD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EFAILXP", EFAILXP, 0, 0x1f1f1f1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EFAILXP_FAIL3_MSK_WE), static_cast<unsigned int>(EFAILXP_FAIL3_MSK),
                           "WE", static_cast<unsigned int>(EFAILXP_FAIL2_MSK_WE), static_cast<unsigned int>(EFAILXP_FAIL2_MSK),
                           "WE", static_cast<unsigned int>(EFAILXP_FAIL1_MSK_WE), static_cast<unsigned int>(EFAILXP_FAIL1_MSK),
                           "WE", static_cast<unsigned int>(EFAILXP_FAIL0_MSK_WE), static_cast<unsigned int>(EFAILXP_FAIL0_MSK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV3DBG", EV3DBG, 0, 0xffbfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV3DBG_ALGN_EN), static_cast<unsigned int>(EV3DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV3DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV3DBG_FAIL), static_cast<unsigned int>(EV3DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV3DBG_OPC), static_cast<unsigned int>(EV3DBG_OPC),
                           "RC", static_cast<unsigned int>(EV3DBG_OPR), static_cast<unsigned int>(EV3DBG_OPR),
                           "RC", static_cast<unsigned int>(EV3DBG_EV), static_cast<unsigned int>(EV3DBG_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV3FRMCTR", EV3FRMCTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EV3RATE0", EV3RATE0, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EV3RATE0_FRC_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(EV3RATE0_MSYNC_WE), static_cast<unsigned int>(EV3RATE0_MSYNC),
                           "WE", static_cast<unsigned int>(EV3RATE0_EN_WE), static_cast<unsigned int>(EV3RATE0_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV4DBG", EV4DBG, 0, 0xffbfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV4DBG_ALGN_EN), static_cast<unsigned int>(EV4DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV4DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV4DBG_FAIL), static_cast<unsigned int>(EV4DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV4DBG_OPC), static_cast<unsigned int>(EV4DBG_OPC),
                           "RC", static_cast<unsigned int>(EV4DBG_OPR), static_cast<unsigned int>(EV4DBG_OPR),
                           "RC", static_cast<unsigned int>(EV4DBG_EV), static_cast<unsigned int>(EV4DBG_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV4FRMCTR", EV4FRMCTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EV4RATE0", EV4RATE0, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EV4RATE0_FRC_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(EV4RATE0_MSYNC_WE), static_cast<unsigned int>(EV4RATE0_MSYNC),
                           "WE", static_cast<unsigned int>(EV4RATE0_EN_WE), static_cast<unsigned int>(EV4RATE0_EN), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End CPIN4
      namespace CPIN { 
     // Begin Module CPI_Seg0_Event
        // Definitions for CPI_Seg0_Event::ETX_CSR
        constexpr  XDB::REG_ADDR_TYPE ETX_CSR = 0x200;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FDAT_WE = 0x40000000;
        constexpr   int ETX_CSR_FDAT_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FDAT = 0x3f000000;
        constexpr   int ETX_CSR_FDAT_OFFSET = 24;
        constexpr   int ETX_CSR_FDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FLDBG_WE = 0x100;
        constexpr   int ETX_CSR_FLDBG_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FLDBG = 0xc0;
        constexpr   int ETX_CSR_FLDBG_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_TXI_WE = 0x20;
        constexpr   int ETX_CSR_TXI_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_TXI = 0x10;
        constexpr   int ETX_CSR_TXI_OFFSET = 4;
        constexpr   int ETX_CSR_TXI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_PLLCK = 0x8;
        constexpr   int ETX_CSR_PLLCK_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_SRC_WE = 0x4;
        constexpr   int ETX_CSR_SRC_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_SRC = 0x3;
        constexpr   int ETX_CSR_SRC_OFFSET = 0;
        constexpr   int ETX_CSR_SRC_RESET = 0x1;
        // Definitions for CPI_Seg0_Event::ERX_CSR
        constexpr  XDB::REG_ADDR_TYPE ERX_CSR = 0x204;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_RXD = 0xfc000000;
        constexpr   int ERX_CSR_RXD_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_LP_WE = 0x2000000;
        constexpr   int ERX_CSR_LP_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_LP = 0x1000000;
        constexpr   int ERX_CSR_LP_OFFSET = 24;
        constexpr   int ERX_CSR_LP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_RPHS_WE = 0x800000;
        constexpr   int ERX_CSR_RPHS_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_RPHS = 0x600000;
        constexpr   int ERX_CSR_RPHS_OFFSET = 21;
        constexpr   int ERX_CSR_RPHS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_SM = 0x1f0000;
        constexpr   int ERX_CSR_SM_OFFSET = 16;
        constexpr   int ERX_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_PLLEN_WE = 0x8000;
        constexpr   int ERX_CSR_PLLEN_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_PLLEN = 0x4000;
        constexpr   int ERX_CSR_PLLEN_OFFSET = 14;
        constexpr   int ERX_CSR_PLLEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_EN_WE = 0x2000;
        constexpr   int ERX_CSR_EN_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_EN = 0x1000;
        constexpr   int ERX_CSR_EN_OFFSET = 12;
        constexpr   int ERX_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKR_WE = 0x800;
        constexpr   int ERX_CSR_CHKR_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKR_SOE = 0x400;
        constexpr   int ERX_CSR_CHKR_SOE_OFFSET = 10;
        constexpr   int ERX_CSR_CHKR_SOE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKR = 0x300;
        constexpr   int ERX_CSR_CHKR_OFFSET = 8;
        constexpr   int ERX_CSR_CHKR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKERR = 0x80;
        constexpr   int ERX_CSR_CHKERR_OFFSET = 7;
        constexpr   int ERX_CSR_CHKERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_APEND = 0x40;
        constexpr   int ERX_CSR_APEND_OFFSET = 6;
        constexpr   int ERX_CSR_APEND_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_ABUSY = 0x20;
        constexpr   int ERX_CSR_ABUSY_OFFSET = 5;
        constexpr   int ERX_CSR_ABUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_ADONE = 0x10;
        constexpr   int ERX_CSR_ADONE_OFFSET = 4;
        constexpr   int ERX_CSR_ADONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_AULCK = 0x8;
        constexpr   int ERX_CSR_AULCK_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_ALCK = 0x4;
        constexpr   int ERX_CSR_ALCK_OFFSET = 2;
        constexpr   int ERX_CSR_ALCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_AERR = 0x2;
        constexpr   int ERX_CSR_AERR_OFFSET = 1;
        constexpr   int ERX_CSR_AERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_LNKERR = 0x1;
        constexpr   int ERX_CSR_LNKERR_OFFSET = 0;
        constexpr   int ERX_CSR_LNKERR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EMSYNC_OP
        constexpr  XDB::REG_ADDR_TYPE EMSYNC_OP = 0x208;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_LMSYNC = 0x10000000;
        constexpr   int EMSYNC_OP_LMSYNC_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_LAST = 0xfff0000;
        constexpr   int EMSYNC_OP_LAST_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_DAT_WE = 0x1000;
        constexpr   int EMSYNC_OP_DAT_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_DAT = 0xfff;
        constexpr   int EMSYNC_OP_DAT_OFFSET = 0;
        constexpr   int EMSYNC_OP_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_SOC
        constexpr  XDB::REG_ADDR_TYPE ERX_SOC = 0x20c;
        constexpr   XDB::REG_MASK_TYPE ERX_SOC_DAT = 0x3ff;
        constexpr   int ERX_SOC_DAT_OFFSET = 0;
        constexpr   int ERX_SOC_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_ECTR
        constexpr  XDB::REG_ADDR_TYPE ERX_ECTR = 0x210;
        constexpr   XDB::REG_MASK_TYPE ERX_ECTR_OVF = 0x400;
        constexpr   int ERX_ECTR_OVF_OFFSET = 10;
        constexpr   int ERX_ECTR_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_ECTR_DAT = 0x3ff;
        constexpr   int ERX_ECTR_DAT_OFFSET = 0;
        constexpr   int ERX_ECTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_EDAT
        constexpr  XDB::REG_ADDR_TYPE ERX_EDAT = 0x214;
        constexpr   XDB::REG_MASK_TYPE ERX_EDAT_EXP = 0x3ffff000;
        constexpr   int ERX_EDAT_EXP_OFFSET = 12;
        constexpr   int ERX_EDAT_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_EDAT_ACT = 0xff;
        constexpr   int ERX_EDAT_ACT_OFFSET = 0;
        constexpr   int ERX_EDAT_ACT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETST_CSR
        constexpr  XDB::REG_ADDR_TYPE ETST_CSR = 0x218;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_FRC_ERR_WE = 0x8;
        constexpr   int ETST_CSR_FRC_ERR_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_FRC_ERR = 0x4;
        constexpr   int ETST_CSR_FRC_ERR_OFFSET = 2;
        constexpr   int ETST_CSR_FRC_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_START_WE = 0x2;
        constexpr   int ETST_CSR_START_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_START = 0x1;
        constexpr   int ETST_CSR_START_OFFSET = 0;
        constexpr   int ETST_CSR_START_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETPRBS
        constexpr  XDB::REG_ADDR_TYPE ETPRBS = 0x21c;
        constexpr   XDB::REG_MASK_TYPE ETPRBS_PAT = 0x3ffff;
        constexpr   int ETPRBS_PAT_OFFSET = 0;
        constexpr   int ETPRBS_PAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETFRCERR
        constexpr  XDB::REG_ADDR_TYPE ETFRCERR = 0x220;
        constexpr   XDB::REG_MASK_TYPE ETFRCERR_DAT = 0x3ffff;
        constexpr   int ETFRCERR_DAT_OFFSET = 0;
        constexpr   int ETFRCERR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETFRCXOR
        constexpr  XDB::REG_ADDR_TYPE ETFRCXOR = 0x224;
        constexpr   XDB::REG_MASK_TYPE ETFRCXOR_DAT = 0x3ffff;
        constexpr   int ETFRCXOR_DAT_OFFSET = 0;
        constexpr   int ETFRCXOR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ELOGTRG
        constexpr  XDB::REG_ADDR_TYPE ELOGTRG = 0x228;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SHRD_WE = 0x2000000;
        constexpr   int ELOGTRG_SHRD_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SHRD = 0x1000000;
        constexpr   int ELOGTRG_SHRD_OFFSET = 24;
        constexpr   int ELOGTRG_SHRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRG = 0x800000;
        constexpr   int ELOGTRG_TRG_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRGT_WE = 0x400000;
        constexpr   int ELOGTRG_TRGT_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRGT_EN = 0x200000;
        constexpr   int ELOGTRG_TRGT_EN_OFFSET = 21;
        constexpr   int ELOGTRG_TRGT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRGR_EN = 0x100000;
        constexpr   int ELOGTRG_TRGR_EN_OFFSET = 20;
        constexpr   int ELOGTRG_TRGR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_NOP_WE = 0x80000;
        constexpr   int ELOGTRG_NOP_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_NOP = 0x40000;
        constexpr   int ELOGTRG_NOP_OFFSET = 18;
        constexpr   int ELOGTRG_NOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_CRC = 0x20000;
        constexpr   int ELOGTRG_CRC_OFFSET = 17;
        constexpr   int ELOGTRG_CRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_CP_SZ_WE = 0x10000;
        constexpr   int ELOGTRG_CP_SZ_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_CP_SZ = 0x3fe0;
        constexpr   int ELOGTRG_CP_SZ_OFFSET = 5;
        constexpr   int ELOGTRG_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SEL_WE = 0x10;
        constexpr   int ELOGTRG_SEL_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_GBL = 0x8;
        constexpr   int ELOGTRG_GBL_OFFSET = 3;
        constexpr   int ELOGTRG_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SEL = 0x4;
        constexpr   int ELOGTRG_SEL_OFFSET = 2;
        constexpr   int ELOGTRG_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_EN_WE = 0x2;
        constexpr   int ELOGTRG_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_EN = 0x1;
        constexpr   int ELOGTRG_EN_OFFSET = 0;
        constexpr   int ELOGTRG_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Event::ELTRG_HO
        constexpr  XDB::REG_ADDR_TYPE ELTRG_HO = 0x230;
        constexpr   XDB::REG_MASK_TYPE ELTRG_HO_TCTR = 0xffff0000;
        constexpr   int ELTRG_HO_TCTR_OFFSET = 16;
        constexpr   int ELTRG_HO_TCTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELTRG_HO_TVAL = 0xffff;
        constexpr   int ELTRG_HO_TVAL_OFFSET = 0;
        constexpr   int ELTRG_HO_TVAL_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOG
        constexpr  XDB::REG_ADDR_TYPE ERXLOG = 0x238;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_DAT = 0xffffffff;
        constexpr   int ERXLOG_DAT_OFFSET = 0;
        constexpr   int ERXLOG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOG_P
        constexpr  XDB::REG_ADDR_TYPE ERXLOG_P = 0x23c;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_WADR_WE = 0x80000000;
        constexpr   int ERXLOG_P_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_WADR = 0x1ff0000;
        constexpr   int ERXLOG_P_WADR_OFFSET = 16;
        constexpr   int ERXLOG_P_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_ADR_WE = 0x8000;
        constexpr   int ERXLOG_P_ADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_ADR = 0x3ff;
        constexpr   int ERXLOG_P_ADR_OFFSET = 0;
        constexpr   int ERXLOG_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOGFTR
        constexpr  XDB::REG_ADDR_TYPE ERXLOGFTR = 0x240;
        constexpr   XDB::REG_MASK_TYPE ERXLOGFTR_DAT = 0x1fffff;
        constexpr   int ERXLOGFTR_DAT_OFFSET = 0;
        constexpr   int ERXLOGFTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLTRG
        constexpr  XDB::REG_ADDR_TYPE ERXLTRG = 0x244;
        constexpr   XDB::REG_MASK_TYPE ERXLTRG_DAT = 0x1fffff;
        constexpr   int ERXLTRG_DAT_OFFSET = 0;
        constexpr   int ERXLTRG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLTMSK
        constexpr  XDB::REG_ADDR_TYPE ERXLTMSK = 0x248;
        constexpr   XDB::REG_MASK_TYPE ERXLTMSK_DAT = 0x1fffff;
        constexpr   int ERXLTMSK_DAT_OFFSET = 0;
        constexpr   int ERXLTMSK_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOG
        constexpr  XDB::REG_ADDR_TYPE ETXLOG = 0x250;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_DAT = 0xffffffff;
        constexpr   int ETXLOG_DAT_OFFSET = 0;
        constexpr   int ETXLOG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOG_P
        constexpr  XDB::REG_ADDR_TYPE ETXLOG_P = 0x254;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_WADR_WE = 0x80000000;
        constexpr   int ETXLOG_P_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_WADR = 0x1ff0000;
        constexpr   int ETXLOG_P_WADR_OFFSET = 16;
        constexpr   int ETXLOG_P_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_ADR_WE = 0x8000;
        constexpr   int ETXLOG_P_ADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_ADR = 0x3ff;
        constexpr   int ETXLOG_P_ADR_OFFSET = 0;
        constexpr   int ETXLOG_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOGFTR
        constexpr  XDB::REG_ADDR_TYPE ETXLOGFTR = 0x258;
        constexpr   XDB::REG_MASK_TYPE ETXLOGFTR_DAT = 0xfffff;
        constexpr   int ETXLOGFTR_DAT_OFFSET = 0;
        constexpr   int ETXLOGFTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLTRG
        constexpr  XDB::REG_ADDR_TYPE ETXLTRG = 0x25c;
        constexpr   XDB::REG_MASK_TYPE ETXLTRG_DAT = 0xfffff;
        constexpr   int ETXLTRG_DAT_OFFSET = 0;
        constexpr   int ETXLTRG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLTMSK
        constexpr  XDB::REG_ADDR_TYPE ETXLTMSK = 0x260;
        constexpr   XDB::REG_MASK_TYPE ETXLTMSK_DAT = 0xfffff;
        constexpr   int ETXLTMSK_DAT_OFFSET = 0;
        constexpr   int ETXLTMSK_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV1DBG
        constexpr  XDB::REG_ADDR_TYPE EV1DBG = 0x264;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_ALGN_EN = 0x80000000;
        constexpr   int EV1DBG_ALGN_EN_OFFSET = 31;
        constexpr   int EV1DBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_FRC_WE = 0x40000000;
        constexpr   int EV1DBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_FRC = 0x20000000;
        constexpr   int EV1DBG_FRC_OFFSET = 29;
        constexpr   int EV1DBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_XDAT = 0x1f800000;
        constexpr   int EV1DBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_FAIL = 0x300000;
        constexpr   int EV1DBG_FAIL_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_OPC = 0xf0000;
        constexpr   int EV1DBG_OPC_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_OPR = 0xff00;
        constexpr   int EV1DBG_OPR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_EV = 0xff;
        constexpr   int EV1DBG_EV_OFFSET = 0;
        constexpr   int EV1DBG_EV_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV2DBG
        constexpr  XDB::REG_ADDR_TYPE EV2DBG = 0x268;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_ALGN_EN = 0x80000000;
        constexpr   int EV2DBG_ALGN_EN_OFFSET = 31;
        constexpr   int EV2DBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_FRC_WE = 0x40000000;
        constexpr   int EV2DBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_FRC = 0x20000000;
        constexpr   int EV2DBG_FRC_OFFSET = 29;
        constexpr   int EV2DBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_XDAT = 0x1f800000;
        constexpr   int EV2DBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_FAIL = 0x300000;
        constexpr   int EV2DBG_FAIL_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_OPC = 0xf0000;
        constexpr   int EV2DBG_OPC_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_OPR = 0xff00;
        constexpr   int EV2DBG_OPR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_EV = 0xff;
        constexpr   int EV2DBG_EV_OFFSET = 0;
        constexpr   int EV2DBG_EV_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::RTC
        constexpr  XDB::REG_ADDR_TYPE RTC = 0x26c;
        constexpr   XDB::REG_MASK_TYPE RTC_DAT = 0xfffff;
        constexpr   int RTC_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::ERTC
        constexpr  XDB::REG_ADDR_TYPE ERTC = 0x270;
        constexpr   XDB::REG_MASK_TYPE ERTC_DAT = 0x3ffffff;
        constexpr   int ERTC_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EVFRM_DBG
        constexpr  XDB::REG_ADDR_TYPE EVFRM_DBG = 0x274;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF4 = 0xf0000000;
        constexpr   int EVFRM_DBG_ISF4_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF3 = 0xf000000;
        constexpr   int EVFRM_DBG_ISF3_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF2 = 0xf00000;
        constexpr   int EVFRM_DBG_ISF2_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF1 = 0xf0000;
        constexpr   int EVFRM_DBG_ISF1_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID4 = 0xf000;
        constexpr   int EVFRM_DBG_ID4_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID3 = 0xf00;
        constexpr   int EVFRM_DBG_ID3_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID2 = 0xf0;
        constexpr   int EVFRM_DBG_ID2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID1 = 0xf;
        constexpr   int EVFRM_DBG_ID1_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EVDONE_DBG
        constexpr  XDB::REG_ADDR_TYPE EVDONE_DBG = 0x278;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD4 = 0xf0000000;
        constexpr   int EVDONE_DBG_ISD4_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD3 = 0xf000000;
        constexpr   int EVDONE_DBG_ISD3_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD2 = 0xf00000;
        constexpr   int EVDONE_DBG_ISD2_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD1 = 0xf0000;
        constexpr   int EVDONE_DBG_ISD1_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID4 = 0xf000;
        constexpr   int EVDONE_DBG_ID4_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID3 = 0xf00;
        constexpr   int EVDONE_DBG_ID3_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID2 = 0xf0;
        constexpr   int EVDONE_DBG_ID2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID1 = 0xf;
        constexpr   int EVDONE_DBG_ID1_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EV1FRMCTR
        constexpr  XDB::REG_ADDR_TYPE EV1FRMCTR = 0x27c;
        constexpr   XDB::REG_MASK_TYPE EV1FRMCTR_DAT = 0xffff;
        constexpr   int EV1FRMCTR_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EV2FRMCTR
        constexpr  XDB::REG_ADDR_TYPE EV2FRMCTR = 0x280;
        constexpr   XDB::REG_MASK_TYPE EV2FRMCTR_DAT = 0xffff;
        constexpr   int EV2FRMCTR_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EV1RATE0
        constexpr  XDB::REG_ADDR_TYPE EV1RATE0 = 0x284;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_FRC_WE = 0x80;
        constexpr   int EV1RATE0_FRC_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_FRC = 0x40;
        constexpr   int EV1RATE0_FRC_OFFSET = 6;
        constexpr   int EV1RATE0_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_XDAT = 0x30;
        constexpr   int EV1RATE0_XDAT_OFFSET = 4;
        constexpr   int EV1RATE0_XDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_MSYNC_WE = 0x8;
        constexpr   int EV1RATE0_MSYNC_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_MSYNC = 0x4;
        constexpr   int EV1RATE0_MSYNC_OFFSET = 2;
        constexpr   int EV1RATE0_MSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_EN_WE = 0x2;
        constexpr   int EV1RATE0_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_EN = 0x1;
        constexpr   int EV1RATE0_EN_OFFSET = 0;
        constexpr   int EV1RATE0_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV2RATE0
        constexpr  XDB::REG_ADDR_TYPE EV2RATE0 = 0x298;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_FRC_WE = 0x80;
        constexpr   int EV2RATE0_FRC_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_FRC = 0x40;
        constexpr   int EV2RATE0_FRC_OFFSET = 6;
        constexpr   int EV2RATE0_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_XDAT = 0x30;
        constexpr   int EV2RATE0_XDAT_OFFSET = 4;
        constexpr   int EV2RATE0_XDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_MSYNC_WE = 0x8;
        constexpr   int EV2RATE0_MSYNC_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_MSYNC = 0x4;
        constexpr   int EV2RATE0_MSYNC_OFFSET = 2;
        constexpr   int EV2RATE0_MSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_EN_WE = 0x2;
        constexpr   int EV2RATE0_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_EN = 0x1;
        constexpr   int EV2RATE0_EN_OFFSET = 0;
        constexpr   int EV2RATE0_EN_RESET = 0x0;
      // End Module CPI_Seg0_Event
      // Begin Module CPI_Seg0_Page01
        // Definitions for CPI_Seg0_Page01::SEG_DIAG
        constexpr  XDB::REG_ADDR_TYPE SEG_DIAG = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B3 = 0xff000000;
        constexpr   int SEG_DIAG_B3_OFFSET = 24;
        constexpr   int SEG_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B2 = 0xff0000;
        constexpr   int SEG_DIAG_B2_OFFSET = 16;
        constexpr   int SEG_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B1 = 0xff00;
        constexpr   int SEG_DIAG_B1_OFFSET = 8;
        constexpr   int SEG_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N1 = 0xf0;
        constexpr   int SEG_DIAG_N1_OFFSET = 4;
        constexpr   int SEG_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N0 = 0xf;
        constexpr   int SEG_DIAG_N0_OFFSET = 0;
        constexpr   int SEG_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::TAGDELAY
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000;
        constexpr   int TAGDELAY_TAG_OFFSET = 24;
        constexpr   int TAGDELAY_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        constexpr   int TAGDELAY_DLY_OFFSET = 0;
        constexpr   int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_STATL
        constexpr  XDB::REG_ADDR_TYPE SEG0_STATL = 0x8;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_EVC_STAT = 0xff000000;
        constexpr   int SEG0_STATL_EVC_STAT_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_OPA_STAUS = 0xff0000;
        constexpr   int SEG0_STATL_OPA_STAUS_OFFSET = 16;
        constexpr   int SEG0_STATL_OPA_STAUS_RESET = 0x40;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_IPP_STATUS = 0xff00;
        constexpr   int SEG0_STATL_IPP_STATUS_OFFSET = 8;
        constexpr   int SEG0_STATL_IPP_STATUS_RESET = 0x40;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_WCHDOG = 0x4;
        constexpr   int SEG0_STATL_WCHDOG_OFFSET = 2;
        constexpr   int SEG0_STATL_WCHDOG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_TIMEOUT_STATUS = 0x2;
        constexpr   int SEG0_STATL_TIMEOUT_STATUS_OFFSET = 1;
        constexpr   int SEG0_STATL_TIMEOUT_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_MSI_TIMEOUT_STATUS = 0x1;
        constexpr   int SEG0_STATL_MSI_TIMEOUT_STATUS_OFFSET = 0;
        constexpr   int SEG0_STATL_MSI_TIMEOUT_STATUS_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_STATU
        constexpr  XDB::REG_ADDR_TYPE SEG0_STATU = 0xc;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATU_SEG_TAG = 0xff000000;
        constexpr   int SEG0_STATU_SEG_TAG_OFFSET = 24;
        constexpr   int SEG0_STATU_SEG_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATU_SQR_STAT = 0xff;
        constexpr   int SEG0_STATU_SQR_STAT_OFFSET = 0;
        constexpr   int SEG0_STATU_SQR_STAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_CTL
        constexpr  XDB::REG_ADDR_TYPE SEG0_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_BP_HVAUTHZD_NC_WE = 0x2000;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_NC_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_BP_HVAUTHZD_NC = 0x1000;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_NC_OFFSET = 12;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_NC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_HVAUTHZD_OVR_WE = 0x800;
        constexpr   int SEG0_CTL_HVAUTHZD_OVR_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_HVAUTHZD_OVR = 0x600;
        constexpr   int SEG0_CTL_HVAUTHZD_OVR_OFFSET = 9;
        constexpr   int SEG0_CTL_HVAUTHZD_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_IC_HVAUTHZD = 0x100;
        constexpr   int SEG0_CTL_IC_HVAUTHZD_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_BP_HVAUTHZD = 0x80;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_TMO_WE = 0x40;
        constexpr   int SEG0_CTL_TMO_WE_OFFSET = 6;
        constexpr   int SEG0_CTL_TMO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_TMO = 0x3f;
        constexpr   int SEG0_CTL_TMO_OFFSET = 0;
        constexpr   int SEG0_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_Seg0_Page01::CKR_RST
        constexpr  XDB::REG_ADDR_TYPE CKR_RST = 0x18;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_PCIE_RST = 0x8;
        constexpr   int CKR_RST_PCIE_RST_OFFSET = 3;
        constexpr   int CKR_RST_PCIE_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_SDR_RST = 0x4;
        constexpr   int CKR_RST_SDR_RST_OFFSET = 2;
        constexpr   int CKR_RST_SDR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_LCL_RST = 0x2;
        constexpr   int CKR_RST_LCL_RST_OFFSET = 1;
        constexpr   int CKR_RST_LCL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_GLBL_RST = 0x1;
        constexpr   int CKR_RST_GLBL_RST_OFFSET = 0;
        constexpr   int CKR_RST_GLBL_RST_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::DCSYNC_CLK
        constexpr  XDB::REG_ADDR_TYPE DCSYNC_CLK = 0x1c;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK_CNT = 0xffff;
        constexpr   int DCSYNC_CLK_CNT_OFFSET = 0;
        constexpr   int DCSYNC_CLK_CNT_RESET = 0x140;
        // Definitions for CPI_Seg0_Page01::CALBUS
        constexpr  XDB::REG_ADDR_TYPE CALBUS = 0x20;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CVAL_WE = 0x80000000;
        constexpr   int CALBUS_CVAL_WE_OFFSET = 31;
        constexpr   int CALBUS_CVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CVAL = 0x7fff0000;
        constexpr   int CALBUS_CVAL_OFFSET = 16;
        constexpr   int CALBUS_CVAL_RESET = 0x1388;
        constexpr   XDB::REG_MASK_TYPE CALBUS_STORE_ALL = 0x1000;
        constexpr   int CALBUS_STORE_ALL_OFFSET = 12;
        constexpr   int CALBUS_STORE_ALL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CBRST = 0x800;
        constexpr   int CALBUS_CBRST_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CBUSY = 0x400;
        constexpr   int CALBUS_CBUSY_OFFSET = 10;
        constexpr   int CALBUS_CBUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_G_WE = 0x200;
        constexpr   int CALBUS_G_WE_OFFSET = 9;
        constexpr   int CALBUS_G_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_G = 0x100;
        constexpr   int CALBUS_G_OFFSET = 8;
        constexpr   int CALBUS_G_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LS_WE = 0x80;
        constexpr   int CALBUS_LS_WE_OFFSET = 7;
        constexpr   int CALBUS_LS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LS = 0x40;
        constexpr   int CALBUS_LS_OFFSET = 6;
        constexpr   int CALBUS_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HS_WE = 0x20;
        constexpr   int CALBUS_HS_WE_OFFSET = 5;
        constexpr   int CALBUS_HS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HS = 0x10;
        constexpr   int CALBUS_HS_OFFSET = 4;
        constexpr   int CALBUS_HS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LF_WE = 0x8;
        constexpr   int CALBUS_LF_WE_OFFSET = 3;
        constexpr   int CALBUS_LF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LF = 0x4;
        constexpr   int CALBUS_LF_OFFSET = 2;
        constexpr   int CALBUS_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HF_WE = 0x2;
        constexpr   int CALBUS_HF_WE_OFFSET = 1;
        constexpr   int CALBUS_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HF = 0x1;
        constexpr   int CALBUS_HF_OFFSET = 0;
        constexpr   int CALBUS_HF_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::DCSYNC_CLK2
        constexpr  XDB::REG_ADDR_TYPE DCSYNC_CLK2 = 0x24;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_MODE = 0x80000000;
        constexpr   int DCSYNC_CLK2_MODE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SWMODE_WE = 0x40000000;
        constexpr   int DCSYNC_CLK2_SWMODE_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SWMODE = 0x20000000;
        constexpr   int DCSYNC_CLK2_SWMODE_OFFSET = 29;
        constexpr   int DCSYNC_CLK2_SWMODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SEL_WE = 0x10000000;
        constexpr   int DCSYNC_CLK2_SEL_WE_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SEL = 0xc000000;
        constexpr   int DCSYNC_CLK2_SEL_OFFSET = 26;
        constexpr   int DCSYNC_CLK2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_EN_WE = 0x400000;
        constexpr   int DCSYNC_CLK2_EN_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_EN = 0x200000;
        constexpr   int DCSYNC_CLK2_EN_OFFSET = 21;
        constexpr   int DCSYNC_CLK2_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_RST = 0x100000;
        constexpr   int DCSYNC_CLK2_RST_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_PHASE_WE = 0x80000;
        constexpr   int DCSYNC_CLK2_PHASE_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_PHASE = 0x60000;
        constexpr   int DCSYNC_CLK2_PHASE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_CNT_WE = 0x10000;
        constexpr   int DCSYNC_CLK2_CNT_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_CNT = 0xffff;
        constexpr   int DCSYNC_CLK2_CNT_OFFSET = 0;
        constexpr   int DCSYNC_CLK2_CNT_RESET = 0x50;
        // Definitions for CPI_Seg0_Page01::BRDCST_EN
        constexpr  XDB::REG_ADDR_TYPE BRDCST_EN = 0x28;
        constexpr   XDB::REG_MASK_TYPE BRDCST_EN_SEG_WE = 0x10;
        constexpr   int BRDCST_EN_SEG_WE_OFFSET = 4;
        constexpr   int BRDCST_EN_SEG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRDCST_EN_SEG = 0xf;
        constexpr   int BRDCST_EN_SEG_OFFSET = 0;
        constexpr   int BRDCST_EN_SEG_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::BRDCST_MRW
        constexpr  XDB::REG_ADDR_TYPE BRDCST_MRW = 0x2c;
        constexpr   XDB::REG_MASK_TYPE BRDCST_MRW_CNT = 0xffff;
        constexpr   int BRDCST_MRW_CNT_OFFSET = 0;
        constexpr   int BRDCST_MRW_CNT_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::BRDCST_MRR
        constexpr  XDB::REG_ADDR_TYPE BRDCST_MRR = 0x30;
        constexpr   XDB::REG_MASK_TYPE BRDCST_MRR_CNT = 0xffff;
        constexpr   int BRDCST_MRR_CNT_OFFSET = 0;
        constexpr   int BRDCST_MRR_CNT_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::BAR5_MRR
        constexpr  XDB::REG_ADDR_TYPE BAR5_MRR = 0x34;
        constexpr   XDB::REG_MASK_TYPE BAR5_MRR_DAT = 0xffffffff;
        constexpr   int BAR5_MRR_DAT_OFFSET = 0;
        constexpr   int BAR5_MRR_DAT_RESET = 0xdeadbad0;
        // Definitions for CPI_Seg0_Page01::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
        // Definitions for CPI_Seg0_Page01::ITR_CTL
        constexpr  XDB::REG_ADDR_TYPE ITR_CTL = 0x144;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MSI_INC_WE = 0x20000;
        constexpr   int ITR_CTL_MSI_INC_WE_OFFSET = 17;
        constexpr   int ITR_CTL_MSI_INC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MSI_INC = 0x10000;
        constexpr   int ITR_CTL_MSI_INC_OFFSET = 16;
        constexpr   int ITR_CTL_MSI_INC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_MSI_WE = 0x8000;
        constexpr   int ITR_CTL_INTRPT_MSI_WE_OFFSET = 15;
        constexpr   int ITR_CTL_INTRPT_MSI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_MSI = 0x4000;
        constexpr   int ITR_CTL_INTRPT_MSI_OFFSET = 14;
        constexpr   int ITR_CTL_INTRPT_MSI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_EN_WE = 0x2000;
        constexpr   int ITR_CTL_INTRPT_EN_WE_OFFSET = 13;
        constexpr   int ITR_CTL_INTRPT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_EN = 0x1000;
        constexpr   int ITR_CTL_INTRPT_EN_OFFSET = 12;
        constexpr   int ITR_CTL_INTRPT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MIR_EN_WE = 0x800;
        constexpr   int ITR_CTL_MIR_EN_WE_OFFSET = 11;
        constexpr   int ITR_CTL_MIR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MIR_EN = 0x400;
        constexpr   int ITR_CTL_MIR_EN_OFFSET = 10;
        constexpr   int ITR_CTL_MIR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_CLR_ERR_WE = 0x200;
        constexpr   int ITR_CTL_CLR_ERR_WE_OFFSET = 9;
        constexpr   int ITR_CTL_CLR_ERR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_CLR_ERR = 0x100;
        constexpr   int ITR_CTL_CLR_ERR_OFFSET = 8;
        constexpr   int ITR_CTL_CLR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_HOLD_OFF_WE = 0x80;
        constexpr   int ITR_CTL_HOLD_OFF_WE_OFFSET = 7;
        constexpr   int ITR_CTL_HOLD_OFF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_HOLD_OFF = 0x70;
        constexpr   int ITR_CTL_HOLD_OFF_OFFSET = 4;
        constexpr   int ITR_CTL_HOLD_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_WD_TIMER_WE = 0x8;
        constexpr   int ITR_CTL_WD_TIMER_WE_OFFSET = 3;
        constexpr   int ITR_CTL_WD_TIMER_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_WD_TIMER = 0x7;
        constexpr   int ITR_CTL_WD_TIMER_OFFSET = 0;
        constexpr   int ITR_CTL_WD_TIMER_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::MIR_CPUL
        constexpr  XDB::REG_ADDR_TYPE MIR_CPUL = 0x148;
        constexpr   XDB::REG_MASK_TYPE MIR_CPUL_ADDR = 0xffffffff;
        constexpr   int MIR_CPUL_ADDR_OFFSET = 0;
        constexpr   int MIR_CPUL_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::MIR_CPUU
        constexpr  XDB::REG_ADDR_TYPE MIR_CPUU = 0x14c;
        constexpr   XDB::REG_MASK_TYPE MIR_CPUU_ADDR = 0xffffffff;
        constexpr   int MIR_CPUU_ADDR_OFFSET = 0;
        constexpr   int MIR_CPUU_ADDR_RESET = 0x0;
      // End Module CPI_Seg0_Page01
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKL_S0 = 0x100;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKL_S0_DAT = 0xffffffff;
        constexpr   int MIR_MSKL_S0_DAT_OFFSET = 0;
        constexpr   int MIR_MSKL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKU_S0 = 0x104;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKU_S0_DAT = 0xffffff;
        constexpr   int MIR_MSKU_S0_DAT_OFFSET = 0;
        constexpr   int MIR_MSKU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_POLL_S0 = 0x108;
        constexpr   XDB::REG_MASK_TYPE ITR_POLL_S0_DAT = 0xffffffff;
        constexpr   int ITR_POLL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_POLL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_POLU_S0 = 0x10c;
        constexpr   XDB::REG_MASK_TYPE ITR_POLU_S0_DAT = 0xffffff;
        constexpr   int ITR_POLU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_POLU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGL_S0 = 0x110;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGL_S0_DAT = 0xffffffff;
        constexpr   int ITR_EDGL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_EDGL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGU_S0 = 0x114;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGU_S0_DAT = 0xffffff;
        constexpr   int ITR_EDGU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_EDGU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAL_S0 = 0x118;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAL_S0_DAT = 0xffffffff;
        constexpr   int ITR_ENAL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_ENAL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAU_S0 = 0x11c;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAU_S0_DAT = 0x1ffffff;
        constexpr   int ITR_ENAU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_ENAU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_MODL_S0 = 0x120;
        constexpr   XDB::REG_MASK_TYPE ITR_MODL_S0_DAT = 0xffffffff;
        constexpr   int ITR_MODL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_MODL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_MODU_S0 = 0x124;
        constexpr   XDB::REG_MASK_TYPE ITR_MODU_S0_DAT = 0xffffff;
        constexpr   int ITR_MODU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_MODU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSL_S0 = 0x128;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSL_S0_DAT = 0xffffffff;
        constexpr   int ITR_CAUSL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSU_S0 = 0x12c;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSU_S0_DAT = 0xffffff;
        constexpr   int ITR_CAUSU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALL_S0 = 0x130;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALL_S0_DAT = 0xffffffff;
        constexpr   int ITR_CFALL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CFALL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALU_S0 = 0x134;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALU_S0_DAT = 0xffffff;
        constexpr   int ITR_CFALU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CFALU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCL_S0 = 0x138;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCL_S0_DAT = 0xffffffff;
        constexpr   int MIR_ACCL_S0_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCU_S0 = 0x13c;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCU_S0_DAT = 0x1ffffff;
        constexpr   int MIR_ACCU_S0_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_CTR_S0 = 0x140;
        constexpr   XDB::REG_MASK_TYPE MIR_CTR_S0_DAT = 0xffff;
        constexpr   int MIR_CTR_S0_DAT_OFFSET = 0;
        constexpr   int MIR_CTR_S0_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Seg0_Debug
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CSR = 0x300;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK_WE = 0x80000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK5 = 0x40000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK5_OFFSET = 30;
        constexpr   int IPP_LOG_CSR_BAR_MSK5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK34 = 0x30000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_OFFSET = 28;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK = 0xe000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_OFFSET = 25;
        constexpr   int IPP_LOG_CSR_BAR_MSK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP5 = 0x800000;
        constexpr   int IPP_LOG_CSR_BAR_CMP5_OFFSET = 23;
        constexpr   int IPP_LOG_CSR_BAR_CMP5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP34 = 0x600000;
        constexpr   int IPP_LOG_CSR_BAR_CMP34_OFFSET = 21;
        constexpr   int IPP_LOG_CSR_BAR_CMP34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP = 0x1c0000;
        constexpr   int IPP_LOG_CSR_BAR_CMP_OFFSET = 18;
        constexpr   int IPP_LOG_CSR_BAR_CMP_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int IPP_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int IPP_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int IPP_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int IPP_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int IPP_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int IPP_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_GBL = 0x8;
        constexpr   int IPP_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int IPP_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_SEL = 0x4;
        constexpr   int IPP_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int IPP_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_EN_WE = 0x2;
        constexpr   int IPP_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int IPP_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_EN = 0x1;
        constexpr   int IPP_LOG_CSR_EN_OFFSET = 0;
        constexpr   int IPP_LOG_CSR_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_FILT = 0x304;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR_WE = 0x8000;
        constexpr   int IPP_LOG_FILT_BAR_WE_OFFSET = 15;
        constexpr   int IPP_LOG_FILT_BAR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR5 = 0x4000;
        constexpr   int IPP_LOG_FILT_BAR5_OFFSET = 14;
        constexpr   int IPP_LOG_FILT_BAR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR34 = 0x3000;
        constexpr   int IPP_LOG_FILT_BAR34_OFFSET = 12;
        constexpr   int IPP_LOG_FILT_BAR34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR = 0xe00;
        constexpr   int IPP_LOG_FILT_BAR_OFFSET = 9;
        constexpr   int IPP_LOG_FILT_BAR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int IPP_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int IPP_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_CPLD_EN = 0x80;
        constexpr   int IPP_LOG_FILT_CPLD_EN_OFFSET = 7;
        constexpr   int IPP_LOG_FILT_CPLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_CPL_EN = 0x40;
        constexpr   int IPP_LOG_FILT_CPL_EN_OFFSET = 6;
        constexpr   int IPP_LOG_FILT_CPL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MW64_EN = 0x20;
        constexpr   int IPP_LOG_FILT_MW64_EN_OFFSET = 5;
        constexpr   int IPP_LOG_FILT_MW64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MW32_EN = 0x10;
        constexpr   int IPP_LOG_FILT_MW32_EN_OFFSET = 4;
        constexpr   int IPP_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MR64_EN = 0x8;
        constexpr   int IPP_LOG_FILT_MR64_EN_OFFSET = 3;
        constexpr   int IPP_LOG_FILT_MR64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MR32_EN = 0x4;
        constexpr   int IPP_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int IPP_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_EN_WE = 0x2;
        constexpr   int IPP_LOG_FILT_EN_WE_OFFSET = 1;
        constexpr   int IPP_LOG_FILT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_EN = 0x1;
        constexpr   int IPP_LOG_FILT_EN_OFFSET = 0;
        constexpr   int IPP_LOG_FILT_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP0 = 0x308;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP0_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP0_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP1 = 0x30c;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP1_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP1_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP2 = 0x310;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP2_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP2_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP3
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP3 = 0x314;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP3_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP3_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP3_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK0 = 0x318;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK0_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK0_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK1 = 0x31c;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK1_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK1_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK2 = 0x320;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK2_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK2_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK3
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK3 = 0x324;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK3_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK3_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK3_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_PTR = 0x328;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int IPP_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_WADR = 0x1ff0000;
        constexpr   int IPP_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int IPP_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int IPP_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_RADR = 0x7ff;
        constexpr   int IPP_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int IPP_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_RDAT = 0x330;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_RDAT_DATA = 0xffffffff;
        constexpr   int IPP_LOG_RDAT_DATA_OFFSET = 0;
        constexpr   int IPP_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_PKT_ERR
        constexpr  XDB::REG_ADDR_TYPE IPP_PKT_ERR = 0x334;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_BYTE = 0x20;
        constexpr   int IPP_PKT_ERR_BYTE_OFFSET = 5;
        constexpr   int IPP_PKT_ERR_BYTE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_TYPE = 0x10;
        constexpr   int IPP_PKT_ERR_TYPE_OFFSET = 4;
        constexpr   int IPP_PKT_ERR_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_POIS = 0x8;
        constexpr   int IPP_PKT_ERR_POIS_OFFSET = 3;
        constexpr   int IPP_PKT_ERR_POIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_LEN = 0x4;
        constexpr   int IPP_PKT_ERR_LEN_OFFSET = 2;
        constexpr   int IPP_PKT_ERR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_FRM = 0x2;
        constexpr   int IPP_PKT_ERR_FRM_OFFSET = 1;
        constexpr   int IPP_PKT_ERR_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_PCIE = 0x1;
        constexpr   int IPP_PKT_ERR_PCIE_OFFSET = 0;
        constexpr   int IPP_PKT_ERR_PCIE_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CSR = 0x338;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MSK_WE = 0x80000000;
        constexpr   int OPA_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        constexpr   int OPA_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK5 = 0x40000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK5_OFFSET = 30;
        constexpr   int OPA_LOG_CSR_BAR_MASK5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK34 = 0x30000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_OFFSET = 28;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK = 0xe000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK_OFFSET = 25;
        constexpr   int OPA_LOG_CSR_BAR_MASK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP5 = 0x800000;
        constexpr   int OPA_LOG_CSR_BAR_CMP5_OFFSET = 23;
        constexpr   int OPA_LOG_CSR_BAR_CMP5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP34 = 0x600000;
        constexpr   int OPA_LOG_CSR_BAR_CMP34_OFFSET = 21;
        constexpr   int OPA_LOG_CSR_BAR_CMP34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP = 0x1c0000;
        constexpr   int OPA_LOG_CSR_BAR_CMP_OFFSET = 18;
        constexpr   int OPA_LOG_CSR_BAR_CMP_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int OPA_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int OPA_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int OPA_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int OPA_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int OPA_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int OPA_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_GBL = 0x8;
        constexpr   int OPA_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int OPA_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_SEL = 0x4;
        constexpr   int OPA_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int OPA_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_EN_WE = 0x2;
        constexpr   int OPA_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int OPA_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_EN = 0x1;
        constexpr   int OPA_LOG_CSR_EN_OFFSET = 0;
        constexpr   int OPA_LOG_CSR_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_FILT = 0x33c;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR_WE = 0x8000;
        constexpr   int OPA_LOG_FILT_BAR_WE_OFFSET = 15;
        constexpr   int OPA_LOG_FILT_BAR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR5 = 0x4000;
        constexpr   int OPA_LOG_FILT_BAR5_OFFSET = 14;
        constexpr   int OPA_LOG_FILT_BAR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR34 = 0x3000;
        constexpr   int OPA_LOG_FILT_BAR34_OFFSET = 12;
        constexpr   int OPA_LOG_FILT_BAR34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR = 0xe00;
        constexpr   int OPA_LOG_FILT_BAR_OFFSET = 9;
        constexpr   int OPA_LOG_FILT_BAR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int OPA_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int OPA_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CPLD_EN = 0x80;
        constexpr   int OPA_LOG_FILT_CPLD_EN_OFFSET = 7;
        constexpr   int OPA_LOG_FILT_CPLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CPL_EN = 0x40;
        constexpr   int OPA_LOG_FILT_CPL_EN_OFFSET = 6;
        constexpr   int OPA_LOG_FILT_CPL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MW64_EN = 0x20;
        constexpr   int OPA_LOG_FILT_MW64_EN_OFFSET = 5;
        constexpr   int OPA_LOG_FILT_MW64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MW32_EN = 0x10;
        constexpr   int OPA_LOG_FILT_MW32_EN_OFFSET = 4;
        constexpr   int OPA_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MR64_EN = 0x8;
        constexpr   int OPA_LOG_FILT_MR64_EN_OFFSET = 3;
        constexpr   int OPA_LOG_FILT_MR64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MR32_EN = 0x4;
        constexpr   int OPA_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int OPA_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CAP_EN_WE = 0x2;
        constexpr   int OPA_LOG_FILT_CAP_EN_WE_OFFSET = 1;
        constexpr   int OPA_LOG_FILT_CAP_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CAP_EN = 0x1;
        constexpr   int OPA_LOG_FILT_CAP_EN_OFFSET = 0;
        constexpr   int OPA_LOG_FILT_CAP_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP0 = 0x340;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP0_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP0_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP1 = 0x344;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP1_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP1_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP2 = 0x348;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP2_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP2_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP3
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP3 = 0x34c;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP3_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP3_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP3_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK0 = 0x350;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK0_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK0_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK1 = 0x354;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK1_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK1_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK2 = 0x358;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK2_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK2_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK3
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK3 = 0x35c;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK3_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK3_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK3_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_PTR = 0x360;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int OPA_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_WADR = 0x1ff0000;
        constexpr   int OPA_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int OPA_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int OPA_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_RADR = 0x7ff;
        constexpr   int OPA_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int OPA_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_RDAT = 0x368;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_RDAT_DATA = 0xffffffff;
        constexpr   int OPA_LOG_RDAT_DATA_OFFSET = 0;
        constexpr   int OPA_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_PKT_ERR
        constexpr  XDB::REG_ADDR_TYPE OPA_PKT_ERR = 0x36c;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_CRDCNT = 0x3ff00;
        constexpr   int OPA_PKT_ERR_CRDCNT_OFFSET = 8;
        constexpr   int OPA_PKT_ERR_CRDCNT_RESET = 0x230;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_CRED = 0x8;
        constexpr   int OPA_PKT_ERR_CRED_OFFSET = 3;
        constexpr   int OPA_PKT_ERR_CRED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_LEN = 0x4;
        constexpr   int OPA_PKT_ERR_LEN_OFFSET = 2;
        constexpr   int OPA_PKT_ERR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_ARB = 0x2;
        constexpr   int OPA_PKT_ERR_ARB_OFFSET = 1;
        constexpr   int OPA_PKT_ERR_ARB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_CMD = 0x1;
        constexpr   int OPA_PKT_ERR_CMD_OFFSET = 0;
        constexpr   int OPA_PKT_ERR_CMD_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_CSR
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_CSR = 0x370;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_ERR = 0x10;
        constexpr   int SQR_BIST_CSR_ERR_OFFSET = 4;
        constexpr   int SQR_BIST_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_DAT_SEL_WE = 0x8;
        constexpr   int SQR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        constexpr   int SQR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_DAT_SEL = 0x6;
        constexpr   int SQR_BIST_CSR_DAT_SEL_OFFSET = 1;
        constexpr   int SQR_BIST_CSR_DAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_START = 0x1;
        constexpr   int SQR_BIST_CSR_START_OFFSET = 0;
        constexpr   int SQR_BIST_CSR_START_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_DPTH
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_DPTH = 0x374;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_DPTH_DEPTH = 0x3ffffff;
        constexpr   int SQR_BIST_DPTH_DEPTH_OFFSET = 0;
        constexpr   int SQR_BIST_DPTH_DEPTH_RESET = 0x3fffffc;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_EADR
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_EADR = 0x378;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_EADR_ADDR = 0x3ffffff;
        constexpr   int SQR_BIST_EADR_ADDR_OFFSET = 0;
        constexpr   int SQR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_EDAT
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_EDAT = 0x37c;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_EDAT_BITS = 0xffffffff;
        constexpr   int SQR_BIST_EDAT_BITS_OFFSET = 0;
        constexpr   int SQR_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_ERR
        constexpr  XDB::REG_ADDR_TYPE SQR_ERR = 0x380;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S4_DLY = 0x800;
        constexpr   int SQR_ERR_S4_DLY_OFFSET = 11;
        constexpr   int SQR_ERR_S4_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S3_DLY = 0x400;
        constexpr   int SQR_ERR_S3_DLY_OFFSET = 10;
        constexpr   int SQR_ERR_S3_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S4_TIM = 0x200;
        constexpr   int SQR_ERR_S4_TIM_OFFSET = 9;
        constexpr   int SQR_ERR_S4_TIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S3_TIM = 0x100;
        constexpr   int SQR_ERR_S3_TIM_OFFSET = 8;
        constexpr   int SQR_ERR_S3_TIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_PLL_LCK = 0x10;
        constexpr   int SQR_ERR_PLL_LCK_OFFSET = 4;
        constexpr   int SQR_ERR_PLL_LCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S2_DLY = 0x8;
        constexpr   int SQR_ERR_S2_DLY_OFFSET = 3;
        constexpr   int SQR_ERR_S2_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S1_DLY = 0x4;
        constexpr   int SQR_ERR_S1_DLY_OFFSET = 2;
        constexpr   int SQR_ERR_S1_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S2_TIM = 0x2;
        constexpr   int SQR_ERR_S2_TIM_OFFSET = 1;
        constexpr   int SQR_ERR_S2_TIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S1_TIM = 0x1;
        constexpr   int SQR_ERR_S1_TIM_OFFSET = 0;
        constexpr   int SQR_ERR_S1_TIM_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_CSR_ADR
        constexpr  XDB::REG_ADDR_TYPE SQR_CSR_ADR = 0x384;
        constexpr   XDB::REG_MASK_TYPE SQR_CSR_ADR_ADDR = 0xffff;
        constexpr   int SQR_CSR_ADR_ADDR_OFFSET = 0;
        constexpr   int SQR_CSR_ADR_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_CSR_DAT
        constexpr  XDB::REG_ADDR_TYPE SQR_CSR_DAT = 0x388;
        constexpr   XDB::REG_MASK_TYPE SQR_CSR_DAT_BITS = 0xffffffff;
        constexpr   int SQR_CSR_DAT_BITS_OFFSET = 0;
        constexpr   int SQR_CSR_DAT_BITS_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_SG0_DPADR
        constexpr  XDB::REG_ADDR_TYPE SQR_SG0_DPADR = 0x3f0;
        constexpr   XDB::REG_MASK_TYPE SQR_SG0_DPADR_ADR = 0x1ffffff;
        constexpr   int SQR_SG0_DPADR_ADR_OFFSET = 0;
        constexpr   int SQR_SG0_DPADR_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_SG0_DPDAT
        constexpr  XDB::REG_ADDR_TYPE SQR_SG0_DPDAT = 0x3f4;
        constexpr   XDB::REG_MASK_TYPE SQR_SG0_DPDAT_DATA = 0xffffffff;
        constexpr   int SQR_SG0_DPDAT_DATA_OFFSET = 0;
        constexpr   int SQR_SG0_DPDAT_DATA_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::SEG0STATS_MAXIOCTR
        constexpr  XDB::REG_ADDR_TYPE SEG0STATS_MAXIOCTR = 0x3fc;
        constexpr   XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_RESET = 0x80000000;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RESET_OFFSET = 31;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR = 0x3ff0000;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR_OFFSET = 16;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_INFWRDCTR = 0x7ff;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_OFFSET = 0;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_RESET = 0x0;
      // End Module CPI_Seg0_Debug
      // Begin Module CPI_Seg0_Pg48_to_SegIF_pg0
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S1
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S1 = 0x404;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S1_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S1_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S1 = 0x408;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S1 = 0x40c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL_S1 = 0x410;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT_S1 = 0x414;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S1 = 0x420;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S1 = 0x424;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S1 = 0x428;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S1 = 0x430;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S1 = 0x434;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S1 = 0x438;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S1 = 0x43c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S1 = 0x444;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S1 = 0x44c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S1 = 0x458;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S1
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S1 = 0x454;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S1 = 0x460;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S1 = 0x464;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S1 = 0x468;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S1 = 0x46c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S1 = 0x4d0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S1_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S1
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S1 = 0x4d4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S1_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S1
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S1 = 0x4d8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S1_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVTRG_DLY_S1
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY_S1 = 0x4dc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_S1_RO_DAT = 0xffffffff;
        constexpr   int EVTRG_DLY_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVTRG_DLY_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg48_to_SegIF_pg0
      // Begin Module CPI_Seg0_Serial
        // Definitions for CPI_Seg0_Serial::I2C_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR_S1 = 0x470;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::I2C_WR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_WR_S1 = 0x474;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::I2C_RD_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_RD_S1 = 0x478;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_RD_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::GPIO_S1
        constexpr  XDB::REG_ADDR_TYPE GPIO_S1 = 0x47c;
        constexpr   XDB::REG_MASK_TYPE GPIO_S1_RO_DAT = 0xffffffff;
        constexpr   int GPIO_S1_RO_DAT_OFFSET = 0;
        constexpr   int GPIO_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_CSR_S1 = 0x480;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_WR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_WR_S1 = 0x484;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_RD_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_S1 = 0x48c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_RD_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Serial
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKL_S1 = 0x500;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKL_S1_DAT = 0xffffffff;
        constexpr   int MIR_MSKL_S1_DAT_OFFSET = 0;
        constexpr   int MIR_MSKL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKU_S1 = 0x504;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKU_S1_DAT = 0xffffff;
        constexpr   int MIR_MSKU_S1_DAT_OFFSET = 0;
        constexpr   int MIR_MSKU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_POLL_S1 = 0x508;
        constexpr   XDB::REG_MASK_TYPE ITR_POLL_S1_DAT = 0xffffffff;
        constexpr   int ITR_POLL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_POLL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_POLU_S1 = 0x50c;
        constexpr   XDB::REG_MASK_TYPE ITR_POLU_S1_DAT = 0xffffff;
        constexpr   int ITR_POLU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_POLU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGL_S1 = 0x510;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGL_S1_DAT = 0xffffffff;
        constexpr   int ITR_EDGL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_EDGL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGU_S1 = 0x514;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGU_S1_DAT = 0xffffff;
        constexpr   int ITR_EDGU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_EDGU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAL_S1 = 0x518;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAL_S1_DAT = 0xffffffff;
        constexpr   int ITR_ENAL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_ENAL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAU_S1 = 0x51c;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAU_S1_DAT = 0x1ffffff;
        constexpr   int ITR_ENAU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_ENAU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_MODL_S1 = 0x520;
        constexpr   XDB::REG_MASK_TYPE ITR_MODL_S1_DAT = 0xffffffff;
        constexpr   int ITR_MODL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_MODL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_MODU_S1 = 0x524;
        constexpr   XDB::REG_MASK_TYPE ITR_MODU_S1_DAT = 0xffffff;
        constexpr   int ITR_MODU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_MODU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSL_S1 = 0x528;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSL_S1_DAT = 0xffffffff;
        constexpr   int ITR_CAUSL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSU_S1 = 0x52c;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSU_S1_DAT = 0xffffff;
        constexpr   int ITR_CAUSU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALL_S1 = 0x530;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALL_S1_DAT = 0xffffffff;
        constexpr   int ITR_CFALL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CFALL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALU_S1 = 0x534;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALU_S1_DAT = 0xffffff;
        constexpr   int ITR_CFALU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CFALU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCL_S1 = 0x538;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCL_S1_DAT = 0xffffffff;
        constexpr   int MIR_ACCL_S1_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCU_S1 = 0x53c;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCU_S1_DAT = 0x1ffffff;
        constexpr   int MIR_ACCU_S1_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_CTR_S1 = 0x540;
        constexpr   XDB::REG_MASK_TYPE MIR_CTR_S1_DAT = 0xffff;
        constexpr   int MIR_CTR_S1_DAT_OFFSET = 0;
        constexpr   int MIR_CTR_S1_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Dbg_Segment
        // Definitions for CPI_Dbg_Segment::SLG_MEM_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_S1 = 0x708;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_S1_DATA = 0xffffffff;
        constexpr   int SLG_MEM_S1_DATA_OFFSET = 0;
        constexpr   int SLG_MEM_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_MEM_P_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_P_S1 = 0x70c;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_WADR_WE = 0x80000000;
        constexpr   int SLG_MEM_P_S1_WADR_WE_OFFSET = 31;
        constexpr   int SLG_MEM_P_S1_WADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_WADR = 0x1ff0000;
        constexpr   int SLG_MEM_P_S1_WADR_OFFSET = 16;
        constexpr   int SLG_MEM_P_S1_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_RADR_WE = 0x8000;
        constexpr   int SLG_MEM_P_S1_RADR_WE_OFFSET = 15;
        constexpr   int SLG_MEM_P_S1_RADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_RADR = 0x3ff;
        constexpr   int SLG_MEM_P_S1_RADR_OFFSET = 0;
        constexpr   int SLG_MEM_P_S1_RADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_CSR_S1 = 0x710;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRG = 0x80000000;
        constexpr   int SLG_CSR_S1_TRG_OFFSET = 31;
        constexpr   int SLG_CSR_S1_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRGAD = 0x40000000;
        constexpr   int SLG_CSR_S1_TRGAD_OFFSET = 30;
        constexpr   int SLG_CSR_S1_TRGAD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRGRD = 0x20000000;
        constexpr   int SLG_CSR_S1_TRGRD_OFFSET = 29;
        constexpr   int SLG_CSR_S1_TRGRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRGWR = 0x10000000;
        constexpr   int SLG_CSR_S1_TRGWR_OFFSET = 28;
        constexpr   int SLG_CSR_S1_TRGWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRG_EN_WE = 0x4000000;
        constexpr   int SLG_CSR_S1_TRG_EN_WE_OFFSET = 26;
        constexpr   int SLG_CSR_S1_TRG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_RDT_EN = 0x2000000;
        constexpr   int SLG_CSR_S1_RDT_EN_OFFSET = 25;
        constexpr   int SLG_CSR_S1_RDT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_WRT_EN = 0x1000000;
        constexpr   int SLG_CSR_S1_WRT_EN_OFFSET = 24;
        constexpr   int SLG_CSR_S1_WRT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_HDRFLT_WE = 0x80000;
        constexpr   int SLG_CSR_S1_HDRFLT_WE_OFFSET = 19;
        constexpr   int SLG_CSR_S1_HDRFLT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_HDRFLT = 0x40000;
        constexpr   int SLG_CSR_S1_HDRFLT_OFFSET = 18;
        constexpr   int SLG_CSR_S1_HDRFLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_CP_SZ_WE = 0x20000;
        constexpr   int SLG_CSR_S1_CP_SZ_WE_OFFSET = 17;
        constexpr   int SLG_CSR_S1_CP_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_CP_SZ = 0x3fe0;
        constexpr   int SLG_CSR_S1_CP_SZ_OFFSET = 5;
        constexpr   int SLG_CSR_S1_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRIG_WE = 0x10;
        constexpr   int SLG_CSR_S1_TRIG_WE_OFFSET = 4;
        constexpr   int SLG_CSR_S1_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_GBL = 0x8;
        constexpr   int SLG_CSR_S1_GBL_OFFSET = 3;
        constexpr   int SLG_CSR_S1_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_SEL = 0x4;
        constexpr   int SLG_CSR_S1_SEL_OFFSET = 2;
        constexpr   int SLG_CSR_S1_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_EN_WE = 0x2;
        constexpr   int SLG_CSR_S1_EN_WE_OFFSET = 1;
        constexpr   int SLG_CSR_S1_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_EN = 0x1;
        constexpr   int SLG_CSR_S1_EN_OFFSET = 0;
        constexpr   int SLG_CSR_S1_EN_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_HLDOFF_S1 = 0x714;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S1_TCNT = 0xffff0000;
        constexpr   int SLG_HLDOFF_S1_TCNT_OFFSET = 16;
        constexpr   int SLG_HLDOFF_S1_TCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S1_TVAL = 0xffff;
        constexpr   int SLG_HLDOFF_S1_TVAL_OFFSET = 0;
        constexpr   int SLG_HLDOFF_S1_TVAL_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_TADR_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_TADR_S1 = 0x718;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S1_RSRC = 0xffe000;
        constexpr   int SLG_TADR_S1_RSRC_OFFSET = 13;
        constexpr   int SLG_TADR_S1_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S1_FUNC = 0x1fff;
        constexpr   int SLG_TADR_S1_FUNC_OFFSET = 0;
        constexpr   int SLG_TADR_S1_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_AMSK_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_AMSK_S1 = 0x71c;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S1_RSRC = 0xffe000;
        constexpr   int SLG_AMSK_S1_RSRC_OFFSET = 13;
        constexpr   int SLG_AMSK_S1_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S1_FUNC = 0x1fff;
        constexpr   int SLG_AMSK_S1_FUNC_OFFSET = 0;
        constexpr   int SLG_AMSK_S1_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_DTRG_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_DTRG_S1 = 0x720;
        constexpr   XDB::REG_MASK_TYPE SLG_DTRG_S1_DATA = 0xffffffff;
        constexpr   int SLG_DTRG_S1_DATA_OFFSET = 0;
        constexpr   int SLG_DTRG_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_DMSK_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_DMSK_S1 = 0x724;
        constexpr   XDB::REG_MASK_TYPE SLG_DMSK_S1_MASK = 0xffffffff;
        constexpr   int SLG_DMSK_S1_MASK_OFFSET = 0;
        constexpr   int SLG_DMSK_S1_MASK_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXIO_S1
        constexpr  XDB::REG_ADDR_TYPE SST_MAXIO_S1 = 0x740;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S1_RST = 0x80000000;
        constexpr   int SST_MAXIO_S1_RST_OFFSET = 31;
        constexpr   int SST_MAXIO_S1_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S1_RDACNT = 0x3ff0000;
        constexpr   int SST_MAXIO_S1_RDACNT_OFFSET = 16;
        constexpr   int SST_MAXIO_S1_RDACNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S1_INFCNT = 0x7ff;
        constexpr   int SST_MAXIO_S1_INFCNT_OFFSET = 0;
        constexpr   int SST_MAXIO_S1_INFCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXQ_S1
        constexpr  XDB::REG_ADDR_TYPE SST_MAXQ_S1 = 0x744;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S1_HTIM = 0x7f0000;
        constexpr   int SST_MAXQ_S1_HTIM_OFFSET = 16;
        constexpr   int SST_MAXQ_S1_HTIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S1_WCNT = 0x3ff;
        constexpr   int SST_MAXQ_S1_WCNT_OFFSET = 0;
        constexpr   int SST_MAXQ_S1_WCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QCPU_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QCPU_S1 = 0x750;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S1_OVF = 0x100000;
        constexpr   int SST_QCPU_S1_OVF_OFFSET = 20;
        constexpr   int SST_QCPU_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S1_CTR = 0xfffff;
        constexpr   int SST_QCPU_S1_CTR_OFFSET = 0;
        constexpr   int SST_QCPU_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QDSQ_S1 = 0x754;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S1_OVF = 0x100000;
        constexpr   int SST_QDSQ_S1_OVF_OFFSET = 20;
        constexpr   int SST_QDSQ_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S1_CTR = 0xfffff;
        constexpr   int SST_QDSQ_S1_CTR_OFFSET = 0;
        constexpr   int SST_QDSQ_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QSTP_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QSTP_S1 = 0x758;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S1_OVF = 0x100000;
        constexpr   int SST_QSTP_S1_OVF_OFFSET = 20;
        constexpr   int SST_QSTP_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S1_CTR = 0xfffff;
        constexpr   int SST_QSTP_S1_CTR_OFFSET = 0;
        constexpr   int SST_QSTP_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDMA_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QDMA_S1 = 0x75c;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S1_OVF = 0x100000;
        constexpr   int SST_QDMA_S1_OVF_OFFSET = 20;
        constexpr   int SST_QDMA_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S1_CTR = 0xfffff;
        constexpr   int SST_QDMA_S1_CTR_OFFSET = 0;
        constexpr   int SST_QDMA_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DCPU_S1
        constexpr  XDB::REG_ADDR_TYPE SST_DCPU_S1 = 0x760;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S1_OVF = 0x100000;
        constexpr   int SST_DCPU_S1_OVF_OFFSET = 20;
        constexpr   int SST_DCPU_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S1_CTR = 0xfffff;
        constexpr   int SST_DCPU_S1_CTR_OFFSET = 0;
        constexpr   int SST_DCPU_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE SST_DDSQ_S1 = 0x764;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S1_OVF = 0x100000;
        constexpr   int SST_DDSQ_S1_OVF_OFFSET = 20;
        constexpr   int SST_DDSQ_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S1_CTR = 0xfffff;
        constexpr   int SST_DDSQ_S1_CTR_OFFSET = 0;
        constexpr   int SST_DDSQ_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDMA_S1
        constexpr  XDB::REG_ADDR_TYPE SST_DDMA_S1 = 0x76c;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S1_OVF = 0x100000;
        constexpr   int SST_DDMA_S1_OVF_OFFSET = 20;
        constexpr   int SST_DDMA_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S1_QCTR = 0xfffff;
        constexpr   int SST_DDMA_S1_QCTR_OFFSET = 0;
        constexpr   int SST_DDMA_S1_QCTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_S1 = 0x780;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_S1_DATA = 0xffffffff;
        constexpr   int DBG_INF_S1_DATA_OFFSET = 0;
        constexpr   int DBG_INF_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_P_S1 = 0x784;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_P_S1_ADR = 0x3ff;
        constexpr   int DBG_INF_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_INF_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_S1 = 0x788;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_S1_DATA = 0xffffffff;
        constexpr   int DBG_CMQ_S1_DATA_OFFSET = 0;
        constexpr   int DBG_CMQ_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_P_S1 = 0x78c;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_P_S1_ADR = 0x3ff;
        constexpr   int DBG_CMQ_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_CMQ_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_S1 = 0x790;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_S1_DATA = 0xffffffff;
        constexpr   int DBG_RDA_S1_DATA_OFFSET = 0;
        constexpr   int DBG_RDA_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_P_S1 = 0x794;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_P_S1_ADR = 0x3ff;
        constexpr   int DBG_RDA_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_RDA_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_S1 = 0x7a0;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_S1_DATA = 0xffffffff;
        constexpr   int DBG_DSQ_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DSQ_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_P_S1 = 0x7a4;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_P_S1_ADR = 0xff;
        constexpr   int DBG_DSQ_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DSQ_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_S1 = 0x798;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_S1_DATA = 0xffffffff;
        constexpr   int DBG_STP_S1_DATA_OFFSET = 0;
        constexpr   int DBG_STP_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_P_S1 = 0x79c;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_P_S1_ADR = 0x1ff;
        constexpr   int DBG_STP_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_STP_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_S1 = 0x7a8;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_S1_DATA = 0xffffffff;
        constexpr   int DBG_DTA_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DTA_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_P_S1 = 0x7ac;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_P_S1_ADR = 0x3ff;
        constexpr   int DBG_DTA_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DTA_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_S1 = 0x7b0;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_S1_DATA = 0xffffffff;
        constexpr   int DBG_DCPL_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DCPL_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_P_S1 = 0x7b4;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_P_S1_ADR = 0x1fff;
        constexpr   int DBG_DCPL_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DCPL_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_S1 = 0x7b8;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_S1_DATA = 0xffffffff;
        constexpr   int DBG_DMRX_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DMRX_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_P_S1 = 0x7bc;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_P_S1_ADR = 0x3ff;
        constexpr   int DBG_DMRX_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DMRX_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_S1 = 0x7c0;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_S1_DATA = 0xffffffff;
        constexpr   int DBG_ICDC_S1_DATA_OFFSET = 0;
        constexpr   int DBG_ICDC_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_P_S1 = 0x7c4;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_P_S1_ADR = 0x1ff;
        constexpr   int DBG_ICDC_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_ICDC_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_S1 = 0x7c8;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_S1_DATA = 0xffffffff;
        constexpr   int DBG_ISDC_S1_DATA_OFFSET = 0;
        constexpr   int DBG_ISDC_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_P_S1 = 0x7cc;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_P_S1_ADR = 0x1ff;
        constexpr   int DBG_ISDC_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_ISDC_P_S1_ADR_RESET = 0x0;
      // End Module CPI_Dbg_Segment
      // Begin Module CPI_Seg0_Pg48_to_SegIF_pg0
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S2
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S2 = 0x804;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S2_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S2_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S2
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S2 = 0x808;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S2_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S2_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S2
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S2 = 0x80c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S2_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S2_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S2
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL_S2 = 0x810;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_S2_RO_DAT = 0xffffffff;
        constexpr   int SBUS_CTL_S2_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_CTL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S2
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT_S2 = 0x814;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_S2_RO_DAT = 0xffffffff;
        constexpr   int SBUS_STAT_S2_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_STAT_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S2 = 0x820;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S2_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S2_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S2
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S2 = 0x824;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S2_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S2_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S2
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S2 = 0x828;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S2_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S2_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S2 = 0x830;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S2 = 0x834;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S2 = 0x838;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S2 = 0x83c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S2 = 0x844;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S2 = 0x84c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S2 = 0x858;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S2_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S2_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S2
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S2 = 0x854;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S2_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S2_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S2 = 0x860;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S2 = 0x864;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S2 = 0x868;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S2 = 0x86c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S2
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S2 = 0x8d0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S2_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S2
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S2 = 0x8d4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S2_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S2
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S2 = 0x8d8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S2_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVTRG_DLY_S2
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY_S2 = 0x8dc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_S2_RO_DAT = 0xffffffff;
        constexpr   int EVTRG_DLY_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVTRG_DLY_S2_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg48_to_SegIF_pg0
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKL_S2 = 0x900;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKL_S2_DAT = 0xffffffff;
        constexpr   int MIR_MSKL_S2_DAT_OFFSET = 0;
        constexpr   int MIR_MSKL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKU_S2 = 0x904;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKU_S2_DAT = 0xffffff;
        constexpr   int MIR_MSKU_S2_DAT_OFFSET = 0;
        constexpr   int MIR_MSKU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_POLL_S2 = 0x908;
        constexpr   XDB::REG_MASK_TYPE ITR_POLL_S2_DAT = 0xffffffff;
        constexpr   int ITR_POLL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_POLL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_POLU_S2 = 0x90c;
        constexpr   XDB::REG_MASK_TYPE ITR_POLU_S2_DAT = 0xffffff;
        constexpr   int ITR_POLU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_POLU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGL_S2 = 0x910;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGL_S2_DAT = 0xffffffff;
        constexpr   int ITR_EDGL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_EDGL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGU_S2 = 0x914;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGU_S2_DAT = 0xffffff;
        constexpr   int ITR_EDGU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_EDGU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAL_S2 = 0x918;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAL_S2_DAT = 0xffffffff;
        constexpr   int ITR_ENAL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_ENAL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAU_S2 = 0x91c;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAU_S2_DAT = 0x1ffffff;
        constexpr   int ITR_ENAU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_ENAU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_MODL_S2 = 0x920;
        constexpr   XDB::REG_MASK_TYPE ITR_MODL_S2_DAT = 0xffffffff;
        constexpr   int ITR_MODL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_MODL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_MODU_S2 = 0x924;
        constexpr   XDB::REG_MASK_TYPE ITR_MODU_S2_DAT = 0xffffff;
        constexpr   int ITR_MODU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_MODU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSL_S2 = 0x928;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSL_S2_DAT = 0xffffffff;
        constexpr   int ITR_CAUSL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSU_S2 = 0x92c;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSU_S2_DAT = 0xffffff;
        constexpr   int ITR_CAUSU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALL_S2 = 0x930;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALL_S2_DAT = 0xffffffff;
        constexpr   int ITR_CFALL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CFALL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALU_S2 = 0x934;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALU_S2_DAT = 0xffffff;
        constexpr   int ITR_CFALU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CFALU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCL_S2 = 0x938;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCL_S2_DAT = 0xffffffff;
        constexpr   int MIR_ACCL_S2_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCU_S2 = 0x93c;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCU_S2_DAT = 0x1ffffff;
        constexpr   int MIR_ACCU_S2_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_CTR_S2 = 0x940;
        constexpr   XDB::REG_MASK_TYPE MIR_CTR_S2_DAT = 0xffff;
        constexpr   int MIR_CTR_S2_DAT_OFFSET = 0;
        constexpr   int MIR_CTR_S2_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Dbg_Segment
        // Definitions for CPI_Dbg_Segment::SLG_MEM_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_S2 = 0xb08;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_S2_DATA = 0xffffffff;
        constexpr   int SLG_MEM_S2_DATA_OFFSET = 0;
        constexpr   int SLG_MEM_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_MEM_P_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_P_S2 = 0xb0c;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_WADR_WE = 0x80000000;
        constexpr   int SLG_MEM_P_S2_WADR_WE_OFFSET = 31;
        constexpr   int SLG_MEM_P_S2_WADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_WADR = 0x1ff0000;
        constexpr   int SLG_MEM_P_S2_WADR_OFFSET = 16;
        constexpr   int SLG_MEM_P_S2_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_RADR_WE = 0x8000;
        constexpr   int SLG_MEM_P_S2_RADR_WE_OFFSET = 15;
        constexpr   int SLG_MEM_P_S2_RADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_RADR = 0x3ff;
        constexpr   int SLG_MEM_P_S2_RADR_OFFSET = 0;
        constexpr   int SLG_MEM_P_S2_RADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_CSR_S2 = 0xb10;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRG = 0x80000000;
        constexpr   int SLG_CSR_S2_TRG_OFFSET = 31;
        constexpr   int SLG_CSR_S2_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRGAD = 0x40000000;
        constexpr   int SLG_CSR_S2_TRGAD_OFFSET = 30;
        constexpr   int SLG_CSR_S2_TRGAD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRGRD = 0x20000000;
        constexpr   int SLG_CSR_S2_TRGRD_OFFSET = 29;
        constexpr   int SLG_CSR_S2_TRGRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRGWR = 0x10000000;
        constexpr   int SLG_CSR_S2_TRGWR_OFFSET = 28;
        constexpr   int SLG_CSR_S2_TRGWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRG_EN_WE = 0x4000000;
        constexpr   int SLG_CSR_S2_TRG_EN_WE_OFFSET = 26;
        constexpr   int SLG_CSR_S2_TRG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_RDT_EN = 0x2000000;
        constexpr   int SLG_CSR_S2_RDT_EN_OFFSET = 25;
        constexpr   int SLG_CSR_S2_RDT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_WRT_EN = 0x1000000;
        constexpr   int SLG_CSR_S2_WRT_EN_OFFSET = 24;
        constexpr   int SLG_CSR_S2_WRT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_HDRFLT_WE = 0x80000;
        constexpr   int SLG_CSR_S2_HDRFLT_WE_OFFSET = 19;
        constexpr   int SLG_CSR_S2_HDRFLT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_HDRFLT = 0x40000;
        constexpr   int SLG_CSR_S2_HDRFLT_OFFSET = 18;
        constexpr   int SLG_CSR_S2_HDRFLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_CP_SZ_WE = 0x20000;
        constexpr   int SLG_CSR_S2_CP_SZ_WE_OFFSET = 17;
        constexpr   int SLG_CSR_S2_CP_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_CP_SZ = 0x3fe0;
        constexpr   int SLG_CSR_S2_CP_SZ_OFFSET = 5;
        constexpr   int SLG_CSR_S2_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRIG_WE = 0x10;
        constexpr   int SLG_CSR_S2_TRIG_WE_OFFSET = 4;
        constexpr   int SLG_CSR_S2_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_GBL = 0x8;
        constexpr   int SLG_CSR_S2_GBL_OFFSET = 3;
        constexpr   int SLG_CSR_S2_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_SEL = 0x4;
        constexpr   int SLG_CSR_S2_SEL_OFFSET = 2;
        constexpr   int SLG_CSR_S2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_EN_WE = 0x2;
        constexpr   int SLG_CSR_S2_EN_WE_OFFSET = 1;
        constexpr   int SLG_CSR_S2_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_EN = 0x1;
        constexpr   int SLG_CSR_S2_EN_OFFSET = 0;
        constexpr   int SLG_CSR_S2_EN_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_HLDOFF_S2 = 0xb14;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S2_TCNT = 0xffff0000;
        constexpr   int SLG_HLDOFF_S2_TCNT_OFFSET = 16;
        constexpr   int SLG_HLDOFF_S2_TCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S2_TVAL = 0xffff;
        constexpr   int SLG_HLDOFF_S2_TVAL_OFFSET = 0;
        constexpr   int SLG_HLDOFF_S2_TVAL_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_TADR_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_TADR_S2 = 0xb18;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S2_RSRC = 0xffe000;
        constexpr   int SLG_TADR_S2_RSRC_OFFSET = 13;
        constexpr   int SLG_TADR_S2_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S2_FUNC = 0x1fff;
        constexpr   int SLG_TADR_S2_FUNC_OFFSET = 0;
        constexpr   int SLG_TADR_S2_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_AMSK_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_AMSK_S2 = 0xb1c;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S2_RSRC = 0xffe000;
        constexpr   int SLG_AMSK_S2_RSRC_OFFSET = 13;
        constexpr   int SLG_AMSK_S2_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S2_FUNC = 0x1fff;
        constexpr   int SLG_AMSK_S2_FUNC_OFFSET = 0;
        constexpr   int SLG_AMSK_S2_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_DTRG_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_DTRG_S2 = 0xb20;
        constexpr   XDB::REG_MASK_TYPE SLG_DTRG_S2_DATA = 0xffffffff;
        constexpr   int SLG_DTRG_S2_DATA_OFFSET = 0;
        constexpr   int SLG_DTRG_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_DMSK_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_DMSK_S2 = 0xb24;
        constexpr   XDB::REG_MASK_TYPE SLG_DMSK_S2_MASK = 0xffffffff;
        constexpr   int SLG_DMSK_S2_MASK_OFFSET = 0;
        constexpr   int SLG_DMSK_S2_MASK_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXIO_S2
        constexpr  XDB::REG_ADDR_TYPE SST_MAXIO_S2 = 0xb40;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S2_RST = 0x80000000;
        constexpr   int SST_MAXIO_S2_RST_OFFSET = 31;
        constexpr   int SST_MAXIO_S2_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S2_RDACNT = 0x3ff0000;
        constexpr   int SST_MAXIO_S2_RDACNT_OFFSET = 16;
        constexpr   int SST_MAXIO_S2_RDACNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S2_INFCNT = 0x7ff;
        constexpr   int SST_MAXIO_S2_INFCNT_OFFSET = 0;
        constexpr   int SST_MAXIO_S2_INFCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXQ_S2
        constexpr  XDB::REG_ADDR_TYPE SST_MAXQ_S2 = 0xb44;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S2_HTIM = 0x7f0000;
        constexpr   int SST_MAXQ_S2_HTIM_OFFSET = 16;
        constexpr   int SST_MAXQ_S2_HTIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S2_WCNT = 0x3ff;
        constexpr   int SST_MAXQ_S2_WCNT_OFFSET = 0;
        constexpr   int SST_MAXQ_S2_WCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QCPU_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QCPU_S2 = 0xb50;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S2_OVF = 0x100000;
        constexpr   int SST_QCPU_S2_OVF_OFFSET = 20;
        constexpr   int SST_QCPU_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S2_CTR = 0xfffff;
        constexpr   int SST_QCPU_S2_CTR_OFFSET = 0;
        constexpr   int SST_QCPU_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDSQ_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QDSQ_S2 = 0xb54;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S2_OVF = 0x100000;
        constexpr   int SST_QDSQ_S2_OVF_OFFSET = 20;
        constexpr   int SST_QDSQ_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S2_CTR = 0xfffff;
        constexpr   int SST_QDSQ_S2_CTR_OFFSET = 0;
        constexpr   int SST_QDSQ_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QSTP_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QSTP_S2 = 0xb58;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S2_OVF = 0x100000;
        constexpr   int SST_QSTP_S2_OVF_OFFSET = 20;
        constexpr   int SST_QSTP_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S2_CTR = 0xfffff;
        constexpr   int SST_QSTP_S2_CTR_OFFSET = 0;
        constexpr   int SST_QSTP_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDMA_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QDMA_S2 = 0xb5c;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S2_OVF = 0x100000;
        constexpr   int SST_QDMA_S2_OVF_OFFSET = 20;
        constexpr   int SST_QDMA_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S2_CTR = 0xfffff;
        constexpr   int SST_QDMA_S2_CTR_OFFSET = 0;
        constexpr   int SST_QDMA_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DCPU_S2
        constexpr  XDB::REG_ADDR_TYPE SST_DCPU_S2 = 0xb60;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S2_OVF = 0x100000;
        constexpr   int SST_DCPU_S2_OVF_OFFSET = 20;
        constexpr   int SST_DCPU_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S2_CTR = 0xfffff;
        constexpr   int SST_DCPU_S2_CTR_OFFSET = 0;
        constexpr   int SST_DCPU_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDSQ_S2
        constexpr  XDB::REG_ADDR_TYPE SST_DDSQ_S2 = 0xb64;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S2_OVF = 0x100000;
        constexpr   int SST_DDSQ_S2_OVF_OFFSET = 20;
        constexpr   int SST_DDSQ_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S2_CTR = 0xfffff;
        constexpr   int SST_DDSQ_S2_CTR_OFFSET = 0;
        constexpr   int SST_DDSQ_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDMA_S2
        constexpr  XDB::REG_ADDR_TYPE SST_DDMA_S2 = 0xb6c;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S2_OVF = 0x100000;
        constexpr   int SST_DDMA_S2_OVF_OFFSET = 20;
        constexpr   int SST_DDMA_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S2_QCTR = 0xfffff;
        constexpr   int SST_DDMA_S2_QCTR_OFFSET = 0;
        constexpr   int SST_DDMA_S2_QCTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_S2 = 0xb80;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_S2_DATA = 0xffffffff;
        constexpr   int DBG_INF_S2_DATA_OFFSET = 0;
        constexpr   int DBG_INF_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_P_S2 = 0xb84;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_P_S2_ADR = 0x3ff;
        constexpr   int DBG_INF_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_INF_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_S2 = 0xb88;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_S2_DATA = 0xffffffff;
        constexpr   int DBG_CMQ_S2_DATA_OFFSET = 0;
        constexpr   int DBG_CMQ_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_P_S2 = 0xb8c;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_P_S2_ADR = 0x3ff;
        constexpr   int DBG_CMQ_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_CMQ_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_S2 = 0xb90;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_S2_DATA = 0xffffffff;
        constexpr   int DBG_RDA_S2_DATA_OFFSET = 0;
        constexpr   int DBG_RDA_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_P_S2 = 0xb94;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_P_S2_ADR = 0x3ff;
        constexpr   int DBG_RDA_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_RDA_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_S2 = 0xba0;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_S2_DATA = 0xffffffff;
        constexpr   int DBG_DSQ_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DSQ_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_P_S2 = 0xba4;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_P_S2_ADR = 0xff;
        constexpr   int DBG_DSQ_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DSQ_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_S2 = 0xb98;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_S2_DATA = 0xffffffff;
        constexpr   int DBG_STP_S2_DATA_OFFSET = 0;
        constexpr   int DBG_STP_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_P_S2 = 0xb9c;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_P_S2_ADR = 0x1ff;
        constexpr   int DBG_STP_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_STP_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_S2 = 0xba8;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_S2_DATA = 0xffffffff;
        constexpr   int DBG_DTA_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DTA_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_P_S2 = 0xbac;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_P_S2_ADR = 0x3ff;
        constexpr   int DBG_DTA_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DTA_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_S2 = 0xbb0;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_S2_DATA = 0xffffffff;
        constexpr   int DBG_DCPL_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DCPL_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_P_S2 = 0xbb4;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_P_S2_ADR = 0x1fff;
        constexpr   int DBG_DCPL_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DCPL_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_S2 = 0xbb8;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_S2_DATA = 0xffffffff;
        constexpr   int DBG_DMRX_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DMRX_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_P_S2 = 0xbbc;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_P_S2_ADR = 0x3ff;
        constexpr   int DBG_DMRX_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DMRX_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_S2 = 0xbc0;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_S2_DATA = 0xffffffff;
        constexpr   int DBG_ICDC_S2_DATA_OFFSET = 0;
        constexpr   int DBG_ICDC_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_P_S2 = 0xbc4;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_P_S2_ADR = 0x1ff;
        constexpr   int DBG_ICDC_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_ICDC_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_S2 = 0xbc8;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_S2_DATA = 0xffffffff;
        constexpr   int DBG_ISDC_S2_DATA_OFFSET = 0;
        constexpr   int DBG_ISDC_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_P_S2 = 0xbcc;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_P_S2_ADR = 0x1ff;
        constexpr   int DBG_ISDC_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_ISDC_P_S2_ADR_RESET = 0x0;
      // End Module CPI_Dbg_Segment
      // Begin Module CPI_Seg0_Pg48_to_SegIF_pg0
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S3
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S3 = 0xc04;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S3_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S3_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S3
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S3 = 0xc08;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S3_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S3_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S3
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S3 = 0xc0c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S3_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S3_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S3
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL_S3 = 0xc10;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_S3_RO_DAT = 0xffffffff;
        constexpr   int SBUS_CTL_S3_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_CTL_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S3
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT_S3 = 0xc14;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_S3_RO_DAT = 0xffffffff;
        constexpr   int SBUS_STAT_S3_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_STAT_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S3
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S3 = 0xc20;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S3_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S3_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S3
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S3 = 0xc24;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S3_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S3_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S3
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S3 = 0xc28;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S3_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S3_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S3
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S3 = 0xc30;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S3_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S3_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S3
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S3 = 0xc34;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S3_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S3_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S3
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S3 = 0xc38;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S3_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S3_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S3
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S3 = 0xc3c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S3_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S3_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S3
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S3 = 0xc44;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S3_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S3_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S3
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S3 = 0xc4c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S3_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S3_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S3
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S3 = 0xc58;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S3_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S3_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S3
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S3 = 0xc54;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S3_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S3_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S3
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S3 = 0xc60;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S3_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S3_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S3
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S3 = 0xc64;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S3_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S3_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S3
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S3 = 0xc68;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S3_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S3_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S3
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S3 = 0xc6c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S3_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S3_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S3
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S3 = 0xcd0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S3_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S3_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S3
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S3 = 0xcd4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S3_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S3_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S3
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S3 = 0xcd8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S3_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S3_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S3_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVTRG_DLY_S3
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY_S3 = 0xcdc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_S3_RO_DAT = 0xffffffff;
        constexpr   int EVTRG_DLY_S3_RO_DAT_OFFSET = 0;
        constexpr   int EVTRG_DLY_S3_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg48_to_SegIF_pg0
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S3
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKL_S3 = 0xd00;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKL_S3_DAT = 0xffffffff;
        constexpr   int MIR_MSKL_S3_DAT_OFFSET = 0;
        constexpr   int MIR_MSKL_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S3
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKU_S3 = 0xd04;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKU_S3_DAT = 0xffffff;
        constexpr   int MIR_MSKU_S3_DAT_OFFSET = 0;
        constexpr   int MIR_MSKU_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_POLL_S3 = 0xd08;
        constexpr   XDB::REG_MASK_TYPE ITR_POLL_S3_DAT = 0xffffffff;
        constexpr   int ITR_POLL_S3_DAT_OFFSET = 0;
        constexpr   int ITR_POLL_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_POLU_S3 = 0xd0c;
        constexpr   XDB::REG_MASK_TYPE ITR_POLU_S3_DAT = 0xffffff;
        constexpr   int ITR_POLU_S3_DAT_OFFSET = 0;
        constexpr   int ITR_POLU_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGL_S3 = 0xd10;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGL_S3_DAT = 0xffffffff;
        constexpr   int ITR_EDGL_S3_DAT_OFFSET = 0;
        constexpr   int ITR_EDGL_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGU_S3 = 0xd14;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGU_S3_DAT = 0xffffff;
        constexpr   int ITR_EDGU_S3_DAT_OFFSET = 0;
        constexpr   int ITR_EDGU_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAL_S3 = 0xd18;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAL_S3_DAT = 0xffffffff;
        constexpr   int ITR_ENAL_S3_DAT_OFFSET = 0;
        constexpr   int ITR_ENAL_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAU_S3 = 0xd1c;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAU_S3_DAT = 0x1ffffff;
        constexpr   int ITR_ENAU_S3_DAT_OFFSET = 0;
        constexpr   int ITR_ENAU_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_MODL_S3 = 0xd20;
        constexpr   XDB::REG_MASK_TYPE ITR_MODL_S3_DAT = 0xffffffff;
        constexpr   int ITR_MODL_S3_DAT_OFFSET = 0;
        constexpr   int ITR_MODL_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_MODU_S3 = 0xd24;
        constexpr   XDB::REG_MASK_TYPE ITR_MODU_S3_DAT = 0xffffff;
        constexpr   int ITR_MODU_S3_DAT_OFFSET = 0;
        constexpr   int ITR_MODU_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSL_S3 = 0xd28;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSL_S3_DAT = 0xffffffff;
        constexpr   int ITR_CAUSL_S3_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSL_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSU_S3 = 0xd2c;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSU_S3_DAT = 0xffffff;
        constexpr   int ITR_CAUSU_S3_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSU_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALL_S3 = 0xd30;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALL_S3_DAT = 0xffffffff;
        constexpr   int ITR_CFALL_S3_DAT_OFFSET = 0;
        constexpr   int ITR_CFALL_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S3
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALU_S3 = 0xd34;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALU_S3_DAT = 0xffffff;
        constexpr   int ITR_CFALU_S3_DAT_OFFSET = 0;
        constexpr   int ITR_CFALU_S3_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S3
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCL_S3 = 0xd38;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCL_S3_DAT = 0xffffffff;
        constexpr   int MIR_ACCL_S3_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S3
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCU_S3 = 0xd3c;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCU_S3_DAT = 0x1ffffff;
        constexpr   int MIR_ACCU_S3_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S3
        constexpr  XDB::REG_ADDR_TYPE MIR_CTR_S3 = 0xd40;
        constexpr   XDB::REG_MASK_TYPE MIR_CTR_S3_DAT = 0xffff;
        constexpr   int MIR_CTR_S3_DAT_OFFSET = 0;
        constexpr   int MIR_CTR_S3_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Dbg_Segment
        // Definitions for CPI_Dbg_Segment::SLG_MEM_S3
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_S3 = 0xf08;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_S3_DATA = 0xffffffff;
        constexpr   int SLG_MEM_S3_DATA_OFFSET = 0;
        constexpr   int SLG_MEM_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_MEM_P_S3
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_P_S3 = 0xf0c;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S3_WADR_WE = 0x80000000;
        constexpr   int SLG_MEM_P_S3_WADR_WE_OFFSET = 31;
        constexpr   int SLG_MEM_P_S3_WADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S3_WADR = 0x1ff0000;
        constexpr   int SLG_MEM_P_S3_WADR_OFFSET = 16;
        constexpr   int SLG_MEM_P_S3_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S3_RADR_WE = 0x8000;
        constexpr   int SLG_MEM_P_S3_RADR_WE_OFFSET = 15;
        constexpr   int SLG_MEM_P_S3_RADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S3_RADR = 0x3ff;
        constexpr   int SLG_MEM_P_S3_RADR_OFFSET = 0;
        constexpr   int SLG_MEM_P_S3_RADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_CSR_S3
        constexpr  XDB::REG_ADDR_TYPE SLG_CSR_S3 = 0xf10;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_TRG = 0x80000000;
        constexpr   int SLG_CSR_S3_TRG_OFFSET = 31;
        constexpr   int SLG_CSR_S3_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_TRGAD = 0x40000000;
        constexpr   int SLG_CSR_S3_TRGAD_OFFSET = 30;
        constexpr   int SLG_CSR_S3_TRGAD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_TRGRD = 0x20000000;
        constexpr   int SLG_CSR_S3_TRGRD_OFFSET = 29;
        constexpr   int SLG_CSR_S3_TRGRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_TRGWR = 0x10000000;
        constexpr   int SLG_CSR_S3_TRGWR_OFFSET = 28;
        constexpr   int SLG_CSR_S3_TRGWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_TRG_EN_WE = 0x4000000;
        constexpr   int SLG_CSR_S3_TRG_EN_WE_OFFSET = 26;
        constexpr   int SLG_CSR_S3_TRG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_RDT_EN = 0x2000000;
        constexpr   int SLG_CSR_S3_RDT_EN_OFFSET = 25;
        constexpr   int SLG_CSR_S3_RDT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_WRT_EN = 0x1000000;
        constexpr   int SLG_CSR_S3_WRT_EN_OFFSET = 24;
        constexpr   int SLG_CSR_S3_WRT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_HDRFLT_WE = 0x80000;
        constexpr   int SLG_CSR_S3_HDRFLT_WE_OFFSET = 19;
        constexpr   int SLG_CSR_S3_HDRFLT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_HDRFLT = 0x40000;
        constexpr   int SLG_CSR_S3_HDRFLT_OFFSET = 18;
        constexpr   int SLG_CSR_S3_HDRFLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_CP_SZ_WE = 0x20000;
        constexpr   int SLG_CSR_S3_CP_SZ_WE_OFFSET = 17;
        constexpr   int SLG_CSR_S3_CP_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_CP_SZ = 0x3fe0;
        constexpr   int SLG_CSR_S3_CP_SZ_OFFSET = 5;
        constexpr   int SLG_CSR_S3_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_TRIG_WE = 0x10;
        constexpr   int SLG_CSR_S3_TRIG_WE_OFFSET = 4;
        constexpr   int SLG_CSR_S3_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_GBL = 0x8;
        constexpr   int SLG_CSR_S3_GBL_OFFSET = 3;
        constexpr   int SLG_CSR_S3_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_SEL = 0x4;
        constexpr   int SLG_CSR_S3_SEL_OFFSET = 2;
        constexpr   int SLG_CSR_S3_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_EN_WE = 0x2;
        constexpr   int SLG_CSR_S3_EN_WE_OFFSET = 1;
        constexpr   int SLG_CSR_S3_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S3_EN = 0x1;
        constexpr   int SLG_CSR_S3_EN_OFFSET = 0;
        constexpr   int SLG_CSR_S3_EN_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S3
        constexpr  XDB::REG_ADDR_TYPE SLG_HLDOFF_S3 = 0xf14;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S3_TCNT = 0xffff0000;
        constexpr   int SLG_HLDOFF_S3_TCNT_OFFSET = 16;
        constexpr   int SLG_HLDOFF_S3_TCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S3_TVAL = 0xffff;
        constexpr   int SLG_HLDOFF_S3_TVAL_OFFSET = 0;
        constexpr   int SLG_HLDOFF_S3_TVAL_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_TADR_S3
        constexpr  XDB::REG_ADDR_TYPE SLG_TADR_S3 = 0xf18;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S3_RSRC = 0xffe000;
        constexpr   int SLG_TADR_S3_RSRC_OFFSET = 13;
        constexpr   int SLG_TADR_S3_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S3_FUNC = 0x1fff;
        constexpr   int SLG_TADR_S3_FUNC_OFFSET = 0;
        constexpr   int SLG_TADR_S3_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_AMSK_S3
        constexpr  XDB::REG_ADDR_TYPE SLG_AMSK_S3 = 0xf1c;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S3_RSRC = 0xffe000;
        constexpr   int SLG_AMSK_S3_RSRC_OFFSET = 13;
        constexpr   int SLG_AMSK_S3_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S3_FUNC = 0x1fff;
        constexpr   int SLG_AMSK_S3_FUNC_OFFSET = 0;
        constexpr   int SLG_AMSK_S3_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_DTRG_S3
        constexpr  XDB::REG_ADDR_TYPE SLG_DTRG_S3 = 0xf20;
        constexpr   XDB::REG_MASK_TYPE SLG_DTRG_S3_DATA = 0xffffffff;
        constexpr   int SLG_DTRG_S3_DATA_OFFSET = 0;
        constexpr   int SLG_DTRG_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_DMSK_S3
        constexpr  XDB::REG_ADDR_TYPE SLG_DMSK_S3 = 0xf24;
        constexpr   XDB::REG_MASK_TYPE SLG_DMSK_S3_MASK = 0xffffffff;
        constexpr   int SLG_DMSK_S3_MASK_OFFSET = 0;
        constexpr   int SLG_DMSK_S3_MASK_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXIO_S3
        constexpr  XDB::REG_ADDR_TYPE SST_MAXIO_S3 = 0xf40;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S3_RST = 0x80000000;
        constexpr   int SST_MAXIO_S3_RST_OFFSET = 31;
        constexpr   int SST_MAXIO_S3_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S3_RDACNT = 0x3ff0000;
        constexpr   int SST_MAXIO_S3_RDACNT_OFFSET = 16;
        constexpr   int SST_MAXIO_S3_RDACNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S3_INFCNT = 0x7ff;
        constexpr   int SST_MAXIO_S3_INFCNT_OFFSET = 0;
        constexpr   int SST_MAXIO_S3_INFCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXQ_S3
        constexpr  XDB::REG_ADDR_TYPE SST_MAXQ_S3 = 0xf44;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S3_HTIM = 0x7f0000;
        constexpr   int SST_MAXQ_S3_HTIM_OFFSET = 16;
        constexpr   int SST_MAXQ_S3_HTIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S3_WCNT = 0x3ff;
        constexpr   int SST_MAXQ_S3_WCNT_OFFSET = 0;
        constexpr   int SST_MAXQ_S3_WCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QCPU_S3
        constexpr  XDB::REG_ADDR_TYPE SST_QCPU_S3 = 0xf50;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S3_OVF = 0x100000;
        constexpr   int SST_QCPU_S3_OVF_OFFSET = 20;
        constexpr   int SST_QCPU_S3_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S3_CTR = 0xfffff;
        constexpr   int SST_QCPU_S3_CTR_OFFSET = 0;
        constexpr   int SST_QCPU_S3_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDSQ_S3
        constexpr  XDB::REG_ADDR_TYPE SST_QDSQ_S3 = 0xf54;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S3_OVF = 0x100000;
        constexpr   int SST_QDSQ_S3_OVF_OFFSET = 20;
        constexpr   int SST_QDSQ_S3_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S3_CTR = 0xfffff;
        constexpr   int SST_QDSQ_S3_CTR_OFFSET = 0;
        constexpr   int SST_QDSQ_S3_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QSTP_S3
        constexpr  XDB::REG_ADDR_TYPE SST_QSTP_S3 = 0xf58;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S3_OVF = 0x100000;
        constexpr   int SST_QSTP_S3_OVF_OFFSET = 20;
        constexpr   int SST_QSTP_S3_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S3_CTR = 0xfffff;
        constexpr   int SST_QSTP_S3_CTR_OFFSET = 0;
        constexpr   int SST_QSTP_S3_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDMA_S3
        constexpr  XDB::REG_ADDR_TYPE SST_QDMA_S3 = 0xf5c;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S3_OVF = 0x100000;
        constexpr   int SST_QDMA_S3_OVF_OFFSET = 20;
        constexpr   int SST_QDMA_S3_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S3_CTR = 0xfffff;
        constexpr   int SST_QDMA_S3_CTR_OFFSET = 0;
        constexpr   int SST_QDMA_S3_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DCPU_S3
        constexpr  XDB::REG_ADDR_TYPE SST_DCPU_S3 = 0xf60;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S3_OVF = 0x100000;
        constexpr   int SST_DCPU_S3_OVF_OFFSET = 20;
        constexpr   int SST_DCPU_S3_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S3_CTR = 0xfffff;
        constexpr   int SST_DCPU_S3_CTR_OFFSET = 0;
        constexpr   int SST_DCPU_S3_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDSQ_S3
        constexpr  XDB::REG_ADDR_TYPE SST_DDSQ_S3 = 0xf64;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S3_OVF = 0x100000;
        constexpr   int SST_DDSQ_S3_OVF_OFFSET = 20;
        constexpr   int SST_DDSQ_S3_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S3_CTR = 0xfffff;
        constexpr   int SST_DDSQ_S3_CTR_OFFSET = 0;
        constexpr   int SST_DDSQ_S3_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDMA_S3
        constexpr  XDB::REG_ADDR_TYPE SST_DDMA_S3 = 0xf6c;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S3_OVF = 0x100000;
        constexpr   int SST_DDMA_S3_OVF_OFFSET = 20;
        constexpr   int SST_DDMA_S3_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S3_QCTR = 0xfffff;
        constexpr   int SST_DDMA_S3_QCTR_OFFSET = 0;
        constexpr   int SST_DDMA_S3_QCTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_S3 = 0xf80;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_S3_DATA = 0xffffffff;
        constexpr   int DBG_INF_S3_DATA_OFFSET = 0;
        constexpr   int DBG_INF_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_P_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_P_S3 = 0xf84;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_P_S3_ADR = 0x3ff;
        constexpr   int DBG_INF_P_S3_ADR_OFFSET = 0;
        constexpr   int DBG_INF_P_S3_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_S3 = 0xf88;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_S3_DATA = 0xffffffff;
        constexpr   int DBG_CMQ_S3_DATA_OFFSET = 0;
        constexpr   int DBG_CMQ_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_P_S3 = 0xf8c;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_P_S3_ADR = 0x3ff;
        constexpr   int DBG_CMQ_P_S3_ADR_OFFSET = 0;
        constexpr   int DBG_CMQ_P_S3_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_S3 = 0xf90;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_S3_DATA = 0xffffffff;
        constexpr   int DBG_RDA_S3_DATA_OFFSET = 0;
        constexpr   int DBG_RDA_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_P_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_P_S3 = 0xf94;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_P_S3_ADR = 0x3ff;
        constexpr   int DBG_RDA_P_S3_ADR_OFFSET = 0;
        constexpr   int DBG_RDA_P_S3_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_S3 = 0xfa0;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_S3_DATA = 0xffffffff;
        constexpr   int DBG_DSQ_S3_DATA_OFFSET = 0;
        constexpr   int DBG_DSQ_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_P_S3 = 0xfa4;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_P_S3_ADR = 0xff;
        constexpr   int DBG_DSQ_P_S3_ADR_OFFSET = 0;
        constexpr   int DBG_DSQ_P_S3_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_S3 = 0xf98;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_S3_DATA = 0xffffffff;
        constexpr   int DBG_STP_S3_DATA_OFFSET = 0;
        constexpr   int DBG_STP_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_P_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_P_S3 = 0xf9c;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_P_S3_ADR = 0x1ff;
        constexpr   int DBG_STP_P_S3_ADR_OFFSET = 0;
        constexpr   int DBG_STP_P_S3_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_S3 = 0xfa8;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_S3_DATA = 0xffffffff;
        constexpr   int DBG_DTA_S3_DATA_OFFSET = 0;
        constexpr   int DBG_DTA_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_P_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_P_S3 = 0xfac;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_P_S3_ADR = 0x3ff;
        constexpr   int DBG_DTA_P_S3_ADR_OFFSET = 0;
        constexpr   int DBG_DTA_P_S3_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_S3 = 0xfb0;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_S3_DATA = 0xffffffff;
        constexpr   int DBG_DCPL_S3_DATA_OFFSET = 0;
        constexpr   int DBG_DCPL_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_P_S3 = 0xfb4;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_P_S3_ADR = 0x1fff;
        constexpr   int DBG_DCPL_P_S3_ADR_OFFSET = 0;
        constexpr   int DBG_DCPL_P_S3_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_S3 = 0xfb8;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_S3_DATA = 0xffffffff;
        constexpr   int DBG_DMRX_S3_DATA_OFFSET = 0;
        constexpr   int DBG_DMRX_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_P_S3 = 0xfbc;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_P_S3_ADR = 0x3ff;
        constexpr   int DBG_DMRX_P_S3_ADR_OFFSET = 0;
        constexpr   int DBG_DMRX_P_S3_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_S3 = 0xfc0;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_S3_DATA = 0xffffffff;
        constexpr   int DBG_ICDC_S3_DATA_OFFSET = 0;
        constexpr   int DBG_ICDC_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_P_S3 = 0xfc4;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_P_S3_ADR = 0x1ff;
        constexpr   int DBG_ICDC_P_S3_ADR_OFFSET = 0;
        constexpr   int DBG_ICDC_P_S3_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_S3 = 0xfc8;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_S3_DATA = 0xffffffff;
        constexpr   int DBG_ISDC_S3_DATA_OFFSET = 0;
        constexpr   int DBG_ISDC_S3_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S3
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_P_S3 = 0xfcc;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_P_S3_ADR = 0x1ff;
        constexpr   int DBG_ISDC_P_S3_ADR_OFFSET = 0;
        constexpr   int DBG_ISDC_P_S3_ADR_RESET = 0x0;
      // End Module CPI_Dbg_Segment
      // Begin Module CPI_Seg0_Pg48_to_SegIF_pg0
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S4
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S4 = 0x1004;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S4_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S4_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S4
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S4 = 0x1008;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S4_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S4_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S4
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S4 = 0x100c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S4_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S4_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S4
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL_S4 = 0x1010;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_S4_RO_DAT = 0xffffffff;
        constexpr   int SBUS_CTL_S4_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_CTL_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S4
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT_S4 = 0x1014;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_S4_RO_DAT = 0xffffffff;
        constexpr   int SBUS_STAT_S4_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_STAT_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S4
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S4 = 0x1020;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S4_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S4_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S4
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S4 = 0x1024;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S4_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S4_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S4
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S4 = 0x1028;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S4_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S4_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S4
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S4 = 0x1030;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S4_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S4_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S4
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S4 = 0x1034;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S4_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S4_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S4
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S4 = 0x1038;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S4_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S4_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S4
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S4 = 0x103c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S4_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S4_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S4
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S4 = 0x1044;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S4_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S4_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S4
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S4 = 0x104c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S4_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S4_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S4
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S4 = 0x1058;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S4_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S4_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S4
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S4 = 0x1054;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S4_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S4_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S4
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S4 = 0x1060;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S4_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S4_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S4
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S4 = 0x1064;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S4_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S4_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S4
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S4 = 0x1068;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S4_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S4_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S4
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S4 = 0x106c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S4_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S4_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S4
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S4 = 0x10d0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S4_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S4_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S4
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S4 = 0x10d4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S4_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S4_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S4
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S4 = 0x10d8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S4_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S4_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S4_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVTRG_DLY_S4
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY_S4 = 0x10dc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_S4_RO_DAT = 0xffffffff;
        constexpr   int EVTRG_DLY_S4_RO_DAT_OFFSET = 0;
        constexpr   int EVTRG_DLY_S4_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg48_to_SegIF_pg0
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S4
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKL_S4 = 0x1100;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKL_S4_DAT = 0xffffffff;
        constexpr   int MIR_MSKL_S4_DAT_OFFSET = 0;
        constexpr   int MIR_MSKL_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S4
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKU_S4 = 0x1104;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKU_S4_DAT = 0xffffff;
        constexpr   int MIR_MSKU_S4_DAT_OFFSET = 0;
        constexpr   int MIR_MSKU_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_POLL_S4 = 0x1108;
        constexpr   XDB::REG_MASK_TYPE ITR_POLL_S4_DAT = 0xffffffff;
        constexpr   int ITR_POLL_S4_DAT_OFFSET = 0;
        constexpr   int ITR_POLL_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_POLU_S4 = 0x110c;
        constexpr   XDB::REG_MASK_TYPE ITR_POLU_S4_DAT = 0xffffff;
        constexpr   int ITR_POLU_S4_DAT_OFFSET = 0;
        constexpr   int ITR_POLU_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGL_S4 = 0x1110;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGL_S4_DAT = 0xffffffff;
        constexpr   int ITR_EDGL_S4_DAT_OFFSET = 0;
        constexpr   int ITR_EDGL_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGU_S4 = 0x1114;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGU_S4_DAT = 0xffffff;
        constexpr   int ITR_EDGU_S4_DAT_OFFSET = 0;
        constexpr   int ITR_EDGU_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAL_S4 = 0x1118;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAL_S4_DAT = 0xffffffff;
        constexpr   int ITR_ENAL_S4_DAT_OFFSET = 0;
        constexpr   int ITR_ENAL_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAU_S4 = 0x111c;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAU_S4_DAT = 0x1ffffff;
        constexpr   int ITR_ENAU_S4_DAT_OFFSET = 0;
        constexpr   int ITR_ENAU_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_MODL_S4 = 0x1120;
        constexpr   XDB::REG_MASK_TYPE ITR_MODL_S4_DAT = 0xffffffff;
        constexpr   int ITR_MODL_S4_DAT_OFFSET = 0;
        constexpr   int ITR_MODL_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_MODU_S4 = 0x1124;
        constexpr   XDB::REG_MASK_TYPE ITR_MODU_S4_DAT = 0xffffff;
        constexpr   int ITR_MODU_S4_DAT_OFFSET = 0;
        constexpr   int ITR_MODU_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSL_S4 = 0x1128;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSL_S4_DAT = 0xffffffff;
        constexpr   int ITR_CAUSL_S4_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSL_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSU_S4 = 0x112c;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSU_S4_DAT = 0xffffff;
        constexpr   int ITR_CAUSU_S4_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSU_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALL_S4 = 0x1130;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALL_S4_DAT = 0xffffffff;
        constexpr   int ITR_CFALL_S4_DAT_OFFSET = 0;
        constexpr   int ITR_CFALL_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S4
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALU_S4 = 0x1134;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALU_S4_DAT = 0xffffff;
        constexpr   int ITR_CFALU_S4_DAT_OFFSET = 0;
        constexpr   int ITR_CFALU_S4_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S4
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCL_S4 = 0x1138;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCL_S4_DAT = 0xffffffff;
        constexpr   int MIR_ACCL_S4_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S4
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCU_S4 = 0x113c;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCU_S4_DAT = 0x1ffffff;
        constexpr   int MIR_ACCU_S4_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S4
        constexpr  XDB::REG_ADDR_TYPE MIR_CTR_S4 = 0x1140;
        constexpr   XDB::REG_MASK_TYPE MIR_CTR_S4_DAT = 0xffff;
        constexpr   int MIR_CTR_S4_DAT_OFFSET = 0;
        constexpr   int MIR_CTR_S4_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Dbg_Segment
        // Definitions for CPI_Dbg_Segment::SLG_MEM_S4
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_S4 = 0x1308;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_S4_DATA = 0xffffffff;
        constexpr   int SLG_MEM_S4_DATA_OFFSET = 0;
        constexpr   int SLG_MEM_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_MEM_P_S4
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_P_S4 = 0x130c;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S4_WADR_WE = 0x80000000;
        constexpr   int SLG_MEM_P_S4_WADR_WE_OFFSET = 31;
        constexpr   int SLG_MEM_P_S4_WADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S4_WADR = 0x1ff0000;
        constexpr   int SLG_MEM_P_S4_WADR_OFFSET = 16;
        constexpr   int SLG_MEM_P_S4_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S4_RADR_WE = 0x8000;
        constexpr   int SLG_MEM_P_S4_RADR_WE_OFFSET = 15;
        constexpr   int SLG_MEM_P_S4_RADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S4_RADR = 0x3ff;
        constexpr   int SLG_MEM_P_S4_RADR_OFFSET = 0;
        constexpr   int SLG_MEM_P_S4_RADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_CSR_S4
        constexpr  XDB::REG_ADDR_TYPE SLG_CSR_S4 = 0x1310;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_TRG = 0x80000000;
        constexpr   int SLG_CSR_S4_TRG_OFFSET = 31;
        constexpr   int SLG_CSR_S4_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_TRGAD = 0x40000000;
        constexpr   int SLG_CSR_S4_TRGAD_OFFSET = 30;
        constexpr   int SLG_CSR_S4_TRGAD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_TRGRD = 0x20000000;
        constexpr   int SLG_CSR_S4_TRGRD_OFFSET = 29;
        constexpr   int SLG_CSR_S4_TRGRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_TRGWR = 0x10000000;
        constexpr   int SLG_CSR_S4_TRGWR_OFFSET = 28;
        constexpr   int SLG_CSR_S4_TRGWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_TRG_EN_WE = 0x4000000;
        constexpr   int SLG_CSR_S4_TRG_EN_WE_OFFSET = 26;
        constexpr   int SLG_CSR_S4_TRG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_RDT_EN = 0x2000000;
        constexpr   int SLG_CSR_S4_RDT_EN_OFFSET = 25;
        constexpr   int SLG_CSR_S4_RDT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_WRT_EN = 0x1000000;
        constexpr   int SLG_CSR_S4_WRT_EN_OFFSET = 24;
        constexpr   int SLG_CSR_S4_WRT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_HDRFLT_WE = 0x80000;
        constexpr   int SLG_CSR_S4_HDRFLT_WE_OFFSET = 19;
        constexpr   int SLG_CSR_S4_HDRFLT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_HDRFLT = 0x40000;
        constexpr   int SLG_CSR_S4_HDRFLT_OFFSET = 18;
        constexpr   int SLG_CSR_S4_HDRFLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_CP_SZ_WE = 0x20000;
        constexpr   int SLG_CSR_S4_CP_SZ_WE_OFFSET = 17;
        constexpr   int SLG_CSR_S4_CP_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_CP_SZ = 0x3fe0;
        constexpr   int SLG_CSR_S4_CP_SZ_OFFSET = 5;
        constexpr   int SLG_CSR_S4_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_TRIG_WE = 0x10;
        constexpr   int SLG_CSR_S4_TRIG_WE_OFFSET = 4;
        constexpr   int SLG_CSR_S4_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_GBL = 0x8;
        constexpr   int SLG_CSR_S4_GBL_OFFSET = 3;
        constexpr   int SLG_CSR_S4_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_SEL = 0x4;
        constexpr   int SLG_CSR_S4_SEL_OFFSET = 2;
        constexpr   int SLG_CSR_S4_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_EN_WE = 0x2;
        constexpr   int SLG_CSR_S4_EN_WE_OFFSET = 1;
        constexpr   int SLG_CSR_S4_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S4_EN = 0x1;
        constexpr   int SLG_CSR_S4_EN_OFFSET = 0;
        constexpr   int SLG_CSR_S4_EN_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S4
        constexpr  XDB::REG_ADDR_TYPE SLG_HLDOFF_S4 = 0x1314;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S4_TCNT = 0xffff0000;
        constexpr   int SLG_HLDOFF_S4_TCNT_OFFSET = 16;
        constexpr   int SLG_HLDOFF_S4_TCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S4_TVAL = 0xffff;
        constexpr   int SLG_HLDOFF_S4_TVAL_OFFSET = 0;
        constexpr   int SLG_HLDOFF_S4_TVAL_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_TADR_S4
        constexpr  XDB::REG_ADDR_TYPE SLG_TADR_S4 = 0x1318;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S4_RSRC = 0xffe000;
        constexpr   int SLG_TADR_S4_RSRC_OFFSET = 13;
        constexpr   int SLG_TADR_S4_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S4_FUNC = 0x1fff;
        constexpr   int SLG_TADR_S4_FUNC_OFFSET = 0;
        constexpr   int SLG_TADR_S4_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_AMSK_S4
        constexpr  XDB::REG_ADDR_TYPE SLG_AMSK_S4 = 0x131c;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S4_RSRC = 0xffe000;
        constexpr   int SLG_AMSK_S4_RSRC_OFFSET = 13;
        constexpr   int SLG_AMSK_S4_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S4_FUNC = 0x1fff;
        constexpr   int SLG_AMSK_S4_FUNC_OFFSET = 0;
        constexpr   int SLG_AMSK_S4_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_DTRG_S4
        constexpr  XDB::REG_ADDR_TYPE SLG_DTRG_S4 = 0x1320;
        constexpr   XDB::REG_MASK_TYPE SLG_DTRG_S4_DATA = 0xffffffff;
        constexpr   int SLG_DTRG_S4_DATA_OFFSET = 0;
        constexpr   int SLG_DTRG_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_DMSK_S4
        constexpr  XDB::REG_ADDR_TYPE SLG_DMSK_S4 = 0x1324;
        constexpr   XDB::REG_MASK_TYPE SLG_DMSK_S4_MASK = 0xffffffff;
        constexpr   int SLG_DMSK_S4_MASK_OFFSET = 0;
        constexpr   int SLG_DMSK_S4_MASK_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXIO_S4
        constexpr  XDB::REG_ADDR_TYPE SST_MAXIO_S4 = 0x1340;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S4_RST = 0x80000000;
        constexpr   int SST_MAXIO_S4_RST_OFFSET = 31;
        constexpr   int SST_MAXIO_S4_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S4_RDACNT = 0x3ff0000;
        constexpr   int SST_MAXIO_S4_RDACNT_OFFSET = 16;
        constexpr   int SST_MAXIO_S4_RDACNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S4_INFCNT = 0x7ff;
        constexpr   int SST_MAXIO_S4_INFCNT_OFFSET = 0;
        constexpr   int SST_MAXIO_S4_INFCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXQ_S4
        constexpr  XDB::REG_ADDR_TYPE SST_MAXQ_S4 = 0x1344;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S4_HTIM = 0x7f0000;
        constexpr   int SST_MAXQ_S4_HTIM_OFFSET = 16;
        constexpr   int SST_MAXQ_S4_HTIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S4_WCNT = 0x3ff;
        constexpr   int SST_MAXQ_S4_WCNT_OFFSET = 0;
        constexpr   int SST_MAXQ_S4_WCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QCPU_S4
        constexpr  XDB::REG_ADDR_TYPE SST_QCPU_S4 = 0x1350;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S4_OVF = 0x100000;
        constexpr   int SST_QCPU_S4_OVF_OFFSET = 20;
        constexpr   int SST_QCPU_S4_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S4_CTR = 0xfffff;
        constexpr   int SST_QCPU_S4_CTR_OFFSET = 0;
        constexpr   int SST_QCPU_S4_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDSQ_S4
        constexpr  XDB::REG_ADDR_TYPE SST_QDSQ_S4 = 0x1354;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S4_OVF = 0x100000;
        constexpr   int SST_QDSQ_S4_OVF_OFFSET = 20;
        constexpr   int SST_QDSQ_S4_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S4_CTR = 0xfffff;
        constexpr   int SST_QDSQ_S4_CTR_OFFSET = 0;
        constexpr   int SST_QDSQ_S4_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QSTP_S4
        constexpr  XDB::REG_ADDR_TYPE SST_QSTP_S4 = 0x1358;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S4_OVF = 0x100000;
        constexpr   int SST_QSTP_S4_OVF_OFFSET = 20;
        constexpr   int SST_QSTP_S4_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S4_CTR = 0xfffff;
        constexpr   int SST_QSTP_S4_CTR_OFFSET = 0;
        constexpr   int SST_QSTP_S4_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDMA_S4
        constexpr  XDB::REG_ADDR_TYPE SST_QDMA_S4 = 0x135c;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S4_OVF = 0x100000;
        constexpr   int SST_QDMA_S4_OVF_OFFSET = 20;
        constexpr   int SST_QDMA_S4_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S4_CTR = 0xfffff;
        constexpr   int SST_QDMA_S4_CTR_OFFSET = 0;
        constexpr   int SST_QDMA_S4_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DCPU_S4
        constexpr  XDB::REG_ADDR_TYPE SST_DCPU_S4 = 0x1360;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S4_OVF = 0x100000;
        constexpr   int SST_DCPU_S4_OVF_OFFSET = 20;
        constexpr   int SST_DCPU_S4_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S4_CTR = 0xfffff;
        constexpr   int SST_DCPU_S4_CTR_OFFSET = 0;
        constexpr   int SST_DCPU_S4_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDSQ_S4
        constexpr  XDB::REG_ADDR_TYPE SST_DDSQ_S4 = 0x1364;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S4_OVF = 0x100000;
        constexpr   int SST_DDSQ_S4_OVF_OFFSET = 20;
        constexpr   int SST_DDSQ_S4_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S4_CTR = 0xfffff;
        constexpr   int SST_DDSQ_S4_CTR_OFFSET = 0;
        constexpr   int SST_DDSQ_S4_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDMA_S4
        constexpr  XDB::REG_ADDR_TYPE SST_DDMA_S4 = 0x136c;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S4_OVF = 0x100000;
        constexpr   int SST_DDMA_S4_OVF_OFFSET = 20;
        constexpr   int SST_DDMA_S4_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S4_QCTR = 0xfffff;
        constexpr   int SST_DDMA_S4_QCTR_OFFSET = 0;
        constexpr   int SST_DDMA_S4_QCTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_S4 = 0x1380;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_S4_DATA = 0xffffffff;
        constexpr   int DBG_INF_S4_DATA_OFFSET = 0;
        constexpr   int DBG_INF_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_P_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_P_S4 = 0x1384;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_P_S4_ADR = 0x3ff;
        constexpr   int DBG_INF_P_S4_ADR_OFFSET = 0;
        constexpr   int DBG_INF_P_S4_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_S4 = 0x1388;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_S4_DATA = 0xffffffff;
        constexpr   int DBG_CMQ_S4_DATA_OFFSET = 0;
        constexpr   int DBG_CMQ_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_P_S4 = 0x138c;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_P_S4_ADR = 0x3ff;
        constexpr   int DBG_CMQ_P_S4_ADR_OFFSET = 0;
        constexpr   int DBG_CMQ_P_S4_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_S4 = 0x1390;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_S4_DATA = 0xffffffff;
        constexpr   int DBG_RDA_S4_DATA_OFFSET = 0;
        constexpr   int DBG_RDA_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_P_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_P_S4 = 0x1394;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_P_S4_ADR = 0x3ff;
        constexpr   int DBG_RDA_P_S4_ADR_OFFSET = 0;
        constexpr   int DBG_RDA_P_S4_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_S4 = 0x13a0;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_S4_DATA = 0xffffffff;
        constexpr   int DBG_DSQ_S4_DATA_OFFSET = 0;
        constexpr   int DBG_DSQ_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_P_S4 = 0x13a4;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_P_S4_ADR = 0xff;
        constexpr   int DBG_DSQ_P_S4_ADR_OFFSET = 0;
        constexpr   int DBG_DSQ_P_S4_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_S4 = 0x1398;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_S4_DATA = 0xffffffff;
        constexpr   int DBG_STP_S4_DATA_OFFSET = 0;
        constexpr   int DBG_STP_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_P_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_P_S4 = 0x139c;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_P_S4_ADR = 0x1ff;
        constexpr   int DBG_STP_P_S4_ADR_OFFSET = 0;
        constexpr   int DBG_STP_P_S4_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_S4 = 0x13a8;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_S4_DATA = 0xffffffff;
        constexpr   int DBG_DTA_S4_DATA_OFFSET = 0;
        constexpr   int DBG_DTA_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_P_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_P_S4 = 0x13ac;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_P_S4_ADR = 0x3ff;
        constexpr   int DBG_DTA_P_S4_ADR_OFFSET = 0;
        constexpr   int DBG_DTA_P_S4_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_S4 = 0x13b0;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_S4_DATA = 0xffffffff;
        constexpr   int DBG_DCPL_S4_DATA_OFFSET = 0;
        constexpr   int DBG_DCPL_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_P_S4 = 0x13b4;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_P_S4_ADR = 0x1fff;
        constexpr   int DBG_DCPL_P_S4_ADR_OFFSET = 0;
        constexpr   int DBG_DCPL_P_S4_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_S4 = 0x13b8;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_S4_DATA = 0xffffffff;
        constexpr   int DBG_DMRX_S4_DATA_OFFSET = 0;
        constexpr   int DBG_DMRX_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_P_S4 = 0x13bc;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_P_S4_ADR = 0x3ff;
        constexpr   int DBG_DMRX_P_S4_ADR_OFFSET = 0;
        constexpr   int DBG_DMRX_P_S4_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_S4 = 0x13c0;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_S4_DATA = 0xffffffff;
        constexpr   int DBG_ICDC_S4_DATA_OFFSET = 0;
        constexpr   int DBG_ICDC_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_P_S4 = 0x13c4;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_P_S4_ADR = 0x1ff;
        constexpr   int DBG_ICDC_P_S4_ADR_OFFSET = 0;
        constexpr   int DBG_ICDC_P_S4_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_S4 = 0x13c8;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_S4_DATA = 0xffffffff;
        constexpr   int DBG_ISDC_S4_DATA_OFFSET = 0;
        constexpr   int DBG_ISDC_S4_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S4
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_P_S4 = 0x13cc;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_P_S4_ADR = 0x1ff;
        constexpr   int DBG_ISDC_P_S4_ADR_OFFSET = 0;
        constexpr   int DBG_ISDC_P_S4_ADR_RESET = 0x0;
        // End Module CPI_Dbg_Segment
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIN");
            // Module CPI_Seg0_Event
            myRegs.add(new XDB::RegisterInfo("ELOGTRG", ELOGTRG, 0, 0x37f3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ELOGTRG_SHRD_WE), static_cast<unsigned int>(ELOGTRG_SHRD),
                           "WE", static_cast<unsigned int>(ELOGTRG_TRGT_WE), static_cast<unsigned int>(0x300000),
                           "WE", static_cast<unsigned int>(ELOGTRG_NOP_WE), static_cast<unsigned int>(ELOGTRG_NOP),
                           "WE", static_cast<unsigned int>(ELOGTRG_CP_SZ_WE), static_cast<unsigned int>(ELOGTRG_CP_SZ),
                           "WE", static_cast<unsigned int>(ELOGTRG_SEL_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(ELOGTRG_EN_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ELTRG_HO", ELTRG_HO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("EMSYNC_OP", EMSYNC_OP, 0, 0x10001fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EMSYNC_OP_LMSYNC), static_cast<unsigned int>(EMSYNC_OP_LMSYNC),
                           "WE", static_cast<unsigned int>(EMSYNC_OP_DAT_WE), static_cast<unsigned int>(EMSYNC_OP_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ERTC", ERTC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERXLOG", ERXLOG, 0, 0x0),
                       new XDB::MemHydrant(1024,ERXLOG_P,ERXLOG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ERXLOGFTR", ERXLOGFTR, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERXLOG_P", ERXLOG_P, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ERXLOG_P_WADR_WE), static_cast<unsigned int>(ERXLOG_P_WADR),
                           "WE", static_cast<unsigned int>(ERXLOG_P_ADR_WE), static_cast<unsigned int>(ERXLOG_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ERXLTMSK", ERXLTMSK, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERXLTRG", ERXLTRG, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERX_CSR", ERX_CSR, 0, 0x3e0ffac),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ERX_CSR_LP_WE), static_cast<unsigned int>(ERX_CSR_LP),
                           "WE", static_cast<unsigned int>(ERX_CSR_RPHS_WE), static_cast<unsigned int>(ERX_CSR_RPHS),
                           "WE", static_cast<unsigned int>(ERX_CSR_PLLEN_WE), static_cast<unsigned int>(ERX_CSR_PLLEN),
                           "WE", static_cast<unsigned int>(ERX_CSR_EN_WE), static_cast<unsigned int>(ERX_CSR_EN),
                           "WE", static_cast<unsigned int>(ERX_CSR_CHKR_WE), static_cast<unsigned int>(0x0),
                           "RC", static_cast<unsigned int>(ERX_CSR_CHKERR), static_cast<unsigned int>(ERX_CSR_CHKERR),
                           "RC", static_cast<unsigned int>(ERX_CSR_AULCK), static_cast<unsigned int>(ERX_CSR_AULCK),
                           "RC", static_cast<unsigned int>(ERX_CSR_ALCK), static_cast<unsigned int>(ERX_CSR_ALCK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ERX_ECTR", ERX_ECTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERX_EDAT", ERX_EDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERX_SOC", ERX_SOC, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("ETFRCERR", ETFRCERR, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETFRCXOR", ETFRCXOR, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETPRBS", ETPRBS, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETST_CSR", ETST_CSR, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ETST_CSR_FRC_ERR_WE), static_cast<unsigned int>(ETST_CSR_FRC_ERR),
                           "WE", static_cast<unsigned int>(ETST_CSR_START_WE), static_cast<unsigned int>(ETST_CSR_START), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ETXLOG", ETXLOG, 0, 0x0),
                       new XDB::MemHydrant(1024,ETXLOG_P,ETXLOG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ETXLOGFTR", ETXLOGFTR, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETXLOG_P", ETXLOG_P, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ETXLOG_P_WADR_WE), static_cast<unsigned int>(ETXLOG_P_WADR),
                           "WE", static_cast<unsigned int>(ETXLOG_P_ADR_WE), static_cast<unsigned int>(ETXLOG_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ETXLTMSK", ETXLTMSK, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETXLTRG", ETXLTRG, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETX_CSR", ETX_CSR, 0, 0x7f0001ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ETX_CSR_FDAT_WE), static_cast<unsigned int>(ETX_CSR_FDAT),
                           "WE", static_cast<unsigned int>(ETX_CSR_FLDBG_WE), static_cast<unsigned int>(ETX_CSR_FLDBG),
                           "WE", static_cast<unsigned int>(ETX_CSR_TXI_WE), static_cast<unsigned int>(ETX_CSR_TXI),
                           "RC", static_cast<unsigned int>(ETX_CSR_PLLCK), static_cast<unsigned int>(ETX_CSR_PLLCK),
                           "WE", static_cast<unsigned int>(ETX_CSR_SRC_WE), static_cast<unsigned int>(ETX_CSR_SRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV1DBG", EV1DBG, 0, 0xffbfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV1DBG_ALGN_EN), static_cast<unsigned int>(EV1DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV1DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV1DBG_FAIL), static_cast<unsigned int>(EV1DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV1DBG_OPC), static_cast<unsigned int>(EV1DBG_OPC),
                           "RC", static_cast<unsigned int>(EV1DBG_OPR), static_cast<unsigned int>(EV1DBG_OPR),
                           "RC", static_cast<unsigned int>(EV1DBG_EV), static_cast<unsigned int>(EV1DBG_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV1FRMCTR", EV1FRMCTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EV1RATE0", EV1RATE0, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EV1RATE0_FRC_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(EV1RATE0_MSYNC_WE), static_cast<unsigned int>(EV1RATE0_MSYNC),
                           "WE", static_cast<unsigned int>(EV1RATE0_EN_WE), static_cast<unsigned int>(EV1RATE0_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV2DBG", EV2DBG, 0, 0xffbfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV2DBG_ALGN_EN), static_cast<unsigned int>(EV2DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV2DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV2DBG_FAIL), static_cast<unsigned int>(EV2DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV2DBG_OPC), static_cast<unsigned int>(EV2DBG_OPC),
                           "RC", static_cast<unsigned int>(EV2DBG_OPR), static_cast<unsigned int>(EV2DBG_OPR),
                           "RC", static_cast<unsigned int>(EV2DBG_EV), static_cast<unsigned int>(EV2DBG_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV2FRMCTR", EV2FRMCTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EV2RATE0", EV2RATE0, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EV2RATE0_FRC_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(EV2RATE0_MSYNC_WE), static_cast<unsigned int>(EV2RATE0_MSYNC),
                           "WE", static_cast<unsigned int>(EV2RATE0_EN_WE), static_cast<unsigned int>(EV2RATE0_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVDONE_DBG", EVDONE_DBG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVFRM_DBG", EVFRM_DBG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RTC", RTC, 0, 0x0));
            // Module CPI_Seg0_Page01
            myRegs.add(new XDB::RegisterInfo("BAR5_MRR", BAR5_MRR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BRDCST_EN", BRDCST_EN, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BRDCST_EN_SEG_WE), static_cast<unsigned int>(BRDCST_EN_SEG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BRDCST_MRR", BRDCST_MRR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(BRDCST_MRR_CNT), static_cast<unsigned int>(BRDCST_MRR_CNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BRDCST_MRW", BRDCST_MRW, 0, 0xffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(BRDCST_MRW_CNT), static_cast<unsigned int>(BRDCST_MRW_CNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CALBUS", CALBUS, 0, 0xffff13ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CALBUS_CVAL_WE), static_cast<unsigned int>(CALBUS_CVAL),
                           "W", static_cast<unsigned int>(CALBUS_STORE_ALL), static_cast<unsigned int>(CALBUS_STORE_ALL),
                           "WE", static_cast<unsigned int>(CALBUS_G_WE), static_cast<unsigned int>(CALBUS_G),
                           "WE", static_cast<unsigned int>(CALBUS_LS_WE), static_cast<unsigned int>(CALBUS_LS),
                           "WE", static_cast<unsigned int>(CALBUS_HS_WE), static_cast<unsigned int>(CALBUS_HS),
                           "WE", static_cast<unsigned int>(CALBUS_LF_WE), static_cast<unsigned int>(CALBUS_LF),
                           "WE", static_cast<unsigned int>(CALBUS_HF_WE), static_cast<unsigned int>(CALBUS_HF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CKR_RST", CKR_RST, 0, 0xf),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CKR_RST_PCIE_RST), static_cast<unsigned int>(CKR_RST_PCIE_RST),
                           "W", static_cast<unsigned int>(CKR_RST_SDR_RST), static_cast<unsigned int>(CKR_RST_SDR_RST),
                           "W", static_cast<unsigned int>(CKR_RST_LCL_RST), static_cast<unsigned int>(CKR_RST_LCL_RST),
                           "W", static_cast<unsigned int>(CKR_RST_GLBL_RST), static_cast<unsigned int>(CKR_RST_GLBL_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCSYNC_CLK", DCSYNC_CLK, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCSYNC_CLK2", DCSYNC_CLK2, 0, 0x7c7fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_SWMODE_WE), static_cast<unsigned int>(DCSYNC_CLK2_SWMODE),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_SEL_WE), static_cast<unsigned int>(DCSYNC_CLK2_SEL),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_EN_WE), static_cast<unsigned int>(DCSYNC_CLK2_EN),
                           "W", static_cast<unsigned int>(DCSYNC_CLK2_RST), static_cast<unsigned int>(DCSYNC_CLK2_RST),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_PHASE_WE), static_cast<unsigned int>(DCSYNC_CLK2_PHASE),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_CNT_WE), static_cast<unsigned int>(DCSYNC_CLK2_CNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ITR_CTL", ITR_CTL, 0, 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITR_CTL_MSI_INC_WE), static_cast<unsigned int>(ITR_CTL_MSI_INC),
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_MSI_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_MSI),
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_EN_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_MIR_EN_WE), static_cast<unsigned int>(ITR_CTL_MIR_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_CLR_ERR_WE), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "W", static_cast<unsigned int>(ITR_CTL_CLR_ERR), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "WE", static_cast<unsigned int>(ITR_CTL_HOLD_OFF_WE), static_cast<unsigned int>(ITR_CTL_HOLD_OFF),
                           "WE", static_cast<unsigned int>(ITR_CTL_WD_TIMER_WE), static_cast<unsigned int>(ITR_CTL_WD_TIMER), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUL", MIR_CPUL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUU", MIR_CPUU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG0_CTL", SEG0_CTL, 0, 0x3e7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SEG0_CTL_BP_HVAUTHZD_NC_WE), static_cast<unsigned int>(SEG0_CTL_BP_HVAUTHZD_NC),
                           "WE", static_cast<unsigned int>(SEG0_CTL_HVAUTHZD_OVR_WE), static_cast<unsigned int>(SEG0_CTL_HVAUTHZD_OVR),
                           "WE", static_cast<unsigned int>(SEG0_CTL_TMO_WE), static_cast<unsigned int>(SEG0_CTL_TMO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG0_STATL", SEG0_STATL, 0, 0x3),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SEG0_STATL_TIMEOUT_STATUS), static_cast<unsigned int>(SEG0_STATL_TIMEOUT_STATUS),
                           "RC", static_cast<unsigned int>(SEG0_STATL_MSI_TIMEOUT_STATUS), static_cast<unsigned int>(SEG0_STATL_MSI_TIMEOUT_STATUS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG0_STATU", SEG0_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xff000000));
            // Module CPI_Itr_Control_S0
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S0", ITR_CAUSL_S0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSL_S0_DAT), static_cast<unsigned int>(ITR_CAUSL_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S0", ITR_CAUSU_S0, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSU_S0_DAT), static_cast<unsigned int>(ITR_CAUSU_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S0", ITR_CFALL_S0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALL_S0_DAT), static_cast<unsigned int>(ITR_CFALL_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S0", ITR_CFALU_S0, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALU_S0_DAT), static_cast<unsigned int>(ITR_CFALU_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S0", ITR_EDGL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S0", ITR_EDGU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S0", ITR_ENAL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S0", ITR_ENAU_S0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S0", ITR_MODL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S0", ITR_MODU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S0", ITR_POLL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S0", ITR_POLU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S0", MIR_ACCL_S0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCL_S0_DAT), static_cast<unsigned int>(MIR_ACCL_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S0", MIR_ACCU_S0, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCU_S0_DAT), static_cast<unsigned int>(MIR_ACCU_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S0", MIR_CTR_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S0", MIR_MSKL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S0", MIR_MSKU_S0, 0, 0xffffff));
            // Module CPI_Seg0_Debug
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP0", IPP_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP1", IPP_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP2", IPP_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP3", IPP_LOG_CMP3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CSR", IPP_LOG_CSR, 0, 0xfffe1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_SIZE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_EN_WE), static_cast<unsigned int>(IPP_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_FILT", IPP_LOG_FILT, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_FILT_BAR_WE), static_cast<unsigned int>(IPP_LOG_FILT_BAR),
                           "WE", static_cast<unsigned int>(IPP_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(IPP_LOG_FILT_EN_WE), static_cast<unsigned int>(IPP_LOG_FILT_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK0", IPP_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK1", IPP_LOG_MSK1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK2", IPP_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK3", IPP_LOG_MSK3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_PTR", IPP_LOG_PTR, 0, 0x81ff87ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_PTR_WADR_WE), static_cast<unsigned int>(IPP_LOG_PTR_WADR),
                           "WE", static_cast<unsigned int>(IPP_LOG_PTR_RADR_WE), static_cast<unsigned int>(IPP_LOG_PTR_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_RDAT", IPP_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(2048,IPP_LOG_PTR,IPP_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("IPP_PKT_ERR", IPP_PKT_ERR, 0, 0x3f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_BYTE), static_cast<unsigned int>(IPP_PKT_ERR_BYTE),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_TYPE), static_cast<unsigned int>(IPP_PKT_ERR_TYPE),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_POIS), static_cast<unsigned int>(IPP_PKT_ERR_POIS),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_LEN), static_cast<unsigned int>(IPP_PKT_ERR_LEN),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_FRM), static_cast<unsigned int>(IPP_PKT_ERR_FRM),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_PCIE), static_cast<unsigned int>(IPP_PKT_ERR_PCIE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP0", OPA_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP1", OPA_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP2", OPA_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP3", OPA_LOG_CMP3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CSR", OPA_LOG_CSR, 0, 0xfffe1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_SIZE_WE), static_cast<unsigned int>(OPA_LOG_CSR_SIZE),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_EN_WE), static_cast<unsigned int>(OPA_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_FILT", OPA_LOG_FILT, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_FILT_BAR_WE), static_cast<unsigned int>(OPA_LOG_FILT_BAR),
                           "WE", static_cast<unsigned int>(OPA_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(OPA_LOG_FILT_CAP_EN_WE), static_cast<unsigned int>(OPA_LOG_FILT_CAP_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK0", OPA_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK1", OPA_LOG_MSK1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK2", OPA_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK3", OPA_LOG_MSK3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_PTR", OPA_LOG_PTR, 0, 0x81ff87ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_PTR_WADR_WE), static_cast<unsigned int>(OPA_LOG_PTR_WADR),
                           "WE", static_cast<unsigned int>(OPA_LOG_PTR_RADR_WE), static_cast<unsigned int>(OPA_LOG_PTR_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_RDAT", OPA_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(2048,OPA_LOG_PTR,OPA_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("OPA_PKT_ERR", OPA_PKT_ERR, 0, 0xf),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_CRED), static_cast<unsigned int>(OPA_PKT_ERR_CRED),
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_LEN), static_cast<unsigned int>(OPA_PKT_ERR_LEN),
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_ARB), static_cast<unsigned int>(OPA_PKT_ERR_ARB),
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_CMD), static_cast<unsigned int>(OPA_PKT_ERR_CMD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG0STATS_MAXIOCTR", SEG0STATS_MAXIOCTR, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SEG0STATS_MAXIOCTR_SGS_RESET), static_cast<unsigned int>(SEG0STATS_MAXIOCTR_SGS_RESET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_CSR", SQR_BIST_CSR, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SQR_BIST_CSR_DAT_SEL_WE), static_cast<unsigned int>(SQR_BIST_CSR_DAT_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_DPTH", SQR_BIST_DPTH, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_EADR", SQR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_EDAT", SQR_BIST_EDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SQR_CSR_ADR", SQR_CSR_ADR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SQR_CSR_DAT", SQR_CSR_DAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SQR_ERR", SQR_ERR, 0, 0xf1f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SQR_ERR_S4_DLY), static_cast<unsigned int>(SQR_ERR_S4_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S3_DLY), static_cast<unsigned int>(SQR_ERR_S3_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S4_TIM), static_cast<unsigned int>(SQR_ERR_S4_TIM),
                           "RC", static_cast<unsigned int>(SQR_ERR_S3_TIM), static_cast<unsigned int>(SQR_ERR_S3_TIM),
                           "RC", static_cast<unsigned int>(SQR_ERR_PLL_LCK), static_cast<unsigned int>(SQR_ERR_PLL_LCK),
                           "RC", static_cast<unsigned int>(SQR_ERR_S2_DLY), static_cast<unsigned int>(SQR_ERR_S2_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S1_DLY), static_cast<unsigned int>(SQR_ERR_S1_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S2_TIM), static_cast<unsigned int>(SQR_ERR_S2_TIM),
                           "RC", static_cast<unsigned int>(SQR_ERR_S1_TIM), static_cast<unsigned int>(SQR_ERR_S1_TIM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SQR_SG0_DPADR", SQR_SG0_DPADR, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("SQR_SG0_DPDAT", SQR_SG0_DPDAT, 0, 0x0),
                       new XDB::MemHydrant(1024,SQR_SG0_DPADR,SQR_SG0_DPADR_ADR));
            // Module CPI_Seg0_Pg48_to_SegIF_pg0_S1
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL_S1", DMA_CPUL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU_S1", DMA_CPUU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR_S1", DMA_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE_S1", DSQ_BASE_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL_S1", DSQ_CTL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR_S1", DSQ_MCTR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P_S1", DSQ_MEM_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P_S1", DSQ_MFIFO_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT_S1", DSQ_STAT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVDSQ_S1", EVDSQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVGEN_S1", EVGEN_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVMAP_S1", EVMAP_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY_S1", EVTRG_DLY_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S1", JTAG_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S1", JTAG_RD0_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S1", JTAG_RD1_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S1", JTAG_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL_S1", SBUS_CTL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT_S1", SBUS_STAT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S1", SEG_STATL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S1", SEG_STATU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S1", STP_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S1", STP_INSTR_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S1", TAGDELAY_S1, 0, 0x0));
            // Module CPI_Seg0_Serial_S1
            myRegs.add(new XDB::RegisterInfo("GPIO_S1", GPIO_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_CSR_S1", I2C_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_RD_S1", I2C_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_WR_S1", I2C_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR_S1", SPI_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_S1", SPI_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR_S1", SPI_WR_S1, 0, 0x0));
            // Module CPI_Itr_Control_S1
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S1", ITR_CAUSL_S1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSL_S1_DAT), static_cast<unsigned int>(ITR_CAUSL_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S1", ITR_CAUSU_S1, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSU_S1_DAT), static_cast<unsigned int>(ITR_CAUSU_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S1", ITR_CFALL_S1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALL_S1_DAT), static_cast<unsigned int>(ITR_CFALL_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S1", ITR_CFALU_S1, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALU_S1_DAT), static_cast<unsigned int>(ITR_CFALU_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S1", ITR_EDGL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S1", ITR_EDGU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S1", ITR_ENAL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S1", ITR_ENAU_S1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S1", ITR_MODL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S1", ITR_MODU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S1", ITR_POLL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S1", ITR_POLU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S1", MIR_ACCL_S1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCL_S1_DAT), static_cast<unsigned int>(MIR_ACCL_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S1", MIR_ACCU_S1, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCU_S1_DAT), static_cast<unsigned int>(MIR_ACCU_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S1", MIR_CTR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S1", MIR_MSKL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S1", MIR_MSKU_S1, 0, 0xffffff));
            // Module CPI_Dbg_Segment_S1
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_P_S1", DBG_CMQ_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_S1", DBG_CMQ_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_CMQ_P_S1,DBG_CMQ_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_P_S1", DBG_DCPL_P_S1, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_S1", DBG_DCPL_S1, 0, 0x0),
                       new XDB::MemHydrant(8192,DBG_DCPL_P_S1,DBG_DCPL_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_P_S1", DBG_DMRX_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_S1", DBG_DMRX_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DMRX_P_S1,DBG_DMRX_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_P_S1", DBG_DSQ_P_S1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_S1", DBG_DSQ_S1, 0, 0x0),
                       new XDB::MemHydrant(256,DBG_DSQ_P_S1,DBG_DSQ_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_P_S1", DBG_DTA_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_S1", DBG_DTA_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DTA_P_S1,DBG_DTA_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_P_S1", DBG_ICDC_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_S1", DBG_ICDC_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ICDC_P_S1,DBG_ICDC_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_P_S1", DBG_INF_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_S1", DBG_INF_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_INF_P_S1,DBG_INF_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_P_S1", DBG_ISDC_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_S1", DBG_ISDC_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ISDC_P_S1,DBG_ISDC_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_P_S1", DBG_RDA_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_S1", DBG_RDA_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_RDA_P_S1,DBG_RDA_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_P_S1", DBG_STP_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_S1", DBG_STP_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_STP_P_S1,DBG_STP_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("SLG_AMSK_S1", SLG_AMSK_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_CSR_S1", SLG_CSR_S1, 0, 0x70e3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_TRG_EN_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_HDRFLT_WE), static_cast<unsigned int>(SLG_CSR_S1_HDRFLT),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_CP_SZ_WE), static_cast<unsigned int>(SLG_CSR_S1_CP_SZ),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_EN_WE), static_cast<unsigned int>(SLG_CSR_S1_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_DMSK_S1", SLG_DMSK_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_DTRG_S1", SLG_DTRG_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_HLDOFF_S1", SLG_HLDOFF_S1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_P_S1", SLG_MEM_P_S1, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S1_WADR_WE), static_cast<unsigned int>(0x1ff0000),
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S1_RADR_WE), static_cast<unsigned int>(SLG_MEM_P_S1_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_S1", SLG_MEM_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,SLG_MEM_P_S1,SLG_MEM_P_S1_RADR));
            myRegs.add(new XDB::RegisterInfo("SLG_TADR_S1", SLG_TADR_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SST_DCPU_S1", SST_DCPU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDMA_S1", SST_DDMA_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDSQ_S1", SST_DDSQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXIO_S1", SST_MAXIO_S1, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SST_MAXIO_S1_RST), static_cast<unsigned int>(SST_MAXIO_S1_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SST_MAXQ_S1", SST_MAXQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QCPU_S1", SST_QCPU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDMA_S1", SST_QDMA_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDSQ_S1", SST_QDSQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QSTP_S1", SST_QSTP_S1, 0, 0x0));
            // Module CPI_Seg0_Pg48_to_SegIF_pg0_S2
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL_S2", DMA_CPUL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU_S2", DMA_CPUU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR_S2", DMA_CSR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE_S2", DSQ_BASE_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL_S2", DSQ_CTL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR_S2", DSQ_MCTR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P_S2", DSQ_MEM_P_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P_S2", DSQ_MFIFO_P_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT_S2", DSQ_STAT_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVDSQ_S2", EVDSQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVGEN_S2", EVGEN_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVMAP_S2", EVMAP_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY_S2", EVTRG_DLY_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S2", JTAG_CSR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S2", JTAG_RD0_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S2", JTAG_RD1_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S2", JTAG_WR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL_S2", SBUS_CTL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT_S2", SBUS_STAT_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S2", SEG_STATL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S2", SEG_STATU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S2", STP_CSR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S2", STP_INSTR_P_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S2", TAGDELAY_S2, 0, 0x0));
            // Module CPI_Itr_Control_S2
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S2", ITR_CAUSL_S2, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSL_S2_DAT), static_cast<unsigned int>(ITR_CAUSL_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S2", ITR_CAUSU_S2, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSU_S2_DAT), static_cast<unsigned int>(ITR_CAUSU_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S2", ITR_CFALL_S2, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALL_S2_DAT), static_cast<unsigned int>(ITR_CFALL_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S2", ITR_CFALU_S2, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALU_S2_DAT), static_cast<unsigned int>(ITR_CFALU_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S2", ITR_EDGL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S2", ITR_EDGU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S2", ITR_ENAL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S2", ITR_ENAU_S2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S2", ITR_MODL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S2", ITR_MODU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S2", ITR_POLL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S2", ITR_POLU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S2", MIR_ACCL_S2, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCL_S2_DAT), static_cast<unsigned int>(MIR_ACCL_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S2", MIR_ACCU_S2, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCU_S2_DAT), static_cast<unsigned int>(MIR_ACCU_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S2", MIR_CTR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S2", MIR_MSKL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S2", MIR_MSKU_S2, 0, 0xffffff));
            // Module CPI_Dbg_Segment_S2
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_P_S2", DBG_CMQ_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_S2", DBG_CMQ_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_CMQ_P_S2,DBG_CMQ_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_P_S2", DBG_DCPL_P_S2, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_S2", DBG_DCPL_S2, 0, 0x0),
                       new XDB::MemHydrant(8192,DBG_DCPL_P_S2,DBG_DCPL_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_P_S2", DBG_DMRX_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_S2", DBG_DMRX_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DMRX_P_S2,DBG_DMRX_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_P_S2", DBG_DSQ_P_S2, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_S2", DBG_DSQ_S2, 0, 0x0),
                       new XDB::MemHydrant(256,DBG_DSQ_P_S2,DBG_DSQ_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_P_S2", DBG_DTA_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_S2", DBG_DTA_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DTA_P_S2,DBG_DTA_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_P_S2", DBG_ICDC_P_S2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_S2", DBG_ICDC_S2, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ICDC_P_S2,DBG_ICDC_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_P_S2", DBG_INF_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_S2", DBG_INF_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_INF_P_S2,DBG_INF_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_P_S2", DBG_ISDC_P_S2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_S2", DBG_ISDC_S2, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ISDC_P_S2,DBG_ISDC_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_P_S2", DBG_RDA_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_S2", DBG_RDA_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_RDA_P_S2,DBG_RDA_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_P_S2", DBG_STP_P_S2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_S2", DBG_STP_S2, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_STP_P_S2,DBG_STP_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("SLG_AMSK_S2", SLG_AMSK_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_CSR_S2", SLG_CSR_S2, 0, 0x70e3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_TRG_EN_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_HDRFLT_WE), static_cast<unsigned int>(SLG_CSR_S2_HDRFLT),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_CP_SZ_WE), static_cast<unsigned int>(SLG_CSR_S2_CP_SZ),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_EN_WE), static_cast<unsigned int>(SLG_CSR_S2_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_DMSK_S2", SLG_DMSK_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_DTRG_S2", SLG_DTRG_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_HLDOFF_S2", SLG_HLDOFF_S2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_P_S2", SLG_MEM_P_S2, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S2_WADR_WE), static_cast<unsigned int>(0x1ff0000),
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S2_RADR_WE), static_cast<unsigned int>(SLG_MEM_P_S2_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_S2", SLG_MEM_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,SLG_MEM_P_S2,SLG_MEM_P_S2_RADR));
            myRegs.add(new XDB::RegisterInfo("SLG_TADR_S2", SLG_TADR_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SST_DCPU_S2", SST_DCPU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDMA_S2", SST_DDMA_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDSQ_S2", SST_DDSQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXIO_S2", SST_MAXIO_S2, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SST_MAXIO_S2_RST), static_cast<unsigned int>(SST_MAXIO_S2_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SST_MAXQ_S2", SST_MAXQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QCPU_S2", SST_QCPU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDMA_S2", SST_QDMA_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDSQ_S2", SST_QDSQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QSTP_S2", SST_QSTP_S2, 0, 0x0));
            // Module CPI_Seg0_Pg48_to_SegIF_pg0_S3
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL_S3", DMA_CPUL_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU_S3", DMA_CPUU_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR_S3", DMA_CSR_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE_S3", DSQ_BASE_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL_S3", DSQ_CTL_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR_S3", DSQ_MCTR_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P_S3", DSQ_MEM_P_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P_S3", DSQ_MFIFO_P_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT_S3", DSQ_STAT_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVDSQ_S3", EVDSQ_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVGEN_S3", EVGEN_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVMAP_S3", EVMAP_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY_S3", EVTRG_DLY_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S3", JTAG_CSR_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S3", JTAG_RD0_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S3", JTAG_RD1_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S3", JTAG_WR_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL_S3", SBUS_CTL_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT_S3", SBUS_STAT_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S3", SEG_STATL_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S3", SEG_STATU_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S3", STP_CSR_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S3", STP_INSTR_P_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S3", TAGDELAY_S3, 0, 0x0));
            // Module CPI_Itr_Control_S3
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S3", ITR_CAUSL_S3, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSL_S3_DAT), static_cast<unsigned int>(ITR_CAUSL_S3_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S3", ITR_CAUSU_S3, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSU_S3_DAT), static_cast<unsigned int>(ITR_CAUSU_S3_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S3", ITR_CFALL_S3, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALL_S3_DAT), static_cast<unsigned int>(ITR_CFALL_S3_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S3", ITR_CFALU_S3, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALU_S3_DAT), static_cast<unsigned int>(ITR_CFALU_S3_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S3", ITR_EDGL_S3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S3", ITR_EDGU_S3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S3", ITR_ENAL_S3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S3", ITR_ENAU_S3, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S3", ITR_MODL_S3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S3", ITR_MODU_S3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S3", ITR_POLL_S3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S3", ITR_POLU_S3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S3", MIR_ACCL_S3, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCL_S3_DAT), static_cast<unsigned int>(MIR_ACCL_S3_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S3", MIR_ACCU_S3, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCU_S3_DAT), static_cast<unsigned int>(MIR_ACCU_S3_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S3", MIR_CTR_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S3", MIR_MSKL_S3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S3", MIR_MSKU_S3, 0, 0xffffff));
            // Module CPI_Dbg_Segment_S3
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_P_S3", DBG_CMQ_P_S3, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_S3", DBG_CMQ_S3, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_CMQ_P_S3,DBG_CMQ_P_S3_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_P_S3", DBG_DCPL_P_S3, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_S3", DBG_DCPL_S3, 0, 0x0),
                       new XDB::MemHydrant(8192,DBG_DCPL_P_S3,DBG_DCPL_P_S3_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_P_S3", DBG_DMRX_P_S3, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_S3", DBG_DMRX_S3, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DMRX_P_S3,DBG_DMRX_P_S3_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_P_S3", DBG_DSQ_P_S3, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_S3", DBG_DSQ_S3, 0, 0x0),
                       new XDB::MemHydrant(256,DBG_DSQ_P_S3,DBG_DSQ_P_S3_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_P_S3", DBG_DTA_P_S3, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_S3", DBG_DTA_S3, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DTA_P_S3,DBG_DTA_P_S3_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_P_S3", DBG_ICDC_P_S3, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_S3", DBG_ICDC_S3, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ICDC_P_S3,DBG_ICDC_P_S3_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_P_S3", DBG_INF_P_S3, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_S3", DBG_INF_S3, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_INF_P_S3,DBG_INF_P_S3_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_P_S3", DBG_ISDC_P_S3, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_S3", DBG_ISDC_S3, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ISDC_P_S3,DBG_ISDC_P_S3_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_P_S3", DBG_RDA_P_S3, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_S3", DBG_RDA_S3, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_RDA_P_S3,DBG_RDA_P_S3_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_P_S3", DBG_STP_P_S3, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_S3", DBG_STP_S3, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_STP_P_S3,DBG_STP_P_S3_ADR));
            myRegs.add(new XDB::RegisterInfo("SLG_AMSK_S3", SLG_AMSK_S3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_CSR_S3", SLG_CSR_S3, 0, 0x70e3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_CSR_S3_TRG_EN_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(SLG_CSR_S3_HDRFLT_WE), static_cast<unsigned int>(SLG_CSR_S3_HDRFLT),
                           "WE", static_cast<unsigned int>(SLG_CSR_S3_CP_SZ_WE), static_cast<unsigned int>(SLG_CSR_S3_CP_SZ),
                           "WE", static_cast<unsigned int>(SLG_CSR_S3_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(SLG_CSR_S3_EN_WE), static_cast<unsigned int>(SLG_CSR_S3_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_DMSK_S3", SLG_DMSK_S3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_DTRG_S3", SLG_DTRG_S3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_HLDOFF_S3", SLG_HLDOFF_S3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_P_S3", SLG_MEM_P_S3, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S3_WADR_WE), static_cast<unsigned int>(0x1ff0000),
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S3_RADR_WE), static_cast<unsigned int>(SLG_MEM_P_S3_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_S3", SLG_MEM_S3, 0, 0x0),
                       new XDB::MemHydrant(1024,SLG_MEM_P_S3,SLG_MEM_P_S3_RADR));
            myRegs.add(new XDB::RegisterInfo("SLG_TADR_S3", SLG_TADR_S3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SST_DCPU_S3", SST_DCPU_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDMA_S3", SST_DDMA_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDSQ_S3", SST_DDSQ_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXIO_S3", SST_MAXIO_S3, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SST_MAXIO_S3_RST), static_cast<unsigned int>(SST_MAXIO_S3_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SST_MAXQ_S3", SST_MAXQ_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QCPU_S3", SST_QCPU_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDMA_S3", SST_QDMA_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDSQ_S3", SST_QDSQ_S3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QSTP_S3", SST_QSTP_S3, 0, 0x0));
            // Module CPI_Seg0_Pg48_to_SegIF_pg0_S4
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL_S4", DMA_CPUL_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU_S4", DMA_CPUU_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR_S4", DMA_CSR_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE_S4", DSQ_BASE_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL_S4", DSQ_CTL_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR_S4", DSQ_MCTR_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P_S4", DSQ_MEM_P_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P_S4", DSQ_MFIFO_P_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT_S4", DSQ_STAT_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVDSQ_S4", EVDSQ_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVGEN_S4", EVGEN_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVMAP_S4", EVMAP_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY_S4", EVTRG_DLY_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S4", JTAG_CSR_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S4", JTAG_RD0_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S4", JTAG_RD1_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S4", JTAG_WR_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL_S4", SBUS_CTL_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT_S4", SBUS_STAT_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S4", SEG_STATL_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S4", SEG_STATU_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S4", STP_CSR_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S4", STP_INSTR_P_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S4", TAGDELAY_S4, 0, 0x0));
            // Module CPI_Itr_Control_S4
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S4", ITR_CAUSL_S4, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSL_S4_DAT), static_cast<unsigned int>(ITR_CAUSL_S4_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S4", ITR_CAUSU_S4, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSU_S4_DAT), static_cast<unsigned int>(ITR_CAUSU_S4_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S4", ITR_CFALL_S4, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALL_S4_DAT), static_cast<unsigned int>(ITR_CFALL_S4_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S4", ITR_CFALU_S4, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALU_S4_DAT), static_cast<unsigned int>(ITR_CFALU_S4_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S4", ITR_EDGL_S4, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S4", ITR_EDGU_S4, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S4", ITR_ENAL_S4, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S4", ITR_ENAU_S4, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S4", ITR_MODL_S4, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S4", ITR_MODU_S4, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S4", ITR_POLL_S4, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S4", ITR_POLU_S4, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S4", MIR_ACCL_S4, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCL_S4_DAT), static_cast<unsigned int>(MIR_ACCL_S4_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S4", MIR_ACCU_S4, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCU_S4_DAT), static_cast<unsigned int>(MIR_ACCU_S4_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S4", MIR_CTR_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S4", MIR_MSKL_S4, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S4", MIR_MSKU_S4, 0, 0xffffff));
            // Module CPI_Dbg_Segment_S4
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_P_S4", DBG_CMQ_P_S4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_S4", DBG_CMQ_S4, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_CMQ_P_S4,DBG_CMQ_P_S4_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_P_S4", DBG_DCPL_P_S4, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_S4", DBG_DCPL_S4, 0, 0x0),
                       new XDB::MemHydrant(8192,DBG_DCPL_P_S4,DBG_DCPL_P_S4_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_P_S4", DBG_DMRX_P_S4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_S4", DBG_DMRX_S4, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DMRX_P_S4,DBG_DMRX_P_S4_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_P_S4", DBG_DSQ_P_S4, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_S4", DBG_DSQ_S4, 0, 0x0),
                       new XDB::MemHydrant(256,DBG_DSQ_P_S4,DBG_DSQ_P_S4_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_P_S4", DBG_DTA_P_S4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_S4", DBG_DTA_S4, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DTA_P_S4,DBG_DTA_P_S4_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_P_S4", DBG_ICDC_P_S4, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_S4", DBG_ICDC_S4, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ICDC_P_S4,DBG_ICDC_P_S4_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_P_S4", DBG_INF_P_S4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_S4", DBG_INF_S4, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_INF_P_S4,DBG_INF_P_S4_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_P_S4", DBG_ISDC_P_S4, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_S4", DBG_ISDC_S4, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ISDC_P_S4,DBG_ISDC_P_S4_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_P_S4", DBG_RDA_P_S4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_S4", DBG_RDA_S4, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_RDA_P_S4,DBG_RDA_P_S4_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_P_S4", DBG_STP_P_S4, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_S4", DBG_STP_S4, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_STP_P_S4,DBG_STP_P_S4_ADR));
            myRegs.add(new XDB::RegisterInfo("SLG_AMSK_S4", SLG_AMSK_S4, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_CSR_S4", SLG_CSR_S4, 0, 0x70e3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_CSR_S4_TRG_EN_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(SLG_CSR_S4_HDRFLT_WE), static_cast<unsigned int>(SLG_CSR_S4_HDRFLT),
                           "WE", static_cast<unsigned int>(SLG_CSR_S4_CP_SZ_WE), static_cast<unsigned int>(SLG_CSR_S4_CP_SZ),
                           "WE", static_cast<unsigned int>(SLG_CSR_S4_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(SLG_CSR_S4_EN_WE), static_cast<unsigned int>(SLG_CSR_S4_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_DMSK_S4", SLG_DMSK_S4, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_DTRG_S4", SLG_DTRG_S4, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_HLDOFF_S4", SLG_HLDOFF_S4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_P_S4", SLG_MEM_P_S4, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S4_WADR_WE), static_cast<unsigned int>(0x1ff0000),
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S4_RADR_WE), static_cast<unsigned int>(SLG_MEM_P_S4_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_S4", SLG_MEM_S4, 0, 0x0),
                       new XDB::MemHydrant(1024,SLG_MEM_P_S4,SLG_MEM_P_S4_RADR));
            myRegs.add(new XDB::RegisterInfo("SLG_TADR_S4", SLG_TADR_S4, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SST_DCPU_S4", SST_DCPU_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDMA_S4", SST_DDMA_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDSQ_S4", SST_DDSQ_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXIO_S4", SST_MAXIO_S4, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SST_MAXIO_S4_RST), static_cast<unsigned int>(SST_MAXIO_S4_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SST_MAXQ_S4", SST_MAXQ_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QCPU_S4", SST_QCPU_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDMA_S4", SST_QDMA_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDSQ_S4", SST_QDSQ_S4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QSTP_S4", SST_QSTP_S4, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End CPIN

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN4::installRegTable(tbl);

        CPIN::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG0
    namespace SEG1 {
      namespace CPIN { 
     // Begin Module CPI_SegIF_Page0
        // Definitions for CPI_SegIF_Page0::SEG_DIAG
        constexpr  XDB::REG_ADDR_TYPE SEG_DIAG = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B3 = 0xff000000;
        constexpr   int SEG_DIAG_B3_OFFSET = 24;
        constexpr   int SEG_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B2 = 0xff0000;
        constexpr   int SEG_DIAG_B2_OFFSET = 16;
        constexpr   int SEG_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B1 = 0xff00;
        constexpr   int SEG_DIAG_B1_OFFSET = 8;
        constexpr   int SEG_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N1 = 0xf0;
        constexpr   int SEG_DIAG_N1_OFFSET = 4;
        constexpr   int SEG_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N0 = 0xf;
        constexpr   int SEG_DIAG_N0_OFFSET = 0;
        constexpr   int SEG_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::TAGDELAY
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000;
        constexpr   int TAGDELAY_TAG_OFFSET = 24;
        constexpr   int TAGDELAY_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        constexpr   int TAGDELAY_DLY_OFFSET = 0;
        constexpr   int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_STATL
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL = 0x8;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_PBITS = 0xffff0000;
        constexpr   int SEG_STATL_PBITS_OFFSET = 16;
        constexpr   int SEG_STATL_PBITS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STL_STP = 0x8000;
        constexpr   int SEG_STATL_STL_STP_OFFSET = 15;
        constexpr   int SEG_STATL_STL_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STL_DSQ = 0x4000;
        constexpr   int SEG_STATL_STL_DSQ_OFFSET = 14;
        constexpr   int SEG_STATL_STL_DSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DMA_ERR = 0x2000;
        constexpr   int SEG_STATL_DMA_ERR_OFFSET = 13;
        constexpr   int SEG_STATL_DMA_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DMA_BUSY = 0x1000;
        constexpr   int SEG_STATL_DMA_BUSY_OFFSET = 12;
        constexpr   int SEG_STATL_DMA_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STP_ERR = 0x800;
        constexpr   int SEG_STATL_STP_ERR_OFFSET = 11;
        constexpr   int SEG_STATL_STP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STP_BUSY = 0x400;
        constexpr   int SEG_STATL_STP_BUSY_OFFSET = 10;
        constexpr   int SEG_STATL_STP_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_SEG_ERR = 0x200;
        constexpr   int SEG_STATL_SEG_ERR_OFFSET = 9;
        constexpr   int SEG_STATL_SEG_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_SGB_OFF = 0x100;
        constexpr   int SEG_STATL_SGB_OFF_OFFSET = 8;
        constexpr   int SEG_STATL_SGB_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DSQ_ERR = 0x8;
        constexpr   int SEG_STATL_DSQ_ERR_OFFSET = 3;
        constexpr   int SEG_STATL_DSQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DSQ_BUSY = 0x4;
        constexpr   int SEG_STATL_DSQ_BUSY_OFFSET = 2;
        constexpr   int SEG_STATL_DSQ_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_MF_DATA = 0x2;
        constexpr   int SEG_STATL_MF_DATA_OFFSET = 1;
        constexpr   int SEG_STATL_MF_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DAC_NZ = 0x1;
        constexpr   int SEG_STATL_DAC_NZ_OFFSET = 0;
        constexpr   int SEG_STATL_DAC_NZ_RESET = 0x1;
        // Definitions for CPI_SegIF_Page0::SEG_STATU
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU = 0xc;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_TAG = 0xff000000;
        constexpr   int SEG_STATU_TAG_OFFSET = 24;
        constexpr   int SEG_STATU_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_PBITS = 0xffffff;
        constexpr   int SEG_STATU_PBITS_OFFSET = 0;
        constexpr   int SEG_STATU_PBITS_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SBUS_CTL
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_RST = 0x80000000;
        constexpr   int SBUS_CTL_RST_OFFSET = 31;
        constexpr   int SBUS_CTL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_REFRATE_WE = 0x80000;
        constexpr   int SBUS_CTL_REFRATE_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_REFRATE = 0x70000;
        constexpr   int SBUS_CTL_REFRATE_OFFSET = 16;
        constexpr   int SBUS_CTL_REFRATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ_WE = 0x8000;
        constexpr   int SBUS_CTL_ST_DSQ_WE_OFFSET = 15;
        constexpr   int SBUS_CTL_ST_DSQ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ = 0x4000;
        constexpr   int SBUS_CTL_ST_DSQ_OFFSET = 14;
        constexpr   int SBUS_CTL_ST_DSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_STP_WE = 0x2000;
        constexpr   int SBUS_CTL_ST_STP_WE_OFFSET = 13;
        constexpr   int SBUS_CTL_ST_STP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_STP = 0x1000;
        constexpr   int SBUS_CTL_ST_STP_OFFSET = 12;
        constexpr   int SBUS_CTL_ST_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_EEVL_WE = 0x400;
        constexpr   int SBUS_CTL_EEVL_WE_OFFSET = 10;
        constexpr   int SBUS_CTL_EEVL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_EEVL = 0x300;
        constexpr   int SBUS_CTL_EEVL_OFFSET = 8;
        constexpr   int SBUS_CTL_EEVL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_TMO_WE = 0x80;
        constexpr   int SBUS_CTL_TMO_WE_OFFSET = 7;
        constexpr   int SBUS_CTL_TMO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_TMO = 0x7f;
        constexpr   int SBUS_CTL_TMO_OFFSET = 0;
        constexpr   int SBUS_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_SegIF_Page0::SBUS_STAT
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT = 0x14;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_CMQ_ST = 0xf0000;
        constexpr   int SBUS_STAT_CMQ_ST_OFFSET = 16;
        constexpr   int SBUS_STAT_CMQ_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_REF = 0x800;
        constexpr   int SBUS_STAT_REF_OFFSET = 11;
        constexpr   int SBUS_STAT_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_RATE = 0x400;
        constexpr   int SBUS_STAT_RATE_OFFSET = 10;
        constexpr   int SBUS_STAT_RATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_RD_TO = 0x40;
        constexpr   int SBUS_STAT_RD_TO_OFFSET = 6;
        constexpr   int SBUS_STAT_RD_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_ERR = 0x20;
        constexpr   int SBUS_STAT_SB_ERR_OFFSET = 5;
        constexpr   int SBUS_STAT_SB_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_HLD = 0x10;
        constexpr   int SBUS_STAT_SB_HLD_OFFSET = 4;
        constexpr   int SBUS_STAT_SB_HLD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_P0_TO = 0x8;
        constexpr   int SBUS_STAT_P0_TO_OFFSET = 3;
        constexpr   int SBUS_STAT_P0_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_TO = 0x4;
        constexpr   int SBUS_STAT_SB_TO_OFFSET = 2;
        constexpr   int SBUS_STAT_SB_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_LFSR_ERR = 0x2;
        constexpr   int SBUS_STAT_LFSR_ERR_OFFSET = 1;
        constexpr   int SBUS_STAT_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_OFF = 0x1;
        constexpr   int SBUS_STAT_SB_OFF_OFFSET = 0;
        constexpr   int SBUS_STAT_SB_OFF_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSR
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSR = 0x18;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSR_SEED = 0xffffffff;
        constexpr   int SEG_LFSR_SEED_OFFSET = 0;
        constexpr   int SEG_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSRU = 0x1c;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSRU_SEED = 0xffffffff;
        constexpr   int SEG_LFSRU_SEED_OFFSET = 0;
        constexpr   int SEG_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CSR
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR = 0x20;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_DT_P = 0x7fc00000;
        constexpr   int DMA_CSR_DT_P_OFFSET = 22;
        constexpr   int DMA_CSR_DT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_MRX_ERR = 0x200000;
        constexpr   int DMA_CSR_MRX_ERR_OFFSET = 21;
        constexpr   int DMA_CSR_MRX_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_RDR_ERR = 0x100000;
        constexpr   int DMA_CSR_RDR_ERR_OFFSET = 20;
        constexpr   int DMA_CSR_RDR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SPF_ERR = 0x80000;
        constexpr   int DMA_CSR_SPF_ERR_OFFSET = 19;
        constexpr   int DMA_CSR_SPF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_CPL_ERR = 0x40000;
        constexpr   int DMA_CSR_CPL_ERR_OFFSET = 18;
        constexpr   int DMA_CSR_CPL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SEQ_ERR = 0x20000;
        constexpr   int DMA_CSR_SEQ_ERR_OFFSET = 17;
        constexpr   int DMA_CSR_SEQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_BSY = 0x10000;
        constexpr   int DMA_CSR_BSY_OFFSET = 16;
        constexpr   int DMA_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_EN_WE = 0x2000;
        constexpr   int DMA_CSR_EN_WE_OFFSET = 13;
        constexpr   int DMA_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_EN = 0x1000;
        constexpr   int DMA_CSR_EN_OFFSET = 12;
        constexpr   int DMA_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SZ_WE = 0x200;
        constexpr   int DMA_CSR_SZ_WE_OFFSET = 9;
        constexpr   int DMA_CSR_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SZ = 0x1ff;
        constexpr   int DMA_CSR_SZ_OFFSET = 0;
        constexpr   int DMA_CSR_SZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUL
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL = 0x24;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_ADR = 0xfffffffc;
        constexpr   int DMA_CPUL_ADR_OFFSET = 2;
        constexpr   int DMA_CPUL_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUU
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU = 0x28;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_ADR = 0xffffffff;
        constexpr   int DMA_CPUU_ADR_OFFSET = 0;
        constexpr   int DMA_CPUU_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_CTL
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL = 0x30;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_FL_MF = 0x10000000;
        constexpr   int DSQ_CTL_FL_MF_OFFSET = 28;
        constexpr   int DSQ_CTL_FL_MF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_DMAEN_WE = 0x8000000;
        constexpr   int DSQ_CTL_DMAEN_WE_OFFSET = 27;
        constexpr   int DSQ_CTL_DMAEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_DMAEN = 0x4000000;
        constexpr   int DSQ_CTL_DMAEN_OFFSET = 26;
        constexpr   int DSQ_CTL_DMAEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_EN_WE = 0x2000000;
        constexpr   int DSQ_CTL_EN_WE_OFFSET = 25;
        constexpr   int DSQ_CTL_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_EN = 0x1000000;
        constexpr   int DSQ_CTL_EN_OFFSET = 24;
        constexpr   int DSQ_CTL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_OFST_WE = 0x200000;
        constexpr   int DSQ_CTL_OFST_WE_OFFSET = 21;
        constexpr   int DSQ_CTL_OFST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_OFST = 0x1fffff;
        constexpr   int DSQ_CTL_OFST_OFFSET = 0;
        constexpr   int DSQ_CTL_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_STAT
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT = 0x34;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MF_UF = 0x4000000;
        constexpr   int DSQ_STAT_MF_UF_OFFSET = 26;
        constexpr   int DSQ_STAT_MF_UF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_P0RD_ER = 0x2000000;
        constexpr   int DSQ_STAT_P0RD_ER_OFFSET = 25;
        constexpr   int DSQ_STAT_P0RD_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_P0WR_ER = 0x1000000;
        constexpr   int DSQ_STAT_P0WR_ER_OFFSET = 24;
        constexpr   int DSQ_STAT_P0WR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF3 = 0x800000;
        constexpr   int DSQ_STAT_LEF3_OFFSET = 23;
        constexpr   int DSQ_STAT_LEF3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF2 = 0x400000;
        constexpr   int DSQ_STAT_LEF2_OFFSET = 22;
        constexpr   int DSQ_STAT_LEF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF1 = 0x200000;
        constexpr   int DSQ_STAT_LEF1_OFFSET = 21;
        constexpr   int DSQ_STAT_LEF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF0 = 0x100000;
        constexpr   int DSQ_STAT_LEF0_OFFSET = 20;
        constexpr   int DSQ_STAT_LEF0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF3 = 0x80000;
        constexpr   int DSQ_STAT_EF3_OFFSET = 19;
        constexpr   int DSQ_STAT_EF3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF2 = 0x40000;
        constexpr   int DSQ_STAT_EF2_OFFSET = 18;
        constexpr   int DSQ_STAT_EF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF1 = 0x20000;
        constexpr   int DSQ_STAT_EF1_OFFSET = 17;
        constexpr   int DSQ_STAT_EF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF0 = 0x10000;
        constexpr   int DSQ_STAT_EF0_OFFSET = 16;
        constexpr   int DSQ_STAT_EF0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_TOST = 0xc000;
        constexpr   int DSQ_STAT_TOST_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_CRST = 0x3000;
        constexpr   int DSQ_STAT_CRST_OFFSET = 12;
        constexpr   int DSQ_STAT_CRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_T2ST = 0xc00;
        constexpr   int DSQ_STAT_T2ST_OFFSET = 10;
        constexpr   int DSQ_STAT_T2ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_T1ST = 0x300;
        constexpr   int DSQ_STAT_T1ST_OFFSET = 8;
        constexpr   int DSQ_STAT_T1ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_HCND = 0xf0;
        constexpr   int DSQ_STAT_HCND_OFFSET = 4;
        constexpr   int DSQ_STAT_HCND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_SQ_ERR = 0x8;
        constexpr   int DSQ_STAT_SQ_ERR_OFFSET = 3;
        constexpr   int DSQ_STAT_SQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MF_OF = 0x4;
        constexpr   int DSQ_STAT_MF_OF_OFFSET = 2;
        constexpr   int DSQ_STAT_MF_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MFC_OF = 0x2;
        constexpr   int DSQ_STAT_MFC_OF_OFFSET = 1;
        constexpr   int DSQ_STAT_MFC_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_BSY = 0x1;
        constexpr   int DSQ_STAT_BSY_OFFSET = 0;
        constexpr   int DSQ_STAT_BSY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_BASE
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE = 0x38;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_BNK_WE = 0x4000000;
        constexpr   int DSQ_BASE_BNK_WE_OFFSET = 26;
        constexpr   int DSQ_BASE_BNK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_BNK = 0x3800000;
        constexpr   int DSQ_BASE_BNK_OFFSET = 23;
        constexpr   int DSQ_BASE_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_OFST_WE = 0x400000;
        constexpr   int DSQ_BASE_OFST_WE_OFFSET = 22;
        constexpr   int DSQ_BASE_OFST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_OFST = 0x3ffffe;
        constexpr   int DSQ_BASE_OFST_OFFSET = 1;
        constexpr   int DSQ_BASE_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MCTR
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR = 0x3c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_CNT = 0xffffff;
        constexpr   int DSQ_MCTR_CNT_OFFSET = 0;
        constexpr   int DSQ_MCTR_CNT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO = 0x40;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P = 0x44;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_WCNT = 0x1ff0000;
        constexpr   int DSQ_MFIFO_P_WCNT_OFFSET = 16;
        constexpr   int DSQ_MFIFO_P_WCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_ADR = 0xff;
        constexpr   int DSQ_MFIFO_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM = 0x48;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P = 0x4c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_BNK = 0x1c00000;
        constexpr   int DSQ_MEM_P_BNK_OFFSET = 22;
        constexpr   int DSQ_MEM_P_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_ADR = 0x3fffff;
        constexpr   int DSQ_MEM_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MEM_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_CSR
        constexpr  XDB::REG_ADDR_TYPE STP_CSR = 0x58;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_CPOS = 0xff0000;
        constexpr   int STP_CSR_CPOS_OFFSET = 16;
        constexpr   int STP_CSR_CPOS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_BSY = 0x8000;
        constexpr   int STP_CSR_BSY_OFFSET = 15;
        constexpr   int STP_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_RD_ERR = 0x4000;
        constexpr   int STP_CSR_RD_ERR_OFFSET = 14;
        constexpr   int STP_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_P0_ERR = 0x2000;
        constexpr   int STP_CSR_P0_ERR_OFFSET = 13;
        constexpr   int STP_CSR_P0_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_SQ_ERR = 0x1000;
        constexpr   int STP_CSR_SQ_ERR_OFFSET = 12;
        constexpr   int STP_CSR_SQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_EN_WE = 0x800;
        constexpr   int STP_CSR_EN_WE_OFFSET = 11;
        constexpr   int STP_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_EN = 0x400;
        constexpr   int STP_CSR_EN_OFFSET = 10;
        constexpr   int STP_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_TSZ_WE = 0x100;
        constexpr   int STP_CSR_TSZ_WE_OFFSET = 8;
        constexpr   int STP_CSR_TSZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_TSZ = 0xff;
        constexpr   int STP_CSR_TSZ_OFFSET = 0;
        constexpr   int STP_CSR_TSZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR = 0x50;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_DAT = 0xffffffff;
        constexpr   int STP_INSTR_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR_P
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P = 0x54;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_ADR = 0x1ff;
        constexpr   int STP_INSTR_P_ADR_OFFSET = 0;
        constexpr   int STP_INSTR_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR = 0x60;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_BUSY = 0x80000000;
        constexpr   int JTAG_CSR_BUSY_OFFSET = 31;
        constexpr   int JTAG_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SM = 0x7000000;
        constexpr   int JTAG_CSR_SM_OFFSET = 24;
        constexpr   int JTAG_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_RD1_ERR = 0x40000;
        constexpr   int JTAG_CSR_RD1_ERR_OFFSET = 18;
        constexpr   int JTAG_CSR_RD1_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_RD0_ERR = 0x20000;
        constexpr   int JTAG_CSR_RD0_ERR_OFFSET = 17;
        constexpr   int JTAG_CSR_RD0_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_WR_ERR = 0x10000;
        constexpr   int JTAG_CSR_WR_ERR_OFFSET = 16;
        constexpr   int JTAG_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_WE = 0x200;
        constexpr   int JTAG_CSR_GLBL_WE_OFFSET = 9;
        constexpr   int JTAG_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE1 = 0x100;
        constexpr   int JTAG_CSR_GLBL_OE1_OFFSET = 8;
        constexpr   int JTAG_CSR_GLBL_OE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE0 = 0x80;
        constexpr   int JTAG_CSR_GLBL_OE0_OFFSET = 7;
        constexpr   int JTAG_CSR_GLBL_OE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT_WE = 0x40;
        constexpr   int JTAG_CSR_PORT_WE_OFFSET = 6;
        constexpr   int JTAG_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT1_EN = 0x20;
        constexpr   int JTAG_CSR_PORT1_EN_OFFSET = 5;
        constexpr   int JTAG_CSR_PORT1_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT0_EN = 0x10;
        constexpr   int JTAG_CSR_PORT0_EN_OFFSET = 4;
        constexpr   int JTAG_CSR_PORT0_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SPEED_WE = 0x4;
        constexpr   int JTAG_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int JTAG_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SPEED = 0x3;
        constexpr   int JTAG_CSR_SPEED_OFFSET = 0;
        constexpr   int JTAG_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_WR
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR = 0x64;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_SHFT_CNT = 0x70000;
        constexpr   int JTAG_WR_SHFT_CNT_OFFSET = 16;
        constexpr   int JTAG_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_TMS = 0xff00;
        constexpr   int JTAG_WR_TMS_OFFSET = 8;
        constexpr   int JTAG_WR_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_TDI = 0xff;
        constexpr   int JTAG_WR_TDI_OFFSET = 0;
        constexpr   int JTAG_WR_TDI_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD0
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0 = 0x68;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVDSQ
        constexpr  XDB::REG_ADDR_TYPE EVDSQ = 0xd0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_PTR_WE = 0x8000;
        constexpr   int EVDSQ_PTR_WE_OFFSET = 15;
        constexpr   int EVDSQ_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_PTR = 0x6000;
        constexpr   int EVDSQ_PTR_OFFSET = 13;
        constexpr   int EVDSQ_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_OPC_WE = 0x1000;
        constexpr   int EVDSQ_OPC_WE_OFFSET = 12;
        constexpr   int EVDSQ_OPC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_OPC = 0xf00;
        constexpr   int EVDSQ_OPC_OFFSET = 8;
        constexpr   int EVDSQ_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_EV = 0xff;
        constexpr   int EVDSQ_EV_OFFSET = 0;
        constexpr   int EVDSQ_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVMAP
        constexpr  XDB::REG_ADDR_TYPE EVMAP = 0xd4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_PTR_WE = 0x10000000;
        constexpr   int EVMAP_PTR_WE_OFFSET = 28;
        constexpr   int EVMAP_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OUT = 0x8000000;
        constexpr   int EVMAP_OUT_OFFSET = 27;
        constexpr   int EVMAP_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_PTR = 0x7000000;
        constexpr   int EVMAP_PTR_OFFSET = 24;
        constexpr   int EVMAP_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OPID_WE = 0x100000;
        constexpr   int EVMAP_OPID_WE_OFFSET = 20;
        constexpr   int EVMAP_OPID_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OPID = 0xff000;
        constexpr   int EVMAP_OPID_OFFSET = 12;
        constexpr   int EVMAP_OPID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_SHRID = 0x700;
        constexpr   int EVMAP_SHRID_OFFSET = 8;
        constexpr   int EVMAP_SHRID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_EV_WE = 0x8;
        constexpr   int EVMAP_EV_WE_OFFSET = 3;
        constexpr   int EVMAP_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_EV = 0x7;
        constexpr   int EVMAP_EV_OFFSET = 0;
        constexpr   int EVMAP_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVGEN
        constexpr  XDB::REG_ADDR_TYPE EVGEN = 0xd8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_FRM_WE = 0x2000000;
        constexpr   int EVGEN_FRM_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE EVGEN_FRM = 0x1000000;
        constexpr   int EVGEN_FRM_OFFSET = 24;
        constexpr   int EVGEN_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_DONE_WE = 0x800000;
        constexpr   int EVGEN_DONE_WE_OFFSET = 23;
        constexpr   int EVGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_DONE = 0x300000;
        constexpr   int EVGEN_DONE_OFFSET = 20;
        constexpr   int EVGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_EV_WE = 0x10000;
        constexpr   int EVGEN_EV_WE_OFFSET = 16;
        constexpr   int EVGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_LEV = 0xff00;
        constexpr   int EVGEN_LEV_OFFSET = 8;
        constexpr   int EVGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_EV = 0xff;
        constexpr   int EVGEN_EV_OFFSET = 0;
        constexpr   int EVGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVTRG_DLY
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY = 0xdc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_ENEVA_WE = 0x80;
        constexpr   int EVTRG_DLY_ENEVA_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_ENEVA = 0x40;
        constexpr   int EVTRG_DLY_ENEVA_OFFSET = 6;
        constexpr   int EVTRG_DLY_ENEVA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_SCDLY_WE = 0x20;
        constexpr   int EVTRG_DLY_SCDLY_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_SCDLY = 0x1f;
        constexpr   int EVTRG_DLY_SCDLY_OFFSET = 0;
        constexpr   int EVTRG_DLY_SCDLY_RESET = 0x0;
      // End Module CPI_SegIF_Page0
      // Begin Module CPI_SegRemote_Page0
        // Definitions for CPI_SegRemote_Page0::EVRGEN
        constexpr  XDB::REG_ADDR_TYPE EVRGEN = 0xe0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_FLDBG = 0x1000000;
        constexpr   int EVRGEN_FLDBG_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE_WE = 0x800000;
        constexpr   int EVRGEN_DONE_WE_OFFSET = 23;
        constexpr   int EVRGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE = 0x300000;
        constexpr   int EVRGEN_DONE_OFFSET = 20;
        constexpr   int EVRGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV_WE = 0x10000;
        constexpr   int EVRGEN_EV_WE_OFFSET = 16;
        constexpr   int EVRGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_LEV = 0xff00;
        constexpr   int EVRGEN_LEV_OFFSET = 8;
        constexpr   int EVRGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV = 0xff;
        constexpr   int EVRGEN_EV_OFFSET = 0;
        constexpr   int EVRGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::EVRDBG
        constexpr  XDB::REG_ADDR_TYPE EVRDBG = 0xe4;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_ALGN_EN = 0x80000000;
        constexpr   int EVRDBG_ALGN_EN_OFFSET = 31;
        constexpr   int EVRDBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC_WE = 0x40000000;
        constexpr   int EVRDBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC = 0x20000000;
        constexpr   int EVRDBG_FRC_OFFSET = 29;
        constexpr   int EVRDBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_XDAT = 0x1f800000;
        constexpr   int EVRDBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FAIL = 0x300000;
        constexpr   int EVRDBG_FAIL_OFFSET = 20;
        constexpr   int EVRDBG_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPC = 0xf0000;
        constexpr   int EVRDBG_OPC_OFFSET = 16;
        constexpr   int EVRDBG_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPR = 0xff00;
        constexpr   int EVRDBG_OPR_OFFSET = 8;
        constexpr   int EVRDBG_OPR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_EV = 0xff;
        constexpr   int EVRDBG_EV_OFFSET = 0;
        constexpr   int EVRDBG_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_EXT = 0x7000000;
        constexpr   int RSRC_MSK_P_RM_EXT_OFFSET = 24;
        constexpr   int RSRC_MSK_P_RM_EXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_WR = 0x800000;
        constexpr   int RSRC_MSK_P_RM_WR_OFFSET = 23;
        constexpr   int RSRC_MSK_P_RM_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_RD = 0x400000;
        constexpr   int RSRC_MSK_P_RM_RD_OFFSET = 22;
        constexpr   int RSRC_MSK_P_RM_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0x3ff00;
        constexpr   int RSRC_MSK_P_MAXR_OFFSET = 8;
        constexpr   int RSRC_MSK_P_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x80;
        constexpr   int RSRC_MSK_P_CLR_OFFSET = 7;
        constexpr   int RSRC_MSK_P_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x40;
        constexpr   int RSRC_MSK_P_ADR_WE_OFFSET = 6;
        constexpr   int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x3f;
        constexpr   int RSRC_MSK_P_ADR_OFFSET = 0;
        constexpr   int RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_DIAG
        constexpr  XDB::REG_ADDR_TYPE FPGA_DIAG = 0xf8;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B3 = 0xff000000;
        constexpr   int FPGA_DIAG_B3_OFFSET = 24;
        constexpr   int FPGA_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B2 = 0xff0000;
        constexpr   int FPGA_DIAG_B2_OFFSET = 16;
        constexpr   int FPGA_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        constexpr   int FPGA_DIAG_B1_OFFSET = 8;
        constexpr   int FPGA_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        constexpr   int FPGA_DIAG_N1_OFFSET = 4;
        constexpr   int FPGA_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        constexpr   int FPGA_DIAG_N0_OFFSET = 0;
        constexpr   int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page0
      // Begin Module CPI_SegIF_Serial
        // Definitions for CPI_SegIF_Serial::I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR = 0x70;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_BUSY = 0x80000000;
        constexpr   int I2C_CSR_BUSY_OFFSET = 31;
        constexpr   int I2C_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_ACT_IDLE = 0x40000000;
        constexpr   int I2C_CSR_ACT_IDLE_OFFSET = 30;
        constexpr   int I2C_CSR_ACT_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RSC_BUSY = 0x20000000;
        constexpr   int I2C_CSR_RSC_BUSY_OFFSET = 29;
        constexpr   int I2C_CSR_RSC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SM = 0xf000000;
        constexpr   int I2C_CSR_SM_OFFSET = 24;
        constexpr   int I2C_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RD_PTR = 0xc00000;
        constexpr   int I2C_CSR_RD_PTR_OFFSET = 22;
        constexpr   int I2C_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_COL_ERR = 0x200000;
        constexpr   int I2C_CSR_COL_ERR_OFFSET = 21;
        constexpr   int I2C_CSR_COL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_NAK_ERR = 0x100000;
        constexpr   int I2C_CSR_NAK_ERR_OFFSET = 20;
        constexpr   int I2C_CSR_NAK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_NSI_ERR = 0x80000;
        constexpr   int I2C_CSR_NSI_ERR_OFFSET = 19;
        constexpr   int I2C_CSR_NSI_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RD_ERR = 0x40000;
        constexpr   int I2C_CSR_RD_ERR_OFFSET = 18;
        constexpr   int I2C_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_WR_ERR = 0x10000;
        constexpr   int I2C_CSR_WR_ERR_OFFSET = 16;
        constexpr   int I2C_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY_WE = 0x400;
        constexpr   int I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        constexpr   int I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY = 0x300;
        constexpr   int I2C_CSR_SDA_DLY_OFFSET = 8;
        constexpr   int I2C_CSR_SDA_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RST = 0x80;
        constexpr   int I2C_CSR_RST_OFFSET = 7;
        constexpr   int I2C_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_PORT_WE = 0x40;
        constexpr   int I2C_CSR_PORT_WE_OFFSET = 6;
        constexpr   int I2C_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_PORT = 0x30;
        constexpr   int I2C_CSR_PORT_OFFSET = 4;
        constexpr   int I2C_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SPEED_WE = 0x4;
        constexpr   int I2C_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int I2C_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SPEED = 0x3;
        constexpr   int I2C_CSR_SPEED_OFFSET = 0;
        constexpr   int I2C_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::I2C_WR
        constexpr  XDB::REG_ADDR_TYPE I2C_WR = 0x74;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_RD_RST = 0x20000000;
        constexpr   int I2C_WR_RD_RST_OFFSET = 29;
        constexpr   int I2C_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_START = 0x10000000;
        constexpr   int I2C_WR_START_OFFSET = 28;
        constexpr   int I2C_WR_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_STOP = 0x8000000;
        constexpr   int I2C_WR_STOP_OFFSET = 27;
        constexpr   int I2C_WR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_MODE = 0x4000000;
        constexpr   int I2C_WR_MODE_OFFSET = 26;
        constexpr   int I2C_WR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_SHFT_CNT = 0x3000000;
        constexpr   int I2C_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int I2C_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE2 = 0xff0000;
        constexpr   int I2C_WR_BYTE2_OFFSET = 16;
        constexpr   int I2C_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE1 = 0xff00;
        constexpr   int I2C_WR_BYTE1_OFFSET = 8;
        constexpr   int I2C_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE0 = 0xff;
        constexpr   int I2C_WR_BYTE0_OFFSET = 0;
        constexpr   int I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::I2C_RD
        constexpr  XDB::REG_ADDR_TYPE I2C_RD = 0x78;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffff;
        constexpr   int I2C_RD_DAT_OFFSET = 0;
        constexpr   int I2C_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::GPIO
        constexpr  XDB::REG_ADDR_TYPE GPIO = 0x7c;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_RDAT = 0x80000000;
        constexpr   int GPIO_GPIO8_RDAT_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_WE = 0x40000000;
        constexpr   int GPIO_GPIO8_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_RX = 0x20000000;
        constexpr   int GPIO_GPIO8_RX_OFFSET = 29;
        constexpr   int GPIO_GPIO8_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_WDAT = 0x10000000;
        constexpr   int GPIO_GPIO8_WDAT_OFFSET = 28;
        constexpr   int GPIO_GPIO8_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_RDAT = 0x8000000;
        constexpr   int GPIO_GPIO7_RDAT_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_WE = 0x4000000;
        constexpr   int GPIO_GPIO7_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_RX = 0x2000000;
        constexpr   int GPIO_GPIO7_RX_OFFSET = 25;
        constexpr   int GPIO_GPIO7_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_WDAT = 0x1000000;
        constexpr   int GPIO_GPIO7_WDAT_OFFSET = 24;
        constexpr   int GPIO_GPIO7_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_RDAT = 0x800000;
        constexpr   int GPIO_GPIO6_RDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_WE = 0x400000;
        constexpr   int GPIO_GPIO6_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_RX = 0x200000;
        constexpr   int GPIO_GPIO6_RX_OFFSET = 21;
        constexpr   int GPIO_GPIO6_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_WDAT = 0x100000;
        constexpr   int GPIO_GPIO6_WDAT_OFFSET = 20;
        constexpr   int GPIO_GPIO6_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_RDAT = 0x80000;
        constexpr   int GPIO_GPIO5_RDAT_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_WE = 0x40000;
        constexpr   int GPIO_GPIO5_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_RX = 0x20000;
        constexpr   int GPIO_GPIO5_RX_OFFSET = 17;
        constexpr   int GPIO_GPIO5_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_WDAT = 0x10000;
        constexpr   int GPIO_GPIO5_WDAT_OFFSET = 16;
        constexpr   int GPIO_GPIO5_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_RDAT = 0x8000;
        constexpr   int GPIO_GPIO4_RDAT_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_WE = 0x4000;
        constexpr   int GPIO_GPIO4_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_RX = 0x2000;
        constexpr   int GPIO_GPIO4_RX_OFFSET = 13;
        constexpr   int GPIO_GPIO4_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_WDAT = 0x1000;
        constexpr   int GPIO_GPIO4_WDAT_OFFSET = 12;
        constexpr   int GPIO_GPIO4_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_RDAT = 0x800;
        constexpr   int GPIO_GPIO3_RDAT_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_WE = 0x400;
        constexpr   int GPIO_GPIO3_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_RX = 0x200;
        constexpr   int GPIO_GPIO3_RX_OFFSET = 9;
        constexpr   int GPIO_GPIO3_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_WDAT = 0x100;
        constexpr   int GPIO_GPIO3_WDAT_OFFSET = 8;
        constexpr   int GPIO_GPIO3_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_RDAT = 0x80;
        constexpr   int GPIO_GPIO2_RDAT_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_WE = 0x40;
        constexpr   int GPIO_GPIO2_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_RX = 0x20;
        constexpr   int GPIO_GPIO2_RX_OFFSET = 5;
        constexpr   int GPIO_GPIO2_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_WDAT = 0x10;
        constexpr   int GPIO_GPIO2_WDAT_OFFSET = 4;
        constexpr   int GPIO_GPIO2_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_RDAT = 0x8;
        constexpr   int GPIO_GPIO1_RDAT_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_WE = 0x4;
        constexpr   int GPIO_GPIO1_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_RX = 0x2;
        constexpr   int GPIO_GPIO1_RX_OFFSET = 1;
        constexpr   int GPIO_GPIO1_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_WDAT = 0x1;
        constexpr   int GPIO_GPIO1_WDAT_OFFSET = 0;
        constexpr   int GPIO_GPIO1_WDAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_CSR = 0x80;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_BUSY = 0x80000000;
        constexpr   int SPI_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SM = 0x7000000;
        constexpr   int SPI_CSR_SM_OFFSET = 24;
        constexpr   int SPI_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_MODE_WE = 0x800;
        constexpr   int SPI_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_MODE = 0x600;
        constexpr   int SPI_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_PORT_WE = 0x40;
        constexpr   int SPI_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_PORT = 0x30;
        constexpr   int SPI_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_HALF_SPEED = 0x8;
        constexpr   int SPI_CSR_HALF_SPEED_OFFSET = 3;
        constexpr   int SPI_CSR_HALF_SPEED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED = 0x3;
        constexpr   int SPI_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_WR = 0x84;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_RD_RST = 0x8000000;
        constexpr   int SPI_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_CS = 0x4000000;
        constexpr   int SPI_WR_CS_OFFSET = 26;
        constexpr   int SPI_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_BYTE1 = 0xff00;
        constexpr   int SPI_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_BYTE0 = 0xff;
        constexpr   int SPI_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_WR_BYTE0_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_RD = 0x8c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DAT = 0xffffffff;
        constexpr   int SPI_RD_DAT_OFFSET = 0;
        constexpr   int SPI_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_DMA = 0x88;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_RD_DMA_DAT_OFFSET = 0;
      // End Module CPI_SegIF_Serial
      // Begin Module CPI_SegRemote_Page31
        // Definitions for CPI_SegRemote_Page31::ITRG_CSR
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR = 0x1fd8;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ERRB = 0x80000000;
        constexpr   int ITRG_CSR_ERRB_OFFSET = 31;
        constexpr   int ITRG_CSR_ERRB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ERRA = 0x40000000;
        constexpr   int ITRG_CSR_ERRA_OFFSET = 30;
        constexpr   int ITRG_CSR_ERRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLYIP = 0x20000000;
        constexpr   int ITRG_CSR_DLYIP_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ARMED = 0x10000000;
        constexpr   int ITRG_CSR_ARMED_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_BUSY = 0x8000000;
        constexpr   int ITRG_CSR_BUSY_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTR_WE = 0x4000000;
        constexpr   int ITRG_CSR_CTR_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTRM = 0x2000000;
        constexpr   int ITRG_CSR_CTRM_OFFSET = 25;
        constexpr   int ITRG_CSR_CTRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTR = 0x1e00000;
        constexpr   int ITRG_CSR_CTR_OFFSET = 21;
        constexpr   int ITRG_CSR_CTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLY_WE = 0x100000;
        constexpr   int ITRG_CSR_DLY_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLY = 0xfffff;
        constexpr   int ITRG_CSR_DLY_OFFSET = 0;
        constexpr   int ITRG_CSR_DLY_RESET = 0xa;
        // Definitions for CPI_SegRemote_Page31::ITRG_CSR_P
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR_P = 0x1fdc;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_MAX = 0xf00;
        constexpr   int ITRG_CSR_P_MAX_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_ENEVA_WE = 0x40;
        constexpr   int ITRG_CSR_P_ENEVA_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_ENEVA = 0x20;
        constexpr   int ITRG_CSR_P_ENEVA_OFFSET = 5;
        constexpr   int ITRG_CSR_P_ENEVA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_NUM_WE = 0x10;
        constexpr   int ITRG_CSR_P_NUM_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_NUM = 0x7;
        constexpr   int ITRG_CSR_P_NUM_OFFSET = 0;
        constexpr   int ITRG_CSR_P_NUM_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page31::EVRATE0
        constexpr  XDB::REG_ADDR_TYPE EVRATE0 = 0x1fe0;
        constexpr   XDB::REG_MASK_TYPE EVRATE0_FRC_WE = 0x80;
        constexpr   int EVRATE0_FRC_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EVRATE0_FRC = 0x40;
        constexpr   int EVRATE0_FRC_OFFSET = 6;
        constexpr   int EVRATE0_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRATE0_XDAT = 0x30;
        constexpr   int EVRATE0_XDAT_OFFSET = 4;
        constexpr   int EVRATE0_XDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRATE0_MSYNC_WE = 0x8;
        constexpr   int EVRATE0_MSYNC_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE EVRATE0_MSYNC = 0x4;
        constexpr   int EVRATE0_MSYNC_OFFSET = 2;
        constexpr   int EVRATE0_MSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRATE0_EN_WE = 0x2;
        constexpr   int EVRATE0_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE EVRATE0_EN = 0x1;
        constexpr   int EVRATE0_EN_OFFSET = 0;
        // Definitions for CPI_SegRemote_Page31::SBSLV_REV
        constexpr  XDB::REG_ADDR_TYPE SBSLV_REV = 0x1ffc;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MAJOR = 0xff0000;
        constexpr   int SBSLV_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MINOR = 0xff00;
        constexpr   int SBSLV_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_REV = 0xff;
        constexpr   int SBSLV_REV_REV_OFFSET = 0;
        // End Module CPI_SegRemote_Page31
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIN");
            // Module CPI_SegIF_Page0
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL", DMA_CPUL, 0, 0xfffffffc));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU", DMA_CPUU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR", DMA_CSR, 0, 0x3e33ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DMA_CSR_MRX_ERR), static_cast<unsigned int>(DMA_CSR_MRX_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_RDR_ERR), static_cast<unsigned int>(DMA_CSR_RDR_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_SPF_ERR), static_cast<unsigned int>(DMA_CSR_SPF_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_CPL_ERR), static_cast<unsigned int>(DMA_CSR_CPL_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_SEQ_ERR), static_cast<unsigned int>(DMA_CSR_SEQ_ERR),
                           "WE", static_cast<unsigned int>(DMA_CSR_EN_WE), static_cast<unsigned int>(DMA_CSR_EN),
                           "WE", static_cast<unsigned int>(DMA_CSR_SZ_WE), static_cast<unsigned int>(DMA_CSR_SZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE", DSQ_BASE, 0, 0x7fffffe),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DSQ_BASE_BNK_WE), static_cast<unsigned int>(DSQ_BASE_BNK),
                           "WE", static_cast<unsigned int>(DSQ_BASE_OFST_WE), static_cast<unsigned int>(DSQ_BASE_OFST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL", DSQ_CTL, 0, 0x1f3fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DSQ_CTL_FL_MF), static_cast<unsigned int>(DSQ_CTL_FL_MF),
                           "WE", static_cast<unsigned int>(DSQ_CTL_DMAEN_WE), static_cast<unsigned int>(DSQ_CTL_DMAEN),
                           "WE", static_cast<unsigned int>(DSQ_CTL_EN_WE), static_cast<unsigned int>(DSQ_CTL_EN),
                           "WE", static_cast<unsigned int>(DSQ_CTL_OFST_WE), static_cast<unsigned int>(DSQ_CTL_OFST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR", DSQ_MCTR, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM", DSQ_MEM, 0, 0xffffffff),
                       new XDB::MemHydrant(32768,DSQ_MEM_P,DSQ_MEM_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P", DSQ_MEM_P, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO", DSQ_MFIFO, 0, 0xffffffff),
                       new XDB::MemHydrant(256,DSQ_MFIFO_P,DSQ_MFIFO_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P", DSQ_MFIFO_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT", DSQ_STAT, 0, 0x7f0000e),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DSQ_STAT_MF_UF), static_cast<unsigned int>(DSQ_STAT_MF_UF),
                           "RC", static_cast<unsigned int>(DSQ_STAT_P0RD_ER), static_cast<unsigned int>(DSQ_STAT_P0RD_ER),
                           "RC", static_cast<unsigned int>(DSQ_STAT_P0WR_ER), static_cast<unsigned int>(DSQ_STAT_P0WR_ER),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF3), static_cast<unsigned int>(DSQ_STAT_LEF3),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF2), static_cast<unsigned int>(DSQ_STAT_LEF2),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF1), static_cast<unsigned int>(DSQ_STAT_LEF1),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF0), static_cast<unsigned int>(DSQ_STAT_LEF0),
                           "RC", static_cast<unsigned int>(DSQ_STAT_SQ_ERR), static_cast<unsigned int>(DSQ_STAT_SQ_ERR),
                           "RC", static_cast<unsigned int>(DSQ_STAT_MF_OF), static_cast<unsigned int>(DSQ_STAT_MF_OF),
                           "RC", static_cast<unsigned int>(DSQ_STAT_MFC_OF), static_cast<unsigned int>(DSQ_STAT_MFC_OF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVDSQ", EVDSQ, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVDSQ_PTR_WE), static_cast<unsigned int>(EVDSQ_PTR),
                           "WE", static_cast<unsigned int>(EVDSQ_OPC_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVGEN", EVGEN, 0, 0x3b1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVGEN_FRM_WE), static_cast<unsigned int>(EVGEN_FRM),
                           "WE", static_cast<unsigned int>(EVGEN_DONE_WE), static_cast<unsigned int>(EVGEN_DONE),
                           "WE", static_cast<unsigned int>(EVGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVMAP", EVMAP, 0, 0x1f1ff70f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVMAP_PTR_WE), static_cast<unsigned int>(0x18000000),
                           "WE", static_cast<unsigned int>(EVMAP_OPID_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(EVMAP_EV_WE), static_cast<unsigned int>(EVMAP_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY", EVTRG_DLY, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVTRG_DLY_ENEVA_WE), static_cast<unsigned int>(EVTRG_DLY_ENEVA),
                           "WE", static_cast<unsigned int>(EVTRG_DLY_SCDLY_WE), static_cast<unsigned int>(EVTRG_DLY_SCDLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR", JTAG_CSR, 0, 0x703f7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(JTAG_CSR_RD1_ERR), static_cast<unsigned int>(JTAG_CSR_RD1_ERR),
                           "RC", static_cast<unsigned int>(JTAG_CSR_RD0_ERR), static_cast<unsigned int>(JTAG_CSR_RD0_ERR),
                           "RC", static_cast<unsigned int>(JTAG_CSR_WR_ERR), static_cast<unsigned int>(JTAG_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(JTAG_CSR_GLBL_WE), static_cast<unsigned int>(0x180),
                           "WE", static_cast<unsigned int>(JTAG_CSR_PORT_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(JTAG_CSR_SPEED_WE), static_cast<unsigned int>(JTAG_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0", JTAG_RD0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1", JTAG_RD1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR", JTAG_WR, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL", SBUS_CTL, 0, 0x800ff4ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SBUS_CTL_RST), static_cast<unsigned int>(SBUS_CTL_RST),
                           "WE", static_cast<unsigned int>(SBUS_CTL_REFRATE_WE), static_cast<unsigned int>(SBUS_CTL_REFRATE),
                           "WE", static_cast<unsigned int>(SBUS_CTL_ST_DSQ_WE), static_cast<unsigned int>(SBUS_CTL_ST_DSQ),
                           "WE", static_cast<unsigned int>(SBUS_CTL_ST_STP_WE), static_cast<unsigned int>(SBUS_CTL_ST_STP),
                           "WE", static_cast<unsigned int>(SBUS_CTL_EEVL_WE), static_cast<unsigned int>(SBUS_CTL_EEVL),
                           "WE", static_cast<unsigned int>(SBUS_CTL_TMO_WE), static_cast<unsigned int>(SBUS_CTL_TMO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT", SBUS_STAT, 0, 0x4f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SBUS_STAT_RD_TO), static_cast<unsigned int>(SBUS_STAT_RD_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_P0_TO), static_cast<unsigned int>(SBUS_STAT_P0_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_SB_TO), static_cast<unsigned int>(SBUS_STAT_SB_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_LFSR_ERR), static_cast<unsigned int>(SBUS_STAT_LFSR_ERR),
                           "RC", static_cast<unsigned int>(SBUS_STAT_SB_OFF), static_cast<unsigned int>(SBUS_STAT_SB_OFF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSR", SEG_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSRU", SEG_LFSRU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL", SEG_STATL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU", SEG_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR", STP_CSR, 0, 0x7dff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(STP_CSR_RD_ERR), static_cast<unsigned int>(STP_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_P0_ERR), static_cast<unsigned int>(STP_CSR_P0_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_SQ_ERR), static_cast<unsigned int>(STP_CSR_SQ_ERR),
                           "WE", static_cast<unsigned int>(STP_CSR_EN_WE), static_cast<unsigned int>(STP_CSR_EN),
                           "WE", static_cast<unsigned int>(STP_CSR_TSZ_WE), static_cast<unsigned int>(STP_CSR_TSZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR", STP_INSTR, 0, 0xffffffff),
                       new XDB::MemHydrant(512,STP_INSTR_P,STP_INSTR_P_ADR));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P", STP_INSTR_P, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xffffffff));
            // Module CPI_SegRemote_Page0
            myRegs.add(new XDB::RegisterInfo("EVRDBG", EVRDBG, 0, 0xff800000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRDBG_ALGN_EN), static_cast<unsigned int>(EVRDBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EVRDBG_FRC_WE), static_cast<unsigned int>(0x3f800000), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVRGEN", EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRGEN_FLDBG), static_cast<unsigned int>(EVRGEN_FLDBG),
                           "WE", static_cast<unsigned int>(EVRGEN_DONE_WE), static_cast<unsigned int>(EVRGEN_DONE),
                           "WE", static_cast<unsigned int>(EVRGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(8,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x7fc00ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RSRC_MSK_P_RM_WR), static_cast<unsigned int>(RSRC_MSK_P_RM_WR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_RM_RD), static_cast<unsigned int>(RSRC_MSK_P_RM_RD),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_SPD_WE), static_cast<unsigned int>(0x180000),
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_CLR), static_cast<unsigned int>(RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffff));
            // Module CPI_SegIF_Serial
            myRegs.add(new XDB::RegisterInfo("GPIO", GPIO, 0, 0x77777777),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GPIO_GPIO8_WE), static_cast<unsigned int>(0x30000000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO7_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO6_WE), static_cast<unsigned int>(0x300000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO5_WE), static_cast<unsigned int>(0x30000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO4_WE), static_cast<unsigned int>(0x3000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO3_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(GPIO_GPIO2_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(GPIO_GPIO1_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("I2C_CSR", I2C_CSR, 0, 0x3d07f7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(I2C_CSR_COL_ERR), static_cast<unsigned int>(I2C_CSR_COL_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_NAK_ERR), static_cast<unsigned int>(I2C_CSR_NAK_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_NSI_ERR), static_cast<unsigned int>(I2C_CSR_NSI_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_RD_ERR), static_cast<unsigned int>(I2C_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_WR_ERR), static_cast<unsigned int>(I2C_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(I2C_CSR_SDA_DLY_WE), static_cast<unsigned int>(I2C_CSR_SDA_DLY),
                           "W", static_cast<unsigned int>(I2C_CSR_RST), static_cast<unsigned int>(I2C_CSR_RST),
                           "WE", static_cast<unsigned int>(I2C_CSR_PORT_WE), static_cast<unsigned int>(I2C_CSR_PORT),
                           "WE", static_cast<unsigned int>(I2C_CSR_SPEED_WE), static_cast<unsigned int>(I2C_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("I2C_RD", I2C_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("I2C_WR", I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR", SPI_CSR, 0, 0x3cfff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SPI_CSR_RD_ERR), static_cast<unsigned int>(SPI_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_CSR_WR_ERR), static_cast<unsigned int>(SPI_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_CSR_MODE_WE), static_cast<unsigned int>(SPI_CSR_MODE),
                           "WE", static_cast<unsigned int>(SPI_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_CSR_PORT_WE), static_cast<unsigned int>(SPI_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_CSR_SPEED_WE), static_cast<unsigned int>(SPI_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_RD", SPI_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_DMA", SPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR", SPI_WR, 0, 0xfffffff));
            // Module CPI_SegRemote_Page31
            myRegs.add(new XDB::RegisterInfo("EVRATE0", EVRATE0, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVRATE0_FRC_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(EVRATE0_MSYNC_WE), static_cast<unsigned int>(EVRATE0_MSYNC),
                           "WE", static_cast<unsigned int>(EVRATE0_EN_WE), static_cast<unsigned int>(EVRATE0_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITRG_CSR", ITRG_CSR, 0, 0xe7ffffff),
                       new XDB::MemHydrant(8,ITRG_CSR_P,ITRG_CSR_P_NUM),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITRG_CSR_ERRB), static_cast<unsigned int>(ITRG_CSR_ERRB),
                           "RC", static_cast<unsigned int>(ITRG_CSR_ERRA), static_cast<unsigned int>(ITRG_CSR_ERRA),
                           "RC", static_cast<unsigned int>(ITRG_CSR_DLYIP), static_cast<unsigned int>(ITRG_CSR_DLYIP),
                           "WE", static_cast<unsigned int>(ITRG_CSR_CTR_WE), static_cast<unsigned int>(0x3e00000),
                           "WE", static_cast<unsigned int>(ITRG_CSR_DLY_WE), static_cast<unsigned int>(ITRG_CSR_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITRG_CSR_P", ITRG_CSR_P, 0, 0x77),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITRG_CSR_P_ENEVA_WE), static_cast<unsigned int>(ITRG_CSR_P_ENEVA),
                           "WE", static_cast<unsigned int>(ITRG_CSR_P_NUM_WE), static_cast<unsigned int>(ITRG_CSR_P_NUM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBSLV_REV", SBSLV_REV, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End CPIN
      namespace HS2 { 
     // Begin Module GLOBAL
        // Definitions for GLOBAL_rev0::STATUS
        constexpr  XDB::REG_ADDR_TYPE STATUS = 0x100;
        constexpr   XDB::REG_MASK_TYPE STATUS_LVL_BUSY = 0x400000;
        constexpr   int STATUS_LVL_BUSY_OFFSET = 22;
        constexpr   int STATUS_LVL_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SPI_RLY_BUSY = 0x200000;
        constexpr   int STATUS_SPI_RLY_BUSY_OFFSET = 21;
        constexpr   int STATUS_SPI_RLY_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_AL_FLAG = 0x180000;
        constexpr   int STATUS_AL_FLAG_OFFSET = 19;
        constexpr   int STATUS_AL_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_PMU_BERR = 0x40000;
        constexpr   int STATUS_PMU_BERR_OFFSET = 18;
        constexpr   int STATUS_PMU_BERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_LVL_RLY_BUSY = 0x20000;
        constexpr   int STATUS_LVL_RLY_BUSY_OFFSET = 17;
        constexpr   int STATUS_LVL_RLY_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_PMU_BUSY = 0x10000;
        constexpr   int STATUS_PMU_BUSY_OFFSET = 16;
        constexpr   int STATUS_PMU_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_ADC_BUSY = 0x8000;
        constexpr   int STATUS_ADC_BUSY_OFFSET = 15;
        constexpr   int STATUS_ADC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DAC_BUSY = 0x4000;
        constexpr   int STATUS_DAC_BUSY_OFFSET = 14;
        constexpr   int STATUS_DAC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_CM_DAC_BUSY = 0x2000;
        constexpr   int STATUS_CM_DAC_BUSY_OFFSET = 13;
        constexpr   int STATUS_CM_DAC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_TRIG_ERR_2 = 0x1000;
        constexpr   int STATUS_TRIG_ERR_2_OFFSET = 12;
        constexpr   int STATUS_TRIG_ERR_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_TRIG_ERR_1 = 0x800;
        constexpr   int STATUS_TRIG_ERR_1_OFFSET = 11;
        constexpr   int STATUS_TRIG_ERR_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_TRIG_CSR_ARM_2 = 0x400;
        constexpr   int STATUS_TRIG_CSR_ARM_2_OFFSET = 10;
        constexpr   int STATUS_TRIG_CSR_ARM_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_TRIG_CSR_ARM_1 = 0x200;
        constexpr   int STATUS_TRIG_CSR_ARM_1_OFFSET = 9;
        constexpr   int STATUS_TRIG_CSR_ARM_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SV_CSR_OF = 0x100;
        constexpr   int STATUS_SV_CSR_OF_OFFSET = 8;
        constexpr   int STATUS_SV_CSR_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SV_CSR_SV_BSY = 0x4;
        constexpr   int STATUS_SV_CSR_SV_BSY_OFFSET = 2;
        constexpr   int STATUS_SV_CSR_SV_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SV_CSR_DB_RDYB = 0x2;
        constexpr   int STATUS_SV_CSR_DB_RDYB_OFFSET = 1;
        constexpr   int STATUS_SV_CSR_DB_RDYB_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE STATUS_SV_CSR_DB_RDYA = 0x1;
        constexpr   int STATUS_SV_CSR_DB_RDYA_OFFSET = 0;
        constexpr   int STATUS_SV_CSR_DB_RDYA_RESET = 0x1;
        // Definitions for GLOBAL_rev0::PLL_STAT
        constexpr  XDB::REG_ADDR_TYPE PLL_STAT = 0x104;
        constexpr   XDB::REG_MASK_TYPE PLL_STAT_PLL_CLK100_ERR = 0x2;
        constexpr   int PLL_STAT_PLL_CLK100_ERR_OFFSET = 1;
        constexpr   int PLL_STAT_PLL_CLK100_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PLL_STAT_PLL_CLK100_LOCK = 0x1;
        constexpr   int PLL_STAT_PLL_CLK100_LOCK_OFFSET = 0;
        constexpr   int PLL_STAT_PLL_CLK100_LOCK_RESET = 0x0;
        // Definitions for GLOBAL_rev0::PE_FAULT
        constexpr  XDB::REG_ADDR_TYPE PE_FAULT = 0x108;
        constexpr   XDB::REG_MASK_TYPE PE_FAULT_AL_FLAG = 0x3;
        constexpr   int PE_FAULT_AL_FLAG_OFFSET = 0;
        constexpr   int PE_FAULT_AL_FLAG_RESET = 0x0;
        // Definitions for GLOBAL_rev0::SE_RLY_PWR
        constexpr  XDB::REG_ADDR_TYPE SE_RLY_PWR = 0x10c;
        constexpr   XDB::REG_MASK_TYPE SE_RLY_PWR_RX_DIS = 0x2;
        constexpr   int SE_RLY_PWR_RX_DIS_OFFSET = 1;
        constexpr   int SE_RLY_PWR_RX_DIS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SE_RLY_PWR_TX_DIS = 0x1;
        constexpr   int SE_RLY_PWR_TX_DIS_OFFSET = 0;
        constexpr   int SE_RLY_PWR_TX_DIS_RESET = 0x1;
      // End Module GLOBAL
      // Begin Module SV3D
        // Definitions for SV3D_rev0::SV_CSR
        constexpr  XDB::REG_ADDR_TYPE SV_CSR = 0x200;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_ABORT = 0x10000;
        constexpr   int SV_CSR_ABORT_OFFSET = 16;
        constexpr   int SV_CSR_ABORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_TRNSFR_BUSY = 0x8000;
        constexpr   int SV_CSR_TRNSFR_BUSY_OFFSET = 15;
        constexpr   int SV_CSR_TRNSFR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_TRNSFR_ST = 0x4000;
        constexpr   int SV_CSR_TRNSFR_ST_OFFSET = 14;
        constexpr   int SV_CSR_TRNSFR_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_TRNSFR_MD_WE = 0x2000;
        constexpr   int SV_CSR_TRNSFR_MD_WE_OFFSET = 13;
        constexpr   int SV_CSR_TRNSFR_MD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_TRNSFR_MD = 0x1000;
        constexpr   int SV_CSR_TRNSFR_MD_OFFSET = 12;
        constexpr   int SV_CSR_TRNSFR_MD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_RST = 0x800;
        constexpr   int SV_CSR_RST_OFFSET = 11;
        constexpr   int SV_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_OF = 0x400;
        constexpr   int SV_CSR_OF_OFFSET = 10;
        constexpr   int SV_CSR_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_SPI_SEL_WE = 0x200;
        constexpr   int SV_CSR_SPI_SEL_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_SPI_SEL = 0x100;
        constexpr   int SV_CSR_SPI_SEL_OFFSET = 8;
        constexpr   int SV_CSR_SPI_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_SV_BSY = 0x4;
        constexpr   int SV_CSR_SV_BSY_OFFSET = 2;
        constexpr   int SV_CSR_SV_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_DB_RDYB = 0x2;
        constexpr   int SV_CSR_DB_RDYB_OFFSET = 1;
        constexpr   int SV_CSR_DB_RDYB_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_DB_RDYA = 0x1;
        constexpr   int SV_CSR_DB_RDYA_OFFSET = 0;
        constexpr   int SV_CSR_DB_RDYA_RESET = 0x1;
        // Definitions for SV3D_rev0::GPIO
        constexpr  XDB::REG_ADDR_TYPE GPIO = 0x204;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_RDAT = 0x80000000;
        constexpr   int GPIO_GPIO8_RDAT_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_WE = 0x40000000;
        constexpr   int GPIO_GPIO8_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_RX = 0x20000000;
        constexpr   int GPIO_GPIO8_RX_OFFSET = 29;
        constexpr   int GPIO_GPIO8_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_WDAT = 0x10000000;
        constexpr   int GPIO_GPIO8_WDAT_OFFSET = 28;
        constexpr   int GPIO_GPIO8_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_RDAT = 0x8000000;
        constexpr   int GPIO_GPIO7_RDAT_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_WE = 0x4000000;
        constexpr   int GPIO_GPIO7_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_RX = 0x2000000;
        constexpr   int GPIO_GPIO7_RX_OFFSET = 25;
        constexpr   int GPIO_GPIO7_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_WDAT = 0x1000000;
        constexpr   int GPIO_GPIO7_WDAT_OFFSET = 24;
        constexpr   int GPIO_GPIO7_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_RDAT = 0x800000;
        constexpr   int GPIO_GPIO6_RDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_WE = 0x400000;
        constexpr   int GPIO_GPIO6_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_RX = 0x200000;
        constexpr   int GPIO_GPIO6_RX_OFFSET = 21;
        constexpr   int GPIO_GPIO6_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_WDAT = 0x100000;
        constexpr   int GPIO_GPIO6_WDAT_OFFSET = 20;
        constexpr   int GPIO_GPIO6_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_RDAT = 0x80000;
        constexpr   int GPIO_GPIO5_RDAT_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_WE = 0x40000;
        constexpr   int GPIO_GPIO5_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_RX = 0x20000;
        constexpr   int GPIO_GPIO5_RX_OFFSET = 17;
        constexpr   int GPIO_GPIO5_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_WDAT = 0x10000;
        constexpr   int GPIO_GPIO5_WDAT_OFFSET = 16;
        constexpr   int GPIO_GPIO5_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_RDAT = 0x8000;
        constexpr   int GPIO_GPIO4_RDAT_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_WE = 0x4000;
        constexpr   int GPIO_GPIO4_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_RX = 0x2000;
        constexpr   int GPIO_GPIO4_RX_OFFSET = 13;
        constexpr   int GPIO_GPIO4_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_WDAT = 0x1000;
        constexpr   int GPIO_GPIO4_WDAT_OFFSET = 12;
        constexpr   int GPIO_GPIO4_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_RDAT = 0x800;
        constexpr   int GPIO_GPIO3_RDAT_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_WE = 0x400;
        constexpr   int GPIO_GPIO3_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_RX = 0x200;
        constexpr   int GPIO_GPIO3_RX_OFFSET = 9;
        constexpr   int GPIO_GPIO3_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_WDAT = 0x100;
        constexpr   int GPIO_GPIO3_WDAT_OFFSET = 8;
        constexpr   int GPIO_GPIO3_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_RDAT = 0x80;
        constexpr   int GPIO_GPIO2_RDAT_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_WE = 0x40;
        constexpr   int GPIO_GPIO2_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_RX = 0x20;
        constexpr   int GPIO_GPIO2_RX_OFFSET = 5;
        constexpr   int GPIO_GPIO2_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_WDAT = 0x10;
        constexpr   int GPIO_GPIO2_WDAT_OFFSET = 4;
        constexpr   int GPIO_GPIO2_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_RDAT = 0x8;
        constexpr   int GPIO_GPIO1_RDAT_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_WE = 0x4;
        constexpr   int GPIO_GPIO1_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_RX = 0x2;
        constexpr   int GPIO_GPIO1_RX_OFFSET = 1;
        constexpr   int GPIO_GPIO1_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_WDAT = 0x1;
        constexpr   int GPIO_GPIO1_WDAT_OFFSET = 0;
        constexpr   int GPIO_GPIO1_WDAT_RESET = 0x0;
        // Definitions for SV3D_rev0::SV_DAT
        constexpr  XDB::REG_ADDR_TYPE SV_DAT = 0x208;
        constexpr   XDB::REG_MASK_TYPE SV_DAT_DAT = 0xffffffff;
        constexpr   int SV_DAT_DAT_OFFSET = 0;
        constexpr   int SV_DAT_DAT_RESET = 0x0;
        // Definitions for SV3D_rev0::SV_DAT_P
        constexpr  XDB::REG_ADDR_TYPE SV_DAT_P = 0x20c;
        constexpr   XDB::REG_MASK_TYPE SV_DAT_P_PTR_WE = 0x1000;
        constexpr   int SV_DAT_P_PTR_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE SV_DAT_P_PTR = 0xfff;
        constexpr   int SV_DAT_P_PTR_OFFSET = 0;
        constexpr   int SV_DAT_P_PTR_RESET = 0x0;
        // Definitions for SV3D_rev0::SV_PTI_CNT
        constexpr  XDB::REG_ADDR_TYPE SV_PTI_CNT = 0x214;
        constexpr   XDB::REG_MASK_TYPE SV_PTI_CNT_TXFR_CNT = 0x1fff0000;
        constexpr   int SV_PTI_CNT_TXFR_CNT_OFFSET = 16;
        constexpr   int SV_PTI_CNT_TXFR_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_PTI_CNT_WR_CNT = 0x1fff;
        constexpr   int SV_PTI_CNT_WR_CNT_OFFSET = 0;
        constexpr   int SV_PTI_CNT_WR_CNT_RESET = 0x0;
        // Definitions for SV3D_rev0::TRIG_CSR
        constexpr  XDB::REG_ADDR_TYPE TRIG_CSR = 0x218;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_PSTART_EN_2_WE = 0x20000000;
        constexpr   int TRIG_CSR_PSTART_EN_2_WE_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_PSTART_EN_2 = 0x10000000;
        constexpr   int TRIG_CSR_PSTART_EN_2_OFFSET = 28;
        constexpr   int TRIG_CSR_PSTART_EN_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_PSTART_EN_1_WE = 0x8000000;
        constexpr   int TRIG_CSR_PSTART_EN_1_WE_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_PSTART_EN_1 = 0x4000000;
        constexpr   int TRIG_CSR_PSTART_EN_1_OFFSET = 26;
        constexpr   int TRIG_CSR_PSTART_EN_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_RB_2 = 0x2000000;
        constexpr   int TRIG_CSR_EV_RB_2_OFFSET = 25;
        constexpr   int TRIG_CSR_EV_RB_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_RB_1 = 0x1000000;
        constexpr   int TRIG_CSR_EV_RB_1_OFFSET = 24;
        constexpr   int TRIG_CSR_EV_RB_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_ERR_2 = 0x800000;
        constexpr   int TRIG_CSR_TRIG_ERR_2_OFFSET = 23;
        constexpr   int TRIG_CSR_TRIG_ERR_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_ERR_1 = 0x400000;
        constexpr   int TRIG_CSR_TRIG_ERR_1_OFFSET = 22;
        constexpr   int TRIG_CSR_TRIG_ERR_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_HWTRIG_EN_2_WE = 0x200000;
        constexpr   int TRIG_CSR_HWTRIG_EN_2_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_HWTRIG_EN_2 = 0x100000;
        constexpr   int TRIG_CSR_HWTRIG_EN_2_OFFSET = 20;
        constexpr   int TRIG_CSR_HWTRIG_EN_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_HWTRIG_EN_1_WE = 0x80000;
        constexpr   int TRIG_CSR_HWTRIG_EN_1_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_HWTRIG_EN_1 = 0x40000;
        constexpr   int TRIG_CSR_HWTRIG_EN_1_OFFSET = 18;
        constexpr   int TRIG_CSR_HWTRIG_EN_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_SW_TRIG_2 = 0x20000;
        constexpr   int TRIG_CSR_SW_TRIG_2_OFFSET = 17;
        constexpr   int TRIG_CSR_SW_TRIG_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_SW_TRIG_1 = 0x10000;
        constexpr   int TRIG_CSR_SW_TRIG_1_OFFSET = 16;
        constexpr   int TRIG_CSR_SW_TRIG_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_ARM_2_WE = 0x8000;
        constexpr   int TRIG_CSR_ARM_2_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_ARM_2 = 0x4000;
        constexpr   int TRIG_CSR_ARM_2_OFFSET = 14;
        constexpr   int TRIG_CSR_ARM_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_ARM_1_WE = 0x2000;
        constexpr   int TRIG_CSR_ARM_1_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_ARM_1 = 0x1000;
        constexpr   int TRIG_CSR_ARM_1_OFFSET = 12;
        constexpr   int TRIG_CSR_ARM_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_SEL_2_WE = 0x800;
        constexpr   int TRIG_CSR_TRIG_SEL_2_WE_OFFSET = 11;
        constexpr   int TRIG_CSR_TRIG_SEL_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_SEL_2 = 0x400;
        constexpr   int TRIG_CSR_TRIG_SEL_2_OFFSET = 10;
        constexpr   int TRIG_CSR_TRIG_SEL_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_SEL_1_WE = 0x200;
        constexpr   int TRIG_CSR_TRIG_SEL_1_WE_OFFSET = 9;
        constexpr   int TRIG_CSR_TRIG_SEL_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_SEL_1 = 0x100;
        constexpr   int TRIG_CSR_TRIG_SEL_1_OFFSET = 8;
        constexpr   int TRIG_CSR_TRIG_SEL_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_SEL_2_WE = 0x80;
        constexpr   int TRIG_CSR_EV_SEL_2_WE_OFFSET = 7;
        constexpr   int TRIG_CSR_EV_SEL_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_SEL_2 = 0x70;
        constexpr   int TRIG_CSR_EV_SEL_2_OFFSET = 4;
        constexpr   int TRIG_CSR_EV_SEL_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_SEL_1_WE = 0x8;
        constexpr   int TRIG_CSR_EV_SEL_1_WE_OFFSET = 3;
        constexpr   int TRIG_CSR_EV_SEL_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_SEL_1 = 0x7;
        constexpr   int TRIG_CSR_EV_SEL_1_OFFSET = 0;
        constexpr   int TRIG_CSR_EV_SEL_1_RESET = 0x0;
        // Definitions for SV3D_rev0::TRIG_DLY_1
        constexpr  XDB::REG_ADDR_TYPE TRIG_DLY_1 = 0x21c;
        constexpr   XDB::REG_MASK_TYPE TRIG_DLY_1_DVAL_1_WE = 0x8000;
        constexpr   int TRIG_DLY_1_DVAL_1_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE TRIG_DLY_1_DVAL_1 = 0x7fff;
        constexpr   int TRIG_DLY_1_DVAL_1_OFFSET = 0;
        constexpr   int TRIG_DLY_1_DVAL_1_RESET = 0x0;
        // Definitions for SV3D_rev0::TRIG_DLY_2
        constexpr  XDB::REG_ADDR_TYPE TRIG_DLY_2 = 0x220;
        constexpr   XDB::REG_MASK_TYPE TRIG_DLY_2_DVAL_2_WE = 0x8000;
        constexpr   int TRIG_DLY_2_DVAL_2_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE TRIG_DLY_2_DVAL_2 = 0x7fff;
        constexpr   int TRIG_DLY_2_DVAL_2_OFFSET = 0;
        constexpr   int TRIG_DLY_2_DVAL_2_RESET = 0x0;
      // End Module SV3D
      // Begin Module PMU
        // Definitions for PMU_rev0::LVL_STATUS
        constexpr  XDB::REG_ADDR_TYPE LVL_STATUS = 0x300;
        constexpr   int  LVL_STATUS_N_RSRC_PER = 12;
        XDB__REG_STRING_TYPE  LVL_STATUS_RESOURCES = "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120";
        constexpr   XDB::REG_MASK_TYPE LVL_STATUS_PMU_BERR = 0x10;
        constexpr   int LVL_STATUS_PMU_BERR_OFFSET = 4;
        constexpr   int LVL_STATUS_PMU_BERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_STATUS_RLY_BUSY = 0x8;
        constexpr   int LVL_STATUS_RLY_BUSY_OFFSET = 3;
        constexpr   int LVL_STATUS_RLY_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_STATUS_PMU_SPI_BUSY = 0x4;
        constexpr   int LVL_STATUS_PMU_SPI_BUSY_OFFSET = 2;
        constexpr   int LVL_STATUS_PMU_SPI_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_STATUS_ADC_BUSY = 0x2;
        constexpr   int LVL_STATUS_ADC_BUSY_OFFSET = 1;
        constexpr   int LVL_STATUS_ADC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_STATUS_PMU_LVL_BUSY = 0x1;
        constexpr   int LVL_STATUS_PMU_LVL_BUSY_OFFSET = 0;
        constexpr   int LVL_STATUS_PMU_LVL_BUSY_RESET = 0x0;
        // Definitions for PMU_rev0::DUT_CONNECT
        constexpr  XDB::REG_ADDR_TYPE DUT_CONNECT = 0x304;
        XDB__REG_STRING_TYPE  DUT_CONNECT_RESOURCES = "0-127";
        constexpr   int  DUT_CONNECT_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_BUSY = 0x80000000;
        constexpr   int DUT_CONNECT_BUSY_OFFSET = 31;
        constexpr   int DUT_CONNECT_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_UPD_INV = 0x40000000;
        constexpr   int DUT_CONNECT_UPD_INV_OFFSET = 30;
        constexpr   int DUT_CONNECT_UPD_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_DUT_SAFE_WE = 0x200;
        constexpr   int DUT_CONNECT_DUT_SAFE_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_DUT_SAFE = 0x100;
        constexpr   int DUT_CONNECT_DUT_SAFE_OFFSET = 8;
        constexpr   int DUT_CONNECT_DUT_SAFE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_VCOM_MODE_WE = 0x80;
        constexpr   int DUT_CONNECT_VCOM_MODE_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_VCOM_MODE = 0x40;
        constexpr   int DUT_CONNECT_VCOM_MODE_OFFSET = 6;
        constexpr   int DUT_CONNECT_VCOM_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_PMU_CON_WE = 0x20;
        constexpr   int DUT_CONNECT_PMU_CON_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_PMU_CON = 0x18;
        constexpr   int DUT_CONNECT_PMU_CON_OFFSET = 3;
        constexpr   int DUT_CONNECT_PMU_CON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_DRV_CON_WE = 0x4;
        constexpr   int DUT_CONNECT_DRV_CON_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_DRV_CON = 0x3;
        constexpr   int DUT_CONNECT_DRV_CON_OFFSET = 0;
        constexpr   int DUT_CONNECT_DRV_CON_RESET = 0x0;
        // Definitions for PMU_rev0::DBG_DUT_CONNECT
        constexpr  XDB::REG_ADDR_TYPE DBG_DUT_CONNECT = 0x308;
        XDB__REG_STRING_TYPE  DBG_DUT_CONNECT_RESOURCES = "0-127";
        constexpr   int  DBG_DUT_CONNECT_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_DUT_SAFE_BUSY = 0x80000000;
        constexpr   int DBG_DUT_CONNECT_DUT_SAFE_BUSY_OFFSET = 31;
        constexpr   int DBG_DUT_CONNECT_DUT_SAFE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_SE_BUSY = 0x40000000;
        constexpr   int DBG_DUT_CONNECT_SE_BUSY_OFFSET = 30;
        constexpr   int DBG_DUT_CONNECT_SE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_DUT_SAFE_WE = 0x2000;
        constexpr   int DBG_DUT_CONNECT_DUT_SAFE_WE_OFFSET = 13;
        constexpr   int DBG_DUT_CONNECT_DUT_SAFE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_DUT_SAFE = 0x1000;
        constexpr   int DBG_DUT_CONNECT_DUT_SAFE_OFFSET = 12;
        constexpr   int DBG_DUT_CONNECT_DUT_SAFE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_SP_DRV_RCV_CTRL_WE = 0x800;
        constexpr   int DBG_DUT_CONNECT_SP_DRV_RCV_CTRL_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_SP_DRV_RCV_CTRL = 0x400;
        constexpr   int DBG_DUT_CONNECT_SP_DRV_RCV_CTRL_OFFSET = 10;
        constexpr   int DBG_DUT_CONNECT_SP_DRV_RCV_CTRL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_PMU_CTRL_WE = 0x200;
        constexpr   int DBG_DUT_CONNECT_PMU_CTRL_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_PMU_CTRL = 0x100;
        constexpr   int DBG_DUT_CONNECT_PMU_CTRL_OFFSET = 8;
        constexpr   int DBG_DUT_CONNECT_PMU_CTRL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_CM_DUT_CTRL_WE = 0x80;
        constexpr   int DBG_DUT_CONNECT_CM_DUT_CTRL_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_CM_DUT_CTRL = 0x40;
        constexpr   int DBG_DUT_CONNECT_CM_DUT_CTRL_OFFSET = 6;
        constexpr   int DBG_DUT_CONNECT_CM_DUT_CTRL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_CM_DRV_CTRL_WE = 0x20;
        constexpr   int DBG_DUT_CONNECT_CM_DRV_CTRL_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_CM_DRV_CTRL = 0x10;
        constexpr   int DBG_DUT_CONNECT_CM_DRV_CTRL_OFFSET = 4;
        constexpr   int DBG_DUT_CONNECT_CM_DRV_CTRL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_DC_CTRL_WE = 0x8;
        constexpr   int DBG_DUT_CONNECT_DC_CTRL_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_DC_CTRL = 0x4;
        constexpr   int DBG_DUT_CONNECT_DC_CTRL_OFFSET = 2;
        constexpr   int DBG_DUT_CONNECT_DC_CTRL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_AC_CTRL_WE = 0x2;
        constexpr   int DBG_DUT_CONNECT_AC_CTRL_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DBG_DUT_CONNECT_AC_CTRL = 0x1;
        constexpr   int DBG_DUT_CONNECT_AC_CTRL_OFFSET = 0;
        constexpr   int DBG_DUT_CONNECT_AC_CTRL_RESET = 0x0;
        // Definitions for PMU_rev0::PREV_DUT_CONNECT
        constexpr  XDB::REG_ADDR_TYPE PREV_DUT_CONNECT = 0x30c;
        constexpr   XDB::REG_MASK_TYPE PREV_DUT_CONNECT_DATA = 0xffffffff;
        constexpr   int PREV_DUT_CONNECT_DATA_OFFSET = 0;
        // Definitions for PMU_rev0::PREV_DUT_CONNECT_P
        constexpr  XDB::REG_ADDR_TYPE PREV_DUT_CONNECT_P = 0x310;
        constexpr   XDB::REG_MASK_TYPE PREV_DUT_CONNECT_P_ADR_WE = 0x40;
        constexpr   int PREV_DUT_CONNECT_P_ADR_WE_OFFSET = 6;
        constexpr   int PREV_DUT_CONNECT_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PREV_DUT_CONNECT_P_ADR = 0x3f;
        constexpr   int PREV_DUT_CONNECT_P_ADR_OFFSET = 0;
        constexpr   int PREV_DUT_CONNECT_P_ADR_RESET = 0x0;
        // Definitions for PMU_rev0::PMU_CFG
        constexpr  XDB::REG_ADDR_TYPE PMU_CFG = 0x314;
        XDB__REG_STRING_TYPE  PMU_CFG_RESOURCES = "0-127";
        constexpr   int  PMU_CFG_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PMU_CFG_MVMI_WE = 0x8;
        constexpr   int PMU_CFG_MVMI_WE_OFFSET = 3;
        constexpr   int PMU_CFG_MVMI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PMU_CFG_MVMI = 0x4;
        constexpr   int PMU_CFG_MVMI_OFFSET = 2;
        constexpr   int PMU_CFG_MVMI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PMU_CFG_FVFI_WE = 0x2;
        constexpr   int PMU_CFG_FVFI_WE_OFFSET = 1;
        constexpr   int PMU_CFG_FVFI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PMU_CFG_FVFI = 0x1;
        constexpr   int PMU_CFG_FVFI_OFFSET = 0;
        constexpr   int PMU_CFG_FVFI_RESET = 0x0;
        // Definitions for PMU_rev0::PMU_FV_REF
        constexpr  XDB::REG_ADDR_TYPE PMU_FV_REF = 0x318;
        XDB__REG_STRING_TYPE  PMU_FV_REF_RESOURCES = "0-127";
        constexpr   int  PMU_FV_REF_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PMU_FV_REF_VAL = 0xffff;
        constexpr   int PMU_FV_REF_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_FV_REF_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE PMU_FV_REF_VAL_RANGE[] = {"FV_6V", 0};
        constexpr   double PMU_FV_REF_VAL_LSB = 183.1e-6;
        // Definitions for PMU_rev0::PMU_FI_REF
        constexpr  XDB::REG_ADDR_TYPE PMU_FI_REF = 0x31c;
        XDB__REG_STRING_TYPE  PMU_FI_REF_RESOURCES = "0-127";
        constexpr   int  PMU_FI_REF_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PMU_FI_REF_VAL = 0xffff;
        constexpr   int PMU_FI_REF_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_FI_REF_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE PMU_FI_REF_VAL_RANGE[] = {"IR0_4.096uA", "IR1_40.96uA", "IR2_409.6uA", "IR3_4.096mA", "IR4_40.96mA", 0};
        constexpr   double PMU_FI_REF_VAL_LSB = 0.125e-9;
        constexpr   double PMU_FI_REF_VAL_LSB_arr[] = {0.125e-9, 1.25e-9, 12.5e-9, 0.125e-6, 1.25e-6};
        // Definitions for PMU_rev0::PMU_VC_REF
        constexpr  XDB::REG_ADDR_TYPE PMU_VC_REF = 0x320;
        XDB__REG_STRING_TYPE  PMU_VC_REF_RESOURCES = "0-127";
        constexpr   int  PMU_VC_REF_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PMU_VC_REF_VCH_WE = 0x80000;
        constexpr   int PMU_VC_REF_VCH_WE_OFFSET = 19;
        constexpr   int PMU_VC_REF_VCH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PMU_VC_REF_VCH = 0x7fc00;
        constexpr   int PMU_VC_REF_VCH_OFFSET = 10;
        XDB__REG_STRING_TYPE PMU_VC_REF_VCH_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE PMU_VC_REF_VCH_RANGE[] = {"VC_4V", 0};
        constexpr   double PMU_VC_REF_VCH_LSB = 15.65e-3;
        constexpr   XDB::REG_MASK_TYPE PMU_VC_REF_VCL_WE = 0x200;
        constexpr   int PMU_VC_REF_VCL_WE_OFFSET = 9;
        constexpr   int PMU_VC_REF_VCL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PMU_VC_REF_VCL = 0x1ff;
        constexpr   int PMU_VC_REF_VCL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_VC_REF_VCL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE PMU_VC_REF_VCL_RANGE[] = {"VC_4V", 0};
        constexpr   double PMU_VC_REF_VCL_LSB = 15.65e-3;
        // Definitions for PMU_rev0::PMU_IC_REF
        constexpr  XDB::REG_ADDR_TYPE PMU_IC_REF = 0x324;
        XDB__REG_STRING_TYPE  PMU_IC_REF_RESOURCES = "0-127";
        constexpr   int  PMU_IC_REF_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PMU_IC_REF_VAL = 0xff;
        constexpr   int PMU_IC_REF_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_IC_REF_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE PMU_IC_REF_VAL_RANGE[] = {"IR0_4.096uA", "IR1_40.96uA", "IR2_409.6uA", "IR3_4.096mA", "IR4_40.96mA", 0};
        constexpr   double PMU_IC_REF_VAL_LSB = 16e-9;
        constexpr   double PMU_IC_REF_VAL_LSB_arr[] = {16e-9, 160e-9, 1.6e-6, 16e-6, 160e-6};
        // Definitions for PMU_rev0::PMU_CAL
        constexpr  XDB::REG_ADDR_TYPE PMU_CAL = 0x328;
        XDB__REG_STRING_TYPE  PMU_CAL_RESOURCES = "0-127";
        constexpr   int  PMU_CAL_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PMU_CAL_CALDAT = 0xffff;
        constexpr   int PMU_CAL_CALDAT_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_CAL_CALDAT_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE PMU_CAL_CALDAT_RANGE[] = {"FV_C0_6V", "FI_IR0_C0_4.096uA", "FI_IR1_C0_40.96uA", "FI_IR2_C0_409.6uA", "FI_IR3_C0_4.096mA", "FI_IR4_C0_40.96mA", "VC_C0_4V", "IC_IR0_C0_4.096uA", "IC_IR1_C0_40.96uA", "IC_IR2_C0_409.6uA", "IC_IR3_C0_4.096mA", "IC_IR4_C0_40.96mA", "C1_2.0", "C2_30.5166u", "C3_931.294p", 0};
        constexpr   double PMU_CAL_CALDAT_LSB = 183.1e-6;
        constexpr   double PMU_CAL_CALDAT_LSB_arr[] = {183.1e-6, 0.125e-9, 1.25e-9, 12.5e-9, 0.125e-6, 1.25e-6, 244.531e-6, 16e-9, 160e-9, 1.6e-6, 16e-6, 160e-6, 30.517578e-6, 2.3283064e-10, 3.5527136e-15};
        // Definitions for PMU_rev0::PMU_CAL_P
        constexpr  XDB::REG_ADDR_TYPE PMU_CAL_P = 0x32c;
        constexpr   XDB::REG_MASK_TYPE PMU_CAL_P_ADR = 0xff;
        constexpr   int PMU_CAL_P_ADR_OFFSET = 0;
        constexpr   int PMU_CAL_P_ADR_RESET = 0x0;
        // Definitions for PMU_rev0::PMU_FV_COR
        constexpr  XDB::REG_ADDR_TYPE PMU_FV_COR = 0x330;
        XDB__REG_STRING_TYPE  PMU_FV_COR_RESOURCES = "0-127";
        constexpr   int  PMU_FV_COR_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PMU_FV_COR_UNF_OVF = 0x80000000;
        constexpr   int PMU_FV_COR_UNF_OVF_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE PMU_FV_COR_VAL = 0xffff;
        constexpr   int PMU_FV_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_FV_COR_VAL_MODE = "Straight";
        constexpr   double PMU_FV_COR_VAL_LSB = 150e-6;
        // Definitions for PMU_rev0::PMU_FI_COR
        constexpr  XDB::REG_ADDR_TYPE PMU_FI_COR = 0x334;
        XDB__REG_STRING_TYPE  PMU_FI_COR_RESOURCES = "0-127";
        constexpr   int  PMU_FI_COR_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PMU_FI_COR_UNF_OVF = 0x80000000;
        constexpr   int PMU_FI_COR_UNF_OVF_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE PMU_FI_COR_VAL = 0xffff;
        constexpr   int PMU_FI_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_FI_COR_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE PMU_FI_COR_VAL_RANGE[] = {"IR0_4.096uA", "IR1_40.96uA", "IR2_409.6uA", "IR3_4.096mA", "IR4_40.96mA", 0};
        constexpr   double PMU_FI_COR_VAL_LSB = 0.240e-9;
        constexpr   double PMU_FI_COR_VAL_LSB_arr[] = {0.240e-9, 2.4e-9, 24.0e-9, 0.240e-6, 2.405e-6};
        // Definitions for PMU_rev0::PMU_VC_COR
        constexpr  XDB::REG_ADDR_TYPE PMU_VC_COR = 0x338;
        XDB__REG_STRING_TYPE  PMU_VC_COR_RESOURCES = "0-127";
        constexpr   int  PMU_VC_COR_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PMU_VC_COR_UNF_OVF = 0x80000000;
        constexpr   int PMU_VC_COR_UNF_OVF_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE PMU_VC_COR_VAL = 0xffff;
        constexpr   int PMU_VC_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_VC_COR_VAL_MODE = "Straight";
        constexpr   double PMU_VC_COR_VAL_LSB = 150e-6;
        // Definitions for PMU_rev0::PMU_IC_COR
        constexpr  XDB::REG_ADDR_TYPE PMU_IC_COR = 0x33c;
        XDB__REG_STRING_TYPE  PMU_IC_COR_RESOURCES = "0-127";
        constexpr   int  PMU_IC_COR_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PMU_IC_COR_UNF_OVF = 0x80000000;
        constexpr   int PMU_IC_COR_UNF_OVF_OFFSET = 31;
        constexpr   int PMU_IC_COR_UNF_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PMU_IC_COR_VAL = 0xff;
        constexpr   int PMU_IC_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_IC_COR_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE PMU_IC_COR_VAL_RANGE[] = {"IR0_4.096uA", "IR1_40.96uA", "IR2_409.6uA", "IR3_4.096mA", "IR4_40.96mA", 0};
        constexpr   double PMU_IC_COR_VAL_LSB = 16e-9;
        constexpr   double PMU_IC_COR_VAL_LSB_arr[] = {16e-9, 160e-9, 1.6e-6, 16e-6, 160e-6};
        // Definitions for PMU_rev0::DUT_CONNECT_STIME
        constexpr  XDB::REG_ADDR_TYPE DUT_CONNECT_STIME = 0x340;
        constexpr   XDB::REG_MASK_TYPE DUT_CONNECT_STIME_VAL = 0xfffff;
        constexpr   int DUT_CONNECT_STIME_VAL_OFFSET = 0;
        constexpr   int DUT_CONNECT_STIME_VAL_RESET = 0x4b;
        constexpr   double DUT_CONNECT_STIME_VAL_LSB = 1e-6;
        // Definitions for PMU_rev0::DUT_SAFE_STIME
        constexpr  XDB::REG_ADDR_TYPE DUT_SAFE_STIME = 0x344;
        constexpr   XDB::REG_MASK_TYPE DUT_SAFE_STIME_VAL = 0xfffff;
        constexpr   int DUT_SAFE_STIME_VAL_OFFSET = 0;
        constexpr   int DUT_SAFE_STIME_VAL_RESET = 0x1;
        constexpr   double DUT_SAFE_STIME_VAL_LSB = 1e-6;
        // Definitions for PMU_rev0::DAC_F0_OVERLAP
        constexpr  XDB::REG_ADDR_TYPE DAC_F0_OVERLAP = 0x348;
        XDB__REG_STRING_TYPE  DAC_F0_OVERLAP_RESOURCES = "0-127";
        constexpr   int  DAC_F0_OVERLAP_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE DAC_F0_OVERLAP_VAL = 0xff;
        constexpr   int DAC_F0_OVERLAP_VAL_OFFSET = 0;
        // Definitions for PMU_rev0::DAC_F1_OVERLAP
        constexpr  XDB::REG_ADDR_TYPE DAC_F1_OVERLAP = 0x34c;
        XDB__REG_STRING_TYPE  DAC_F1_OVERLAP_RESOURCES = "0-127";
        constexpr   int  DAC_F1_OVERLAP_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE DAC_F1_OVERLAP_VAL = 0xff;
        constexpr   int DAC_F1_OVERLAP_VAL_OFFSET = 0;
        // Definitions for PMU_rev0::DAC_F2_OVERLAP
        constexpr  XDB::REG_ADDR_TYPE DAC_F2_OVERLAP = 0x350;
        XDB__REG_STRING_TYPE  DAC_F2_OVERLAP_RESOURCES = "0-127";
        constexpr   int  DAC_F2_OVERLAP_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE DAC_F2_OVERLAP_VAL = 0xff;
        constexpr   int DAC_F2_OVERLAP_VAL_OFFSET = 0;
        // Definitions for PMU_rev0::PE_CEN_CHIP_ID
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_CHIP_ID = 0x354;
        constexpr   int  PE_CEN_CHIP_ID_N_RSRC_PER = 12;
        XDB__REG_STRING_TYPE  PE_CEN_CHIP_ID_RESOURCES = "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_CHIP_ID_DIE_REV = 0xff00;
        constexpr   int PE_CEN_CHIP_ID_DIE_REV_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_CHIP_ID_CHIP_ID = 0xff;
        constexpr   int PE_CEN_CHIP_ID_CHIP_ID_OFFSET = 0;
        // Definitions for PMU_rev0::PE_CEN_PWR_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_PWR_CTL = 0x358;
        constexpr   int  PE_CEN_PWR_CTL_N_RSRC_PER = 12;
        XDB__REG_STRING_TYPE  PE_CEN_PWR_CTL_RESOURCES = "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_R_CK_TERM_WE = 0x10000000;
        constexpr   int PE_CEN_PWR_CTL_R_CK_TERM_WE_OFFSET = 28;
        constexpr   int PE_CEN_PWR_CTL_R_CK_TERM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_IO_ON_WE = 0x4000000;
        constexpr   int PE_CEN_PWR_CTL_IO_ON_WE_OFFSET = 26;
        constexpr   int PE_CEN_PWR_CTL_IO_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE = 0x2000000;
        constexpr   int PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE_OFFSET = 25;
        constexpr   int PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_CEN_BIAS_ON_WE = 0x800000;
        constexpr   int PE_CEN_PWR_CTL_CEN_BIAS_ON_WE_OFFSET = 23;
        constexpr   int PE_CEN_PWR_CTL_CEN_BIAS_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE = 0x200000;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE_OFFSET = 21;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE = 0x100000;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE_OFFSET = 20;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_T_CK_TERM_WE = 0x20000;
        constexpr   int PE_CEN_PWR_CTL_T_CK_TERM_WE_OFFSET = 17;
        constexpr   int PE_CEN_PWR_CTL_T_CK_TERM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_AL_PU_WE = 0x10000;
        constexpr   int PE_CEN_PWR_CTL_AL_PU_WE_OFFSET = 16;
        constexpr   int PE_CEN_PWR_CTL_AL_PU_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_R_CK_TERM = 0x1000;
        constexpr   int PE_CEN_PWR_CTL_R_CK_TERM_OFFSET = 12;
        constexpr   int PE_CEN_PWR_CTL_R_CK_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_IO_ON = 0x400;
        constexpr   int PE_CEN_PWR_CTL_IO_ON_OFFSET = 10;
        constexpr   int PE_CEN_PWR_CTL_IO_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_ALT_T_CK_TERM = 0x200;
        constexpr   int PE_CEN_PWR_CTL_ALT_T_CK_TERM_OFFSET = 9;
        constexpr   int PE_CEN_PWR_CTL_ALT_T_CK_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_CEN_BIAS_ON = 0x80;
        constexpr   int PE_CEN_PWR_CTL_CEN_BIAS_ON_OFFSET = 7;
        constexpr   int PE_CEN_PWR_CTL_CEN_BIAS_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_PLL_T_MAX_ON = 0x20;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MAX_ON_OFFSET = 5;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MAX_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_PLL_T_MIN_ON = 0x10;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MIN_ON_OFFSET = 4;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MIN_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_T_CK_TERM = 0x2;
        constexpr   int PE_CEN_PWR_CTL_T_CK_TERM_OFFSET = 1;
        constexpr   int PE_CEN_PWR_CTL_T_CK_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_AL_PU = 0x1;
        constexpr   int PE_CEN_PWR_CTL_AL_PU_OFFSET = 0;
        constexpr   int PE_CEN_PWR_CTL_AL_PU_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CEN_MON_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_MON_CTL = 0x35c;
        constexpr   int  PE_CEN_MON_CTL_N_RSRC_PER = 12;
        XDB__REG_STRING_TYPE  PE_CEN_MON_CTL_RESOURCES = "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_BP_WE = 0x80000000;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_BP_WE_OFFSET = 31;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_BP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_ON_WE = 0x40000000;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_ON_WE_OFFSET = 30;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_CON_INT_EF_EF_WE = 0x20000000;
        constexpr   int PE_CEN_MON_CTL_CON_INT_EF_EF_WE_OFFSET = 29;
        constexpr   int PE_CEN_MON_CTL_CON_INT_EF_EF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_SEL_AUX_MON_WE = 0x2000000;
        constexpr   int PE_CEN_MON_CTL_SEL_AUX_MON_WE_OFFSET = 25;
        constexpr   int PE_CEN_MON_CTL_SEL_AUX_MON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_OE_WE = 0x1000000;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_OE_WE_OFFSET = 24;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_OE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_BP_WE = 0x800000;
        constexpr   int PE_CEN_MON_CTL_MON_BP_WE_OFFSET = 23;
        constexpr   int PE_CEN_MON_CTL_MON_BP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_ON_WE = 0x400000;
        constexpr   int PE_CEN_MON_CTL_MON_ON_WE_OFFSET = 22;
        constexpr   int PE_CEN_MON_CTL_MON_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_CON_INT_ES_ES_WE = 0x200000;
        constexpr   int PE_CEN_MON_CTL_CON_INT_ES_ES_WE_OFFSET = 21;
        constexpr   int PE_CEN_MON_CTL_CON_INT_ES_ES_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_SEL_MON_WE = 0x20000;
        constexpr   int PE_CEN_MON_CTL_SEL_MON_WE_OFFSET = 17;
        constexpr   int PE_CEN_MON_CTL_SEL_MON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_OE_WE = 0x10000;
        constexpr   int PE_CEN_MON_CTL_MON_OE_WE_OFFSET = 16;
        constexpr   int PE_CEN_MON_CTL_MON_OE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_BP = 0x8000;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_BP_OFFSET = 15;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_BP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_ON = 0x4000;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_ON_OFFSET = 14;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_CON_INT_EF_EF = 0x2000;
        constexpr   int PE_CEN_MON_CTL_CON_INT_EF_EF_OFFSET = 13;
        constexpr   int PE_CEN_MON_CTL_CON_INT_EF_EF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_SEL_AUX_MON = 0x1e00;
        constexpr   int PE_CEN_MON_CTL_SEL_AUX_MON_OFFSET = 9;
        constexpr   int PE_CEN_MON_CTL_SEL_AUX_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_OE = 0x100;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_OE_OFFSET = 8;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_BP = 0x80;
        constexpr   int PE_CEN_MON_CTL_MON_BP_OFFSET = 7;
        constexpr   int PE_CEN_MON_CTL_MON_BP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_ON = 0x40;
        constexpr   int PE_CEN_MON_CTL_MON_ON_OFFSET = 6;
        constexpr   int PE_CEN_MON_CTL_MON_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_CON_INT_ES_ES = 0x20;
        constexpr   int PE_CEN_MON_CTL_CON_INT_ES_ES_OFFSET = 5;
        constexpr   int PE_CEN_MON_CTL_CON_INT_ES_ES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_SEL_MON = 0x1e;
        constexpr   int PE_CEN_MON_CTL_SEL_MON_OFFSET = 1;
        constexpr   int PE_CEN_MON_CTL_SEL_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_OE = 0x1;
        constexpr   int PE_CEN_MON_CTL_MON_OE_OFFSET = 0;
        constexpr   int PE_CEN_MON_CTL_MON_OE_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CEN_PWR_DN1
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_PWR_DN1 = 0x360;
        constexpr   int  PE_CEN_PWR_DN1_N_RSRC_PER = 12;
        XDB__REG_STRING_TYPE  PE_CEN_PWR_DN1_RESOURCES = "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED4_WE = 0x40000000;
        constexpr   int PE_CEN_PWR_DN1_UNUSED4_WE_OFFSET = 30;
        constexpr   int PE_CEN_PWR_DN1_UNUSED4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_SEL_OT_TH_WE = 0x8000000;
        constexpr   int PE_CEN_PWR_DN1_SEL_OT_TH_WE_OFFSET = 27;
        constexpr   int PE_CEN_PWR_DN1_SEL_OT_TH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED3_WE = 0x1000000;
        constexpr   int PE_CEN_PWR_DN1_UNUSED3_WE_OFFSET = 24;
        constexpr   int PE_CEN_PWR_DN1_UNUSED3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_SP_CEN_RST_WE = 0x400000;
        constexpr   int PE_CEN_PWR_DN1_SP_CEN_RST_WE_OFFSET = 22;
        constexpr   int PE_CEN_PWR_DN1_SP_CEN_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_CEN_TJ_ON_WE = 0x200000;
        constexpr   int PE_CEN_PWR_DN1_CEN_TJ_ON_WE_OFFSET = 21;
        constexpr   int PE_CEN_PWR_DN1_CEN_TJ_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED2_WE = 0x40000;
        constexpr   int PE_CEN_PWR_DN1_UNUSED2_WE_OFFSET = 18;
        constexpr   int PE_CEN_PWR_DN1_UNUSED2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_V_REF_ON_WE = 0x20000;
        constexpr   int PE_CEN_PWR_DN1_V_REF_ON_WE_OFFSET = 17;
        constexpr   int PE_CEN_PWR_DN1_V_REF_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED1_WE = 0x10000;
        constexpr   int PE_CEN_PWR_DN1_UNUSED1_WE_OFFSET = 16;
        constexpr   int PE_CEN_PWR_DN1_UNUSED1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED4 = 0xc000;
        constexpr   int PE_CEN_PWR_DN1_UNUSED4_OFFSET = 14;
        constexpr   int PE_CEN_PWR_DN1_UNUSED4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_SEL_OT_TH = 0x3800;
        constexpr   int PE_CEN_PWR_DN1_SEL_OT_TH_OFFSET = 11;
        constexpr   int PE_CEN_PWR_DN1_SEL_OT_TH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED3 = 0x300;
        constexpr   int PE_CEN_PWR_DN1_UNUSED3_OFFSET = 8;
        constexpr   int PE_CEN_PWR_DN1_UNUSED3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_SP_CEN_RST = 0x40;
        constexpr   int PE_CEN_PWR_DN1_SP_CEN_RST_OFFSET = 6;
        constexpr   int PE_CEN_PWR_DN1_SP_CEN_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_CEN_TJ_ON = 0x20;
        constexpr   int PE_CEN_PWR_DN1_CEN_TJ_ON_OFFSET = 5;
        constexpr   int PE_CEN_PWR_DN1_CEN_TJ_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED2 = 0xc;
        constexpr   int PE_CEN_PWR_DN1_UNUSED2_OFFSET = 2;
        constexpr   int PE_CEN_PWR_DN1_UNUSED2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_V_REF_ON = 0x2;
        constexpr   int PE_CEN_PWR_DN1_V_REF_ON_OFFSET = 1;
        constexpr   int PE_CEN_PWR_DN1_V_REF_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED1 = 0x1;
        constexpr   int PE_CEN_PWR_DN1_UNUSED1_OFFSET = 0;
        constexpr   int PE_CEN_PWR_DN1_UNUSED1_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_FLG_STAT
        constexpr  XDB::REG_ADDR_TYPE PE_CH_FLG_STAT = 0x364;
        XDB__REG_STRING_TYPE  PE_CH_FLG_STAT_RESOURCES = "0-127";
        constexpr   int  PE_CH_FLG_STAT_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_L_OT = 0x2000;
        constexpr   int PE_CH_FLG_STAT_L_OT_OFFSET = 13;
        constexpr   int PE_CH_FLG_STAT_L_OT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_RT_OT = 0x1000;
        constexpr   int PE_CH_FLG_STAT_RT_OT_OFFSET = 12;
        constexpr   int PE_CH_FLG_STAT_RT_OT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_RAW_DIFF_C = 0x400;
        constexpr   int PE_CH_FLG_STAT_RAW_DIFF_C_OFFSET = 10;
        constexpr   int PE_CH_FLG_STAT_RAW_DIFF_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_RAW_CA = 0x100;
        constexpr   int PE_CH_FLG_STAT_RAW_CA_OFFSET = 8;
        constexpr   int PE_CH_FLG_STAT_RAW_CA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_L_ICL_SRC = 0x8;
        constexpr   int PE_CH_FLG_STAT_L_ICL_SRC_OFFSET = 3;
        constexpr   int PE_CH_FLG_STAT_L_ICL_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_L_ICL_SK = 0x4;
        constexpr   int PE_CH_FLG_STAT_L_ICL_SK_OFFSET = 2;
        constexpr   int PE_CH_FLG_STAT_L_ICL_SK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_RT_ICL_SRC = 0x2;
        constexpr   int PE_CH_FLG_STAT_RT_ICL_SRC_OFFSET = 1;
        constexpr   int PE_CH_FLG_STAT_RT_ICL_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_RT_ICL_SK = 0x1;
        constexpr   int PE_CH_FLG_STAT_RT_ICL_SK_OFFSET = 0;
        constexpr   int PE_CH_FLG_STAT_RT_ICL_SK_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_ANALOG_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_ANALOG_CTL = 0x368;
        XDB__REG_STRING_TYPE  PE_CH_ANALOG_CTL_RESOURCES = "0-127";
        constexpr   int  PE_CH_ANALOG_CTL_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_IM_WE = 0x8000000;
        constexpr   int PE_CH_ANALOG_CTL_IM_WE_OFFSET = 27;
        constexpr   int PE_CH_ANALOG_CTL_IM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_S_GND_WE = 0x4000000;
        constexpr   int PE_CH_ANALOG_CTL_SEL_S_GND_WE_OFFSET = 26;
        constexpr   int PE_CH_ANALOG_CTL_SEL_S_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_F_GND_WE = 0x2000000;
        constexpr   int PE_CH_ANALOG_CTL_SEL_F_GND_WE_OFFSET = 25;
        constexpr   int PE_CH_ANALOG_CTL_SEL_F_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_R_OUT_ADJ_WE = 0x80000;
        constexpr   int PE_CH_ANALOG_CTL_R_OUT_ADJ_WE_OFFSET = 19;
        constexpr   int PE_CH_ANALOG_CTL_R_OUT_ADJ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_MI_0_4_WE = 0x10000;
        constexpr   int PE_CH_ANALOG_CTL_SEL_MI_0_4_WE_OFFSET = 16;
        constexpr   int PE_CH_ANALOG_CTL_SEL_MI_0_4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_IM = 0xf800;
        constexpr   int PE_CH_ANALOG_CTL_IM_OFFSET = 11;
        constexpr   int PE_CH_ANALOG_CTL_IM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_S_GND = 0x400;
        constexpr   int PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET = 10;
        constexpr   int PE_CH_ANALOG_CTL_SEL_S_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_F_GND = 0x200;
        constexpr   int PE_CH_ANALOG_CTL_SEL_F_GND_OFFSET = 9;
        constexpr   int PE_CH_ANALOG_CTL_SEL_F_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_R_OUT_ADJ = 0xf8;
        constexpr   int PE_CH_ANALOG_CTL_R_OUT_ADJ_OFFSET = 3;
        constexpr   int PE_CH_ANALOG_CTL_R_OUT_ADJ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_MI_0_4 = 0x7;
        constexpr   int PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET = 0;
        constexpr   int PE_CH_ANALOG_CTL_SEL_MI_0_4_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_PMU_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_PMU_CTL = 0x36c;
        XDB__REG_STRING_TYPE  PE_CH_PMU_CTL_RESOURCES = "0-127";
        constexpr   int  PE_CH_PMU_CTL_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_PMU_FV_WE = 0x20000000;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FV_WE_OFFSET = 29;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_C_INT_0_WE = 0x10000000;
        constexpr   int PE_CH_PMU_CTL_CON_C_INT_0_WE_OFFSET = 28;
        constexpr   int PE_CH_PMU_CTL_CON_C_INT_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_PMU_GM_WE = 0x4000000;
        constexpr   int PE_CH_PMU_CTL_PMU_GM_WE_OFFSET = 26;
        constexpr   int PE_CH_PMU_CTL_PMU_GM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_PMU_AV_WE = 0x1000000;
        constexpr   int PE_CH_PMU_CTL_PMU_AV_WE_OFFSET = 24;
        constexpr   int PE_CH_PMU_CTL_PMU_AV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_ICL_SINK_WE = 0x400000;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SINK_WE_OFFSET = 22;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SINK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_ICL_SRC_WE = 0x100000;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SRC_WE_OFFSET = 20;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_PMU_FS_WE = 0x80000;
        constexpr   int PE_CH_PMU_CTL_CON_PMU_FS_WE_OFFSET = 19;
        constexpr   int PE_CH_PMU_CTL_CON_PMU_FS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_FS_S_WE = 0x40000;
        constexpr   int PE_CH_PMU_CTL_CON_FS_S_WE_OFFSET = 18;
        constexpr   int PE_CH_PMU_CTL_CON_FS_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_PMU_FB_WE = 0x10000;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FB_WE_OFFSET = 16;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_PMU_FV = 0xe000;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET = 13;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_C_INT_0 = 0x1000;
        constexpr   int PE_CH_PMU_CTL_CON_C_INT_0_OFFSET = 12;
        constexpr   int PE_CH_PMU_CTL_CON_C_INT_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_PMU_GM = 0xc00;
        constexpr   int PE_CH_PMU_CTL_PMU_GM_OFFSET = 10;
        constexpr   int PE_CH_PMU_CTL_PMU_GM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_PMU_AV = 0x300;
        constexpr   int PE_CH_PMU_CTL_PMU_AV_OFFSET = 8;
        constexpr   int PE_CH_PMU_CTL_PMU_AV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_ICL_SINK = 0xc0;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SINK_OFFSET = 6;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SINK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_ICL_SRC = 0x30;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SRC_OFFSET = 4;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_PMU_FS = 0x8;
        constexpr   int PE_CH_PMU_CTL_CON_PMU_FS_OFFSET = 3;
        constexpr   int PE_CH_PMU_CTL_CON_PMU_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_FS_S = 0x4;
        constexpr   int PE_CH_PMU_CTL_CON_FS_S_OFFSET = 2;
        constexpr   int PE_CH_PMU_CTL_CON_FS_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_PMU_FB = 0x3;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET = 0;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FB_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_LVL_SEL_PMU_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_LVL_SEL_PMU_CTL = 0x370;
        XDB__REG_STRING_TYPE  PE_CH_LVL_SEL_PMU_CTL_RESOURCES = "0-127";
        constexpr   int  PE_CH_LVL_SEL_PMU_CTL_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_WE = 0x4000000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_WE_OFFSET = 26;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE = 0x2000000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE_OFFSET = 25;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE = 0x1000000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE_OFFSET = 24;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_WE = 0x800000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_WE_OFFSET = 23;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE = 0x100000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE_OFFSET = 20;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE = 0x10000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE_OFFSET = 16;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1 = 0x400;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_OFFSET = 10;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP = 0x200;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_OFFSET = 9;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL = 0x100;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_OFFSET = 8;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT = 0x80;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_OFFSET = 7;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_VTT = 0x30;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_OFFSET = 4;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_CVA = 0x3;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_OFFSET = 0;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_EN_PATH_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_EN_PATH_CTL = 0x374;
        XDB__REG_STRING_TYPE  PE_CH_EN_PATH_CTL_RESOURCES = "0-127";
        constexpr   int  PE_CH_EN_PATH_CTL_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE = 0x8000000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE_OFFSET = 27;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_FD_EN_WE = 0x4000000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FD_EN_WE_OFFSET = 26;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FD_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE = 0x800000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE_OFFSET = 23;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE = 0x400000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE_OFFSET = 22;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_RT_CA_WE = 0x80000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_RT_CA_WE_OFFSET = 19;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_RT_CA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE = 0x40000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE_OFFSET = 18;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE = 0x20000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE_OFFSET = 17;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SP_EN_WE = 0x10000;
        constexpr   int PE_CH_EN_PATH_CTL_SP_EN_WE_OFFSET = 16;
        constexpr   int PE_CH_EN_PATH_CTL_SP_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_FEA_EN = 0x800;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FEA_EN_OFFSET = 11;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FEA_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_FD_EN = 0x400;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FD_EN_OFFSET = 10;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_SYNC_EN = 0x80;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_SYNC_EN_OFFSET = 7;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_SYNC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_ASYNC_EN = 0x40;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET = 6;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_RT_CA = 0x8;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_RT_CA_OFFSET = 3;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_RT_CA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_PAT_EN = 0x4;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET = 2;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_PAT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_DIAG_EN = 0x2;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_DIAG_EN_OFFSET = 1;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_DIAG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SP_EN = 0x1;
        constexpr   int PE_CH_EN_PATH_CTL_SP_EN_OFFSET = 0;
        constexpr   int PE_CH_EN_PATH_CTL_SP_EN_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_DA_PATH_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_DA_PATH_CTL = 0x378;
        XDB__REG_STRING_TYPE  PE_CH_DA_PATH_CTL_RESOURCES = "0-127";
        constexpr   int  PE_CH_DA_PATH_CTL_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_1_2_POL_WE = 0x80000000;
        constexpr   int PE_CH_DA_PATH_CTL_1_2_POL_WE_OFFSET = 31;
        constexpr   int PE_CH_DA_PATH_CTL_1_2_POL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HIZ_MD_WE = 0x40000000;
        constexpr   int PE_CH_DA_PATH_CTL_HIZ_MD_WE_OFFSET = 30;
        constexpr   int PE_CH_DA_PATH_CTL_HIZ_MD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HOLD_DATA_WE = 0x20000000;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_DATA_WE_OFFSET = 29;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HOLD_EN_WE = 0x10000000;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_EN_WE_OFFSET = 28;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE = 0x8000000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE_OFFSET = 27;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_FD_DA_WE = 0x4000000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FD_DA_WE_OFFSET = 26;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FD_DA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE = 0x1000000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE_OFFSET = 24;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE = 0x800000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE_OFFSET = 23;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE = 0x400000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE_OFFSET = 22;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE = 0x100000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE_OFFSET = 20;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_T_CK_WE = 0x80000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_T_CK_WE_OFFSET = 19;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_T_CK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE = 0x40000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE_OFFSET = 18;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE = 0x20000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE_OFFSET = 17;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SP_D_WE = 0x10000;
        constexpr   int PE_CH_DA_PATH_CTL_SP_D_WE_OFFSET = 16;
        constexpr   int PE_CH_DA_PATH_CTL_SP_D_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_1_2_POL = 0x8000;
        constexpr   int PE_CH_DA_PATH_CTL_1_2_POL_OFFSET = 15;
        constexpr   int PE_CH_DA_PATH_CTL_1_2_POL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HIZ_MD = 0x4000;
        constexpr   int PE_CH_DA_PATH_CTL_HIZ_MD_OFFSET = 14;
        constexpr   int PE_CH_DA_PATH_CTL_HIZ_MD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HOLD_DATA = 0x2000;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_DATA_OFFSET = 13;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HOLD_EN = 0x1000;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_EN_OFFSET = 12;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_FEA_DA = 0x800;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FEA_DA_OFFSET = 11;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FEA_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_FD_DA = 0x400;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FD_DA_OFFSET = 10;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FD_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC = 0x300;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET = 8;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PAT_FB = 0x80;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_FB_OFFSET = 7;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_FB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PE_BP_FB = 0x40;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_OFFSET = 6;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_ASYNC_DA = 0x30;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_OFFSET = 4;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_T_CK = 0x8;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_T_CK_OFFSET = 3;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_T_CK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PAT_DA = 0x4;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_DA_OFFSET = 2;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_DIAG_D = 0x2;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_DIAG_D_OFFSET = 1;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_DIAG_D_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SP_D = 0x1;
        constexpr   int PE_CH_DA_PATH_CTL_SP_D_OFFSET = 0;
        constexpr   int PE_CH_DA_PATH_CTL_SP_D_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_RAF_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_RAF_CTL = 0x37c;
        XDB__REG_STRING_TYPE  PE_CH_RAF_CTL_RESOURCES = "0-127";
        constexpr   int  PE_CH_RAF_CTL_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_OT_WE = 0x20000000;
        constexpr   int PE_CH_RAF_CTL_SP_OT_WE_OFFSET = 29;
        constexpr   int PE_CH_RAF_CTL_SP_OT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SEL_OT_WE = 0x10000000;
        constexpr   int PE_CH_RAF_CTL_SEL_OT_WE_OFFSET = 28;
        constexpr   int PE_CH_RAF_CTL_SEL_OT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_OT_EN_WE = 0x8000000;
        constexpr   int PE_CH_RAF_CTL_OT_EN_WE_OFFSET = 27;
        constexpr   int PE_CH_RAF_CTL_OT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SEL_ICL_WE = 0x1000000;
        constexpr   int PE_CH_RAF_CTL_SEL_ICL_WE_OFFSET = 24;
        constexpr   int PE_CH_RAF_CTL_SEL_ICL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_ICL_FLG_EN_WE = 0x800000;
        constexpr   int PE_CH_RAF_CTL_ICL_FLG_EN_WE_OFFSET = 23;
        constexpr   int PE_CH_RAF_CTL_ICL_FLG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_EXT_ALM_EN_WE = 0x400000;
        constexpr   int PE_CH_RAF_CTL_EXT_ALM_EN_WE_OFFSET = 22;
        constexpr   int PE_CH_RAF_CTL_EXT_ALM_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_INT_ALM_EN_WE = 0x200000;
        constexpr   int PE_CH_RAF_CTL_INT_ALM_EN_WE_OFFSET = 21;
        constexpr   int PE_CH_RAF_CTL_INT_ALM_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_FLG_WE = 0x100000;
        constexpr   int PE_CH_RAF_CTL_SP_FLG_WE_OFFSET = 20;
        constexpr   int PE_CH_RAF_CTL_SP_FLG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_OT_RST_WE = 0x40000;
        constexpr   int PE_CH_RAF_CTL_OT_RST_WE_OFFSET = 18;
        constexpr   int PE_CH_RAF_CTL_OT_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_ICL_RST_WE = 0x20000;
        constexpr   int PE_CH_RAF_CTL_ICL_RST_WE_OFFSET = 17;
        constexpr   int PE_CH_RAF_CTL_ICL_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_CH_RST_WE = 0x10000;
        constexpr   int PE_CH_RAF_CTL_SP_CH_RST_WE_OFFSET = 16;
        constexpr   int PE_CH_RAF_CTL_SP_CH_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_OT = 0x2000;
        constexpr   int PE_CH_RAF_CTL_SP_OT_OFFSET = 13;
        constexpr   int PE_CH_RAF_CTL_SP_OT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SEL_OT = 0x1000;
        constexpr   int PE_CH_RAF_CTL_SEL_OT_OFFSET = 12;
        constexpr   int PE_CH_RAF_CTL_SEL_OT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_OT_EN = 0x800;
        constexpr   int PE_CH_RAF_CTL_OT_EN_OFFSET = 11;
        constexpr   int PE_CH_RAF_CTL_OT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SEL_ICL = 0x100;
        constexpr   int PE_CH_RAF_CTL_SEL_ICL_OFFSET = 8;
        constexpr   int PE_CH_RAF_CTL_SEL_ICL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_ICL_FLG_EN = 0x80;
        constexpr   int PE_CH_RAF_CTL_ICL_FLG_EN_OFFSET = 7;
        constexpr   int PE_CH_RAF_CTL_ICL_FLG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_EXT_ALM_EN = 0x40;
        constexpr   int PE_CH_RAF_CTL_EXT_ALM_EN_OFFSET = 6;
        constexpr   int PE_CH_RAF_CTL_EXT_ALM_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_INT_ALM_EN = 0x20;
        constexpr   int PE_CH_RAF_CTL_INT_ALM_EN_OFFSET = 5;
        constexpr   int PE_CH_RAF_CTL_INT_ALM_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_FLG = 0x10;
        constexpr   int PE_CH_RAF_CTL_SP_FLG_OFFSET = 4;
        constexpr   int PE_CH_RAF_CTL_SP_FLG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_OT_RST = 0x4;
        constexpr   int PE_CH_RAF_CTL_OT_RST_OFFSET = 2;
        constexpr   int PE_CH_RAF_CTL_OT_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_ICL_RST = 0x2;
        constexpr   int PE_CH_RAF_CTL_ICL_RST_OFFSET = 1;
        constexpr   int PE_CH_RAF_CTL_ICL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_CH_RST = 0x1;
        constexpr   int PE_CH_RAF_CTL_SP_CH_RST_OFFSET = 0;
        constexpr   int PE_CH_RAF_CTL_SP_CH_RST_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_ICLAMP_DPC_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_ICLAMP_DPC_CTL = 0x380;
        XDB__REG_STRING_TYPE  PE_CH_ICLAMP_DPC_CTL_RESOURCES = "0-127";
        constexpr   int  PE_CH_ICLAMP_DPC_CTL_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_WE = 0x80000000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_WE_OFFSET = 31;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_WE = 0x40000000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_WE_OFFSET = 30;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_FL_WE = 0x10000000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_WE_OFFSET = 28;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_RS_WE = 0x1000000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_WE_OFFSET = 24;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_ICLMP_WE = 0x10000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_ICLMP_WE_OFFSET = 16;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_ICLMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN = 0x8000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_OFFSET = 15;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN = 0x4000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_OFFSET = 14;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_FL = 0x3000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_OFFSET = 12;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_RS = 0x300;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_OFFSET = 8;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_ICLMP = 0xff;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_ICLMP_OFFSET = 0;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_ICLMP_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_PWR_DN1
        constexpr  XDB::REG_ADDR_TYPE PE_CH_PWR_DN1 = 0x384;
        XDB__REG_STRING_TYPE  PE_CH_PWR_DN1_RESOURCES = "0-127";
        constexpr   int  PE_CH_PWR_DN1_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_TJ_ON_WE = 0x80000000;
        constexpr   int PE_CH_PWR_DN1_TJ_ON_WE_OFFSET = 31;
        constexpr   int PE_CH_PWR_DN1_TJ_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_MI_ILC_ON_WE = 0x40000000;
        constexpr   int PE_CH_PWR_DN1_MI_ILC_ON_WE_OFFSET = 30;
        constexpr   int PE_CH_PWR_DN1_MI_ILC_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_ILC_ON_WE = 0x20000000;
        constexpr   int PE_CH_PWR_DN1_ILC_ON_WE_OFFSET = 29;
        constexpr   int PE_CH_PWR_DN1_ILC_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_S_GND_ON_WE = 0x10000000;
        constexpr   int PE_CH_PWR_DN1_S_GND_ON_WE_OFFSET = 28;
        constexpr   int PE_CH_PWR_DN1_S_GND_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F_GND_ON_WE = 0x8000000;
        constexpr   int PE_CH_PWR_DN1_F_GND_ON_WE_OFFSET = 27;
        constexpr   int PE_CH_PWR_DN1_F_GND_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F2_LVL_ON_WE = 0x4000000;
        constexpr   int PE_CH_PWR_DN1_F2_LVL_ON_WE_OFFSET = 26;
        constexpr   int PE_CH_PWR_DN1_F2_LVL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_CLMP_LVL_ON_WE = 0x2000000;
        constexpr   int PE_CH_PWR_DN1_CLMP_LVL_ON_WE_OFFSET = 25;
        constexpr   int PE_CH_PWR_DN1_CLMP_LVL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_VTT_LVL_ON_WE = 0x1000000;
        constexpr   int PE_CH_PWR_DN1_VTT_LVL_ON_WE_OFFSET = 24;
        constexpr   int PE_CH_PWR_DN1_VTT_LVL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F1_LVL_ON_WE = 0x800000;
        constexpr   int PE_CH_PWR_DN1_F1_LVL_ON_WE_OFFSET = 23;
        constexpr   int PE_CH_PWR_DN1_F1_LVL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F0_LVL_ON_WE = 0x400000;
        constexpr   int PE_CH_PWR_DN1_F0_LVL_ON_WE_OFFSET = 22;
        constexpr   int PE_CH_PWR_DN1_F0_LVL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_MI_FI_ICI_ON_WE = 0x200000;
        constexpr   int PE_CH_PWR_DN1_MI_FI_ICI_ON_WE_OFFSET = 21;
        constexpr   int PE_CH_PWR_DN1_MI_FI_ICI_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_ICL_ON_WE = 0x100000;
        constexpr   int PE_CH_PWR_DN1_ICL_ON_WE_OFFSET = 20;
        constexpr   int PE_CH_PWR_DN1_ICL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_PMU_ON_WE = 0x80000;
        constexpr   int PE_CH_PWR_DN1_PMU_ON_WE_OFFSET = 19;
        constexpr   int PE_CH_PWR_DN1_PMU_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_DRV_ON_WE = 0x40000;
        constexpr   int PE_CH_PWR_DN1_DRV_ON_WE_OFFSET = 18;
        constexpr   int PE_CH_PWR_DN1_DRV_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_CH_BIAS_ON_WE = 0x20000;
        constexpr   int PE_CH_PWR_DN1_CH_BIAS_ON_WE_OFFSET = 17;
        constexpr   int PE_CH_PWR_DN1_CH_BIAS_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_DAC_CEN_ON_WE = 0x10000;
        constexpr   int PE_CH_PWR_DN1_DAC_CEN_ON_WE_OFFSET = 16;
        constexpr   int PE_CH_PWR_DN1_DAC_CEN_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_TJ_ON = 0x8000;
        constexpr   int PE_CH_PWR_DN1_TJ_ON_OFFSET = 15;
        constexpr   int PE_CH_PWR_DN1_TJ_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_MI_ILC_ON = 0x4000;
        constexpr   int PE_CH_PWR_DN1_MI_ILC_ON_OFFSET = 14;
        constexpr   int PE_CH_PWR_DN1_MI_ILC_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_ILC_ON = 0x2000;
        constexpr   int PE_CH_PWR_DN1_ILC_ON_OFFSET = 13;
        constexpr   int PE_CH_PWR_DN1_ILC_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_S_GND_ON = 0x1000;
        constexpr   int PE_CH_PWR_DN1_S_GND_ON_OFFSET = 12;
        constexpr   int PE_CH_PWR_DN1_S_GND_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F_GND_ON = 0x800;
        constexpr   int PE_CH_PWR_DN1_F_GND_ON_OFFSET = 11;
        constexpr   int PE_CH_PWR_DN1_F_GND_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F2_LVL_ON = 0x400;
        constexpr   int PE_CH_PWR_DN1_F2_LVL_ON_OFFSET = 10;
        constexpr   int PE_CH_PWR_DN1_F2_LVL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_CLMP_LVL_ON = 0x200;
        constexpr   int PE_CH_PWR_DN1_CLMP_LVL_ON_OFFSET = 9;
        constexpr   int PE_CH_PWR_DN1_CLMP_LVL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_VTT_LVL_ON = 0x100;
        constexpr   int PE_CH_PWR_DN1_VTT_LVL_ON_OFFSET = 8;
        constexpr   int PE_CH_PWR_DN1_VTT_LVL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F1_LVL_ON = 0x80;
        constexpr   int PE_CH_PWR_DN1_F1_LVL_ON_OFFSET = 7;
        constexpr   int PE_CH_PWR_DN1_F1_LVL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F0_LVL_ON = 0x40;
        constexpr   int PE_CH_PWR_DN1_F0_LVL_ON_OFFSET = 6;
        constexpr   int PE_CH_PWR_DN1_F0_LVL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_MI_FI_ICI_ON = 0x20;
        constexpr   int PE_CH_PWR_DN1_MI_FI_ICI_ON_OFFSET = 5;
        constexpr   int PE_CH_PWR_DN1_MI_FI_ICI_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_ICL_ON = 0x10;
        constexpr   int PE_CH_PWR_DN1_ICL_ON_OFFSET = 4;
        constexpr   int PE_CH_PWR_DN1_ICL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_PMU_ON = 0x8;
        constexpr   int PE_CH_PWR_DN1_PMU_ON_OFFSET = 3;
        constexpr   int PE_CH_PWR_DN1_PMU_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_DRV_ON = 0x4;
        constexpr   int PE_CH_PWR_DN1_DRV_ON_OFFSET = 2;
        constexpr   int PE_CH_PWR_DN1_DRV_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_CH_BIAS_ON = 0x2;
        constexpr   int PE_CH_PWR_DN1_CH_BIAS_ON_OFFSET = 1;
        constexpr   int PE_CH_PWR_DN1_CH_BIAS_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_DAC_CEN_ON = 0x1;
        constexpr   int PE_CH_PWR_DN1_DAC_CEN_ON_OFFSET = 0;
        constexpr   int PE_CH_PWR_DN1_DAC_CEN_ON_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_PWR_DN2
        constexpr  XDB::REG_ADDR_TYPE PE_CH_PWR_DN2 = 0x388;
        XDB__REG_STRING_TYPE  PE_CH_PWR_DN2_RESOURCES = "0-127";
        constexpr   int  PE_CH_PWR_DN2_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_FD_FEA_SG_WE = 0x40000000;
        constexpr   int PE_CH_PWR_DN2_FD_FEA_SG_WE_OFFSET = 30;
        constexpr   int PE_CH_PWR_DN2_FD_FEA_SG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_EN_FD_FEA_ON_WE = 0x20000000;
        constexpr   int PE_CH_PWR_DN2_EN_FD_FEA_ON_WE_OFFSET = 29;
        constexpr   int PE_CH_PWR_DN2_EN_FD_FEA_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_DA_FD_FEA_ON_WE = 0x10000000;
        constexpr   int PE_CH_PWR_DN2_DA_FD_FEA_ON_WE_OFFSET = 28;
        constexpr   int PE_CH_PWR_DN2_DA_FD_FEA_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_WE = 0x400000;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_WE_OFFSET = 22;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_WE = 0x200000;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_WE_OFFSET = 21;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_BASE_ON_WE = 0x100000;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_BASE_ON_WE_OFFSET = 20;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_BASE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_WE = 0x80000;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_WE_OFFSET = 19;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_WE = 0x40000;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_WE_OFFSET = 18;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_WE = 0x20000;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_WE_OFFSET = 17;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_BASE_ON_WE = 0x10000;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_BASE_ON_WE_OFFSET = 16;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_BASE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_FD_FEA_SG = 0xc000;
        constexpr   int PE_CH_PWR_DN2_FD_FEA_SG_OFFSET = 14;
        constexpr   int PE_CH_PWR_DN2_FD_FEA_SG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_EN_FD_FEA_ON = 0x2000;
        constexpr   int PE_CH_PWR_DN2_EN_FD_FEA_ON_OFFSET = 13;
        constexpr   int PE_CH_PWR_DN2_EN_FD_FEA_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_DA_FD_FEA_ON = 0x1000;
        constexpr   int PE_CH_PWR_DN2_DA_FD_FEA_ON_OFFSET = 12;
        constexpr   int PE_CH_PWR_DN2_DA_FD_FEA_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON = 0x40;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_OFFSET = 6;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON = 0x20;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_OFFSET = 5;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_BASE_ON = 0x10;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_BASE_ON_OFFSET = 4;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_BASE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON = 0x8;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_OFFSET = 3;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON = 0x4;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_OFFSET = 2;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON = 0x2;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_OFFSET = 1;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_BASE_ON = 0x1;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_BASE_ON_OFFSET = 0;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_BASE_ON_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_PWR_DN3
        constexpr  XDB::REG_ADDR_TYPE PE_CH_PWR_DN3 = 0x38c;
        XDB__REG_STRING_TYPE  PE_CH_PWR_DN3_RESOURCES = "0-127";
        constexpr   int  PE_CH_PWR_DN3_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_CA_FD_FEA_ON_WE = 0x10000000;
        constexpr   int PE_CH_PWR_DN3_CA_FD_FEA_ON_WE_OFFSET = 28;
        constexpr   int PE_CH_PWR_DN3_CA_FD_FEA_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_WE = 0x100000;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_WE_OFFSET = 20;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_WE = 0x80000;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_WE_OFFSET = 19;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_DIFF_COMP_ON_WE = 0x40000;
        constexpr   int PE_CH_PWR_DN3_DIFF_COMP_ON_WE_OFFSET = 18;
        constexpr   int PE_CH_PWR_DN3_DIFF_COMP_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_COMP_A_ON_WE = 0x10000;
        constexpr   int PE_CH_PWR_DN3_COMP_A_ON_WE_OFFSET = 16;
        constexpr   int PE_CH_PWR_DN3_COMP_A_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_CA_FD_FEA_ON = 0x1000;
        constexpr   int PE_CH_PWR_DN3_CA_FD_FEA_ON_OFFSET = 12;
        constexpr   int PE_CH_PWR_DN3_CA_FD_FEA_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON = 0x10;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_OFFSET = 4;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_RTIO_COMP_BASE_ON = 0x8;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_OFFSET = 3;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_DIFF_COMP_ON = 0x4;
        constexpr   int PE_CH_PWR_DN3_DIFF_COMP_ON_OFFSET = 2;
        constexpr   int PE_CH_PWR_DN3_DIFF_COMP_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_COMP_A_ON = 0x1;
        constexpr   int PE_CH_PWR_DN3_COMP_A_ON_OFFSET = 0;
        constexpr   int PE_CH_PWR_DN3_COMP_A_ON_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_MON_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_MON_CTL = 0x390;
        XDB__REG_STRING_TYPE  PE_CH_MON_CTL_RESOURCES = "0-127";
        constexpr   int  PE_CH_MON_CTL_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_AUX_MON_N_WE = 0x10000000;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_N_WE_OFFSET = 28;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_N_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_AUX_MON_P_WE = 0x1000000;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_P_WE_OFFSET = 24;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_P_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_MON_N_WE = 0x100000;
        constexpr   int PE_CH_MON_CTL_SEL_MON_N_WE_OFFSET = 20;
        constexpr   int PE_CH_MON_CTL_SEL_MON_N_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_MON_P_WE = 0x10000;
        constexpr   int PE_CH_MON_CTL_SEL_MON_P_WE_OFFSET = 16;
        constexpr   int PE_CH_MON_CTL_SEL_MON_P_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_AUX_MON_N = 0x7000;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET = 12;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_AUX_MON_P = 0x700;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET = 8;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_MON_N = 0x70;
        constexpr   int PE_CH_MON_CTL_SEL_MON_N_OFFSET = 4;
        constexpr   int PE_CH_MON_CTL_SEL_MON_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_MON_P = 0x7;
        constexpr   int PE_CH_MON_CTL_SEL_MON_P_OFFSET = 0;
        constexpr   int PE_CH_MON_CTL_SEL_MON_P_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CH_DIAG
        constexpr  XDB::REG_ADDR_TYPE PE_CH_DIAG = 0x394;
        XDB__REG_STRING_TYPE  PE_CH_DIAG_RESOURCES = "0-127";
        constexpr   int  PE_CH_DIAG_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_CON_PMU_INT_ES_WE = 0x80000000;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_ES_WE_OFFSET = 31;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_ES_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_CON_PMU_INT_EF_WE = 0x40000000;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_EF_WE_OFFSET = 30;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_EF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_I_CL_FILTER_WE = 0x20000000;
        constexpr   int PE_CH_DIAG_I_CL_FILTER_WE_OFFSET = 29;
        constexpr   int PE_CH_DIAG_I_CL_FILTER_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_SEL_AD_WE = 0x10000;
        constexpr   int PE_CH_DIAG_SEL_AD_WE_OFFSET = 16;
        constexpr   int PE_CH_DIAG_SEL_AD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_CON_PMU_INT_ES = 0x8000;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_ES_OFFSET = 15;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_ES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_CON_PMU_INT_EF = 0x4000;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_EF_OFFSET = 14;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_EF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_I_CL_FILTER = 0x2000;
        constexpr   int PE_CH_DIAG_I_CL_FILTER_OFFSET = 13;
        constexpr   int PE_CH_DIAG_I_CL_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_SEL_AD = 0x1f;
        constexpr   int PE_CH_DIAG_SEL_AD_OFFSET = 0;
        constexpr   int PE_CH_DIAG_SEL_AD_RESET = 0x0;
        // Definitions for PMU_rev0::PE_CEN_INT_ALARM
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_INT_ALARM = 0x398;
        constexpr   int  PE_CEN_INT_ALARM_N_RSRC_PER = 12;
        XDB__REG_STRING_TYPE  PE_CEN_INT_ALARM_RESOURCES = "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_INT_ALARM_INT_ALM = 0xfff;
        constexpr   int PE_CEN_INT_ALARM_INT_ALM_OFFSET = 0;
        constexpr   int PE_CEN_INT_ALARM_INT_ALM_RESET = 0x0;
        // Definitions for PMU_rev0::DBG_PE_SPI_CMD
        constexpr  XDB::REG_ADDR_TYPE DBG_PE_SPI_CMD = 0x39c;
        constexpr   int  DBG_PE_SPI_CMD_N_RSRC_PER = 12;
        XDB__REG_STRING_TYPE  DBG_PE_SPI_CMD_RESOURCES = "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120";
        constexpr   XDB::REG_MASK_TYPE DBG_PE_SPI_CMD_RW = 0x100000;
        constexpr   int DBG_PE_SPI_CMD_RW_OFFSET = 20;
        constexpr   int DBG_PE_SPI_CMD_RW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PE_SPI_CMD_ADDR = 0xff000;
        constexpr   int DBG_PE_SPI_CMD_ADDR_OFFSET = 12;
        constexpr   int DBG_PE_SPI_CMD_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_PE_SPI_CMD_CH = 0xfff;
        constexpr   int DBG_PE_SPI_CMD_CH_OFFSET = 0;
        constexpr   int DBG_PE_SPI_CMD_CH_RESET = 0x0;
        // Definitions for PMU_rev0::DBG_PE_SPI_DATA
        constexpr  XDB::REG_ADDR_TYPE DBG_PE_SPI_DATA = 0x3a0;
        constexpr   int  DBG_PE_SPI_DATA_N_RSRC_PER = 12;
        XDB__REG_STRING_TYPE  DBG_PE_SPI_DATA_RESOURCES = "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120";
        constexpr   XDB::REG_MASK_TYPE DBG_PE_SPI_DATA_DATA = 0xffff;
        constexpr   int DBG_PE_SPI_DATA_DATA_OFFSET = 0;
        constexpr   int DBG_PE_SPI_DATA_DATA_RESET = 0x0;
      // End Module PMU
      // Begin Module ADC
        // Definitions for ADC_rev0::ADC_CSR
        constexpr  XDB::REG_ADDR_TYPE ADC_CSR = 0x400;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_DBG_RANGE_WE = 0x80000000;
        constexpr   int ADC_CSR_DBG_RANGE_WE_OFFSET = 31;
        constexpr   int ADC_CSR_DBG_RANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_DBG_RANGE = 0x40000000;
        constexpr   int ADC_CSR_DBG_RANGE_OFFSET = 30;
        constexpr   int ADC_CSR_DBG_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_DBG_OS_WE = 0x20000000;
        constexpr   int ADC_CSR_DBG_OS_WE_OFFSET = 29;
        constexpr   int ADC_CSR_DBG_OS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_DBG_OS = 0x1c000000;
        constexpr   int ADC_CSR_DBG_OS_OFFSET = 26;
        constexpr   int ADC_CSR_DBG_OS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_ABORT = 0x1000;
        constexpr   int ADC_CSR_ABORT_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_GO = 0x800;
        constexpr   int ADC_CSR_GO_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_SMPL_WE = 0x400;
        constexpr   int ADC_CSR_SMPL_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE ADC_CSR_SMPL = 0x3ff;
        constexpr   int ADC_CSR_SMPL_OFFSET = 0;
        constexpr   int ADC_CSR_SMPL_RESET = 0x0;
        // Definitions for ADC_rev0::ADC_ACCUM
        constexpr  XDB::REG_ADDR_TYPE ADC_ACCUM = 0x404;
        XDB__REG_STRING_TYPE  ADC_ACCUM_RESOURCES = "0-127";
        constexpr   int  ADC_ACCUM_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE ADC_ACCUM_UNF_OVF = 0x80000000;
        constexpr   int ADC_ACCUM_UNF_OVF_OFFSET = 31;
        constexpr   int ADC_ACCUM_UNF_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_ACCUM_TRIGGERED = 0x40000000;
        constexpr   int ADC_ACCUM_TRIGGERED_OFFSET = 30;
        constexpr   int ADC_ACCUM_TRIGGERED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_ACCUM_ADC_READ_WE = 0x20000000;
        constexpr   int ADC_ACCUM_ADC_READ_WE_OFFSET = 29;
        constexpr   int ADC_ACCUM_ADC_READ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_ACCUM_ADC_READ = 0x1fffffff;
        constexpr   int ADC_ACCUM_ADC_READ_OFFSET = 0;
        XDB__REG_STRING_TYPE ADC_ACCUM_ADC_READ_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE ADC_ACCUM_ADC_READ_RANGE[] = {"MV_5V", "MI_IR0_4uA", "MI_IR1_40uA", "MI_IR2_400uA", "MI_IR3_4mA", "MI_IR4_25mA", 0};
        constexpr   double ADC_ACCUM_ADC_READ_LSB = 76.294e-6;
        constexpr   double ADC_ACCUM_ADC_READ_LSB_arr[] = {76.294e-6, 95.368e-12, 953.68e-12, 9.5368e-9, 95.368e-9, 953.68e-9};
        // Definitions for ADC_rev0::ADC_CAL
        constexpr  XDB::REG_ADDR_TYPE ADC_CAL = 0x408;
        XDB__REG_STRING_TYPE  ADC_CAL_RESOURCES = "0-127";
        constexpr   int  ADC_CAL_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_CALDAT = 0x3ffff;
        constexpr   int ADC_CAL_CALDAT_OFFSET = 0;
        XDB__REG_STRING_TYPE ADC_CAL_CALDAT_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE ADC_CAL_CALDAT_RANGE[] = {"MV_C0_5V", "IR0_C0_4uA", "IR1_C0_40uA", "IR2_C0_400uA", "IR3_C0_4mA", "IR4_C0_25mA", "C1_2.0", "C2_30.5166u", "C3_931.294p", 0};
        constexpr   double ADC_CAL_CALDAT_LSB = 76.294e-6;
        constexpr   double ADC_CAL_CALDAT_LSB_arr[] = {76.294e-6, 95.368e-12, 953.68e-12, 9.5368e-9, 95.368e-9, 953.68e-9, 7.6293945e-6, 5.8207661e-11, 4.4408921e-16};
        // Definitions for ADC_rev0::ADC_CAL_P
        constexpr  XDB::REG_ADDR_TYPE ADC_CAL_P = 0x40c;
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_P_ADR = 0xff;
        constexpr   int ADC_CAL_P_ADR_OFFSET = 0;
        constexpr   int ADC_CAL_P_ADR_RESET = 0x0;
        // Definitions for ADC_rev0::ADC_MEAS
        constexpr  XDB::REG_ADDR_TYPE ADC_MEAS = 0x410;
        constexpr   int  ADC_MEAS_N_RSRC_PER = 12;
        XDB__REG_STRING_TYPE  ADC_MEAS_RESOURCES = "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120";
        constexpr   XDB::REG_MASK_TYPE ADC_MEAS_DAT = 0x3ffff;
        constexpr   int ADC_MEAS_DAT_OFFSET = 0;
        XDB__REG_STRING_TYPE ADC_MEAS_DAT_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE ADC_MEAS_DAT_RANGE[] = {"MV_5V", "MI_IR0_4uA", "MI_IR1_40uA", "MI_IR2_400uA", "MI_IR3_4mA", "MI_IR4_25mA", 0};
        constexpr   double ADC_MEAS_DAT_LSB = 76.294e-6;
        constexpr   double ADC_MEAS_DAT_LSB_arr[] = {76.294e-6, 762.94e-12, 7.6294e-9, 76.294e-9, 762.94e-9, 7.6294e-6};
        // Definitions for ADC_rev0::ADC_MEAS_P
        constexpr  XDB::REG_ADDR_TYPE ADC_MEAS_P = 0x414;
        constexpr   XDB::REG_MASK_TYPE ADC_MEAS_P_ADR = 0x3ff;
        constexpr   int ADC_MEAS_P_ADR_OFFSET = 0;
        constexpr   int ADC_MEAS_P_ADR_RESET = 0x0;
        // Definitions for ADC_rev0::ADC_MEAS_STIME
        constexpr  XDB::REG_ADDR_TYPE ADC_MEAS_STIME = 0x418;
        constexpr   XDB::REG_MASK_TYPE ADC_MEAS_STIME_DLY = 0xffffff;
        constexpr   int ADC_MEAS_STIME_DLY_OFFSET = 0;
        constexpr   int ADC_MEAS_STIME_DLY_RESET = 0x64;
        constexpr   double ADC_MEAS_STIME_DLY_LSB = 1e-6;
        // Definitions for ADC_rev0::ADC_CAL_MODE
        constexpr  XDB::REG_ADDR_TYPE ADC_CAL_MODE = 0x41c;
        XDB__REG_STRING_TYPE  ADC_CAL_MODE_RESOURCES = "0-127";
        constexpr   int  ADC_CAL_MODE_N_RSRC = 12;
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_MODE_ADC_CAL_INH_WE = 0x8;
        constexpr   int ADC_CAL_MODE_ADC_CAL_INH_WE_OFFSET = 3;
        constexpr   int ADC_CAL_MODE_ADC_CAL_INH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_MODE_ADC_CAL_INH = 0x4;
        constexpr   int ADC_CAL_MODE_ADC_CAL_INH_OFFSET = 2;
        constexpr   int ADC_CAL_MODE_ADC_CAL_INH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_MODE_ADC_CAL_CM_INH_WE = 0x2;
        constexpr   int ADC_CAL_MODE_ADC_CAL_CM_INH_WE_OFFSET = 1;
        constexpr   int ADC_CAL_MODE_ADC_CAL_CM_INH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_MODE_ADC_CAL_CM_INH = 0x1;
        constexpr   int ADC_CAL_MODE_ADC_CAL_CM_INH_OFFSET = 0;
        constexpr   int ADC_CAL_MODE_ADC_CAL_CM_INH_RESET = 0x0;
      // End Module ADC
      // Begin Module DAC
        // Definitions for DAC_rev0::CM_DAC_CSR
        constexpr  XDB::REG_ADDR_TYPE CM_DAC_CSR = 0x500;
        constexpr   XDB::REG_MASK_TYPE CM_DAC_CSR_CM_DAC_CAL_INH_WE = 0x4;
        constexpr   int CM_DAC_CSR_CM_DAC_CAL_INH_WE_OFFSET = 2;
        constexpr   int CM_DAC_CSR_CM_DAC_CAL_INH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_DAC_CSR_CM_DAC_CAL_INH = 0x2;
        constexpr   int CM_DAC_CSR_CM_DAC_CAL_INH_OFFSET = 1;
        constexpr   int CM_DAC_CSR_CM_DAC_CAL_INH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_DAC_CSR_DBUSY = 0x1;
        constexpr   int CM_DAC_CSR_DBUSY_OFFSET = 0;
        constexpr   int CM_DAC_CSR_DBUSY_RESET = 0x0;
        // Definitions for DAC_rev0::CM_DAC_REF
        constexpr  XDB::REG_ADDR_TYPE CM_DAC_REF = 0x504;
        XDB__REG_STRING_TYPE  CM_DAC_REF_RESOURCES = "0-31";
        constexpr   int  CM_DAC_REF_N_RSRC = 16;
        constexpr   int  CM_DAC_REF_N_RSRC_PER = 2;
        constexpr   XDB::REG_MASK_TYPE CM_DAC_REF_VAL = 0xffff;
        constexpr   int CM_DAC_REF_VAL_OFFSET = 0;
        constexpr   int CM_DAC_REF_VAL_RESET = 0x0;
        constexpr   double CM_DAC_REF_VAL_SIGN = 16;
        XDB__REG_STRING_TYPE CM_DAC_REF_VAL_MODE = "2s-comp";
        constexpr   double CM_DAC_REF_VAL_LSB = 38.1475e-6;
        // Definitions for DAC_rev0::CM_DAC_STIME
        constexpr  XDB::REG_ADDR_TYPE CM_DAC_STIME = 0x508;
        constexpr   XDB::REG_MASK_TYPE CM_DAC_STIME_VAL = 0x3ff;
        constexpr   int CM_DAC_STIME_VAL_OFFSET = 0;
        constexpr   int CM_DAC_STIME_VAL_RESET = 0x10;
        XDB__REG_STRING_TYPE CM_DAC_STIME_VAL_MODE = "Straight";
        constexpr   double CM_DAC_STIME_VAL_LSB = 1e-6;
        // Definitions for DAC_rev0::DBG_CM_DAC_WR
        constexpr  XDB::REG_ADDR_TYPE DBG_CM_DAC_WR = 0x50c;
        constexpr   int  DBG_CM_DAC_WR_GLOBAL = 1;
        constexpr   int  DBG_CM_DAC_WR_N_RSRC_PER = 32;
        constexpr   int  DBG_CM_DAC_WR_N_RSRC = 2;
        XDB__REG_STRING_TYPE  DBG_CM_DAC_WR_RESOURCES = "0,16..31";
        constexpr   XDB::REG_MASK_TYPE DBG_CM_DAC_WR_VAL = 0xffffffff;
        constexpr   int DBG_CM_DAC_WR_VAL_OFFSET = 0;
        constexpr   int DBG_CM_DAC_WR_VAL_RESET = 0x0;
        // Definitions for DAC_rev0::DBG_CM_DAC_RD
        constexpr  XDB::REG_ADDR_TYPE DBG_CM_DAC_RD = 0x510;
        constexpr   int  DBG_CM_DAC_RD_GLOBAL = 1;
        constexpr   int  DBG_CM_DAC_RD_N_RSRC_PER = 32;
        constexpr   int  DBG_CM_DAC_RD_N_RSRC = 2;
        XDB__REG_STRING_TYPE  DBG_CM_DAC_RD_RESOURCES = "0,16..31";
        constexpr   XDB::REG_MASK_TYPE DBG_CM_DAC_RD_VAL = 0xffffffff;
        constexpr   int DBG_CM_DAC_RD_VAL_OFFSET = 0;
        constexpr   int DBG_CM_DAC_RD_VAL_RESET = 0x0;
        // Definitions for DAC_rev0::CM_VCAL_OFFSET
        constexpr  XDB::REG_ADDR_TYPE CM_VCAL_OFFSET = 0x514;
        XDB__REG_STRING_TYPE  CM_VCAL_OFFSET_RESOURCES = "0-31";
        constexpr   int  CM_VCAL_OFFSET_N_RSRC = 16;
        constexpr   int  CM_VCAL_OFFSET_N_RSRC_PER = 2;
        constexpr   XDB::REG_MASK_TYPE CM_VCAL_OFFSET_VAL = 0xffff;
        constexpr   int CM_VCAL_OFFSET_VAL_OFFSET = 0;
        constexpr   int CM_VCAL_OFFSET_VAL_RESET = 0xdd71;
        constexpr   double CM_VCAL_OFFSET_VAL_SIGN = 16;
        XDB__REG_STRING_TYPE CM_VCAL_OFFSET_VAL_MODE = "2s-Comp";
        constexpr   double CM_VCAL_OFFSET_VAL_LSB = 76.295e-6;
        // Definitions for DAC_rev0::CM_VCAL_GAIN
        constexpr  XDB::REG_ADDR_TYPE CM_VCAL_GAIN = 0x518;
        XDB__REG_STRING_TYPE  CM_VCAL_GAIN_RESOURCES = "0-31";
        constexpr   int  CM_VCAL_GAIN_N_RSRC = 16;
        constexpr   int  CM_VCAL_GAIN_N_RSRC_PER = 2;
        constexpr   XDB::REG_MASK_TYPE CM_VCAL_GAIN_VAL = 0xffff;
        constexpr   int CM_VCAL_GAIN_VAL_OFFSET = 0;
        constexpr   int CM_VCAL_GAIN_VAL_RESET = 0x8000;
        XDB__REG_STRING_TYPE CM_VCAL_GAIN_VAL_MODE = "Straight Binary";
        constexpr   double CM_VCAL_GAIN_VAL_LSB = 61.04e-6;
        // Definitions for DAC_rev0::CM_DAC_COR
        constexpr  XDB::REG_ADDR_TYPE CM_DAC_COR = 0x51c;
        XDB__REG_STRING_TYPE  CM_DAC_COR_RESOURCES = "0-31";
        constexpr   int  CM_DAC_COR_N_RSRC = 16;
        constexpr   int  CM_DAC_COR_N_RSRC_PER = 2;
        constexpr   XDB::REG_MASK_TYPE CM_DAC_COR_UNF_OVF = 0x80000000;
        constexpr   int CM_DAC_COR_UNF_OVF_OFFSET = 31;
        constexpr   int CM_DAC_COR_UNF_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_DAC_COR_VAL = 0xffff;
        constexpr   int CM_DAC_COR_VAL_OFFSET = 0;
        constexpr   int CM_DAC_COR_VAL_RESET = 0x0;
        constexpr   double CM_DAC_COR_VAL_SIGN = 16;
        XDB__REG_STRING_TYPE CM_DAC_COR_VAL_MODE = "2s-Comp";
        constexpr   double CM_DAC_COR_VAL_LSB = 76.295e-6;
        // Definitions for DAC_rev0::CM_DAC_NOM
        constexpr  XDB::REG_ADDR_TYPE CM_DAC_NOM = 0x520;
        XDB__REG_STRING_TYPE  CM_DAC_NOM_RESOURCES = "0-31";
        constexpr   int  CM_DAC_NOM_N_RSRC = 16;
        constexpr   int  CM_DAC_NOM_N_RSRC_PER = 2;
        constexpr   XDB::REG_MASK_TYPE CM_DAC_NOM_VAL = 0xffff;
        constexpr   int CM_DAC_NOM_VAL_OFFSET = 0;
        constexpr   int CM_DAC_NOM_VAL_RESET = 0x228f;
        constexpr   double CM_DAC_NOM_VAL_SIGN = 16;
        XDB__REG_STRING_TYPE CM_DAC_NOM_VAL_MODE = "2s-Comp";
        constexpr   double CM_DAC_NOM_VAL_LSB = 76.295e-6;
      // End Module DAC
      // Begin Module CAL
        // Definitions for CAL_rev0::CAL_RLY_CTL
        constexpr  XDB::REG_ADDR_TYPE CAL_RLY_CTL = 0x600;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CTL_CAL_0_BUSY = 0x8;
        constexpr   int CAL_RLY_CTL_CAL_0_BUSY_OFFSET = 3;
        constexpr   int CAL_RLY_CTL_CAL_0_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CTL_CAL_0_UPD_INV = 0x4;
        constexpr   int CAL_RLY_CTL_CAL_0_UPD_INV_OFFSET = 2;
        constexpr   int CAL_RLY_CTL_CAL_0_UPD_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CTL_CAL_1_BUSY = 0x2;
        constexpr   int CAL_RLY_CTL_CAL_1_BUSY_OFFSET = 1;
        constexpr   int CAL_RLY_CTL_CAL_1_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CTL_CAL_1_UPD_INV = 0x1;
        constexpr   int CAL_RLY_CTL_CAL_1_UPD_INV_OFFSET = 0;
        constexpr   int CAL_RLY_CTL_CAL_1_UPD_INV_RESET = 0x0;
        // Definitions for CAL_rev0::CAL_RLY_CAL_0
        constexpr  XDB::REG_ADDR_TYPE CAL_RLY_CAL_0 = 0x604;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF1_F_WE = 0x80000000;
        constexpr   int CAL_RLY_CAL_0_EF1_F_WE_OFFSET = 31;
        constexpr   int CAL_RLY_CAL_0_EF1_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF1_F = 0x40000000;
        constexpr   int CAL_RLY_CAL_0_EF1_F_OFFSET = 30;
        constexpr   int CAL_RLY_CAL_0_EF1_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF2_F_WE = 0x20000000;
        constexpr   int CAL_RLY_CAL_0_EF2_F_WE_OFFSET = 29;
        constexpr   int CAL_RLY_CAL_0_EF2_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF2_F = 0x10000000;
        constexpr   int CAL_RLY_CAL_0_EF2_F_OFFSET = 28;
        constexpr   int CAL_RLY_CAL_0_EF2_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF3_F_WE = 0x8000000;
        constexpr   int CAL_RLY_CAL_0_EF3_F_WE_OFFSET = 27;
        constexpr   int CAL_RLY_CAL_0_EF3_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF3_F = 0x4000000;
        constexpr   int CAL_RLY_CAL_0_EF3_F_OFFSET = 26;
        constexpr   int CAL_RLY_CAL_0_EF3_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF4_F_WE = 0x2000000;
        constexpr   int CAL_RLY_CAL_0_EF4_F_WE_OFFSET = 25;
        constexpr   int CAL_RLY_CAL_0_EF4_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF4_F = 0x1000000;
        constexpr   int CAL_RLY_CAL_0_EF4_F_OFFSET = 24;
        constexpr   int CAL_RLY_CAL_0_EF4_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF5_F_WE = 0x800000;
        constexpr   int CAL_RLY_CAL_0_EF5_F_WE_OFFSET = 23;
        constexpr   int CAL_RLY_CAL_0_EF5_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF5_F = 0x400000;
        constexpr   int CAL_RLY_CAL_0_EF5_F_OFFSET = 22;
        constexpr   int CAL_RLY_CAL_0_EF5_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF6_F_WE = 0x200000;
        constexpr   int CAL_RLY_CAL_0_EF6_F_WE_OFFSET = 21;
        constexpr   int CAL_RLY_CAL_0_EF6_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF6_F = 0x100000;
        constexpr   int CAL_RLY_CAL_0_EF6_F_OFFSET = 20;
        constexpr   int CAL_RLY_CAL_0_EF6_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF7_F_WE = 0x80000;
        constexpr   int CAL_RLY_CAL_0_EF7_F_WE_OFFSET = 19;
        constexpr   int CAL_RLY_CAL_0_EF7_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF7_F = 0x40000;
        constexpr   int CAL_RLY_CAL_0_EF7_F_OFFSET = 18;
        constexpr   int CAL_RLY_CAL_0_EF7_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF8_F_WE = 0x20000;
        constexpr   int CAL_RLY_CAL_0_EF8_F_WE_OFFSET = 17;
        constexpr   int CAL_RLY_CAL_0_EF8_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF8_F = 0x10000;
        constexpr   int CAL_RLY_CAL_0_EF8_F_OFFSET = 16;
        constexpr   int CAL_RLY_CAL_0_EF8_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF9_F_WE = 0x8000;
        constexpr   int CAL_RLY_CAL_0_EF9_F_WE_OFFSET = 15;
        constexpr   int CAL_RLY_CAL_0_EF9_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF9_F = 0x4000;
        constexpr   int CAL_RLY_CAL_0_EF9_F_OFFSET = 14;
        constexpr   int CAL_RLY_CAL_0_EF9_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF10_F_WE = 0x2000;
        constexpr   int CAL_RLY_CAL_0_EF10_F_WE_OFFSET = 13;
        constexpr   int CAL_RLY_CAL_0_EF10_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_EF10_F = 0x1000;
        constexpr   int CAL_RLY_CAL_0_EF10_F_OFFSET = 12;
        constexpr   int CAL_RLY_CAL_0_EF10_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_SPARE1_WE = 0x800;
        constexpr   int CAL_RLY_CAL_0_SPARE1_WE_OFFSET = 11;
        constexpr   int CAL_RLY_CAL_0_SPARE1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_SPARE1 = 0x400;
        constexpr   int CAL_RLY_CAL_0_SPARE1_OFFSET = 10;
        constexpr   int CAL_RLY_CAL_0_SPARE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_SPARE2_WE = 0x200;
        constexpr   int CAL_RLY_CAL_0_SPARE2_WE_OFFSET = 9;
        constexpr   int CAL_RLY_CAL_0_SPARE2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_SPARE2 = 0x100;
        constexpr   int CAL_RLY_CAL_0_SPARE2_OFFSET = 8;
        constexpr   int CAL_RLY_CAL_0_SPARE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_R24P9_F_WE = 0x80;
        constexpr   int CAL_RLY_CAL_0_R24P9_F_WE_OFFSET = 7;
        constexpr   int CAL_RLY_CAL_0_R24P9_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_R24P9_F = 0x40;
        constexpr   int CAL_RLY_CAL_0_R24P9_F_OFFSET = 6;
        constexpr   int CAL_RLY_CAL_0_R24P9_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_R100_F_WE = 0x20;
        constexpr   int CAL_RLY_CAL_0_R100_F_WE_OFFSET = 5;
        constexpr   int CAL_RLY_CAL_0_R100_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_R100_F = 0x10;
        constexpr   int CAL_RLY_CAL_0_R100_F_OFFSET = 4;
        constexpr   int CAL_RLY_CAL_0_R100_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_R499_F_WE = 0x8;
        constexpr   int CAL_RLY_CAL_0_R499_F_WE_OFFSET = 3;
        constexpr   int CAL_RLY_CAL_0_R499_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_R499_F = 0x4;
        constexpr   int CAL_RLY_CAL_0_R499_F_OFFSET = 2;
        constexpr   int CAL_RLY_CAL_0_R499_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_R2K37_F_WE = 0x2;
        constexpr   int CAL_RLY_CAL_0_R2K37_F_WE_OFFSET = 1;
        constexpr   int CAL_RLY_CAL_0_R2K37_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_R2K37_F = 0x1;
        constexpr   int CAL_RLY_CAL_0_R2K37_F_OFFSET = 0;
        constexpr   int CAL_RLY_CAL_0_R2K37_F_RESET = 0x0;
        // Definitions for CAL_rev0::CAL_RLY_CAL_1A
        constexpr  XDB::REG_ADDR_TYPE CAL_RLY_CAL_1A = 0x608;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF1_S_WE = 0x80000000;
        constexpr   int CAL_RLY_CAL_1A_EF1_S_WE_OFFSET = 31;
        constexpr   int CAL_RLY_CAL_1A_EF1_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF1_S = 0x40000000;
        constexpr   int CAL_RLY_CAL_1A_EF1_S_OFFSET = 30;
        constexpr   int CAL_RLY_CAL_1A_EF1_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF2_S_WE = 0x20000000;
        constexpr   int CAL_RLY_CAL_1A_EF2_S_WE_OFFSET = 29;
        constexpr   int CAL_RLY_CAL_1A_EF2_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF2_S = 0x10000000;
        constexpr   int CAL_RLY_CAL_1A_EF2_S_OFFSET = 28;
        constexpr   int CAL_RLY_CAL_1A_EF2_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF3_S_WE = 0x8000000;
        constexpr   int CAL_RLY_CAL_1A_EF3_S_WE_OFFSET = 27;
        constexpr   int CAL_RLY_CAL_1A_EF3_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF3_S = 0x4000000;
        constexpr   int CAL_RLY_CAL_1A_EF3_S_OFFSET = 26;
        constexpr   int CAL_RLY_CAL_1A_EF3_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF4_S_WE = 0x2000000;
        constexpr   int CAL_RLY_CAL_1A_EF4_S_WE_OFFSET = 25;
        constexpr   int CAL_RLY_CAL_1A_EF4_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF4_S = 0x1000000;
        constexpr   int CAL_RLY_CAL_1A_EF4_S_OFFSET = 24;
        constexpr   int CAL_RLY_CAL_1A_EF4_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF5_S_WE = 0x800000;
        constexpr   int CAL_RLY_CAL_1A_EF5_S_WE_OFFSET = 23;
        constexpr   int CAL_RLY_CAL_1A_EF5_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF5_S = 0x400000;
        constexpr   int CAL_RLY_CAL_1A_EF5_S_OFFSET = 22;
        constexpr   int CAL_RLY_CAL_1A_EF5_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF6_S_WE = 0x200000;
        constexpr   int CAL_RLY_CAL_1A_EF6_S_WE_OFFSET = 21;
        constexpr   int CAL_RLY_CAL_1A_EF6_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF6_S = 0x100000;
        constexpr   int CAL_RLY_CAL_1A_EF6_S_OFFSET = 20;
        constexpr   int CAL_RLY_CAL_1A_EF6_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF7_S_WE = 0x80000;
        constexpr   int CAL_RLY_CAL_1A_EF7_S_WE_OFFSET = 19;
        constexpr   int CAL_RLY_CAL_1A_EF7_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF7_S = 0x40000;
        constexpr   int CAL_RLY_CAL_1A_EF7_S_OFFSET = 18;
        constexpr   int CAL_RLY_CAL_1A_EF7_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF8_S_WE = 0x20000;
        constexpr   int CAL_RLY_CAL_1A_EF8_S_WE_OFFSET = 17;
        constexpr   int CAL_RLY_CAL_1A_EF8_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF8_S = 0x10000;
        constexpr   int CAL_RLY_CAL_1A_EF8_S_OFFSET = 16;
        constexpr   int CAL_RLY_CAL_1A_EF8_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF9_S_WE = 0x8000;
        constexpr   int CAL_RLY_CAL_1A_EF9_S_WE_OFFSET = 15;
        constexpr   int CAL_RLY_CAL_1A_EF9_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF9_S = 0x4000;
        constexpr   int CAL_RLY_CAL_1A_EF9_S_OFFSET = 14;
        constexpr   int CAL_RLY_CAL_1A_EF9_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF10_S_WE = 0x2000;
        constexpr   int CAL_RLY_CAL_1A_EF10_S_WE_OFFSET = 13;
        constexpr   int CAL_RLY_CAL_1A_EF10_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_EF10_S = 0x1000;
        constexpr   int CAL_RLY_CAL_1A_EF10_S_OFFSET = 12;
        constexpr   int CAL_RLY_CAL_1A_EF10_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_N2V25_RAW_WE = 0x800;
        constexpr   int CAL_RLY_CAL_1A_N2V25_RAW_WE_OFFSET = 11;
        constexpr   int CAL_RLY_CAL_1A_N2V25_RAW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_N2V25_RAW = 0x400;
        constexpr   int CAL_RLY_CAL_1A_N2V25_RAW_OFFSET = 10;
        constexpr   int CAL_RLY_CAL_1A_N2V25_RAW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_BDGS_WE = 0x200;
        constexpr   int CAL_RLY_CAL_1A_BDGS_WE_OFFSET = 9;
        constexpr   int CAL_RLY_CAL_1A_BDGS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_BDGS = 0x100;
        constexpr   int CAL_RLY_CAL_1A_BDGS_OFFSET = 8;
        constexpr   int CAL_RLY_CAL_1A_BDGS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_CAL_DAC_MUX_WE = 0x80;
        constexpr   int CAL_RLY_CAL_1A_CAL_DAC_MUX_WE_OFFSET = 7;
        constexpr   int CAL_RLY_CAL_1A_CAL_DAC_MUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_CAL_DAC_MUX = 0x40;
        constexpr   int CAL_RLY_CAL_1A_CAL_DAC_MUX_OFFSET = 6;
        constexpr   int CAL_RLY_CAL_1A_CAL_DAC_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_V4V75_TEMP_WE = 0x20;
        constexpr   int CAL_RLY_CAL_1A_V4V75_TEMP_WE_OFFSET = 5;
        constexpr   int CAL_RLY_CAL_1A_V4V75_TEMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_V4V75_TEMP = 0x10;
        constexpr   int CAL_RLY_CAL_1A_V4V75_TEMP_OFFSET = 4;
        constexpr   int CAL_RLY_CAL_1A_V4V75_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_NEG2V25_TEMP_WE = 0x8;
        constexpr   int CAL_RLY_CAL_1A_NEG2V25_TEMP_WE_OFFSET = 3;
        constexpr   int CAL_RLY_CAL_1A_NEG2V25_TEMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_NEG2V25_TEMP = 0x4;
        constexpr   int CAL_RLY_CAL_1A_NEG2V25_TEMP_OFFSET = 2;
        constexpr   int CAL_RLY_CAL_1A_NEG2V25_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_MONITOR_TO_HF_WE = 0x2;
        constexpr   int CAL_RLY_CAL_1A_MONITOR_TO_HF_WE_OFFSET = 1;
        constexpr   int CAL_RLY_CAL_1A_MONITOR_TO_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1A_MONITOR_TO_HF = 0x1;
        constexpr   int CAL_RLY_CAL_1A_MONITOR_TO_HF_OFFSET = 0;
        constexpr   int CAL_RLY_CAL_1A_MONITOR_TO_HF_RESET = 0x0;
        // Definitions for CAL_rev0::CAL_RLY_CAL_1B
        constexpr  XDB::REG_ADDR_TYPE CAL_RLY_CAL_1B = 0x60c;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_VLOW_2V375_WE = 0x80000000;
        constexpr   int CAL_RLY_CAL_1B_VLOW_2V375_WE_OFFSET = 31;
        constexpr   int CAL_RLY_CAL_1B_VLOW_2V375_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_VLOW_2V375 = 0x40000000;
        constexpr   int CAL_RLY_CAL_1B_VLOW_2V375_OFFSET = 30;
        constexpr   int CAL_RLY_CAL_1B_VLOW_2V375_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_VLOW_GND_WE = 0x20000000;
        constexpr   int CAL_RLY_CAL_1B_VLOW_GND_WE_OFFSET = 29;
        constexpr   int CAL_RLY_CAL_1B_VLOW_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_VLOW_GND = 0x10000000;
        constexpr   int CAL_RLY_CAL_1B_VLOW_GND_OFFSET = 28;
        constexpr   int CAL_RLY_CAL_1B_VLOW_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_VLOW_NEG1V125_WE = 0x8000000;
        constexpr   int CAL_RLY_CAL_1B_VLOW_NEG1V125_WE_OFFSET = 27;
        constexpr   int CAL_RLY_CAL_1B_VLOW_NEG1V125_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_VLOW_NEG1V125 = 0x4000000;
        constexpr   int CAL_RLY_CAL_1B_VLOW_NEG1V125_OFFSET = 26;
        constexpr   int CAL_RLY_CAL_1B_VLOW_NEG1V125_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_GSEN_0V1_WE = 0x2000000;
        constexpr   int CAL_RLY_CAL_1B_GSEN_0V1_WE_OFFSET = 25;
        constexpr   int CAL_RLY_CAL_1B_GSEN_0V1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_GSEN_0V1 = 0x1000000;
        constexpr   int CAL_RLY_CAL_1B_GSEN_0V1_OFFSET = 24;
        constexpr   int CAL_RLY_CAL_1B_GSEN_0V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R10K2_F_WE = 0x800000;
        constexpr   int CAL_RLY_CAL_1B_R10K2_F_WE_OFFSET = 23;
        constexpr   int CAL_RLY_CAL_1B_R10K2_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R10K2_F = 0x400000;
        constexpr   int CAL_RLY_CAL_1B_R10K2_F_OFFSET = 22;
        constexpr   int CAL_RLY_CAL_1B_R10K2_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R47K5_F_WE = 0x200000;
        constexpr   int CAL_RLY_CAL_1B_R47K5_F_WE_OFFSET = 21;
        constexpr   int CAL_RLY_CAL_1B_R47K5_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R47K5_F = 0x100000;
        constexpr   int CAL_RLY_CAL_1B_R47K5_F_OFFSET = 20;
        constexpr   int CAL_RLY_CAL_1B_R47K5_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R200K_F_WE = 0x80000;
        constexpr   int CAL_RLY_CAL_1B_R200K_F_WE_OFFSET = 19;
        constexpr   int CAL_RLY_CAL_1B_R200K_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R200K_F = 0x40000;
        constexpr   int CAL_RLY_CAL_1B_R200K_F_OFFSET = 18;
        constexpr   int CAL_RLY_CAL_1B_R200K_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R953K_F_WE = 0x20000;
        constexpr   int CAL_RLY_CAL_1B_R953K_F_WE_OFFSET = 17;
        constexpr   int CAL_RLY_CAL_1B_R953K_F_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R953K_F = 0x10000;
        constexpr   int CAL_RLY_CAL_1B_R953K_F_OFFSET = 16;
        constexpr   int CAL_RLY_CAL_1B_R953K_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R24P9_S_WE = 0x8000;
        constexpr   int CAL_RLY_CAL_1B_R24P9_S_WE_OFFSET = 15;
        constexpr   int CAL_RLY_CAL_1B_R24P9_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R24P9_S = 0x4000;
        constexpr   int CAL_RLY_CAL_1B_R24P9_S_OFFSET = 14;
        constexpr   int CAL_RLY_CAL_1B_R24P9_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R100_S_WE = 0x2000;
        constexpr   int CAL_RLY_CAL_1B_R100_S_WE_OFFSET = 13;
        constexpr   int CAL_RLY_CAL_1B_R100_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R100_S = 0x1000;
        constexpr   int CAL_RLY_CAL_1B_R100_S_OFFSET = 12;
        constexpr   int CAL_RLY_CAL_1B_R100_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R499_S_WE = 0x800;
        constexpr   int CAL_RLY_CAL_1B_R499_S_WE_OFFSET = 11;
        constexpr   int CAL_RLY_CAL_1B_R499_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R499_S = 0x400;
        constexpr   int CAL_RLY_CAL_1B_R499_S_OFFSET = 10;
        constexpr   int CAL_RLY_CAL_1B_R499_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R2K37_S_WE = 0x200;
        constexpr   int CAL_RLY_CAL_1B_R2K37_S_WE_OFFSET = 9;
        constexpr   int CAL_RLY_CAL_1B_R2K37_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R2K37_S = 0x100;
        constexpr   int CAL_RLY_CAL_1B_R2K37_S_OFFSET = 8;
        constexpr   int CAL_RLY_CAL_1B_R2K37_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R10K2_S_WE = 0x80;
        constexpr   int CAL_RLY_CAL_1B_R10K2_S_WE_OFFSET = 7;
        constexpr   int CAL_RLY_CAL_1B_R10K2_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R10K2_S = 0x40;
        constexpr   int CAL_RLY_CAL_1B_R10K2_S_OFFSET = 6;
        constexpr   int CAL_RLY_CAL_1B_R10K2_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R47K5_S_WE = 0x20;
        constexpr   int CAL_RLY_CAL_1B_R47K5_S_WE_OFFSET = 5;
        constexpr   int CAL_RLY_CAL_1B_R47K5_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R47K5_S = 0x10;
        constexpr   int CAL_RLY_CAL_1B_R47K5_S_OFFSET = 4;
        constexpr   int CAL_RLY_CAL_1B_R47K5_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R200K_S_WE = 0x8;
        constexpr   int CAL_RLY_CAL_1B_R200K_S_WE_OFFSET = 3;
        constexpr   int CAL_RLY_CAL_1B_R200K_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R200K_S = 0x4;
        constexpr   int CAL_RLY_CAL_1B_R200K_S_OFFSET = 2;
        constexpr   int CAL_RLY_CAL_1B_R200K_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R953K_S_WE = 0x2;
        constexpr   int CAL_RLY_CAL_1B_R953K_S_WE_OFFSET = 1;
        constexpr   int CAL_RLY_CAL_1B_R953K_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1B_R953K_S = 0x1;
        constexpr   int CAL_RLY_CAL_1B_R953K_S_OFFSET = 0;
        constexpr   int CAL_RLY_CAL_1B_R953K_S_RESET = 0x0;
        // Definitions for CAL_rev0::CAL_RLY_CAL_0_PREV
        constexpr  XDB::REG_ADDR_TYPE CAL_RLY_CAL_0_PREV = 0x610;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_EF1_F = 0x8000;
        constexpr   int CAL_RLY_CAL_0_PREV_EF1_F_OFFSET = 15;
        constexpr   int CAL_RLY_CAL_0_PREV_EF1_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_EF2_F = 0x4000;
        constexpr   int CAL_RLY_CAL_0_PREV_EF2_F_OFFSET = 14;
        constexpr   int CAL_RLY_CAL_0_PREV_EF2_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_EF3_F = 0x2000;
        constexpr   int CAL_RLY_CAL_0_PREV_EF3_F_OFFSET = 13;
        constexpr   int CAL_RLY_CAL_0_PREV_EF3_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_EF4_F = 0x1000;
        constexpr   int CAL_RLY_CAL_0_PREV_EF4_F_OFFSET = 12;
        constexpr   int CAL_RLY_CAL_0_PREV_EF4_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_EF5_F = 0x800;
        constexpr   int CAL_RLY_CAL_0_PREV_EF5_F_OFFSET = 11;
        constexpr   int CAL_RLY_CAL_0_PREV_EF5_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_EF6_F = 0x400;
        constexpr   int CAL_RLY_CAL_0_PREV_EF6_F_OFFSET = 10;
        constexpr   int CAL_RLY_CAL_0_PREV_EF6_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_EF7_F = 0x200;
        constexpr   int CAL_RLY_CAL_0_PREV_EF7_F_OFFSET = 9;
        constexpr   int CAL_RLY_CAL_0_PREV_EF7_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_EF8_F = 0x100;
        constexpr   int CAL_RLY_CAL_0_PREV_EF8_F_OFFSET = 8;
        constexpr   int CAL_RLY_CAL_0_PREV_EF8_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_EF9_F = 0x80;
        constexpr   int CAL_RLY_CAL_0_PREV_EF9_F_OFFSET = 7;
        constexpr   int CAL_RLY_CAL_0_PREV_EF9_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_EF10_F = 0x40;
        constexpr   int CAL_RLY_CAL_0_PREV_EF10_F_OFFSET = 6;
        constexpr   int CAL_RLY_CAL_0_PREV_EF10_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_SPARE1 = 0x20;
        constexpr   int CAL_RLY_CAL_0_PREV_SPARE1_OFFSET = 5;
        constexpr   int CAL_RLY_CAL_0_PREV_SPARE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_SPARE2 = 0x10;
        constexpr   int CAL_RLY_CAL_0_PREV_SPARE2_OFFSET = 4;
        constexpr   int CAL_RLY_CAL_0_PREV_SPARE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_R24P9_F = 0x8;
        constexpr   int CAL_RLY_CAL_0_PREV_R24P9_F_OFFSET = 3;
        constexpr   int CAL_RLY_CAL_0_PREV_R24P9_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_R100_F = 0x4;
        constexpr   int CAL_RLY_CAL_0_PREV_R100_F_OFFSET = 2;
        constexpr   int CAL_RLY_CAL_0_PREV_R100_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_R499_F = 0x2;
        constexpr   int CAL_RLY_CAL_0_PREV_R499_F_OFFSET = 1;
        constexpr   int CAL_RLY_CAL_0_PREV_R499_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_0_PREV_R2K37_F = 0x1;
        constexpr   int CAL_RLY_CAL_0_PREV_R2K37_F_OFFSET = 0;
        constexpr   int CAL_RLY_CAL_0_PREV_R2K37_F_RESET = 0x0;
        // Definitions for CAL_rev0::CAL_RLY_CAL_1_PREV
        constexpr  XDB::REG_ADDR_TYPE CAL_RLY_CAL_1_PREV = 0x614;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_EF1_S = 0x80000000;
        constexpr   int CAL_RLY_CAL_1_PREV_EF1_S_OFFSET = 31;
        constexpr   int CAL_RLY_CAL_1_PREV_EF1_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_EF2_S = 0x40000000;
        constexpr   int CAL_RLY_CAL_1_PREV_EF2_S_OFFSET = 30;
        constexpr   int CAL_RLY_CAL_1_PREV_EF2_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_EF3_S = 0x20000000;
        constexpr   int CAL_RLY_CAL_1_PREV_EF3_S_OFFSET = 29;
        constexpr   int CAL_RLY_CAL_1_PREV_EF3_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_EF4_S = 0x10000000;
        constexpr   int CAL_RLY_CAL_1_PREV_EF4_S_OFFSET = 28;
        constexpr   int CAL_RLY_CAL_1_PREV_EF4_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_EF5_S = 0x8000000;
        constexpr   int CAL_RLY_CAL_1_PREV_EF5_S_OFFSET = 27;
        constexpr   int CAL_RLY_CAL_1_PREV_EF5_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_EF6_S = 0x4000000;
        constexpr   int CAL_RLY_CAL_1_PREV_EF6_S_OFFSET = 26;
        constexpr   int CAL_RLY_CAL_1_PREV_EF6_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_EF7_S = 0x2000000;
        constexpr   int CAL_RLY_CAL_1_PREV_EF7_S_OFFSET = 25;
        constexpr   int CAL_RLY_CAL_1_PREV_EF7_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_EF8_S = 0x1000000;
        constexpr   int CAL_RLY_CAL_1_PREV_EF8_S_OFFSET = 24;
        constexpr   int CAL_RLY_CAL_1_PREV_EF8_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_EF9_S = 0x800000;
        constexpr   int CAL_RLY_CAL_1_PREV_EF9_S_OFFSET = 23;
        constexpr   int CAL_RLY_CAL_1_PREV_EF9_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_EF10_S = 0x400000;
        constexpr   int CAL_RLY_CAL_1_PREV_EF10_S_OFFSET = 22;
        constexpr   int CAL_RLY_CAL_1_PREV_EF10_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_N2V25_RAW = 0x200000;
        constexpr   int CAL_RLY_CAL_1_PREV_N2V25_RAW_OFFSET = 21;
        constexpr   int CAL_RLY_CAL_1_PREV_N2V25_RAW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_BDGS = 0x100000;
        constexpr   int CAL_RLY_CAL_1_PREV_BDGS_OFFSET = 20;
        constexpr   int CAL_RLY_CAL_1_PREV_BDGS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_CAL_DAC_MUX = 0x80000;
        constexpr   int CAL_RLY_CAL_1_PREV_CAL_DAC_MUX_OFFSET = 19;
        constexpr   int CAL_RLY_CAL_1_PREV_CAL_DAC_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_V4V75_TEMP = 0x40000;
        constexpr   int CAL_RLY_CAL_1_PREV_V4V75_TEMP_OFFSET = 18;
        constexpr   int CAL_RLY_CAL_1_PREV_V4V75_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_NEG2V25_TEMP = 0x20000;
        constexpr   int CAL_RLY_CAL_1_PREV_NEG2V25_TEMP_OFFSET = 17;
        constexpr   int CAL_RLY_CAL_1_PREV_NEG2V25_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_MONITOR_TO_HF = 0x10000;
        constexpr   int CAL_RLY_CAL_1_PREV_MONITOR_TO_HF_OFFSET = 16;
        constexpr   int CAL_RLY_CAL_1_PREV_MONITOR_TO_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_VLOW_2V375 = 0x8000;
        constexpr   int CAL_RLY_CAL_1_PREV_VLOW_2V375_OFFSET = 15;
        constexpr   int CAL_RLY_CAL_1_PREV_VLOW_2V375_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_VLOW_GND = 0x4000;
        constexpr   int CAL_RLY_CAL_1_PREV_VLOW_GND_OFFSET = 14;
        constexpr   int CAL_RLY_CAL_1_PREV_VLOW_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_VLOW_NEG1V125 = 0x2000;
        constexpr   int CAL_RLY_CAL_1_PREV_VLOW_NEG1V125_OFFSET = 13;
        constexpr   int CAL_RLY_CAL_1_PREV_VLOW_NEG1V125_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_GSEN_0V1 = 0x1000;
        constexpr   int CAL_RLY_CAL_1_PREV_GSEN_0V1_OFFSET = 12;
        constexpr   int CAL_RLY_CAL_1_PREV_GSEN_0V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R10K2_F = 0x800;
        constexpr   int CAL_RLY_CAL_1_PREV_R10K2_F_OFFSET = 11;
        constexpr   int CAL_RLY_CAL_1_PREV_R10K2_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R47K5_F = 0x400;
        constexpr   int CAL_RLY_CAL_1_PREV_R47K5_F_OFFSET = 10;
        constexpr   int CAL_RLY_CAL_1_PREV_R47K5_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R200K_F = 0x200;
        constexpr   int CAL_RLY_CAL_1_PREV_R200K_F_OFFSET = 9;
        constexpr   int CAL_RLY_CAL_1_PREV_R200K_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R953K_F = 0x100;
        constexpr   int CAL_RLY_CAL_1_PREV_R953K_F_OFFSET = 8;
        constexpr   int CAL_RLY_CAL_1_PREV_R953K_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R24P9_S = 0x80;
        constexpr   int CAL_RLY_CAL_1_PREV_R24P9_S_OFFSET = 7;
        constexpr   int CAL_RLY_CAL_1_PREV_R24P9_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R100_S = 0x40;
        constexpr   int CAL_RLY_CAL_1_PREV_R100_S_OFFSET = 6;
        constexpr   int CAL_RLY_CAL_1_PREV_R100_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R499_S = 0x20;
        constexpr   int CAL_RLY_CAL_1_PREV_R499_S_OFFSET = 5;
        constexpr   int CAL_RLY_CAL_1_PREV_R499_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R2K37_S = 0x10;
        constexpr   int CAL_RLY_CAL_1_PREV_R2K37_S_OFFSET = 4;
        constexpr   int CAL_RLY_CAL_1_PREV_R2K37_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R10K2_S = 0x8;
        constexpr   int CAL_RLY_CAL_1_PREV_R10K2_S_OFFSET = 3;
        constexpr   int CAL_RLY_CAL_1_PREV_R10K2_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R47K5_S = 0x4;
        constexpr   int CAL_RLY_CAL_1_PREV_R47K5_S_OFFSET = 2;
        constexpr   int CAL_RLY_CAL_1_PREV_R47K5_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R200K_S = 0x2;
        constexpr   int CAL_RLY_CAL_1_PREV_R200K_S_OFFSET = 1;
        constexpr   int CAL_RLY_CAL_1_PREV_R200K_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_CAL_1_PREV_R953K_S = 0x1;
        constexpr   int CAL_RLY_CAL_1_PREV_R953K_S_OFFSET = 0;
        constexpr   int CAL_RLY_CAL_1_PREV_R953K_S_RESET = 0x0;
        // Definitions for CAL_rev0::CAL_RLY_0_STIME
        constexpr  XDB::REG_ADDR_TYPE CAL_RLY_0_STIME = 0x618;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_0_STIME_VAL = 0xfffff;
        constexpr   int CAL_RLY_0_STIME_VAL_OFFSET = 0;
        constexpr   int CAL_RLY_0_STIME_VAL_RESET = 0x1;
        constexpr   double CAL_RLY_0_STIME_VAL_LSB = 1e-6;
        // Definitions for CAL_rev0::CAL_RLY_1_STIME
        constexpr  XDB::REG_ADDR_TYPE CAL_RLY_1_STIME = 0x61c;
        constexpr   XDB::REG_MASK_TYPE CAL_RLY_1_STIME_VAL = 0xfffff;
        constexpr   int CAL_RLY_1_STIME_VAL_OFFSET = 0;
        constexpr   int CAL_RLY_1_STIME_VAL_RESET = 0x1;
        constexpr   double CAL_RLY_1_STIME_VAL_LSB = 1e-6;
      // End Module CAL
      // Begin Module PAT_MOON
        // Definitions for PAT_MOON_rev0::MOON_REF50_CNT
        constexpr  XDB::REG_ADDR_TYPE MOON_REF50_CNT = 0x700;
        constexpr   int  MOON_REF50_CNT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE MOON_REF50_CNT_MSYNC_EN_WE = 0x80000000;
        constexpr   int MOON_REF50_CNT_MSYNC_EN_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE MOON_REF50_CNT_MSYNC_EN = 0x40000000;
        constexpr   int MOON_REF50_CNT_MSYNC_EN_OFFSET = 30;
        constexpr   int MOON_REF50_CNT_MSYNC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOON_REF50_CNT_CVAL_WE = 0x10000;
        constexpr   int MOON_REF50_CNT_CVAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE MOON_REF50_CNT_CVAL = 0xffff;
        constexpr   int MOON_REF50_CNT_CVAL_OFFSET = 0;
        constexpr   int MOON_REF50_CNT_CVAL_RESET = 0x0;
        constexpr   double MOON_REF50_CNT_CVAL_LSB = 10e-9;
        // Definitions for PAT_MOON_rev0::PAT_START_PM
        constexpr  XDB::REG_ADDR_TYPE PAT_START_PM = 0x704;
        constexpr   int  PAT_START_PM_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE PAT_START_PM_DLY = 0xffff;
        constexpr   int PAT_START_PM_DLY_OFFSET = 0;
        constexpr   int PAT_START_PM_DLY_RESET = 0x0;
        // Definitions for PAT_MOON_rev0::PAT_START_MOON_CNT
        constexpr  XDB::REG_ADDR_TYPE PAT_START_MOON_CNT = 0x708;
        constexpr   int  PAT_START_MOON_CNT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE PAT_START_MOON_CNT_MSYNC_EN_WE = 0x80000000;
        constexpr   int PAT_START_MOON_CNT_MSYNC_EN_WE_OFFSET = 31;
        constexpr   int PAT_START_MOON_CNT_MSYNC_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAT_START_MOON_CNT_MSYNC_EN = 0x40000000;
        constexpr   int PAT_START_MOON_CNT_MSYNC_EN_OFFSET = 30;
        constexpr   int PAT_START_MOON_CNT_MSYNC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAT_START_MOON_CNT_VAL = 0xfffff;
        constexpr   int PAT_START_MOON_CNT_VAL_OFFSET = 0;
        constexpr   int PAT_START_MOON_CNT_VAL_RESET = 0x0;
        // Definitions for PAT_MOON_rev0::PAT_START_CSR
        constexpr  XDB::REG_ADDR_TYPE PAT_START_CSR = 0x70c;
        constexpr   int  PAT_START_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE PAT_START_CSR_PSCTR = 0xf0;
        constexpr   int PAT_START_CSR_PSCTR_OFFSET = 4;
        constexpr   int PAT_START_CSR_PSCTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAT_START_CSR_MOON_WE = 0x2;
        constexpr   int PAT_START_CSR_MOON_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE PAT_START_CSR_MOON = 0x1;
        constexpr   int PAT_START_CSR_MOON_OFFSET = 0;
        constexpr   int PAT_START_CSR_MOON_RESET = 0x0;
        // Definitions for PAT_MOON_rev0::PAT_START_INST_T0
        constexpr  XDB::REG_ADDR_TYPE PAT_START_INST_T0 = 0x710;
        constexpr   int  PAT_START_INST_T0_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE PAT_START_INST_T0_SLT_WE = 0x1000000;
        constexpr   int PAT_START_INST_T0_SLT_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE PAT_START_INST_T0_SLT = 0xf00000;
        constexpr   int PAT_START_INST_T0_SLT_OFFSET = 20;
        constexpr   int PAT_START_INST_T0_SLT_RESET = 0x0;
        constexpr   double PAT_START_INST_T0_SLT_LSB = 10.0e-9;
        constexpr   XDB::REG_MASK_TYPE PAT_START_INST_T0_DAT_WE = 0x10000;
        constexpr   int PAT_START_INST_T0_DAT_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE PAT_START_INST_T0_DAT = 0xffff;
        constexpr   int PAT_START_INST_T0_DAT_OFFSET = 0;
        constexpr   int PAT_START_INST_T0_DAT_RESET = 0x0;
        constexpr   double PAT_START_INST_T0_DAT_LSB = 10.0e-9;
        // Definitions for PAT_MOON_rev0::MSYNC_DLY
        constexpr  XDB::REG_ADDR_TYPE MSYNC_DLY = 0x714;
        constexpr   int  MSYNC_DLY_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE MSYNC_DLY_DLY = 0xffff;
        constexpr   int MSYNC_DLY_DLY_OFFSET = 0;
        constexpr   int MSYNC_DLY_DLY_RESET = 0x0;
        // Definitions for PAT_MOON_rev0::PAT_START_CLK_CNT
        constexpr  XDB::REG_ADDR_TYPE PAT_START_CLK_CNT = 0x718;
        constexpr   int  PAT_START_CLK_CNT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE PAT_START_CLK_CNT_VAL = 0xfffff;
        constexpr   int PAT_START_CLK_CNT_VAL_OFFSET = 0;
        constexpr   int PAT_START_CLK_CNT_VAL_RESET = 0x0;
      // End Module PAT_MOON
      // Begin Module LBILA
        // Definitions for LBILA_rev0::ILA_CSR
        constexpr  XDB::REG_ADDR_TYPE ILA_CSR = 0x1f00;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_DRST = 0x80000000;
        constexpr   int ILA_CSR_DRST_OFFSET = 31;
        constexpr   int ILA_CSR_DRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXB = 0x1f000000;
        constexpr   int ILA_CSR_MXB_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXP = 0xf00000;
        constexpr   int ILA_CSR_MXP_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN_WE = 0x20000;
        constexpr   int ILA_CSR_LEN_WE_OFFSET = 17;
        constexpr   int ILA_CSR_LEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN = 0x1fff0;
        constexpr   int ILA_CSR_LEN_OFFSET = 4;
        constexpr   int ILA_CSR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_DONE = 0x8;
        constexpr   int ILA_CSR_DONE_OFFSET = 3;
        constexpr   int ILA_CSR_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_TRGD = 0x4;
        constexpr   int ILA_CSR_TRGD_OFFSET = 2;
        constexpr   int ILA_CSR_TRGD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM_WE = 0x2;
        constexpr   int ILA_CSR_ARM_WE_OFFSET = 1;
        constexpr   int ILA_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM = 0x1;
        constexpr   int ILA_CSR_ARM_OFFSET = 0;
        constexpr   int ILA_CSR_ARM_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT_P
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT_P = 0x1f04;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK_WE = 0x80000;
        constexpr   int ILA_DAT_P_BLOCK_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK = 0x7c000;
        constexpr   int ILA_DAT_P_BLOCK_OFFSET = 14;
        constexpr   int ILA_DAT_P_BLOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR_WE = 0x2000;
        constexpr   int ILA_DAT_P_PTR_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR = 0x1fff;
        constexpr   int ILA_DAT_P_PTR_OFFSET = 0;
        constexpr   int ILA_DAT_P_PTR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT = 0x1f08;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_DAT = 0xffffffff;
        constexpr   int ILA_DAT_DAT_OFFSET = 0;
        constexpr   int ILA_DAT_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_LOC
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_LOC = 0x1f0c;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_LOC_ADR = 0x1fff;
        constexpr   int ILA_TRG_LOC_ADR_OFFSET = 0;
        constexpr   int ILA_TRG_LOC_ADR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_VAL
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_VAL = 0x1f10;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_VAL_DAT = 0xffffffff;
        constexpr   int ILA_TRG_VAL_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_VAL_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_MSK
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_MSK = 0x1f14;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_MSK_DAT = 0xffffffff;
        constexpr   int ILA_TRG_MSK_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_MSK_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_HO
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_HO = 0x1f18;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_MATCHNUM = 0xffff0000;
        constexpr   int ILA_TRG_HO_MATCHNUM_OFFSET = 16;
        constexpr   int ILA_TRG_HO_MATCHNUM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_DAT = 0xffff;
        constexpr   int ILA_TRG_HO_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_HO_DAT_RESET = 0x0;
        // End Module LBILA
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("HS2");
            // Module GLOBAL
            myRegs.add(new XDB::RegisterInfo("PE_FAULT", PE_FAULT, 0, 0x3),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(PE_FAULT_AL_FLAG), static_cast<unsigned int>(PE_FAULT_AL_FLAG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PLL_STAT", PLL_STAT, 0, 0x2),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(PLL_STAT_PLL_CLK100_ERR), static_cast<unsigned int>(PLL_STAT_PLL_CLK100_ERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SE_RLY_PWR", SE_RLY_PWR, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("STATUS", STATUS, 0, 0x0));
            // Module SV3D
            myRegs.add(new XDB::RegisterInfo("GPIO", GPIO, 0, 0x77777777),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GPIO_GPIO8_WE), static_cast<unsigned int>(0x30000000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO7_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO6_WE), static_cast<unsigned int>(0x300000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO5_WE), static_cast<unsigned int>(0x30000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO4_WE), static_cast<unsigned int>(0x3000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO3_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(GPIO_GPIO2_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(GPIO_GPIO1_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SV_CSR", SV_CSR, 0, 0x17f00),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SV_CSR_ABORT), static_cast<unsigned int>(SV_CSR_ABORT),
                           "W", static_cast<unsigned int>(SV_CSR_TRNSFR_ST), static_cast<unsigned int>(SV_CSR_TRNSFR_ST),
                           "WE", static_cast<unsigned int>(SV_CSR_TRNSFR_MD_WE), static_cast<unsigned int>(SV_CSR_TRNSFR_MD),
                           "W", static_cast<unsigned int>(SV_CSR_RST), static_cast<unsigned int>(SV_CSR_RST),
                           "RC", static_cast<unsigned int>(SV_CSR_OF), static_cast<unsigned int>(SV_CSR_OF),
                           "WE", static_cast<unsigned int>(SV_CSR_SPI_SEL_WE), static_cast<unsigned int>(SV_CSR_SPI_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SV_DAT", SV_DAT, 0, 0xffffffff),
                       new XDB::MemHydrant(4096,SV_DAT_P,SV_DAT_P_PTR));
            myRegs.add(new XDB::RegisterInfo("SV_DAT_P", SV_DAT_P, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SV_DAT_P_PTR_WE), static_cast<unsigned int>(SV_DAT_P_PTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SV_PTI_CNT", SV_PTI_CNT, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("TRIG_CSR", TRIG_CSR, 0, 0x3cffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TRIG_CSR_PSTART_EN_2_WE), static_cast<unsigned int>(TRIG_CSR_PSTART_EN_2),
                           "WE", static_cast<unsigned int>(TRIG_CSR_PSTART_EN_1_WE), static_cast<unsigned int>(TRIG_CSR_PSTART_EN_1),
                           "RC", static_cast<unsigned int>(TRIG_CSR_TRIG_ERR_2), static_cast<unsigned int>(TRIG_CSR_TRIG_ERR_2),
                           "RC", static_cast<unsigned int>(TRIG_CSR_TRIG_ERR_1), static_cast<unsigned int>(TRIG_CSR_TRIG_ERR_1),
                           "WE", static_cast<unsigned int>(TRIG_CSR_HWTRIG_EN_2_WE), static_cast<unsigned int>(TRIG_CSR_HWTRIG_EN_2),
                           "WE", static_cast<unsigned int>(TRIG_CSR_HWTRIG_EN_1_WE), static_cast<unsigned int>(TRIG_CSR_HWTRIG_EN_1),
                           "W", static_cast<unsigned int>(TRIG_CSR_SW_TRIG_2), static_cast<unsigned int>(TRIG_CSR_SW_TRIG_2),
                           "W", static_cast<unsigned int>(TRIG_CSR_SW_TRIG_1), static_cast<unsigned int>(TRIG_CSR_SW_TRIG_1),
                           "WE", static_cast<unsigned int>(TRIG_CSR_ARM_2_WE), static_cast<unsigned int>(TRIG_CSR_ARM_2),
                           "WE", static_cast<unsigned int>(TRIG_CSR_ARM_1_WE), static_cast<unsigned int>(TRIG_CSR_ARM_1),
                           "WE", static_cast<unsigned int>(TRIG_CSR_TRIG_SEL_2_WE), static_cast<unsigned int>(TRIG_CSR_TRIG_SEL_2),
                           "WE", static_cast<unsigned int>(TRIG_CSR_TRIG_SEL_1_WE), static_cast<unsigned int>(TRIG_CSR_TRIG_SEL_1),
                           "WE", static_cast<unsigned int>(TRIG_CSR_EV_SEL_2_WE), static_cast<unsigned int>(TRIG_CSR_EV_SEL_2),
                           "WE", static_cast<unsigned int>(TRIG_CSR_EV_SEL_1_WE), static_cast<unsigned int>(TRIG_CSR_EV_SEL_1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TRIG_DLY_1", TRIG_DLY_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TRIG_DLY_1_DVAL_1_WE), static_cast<unsigned int>(TRIG_DLY_1_DVAL_1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TRIG_DLY_2", TRIG_DLY_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TRIG_DLY_2_DVAL_2_WE), static_cast<unsigned int>(TRIG_DLY_2_DVAL_2), static_cast<const char*>(0)));
            // Module PMU
            myRegs.add(new XDB::RegisterInfo("DAC_F0_OVERLAP", DAC_F0_OVERLAP, "0-127", 0xff));
            myRegs.add(new XDB::RegisterInfo("DAC_F1_OVERLAP", DAC_F1_OVERLAP, "0-127", 0xff));
            myRegs.add(new XDB::RegisterInfo("DAC_F2_OVERLAP", DAC_F2_OVERLAP, "0-127", 0xff));
            myRegs.add(new XDB::RegisterInfo("DBG_DUT_CONNECT", DBG_DUT_CONNECT, "0-127", 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_DUT_CONNECT_DUT_SAFE_WE), static_cast<unsigned int>(DBG_DUT_CONNECT_DUT_SAFE),
                           "WE", static_cast<unsigned int>(DBG_DUT_CONNECT_SP_DRV_RCV_CTRL_WE), static_cast<unsigned int>(DBG_DUT_CONNECT_SP_DRV_RCV_CTRL),
                           "WE", static_cast<unsigned int>(DBG_DUT_CONNECT_PMU_CTRL_WE), static_cast<unsigned int>(DBG_DUT_CONNECT_PMU_CTRL),
                           "WE", static_cast<unsigned int>(DBG_DUT_CONNECT_CM_DUT_CTRL_WE), static_cast<unsigned int>(DBG_DUT_CONNECT_CM_DUT_CTRL),
                           "WE", static_cast<unsigned int>(DBG_DUT_CONNECT_CM_DRV_CTRL_WE), static_cast<unsigned int>(DBG_DUT_CONNECT_CM_DRV_CTRL),
                           "WE", static_cast<unsigned int>(DBG_DUT_CONNECT_DC_CTRL_WE), static_cast<unsigned int>(DBG_DUT_CONNECT_DC_CTRL),
                           "WE", static_cast<unsigned int>(DBG_DUT_CONNECT_AC_CTRL_WE), static_cast<unsigned int>(DBG_DUT_CONNECT_AC_CTRL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_PE_SPI_CMD", DBG_PE_SPI_CMD, "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120", 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("DBG_PE_SPI_DATA", DBG_PE_SPI_DATA, "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DUT_CONNECT", DUT_CONNECT, "0-127", 0x400003ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DUT_CONNECT_UPD_INV), static_cast<unsigned int>(DUT_CONNECT_UPD_INV),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_DUT_SAFE_WE), static_cast<unsigned int>(DUT_CONNECT_DUT_SAFE),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_VCOM_MODE_WE), static_cast<unsigned int>(DUT_CONNECT_VCOM_MODE),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_PMU_CON_WE), static_cast<unsigned int>(DUT_CONNECT_PMU_CON),
                           "WE", static_cast<unsigned int>(DUT_CONNECT_DRV_CON_WE), static_cast<unsigned int>(DUT_CONNECT_DRV_CON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DUT_CONNECT_STIME", DUT_CONNECT_STIME, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("DUT_SAFE_STIME", DUT_SAFE_STIME, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("LVL_STATUS", LVL_STATUS, "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120", 0x10),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(LVL_STATUS_PMU_BERR), static_cast<unsigned int>(LVL_STATUS_PMU_BERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_CHIP_ID", PE_CEN_CHIP_ID, "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120", 0x0));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_INT_ALARM", PE_CEN_INT_ALARM, "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120", 0x0));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_MON_CTL", PE_CEN_MON_CTL, "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120", 0xe3e3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_BP_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_BP),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_ON_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_CON_INT_EF_EF_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_CON_INT_EF_EF),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_SEL_AUX_MON_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_SEL_AUX_MON),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_OE_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_OE),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_MON_BP_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_MON_BP),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_MON_ON_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_MON_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_CON_INT_ES_ES_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_CON_INT_ES_ES),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_SEL_MON_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_SEL_MON),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_MON_OE_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_MON_OE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_PWR_CTL", PE_CEN_PWR_CTL, "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120", 0x16b316b3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_R_CK_TERM_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_R_CK_TERM),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_IO_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_IO_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_ALT_T_CK_TERM),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_CEN_BIAS_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_CEN_BIAS_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_PLL_T_MAX_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_PLL_T_MIN_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_T_CK_TERM_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_T_CK_TERM),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_AL_PU_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_AL_PU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_PWR_DN1", PE_CEN_PWR_DN1, "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120", 0x4967fb6f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED4_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED4),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_SEL_OT_TH_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_SEL_OT_TH),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED3_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED3),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_SP_CEN_RST_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_SP_CEN_RST),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_CEN_TJ_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_CEN_TJ_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED2_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED2),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_V_REF_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_V_REF_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED1_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED1),
                           "W", static_cast<unsigned int>(PE_CEN_PWR_DN1_SP_CEN_RST), static_cast<unsigned int>(PE_CEN_PWR_DN1_SP_CEN_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_ANALOG_CTL", PE_CH_ANALOG_CTL, "0-127", 0xe09feff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_IM_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_IM),
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_S_GND_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_S_GND),
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_F_GND_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_F_GND),
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_R_OUT_ADJ_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_R_OUT_ADJ),
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_MI_0_4_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_MI_0_4), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_DA_PATH_CTL", PE_CH_DA_PATH_CTL, "0-127", 0xfddfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_1_2_POL_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_1_2_POL),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HIZ_MD_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HIZ_MD),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HOLD_DATA_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HOLD_DATA),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HOLD_EN_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HOLD_EN),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_FEA_DA),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_FD_DA_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_FD_DA),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PAT_FB),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PE_BP_FB),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_ASYNC_DA),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_T_CK_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_T_CK),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PAT_DA),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_DIAG_D),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SP_D_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SP_D), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_DIAG", PE_CH_DIAG, "0-127", 0xe001e01f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_DIAG_CON_PMU_INT_ES_WE), static_cast<unsigned int>(PE_CH_DIAG_CON_PMU_INT_ES),
                           "WE", static_cast<unsigned int>(PE_CH_DIAG_CON_PMU_INT_EF_WE), static_cast<unsigned int>(PE_CH_DIAG_CON_PMU_INT_EF),
                           "WE", static_cast<unsigned int>(PE_CH_DIAG_I_CL_FILTER_WE), static_cast<unsigned int>(PE_CH_DIAG_I_CL_FILTER),
                           "WE", static_cast<unsigned int>(PE_CH_DIAG_SEL_AD_WE), static_cast<unsigned int>(PE_CH_DIAG_SEL_AD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_EN_PATH_CTL", PE_CH_EN_PATH_CTL, "0-127", 0xccf0ccf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_FEA_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_FD_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_FD_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_SYNC_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_ASYNC_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_RT_CA_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_RT_CA),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_PAT_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_DIAG_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SP_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SP_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_FLG_STAT", PE_CH_FLG_STAT, "0-127", 0x0));
            myRegs.add(new XDB::RegisterInfo("PE_CH_ICLAMP_DPC_CTL", PE_CH_ICLAMP_DPC_CTL, "0-127", 0xd101f3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_WE), static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN),
                           "WE", static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_WE), static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN),
                           "WE", static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_FL_WE), static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_FL),
                           "WE", static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_RS_WE), static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_RS),
                           "WE", static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_ICLMP_WE), static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_ICLMP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_LVL_SEL_PMU_CTL", PE_CH_LVL_SEL_PMU_CTL, "0-127", 0x79107b3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_VTT),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_CVA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_MON_CTL", PE_CH_MON_CTL, "0-127", 0x11117777),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_MON_CTL_SEL_AUX_MON_N_WE), static_cast<unsigned int>(PE_CH_MON_CTL_SEL_AUX_MON_N),
                           "WE", static_cast<unsigned int>(PE_CH_MON_CTL_SEL_AUX_MON_P_WE), static_cast<unsigned int>(PE_CH_MON_CTL_SEL_AUX_MON_P),
                           "WE", static_cast<unsigned int>(PE_CH_MON_CTL_SEL_MON_N_WE), static_cast<unsigned int>(PE_CH_MON_CTL_SEL_MON_N),
                           "WE", static_cast<unsigned int>(PE_CH_MON_CTL_SEL_MON_P_WE), static_cast<unsigned int>(PE_CH_MON_CTL_SEL_MON_P), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_PMU_CTL", PE_CH_PMU_CTL, "0-127", 0x355dffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_PMU_FV_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_PMU_FV),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_CON_C_INT_0_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_CON_C_INT_0),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_PMU_GM_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_PMU_GM),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_PMU_AV_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_PMU_AV),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_ICL_SINK_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_ICL_SINK),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_ICL_SRC_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_ICL_SRC),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_CON_PMU_FS_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_CON_PMU_FS),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_CON_FS_S_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_CON_FS_S),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_PMU_FB_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_PMU_FB), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_PWR_DN1", PE_CH_PWR_DN1, "0-127", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_TJ_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_TJ_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_MI_ILC_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_MI_ILC_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_ILC_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_ILC_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_S_GND_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_S_GND_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_F_GND_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_F_GND_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_F2_LVL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_F2_LVL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_CLMP_LVL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_CLMP_LVL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_VTT_LVL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_VTT_LVL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_F1_LVL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_F1_LVL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_F0_LVL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_F0_LVL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_MI_FI_ICI_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_MI_FI_ICI_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_ICL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_ICL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_PMU_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_PMU_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_DRV_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_DRV_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_CH_BIAS_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_CH_BIAS_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_DAC_CEN_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_DAC_CEN_ON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_PWR_DN2", PE_CH_PWR_DN2, "0-127", 0x707ff07f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_FD_FEA_SG_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_FD_FEA_SG),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_EN_FD_FEA_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_EN_FD_FEA_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_DA_FD_FEA_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_DA_FD_FEA_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_BASE_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_BASE_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_BASE_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_BASE_ON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_PWR_DN3", PE_CH_PWR_DN3, "0-127", 0x101d101d),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN3_CA_FD_FEA_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN3_CA_FD_FEA_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN3_RTIO_COMP_BASE_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN3_DIFF_COMP_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN3_DIFF_COMP_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN3_COMP_A_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN3_COMP_A_ON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_RAF_CTL", PE_CH_RAF_CTL, "0-127", 0x39f739f7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_SP_OT_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_SP_OT),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_SEL_OT_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_SEL_OT),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_OT_EN_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_OT_EN),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_SEL_ICL_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_SEL_ICL),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_FLG_EN_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_FLG_EN),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_EXT_ALM_EN_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_EXT_ALM_EN),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_INT_ALM_EN_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_INT_ALM_EN),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_SP_FLG_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_SP_FLG),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_OT_RST_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_OT_RST),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_RST_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_RST),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_SP_CH_RST_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_SP_CH_RST),
                           "W", static_cast<unsigned int>(PE_CH_RAF_CTL_OT_RST), static_cast<unsigned int>(PE_CH_RAF_CTL_OT_RST),
                           "W", static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_RST), static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_RST),
                           "W", static_cast<unsigned int>(PE_CH_RAF_CTL_SP_CH_RST), static_cast<unsigned int>(PE_CH_RAF_CTL_SP_CH_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PMU_CAL", PMU_CAL, "0-127", 0xffff),
                       new XDB::MemHydrant(48,PMU_CAL_P,PMU_CAL_P_ADR));
            myRegs.add(new XDB::RegisterInfo("PMU_CAL_P", PMU_CAL_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PMU_CFG", PMU_CFG, "0-127", 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PMU_CFG_MVMI_WE), static_cast<unsigned int>(PMU_CFG_MVMI),
                           "WE", static_cast<unsigned int>(PMU_CFG_FVFI_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PMU_FI_COR", PMU_FI_COR, "0-127", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PMU_FI_REF", PMU_FI_REF, "0-127", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PMU_FV_COR", PMU_FV_COR, "0-127", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PMU_FV_REF", PMU_FV_REF, "0-127", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PMU_IC_COR", PMU_IC_COR, "0-127", 0xff));
            myRegs.add(new XDB::RegisterInfo("PMU_IC_REF", PMU_IC_REF, "0-127", 0xff));
            myRegs.add(new XDB::RegisterInfo("PMU_VC_COR", PMU_VC_COR, "0-127", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PMU_VC_REF", PMU_VC_REF, "0-127", 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PMU_VC_REF_VCH_WE), static_cast<unsigned int>(0x7fc00),
                           "WE", static_cast<unsigned int>(PMU_VC_REF_VCL_WE), static_cast<unsigned int>(0x1ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PREV_DUT_CONNECT", PREV_DUT_CONNECT, 0, 0x0),
                       new XDB::MemHydrant(36,PREV_DUT_CONNECT_P,PREV_DUT_CONNECT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("PREV_DUT_CONNECT_P", PREV_DUT_CONNECT_P, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PREV_DUT_CONNECT_P_ADR_WE), static_cast<unsigned int>(PREV_DUT_CONNECT_P_ADR), static_cast<const char*>(0)));
            // Module ADC
            myRegs.add(new XDB::RegisterInfo("ADC_ACCUM", ADC_ACCUM, "0-127", 0x7fffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ADC_ACCUM_TRIGGERED), static_cast<unsigned int>(ADC_ACCUM_TRIGGERED),
                           "WE", static_cast<unsigned int>(ADC_ACCUM_ADC_READ_WE), static_cast<unsigned int>(0x1fffffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ADC_CAL", ADC_CAL, "0-127", 0x3ffff),
                       new XDB::MemHydrant(29,ADC_CAL_P,ADC_CAL_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ADC_CAL_MODE", ADC_CAL_MODE, "0-127", 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ADC_CAL_MODE_ADC_CAL_INH_WE), static_cast<unsigned int>(ADC_CAL_MODE_ADC_CAL_INH),
                           "WE", static_cast<unsigned int>(ADC_CAL_MODE_ADC_CAL_CM_INH_WE), static_cast<unsigned int>(ADC_CAL_MODE_ADC_CAL_CM_INH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ADC_CAL_P", ADC_CAL_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("ADC_CSR", ADC_CSR, 0, 0xfc001fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ADC_CSR_DBG_RANGE_WE), static_cast<unsigned int>(ADC_CSR_DBG_RANGE),
                           "WE", static_cast<unsigned int>(ADC_CSR_DBG_OS_WE), static_cast<unsigned int>(ADC_CSR_DBG_OS),
                           "W", static_cast<unsigned int>(ADC_CSR_ABORT), static_cast<unsigned int>(ADC_CSR_ABORT),
                           "W", static_cast<unsigned int>(ADC_CSR_GO), static_cast<unsigned int>(ADC_CSR_GO),
                           "WE", static_cast<unsigned int>(ADC_CSR_SMPL_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ADC_MEAS", ADC_MEAS, "0,6,12,18,24,30,32,40,48,56,64,70,76,82,88,94,96,104,112,120", 0x3ffff),
                       new XDB::MemHydrant(1024,ADC_MEAS_P,ADC_MEAS_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ADC_MEAS_P", ADC_MEAS_P, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("ADC_MEAS_STIME", ADC_MEAS_STIME, 0, 0xffffff));
            // Module DAC
            myRegs.add(new XDB::RegisterInfo("CM_DAC_COR", CM_DAC_COR, "0-31", 0x0));
            myRegs.add(new XDB::RegisterInfo("CM_DAC_CSR", CM_DAC_CSR, 0, 0x6),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CM_DAC_CSR_CM_DAC_CAL_INH_WE), static_cast<unsigned int>(CM_DAC_CSR_CM_DAC_CAL_INH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CM_DAC_NOM", CM_DAC_NOM, "0-31", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CM_DAC_REF", CM_DAC_REF, "0-31", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CM_DAC_STIME", CM_DAC_STIME, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("CM_VCAL_GAIN", CM_VCAL_GAIN, "0-31", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CM_VCAL_OFFSET", CM_VCAL_OFFSET, "0-31", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DBG_CM_DAC_RD", DBG_CM_DAC_RD, "0,16..31", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_CM_DAC_WR", DBG_CM_DAC_WR, "0,16..31", 0xffffffff));
            // Module CAL
            myRegs.add(new XDB::RegisterInfo("CAL_RLY_0_STIME", CAL_RLY_0_STIME, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("CAL_RLY_1_STIME", CAL_RLY_1_STIME, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("CAL_RLY_CAL_0", CAL_RLY_CAL_0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_EF1_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_EF1_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_EF2_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_EF2_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_EF3_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_EF3_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_EF4_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_EF4_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_EF5_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_EF5_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_EF6_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_EF6_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_EF7_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_EF7_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_EF8_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_EF8_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_EF9_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_EF9_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_EF10_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_EF10_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_SPARE1_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_SPARE1),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_SPARE2_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_SPARE2),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_R24P9_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_R24P9_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_R100_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_R100_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_R499_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_R499_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_0_R2K37_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_0_R2K37_F), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CAL_RLY_CAL_0_PREV", CAL_RLY_CAL_0_PREV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CAL_RLY_CAL_1A", CAL_RLY_CAL_1A, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_EF1_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_EF1_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_EF2_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_EF2_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_EF3_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_EF3_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_EF4_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_EF4_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_EF5_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_EF5_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_EF6_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_EF6_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_EF7_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_EF7_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_EF8_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_EF8_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_EF9_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_EF9_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_EF10_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_EF10_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_N2V25_RAW_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_N2V25_RAW),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_BDGS_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_BDGS),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_CAL_DAC_MUX_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_CAL_DAC_MUX),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_V4V75_TEMP_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_V4V75_TEMP),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_NEG2V25_TEMP_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_NEG2V25_TEMP),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1A_MONITOR_TO_HF_WE), static_cast<unsigned int>(CAL_RLY_CAL_1A_MONITOR_TO_HF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CAL_RLY_CAL_1B", CAL_RLY_CAL_1B, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_VLOW_2V375_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_VLOW_2V375),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_VLOW_GND_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_VLOW_GND),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_VLOW_NEG1V125_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_VLOW_NEG1V125),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_GSEN_0V1_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_GSEN_0V1),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R10K2_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R10K2_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R47K5_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R47K5_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R200K_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R200K_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R953K_F_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R953K_F),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R24P9_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R24P9_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R100_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R100_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R499_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R499_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R2K37_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R2K37_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R10K2_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R10K2_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R47K5_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R47K5_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R200K_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R200K_S),
                           "WE", static_cast<unsigned int>(CAL_RLY_CAL_1B_R953K_S_WE), static_cast<unsigned int>(CAL_RLY_CAL_1B_R953K_S), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CAL_RLY_CAL_1_PREV", CAL_RLY_CAL_1_PREV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CAL_RLY_CTL", CAL_RLY_CTL, 0, 0x5),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(CAL_RLY_CTL_CAL_0_UPD_INV), static_cast<unsigned int>(CAL_RLY_CTL_CAL_0_UPD_INV),
                           "RC", static_cast<unsigned int>(CAL_RLY_CTL_CAL_1_UPD_INV), static_cast<unsigned int>(CAL_RLY_CTL_CAL_1_UPD_INV), static_cast<const char*>(0)));
            // Module PAT_MOON
            myRegs.add(new XDB::RegisterInfo("MOON_REF50_CNT", MOON_REF50_CNT, 0, 0xc001ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MOON_REF50_CNT_MSYNC_EN_WE), static_cast<unsigned int>(MOON_REF50_CNT_MSYNC_EN),
                           "WE", static_cast<unsigned int>(MOON_REF50_CNT_CVAL_WE), static_cast<unsigned int>(MOON_REF50_CNT_CVAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MSYNC_DLY", MSYNC_DLY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAT_START_CLK_CNT", PAT_START_CLK_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAT_START_CSR", PAT_START_CSR, 0, 0xf3),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(PAT_START_CSR_PSCTR), static_cast<unsigned int>(PAT_START_CSR_PSCTR),
                           "WE", static_cast<unsigned int>(PAT_START_CSR_MOON_WE), static_cast<unsigned int>(PAT_START_CSR_MOON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAT_START_INST_T0", PAT_START_INST_T0, 0, 0x1f1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAT_START_INST_T0_SLT_WE), static_cast<unsigned int>(PAT_START_INST_T0_SLT),
                           "WE", static_cast<unsigned int>(PAT_START_INST_T0_DAT_WE), static_cast<unsigned int>(PAT_START_INST_T0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAT_START_MOON_CNT", PAT_START_MOON_CNT, 0, 0xc00fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAT_START_MOON_CNT_MSYNC_EN_WE), static_cast<unsigned int>(PAT_START_MOON_CNT_MSYNC_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAT_START_PM", PAT_START_PM, 0, 0xffff));
            // Module LBILA
            myRegs.add(new XDB::RegisterInfo("ILA_CSR", ILA_CSR, 0, 0x8003fff3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(ILA_CSR_DRST), static_cast<unsigned int>(ILA_CSR_DRST),
                           "WE", static_cast<unsigned int>(ILA_CSR_LEN_WE), static_cast<unsigned int>(ILA_CSR_LEN),
                           "WE", static_cast<unsigned int>(ILA_CSR_ARM_WE), static_cast<unsigned int>(ILA_CSR_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT", ILA_DAT, 0, 0x0),
                       new XDB::MemHydrant(64,ILA_DAT_P,ILA_DAT_P_PTR));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT_P", ILA_DAT_P, 0, 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ILA_DAT_P_BLOCK_WE), static_cast<unsigned int>(ILA_DAT_P_BLOCK),
                           "WE", static_cast<unsigned int>(ILA_DAT_P_PTR_WE), static_cast<unsigned int>(ILA_DAT_P_PTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_HO", ILA_TRG_HO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_LOC", ILA_TRG_LOC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_MSK", ILA_TRG_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(32,ILA_DAT_P,ILA_DAT_P_BLOCK));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_VAL", ILA_TRG_VAL, 0, 0xffffffff),
                       new XDB::MemHydrant(32,ILA_DAT_P,ILA_DAT_P_BLOCK));
        }
#endif // INSTALL_REGTABLE
      } // End HS2

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        HS2::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG1
  } // namespace PHX_HSI2x
} // namespace LTXC

#endif   // end of file
