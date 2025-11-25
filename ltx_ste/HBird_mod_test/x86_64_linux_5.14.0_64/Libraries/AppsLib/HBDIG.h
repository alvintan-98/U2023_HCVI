#if !defined(_HBDIG_H_)
#define _HBDIG_H_


#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace HBDIG {
    namespace SEG0 {
      namespace CPIN { 
     // Begin Module CPI_Seg0_Page01
        // Definitions for CPI_Seg0_Page01::SEG_DIAG
        const XDB::REG_ADDR_TYPE SEG_DIAG = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_B3 = 0xff000000L;
        const int SEG_DIAG_B3_OFFSET = 24;
        const int SEG_DIAG_B3_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_B2 = 0xff0000;
        const int SEG_DIAG_B2_OFFSET = 16;
        const int SEG_DIAG_B2_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_B1 = 0xff00;
        const int SEG_DIAG_B1_OFFSET = 8;
        const int SEG_DIAG_B1_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_N1 = 0xf0;
        const int SEG_DIAG_N1_OFFSET = 4;
        const int SEG_DIAG_N1_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_N0 = 0xf;
        const int SEG_DIAG_N0_OFFSET = 0;
        const int SEG_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::TAGDELAY
        const XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        const XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000L;
        const int TAGDELAY_TAG_OFFSET = 24;
        const int TAGDELAY_TAG_RESET = 0x0;
        const XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        const int TAGDELAY_DLY_OFFSET = 0;
        const int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_STATL
        const XDB::REG_ADDR_TYPE SEG0_STATL = 0x8;
        const XDB::REG_MASK_TYPE SEG0_STATL_EVC_STAT = 0xff000000L;
        const int SEG0_STATL_EVC_STAT_OFFSET = 24;
        const XDB::REG_MASK_TYPE SEG0_STATL_OPA_STAUS = 0xff0000;
        const int SEG0_STATL_OPA_STAUS_OFFSET = 16;
        const int SEG0_STATL_OPA_STAUS_RESET = 0x40;
        const XDB::REG_MASK_TYPE SEG0_STATL_IPP_STATUS = 0xff00;
        const int SEG0_STATL_IPP_STATUS_OFFSET = 8;
        const int SEG0_STATL_IPP_STATUS_RESET = 0x40;
        const XDB::REG_MASK_TYPE SEG0_STATL_WCHDOG = 0x4;
        const int SEG0_STATL_WCHDOG_OFFSET = 2;
        const int SEG0_STATL_WCHDOG_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG0_STATL_TIMEOUT_STATUS = 0x2;
        const int SEG0_STATL_TIMEOUT_STATUS_OFFSET = 1;
        const int SEG0_STATL_TIMEOUT_STATUS_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG0_STATL_MSI_TIMEOUT_STATUS = 0x1;
        const int SEG0_STATL_MSI_TIMEOUT_STATUS_OFFSET = 0;
        const int SEG0_STATL_MSI_TIMEOUT_STATUS_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_STATU
        const XDB::REG_ADDR_TYPE SEG0_STATU = 0xc;
        const XDB::REG_MASK_TYPE SEG0_STATU_SEG_TAG = 0xff000000L;
        const int SEG0_STATU_SEG_TAG_OFFSET = 24;
        const int SEG0_STATU_SEG_TAG_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG0_STATU_SQR_STAT = 0xff;
        const int SEG0_STATU_SQR_STAT_OFFSET = 0;
        const int SEG0_STATU_SQR_STAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_CTL
        const XDB::REG_ADDR_TYPE SEG0_CTL = 0x10;
        const XDB::REG_MASK_TYPE SEG0_CTL_TMO_WE = 0x40;
        const int SEG0_CTL_TMO_WE_OFFSET = 6;
        const int SEG0_CTL_TMO_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG0_CTL_TMO = 0x3f;
        const int SEG0_CTL_TMO_OFFSET = 0;
        const int SEG0_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_Seg0_Page01::CKR_RST
        const XDB::REG_ADDR_TYPE CKR_RST = 0x18;
        const XDB::REG_MASK_TYPE CKR_RST_PCIE_RST = 0x8;
        const int CKR_RST_PCIE_RST_OFFSET = 3;
        const int CKR_RST_PCIE_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE CKR_RST_SDR_RST = 0x4;
        const int CKR_RST_SDR_RST_OFFSET = 2;
        const int CKR_RST_SDR_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE CKR_RST_LCL_RST = 0x2;
        const int CKR_RST_LCL_RST_OFFSET = 1;
        const int CKR_RST_LCL_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE CKR_RST_GLBL_RST = 0x1;
        const int CKR_RST_GLBL_RST_OFFSET = 0;
        const int CKR_RST_GLBL_RST_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::DCSYNC_CLK
        const XDB::REG_ADDR_TYPE DCSYNC_CLK = 0x1c;
        const XDB::REG_MASK_TYPE DCSYNC_CLK_CNT = 0xffff;
        const int DCSYNC_CLK_CNT_OFFSET = 0;
        const int DCSYNC_CLK_CNT_RESET = 0x140;
        // Definitions for CPI_Seg0_Page01::CALBUS
        const XDB::REG_ADDR_TYPE CALBUS = 0x20;
        const XDB::REG_MASK_TYPE CALBUS_CVAL_WE = 0x80000000L;
        const int CALBUS_CVAL_WE_OFFSET = 31;
        const int CALBUS_CVAL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE CALBUS_CVAL = 0x7fff0000;
        const int CALBUS_CVAL_OFFSET = 16;
        const int CALBUS_CVAL_RESET = 0x1388;
        const XDB::REG_MASK_TYPE CALBUS_CBRST = 0x800;
        const int CALBUS_CBRST_OFFSET = 11;
        const XDB::REG_MASK_TYPE CALBUS_CBUSY = 0x400;
        const int CALBUS_CBUSY_OFFSET = 10;
        const int CALBUS_CBUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE CALBUS_G_WE = 0x200;
        const int CALBUS_G_WE_OFFSET = 9;
        const int CALBUS_G_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE CALBUS_G = 0x100;
        const int CALBUS_G_OFFSET = 8;
        const int CALBUS_G_RESET = 0x0;
        const XDB::REG_MASK_TYPE CALBUS_LS_WE = 0x80;
        const int CALBUS_LS_WE_OFFSET = 7;
        const int CALBUS_LS_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE CALBUS_LS = 0x40;
        const int CALBUS_LS_OFFSET = 6;
        const int CALBUS_LS_RESET = 0x0;
        const XDB::REG_MASK_TYPE CALBUS_HS_WE = 0x20;
        const int CALBUS_HS_WE_OFFSET = 5;
        const int CALBUS_HS_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE CALBUS_HS = 0x10;
        const int CALBUS_HS_OFFSET = 4;
        const int CALBUS_HS_RESET = 0x0;
        const XDB::REG_MASK_TYPE CALBUS_LF_WE = 0x8;
        const int CALBUS_LF_WE_OFFSET = 3;
        const int CALBUS_LF_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE CALBUS_LF = 0x4;
        const int CALBUS_LF_OFFSET = 2;
        const int CALBUS_LF_RESET = 0x0;
        const XDB::REG_MASK_TYPE CALBUS_HF_WE = 0x2;
        const int CALBUS_HF_WE_OFFSET = 1;
        const int CALBUS_HF_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE CALBUS_HF = 0x1;
        const int CALBUS_HF_OFFSET = 0;
        const int CALBUS_HF_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::FPGA_REV
        const XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        const XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        const int FPGA_REV_MAJOR_OFFSET = 16;
        const XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        const int FPGA_REV_MINOR_OFFSET = 8;
        const XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        const int FPGA_REV_REV_OFFSET = 0;
        // Definitions for CPI_Seg0_Page01::ITR_CTL
        const XDB::REG_ADDR_TYPE ITR_CTL = 0x144;
        const XDB::REG_MASK_TYPE ITR_CTL_INTRPT_MSI_WE = 0x8000;
        const int ITR_CTL_INTRPT_MSI_WE_OFFSET = 15;
        const int ITR_CTL_INTRPT_MSI_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ITR_CTL_INTRPT_MSI = 0x4000;
        const int ITR_CTL_INTRPT_MSI_OFFSET = 14;
        const int ITR_CTL_INTRPT_MSI_RESET = 0x0;
        const XDB::REG_MASK_TYPE ITR_CTL_INTRPT_EN_WE = 0x2000;
        const int ITR_CTL_INTRPT_EN_WE_OFFSET = 13;
        const int ITR_CTL_INTRPT_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ITR_CTL_INTRPT_EN = 0x1000;
        const int ITR_CTL_INTRPT_EN_OFFSET = 12;
        const int ITR_CTL_INTRPT_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE ITR_CTL_MIR_EN_WE = 0x800;
        const int ITR_CTL_MIR_EN_WE_OFFSET = 11;
        const int ITR_CTL_MIR_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ITR_CTL_MIR_EN = 0x400;
        const int ITR_CTL_MIR_EN_OFFSET = 10;
        const int ITR_CTL_MIR_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE ITR_CTL_CLR_ERR_WE = 0x200;
        const int ITR_CTL_CLR_ERR_WE_OFFSET = 9;
        const int ITR_CTL_CLR_ERR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ITR_CTL_CLR_ERR = 0x100;
        const int ITR_CTL_CLR_ERR_OFFSET = 8;
        const int ITR_CTL_CLR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ITR_CTL_HOLD_OFF_WE = 0x80;
        const int ITR_CTL_HOLD_OFF_WE_OFFSET = 7;
        const int ITR_CTL_HOLD_OFF_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ITR_CTL_HOLD_OFF = 0x70;
        const int ITR_CTL_HOLD_OFF_OFFSET = 4;
        const int ITR_CTL_HOLD_OFF_RESET = 0x0;
        const XDB::REG_MASK_TYPE ITR_CTL_WD_TIMER_WE = 0x8;
        const int ITR_CTL_WD_TIMER_WE_OFFSET = 3;
        const int ITR_CTL_WD_TIMER_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ITR_CTL_WD_TIMER = 0x7;
        const int ITR_CTL_WD_TIMER_OFFSET = 0;
        const int ITR_CTL_WD_TIMER_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::MIR_CPUL
        const XDB::REG_ADDR_TYPE MIR_CPUL = 0x148;
        const XDB::REG_MASK_TYPE MIR_CPUL_ADDR = 0xffffffffL;
        const int MIR_CPUL_ADDR_OFFSET = 0;
        const int MIR_CPUL_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::MIR_CPUU
        const XDB::REG_ADDR_TYPE MIR_CPUU = 0x14c;
        const XDB::REG_MASK_TYPE MIR_CPUU_ADDR = 0xffffffffL;
        const int MIR_CPUU_ADDR_OFFSET = 0;
        const int MIR_CPUU_ADDR_RESET = 0x0;
      // End Module CPI_Seg0_Page01
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S0
        const XDB::REG_ADDR_TYPE MIR_MSKL_S0 = 0x100;
        const XDB::REG_MASK_TYPE MIR_MSKL_S0_DAT = 0xffffffffL;
        const int MIR_MSKL_S0_DAT_OFFSET = 0;
        const int MIR_MSKL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S0
        const XDB::REG_ADDR_TYPE MIR_MSKU_S0 = 0x104;
        const XDB::REG_MASK_TYPE MIR_MSKU_S0_DAT = 0xffffff;
        const int MIR_MSKU_S0_DAT_OFFSET = 0;
        const int MIR_MSKU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S0
        const XDB::REG_ADDR_TYPE ITR_POLL_S0 = 0x108;
        const XDB::REG_MASK_TYPE ITR_POLL_S0_DAT = 0xffffffffL;
        const int ITR_POLL_S0_DAT_OFFSET = 0;
        const int ITR_POLL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S0
        const XDB::REG_ADDR_TYPE ITR_POLU_S0 = 0x10c;
        const XDB::REG_MASK_TYPE ITR_POLU_S0_DAT = 0xffffff;
        const int ITR_POLU_S0_DAT_OFFSET = 0;
        const int ITR_POLU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S0
        const XDB::REG_ADDR_TYPE ITR_EDGL_S0 = 0x110;
        const XDB::REG_MASK_TYPE ITR_EDGL_S0_DAT = 0xffffffffL;
        const int ITR_EDGL_S0_DAT_OFFSET = 0;
        const int ITR_EDGL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S0
        const XDB::REG_ADDR_TYPE ITR_EDGU_S0 = 0x114;
        const XDB::REG_MASK_TYPE ITR_EDGU_S0_DAT = 0xffffff;
        const int ITR_EDGU_S0_DAT_OFFSET = 0;
        const int ITR_EDGU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S0
        const XDB::REG_ADDR_TYPE ITR_ENAL_S0 = 0x118;
        const XDB::REG_MASK_TYPE ITR_ENAL_S0_DAT = 0xffffffffL;
        const int ITR_ENAL_S0_DAT_OFFSET = 0;
        const int ITR_ENAL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S0
        const XDB::REG_ADDR_TYPE ITR_ENAU_S0 = 0x11c;
        const XDB::REG_MASK_TYPE ITR_ENAU_S0_DAT = 0x1ffffff;
        const int ITR_ENAU_S0_DAT_OFFSET = 0;
        const int ITR_ENAU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S0
        const XDB::REG_ADDR_TYPE ITR_MODL_S0 = 0x120;
        const XDB::REG_MASK_TYPE ITR_MODL_S0_DAT = 0xffffffffL;
        const int ITR_MODL_S0_DAT_OFFSET = 0;
        const int ITR_MODL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S0
        const XDB::REG_ADDR_TYPE ITR_MODU_S0 = 0x124;
        const XDB::REG_MASK_TYPE ITR_MODU_S0_DAT = 0xffffff;
        const int ITR_MODU_S0_DAT_OFFSET = 0;
        const int ITR_MODU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S0
        const XDB::REG_ADDR_TYPE ITR_CAUSL_S0 = 0x128;
        const XDB::REG_MASK_TYPE ITR_CAUSL_S0_DAT = 0xffffffffL;
        const int ITR_CAUSL_S0_DAT_OFFSET = 0;
        const int ITR_CAUSL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S0
        const XDB::REG_ADDR_TYPE ITR_CAUSU_S0 = 0x12c;
        const XDB::REG_MASK_TYPE ITR_CAUSU_S0_DAT = 0xffffff;
        const int ITR_CAUSU_S0_DAT_OFFSET = 0;
        const int ITR_CAUSU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S0
        const XDB::REG_ADDR_TYPE ITR_CFALL_S0 = 0x130;
        const XDB::REG_MASK_TYPE ITR_CFALL_S0_DAT = 0xffffffffL;
        const int ITR_CFALL_S0_DAT_OFFSET = 0;
        const int ITR_CFALL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S0
        const XDB::REG_ADDR_TYPE ITR_CFALU_S0 = 0x134;
        const XDB::REG_MASK_TYPE ITR_CFALU_S0_DAT = 0xffffff;
        const int ITR_CFALU_S0_DAT_OFFSET = 0;
        const int ITR_CFALU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S0
        const XDB::REG_ADDR_TYPE MIR_ACCL_S0 = 0x138;
        const XDB::REG_MASK_TYPE MIR_ACCL_S0_DAT = 0xffffffffL;
        const int MIR_ACCL_S0_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S0
        const XDB::REG_ADDR_TYPE MIR_ACCU_S0 = 0x13c;
        const XDB::REG_MASK_TYPE MIR_ACCU_S0_DAT = 0x1ffffff;
        const int MIR_ACCU_S0_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S0
        const XDB::REG_ADDR_TYPE MIR_CTR_S0 = 0x140;
        const XDB::REG_MASK_TYPE MIR_CTR_S0_DAT = 0xffff;
        const int MIR_CTR_S0_DAT_OFFSET = 0;
        const int MIR_CTR_S0_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Seg0_Event
        // Definitions for CPI_Seg0_Event::ETX_CSR
        const XDB::REG_ADDR_TYPE ETX_CSR = 0x200;
        const XDB::REG_MASK_TYPE ETX_CSR_FDAT_WE = 0x40000000;
        const int ETX_CSR_FDAT_WE_OFFSET = 30;
        const XDB::REG_MASK_TYPE ETX_CSR_FDAT = 0x3f000000;
        const int ETX_CSR_FDAT_OFFSET = 24;
        const int ETX_CSR_FDAT_RESET = 0x0;
        const XDB::REG_MASK_TYPE ETX_CSR_FLDBG_WE = 0x100;
        const int ETX_CSR_FLDBG_WE_OFFSET = 8;
        const XDB::REG_MASK_TYPE ETX_CSR_FLDBG = 0xc0;
        const int ETX_CSR_FLDBG_OFFSET = 6;
        const XDB::REG_MASK_TYPE ETX_CSR_TXI_WE = 0x20;
        const int ETX_CSR_TXI_WE_OFFSET = 5;
        const XDB::REG_MASK_TYPE ETX_CSR_TXI = 0x10;
        const int ETX_CSR_TXI_OFFSET = 4;
        const int ETX_CSR_TXI_RESET = 0x0;
        const XDB::REG_MASK_TYPE ETX_CSR_PLLCK = 0x8;
        const int ETX_CSR_PLLCK_OFFSET = 3;
        const XDB::REG_MASK_TYPE ETX_CSR_SRC_WE = 0x4;
        const int ETX_CSR_SRC_WE_OFFSET = 2;
        const XDB::REG_MASK_TYPE ETX_CSR_SRC = 0x3;
        const int ETX_CSR_SRC_OFFSET = 0;
        const int ETX_CSR_SRC_RESET = 0x1;
        // Definitions for CPI_Seg0_Event::ERX_CSR
        const XDB::REG_ADDR_TYPE ERX_CSR = 0x204;
        const XDB::REG_MASK_TYPE ERX_CSR_RXD = 0xfc000000L;
        const int ERX_CSR_RXD_OFFSET = 26;
        const XDB::REG_MASK_TYPE ERX_CSR_LP_WE = 0x2000000;
        const int ERX_CSR_LP_WE_OFFSET = 25;
        const XDB::REG_MASK_TYPE ERX_CSR_LP = 0x1000000;
        const int ERX_CSR_LP_OFFSET = 24;
        const int ERX_CSR_LP_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_CSR_RPHS_WE = 0x800000;
        const int ERX_CSR_RPHS_WE_OFFSET = 23;
        const XDB::REG_MASK_TYPE ERX_CSR_RPHS = 0x600000;
        const int ERX_CSR_RPHS_OFFSET = 21;
        const int ERX_CSR_RPHS_RESET = 0x1;
        const XDB::REG_MASK_TYPE ERX_CSR_SM = 0x1f0000;
        const int ERX_CSR_SM_OFFSET = 16;
        const int ERX_CSR_SM_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_CSR_PLLEN_WE = 0x8000;
        const int ERX_CSR_PLLEN_WE_OFFSET = 15;
        const XDB::REG_MASK_TYPE ERX_CSR_PLLEN = 0x4000;
        const int ERX_CSR_PLLEN_OFFSET = 14;
        const int ERX_CSR_PLLEN_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_CSR_EN_WE = 0x2000;
        const int ERX_CSR_EN_WE_OFFSET = 13;
        const XDB::REG_MASK_TYPE ERX_CSR_EN = 0x1000;
        const int ERX_CSR_EN_OFFSET = 12;
        const int ERX_CSR_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_CSR_CHKR_WE = 0x800;
        const int ERX_CSR_CHKR_WE_OFFSET = 11;
        const XDB::REG_MASK_TYPE ERX_CSR_CHKR_SOE = 0x400;
        const int ERX_CSR_CHKR_SOE_OFFSET = 10;
        const int ERX_CSR_CHKR_SOE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_CSR_CHKR = 0x300;
        const int ERX_CSR_CHKR_OFFSET = 8;
        const int ERX_CSR_CHKR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_CSR_CHKERR = 0x80;
        const int ERX_CSR_CHKERR_OFFSET = 7;
        const int ERX_CSR_CHKERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_CSR_APEND = 0x40;
        const int ERX_CSR_APEND_OFFSET = 6;
        const int ERX_CSR_APEND_RESET = 0x1;
        const XDB::REG_MASK_TYPE ERX_CSR_ABUSY = 0x20;
        const int ERX_CSR_ABUSY_OFFSET = 5;
        const int ERX_CSR_ABUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_CSR_ADONE = 0x10;
        const int ERX_CSR_ADONE_OFFSET = 4;
        const int ERX_CSR_ADONE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_CSR_AULCK = 0x8;
        const int ERX_CSR_AULCK_OFFSET = 3;
        const XDB::REG_MASK_TYPE ERX_CSR_ALCK = 0x4;
        const int ERX_CSR_ALCK_OFFSET = 2;
        const int ERX_CSR_ALCK_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_CSR_AERR = 0x2;
        const int ERX_CSR_AERR_OFFSET = 1;
        const int ERX_CSR_AERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_CSR_LNKERR = 0x1;
        const int ERX_CSR_LNKERR_OFFSET = 0;
        const int ERX_CSR_LNKERR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EMSYNC_OP
        const XDB::REG_ADDR_TYPE EMSYNC_OP = 0x208;
        const XDB::REG_MASK_TYPE EMSYNC_OP_LMSYNC = 0x10000000;
        const int EMSYNC_OP_LMSYNC_OFFSET = 28;
        const XDB::REG_MASK_TYPE EMSYNC_OP_LAST = 0xfff0000;
        const int EMSYNC_OP_LAST_OFFSET = 16;
        const XDB::REG_MASK_TYPE EMSYNC_OP_DAT_WE = 0x1000;
        const int EMSYNC_OP_DAT_WE_OFFSET = 12;
        const XDB::REG_MASK_TYPE EMSYNC_OP_DAT = 0xfff;
        const int EMSYNC_OP_DAT_OFFSET = 0;
        const int EMSYNC_OP_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_SOC
        const XDB::REG_ADDR_TYPE ERX_SOC = 0x20c;
        const XDB::REG_MASK_TYPE ERX_SOC_DAT = 0x3ff;
        const int ERX_SOC_DAT_OFFSET = 0;
        const int ERX_SOC_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_ECTR
        const XDB::REG_ADDR_TYPE ERX_ECTR = 0x210;
        const XDB::REG_MASK_TYPE ERX_ECTR_OVF = 0x400;
        const int ERX_ECTR_OVF_OFFSET = 10;
        const int ERX_ECTR_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_ECTR_DAT = 0x3ff;
        const int ERX_ECTR_DAT_OFFSET = 0;
        const int ERX_ECTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_EDAT
        const XDB::REG_ADDR_TYPE ERX_EDAT = 0x214;
        const XDB::REG_MASK_TYPE ERX_EDAT_EXP = 0x3ffff000;
        const int ERX_EDAT_EXP_OFFSET = 12;
        const int ERX_EDAT_EXP_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERX_EDAT_ACT = 0xff;
        const int ERX_EDAT_ACT_OFFSET = 0;
        const int ERX_EDAT_ACT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETST_CSR
        const XDB::REG_ADDR_TYPE ETST_CSR = 0x218;
        const XDB::REG_MASK_TYPE ETST_CSR_FRC_ERR_WE = 0x8;
        const int ETST_CSR_FRC_ERR_WE_OFFSET = 3;
        const XDB::REG_MASK_TYPE ETST_CSR_FRC_ERR = 0x4;
        const int ETST_CSR_FRC_ERR_OFFSET = 2;
        const int ETST_CSR_FRC_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ETST_CSR_START_WE = 0x2;
        const int ETST_CSR_START_WE_OFFSET = 1;
        const XDB::REG_MASK_TYPE ETST_CSR_START = 0x1;
        const int ETST_CSR_START_OFFSET = 0;
        const int ETST_CSR_START_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETPRBS
        const XDB::REG_ADDR_TYPE ETPRBS = 0x21c;
        const XDB::REG_MASK_TYPE ETPRBS_PAT = 0x3ffff;
        const int ETPRBS_PAT_OFFSET = 0;
        const int ETPRBS_PAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETFRCERR
        const XDB::REG_ADDR_TYPE ETFRCERR = 0x220;
        const XDB::REG_MASK_TYPE ETFRCERR_DAT = 0x3ffff;
        const int ETFRCERR_DAT_OFFSET = 0;
        const int ETFRCERR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETFRCXOR
        const XDB::REG_ADDR_TYPE ETFRCXOR = 0x224;
        const XDB::REG_MASK_TYPE ETFRCXOR_DAT = 0x3ffff;
        const int ETFRCXOR_DAT_OFFSET = 0;
        const int ETFRCXOR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ELOGTRG
        const XDB::REG_ADDR_TYPE ELOGTRG = 0x228;
        const XDB::REG_MASK_TYPE ELOGTRG_TRG = 0x800000;
        const int ELOGTRG_TRG_OFFSET = 23;
        const XDB::REG_MASK_TYPE ELOGTRG_TRGT_WE = 0x400000;
        const int ELOGTRG_TRGT_WE_OFFSET = 22;
        const XDB::REG_MASK_TYPE ELOGTRG_TRGT_EN = 0x200000;
        const int ELOGTRG_TRGT_EN_OFFSET = 21;
        const int ELOGTRG_TRGT_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE ELOGTRG_TRGR_EN = 0x100000;
        const int ELOGTRG_TRGR_EN_OFFSET = 20;
        const int ELOGTRG_TRGR_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE ELOGTRG_NOP_WE = 0x80000;
        const int ELOGTRG_NOP_WE_OFFSET = 19;
        const XDB::REG_MASK_TYPE ELOGTRG_NOP = 0x40000;
        const int ELOGTRG_NOP_OFFSET = 18;
        const int ELOGTRG_NOP_RESET = 0x0;
        const XDB::REG_MASK_TYPE ELOGTRG_CRC = 0x20000;
        const int ELOGTRG_CRC_OFFSET = 17;
        const int ELOGTRG_CRC_RESET = 0x0;
        const XDB::REG_MASK_TYPE ELOGTRG_CP_SZ_WE = 0x10000;
        const int ELOGTRG_CP_SZ_WE_OFFSET = 16;
        const XDB::REG_MASK_TYPE ELOGTRG_CP_SZ = 0x3fe0;
        const int ELOGTRG_CP_SZ_OFFSET = 5;
        const int ELOGTRG_CP_SZ_RESET = 0x0;
        const XDB::REG_MASK_TYPE ELOGTRG_SEL_WE = 0x10;
        const int ELOGTRG_SEL_WE_OFFSET = 4;
        const XDB::REG_MASK_TYPE ELOGTRG_GBL = 0x8;
        const int ELOGTRG_GBL_OFFSET = 3;
        const int ELOGTRG_GBL_RESET = 0x0;
        const XDB::REG_MASK_TYPE ELOGTRG_SEL = 0x4;
        const int ELOGTRG_SEL_OFFSET = 2;
        const int ELOGTRG_SEL_RESET = 0x0;
        const XDB::REG_MASK_TYPE ELOGTRG_EN_WE = 0x2;
        const int ELOGTRG_EN_WE_OFFSET = 1;
        const XDB::REG_MASK_TYPE ELOGTRG_EN = 0x1;
        const int ELOGTRG_EN_OFFSET = 0;
        const int ELOGTRG_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Event::ELTRG_HO
        const XDB::REG_ADDR_TYPE ELTRG_HO = 0x230;
        const XDB::REG_MASK_TYPE ELTRG_HO_TCTR = 0xffff0000L;
        const int ELTRG_HO_TCTR_OFFSET = 16;
        const int ELTRG_HO_TCTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ELTRG_HO_TVAL = 0xffff;
        const int ELTRG_HO_TVAL_OFFSET = 0;
        const int ELTRG_HO_TVAL_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOG
        const XDB::REG_ADDR_TYPE ERXLOG = 0x238;
        const XDB::REG_MASK_TYPE ERXLOG_DAT = 0xffffffffL;
        const int ERXLOG_DAT_OFFSET = 0;
        const int ERXLOG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOG_P
        const XDB::REG_ADDR_TYPE ERXLOG_P = 0x23c;
        const XDB::REG_MASK_TYPE ERXLOG_P_WADR_WE = 0x80000000L;
        const int ERXLOG_P_WADR_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE ERXLOG_P_WADR = 0x1ff0000;
        const int ERXLOG_P_WADR_OFFSET = 16;
        const int ERXLOG_P_WADR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ERXLOG_P_ADR_WE = 0x8000;
        const int ERXLOG_P_ADR_WE_OFFSET = 15;
        const XDB::REG_MASK_TYPE ERXLOG_P_ADR = 0x3ff;
        const int ERXLOG_P_ADR_OFFSET = 0;
        const int ERXLOG_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOGFTR
        const XDB::REG_ADDR_TYPE ERXLOGFTR = 0x240;
        const XDB::REG_MASK_TYPE ERXLOGFTR_DAT = 0x1fffff;
        const int ERXLOGFTR_DAT_OFFSET = 0;
        const int ERXLOGFTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLTRG
        const XDB::REG_ADDR_TYPE ERXLTRG = 0x244;
        const XDB::REG_MASK_TYPE ERXLTRG_DAT = 0x1fffff;
        const int ERXLTRG_DAT_OFFSET = 0;
        const int ERXLTRG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLTMSK
        const XDB::REG_ADDR_TYPE ERXLTMSK = 0x248;
        const XDB::REG_MASK_TYPE ERXLTMSK_DAT = 0x1fffff;
        const int ERXLTMSK_DAT_OFFSET = 0;
        const int ERXLTMSK_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOG
        const XDB::REG_ADDR_TYPE ETXLOG = 0x250;
        const XDB::REG_MASK_TYPE ETXLOG_DAT = 0xffffffffL;
        const int ETXLOG_DAT_OFFSET = 0;
        const int ETXLOG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOG_P
        const XDB::REG_ADDR_TYPE ETXLOG_P = 0x254;
        const XDB::REG_MASK_TYPE ETXLOG_P_WADR_WE = 0x80000000L;
        const int ETXLOG_P_WADR_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE ETXLOG_P_WADR = 0x1ff0000;
        const int ETXLOG_P_WADR_OFFSET = 16;
        const int ETXLOG_P_WADR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ETXLOG_P_ADR_WE = 0x8000;
        const int ETXLOG_P_ADR_WE_OFFSET = 15;
        const XDB::REG_MASK_TYPE ETXLOG_P_ADR = 0x3ff;
        const int ETXLOG_P_ADR_OFFSET = 0;
        const int ETXLOG_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOGFTR
        const XDB::REG_ADDR_TYPE ETXLOGFTR = 0x258;
        const XDB::REG_MASK_TYPE ETXLOGFTR_DAT = 0xfffff;
        const int ETXLOGFTR_DAT_OFFSET = 0;
        const int ETXLOGFTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLTRG
        const XDB::REG_ADDR_TYPE ETXLTRG = 0x25c;
        const XDB::REG_MASK_TYPE ETXLTRG_DAT = 0xfffff;
        const int ETXLTRG_DAT_OFFSET = 0;
        const int ETXLTRG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLTMSK
        const XDB::REG_ADDR_TYPE ETXLTMSK = 0x260;
        const XDB::REG_MASK_TYPE ETXLTMSK_DAT = 0xfffff;
        const int ETXLTMSK_DAT_OFFSET = 0;
        const int ETXLTMSK_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV1DBG
        const XDB::REG_ADDR_TYPE EV1DBG = 0x264;
        const XDB::REG_MASK_TYPE EV1DBG_ALGN_EN = 0x80000000L;
        const int EV1DBG_ALGN_EN_OFFSET = 31;
        const int EV1DBG_ALGN_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE EV1DBG_FRC_WE = 0x40000000;
        const int EV1DBG_FRC_WE_OFFSET = 30;
        const XDB::REG_MASK_TYPE EV1DBG_FRC = 0x20000000;
        const int EV1DBG_FRC_OFFSET = 29;
        const int EV1DBG_FRC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EV1DBG_XDAT = 0x1f800000;
        const int EV1DBG_XDAT_OFFSET = 23;
        const XDB::REG_MASK_TYPE EV1DBG_FAIL = 0x300000;
        const int EV1DBG_FAIL_OFFSET = 20;
        const XDB::REG_MASK_TYPE EV1DBG_OPC = 0xf0000;
        const int EV1DBG_OPC_OFFSET = 16;
        const XDB::REG_MASK_TYPE EV1DBG_OPR = 0xff00;
        const int EV1DBG_OPR_OFFSET = 8;
        const XDB::REG_MASK_TYPE EV1DBG_EV = 0xff;
        const int EV1DBG_EV_OFFSET = 0;
        const int EV1DBG_EV_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV2DBG
        const XDB::REG_ADDR_TYPE EV2DBG = 0x268;
        const XDB::REG_MASK_TYPE EV2DBG_ALGN_EN = 0x80000000L;
        const int EV2DBG_ALGN_EN_OFFSET = 31;
        const int EV2DBG_ALGN_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE EV2DBG_FRC_WE = 0x40000000;
        const int EV2DBG_FRC_WE_OFFSET = 30;
        const XDB::REG_MASK_TYPE EV2DBG_FRC = 0x20000000;
        const int EV2DBG_FRC_OFFSET = 29;
        const int EV2DBG_FRC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EV2DBG_XDAT = 0x1f800000;
        const int EV2DBG_XDAT_OFFSET = 23;
        const XDB::REG_MASK_TYPE EV2DBG_FAIL = 0x300000;
        const int EV2DBG_FAIL_OFFSET = 20;
        const XDB::REG_MASK_TYPE EV2DBG_OPC = 0xf0000;
        const int EV2DBG_OPC_OFFSET = 16;
        const XDB::REG_MASK_TYPE EV2DBG_OPR = 0xff00;
        const int EV2DBG_OPR_OFFSET = 8;
        const XDB::REG_MASK_TYPE EV2DBG_EV = 0xff;
        const int EV2DBG_EV_OFFSET = 0;
        const int EV2DBG_EV_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::RTC
        const XDB::REG_ADDR_TYPE RTC = 0x26c;
        const XDB::REG_MASK_TYPE RTC_DAT = 0xfffff;
        const int RTC_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::ERTC
        const XDB::REG_ADDR_TYPE ERTC = 0x270;
        const XDB::REG_MASK_TYPE ERTC_DAT = 0x3ffffff;
        const int ERTC_DAT_OFFSET = 0;
      // End Module CPI_Seg0_Event
      // Begin Module CPI_Seg0_Debug
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CSR
        const XDB::REG_ADDR_TYPE IPP_LOG_CSR = 0x300;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK_WE = 0x80000000L;
        const int IPP_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        const int IPP_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK34 = 0x30000000;
        const int IPP_LOG_CSR_BAR_MSK34_OFFSET = 28;
        const int IPP_LOG_CSR_BAR_MSK34_RESET = 0x3;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK = 0xe000000;
        const int IPP_LOG_CSR_BAR_MSK_OFFSET = 25;
        const int IPP_LOG_CSR_BAR_MSK_RESET = 0x7;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP_WE = 0x1000000;
        const int IPP_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        const int IPP_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP34 = 0x600000;
        const int IPP_LOG_CSR_BAR_CMP34_OFFSET = 21;
        const int IPP_LOG_CSR_BAR_CMP34_RESET = 0x3;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP = 0x1c0000;
        const int IPP_LOG_CSR_BAR_CMP_OFFSET = 18;
        const int IPP_LOG_CSR_BAR_CMP_RESET = 0x7;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_SIZE_WE = 0x20000;
        const int IPP_LOG_CSR_SIZE_WE_OFFSET = 17;
        const int IPP_LOG_CSR_SIZE_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_SIZE = 0x1fe0;
        const int IPP_LOG_CSR_SIZE_OFFSET = 5;
        const int IPP_LOG_CSR_SIZE_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_TRIG_WE = 0x10;
        const int IPP_LOG_CSR_TRIG_WE_OFFSET = 4;
        const int IPP_LOG_CSR_TRIG_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_GBL = 0x8;
        const int IPP_LOG_CSR_GBL_OFFSET = 3;
        const int IPP_LOG_CSR_GBL_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_SEL = 0x4;
        const int IPP_LOG_CSR_SEL_OFFSET = 2;
        const int IPP_LOG_CSR_SEL_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_EN_WE = 0x2;
        const int IPP_LOG_CSR_EN_WE_OFFSET = 1;
        const int IPP_LOG_CSR_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_CSR_EN = 0x1;
        const int IPP_LOG_CSR_EN_OFFSET = 0;
        const int IPP_LOG_CSR_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_FILT
        const XDB::REG_ADDR_TYPE IPP_LOG_FILT = 0x304;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR_WE = 0x8000;
        const int IPP_LOG_FILT_BAR_WE_OFFSET = 15;
        const int IPP_LOG_FILT_BAR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR34 = 0x3000;
        const int IPP_LOG_FILT_BAR34_OFFSET = 12;
        const int IPP_LOG_FILT_BAR34_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR = 0xe00;
        const int IPP_LOG_FILT_BAR_OFFSET = 9;
        const int IPP_LOG_FILT_BAR_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_TYPE_EN_WE = 0x100;
        const int IPP_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        const int IPP_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_CPLD_EN = 0x80;
        const int IPP_LOG_FILT_CPLD_EN_OFFSET = 7;
        const int IPP_LOG_FILT_CPLD_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_CPL_EN = 0x40;
        const int IPP_LOG_FILT_CPL_EN_OFFSET = 6;
        const int IPP_LOG_FILT_CPL_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_MW64_EN = 0x20;
        const int IPP_LOG_FILT_MW64_EN_OFFSET = 5;
        const int IPP_LOG_FILT_MW64_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_MW32_EN = 0x10;
        const int IPP_LOG_FILT_MW32_EN_OFFSET = 4;
        const int IPP_LOG_FILT_MW32_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_MR64_EN = 0x8;
        const int IPP_LOG_FILT_MR64_EN_OFFSET = 3;
        const int IPP_LOG_FILT_MR64_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_MR32_EN = 0x4;
        const int IPP_LOG_FILT_MR32_EN_OFFSET = 2;
        const int IPP_LOG_FILT_MR32_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_EN_WE = 0x2;
        const int IPP_LOG_FILT_EN_WE_OFFSET = 1;
        const int IPP_LOG_FILT_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_FILT_EN = 0x1;
        const int IPP_LOG_FILT_EN_OFFSET = 0;
        const int IPP_LOG_FILT_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP0
        const XDB::REG_ADDR_TYPE IPP_LOG_CMP0 = 0x308;
        const XDB::REG_MASK_TYPE IPP_LOG_CMP0_CMP = 0xffffffffL;
        const int IPP_LOG_CMP0_CMP_OFFSET = 0;
        const int IPP_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP1
        const XDB::REG_ADDR_TYPE IPP_LOG_CMP1 = 0x30c;
        const XDB::REG_MASK_TYPE IPP_LOG_CMP1_CMP = 0xffffffffL;
        const int IPP_LOG_CMP1_CMP_OFFSET = 0;
        const int IPP_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP2
        const XDB::REG_ADDR_TYPE IPP_LOG_CMP2 = 0x310;
        const XDB::REG_MASK_TYPE IPP_LOG_CMP2_CMP = 0xffffffffL;
        const int IPP_LOG_CMP2_CMP_OFFSET = 0;
        const int IPP_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP3
        const XDB::REG_ADDR_TYPE IPP_LOG_CMP3 = 0x314;
        const XDB::REG_MASK_TYPE IPP_LOG_CMP3_CMP = 0xffffffffL;
        const int IPP_LOG_CMP3_CMP_OFFSET = 0;
        const int IPP_LOG_CMP3_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK0
        const XDB::REG_ADDR_TYPE IPP_LOG_MSK0 = 0x318;
        const XDB::REG_MASK_TYPE IPP_LOG_MSK0_MSK = 0xffffffffL;
        const int IPP_LOG_MSK0_MSK_OFFSET = 0;
        const int IPP_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK1
        const XDB::REG_ADDR_TYPE IPP_LOG_MSK1 = 0x31c;
        const XDB::REG_MASK_TYPE IPP_LOG_MSK1_MSK = 0xffffffffL;
        const int IPP_LOG_MSK1_MSK_OFFSET = 0;
        const int IPP_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK2
        const XDB::REG_ADDR_TYPE IPP_LOG_MSK2 = 0x320;
        const XDB::REG_MASK_TYPE IPP_LOG_MSK2_MSK = 0xffffffffL;
        const int IPP_LOG_MSK2_MSK_OFFSET = 0;
        const int IPP_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK3
        const XDB::REG_ADDR_TYPE IPP_LOG_MSK3 = 0x324;
        const XDB::REG_MASK_TYPE IPP_LOG_MSK3_MSK = 0xffffffffL;
        const int IPP_LOG_MSK3_MSK_OFFSET = 0;
        const int IPP_LOG_MSK3_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_PTR
        const XDB::REG_ADDR_TYPE IPP_LOG_PTR = 0x328;
        const XDB::REG_MASK_TYPE IPP_LOG_PTR_WADR_WE = 0x80000000L;
        const int IPP_LOG_PTR_WADR_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE IPP_LOG_PTR_WADR = 0x1ff0000;
        const int IPP_LOG_PTR_WADR_OFFSET = 16;
        const int IPP_LOG_PTR_WADR_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_LOG_PTR_RADR_WE = 0x8000;
        const int IPP_LOG_PTR_RADR_WE_OFFSET = 15;
        const XDB::REG_MASK_TYPE IPP_LOG_PTR_RADR = 0x7ff;
        const int IPP_LOG_PTR_RADR_OFFSET = 0;
        const int IPP_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_RDAT
        const XDB::REG_ADDR_TYPE IPP_LOG_RDAT = 0x330;
        const XDB::REG_MASK_TYPE IPP_LOG_RDAT_DATA = 0xffffffffL;
        const int IPP_LOG_RDAT_DATA_OFFSET = 0;
        const int IPP_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_PKT_ERR
        const XDB::REG_ADDR_TYPE IPP_PKT_ERR = 0x334;
        const XDB::REG_MASK_TYPE IPP_PKT_ERR_BYTE = 0x20;
        const int IPP_PKT_ERR_BYTE_OFFSET = 5;
        const int IPP_PKT_ERR_BYTE_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_PKT_ERR_TYPE = 0x10;
        const int IPP_PKT_ERR_TYPE_OFFSET = 4;
        const int IPP_PKT_ERR_TYPE_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_PKT_ERR_POIS = 0x8;
        const int IPP_PKT_ERR_POIS_OFFSET = 3;
        const int IPP_PKT_ERR_POIS_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_PKT_ERR_LEN = 0x4;
        const int IPP_PKT_ERR_LEN_OFFSET = 2;
        const int IPP_PKT_ERR_LEN_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_PKT_ERR_FRM = 0x2;
        const int IPP_PKT_ERR_FRM_OFFSET = 1;
        const int IPP_PKT_ERR_FRM_RESET = 0x0;
        const XDB::REG_MASK_TYPE IPP_PKT_ERR_PCIE = 0x1;
        const int IPP_PKT_ERR_PCIE_OFFSET = 0;
        const int IPP_PKT_ERR_PCIE_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CSR
        const XDB::REG_ADDR_TYPE OPA_LOG_CSR = 0x338;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MSK_WE = 0x80000000L;
        const int OPA_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        const int OPA_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK34 = 0x30000000;
        const int OPA_LOG_CSR_BAR_MASK34_OFFSET = 28;
        const int OPA_LOG_CSR_BAR_MASK34_RESET = 0x3;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK = 0xe000000;
        const int OPA_LOG_CSR_BAR_MASK_OFFSET = 25;
        const int OPA_LOG_CSR_BAR_MASK_RESET = 0x7;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP_WE = 0x1000000;
        const int OPA_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        const int OPA_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP34 = 0x600000;
        const int OPA_LOG_CSR_BAR_CMP34_OFFSET = 21;
        const int OPA_LOG_CSR_BAR_CMP34_RESET = 0x3;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP = 0x1c0000;
        const int OPA_LOG_CSR_BAR_CMP_OFFSET = 18;
        const int OPA_LOG_CSR_BAR_CMP_RESET = 0x7;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_SIZE_WE = 0x20000;
        const int OPA_LOG_CSR_SIZE_WE_OFFSET = 17;
        const int OPA_LOG_CSR_SIZE_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_SIZE = 0x1fe0;
        const int OPA_LOG_CSR_SIZE_OFFSET = 5;
        const int OPA_LOG_CSR_SIZE_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_TRIG_WE = 0x10;
        const int OPA_LOG_CSR_TRIG_WE_OFFSET = 4;
        const int OPA_LOG_CSR_TRIG_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_GBL = 0x8;
        const int OPA_LOG_CSR_GBL_OFFSET = 3;
        const int OPA_LOG_CSR_GBL_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_SEL = 0x4;
        const int OPA_LOG_CSR_SEL_OFFSET = 2;
        const int OPA_LOG_CSR_SEL_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_EN_WE = 0x2;
        const int OPA_LOG_CSR_EN_WE_OFFSET = 1;
        const int OPA_LOG_CSR_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_CSR_EN = 0x1;
        const int OPA_LOG_CSR_EN_OFFSET = 0;
        const int OPA_LOG_CSR_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_FILT
        const XDB::REG_ADDR_TYPE OPA_LOG_FILT = 0x33c;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR_WE = 0x8000;
        const int OPA_LOG_FILT_BAR_WE_OFFSET = 15;
        const int OPA_LOG_FILT_BAR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR34 = 0x3000;
        const int OPA_LOG_FILT_BAR34_OFFSET = 12;
        const int OPA_LOG_FILT_BAR34_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR = 0xe00;
        const int OPA_LOG_FILT_BAR_OFFSET = 9;
        const int OPA_LOG_FILT_BAR_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_TYPE_EN_WE = 0x100;
        const int OPA_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        const int OPA_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_CPLD_EN = 0x80;
        const int OPA_LOG_FILT_CPLD_EN_OFFSET = 7;
        const int OPA_LOG_FILT_CPLD_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_CPL_EN = 0x40;
        const int OPA_LOG_FILT_CPL_EN_OFFSET = 6;
        const int OPA_LOG_FILT_CPL_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_MW64_EN = 0x20;
        const int OPA_LOG_FILT_MW64_EN_OFFSET = 5;
        const int OPA_LOG_FILT_MW64_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_MW32_EN = 0x10;
        const int OPA_LOG_FILT_MW32_EN_OFFSET = 4;
        const int OPA_LOG_FILT_MW32_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_MR64_EN = 0x8;
        const int OPA_LOG_FILT_MR64_EN_OFFSET = 3;
        const int OPA_LOG_FILT_MR64_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_MR32_EN = 0x4;
        const int OPA_LOG_FILT_MR32_EN_OFFSET = 2;
        const int OPA_LOG_FILT_MR32_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_CAP_EN_WE = 0x2;
        const int OPA_LOG_FILT_CAP_EN_WE_OFFSET = 1;
        const int OPA_LOG_FILT_CAP_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_FILT_CAP_EN = 0x1;
        const int OPA_LOG_FILT_CAP_EN_OFFSET = 0;
        const int OPA_LOG_FILT_CAP_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP0
        const XDB::REG_ADDR_TYPE OPA_LOG_CMP0 = 0x340;
        const XDB::REG_MASK_TYPE OPA_LOG_CMP0_CMP = 0xffffffffL;
        const int OPA_LOG_CMP0_CMP_OFFSET = 0;
        const int OPA_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP1
        const XDB::REG_ADDR_TYPE OPA_LOG_CMP1 = 0x344;
        const XDB::REG_MASK_TYPE OPA_LOG_CMP1_CMP = 0xffffffffL;
        const int OPA_LOG_CMP1_CMP_OFFSET = 0;
        const int OPA_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP2
        const XDB::REG_ADDR_TYPE OPA_LOG_CMP2 = 0x348;
        const XDB::REG_MASK_TYPE OPA_LOG_CMP2_CMP = 0xffffffffL;
        const int OPA_LOG_CMP2_CMP_OFFSET = 0;
        const int OPA_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP3
        const XDB::REG_ADDR_TYPE OPA_LOG_CMP3 = 0x34c;
        const XDB::REG_MASK_TYPE OPA_LOG_CMP3_CMP = 0xffffffffL;
        const int OPA_LOG_CMP3_CMP_OFFSET = 0;
        const int OPA_LOG_CMP3_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK0
        const XDB::REG_ADDR_TYPE OPA_LOG_MSK0 = 0x350;
        const XDB::REG_MASK_TYPE OPA_LOG_MSK0_MSK = 0xffffffffL;
        const int OPA_LOG_MSK0_MSK_OFFSET = 0;
        const int OPA_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK1
        const XDB::REG_ADDR_TYPE OPA_LOG_MSK1 = 0x354;
        const XDB::REG_MASK_TYPE OPA_LOG_MSK1_MSK = 0xffffffffL;
        const int OPA_LOG_MSK1_MSK_OFFSET = 0;
        const int OPA_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK2
        const XDB::REG_ADDR_TYPE OPA_LOG_MSK2 = 0x358;
        const XDB::REG_MASK_TYPE OPA_LOG_MSK2_MSK = 0xffffffffL;
        const int OPA_LOG_MSK2_MSK_OFFSET = 0;
        const int OPA_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK3
        const XDB::REG_ADDR_TYPE OPA_LOG_MSK3 = 0x35c;
        const XDB::REG_MASK_TYPE OPA_LOG_MSK3_MSK = 0xffffffffL;
        const int OPA_LOG_MSK3_MSK_OFFSET = 0;
        const int OPA_LOG_MSK3_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_PTR
        const XDB::REG_ADDR_TYPE OPA_LOG_PTR = 0x360;
        const XDB::REG_MASK_TYPE OPA_LOG_PTR_WADR_WE = 0x80000000L;
        const int OPA_LOG_PTR_WADR_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE OPA_LOG_PTR_WADR = 0x1ff0000;
        const int OPA_LOG_PTR_WADR_OFFSET = 16;
        const int OPA_LOG_PTR_WADR_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_LOG_PTR_RADR_WE = 0x8000;
        const int OPA_LOG_PTR_RADR_WE_OFFSET = 15;
        const XDB::REG_MASK_TYPE OPA_LOG_PTR_RADR = 0x7ff;
        const int OPA_LOG_PTR_RADR_OFFSET = 0;
        const int OPA_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_RDAT
        const XDB::REG_ADDR_TYPE OPA_LOG_RDAT = 0x368;
        const XDB::REG_MASK_TYPE OPA_LOG_RDAT_DATA = 0xffffffffL;
        const int OPA_LOG_RDAT_DATA_OFFSET = 0;
        const int OPA_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_PKT_ERR
        const XDB::REG_ADDR_TYPE OPA_PKT_ERR = 0x36c;
        const XDB::REG_MASK_TYPE OPA_PKT_ERR_CRDCNT = 0x3ff00;
        const int OPA_PKT_ERR_CRDCNT_OFFSET = 8;
        const int OPA_PKT_ERR_CRDCNT_RESET = 0x230;
        const XDB::REG_MASK_TYPE OPA_PKT_ERR_CRED = 0x8;
        const int OPA_PKT_ERR_CRED_OFFSET = 3;
        const int OPA_PKT_ERR_CRED_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_PKT_ERR_LEN = 0x4;
        const int OPA_PKT_ERR_LEN_OFFSET = 2;
        const int OPA_PKT_ERR_LEN_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_PKT_ERR_ARB = 0x2;
        const int OPA_PKT_ERR_ARB_OFFSET = 1;
        const int OPA_PKT_ERR_ARB_RESET = 0x0;
        const XDB::REG_MASK_TYPE OPA_PKT_ERR_CMD = 0x1;
        const int OPA_PKT_ERR_CMD_OFFSET = 0;
        const int OPA_PKT_ERR_CMD_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_CSR
        const XDB::REG_ADDR_TYPE SQR_BIST_CSR = 0x370;
        const XDB::REG_MASK_TYPE SQR_BIST_CSR_ERR = 0x10;
        const int SQR_BIST_CSR_ERR_OFFSET = 4;
        const int SQR_BIST_CSR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SQR_BIST_CSR_DAT_SEL_WE = 0x8;
        const int SQR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        const int SQR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SQR_BIST_CSR_DAT_SEL = 0x6;
        const int SQR_BIST_CSR_DAT_SEL_OFFSET = 1;
        const int SQR_BIST_CSR_DAT_SEL_RESET = 0x0;
        const XDB::REG_MASK_TYPE SQR_BIST_CSR_START = 0x1;
        const int SQR_BIST_CSR_START_OFFSET = 0;
        const int SQR_BIST_CSR_START_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_DPTH
        const XDB::REG_ADDR_TYPE SQR_BIST_DPTH = 0x374;
        const XDB::REG_MASK_TYPE SQR_BIST_DPTH_DEPTH = 0x3ffffff;
        const int SQR_BIST_DPTH_DEPTH_OFFSET = 0;
        const int SQR_BIST_DPTH_DEPTH_RESET = 0x3fffffc;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_EADR
        const XDB::REG_ADDR_TYPE SQR_BIST_EADR = 0x378;
        const XDB::REG_MASK_TYPE SQR_BIST_EADR_ADDR = 0x3ffffff;
        const int SQR_BIST_EADR_ADDR_OFFSET = 0;
        const int SQR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_EDAT
        const XDB::REG_ADDR_TYPE SQR_BIST_EDAT = 0x37c;
        const XDB::REG_MASK_TYPE SQR_BIST_EDAT_BITS = 0xffffffffL;
        const int SQR_BIST_EDAT_BITS_OFFSET = 0;
        const int SQR_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_ERR
        const XDB::REG_ADDR_TYPE SQR_ERR = 0x380;
        const XDB::REG_MASK_TYPE SQR_ERR_S4_DLY = 0x800;
        const int SQR_ERR_S4_DLY_OFFSET = 11;
        const int SQR_ERR_S4_DLY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SQR_ERR_S3_DLY = 0x400;
        const int SQR_ERR_S3_DLY_OFFSET = 10;
        const int SQR_ERR_S3_DLY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SQR_ERR_S4_TIM = 0x200;
        const int SQR_ERR_S4_TIM_OFFSET = 9;
        const int SQR_ERR_S4_TIM_RESET = 0x0;
        const XDB::REG_MASK_TYPE SQR_ERR_S3_TIM = 0x100;
        const int SQR_ERR_S3_TIM_OFFSET = 8;
        const int SQR_ERR_S3_TIM_RESET = 0x0;
        const XDB::REG_MASK_TYPE SQR_ERR_PLL_LCK = 0x10;
        const int SQR_ERR_PLL_LCK_OFFSET = 4;
        const int SQR_ERR_PLL_LCK_RESET = 0x0;
        const XDB::REG_MASK_TYPE SQR_ERR_S2_DLY = 0x8;
        const int SQR_ERR_S2_DLY_OFFSET = 3;
        const int SQR_ERR_S2_DLY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SQR_ERR_S1_DLY = 0x4;
        const int SQR_ERR_S1_DLY_OFFSET = 2;
        const int SQR_ERR_S1_DLY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SQR_ERR_S2_TIM = 0x2;
        const int SQR_ERR_S2_TIM_OFFSET = 1;
        const int SQR_ERR_S2_TIM_RESET = 0x0;
        const XDB::REG_MASK_TYPE SQR_ERR_S1_TIM = 0x1;
        const int SQR_ERR_S1_TIM_OFFSET = 0;
        const int SQR_ERR_S1_TIM_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_CSR_ADR
        const XDB::REG_ADDR_TYPE SQR_CSR_ADR = 0x384;
        const XDB::REG_MASK_TYPE SQR_CSR_ADR_ADDR = 0xffff;
        const int SQR_CSR_ADR_ADDR_OFFSET = 0;
        const int SQR_CSR_ADR_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_CSR_DAT
        const XDB::REG_ADDR_TYPE SQR_CSR_DAT = 0x388;
        const XDB::REG_MASK_TYPE SQR_CSR_DAT_BITS = 0xffffffffL;
        const int SQR_CSR_DAT_BITS_OFFSET = 0;
        const int SQR_CSR_DAT_BITS_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_SG0_DPADR
        const XDB::REG_ADDR_TYPE SQR_SG0_DPADR = 0x3f0;
        const XDB::REG_MASK_TYPE SQR_SG0_DPADR_ADR = 0x1ffffff;
        const int SQR_SG0_DPADR_ADR_OFFSET = 0;
        const int SQR_SG0_DPADR_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_SG0_DPDAT
        const XDB::REG_ADDR_TYPE SQR_SG0_DPDAT = 0x3f4;
        const XDB::REG_MASK_TYPE SQR_SG0_DPDAT_DATA = 0xffffffffL;
        const int SQR_SG0_DPDAT_DATA_OFFSET = 0;
        const int SQR_SG0_DPDAT_DATA_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::SEG0STATS_MAXIOCTR
        const XDB::REG_ADDR_TYPE SEG0STATS_MAXIOCTR = 0x3fc;
        const XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_RESET = 0x80000000L;
        const int SEG0STATS_MAXIOCTR_SGS_RESET_OFFSET = 31;
        const int SEG0STATS_MAXIOCTR_SGS_RESET_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR = 0x3ff0000;
        const int SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR_OFFSET = 16;
        const int SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_INFWRDCTR = 0x7ff;
        const int SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_OFFSET = 0;
        const int SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_RESET = 0x0;
      // End Module CPI_Seg0_Debug
      // Begin Module CPI_Seg0_Pg48_to_SegIF_pg0
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S1
        const XDB::REG_ADDR_TYPE TAGDELAY_S1 = 0x404;
        const XDB::REG_MASK_TYPE TAGDELAY_S1_RO_DAT = 0xffffffffL;
        const int TAGDELAY_S1_RO_DAT_OFFSET = 0;
        const int TAGDELAY_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S1
        const XDB::REG_ADDR_TYPE SEG_STATL_S1 = 0x408;
        const XDB::REG_MASK_TYPE SEG_STATL_S1_RO_DAT = 0xffffffffL;
        const int SEG_STATL_S1_RO_DAT_OFFSET = 0;
        const int SEG_STATL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S1
        const XDB::REG_ADDR_TYPE SEG_STATU_S1 = 0x40c;
        const XDB::REG_MASK_TYPE SEG_STATU_S1_RO_DAT = 0xffffffffL;
        const int SEG_STATU_S1_RO_DAT_OFFSET = 0;
        const int SEG_STATU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S1
        const XDB::REG_ADDR_TYPE SBUS_CTL_S1 = 0x410;
        const XDB::REG_MASK_TYPE SBUS_CTL_S1_RO_DAT = 0xffffffffL;
        const int SBUS_CTL_S1_RO_DAT_OFFSET = 0;
        const int SBUS_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S1
        const XDB::REG_ADDR_TYPE SBUS_STAT_S1 = 0x414;
        const XDB::REG_MASK_TYPE SBUS_STAT_S1_RO_DAT = 0xffffffffL;
        const int SBUS_STAT_S1_RO_DAT_OFFSET = 0;
        const int SBUS_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S1
        const XDB::REG_ADDR_TYPE DMA_CSR_S1 = 0x420;
        const XDB::REG_MASK_TYPE DMA_CSR_S1_RO_DAT = 0xffffffffL;
        const int DMA_CSR_S1_RO_DAT_OFFSET = 0;
        const int DMA_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S1
        const XDB::REG_ADDR_TYPE DMA_CPUL_S1 = 0x424;
        const XDB::REG_MASK_TYPE DMA_CPUL_S1_RO_DAT = 0xffffffffL;
        const int DMA_CPUL_S1_RO_DAT_OFFSET = 0;
        const int DMA_CPUL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S1
        const XDB::REG_ADDR_TYPE DMA_CPUU_S1 = 0x428;
        const XDB::REG_MASK_TYPE DMA_CPUU_S1_RO_DAT = 0xffffffffL;
        const int DMA_CPUU_S1_RO_DAT_OFFSET = 0;
        const int DMA_CPUU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S1
        const XDB::REG_ADDR_TYPE DSQ_CTL_S1 = 0x430;
        const XDB::REG_MASK_TYPE DSQ_CTL_S1_RO_DAT = 0xffffffffL;
        const int DSQ_CTL_S1_RO_DAT_OFFSET = 0;
        const int DSQ_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S1
        const XDB::REG_ADDR_TYPE DSQ_STAT_S1 = 0x434;
        const XDB::REG_MASK_TYPE DSQ_STAT_S1_RO_DAT = 0xffffffffL;
        const int DSQ_STAT_S1_RO_DAT_OFFSET = 0;
        const int DSQ_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S1
        const XDB::REG_ADDR_TYPE DSQ_BASE_S1 = 0x438;
        const XDB::REG_MASK_TYPE DSQ_BASE_S1_RO_DAT = 0xffffffffL;
        const int DSQ_BASE_S1_RO_DAT_OFFSET = 0;
        const int DSQ_BASE_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S1
        const XDB::REG_ADDR_TYPE DSQ_MCTR_S1 = 0x43c;
        const XDB::REG_MASK_TYPE DSQ_MCTR_S1_RO_DAT = 0xffffffffL;
        const int DSQ_MCTR_S1_RO_DAT_OFFSET = 0;
        const int DSQ_MCTR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S1
        const XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S1 = 0x444;
        const XDB::REG_MASK_TYPE DSQ_MFIFO_P_S1_RO_DAT = 0xffffffffL;
        const int DSQ_MFIFO_P_S1_RO_DAT_OFFSET = 0;
        const int DSQ_MFIFO_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S1
        const XDB::REG_ADDR_TYPE DSQ_MEM_P_S1 = 0x44c;
        const XDB::REG_MASK_TYPE DSQ_MEM_P_S1_RO_DAT = 0xffffffffL;
        const int DSQ_MEM_P_S1_RO_DAT_OFFSET = 0;
        const int DSQ_MEM_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S1
        const XDB::REG_ADDR_TYPE STP_CSR_S1 = 0x458;
        const XDB::REG_MASK_TYPE STP_CSR_S1_RO_DAT = 0xffffffffL;
        const int STP_CSR_S1_RO_DAT_OFFSET = 0;
        const int STP_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S1
        const XDB::REG_ADDR_TYPE STP_INSTR_P_S1 = 0x454;
        const XDB::REG_MASK_TYPE STP_INSTR_P_S1_RO_DAT = 0xffffffffL;
        const int STP_INSTR_P_S1_RO_DAT_OFFSET = 0;
        const int STP_INSTR_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S1
        const XDB::REG_ADDR_TYPE JTAG_CSR_S1 = 0x460;
        const XDB::REG_MASK_TYPE JTAG_CSR_S1_RO_DAT = 0xffffffffL;
        const int JTAG_CSR_S1_RO_DAT_OFFSET = 0;
        const int JTAG_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S1
        const XDB::REG_ADDR_TYPE JTAG_WR_S1 = 0x464;
        const XDB::REG_MASK_TYPE JTAG_WR_S1_RO_DAT = 0xffffffffL;
        const int JTAG_WR_S1_RO_DAT_OFFSET = 0;
        const int JTAG_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S1
        const XDB::REG_ADDR_TYPE JTAG_RD0_S1 = 0x468;
        const XDB::REG_MASK_TYPE JTAG_RD0_S1_RO_DAT = 0xffffffffL;
        const int JTAG_RD0_S1_RO_DAT_OFFSET = 0;
        const int JTAG_RD0_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S1
        const XDB::REG_ADDR_TYPE JTAG_RD1_S1 = 0x46c;
        const XDB::REG_MASK_TYPE JTAG_RD1_S1_RO_DAT = 0xffffffffL;
        const int JTAG_RD1_S1_RO_DAT_OFFSET = 0;
        const int JTAG_RD1_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S1
        const XDB::REG_ADDR_TYPE EVDSQ_S1 = 0x4d0;
        const XDB::REG_MASK_TYPE EVDSQ_S1_RO_DAT = 0xffffffffL;
        const int EVDSQ_S1_RO_DAT_OFFSET = 0;
        const int EVDSQ_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S1
        const XDB::REG_ADDR_TYPE EVMAP_S1 = 0x4d4;
        const XDB::REG_MASK_TYPE EVMAP_S1_RO_DAT = 0xffffffffL;
        const int EVMAP_S1_RO_DAT_OFFSET = 0;
        const int EVMAP_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S1
        const XDB::REG_ADDR_TYPE EVGEN_S1 = 0x4d8;
        const XDB::REG_MASK_TYPE EVGEN_S1_RO_DAT = 0xffffffffL;
        const int EVGEN_S1_RO_DAT_OFFSET = 0;
        const int EVGEN_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg48_to_SegIF_pg0
      // Begin Module CPI_Seg0_Serial
        // Definitions for CPI_Seg0_Serial::I2C_CSR_S1
        const XDB::REG_ADDR_TYPE I2C_CSR_S1 = 0x470;
        const XDB::REG_MASK_TYPE I2C_CSR_S1_RO_DAT = 0xffffffffL;
        const int I2C_CSR_S1_RO_DAT_OFFSET = 0;
        const int I2C_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::I2C_WR_S1
        const XDB::REG_ADDR_TYPE I2C_WR_S1 = 0x474;
        const XDB::REG_MASK_TYPE I2C_WR_S1_RO_DAT = 0xffffffffL;
        const int I2C_WR_S1_RO_DAT_OFFSET = 0;
        const int I2C_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::I2C_RD_S1
        const XDB::REG_ADDR_TYPE I2C_RD_S1 = 0x478;
        const XDB::REG_MASK_TYPE I2C_RD_S1_RO_DAT = 0xffffffffL;
        const int I2C_RD_S1_RO_DAT_OFFSET = 0;
        const int I2C_RD_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_CSR_S1
        const XDB::REG_ADDR_TYPE SPI_CSR_S1 = 0x480;
        const XDB::REG_MASK_TYPE SPI_CSR_S1_RO_DAT = 0xffffffffL;
        const int SPI_CSR_S1_RO_DAT_OFFSET = 0;
        const int SPI_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_WR_S1
        const XDB::REG_ADDR_TYPE SPI_WR_S1 = 0x484;
        const XDB::REG_MASK_TYPE SPI_WR_S1_RO_DAT = 0xffffffffL;
        const int SPI_WR_S1_RO_DAT_OFFSET = 0;
        const int SPI_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_RD_S1
        const XDB::REG_ADDR_TYPE SPI_RD_S1 = 0x48c;
        const XDB::REG_MASK_TYPE SPI_RD_S1_RO_DAT = 0xffffffffL;
        const int SPI_RD_S1_RO_DAT_OFFSET = 0;
        const int SPI_RD_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Serial
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S1
        const XDB::REG_ADDR_TYPE MIR_MSKL_S1 = 0x500;
        const XDB::REG_MASK_TYPE MIR_MSKL_S1_DAT = 0xffffffffL;
        const int MIR_MSKL_S1_DAT_OFFSET = 0;
        const int MIR_MSKL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S1
        const XDB::REG_ADDR_TYPE MIR_MSKU_S1 = 0x504;
        const XDB::REG_MASK_TYPE MIR_MSKU_S1_DAT = 0xffffff;
        const int MIR_MSKU_S1_DAT_OFFSET = 0;
        const int MIR_MSKU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S1
        const XDB::REG_ADDR_TYPE ITR_POLL_S1 = 0x508;
        const XDB::REG_MASK_TYPE ITR_POLL_S1_DAT = 0xffffffffL;
        const int ITR_POLL_S1_DAT_OFFSET = 0;
        const int ITR_POLL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S1
        const XDB::REG_ADDR_TYPE ITR_POLU_S1 = 0x50c;
        const XDB::REG_MASK_TYPE ITR_POLU_S1_DAT = 0xffffff;
        const int ITR_POLU_S1_DAT_OFFSET = 0;
        const int ITR_POLU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S1
        const XDB::REG_ADDR_TYPE ITR_EDGL_S1 = 0x510;
        const XDB::REG_MASK_TYPE ITR_EDGL_S1_DAT = 0xffffffffL;
        const int ITR_EDGL_S1_DAT_OFFSET = 0;
        const int ITR_EDGL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S1
        const XDB::REG_ADDR_TYPE ITR_EDGU_S1 = 0x514;
        const XDB::REG_MASK_TYPE ITR_EDGU_S1_DAT = 0xffffff;
        const int ITR_EDGU_S1_DAT_OFFSET = 0;
        const int ITR_EDGU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S1
        const XDB::REG_ADDR_TYPE ITR_ENAL_S1 = 0x518;
        const XDB::REG_MASK_TYPE ITR_ENAL_S1_DAT = 0xffffffffL;
        const int ITR_ENAL_S1_DAT_OFFSET = 0;
        const int ITR_ENAL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S1
        const XDB::REG_ADDR_TYPE ITR_ENAU_S1 = 0x51c;
        const XDB::REG_MASK_TYPE ITR_ENAU_S1_DAT = 0x1ffffff;
        const int ITR_ENAU_S1_DAT_OFFSET = 0;
        const int ITR_ENAU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S1
        const XDB::REG_ADDR_TYPE ITR_MODL_S1 = 0x520;
        const XDB::REG_MASK_TYPE ITR_MODL_S1_DAT = 0xffffffffL;
        const int ITR_MODL_S1_DAT_OFFSET = 0;
        const int ITR_MODL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S1
        const XDB::REG_ADDR_TYPE ITR_MODU_S1 = 0x524;
        const XDB::REG_MASK_TYPE ITR_MODU_S1_DAT = 0xffffff;
        const int ITR_MODU_S1_DAT_OFFSET = 0;
        const int ITR_MODU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S1
        const XDB::REG_ADDR_TYPE ITR_CAUSL_S1 = 0x528;
        const XDB::REG_MASK_TYPE ITR_CAUSL_S1_DAT = 0xffffffffL;
        const int ITR_CAUSL_S1_DAT_OFFSET = 0;
        const int ITR_CAUSL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S1
        const XDB::REG_ADDR_TYPE ITR_CAUSU_S1 = 0x52c;
        const XDB::REG_MASK_TYPE ITR_CAUSU_S1_DAT = 0xffffff;
        const int ITR_CAUSU_S1_DAT_OFFSET = 0;
        const int ITR_CAUSU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S1
        const XDB::REG_ADDR_TYPE ITR_CFALL_S1 = 0x530;
        const XDB::REG_MASK_TYPE ITR_CFALL_S1_DAT = 0xffffffffL;
        const int ITR_CFALL_S1_DAT_OFFSET = 0;
        const int ITR_CFALL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S1
        const XDB::REG_ADDR_TYPE ITR_CFALU_S1 = 0x534;
        const XDB::REG_MASK_TYPE ITR_CFALU_S1_DAT = 0xffffff;
        const int ITR_CFALU_S1_DAT_OFFSET = 0;
        const int ITR_CFALU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S1
        const XDB::REG_ADDR_TYPE MIR_ACCL_S1 = 0x538;
        const XDB::REG_MASK_TYPE MIR_ACCL_S1_DAT = 0xffffffffL;
        const int MIR_ACCL_S1_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S1
        const XDB::REG_ADDR_TYPE MIR_ACCU_S1 = 0x53c;
        const XDB::REG_MASK_TYPE MIR_ACCU_S1_DAT = 0x1ffffff;
        const int MIR_ACCU_S1_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S1
        const XDB::REG_ADDR_TYPE MIR_CTR_S1 = 0x540;
        const XDB::REG_MASK_TYPE MIR_CTR_S1_DAT = 0xffff;
        const int MIR_CTR_S1_DAT_OFFSET = 0;
        const int MIR_CTR_S1_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Dbg_Segment
        // Definitions for CPI_Dbg_Segment::SLG_MEM_S1
        const XDB::REG_ADDR_TYPE SLG_MEM_S1 = 0x708;
        const XDB::REG_MASK_TYPE SLG_MEM_S1_DATA = 0xffffffffL;
        const int SLG_MEM_S1_DATA_OFFSET = 0;
        const int SLG_MEM_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_MEM_P_S1
        const XDB::REG_ADDR_TYPE SLG_MEM_P_S1 = 0x70c;
        const XDB::REG_MASK_TYPE SLG_MEM_P_S1_WADR_WE = 0x80000000L;
        const int SLG_MEM_P_S1_WADR_WE_OFFSET = 31;
        const int SLG_MEM_P_S1_WADR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_MEM_P_S1_WADR = 0x1ff0000;
        const int SLG_MEM_P_S1_WADR_OFFSET = 16;
        const int SLG_MEM_P_S1_WADR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_MEM_P_S1_RADR_WE = 0x8000;
        const int SLG_MEM_P_S1_RADR_WE_OFFSET = 15;
        const int SLG_MEM_P_S1_RADR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_MEM_P_S1_RADR = 0x3ff;
        const int SLG_MEM_P_S1_RADR_OFFSET = 0;
        const int SLG_MEM_P_S1_RADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_CSR_S1
        const XDB::REG_ADDR_TYPE SLG_CSR_S1 = 0x710;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_TRG = 0x80000000L;
        const int SLG_CSR_S1_TRG_OFFSET = 31;
        const int SLG_CSR_S1_TRG_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_TRGAD = 0x40000000;
        const int SLG_CSR_S1_TRGAD_OFFSET = 30;
        const int SLG_CSR_S1_TRGAD_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_TRGRD = 0x20000000;
        const int SLG_CSR_S1_TRGRD_OFFSET = 29;
        const int SLG_CSR_S1_TRGRD_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_TRGWR = 0x10000000;
        const int SLG_CSR_S1_TRGWR_OFFSET = 28;
        const int SLG_CSR_S1_TRGWR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_TRG_EN_WE = 0x4000000;
        const int SLG_CSR_S1_TRG_EN_WE_OFFSET = 26;
        const int SLG_CSR_S1_TRG_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_RDT_EN = 0x2000000;
        const int SLG_CSR_S1_RDT_EN_OFFSET = 25;
        const int SLG_CSR_S1_RDT_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_WRT_EN = 0x1000000;
        const int SLG_CSR_S1_WRT_EN_OFFSET = 24;
        const int SLG_CSR_S1_WRT_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_HDRFLT_WE = 0x80000;
        const int SLG_CSR_S1_HDRFLT_WE_OFFSET = 19;
        const int SLG_CSR_S1_HDRFLT_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_HDRFLT = 0x40000;
        const int SLG_CSR_S1_HDRFLT_OFFSET = 18;
        const int SLG_CSR_S1_HDRFLT_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_CP_SZ_WE = 0x20000;
        const int SLG_CSR_S1_CP_SZ_WE_OFFSET = 17;
        const int SLG_CSR_S1_CP_SZ_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_CP_SZ = 0x3fe0;
        const int SLG_CSR_S1_CP_SZ_OFFSET = 5;
        const int SLG_CSR_S1_CP_SZ_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_TRIG_WE = 0x10;
        const int SLG_CSR_S1_TRIG_WE_OFFSET = 4;
        const int SLG_CSR_S1_TRIG_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_GBL = 0x8;
        const int SLG_CSR_S1_GBL_OFFSET = 3;
        const int SLG_CSR_S1_GBL_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_SEL = 0x4;
        const int SLG_CSR_S1_SEL_OFFSET = 2;
        const int SLG_CSR_S1_SEL_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_EN_WE = 0x2;
        const int SLG_CSR_S1_EN_WE_OFFSET = 1;
        const int SLG_CSR_S1_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S1_EN = 0x1;
        const int SLG_CSR_S1_EN_OFFSET = 0;
        const int SLG_CSR_S1_EN_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S1
        const XDB::REG_ADDR_TYPE SLG_HLDOFF_S1 = 0x714;
        const XDB::REG_MASK_TYPE SLG_HLDOFF_S1_TCNT = 0xffff0000L;
        const int SLG_HLDOFF_S1_TCNT_OFFSET = 16;
        const int SLG_HLDOFF_S1_TCNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_HLDOFF_S1_TVAL = 0xffff;
        const int SLG_HLDOFF_S1_TVAL_OFFSET = 0;
        const int SLG_HLDOFF_S1_TVAL_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_TADR_S1
        const XDB::REG_ADDR_TYPE SLG_TADR_S1 = 0x718;
        const XDB::REG_MASK_TYPE SLG_TADR_S1_RSRC = 0xffe000;
        const int SLG_TADR_S1_RSRC_OFFSET = 13;
        const int SLG_TADR_S1_RSRC_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_TADR_S1_FUNC = 0x1fff;
        const int SLG_TADR_S1_FUNC_OFFSET = 0;
        const int SLG_TADR_S1_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_AMSK_S1
        const XDB::REG_ADDR_TYPE SLG_AMSK_S1 = 0x71c;
        const XDB::REG_MASK_TYPE SLG_AMSK_S1_RSRC = 0xffe000;
        const int SLG_AMSK_S1_RSRC_OFFSET = 13;
        const int SLG_AMSK_S1_RSRC_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_AMSK_S1_FUNC = 0x1fff;
        const int SLG_AMSK_S1_FUNC_OFFSET = 0;
        const int SLG_AMSK_S1_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_DTRG_S1
        const XDB::REG_ADDR_TYPE SLG_DTRG_S1 = 0x720;
        const XDB::REG_MASK_TYPE SLG_DTRG_S1_DATA = 0xffffffffL;
        const int SLG_DTRG_S1_DATA_OFFSET = 0;
        const int SLG_DTRG_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_DMSK_S1
        const XDB::REG_ADDR_TYPE SLG_DMSK_S1 = 0x724;
        const XDB::REG_MASK_TYPE SLG_DMSK_S1_MASK = 0xffffffffL;
        const int SLG_DMSK_S1_MASK_OFFSET = 0;
        const int SLG_DMSK_S1_MASK_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXIO_S1
        const XDB::REG_ADDR_TYPE SST_MAXIO_S1 = 0x740;
        const XDB::REG_MASK_TYPE SST_MAXIO_S1_RST = 0x80000000L;
        const int SST_MAXIO_S1_RST_OFFSET = 31;
        const int SST_MAXIO_S1_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_MAXIO_S1_RDACNT = 0x3ff0000;
        const int SST_MAXIO_S1_RDACNT_OFFSET = 16;
        const int SST_MAXIO_S1_RDACNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_MAXIO_S1_INFCNT = 0x7ff;
        const int SST_MAXIO_S1_INFCNT_OFFSET = 0;
        const int SST_MAXIO_S1_INFCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXQ_S1
        const XDB::REG_ADDR_TYPE SST_MAXQ_S1 = 0x744;
        const XDB::REG_MASK_TYPE SST_MAXQ_S1_HTIM = 0x7f0000;
        const int SST_MAXQ_S1_HTIM_OFFSET = 16;
        const int SST_MAXQ_S1_HTIM_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_MAXQ_S1_WCNT = 0x3ff;
        const int SST_MAXQ_S1_WCNT_OFFSET = 0;
        const int SST_MAXQ_S1_WCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QCPU_S1
        const XDB::REG_ADDR_TYPE SST_QCPU_S1 = 0x750;
        const XDB::REG_MASK_TYPE SST_QCPU_S1_OVF = 0x100000;
        const int SST_QCPU_S1_OVF_OFFSET = 20;
        const int SST_QCPU_S1_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_QCPU_S1_CTR = 0xfffff;
        const int SST_QCPU_S1_CTR_OFFSET = 0;
        const int SST_QCPU_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDSQ_S1
        const XDB::REG_ADDR_TYPE SST_QDSQ_S1 = 0x754;
        const XDB::REG_MASK_TYPE SST_QDSQ_S1_OVF = 0x100000;
        const int SST_QDSQ_S1_OVF_OFFSET = 20;
        const int SST_QDSQ_S1_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_QDSQ_S1_CTR = 0xfffff;
        const int SST_QDSQ_S1_CTR_OFFSET = 0;
        const int SST_QDSQ_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QSTP_S1
        const XDB::REG_ADDR_TYPE SST_QSTP_S1 = 0x758;
        const XDB::REG_MASK_TYPE SST_QSTP_S1_OVF = 0x100000;
        const int SST_QSTP_S1_OVF_OFFSET = 20;
        const int SST_QSTP_S1_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_QSTP_S1_CTR = 0xfffff;
        const int SST_QSTP_S1_CTR_OFFSET = 0;
        const int SST_QSTP_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDMA_S1
        const XDB::REG_ADDR_TYPE SST_QDMA_S1 = 0x75c;
        const XDB::REG_MASK_TYPE SST_QDMA_S1_OVF = 0x100000;
        const int SST_QDMA_S1_OVF_OFFSET = 20;
        const int SST_QDMA_S1_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_QDMA_S1_CTR = 0xfffff;
        const int SST_QDMA_S1_CTR_OFFSET = 0;
        const int SST_QDMA_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DCPU_S1
        const XDB::REG_ADDR_TYPE SST_DCPU_S1 = 0x760;
        const XDB::REG_MASK_TYPE SST_DCPU_S1_OVF = 0x100000;
        const int SST_DCPU_S1_OVF_OFFSET = 20;
        const int SST_DCPU_S1_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_DCPU_S1_CTR = 0xfffff;
        const int SST_DCPU_S1_CTR_OFFSET = 0;
        const int SST_DCPU_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDSQ_S1
        const XDB::REG_ADDR_TYPE SST_DDSQ_S1 = 0x764;
        const XDB::REG_MASK_TYPE SST_DDSQ_S1_OVF = 0x100000;
        const int SST_DDSQ_S1_OVF_OFFSET = 20;
        const int SST_DDSQ_S1_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_DDSQ_S1_CTR = 0xfffff;
        const int SST_DDSQ_S1_CTR_OFFSET = 0;
        const int SST_DDSQ_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDMA_S1
        const XDB::REG_ADDR_TYPE SST_DDMA_S1 = 0x76c;
        const XDB::REG_MASK_TYPE SST_DDMA_S1_OVF = 0x100000;
        const int SST_DDMA_S1_OVF_OFFSET = 20;
        const int SST_DDMA_S1_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_DDMA_S1_QCTR = 0xfffff;
        const int SST_DDMA_S1_QCTR_OFFSET = 0;
        const int SST_DDMA_S1_QCTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_S1
        const XDB::REG_ADDR_TYPE DBG_INF_S1 = 0x780;
        const XDB::REG_MASK_TYPE DBG_INF_S1_DATA = 0xffffffffL;
        const int DBG_INF_S1_DATA_OFFSET = 0;
        const int DBG_INF_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_P_S1
        const XDB::REG_ADDR_TYPE DBG_INF_P_S1 = 0x784;
        const XDB::REG_MASK_TYPE DBG_INF_P_S1_ADR = 0x3ff;
        const int DBG_INF_P_S1_ADR_OFFSET = 0;
        const int DBG_INF_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_S1
        const XDB::REG_ADDR_TYPE DBG_CMQ_S1 = 0x788;
        const XDB::REG_MASK_TYPE DBG_CMQ_S1_DATA = 0xffffffffL;
        const int DBG_CMQ_S1_DATA_OFFSET = 0;
        const int DBG_CMQ_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S1
        const XDB::REG_ADDR_TYPE DBG_CMQ_P_S1 = 0x78c;
        const XDB::REG_MASK_TYPE DBG_CMQ_P_S1_ADR = 0x3ff;
        const int DBG_CMQ_P_S1_ADR_OFFSET = 0;
        const int DBG_CMQ_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_S1
        const XDB::REG_ADDR_TYPE DBG_RDA_S1 = 0x790;
        const XDB::REG_MASK_TYPE DBG_RDA_S1_DATA = 0xffffffffL;
        const int DBG_RDA_S1_DATA_OFFSET = 0;
        const int DBG_RDA_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_P_S1
        const XDB::REG_ADDR_TYPE DBG_RDA_P_S1 = 0x794;
        const XDB::REG_MASK_TYPE DBG_RDA_P_S1_ADR = 0x3ff;
        const int DBG_RDA_P_S1_ADR_OFFSET = 0;
        const int DBG_RDA_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_S1
        const XDB::REG_ADDR_TYPE DBG_DSQ_S1 = 0x7a0;
        const XDB::REG_MASK_TYPE DBG_DSQ_S1_DATA = 0xffffffffL;
        const int DBG_DSQ_S1_DATA_OFFSET = 0;
        const int DBG_DSQ_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S1
        const XDB::REG_ADDR_TYPE DBG_DSQ_P_S1 = 0x7a4;
        const XDB::REG_MASK_TYPE DBG_DSQ_P_S1_ADR = 0xff;
        const int DBG_DSQ_P_S1_ADR_OFFSET = 0;
        const int DBG_DSQ_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_S1
        const XDB::REG_ADDR_TYPE DBG_STP_S1 = 0x798;
        const XDB::REG_MASK_TYPE DBG_STP_S1_DATA = 0xffffffffL;
        const int DBG_STP_S1_DATA_OFFSET = 0;
        const int DBG_STP_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_P_S1
        const XDB::REG_ADDR_TYPE DBG_STP_P_S1 = 0x79c;
        const XDB::REG_MASK_TYPE DBG_STP_P_S1_ADR = 0x1ff;
        const int DBG_STP_P_S1_ADR_OFFSET = 0;
        const int DBG_STP_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_S1
        const XDB::REG_ADDR_TYPE DBG_DTA_S1 = 0x7a8;
        const XDB::REG_MASK_TYPE DBG_DTA_S1_DATA = 0xffffffffL;
        const int DBG_DTA_S1_DATA_OFFSET = 0;
        const int DBG_DTA_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_P_S1
        const XDB::REG_ADDR_TYPE DBG_DTA_P_S1 = 0x7ac;
        const XDB::REG_MASK_TYPE DBG_DTA_P_S1_ADR = 0x3ff;
        const int DBG_DTA_P_S1_ADR_OFFSET = 0;
        const int DBG_DTA_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_S1
        const XDB::REG_ADDR_TYPE DBG_DCPL_S1 = 0x7b0;
        const XDB::REG_MASK_TYPE DBG_DCPL_S1_DATA = 0xffffffffL;
        const int DBG_DCPL_S1_DATA_OFFSET = 0;
        const int DBG_DCPL_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S1
        const XDB::REG_ADDR_TYPE DBG_DCPL_P_S1 = 0x7b4;
        const XDB::REG_MASK_TYPE DBG_DCPL_P_S1_ADR = 0x1fff;
        const int DBG_DCPL_P_S1_ADR_OFFSET = 0;
        const int DBG_DCPL_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_S1
        const XDB::REG_ADDR_TYPE DBG_DMRX_S1 = 0x7b8;
        const XDB::REG_MASK_TYPE DBG_DMRX_S1_DATA = 0xffffffffL;
        const int DBG_DMRX_S1_DATA_OFFSET = 0;
        const int DBG_DMRX_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S1
        const XDB::REG_ADDR_TYPE DBG_DMRX_P_S1 = 0x7bc;
        const XDB::REG_MASK_TYPE DBG_DMRX_P_S1_ADR = 0x3ff;
        const int DBG_DMRX_P_S1_ADR_OFFSET = 0;
        const int DBG_DMRX_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_S1
        const XDB::REG_ADDR_TYPE DBG_ICDC_S1 = 0x7c0;
        const XDB::REG_MASK_TYPE DBG_ICDC_S1_DATA = 0xffffffffL;
        const int DBG_ICDC_S1_DATA_OFFSET = 0;
        const int DBG_ICDC_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S1
        const XDB::REG_ADDR_TYPE DBG_ICDC_P_S1 = 0x7c4;
        const XDB::REG_MASK_TYPE DBG_ICDC_P_S1_ADR = 0x1ff;
        const int DBG_ICDC_P_S1_ADR_OFFSET = 0;
        const int DBG_ICDC_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_S1
        const XDB::REG_ADDR_TYPE DBG_ISDC_S1 = 0x7c8;
        const XDB::REG_MASK_TYPE DBG_ISDC_S1_DATA = 0xffffffffL;
        const int DBG_ISDC_S1_DATA_OFFSET = 0;
        const int DBG_ISDC_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S1
        const XDB::REG_ADDR_TYPE DBG_ISDC_P_S1 = 0x7cc;
        const XDB::REG_MASK_TYPE DBG_ISDC_P_S1_ADR = 0x1ff;
        const int DBG_ISDC_P_S1_ADR_OFFSET = 0;
        const int DBG_ISDC_P_S1_ADR_RESET = 0x0;
      // End Module CPI_Dbg_Segment
      // Begin Module CPI_Seg0_Pg48_to_SegIF_pg0
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S2
        const XDB::REG_ADDR_TYPE TAGDELAY_S2 = 0x804;
        const XDB::REG_MASK_TYPE TAGDELAY_S2_RO_DAT = 0xffffffffL;
        const int TAGDELAY_S2_RO_DAT_OFFSET = 0;
        const int TAGDELAY_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S2
        const XDB::REG_ADDR_TYPE SEG_STATL_S2 = 0x808;
        const XDB::REG_MASK_TYPE SEG_STATL_S2_RO_DAT = 0xffffffffL;
        const int SEG_STATL_S2_RO_DAT_OFFSET = 0;
        const int SEG_STATL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S2
        const XDB::REG_ADDR_TYPE SEG_STATU_S2 = 0x80c;
        const XDB::REG_MASK_TYPE SEG_STATU_S2_RO_DAT = 0xffffffffL;
        const int SEG_STATU_S2_RO_DAT_OFFSET = 0;
        const int SEG_STATU_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S2
        const XDB::REG_ADDR_TYPE SBUS_CTL_S2 = 0x810;
        const XDB::REG_MASK_TYPE SBUS_CTL_S2_RO_DAT = 0xffffffffL;
        const int SBUS_CTL_S2_RO_DAT_OFFSET = 0;
        const int SBUS_CTL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S2
        const XDB::REG_ADDR_TYPE SBUS_STAT_S2 = 0x814;
        const XDB::REG_MASK_TYPE SBUS_STAT_S2_RO_DAT = 0xffffffffL;
        const int SBUS_STAT_S2_RO_DAT_OFFSET = 0;
        const int SBUS_STAT_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S2
        const XDB::REG_ADDR_TYPE DMA_CSR_S2 = 0x820;
        const XDB::REG_MASK_TYPE DMA_CSR_S2_RO_DAT = 0xffffffffL;
        const int DMA_CSR_S2_RO_DAT_OFFSET = 0;
        const int DMA_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S2
        const XDB::REG_ADDR_TYPE DMA_CPUL_S2 = 0x824;
        const XDB::REG_MASK_TYPE DMA_CPUL_S2_RO_DAT = 0xffffffffL;
        const int DMA_CPUL_S2_RO_DAT_OFFSET = 0;
        const int DMA_CPUL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S2
        const XDB::REG_ADDR_TYPE DMA_CPUU_S2 = 0x828;
        const XDB::REG_MASK_TYPE DMA_CPUU_S2_RO_DAT = 0xffffffffL;
        const int DMA_CPUU_S2_RO_DAT_OFFSET = 0;
        const int DMA_CPUU_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S2
        const XDB::REG_ADDR_TYPE DSQ_CTL_S2 = 0x830;
        const XDB::REG_MASK_TYPE DSQ_CTL_S2_RO_DAT = 0xffffffffL;
        const int DSQ_CTL_S2_RO_DAT_OFFSET = 0;
        const int DSQ_CTL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S2
        const XDB::REG_ADDR_TYPE DSQ_STAT_S2 = 0x834;
        const XDB::REG_MASK_TYPE DSQ_STAT_S2_RO_DAT = 0xffffffffL;
        const int DSQ_STAT_S2_RO_DAT_OFFSET = 0;
        const int DSQ_STAT_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S2
        const XDB::REG_ADDR_TYPE DSQ_BASE_S2 = 0x838;
        const XDB::REG_MASK_TYPE DSQ_BASE_S2_RO_DAT = 0xffffffffL;
        const int DSQ_BASE_S2_RO_DAT_OFFSET = 0;
        const int DSQ_BASE_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S2
        const XDB::REG_ADDR_TYPE DSQ_MCTR_S2 = 0x83c;
        const XDB::REG_MASK_TYPE DSQ_MCTR_S2_RO_DAT = 0xffffffffL;
        const int DSQ_MCTR_S2_RO_DAT_OFFSET = 0;
        const int DSQ_MCTR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S2
        const XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S2 = 0x844;
        const XDB::REG_MASK_TYPE DSQ_MFIFO_P_S2_RO_DAT = 0xffffffffL;
        const int DSQ_MFIFO_P_S2_RO_DAT_OFFSET = 0;
        const int DSQ_MFIFO_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S2
        const XDB::REG_ADDR_TYPE DSQ_MEM_P_S2 = 0x84c;
        const XDB::REG_MASK_TYPE DSQ_MEM_P_S2_RO_DAT = 0xffffffffL;
        const int DSQ_MEM_P_S2_RO_DAT_OFFSET = 0;
        const int DSQ_MEM_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S2
        const XDB::REG_ADDR_TYPE STP_CSR_S2 = 0x858;
        const XDB::REG_MASK_TYPE STP_CSR_S2_RO_DAT = 0xffffffffL;
        const int STP_CSR_S2_RO_DAT_OFFSET = 0;
        const int STP_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S2
        const XDB::REG_ADDR_TYPE STP_INSTR_P_S2 = 0x854;
        const XDB::REG_MASK_TYPE STP_INSTR_P_S2_RO_DAT = 0xffffffffL;
        const int STP_INSTR_P_S2_RO_DAT_OFFSET = 0;
        const int STP_INSTR_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S2
        const XDB::REG_ADDR_TYPE JTAG_CSR_S2 = 0x860;
        const XDB::REG_MASK_TYPE JTAG_CSR_S2_RO_DAT = 0xffffffffL;
        const int JTAG_CSR_S2_RO_DAT_OFFSET = 0;
        const int JTAG_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S2
        const XDB::REG_ADDR_TYPE JTAG_WR_S2 = 0x864;
        const XDB::REG_MASK_TYPE JTAG_WR_S2_RO_DAT = 0xffffffffL;
        const int JTAG_WR_S2_RO_DAT_OFFSET = 0;
        const int JTAG_WR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S2
        const XDB::REG_ADDR_TYPE JTAG_RD0_S2 = 0x868;
        const XDB::REG_MASK_TYPE JTAG_RD0_S2_RO_DAT = 0xffffffffL;
        const int JTAG_RD0_S2_RO_DAT_OFFSET = 0;
        const int JTAG_RD0_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S2
        const XDB::REG_ADDR_TYPE JTAG_RD1_S2 = 0x86c;
        const XDB::REG_MASK_TYPE JTAG_RD1_S2_RO_DAT = 0xffffffffL;
        const int JTAG_RD1_S2_RO_DAT_OFFSET = 0;
        const int JTAG_RD1_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S2
        const XDB::REG_ADDR_TYPE EVDSQ_S2 = 0x8d0;
        const XDB::REG_MASK_TYPE EVDSQ_S2_RO_DAT = 0xffffffffL;
        const int EVDSQ_S2_RO_DAT_OFFSET = 0;
        const int EVDSQ_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S2
        const XDB::REG_ADDR_TYPE EVMAP_S2 = 0x8d4;
        const XDB::REG_MASK_TYPE EVMAP_S2_RO_DAT = 0xffffffffL;
        const int EVMAP_S2_RO_DAT_OFFSET = 0;
        const int EVMAP_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S2
        const XDB::REG_ADDR_TYPE EVGEN_S2 = 0x8d8;
        const XDB::REG_MASK_TYPE EVGEN_S2_RO_DAT = 0xffffffffL;
        const int EVGEN_S2_RO_DAT_OFFSET = 0;
        const int EVGEN_S2_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg48_to_SegIF_pg0
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S2
        const XDB::REG_ADDR_TYPE MIR_MSKL_S2 = 0x900;
        const XDB::REG_MASK_TYPE MIR_MSKL_S2_DAT = 0xffffffffL;
        const int MIR_MSKL_S2_DAT_OFFSET = 0;
        const int MIR_MSKL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S2
        const XDB::REG_ADDR_TYPE MIR_MSKU_S2 = 0x904;
        const XDB::REG_MASK_TYPE MIR_MSKU_S2_DAT = 0xffffff;
        const int MIR_MSKU_S2_DAT_OFFSET = 0;
        const int MIR_MSKU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S2
        const XDB::REG_ADDR_TYPE ITR_POLL_S2 = 0x908;
        const XDB::REG_MASK_TYPE ITR_POLL_S2_DAT = 0xffffffffL;
        const int ITR_POLL_S2_DAT_OFFSET = 0;
        const int ITR_POLL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S2
        const XDB::REG_ADDR_TYPE ITR_POLU_S2 = 0x90c;
        const XDB::REG_MASK_TYPE ITR_POLU_S2_DAT = 0xffffff;
        const int ITR_POLU_S2_DAT_OFFSET = 0;
        const int ITR_POLU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S2
        const XDB::REG_ADDR_TYPE ITR_EDGL_S2 = 0x910;
        const XDB::REG_MASK_TYPE ITR_EDGL_S2_DAT = 0xffffffffL;
        const int ITR_EDGL_S2_DAT_OFFSET = 0;
        const int ITR_EDGL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S2
        const XDB::REG_ADDR_TYPE ITR_EDGU_S2 = 0x914;
        const XDB::REG_MASK_TYPE ITR_EDGU_S2_DAT = 0xffffff;
        const int ITR_EDGU_S2_DAT_OFFSET = 0;
        const int ITR_EDGU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S2
        const XDB::REG_ADDR_TYPE ITR_ENAL_S2 = 0x918;
        const XDB::REG_MASK_TYPE ITR_ENAL_S2_DAT = 0xffffffffL;
        const int ITR_ENAL_S2_DAT_OFFSET = 0;
        const int ITR_ENAL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S2
        const XDB::REG_ADDR_TYPE ITR_ENAU_S2 = 0x91c;
        const XDB::REG_MASK_TYPE ITR_ENAU_S2_DAT = 0x1ffffff;
        const int ITR_ENAU_S2_DAT_OFFSET = 0;
        const int ITR_ENAU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S2
        const XDB::REG_ADDR_TYPE ITR_MODL_S2 = 0x920;
        const XDB::REG_MASK_TYPE ITR_MODL_S2_DAT = 0xffffffffL;
        const int ITR_MODL_S2_DAT_OFFSET = 0;
        const int ITR_MODL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S2
        const XDB::REG_ADDR_TYPE ITR_MODU_S2 = 0x924;
        const XDB::REG_MASK_TYPE ITR_MODU_S2_DAT = 0xffffff;
        const int ITR_MODU_S2_DAT_OFFSET = 0;
        const int ITR_MODU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S2
        const XDB::REG_ADDR_TYPE ITR_CAUSL_S2 = 0x928;
        const XDB::REG_MASK_TYPE ITR_CAUSL_S2_DAT = 0xffffffffL;
        const int ITR_CAUSL_S2_DAT_OFFSET = 0;
        const int ITR_CAUSL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S2
        const XDB::REG_ADDR_TYPE ITR_CAUSU_S2 = 0x92c;
        const XDB::REG_MASK_TYPE ITR_CAUSU_S2_DAT = 0xffffff;
        const int ITR_CAUSU_S2_DAT_OFFSET = 0;
        const int ITR_CAUSU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S2
        const XDB::REG_ADDR_TYPE ITR_CFALL_S2 = 0x930;
        const XDB::REG_MASK_TYPE ITR_CFALL_S2_DAT = 0xffffffffL;
        const int ITR_CFALL_S2_DAT_OFFSET = 0;
        const int ITR_CFALL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S2
        const XDB::REG_ADDR_TYPE ITR_CFALU_S2 = 0x934;
        const XDB::REG_MASK_TYPE ITR_CFALU_S2_DAT = 0xffffff;
        const int ITR_CFALU_S2_DAT_OFFSET = 0;
        const int ITR_CFALU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S2
        const XDB::REG_ADDR_TYPE MIR_ACCL_S2 = 0x938;
        const XDB::REG_MASK_TYPE MIR_ACCL_S2_DAT = 0xffffffffL;
        const int MIR_ACCL_S2_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S2
        const XDB::REG_ADDR_TYPE MIR_ACCU_S2 = 0x93c;
        const XDB::REG_MASK_TYPE MIR_ACCU_S2_DAT = 0x1ffffff;
        const int MIR_ACCU_S2_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S2
        const XDB::REG_ADDR_TYPE MIR_CTR_S2 = 0x940;
        const XDB::REG_MASK_TYPE MIR_CTR_S2_DAT = 0xffff;
        const int MIR_CTR_S2_DAT_OFFSET = 0;
        const int MIR_CTR_S2_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Dbg_Segment
        // Definitions for CPI_Dbg_Segment::SLG_MEM_S2
        const XDB::REG_ADDR_TYPE SLG_MEM_S2 = 0xb08;
        const XDB::REG_MASK_TYPE SLG_MEM_S2_DATA = 0xffffffffL;
        const int SLG_MEM_S2_DATA_OFFSET = 0;
        const int SLG_MEM_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_MEM_P_S2
        const XDB::REG_ADDR_TYPE SLG_MEM_P_S2 = 0xb0c;
        const XDB::REG_MASK_TYPE SLG_MEM_P_S2_WADR_WE = 0x80000000L;
        const int SLG_MEM_P_S2_WADR_WE_OFFSET = 31;
        const int SLG_MEM_P_S2_WADR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_MEM_P_S2_WADR = 0x1ff0000;
        const int SLG_MEM_P_S2_WADR_OFFSET = 16;
        const int SLG_MEM_P_S2_WADR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_MEM_P_S2_RADR_WE = 0x8000;
        const int SLG_MEM_P_S2_RADR_WE_OFFSET = 15;
        const int SLG_MEM_P_S2_RADR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_MEM_P_S2_RADR = 0x3ff;
        const int SLG_MEM_P_S2_RADR_OFFSET = 0;
        const int SLG_MEM_P_S2_RADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_CSR_S2
        const XDB::REG_ADDR_TYPE SLG_CSR_S2 = 0xb10;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_TRG = 0x80000000L;
        const int SLG_CSR_S2_TRG_OFFSET = 31;
        const int SLG_CSR_S2_TRG_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_TRGAD = 0x40000000;
        const int SLG_CSR_S2_TRGAD_OFFSET = 30;
        const int SLG_CSR_S2_TRGAD_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_TRGRD = 0x20000000;
        const int SLG_CSR_S2_TRGRD_OFFSET = 29;
        const int SLG_CSR_S2_TRGRD_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_TRGWR = 0x10000000;
        const int SLG_CSR_S2_TRGWR_OFFSET = 28;
        const int SLG_CSR_S2_TRGWR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_TRG_EN_WE = 0x4000000;
        const int SLG_CSR_S2_TRG_EN_WE_OFFSET = 26;
        const int SLG_CSR_S2_TRG_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_RDT_EN = 0x2000000;
        const int SLG_CSR_S2_RDT_EN_OFFSET = 25;
        const int SLG_CSR_S2_RDT_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_WRT_EN = 0x1000000;
        const int SLG_CSR_S2_WRT_EN_OFFSET = 24;
        const int SLG_CSR_S2_WRT_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_HDRFLT_WE = 0x80000;
        const int SLG_CSR_S2_HDRFLT_WE_OFFSET = 19;
        const int SLG_CSR_S2_HDRFLT_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_HDRFLT = 0x40000;
        const int SLG_CSR_S2_HDRFLT_OFFSET = 18;
        const int SLG_CSR_S2_HDRFLT_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_CP_SZ_WE = 0x20000;
        const int SLG_CSR_S2_CP_SZ_WE_OFFSET = 17;
        const int SLG_CSR_S2_CP_SZ_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_CP_SZ = 0x3fe0;
        const int SLG_CSR_S2_CP_SZ_OFFSET = 5;
        const int SLG_CSR_S2_CP_SZ_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_TRIG_WE = 0x10;
        const int SLG_CSR_S2_TRIG_WE_OFFSET = 4;
        const int SLG_CSR_S2_TRIG_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_GBL = 0x8;
        const int SLG_CSR_S2_GBL_OFFSET = 3;
        const int SLG_CSR_S2_GBL_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_SEL = 0x4;
        const int SLG_CSR_S2_SEL_OFFSET = 2;
        const int SLG_CSR_S2_SEL_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_EN_WE = 0x2;
        const int SLG_CSR_S2_EN_WE_OFFSET = 1;
        const int SLG_CSR_S2_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_CSR_S2_EN = 0x1;
        const int SLG_CSR_S2_EN_OFFSET = 0;
        const int SLG_CSR_S2_EN_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S2
        const XDB::REG_ADDR_TYPE SLG_HLDOFF_S2 = 0xb14;
        const XDB::REG_MASK_TYPE SLG_HLDOFF_S2_TCNT = 0xffff0000L;
        const int SLG_HLDOFF_S2_TCNT_OFFSET = 16;
        const int SLG_HLDOFF_S2_TCNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_HLDOFF_S2_TVAL = 0xffff;
        const int SLG_HLDOFF_S2_TVAL_OFFSET = 0;
        const int SLG_HLDOFF_S2_TVAL_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_TADR_S2
        const XDB::REG_ADDR_TYPE SLG_TADR_S2 = 0xb18;
        const XDB::REG_MASK_TYPE SLG_TADR_S2_RSRC = 0xffe000;
        const int SLG_TADR_S2_RSRC_OFFSET = 13;
        const int SLG_TADR_S2_RSRC_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_TADR_S2_FUNC = 0x1fff;
        const int SLG_TADR_S2_FUNC_OFFSET = 0;
        const int SLG_TADR_S2_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_AMSK_S2
        const XDB::REG_ADDR_TYPE SLG_AMSK_S2 = 0xb1c;
        const XDB::REG_MASK_TYPE SLG_AMSK_S2_RSRC = 0xffe000;
        const int SLG_AMSK_S2_RSRC_OFFSET = 13;
        const int SLG_AMSK_S2_RSRC_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLG_AMSK_S2_FUNC = 0x1fff;
        const int SLG_AMSK_S2_FUNC_OFFSET = 0;
        const int SLG_AMSK_S2_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_DTRG_S2
        const XDB::REG_ADDR_TYPE SLG_DTRG_S2 = 0xb20;
        const XDB::REG_MASK_TYPE SLG_DTRG_S2_DATA = 0xffffffffL;
        const int SLG_DTRG_S2_DATA_OFFSET = 0;
        const int SLG_DTRG_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_DMSK_S2
        const XDB::REG_ADDR_TYPE SLG_DMSK_S2 = 0xb24;
        const XDB::REG_MASK_TYPE SLG_DMSK_S2_MASK = 0xffffffffL;
        const int SLG_DMSK_S2_MASK_OFFSET = 0;
        const int SLG_DMSK_S2_MASK_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXIO_S2
        const XDB::REG_ADDR_TYPE SST_MAXIO_S2 = 0xb40;
        const XDB::REG_MASK_TYPE SST_MAXIO_S2_RST = 0x80000000L;
        const int SST_MAXIO_S2_RST_OFFSET = 31;
        const int SST_MAXIO_S2_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_MAXIO_S2_RDACNT = 0x3ff0000;
        const int SST_MAXIO_S2_RDACNT_OFFSET = 16;
        const int SST_MAXIO_S2_RDACNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_MAXIO_S2_INFCNT = 0x7ff;
        const int SST_MAXIO_S2_INFCNT_OFFSET = 0;
        const int SST_MAXIO_S2_INFCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXQ_S2
        const XDB::REG_ADDR_TYPE SST_MAXQ_S2 = 0xb44;
        const XDB::REG_MASK_TYPE SST_MAXQ_S2_HTIM = 0x7f0000;
        const int SST_MAXQ_S2_HTIM_OFFSET = 16;
        const int SST_MAXQ_S2_HTIM_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_MAXQ_S2_WCNT = 0x3ff;
        const int SST_MAXQ_S2_WCNT_OFFSET = 0;
        const int SST_MAXQ_S2_WCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QCPU_S2
        const XDB::REG_ADDR_TYPE SST_QCPU_S2 = 0xb50;
        const XDB::REG_MASK_TYPE SST_QCPU_S2_OVF = 0x100000;
        const int SST_QCPU_S2_OVF_OFFSET = 20;
        const int SST_QCPU_S2_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_QCPU_S2_CTR = 0xfffff;
        const int SST_QCPU_S2_CTR_OFFSET = 0;
        const int SST_QCPU_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDSQ_S2
        const XDB::REG_ADDR_TYPE SST_QDSQ_S2 = 0xb54;
        const XDB::REG_MASK_TYPE SST_QDSQ_S2_OVF = 0x100000;
        const int SST_QDSQ_S2_OVF_OFFSET = 20;
        const int SST_QDSQ_S2_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_QDSQ_S2_CTR = 0xfffff;
        const int SST_QDSQ_S2_CTR_OFFSET = 0;
        const int SST_QDSQ_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QSTP_S2
        const XDB::REG_ADDR_TYPE SST_QSTP_S2 = 0xb58;
        const XDB::REG_MASK_TYPE SST_QSTP_S2_OVF = 0x100000;
        const int SST_QSTP_S2_OVF_OFFSET = 20;
        const int SST_QSTP_S2_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_QSTP_S2_CTR = 0xfffff;
        const int SST_QSTP_S2_CTR_OFFSET = 0;
        const int SST_QSTP_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDMA_S2
        const XDB::REG_ADDR_TYPE SST_QDMA_S2 = 0xb5c;
        const XDB::REG_MASK_TYPE SST_QDMA_S2_OVF = 0x100000;
        const int SST_QDMA_S2_OVF_OFFSET = 20;
        const int SST_QDMA_S2_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_QDMA_S2_CTR = 0xfffff;
        const int SST_QDMA_S2_CTR_OFFSET = 0;
        const int SST_QDMA_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DCPU_S2
        const XDB::REG_ADDR_TYPE SST_DCPU_S2 = 0xb60;
        const XDB::REG_MASK_TYPE SST_DCPU_S2_OVF = 0x100000;
        const int SST_DCPU_S2_OVF_OFFSET = 20;
        const int SST_DCPU_S2_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_DCPU_S2_CTR = 0xfffff;
        const int SST_DCPU_S2_CTR_OFFSET = 0;
        const int SST_DCPU_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDSQ_S2
        const XDB::REG_ADDR_TYPE SST_DDSQ_S2 = 0xb64;
        const XDB::REG_MASK_TYPE SST_DDSQ_S2_OVF = 0x100000;
        const int SST_DDSQ_S2_OVF_OFFSET = 20;
        const int SST_DDSQ_S2_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_DDSQ_S2_CTR = 0xfffff;
        const int SST_DDSQ_S2_CTR_OFFSET = 0;
        const int SST_DDSQ_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDMA_S2
        const XDB::REG_ADDR_TYPE SST_DDMA_S2 = 0xb6c;
        const XDB::REG_MASK_TYPE SST_DDMA_S2_OVF = 0x100000;
        const int SST_DDMA_S2_OVF_OFFSET = 20;
        const int SST_DDMA_S2_OVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SST_DDMA_S2_QCTR = 0xfffff;
        const int SST_DDMA_S2_QCTR_OFFSET = 0;
        const int SST_DDMA_S2_QCTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_S2
        const XDB::REG_ADDR_TYPE DBG_INF_S2 = 0xb80;
        const XDB::REG_MASK_TYPE DBG_INF_S2_DATA = 0xffffffffL;
        const int DBG_INF_S2_DATA_OFFSET = 0;
        const int DBG_INF_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_P_S2
        const XDB::REG_ADDR_TYPE DBG_INF_P_S2 = 0xb84;
        const XDB::REG_MASK_TYPE DBG_INF_P_S2_ADR = 0x3ff;
        const int DBG_INF_P_S2_ADR_OFFSET = 0;
        const int DBG_INF_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_S2
        const XDB::REG_ADDR_TYPE DBG_CMQ_S2 = 0xb88;
        const XDB::REG_MASK_TYPE DBG_CMQ_S2_DATA = 0xffffffffL;
        const int DBG_CMQ_S2_DATA_OFFSET = 0;
        const int DBG_CMQ_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S2
        const XDB::REG_ADDR_TYPE DBG_CMQ_P_S2 = 0xb8c;
        const XDB::REG_MASK_TYPE DBG_CMQ_P_S2_ADR = 0x3ff;
        const int DBG_CMQ_P_S2_ADR_OFFSET = 0;
        const int DBG_CMQ_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_S2
        const XDB::REG_ADDR_TYPE DBG_RDA_S2 = 0xb90;
        const XDB::REG_MASK_TYPE DBG_RDA_S2_DATA = 0xffffffffL;
        const int DBG_RDA_S2_DATA_OFFSET = 0;
        const int DBG_RDA_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_P_S2
        const XDB::REG_ADDR_TYPE DBG_RDA_P_S2 = 0xb94;
        const XDB::REG_MASK_TYPE DBG_RDA_P_S2_ADR = 0x3ff;
        const int DBG_RDA_P_S2_ADR_OFFSET = 0;
        const int DBG_RDA_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_S2
        const XDB::REG_ADDR_TYPE DBG_DSQ_S2 = 0xba0;
        const XDB::REG_MASK_TYPE DBG_DSQ_S2_DATA = 0xffffffffL;
        const int DBG_DSQ_S2_DATA_OFFSET = 0;
        const int DBG_DSQ_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S2
        const XDB::REG_ADDR_TYPE DBG_DSQ_P_S2 = 0xba4;
        const XDB::REG_MASK_TYPE DBG_DSQ_P_S2_ADR = 0xff;
        const int DBG_DSQ_P_S2_ADR_OFFSET = 0;
        const int DBG_DSQ_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_S2
        const XDB::REG_ADDR_TYPE DBG_STP_S2 = 0xb98;
        const XDB::REG_MASK_TYPE DBG_STP_S2_DATA = 0xffffffffL;
        const int DBG_STP_S2_DATA_OFFSET = 0;
        const int DBG_STP_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_P_S2
        const XDB::REG_ADDR_TYPE DBG_STP_P_S2 = 0xb9c;
        const XDB::REG_MASK_TYPE DBG_STP_P_S2_ADR = 0x1ff;
        const int DBG_STP_P_S2_ADR_OFFSET = 0;
        const int DBG_STP_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_S2
        const XDB::REG_ADDR_TYPE DBG_DTA_S2 = 0xba8;
        const XDB::REG_MASK_TYPE DBG_DTA_S2_DATA = 0xffffffffL;
        const int DBG_DTA_S2_DATA_OFFSET = 0;
        const int DBG_DTA_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_P_S2
        const XDB::REG_ADDR_TYPE DBG_DTA_P_S2 = 0xbac;
        const XDB::REG_MASK_TYPE DBG_DTA_P_S2_ADR = 0x3ff;
        const int DBG_DTA_P_S2_ADR_OFFSET = 0;
        const int DBG_DTA_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_S2
        const XDB::REG_ADDR_TYPE DBG_DCPL_S2 = 0xbb0;
        const XDB::REG_MASK_TYPE DBG_DCPL_S2_DATA = 0xffffffffL;
        const int DBG_DCPL_S2_DATA_OFFSET = 0;
        const int DBG_DCPL_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S2
        const XDB::REG_ADDR_TYPE DBG_DCPL_P_S2 = 0xbb4;
        const XDB::REG_MASK_TYPE DBG_DCPL_P_S2_ADR = 0x1fff;
        const int DBG_DCPL_P_S2_ADR_OFFSET = 0;
        const int DBG_DCPL_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_S2
        const XDB::REG_ADDR_TYPE DBG_DMRX_S2 = 0xbb8;
        const XDB::REG_MASK_TYPE DBG_DMRX_S2_DATA = 0xffffffffL;
        const int DBG_DMRX_S2_DATA_OFFSET = 0;
        const int DBG_DMRX_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S2
        const XDB::REG_ADDR_TYPE DBG_DMRX_P_S2 = 0xbbc;
        const XDB::REG_MASK_TYPE DBG_DMRX_P_S2_ADR = 0x3ff;
        const int DBG_DMRX_P_S2_ADR_OFFSET = 0;
        const int DBG_DMRX_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_S2
        const XDB::REG_ADDR_TYPE DBG_ICDC_S2 = 0xbc0;
        const XDB::REG_MASK_TYPE DBG_ICDC_S2_DATA = 0xffffffffL;
        const int DBG_ICDC_S2_DATA_OFFSET = 0;
        const int DBG_ICDC_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S2
        const XDB::REG_ADDR_TYPE DBG_ICDC_P_S2 = 0xbc4;
        const XDB::REG_MASK_TYPE DBG_ICDC_P_S2_ADR = 0x1ff;
        const int DBG_ICDC_P_S2_ADR_OFFSET = 0;
        const int DBG_ICDC_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_S2
        const XDB::REG_ADDR_TYPE DBG_ISDC_S2 = 0xbc8;
        const XDB::REG_MASK_TYPE DBG_ISDC_S2_DATA = 0xffffffffL;
        const int DBG_ISDC_S2_DATA_OFFSET = 0;
        const int DBG_ISDC_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S2
        const XDB::REG_ADDR_TYPE DBG_ISDC_P_S2 = 0xbcc;
        const XDB::REG_MASK_TYPE DBG_ISDC_P_S2_ADR = 0x1ff;
        const int DBG_ISDC_P_S2_ADR_OFFSET = 0;
        const int DBG_ISDC_P_S2_ADR_RESET = 0x0;
        // End Module CPI_Dbg_Segment
#ifdef INSTALL_REGTABLE
        XDB::RegisterTable &installRegTable(XDB::RegisterTable &tbl) {
            XDB::RegisterTable &myRegs = tbl.addLevel("CPIN");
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
                           "WE", SLG_CSR_S2_TRG_EN_WE, 0x3000000,
                           "WE", SLG_CSR_S2_HDRFLT_WE, SLG_CSR_S2_HDRFLT,
                           "WE", SLG_CSR_S2_CP_SZ_WE, SLG_CSR_S2_CP_SZ,
                           "WE", SLG_CSR_S2_TRIG_WE, 0xc,
                           "WE", SLG_CSR_S2_EN_WE, SLG_CSR_S2_EN, 0));
            myRegs.add(new XDB::RegisterInfo("SLG_DMSK_S2", SLG_DMSK_S2, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SLG_DTRG_S2", SLG_DTRG_S2, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SLG_HLDOFF_S2", SLG_HLDOFF_S2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_P_S2", SLG_MEM_P_S2, 0, 0x81ff83ffL),
                       new XDB::RWBitControl(
                           "WE", SLG_MEM_P_S2_WADR_WE, 0x1ff0000,
                           "WE", SLG_MEM_P_S2_RADR_WE, SLG_MEM_P_S2_RADR, 0));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_S2", SLG_MEM_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,SLG_MEM_P_S2,SLG_MEM_P_S2_RADR));
            myRegs.add(new XDB::RegisterInfo("SLG_TADR_S2", SLG_TADR_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SST_DCPU_S2", SST_DCPU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDMA_S2", SST_DDMA_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDSQ_S2", SST_DDSQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXIO_S2", SST_MAXIO_S2, 0, 0x80000000L),
                       new XDB::RWBitControl(
                           "W", SST_MAXIO_S2_RST, SST_MAXIO_S2_RST, 0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXQ_S2", SST_MAXQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QCPU_S2", SST_QCPU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDMA_S2", SST_QDMA_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDSQ_S2", SST_QDSQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QSTP_S2", SST_QSTP_S2, 0, 0x0));
            // Module CPI_Seg0_Event
            myRegs.add(new XDB::RegisterInfo("ELOGTRG", ELOGTRG, 0, 0x7f3fff),
                       new XDB::RWBitControl(
                           "WE", ELOGTRG_TRGT_WE, 0x300000,
                           "WE", ELOGTRG_NOP_WE, ELOGTRG_NOP,
                           "WE", ELOGTRG_CP_SZ_WE, ELOGTRG_CP_SZ,
                           "WE", ELOGTRG_SEL_WE, 0xc,
                           "WE", ELOGTRG_EN_WE, 0x1, 0));
            myRegs.add(new XDB::RegisterInfo("ELTRG_HO", ELTRG_HO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("EMSYNC_OP", EMSYNC_OP, 0, 0x10001fff),
                       new XDB::RWBitControl(
                           "W", EMSYNC_OP_LMSYNC, EMSYNC_OP_LMSYNC,
                           "WE", EMSYNC_OP_DAT_WE, EMSYNC_OP_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ERTC", ERTC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERXLOG", ERXLOG, 0, 0x0),
                       new XDB::MemHydrant(1024,ERXLOG_P,ERXLOG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ERXLOGFTR", ERXLOGFTR, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERXLOG_P", ERXLOG_P, 0, 0x81ff83ffL),
                       new XDB::RWBitControl(
                           "WE", ERXLOG_P_WADR_WE, ERXLOG_P_WADR,
                           "WE", ERXLOG_P_ADR_WE, ERXLOG_P_ADR, 0));
            myRegs.add(new XDB::RegisterInfo("ERXLTMSK", ERXLTMSK, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERXLTRG", ERXLTRG, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERX_CSR", ERX_CSR, 0, 0x3e0ffac),
                       new XDB::RWBitControl(
                           "WE", ERX_CSR_LP_WE, ERX_CSR_LP,
                           "WE", ERX_CSR_RPHS_WE, ERX_CSR_RPHS,
                           "WE", ERX_CSR_PLLEN_WE, ERX_CSR_PLLEN,
                           "WE", ERX_CSR_EN_WE, ERX_CSR_EN,
                           "WE", ERX_CSR_CHKR_WE, 0x0,
                           "RC", ERX_CSR_CHKERR, ERX_CSR_CHKERR,
                           "RC", ERX_CSR_AULCK, ERX_CSR_AULCK,
                           "RC", ERX_CSR_ALCK, ERX_CSR_ALCK, 0));
            myRegs.add(new XDB::RegisterInfo("ERX_ECTR", ERX_ECTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERX_EDAT", ERX_EDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERX_SOC", ERX_SOC, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("ETFRCERR", ETFRCERR, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETFRCXOR", ETFRCXOR, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETPRBS", ETPRBS, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETST_CSR", ETST_CSR, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", ETST_CSR_FRC_ERR_WE, ETST_CSR_FRC_ERR,
                           "WE", ETST_CSR_START_WE, ETST_CSR_START, 0));
            myRegs.add(new XDB::RegisterInfo("ETXLOG", ETXLOG, 0, 0x0),
                       new XDB::MemHydrant(1024,ETXLOG_P,ETXLOG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ETXLOGFTR", ETXLOGFTR, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETXLOG_P", ETXLOG_P, 0, 0x81ff83ffL),
                       new XDB::RWBitControl(
                           "WE", ETXLOG_P_WADR_WE, ETXLOG_P_WADR,
                           "WE", ETXLOG_P_ADR_WE, ETXLOG_P_ADR, 0));
            myRegs.add(new XDB::RegisterInfo("ETXLTMSK", ETXLTMSK, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETXLTRG", ETXLTRG, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETX_CSR", ETX_CSR, 0, 0x7f0001ff),
                       new XDB::RWBitControl(
                           "WE", ETX_CSR_FDAT_WE, ETX_CSR_FDAT,
                           "WE", ETX_CSR_FLDBG_WE, ETX_CSR_FLDBG,
                           "WE", ETX_CSR_TXI_WE, ETX_CSR_TXI,
                           "RC", ETX_CSR_PLLCK, ETX_CSR_PLLCK,
                           "WE", ETX_CSR_SRC_WE, ETX_CSR_SRC, 0));
            myRegs.add(new XDB::RegisterInfo("EV1DBG", EV1DBG, 0, 0xffbfffffL),
                       new XDB::RWBitControl(
                           "W", EV1DBG_ALGN_EN, EV1DBG_ALGN_EN,
                           "WE", EV1DBG_FRC_WE, 0x3f800000,
                           "RC", EV1DBG_FAIL, EV1DBG_FAIL,
                           "RC", EV1DBG_OPC, EV1DBG_OPC,
                           "RC", EV1DBG_OPR, EV1DBG_OPR,
                           "RC", EV1DBG_EV, EV1DBG_EV, 0));
            myRegs.add(new XDB::RegisterInfo("EV2DBG", EV2DBG, 0, 0xffbfffffL),
                       new XDB::RWBitControl(
                           "W", EV2DBG_ALGN_EN, EV2DBG_ALGN_EN,
                           "WE", EV2DBG_FRC_WE, 0x3f800000,
                           "RC", EV2DBG_FAIL, EV2DBG_FAIL,
                           "RC", EV2DBG_OPC, EV2DBG_OPC,
                           "RC", EV2DBG_OPR, EV2DBG_OPR,
                           "RC", EV2DBG_EV, EV2DBG_EV, 0));
            myRegs.add(new XDB::RegisterInfo("RTC", RTC, 0, 0x0));
            // Module CPI_Seg0_Page01
            myRegs.add(new XDB::RegisterInfo("CALBUS", CALBUS, 0, 0xffff03ffL),
                       new XDB::RWBitControl(
                           "WE", CALBUS_CVAL_WE, CALBUS_CVAL,
                           "WE", CALBUS_G_WE, CALBUS_G,
                           "WE", CALBUS_LS_WE, CALBUS_LS,
                           "WE", CALBUS_HS_WE, CALBUS_HS,
                           "WE", CALBUS_LF_WE, CALBUS_LF,
                           "WE", CALBUS_HF_WE, CALBUS_HF, 0));
            myRegs.add(new XDB::RegisterInfo("CKR_RST", CKR_RST, 0, 0xf),
                       new XDB::RWBitControl(
                           "W", CKR_RST_PCIE_RST, CKR_RST_PCIE_RST,
                           "W", CKR_RST_SDR_RST, CKR_RST_SDR_RST,
                           "W", CKR_RST_LCL_RST, CKR_RST_LCL_RST,
                           "W", CKR_RST_GLBL_RST, CKR_RST_GLBL_RST, 0));
            myRegs.add(new XDB::RegisterInfo("DCSYNC_CLK", DCSYNC_CLK, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ITR_CTL", ITR_CTL, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", ITR_CTL_INTRPT_MSI_WE, ITR_CTL_INTRPT_MSI,
                           "WE", ITR_CTL_INTRPT_EN_WE, ITR_CTL_INTRPT_EN,
                           "WE", ITR_CTL_MIR_EN_WE, ITR_CTL_MIR_EN,
                           "WE", ITR_CTL_CLR_ERR_WE, ITR_CTL_CLR_ERR,
                           "W", ITR_CTL_CLR_ERR, ITR_CTL_CLR_ERR,
                           "WE", ITR_CTL_HOLD_OFF_WE, ITR_CTL_HOLD_OFF,
                           "WE", ITR_CTL_WD_TIMER_WE, ITR_CTL_WD_TIMER, 0));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUL", MIR_CPUL, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUU", MIR_CPUU, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SEG0_CTL", SEG0_CTL, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", SEG0_CTL_TMO_WE, SEG0_CTL_TMO, 0));
            myRegs.add(new XDB::RegisterInfo("SEG0_STATL", SEG0_STATL, 0, 0x3),
                       new XDB::RWBitControl(
                           "RC", SEG0_STATL_TIMEOUT_STATUS, SEG0_STATL_TIMEOUT_STATUS,
                           "RC", SEG0_STATL_MSI_TIMEOUT_STATUS, SEG0_STATL_MSI_TIMEOUT_STATUS, 0));
            myRegs.add(new XDB::RegisterInfo("SEG0_STATU", SEG0_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xff000000L));
            // Module CPI_Itr_Control_S0
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S0", ITR_CAUSL_S0, 0, 0xffffffffL),
                       new XDB::RWBitControl(
                           "RC", ITR_CAUSL_S0_DAT, ITR_CAUSL_S0_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S0", ITR_CAUSU_S0, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", ITR_CAUSU_S0_DAT, ITR_CAUSU_S0_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S0", ITR_CFALL_S0, 0, 0xffffffffL),
                       new XDB::RWBitControl(
                           "RC", ITR_CFALL_S0_DAT, ITR_CFALL_S0_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S0", ITR_CFALU_S0, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", ITR_CFALU_S0_DAT, ITR_CFALU_S0_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S0", ITR_EDGL_S0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S0", ITR_EDGU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S0", ITR_ENAL_S0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S0", ITR_ENAU_S0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S0", ITR_MODL_S0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S0", ITR_MODU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S0", ITR_POLL_S0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S0", ITR_POLU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S0", MIR_ACCL_S0, 0, 0xffffffffL),
                       new XDB::RWBitControl(
                           "RC", MIR_ACCL_S0_DAT, MIR_ACCL_S0_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S0", MIR_ACCU_S0, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", MIR_ACCU_S0_DAT, MIR_ACCU_S0_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S0", MIR_CTR_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S0", MIR_MSKL_S0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S0", MIR_MSKU_S0, 0, 0xffffff));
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
            myRegs.add(new XDB::RegisterInfo("I2C_CSR_S1", I2C_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_RD_S1", I2C_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_WR_S1", I2C_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR_S1", SPI_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_S1", SPI_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR_S1", SPI_WR_S1, 0, 0x0));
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
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S2", ITR_CAUSL_S2, 0, 0xffffffffL),
                       new XDB::RWBitControl(
                           "RC", ITR_CAUSL_S2_DAT, ITR_CAUSL_S2_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S2", ITR_CAUSU_S2, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", ITR_CAUSU_S2_DAT, ITR_CAUSU_S2_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S2", ITR_CFALL_S2, 0, 0xffffffffL),
                       new XDB::RWBitControl(
                           "RC", ITR_CFALL_S2_DAT, ITR_CFALL_S2_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S2", ITR_CFALU_S2, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", ITR_CFALU_S2_DAT, ITR_CFALU_S2_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S2", ITR_EDGL_S2, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S2", ITR_EDGU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S2", ITR_ENAL_S2, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S2", ITR_ENAU_S2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S2", ITR_MODL_S2, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S2", ITR_MODU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S2", ITR_POLL_S2, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S2", ITR_POLU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S2", MIR_ACCL_S2, 0, 0xffffffffL),
                       new XDB::RWBitControl(
                           "RC", MIR_ACCL_S2_DAT, MIR_ACCL_S2_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S2", MIR_ACCU_S2, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", MIR_ACCU_S2_DAT, MIR_ACCU_S2_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S2", MIR_CTR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S2", MIR_MSKL_S2, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S2", MIR_MSKU_S2, 0, 0xffffff));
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
                           "WE", SLG_CSR_S1_TRG_EN_WE, 0x3000000,
                           "WE", SLG_CSR_S1_HDRFLT_WE, SLG_CSR_S1_HDRFLT,
                           "WE", SLG_CSR_S1_CP_SZ_WE, SLG_CSR_S1_CP_SZ,
                           "WE", SLG_CSR_S1_TRIG_WE, 0xc,
                           "WE", SLG_CSR_S1_EN_WE, SLG_CSR_S1_EN, 0));
            myRegs.add(new XDB::RegisterInfo("SLG_DMSK_S1", SLG_DMSK_S1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SLG_DTRG_S1", SLG_DTRG_S1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SLG_HLDOFF_S1", SLG_HLDOFF_S1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_P_S1", SLG_MEM_P_S1, 0, 0x81ff83ffL),
                       new XDB::RWBitControl(
                           "WE", SLG_MEM_P_S1_WADR_WE, 0x1ff0000,
                           "WE", SLG_MEM_P_S1_RADR_WE, SLG_MEM_P_S1_RADR, 0));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_S1", SLG_MEM_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,SLG_MEM_P_S1,SLG_MEM_P_S1_RADR));
            myRegs.add(new XDB::RegisterInfo("SLG_TADR_S1", SLG_TADR_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SST_DCPU_S1", SST_DCPU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDMA_S1", SST_DDMA_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDSQ_S1", SST_DDSQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXIO_S1", SST_MAXIO_S1, 0, 0x80000000L),
                       new XDB::RWBitControl(
                           "W", SST_MAXIO_S1_RST, SST_MAXIO_S1_RST, 0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXQ_S1", SST_MAXQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QCPU_S1", SST_QCPU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDMA_S1", SST_QDMA_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDSQ_S1", SST_QDSQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QSTP_S1", SST_QSTP_S1, 0, 0x0));
            // Module CPI_Seg0_Debug
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP0", IPP_LOG_CMP0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP1", IPP_LOG_CMP1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP2", IPP_LOG_CMP2, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP3", IPP_LOG_CMP3, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CSR", IPP_LOG_CSR, 0, 0xbf7e1fffL),
                       new XDB::RWBitControl(
                           "WE", IPP_LOG_CSR_BAR_MSK_WE, 0x7e000000,
                           "WE", IPP_LOG_CSR_BAR_CMP_WE, 0xfc0000,
                           "WE", IPP_LOG_CSR_SIZE_WE, 0x0,
                           "WE", IPP_LOG_CSR_TRIG_WE, 0xc,
                           "WE", IPP_LOG_CSR_EN_WE, IPP_LOG_CSR_EN, 0));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_FILT", IPP_LOG_FILT, 0, 0xbfff),
                       new XDB::RWBitControl(
                           "WE", IPP_LOG_FILT_BAR_WE, IPP_LOG_FILT_BAR,
                           "WE", IPP_LOG_FILT_TYPE_EN_WE, 0xfc,
                           "WE", IPP_LOG_FILT_EN_WE, IPP_LOG_FILT_EN, 0));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK0", IPP_LOG_MSK0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK1", IPP_LOG_MSK1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK2", IPP_LOG_MSK2, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK3", IPP_LOG_MSK3, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_PTR", IPP_LOG_PTR, 0, 0x81ff87ffL),
                       new XDB::RWBitControl(
                           "WE", IPP_LOG_PTR_WADR_WE, IPP_LOG_PTR_WADR,
                           "WE", IPP_LOG_PTR_RADR_WE, IPP_LOG_PTR_RADR, 0));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_RDAT", IPP_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(2048,IPP_LOG_PTR,IPP_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("IPP_PKT_ERR", IPP_PKT_ERR, 0, 0x3f),
                       new XDB::RWBitControl(
                           "RC", IPP_PKT_ERR_BYTE, IPP_PKT_ERR_BYTE,
                           "RC", IPP_PKT_ERR_TYPE, IPP_PKT_ERR_TYPE,
                           "RC", IPP_PKT_ERR_POIS, IPP_PKT_ERR_POIS,
                           "RC", IPP_PKT_ERR_LEN, IPP_PKT_ERR_LEN,
                           "RC", IPP_PKT_ERR_FRM, IPP_PKT_ERR_FRM,
                           "RC", IPP_PKT_ERR_PCIE, IPP_PKT_ERR_PCIE, 0));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP0", OPA_LOG_CMP0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP1", OPA_LOG_CMP1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP2", OPA_LOG_CMP2, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP3", OPA_LOG_CMP3, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CSR", OPA_LOG_CSR, 0, 0xbf7e1fffL),
                       new XDB::RWBitControl(
                           "WE", OPA_LOG_CSR_BAR_MSK_WE, 0x7e000000,
                           "WE", OPA_LOG_CSR_BAR_CMP_WE, 0xfc0000,
                           "WE", OPA_LOG_CSR_SIZE_WE, OPA_LOG_CSR_SIZE,
                           "WE", OPA_LOG_CSR_TRIG_WE, 0xc,
                           "WE", OPA_LOG_CSR_EN_WE, OPA_LOG_CSR_EN, 0));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_FILT", OPA_LOG_FILT, 0, 0xbfff),
                       new XDB::RWBitControl(
                           "WE", OPA_LOG_FILT_BAR_WE, OPA_LOG_FILT_BAR,
                           "WE", OPA_LOG_FILT_TYPE_EN_WE, 0xfc,
                           "WE", OPA_LOG_FILT_CAP_EN_WE, OPA_LOG_FILT_CAP_EN, 0));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK0", OPA_LOG_MSK0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK1", OPA_LOG_MSK1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK2", OPA_LOG_MSK2, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK3", OPA_LOG_MSK3, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_PTR", OPA_LOG_PTR, 0, 0x81ff87ffL),
                       new XDB::RWBitControl(
                           "WE", OPA_LOG_PTR_WADR_WE, OPA_LOG_PTR_WADR,
                           "WE", OPA_LOG_PTR_RADR_WE, OPA_LOG_PTR_RADR, 0));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_RDAT", OPA_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(2048,OPA_LOG_PTR,OPA_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("OPA_PKT_ERR", OPA_PKT_ERR, 0, 0xf),
                       new XDB::RWBitControl(
                           "RC", OPA_PKT_ERR_CRED, OPA_PKT_ERR_CRED,
                           "RC", OPA_PKT_ERR_LEN, OPA_PKT_ERR_LEN,
                           "RC", OPA_PKT_ERR_ARB, OPA_PKT_ERR_ARB,
                           "RC", OPA_PKT_ERR_CMD, OPA_PKT_ERR_CMD, 0));
            myRegs.add(new XDB::RegisterInfo("SEG0STATS_MAXIOCTR", SEG0STATS_MAXIOCTR, 0, 0x80000000L),
                       new XDB::RWBitControl(
                           "W", SEG0STATS_MAXIOCTR_SGS_RESET, SEG0STATS_MAXIOCTR_SGS_RESET, 0));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_CSR", SQR_BIST_CSR, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", SQR_BIST_CSR_DAT_SEL_WE, SQR_BIST_CSR_DAT_SEL, 0));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_DPTH", SQR_BIST_DPTH, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_EADR", SQR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_EDAT", SQR_BIST_EDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SQR_CSR_ADR", SQR_CSR_ADR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SQR_CSR_DAT", SQR_CSR_DAT, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SQR_ERR", SQR_ERR, 0, 0xf1f),
                       new XDB::RWBitControl(
                           "RC", SQR_ERR_S4_DLY, SQR_ERR_S4_DLY,
                           "RC", SQR_ERR_S3_DLY, SQR_ERR_S3_DLY,
                           "RC", SQR_ERR_S4_TIM, SQR_ERR_S4_TIM,
                           "RC", SQR_ERR_S3_TIM, SQR_ERR_S3_TIM,
                           "RC", SQR_ERR_PLL_LCK, SQR_ERR_PLL_LCK,
                           "RC", SQR_ERR_S2_DLY, SQR_ERR_S2_DLY,
                           "RC", SQR_ERR_S1_DLY, SQR_ERR_S1_DLY,
                           "RC", SQR_ERR_S2_TIM, SQR_ERR_S2_TIM,
                           "RC", SQR_ERR_S1_TIM, SQR_ERR_S1_TIM, 0));
            myRegs.add(new XDB::RegisterInfo("SQR_SG0_DPADR", SQR_SG0_DPADR, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("SQR_SG0_DPDAT", SQR_SG0_DPDAT, 0, 0x0),
                       new XDB::MemHydrant(1024,SQR_SG0_DPADR,SQR_SG0_DPADR_ADR));
            // Module CPI_Itr_Control_S1
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S1", ITR_CAUSL_S1, 0, 0xffffffffL),
                       new XDB::RWBitControl(
                           "RC", ITR_CAUSL_S1_DAT, ITR_CAUSL_S1_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S1", ITR_CAUSU_S1, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", ITR_CAUSU_S1_DAT, ITR_CAUSU_S1_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S1", ITR_CFALL_S1, 0, 0xffffffffL),
                       new XDB::RWBitControl(
                           "RC", ITR_CFALL_S1_DAT, ITR_CFALL_S1_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S1", ITR_CFALU_S1, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", ITR_CFALU_S1_DAT, ITR_CFALU_S1_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S1", ITR_EDGL_S1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S1", ITR_EDGU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S1", ITR_ENAL_S1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S1", ITR_ENAU_S1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S1", ITR_MODL_S1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S1", ITR_MODU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S1", ITR_POLL_S1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S1", ITR_POLU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S1", MIR_ACCL_S1, 0, 0xffffffffL),
                       new XDB::RWBitControl(
                           "RC", MIR_ACCL_S1_DAT, MIR_ACCL_S1_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S1", MIR_ACCU_S1, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", MIR_ACCU_S1_DAT, MIR_ACCU_S1_DAT, 0));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S1", MIR_CTR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S1", MIR_MSKL_S1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S1", MIR_MSKU_S1, 0, 0xffffff));
            return tbl;
        }
#endif // INSTALL_REGTABLE
      } // End CPIN

#ifdef INSTALL_REGTABLE
      XDB::RegisterTable &installRegTable(XDB::RegisterTable &tbl) {

        CPIN::installRegTable(tbl);

        return tbl;
      }
#endif // INSTALL_REGTABLE
    } // namespace SEG0
    namespace SEG1 {
      namespace CPIN { 
     // Begin Module CPI_SegIF_Page0
        // Definitions for CPI_SegIF_Page0::SEG_DIAG
        const XDB::REG_ADDR_TYPE SEG_DIAG = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_B3 = 0xff000000L;
        const int SEG_DIAG_B3_OFFSET = 24;
        const int SEG_DIAG_B3_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_B2 = 0xff0000;
        const int SEG_DIAG_B2_OFFSET = 16;
        const int SEG_DIAG_B2_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_B1 = 0xff00;
        const int SEG_DIAG_B1_OFFSET = 8;
        const int SEG_DIAG_B1_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_N1 = 0xf0;
        const int SEG_DIAG_N1_OFFSET = 4;
        const int SEG_DIAG_N1_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_N0 = 0xf;
        const int SEG_DIAG_N0_OFFSET = 0;
        const int SEG_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::TAGDELAY
        const XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        const XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000L;
        const int TAGDELAY_TAG_OFFSET = 24;
        const int TAGDELAY_TAG_RESET = 0x0;
        const XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        const int TAGDELAY_DLY_OFFSET = 0;
        const int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_STATL
        const XDB::REG_ADDR_TYPE SEG_STATL = 0x8;
        const XDB::REG_MASK_TYPE SEG_STATL_PBITS = 0xffff0000L;
        const int SEG_STATL_PBITS_OFFSET = 16;
        const int SEG_STATL_PBITS_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_STL_STP = 0x8000;
        const int SEG_STATL_STL_STP_OFFSET = 15;
        const int SEG_STATL_STL_STP_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_STL_DSQ = 0x4000;
        const int SEG_STATL_STL_DSQ_OFFSET = 14;
        const int SEG_STATL_STL_DSQ_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_DMA_ERR = 0x2000;
        const int SEG_STATL_DMA_ERR_OFFSET = 13;
        const int SEG_STATL_DMA_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_DMA_BUSY = 0x1000;
        const int SEG_STATL_DMA_BUSY_OFFSET = 12;
        const int SEG_STATL_DMA_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_STP_ERR = 0x800;
        const int SEG_STATL_STP_ERR_OFFSET = 11;
        const int SEG_STATL_STP_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_STP_BUSY = 0x400;
        const int SEG_STATL_STP_BUSY_OFFSET = 10;
        const int SEG_STATL_STP_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_SEG_ERR = 0x200;
        const int SEG_STATL_SEG_ERR_OFFSET = 9;
        const int SEG_STATL_SEG_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_SGB_OFF = 0x100;
        const int SEG_STATL_SGB_OFF_OFFSET = 8;
        const int SEG_STATL_SGB_OFF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_DSQ_ERR = 0x8;
        const int SEG_STATL_DSQ_ERR_OFFSET = 3;
        const int SEG_STATL_DSQ_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_DSQ_BUSY = 0x4;
        const int SEG_STATL_DSQ_BUSY_OFFSET = 2;
        const int SEG_STATL_DSQ_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_MF_DATA = 0x2;
        const int SEG_STATL_MF_DATA_OFFSET = 1;
        const int SEG_STATL_MF_DATA_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_DAC_NZ = 0x1;
        const int SEG_STATL_DAC_NZ_OFFSET = 0;
        const int SEG_STATL_DAC_NZ_RESET = 0x1;
        // Definitions for CPI_SegIF_Page0::SEG_STATU
        const XDB::REG_ADDR_TYPE SEG_STATU = 0xc;
        const XDB::REG_MASK_TYPE SEG_STATU_TAG = 0xff000000L;
        const int SEG_STATU_TAG_OFFSET = 24;
        const int SEG_STATU_TAG_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATU_PBITS = 0xffffff;
        const int SEG_STATU_PBITS_OFFSET = 0;
        const int SEG_STATU_PBITS_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SBUS_CTL
        const XDB::REG_ADDR_TYPE SBUS_CTL = 0x10;
        const XDB::REG_MASK_TYPE SBUS_CTL_RST = 0x80000000L;
        const int SBUS_CTL_RST_OFFSET = 31;
        const int SBUS_CTL_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ_WE = 0x8000;
        const int SBUS_CTL_ST_DSQ_WE_OFFSET = 15;
        const int SBUS_CTL_ST_DSQ_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ = 0x4000;
        const int SBUS_CTL_ST_DSQ_OFFSET = 14;
        const int SBUS_CTL_ST_DSQ_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_ST_STP_WE = 0x2000;
        const int SBUS_CTL_ST_STP_WE_OFFSET = 13;
        const int SBUS_CTL_ST_STP_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_ST_STP = 0x1000;
        const int SBUS_CTL_ST_STP_OFFSET = 12;
        const int SBUS_CTL_ST_STP_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_EEVL_WE = 0x400;
        const int SBUS_CTL_EEVL_WE_OFFSET = 10;
        const int SBUS_CTL_EEVL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_EEVL = 0x300;
        const int SBUS_CTL_EEVL_OFFSET = 8;
        const int SBUS_CTL_EEVL_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_TMO_WE = 0x80;
        const int SBUS_CTL_TMO_WE_OFFSET = 7;
        const int SBUS_CTL_TMO_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_TMO = 0x7f;
        const int SBUS_CTL_TMO_OFFSET = 0;
        const int SBUS_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_SegIF_Page0::SBUS_STAT
        const XDB::REG_ADDR_TYPE SBUS_STAT = 0x14;
        const XDB::REG_MASK_TYPE SBUS_STAT_CMQ_ST = 0xf0000;
        const int SBUS_STAT_CMQ_ST_OFFSET = 16;
        const int SBUS_STAT_CMQ_ST_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_REF = 0x800;
        const int SBUS_STAT_REF_OFFSET = 11;
        const int SBUS_STAT_REF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_RATE = 0x400;
        const int SBUS_STAT_RATE_OFFSET = 10;
        const int SBUS_STAT_RATE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_RD_TO = 0x40;
        const int SBUS_STAT_RD_TO_OFFSET = 6;
        const int SBUS_STAT_RD_TO_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_SB_ERR = 0x20;
        const int SBUS_STAT_SB_ERR_OFFSET = 5;
        const int SBUS_STAT_SB_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_SB_HLD = 0x10;
        const int SBUS_STAT_SB_HLD_OFFSET = 4;
        const int SBUS_STAT_SB_HLD_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_P0_TO = 0x8;
        const int SBUS_STAT_P0_TO_OFFSET = 3;
        const int SBUS_STAT_P0_TO_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_SB_TO = 0x4;
        const int SBUS_STAT_SB_TO_OFFSET = 2;
        const int SBUS_STAT_SB_TO_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_LFSR_ERR = 0x2;
        const int SBUS_STAT_LFSR_ERR_OFFSET = 1;
        const int SBUS_STAT_LFSR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_SB_OFF = 0x1;
        const int SBUS_STAT_SB_OFF_OFFSET = 0;
        const int SBUS_STAT_SB_OFF_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSR
        const XDB::REG_ADDR_TYPE SEG_LFSR = 0x18;
        const XDB::REG_MASK_TYPE SEG_LFSR_SEED = 0xffffffffL;
        const int SEG_LFSR_SEED_OFFSET = 0;
        const int SEG_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSRU
        const XDB::REG_ADDR_TYPE SEG_LFSRU = 0x1c;
        const XDB::REG_MASK_TYPE SEG_LFSRU_SEED = 0xffffffffL;
        const int SEG_LFSRU_SEED_OFFSET = 0;
        const int SEG_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CSR
        const XDB::REG_ADDR_TYPE DMA_CSR = 0x20;
        const XDB::REG_MASK_TYPE DMA_CSR_DT_P = 0x7fc00000;
        const int DMA_CSR_DT_P_OFFSET = 22;
        const int DMA_CSR_DT_P_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_MRX_ERR = 0x200000;
        const int DMA_CSR_MRX_ERR_OFFSET = 21;
        const int DMA_CSR_MRX_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_RDR_ERR = 0x100000;
        const int DMA_CSR_RDR_ERR_OFFSET = 20;
        const int DMA_CSR_RDR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_SPF_ERR = 0x80000;
        const int DMA_CSR_SPF_ERR_OFFSET = 19;
        const int DMA_CSR_SPF_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_CPL_ERR = 0x40000;
        const int DMA_CSR_CPL_ERR_OFFSET = 18;
        const int DMA_CSR_CPL_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_SEQ_ERR = 0x20000;
        const int DMA_CSR_SEQ_ERR_OFFSET = 17;
        const int DMA_CSR_SEQ_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_BSY = 0x10000;
        const int DMA_CSR_BSY_OFFSET = 16;
        const int DMA_CSR_BSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_EN_WE = 0x2000;
        const int DMA_CSR_EN_WE_OFFSET = 13;
        const int DMA_CSR_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_EN = 0x1000;
        const int DMA_CSR_EN_OFFSET = 12;
        const int DMA_CSR_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_SZ_WE = 0x200;
        const int DMA_CSR_SZ_WE_OFFSET = 9;
        const int DMA_CSR_SZ_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_SZ = 0x1ff;
        const int DMA_CSR_SZ_OFFSET = 0;
        const int DMA_CSR_SZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUL
        const XDB::REG_ADDR_TYPE DMA_CPUL = 0x24;
        const XDB::REG_MASK_TYPE DMA_CPUL_ADR = 0xfffffffcL;
        const int DMA_CPUL_ADR_OFFSET = 2;
        const int DMA_CPUL_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUU
        const XDB::REG_ADDR_TYPE DMA_CPUU = 0x28;
        const XDB::REG_MASK_TYPE DMA_CPUU_ADR = 0xffffffffL;
        const int DMA_CPUU_ADR_OFFSET = 0;
        const int DMA_CPUU_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_CTL
        const XDB::REG_ADDR_TYPE DSQ_CTL = 0x30;
        const XDB::REG_MASK_TYPE DSQ_CTL_FL_MF = 0x10000000;
        const int DSQ_CTL_FL_MF_OFFSET = 28;
        const int DSQ_CTL_FL_MF_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_DMAEN_WE = 0x8000000;
        const int DSQ_CTL_DMAEN_WE_OFFSET = 27;
        const int DSQ_CTL_DMAEN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_DMAEN = 0x4000000;
        const int DSQ_CTL_DMAEN_OFFSET = 26;
        const int DSQ_CTL_DMAEN_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_EN_WE = 0x2000000;
        const int DSQ_CTL_EN_WE_OFFSET = 25;
        const int DSQ_CTL_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_EN = 0x1000000;
        const int DSQ_CTL_EN_OFFSET = 24;
        const int DSQ_CTL_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_OFST_WE = 0x200000;
        const int DSQ_CTL_OFST_WE_OFFSET = 21;
        const int DSQ_CTL_OFST_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_OFST = 0x1fffff;
        const int DSQ_CTL_OFST_OFFSET = 0;
        const int DSQ_CTL_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_STAT
        const XDB::REG_ADDR_TYPE DSQ_STAT = 0x34;
        const XDB::REG_MASK_TYPE DSQ_STAT_MF_UF = 0x4000000;
        const int DSQ_STAT_MF_UF_OFFSET = 26;
        const int DSQ_STAT_MF_UF_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_P0RD_ER = 0x2000000;
        const int DSQ_STAT_P0RD_ER_OFFSET = 25;
        const int DSQ_STAT_P0RD_ER_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_P0WR_ER = 0x1000000;
        const int DSQ_STAT_P0WR_ER_OFFSET = 24;
        const int DSQ_STAT_P0WR_ER_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_LEF3 = 0x800000;
        const int DSQ_STAT_LEF3_OFFSET = 23;
        const int DSQ_STAT_LEF3_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_LEF2 = 0x400000;
        const int DSQ_STAT_LEF2_OFFSET = 22;
        const int DSQ_STAT_LEF2_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_LEF1 = 0x200000;
        const int DSQ_STAT_LEF1_OFFSET = 21;
        const int DSQ_STAT_LEF1_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_LEF0 = 0x100000;
        const int DSQ_STAT_LEF0_OFFSET = 20;
        const int DSQ_STAT_LEF0_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_EF3 = 0x80000;
        const int DSQ_STAT_EF3_OFFSET = 19;
        const int DSQ_STAT_EF3_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_EF2 = 0x40000;
        const int DSQ_STAT_EF2_OFFSET = 18;
        const int DSQ_STAT_EF2_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_EF1 = 0x20000;
        const int DSQ_STAT_EF1_OFFSET = 17;
        const int DSQ_STAT_EF1_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_EF0 = 0x10000;
        const int DSQ_STAT_EF0_OFFSET = 16;
        const int DSQ_STAT_EF0_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_TOST = 0xc000;
        const int DSQ_STAT_TOST_OFFSET = 14;
        const XDB::REG_MASK_TYPE DSQ_STAT_CRST = 0x3000;
        const int DSQ_STAT_CRST_OFFSET = 12;
        const int DSQ_STAT_CRST_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_T2ST = 0xc00;
        const int DSQ_STAT_T2ST_OFFSET = 10;
        const int DSQ_STAT_T2ST_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_T1ST = 0x300;
        const int DSQ_STAT_T1ST_OFFSET = 8;
        const int DSQ_STAT_T1ST_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_HCND = 0xf0;
        const int DSQ_STAT_HCND_OFFSET = 4;
        const int DSQ_STAT_HCND_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_SQ_ERR = 0x8;
        const int DSQ_STAT_SQ_ERR_OFFSET = 3;
        const int DSQ_STAT_SQ_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_MF_OF = 0x4;
        const int DSQ_STAT_MF_OF_OFFSET = 2;
        const int DSQ_STAT_MF_OF_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_MFC_OF = 0x2;
        const int DSQ_STAT_MFC_OF_OFFSET = 1;
        const int DSQ_STAT_MFC_OF_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_BSY = 0x1;
        const int DSQ_STAT_BSY_OFFSET = 0;
        const int DSQ_STAT_BSY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_BASE
        const XDB::REG_ADDR_TYPE DSQ_BASE = 0x38;
        const XDB::REG_MASK_TYPE DSQ_BASE_BNK_WE = 0x4000000;
        const int DSQ_BASE_BNK_WE_OFFSET = 26;
        const int DSQ_BASE_BNK_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_BASE_BNK = 0x3800000;
        const int DSQ_BASE_BNK_OFFSET = 23;
        const int DSQ_BASE_BNK_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_BASE_OFST_WE = 0x400000;
        const int DSQ_BASE_OFST_WE_OFFSET = 22;
        const int DSQ_BASE_OFST_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_BASE_OFST = 0x3ffffe;
        const int DSQ_BASE_OFST_OFFSET = 1;
        const int DSQ_BASE_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MCTR
        const XDB::REG_ADDR_TYPE DSQ_MCTR = 0x3c;
        const XDB::REG_MASK_TYPE DSQ_MCTR_CNT = 0xffffff;
        const int DSQ_MCTR_CNT_OFFSET = 0;
        const int DSQ_MCTR_CNT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO
        const XDB::REG_ADDR_TYPE DSQ_MFIFO = 0x40;
        const XDB::REG_MASK_TYPE DSQ_MFIFO_DAT = 0xffffffffL;
        const int DSQ_MFIFO_DAT_OFFSET = 0;
        const int DSQ_MFIFO_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO_P
        const XDB::REG_ADDR_TYPE DSQ_MFIFO_P = 0x44;
        const XDB::REG_MASK_TYPE DSQ_MFIFO_P_WCNT = 0x1ff0000;
        const int DSQ_MFIFO_P_WCNT_OFFSET = 16;
        const int DSQ_MFIFO_P_WCNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_MFIFO_P_ADR = 0xff;
        const int DSQ_MFIFO_P_ADR_OFFSET = 0;
        const int DSQ_MFIFO_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM
        const XDB::REG_ADDR_TYPE DSQ_MEM = 0x48;
        const XDB::REG_MASK_TYPE DSQ_MEM_DAT = 0xffffffffL;
        const int DSQ_MEM_DAT_OFFSET = 0;
        const int DSQ_MEM_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM_P
        const XDB::REG_ADDR_TYPE DSQ_MEM_P = 0x4c;
        const XDB::REG_MASK_TYPE DSQ_MEM_P_BNK = 0x1c00000;
        const int DSQ_MEM_P_BNK_OFFSET = 22;
        const int DSQ_MEM_P_BNK_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_MEM_P_ADR = 0x3fffff;
        const int DSQ_MEM_P_ADR_OFFSET = 0;
        const int DSQ_MEM_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_CSR
        const XDB::REG_ADDR_TYPE STP_CSR = 0x58;
        const XDB::REG_MASK_TYPE STP_CSR_CPOS = 0xff0000;
        const int STP_CSR_CPOS_OFFSET = 16;
        const int STP_CSR_CPOS_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_BSY = 0x8000;
        const int STP_CSR_BSY_OFFSET = 15;
        const int STP_CSR_BSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_RD_ERR = 0x4000;
        const int STP_CSR_RD_ERR_OFFSET = 14;
        const int STP_CSR_RD_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_P0_ERR = 0x2000;
        const int STP_CSR_P0_ERR_OFFSET = 13;
        const int STP_CSR_P0_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_SQ_ERR = 0x1000;
        const int STP_CSR_SQ_ERR_OFFSET = 12;
        const int STP_CSR_SQ_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_EN_WE = 0x800;
        const int STP_CSR_EN_WE_OFFSET = 11;
        const int STP_CSR_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_EN = 0x400;
        const int STP_CSR_EN_OFFSET = 10;
        const int STP_CSR_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_TSZ_WE = 0x100;
        const int STP_CSR_TSZ_WE_OFFSET = 8;
        const int STP_CSR_TSZ_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_TSZ = 0xff;
        const int STP_CSR_TSZ_OFFSET = 0;
        const int STP_CSR_TSZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR
        const XDB::REG_ADDR_TYPE STP_INSTR = 0x50;
        const XDB::REG_MASK_TYPE STP_INSTR_DAT = 0xffffffffL;
        const int STP_INSTR_DAT_OFFSET = 0;
        const int STP_INSTR_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR_P
        const XDB::REG_ADDR_TYPE STP_INSTR_P = 0x54;
        const XDB::REG_MASK_TYPE STP_INSTR_P_ADR = 0x1ff;
        const int STP_INSTR_P_ADR_OFFSET = 0;
        const int STP_INSTR_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_CSR
        const XDB::REG_ADDR_TYPE JTAG_CSR = 0x60;
        const XDB::REG_MASK_TYPE JTAG_CSR_BUSY = 0x80000000L;
        const int JTAG_CSR_BUSY_OFFSET = 31;
        const int JTAG_CSR_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_SM = 0x7000000;
        const int JTAG_CSR_SM_OFFSET = 24;
        const int JTAG_CSR_SM_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_RD1_ERR = 0x40000;
        const int JTAG_CSR_RD1_ERR_OFFSET = 18;
        const int JTAG_CSR_RD1_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_RD0_ERR = 0x20000;
        const int JTAG_CSR_RD0_ERR_OFFSET = 17;
        const int JTAG_CSR_RD0_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_WR_ERR = 0x10000;
        const int JTAG_CSR_WR_ERR_OFFSET = 16;
        const int JTAG_CSR_WR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_GLBL_WE = 0x200;
        const int JTAG_CSR_GLBL_WE_OFFSET = 9;
        const int JTAG_CSR_GLBL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE1 = 0x100;
        const int JTAG_CSR_GLBL_OE1_OFFSET = 8;
        const int JTAG_CSR_GLBL_OE1_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE0 = 0x80;
        const int JTAG_CSR_GLBL_OE0_OFFSET = 7;
        const int JTAG_CSR_GLBL_OE0_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_PORT_WE = 0x40;
        const int JTAG_CSR_PORT_WE_OFFSET = 6;
        const int JTAG_CSR_PORT_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_PORT1_EN = 0x20;
        const int JTAG_CSR_PORT1_EN_OFFSET = 5;
        const int JTAG_CSR_PORT1_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_PORT0_EN = 0x10;
        const int JTAG_CSR_PORT0_EN_OFFSET = 4;
        const int JTAG_CSR_PORT0_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_SPEED_WE = 0x4;
        const int JTAG_CSR_SPEED_WE_OFFSET = 2;
        const int JTAG_CSR_SPEED_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_SPEED = 0x3;
        const int JTAG_CSR_SPEED_OFFSET = 0;
        const int JTAG_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_WR
        const XDB::REG_ADDR_TYPE JTAG_WR = 0x64;
        const XDB::REG_MASK_TYPE JTAG_WR_SHFT_CNT = 0x70000;
        const int JTAG_WR_SHFT_CNT_OFFSET = 16;
        const int JTAG_WR_SHFT_CNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_WR_TMS = 0xff00;
        const int JTAG_WR_TMS_OFFSET = 8;
        const int JTAG_WR_TMS_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_WR_TDI = 0xff;
        const int JTAG_WR_TDI_OFFSET = 0;
        const int JTAG_WR_TDI_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD0
        const XDB::REG_ADDR_TYPE JTAG_RD0 = 0x68;
        const XDB::REG_MASK_TYPE JTAG_RD0_DAT = 0xffffffffL;
        const int JTAG_RD0_DAT_OFFSET = 0;
        const int JTAG_RD0_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD1
        const XDB::REG_ADDR_TYPE JTAG_RD1 = 0x6c;
        const XDB::REG_MASK_TYPE JTAG_RD1_DAT = 0xffffffffL;
        const int JTAG_RD1_DAT_OFFSET = 0;
        const int JTAG_RD1_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVDSQ
        const XDB::REG_ADDR_TYPE EVDSQ = 0xd0;
        const XDB::REG_MASK_TYPE EVDSQ_PTR_WE = 0x8000;
        const int EVDSQ_PTR_WE_OFFSET = 15;
        const int EVDSQ_PTR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVDSQ_PTR = 0x6000;
        const int EVDSQ_PTR_OFFSET = 13;
        const int EVDSQ_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVDSQ_OPC_WE = 0x1000;
        const int EVDSQ_OPC_WE_OFFSET = 12;
        const int EVDSQ_OPC_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVDSQ_OPC = 0xf00;
        const int EVDSQ_OPC_OFFSET = 8;
        const int EVDSQ_OPC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVDSQ_EV = 0xff;
        const int EVDSQ_EV_OFFSET = 0;
        const int EVDSQ_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVMAP
        const XDB::REG_ADDR_TYPE EVMAP = 0xd4;
        const XDB::REG_MASK_TYPE EVMAP_PTR_WE = 0x10000000;
        const int EVMAP_PTR_WE_OFFSET = 28;
        const int EVMAP_PTR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_OUT = 0x8000000;
        const int EVMAP_OUT_OFFSET = 27;
        const int EVMAP_OUT_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_PTR = 0x7000000;
        const int EVMAP_PTR_OFFSET = 24;
        const int EVMAP_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_OPID_WE = 0x100000;
        const int EVMAP_OPID_WE_OFFSET = 20;
        const int EVMAP_OPID_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_OPID = 0xff000;
        const int EVMAP_OPID_OFFSET = 12;
        const int EVMAP_OPID_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_SHRID = 0x700;
        const int EVMAP_SHRID_OFFSET = 8;
        const int EVMAP_SHRID_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_EV_WE = 0x8;
        const int EVMAP_EV_WE_OFFSET = 3;
        const int EVMAP_EV_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_EV = 0x7;
        const int EVMAP_EV_OFFSET = 0;
        const int EVMAP_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVGEN
        const XDB::REG_ADDR_TYPE EVGEN = 0xd8;
        const XDB::REG_MASK_TYPE EVGEN_DONE_WE = 0x800000;
        const int EVGEN_DONE_WE_OFFSET = 23;
        const int EVGEN_DONE_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVGEN_DONE = 0x300000;
        const int EVGEN_DONE_OFFSET = 20;
        const int EVGEN_DONE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVGEN_EV_WE = 0x10000;
        const int EVGEN_EV_WE_OFFSET = 16;
        const int EVGEN_EV_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVGEN_LEV = 0xff00;
        const int EVGEN_LEV_OFFSET = 8;
        const int EVGEN_LEV_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVGEN_EV = 0xff;
        const int EVGEN_EV_OFFSET = 0;
        const int EVGEN_EV_RESET = 0x0;
      // End Module CPI_SegIF_Page0
      // Begin Module CPI_SegRemote_Page0
        // Definitions for CPI_SegRemote_Page0::EVRGEN
        const XDB::REG_ADDR_TYPE EVRGEN = 0xe0;
        const XDB::REG_MASK_TYPE EVRGEN_FLDBG = 0x1000000;
        const int EVRGEN_FLDBG_OFFSET = 24;
        const XDB::REG_MASK_TYPE EVRGEN_DONE_WE = 0x800000;
        const int EVRGEN_DONE_WE_OFFSET = 23;
        const int EVRGEN_DONE_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_DONE = 0x300000;
        const int EVRGEN_DONE_OFFSET = 20;
        const int EVRGEN_DONE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_EV_WE = 0x10000;
        const int EVRGEN_EV_WE_OFFSET = 16;
        const int EVRGEN_EV_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_LEV = 0xff00;
        const int EVRGEN_LEV_OFFSET = 8;
        const int EVRGEN_LEV_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_EV = 0xff;
        const int EVRGEN_EV_OFFSET = 0;
        const int EVRGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::EVRDBG
        const XDB::REG_ADDR_TYPE EVRDBG = 0xe4;
        const XDB::REG_MASK_TYPE EVRDBG_ALGN_EN = 0x80000000L;
        const int EVRDBG_ALGN_EN_OFFSET = 31;
        const int EVRDBG_ALGN_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_FRC_WE = 0x40000000;
        const int EVRDBG_FRC_WE_OFFSET = 30;
        const XDB::REG_MASK_TYPE EVRDBG_FRC = 0x20000000;
        const int EVRDBG_FRC_OFFSET = 29;
        const int EVRDBG_FRC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_XDAT = 0x1f800000;
        const int EVRDBG_XDAT_OFFSET = 23;
        const XDB::REG_MASK_TYPE EVRDBG_FAIL = 0x300000;
        const int EVRDBG_FAIL_OFFSET = 20;
        const int EVRDBG_FAIL_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_OPC = 0xf0000;
        const int EVRDBG_OPC_OFFSET = 16;
        const int EVRDBG_OPC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_OPR = 0xff00;
        const int EVRDBG_OPR_OFFSET = 8;
        const int EVRDBG_OPR_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_EV = 0xff;
        const int EVRDBG_EV_OFFSET = 0;
        const int EVRDBG_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSR
        const XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        const XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffffL;
        const int SBUS_LFSR_SEED_OFFSET = 0;
        const int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSRU
        const XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        const XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffffL;
        const int SBUS_LFSRU_SEED_OFFSET = 0;
        const int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK
        const XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        const XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffffL;
        const int RSRC_MSK_DATA_OFFSET = 0;
        const int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK_P
        const XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        const int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        const int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0x3ff00;
        const int RSRC_MSK_P_MAXR_OFFSET = 8;
        const int RSRC_MSK_P_MAXR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x80;
        const int RSRC_MSK_P_CLR_OFFSET = 7;
        const int RSRC_MSK_P_CLR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x40;
        const int RSRC_MSK_P_ADR_WE_OFFSET = 6;
        const int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x3f;
        const int RSRC_MSK_P_ADR_OFFSET = 0;
        const int RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_DIAG
        const XDB::REG_ADDR_TYPE FPGA_DIAG = 0xf8;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B3 = 0xff000000L;
        const int FPGA_DIAG_B3_OFFSET = 24;
        const int FPGA_DIAG_B3_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B2 = 0xff0000;
        const int FPGA_DIAG_B2_OFFSET = 16;
        const int FPGA_DIAG_B2_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        const int FPGA_DIAG_B1_OFFSET = 8;
        const int FPGA_DIAG_B1_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        const int FPGA_DIAG_N1_OFFSET = 4;
        const int FPGA_DIAG_N1_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        const int FPGA_DIAG_N0_OFFSET = 0;
        const int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_REV
        const XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        const XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        const int FPGA_REV_MAJOR_OFFSET = 16;
        const XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        const int FPGA_REV_MINOR_OFFSET = 8;
        const XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        const int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page0
      // Begin Module CPI_SegIF_Serial
        // Definitions for CPI_SegIF_Serial::I2C_CSR
        const XDB::REG_ADDR_TYPE I2C_CSR = 0x70;
        const XDB::REG_MASK_TYPE I2C_CSR_BUSY = 0x80000000L;
        const int I2C_CSR_BUSY_OFFSET = 31;
        const int I2C_CSR_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_ACT_IDLE = 0x40000000;
        const int I2C_CSR_ACT_IDLE_OFFSET = 30;
        const int I2C_CSR_ACT_IDLE_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_SM = 0xf000000;
        const int I2C_CSR_SM_OFFSET = 24;
        const int I2C_CSR_SM_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_RD_PTR = 0xc00000;
        const int I2C_CSR_RD_PTR_OFFSET = 22;
        const int I2C_CSR_RD_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_COL_ERR = 0x200000;
        const int I2C_CSR_COL_ERR_OFFSET = 21;
        const int I2C_CSR_COL_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_NAK_ERR = 0x100000;
        const int I2C_CSR_NAK_ERR_OFFSET = 20;
        const int I2C_CSR_NAK_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_NSI_ERR = 0x80000;
        const int I2C_CSR_NSI_ERR_OFFSET = 19;
        const int I2C_CSR_NSI_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_RD_ERR = 0x40000;
        const int I2C_CSR_RD_ERR_OFFSET = 18;
        const int I2C_CSR_RD_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_WR_ERR = 0x10000;
        const int I2C_CSR_WR_ERR_OFFSET = 16;
        const int I2C_CSR_WR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY_WE = 0x400;
        const int I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        const int I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY = 0x300;
        const int I2C_CSR_SDA_DLY_OFFSET = 8;
        const int I2C_CSR_SDA_DLY_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_RST = 0x80;
        const int I2C_CSR_RST_OFFSET = 7;
        const int I2C_CSR_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_PORT_WE = 0x40;
        const int I2C_CSR_PORT_WE_OFFSET = 6;
        const int I2C_CSR_PORT_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_PORT = 0x30;
        const int I2C_CSR_PORT_OFFSET = 4;
        const int I2C_CSR_PORT_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_SPEED_WE = 0x4;
        const int I2C_CSR_SPEED_WE_OFFSET = 2;
        const int I2C_CSR_SPEED_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_SPEED = 0x3;
        const int I2C_CSR_SPEED_OFFSET = 0;
        const int I2C_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::I2C_WR
        const XDB::REG_ADDR_TYPE I2C_WR = 0x74;
        const XDB::REG_MASK_TYPE I2C_WR_RD_RST = 0x20000000;
        const int I2C_WR_RD_RST_OFFSET = 29;
        const int I2C_WR_RD_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_START = 0x10000000;
        const int I2C_WR_START_OFFSET = 28;
        const int I2C_WR_START_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_STOP = 0x8000000;
        const int I2C_WR_STOP_OFFSET = 27;
        const int I2C_WR_STOP_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_MODE = 0x4000000;
        const int I2C_WR_MODE_OFFSET = 26;
        const int I2C_WR_MODE_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_SHFT_CNT = 0x3000000;
        const int I2C_WR_SHFT_CNT_OFFSET = 24;
        const int I2C_WR_SHFT_CNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_BYTE2 = 0xff0000;
        const int I2C_WR_BYTE2_OFFSET = 16;
        const int I2C_WR_BYTE2_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_BYTE1 = 0xff00;
        const int I2C_WR_BYTE1_OFFSET = 8;
        const int I2C_WR_BYTE1_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_BYTE0 = 0xff;
        const int I2C_WR_BYTE0_OFFSET = 0;
        const int I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::I2C_RD
        const XDB::REG_ADDR_TYPE I2C_RD = 0x78;
        const XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffffL;
        const int I2C_RD_DAT_OFFSET = 0;
        const int I2C_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_CSR
        const XDB::REG_ADDR_TYPE SPI_CSR = 0x80;
        const XDB::REG_MASK_TYPE SPI_CSR_BUSY = 0x80000000L;
        const int SPI_CSR_BUSY_OFFSET = 31;
        const int SPI_CSR_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_SM = 0x7000000;
        const int SPI_CSR_SM_OFFSET = 24;
        const int SPI_CSR_SM_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_RD_PTR = 0xc00000;
        const int SPI_CSR_RD_PTR_OFFSET = 22;
        const int SPI_CSR_RD_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_RD_ERR = 0x20000;
        const int SPI_CSR_RD_ERR_OFFSET = 17;
        const int SPI_CSR_RD_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_WR_ERR = 0x10000;
        const int SPI_CSR_WR_ERR_OFFSET = 16;
        const int SPI_CSR_WR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_SFL_WE = 0x8000;
        const int SPI_CSR_SFL_WE_OFFSET = 15;
        const int SPI_CSR_SFL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_SFL_SEL = 0x4000;
        const int SPI_CSR_SFL_SEL_OFFSET = 14;
        const int SPI_CSR_SFL_SEL_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_MODE_WE = 0x800;
        const int SPI_CSR_MODE_WE_OFFSET = 11;
        const int SPI_CSR_MODE_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_MODE = 0x600;
        const int SPI_CSR_MODE_OFFSET = 9;
        const int SPI_CSR_MODE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_GLBL_WE = 0x100;
        const int SPI_CSR_GLBL_WE_OFFSET = 8;
        const int SPI_CSR_GLBL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_GLBL_OE = 0x80;
        const int SPI_CSR_GLBL_OE_OFFSET = 7;
        const int SPI_CSR_GLBL_OE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_PORT_WE = 0x40;
        const int SPI_CSR_PORT_WE_OFFSET = 6;
        const int SPI_CSR_PORT_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_PORT = 0x30;
        const int SPI_CSR_PORT_OFFSET = 4;
        const int SPI_CSR_PORT_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_SPEED_WE = 0x4;
        const int SPI_CSR_SPEED_WE_OFFSET = 2;
        const int SPI_CSR_SPEED_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_SPEED = 0x3;
        const int SPI_CSR_SPEED_OFFSET = 0;
        const int SPI_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_WR
        const XDB::REG_ADDR_TYPE SPI_WR = 0x84;
        const XDB::REG_MASK_TYPE SPI_WR_RD_RST = 0x8000000;
        const int SPI_WR_RD_RST_OFFSET = 27;
        const int SPI_WR_RD_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_WR_CS = 0x4000000;
        const int SPI_WR_CS_OFFSET = 26;
        const int SPI_WR_CS_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_WR_SHFT_CNT = 0x3000000;
        const int SPI_WR_SHFT_CNT_OFFSET = 24;
        const int SPI_WR_SHFT_CNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_WR_BYTE2 = 0xff0000;
        const int SPI_WR_BYTE2_OFFSET = 16;
        const int SPI_WR_BYTE2_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_WR_BYTE1 = 0xff00;
        const int SPI_WR_BYTE1_OFFSET = 8;
        const int SPI_WR_BYTE1_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_WR_BYTE0 = 0xff;
        const int SPI_WR_BYTE0_OFFSET = 0;
        const int SPI_WR_BYTE0_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_RD
        const XDB::REG_ADDR_TYPE SPI_RD = 0x8c;
        const XDB::REG_MASK_TYPE SPI_RD_DAT = 0xffffffffL;
        const int SPI_RD_DAT_OFFSET = 0;
        const int SPI_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_RD_DMA
        const XDB::REG_ADDR_TYPE SPI_RD_DMA = 0x88;
        const XDB::REG_MASK_TYPE SPI_RD_DMA_DAT = 0xffffffffL;
        const int SPI_RD_DMA_DAT_OFFSET = 0;
        // End Module CPI_SegIF_Serial
#ifdef INSTALL_REGTABLE
        XDB::RegisterTable &installRegTable(XDB::RegisterTable &tbl) {
            XDB::RegisterTable &myRegs = tbl.addLevel("CPIN");
            // Module CPI_SegIF_Serial
            myRegs.add(new XDB::RegisterInfo("I2C_CSR", I2C_CSR, 0, 0x3d07f7),
                       new XDB::RWBitControl(
                           "RC", I2C_CSR_COL_ERR, I2C_CSR_COL_ERR,
                           "RC", I2C_CSR_NAK_ERR, I2C_CSR_NAK_ERR,
                           "RC", I2C_CSR_NSI_ERR, I2C_CSR_NSI_ERR,
                           "RC", I2C_CSR_RD_ERR, I2C_CSR_RD_ERR,
                           "RC", I2C_CSR_WR_ERR, I2C_CSR_WR_ERR,
                           "WE", I2C_CSR_SDA_DLY_WE, I2C_CSR_SDA_DLY,
                           "W", I2C_CSR_RST, I2C_CSR_RST,
                           "WE", I2C_CSR_PORT_WE, I2C_CSR_PORT,
                           "WE", I2C_CSR_SPEED_WE, I2C_CSR_SPEED, 0));
            myRegs.add(new XDB::RegisterInfo("I2C_RD", I2C_RD, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("I2C_WR", I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR", SPI_CSR, 0, 0x3cff7),
                       new XDB::RWBitControl(
                           "RC", SPI_CSR_RD_ERR, SPI_CSR_RD_ERR,
                           "RC", SPI_CSR_WR_ERR, SPI_CSR_WR_ERR,
                           "WE", SPI_CSR_SFL_WE, 0x4000,
                           "WE", SPI_CSR_MODE_WE, SPI_CSR_MODE,
                           "WE", SPI_CSR_GLBL_WE, 0x80,
                           "WE", SPI_CSR_PORT_WE, SPI_CSR_PORT,
                           "WE", SPI_CSR_SPEED_WE, SPI_CSR_SPEED, 0));
            myRegs.add(new XDB::RegisterInfo("SPI_RD", SPI_RD, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_DMA", SPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR", SPI_WR, 0, 0xfffffff));
            // Module CPI_SegRemote_Page0
            myRegs.add(new XDB::RegisterInfo("EVRDBG", EVRDBG, 0, 0xff800000L),
                       new XDB::RWBitControl(
                           "W", EVRDBG_ALGN_EN, EVRDBG_ALGN_EN,
                           "WE", EVRDBG_FRC_WE, 0x3f800000, 0));
            myRegs.add(new XDB::RegisterInfo("EVRGEN", EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", EVRGEN_FLDBG, EVRGEN_FLDBG,
                           "WE", EVRGEN_DONE_WE, EVRGEN_DONE,
                           "WE", EVRGEN_EV_WE, 0xffff, 0));
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffffffffL),
                       new XDB::MemHydrant(8,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x3c00ff),
                       new XDB::RWBitControl(
                           "WE", RSRC_MSK_P_SBUS_LFSR_SPD_WE, 0x180000,
                           "RC", RSRC_MSK_P_SBUS_LFSR_ERR, RSRC_MSK_P_SBUS_LFSR_ERR,
                           "W", RSRC_MSK_P_CLR, RSRC_MSK_P_CLR,
                           "WE", RSRC_MSK_P_ADR_WE, RSRC_MSK_P_ADR, 0));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffffL));
            // Module CPI_SegIF_Page0
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL", DMA_CPUL, 0, 0xfffffffcL));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU", DMA_CPUU, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR", DMA_CSR, 0, 0x3e33ff),
                       new XDB::RWBitControl(
                           "RC", DMA_CSR_MRX_ERR, DMA_CSR_MRX_ERR,
                           "RC", DMA_CSR_RDR_ERR, DMA_CSR_RDR_ERR,
                           "RC", DMA_CSR_SPF_ERR, DMA_CSR_SPF_ERR,
                           "RC", DMA_CSR_CPL_ERR, DMA_CSR_CPL_ERR,
                           "RC", DMA_CSR_SEQ_ERR, DMA_CSR_SEQ_ERR,
                           "WE", DMA_CSR_EN_WE, DMA_CSR_EN,
                           "WE", DMA_CSR_SZ_WE, DMA_CSR_SZ, 0));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE", DSQ_BASE, 0, 0x7fffffe),
                       new XDB::RWBitControl(
                           "WE", DSQ_BASE_BNK_WE, DSQ_BASE_BNK,
                           "WE", DSQ_BASE_OFST_WE, DSQ_BASE_OFST, 0));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL", DSQ_CTL, 0, 0x1f3fffff),
                       new XDB::RWBitControl(
                           "W", DSQ_CTL_FL_MF, DSQ_CTL_FL_MF,
                           "WE", DSQ_CTL_DMAEN_WE, DSQ_CTL_DMAEN,
                           "WE", DSQ_CTL_EN_WE, DSQ_CTL_EN,
                           "WE", DSQ_CTL_OFST_WE, DSQ_CTL_OFST, 0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR", DSQ_MCTR, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM", DSQ_MEM, 0, 0xffffffffL),
                       new XDB::MemHydrant(32768,DSQ_MEM_P,DSQ_MEM_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P", DSQ_MEM_P, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO", DSQ_MFIFO, 0, 0xffffffffL),
                       new XDB::MemHydrant(256,DSQ_MFIFO_P,DSQ_MFIFO_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P", DSQ_MFIFO_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT", DSQ_STAT, 0, 0x7f0000e),
                       new XDB::RWBitControl(
                           "RC", DSQ_STAT_MF_UF, DSQ_STAT_MF_UF,
                           "RC", DSQ_STAT_P0RD_ER, DSQ_STAT_P0RD_ER,
                           "RC", DSQ_STAT_P0WR_ER, DSQ_STAT_P0WR_ER,
                           "RC", DSQ_STAT_LEF3, DSQ_STAT_LEF3,
                           "RC", DSQ_STAT_LEF2, DSQ_STAT_LEF2,
                           "RC", DSQ_STAT_LEF1, DSQ_STAT_LEF1,
                           "RC", DSQ_STAT_LEF0, DSQ_STAT_LEF0,
                           "RC", DSQ_STAT_SQ_ERR, DSQ_STAT_SQ_ERR,
                           "RC", DSQ_STAT_MF_OF, DSQ_STAT_MF_OF,
                           "RC", DSQ_STAT_MFC_OF, DSQ_STAT_MFC_OF, 0));
            myRegs.add(new XDB::RegisterInfo("EVDSQ", EVDSQ, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", EVDSQ_PTR_WE, EVDSQ_PTR,
                           "WE", EVDSQ_OPC_WE, 0xfff, 0));
            myRegs.add(new XDB::RegisterInfo("EVGEN", EVGEN, 0, 0xb1ffff),
                       new XDB::RWBitControl(
                           "WE", EVGEN_DONE_WE, EVGEN_DONE,
                           "WE", EVGEN_EV_WE, 0xffff, 0));
            myRegs.add(new XDB::RegisterInfo("EVMAP", EVMAP, 0, 0x1f1ff70f),
                       new XDB::RWBitControl(
                           "WE", EVMAP_PTR_WE, 0x18000000,
                           "WE", EVMAP_OPID_WE, 0x0,
                           "WE", EVMAP_EV_WE, EVMAP_EV, 0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR", JTAG_CSR, 0, 0x703f7),
                       new XDB::RWBitControl(
                           "RC", JTAG_CSR_RD1_ERR, JTAG_CSR_RD1_ERR,
                           "RC", JTAG_CSR_RD0_ERR, JTAG_CSR_RD0_ERR,
                           "RC", JTAG_CSR_WR_ERR, JTAG_CSR_WR_ERR,
                           "WE", JTAG_CSR_GLBL_WE, 0x180,
                           "WE", JTAG_CSR_PORT_WE, 0x30,
                           "WE", JTAG_CSR_SPEED_WE, JTAG_CSR_SPEED, 0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0", JTAG_RD0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1", JTAG_RD1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR", JTAG_WR, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL", SBUS_CTL, 0, 0x8000f4ffL),
                       new XDB::RWBitControl(
                           "W", SBUS_CTL_RST, SBUS_CTL_RST,
                           "WE", SBUS_CTL_ST_DSQ_WE, SBUS_CTL_ST_DSQ,
                           "WE", SBUS_CTL_ST_STP_WE, SBUS_CTL_ST_STP,
                           "WE", SBUS_CTL_EEVL_WE, SBUS_CTL_EEVL,
                           "WE", SBUS_CTL_TMO_WE, SBUS_CTL_TMO, 0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT", SBUS_STAT, 0, 0x4f),
                       new XDB::RWBitControl(
                           "RC", SBUS_STAT_RD_TO, SBUS_STAT_RD_TO,
                           "RC", SBUS_STAT_P0_TO, SBUS_STAT_P0_TO,
                           "RC", SBUS_STAT_SB_TO, SBUS_STAT_SB_TO,
                           "RC", SBUS_STAT_LFSR_ERR, SBUS_STAT_LFSR_ERR,
                           "RC", SBUS_STAT_SB_OFF, SBUS_STAT_SB_OFF, 0));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSR", SEG_LFSR, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSRU", SEG_LFSRU, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL", SEG_STATL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU", SEG_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR", STP_CSR, 0, 0x7dff),
                       new XDB::RWBitControl(
                           "RC", STP_CSR_RD_ERR, STP_CSR_RD_ERR,
                           "RC", STP_CSR_P0_ERR, STP_CSR_P0_ERR,
                           "RC", STP_CSR_SQ_ERR, STP_CSR_SQ_ERR,
                           "WE", STP_CSR_EN_WE, STP_CSR_EN,
                           "WE", STP_CSR_TSZ_WE, STP_CSR_TSZ, 0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR", STP_INSTR, 0, 0xffffffffL),
                       new XDB::MemHydrant(512,STP_INSTR_P,STP_INSTR_P_ADR));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P", STP_INSTR_P, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xffffffffL));
            return tbl;
        }
#endif // INSTALL_REGTABLE
      } // End CPIN
      namespace HBDIG { 
     // Begin Module CPI_SegIF_HBDIG_Pg0
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::EVRGEN
        const XDB::REG_ADDR_TYPE EVRGEN = 0xe0;
        const XDB::REG_MASK_TYPE EVRGEN_FLDBG = 0x1000000;
        const int EVRGEN_FLDBG_OFFSET = 24;
        const XDB::REG_MASK_TYPE EVRGEN_DONE_WE = 0x800000;
        const int EVRGEN_DONE_WE_OFFSET = 23;
        const int EVRGEN_DONE_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_DONE = 0x300000;
        const int EVRGEN_DONE_OFFSET = 20;
        const int EVRGEN_DONE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_EV_WE = 0x10000;
        const int EVRGEN_EV_WE_OFFSET = 16;
        const int EVRGEN_EV_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_LEV = 0xff00;
        const int EVRGEN_LEV_OFFSET = 8;
        const int EVRGEN_LEV_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_EV = 0xff;
        const int EVRGEN_EV_OFFSET = 0;
        const int EVRGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::EVRDBG
        const XDB::REG_ADDR_TYPE EVRDBG = 0xe4;
        const XDB::REG_MASK_TYPE EVRDBG_ALGN_EN = 0x80000000L;
        const int EVRDBG_ALGN_EN_OFFSET = 31;
        const int EVRDBG_ALGN_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_FRC_WE = 0x40000000;
        const int EVRDBG_FRC_WE_OFFSET = 30;
        const XDB::REG_MASK_TYPE EVRDBG_FRC = 0x20000000;
        const int EVRDBG_FRC_OFFSET = 29;
        const int EVRDBG_FRC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_XDAT = 0x1f800000;
        const int EVRDBG_XDAT_OFFSET = 23;
        const XDB::REG_MASK_TYPE EVRDBG_FAIL = 0x300000;
        const int EVRDBG_FAIL_OFFSET = 20;
        const int EVRDBG_FAIL_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_OPC = 0xf0000;
        const int EVRDBG_OPC_OFFSET = 16;
        const int EVRDBG_OPC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_OPR = 0xff00;
        const int EVRDBG_OPR_OFFSET = 8;
        const int EVRDBG_OPR_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_EV = 0xff;
        const int EVRDBG_EV_OFFSET = 0;
        const int EVRDBG_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::SBUS_LFSR
        const XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        const XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffffL;
        const int SBUS_LFSR_SEED_OFFSET = 0;
        const int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::SBUS_LFSRU
        const XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        const XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffffL;
        const int SBUS_LFSRU_SEED_OFFSET = 0;
        const int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::RSRC_MSK
        const XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        const XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffffL;
        const int RSRC_MSK_DATA_OFFSET = 0;
        const int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::RSRC_MSK_P
        const XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        const int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        const int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0x3ff00;
        const int RSRC_MSK_P_MAXR_OFFSET = 8;
        const int RSRC_MSK_P_MAXR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x80;
        const int RSRC_MSK_P_CLR_OFFSET = 7;
        const int RSRC_MSK_P_CLR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x40;
        const int RSRC_MSK_P_ADR_WE_OFFSET = 6;
        const int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x3f;
        const int RSRC_MSK_P_ADR_OFFSET = 0;
        const int RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::FPGA_DIAG
        const XDB::REG_ADDR_TYPE FPGA_DIAG = 0xf8;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B3 = 0xff000000L;
        const int FPGA_DIAG_B3_OFFSET = 24;
        const int FPGA_DIAG_B3_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B2 = 0xff0000;
        const int FPGA_DIAG_B2_OFFSET = 16;
        const int FPGA_DIAG_B2_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        const int FPGA_DIAG_B1_OFFSET = 8;
        const int FPGA_DIAG_B1_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        const int FPGA_DIAG_N1_OFFSET = 4;
        const int FPGA_DIAG_N1_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        const int FPGA_DIAG_N0_OFFSET = 0;
        const int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::FPGA_REV
        const XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        const XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        const int FPGA_REV_MAJOR_OFFSET = 16;
        const XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        const int FPGA_REV_MINOR_OFFSET = 8;
        const XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        const int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegIF_HBDIG_Pg0
      // Begin Module GLB
        // Definitions for GLB_GLB::STAT
        const XDB::REG_ADDR_TYPE STAT = 0x100;
        const XDB::REG_MASK_TYPE STAT_LOCK_LS_ERR = 0x800000;
        const int STAT_LOCK_LS_ERR_OFFSET = 23;
        const XDB::REG_MASK_TYPE STAT_LOCK_HS_ERR = 0x400000;
        const int STAT_LOCK_HS_ERR_OFFSET = 22;
        const XDB::REG_MASK_TYPE STAT_OVR1 = 0x200000;
        const int STAT_OVR1_OFFSET = 21;
        const XDB::REG_MASK_TYPE STAT_OVR0 = 0x100000;
        const int STAT_OVR0_OFFSET = 20;
        const XDB::REG_MASK_TYPE STAT_MEM_OU = 0x80000;
        const int STAT_MEM_OU_OFFSET = 19;
        const XDB::REG_MASK_TYPE STAT_BIST_ER = 0x40000;
        const int STAT_BIST_ER_OFFSET = 18;
        const XDB::REG_MASK_TYPE STAT_CPU_ERR = 0x20000;
        const int STAT_CPU_ERR_OFFSET = 17;
        const XDB::REG_MASK_TYPE STAT_LOCK_ERR = 0x10000;
        const int STAT_LOCK_ERR_OFFSET = 16;
        const XDB::REG_MASK_TYPE STAT_CPUEMPTY_N = 0x800;
        const int STAT_CPUEMPTY_N_OFFSET = 11;
        const XDB::REG_MASK_TYPE STAT_UTPEMPTY_N = 0x400;
        const int STAT_UTPEMPTY_N_OFFSET = 10;
        const XDB::REG_MASK_TYPE STAT_STRT1 = 0x200;
        const int STAT_STRT1_OFFSET = 9;
        const XDB::REG_MASK_TYPE STAT_STRT0 = 0x100;
        const int STAT_STRT0_OFFSET = 8;
        const XDB::REG_MASK_TYPE STAT_DSP1_CUR = 0xc0;
        const int STAT_DSP1_CUR_OFFSET = 6;
        const XDB::REG_MASK_TYPE STAT_DSP0_CUR = 0x30;
        const int STAT_DSP0_CUR_OFFSET = 4;
        const XDB::REG_MASK_TYPE STAT_DDR_BUSY = 0x8;
        const int STAT_DDR_BUSY_OFFSET = 3;
        const XDB::REG_MASK_TYPE STAT_BIST_BUSY = 0x4;
        const int STAT_BIST_BUSY_OFFSET = 2;
        const XDB::REG_MASK_TYPE STAT_REL_BUSY = 0x2;
        const int STAT_REL_BUSY_OFFSET = 1;
        const int STAT_REL_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE STAT_DDS_BUSY = 0x1;
        const int STAT_DDS_BUSY_OFFSET = 0;
        const int STAT_DDS_BUSY_RESET = 0x0;
        // Definitions for GLB_GLB::RST
        const XDB::REG_ADDR_TYPE RST = 0x104;
        const XDB::REG_MASK_TYPE RST_DSP_CLK_ENA_WE = 0x8;
        const int RST_DSP_CLK_ENA_WE_OFFSET = 3;
        const int RST_DSP_CLK_ENA_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE RST_DSP_CLK_ENA = 0x4;
        const int RST_DSP_CLK_ENA_OFFSET = 2;
        const int RST_DSP_CLK_ENA_RESET = 0x0;
        const XDB::REG_MASK_TYPE RST_MEM = 0x2;
        const int RST_MEM_OFFSET = 1;
        const int RST_MEM_RESET = 0x0;
        // Definitions for GLB_GLB::SLV
        const XDB::REG_ADDR_TYPE SLV = 0x108;
        const XDB::REG_MASK_TYPE SLV_FPGASLV_WE = 0x20;
        const int SLV_FPGASLV_WE_OFFSET = 5;
        const int SLV_FPGASLV_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLV_FPGASLV = 0x10;
        const int SLV_FPGASLV_OFFSET = 4;
        const int SLV_FPGASLV_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLV_CH1TRG_WE = 0x2;
        const int SLV_CH1TRG_WE_OFFSET = 1;
        const int SLV_CH1TRG_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLV_CH1TRG = 0x1;
        const int SLV_CH1TRG_OFFSET = 0;
        const int SLV_CH1TRG_RESET = 0x0;
      // End Module GLB
      // Begin Module DDS
        // Definitions for DDS_DDS::DDSCSR
        const XDB::REG_ADDR_TYPE DDSCSR = 0x200;
        const XDB::REG_MASK_TYPE DDSCSR_BSYM = 0x8;
        const int DDSCSR_BSYM_OFFSET = 3;
        const int DDSCSR_BSYM_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDSCSR_RST = 0x4;
        const int DDSCSR_RST_OFFSET = 2;
        const int DDSCSR_RST_RESET = 0x0;
        // Definitions for DDS_DDS::DDSINST
        const XDB::REG_ADDR_TYPE DDSINST = 0x204;
        const XDB::REG_MASK_TYPE DDSINST_INST_WE = 0x100;
        const int DDSINST_INST_WE_OFFSET = 8;
        const int DDSINST_INST_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDSINST_RW = 0x80;
        const int DDSINST_RW_OFFSET = 7;
        const int DDSINST_RW_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDSINST_INST = 0x7f;
        const int DDSINST_INST_OFFSET = 0;
        const int DDSINST_INST_RESET = 0x0;
        // Definitions for DDS_DDS::DDSDAT0
        const XDB::REG_ADDR_TYPE DDSDAT0 = 0x208;
        const XDB::REG_MASK_TYPE DDSDAT0_DAT = 0xffffffffL;
        const int DDSDAT0_DAT_OFFSET = 0;
        const int DDSDAT0_DAT_RESET = 0x0;
        // Definitions for DDS_DDS::DDSDAT1
        const XDB::REG_ADDR_TYPE DDSDAT1 = 0x20c;
        const XDB::REG_MASK_TYPE DDSDAT1_DAT = 0xffffffffL;
        const int DDSDAT1_DAT_OFFSET = 0;
        const int DDSDAT1_DAT_RESET = 0x0;
        // Definitions for DDS_DDS::DDSSW
        const XDB::REG_ADDR_TYPE DDSSW = 0x210;
        const XDB::REG_MASK_TYPE DDSSW_SW_WE = 0x400;
        const int DDSSW_SW_WE_OFFSET = 10;
        const XDB::REG_MASK_TYPE DDSSW_SW = 0x3ff;
        const int DDSSW_SW_OFFSET = 0;
        const int DDSSW_SW_RESET = 0x100;
        // Definitions for DDS_DDS::DDS_DEL
        const XDB::REG_ADDR_TYPE DDS_DEL = 0x214;
        const XDB::REG_MASK_TYPE DDS_DEL_DEL_WE = 0x8000;
        const int DDS_DEL_DEL_WE_OFFSET = 15;
        const XDB::REG_MASK_TYPE DDS_DEL_DEL = 0x7fff;
        const int DDS_DEL_DEL_OFFSET = 0;
        const int DDS_DEL_DEL_RESET = 0x0;
      // End Module DDS
      // Begin Module REL
        // Definitions for REL_REL::REL_CSR
        const XDB::REG_ADDR_TYPE REL_CSR = 0x300;
        XDB__REG_STRING_TYPE  REL_CSR_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE REL_CSR_BSY_CHN = 0x2;
        const int REL_CSR_BSY_CHN_OFFSET = 1;
        const int REL_CSR_BSY_CHN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CSR_BSY_GBL = 0x1;
        const int REL_CSR_BSY_GBL_OFFSET = 0;
        const int REL_CSR_BSY_GBL_RESET = 0x0;
        // Definitions for REL_REL::REL_CHN
        const XDB::REG_ADDR_TYPE REL_CHN = 0x304;
        XDB__REG_STRING_TYPE  REL_CHN_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE REL_CHN_ADC_CPL_SEL_WE = 0x2000000;
        const int REL_CHN_ADC_CPL_SEL_WE_OFFSET = 25;
        const int REL_CHN_ADC_CPL_SEL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_TP = 0x1000000;
        const int REL_CHN_ADC_400_TP_OFFSET = 24;
        const int REL_CHN_ADC_400_TP_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_SE = 0x800000;
        const int REL_CHN_ADC_400_SE_OFFSET = 23;
        const int REL_CHN_ADC_400_SE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_DC_CPL = 0x400000;
        const int REL_CHN_ADC_400_DC_CPL_OFFSET = 22;
        const int REL_CHN_ADC_400_DC_CPL_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_TP = 0x200000;
        const int REL_CHN_ADC_250_TP_OFFSET = 21;
        const int REL_CHN_ADC_250_TP_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_SE = 0x100000;
        const int REL_CHN_ADC_250_SE_OFFSET = 20;
        const int REL_CHN_ADC_250_SE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_DC_CPL = 0x80000;
        const int REL_CHN_ADC_250_DC_CPL_OFFSET = 19;
        const int REL_CHN_ADC_250_DC_CPL_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_SEL_WE = 0x40000;
        const int REL_CHN_ADC_SEL_WE_OFFSET = 18;
        const int REL_CHN_ADC_SEL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_XFRM_OUTN = 0x20000;
        const int REL_CHN_ADC_400_XFRM_OUTN_OFFSET = 17;
        const int REL_CHN_ADC_400_XFRM_OUTN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_XFRM_OUTP = 0x10000;
        const int REL_CHN_ADC_400_XFRM_OUTP_OFFSET = 16;
        const int REL_CHN_ADC_400_XFRM_OUTP_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_XFRM_IN = 0x8000;
        const int REL_CHN_ADC_400_XFRM_IN_OFFSET = 15;
        const int REL_CHN_ADC_400_XFRM_IN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_XFRM_OUTN = 0x4000;
        const int REL_CHN_ADC_250_XFRM_OUTN_OFFSET = 14;
        const int REL_CHN_ADC_250_XFRM_OUTN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_XFRM_OUTP = 0x2000;
        const int REL_CHN_ADC_250_XFRM_OUTP_OFFSET = 13;
        const int REL_CHN_ADC_250_XFRM_OUTP_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_XFRM_IN = 0x1000;
        const int REL_CHN_ADC_250_XFRM_IN_OFFSET = 12;
        const int REL_CHN_ADC_250_XFRM_IN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_NF_FLTR_WE = 0x800;
        const int REL_CHN_NF_FLTR_WE_OFFSET = 11;
        const int REL_CHN_NF_FLTR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_NF_FLTR_OUT = 0x400;
        const int REL_CHN_NF_FLTR_OUT_OFFSET = 10;
        const int REL_CHN_NF_FLTR_OUT_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_NF_FLTR_IN = 0x200;
        const int REL_CHN_NF_FLTR_IN_OFFSET = 9;
        const int REL_CHN_NF_FLTR_IN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_NF_FLTR_BYP = 0x100;
        const int REL_CHN_NF_FLTR_BYP_OFFSET = 8;
        const int REL_CHN_NF_FLTR_BYP_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFCD_WE = 0x80;
        const int REL_CHN_COAX_IFCD_WE_OFFSET = 7;
        const int REL_CHN_COAX_IFCD_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_CD_COM = 0x40;
        const int REL_CHN_COAX_CD_COM_OFFSET = 6;
        const int REL_CHN_COAX_CD_COM_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFD = 0x20;
        const int REL_CHN_COAX_IFD_OFFSET = 5;
        const int REL_CHN_COAX_IFD_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFC = 0x10;
        const int REL_CHN_COAX_IFC_OFFSET = 4;
        const int REL_CHN_COAX_IFC_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFAB_WE = 0x8;
        const int REL_CHN_COAX_IFAB_WE_OFFSET = 3;
        const int REL_CHN_COAX_IFAB_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFAB_COM = 0x4;
        const int REL_CHN_COAX_IFAB_COM_OFFSET = 2;
        const int REL_CHN_COAX_IFAB_COM_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFB = 0x2;
        const int REL_CHN_COAX_IFB_OFFSET = 1;
        const int REL_CHN_COAX_IFB_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFA = 0x1;
        const int REL_CHN_COAX_IFA_OFFSET = 0;
        const int REL_CHN_COAX_IFA_RESET = 0x0;
        // Definitions for REL_REL::REL_GBL
        const XDB::REG_ADDR_TYPE REL_GBL = 0x308;
        const XDB::REG_MASK_TYPE REL_GBL_COAX_CALAB_WE = 0x8;
        const int REL_GBL_COAX_CALAB_WE_OFFSET = 3;
        const int REL_GBL_COAX_CALAB_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_GBL_COAX_CAL_COM = 0x4;
        const int REL_GBL_COAX_CAL_COM_OFFSET = 2;
        const int REL_GBL_COAX_CAL_COM_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_GBL_COAX_CALB = 0x2;
        const int REL_GBL_COAX_CALB_OFFSET = 1;
        const int REL_GBL_COAX_CALB_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_GBL_COAX_CALA = 0x1;
        const int REL_GBL_COAX_CALA_OFFSET = 0;
        const int REL_GBL_COAX_CALA_RESET = 0x0;
        // Definitions for REL_REL::REL_DLY
        const XDB::REG_ADDR_TYPE REL_DLY = 0x30c;
        const XDB::REG_MASK_TYPE REL_DLY_REL_DEL = 0xfff;
        const int REL_DLY_REL_DEL_OFFSET = 0;
        const int REL_DLY_REL_DEL_RESET = 0x32;
      // End Module REL
      // Begin Module MEM
        // Definitions for MEM_MEM::MEM_CSR
        const XDB::REG_ADDR_TYPE MEM_CSR = 0x400;
        XDB__REG_STRING_TYPE  MEM_CSR_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE MEM_CSR_RSTCPU = 0x80000000L;
        const int MEM_CSR_RSTCPU_OFFSET = 31;
        const XDB::REG_MASK_TYPE MEM_CSR_RSTUTP = 0x40000000;
        const int MEM_CSR_RSTUTP_OFFSET = 30;
        const XDB::REG_MASK_TYPE MEM_CSR_BIST_ER = 0x20000000;
        const int MEM_CSR_BIST_ER_OFFSET = 29;
        const XDB::REG_MASK_TYPE MEM_CSR_CPU_ERR = 0x10000000;
        const int MEM_CSR_CPU_ERR_OFFSET = 28;
        const XDB::REG_MASK_TYPE MEM_CSR_CCEMP_N = 0x400000;
        const int MEM_CSR_CCEMP_N_OFFSET = 22;
        const int MEM_CSR_CCEMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CCUND = 0x200000;
        const int MEM_CSR_CCUND_OFFSET = 21;
        const int MEM_CSR_CCUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CCOVF = 0x100000;
        const int MEM_CSR_CCOVF_OFFSET = 20;
        const int MEM_CSR_CCOVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CREMP_N = 0x40000;
        const int MEM_CSR_CREMP_N_OFFSET = 18;
        const int MEM_CSR_CREMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CRUND = 0x20000;
        const int MEM_CSR_CRUND_OFFSET = 17;
        const int MEM_CSR_CRUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CROVF = 0x10000;
        const int MEM_CSR_CROVF_OFFSET = 16;
        const int MEM_CSR_CROVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CFEMP_N = 0x4000;
        const int MEM_CSR_CFEMP_N_OFFSET = 14;
        const int MEM_CSR_CFEMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CFUND = 0x2000;
        const int MEM_CSR_CFUND_OFFSET = 13;
        const int MEM_CSR_CFUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CFOVF = 0x1000;
        const int MEM_CSR_CFOVF_OFFSET = 12;
        const int MEM_CSR_CFOVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_WFEMP_N = 0x400;
        const int MEM_CSR_WFEMP_N_OFFSET = 10;
        const int MEM_CSR_WFEMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_WFUND = 0x200;
        const int MEM_CSR_WFUND_OFFSET = 9;
        const int MEM_CSR_WFUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_WFOVF = 0x100;
        const int MEM_CSR_WFOVF_OFFSET = 8;
        const int MEM_CSR_WFOVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_RFEMP_N = 0x40;
        const int MEM_CSR_RFEMP_N_OFFSET = 6;
        const int MEM_CSR_RFEMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_RFUND = 0x20;
        const int MEM_CSR_RFUND_OFFSET = 5;
        const int MEM_CSR_RFUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_RFOVF = 0x10;
        const int MEM_CSR_RFOVF_OFFSET = 4;
        const int MEM_CSR_RFOVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_AFEMP_N = 0x4;
        const int MEM_CSR_AFEMP_N_OFFSET = 2;
        const int MEM_CSR_AFEMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_AFUND = 0x2;
        const int MEM_CSR_AFUND_OFFSET = 1;
        const int MEM_CSR_AFUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_AFOVF = 0x1;
        const int MEM_CSR_AFOVF_OFFSET = 0;
        const int MEM_CSR_AFOVF_RESET = 0x0;
        // Definitions for MEM_MEM::MEMDAT_P
        const XDB::REG_ADDR_TYPE MEMDAT_P = 0x404;
        const XDB::REG_MASK_TYPE MEMDAT_P_ADR = 0x7ffffff;
        const int MEMDAT_P_ADR_OFFSET = 0;
        const int MEMDAT_P_ADR_RESET = 0x0;
        // Definitions for MEM_MEM::MEMDAT
        const XDB::REG_ADDR_TYPE MEMDAT = 0x408;
        const XDB::REG_MASK_TYPE MEMDAT_DAT = 0xffffffffL;
        const int MEMDAT_DAT_OFFSET = 0;
        // Definitions for MEM_MEM::MEM_DBG
        const XDB::REG_ADDR_TYPE MEM_DBG = 0x410;
        const XDB::REG_MASK_TYPE MEM_DBG_ARB_SM = 0xf00;
        const int MEM_DBG_ARB_SM_OFFSET = 8;
        const XDB::REG_MASK_TYPE MEM_DBG_UTP_SM = 0xf;
        const int MEM_DBG_UTP_SM_OFFSET = 0;
        // Definitions for MEM_MEM::DDR_BIST_CSR
        const XDB::REG_ADDR_TYPE DDR_BIST_CSR = 0x414;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR_WE = 0x200;
        const int DDR_BIST_CSR_EDAT_PTR_WE_OFFSET = 9;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR = 0x1e0;
        const int DDR_BIST_CSR_EDAT_PTR_OFFSET = 5;
        const int DDR_BIST_CSR_EDAT_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_ERR = 0x10;
        const int DDR_BIST_CSR_ERR_OFFSET = 4;
        const int DDR_BIST_CSR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL_WE = 0x8;
        const int DDR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        const int DDR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL = 0x6;
        const int DDR_BIST_CSR_DAT_SEL_OFFSET = 1;
        const int DDR_BIST_CSR_DAT_SEL_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_START = 0x1;
        const int DDR_BIST_CSR_START_OFFSET = 0;
        const int DDR_BIST_CSR_START_RESET = 0x1;
        // Definitions for MEM_MEM::DDR_BIST_DPTH
        const XDB::REG_ADDR_TYPE DDR_BIST_DPTH = 0x418;
        const XDB::REG_MASK_TYPE DDR_BIST_DPTH_DEPTH = 0x3fffffff;
        const int DDR_BIST_DPTH_DEPTH_OFFSET = 0;
        const int DDR_BIST_DPTH_DEPTH_RESET = 0x3ffffff0;
        // Definitions for MEM_MEM::DDR_BIST_EADR
        const XDB::REG_ADDR_TYPE DDR_BIST_EADR = 0x41c;
        const XDB::REG_MASK_TYPE DDR_BIST_EADR_ADDR = 0x3fffffff;
        const int DDR_BIST_EADR_ADDR_OFFSET = 0;
        const int DDR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for MEM_MEM::DDR_BIST_EDAT
        const XDB::REG_ADDR_TYPE DDR_BIST_EDAT = 0x420;
        const XDB::REG_MASK_TYPE DDR_BIST_EDAT_BITS = 0xffffffffL;
        const int DDR_BIST_EDAT_BITS_OFFSET = 0;
        const int DDR_BIST_EDAT_BITS_RESET = 0x0;
      // End Module MEM
      // Begin Module DSP
        // Definitions for DSP_DSP::DSP_CSR
        const XDB::REG_ADDR_TYPE DSP_CSR = 0x500;
        XDB__REG_STRING_TYPE  DSP_CSR_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE DSP_CSR_CUR = 0x30;
        const int DSP_CSR_CUR_OFFSET = 4;
        const int DSP_CSR_CUR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSP_CSR_STRT = 0x2;
        const int DSP_CSR_STRT_OFFSET = 1;
        const int DSP_CSR_STRT_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSP_CSR_OVR = 0x1;
        const int DSP_CSR_OVR_OFFSET = 0;
        const int DSP_CSR_OVR_RESET = 0x0;
        // Definitions for DSP_DSP::DSP_DBG
        const XDB::REG_ADDR_TYPE DSP_DBG = 0x504;
        XDB__REG_STRING_TYPE  DSP_DBG_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE DSP_DBG_ADC_SM = 0xf0000;
        const int DSP_DBG_ADC_SM_OFFSET = 16;
        const XDB::REG_MASK_TYPE DSP_DBG_CUR_TRG = 0xffff;
        const int DSP_DBG_CUR_TRG_OFFSET = 0;
        // Definitions for DSP_DSP::SYNC
        const XDB::REG_ADDR_TYPE SYNC = 0x508;
        XDB__REG_STRING_TYPE  SYNC_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE SYNC_STOP_WE = 0x20;
        const int SYNC_STOP_WE_OFFSET = 5;
        const XDB::REG_MASK_TYPE SYNC_STOP = 0x10;
        const int SYNC_STOP_OFFSET = 4;
        const int SYNC_STOP_RESET = 0x0;
        const XDB::REG_MASK_TYPE SYNC_START_WE = 0x8;
        const int SYNC_START_WE_OFFSET = 3;
        const XDB::REG_MASK_TYPE SYNC_START = 0x4;
        const int SYNC_START_OFFSET = 2;
        const int SYNC_START_RESET = 0x0;
        const XDB::REG_MASK_TYPE SYNC_ARM_WE = 0x2;
        const int SYNC_ARM_WE_OFFSET = 1;
        const XDB::REG_MASK_TYPE SYNC_ARM = 0x1;
        const int SYNC_ARM_OFFSET = 0;
        const int SYNC_ARM_RESET = 0x0;
        // Definitions for DSP_DSP::CPU
        const XDB::REG_ADDR_TYPE CPU = 0x50c;
        XDB__REG_STRING_TYPE  CPU_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE CPU_TRG_WE = 0x4;
        const int CPU_TRG_WE_OFFSET = 2;
        const XDB::REG_MASK_TYPE CPU_TRG = 0x3;
        const int CPU_TRG_OFFSET = 0;
        const int CPU_TRG_RESET = 0x0;
        // Definitions for DSP_DSP::SMP_LEN
        const XDB::REG_ADDR_TYPE SMP_LEN = 0x510;
        XDB__REG_STRING_TYPE  SMP_LEN_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE SMP_LEN_LEN = 0xfffffff;
        const int SMP_LEN_LEN_OFFSET = 0;
        const int SMP_LEN_LEN_RESET = 0x800;
        // Definitions for DSP_DSP::SMP_ADR
        const XDB::REG_ADDR_TYPE SMP_ADR = 0x514;
        XDB__REG_STRING_TYPE  SMP_ADR_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE SMP_ADR_ADR = 0x7ffffff;
        const int SMP_ADR_ADR_OFFSET = 0;
        const int SMP_ADR_ADR_RESET = 0x0;
        // Definitions for DSP_DSP::LOOP_CNT
        const XDB::REG_ADDR_TYPE LOOP_CNT = 0x518;
        XDB__REG_STRING_TYPE  LOOP_CNT_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE LOOP_CNT_CNT = 0xffff;
        const int LOOP_CNT_CNT_OFFSET = 0;
        const int LOOP_CNT_CNT_RESET = 0x1;
        // Definitions for DSP_DSP::NUM_AVG
        const XDB::REG_ADDR_TYPE NUM_AVG = 0x51c;
        XDB__REG_STRING_TYPE  NUM_AVG_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE NUM_AVG_DAT = 0x3ff;
        const int NUM_AVG_DAT_OFFSET = 0;
        const int NUM_AVG_DAT_RESET = 0x0;
        // Definitions for DSP_DSP::TUNE_L
        const XDB::REG_ADDR_TYPE TUNE_L = 0x520;
        XDB__REG_STRING_TYPE  TUNE_L_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE TUNE_L_DATL = 0xffffffffL;
        const int TUNE_L_DATL_OFFSET = 0;
        const int TUNE_L_DATL_RESET = 0x0;
        // Definitions for DSP_DSP::TUNE_H
        const XDB::REG_ADDR_TYPE TUNE_H = 0x524;
        XDB__REG_STRING_TYPE  TUNE_H_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE TUNE_H_DATH = 0xffff;
        const int TUNE_H_DATH_OFFSET = 0;
        const int TUNE_H_DATH_RESET = 0x0;
        // Definitions for DSP_DSP::UTP_TRIG
        const XDB::REG_ADDR_TYPE UTP_TRIG = 0x528;
        XDB__REG_STRING_TYPE  UTP_TRIG_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE UTP_TRIG_ENA_WE = 0x80000000L;
        const int UTP_TRIG_ENA_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE UTP_TRIG_ENA = 0x40000000;
        const int UTP_TRIG_ENA_OFFSET = 30;
        const int UTP_TRIG_ENA_RESET = 0x0;
        const XDB::REG_MASK_TYPE UTP_TRIG_CNT_WE = 0x10000000;
        const int UTP_TRIG_CNT_WE_OFFSET = 28;
        const XDB::REG_MASK_TYPE UTP_TRIG_CNT = 0xfffffff;
        const int UTP_TRIG_CNT_OFFSET = 0;
        const int UTP_TRIG_CNT_RESET = 0x0;
        // Definitions for DSP_DSP::TRG_DEL
        const XDB::REG_ADDR_TYPE TRG_DEL = 0x548;
        XDB__REG_STRING_TYPE  TRG_DEL_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE TRG_DEL_NEG_WE = 0x80000000L;
        const int TRG_DEL_NEG_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE TRG_DEL_NEG = 0x7fe00000;
        const int TRG_DEL_NEG_OFFSET = 21;
        const int TRG_DEL_NEG_RESET = 0x0;
        const XDB::REG_MASK_TYPE TRG_DEL_POS_WE = 0x100000;
        const int TRG_DEL_POS_WE_OFFSET = 20;
        const XDB::REG_MASK_TYPE TRG_DEL_POS = 0xfffff;
        const int TRG_DEL_POS_OFFSET = 0;
        const int TRG_DEL_POS_RESET = 0x0;
        // Definitions for DSP_DSP::GLBLMODE
        const XDB::REG_ADDR_TYPE GLBLMODE = 0x52c;
        const XDB::REG_MASK_TYPE GLBLMODE_PRND_UTP_OFF_WE = 0x80000000L;
        const int GLBLMODE_PRND_UTP_OFF_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE GLBLMODE_PRND_UTP_OFF = 0x40000000;
        const int GLBLMODE_PRND_UTP_OFF_OFFSET = 30;
        const int GLBLMODE_PRND_UTP_OFF_RESET = 0x0;
        const XDB::REG_MASK_TYPE GLBLMODE_PRND_DEYE_OFF_WE = 0x20000000;
        const int GLBLMODE_PRND_DEYE_OFF_WE_OFFSET = 29;
        const XDB::REG_MASK_TYPE GLBLMODE_PRND_DEYE_OFF = 0x10000000;
        const int GLBLMODE_PRND_DEYE_OFF_OFFSET = 28;
        const int GLBLMODE_PRND_DEYE_OFF_RESET = 0x0;
        const XDB::REG_MASK_TYPE GLBLMODE_ADCLS_PWD_WE = 0x40000;
        const int GLBLMODE_ADCLS_PWD_WE_OFFSET = 18;
        const XDB::REG_MASK_TYPE GLBLMODE_ADCLS_PWD = 0x30000;
        const int GLBLMODE_ADCLS_PWD_OFFSET = 16;
        const int GLBLMODE_ADCLS_PWD_RESET = 0x3;
        const XDB::REG_MASK_TYPE GLBLMODE_ADC400_WE = 0x2000;
        const int GLBLMODE_ADC400_WE_OFFSET = 13;
        const XDB::REG_MASK_TYPE GLBLMODE_ADC400 = 0x1000;
        const int GLBLMODE_ADC400_OFFSET = 12;
        const int GLBLMODE_ADC400_RESET = 0x0;
        const XDB::REG_MASK_TYPE GLBLMODE_DEC_WE = 0x100;
        const int GLBLMODE_DEC_WE_OFFSET = 8;
        const XDB::REG_MASK_TYPE GLBLMODE_DEC = 0xf0;
        const int GLBLMODE_DEC_OFFSET = 4;
        const int GLBLMODE_DEC_RESET = 0x0;
        const XDB::REG_MASK_TYPE GLBLMODE_CPLX_WE = 0x2;
        const int GLBLMODE_CPLX_WE_OFFSET = 1;
        const XDB::REG_MASK_TYPE GLBLMODE_CPLX = 0x1;
        const int GLBLMODE_CPLX_OFFSET = 0;
        const int GLBLMODE_CPLX_RESET = 0x0;
        // Definitions for DSP_DSP::ADCSPI_CSR
        const XDB::REG_ADDR_TYPE ADCSPI_CSR = 0x530;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_BUSY = 0x80000000L;
        const int ADCSPI_CSR_BUSY_OFFSET = 31;
        const int ADCSPI_CSR_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_SM = 0x7000000;
        const int ADCSPI_CSR_SM_OFFSET = 24;
        const int ADCSPI_CSR_SM_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_RD_PTR = 0xc00000;
        const int ADCSPI_CSR_RD_PTR_OFFSET = 22;
        const int ADCSPI_CSR_RD_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_RD_ERR = 0x20000;
        const int ADCSPI_CSR_RD_ERR_OFFSET = 17;
        const int ADCSPI_CSR_RD_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_WR_ERR = 0x10000;
        const int ADCSPI_CSR_WR_ERR_OFFSET = 16;
        const int ADCSPI_CSR_WR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_MODE = 0x600;
        const int ADCSPI_CSR_MODE_OFFSET = 9;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_GLBL_WE = 0x100;
        const int ADCSPI_CSR_GLBL_WE_OFFSET = 8;
        const int ADCSPI_CSR_GLBL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_GLBL_OE = 0x80;
        const int ADCSPI_CSR_GLBL_OE_OFFSET = 7;
        const int ADCSPI_CSR_GLBL_OE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_PORT_WE = 0x40;
        const int ADCSPI_CSR_PORT_WE_OFFSET = 6;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_PORT = 0x10;
        const int ADCSPI_CSR_PORT_OFFSET = 4;
        const int ADCSPI_CSR_PORT_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_SPEED = 0x3;
        const int ADCSPI_CSR_SPEED_OFFSET = 0;
        // Definitions for DSP_DSP::ADCSPI_WR
        const XDB::REG_ADDR_TYPE ADCSPI_WR = 0x534;
        const XDB::REG_MASK_TYPE ADCSPI_WR_RD_RST = 0x8000000;
        const int ADCSPI_WR_RD_RST_OFFSET = 27;
        const int ADCSPI_WR_RD_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_WR_CS = 0x4000000;
        const int ADCSPI_WR_CS_OFFSET = 26;
        const int ADCSPI_WR_CS_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_WR_SHFT_CNT = 0x3000000;
        const int ADCSPI_WR_SHFT_CNT_OFFSET = 24;
        const int ADCSPI_WR_SHFT_CNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_WR_BYTE2 = 0xff0000;
        const int ADCSPI_WR_BYTE2_OFFSET = 16;
        const int ADCSPI_WR_BYTE2_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_WR_BYTE1 = 0xff00;
        const int ADCSPI_WR_BYTE1_OFFSET = 8;
        const int ADCSPI_WR_BYTE1_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_WR_BYTE0 = 0xff;
        const int ADCSPI_WR_BYTE0_OFFSET = 0;
        const int ADCSPI_WR_BYTE0_RESET = 0x0;
        // Definitions for DSP_DSP::ADCSPI_RD
        const XDB::REG_ADDR_TYPE ADCSPI_RD = 0x538;
        const XDB::REG_MASK_TYPE ADCSPI_RD_DAT = 0xffffffffL;
        const int ADCSPI_RD_DAT_OFFSET = 0;
        const int ADCSPI_RD_DAT_RESET = 0x0;
        // Definitions for DSP_DSP::ADCSPI_RD_DMA
        const XDB::REG_ADDR_TYPE ADCSPI_RD_DMA = 0x53c;
        const XDB::REG_MASK_TYPE ADCSPI_RD_DMA_DAT = 0xffffffffL;
        const int ADCSPI_RD_DMA_DAT_OFFSET = 0;
        // Definitions for DSP_DSP::ADCHSCSR
        const XDB::REG_ADDR_TYPE ADCHSCSR = 0x540;
        XDB__REG_STRING_TYPE  ADCHSCSR_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE ADCHSCSR_RST_WE = 0x80000000L;
        const int ADCHSCSR_RST_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE ADCHSCSR_RST = 0x40000000;
        const int ADCHSCSR_RST_OFFSET = 30;
        const int ADCHSCSR_RST_RESET = 0x1;
        // Definitions for DSP_DSP::ADCTAP
        const XDB::REG_ADDR_TYPE ADCTAP = 0x544;
        XDB__REG_STRING_TYPE  ADCTAP_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE ADCTAP_LSDEC = 0x20000000;
        const int ADCTAP_LSDEC_OFFSET = 29;
        const int ADCTAP_LSDEC_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCTAP_LSINC = 0x10000000;
        const int ADCTAP_LSINC_OFFSET = 28;
        const int ADCTAP_LSINC_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCTAP_LSTAP_WE = 0x1000000;
        const int ADCTAP_LSTAP_WE_OFFSET = 24;
        const XDB::REG_MASK_TYPE ADCTAP_LSTAP = 0x3f0000;
        const int ADCTAP_LSTAP_OFFSET = 16;
        const int ADCTAP_LSTAP_RESET = 0x12;
        const XDB::REG_MASK_TYPE ADCTAP_HSDEC = 0x2000;
        const int ADCTAP_HSDEC_OFFSET = 13;
        const int ADCTAP_HSDEC_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCTAP_HSINC = 0x1000;
        const int ADCTAP_HSINC_OFFSET = 12;
        const int ADCTAP_HSINC_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCTAP_HSTAP_WE = 0x100;
        const int ADCTAP_HSTAP_WE_OFFSET = 8;
        const XDB::REG_MASK_TYPE ADCTAP_HSTAP = 0x1f;
        const int ADCTAP_HSTAP_OFFSET = 0;
        const int ADCTAP_HSTAP_RESET = 0x17;
        // End Module DSP
#ifdef INSTALL_REGTABLE
        XDB::RegisterTable &installRegTable(XDB::RegisterTable &tbl) {
            XDB::RegisterTable &myRegs = tbl.addLevel("HBDIG");
            // Module DDS
            myRegs.add(new XDB::RegisterInfo("DDSCSR", DDSCSR, 0, 0x4),
                       new XDB::RWBitControl(
                           "W", DDSCSR_RST, DDSCSR_RST, 0));
            myRegs.add(new XDB::RegisterInfo("DDSDAT0", DDSDAT0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("DDSDAT1", DDSDAT1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("DDSINST", DDSINST, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", DDSINST_INST_WE, 0xff, 0));
            myRegs.add(new XDB::RegisterInfo("DDSSW", DDSSW, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", DDSSW_SW_WE, DDSSW_SW, 0));
            myRegs.add(new XDB::RegisterInfo("DDS_DEL", DDS_DEL, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", DDS_DEL_DEL_WE, DDS_DEL_DEL, 0));
            // Module CPI_SegIF_HBDIG_Pg0
            myRegs.add(new XDB::RegisterInfo("EVRDBG", EVRDBG, 0, 0xff800000L),
                       new XDB::RWBitControl(
                           "W", EVRDBG_ALGN_EN, EVRDBG_ALGN_EN,
                           "WE", EVRDBG_FRC_WE, 0x3f800000, 0));
            myRegs.add(new XDB::RegisterInfo("EVRGEN", EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", EVRGEN_FLDBG, EVRGEN_FLDBG,
                           "WE", EVRGEN_DONE_WE, EVRGEN_DONE,
                           "WE", EVRGEN_EV_WE, 0xffff, 0));
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffffffffL),
                       new XDB::MemHydrant(8,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x3c00ff),
                       new XDB::RWBitControl(
                           "W", RSRC_MSK_P_SBUS_LFSR_SPD_WE, RSRC_MSK_P_SBUS_LFSR_SPD_WE,
                           "RC", RSRC_MSK_P_SBUS_LFSR_ERR, RSRC_MSK_P_SBUS_LFSR_ERR,
                           "W", RSRC_MSK_P_CLR, RSRC_MSK_P_CLR,
                           "WE", RSRC_MSK_P_ADR_WE, RSRC_MSK_P_ADR, 0));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffffL));
            // Module GLB
            myRegs.add(new XDB::RegisterInfo("RST", RST, 0, 0xe),
                       new XDB::RWBitControl(
                           "WE", RST_DSP_CLK_ENA_WE, RST_DSP_CLK_ENA,
                           "W", RST_MEM, RST_MEM, 0));
            myRegs.add(new XDB::RegisterInfo("SLV", SLV, 0, 0x33),
                       new XDB::RWBitControl(
                           "WE", SLV_FPGASLV_WE, SLV_FPGASLV,
                           "WE", SLV_CH1TRG_WE, SLV_CH1TRG, 0));
            myRegs.add(new XDB::RegisterInfo("STAT", STAT, 0, 0x0));
            // Module DSP
            myRegs.add(new XDB::RegisterInfo("ADCHSCSR", ADCHSCSR, "0-1", 0xc0000000L),
                       new XDB::RWBitControl(
                           "WE", ADCHSCSR_RST_WE, ADCHSCSR_RST, 0));
            myRegs.add(new XDB::RegisterInfo("ADCSPI_CSR", ADCSPI_CSR, 0, 0x301d0),
                       new XDB::RWBitControl(
                           "RC", ADCSPI_CSR_RD_ERR, ADCSPI_CSR_RD_ERR,
                           "RC", ADCSPI_CSR_WR_ERR, ADCSPI_CSR_WR_ERR,
                           "WE", ADCSPI_CSR_GLBL_WE, 0x80,
                           "WE", ADCSPI_CSR_PORT_WE, 0x10, 0));
            myRegs.add(new XDB::RegisterInfo("ADCSPI_RD", ADCSPI_RD, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ADCSPI_RD_DMA", ADCSPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ADCSPI_WR", ADCSPI_WR, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("ADCTAP", ADCTAP, "0-1", 0x313f311f),
                       new XDB::RWBitControl(
                           "W", ADCTAP_LSDEC, ADCTAP_LSDEC,
                           "W", ADCTAP_LSINC, ADCTAP_LSINC,
                           "WE", ADCTAP_LSTAP_WE, 0x3f0000,
                           "W", ADCTAP_HSDEC, ADCTAP_HSDEC,
                           "W", ADCTAP_HSINC, ADCTAP_HSINC,
                           "WE", ADCTAP_HSTAP_WE, 0x1f, 0));
            myRegs.add(new XDB::RegisterInfo("CPU", CPU, "0-1", 0x7),
                       new XDB::RWBitControl(
                           "WE", CPU_TRG_WE, CPU_TRG,
                           "W", CPU_TRG, CPU_TRG, 0));
            myRegs.add(new XDB::RegisterInfo("DSP_CSR", DSP_CSR, "0-1", 0x3),
                       new XDB::RWBitControl(
                           "RC", DSP_CSR_STRT, DSP_CSR_STRT,
                           "RC", DSP_CSR_OVR, DSP_CSR_OVR, 0));
            myRegs.add(new XDB::RegisterInfo("DSP_DBG", DSP_DBG, "0-1", 0x0));
            myRegs.add(new XDB::RegisterInfo("GLBLMODE", GLBLMODE, 0, 0xf00731f3L),
                       new XDB::RWBitControl(
                           "WE", GLBLMODE_PRND_UTP_OFF_WE, GLBLMODE_PRND_UTP_OFF,
                           "WE", GLBLMODE_PRND_DEYE_OFF_WE, GLBLMODE_PRND_DEYE_OFF,
                           "WE", GLBLMODE_ADCLS_PWD_WE, GLBLMODE_ADCLS_PWD,
                           "WE", GLBLMODE_ADC400_WE, GLBLMODE_ADC400,
                           "WE", GLBLMODE_DEC_WE, GLBLMODE_DEC,
                           "WE", GLBLMODE_CPLX_WE, GLBLMODE_CPLX, 0));
            myRegs.add(new XDB::RegisterInfo("LOOP_CNT", LOOP_CNT, "0-1", 0xffff));
            myRegs.add(new XDB::RegisterInfo("NUM_AVG", NUM_AVG, "0-1", 0x3ff));
            myRegs.add(new XDB::RegisterInfo("SMP_ADR", SMP_ADR, "0-1", 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("SMP_LEN", SMP_LEN, "0-1", 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("SYNC", SYNC, "0-1", 0x3f),
                       new XDB::RWBitControl(
                           "WE", SYNC_STOP_WE, SYNC_STOP,
                           "WE", SYNC_START_WE, SYNC_START,
                           "WE", SYNC_ARM_WE, SYNC_ARM, 0));
            myRegs.add(new XDB::RegisterInfo("TRG_DEL", TRG_DEL, "0-1", 0xffffffffL),
                       new XDB::RWBitControl(
                           "WE", TRG_DEL_NEG_WE, TRG_DEL_NEG,
                           "WE", TRG_DEL_POS_WE, TRG_DEL_POS, 0));
            myRegs.add(new XDB::RegisterInfo("TUNE_H", TUNE_H, "0-1", 0xffff));
            myRegs.add(new XDB::RegisterInfo("TUNE_L", TUNE_L, "0-1", 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("UTP_TRIG", UTP_TRIG, "0-1", 0xdfffffffL),
                       new XDB::RWBitControl(
                           "WE", UTP_TRIG_ENA_WE, UTP_TRIG_ENA,
                           "WE", UTP_TRIG_CNT_WE, UTP_TRIG_CNT, 0));
            // Module MEM
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_CSR", DDR_BIST_CSR, 0, 0x3ef),
                       new XDB::RWBitControl(
                           "WE", DDR_BIST_CSR_EDAT_PTR_WE, DDR_BIST_CSR_EDAT_PTR,
                           "WE", DDR_BIST_CSR_DAT_SEL_WE, DDR_BIST_CSR_DAT_SEL, 0));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_DPTH", DDR_BIST_DPTH, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EADR", DDR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EDAT", DDR_BIST_EDAT, 0, 0x0),
                       new XDB::MemHydrant(16,DDR_BIST_CSR,DDR_BIST_CSR_EDAT_PTR));
            myRegs.add(new XDB::RegisterInfo("MEMDAT", MEMDAT, 0, 0xffffffffL),
                       new XDB::MemHydrant(65536,MEMDAT_P,MEMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("MEMDAT_P", MEMDAT_P, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("MEM_CSR", MEM_CSR, "0-1", 0xf0333333L),
                       new XDB::RWBitControl(
                           "W", MEM_CSR_RSTCPU, MEM_CSR_RSTCPU,
                           "W", MEM_CSR_RSTUTP, MEM_CSR_RSTUTP,
                           "RC", MEM_CSR_BIST_ER, MEM_CSR_BIST_ER,
                           "RC", MEM_CSR_CPU_ERR, MEM_CSR_CPU_ERR,
                           "RC", MEM_CSR_CCUND, MEM_CSR_CCUND,
                           "RC", MEM_CSR_CCOVF, MEM_CSR_CCOVF,
                           "RC", MEM_CSR_CRUND, MEM_CSR_CRUND,
                           "RC", MEM_CSR_CROVF, MEM_CSR_CROVF,
                           "RC", MEM_CSR_CFUND, MEM_CSR_CFUND,
                           "RC", MEM_CSR_CFOVF, MEM_CSR_CFOVF,
                           "RC", MEM_CSR_WFUND, MEM_CSR_WFUND,
                           "RC", MEM_CSR_WFOVF, MEM_CSR_WFOVF,
                           "RC", MEM_CSR_RFUND, MEM_CSR_RFUND,
                           "RC", MEM_CSR_RFOVF, MEM_CSR_RFOVF,
                           "RC", MEM_CSR_AFUND, MEM_CSR_AFUND,
                           "RC", MEM_CSR_AFOVF, MEM_CSR_AFOVF, 0));
            myRegs.add(new XDB::RegisterInfo("MEM_DBG", MEM_DBG, 0, 0x0));
            // Module REL
            myRegs.add(new XDB::RegisterInfo("REL_CHN", REL_CHN, "0-1", 0x3ffffff),
                       new XDB::RWBitControl(
                           "WE", REL_CHN_ADC_CPL_SEL_WE, 0x1f80000,
                           "WE", REL_CHN_ADC_SEL_WE, 0x3f000,
                           "WE", REL_CHN_NF_FLTR_WE, 0x0,
                           "WE", REL_CHN_COAX_IFCD_WE, 0x70,
                           "WE", REL_CHN_COAX_IFAB_WE, 0x7, 0));
            myRegs.add(new XDB::RegisterInfo("REL_CSR", REL_CSR, "0-1", 0x0));
            myRegs.add(new XDB::RegisterInfo("REL_DLY", REL_DLY, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("REL_GBL", REL_GBL, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", REL_GBL_COAX_CALAB_WE, 0x7, 0));
            return tbl;
        }
#endif // INSTALL_REGTABLE
      } // End HBDIG

#ifdef INSTALL_REGTABLE
      XDB::RegisterTable &installRegTable(XDB::RegisterTable &tbl) {

        CPIN::installRegTable(tbl);

        HBDIG::installRegTable(tbl);

        return tbl;
      }
#endif // INSTALL_REGTABLE
    } // namespace SEG1
    namespace SEG2 {
      namespace CPIN { 
     // Begin Module CPI_SegIF_Page0
        // Definitions for CPI_SegIF_Page0::SEG_DIAG
        const XDB::REG_ADDR_TYPE SEG_DIAG = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_B3 = 0xff000000L;
        const int SEG_DIAG_B3_OFFSET = 24;
        const int SEG_DIAG_B3_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_B2 = 0xff0000;
        const int SEG_DIAG_B2_OFFSET = 16;
        const int SEG_DIAG_B2_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_B1 = 0xff00;
        const int SEG_DIAG_B1_OFFSET = 8;
        const int SEG_DIAG_B1_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_N1 = 0xf0;
        const int SEG_DIAG_N1_OFFSET = 4;
        const int SEG_DIAG_N1_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_DIAG_N0 = 0xf;
        const int SEG_DIAG_N0_OFFSET = 0;
        const int SEG_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::TAGDELAY
        const XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        const XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000L;
        const int TAGDELAY_TAG_OFFSET = 24;
        const int TAGDELAY_TAG_RESET = 0x0;
        const XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        const int TAGDELAY_DLY_OFFSET = 0;
        const int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_STATL
        const XDB::REG_ADDR_TYPE SEG_STATL = 0x8;
        const XDB::REG_MASK_TYPE SEG_STATL_PBITS = 0xffff0000L;
        const int SEG_STATL_PBITS_OFFSET = 16;
        const int SEG_STATL_PBITS_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_STL_STP = 0x8000;
        const int SEG_STATL_STL_STP_OFFSET = 15;
        const int SEG_STATL_STL_STP_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_STL_DSQ = 0x4000;
        const int SEG_STATL_STL_DSQ_OFFSET = 14;
        const int SEG_STATL_STL_DSQ_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_DMA_ERR = 0x2000;
        const int SEG_STATL_DMA_ERR_OFFSET = 13;
        const int SEG_STATL_DMA_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_DMA_BUSY = 0x1000;
        const int SEG_STATL_DMA_BUSY_OFFSET = 12;
        const int SEG_STATL_DMA_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_STP_ERR = 0x800;
        const int SEG_STATL_STP_ERR_OFFSET = 11;
        const int SEG_STATL_STP_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_STP_BUSY = 0x400;
        const int SEG_STATL_STP_BUSY_OFFSET = 10;
        const int SEG_STATL_STP_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_SEG_ERR = 0x200;
        const int SEG_STATL_SEG_ERR_OFFSET = 9;
        const int SEG_STATL_SEG_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_SGB_OFF = 0x100;
        const int SEG_STATL_SGB_OFF_OFFSET = 8;
        const int SEG_STATL_SGB_OFF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_DSQ_ERR = 0x8;
        const int SEG_STATL_DSQ_ERR_OFFSET = 3;
        const int SEG_STATL_DSQ_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_DSQ_BUSY = 0x4;
        const int SEG_STATL_DSQ_BUSY_OFFSET = 2;
        const int SEG_STATL_DSQ_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_MF_DATA = 0x2;
        const int SEG_STATL_MF_DATA_OFFSET = 1;
        const int SEG_STATL_MF_DATA_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATL_DAC_NZ = 0x1;
        const int SEG_STATL_DAC_NZ_OFFSET = 0;
        const int SEG_STATL_DAC_NZ_RESET = 0x1;
        // Definitions for CPI_SegIF_Page0::SEG_STATU
        const XDB::REG_ADDR_TYPE SEG_STATU = 0xc;
        const XDB::REG_MASK_TYPE SEG_STATU_TAG = 0xff000000L;
        const int SEG_STATU_TAG_OFFSET = 24;
        const int SEG_STATU_TAG_RESET = 0x0;
        const XDB::REG_MASK_TYPE SEG_STATU_PBITS = 0xffffff;
        const int SEG_STATU_PBITS_OFFSET = 0;
        const int SEG_STATU_PBITS_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SBUS_CTL
        const XDB::REG_ADDR_TYPE SBUS_CTL = 0x10;
        const XDB::REG_MASK_TYPE SBUS_CTL_RST = 0x80000000L;
        const int SBUS_CTL_RST_OFFSET = 31;
        const int SBUS_CTL_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ_WE = 0x8000;
        const int SBUS_CTL_ST_DSQ_WE_OFFSET = 15;
        const int SBUS_CTL_ST_DSQ_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ = 0x4000;
        const int SBUS_CTL_ST_DSQ_OFFSET = 14;
        const int SBUS_CTL_ST_DSQ_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_ST_STP_WE = 0x2000;
        const int SBUS_CTL_ST_STP_WE_OFFSET = 13;
        const int SBUS_CTL_ST_STP_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_ST_STP = 0x1000;
        const int SBUS_CTL_ST_STP_OFFSET = 12;
        const int SBUS_CTL_ST_STP_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_EEVL_WE = 0x400;
        const int SBUS_CTL_EEVL_WE_OFFSET = 10;
        const int SBUS_CTL_EEVL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_EEVL = 0x300;
        const int SBUS_CTL_EEVL_OFFSET = 8;
        const int SBUS_CTL_EEVL_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_TMO_WE = 0x80;
        const int SBUS_CTL_TMO_WE_OFFSET = 7;
        const int SBUS_CTL_TMO_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_CTL_TMO = 0x7f;
        const int SBUS_CTL_TMO_OFFSET = 0;
        const int SBUS_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_SegIF_Page0::SBUS_STAT
        const XDB::REG_ADDR_TYPE SBUS_STAT = 0x14;
        const XDB::REG_MASK_TYPE SBUS_STAT_CMQ_ST = 0xf0000;
        const int SBUS_STAT_CMQ_ST_OFFSET = 16;
        const int SBUS_STAT_CMQ_ST_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_REF = 0x800;
        const int SBUS_STAT_REF_OFFSET = 11;
        const int SBUS_STAT_REF_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_RATE = 0x400;
        const int SBUS_STAT_RATE_OFFSET = 10;
        const int SBUS_STAT_RATE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_RD_TO = 0x40;
        const int SBUS_STAT_RD_TO_OFFSET = 6;
        const int SBUS_STAT_RD_TO_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_SB_ERR = 0x20;
        const int SBUS_STAT_SB_ERR_OFFSET = 5;
        const int SBUS_STAT_SB_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_SB_HLD = 0x10;
        const int SBUS_STAT_SB_HLD_OFFSET = 4;
        const int SBUS_STAT_SB_HLD_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_P0_TO = 0x8;
        const int SBUS_STAT_P0_TO_OFFSET = 3;
        const int SBUS_STAT_P0_TO_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_SB_TO = 0x4;
        const int SBUS_STAT_SB_TO_OFFSET = 2;
        const int SBUS_STAT_SB_TO_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_LFSR_ERR = 0x2;
        const int SBUS_STAT_LFSR_ERR_OFFSET = 1;
        const int SBUS_STAT_LFSR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SBUS_STAT_SB_OFF = 0x1;
        const int SBUS_STAT_SB_OFF_OFFSET = 0;
        const int SBUS_STAT_SB_OFF_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSR
        const XDB::REG_ADDR_TYPE SEG_LFSR = 0x18;
        const XDB::REG_MASK_TYPE SEG_LFSR_SEED = 0xffffffffL;
        const int SEG_LFSR_SEED_OFFSET = 0;
        const int SEG_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSRU
        const XDB::REG_ADDR_TYPE SEG_LFSRU = 0x1c;
        const XDB::REG_MASK_TYPE SEG_LFSRU_SEED = 0xffffffffL;
        const int SEG_LFSRU_SEED_OFFSET = 0;
        const int SEG_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CSR
        const XDB::REG_ADDR_TYPE DMA_CSR = 0x20;
        const XDB::REG_MASK_TYPE DMA_CSR_DT_P = 0x7fc00000;
        const int DMA_CSR_DT_P_OFFSET = 22;
        const int DMA_CSR_DT_P_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_MRX_ERR = 0x200000;
        const int DMA_CSR_MRX_ERR_OFFSET = 21;
        const int DMA_CSR_MRX_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_RDR_ERR = 0x100000;
        const int DMA_CSR_RDR_ERR_OFFSET = 20;
        const int DMA_CSR_RDR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_SPF_ERR = 0x80000;
        const int DMA_CSR_SPF_ERR_OFFSET = 19;
        const int DMA_CSR_SPF_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_CPL_ERR = 0x40000;
        const int DMA_CSR_CPL_ERR_OFFSET = 18;
        const int DMA_CSR_CPL_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_SEQ_ERR = 0x20000;
        const int DMA_CSR_SEQ_ERR_OFFSET = 17;
        const int DMA_CSR_SEQ_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_BSY = 0x10000;
        const int DMA_CSR_BSY_OFFSET = 16;
        const int DMA_CSR_BSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_EN_WE = 0x2000;
        const int DMA_CSR_EN_WE_OFFSET = 13;
        const int DMA_CSR_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_EN = 0x1000;
        const int DMA_CSR_EN_OFFSET = 12;
        const int DMA_CSR_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_SZ_WE = 0x200;
        const int DMA_CSR_SZ_WE_OFFSET = 9;
        const int DMA_CSR_SZ_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DMA_CSR_SZ = 0x1ff;
        const int DMA_CSR_SZ_OFFSET = 0;
        const int DMA_CSR_SZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUL
        const XDB::REG_ADDR_TYPE DMA_CPUL = 0x24;
        const XDB::REG_MASK_TYPE DMA_CPUL_ADR = 0xfffffffcL;
        const int DMA_CPUL_ADR_OFFSET = 2;
        const int DMA_CPUL_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUU
        const XDB::REG_ADDR_TYPE DMA_CPUU = 0x28;
        const XDB::REG_MASK_TYPE DMA_CPUU_ADR = 0xffffffffL;
        const int DMA_CPUU_ADR_OFFSET = 0;
        const int DMA_CPUU_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_CTL
        const XDB::REG_ADDR_TYPE DSQ_CTL = 0x30;
        const XDB::REG_MASK_TYPE DSQ_CTL_FL_MF = 0x10000000;
        const int DSQ_CTL_FL_MF_OFFSET = 28;
        const int DSQ_CTL_FL_MF_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_DMAEN_WE = 0x8000000;
        const int DSQ_CTL_DMAEN_WE_OFFSET = 27;
        const int DSQ_CTL_DMAEN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_DMAEN = 0x4000000;
        const int DSQ_CTL_DMAEN_OFFSET = 26;
        const int DSQ_CTL_DMAEN_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_EN_WE = 0x2000000;
        const int DSQ_CTL_EN_WE_OFFSET = 25;
        const int DSQ_CTL_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_EN = 0x1000000;
        const int DSQ_CTL_EN_OFFSET = 24;
        const int DSQ_CTL_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_OFST_WE = 0x200000;
        const int DSQ_CTL_OFST_WE_OFFSET = 21;
        const int DSQ_CTL_OFST_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_CTL_OFST = 0x1fffff;
        const int DSQ_CTL_OFST_OFFSET = 0;
        const int DSQ_CTL_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_STAT
        const XDB::REG_ADDR_TYPE DSQ_STAT = 0x34;
        const XDB::REG_MASK_TYPE DSQ_STAT_MF_UF = 0x4000000;
        const int DSQ_STAT_MF_UF_OFFSET = 26;
        const int DSQ_STAT_MF_UF_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_P0RD_ER = 0x2000000;
        const int DSQ_STAT_P0RD_ER_OFFSET = 25;
        const int DSQ_STAT_P0RD_ER_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_P0WR_ER = 0x1000000;
        const int DSQ_STAT_P0WR_ER_OFFSET = 24;
        const int DSQ_STAT_P0WR_ER_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_LEF3 = 0x800000;
        const int DSQ_STAT_LEF3_OFFSET = 23;
        const int DSQ_STAT_LEF3_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_LEF2 = 0x400000;
        const int DSQ_STAT_LEF2_OFFSET = 22;
        const int DSQ_STAT_LEF2_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_LEF1 = 0x200000;
        const int DSQ_STAT_LEF1_OFFSET = 21;
        const int DSQ_STAT_LEF1_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_LEF0 = 0x100000;
        const int DSQ_STAT_LEF0_OFFSET = 20;
        const int DSQ_STAT_LEF0_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_EF3 = 0x80000;
        const int DSQ_STAT_EF3_OFFSET = 19;
        const int DSQ_STAT_EF3_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_EF2 = 0x40000;
        const int DSQ_STAT_EF2_OFFSET = 18;
        const int DSQ_STAT_EF2_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_EF1 = 0x20000;
        const int DSQ_STAT_EF1_OFFSET = 17;
        const int DSQ_STAT_EF1_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_EF0 = 0x10000;
        const int DSQ_STAT_EF0_OFFSET = 16;
        const int DSQ_STAT_EF0_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_TOST = 0xc000;
        const int DSQ_STAT_TOST_OFFSET = 14;
        const XDB::REG_MASK_TYPE DSQ_STAT_CRST = 0x3000;
        const int DSQ_STAT_CRST_OFFSET = 12;
        const int DSQ_STAT_CRST_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_T2ST = 0xc00;
        const int DSQ_STAT_T2ST_OFFSET = 10;
        const int DSQ_STAT_T2ST_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_T1ST = 0x300;
        const int DSQ_STAT_T1ST_OFFSET = 8;
        const int DSQ_STAT_T1ST_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_HCND = 0xf0;
        const int DSQ_STAT_HCND_OFFSET = 4;
        const int DSQ_STAT_HCND_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_SQ_ERR = 0x8;
        const int DSQ_STAT_SQ_ERR_OFFSET = 3;
        const int DSQ_STAT_SQ_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_MF_OF = 0x4;
        const int DSQ_STAT_MF_OF_OFFSET = 2;
        const int DSQ_STAT_MF_OF_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_MFC_OF = 0x2;
        const int DSQ_STAT_MFC_OF_OFFSET = 1;
        const int DSQ_STAT_MFC_OF_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_STAT_BSY = 0x1;
        const int DSQ_STAT_BSY_OFFSET = 0;
        const int DSQ_STAT_BSY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_BASE
        const XDB::REG_ADDR_TYPE DSQ_BASE = 0x38;
        const XDB::REG_MASK_TYPE DSQ_BASE_BNK_WE = 0x4000000;
        const int DSQ_BASE_BNK_WE_OFFSET = 26;
        const int DSQ_BASE_BNK_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_BASE_BNK = 0x3800000;
        const int DSQ_BASE_BNK_OFFSET = 23;
        const int DSQ_BASE_BNK_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_BASE_OFST_WE = 0x400000;
        const int DSQ_BASE_OFST_WE_OFFSET = 22;
        const int DSQ_BASE_OFST_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_BASE_OFST = 0x3ffffe;
        const int DSQ_BASE_OFST_OFFSET = 1;
        const int DSQ_BASE_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MCTR
        const XDB::REG_ADDR_TYPE DSQ_MCTR = 0x3c;
        const XDB::REG_MASK_TYPE DSQ_MCTR_CNT = 0xffffff;
        const int DSQ_MCTR_CNT_OFFSET = 0;
        const int DSQ_MCTR_CNT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO
        const XDB::REG_ADDR_TYPE DSQ_MFIFO = 0x40;
        const XDB::REG_MASK_TYPE DSQ_MFIFO_DAT = 0xffffffffL;
        const int DSQ_MFIFO_DAT_OFFSET = 0;
        const int DSQ_MFIFO_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO_P
        const XDB::REG_ADDR_TYPE DSQ_MFIFO_P = 0x44;
        const XDB::REG_MASK_TYPE DSQ_MFIFO_P_WCNT = 0x1ff0000;
        const int DSQ_MFIFO_P_WCNT_OFFSET = 16;
        const int DSQ_MFIFO_P_WCNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_MFIFO_P_ADR = 0xff;
        const int DSQ_MFIFO_P_ADR_OFFSET = 0;
        const int DSQ_MFIFO_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM
        const XDB::REG_ADDR_TYPE DSQ_MEM = 0x48;
        const XDB::REG_MASK_TYPE DSQ_MEM_DAT = 0xffffffffL;
        const int DSQ_MEM_DAT_OFFSET = 0;
        const int DSQ_MEM_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM_P
        const XDB::REG_ADDR_TYPE DSQ_MEM_P = 0x4c;
        const XDB::REG_MASK_TYPE DSQ_MEM_P_BNK = 0x1c00000;
        const int DSQ_MEM_P_BNK_OFFSET = 22;
        const int DSQ_MEM_P_BNK_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSQ_MEM_P_ADR = 0x3fffff;
        const int DSQ_MEM_P_ADR_OFFSET = 0;
        const int DSQ_MEM_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_CSR
        const XDB::REG_ADDR_TYPE STP_CSR = 0x58;
        const XDB::REG_MASK_TYPE STP_CSR_CPOS = 0xff0000;
        const int STP_CSR_CPOS_OFFSET = 16;
        const int STP_CSR_CPOS_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_BSY = 0x8000;
        const int STP_CSR_BSY_OFFSET = 15;
        const int STP_CSR_BSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_RD_ERR = 0x4000;
        const int STP_CSR_RD_ERR_OFFSET = 14;
        const int STP_CSR_RD_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_P0_ERR = 0x2000;
        const int STP_CSR_P0_ERR_OFFSET = 13;
        const int STP_CSR_P0_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_SQ_ERR = 0x1000;
        const int STP_CSR_SQ_ERR_OFFSET = 12;
        const int STP_CSR_SQ_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_EN_WE = 0x800;
        const int STP_CSR_EN_WE_OFFSET = 11;
        const int STP_CSR_EN_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_EN = 0x400;
        const int STP_CSR_EN_OFFSET = 10;
        const int STP_CSR_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_TSZ_WE = 0x100;
        const int STP_CSR_TSZ_WE_OFFSET = 8;
        const int STP_CSR_TSZ_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE STP_CSR_TSZ = 0xff;
        const int STP_CSR_TSZ_OFFSET = 0;
        const int STP_CSR_TSZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR
        const XDB::REG_ADDR_TYPE STP_INSTR = 0x50;
        const XDB::REG_MASK_TYPE STP_INSTR_DAT = 0xffffffffL;
        const int STP_INSTR_DAT_OFFSET = 0;
        const int STP_INSTR_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR_P
        const XDB::REG_ADDR_TYPE STP_INSTR_P = 0x54;
        const XDB::REG_MASK_TYPE STP_INSTR_P_ADR = 0x1ff;
        const int STP_INSTR_P_ADR_OFFSET = 0;
        const int STP_INSTR_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_CSR
        const XDB::REG_ADDR_TYPE JTAG_CSR = 0x60;
        const XDB::REG_MASK_TYPE JTAG_CSR_BUSY = 0x80000000L;
        const int JTAG_CSR_BUSY_OFFSET = 31;
        const int JTAG_CSR_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_SM = 0x7000000;
        const int JTAG_CSR_SM_OFFSET = 24;
        const int JTAG_CSR_SM_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_RD1_ERR = 0x40000;
        const int JTAG_CSR_RD1_ERR_OFFSET = 18;
        const int JTAG_CSR_RD1_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_RD0_ERR = 0x20000;
        const int JTAG_CSR_RD0_ERR_OFFSET = 17;
        const int JTAG_CSR_RD0_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_WR_ERR = 0x10000;
        const int JTAG_CSR_WR_ERR_OFFSET = 16;
        const int JTAG_CSR_WR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_GLBL_WE = 0x200;
        const int JTAG_CSR_GLBL_WE_OFFSET = 9;
        const int JTAG_CSR_GLBL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE1 = 0x100;
        const int JTAG_CSR_GLBL_OE1_OFFSET = 8;
        const int JTAG_CSR_GLBL_OE1_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE0 = 0x80;
        const int JTAG_CSR_GLBL_OE0_OFFSET = 7;
        const int JTAG_CSR_GLBL_OE0_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_PORT_WE = 0x40;
        const int JTAG_CSR_PORT_WE_OFFSET = 6;
        const int JTAG_CSR_PORT_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_PORT1_EN = 0x20;
        const int JTAG_CSR_PORT1_EN_OFFSET = 5;
        const int JTAG_CSR_PORT1_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_PORT0_EN = 0x10;
        const int JTAG_CSR_PORT0_EN_OFFSET = 4;
        const int JTAG_CSR_PORT0_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_SPEED_WE = 0x4;
        const int JTAG_CSR_SPEED_WE_OFFSET = 2;
        const int JTAG_CSR_SPEED_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_CSR_SPEED = 0x3;
        const int JTAG_CSR_SPEED_OFFSET = 0;
        const int JTAG_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_WR
        const XDB::REG_ADDR_TYPE JTAG_WR = 0x64;
        const XDB::REG_MASK_TYPE JTAG_WR_SHFT_CNT = 0x70000;
        const int JTAG_WR_SHFT_CNT_OFFSET = 16;
        const int JTAG_WR_SHFT_CNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_WR_TMS = 0xff00;
        const int JTAG_WR_TMS_OFFSET = 8;
        const int JTAG_WR_TMS_RESET = 0x0;
        const XDB::REG_MASK_TYPE JTAG_WR_TDI = 0xff;
        const int JTAG_WR_TDI_OFFSET = 0;
        const int JTAG_WR_TDI_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD0
        const XDB::REG_ADDR_TYPE JTAG_RD0 = 0x68;
        const XDB::REG_MASK_TYPE JTAG_RD0_DAT = 0xffffffffL;
        const int JTAG_RD0_DAT_OFFSET = 0;
        const int JTAG_RD0_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD1
        const XDB::REG_ADDR_TYPE JTAG_RD1 = 0x6c;
        const XDB::REG_MASK_TYPE JTAG_RD1_DAT = 0xffffffffL;
        const int JTAG_RD1_DAT_OFFSET = 0;
        const int JTAG_RD1_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVDSQ
        const XDB::REG_ADDR_TYPE EVDSQ = 0xd0;
        const XDB::REG_MASK_TYPE EVDSQ_PTR_WE = 0x8000;
        const int EVDSQ_PTR_WE_OFFSET = 15;
        const int EVDSQ_PTR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVDSQ_PTR = 0x6000;
        const int EVDSQ_PTR_OFFSET = 13;
        const int EVDSQ_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVDSQ_OPC_WE = 0x1000;
        const int EVDSQ_OPC_WE_OFFSET = 12;
        const int EVDSQ_OPC_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVDSQ_OPC = 0xf00;
        const int EVDSQ_OPC_OFFSET = 8;
        const int EVDSQ_OPC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVDSQ_EV = 0xff;
        const int EVDSQ_EV_OFFSET = 0;
        const int EVDSQ_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVMAP
        const XDB::REG_ADDR_TYPE EVMAP = 0xd4;
        const XDB::REG_MASK_TYPE EVMAP_PTR_WE = 0x10000000;
        const int EVMAP_PTR_WE_OFFSET = 28;
        const int EVMAP_PTR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_OUT = 0x8000000;
        const int EVMAP_OUT_OFFSET = 27;
        const int EVMAP_OUT_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_PTR = 0x7000000;
        const int EVMAP_PTR_OFFSET = 24;
        const int EVMAP_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_OPID_WE = 0x100000;
        const int EVMAP_OPID_WE_OFFSET = 20;
        const int EVMAP_OPID_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_OPID = 0xff000;
        const int EVMAP_OPID_OFFSET = 12;
        const int EVMAP_OPID_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_SHRID = 0x700;
        const int EVMAP_SHRID_OFFSET = 8;
        const int EVMAP_SHRID_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_EV_WE = 0x8;
        const int EVMAP_EV_WE_OFFSET = 3;
        const int EVMAP_EV_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVMAP_EV = 0x7;
        const int EVMAP_EV_OFFSET = 0;
        const int EVMAP_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVGEN
        const XDB::REG_ADDR_TYPE EVGEN = 0xd8;
        const XDB::REG_MASK_TYPE EVGEN_DONE_WE = 0x800000;
        const int EVGEN_DONE_WE_OFFSET = 23;
        const int EVGEN_DONE_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVGEN_DONE = 0x300000;
        const int EVGEN_DONE_OFFSET = 20;
        const int EVGEN_DONE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVGEN_EV_WE = 0x10000;
        const int EVGEN_EV_WE_OFFSET = 16;
        const int EVGEN_EV_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVGEN_LEV = 0xff00;
        const int EVGEN_LEV_OFFSET = 8;
        const int EVGEN_LEV_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVGEN_EV = 0xff;
        const int EVGEN_EV_OFFSET = 0;
        const int EVGEN_EV_RESET = 0x0;
      // End Module CPI_SegIF_Page0
      // Begin Module CPI_SegRemote_Page0
        // Definitions for CPI_SegRemote_Page0::EVRGEN
        const XDB::REG_ADDR_TYPE EVRGEN = 0xe0;
        const XDB::REG_MASK_TYPE EVRGEN_FLDBG = 0x1000000;
        const int EVRGEN_FLDBG_OFFSET = 24;
        const XDB::REG_MASK_TYPE EVRGEN_DONE_WE = 0x800000;
        const int EVRGEN_DONE_WE_OFFSET = 23;
        const int EVRGEN_DONE_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_DONE = 0x300000;
        const int EVRGEN_DONE_OFFSET = 20;
        const int EVRGEN_DONE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_EV_WE = 0x10000;
        const int EVRGEN_EV_WE_OFFSET = 16;
        const int EVRGEN_EV_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_LEV = 0xff00;
        const int EVRGEN_LEV_OFFSET = 8;
        const int EVRGEN_LEV_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_EV = 0xff;
        const int EVRGEN_EV_OFFSET = 0;
        const int EVRGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::EVRDBG
        const XDB::REG_ADDR_TYPE EVRDBG = 0xe4;
        const XDB::REG_MASK_TYPE EVRDBG_ALGN_EN = 0x80000000L;
        const int EVRDBG_ALGN_EN_OFFSET = 31;
        const int EVRDBG_ALGN_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_FRC_WE = 0x40000000;
        const int EVRDBG_FRC_WE_OFFSET = 30;
        const XDB::REG_MASK_TYPE EVRDBG_FRC = 0x20000000;
        const int EVRDBG_FRC_OFFSET = 29;
        const int EVRDBG_FRC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_XDAT = 0x1f800000;
        const int EVRDBG_XDAT_OFFSET = 23;
        const XDB::REG_MASK_TYPE EVRDBG_FAIL = 0x300000;
        const int EVRDBG_FAIL_OFFSET = 20;
        const int EVRDBG_FAIL_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_OPC = 0xf0000;
        const int EVRDBG_OPC_OFFSET = 16;
        const int EVRDBG_OPC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_OPR = 0xff00;
        const int EVRDBG_OPR_OFFSET = 8;
        const int EVRDBG_OPR_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_EV = 0xff;
        const int EVRDBG_EV_OFFSET = 0;
        const int EVRDBG_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSR
        const XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        const XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffffL;
        const int SBUS_LFSR_SEED_OFFSET = 0;
        const int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSRU
        const XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        const XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffffL;
        const int SBUS_LFSRU_SEED_OFFSET = 0;
        const int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK
        const XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        const XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffffL;
        const int RSRC_MSK_DATA_OFFSET = 0;
        const int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK_P
        const XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        const int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        const int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0x3ff00;
        const int RSRC_MSK_P_MAXR_OFFSET = 8;
        const int RSRC_MSK_P_MAXR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x80;
        const int RSRC_MSK_P_CLR_OFFSET = 7;
        const int RSRC_MSK_P_CLR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x40;
        const int RSRC_MSK_P_ADR_WE_OFFSET = 6;
        const int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x3f;
        const int RSRC_MSK_P_ADR_OFFSET = 0;
        const int RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_DIAG
        const XDB::REG_ADDR_TYPE FPGA_DIAG = 0xf8;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B3 = 0xff000000L;
        const int FPGA_DIAG_B3_OFFSET = 24;
        const int FPGA_DIAG_B3_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B2 = 0xff0000;
        const int FPGA_DIAG_B2_OFFSET = 16;
        const int FPGA_DIAG_B2_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        const int FPGA_DIAG_B1_OFFSET = 8;
        const int FPGA_DIAG_B1_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        const int FPGA_DIAG_N1_OFFSET = 4;
        const int FPGA_DIAG_N1_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        const int FPGA_DIAG_N0_OFFSET = 0;
        const int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_REV
        const XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        const XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        const int FPGA_REV_MAJOR_OFFSET = 16;
        const XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        const int FPGA_REV_MINOR_OFFSET = 8;
        const XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        const int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page0
      // Begin Module CPI_SegIF_Serial
        // Definitions for CPI_SegIF_Serial::I2C_CSR
        const XDB::REG_ADDR_TYPE I2C_CSR = 0x70;
        const XDB::REG_MASK_TYPE I2C_CSR_BUSY = 0x80000000L;
        const int I2C_CSR_BUSY_OFFSET = 31;
        const int I2C_CSR_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_ACT_IDLE = 0x40000000;
        const int I2C_CSR_ACT_IDLE_OFFSET = 30;
        const int I2C_CSR_ACT_IDLE_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_SM = 0xf000000;
        const int I2C_CSR_SM_OFFSET = 24;
        const int I2C_CSR_SM_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_RD_PTR = 0xc00000;
        const int I2C_CSR_RD_PTR_OFFSET = 22;
        const int I2C_CSR_RD_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_COL_ERR = 0x200000;
        const int I2C_CSR_COL_ERR_OFFSET = 21;
        const int I2C_CSR_COL_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_NAK_ERR = 0x100000;
        const int I2C_CSR_NAK_ERR_OFFSET = 20;
        const int I2C_CSR_NAK_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_NSI_ERR = 0x80000;
        const int I2C_CSR_NSI_ERR_OFFSET = 19;
        const int I2C_CSR_NSI_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_RD_ERR = 0x40000;
        const int I2C_CSR_RD_ERR_OFFSET = 18;
        const int I2C_CSR_RD_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_WR_ERR = 0x10000;
        const int I2C_CSR_WR_ERR_OFFSET = 16;
        const int I2C_CSR_WR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY_WE = 0x400;
        const int I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        const int I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY = 0x300;
        const int I2C_CSR_SDA_DLY_OFFSET = 8;
        const int I2C_CSR_SDA_DLY_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_RST = 0x80;
        const int I2C_CSR_RST_OFFSET = 7;
        const int I2C_CSR_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_PORT_WE = 0x40;
        const int I2C_CSR_PORT_WE_OFFSET = 6;
        const int I2C_CSR_PORT_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_PORT = 0x30;
        const int I2C_CSR_PORT_OFFSET = 4;
        const int I2C_CSR_PORT_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_SPEED_WE = 0x4;
        const int I2C_CSR_SPEED_WE_OFFSET = 2;
        const int I2C_CSR_SPEED_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_CSR_SPEED = 0x3;
        const int I2C_CSR_SPEED_OFFSET = 0;
        const int I2C_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::I2C_WR
        const XDB::REG_ADDR_TYPE I2C_WR = 0x74;
        const XDB::REG_MASK_TYPE I2C_WR_RD_RST = 0x20000000;
        const int I2C_WR_RD_RST_OFFSET = 29;
        const int I2C_WR_RD_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_START = 0x10000000;
        const int I2C_WR_START_OFFSET = 28;
        const int I2C_WR_START_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_STOP = 0x8000000;
        const int I2C_WR_STOP_OFFSET = 27;
        const int I2C_WR_STOP_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_MODE = 0x4000000;
        const int I2C_WR_MODE_OFFSET = 26;
        const int I2C_WR_MODE_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_SHFT_CNT = 0x3000000;
        const int I2C_WR_SHFT_CNT_OFFSET = 24;
        const int I2C_WR_SHFT_CNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_BYTE2 = 0xff0000;
        const int I2C_WR_BYTE2_OFFSET = 16;
        const int I2C_WR_BYTE2_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_BYTE1 = 0xff00;
        const int I2C_WR_BYTE1_OFFSET = 8;
        const int I2C_WR_BYTE1_RESET = 0x0;
        const XDB::REG_MASK_TYPE I2C_WR_BYTE0 = 0xff;
        const int I2C_WR_BYTE0_OFFSET = 0;
        const int I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::I2C_RD
        const XDB::REG_ADDR_TYPE I2C_RD = 0x78;
        const XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffffL;
        const int I2C_RD_DAT_OFFSET = 0;
        const int I2C_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_CSR
        const XDB::REG_ADDR_TYPE SPI_CSR = 0x80;
        const XDB::REG_MASK_TYPE SPI_CSR_BUSY = 0x80000000L;
        const int SPI_CSR_BUSY_OFFSET = 31;
        const int SPI_CSR_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_SM = 0x7000000;
        const int SPI_CSR_SM_OFFSET = 24;
        const int SPI_CSR_SM_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_RD_PTR = 0xc00000;
        const int SPI_CSR_RD_PTR_OFFSET = 22;
        const int SPI_CSR_RD_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_RD_ERR = 0x20000;
        const int SPI_CSR_RD_ERR_OFFSET = 17;
        const int SPI_CSR_RD_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_WR_ERR = 0x10000;
        const int SPI_CSR_WR_ERR_OFFSET = 16;
        const int SPI_CSR_WR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_SFL_WE = 0x8000;
        const int SPI_CSR_SFL_WE_OFFSET = 15;
        const int SPI_CSR_SFL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_SFL_SEL = 0x4000;
        const int SPI_CSR_SFL_SEL_OFFSET = 14;
        const int SPI_CSR_SFL_SEL_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_MODE_WE = 0x800;
        const int SPI_CSR_MODE_WE_OFFSET = 11;
        const int SPI_CSR_MODE_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_MODE = 0x600;
        const int SPI_CSR_MODE_OFFSET = 9;
        const int SPI_CSR_MODE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_GLBL_WE = 0x100;
        const int SPI_CSR_GLBL_WE_OFFSET = 8;
        const int SPI_CSR_GLBL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_GLBL_OE = 0x80;
        const int SPI_CSR_GLBL_OE_OFFSET = 7;
        const int SPI_CSR_GLBL_OE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_PORT_WE = 0x40;
        const int SPI_CSR_PORT_WE_OFFSET = 6;
        const int SPI_CSR_PORT_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_PORT = 0x30;
        const int SPI_CSR_PORT_OFFSET = 4;
        const int SPI_CSR_PORT_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_SPEED_WE = 0x4;
        const int SPI_CSR_SPEED_WE_OFFSET = 2;
        const int SPI_CSR_SPEED_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_CSR_SPEED = 0x3;
        const int SPI_CSR_SPEED_OFFSET = 0;
        const int SPI_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_WR
        const XDB::REG_ADDR_TYPE SPI_WR = 0x84;
        const XDB::REG_MASK_TYPE SPI_WR_RD_RST = 0x8000000;
        const int SPI_WR_RD_RST_OFFSET = 27;
        const int SPI_WR_RD_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_WR_CS = 0x4000000;
        const int SPI_WR_CS_OFFSET = 26;
        const int SPI_WR_CS_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_WR_SHFT_CNT = 0x3000000;
        const int SPI_WR_SHFT_CNT_OFFSET = 24;
        const int SPI_WR_SHFT_CNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_WR_BYTE2 = 0xff0000;
        const int SPI_WR_BYTE2_OFFSET = 16;
        const int SPI_WR_BYTE2_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_WR_BYTE1 = 0xff00;
        const int SPI_WR_BYTE1_OFFSET = 8;
        const int SPI_WR_BYTE1_RESET = 0x0;
        const XDB::REG_MASK_TYPE SPI_WR_BYTE0 = 0xff;
        const int SPI_WR_BYTE0_OFFSET = 0;
        const int SPI_WR_BYTE0_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_RD
        const XDB::REG_ADDR_TYPE SPI_RD = 0x8c;
        const XDB::REG_MASK_TYPE SPI_RD_DAT = 0xffffffffL;
        const int SPI_RD_DAT_OFFSET = 0;
        const int SPI_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_RD_DMA
        const XDB::REG_ADDR_TYPE SPI_RD_DMA = 0x88;
        const XDB::REG_MASK_TYPE SPI_RD_DMA_DAT = 0xffffffffL;
        const int SPI_RD_DMA_DAT_OFFSET = 0;
        // End Module CPI_SegIF_Serial
#ifdef INSTALL_REGTABLE
        XDB::RegisterTable &installRegTable(XDB::RegisterTable &tbl) {
            XDB::RegisterTable &myRegs = tbl.addLevel("CPIN");
            // Module CPI_SegIF_Serial
            myRegs.add(new XDB::RegisterInfo("I2C_CSR", I2C_CSR, 0, 0x3d07f7),
                       new XDB::RWBitControl(
                           "RC", I2C_CSR_COL_ERR, I2C_CSR_COL_ERR,
                           "RC", I2C_CSR_NAK_ERR, I2C_CSR_NAK_ERR,
                           "RC", I2C_CSR_NSI_ERR, I2C_CSR_NSI_ERR,
                           "RC", I2C_CSR_RD_ERR, I2C_CSR_RD_ERR,
                           "RC", I2C_CSR_WR_ERR, I2C_CSR_WR_ERR,
                           "WE", I2C_CSR_SDA_DLY_WE, I2C_CSR_SDA_DLY,
                           "W", I2C_CSR_RST, I2C_CSR_RST,
                           "WE", I2C_CSR_PORT_WE, I2C_CSR_PORT,
                           "WE", I2C_CSR_SPEED_WE, I2C_CSR_SPEED, 0));
            myRegs.add(new XDB::RegisterInfo("I2C_RD", I2C_RD, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("I2C_WR", I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR", SPI_CSR, 0, 0x3cff7),
                       new XDB::RWBitControl(
                           "RC", SPI_CSR_RD_ERR, SPI_CSR_RD_ERR,
                           "RC", SPI_CSR_WR_ERR, SPI_CSR_WR_ERR,
                           "WE", SPI_CSR_SFL_WE, 0x4000,
                           "WE", SPI_CSR_MODE_WE, SPI_CSR_MODE,
                           "WE", SPI_CSR_GLBL_WE, 0x80,
                           "WE", SPI_CSR_PORT_WE, SPI_CSR_PORT,
                           "WE", SPI_CSR_SPEED_WE, SPI_CSR_SPEED, 0));
            myRegs.add(new XDB::RegisterInfo("SPI_RD", SPI_RD, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_DMA", SPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR", SPI_WR, 0, 0xfffffff));
            // Module CPI_SegRemote_Page0
            myRegs.add(new XDB::RegisterInfo("EVRDBG", EVRDBG, 0, 0xff800000L),
                       new XDB::RWBitControl(
                           "W", EVRDBG_ALGN_EN, EVRDBG_ALGN_EN,
                           "WE", EVRDBG_FRC_WE, 0x3f800000, 0));
            myRegs.add(new XDB::RegisterInfo("EVRGEN", EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", EVRGEN_FLDBG, EVRGEN_FLDBG,
                           "WE", EVRGEN_DONE_WE, EVRGEN_DONE,
                           "WE", EVRGEN_EV_WE, 0xffff, 0));
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffffffffL),
                       new XDB::MemHydrant(8,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x3c00ff),
                       new XDB::RWBitControl(
                           "WE", RSRC_MSK_P_SBUS_LFSR_SPD_WE, 0x180000,
                           "RC", RSRC_MSK_P_SBUS_LFSR_ERR, RSRC_MSK_P_SBUS_LFSR_ERR,
                           "W", RSRC_MSK_P_CLR, RSRC_MSK_P_CLR,
                           "WE", RSRC_MSK_P_ADR_WE, RSRC_MSK_P_ADR, 0));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffffL));
            // Module CPI_SegIF_Page0
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL", DMA_CPUL, 0, 0xfffffffcL));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU", DMA_CPUU, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR", DMA_CSR, 0, 0x3e33ff),
                       new XDB::RWBitControl(
                           "RC", DMA_CSR_MRX_ERR, DMA_CSR_MRX_ERR,
                           "RC", DMA_CSR_RDR_ERR, DMA_CSR_RDR_ERR,
                           "RC", DMA_CSR_SPF_ERR, DMA_CSR_SPF_ERR,
                           "RC", DMA_CSR_CPL_ERR, DMA_CSR_CPL_ERR,
                           "RC", DMA_CSR_SEQ_ERR, DMA_CSR_SEQ_ERR,
                           "WE", DMA_CSR_EN_WE, DMA_CSR_EN,
                           "WE", DMA_CSR_SZ_WE, DMA_CSR_SZ, 0));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE", DSQ_BASE, 0, 0x7fffffe),
                       new XDB::RWBitControl(
                           "WE", DSQ_BASE_BNK_WE, DSQ_BASE_BNK,
                           "WE", DSQ_BASE_OFST_WE, DSQ_BASE_OFST, 0));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL", DSQ_CTL, 0, 0x1f3fffff),
                       new XDB::RWBitControl(
                           "W", DSQ_CTL_FL_MF, DSQ_CTL_FL_MF,
                           "WE", DSQ_CTL_DMAEN_WE, DSQ_CTL_DMAEN,
                           "WE", DSQ_CTL_EN_WE, DSQ_CTL_EN,
                           "WE", DSQ_CTL_OFST_WE, DSQ_CTL_OFST, 0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR", DSQ_MCTR, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM", DSQ_MEM, 0, 0xffffffffL),
                       new XDB::MemHydrant(32768,DSQ_MEM_P,DSQ_MEM_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P", DSQ_MEM_P, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO", DSQ_MFIFO, 0, 0xffffffffL),
                       new XDB::MemHydrant(256,DSQ_MFIFO_P,DSQ_MFIFO_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P", DSQ_MFIFO_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT", DSQ_STAT, 0, 0x7f0000e),
                       new XDB::RWBitControl(
                           "RC", DSQ_STAT_MF_UF, DSQ_STAT_MF_UF,
                           "RC", DSQ_STAT_P0RD_ER, DSQ_STAT_P0RD_ER,
                           "RC", DSQ_STAT_P0WR_ER, DSQ_STAT_P0WR_ER,
                           "RC", DSQ_STAT_LEF3, DSQ_STAT_LEF3,
                           "RC", DSQ_STAT_LEF2, DSQ_STAT_LEF2,
                           "RC", DSQ_STAT_LEF1, DSQ_STAT_LEF1,
                           "RC", DSQ_STAT_LEF0, DSQ_STAT_LEF0,
                           "RC", DSQ_STAT_SQ_ERR, DSQ_STAT_SQ_ERR,
                           "RC", DSQ_STAT_MF_OF, DSQ_STAT_MF_OF,
                           "RC", DSQ_STAT_MFC_OF, DSQ_STAT_MFC_OF, 0));
            myRegs.add(new XDB::RegisterInfo("EVDSQ", EVDSQ, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", EVDSQ_PTR_WE, EVDSQ_PTR,
                           "WE", EVDSQ_OPC_WE, 0xfff, 0));
            myRegs.add(new XDB::RegisterInfo("EVGEN", EVGEN, 0, 0xb1ffff),
                       new XDB::RWBitControl(
                           "WE", EVGEN_DONE_WE, EVGEN_DONE,
                           "WE", EVGEN_EV_WE, 0xffff, 0));
            myRegs.add(new XDB::RegisterInfo("EVMAP", EVMAP, 0, 0x1f1ff70f),
                       new XDB::RWBitControl(
                           "WE", EVMAP_PTR_WE, 0x18000000,
                           "WE", EVMAP_OPID_WE, 0x0,
                           "WE", EVMAP_EV_WE, EVMAP_EV, 0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR", JTAG_CSR, 0, 0x703f7),
                       new XDB::RWBitControl(
                           "RC", JTAG_CSR_RD1_ERR, JTAG_CSR_RD1_ERR,
                           "RC", JTAG_CSR_RD0_ERR, JTAG_CSR_RD0_ERR,
                           "RC", JTAG_CSR_WR_ERR, JTAG_CSR_WR_ERR,
                           "WE", JTAG_CSR_GLBL_WE, 0x180,
                           "WE", JTAG_CSR_PORT_WE, 0x30,
                           "WE", JTAG_CSR_SPEED_WE, JTAG_CSR_SPEED, 0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0", JTAG_RD0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1", JTAG_RD1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR", JTAG_WR, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL", SBUS_CTL, 0, 0x8000f4ffL),
                       new XDB::RWBitControl(
                           "W", SBUS_CTL_RST, SBUS_CTL_RST,
                           "WE", SBUS_CTL_ST_DSQ_WE, SBUS_CTL_ST_DSQ,
                           "WE", SBUS_CTL_ST_STP_WE, SBUS_CTL_ST_STP,
                           "WE", SBUS_CTL_EEVL_WE, SBUS_CTL_EEVL,
                           "WE", SBUS_CTL_TMO_WE, SBUS_CTL_TMO, 0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT", SBUS_STAT, 0, 0x4f),
                       new XDB::RWBitControl(
                           "RC", SBUS_STAT_RD_TO, SBUS_STAT_RD_TO,
                           "RC", SBUS_STAT_P0_TO, SBUS_STAT_P0_TO,
                           "RC", SBUS_STAT_SB_TO, SBUS_STAT_SB_TO,
                           "RC", SBUS_STAT_LFSR_ERR, SBUS_STAT_LFSR_ERR,
                           "RC", SBUS_STAT_SB_OFF, SBUS_STAT_SB_OFF, 0));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSR", SEG_LFSR, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSRU", SEG_LFSRU, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL", SEG_STATL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU", SEG_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR", STP_CSR, 0, 0x7dff),
                       new XDB::RWBitControl(
                           "RC", STP_CSR_RD_ERR, STP_CSR_RD_ERR,
                           "RC", STP_CSR_P0_ERR, STP_CSR_P0_ERR,
                           "RC", STP_CSR_SQ_ERR, STP_CSR_SQ_ERR,
                           "WE", STP_CSR_EN_WE, STP_CSR_EN,
                           "WE", STP_CSR_TSZ_WE, STP_CSR_TSZ, 0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR", STP_INSTR, 0, 0xffffffffL),
                       new XDB::MemHydrant(512,STP_INSTR_P,STP_INSTR_P_ADR));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P", STP_INSTR_P, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xffffffffL));
            return tbl;
        }
#endif // INSTALL_REGTABLE
      } // End CPIN
      namespace HBDIG { 
     // Begin Module CPI_SegIF_HBDIG_Pg0
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::EVRGEN
        const XDB::REG_ADDR_TYPE EVRGEN = 0xe0;
        const XDB::REG_MASK_TYPE EVRGEN_FLDBG = 0x1000000;
        const int EVRGEN_FLDBG_OFFSET = 24;
        const XDB::REG_MASK_TYPE EVRGEN_DONE_WE = 0x800000;
        const int EVRGEN_DONE_WE_OFFSET = 23;
        const int EVRGEN_DONE_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_DONE = 0x300000;
        const int EVRGEN_DONE_OFFSET = 20;
        const int EVRGEN_DONE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_EV_WE = 0x10000;
        const int EVRGEN_EV_WE_OFFSET = 16;
        const int EVRGEN_EV_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_LEV = 0xff00;
        const int EVRGEN_LEV_OFFSET = 8;
        const int EVRGEN_LEV_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRGEN_EV = 0xff;
        const int EVRGEN_EV_OFFSET = 0;
        const int EVRGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::EVRDBG
        const XDB::REG_ADDR_TYPE EVRDBG = 0xe4;
        const XDB::REG_MASK_TYPE EVRDBG_ALGN_EN = 0x80000000L;
        const int EVRDBG_ALGN_EN_OFFSET = 31;
        const int EVRDBG_ALGN_EN_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_FRC_WE = 0x40000000;
        const int EVRDBG_FRC_WE_OFFSET = 30;
        const XDB::REG_MASK_TYPE EVRDBG_FRC = 0x20000000;
        const int EVRDBG_FRC_OFFSET = 29;
        const int EVRDBG_FRC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_XDAT = 0x1f800000;
        const int EVRDBG_XDAT_OFFSET = 23;
        const XDB::REG_MASK_TYPE EVRDBG_FAIL = 0x300000;
        const int EVRDBG_FAIL_OFFSET = 20;
        const int EVRDBG_FAIL_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_OPC = 0xf0000;
        const int EVRDBG_OPC_OFFSET = 16;
        const int EVRDBG_OPC_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_OPR = 0xff00;
        const int EVRDBG_OPR_OFFSET = 8;
        const int EVRDBG_OPR_RESET = 0x0;
        const XDB::REG_MASK_TYPE EVRDBG_EV = 0xff;
        const int EVRDBG_EV_OFFSET = 0;
        const int EVRDBG_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::SBUS_LFSR
        const XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        const XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffffL;
        const int SBUS_LFSR_SEED_OFFSET = 0;
        const int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::SBUS_LFSRU
        const XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        const XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffffL;
        const int SBUS_LFSRU_SEED_OFFSET = 0;
        const int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::RSRC_MSK
        const XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        const XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffffL;
        const int RSRC_MSK_DATA_OFFSET = 0;
        const int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::RSRC_MSK_P
        const XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        const int RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        const int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        const int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0x3ff00;
        const int RSRC_MSK_P_MAXR_OFFSET = 8;
        const int RSRC_MSK_P_MAXR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x80;
        const int RSRC_MSK_P_CLR_OFFSET = 7;
        const int RSRC_MSK_P_CLR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x40;
        const int RSRC_MSK_P_ADR_WE_OFFSET = 6;
        const int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x3f;
        const int RSRC_MSK_P_ADR_OFFSET = 0;
        const int RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::FPGA_DIAG
        const XDB::REG_ADDR_TYPE FPGA_DIAG = 0xf8;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B3 = 0xff000000L;
        const int FPGA_DIAG_B3_OFFSET = 24;
        const int FPGA_DIAG_B3_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B2 = 0xff0000;
        const int FPGA_DIAG_B2_OFFSET = 16;
        const int FPGA_DIAG_B2_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        const int FPGA_DIAG_B1_OFFSET = 8;
        const int FPGA_DIAG_B1_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        const int FPGA_DIAG_N1_OFFSET = 4;
        const int FPGA_DIAG_N1_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        const int FPGA_DIAG_N0_OFFSET = 0;
        const int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegIF_HBDIG_Pg0_rev0::FPGA_REV
        const XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        const XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        const int FPGA_REV_MAJOR_OFFSET = 16;
        const XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        const int FPGA_REV_MINOR_OFFSET = 8;
        const XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        const int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegIF_HBDIG_Pg0
      // Begin Module GLB
        // Definitions for GLB_GLB::STAT
        const XDB::REG_ADDR_TYPE STAT = 0x100;
        const XDB::REG_MASK_TYPE STAT_LOCK_LS_ERR = 0x800000;
        const int STAT_LOCK_LS_ERR_OFFSET = 23;
        const XDB::REG_MASK_TYPE STAT_LOCK_HS_ERR = 0x400000;
        const int STAT_LOCK_HS_ERR_OFFSET = 22;
        const XDB::REG_MASK_TYPE STAT_OVR1 = 0x200000;
        const int STAT_OVR1_OFFSET = 21;
        const XDB::REG_MASK_TYPE STAT_OVR0 = 0x100000;
        const int STAT_OVR0_OFFSET = 20;
        const XDB::REG_MASK_TYPE STAT_MEM_OU = 0x80000;
        const int STAT_MEM_OU_OFFSET = 19;
        const XDB::REG_MASK_TYPE STAT_BIST_ER = 0x40000;
        const int STAT_BIST_ER_OFFSET = 18;
        const XDB::REG_MASK_TYPE STAT_CPU_ERR = 0x20000;
        const int STAT_CPU_ERR_OFFSET = 17;
        const XDB::REG_MASK_TYPE STAT_LOCK_ERR = 0x10000;
        const int STAT_LOCK_ERR_OFFSET = 16;
        const XDB::REG_MASK_TYPE STAT_CPUEMPTY_N = 0x800;
        const int STAT_CPUEMPTY_N_OFFSET = 11;
        const XDB::REG_MASK_TYPE STAT_UTPEMPTY_N = 0x400;
        const int STAT_UTPEMPTY_N_OFFSET = 10;
        const XDB::REG_MASK_TYPE STAT_STRT1 = 0x200;
        const int STAT_STRT1_OFFSET = 9;
        const XDB::REG_MASK_TYPE STAT_STRT0 = 0x100;
        const int STAT_STRT0_OFFSET = 8;
        const XDB::REG_MASK_TYPE STAT_DSP1_CUR = 0xc0;
        const int STAT_DSP1_CUR_OFFSET = 6;
        const XDB::REG_MASK_TYPE STAT_DSP0_CUR = 0x30;
        const int STAT_DSP0_CUR_OFFSET = 4;
        const XDB::REG_MASK_TYPE STAT_DDR_BUSY = 0x8;
        const int STAT_DDR_BUSY_OFFSET = 3;
        const XDB::REG_MASK_TYPE STAT_BIST_BUSY = 0x4;
        const int STAT_BIST_BUSY_OFFSET = 2;
        const XDB::REG_MASK_TYPE STAT_REL_BUSY = 0x2;
        const int STAT_REL_BUSY_OFFSET = 1;
        const int STAT_REL_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE STAT_DDS_BUSY = 0x1;
        const int STAT_DDS_BUSY_OFFSET = 0;
        const int STAT_DDS_BUSY_RESET = 0x0;
        // Definitions for GLB_GLB::RST
        const XDB::REG_ADDR_TYPE RST = 0x104;
        const XDB::REG_MASK_TYPE RST_DSP_CLK_ENA_WE = 0x8;
        const int RST_DSP_CLK_ENA_WE_OFFSET = 3;
        const int RST_DSP_CLK_ENA_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE RST_DSP_CLK_ENA = 0x4;
        const int RST_DSP_CLK_ENA_OFFSET = 2;
        const int RST_DSP_CLK_ENA_RESET = 0x0;
        const XDB::REG_MASK_TYPE RST_MEM = 0x2;
        const int RST_MEM_OFFSET = 1;
        const int RST_MEM_RESET = 0x0;
        // Definitions for GLB_GLB::SLV
        const XDB::REG_ADDR_TYPE SLV = 0x108;
        const XDB::REG_MASK_TYPE SLV_FPGASLV_WE = 0x20;
        const int SLV_FPGASLV_WE_OFFSET = 5;
        const int SLV_FPGASLV_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLV_FPGASLV = 0x10;
        const int SLV_FPGASLV_OFFSET = 4;
        const int SLV_FPGASLV_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLV_CH1TRG_WE = 0x2;
        const int SLV_CH1TRG_WE_OFFSET = 1;
        const int SLV_CH1TRG_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE SLV_CH1TRG = 0x1;
        const int SLV_CH1TRG_OFFSET = 0;
        const int SLV_CH1TRG_RESET = 0x0;
      // End Module GLB
      // Begin Module DDS
        // Definitions for DDS_DDS::DDSCSR
        const XDB::REG_ADDR_TYPE DDSCSR = 0x200;
        const XDB::REG_MASK_TYPE DDSCSR_BSYM = 0x8;
        const int DDSCSR_BSYM_OFFSET = 3;
        const int DDSCSR_BSYM_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDSCSR_RST = 0x4;
        const int DDSCSR_RST_OFFSET = 2;
        const int DDSCSR_RST_RESET = 0x0;
        // Definitions for DDS_DDS::DDSINST
        const XDB::REG_ADDR_TYPE DDSINST = 0x204;
        const XDB::REG_MASK_TYPE DDSINST_INST_WE = 0x100;
        const int DDSINST_INST_WE_OFFSET = 8;
        const int DDSINST_INST_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDSINST_RW = 0x80;
        const int DDSINST_RW_OFFSET = 7;
        const int DDSINST_RW_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDSINST_INST = 0x7f;
        const int DDSINST_INST_OFFSET = 0;
        const int DDSINST_INST_RESET = 0x0;
        // Definitions for DDS_DDS::DDSDAT0
        const XDB::REG_ADDR_TYPE DDSDAT0 = 0x208;
        const XDB::REG_MASK_TYPE DDSDAT0_DAT = 0xffffffffL;
        const int DDSDAT0_DAT_OFFSET = 0;
        const int DDSDAT0_DAT_RESET = 0x0;
        // Definitions for DDS_DDS::DDSDAT1
        const XDB::REG_ADDR_TYPE DDSDAT1 = 0x20c;
        const XDB::REG_MASK_TYPE DDSDAT1_DAT = 0xffffffffL;
        const int DDSDAT1_DAT_OFFSET = 0;
        const int DDSDAT1_DAT_RESET = 0x0;
        // Definitions for DDS_DDS::DDSSW
        const XDB::REG_ADDR_TYPE DDSSW = 0x210;
        const XDB::REG_MASK_TYPE DDSSW_SW_WE = 0x400;
        const int DDSSW_SW_WE_OFFSET = 10;
        const XDB::REG_MASK_TYPE DDSSW_SW = 0x3ff;
        const int DDSSW_SW_OFFSET = 0;
        const int DDSSW_SW_RESET = 0x100;
        // Definitions for DDS_DDS::DDS_DEL
        const XDB::REG_ADDR_TYPE DDS_DEL = 0x214;
        const XDB::REG_MASK_TYPE DDS_DEL_DEL_WE = 0x8000;
        const int DDS_DEL_DEL_WE_OFFSET = 15;
        const XDB::REG_MASK_TYPE DDS_DEL_DEL = 0x7fff;
        const int DDS_DEL_DEL_OFFSET = 0;
        const int DDS_DEL_DEL_RESET = 0x0;
      // End Module DDS
      // Begin Module REL
        // Definitions for REL_REL::REL_CSR
        const XDB::REG_ADDR_TYPE REL_CSR = 0x300;
        XDB__REG_STRING_TYPE  REL_CSR_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE REL_CSR_BSY_CHN = 0x2;
        const int REL_CSR_BSY_CHN_OFFSET = 1;
        const int REL_CSR_BSY_CHN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CSR_BSY_GBL = 0x1;
        const int REL_CSR_BSY_GBL_OFFSET = 0;
        const int REL_CSR_BSY_GBL_RESET = 0x0;
        // Definitions for REL_REL::REL_CHN
        const XDB::REG_ADDR_TYPE REL_CHN = 0x304;
        XDB__REG_STRING_TYPE  REL_CHN_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE REL_CHN_ADC_CPL_SEL_WE = 0x2000000;
        const int REL_CHN_ADC_CPL_SEL_WE_OFFSET = 25;
        const int REL_CHN_ADC_CPL_SEL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_TP = 0x1000000;
        const int REL_CHN_ADC_400_TP_OFFSET = 24;
        const int REL_CHN_ADC_400_TP_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_SE = 0x800000;
        const int REL_CHN_ADC_400_SE_OFFSET = 23;
        const int REL_CHN_ADC_400_SE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_DC_CPL = 0x400000;
        const int REL_CHN_ADC_400_DC_CPL_OFFSET = 22;
        const int REL_CHN_ADC_400_DC_CPL_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_TP = 0x200000;
        const int REL_CHN_ADC_250_TP_OFFSET = 21;
        const int REL_CHN_ADC_250_TP_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_SE = 0x100000;
        const int REL_CHN_ADC_250_SE_OFFSET = 20;
        const int REL_CHN_ADC_250_SE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_DC_CPL = 0x80000;
        const int REL_CHN_ADC_250_DC_CPL_OFFSET = 19;
        const int REL_CHN_ADC_250_DC_CPL_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_SEL_WE = 0x40000;
        const int REL_CHN_ADC_SEL_WE_OFFSET = 18;
        const int REL_CHN_ADC_SEL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_XFRM_OUTN = 0x20000;
        const int REL_CHN_ADC_400_XFRM_OUTN_OFFSET = 17;
        const int REL_CHN_ADC_400_XFRM_OUTN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_XFRM_OUTP = 0x10000;
        const int REL_CHN_ADC_400_XFRM_OUTP_OFFSET = 16;
        const int REL_CHN_ADC_400_XFRM_OUTP_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_400_XFRM_IN = 0x8000;
        const int REL_CHN_ADC_400_XFRM_IN_OFFSET = 15;
        const int REL_CHN_ADC_400_XFRM_IN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_XFRM_OUTN = 0x4000;
        const int REL_CHN_ADC_250_XFRM_OUTN_OFFSET = 14;
        const int REL_CHN_ADC_250_XFRM_OUTN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_XFRM_OUTP = 0x2000;
        const int REL_CHN_ADC_250_XFRM_OUTP_OFFSET = 13;
        const int REL_CHN_ADC_250_XFRM_OUTP_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_ADC_250_XFRM_IN = 0x1000;
        const int REL_CHN_ADC_250_XFRM_IN_OFFSET = 12;
        const int REL_CHN_ADC_250_XFRM_IN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_NF_FLTR_WE = 0x800;
        const int REL_CHN_NF_FLTR_WE_OFFSET = 11;
        const int REL_CHN_NF_FLTR_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_NF_FLTR_OUT = 0x400;
        const int REL_CHN_NF_FLTR_OUT_OFFSET = 10;
        const int REL_CHN_NF_FLTR_OUT_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_NF_FLTR_IN = 0x200;
        const int REL_CHN_NF_FLTR_IN_OFFSET = 9;
        const int REL_CHN_NF_FLTR_IN_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_NF_FLTR_BYP = 0x100;
        const int REL_CHN_NF_FLTR_BYP_OFFSET = 8;
        const int REL_CHN_NF_FLTR_BYP_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFCD_WE = 0x80;
        const int REL_CHN_COAX_IFCD_WE_OFFSET = 7;
        const int REL_CHN_COAX_IFCD_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_CD_COM = 0x40;
        const int REL_CHN_COAX_CD_COM_OFFSET = 6;
        const int REL_CHN_COAX_CD_COM_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFD = 0x20;
        const int REL_CHN_COAX_IFD_OFFSET = 5;
        const int REL_CHN_COAX_IFD_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFC = 0x10;
        const int REL_CHN_COAX_IFC_OFFSET = 4;
        const int REL_CHN_COAX_IFC_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFAB_WE = 0x8;
        const int REL_CHN_COAX_IFAB_WE_OFFSET = 3;
        const int REL_CHN_COAX_IFAB_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFAB_COM = 0x4;
        const int REL_CHN_COAX_IFAB_COM_OFFSET = 2;
        const int REL_CHN_COAX_IFAB_COM_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFB = 0x2;
        const int REL_CHN_COAX_IFB_OFFSET = 1;
        const int REL_CHN_COAX_IFB_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_CHN_COAX_IFA = 0x1;
        const int REL_CHN_COAX_IFA_OFFSET = 0;
        const int REL_CHN_COAX_IFA_RESET = 0x0;
        // Definitions for REL_REL::REL_GBL
        const XDB::REG_ADDR_TYPE REL_GBL = 0x308;
        const XDB::REG_MASK_TYPE REL_GBL_COAX_CALAB_WE = 0x8;
        const int REL_GBL_COAX_CALAB_WE_OFFSET = 3;
        const int REL_GBL_COAX_CALAB_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_GBL_COAX_CAL_COM = 0x4;
        const int REL_GBL_COAX_CAL_COM_OFFSET = 2;
        const int REL_GBL_COAX_CAL_COM_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_GBL_COAX_CALB = 0x2;
        const int REL_GBL_COAX_CALB_OFFSET = 1;
        const int REL_GBL_COAX_CALB_RESET = 0x0;
        const XDB::REG_MASK_TYPE REL_GBL_COAX_CALA = 0x1;
        const int REL_GBL_COAX_CALA_OFFSET = 0;
        const int REL_GBL_COAX_CALA_RESET = 0x0;
        // Definitions for REL_REL::REL_DLY
        const XDB::REG_ADDR_TYPE REL_DLY = 0x30c;
        const XDB::REG_MASK_TYPE REL_DLY_REL_DEL = 0xfff;
        const int REL_DLY_REL_DEL_OFFSET = 0;
        const int REL_DLY_REL_DEL_RESET = 0x32;
      // End Module REL
      // Begin Module MEM
        // Definitions for MEM_MEM::MEM_CSR
        const XDB::REG_ADDR_TYPE MEM_CSR = 0x400;
        XDB__REG_STRING_TYPE  MEM_CSR_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE MEM_CSR_RSTCPU = 0x80000000L;
        const int MEM_CSR_RSTCPU_OFFSET = 31;
        const XDB::REG_MASK_TYPE MEM_CSR_RSTUTP = 0x40000000;
        const int MEM_CSR_RSTUTP_OFFSET = 30;
        const XDB::REG_MASK_TYPE MEM_CSR_BIST_ER = 0x20000000;
        const int MEM_CSR_BIST_ER_OFFSET = 29;
        const XDB::REG_MASK_TYPE MEM_CSR_CPU_ERR = 0x10000000;
        const int MEM_CSR_CPU_ERR_OFFSET = 28;
        const XDB::REG_MASK_TYPE MEM_CSR_CCEMP_N = 0x400000;
        const int MEM_CSR_CCEMP_N_OFFSET = 22;
        const int MEM_CSR_CCEMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CCUND = 0x200000;
        const int MEM_CSR_CCUND_OFFSET = 21;
        const int MEM_CSR_CCUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CCOVF = 0x100000;
        const int MEM_CSR_CCOVF_OFFSET = 20;
        const int MEM_CSR_CCOVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CREMP_N = 0x40000;
        const int MEM_CSR_CREMP_N_OFFSET = 18;
        const int MEM_CSR_CREMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CRUND = 0x20000;
        const int MEM_CSR_CRUND_OFFSET = 17;
        const int MEM_CSR_CRUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CROVF = 0x10000;
        const int MEM_CSR_CROVF_OFFSET = 16;
        const int MEM_CSR_CROVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CFEMP_N = 0x4000;
        const int MEM_CSR_CFEMP_N_OFFSET = 14;
        const int MEM_CSR_CFEMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CFUND = 0x2000;
        const int MEM_CSR_CFUND_OFFSET = 13;
        const int MEM_CSR_CFUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_CFOVF = 0x1000;
        const int MEM_CSR_CFOVF_OFFSET = 12;
        const int MEM_CSR_CFOVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_WFEMP_N = 0x400;
        const int MEM_CSR_WFEMP_N_OFFSET = 10;
        const int MEM_CSR_WFEMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_WFUND = 0x200;
        const int MEM_CSR_WFUND_OFFSET = 9;
        const int MEM_CSR_WFUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_WFOVF = 0x100;
        const int MEM_CSR_WFOVF_OFFSET = 8;
        const int MEM_CSR_WFOVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_RFEMP_N = 0x40;
        const int MEM_CSR_RFEMP_N_OFFSET = 6;
        const int MEM_CSR_RFEMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_RFUND = 0x20;
        const int MEM_CSR_RFUND_OFFSET = 5;
        const int MEM_CSR_RFUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_RFOVF = 0x10;
        const int MEM_CSR_RFOVF_OFFSET = 4;
        const int MEM_CSR_RFOVF_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_AFEMP_N = 0x4;
        const int MEM_CSR_AFEMP_N_OFFSET = 2;
        const int MEM_CSR_AFEMP_N_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_AFUND = 0x2;
        const int MEM_CSR_AFUND_OFFSET = 1;
        const int MEM_CSR_AFUND_RESET = 0x0;
        const XDB::REG_MASK_TYPE MEM_CSR_AFOVF = 0x1;
        const int MEM_CSR_AFOVF_OFFSET = 0;
        const int MEM_CSR_AFOVF_RESET = 0x0;
        // Definitions for MEM_MEM::MEMDAT_P
        const XDB::REG_ADDR_TYPE MEMDAT_P = 0x404;
        const XDB::REG_MASK_TYPE MEMDAT_P_ADR = 0x7ffffff;
        const int MEMDAT_P_ADR_OFFSET = 0;
        const int MEMDAT_P_ADR_RESET = 0x0;
        // Definitions for MEM_MEM::MEMDAT
        const XDB::REG_ADDR_TYPE MEMDAT = 0x408;
        const XDB::REG_MASK_TYPE MEMDAT_DAT = 0xffffffffL;
        const int MEMDAT_DAT_OFFSET = 0;
        // Definitions for MEM_MEM::MEM_DBG
        const XDB::REG_ADDR_TYPE MEM_DBG = 0x410;
        const XDB::REG_MASK_TYPE MEM_DBG_ARB_SM = 0xf00;
        const int MEM_DBG_ARB_SM_OFFSET = 8;
        const XDB::REG_MASK_TYPE MEM_DBG_UTP_SM = 0xf;
        const int MEM_DBG_UTP_SM_OFFSET = 0;
        // Definitions for MEM_MEM::DDR_BIST_CSR
        const XDB::REG_ADDR_TYPE DDR_BIST_CSR = 0x414;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR_WE = 0x200;
        const int DDR_BIST_CSR_EDAT_PTR_WE_OFFSET = 9;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR = 0x1e0;
        const int DDR_BIST_CSR_EDAT_PTR_OFFSET = 5;
        const int DDR_BIST_CSR_EDAT_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_ERR = 0x10;
        const int DDR_BIST_CSR_ERR_OFFSET = 4;
        const int DDR_BIST_CSR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL_WE = 0x8;
        const int DDR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        const int DDR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL = 0x6;
        const int DDR_BIST_CSR_DAT_SEL_OFFSET = 1;
        const int DDR_BIST_CSR_DAT_SEL_RESET = 0x0;
        const XDB::REG_MASK_TYPE DDR_BIST_CSR_START = 0x1;
        const int DDR_BIST_CSR_START_OFFSET = 0;
        const int DDR_BIST_CSR_START_RESET = 0x1;
        // Definitions for MEM_MEM::DDR_BIST_DPTH
        const XDB::REG_ADDR_TYPE DDR_BIST_DPTH = 0x418;
        const XDB::REG_MASK_TYPE DDR_BIST_DPTH_DEPTH = 0x3fffffff;
        const int DDR_BIST_DPTH_DEPTH_OFFSET = 0;
        const int DDR_BIST_DPTH_DEPTH_RESET = 0x3ffffff0;
        // Definitions for MEM_MEM::DDR_BIST_EADR
        const XDB::REG_ADDR_TYPE DDR_BIST_EADR = 0x41c;
        const XDB::REG_MASK_TYPE DDR_BIST_EADR_ADDR = 0x3fffffff;
        const int DDR_BIST_EADR_ADDR_OFFSET = 0;
        const int DDR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for MEM_MEM::DDR_BIST_EDAT
        const XDB::REG_ADDR_TYPE DDR_BIST_EDAT = 0x420;
        const XDB::REG_MASK_TYPE DDR_BIST_EDAT_BITS = 0xffffffffL;
        const int DDR_BIST_EDAT_BITS_OFFSET = 0;
        const int DDR_BIST_EDAT_BITS_RESET = 0x0;
      // End Module MEM
      // Begin Module DSP
        // Definitions for DSP_DSP::DSP_CSR
        const XDB::REG_ADDR_TYPE DSP_CSR = 0x500;
        XDB__REG_STRING_TYPE  DSP_CSR_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE DSP_CSR_CUR = 0x30;
        const int DSP_CSR_CUR_OFFSET = 4;
        const int DSP_CSR_CUR_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSP_CSR_STRT = 0x2;
        const int DSP_CSR_STRT_OFFSET = 1;
        const int DSP_CSR_STRT_RESET = 0x0;
        const XDB::REG_MASK_TYPE DSP_CSR_OVR = 0x1;
        const int DSP_CSR_OVR_OFFSET = 0;
        const int DSP_CSR_OVR_RESET = 0x0;
        // Definitions for DSP_DSP::DSP_DBG
        const XDB::REG_ADDR_TYPE DSP_DBG = 0x504;
        XDB__REG_STRING_TYPE  DSP_DBG_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE DSP_DBG_ADC_SM = 0xf0000;
        const int DSP_DBG_ADC_SM_OFFSET = 16;
        const XDB::REG_MASK_TYPE DSP_DBG_CUR_TRG = 0xffff;
        const int DSP_DBG_CUR_TRG_OFFSET = 0;
        // Definitions for DSP_DSP::SYNC
        const XDB::REG_ADDR_TYPE SYNC = 0x508;
        XDB__REG_STRING_TYPE  SYNC_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE SYNC_STOP_WE = 0x20;
        const int SYNC_STOP_WE_OFFSET = 5;
        const XDB::REG_MASK_TYPE SYNC_STOP = 0x10;
        const int SYNC_STOP_OFFSET = 4;
        const int SYNC_STOP_RESET = 0x0;
        const XDB::REG_MASK_TYPE SYNC_START_WE = 0x8;
        const int SYNC_START_WE_OFFSET = 3;
        const XDB::REG_MASK_TYPE SYNC_START = 0x4;
        const int SYNC_START_OFFSET = 2;
        const int SYNC_START_RESET = 0x0;
        const XDB::REG_MASK_TYPE SYNC_ARM_WE = 0x2;
        const int SYNC_ARM_WE_OFFSET = 1;
        const XDB::REG_MASK_TYPE SYNC_ARM = 0x1;
        const int SYNC_ARM_OFFSET = 0;
        const int SYNC_ARM_RESET = 0x0;
        // Definitions for DSP_DSP::CPU
        const XDB::REG_ADDR_TYPE CPU = 0x50c;
        XDB__REG_STRING_TYPE  CPU_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE CPU_TRG_WE = 0x4;
        const int CPU_TRG_WE_OFFSET = 2;
        const XDB::REG_MASK_TYPE CPU_TRG = 0x3;
        const int CPU_TRG_OFFSET = 0;
        const int CPU_TRG_RESET = 0x0;
        // Definitions for DSP_DSP::SMP_LEN
        const XDB::REG_ADDR_TYPE SMP_LEN = 0x510;
        XDB__REG_STRING_TYPE  SMP_LEN_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE SMP_LEN_LEN = 0xfffffff;
        const int SMP_LEN_LEN_OFFSET = 0;
        const int SMP_LEN_LEN_RESET = 0x800;
        // Definitions for DSP_DSP::SMP_ADR
        const XDB::REG_ADDR_TYPE SMP_ADR = 0x514;
        XDB__REG_STRING_TYPE  SMP_ADR_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE SMP_ADR_ADR = 0x7ffffff;
        const int SMP_ADR_ADR_OFFSET = 0;
        const int SMP_ADR_ADR_RESET = 0x0;
        // Definitions for DSP_DSP::LOOP_CNT
        const XDB::REG_ADDR_TYPE LOOP_CNT = 0x518;
        XDB__REG_STRING_TYPE  LOOP_CNT_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE LOOP_CNT_CNT = 0xffff;
        const int LOOP_CNT_CNT_OFFSET = 0;
        const int LOOP_CNT_CNT_RESET = 0x1;
        // Definitions for DSP_DSP::NUM_AVG
        const XDB::REG_ADDR_TYPE NUM_AVG = 0x51c;
        XDB__REG_STRING_TYPE  NUM_AVG_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE NUM_AVG_DAT = 0x3ff;
        const int NUM_AVG_DAT_OFFSET = 0;
        const int NUM_AVG_DAT_RESET = 0x0;
        // Definitions for DSP_DSP::TUNE_L
        const XDB::REG_ADDR_TYPE TUNE_L = 0x520;
        XDB__REG_STRING_TYPE  TUNE_L_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE TUNE_L_DATL = 0xffffffffL;
        const int TUNE_L_DATL_OFFSET = 0;
        const int TUNE_L_DATL_RESET = 0x0;
        // Definitions for DSP_DSP::TUNE_H
        const XDB::REG_ADDR_TYPE TUNE_H = 0x524;
        XDB__REG_STRING_TYPE  TUNE_H_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE TUNE_H_DATH = 0xffff;
        const int TUNE_H_DATH_OFFSET = 0;
        const int TUNE_H_DATH_RESET = 0x0;
        // Definitions for DSP_DSP::UTP_TRIG
        const XDB::REG_ADDR_TYPE UTP_TRIG = 0x528;
        XDB__REG_STRING_TYPE  UTP_TRIG_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE UTP_TRIG_ENA_WE = 0x80000000L;
        const int UTP_TRIG_ENA_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE UTP_TRIG_ENA = 0x40000000;
        const int UTP_TRIG_ENA_OFFSET = 30;
        const int UTP_TRIG_ENA_RESET = 0x0;
        const XDB::REG_MASK_TYPE UTP_TRIG_CNT_WE = 0x10000000;
        const int UTP_TRIG_CNT_WE_OFFSET = 28;
        const XDB::REG_MASK_TYPE UTP_TRIG_CNT = 0xfffffff;
        const int UTP_TRIG_CNT_OFFSET = 0;
        const int UTP_TRIG_CNT_RESET = 0x0;
        // Definitions for DSP_DSP::TRG_DEL
        const XDB::REG_ADDR_TYPE TRG_DEL = 0x548;
        XDB__REG_STRING_TYPE  TRG_DEL_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE TRG_DEL_NEG_WE = 0x80000000L;
        const int TRG_DEL_NEG_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE TRG_DEL_NEG = 0x7fe00000;
        const int TRG_DEL_NEG_OFFSET = 21;
        const int TRG_DEL_NEG_RESET = 0x0;
        const XDB::REG_MASK_TYPE TRG_DEL_POS_WE = 0x100000;
        const int TRG_DEL_POS_WE_OFFSET = 20;
        const XDB::REG_MASK_TYPE TRG_DEL_POS = 0xfffff;
        const int TRG_DEL_POS_OFFSET = 0;
        const int TRG_DEL_POS_RESET = 0x0;
        // Definitions for DSP_DSP::GLBLMODE
        const XDB::REG_ADDR_TYPE GLBLMODE = 0x52c;
        const XDB::REG_MASK_TYPE GLBLMODE_PRND_UTP_OFF_WE = 0x80000000L;
        const int GLBLMODE_PRND_UTP_OFF_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE GLBLMODE_PRND_UTP_OFF = 0x40000000;
        const int GLBLMODE_PRND_UTP_OFF_OFFSET = 30;
        const int GLBLMODE_PRND_UTP_OFF_RESET = 0x0;
        const XDB::REG_MASK_TYPE GLBLMODE_PRND_DEYE_OFF_WE = 0x20000000;
        const int GLBLMODE_PRND_DEYE_OFF_WE_OFFSET = 29;
        const XDB::REG_MASK_TYPE GLBLMODE_PRND_DEYE_OFF = 0x10000000;
        const int GLBLMODE_PRND_DEYE_OFF_OFFSET = 28;
        const int GLBLMODE_PRND_DEYE_OFF_RESET = 0x0;
        const XDB::REG_MASK_TYPE GLBLMODE_ADCLS_PWD_WE = 0x40000;
        const int GLBLMODE_ADCLS_PWD_WE_OFFSET = 18;
        const XDB::REG_MASK_TYPE GLBLMODE_ADCLS_PWD = 0x30000;
        const int GLBLMODE_ADCLS_PWD_OFFSET = 16;
        const int GLBLMODE_ADCLS_PWD_RESET = 0x3;
        const XDB::REG_MASK_TYPE GLBLMODE_ADC400_WE = 0x2000;
        const int GLBLMODE_ADC400_WE_OFFSET = 13;
        const XDB::REG_MASK_TYPE GLBLMODE_ADC400 = 0x1000;
        const int GLBLMODE_ADC400_OFFSET = 12;
        const int GLBLMODE_ADC400_RESET = 0x0;
        const XDB::REG_MASK_TYPE GLBLMODE_DEC_WE = 0x100;
        const int GLBLMODE_DEC_WE_OFFSET = 8;
        const XDB::REG_MASK_TYPE GLBLMODE_DEC = 0xf0;
        const int GLBLMODE_DEC_OFFSET = 4;
        const int GLBLMODE_DEC_RESET = 0x0;
        const XDB::REG_MASK_TYPE GLBLMODE_CPLX_WE = 0x2;
        const int GLBLMODE_CPLX_WE_OFFSET = 1;
        const XDB::REG_MASK_TYPE GLBLMODE_CPLX = 0x1;
        const int GLBLMODE_CPLX_OFFSET = 0;
        const int GLBLMODE_CPLX_RESET = 0x0;
        // Definitions for DSP_DSP::ADCSPI_CSR
        const XDB::REG_ADDR_TYPE ADCSPI_CSR = 0x530;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_BUSY = 0x80000000L;
        const int ADCSPI_CSR_BUSY_OFFSET = 31;
        const int ADCSPI_CSR_BUSY_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_SM = 0x7000000;
        const int ADCSPI_CSR_SM_OFFSET = 24;
        const int ADCSPI_CSR_SM_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_RD_PTR = 0xc00000;
        const int ADCSPI_CSR_RD_PTR_OFFSET = 22;
        const int ADCSPI_CSR_RD_PTR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_RD_ERR = 0x20000;
        const int ADCSPI_CSR_RD_ERR_OFFSET = 17;
        const int ADCSPI_CSR_RD_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_WR_ERR = 0x10000;
        const int ADCSPI_CSR_WR_ERR_OFFSET = 16;
        const int ADCSPI_CSR_WR_ERR_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_MODE = 0x600;
        const int ADCSPI_CSR_MODE_OFFSET = 9;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_GLBL_WE = 0x100;
        const int ADCSPI_CSR_GLBL_WE_OFFSET = 8;
        const int ADCSPI_CSR_GLBL_WE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_GLBL_OE = 0x80;
        const int ADCSPI_CSR_GLBL_OE_OFFSET = 7;
        const int ADCSPI_CSR_GLBL_OE_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_PORT_WE = 0x40;
        const int ADCSPI_CSR_PORT_WE_OFFSET = 6;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_PORT = 0x10;
        const int ADCSPI_CSR_PORT_OFFSET = 4;
        const int ADCSPI_CSR_PORT_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_CSR_SPEED = 0x3;
        const int ADCSPI_CSR_SPEED_OFFSET = 0;
        // Definitions for DSP_DSP::ADCSPI_WR
        const XDB::REG_ADDR_TYPE ADCSPI_WR = 0x534;
        const XDB::REG_MASK_TYPE ADCSPI_WR_RD_RST = 0x8000000;
        const int ADCSPI_WR_RD_RST_OFFSET = 27;
        const int ADCSPI_WR_RD_RST_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_WR_CS = 0x4000000;
        const int ADCSPI_WR_CS_OFFSET = 26;
        const int ADCSPI_WR_CS_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_WR_SHFT_CNT = 0x3000000;
        const int ADCSPI_WR_SHFT_CNT_OFFSET = 24;
        const int ADCSPI_WR_SHFT_CNT_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_WR_BYTE2 = 0xff0000;
        const int ADCSPI_WR_BYTE2_OFFSET = 16;
        const int ADCSPI_WR_BYTE2_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_WR_BYTE1 = 0xff00;
        const int ADCSPI_WR_BYTE1_OFFSET = 8;
        const int ADCSPI_WR_BYTE1_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCSPI_WR_BYTE0 = 0xff;
        const int ADCSPI_WR_BYTE0_OFFSET = 0;
        const int ADCSPI_WR_BYTE0_RESET = 0x0;
        // Definitions for DSP_DSP::ADCSPI_RD
        const XDB::REG_ADDR_TYPE ADCSPI_RD = 0x538;
        const XDB::REG_MASK_TYPE ADCSPI_RD_DAT = 0xffffffffL;
        const int ADCSPI_RD_DAT_OFFSET = 0;
        const int ADCSPI_RD_DAT_RESET = 0x0;
        // Definitions for DSP_DSP::ADCSPI_RD_DMA
        const XDB::REG_ADDR_TYPE ADCSPI_RD_DMA = 0x53c;
        const XDB::REG_MASK_TYPE ADCSPI_RD_DMA_DAT = 0xffffffffL;
        const int ADCSPI_RD_DMA_DAT_OFFSET = 0;
        // Definitions for DSP_DSP::ADCHSCSR
        const XDB::REG_ADDR_TYPE ADCHSCSR = 0x540;
        XDB__REG_STRING_TYPE  ADCHSCSR_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE ADCHSCSR_RST_WE = 0x80000000L;
        const int ADCHSCSR_RST_WE_OFFSET = 31;
        const XDB::REG_MASK_TYPE ADCHSCSR_RST = 0x40000000;
        const int ADCHSCSR_RST_OFFSET = 30;
        const int ADCHSCSR_RST_RESET = 0x1;
        // Definitions for DSP_DSP::ADCTAP
        const XDB::REG_ADDR_TYPE ADCTAP = 0x544;
        XDB__REG_STRING_TYPE  ADCTAP_RESOURCES = "0-1";
        const XDB::REG_MASK_TYPE ADCTAP_LSDEC = 0x20000000;
        const int ADCTAP_LSDEC_OFFSET = 29;
        const int ADCTAP_LSDEC_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCTAP_LSINC = 0x10000000;
        const int ADCTAP_LSINC_OFFSET = 28;
        const int ADCTAP_LSINC_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCTAP_LSTAP_WE = 0x1000000;
        const int ADCTAP_LSTAP_WE_OFFSET = 24;
        const XDB::REG_MASK_TYPE ADCTAP_LSTAP = 0x3f0000;
        const int ADCTAP_LSTAP_OFFSET = 16;
        const int ADCTAP_LSTAP_RESET = 0x12;
        const XDB::REG_MASK_TYPE ADCTAP_HSDEC = 0x2000;
        const int ADCTAP_HSDEC_OFFSET = 13;
        const int ADCTAP_HSDEC_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCTAP_HSINC = 0x1000;
        const int ADCTAP_HSINC_OFFSET = 12;
        const int ADCTAP_HSINC_RESET = 0x0;
        const XDB::REG_MASK_TYPE ADCTAP_HSTAP_WE = 0x100;
        const int ADCTAP_HSTAP_WE_OFFSET = 8;
        const XDB::REG_MASK_TYPE ADCTAP_HSTAP = 0x1f;
        const int ADCTAP_HSTAP_OFFSET = 0;
        const int ADCTAP_HSTAP_RESET = 0x17;
        // End Module DSP
#ifdef INSTALL_REGTABLE
        XDB::RegisterTable &installRegTable(XDB::RegisterTable &tbl) {
            XDB::RegisterTable &myRegs = tbl.addLevel("HBDIG");
            // Module DDS
            myRegs.add(new XDB::RegisterInfo("DDSCSR", DDSCSR, 0, 0x4),
                       new XDB::RWBitControl(
                           "W", DDSCSR_RST, DDSCSR_RST, 0));
            myRegs.add(new XDB::RegisterInfo("DDSDAT0", DDSDAT0, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("DDSDAT1", DDSDAT1, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("DDSINST", DDSINST, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", DDSINST_INST_WE, 0xff, 0));
            myRegs.add(new XDB::RegisterInfo("DDSSW", DDSSW, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", DDSSW_SW_WE, DDSSW_SW, 0));
            myRegs.add(new XDB::RegisterInfo("DDS_DEL", DDS_DEL, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", DDS_DEL_DEL_WE, DDS_DEL_DEL, 0));
            // Module CPI_SegIF_HBDIG_Pg0
            myRegs.add(new XDB::RegisterInfo("EVRDBG", EVRDBG, 0, 0xff800000L),
                       new XDB::RWBitControl(
                           "W", EVRDBG_ALGN_EN, EVRDBG_ALGN_EN,
                           "WE", EVRDBG_FRC_WE, 0x3f800000, 0));
            myRegs.add(new XDB::RegisterInfo("EVRGEN", EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", EVRGEN_FLDBG, EVRGEN_FLDBG,
                           "WE", EVRGEN_DONE_WE, EVRGEN_DONE,
                           "WE", EVRGEN_EV_WE, 0xffff, 0));
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffffffffL),
                       new XDB::MemHydrant(8,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x3c00ff),
                       new XDB::RWBitControl(
                           "W", RSRC_MSK_P_SBUS_LFSR_SPD_WE, RSRC_MSK_P_SBUS_LFSR_SPD_WE,
                           "RC", RSRC_MSK_P_SBUS_LFSR_ERR, RSRC_MSK_P_SBUS_LFSR_ERR,
                           "W", RSRC_MSK_P_CLR, RSRC_MSK_P_CLR,
                           "WE", RSRC_MSK_P_ADR_WE, RSRC_MSK_P_ADR, 0));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffffL));
            // Module GLB
            myRegs.add(new XDB::RegisterInfo("RST", RST, 0, 0xe),
                       new XDB::RWBitControl(
                           "WE", RST_DSP_CLK_ENA_WE, RST_DSP_CLK_ENA,
                           "W", RST_MEM, RST_MEM, 0));
            myRegs.add(new XDB::RegisterInfo("SLV", SLV, 0, 0x33),
                       new XDB::RWBitControl(
                           "WE", SLV_FPGASLV_WE, SLV_FPGASLV,
                           "WE", SLV_CH1TRG_WE, SLV_CH1TRG, 0));
            myRegs.add(new XDB::RegisterInfo("STAT", STAT, 0, 0x0));
            // Module DSP
            myRegs.add(new XDB::RegisterInfo("ADCHSCSR", ADCHSCSR, "0-1", 0xc0000000L),
                       new XDB::RWBitControl(
                           "WE", ADCHSCSR_RST_WE, ADCHSCSR_RST, 0));
            myRegs.add(new XDB::RegisterInfo("ADCSPI_CSR", ADCSPI_CSR, 0, 0x301d0),
                       new XDB::RWBitControl(
                           "RC", ADCSPI_CSR_RD_ERR, ADCSPI_CSR_RD_ERR,
                           "RC", ADCSPI_CSR_WR_ERR, ADCSPI_CSR_WR_ERR,
                           "WE", ADCSPI_CSR_GLBL_WE, 0x80,
                           "WE", ADCSPI_CSR_PORT_WE, 0x10, 0));
            myRegs.add(new XDB::RegisterInfo("ADCSPI_RD", ADCSPI_RD, 0, 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("ADCSPI_RD_DMA", ADCSPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ADCSPI_WR", ADCSPI_WR, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("ADCTAP", ADCTAP, "0-1", 0x313f311f),
                       new XDB::RWBitControl(
                           "W", ADCTAP_LSDEC, ADCTAP_LSDEC,
                           "W", ADCTAP_LSINC, ADCTAP_LSINC,
                           "WE", ADCTAP_LSTAP_WE, 0x3f0000,
                           "W", ADCTAP_HSDEC, ADCTAP_HSDEC,
                           "W", ADCTAP_HSINC, ADCTAP_HSINC,
                           "WE", ADCTAP_HSTAP_WE, 0x1f, 0));
            myRegs.add(new XDB::RegisterInfo("CPU", CPU, "0-1", 0x7),
                       new XDB::RWBitControl(
                           "WE", CPU_TRG_WE, CPU_TRG,
                           "W", CPU_TRG, CPU_TRG, 0));
            myRegs.add(new XDB::RegisterInfo("DSP_CSR", DSP_CSR, "0-1", 0x3),
                       new XDB::RWBitControl(
                           "RC", DSP_CSR_STRT, DSP_CSR_STRT,
                           "RC", DSP_CSR_OVR, DSP_CSR_OVR, 0));
            myRegs.add(new XDB::RegisterInfo("DSP_DBG", DSP_DBG, "0-1", 0x0));
            myRegs.add(new XDB::RegisterInfo("GLBLMODE", GLBLMODE, 0, 0xf00731f3L),
                       new XDB::RWBitControl(
                           "WE", GLBLMODE_PRND_UTP_OFF_WE, GLBLMODE_PRND_UTP_OFF,
                           "WE", GLBLMODE_PRND_DEYE_OFF_WE, GLBLMODE_PRND_DEYE_OFF,
                           "WE", GLBLMODE_ADCLS_PWD_WE, GLBLMODE_ADCLS_PWD,
                           "WE", GLBLMODE_ADC400_WE, GLBLMODE_ADC400,
                           "WE", GLBLMODE_DEC_WE, GLBLMODE_DEC,
                           "WE", GLBLMODE_CPLX_WE, GLBLMODE_CPLX, 0));
            myRegs.add(new XDB::RegisterInfo("LOOP_CNT", LOOP_CNT, "0-1", 0xffff));
            myRegs.add(new XDB::RegisterInfo("NUM_AVG", NUM_AVG, "0-1", 0x3ff));
            myRegs.add(new XDB::RegisterInfo("SMP_ADR", SMP_ADR, "0-1", 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("SMP_LEN", SMP_LEN, "0-1", 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("SYNC", SYNC, "0-1", 0x3f),
                       new XDB::RWBitControl(
                           "WE", SYNC_STOP_WE, SYNC_STOP,
                           "WE", SYNC_START_WE, SYNC_START,
                           "WE", SYNC_ARM_WE, SYNC_ARM, 0));
            myRegs.add(new XDB::RegisterInfo("TRG_DEL", TRG_DEL, "0-1", 0xffffffffL),
                       new XDB::RWBitControl(
                           "WE", TRG_DEL_NEG_WE, TRG_DEL_NEG,
                           "WE", TRG_DEL_POS_WE, TRG_DEL_POS, 0));
            myRegs.add(new XDB::RegisterInfo("TUNE_H", TUNE_H, "0-1", 0xffff));
            myRegs.add(new XDB::RegisterInfo("TUNE_L", TUNE_L, "0-1", 0xffffffffL));
            myRegs.add(new XDB::RegisterInfo("UTP_TRIG", UTP_TRIG, "0-1", 0xdfffffffL),
                       new XDB::RWBitControl(
                           "WE", UTP_TRIG_ENA_WE, UTP_TRIG_ENA,
                           "WE", UTP_TRIG_CNT_WE, UTP_TRIG_CNT, 0));
            // Module MEM
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_CSR", DDR_BIST_CSR, 0, 0x3ef),
                       new XDB::RWBitControl(
                           "WE", DDR_BIST_CSR_EDAT_PTR_WE, DDR_BIST_CSR_EDAT_PTR,
                           "WE", DDR_BIST_CSR_DAT_SEL_WE, DDR_BIST_CSR_DAT_SEL, 0));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_DPTH", DDR_BIST_DPTH, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EADR", DDR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EDAT", DDR_BIST_EDAT, 0, 0x0),
                       new XDB::MemHydrant(16,DDR_BIST_CSR,DDR_BIST_CSR_EDAT_PTR));
            myRegs.add(new XDB::RegisterInfo("MEMDAT", MEMDAT, 0, 0xffffffffL),
                       new XDB::MemHydrant(65536,MEMDAT_P,MEMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("MEMDAT_P", MEMDAT_P, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("MEM_CSR", MEM_CSR, "0-1", 0xf0333333L),
                       new XDB::RWBitControl(
                           "W", MEM_CSR_RSTCPU, MEM_CSR_RSTCPU,
                           "W", MEM_CSR_RSTUTP, MEM_CSR_RSTUTP,
                           "RC", MEM_CSR_BIST_ER, MEM_CSR_BIST_ER,
                           "RC", MEM_CSR_CPU_ERR, MEM_CSR_CPU_ERR,
                           "RC", MEM_CSR_CCUND, MEM_CSR_CCUND,
                           "RC", MEM_CSR_CCOVF, MEM_CSR_CCOVF,
                           "RC", MEM_CSR_CRUND, MEM_CSR_CRUND,
                           "RC", MEM_CSR_CROVF, MEM_CSR_CROVF,
                           "RC", MEM_CSR_CFUND, MEM_CSR_CFUND,
                           "RC", MEM_CSR_CFOVF, MEM_CSR_CFOVF,
                           "RC", MEM_CSR_WFUND, MEM_CSR_WFUND,
                           "RC", MEM_CSR_WFOVF, MEM_CSR_WFOVF,
                           "RC", MEM_CSR_RFUND, MEM_CSR_RFUND,
                           "RC", MEM_CSR_RFOVF, MEM_CSR_RFOVF,
                           "RC", MEM_CSR_AFUND, MEM_CSR_AFUND,
                           "RC", MEM_CSR_AFOVF, MEM_CSR_AFOVF, 0));
            myRegs.add(new XDB::RegisterInfo("MEM_DBG", MEM_DBG, 0, 0x0));
            // Module REL
            myRegs.add(new XDB::RegisterInfo("REL_CHN", REL_CHN, "0-1", 0x3ffffff),
                       new XDB::RWBitControl(
                           "WE", REL_CHN_ADC_CPL_SEL_WE, 0x1f80000,
                           "WE", REL_CHN_ADC_SEL_WE, 0x3f000,
                           "WE", REL_CHN_NF_FLTR_WE, 0x0,
                           "WE", REL_CHN_COAX_IFCD_WE, 0x70,
                           "WE", REL_CHN_COAX_IFAB_WE, 0x7, 0));
            myRegs.add(new XDB::RegisterInfo("REL_CSR", REL_CSR, "0-1", 0x0));
            myRegs.add(new XDB::RegisterInfo("REL_DLY", REL_DLY, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("REL_GBL", REL_GBL, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", REL_GBL_COAX_CALAB_WE, 0x7, 0));
            return tbl;
        }
#endif // INSTALL_REGTABLE
      } // End HBDIG

#ifdef INSTALL_REGTABLE
      XDB::RegisterTable &installRegTable(XDB::RegisterTable &tbl) {

        CPIN::installRegTable(tbl);

        HBDIG::installRegTable(tbl);

        return tbl;
      }
#endif // INSTALL_REGTABLE
    } // namespace SEG2
    namespace CPLD {
      namespace HBDCPLD { 
     // Begin Module SpiIP
        // Definitions for SpiIP::STATUS
        const XDB::REG_ADDR_TYPE STATUS = 0x0;
        const XDB::REG_MASK_TYPE STATUS_CAGEID = 0x60;
        const int STATUS_CAGEID_OFFSET = 5;
        const XDB::REG_MASK_TYPE STATUS_SLOTID = 0x1f;
        const int STATUS_SLOTID_OFFSET = 0;
        // Definitions for SpiIP::FPGA_REV
        const XDB::REG_ADDR_TYPE FPGA_REV = 0x4;
        const XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xf000;
        const int FPGA_REV_MAJOR_OFFSET = 12;
        const XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xf00;
        const int FPGA_REV_MINOR_OFFSET = 8;
        const XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        const int FPGA_REV_REV_OFFSET = 0;
        // Definitions for SpiIP::SBUS_LFSR
        const XDB::REG_ADDR_TYPE SBUS_LFSR = 0x8;
        const XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffff;
        const int SBUS_LFSR_SEED_OFFSET = 0;
        const int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for SpiIP::FPGA_DIAG
        const XDB::REG_ADDR_TYPE FPGA_DIAG = 0xc;
        const XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        const int FPGA_DIAG_B1_OFFSET = 8;
        const int FPGA_DIAG_B1_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        const int FPGA_DIAG_N1_OFFSET = 4;
        const int FPGA_DIAG_N1_RESET = 0x0;
        const XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        const int FPGA_DIAG_N0_OFFSET = 0;
        const int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for SpiIP::RSRC_MSK
        const XDB::REG_ADDR_TYPE RSRC_MSK = 0x10;
        // Definitions for SpiIP::RSRC_MSK_P
        const XDB::REG_ADDR_TYPE RSRC_MSK_P = 0x14;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0xe000;
        const int RSRC_MSK_P_MAXR_OFFSET = 13;
        const int RSRC_MSK_P_MAXR_RESET = 0x0;
        const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x200;
        const int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 9;
        const int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
      // End Module SpiIP
      // Begin Module REG
        // Definitions for REG::SYN_INT_RCV
        const XDB::REG_ADDR_TYPE SYN_INT_RCV = 0x20;
        const XDB::REG_MASK_TYPE SYN_INT_RCV_SEL = 0xff;
        const int SYN_INT_RCV_SEL_OFFSET = 0;
        const int SYN_INT_RCV_SEL_RESET = 0x0;
        // Definitions for REG::SYN_EXT_RCV
        const XDB::REG_ADDR_TYPE SYN_EXT_RCV = 0x24;
        const XDB::REG_MASK_TYPE SYN_EXT_RCV_SEL = 0xff;
        const int SYN_EXT_RCV_SEL_OFFSET = 0;
        const int SYN_EXT_RCV_SEL_RESET = 0x0;
        // Definitions for REG::START_SEL
        const XDB::REG_ADDR_TYPE START_SEL = 0x28;
        const XDB::REG_MASK_TYPE START_SEL_CH3_WE = 0x8000;
        const int START_SEL_CH3_WE_OFFSET = 15;
        const XDB::REG_MASK_TYPE START_SEL_CH3 = 0x7000;
        const int START_SEL_CH3_OFFSET = 12;
        const int START_SEL_CH3_RESET = 0x0;
        const XDB::REG_MASK_TYPE START_SEL_CH2_WE = 0x800;
        const int START_SEL_CH2_WE_OFFSET = 11;
        const XDB::REG_MASK_TYPE START_SEL_CH2 = 0x700;
        const int START_SEL_CH2_OFFSET = 8;
        const int START_SEL_CH2_RESET = 0x0;
        const XDB::REG_MASK_TYPE START_SEL_CH1_WE = 0x80;
        const int START_SEL_CH1_WE_OFFSET = 7;
        const XDB::REG_MASK_TYPE START_SEL_CH1 = 0x70;
        const int START_SEL_CH1_OFFSET = 4;
        const int START_SEL_CH1_RESET = 0x0;
        const XDB::REG_MASK_TYPE START_SEL_CH0_WE = 0x8;
        const int START_SEL_CH0_WE_OFFSET = 3;
        const XDB::REG_MASK_TYPE START_SEL_CH0 = 0x7;
        const int START_SEL_CH0_OFFSET = 0;
        const int START_SEL_CH0_RESET = 0x0;
        // Definitions for REG::ARM_SEL
        const XDB::REG_ADDR_TYPE ARM_SEL = 0x2c;
        const XDB::REG_MASK_TYPE ARM_SEL_CH3_WE = 0x8000;
        const int ARM_SEL_CH3_WE_OFFSET = 15;
        const XDB::REG_MASK_TYPE ARM_SEL_CH3 = 0x7000;
        const int ARM_SEL_CH3_OFFSET = 12;
        const int ARM_SEL_CH3_RESET = 0x0;
        const XDB::REG_MASK_TYPE ARM_SEL_CH2_WE = 0x800;
        const int ARM_SEL_CH2_WE_OFFSET = 11;
        const XDB::REG_MASK_TYPE ARM_SEL_CH2 = 0x700;
        const int ARM_SEL_CH2_OFFSET = 8;
        const int ARM_SEL_CH2_RESET = 0x0;
        const XDB::REG_MASK_TYPE ARM_SEL_CH1_WE = 0x80;
        const int ARM_SEL_CH1_WE_OFFSET = 7;
        const XDB::REG_MASK_TYPE ARM_SEL_CH1 = 0x70;
        const int ARM_SEL_CH1_OFFSET = 4;
        const int ARM_SEL_CH1_RESET = 0x0;
        const XDB::REG_MASK_TYPE ARM_SEL_CH0_WE = 0x8;
        const int ARM_SEL_CH0_WE_OFFSET = 3;
        const XDB::REG_MASK_TYPE ARM_SEL_CH0 = 0x7;
        const int ARM_SEL_CH0_OFFSET = 0;
        const int ARM_SEL_CH0_RESET = 0x0;
        // Definitions for REG::STOP_SEL
        const XDB::REG_ADDR_TYPE STOP_SEL = 0x30;
        const XDB::REG_MASK_TYPE STOP_SEL_CH3_WE = 0x8000;
        const int STOP_SEL_CH3_WE_OFFSET = 15;
        const XDB::REG_MASK_TYPE STOP_SEL_CH3 = 0x7000;
        const int STOP_SEL_CH3_OFFSET = 12;
        const int STOP_SEL_CH3_RESET = 0x0;
        const XDB::REG_MASK_TYPE STOP_SEL_CH2_WE = 0x800;
        const int STOP_SEL_CH2_WE_OFFSET = 11;
        const XDB::REG_MASK_TYPE STOP_SEL_CH2 = 0x700;
        const int STOP_SEL_CH2_OFFSET = 8;
        const int STOP_SEL_CH2_RESET = 0x0;
        const XDB::REG_MASK_TYPE STOP_SEL_CH1_WE = 0x80;
        const int STOP_SEL_CH1_WE_OFFSET = 7;
        const XDB::REG_MASK_TYPE STOP_SEL_CH1 = 0x70;
        const int STOP_SEL_CH1_OFFSET = 4;
        const int STOP_SEL_CH1_RESET = 0x0;
        const XDB::REG_MASK_TYPE STOP_SEL_CH0_WE = 0x8;
        const int STOP_SEL_CH0_WE_OFFSET = 3;
        const XDB::REG_MASK_TYPE STOP_SEL_CH0 = 0x7;
        const int STOP_SEL_CH0_OFFSET = 0;
        const int STOP_SEL_CH0_RESET = 0x0;
        // End Module REG
#ifdef INSTALL_REGTABLE
        XDB::RegisterTable &installRegTable(XDB::RegisterTable &tbl) {
            XDB::RegisterTable &myRegs = tbl.addLevel("HBDCPLD");
            // Module SpiIP
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x200),
                       new XDB::RWBitControl(
                           "RC", RSRC_MSK_P_SBUS_LFSR_ERR, RSRC_MSK_P_SBUS_LFSR_ERR, 0));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("STATUS", STATUS, 0, 0x0));
            // Module REG
            myRegs.add(new XDB::RegisterInfo("ARM_SEL", ARM_SEL, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", ARM_SEL_CH3_WE, ARM_SEL_CH3,
                           "WE", ARM_SEL_CH2_WE, ARM_SEL_CH2,
                           "WE", ARM_SEL_CH1_WE, ARM_SEL_CH1,
                           "WE", ARM_SEL_CH0_WE, ARM_SEL_CH0, 0));
            myRegs.add(new XDB::RegisterInfo("START_SEL", START_SEL, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", START_SEL_CH3_WE, START_SEL_CH3,
                           "WE", START_SEL_CH2_WE, START_SEL_CH2,
                           "WE", START_SEL_CH1_WE, START_SEL_CH1,
                           "WE", START_SEL_CH0_WE, START_SEL_CH0, 0));
            myRegs.add(new XDB::RegisterInfo("STOP_SEL", STOP_SEL, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", STOP_SEL_CH3_WE, STOP_SEL_CH3,
                           "WE", STOP_SEL_CH2_WE, STOP_SEL_CH2,
                           "WE", STOP_SEL_CH1_WE, STOP_SEL_CH1,
                           "WE", STOP_SEL_CH0_WE, STOP_SEL_CH0, 0));
            myRegs.add(new XDB::RegisterInfo("SYN_EXT_RCV", SYN_EXT_RCV, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SYN_INT_RCV", SYN_INT_RCV, 0, 0xff));
            return tbl;
        }
#endif // INSTALL_REGTABLE
      } // End HBDCPLD

#ifdef INSTALL_REGTABLE
      XDB::RegisterTable &installRegTable(XDB::RegisterTable &tbl) {

        HBDCPLD::installRegTable(tbl);

        return tbl;
      }
#endif // INSTALL_REGTABLE
    } // namespace CPLD
  } // namespace HBDIG
} // namespace LTXC

#endif   // end of file
