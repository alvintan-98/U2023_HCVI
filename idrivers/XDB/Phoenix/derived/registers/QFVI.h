#if !defined(_PHX_QFVI_H_)
#define _PHX_QFVI_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_QFVI {
    namespace SEG0 {
      namespace CPIX { 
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
      // End Module CPI_Seg0_Event
      // Begin Module CPI_Seg0_Debug
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CSR = 0x300;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK_WE = 0x80000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK34 = 0x30000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_OFFSET = 28;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK = 0xe000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_OFFSET = 25;
        constexpr   int IPP_LOG_CSR_BAR_MSK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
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
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK34 = 0x30000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_OFFSET = 28;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK = 0xe000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK_OFFSET = 25;
        constexpr   int OPA_LOG_CSR_BAR_MASK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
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
      // Begin Module CPI_Seg0_Pg4_to_Seg1_Pg0
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::TAGDELAY_S1
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S1 = 0x404;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S1_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S1_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SEG_STATL_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S1 = 0x408;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SEG_STATU_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S1 = 0x40c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SBUS_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL_S1 = 0x410;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SBUS_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT_S1 = 0x414;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S1 = 0x420;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CPUL_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S1 = 0x424;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CPUU_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S1 = 0x428;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S1 = 0x430;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S1 = 0x434;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_BASE_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S1 = 0x438;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MCTR_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S1 = 0x43c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MFIFO_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S1 = 0x444;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MEM_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S1 = 0x44c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::STP_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S1 = 0x458;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::STP_INSTR_P_S1
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S1 = 0x454;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S1 = 0x460;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_WR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S1 = 0x464;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_RD0_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S1 = 0x468;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_RD1_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S1 = 0x46c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S1 = 0x4d0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S1_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVMAP_S1
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S1 = 0x4d4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S1_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVGEN_S1
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S1 = 0x4d8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S1_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR_S1 = 0x470;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_WR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_WR_S1 = 0x474;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_RD_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_RD_S1 = 0x478;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_RD_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::GPIO_S1
        constexpr  XDB::REG_ADDR_TYPE GPIO_S1 = 0x47c;
        constexpr   XDB::REG_MASK_TYPE GPIO_S1_RO_DAT = 0xffffffff;
        constexpr   int GPIO_S1_RO_DAT_OFFSET = 0;
        constexpr   int GPIO_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_CSR_S1 = 0x480;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_WR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_WR_S1 = 0x484;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_RD_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_S1 = 0x48c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_RD_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg4_to_Seg1_Pg0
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
      // Begin Module CPI_Seg0_Pg8_to_Seg1_Pg1
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCSR_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCSR_S1P1 = 0x800;
        constexpr   XDB::REG_MASK_TYPE XCSR_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCSR_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCSR_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_CSR_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAL_CSR_S1P1 = 0x804;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAL_CSR_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAL_CSR_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_TMR_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAL_TMR_S1P1 = 0x808;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAL_TMR_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAL_TMR_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_STAT_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAL_STAT_S1P1 = 0x80c;
        constexpr   XDB::REG_MASK_TYPE XCAL_STAT_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAL_STAT_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAL_STAT_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCLKDCSYNC_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCLKDCSYNC_S1P1 = 0x810;
        constexpr   XDB::REG_MASK_TYPE XCLKDCSYNC_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCLKDCSYNC_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCLKDCSYNC_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCLK2DCSYNC_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCLK2DCSYNC_S1P1 = 0x814;
        constexpr   XDB::REG_MASK_TYPE XCLK2DCSYNC_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCLK2DCSYNC_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCLK2DCSYNC_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XMISC_S1P1
        constexpr  XDB::REG_ADDR_TYPE XMISC_S1P1 = 0x820;
        constexpr   XDB::REG_MASK_TYPE XMISC_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XMISC_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XMISC_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSBB_S1P1
        constexpr  XDB::REG_ADDR_TYPE XSBB_S1P1 = 0x824;
        constexpr   XDB::REG_MASK_TYPE XSBB_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XSBB_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XSBB_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSLOW_S1P1
        constexpr  XDB::REG_ADDR_TYPE XSLOW_S1P1 = 0x828;
        constexpr   XDB::REG_MASK_TYPE XSLOW_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XSLOW_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XSLOW_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XBCNT_S1P1
        constexpr  XDB::REG_ADDR_TYPE XBCNT_S1P1 = 0x82c;
        constexpr   XDB::REG_MASK_TYPE XBCNT_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XBCNT_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XBCNT_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSYNCEN_S1P1
        constexpr  XDB::REG_ADDR_TYPE XSYNCEN_S1P1 = 0x830;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XSYNCEN_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XSYNCEN_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAGE_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAGE_S1P1 = 0x834;
        constexpr   XDB::REG_MASK_TYPE XCAGE_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAGE_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAGE_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::FXEVDLY_S1P1
        constexpr  XDB::REG_ADDR_TYPE FXEVDLY_S1P1 = 0x840;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_S1P1_RO_DAT = 0xffffffff;
        constexpr   int FXEVDLY_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int FXEVDLY_S1P1_RO_DAT_RESET = 0x0;
        // End Module CPI_Seg0_Pg8_to_Seg1_Pg1
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIX");
            // Module CPI_Seg0_Page01
            myRegs.add(new XDB::RegisterInfo("CALBUS", CALBUS, 0, 0xffff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CALBUS_CVAL_WE), static_cast<unsigned int>(CALBUS_CVAL),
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
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ITR_CTL", ITR_CTL, 0, 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_MSI_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_MSI),
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_EN_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_MIR_EN_WE), static_cast<unsigned int>(ITR_CTL_MIR_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_CLR_ERR_WE), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "W", static_cast<unsigned int>(ITR_CTL_CLR_ERR), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "WE", static_cast<unsigned int>(ITR_CTL_HOLD_OFF_WE), static_cast<unsigned int>(ITR_CTL_HOLD_OFF),
                           "WE", static_cast<unsigned int>(ITR_CTL_WD_TIMER_WE), static_cast<unsigned int>(ITR_CTL_WD_TIMER), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUL", MIR_CPUL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUU", MIR_CPUU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG0_CTL", SEG0_CTL, 0, 0x7f),
                       new XDB::RWBitControl(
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
            // Module CPI_Seg0_Event
            myRegs.add(new XDB::RegisterInfo("ELOGTRG", ELOGTRG, 0, 0x7f3fff),
                       new XDB::RWBitControl(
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
            myRegs.add(new XDB::RegisterInfo("EV2DBG", EV2DBG, 0, 0xffbfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV2DBG_ALGN_EN), static_cast<unsigned int>(EV2DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV2DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV2DBG_FAIL), static_cast<unsigned int>(EV2DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV2DBG_OPC), static_cast<unsigned int>(EV2DBG_OPC),
                           "RC", static_cast<unsigned int>(EV2DBG_OPR), static_cast<unsigned int>(EV2DBG_OPR),
                           "RC", static_cast<unsigned int>(EV2DBG_EV), static_cast<unsigned int>(EV2DBG_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RTC", RTC, 0, 0x0));
            // Module CPI_Seg0_Debug
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP0", IPP_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP1", IPP_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP2", IPP_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP3", IPP_LOG_CMP3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CSR", IPP_LOG_CSR, 0, 0xbf7e1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_SIZE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_EN_WE), static_cast<unsigned int>(IPP_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_FILT", IPP_LOG_FILT, 0, 0xbfff),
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
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CSR", OPA_LOG_CSR, 0, 0xbf7e1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_SIZE_WE), static_cast<unsigned int>(OPA_LOG_CSR_SIZE),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_EN_WE), static_cast<unsigned int>(OPA_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_FILT", OPA_LOG_FILT, 0, 0xbfff),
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
            // Module CPI_Seg0_Pg4_to_Seg1_Pg0_S1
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
            myRegs.add(new XDB::RegisterInfo("GPIO_S1", GPIO_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_CSR_S1", I2C_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_RD_S1", I2C_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_WR_S1", I2C_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S1", JTAG_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S1", JTAG_RD0_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S1", JTAG_RD1_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S1", JTAG_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL_S1", SBUS_CTL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT_S1", SBUS_STAT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S1", SEG_STATL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S1", SEG_STATU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR_S1", SPI_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_S1", SPI_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR_S1", SPI_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S1", STP_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S1", STP_INSTR_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S1", TAGDELAY_S1, 0, 0x0));
            // Module CPI_Dbg_Segment_S1
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_P_S1", DBG_CMQ_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_S1", DBG_CMQ_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_CMQ_P_S1,DBG_CMQ_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_P_S1", DBG_DCPL_P_S1, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_S1", DBG_DCPL_S1, 0, 0x0),
                       new XDB::MemHydrant(2048,DBG_DCPL_P_S1,DBG_DCPL_P_S1_ADR));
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
            // Module CPI_Seg0_Pg8_to_Seg1_Pg1
            myRegs.add(new XDB::RegisterInfo("FXEVDLY_S1P1", FXEVDLY_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XBCNT_S1P1", XBCNT_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAGE_S1P1", XCAGE_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAL_CSR_S1P1", XCAL_CSR_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAL_STAT_S1P1", XCAL_STAT_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAL_TMR_S1P1", XCAL_TMR_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCLK2DCSYNC_S1P1", XCLK2DCSYNC_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCLKDCSYNC_S1P1", XCLKDCSYNC_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCSR_S1P1", XCSR_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XMISC_S1P1", XMISC_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XSBB_S1P1", XSBB_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XSLOW_S1P1", XSLOW_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XSYNCEN_S1P1", XSYNCEN_S1P1, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End CPIX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG0
    namespace SEG1 {
      namespace CPIX { 
     // Begin Module CPI_Seg1_Page0
        // Definitions for CPI_Seg1_Page0::SEG_DIAG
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
        // Definitions for CPI_Seg1_Page0::TAGDELAY
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000;
        constexpr   int TAGDELAY_TAG_OFFSET = 24;
        constexpr   int TAGDELAY_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        constexpr   int TAGDELAY_DLY_OFFSET = 0;
        constexpr   int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SEG_STATL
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
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_XERR = 0x80;
        constexpr   int SEG_STATL_XERR_OFFSET = 7;
        constexpr   int SEG_STATL_XERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_XBRST_BSY = 0x40;
        constexpr   int SEG_STATL_XBRST_BSY_OFFSET = 6;
        constexpr   int SEG_STATL_XBRST_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_CAL_BUSY = 0x20;
        constexpr   int SEG_STATL_CAL_BUSY_OFFSET = 5;
        constexpr   int SEG_STATL_CAL_BUSY_RESET = 0x0;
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
        // Definitions for CPI_Seg1_Page0::SEG_STATU
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU = 0xc;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_TAG = 0xff000000;
        constexpr   int SEG_STATU_TAG_OFFSET = 24;
        constexpr   int SEG_STATU_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_PBITS = 0xffffff;
        constexpr   int SEG_STATU_PBITS_OFFSET = 0;
        constexpr   int SEG_STATU_PBITS_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SBUS_CTL
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_RST = 0x80000000;
        constexpr   int SBUS_CTL_RST_OFFSET = 31;
        constexpr   int SBUS_CTL_RST_RESET = 0x0;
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
        // Definitions for CPI_Seg1_Page0::SBUS_STAT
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
        // Definitions for CPI_Seg1_Page0::SEG_LFSR
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSR = 0x18;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSR_SEED = 0xffffffff;
        constexpr   int SEG_LFSR_SEED_OFFSET = 0;
        constexpr   int SEG_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SEG_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSRU = 0x1c;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSRU_SEED = 0xffffffff;
        constexpr   int SEG_LFSRU_SEED_OFFSET = 0;
        constexpr   int SEG_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DMA_CSR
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
        // Definitions for CPI_Seg1_Page0::DMA_CPUL
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL = 0x24;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_ADR = 0xfffffffc;
        constexpr   int DMA_CPUL_ADR_OFFSET = 2;
        constexpr   int DMA_CPUL_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DMA_CPUU
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU = 0x28;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_ADR = 0xffffffff;
        constexpr   int DMA_CPUU_ADR_OFFSET = 0;
        constexpr   int DMA_CPUU_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_CTL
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
        // Definitions for CPI_Seg1_Page0::DSQ_STAT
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
        // Definitions for CPI_Seg1_Page0::DSQ_BASE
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
        // Definitions for CPI_Seg1_Page0::DSQ_MCTR
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR = 0x3c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_CNT = 0xffffff;
        constexpr   int DSQ_MCTR_CNT_OFFSET = 0;
        constexpr   int DSQ_MCTR_CNT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MFIFO
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO = 0x40;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MFIFO_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P = 0x44;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_WCNT = 0x1ff0000;
        constexpr   int DSQ_MFIFO_P_WCNT_OFFSET = 16;
        constexpr   int DSQ_MFIFO_P_WCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_ADR = 0xff;
        constexpr   int DSQ_MFIFO_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MEM
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM = 0x48;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MEM_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P = 0x4c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_BNK = 0x1c00000;
        constexpr   int DSQ_MEM_P_BNK_OFFSET = 22;
        constexpr   int DSQ_MEM_P_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_ADR = 0x3fffff;
        constexpr   int DSQ_MEM_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MEM_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::STP_CSR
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
        // Definitions for CPI_Seg1_Page0::STP_INSTR
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR = 0x50;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_DAT = 0xffffffff;
        constexpr   int STP_INSTR_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::STP_INSTR_P
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P = 0x54;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_ADR = 0x1ff;
        constexpr   int STP_INSTR_P_ADR_OFFSET = 0;
        constexpr   int STP_INSTR_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::JTAG_CSR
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
        // Definitions for CPI_Seg1_Page0::JTAG_WR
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
        // Definitions for CPI_Seg1_Page0::JTAG_RD0
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0 = 0x68;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::JTAG_RD1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::EVDSQ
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
        // Definitions for CPI_Seg1_Page0::EVMAP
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
        // Definitions for CPI_Seg1_Page0::EVGEN
        constexpr  XDB::REG_ADDR_TYPE EVGEN = 0xd8;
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
        // Definitions for CPI_Seg1_Page0::I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR = 0x70;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_BUSY = 0x80000000;
        constexpr   int I2C_CSR_BUSY_OFFSET = 31;
        constexpr   int I2C_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_ACT_IDLE = 0x40000000;
        constexpr   int I2C_CSR_ACT_IDLE_OFFSET = 30;
        constexpr   int I2C_CSR_ACT_IDLE_RESET = 0x0;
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
        // Definitions for CPI_Seg1_Page0::I2C_WR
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
        // Definitions for CPI_Seg1_Page0::I2C_RD
        constexpr  XDB::REG_ADDR_TYPE I2C_RD = 0x78;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffff;
        constexpr   int I2C_RD_DAT_OFFSET = 0;
        constexpr   int I2C_RD_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::GPIO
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
        // Definitions for CPI_Seg1_Page0::SPI_CSR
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
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED = 0x3;
        constexpr   int SPI_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SPI_WR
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
        // Definitions for CPI_Seg1_Page0::SPI_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_RD = 0x8c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DAT = 0xffffffff;
        constexpr   int SPI_RD_DAT_OFFSET = 0;
        constexpr   int SPI_RD_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_DMA = 0x88;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_RD_DMA_DAT_OFFSET = 0;
      // End Module CPI_Seg1_Page0
      // Begin Module CPI_Seg1_Page1
        // Definitions for CPI_Seg1_Page1::XCSR
        constexpr  XDB::REG_ADDR_TYPE XCSR = 0x100;
        constexpr   XDB::REG_MASK_TYPE XCSR_ERR_SBB = 0x10000;
        constexpr   int XCSR_ERR_SBB_OFFSET = 16;
        constexpr   int XCSR_ERR_SBB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_CAL = 0x40;
        constexpr   int XCSR_BSY_CAL_OFFSET = 6;
        constexpr   int XCSR_BSY_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_ABUS = 0x20;
        constexpr   int XCSR_BSY_ABUS_OFFSET = 5;
        constexpr   int XCSR_BSY_ABUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_BRST = 0x8;
        constexpr   int XCSR_BSY_BRST_OFFSET = 3;
        constexpr   int XCSR_BSY_BRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_XBRST = 0x4;
        constexpr   int XCSR_BSY_XBRST_OFFSET = 2;
        constexpr   int XCSR_BSY_XBRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_IDL = 0x2;
        constexpr   int XCSR_BSY_IDL_OFFSET = 1;
        constexpr   int XCSR_BSY_IDL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_CMD = 0x1;
        constexpr   int XCSR_BSY_CMD_OFFSET = 0;
        constexpr   int XCSR_BSY_CMD_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XCAL_CSR
        constexpr  XDB::REG_ADDR_TYPE XCAL_CSR = 0x104;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_ABUSY = 0x20000;
        constexpr   int XCAL_CSR_ABUSY_OFFSET = 17;
        constexpr   int XCAL_CSR_ABUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_ABUS_WE = 0x10000;
        constexpr   int XCAL_CSR_ABUS_WE_OFFSET = 16;
        constexpr   int XCAL_CSR_ABUS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_ABUS = 0xf000;
        constexpr   int XCAL_CSR_ABUS_OFFSET = 12;
        constexpr   int XCAL_CSR_ABUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_CBRST = 0x800;
        constexpr   int XCAL_CSR_CBRST_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_CBUSY = 0x400;
        constexpr   int XCAL_CSR_CBUSY_OFFSET = 10;
        constexpr   int XCAL_CSR_CBUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_G_WE = 0x200;
        constexpr   int XCAL_CSR_G_WE_OFFSET = 9;
        constexpr   int XCAL_CSR_G_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_G = 0x100;
        constexpr   int XCAL_CSR_G_OFFSET = 8;
        constexpr   int XCAL_CSR_G_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LS_WE = 0x80;
        constexpr   int XCAL_CSR_LS_WE_OFFSET = 7;
        constexpr   int XCAL_CSR_LS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LS = 0x40;
        constexpr   int XCAL_CSR_LS_OFFSET = 6;
        constexpr   int XCAL_CSR_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HS_WE = 0x20;
        constexpr   int XCAL_CSR_HS_WE_OFFSET = 5;
        constexpr   int XCAL_CSR_HS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HS = 0x10;
        constexpr   int XCAL_CSR_HS_OFFSET = 4;
        constexpr   int XCAL_CSR_HS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LF_WE = 0x8;
        constexpr   int XCAL_CSR_LF_WE_OFFSET = 3;
        constexpr   int XCAL_CSR_LF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LF = 0x4;
        constexpr   int XCAL_CSR_LF_OFFSET = 2;
        constexpr   int XCAL_CSR_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HF_WE = 0x2;
        constexpr   int XCAL_CSR_HF_WE_OFFSET = 1;
        constexpr   int XCAL_CSR_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HF = 0x1;
        constexpr   int XCAL_CSR_HF_OFFSET = 0;
        constexpr   int XCAL_CSR_HF_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XCAL_TMR
        constexpr  XDB::REG_ADDR_TYPE XCAL_TMR = 0x108;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_AVAL_WE = 0x80000000;
        constexpr   int XCAL_TMR_AVAL_WE_OFFSET = 31;
        constexpr   int XCAL_TMR_AVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_AVAL = 0x7fff0000;
        constexpr   int XCAL_TMR_AVAL_OFFSET = 16;
        constexpr   int XCAL_TMR_AVAL_RESET = 0x32;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_CVAL_WE = 0x8000;
        constexpr   int XCAL_TMR_CVAL_WE_OFFSET = 15;
        constexpr   int XCAL_TMR_CVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_CVAL = 0x7fff;
        constexpr   int XCAL_TMR_CVAL_OFFSET = 0;
        constexpr   int XCAL_TMR_CVAL_RESET = 0x32;
        // Definitions for CPI_Seg1_Page1::XCAL_STAT
        constexpr  XDB::REG_ADDR_TYPE XCAL_STAT = 0x10c;
        constexpr   XDB::REG_MASK_TYPE XCAL_STAT_ATMR = 0x7fff0000;
        constexpr   int XCAL_STAT_ATMR_OFFSET = 16;
        constexpr   int XCAL_STAT_ATMR_RESET = 0x32;
        constexpr   XDB::REG_MASK_TYPE XCAL_STAT_CTMR = 0x7fff;
        constexpr   int XCAL_STAT_CTMR_OFFSET = 0;
        constexpr   int XCAL_STAT_CTMR_RESET = 0x32;
        // Definitions for CPI_Seg1_Page1::XCLKDCSYNC
        constexpr  XDB::REG_ADDR_TYPE XCLKDCSYNC = 0x110;
        constexpr   XDB::REG_MASK_TYPE XCLKDCSYNC_CNT = 0xffff;
        constexpr   int XCLKDCSYNC_CNT_OFFSET = 0;
        constexpr   int XCLKDCSYNC_CNT_RESET = 0x140;
        // Definitions for CPI_Seg1_Page1::XCLK2DCSYNC
        constexpr  XDB::REG_ADDR_TYPE XCLK2DCSYNC = 0x114;
        constexpr   XDB::REG_MASK_TYPE XCLK2DCSYNC_CNT = 0xffff;
        constexpr   int XCLK2DCSYNC_CNT_OFFSET = 0;
        constexpr   int XCLK2DCSYNC_CNT_RESET = 0x32;
        // Definitions for CPI_Seg1_Page1::XMISC
        constexpr  XDB::REG_ADDR_TYPE XMISC = 0x120;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB2_50REF_WE = 0x20000000;
        constexpr   int XMISC_CKR_SB2_50REF_WE_OFFSET = 29;
        constexpr   int XMISC_CKR_SB2_50REF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB2_50REF = 0x10000000;
        constexpr   int XMISC_CKR_SB2_50REF_OFFSET = 28;
        constexpr   int XMISC_CKR_SB2_50REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB1_50REF_WE = 0x8000000;
        constexpr   int XMISC_CKR_SB1_50REF_WE_OFFSET = 27;
        constexpr   int XMISC_CKR_SB1_50REF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB1_50REF = 0x4000000;
        constexpr   int XMISC_CKR_SB1_50REF_OFFSET = 26;
        constexpr   int XMISC_CKR_SB1_50REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_DUT_SITE_ON = 0x2000000;
        constexpr   int XMISC_DUT_SITE_ON_OFFSET = 25;
        constexpr   int XMISC_DUT_SITE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_HVAUTHZD = 0x1000000;
        constexpr   int XMISC_HVAUTHZD_OFFSET = 24;
        constexpr   int XMISC_HVAUTHZD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_PROGB_WE = 0x800000;
        constexpr   int XMISC_PROGB_WE_OFFSET = 23;
        constexpr   int XMISC_PROGB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_PROGB = 0x400000;
        constexpr   int XMISC_PROGB_OFFSET = 22;
        constexpr   int XMISC_PROGB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGSEL_WE = 0x200000;
        constexpr   int XMISC_JTAGSEL_WE_OFFSET = 21;
        constexpr   int XMISC_JTAGSEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGSEL = 0x1c0000;
        constexpr   int XMISC_JTAGSEL_OFFSET = 18;
        constexpr   int XMISC_JTAGSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGEN_WE = 0x20000;
        constexpr   int XMISC_JTAGEN_WE_OFFSET = 17;
        constexpr   int XMISC_JTAGEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGEN = 0x10000;
        constexpr   int XMISC_JTAGEN_OFFSET = 16;
        constexpr   int XMISC_JTAGEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_ARST_WE = 0x4000;
        constexpr   int XMISC_ARST_WE_OFFSET = 14;
        constexpr   int XMISC_ARST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_ARST = 0x2000;
        constexpr   int XMISC_ARST_OFFSET = 13;
        constexpr   int XMISC_ARST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_RSTSBB = 0x1000;
        constexpr   int XMISC_RSTSBB_OFFSET = 12;
        constexpr   int XMISC_RSTSBB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_STRAP_CPIXP = 0x800;
        constexpr   int XMISC_STRAP_CPIXP_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE XMISC_STRAP_BUS = 0x400;
        constexpr   int XMISC_STRAP_BUS_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE XMISC_STRAP_FX2 = 0x200;
        constexpr   int XMISC_STRAP_FX2_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE XMISC_HVAUTHZD_OVR_WE = 0x80;
        constexpr   int XMISC_HVAUTHZD_OVR_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE XMISC_HVAUTHZD_OVR = 0x60;
        constexpr   int XMISC_HVAUTHZD_OVR_OFFSET = 5;
        constexpr   int XMISC_HVAUTHZD_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_DUT_SITE_ON_OVR_WE = 0x10;
        constexpr   int XMISC_DUT_SITE_ON_OVR_WE_OFFSET = 4;
        constexpr   int XMISC_DUT_SITE_ON_OVR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_DUT_SITE_ON_OVR = 0xc;
        constexpr   int XMISC_DUT_SITE_ON_OVR_OFFSET = 2;
        constexpr   int XMISC_DUT_SITE_ON_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CLKON_WE = 0x2;
        constexpr   int XMISC_CLKON_WE_OFFSET = 1;
        constexpr   int XMISC_CLKON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CLKON = 0x1;
        constexpr   int XMISC_CLKON_OFFSET = 0;
        constexpr   int XMISC_CLKON_RESET = 0x1;
        // Definitions for CPI_Seg1_Page1::XSBB
        constexpr  XDB::REG_ADDR_TYPE XSBB = 0x124;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_RSTA = 0x80000000;
        constexpr   int XSBB_ERR_RSTA_OFFSET = 31;
        constexpr   int XSBB_ERR_RSTA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_RSTB = 0x40000000;
        constexpr   int XSBB_ERR_RSTB_OFFSET = 30;
        constexpr   int XSBB_ERR_RSTB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_BCNTL = 0x20000000;
        constexpr   int XSBB_ERR_BCNTL_OFFSET = 29;
        constexpr   int XSBB_ERR_BCNTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_BCNTH = 0x10000000;
        constexpr   int XSBB_ERR_BCNTH_OFFSET = 28;
        constexpr   int XSBB_ERR_BCNTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_HCNTL = 0x8000000;
        constexpr   int XSBB_ERR_HCNTL_OFFSET = 27;
        constexpr   int XSBB_ERR_HCNTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_HCNTH = 0x4000000;
        constexpr   int XSBB_ERR_HCNTH_OFFSET = 26;
        constexpr   int XSBB_ERR_HCNTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_TMO_WT = 0x2000000;
        constexpr   int XSBB_ERR_TMO_WT_OFFSET = 25;
        constexpr   int XSBB_ERR_TMO_WT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_TMO_RD = 0x1000000;
        constexpr   int XSBB_ERR_TMO_RD_OFFSET = 24;
        constexpr   int XSBB_ERR_TMO_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_TMO_R2R = 0x800000;
        constexpr   int XSBB_ERR_TMO_R2R_OFFSET = 23;
        constexpr   int XSBB_ERR_TMO_R2R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_ITR = 0x400000;
        constexpr   int XSBB_ERR_ITR_OFFSET = 22;
        constexpr   int XSBB_ERR_ITR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_ROV = 0x200000;
        constexpr   int XSBB_ERR_ROV_OFFSET = 21;
        constexpr   int XSBB_ERR_ROV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_STALL = 0x100000;
        constexpr   int XSBB_ERR_STALL_OFFSET = 20;
        constexpr   int XSBB_ERR_STALL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_SBSM = 0x7c000;
        constexpr   int XSBB_SBSM_OFFSET = 14;
        constexpr   int XSBB_SBSM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_CMDSM = 0x3c00;
        constexpr   int XSBB_CMDSM_OFFSET = 10;
        constexpr   int XSBB_CMDSM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_BSY_SBB = 0x200;
        constexpr   int XSBB_BSY_SBB_OFFSET = 9;
        constexpr   int XSBB_BSY_SBB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_R2R_WE = 0x100;
        constexpr   int XSBB_TMO_R2R_WE_OFFSET = 8;
        constexpr   int XSBB_TMO_R2R_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_R2R = 0xc0;
        constexpr   int XSBB_TMO_R2R_OFFSET = 6;
        constexpr   int XSBB_TMO_R2R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_RDAT_WE = 0x20;
        constexpr   int XSBB_TMO_RDAT_WE_OFFSET = 5;
        constexpr   int XSBB_TMO_RDAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_RDAT = 0x18;
        constexpr   int XSBB_TMO_RDAT_OFFSET = 3;
        constexpr   int XSBB_TMO_RDAT_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_WAIT_WE = 0x4;
        constexpr   int XSBB_TMO_WAIT_WE_OFFSET = 2;
        constexpr   int XSBB_TMO_WAIT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_WAIT = 0x3;
        constexpr   int XSBB_TMO_WAIT_OFFSET = 0;
        constexpr   int XSBB_TMO_WAIT_RESET = 0x1;
        // Definitions for CPI_Seg1_Page1::XSLOW
        constexpr  XDB::REG_ADDR_TYPE XSLOW = 0x128;
        constexpr   XDB::REG_MASK_TYPE XSLOW_VAL = 0xffff;
        constexpr   int XSLOW_VAL_OFFSET = 0;
        constexpr   int XSLOW_VAL_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XBCNT
        constexpr  XDB::REG_ADDR_TYPE XBCNT = 0x12c;
        constexpr   XDB::REG_MASK_TYPE XBCNT_BURST_WE = 0x20000000;
        constexpr   int XBCNT_BURST_WE_OFFSET = 29;
        constexpr   int XBCNT_BURST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XBCNT_BURST = 0x10000000;
        constexpr   int XBCNT_BURST_OFFSET = 28;
        constexpr   int XBCNT_BURST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XBCNT_DAT_WE = 0x1000000;
        constexpr   int XBCNT_DAT_WE_OFFSET = 24;
        constexpr   int XBCNT_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XBCNT_DAT = 0xffffff;
        constexpr   int XBCNT_DAT_OFFSET = 0;
        constexpr   int XBCNT_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XSYNCEN
        constexpr  XDB::REG_ADDR_TYPE XSYNCEN = 0x130;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S8_WE = 0x80000000;
        constexpr   int XSYNCEN_S8_WE_OFFSET = 31;
        constexpr   int XSYNCEN_S8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S8 = 0x70000000;
        constexpr   int XSYNCEN_S8_OFFSET = 28;
        constexpr   int XSYNCEN_S8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S7_WE = 0x8000000;
        constexpr   int XSYNCEN_S7_WE_OFFSET = 27;
        constexpr   int XSYNCEN_S7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S7 = 0x7000000;
        constexpr   int XSYNCEN_S7_OFFSET = 24;
        constexpr   int XSYNCEN_S7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S6_WE = 0x800000;
        constexpr   int XSYNCEN_S6_WE_OFFSET = 23;
        constexpr   int XSYNCEN_S6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S6 = 0x700000;
        constexpr   int XSYNCEN_S6_OFFSET = 20;
        constexpr   int XSYNCEN_S6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S5_WE = 0x80000;
        constexpr   int XSYNCEN_S5_WE_OFFSET = 19;
        constexpr   int XSYNCEN_S5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S5 = 0x70000;
        constexpr   int XSYNCEN_S5_OFFSET = 16;
        constexpr   int XSYNCEN_S5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S4_WE = 0x8000;
        constexpr   int XSYNCEN_S4_WE_OFFSET = 15;
        constexpr   int XSYNCEN_S4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S4 = 0x7000;
        constexpr   int XSYNCEN_S4_OFFSET = 12;
        constexpr   int XSYNCEN_S4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S3_WE = 0x800;
        constexpr   int XSYNCEN_S3_WE_OFFSET = 11;
        constexpr   int XSYNCEN_S3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S3 = 0x700;
        constexpr   int XSYNCEN_S3_OFFSET = 8;
        constexpr   int XSYNCEN_S3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S2_WE = 0x80;
        constexpr   int XSYNCEN_S2_WE_OFFSET = 7;
        constexpr   int XSYNCEN_S2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S2 = 0x70;
        constexpr   int XSYNCEN_S2_OFFSET = 4;
        constexpr   int XSYNCEN_S2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S1_WE = 0x8;
        constexpr   int XSYNCEN_S1_WE_OFFSET = 3;
        constexpr   int XSYNCEN_S1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S1 = 0x7;
        constexpr   int XSYNCEN_S1_OFFSET = 0;
        constexpr   int XSYNCEN_S1_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XCAGE
        constexpr  XDB::REG_ADDR_TYPE XCAGE = 0x134;
        constexpr   XDB::REG_MASK_TYPE XCAGE_CAGE_WE = 0x400;
        constexpr   int XCAGE_CAGE_WE_OFFSET = 10;
        constexpr   int XCAGE_CAGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAGE_CAGE = 0x300;
        constexpr   int XCAGE_CAGE_OFFSET = 8;
        constexpr   int XCAGE_CAGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAGE_SLOT_WE = 0x20;
        constexpr   int XCAGE_SLOT_WE_OFFSET = 5;
        constexpr   int XCAGE_SLOT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAGE_SLOT = 0x1f;
        constexpr   int XCAGE_SLOT_OFFSET = 0;
        constexpr   int XCAGE_SLOT_RESET = 0x2;
        // Definitions for CPI_Seg1_Page1::FXEVDLY
        constexpr  XDB::REG_ADDR_TYPE FXEVDLY = 0x140;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_PTR_WE = 0x100000;
        constexpr   int FXEVDLY_PTR_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_PTR = 0xc0000;
        constexpr   int FXEVDLY_PTR_OFFSET = 18;
        constexpr   int FXEVDLY_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_DLY_WE = 0x20000;
        constexpr   int FXEVDLY_DLY_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_EN = 0x10000;
        constexpr   int FXEVDLY_EN_OFFSET = 16;
        constexpr   int FXEVDLY_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_OPC = 0xf000;
        constexpr   int FXEVDLY_OPC_OFFSET = 12;
        constexpr   int FXEVDLY_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_DLY = 0xfff;
        constexpr   int FXEVDLY_DLY_OFFSET = 0;
        constexpr   int FXEVDLY_DLY_RESET = 0x0;
        // End Module CPI_Seg1_Page1
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIX");
            // Module CPI_Seg1_Page0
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
            myRegs.add(new XDB::RegisterInfo("EVGEN", EVGEN, 0, 0xb1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVGEN_DONE_WE), static_cast<unsigned int>(EVGEN_DONE),
                           "WE", static_cast<unsigned int>(EVGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVMAP", EVMAP, 0, 0x1f1ff70f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVMAP_PTR_WE), static_cast<unsigned int>(0x18000000),
                           "WE", static_cast<unsigned int>(EVMAP_OPID_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(EVMAP_EV_WE), static_cast<unsigned int>(EVMAP_EV), static_cast<const char*>(0)));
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
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL", SBUS_CTL, 0, 0x8000f4ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SBUS_CTL_RST), static_cast<unsigned int>(SBUS_CTL_RST),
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
            myRegs.add(new XDB::RegisterInfo("SPI_CSR", SPI_CSR, 0, 0x3cff7),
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
            // Module CPI_Seg1_Page1
            myRegs.add(new XDB::RegisterInfo("FXEVDLY", FXEVDLY, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FXEVDLY_PTR_WE), static_cast<unsigned int>(FXEVDLY_PTR),
                           "WE", static_cast<unsigned int>(FXEVDLY_DLY_WE), static_cast<unsigned int>(0x7fff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XBCNT", XBCNT, 0, 0x31ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XBCNT_BURST_WE), static_cast<unsigned int>(XBCNT_BURST),
                           "WE", static_cast<unsigned int>(XBCNT_DAT_WE), static_cast<unsigned int>(XBCNT_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCAGE", XCAGE, 0, 0x73f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XCAGE_CAGE_WE), static_cast<unsigned int>(XCAGE_CAGE),
                           "WE", static_cast<unsigned int>(XCAGE_SLOT_WE), static_cast<unsigned int>(XCAGE_SLOT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCAL_CSR", XCAL_CSR, 0, 0x1f3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XCAL_CSR_ABUS_WE), static_cast<unsigned int>(XCAL_CSR_ABUS),
                           "WE", static_cast<unsigned int>(XCAL_CSR_G_WE), static_cast<unsigned int>(XCAL_CSR_G),
                           "WE", static_cast<unsigned int>(XCAL_CSR_LS_WE), static_cast<unsigned int>(XCAL_CSR_LS),
                           "WE", static_cast<unsigned int>(XCAL_CSR_HS_WE), static_cast<unsigned int>(XCAL_CSR_HS),
                           "WE", static_cast<unsigned int>(XCAL_CSR_LF_WE), static_cast<unsigned int>(XCAL_CSR_LF),
                           "WE", static_cast<unsigned int>(XCAL_CSR_HF_WE), static_cast<unsigned int>(XCAL_CSR_HF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCAL_STAT", XCAL_STAT, 0, 0x7fff7fff));
            myRegs.add(new XDB::RegisterInfo("XCAL_TMR", XCAL_TMR, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XCAL_TMR_AVAL_WE), static_cast<unsigned int>(XCAL_TMR_AVAL),
                           "WE", static_cast<unsigned int>(XCAL_TMR_CVAL_WE), static_cast<unsigned int>(XCAL_TMR_CVAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCLK2DCSYNC", XCLK2DCSYNC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("XCLKDCSYNC", XCLKDCSYNC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("XCSR", XCSR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XMISC", XMISC, 0, 0x3cff70ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XMISC_CKR_SB2_50REF_WE), static_cast<unsigned int>(XMISC_CKR_SB2_50REF),
                           "WE", static_cast<unsigned int>(XMISC_CKR_SB1_50REF_WE), static_cast<unsigned int>(XMISC_CKR_SB1_50REF),
                           "WE", static_cast<unsigned int>(XMISC_PROGB_WE), static_cast<unsigned int>(XMISC_PROGB),
                           "WE", static_cast<unsigned int>(XMISC_JTAGSEL_WE), static_cast<unsigned int>(XMISC_JTAGSEL),
                           "WE", static_cast<unsigned int>(XMISC_JTAGEN_WE), static_cast<unsigned int>(XMISC_JTAGEN),
                           "WE", static_cast<unsigned int>(XMISC_ARST_WE), static_cast<unsigned int>(XMISC_ARST),
                           "RC", static_cast<unsigned int>(XMISC_RSTSBB), static_cast<unsigned int>(XMISC_RSTSBB),
                           "WE", static_cast<unsigned int>(XMISC_HVAUTHZD_OVR_WE), static_cast<unsigned int>(XMISC_HVAUTHZD_OVR),
                           "WE", static_cast<unsigned int>(XMISC_DUT_SITE_ON_OVR_WE), static_cast<unsigned int>(XMISC_DUT_SITE_ON_OVR),
                           "WE", static_cast<unsigned int>(XMISC_CLKON_WE), static_cast<unsigned int>(XMISC_CLKON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XSBB", XSBB, 0, 0xfff001ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(XSBB_ERR_RSTA), static_cast<unsigned int>(XSBB_ERR_RSTA),
                           "RC", static_cast<unsigned int>(XSBB_ERR_RSTB), static_cast<unsigned int>(XSBB_ERR_RSTB),
                           "RC", static_cast<unsigned int>(XSBB_ERR_BCNTL), static_cast<unsigned int>(XSBB_ERR_BCNTL),
                           "RC", static_cast<unsigned int>(XSBB_ERR_BCNTH), static_cast<unsigned int>(XSBB_ERR_BCNTH),
                           "RC", static_cast<unsigned int>(XSBB_ERR_HCNTL), static_cast<unsigned int>(XSBB_ERR_HCNTL),
                           "RC", static_cast<unsigned int>(XSBB_ERR_HCNTH), static_cast<unsigned int>(XSBB_ERR_HCNTH),
                           "RC", static_cast<unsigned int>(XSBB_ERR_TMO_WT), static_cast<unsigned int>(XSBB_ERR_TMO_WT),
                           "RC", static_cast<unsigned int>(XSBB_ERR_TMO_RD), static_cast<unsigned int>(XSBB_ERR_TMO_RD),
                           "RC", static_cast<unsigned int>(XSBB_ERR_TMO_R2R), static_cast<unsigned int>(XSBB_ERR_TMO_R2R),
                           "RC", static_cast<unsigned int>(XSBB_ERR_ITR), static_cast<unsigned int>(XSBB_ERR_ITR),
                           "RC", static_cast<unsigned int>(XSBB_ERR_ROV), static_cast<unsigned int>(XSBB_ERR_ROV),
                           "RC", static_cast<unsigned int>(XSBB_ERR_STALL), static_cast<unsigned int>(XSBB_ERR_STALL),
                           "WE", static_cast<unsigned int>(XSBB_TMO_R2R_WE), static_cast<unsigned int>(XSBB_TMO_R2R),
                           "WE", static_cast<unsigned int>(XSBB_TMO_RDAT_WE), static_cast<unsigned int>(XSBB_TMO_RDAT),
                           "WE", static_cast<unsigned int>(XSBB_TMO_WAIT_WE), static_cast<unsigned int>(XSBB_TMO_WAIT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XSLOW", XSLOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("XSYNCEN", XSYNCEN, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XSYNCEN_S8_WE), static_cast<unsigned int>(XSYNCEN_S8),
                           "WE", static_cast<unsigned int>(XSYNCEN_S7_WE), static_cast<unsigned int>(XSYNCEN_S7),
                           "WE", static_cast<unsigned int>(XSYNCEN_S6_WE), static_cast<unsigned int>(XSYNCEN_S6),
                           "WE", static_cast<unsigned int>(XSYNCEN_S5_WE), static_cast<unsigned int>(XSYNCEN_S5),
                           "WE", static_cast<unsigned int>(XSYNCEN_S4_WE), static_cast<unsigned int>(XSYNCEN_S4),
                           "WE", static_cast<unsigned int>(XSYNCEN_S3_WE), static_cast<unsigned int>(XSYNCEN_S3),
                           "WE", static_cast<unsigned int>(XSYNCEN_S2_WE), static_cast<unsigned int>(XSYNCEN_S2),
                           "WE", static_cast<unsigned int>(XSYNCEN_S1_WE), static_cast<unsigned int>(XSYNCEN_S1), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End CPIX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG1
    namespace SPIBUS {
      namespace SMTX { 
     // Begin Module MTX
        // Definitions for MTX::RLY
        constexpr  XDB::REG_ADDR_TYPE RLY = 0x20;
        XDB__REG_STRING_TYPE  RLY_RESOURCES = "0-63";
        constexpr   XDB::REG_MASK_TYPE RLY_DATA_WE = 0xff00;
        constexpr   int RLY_DATA_WE_OFFSET = 8;
        constexpr   int RLY_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_DATA = 0xff;
        constexpr   int RLY_DATA_OFFSET = 0;
        constexpr   int RLY_DATA_RESET = 0x0;
        // Definitions for MTX::WAIT
        constexpr  XDB::REG_ADDR_TYPE WAIT = 0x24;
        constexpr   XDB::REG_MASK_TYPE WAIT_NO_WAIT = 0x8000;
        constexpr   int WAIT_NO_WAIT_OFFSET = 15;
        constexpr   int WAIT_NO_WAIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WAIT_UNUSED = 0x6000;
        constexpr   int WAIT_UNUSED_OFFSET = 13;
        constexpr   int WAIT_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WAIT_DLY = 0x1fff;
        constexpr   int WAIT_DLY_OFFSET = 0;
        constexpr   int WAIT_DLY_RESET = 0x0;
        // Definitions for MTX::DSEL_P
        constexpr  XDB::REG_ADDR_TYPE DSEL_P = 0x30;
        constexpr   XDB::REG_MASK_TYPE DSEL_P_ID_WE = 0x4000;
        constexpr   int DSEL_P_ID_WE_OFFSET = 14;
        constexpr   int DSEL_P_ID_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSEL_P_ID = 0x1ff;
        constexpr   int DSEL_P_ID_OFFSET = 0;
        constexpr   int DSEL_P_ID_RESET = 0x0;
        // Definitions for MTX::DSEL
        constexpr  XDB::REG_ADDR_TYPE DSEL = 0x34;
        constexpr   XDB::REG_MASK_TYPE DSEL_ON = 0x70;
        constexpr   int DSEL_ON_OFFSET = 4;
        constexpr   int DSEL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSEL_UNUSED = 0x8;
        constexpr   int DSEL_UNUSED_OFFSET = 3;
        constexpr   int DSEL_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSEL_OFF = 0x7;
        constexpr   int DSEL_OFF_OFFSET = 0;
        constexpr   int DSEL_OFF_RESET = 0x0;
        // Definitions for MTX::DVAL_P
        constexpr  XDB::REG_ADDR_TYPE DVAL_P = 0x38;
        constexpr   XDB::REG_MASK_TYPE DVAL_P_FIFO_RESET_WE = 0x8000;
        constexpr   int DVAL_P_FIFO_RESET_WE_OFFSET = 15;
        constexpr   int DVAL_P_FIFO_RESET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DVAL_P_FIFO_RESET = 0x4000;
        constexpr   int DVAL_P_FIFO_RESET_OFFSET = 14;
        constexpr   int DVAL_P_FIFO_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DVAL_P_PTR_WE = 0x8;
        constexpr   int DVAL_P_PTR_WE_OFFSET = 3;
        constexpr   int DVAL_P_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DVAL_P_PTR = 0x7;
        constexpr   int DVAL_P_PTR_OFFSET = 0;
        constexpr   int DVAL_P_PTR_RESET = 0x0;
        // Definitions for MTX::DVAL
        constexpr  XDB::REG_ADDR_TYPE DVAL = 0x3c;
        constexpr   XDB::REG_MASK_TYPE DVAL_UNUSED = 0xe000;
        constexpr   int DVAL_UNUSED_OFFSET = 13;
        constexpr   int DVAL_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DVAL_DLY = 0x1fff;
        constexpr   int DVAL_DLY_OFFSET = 0;
        constexpr   int DVAL_DLY_RESET = 0x0;
      // End Module MTX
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
            // Module MTX
            myRegs.add(new XDB::RegisterInfo("DSEL", DSEL, 0, 0x77),
                       new XDB::MemHydrant(512,DSEL_P,DSEL_P_ID));
            myRegs.add(new XDB::RegisterInfo("DSEL_P", DSEL_P, 0, 0x41ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DSEL_P_ID_WE), static_cast<unsigned int>(0x3fff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DVAL", DVAL, 0, 0x0),
                       new XDB::MemHydrant(8,DVAL_P,DVAL_P_PTR));
            myRegs.add(new XDB::RegisterInfo("DVAL_P", DVAL_P, 0, 0xc007),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DVAL_P_FIFO_RESET_WE), static_cast<unsigned int>(DVAL_P_FIFO_RESET),
                           "W", static_cast<unsigned int>(DVAL_P_FIFO_RESET), static_cast<unsigned int>(DVAL_P_FIFO_RESET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RLY", RLY, "0-63", 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RLY_DATA_WE), static_cast<unsigned int>(RLY_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("WAIT", WAIT, 0, 0x9fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(WAIT_NO_WAIT), static_cast<unsigned int>(WAIT_NO_WAIT), static_cast<const char*>(0)));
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
    namespace BIG {
      namespace QFVI { 
     // Begin Module Big_Address
        // Definitions for Big_Address_rev0::QFVI_BDID
        constexpr  XDB::REG_ADDR_TYPE QFVI_BDID = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDID_LTX = 0x4000;
        constexpr   int QFVI_BDID_LTX_OFFSET = 14;
        constexpr   int QFVI_BDID_LTX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDID_PART_NUM = 0x3fff;
        constexpr   int QFVI_BDID_PART_NUM_OFFSET = 0;
        constexpr   int QFVI_BDID_PART_NUM_RESET = 0x61d;
        // Definitions for Big_Address_rev0::QFVI_BDEEPROM
        constexpr  XDB::REG_ADDR_TYPE QFVI_BDEEPROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDEEPROM_FPGA_REV = 0xff00;
        constexpr   int QFVI_BDEEPROM_FPGA_REV_OFFSET = 8;
        constexpr   int QFVI_BDEEPROM_FPGA_REV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDEEPROM_RD = 0x80;
        constexpr   int QFVI_BDEEPROM_RD_OFFSET = 7;
        constexpr   int QFVI_BDEEPROM_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDEEPROM_WE = 0x4;
        constexpr   int QFVI_BDEEPROM_WE_OFFSET = 2;
        constexpr   int QFVI_BDEEPROM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDEEPROM_CLK = 0x2;
        constexpr   int QFVI_BDEEPROM_CLK_OFFSET = 1;
        constexpr   int QFVI_BDEEPROM_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDEEPROM_WD = 0x1;
        constexpr   int QFVI_BDEEPROM_WD_OFFSET = 0;
        constexpr   int QFVI_BDEEPROM_WD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BRD_CSR
        constexpr  XDB::REG_ADDR_TYPE QFVI_BRD_CSR = 0x9;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_CPLD_IF_BUSY = 0xf000;
        constexpr   int QFVI_BRD_CSR_CPLD_IF_BUSY_OFFSET = 12;
        constexpr   int QFVI_BRD_CSR_CPLD_IF_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_CHAN_TIME_OUT = 0xf00;
        constexpr   int QFVI_BRD_CSR_CHAN_TIME_OUT_OFFSET = 8;
        constexpr   int QFVI_BRD_CSR_CHAN_TIME_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_DUT_SITE_ERR = 0x80;
        constexpr   int QFVI_BRD_CSR_DUT_SITE_ERR_OFFSET = 7;
        constexpr   int QFVI_BRD_CSR_DUT_SITE_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_DUT_SITE_ON = 0x40;
        constexpr   int QFVI_BRD_CSR_DUT_SITE_ON_OFFSET = 6;
        constexpr   int QFVI_BRD_CSR_DUT_SITE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_CABLE_ERR = 0x20;
        constexpr   int QFVI_BRD_CSR_CABLE_ERR_OFFSET = 5;
        constexpr   int QFVI_BRD_CSR_CABLE_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_CABLE_CHECK = 0x10;
        constexpr   int QFVI_BRD_CSR_CABLE_CHECK_OFFSET = 4;
        constexpr   int QFVI_BRD_CSR_CABLE_CHECK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_PS_FAN_ERR = 0x8;
        constexpr   int QFVI_BRD_CSR_PS_FAN_ERR_OFFSET = 3;
        constexpr   int QFVI_BRD_CSR_PS_FAN_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_PS_FAN_CHECK = 0x4;
        constexpr   int QFVI_BRD_CSR_PS_FAN_CHECK_OFFSET = 2;
        constexpr   int QFVI_BRD_CSR_PS_FAN_CHECK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_TO = 0x2;
        constexpr   int QFVI_BRD_CSR_TO_OFFSET = 1;
        constexpr   int QFVI_BRD_CSR_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_R0 = 0x1;
        constexpr   int QFVI_BRD_CSR_R0_OFFSET = 0;
        constexpr   int QFVI_BRD_CSR_R0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BRD_CSR_A
        constexpr  XDB::REG_ADDR_TYPE QFVI_BRD_CSR_A = 0x109;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_A_CPLD_IF_BUSY = 0xf000;
        constexpr   int QFVI_BRD_CSR_A_CPLD_IF_BUSY_OFFSET = 12;
        constexpr   int QFVI_BRD_CSR_A_CPLD_IF_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_A_CHAN_TIME_OUT = 0xf00;
        constexpr   int QFVI_BRD_CSR_A_CHAN_TIME_OUT_OFFSET = 8;
        constexpr   int QFVI_BRD_CSR_A_CHAN_TIME_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_A_BRD_CSR = 0xff;
        constexpr   int QFVI_BRD_CSR_A_BRD_CSR_OFFSET = 0;
        constexpr   int QFVI_BRD_CSR_A_BRD_CSR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CH_CSR_L
        constexpr  XDB::REG_ADDR_TYPE QFVI_CH_CSR_L = 0xa;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_L_LOAD_DAC = 0xf000;
        constexpr   int QFVI_CH_CSR_L_LOAD_DAC_OFFSET = 12;
        constexpr   int QFVI_CH_CSR_L_LOAD_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_L_TC_MEAS = 0xf00;
        constexpr   int QFVI_CH_CSR_L_TC_MEAS_OFFSET = 8;
        constexpr   int QFVI_CH_CSR_L_TC_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_L_FIFO_RST = 0xf0;
        constexpr   int QFVI_CH_CSR_L_FIFO_RST_OFFSET = 4;
        constexpr   int QFVI_CH_CSR_L_FIFO_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_L_RST = 0xf;
        constexpr   int QFVI_CH_CSR_L_RST_OFFSET = 0;
        constexpr   int QFVI_CH_CSR_L_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CH_CSR_H
        constexpr  XDB::REG_ADDR_TYPE QFVI_CH_CSR_H = 0x10a;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_H_LOAD_DAC = 0xf000;
        constexpr   int QFVI_CH_CSR_H_LOAD_DAC_OFFSET = 12;
        constexpr   int QFVI_CH_CSR_H_LOAD_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_H_TC_MEAS = 0xf00;
        constexpr   int QFVI_CH_CSR_H_TC_MEAS_OFFSET = 8;
        constexpr   int QFVI_CH_CSR_H_TC_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_H_FIFO_RST = 0xf0;
        constexpr   int QFVI_CH_CSR_H_FIFO_RST_OFFSET = 4;
        constexpr   int QFVI_CH_CSR_H_FIFO_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_H_RST = 0xf;
        constexpr   int QFVI_CH_CSR_H_RST_OFFSET = 0;
        constexpr   int QFVI_CH_CSR_H_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_ON
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_ON = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_LIKE_POWER_UP_RESET = 0x8000;
        constexpr   int QFVI_GATE_ON_LIKE_POWER_UP_RESET_OFFSET = 15;
        constexpr   int QFVI_GATE_ON_LIKE_POWER_UP_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_W5 = 0x2000;
        constexpr   int QFVI_GATE_ON_W5_OFFSET = 13;
        constexpr   int QFVI_GATE_ON_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_IE = 0x1000;
        constexpr   int QFVI_GATE_ON_IE_OFFSET = 12;
        constexpr   int QFVI_GATE_ON_IE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_GATE_STATUS = 0xf00;
        constexpr   int QFVI_GATE_ON_GATE_STATUS_OFFSET = 8;
        constexpr   int QFVI_GATE_ON_GATE_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_W4 = 0x80;
        constexpr   int QFVI_GATE_ON_W4_OFFSET = 7;
        constexpr   int QFVI_GATE_ON_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_G4 = 0x40;
        constexpr   int QFVI_GATE_ON_G4_OFFSET = 6;
        constexpr   int QFVI_GATE_ON_G4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_W3 = 0x20;
        constexpr   int QFVI_GATE_ON_W3_OFFSET = 5;
        constexpr   int QFVI_GATE_ON_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_G3 = 0x10;
        constexpr   int QFVI_GATE_ON_G3_OFFSET = 4;
        constexpr   int QFVI_GATE_ON_G3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_W2 = 0x8;
        constexpr   int QFVI_GATE_ON_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_ON_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_G2 = 0x4;
        constexpr   int QFVI_GATE_ON_G2_OFFSET = 2;
        constexpr   int QFVI_GATE_ON_G2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_W1 = 0x2;
        constexpr   int QFVI_GATE_ON_W1_OFFSET = 1;
        constexpr   int QFVI_GATE_ON_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_G1 = 0x1;
        constexpr   int QFVI_GATE_ON_G1_OFFSET = 0;
        constexpr   int QFVI_GATE_ON_G1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_ON_A
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_ON_A = 0x10b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_GATE_ON = 0xf000;
        constexpr   int QFVI_GATE_ON_A_GATE_ON_OFFSET = 12;
        constexpr   int QFVI_GATE_ON_A_GATE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_GATE_STATUS = 0xf00;
        constexpr   int QFVI_GATE_ON_A_GATE_STATUS_OFFSET = 8;
        constexpr   int QFVI_GATE_ON_A_GATE_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_W4 = 0x80;
        constexpr   int QFVI_GATE_ON_A_W4_OFFSET = 7;
        constexpr   int QFVI_GATE_ON_A_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_G4 = 0x40;
        constexpr   int QFVI_GATE_ON_A_G4_OFFSET = 6;
        constexpr   int QFVI_GATE_ON_A_G4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_W3 = 0x20;
        constexpr   int QFVI_GATE_ON_A_W3_OFFSET = 5;
        constexpr   int QFVI_GATE_ON_A_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_G3 = 0x10;
        constexpr   int QFVI_GATE_ON_A_G3_OFFSET = 4;
        constexpr   int QFVI_GATE_ON_A_G3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_W2 = 0x8;
        constexpr   int QFVI_GATE_ON_A_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_ON_A_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_G2 = 0x4;
        constexpr   int QFVI_GATE_ON_A_G2_OFFSET = 2;
        constexpr   int QFVI_GATE_ON_A_G2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_W1 = 0x2;
        constexpr   int QFVI_GATE_ON_A_W1_OFFSET = 1;
        constexpr   int QFVI_GATE_ON_A_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_G1 = 0x1;
        constexpr   int QFVI_GATE_ON_A_G1_OFFSET = 0;
        constexpr   int QFVI_GATE_ON_A_G1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_SYNC_DRV
        constexpr  XDB::REG_ADDR_TYPE QFVI_SYNC_DRV = 0xc;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W8 = 0x8000;
        constexpr   int QFVI_SYNC_DRV_W8_OFFSET = 15;
        constexpr   int QFVI_SYNC_DRV_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE8 = 0x4000;
        constexpr   int QFVI_SYNC_DRV_DE8_OFFSET = 14;
        constexpr   int QFVI_SYNC_DRV_DE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W7 = 0x2000;
        constexpr   int QFVI_SYNC_DRV_W7_OFFSET = 13;
        constexpr   int QFVI_SYNC_DRV_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE7 = 0x1000;
        constexpr   int QFVI_SYNC_DRV_DE7_OFFSET = 12;
        constexpr   int QFVI_SYNC_DRV_DE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W6 = 0x800;
        constexpr   int QFVI_SYNC_DRV_W6_OFFSET = 11;
        constexpr   int QFVI_SYNC_DRV_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE6 = 0x400;
        constexpr   int QFVI_SYNC_DRV_DE6_OFFSET = 10;
        constexpr   int QFVI_SYNC_DRV_DE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W5 = 0x200;
        constexpr   int QFVI_SYNC_DRV_W5_OFFSET = 9;
        constexpr   int QFVI_SYNC_DRV_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE5 = 0x100;
        constexpr   int QFVI_SYNC_DRV_DE5_OFFSET = 8;
        constexpr   int QFVI_SYNC_DRV_DE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W4 = 0x80;
        constexpr   int QFVI_SYNC_DRV_W4_OFFSET = 7;
        constexpr   int QFVI_SYNC_DRV_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE4 = 0x40;
        constexpr   int QFVI_SYNC_DRV_DE4_OFFSET = 6;
        constexpr   int QFVI_SYNC_DRV_DE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W3 = 0x20;
        constexpr   int QFVI_SYNC_DRV_W3_OFFSET = 5;
        constexpr   int QFVI_SYNC_DRV_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE3 = 0x10;
        constexpr   int QFVI_SYNC_DRV_DE3_OFFSET = 4;
        constexpr   int QFVI_SYNC_DRV_DE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W2 = 0x8;
        constexpr   int QFVI_SYNC_DRV_W2_OFFSET = 3;
        constexpr   int QFVI_SYNC_DRV_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE2 = 0x4;
        constexpr   int QFVI_SYNC_DRV_DE2_OFFSET = 2;
        constexpr   int QFVI_SYNC_DRV_DE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W1 = 0x2;
        constexpr   int QFVI_SYNC_DRV_W1_OFFSET = 1;
        constexpr   int QFVI_SYNC_DRV_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE1 = 0x1;
        constexpr   int QFVI_SYNC_DRV_DE1_OFFSET = 0;
        constexpr   int QFVI_SYNC_DRV_DE1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_SYNC_RCV
        constexpr  XDB::REG_ADDR_TYPE QFVI_SYNC_RCV = 0xd;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W8 = 0x8000;
        constexpr   int QFVI_SYNC_RCV_W8_OFFSET = 15;
        constexpr   int QFVI_SYNC_RCV_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE8 = 0x4000;
        constexpr   int QFVI_SYNC_RCV_RE8_OFFSET = 14;
        constexpr   int QFVI_SYNC_RCV_RE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W7 = 0x2000;
        constexpr   int QFVI_SYNC_RCV_W7_OFFSET = 13;
        constexpr   int QFVI_SYNC_RCV_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE7 = 0x1000;
        constexpr   int QFVI_SYNC_RCV_RE7_OFFSET = 12;
        constexpr   int QFVI_SYNC_RCV_RE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W6 = 0x800;
        constexpr   int QFVI_SYNC_RCV_W6_OFFSET = 11;
        constexpr   int QFVI_SYNC_RCV_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE6 = 0x400;
        constexpr   int QFVI_SYNC_RCV_RE6_OFFSET = 10;
        constexpr   int QFVI_SYNC_RCV_RE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W5 = 0x200;
        constexpr   int QFVI_SYNC_RCV_W5_OFFSET = 9;
        constexpr   int QFVI_SYNC_RCV_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE5 = 0x100;
        constexpr   int QFVI_SYNC_RCV_RE5_OFFSET = 8;
        constexpr   int QFVI_SYNC_RCV_RE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W4 = 0x80;
        constexpr   int QFVI_SYNC_RCV_W4_OFFSET = 7;
        constexpr   int QFVI_SYNC_RCV_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE4 = 0x40;
        constexpr   int QFVI_SYNC_RCV_RE4_OFFSET = 6;
        constexpr   int QFVI_SYNC_RCV_RE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W3 = 0x20;
        constexpr   int QFVI_SYNC_RCV_W3_OFFSET = 5;
        constexpr   int QFVI_SYNC_RCV_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE3 = 0x10;
        constexpr   int QFVI_SYNC_RCV_RE3_OFFSET = 4;
        constexpr   int QFVI_SYNC_RCV_RE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W2 = 0x8;
        constexpr   int QFVI_SYNC_RCV_W2_OFFSET = 3;
        constexpr   int QFVI_SYNC_RCV_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE2 = 0x4;
        constexpr   int QFVI_SYNC_RCV_RE2_OFFSET = 2;
        constexpr   int QFVI_SYNC_RCV_RE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W1 = 0x2;
        constexpr   int QFVI_SYNC_RCV_W1_OFFSET = 1;
        constexpr   int QFVI_SYNC_RCV_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE1 = 0x1;
        constexpr   int QFVI_SYNC_RCV_RE1_OFFSET = 0;
        constexpr   int QFVI_SYNC_RCV_RE1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_SYNC_TEST
        constexpr  XDB::REG_ADDR_TYPE QFVI_SYNC_TEST = 0xe;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_TEST_SYNC_TRIGGER_MASTER = 0x100;
        constexpr   int QFVI_SYNC_TEST_SYNC_TRIGGER_MASTER_OFFSET = 8;
        constexpr   int QFVI_SYNC_TEST_SYNC_TRIGGER_MASTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_TEST_SYNC_CLK_MASTER = 0x1;
        constexpr   int QFVI_SYNC_TEST_SYNC_CLK_MASTER_OFFSET = 0;
        constexpr   int QFVI_SYNC_TEST_SYNC_CLK_MASTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_SYNC_READ
        constexpr  XDB::REG_ADDR_TYPE QFVI_SYNC_READ = 0xf;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_READ_SYNC_TRG_READ = 0xff00;
        constexpr   int QFVI_SYNC_READ_SYNC_TRG_READ_OFFSET = 8;
        constexpr   int QFVI_SYNC_READ_SYNC_TRG_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_READ_SYNC_CLK_READ = 0xff;
        constexpr   int QFVI_SYNC_READ_SYNC_CLK_READ_OFFSET = 0;
        constexpr   int QFVI_SYNC_READ_SYNC_CLK_READ_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RAIL_MISC_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_RAIL_MISC_1 = 0x50;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_1_RP = 0x8000;
        constexpr   int QFVI_RAIL_MISC_1_RP_OFFSET = 15;
        constexpr   int QFVI_RAIL_MISC_1_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_1_W1 = 0x20;
        constexpr   int QFVI_RAIL_MISC_1_W1_OFFSET = 5;
        constexpr   int QFVI_RAIL_MISC_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_1_CH1_RAIL_SW_A = 0x18;
        constexpr   int QFVI_RAIL_MISC_1_CH1_RAIL_SW_A_OFFSET = 3;
        constexpr   int QFVI_RAIL_MISC_1_CH1_RAIL_SW_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_1_W0 = 0x4;
        constexpr   int QFVI_RAIL_MISC_1_W0_OFFSET = 2;
        constexpr   int QFVI_RAIL_MISC_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_1_R1_R0 = 0x3;
        constexpr   int QFVI_RAIL_MISC_1_R1_R0_OFFSET = 0;
        constexpr   int QFVI_RAIL_MISC_1_R1_R0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RAIL_MISC_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_RAIL_MISC_2 = 0x51;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_2_RP = 0x8000;
        constexpr   int QFVI_RAIL_MISC_2_RP_OFFSET = 15;
        constexpr   int QFVI_RAIL_MISC_2_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_2_W1 = 0x20;
        constexpr   int QFVI_RAIL_MISC_2_W1_OFFSET = 5;
        constexpr   int QFVI_RAIL_MISC_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_2_CH2_RAIL_SW_A = 0x18;
        constexpr   int QFVI_RAIL_MISC_2_CH2_RAIL_SW_A_OFFSET = 3;
        constexpr   int QFVI_RAIL_MISC_2_CH2_RAIL_SW_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_2_W0 = 0x4;
        constexpr   int QFVI_RAIL_MISC_2_W0_OFFSET = 2;
        constexpr   int QFVI_RAIL_MISC_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_2_R1_R0 = 0x3;
        constexpr   int QFVI_RAIL_MISC_2_R1_R0_OFFSET = 0;
        constexpr   int QFVI_RAIL_MISC_2_R1_R0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RAIL_MISC_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_RAIL_MISC_3 = 0x52;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_3_RP = 0x8000;
        constexpr   int QFVI_RAIL_MISC_3_RP_OFFSET = 15;
        constexpr   int QFVI_RAIL_MISC_3_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_3_W1 = 0x20;
        constexpr   int QFVI_RAIL_MISC_3_W1_OFFSET = 5;
        constexpr   int QFVI_RAIL_MISC_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_3_CH3_RAIL_SW_A = 0x18;
        constexpr   int QFVI_RAIL_MISC_3_CH3_RAIL_SW_A_OFFSET = 3;
        constexpr   int QFVI_RAIL_MISC_3_CH3_RAIL_SW_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_3_W0 = 0x4;
        constexpr   int QFVI_RAIL_MISC_3_W0_OFFSET = 2;
        constexpr   int QFVI_RAIL_MISC_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_3_R1_R0 = 0x3;
        constexpr   int QFVI_RAIL_MISC_3_R1_R0_OFFSET = 0;
        constexpr   int QFVI_RAIL_MISC_3_R1_R0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RAIL_MISC_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_RAIL_MISC_4 = 0x53;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_4_RP = 0x8000;
        constexpr   int QFVI_RAIL_MISC_4_RP_OFFSET = 15;
        constexpr   int QFVI_RAIL_MISC_4_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_4_W1 = 0x20;
        constexpr   int QFVI_RAIL_MISC_4_W1_OFFSET = 5;
        constexpr   int QFVI_RAIL_MISC_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_4_CH4_RAIL_SW_A = 0x18;
        constexpr   int QFVI_RAIL_MISC_4_CH4_RAIL_SW_A_OFFSET = 3;
        constexpr   int QFVI_RAIL_MISC_4_CH4_RAIL_SW_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_4_W0 = 0x4;
        constexpr   int QFVI_RAIL_MISC_4_W0_OFFSET = 2;
        constexpr   int QFVI_RAIL_MISC_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_4_R1_R0 = 0x3;
        constexpr   int QFVI_RAIL_MISC_4_R1_R0_OFFSET = 0;
        constexpr   int QFVI_RAIL_MISC_4_R1_R0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RDAC_DATA_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_RDAC_DATA_1 = 0x54;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_1_R1 = 0x8000;
        constexpr   int QFVI_RDAC_DATA_1_R1_OFFSET = 15;
        constexpr   int QFVI_RDAC_DATA_1_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_1_SPD = 0x4000;
        constexpr   int QFVI_RDAC_DATA_1_SPD_OFFSET = 14;
        constexpr   int QFVI_RDAC_DATA_1_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_1_PWR = 0x2000;
        constexpr   int QFVI_RDAC_DATA_1_PWR_OFFSET = 13;
        constexpr   int QFVI_RDAC_DATA_1_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_1_R0 = 0x1000;
        constexpr   int QFVI_RDAC_DATA_1_R0_OFFSET = 12;
        constexpr   int QFVI_RDAC_DATA_1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_1_DATA = 0xfff;
        constexpr   int QFVI_RDAC_DATA_1_DATA_OFFSET = 0;
        constexpr   int QFVI_RDAC_DATA_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RDAC_DATA_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_RDAC_DATA_2 = 0x55;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_2_R1 = 0x8000;
        constexpr   int QFVI_RDAC_DATA_2_R1_OFFSET = 15;
        constexpr   int QFVI_RDAC_DATA_2_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_2_SPD = 0x4000;
        constexpr   int QFVI_RDAC_DATA_2_SPD_OFFSET = 14;
        constexpr   int QFVI_RDAC_DATA_2_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_2_PWR = 0x2000;
        constexpr   int QFVI_RDAC_DATA_2_PWR_OFFSET = 13;
        constexpr   int QFVI_RDAC_DATA_2_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_2_R0 = 0x1000;
        constexpr   int QFVI_RDAC_DATA_2_R0_OFFSET = 12;
        constexpr   int QFVI_RDAC_DATA_2_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_2_DATA = 0xfff;
        constexpr   int QFVI_RDAC_DATA_2_DATA_OFFSET = 0;
        constexpr   int QFVI_RDAC_DATA_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RDAC_DATA_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_RDAC_DATA_3 = 0x56;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_3_R1 = 0x8000;
        constexpr   int QFVI_RDAC_DATA_3_R1_OFFSET = 15;
        constexpr   int QFVI_RDAC_DATA_3_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_3_SPD = 0x4000;
        constexpr   int QFVI_RDAC_DATA_3_SPD_OFFSET = 14;
        constexpr   int QFVI_RDAC_DATA_3_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_3_PWR = 0x2000;
        constexpr   int QFVI_RDAC_DATA_3_PWR_OFFSET = 13;
        constexpr   int QFVI_RDAC_DATA_3_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_3_R0 = 0x1000;
        constexpr   int QFVI_RDAC_DATA_3_R0_OFFSET = 12;
        constexpr   int QFVI_RDAC_DATA_3_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_3_DATA = 0xfff;
        constexpr   int QFVI_RDAC_DATA_3_DATA_OFFSET = 0;
        constexpr   int QFVI_RDAC_DATA_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RDAC_DATA_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_RDAC_DATA_4 = 0x57;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_4_R1 = 0x8000;
        constexpr   int QFVI_RDAC_DATA_4_R1_OFFSET = 15;
        constexpr   int QFVI_RDAC_DATA_4_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_4_SPD = 0x4000;
        constexpr   int QFVI_RDAC_DATA_4_SPD_OFFSET = 14;
        constexpr   int QFVI_RDAC_DATA_4_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_4_PWR = 0x2000;
        constexpr   int QFVI_RDAC_DATA_4_PWR_OFFSET = 13;
        constexpr   int QFVI_RDAC_DATA_4_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_4_R0 = 0x1000;
        constexpr   int QFVI_RDAC_DATA_4_R0_OFFSET = 12;
        constexpr   int QFVI_RDAC_DATA_4_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_4_DATA = 0xfff;
        constexpr   int QFVI_RDAC_DATA_4_DATA_OFFSET = 0;
        constexpr   int QFVI_RDAC_DATA_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_I_SHARE_ERR
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_I_SHARE_ERR = 0x58;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN8MSTR_ERR = 0x80;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN8MSTR_ERR_OFFSET = 7;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN8MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN7MSTR_ERR = 0x40;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN7MSTR_ERR_OFFSET = 6;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN7MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN6MSTR_ERR = 0x20;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN6MSTR_ERR_OFFSET = 5;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN6MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN5MSTR_ERR = 0x10;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN5MSTR_ERR_OFFSET = 4;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN5MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN4MSTR_ERR = 0x8;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN4MSTR_ERR_OFFSET = 3;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN4MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN3MSTR_ERR = 0x4;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN3MSTR_ERR_OFFSET = 2;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN3MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN2MSTR_ERR = 0x2;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN2MSTR_ERR_OFFSET = 1;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN2MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN1MSTR_ERR = 0x1;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN1MSTR_ERR_OFFSET = 0;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN1MSTR_ERR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_SHADOW_REG
        constexpr  XDB::REG_ADDR_TYPE QFVI_SHADOW_REG = 0x59;
        constexpr   XDB::REG_MASK_TYPE QFVI_SHADOW_REG_RLY_MOD_IN = 0xff;
        constexpr   int QFVI_SHADOW_REG_RLY_MOD_IN_OFFSET = 0;
        constexpr   int QFVI_SHADOW_REG_RLY_MOD_IN_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_1 = 0x5a;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W7 = 0x8000;
        constexpr   int QFVI_RLY_1_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_1_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_HFC = 0x4000;
        constexpr   int QFVI_RLY_1_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_1_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W6 = 0x2000;
        constexpr   int QFVI_RLY_1_W6_OFFSET = 13;
        constexpr   int QFVI_RLY_1_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_LFC = 0x1000;
        constexpr   int QFVI_RLY_1_LFC_OFFSET = 12;
        constexpr   int QFVI_RLY_1_LFC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W5 = 0x800;
        constexpr   int QFVI_RLY_1_W5_OFFSET = 11;
        constexpr   int QFVI_RLY_1_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_GC = 0x400;
        constexpr   int QFVI_RLY_1_GC_OFFSET = 10;
        constexpr   int QFVI_RLY_1_GC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W4 = 0x200;
        constexpr   int QFVI_RLY_1_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_1_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_LLS = 0x100;
        constexpr   int QFVI_RLY_1_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_1_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W3 = 0x80;
        constexpr   int QFVI_RLY_1_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_RHS1 = 0x40;
        constexpr   int QFVI_RLY_1_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_1_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W2 = 0x20;
        constexpr   int QFVI_RLY_1_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_RLS1 = 0x10;
        constexpr   int QFVI_RLY_1_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_1_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W1 = 0x8;
        constexpr   int QFVI_RLY_1_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_FH1 = 0x4;
        constexpr   int QFVI_RLY_1_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_1_FH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W0 = 0x2;
        constexpr   int QFVI_RLY_1_W0_OFFSET = 1;
        constexpr   int QFVI_RLY_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_FL1 = 0x1;
        constexpr   int QFVI_RLY_1_FL1_OFFSET = 0;
        constexpr   int QFVI_RLY_1_FL1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_2 = 0x5b;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W7 = 0x8000;
        constexpr   int QFVI_RLY_2_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_2_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_HFC = 0x4000;
        constexpr   int QFVI_RLY_2_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_2_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W6 = 0x2000;
        constexpr   int QFVI_RLY_2_W6_OFFSET = 13;
        constexpr   int QFVI_RLY_2_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_LFC = 0x1000;
        constexpr   int QFVI_RLY_2_LFC_OFFSET = 12;
        constexpr   int QFVI_RLY_2_LFC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W5 = 0x800;
        constexpr   int QFVI_RLY_2_W5_OFFSET = 11;
        constexpr   int QFVI_RLY_2_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_GC = 0x400;
        constexpr   int QFVI_RLY_2_GC_OFFSET = 10;
        constexpr   int QFVI_RLY_2_GC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W4 = 0x200;
        constexpr   int QFVI_RLY_2_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_2_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_LLS = 0x100;
        constexpr   int QFVI_RLY_2_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_2_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W3 = 0x80;
        constexpr   int QFVI_RLY_2_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_2_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_RHS1 = 0x40;
        constexpr   int QFVI_RLY_2_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_2_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W2 = 0x20;
        constexpr   int QFVI_RLY_2_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_RLS1 = 0x10;
        constexpr   int QFVI_RLY_2_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_2_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W1 = 0x8;
        constexpr   int QFVI_RLY_2_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_FH1 = 0x4;
        constexpr   int QFVI_RLY_2_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_2_FH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W0 = 0x2;
        constexpr   int QFVI_RLY_2_W0_OFFSET = 1;
        constexpr   int QFVI_RLY_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_FL1 = 0x1;
        constexpr   int QFVI_RLY_2_FL1_OFFSET = 0;
        constexpr   int QFVI_RLY_2_FL1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_3 = 0x5c;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W7 = 0x8000;
        constexpr   int QFVI_RLY_3_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_3_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_HFC = 0x4000;
        constexpr   int QFVI_RLY_3_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_3_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W6 = 0x2000;
        constexpr   int QFVI_RLY_3_W6_OFFSET = 13;
        constexpr   int QFVI_RLY_3_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_LFC = 0x1000;
        constexpr   int QFVI_RLY_3_LFC_OFFSET = 12;
        constexpr   int QFVI_RLY_3_LFC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W5 = 0x800;
        constexpr   int QFVI_RLY_3_W5_OFFSET = 11;
        constexpr   int QFVI_RLY_3_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_GC = 0x400;
        constexpr   int QFVI_RLY_3_GC_OFFSET = 10;
        constexpr   int QFVI_RLY_3_GC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W4 = 0x200;
        constexpr   int QFVI_RLY_3_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_3_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_LLS = 0x100;
        constexpr   int QFVI_RLY_3_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_3_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W3 = 0x80;
        constexpr   int QFVI_RLY_3_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_3_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_RHS1 = 0x40;
        constexpr   int QFVI_RLY_3_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_3_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W2 = 0x20;
        constexpr   int QFVI_RLY_3_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_RLS1 = 0x10;
        constexpr   int QFVI_RLY_3_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_3_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W1 = 0x8;
        constexpr   int QFVI_RLY_3_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_FH1 = 0x4;
        constexpr   int QFVI_RLY_3_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_3_FH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W0 = 0x2;
        constexpr   int QFVI_RLY_3_W0_OFFSET = 1;
        constexpr   int QFVI_RLY_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_FL1 = 0x1;
        constexpr   int QFVI_RLY_3_FL1_OFFSET = 0;
        constexpr   int QFVI_RLY_3_FL1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_4 = 0x5d;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W7 = 0x8000;
        constexpr   int QFVI_RLY_4_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_4_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_HFC = 0x4000;
        constexpr   int QFVI_RLY_4_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_4_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W6 = 0x2000;
        constexpr   int QFVI_RLY_4_W6_OFFSET = 13;
        constexpr   int QFVI_RLY_4_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_LFC = 0x1000;
        constexpr   int QFVI_RLY_4_LFC_OFFSET = 12;
        constexpr   int QFVI_RLY_4_LFC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W5 = 0x800;
        constexpr   int QFVI_RLY_4_W5_OFFSET = 11;
        constexpr   int QFVI_RLY_4_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_GC = 0x400;
        constexpr   int QFVI_RLY_4_GC_OFFSET = 10;
        constexpr   int QFVI_RLY_4_GC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W4 = 0x200;
        constexpr   int QFVI_RLY_4_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_4_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_LLS = 0x100;
        constexpr   int QFVI_RLY_4_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_4_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W3 = 0x80;
        constexpr   int QFVI_RLY_4_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_4_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_RHS1 = 0x40;
        constexpr   int QFVI_RLY_4_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_4_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W2 = 0x20;
        constexpr   int QFVI_RLY_4_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_RLS1 = 0x10;
        constexpr   int QFVI_RLY_4_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_4_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W1 = 0x8;
        constexpr   int QFVI_RLY_4_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_FH1 = 0x4;
        constexpr   int QFVI_RLY_4_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_4_FH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W0 = 0x2;
        constexpr   int QFVI_RLY_4_W0_OFFSET = 1;
        constexpr   int QFVI_RLY_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_FL1 = 0x1;
        constexpr   int QFVI_RLY_4_FL1_OFFSET = 0;
        constexpr   int QFVI_RLY_4_FL1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_5 = 0x15a;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_W7 = 0x8000;
        constexpr   int QFVI_RLY_5_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_5_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_HFC = 0x4000;
        constexpr   int QFVI_RLY_5_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_5_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_W4 = 0x200;
        constexpr   int QFVI_RLY_5_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_5_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_LLS = 0x100;
        constexpr   int QFVI_RLY_5_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_5_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_W3 = 0x80;
        constexpr   int QFVI_RLY_5_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_5_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_RHS1 = 0x40;
        constexpr   int QFVI_RLY_5_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_5_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_W2 = 0x20;
        constexpr   int QFVI_RLY_5_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_RLS1 = 0x10;
        constexpr   int QFVI_RLY_5_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_5_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_W1 = 0x8;
        constexpr   int QFVI_RLY_5_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_5_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_FH1 = 0x4;
        constexpr   int QFVI_RLY_5_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_5_FH1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_6 = 0x15b;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_W7 = 0x8000;
        constexpr   int QFVI_RLY_6_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_6_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_HFC = 0x4000;
        constexpr   int QFVI_RLY_6_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_6_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_W4 = 0x200;
        constexpr   int QFVI_RLY_6_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_6_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_LLS = 0x100;
        constexpr   int QFVI_RLY_6_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_6_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_W3 = 0x80;
        constexpr   int QFVI_RLY_6_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_6_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_RHS1 = 0x40;
        constexpr   int QFVI_RLY_6_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_6_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_W2 = 0x20;
        constexpr   int QFVI_RLY_6_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_RLS1 = 0x10;
        constexpr   int QFVI_RLY_6_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_6_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_W1 = 0x8;
        constexpr   int QFVI_RLY_6_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_6_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_FH1 = 0x4;
        constexpr   int QFVI_RLY_6_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_6_FH1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_7 = 0x15c;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_W7 = 0x8000;
        constexpr   int QFVI_RLY_7_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_7_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_HFC = 0x4000;
        constexpr   int QFVI_RLY_7_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_7_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_W4 = 0x200;
        constexpr   int QFVI_RLY_7_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_7_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_LLS = 0x100;
        constexpr   int QFVI_RLY_7_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_7_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_W3 = 0x80;
        constexpr   int QFVI_RLY_7_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_7_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_RHS1 = 0x40;
        constexpr   int QFVI_RLY_7_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_7_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_W2 = 0x20;
        constexpr   int QFVI_RLY_7_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_RLS1 = 0x10;
        constexpr   int QFVI_RLY_7_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_7_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_W1 = 0x8;
        constexpr   int QFVI_RLY_7_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_7_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_FH1 = 0x4;
        constexpr   int QFVI_RLY_7_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_7_FH1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_8 = 0x15d;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_W7 = 0x8000;
        constexpr   int QFVI_RLY_8_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_8_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_HFC = 0x4000;
        constexpr   int QFVI_RLY_8_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_8_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_W4 = 0x200;
        constexpr   int QFVI_RLY_8_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_8_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_LLS = 0x100;
        constexpr   int QFVI_RLY_8_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_8_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_W3 = 0x80;
        constexpr   int QFVI_RLY_8_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_8_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_RHS1 = 0x40;
        constexpr   int QFVI_RLY_8_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_8_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_W2 = 0x20;
        constexpr   int QFVI_RLY_8_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_RLS1 = 0x10;
        constexpr   int QFVI_RLY_8_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_8_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_W1 = 0x8;
        constexpr   int QFVI_RLY_8_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_8_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_FH1 = 0x4;
        constexpr   int QFVI_RLY_8_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_8_FH1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_I_SHARE_L
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_I_SHARE_L = 0x5e;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH2MSTR_WE = 0x800;
        constexpr   int QFVI_RLY_I_SHARE_L_CH2MSTR_WE_OFFSET = 11;
        constexpr   int QFVI_RLY_I_SHARE_L_CH2MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH2MSTR = 0x700;
        constexpr   int QFVI_RLY_I_SHARE_L_CH2MSTR_OFFSET = 8;
        constexpr   int QFVI_RLY_I_SHARE_L_CH2MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH3MSTR_WE = 0x80;
        constexpr   int QFVI_RLY_I_SHARE_L_CH3MSTR_WE_OFFSET = 7;
        constexpr   int QFVI_RLY_I_SHARE_L_CH3MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH3MSTR = 0x70;
        constexpr   int QFVI_RLY_I_SHARE_L_CH3MSTR_OFFSET = 4;
        constexpr   int QFVI_RLY_I_SHARE_L_CH3MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH4MSTR_WE = 0x8;
        constexpr   int QFVI_RLY_I_SHARE_L_CH4MSTR_WE_OFFSET = 3;
        constexpr   int QFVI_RLY_I_SHARE_L_CH4MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH4MSTR = 0x7;
        constexpr   int QFVI_RLY_I_SHARE_L_CH4MSTR_OFFSET = 0;
        constexpr   int QFVI_RLY_I_SHARE_L_CH4MSTR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_I_SHARE_H
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_I_SHARE_H = 0x15e;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH5MSTR_WE = 0x8000;
        constexpr   int QFVI_RLY_I_SHARE_H_CH5MSTR_WE_OFFSET = 15;
        constexpr   int QFVI_RLY_I_SHARE_H_CH5MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH5MSTR = 0x7000;
        constexpr   int QFVI_RLY_I_SHARE_H_CH5MSTR_OFFSET = 12;
        constexpr   int QFVI_RLY_I_SHARE_H_CH5MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH6MSTR_WE = 0x800;
        constexpr   int QFVI_RLY_I_SHARE_H_CH6MSTR_WE_OFFSET = 11;
        constexpr   int QFVI_RLY_I_SHARE_H_CH6MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH6MSTR = 0x700;
        constexpr   int QFVI_RLY_I_SHARE_H_CH6MSTR_OFFSET = 8;
        constexpr   int QFVI_RLY_I_SHARE_H_CH6MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH7MSTR_WE = 0x80;
        constexpr   int QFVI_RLY_I_SHARE_H_CH7MSTR_WE_OFFSET = 7;
        constexpr   int QFVI_RLY_I_SHARE_H_CH7MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH7MSTR = 0x70;
        constexpr   int QFVI_RLY_I_SHARE_H_CH7MSTR_OFFSET = 4;
        constexpr   int QFVI_RLY_I_SHARE_H_CH7MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH8MSTR_WE = 0x8;
        constexpr   int QFVI_RLY_I_SHARE_H_CH8MSTR_WE_OFFSET = 3;
        constexpr   int QFVI_RLY_I_SHARE_H_CH8MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH8MSTR = 0x7;
        constexpr   int QFVI_RLY_I_SHARE_H_CH8MSTR_OFFSET = 0;
        constexpr   int QFVI_RLY_I_SHARE_H_CH8MSTR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_FORCE_CAL_L_DLY
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_FORCE_CAL_L_DLY = 0x5f;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_FORCE_CAL_L_DLY_WCS5 = 0xf0;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_WCS5_OFFSET = 4;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_WCS5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_FORCE_CAL_L_DLY_W4 = 0x8;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W4_OFFSET = 3;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_FORCE_CAL_L_DLY_W3 = 0x4;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W3_OFFSET = 2;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_FORCE_CAL_L_DLY_W2 = 0x2;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W2_OFFSET = 1;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_FORCE_CAL_L_DLY_W1 = 0x1;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W1_OFFSET = 0;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_1 = 0x60;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_1_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_1_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_1_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_2 = 0x61;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_2_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_2_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_2_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_3 = 0x62;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_3_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_3_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_3_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_4 = 0x63;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_4_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_4_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_4_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_5 = 0x160;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_5_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_5_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_5_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_6 = 0x161;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_6_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_6_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_6_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_7 = 0x162;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_7_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_7_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_7_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_8 = 0x163;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_8_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_8_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_8_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_1 = 0x64;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_1_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_1_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_1_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_2 = 0x65;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_2_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_2_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_2_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_3 = 0x66;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_3_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_3_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_3_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_4 = 0x67;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_4_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_4_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_4_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_5 = 0x164;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_5_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_5_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_5_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_6 = 0x165;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_6_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_6_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_6_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_7 = 0x166;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_7_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_7_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_7_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_8 = 0x167;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_8_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_8_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_8_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_1 = 0x68;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_1_DATA = 0xffff;
        constexpr   int QFVI_FIFO_1_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_2 = 0x69;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_2_DATA = 0xffff;
        constexpr   int QFVI_FIFO_2_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_3 = 0x6a;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_3_DATA = 0xffff;
        constexpr   int QFVI_FIFO_3_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_4 = 0x6b;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_4_DATA = 0xffff;
        constexpr   int QFVI_FIFO_4_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_5 = 0x168;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_5_DATA = 0xffff;
        constexpr   int QFVI_FIFO_5_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_6 = 0x169;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_6_DATA = 0xffff;
        constexpr   int QFVI_FIFO_6_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_7 = 0x16a;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_7_DATA = 0xffff;
        constexpr   int QFVI_FIFO_7_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_8 = 0x16b;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_8_DATA = 0xffff;
        constexpr   int QFVI_FIFO_8_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_1 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_1_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_1_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_1_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_2 = 0x6d;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_2_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_2_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_2_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_3 = 0x6e;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_3_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_3_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_3_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_4 = 0x6f;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_4_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_4_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_4_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_5 = 0x16c;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_5_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_5_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_5_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_6 = 0x16d;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_6_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_6_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_6_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_7 = 0x16e;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_7_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_7_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_7_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_8 = 0x16f;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_8_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_8_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_8_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_STAT_41
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_STAT_41 = 0x70;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_41_FIFO_OVERFLOW = 0xf000;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_OVERFLOW_OFFSET = 12;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_41_FIFO_UNDERFLOW = 0xf00;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_UNDERFLOW_OFFSET = 8;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_41_FIFO_FULL = 0xf0;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_FULL_OFFSET = 4;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_41_FIFO_EMPTY = 0xf;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_EMPTY_OFFSET = 0;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_EMPTY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_STAT_85
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_STAT_85 = 0x170;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_85_FIFO_OVERFLOW = 0xf000;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_OVERFLOW_OFFSET = 12;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_85_FIFO_UNDERFLOW = 0xf00;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_UNDERFLOW_OFFSET = 8;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_85_FIFO_FULL = 0xf0;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_FULL_OFFSET = 4;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_85_FIFO_EMPTY = 0xf;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_EMPTY_OFFSET = 0;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_EMPTY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_STAT
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_STAT = 0x71;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_STAT_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_MEAS_STAT_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_MEAS_STAT_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_1 = 0x74;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_1_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_1_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_1_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_1_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_1_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_1_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_1_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_1_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_1_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_1_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_1_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_2 = 0x75;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_2_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_2_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_2_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_2_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_2_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_2_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_2_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_2_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_2_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_2_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_2_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_3 = 0x76;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_3_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_3_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_3_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_3_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_3_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_3_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_3_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_3_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_3_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_3_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_3_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_4 = 0x77;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_4_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_4_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_4_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_4_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_4_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_4_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_4_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_4_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_4_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_4_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_4_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_5 = 0x174;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_5_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_5_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_5_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_5_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_5_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_5_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_5_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_5_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_5_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_5_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_5_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_5_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_6 = 0x175;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_6_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_6_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_6_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_6_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_6_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_6_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_6_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_6_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_6_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_6_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_6_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_6_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_7 = 0x176;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_7_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_7_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_7_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_7_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_7_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_7_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_7_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_7_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_7_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_7_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_7_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_7_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_8 = 0x177;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_8_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_8_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_8_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_8_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_8_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_8_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_8_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_8_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_8_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_8_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_8_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_8_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_1 = 0x78;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_1_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_1_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_1_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_2 = 0x79;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_2_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_2_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_2_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_3 = 0x7a;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_3_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_3_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_3_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_4 = 0x7b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_4_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_4_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_4_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_5 = 0x178;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_5_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_5_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_5_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_6 = 0x179;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_6_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_6_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_6_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_7 = 0x17a;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_7_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_7_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_7_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_8 = 0x17b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_8_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_8_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_8_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_1 = 0x7c;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_1_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_1_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_1_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_1_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_1_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_2 = 0x7d;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_2_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_2_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_2_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_2_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_2_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_3 = 0x7e;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_3_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_3_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_3_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_3_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_3_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_4 = 0x7f;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_4_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_4_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_4_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_4_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_4_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_5 = 0x17c;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_5_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_5_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_5_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_5_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_5_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_6 = 0x17d;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_6_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_6_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_6_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_6_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_6_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_7 = 0x17e;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_7_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_7_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_7_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_7_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_7_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_8 = 0x17f;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_8_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_8_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_8_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_8_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_8_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_1 = 0x80;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_1_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_1_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_2 = 0x81;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_2_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_2_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_3 = 0x82;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_3_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_3_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_4 = 0x83;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_4_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_4_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_5 = 0x180;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_5_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_5_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_6 = 0x181;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_6_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_6_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_7 = 0x182;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_7_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_7_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_8 = 0x183;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_8_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_8_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_1 = 0x84;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_1_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_1_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_1_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_1_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_1_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_1_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_2 = 0x85;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_2_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_2_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_2_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_2_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_2_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_2_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_3 = 0x86;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_3_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_3_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_3_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_3_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_3_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_3_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_4 = 0x87;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_4_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_4_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_4_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_4_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_4_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_4_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_5 = 0x184;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_5_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_5_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_5_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_5_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_5_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_5_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_6 = 0x185;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_6_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_6_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_6_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_6_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_6_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_6_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_7 = 0x186;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_7_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_7_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_7_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_7_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_7_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_7_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_8 = 0x187;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_8_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_8_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_8_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_8_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_8_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_8_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_LF_CAL_DELAY
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_LF_CAL_DELAY = 0x89;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_LF_CAL_DELAY_DELAY = 0xffff;
        constexpr   int QFVI_RLY_LF_CAL_DELAY_DELAY_OFFSET = 0;
        constexpr   int QFVI_RLY_LF_CAL_DELAY_DELAY_RESET = 0x5161;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG = 0x8e;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_ANY_REG
        constexpr  XDB::REG_ADDR_TYPE QFVI_ANY_REG = 0x8f;
        constexpr   XDB::REG_MASK_TYPE QFVI_ANY_REG_DATA = 0xffff;
        constexpr   int QFVI_ANY_REG_DATA_OFFSET = 0;
        constexpr   int QFVI_ANY_REG_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_00
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_00 = 0x90;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_00_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_00_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_00_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_01
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_01 = 0x91;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_01_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_01_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_01_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_02
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_02 = 0x92;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_02_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_02_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_02_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_03
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_03 = 0x93;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_03_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_03_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_03_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_10
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_10 = 0x94;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_10_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_10_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_10_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_11
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_11 = 0x95;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_11_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_11_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_11_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_12
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_12 = 0x96;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_12_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_12_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_12_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_13
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_13 = 0x97;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_13_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_13_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_13_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_20
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_20 = 0x98;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_20_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_20_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_20_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_21
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_21 = 0x99;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_21_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_21_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_21_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_22
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_22 = 0x9a;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_22_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_22_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_22_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_23
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_23 = 0x9b;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_23_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_23_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_23_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_30
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_30 = 0x9c;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_30_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_30_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_30_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_31
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_31 = 0x9d;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_31_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_31_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_31_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_32
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_32 = 0x9e;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_32_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_32_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_32_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_33
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_33 = 0x9f;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_33_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_33_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_33_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_40
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_40 = 0x190;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_40_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_40_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_40_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_41
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_41 = 0x191;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_41_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_41_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_41_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_42
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_42 = 0x192;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_42_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_42_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_42_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_43
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_43 = 0x193;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_43_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_43_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_43_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_50
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_50 = 0x194;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_50_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_50_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_50_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_51
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_51 = 0x195;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_51_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_51_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_51_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_52
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_52 = 0x196;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_52_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_52_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_52_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_53
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_53 = 0x197;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_53_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_53_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_53_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_60
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_60 = 0x198;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_60_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_60_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_60_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_61
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_61 = 0x199;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_61_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_61_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_61_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_62
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_62 = 0x19a;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_62_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_62_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_62_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_63
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_63 = 0x19b;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_63_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_63_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_63_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_70
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_70 = 0x19c;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_70_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_70_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_70_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_71
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_71 = 0x19d;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_71_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_71_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_71_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_72
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_72 = 0x19e;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_72_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_72_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_72_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_73
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_73 = 0x19f;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_73_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_73_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_73_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_1 = 0x10;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_1_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_1_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_1_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_2 = 0x20;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_2_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_2_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_2_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_3 = 0x30;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_3_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_3_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_3_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_4 = 0x40;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_4_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_4_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_4_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_5 = 0x110;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_5_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_5_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_5_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_6 = 0x120;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_6_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_6_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_6_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_7 = 0x130;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_7_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_7_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_7_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_8 = 0x140;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_8_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_8_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_8_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_1 = 0x11;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_SM = 0x8000;
        constexpr   int QFVI_CSR1_1_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_1_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_1_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_1_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_1_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_1_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_1_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_1_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_CLT = 0x400;
        constexpr   int QFVI_CSR1_1_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_1_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_1_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_1_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_1_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_1_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_1_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_1_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_1_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_1_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_RST = 0x1;
        constexpr   int QFVI_CSR1_1_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_1_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_2 = 0x21;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_SM = 0x8000;
        constexpr   int QFVI_CSR1_2_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_2_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_2_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_2_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_2_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_2_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_2_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_2_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_CLT = 0x400;
        constexpr   int QFVI_CSR1_2_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_2_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_2_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_2_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_2_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_2_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_2_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_2_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_2_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_2_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_RST = 0x1;
        constexpr   int QFVI_CSR1_2_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_2_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_3 = 0x31;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_SM = 0x8000;
        constexpr   int QFVI_CSR1_3_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_3_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_3_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_3_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_3_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_3_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_3_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_3_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_CLT = 0x400;
        constexpr   int QFVI_CSR1_3_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_3_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_3_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_3_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_3_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_3_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_3_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_3_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_3_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_3_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_RST = 0x1;
        constexpr   int QFVI_CSR1_3_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_3_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_4 = 0x41;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_SM = 0x8000;
        constexpr   int QFVI_CSR1_4_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_4_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_4_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_4_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_4_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_4_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_4_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_4_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_CLT = 0x400;
        constexpr   int QFVI_CSR1_4_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_4_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_4_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_4_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_4_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_4_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_4_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_4_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_4_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_4_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_RST = 0x1;
        constexpr   int QFVI_CSR1_4_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_4_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_5 = 0x111;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_SM = 0x8000;
        constexpr   int QFVI_CSR1_5_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_5_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_5_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_5_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_5_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_5_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_5_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_5_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_CLT = 0x400;
        constexpr   int QFVI_CSR1_5_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_5_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_5_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_5_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_5_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_5_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_5_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_5_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_5_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_5_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_RST = 0x1;
        constexpr   int QFVI_CSR1_5_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_5_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_6 = 0x121;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_SM = 0x8000;
        constexpr   int QFVI_CSR1_6_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_6_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_6_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_6_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_6_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_6_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_6_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_6_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_CLT = 0x400;
        constexpr   int QFVI_CSR1_6_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_6_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_6_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_6_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_6_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_6_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_6_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_6_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_6_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_6_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_RST = 0x1;
        constexpr   int QFVI_CSR1_6_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_6_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_7 = 0x131;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_SM = 0x8000;
        constexpr   int QFVI_CSR1_7_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_7_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_7_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_7_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_7_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_7_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_7_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_7_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_CLT = 0x400;
        constexpr   int QFVI_CSR1_7_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_7_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_7_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_7_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_7_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_7_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_7_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_7_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_7_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_7_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_RST = 0x1;
        constexpr   int QFVI_CSR1_7_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_7_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_8 = 0x141;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_SM = 0x8000;
        constexpr   int QFVI_CSR1_8_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_8_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_8_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_8_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_8_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_8_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_8_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_8_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_CLT = 0x400;
        constexpr   int QFVI_CSR1_8_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_8_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_8_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_8_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_8_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_8_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_8_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_8_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_8_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_8_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_RST = 0x1;
        constexpr   int QFVI_CSR1_8_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_8_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR2_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_1 = 0x12;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W6 = 0x8000;
        constexpr   int QFVI_CSR2_1_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_1_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_DM = 0x4000;
        constexpr   int QFVI_CSR2_1_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_1_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W5 = 0x2000;
        constexpr   int QFVI_CSR2_1_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_1_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_1_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_1_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W4 = 0x800;
        constexpr   int QFVI_CSR2_1_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_1_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_IN = 0x400;
        constexpr   int QFVI_CSR2_1_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_1_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W3 = 0x200;
        constexpr   int QFVI_CSR2_1_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_OM = 0x100;
        constexpr   int QFVI_CSR2_1_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_1_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W2 = 0x40;
        constexpr   int QFVI_CSR2_1_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_1_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_1_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W1 = 0x8;
        constexpr   int QFVI_CSR2_1_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_M_IN = 0x4;
        constexpr   int QFVI_CSR2_1_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_1_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W0 = 0x2;
        constexpr   int QFVI_CSR2_1_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_HS = 0x1;
        constexpr   int QFVI_CSR2_1_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_1_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_2 = 0x22;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W6 = 0x8000;
        constexpr   int QFVI_CSR2_2_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_2_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_DM = 0x4000;
        constexpr   int QFVI_CSR2_2_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_2_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W5 = 0x2000;
        constexpr   int QFVI_CSR2_2_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_2_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_2_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_2_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W4 = 0x800;
        constexpr   int QFVI_CSR2_2_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_2_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_IN = 0x400;
        constexpr   int QFVI_CSR2_2_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_2_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W3 = 0x200;
        constexpr   int QFVI_CSR2_2_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_2_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_OM = 0x100;
        constexpr   int QFVI_CSR2_2_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_2_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W2 = 0x40;
        constexpr   int QFVI_CSR2_2_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_2_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_2_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W1 = 0x8;
        constexpr   int QFVI_CSR2_2_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_M_IN = 0x4;
        constexpr   int QFVI_CSR2_2_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_2_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W0 = 0x2;
        constexpr   int QFVI_CSR2_2_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_HS = 0x1;
        constexpr   int QFVI_CSR2_2_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_2_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_3 = 0x32;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W6 = 0x8000;
        constexpr   int QFVI_CSR2_3_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_3_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_DM = 0x4000;
        constexpr   int QFVI_CSR2_3_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_3_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W5 = 0x2000;
        constexpr   int QFVI_CSR2_3_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_3_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_3_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_3_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W4 = 0x800;
        constexpr   int QFVI_CSR2_3_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_3_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_IN = 0x400;
        constexpr   int QFVI_CSR2_3_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_3_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W3 = 0x200;
        constexpr   int QFVI_CSR2_3_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_3_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_OM = 0x100;
        constexpr   int QFVI_CSR2_3_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_3_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W2 = 0x40;
        constexpr   int QFVI_CSR2_3_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_3_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_3_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W1 = 0x8;
        constexpr   int QFVI_CSR2_3_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_M_IN = 0x4;
        constexpr   int QFVI_CSR2_3_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_3_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W0 = 0x2;
        constexpr   int QFVI_CSR2_3_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_HS = 0x1;
        constexpr   int QFVI_CSR2_3_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_3_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_4 = 0x42;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W6 = 0x8000;
        constexpr   int QFVI_CSR2_4_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_4_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_DM = 0x4000;
        constexpr   int QFVI_CSR2_4_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_4_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W5 = 0x2000;
        constexpr   int QFVI_CSR2_4_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_4_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_4_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_4_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W4 = 0x800;
        constexpr   int QFVI_CSR2_4_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_4_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_IN = 0x400;
        constexpr   int QFVI_CSR2_4_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_4_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W3 = 0x200;
        constexpr   int QFVI_CSR2_4_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_4_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_OM = 0x100;
        constexpr   int QFVI_CSR2_4_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_4_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W2 = 0x40;
        constexpr   int QFVI_CSR2_4_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_4_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_4_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W1 = 0x8;
        constexpr   int QFVI_CSR2_4_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_M_IN = 0x4;
        constexpr   int QFVI_CSR2_4_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_4_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W0 = 0x2;
        constexpr   int QFVI_CSR2_4_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_HS = 0x1;
        constexpr   int QFVI_CSR2_4_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_4_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_5 = 0x112;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W6 = 0x8000;
        constexpr   int QFVI_CSR2_5_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_5_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_DM = 0x4000;
        constexpr   int QFVI_CSR2_5_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_5_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W5 = 0x2000;
        constexpr   int QFVI_CSR2_5_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_5_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_5_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_5_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W4 = 0x800;
        constexpr   int QFVI_CSR2_5_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_5_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_IN = 0x400;
        constexpr   int QFVI_CSR2_5_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_5_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W3 = 0x200;
        constexpr   int QFVI_CSR2_5_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_5_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_OM = 0x100;
        constexpr   int QFVI_CSR2_5_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_5_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W2 = 0x40;
        constexpr   int QFVI_CSR2_5_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_5_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_5_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W1 = 0x8;
        constexpr   int QFVI_CSR2_5_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_5_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_M_IN = 0x4;
        constexpr   int QFVI_CSR2_5_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_5_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W0 = 0x2;
        constexpr   int QFVI_CSR2_5_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_HS = 0x1;
        constexpr   int QFVI_CSR2_5_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_5_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_6 = 0x122;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W6 = 0x8000;
        constexpr   int QFVI_CSR2_6_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_6_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_DM = 0x4000;
        constexpr   int QFVI_CSR2_6_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_6_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W5 = 0x2000;
        constexpr   int QFVI_CSR2_6_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_6_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_6_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_6_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W4 = 0x800;
        constexpr   int QFVI_CSR2_6_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_6_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_IN = 0x400;
        constexpr   int QFVI_CSR2_6_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_6_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W3 = 0x200;
        constexpr   int QFVI_CSR2_6_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_6_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_OM = 0x100;
        constexpr   int QFVI_CSR2_6_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_6_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W2 = 0x40;
        constexpr   int QFVI_CSR2_6_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_6_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_6_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W1 = 0x8;
        constexpr   int QFVI_CSR2_6_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_6_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_M_IN = 0x4;
        constexpr   int QFVI_CSR2_6_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_6_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W0 = 0x2;
        constexpr   int QFVI_CSR2_6_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_HS = 0x1;
        constexpr   int QFVI_CSR2_6_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_6_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_7 = 0x132;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W6 = 0x8000;
        constexpr   int QFVI_CSR2_7_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_7_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_DM = 0x4000;
        constexpr   int QFVI_CSR2_7_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_7_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W5 = 0x2000;
        constexpr   int QFVI_CSR2_7_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_7_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_7_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_7_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W4 = 0x800;
        constexpr   int QFVI_CSR2_7_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_7_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_IN = 0x400;
        constexpr   int QFVI_CSR2_7_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_7_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W3 = 0x200;
        constexpr   int QFVI_CSR2_7_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_7_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_OM = 0x100;
        constexpr   int QFVI_CSR2_7_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_7_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W2 = 0x40;
        constexpr   int QFVI_CSR2_7_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_7_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_7_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W1 = 0x8;
        constexpr   int QFVI_CSR2_7_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_7_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_M_IN = 0x4;
        constexpr   int QFVI_CSR2_7_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_7_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W0 = 0x2;
        constexpr   int QFVI_CSR2_7_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_HS = 0x1;
        constexpr   int QFVI_CSR2_7_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_7_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_8 = 0x142;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W6 = 0x8000;
        constexpr   int QFVI_CSR2_8_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_8_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_DM = 0x4000;
        constexpr   int QFVI_CSR2_8_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_8_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W5 = 0x2000;
        constexpr   int QFVI_CSR2_8_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_8_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_8_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_8_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W4 = 0x800;
        constexpr   int QFVI_CSR2_8_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_8_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_IN = 0x400;
        constexpr   int QFVI_CSR2_8_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_8_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W3 = 0x200;
        constexpr   int QFVI_CSR2_8_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_8_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_OM = 0x100;
        constexpr   int QFVI_CSR2_8_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_8_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W2 = 0x40;
        constexpr   int QFVI_CSR2_8_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_8_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_8_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W1 = 0x8;
        constexpr   int QFVI_CSR2_8_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_8_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_M_IN = 0x4;
        constexpr   int QFVI_CSR2_8_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_8_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W0 = 0x2;
        constexpr   int QFVI_CSR2_8_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_HS = 0x1;
        constexpr   int QFVI_CSR2_8_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_8_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_FMODE_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_1 = 0x13;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_LD = 0x8000;
        constexpr   int QFVI_FMODE_1_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_1_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_ST = 0x4000;
        constexpr   int QFVI_FMODE_1_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_1_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_W3 = 0x2000;
        constexpr   int QFVI_FMODE_1_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_AC = 0x1000;
        constexpr   int QFVI_FMODE_1_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_1_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_W2 = 0x800;
        constexpr   int QFVI_FMODE_1_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_1_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_1_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_W1 = 0x80;
        constexpr   int QFVI_FMODE_1_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_1_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_1_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_W0 = 0x8;
        constexpr   int QFVI_FMODE_1_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_1_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_1_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_2 = 0x23;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_LD = 0x8000;
        constexpr   int QFVI_FMODE_2_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_2_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_ST = 0x4000;
        constexpr   int QFVI_FMODE_2_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_2_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_W3 = 0x2000;
        constexpr   int QFVI_FMODE_2_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_2_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_AC = 0x1000;
        constexpr   int QFVI_FMODE_2_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_2_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_W2 = 0x800;
        constexpr   int QFVI_FMODE_2_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_2_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_2_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_W1 = 0x80;
        constexpr   int QFVI_FMODE_2_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_2_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_2_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_W0 = 0x8;
        constexpr   int QFVI_FMODE_2_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_2_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_2_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_3 = 0x33;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_LD = 0x8000;
        constexpr   int QFVI_FMODE_3_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_3_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_ST = 0x4000;
        constexpr   int QFVI_FMODE_3_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_3_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_W3 = 0x2000;
        constexpr   int QFVI_FMODE_3_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_3_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_AC = 0x1000;
        constexpr   int QFVI_FMODE_3_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_3_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_W2 = 0x800;
        constexpr   int QFVI_FMODE_3_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_3_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_3_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_W1 = 0x80;
        constexpr   int QFVI_FMODE_3_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_3_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_3_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_W0 = 0x8;
        constexpr   int QFVI_FMODE_3_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_3_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_3_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_4 = 0x43;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_LD = 0x8000;
        constexpr   int QFVI_FMODE_4_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_4_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_ST = 0x4000;
        constexpr   int QFVI_FMODE_4_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_4_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_W3 = 0x2000;
        constexpr   int QFVI_FMODE_4_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_4_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_AC = 0x1000;
        constexpr   int QFVI_FMODE_4_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_4_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_W2 = 0x800;
        constexpr   int QFVI_FMODE_4_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_4_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_4_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_W1 = 0x80;
        constexpr   int QFVI_FMODE_4_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_4_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_4_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_W0 = 0x8;
        constexpr   int QFVI_FMODE_4_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_4_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_4_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_5 = 0x113;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_LD = 0x8000;
        constexpr   int QFVI_FMODE_5_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_5_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_ST = 0x4000;
        constexpr   int QFVI_FMODE_5_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_5_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_W3 = 0x2000;
        constexpr   int QFVI_FMODE_5_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_5_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_AC = 0x1000;
        constexpr   int QFVI_FMODE_5_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_5_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_W2 = 0x800;
        constexpr   int QFVI_FMODE_5_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_5_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_5_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_W1 = 0x80;
        constexpr   int QFVI_FMODE_5_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_5_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_5_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_5_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_W0 = 0x8;
        constexpr   int QFVI_FMODE_5_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_5_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_5_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_6 = 0x123;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_LD = 0x8000;
        constexpr   int QFVI_FMODE_6_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_6_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_ST = 0x4000;
        constexpr   int QFVI_FMODE_6_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_6_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_W3 = 0x2000;
        constexpr   int QFVI_FMODE_6_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_6_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_AC = 0x1000;
        constexpr   int QFVI_FMODE_6_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_6_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_W2 = 0x800;
        constexpr   int QFVI_FMODE_6_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_6_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_6_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_W1 = 0x80;
        constexpr   int QFVI_FMODE_6_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_6_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_6_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_6_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_W0 = 0x8;
        constexpr   int QFVI_FMODE_6_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_6_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_6_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_7 = 0x133;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_LD = 0x8000;
        constexpr   int QFVI_FMODE_7_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_7_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_ST = 0x4000;
        constexpr   int QFVI_FMODE_7_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_7_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_W3 = 0x2000;
        constexpr   int QFVI_FMODE_7_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_7_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_AC = 0x1000;
        constexpr   int QFVI_FMODE_7_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_7_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_W2 = 0x800;
        constexpr   int QFVI_FMODE_7_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_7_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_7_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_W1 = 0x80;
        constexpr   int QFVI_FMODE_7_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_7_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_7_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_7_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_W0 = 0x8;
        constexpr   int QFVI_FMODE_7_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_7_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_7_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_8 = 0x143;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_LD = 0x8000;
        constexpr   int QFVI_FMODE_8_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_8_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_ST = 0x4000;
        constexpr   int QFVI_FMODE_8_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_8_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_W3 = 0x2000;
        constexpr   int QFVI_FMODE_8_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_8_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_AC = 0x1000;
        constexpr   int QFVI_FMODE_8_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_8_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_W2 = 0x800;
        constexpr   int QFVI_FMODE_8_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_8_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_8_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_W1 = 0x80;
        constexpr   int QFVI_FMODE_8_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_8_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_8_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_8_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_W0 = 0x8;
        constexpr   int QFVI_FMODE_8_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_8_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_8_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_1 = 0x14;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_1_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_1_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_1_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_2 = 0x24;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_2_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_2_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_2_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_3 = 0x34;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_3_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_3_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_3_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_4 = 0x44;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_4_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_4_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_4_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_5 = 0x114;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_5_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_5_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_5_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_6 = 0x124;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_6_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_6_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_6_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_7 = 0x134;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_7_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_7_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_7_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_8 = 0x144;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_8_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_8_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_8_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_1 = 0x15;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_1_DATA = 0xffff;
        constexpr   int QFVI_GDAC_1_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_2 = 0x25;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_2_DATA = 0xffff;
        constexpr   int QFVI_GDAC_2_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_3 = 0x35;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_3_DATA = 0xffff;
        constexpr   int QFVI_GDAC_3_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_4 = 0x45;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_4_DATA = 0xffff;
        constexpr   int QFVI_GDAC_4_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_5 = 0x115;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_5_DATA = 0xffff;
        constexpr   int QFVI_GDAC_5_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_6 = 0x125;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_6_DATA = 0xffff;
        constexpr   int QFVI_GDAC_6_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_7 = 0x135;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_7_DATA = 0xffff;
        constexpr   int QFVI_GDAC_7_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_8 = 0x145;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_8_DATA = 0xffff;
        constexpr   int QFVI_GDAC_8_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_1 = 0x16;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_1_R1 = 0x8000;
        constexpr   int QFVI_CDAC_1_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_1_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_1_SPD = 0x4000;
        constexpr   int QFVI_CDAC_1_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_1_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_1_PWR = 0x2000;
        constexpr   int QFVI_CDAC_1_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_1_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_1_R0 = 0x1000;
        constexpr   int QFVI_CDAC_1_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_1_DATA = 0xfff;
        constexpr   int QFVI_CDAC_1_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_2 = 0x26;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_2_R1 = 0x8000;
        constexpr   int QFVI_CDAC_2_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_2_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_2_SPD = 0x4000;
        constexpr   int QFVI_CDAC_2_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_2_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_2_PWR = 0x2000;
        constexpr   int QFVI_CDAC_2_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_2_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_2_R0 = 0x1000;
        constexpr   int QFVI_CDAC_2_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_2_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_2_DATA = 0xfff;
        constexpr   int QFVI_CDAC_2_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_3 = 0x36;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_3_R1 = 0x8000;
        constexpr   int QFVI_CDAC_3_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_3_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_3_SPD = 0x4000;
        constexpr   int QFVI_CDAC_3_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_3_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_3_PWR = 0x2000;
        constexpr   int QFVI_CDAC_3_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_3_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_3_R0 = 0x1000;
        constexpr   int QFVI_CDAC_3_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_3_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_3_DATA = 0xfff;
        constexpr   int QFVI_CDAC_3_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_4 = 0x46;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_4_R1 = 0x8000;
        constexpr   int QFVI_CDAC_4_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_4_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_4_SPD = 0x4000;
        constexpr   int QFVI_CDAC_4_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_4_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_4_PWR = 0x2000;
        constexpr   int QFVI_CDAC_4_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_4_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_4_R0 = 0x1000;
        constexpr   int QFVI_CDAC_4_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_4_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_4_DATA = 0xfff;
        constexpr   int QFVI_CDAC_4_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_5 = 0x116;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_5_R1 = 0x8000;
        constexpr   int QFVI_CDAC_5_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_5_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_5_SPD = 0x4000;
        constexpr   int QFVI_CDAC_5_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_5_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_5_PWR = 0x2000;
        constexpr   int QFVI_CDAC_5_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_5_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_5_R0 = 0x1000;
        constexpr   int QFVI_CDAC_5_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_5_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_5_DATA = 0xfff;
        constexpr   int QFVI_CDAC_5_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_6 = 0x126;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_6_R1 = 0x8000;
        constexpr   int QFVI_CDAC_6_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_6_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_6_SPD = 0x4000;
        constexpr   int QFVI_CDAC_6_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_6_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_6_PWR = 0x2000;
        constexpr   int QFVI_CDAC_6_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_6_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_6_R0 = 0x1000;
        constexpr   int QFVI_CDAC_6_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_6_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_6_DATA = 0xfff;
        constexpr   int QFVI_CDAC_6_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_7 = 0x136;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_7_R1 = 0x8000;
        constexpr   int QFVI_CDAC_7_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_7_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_7_SPD = 0x4000;
        constexpr   int QFVI_CDAC_7_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_7_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_7_PWR = 0x2000;
        constexpr   int QFVI_CDAC_7_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_7_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_7_R0 = 0x1000;
        constexpr   int QFVI_CDAC_7_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_7_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_7_DATA = 0xfff;
        constexpr   int QFVI_CDAC_7_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_8 = 0x146;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_8_R1 = 0x8000;
        constexpr   int QFVI_CDAC_8_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_8_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_8_SPD = 0x4000;
        constexpr   int QFVI_CDAC_8_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_8_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_8_PWR = 0x2000;
        constexpr   int QFVI_CDAC_8_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_8_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_8_R0 = 0x1000;
        constexpr   int QFVI_CDAC_8_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_8_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_8_DATA = 0xfff;
        constexpr   int QFVI_CDAC_8_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_1 = 0x17;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_W3 = 0x400;
        constexpr   int QFVI_MMODE_1_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_1_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_1_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_W2 = 0x80;
        constexpr   int QFVI_MMODE_1_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_1_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_1_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_W1 = 0x8;
        constexpr   int QFVI_MMODE_1_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_1_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_1_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_W0 = 0x2;
        constexpr   int QFVI_MMODE_1_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_FLT = 0x1;
        constexpr   int QFVI_MMODE_1_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_1_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_2 = 0x27;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_W3 = 0x400;
        constexpr   int QFVI_MMODE_2_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_2_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_2_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_2_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_W2 = 0x80;
        constexpr   int QFVI_MMODE_2_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_2_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_2_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_W1 = 0x8;
        constexpr   int QFVI_MMODE_2_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_2_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_2_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_W0 = 0x2;
        constexpr   int QFVI_MMODE_2_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_FLT = 0x1;
        constexpr   int QFVI_MMODE_2_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_2_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_3 = 0x37;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_W3 = 0x400;
        constexpr   int QFVI_MMODE_3_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_3_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_3_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_3_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_W2 = 0x80;
        constexpr   int QFVI_MMODE_3_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_3_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_3_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_W1 = 0x8;
        constexpr   int QFVI_MMODE_3_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_3_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_3_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_W0 = 0x2;
        constexpr   int QFVI_MMODE_3_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_FLT = 0x1;
        constexpr   int QFVI_MMODE_3_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_3_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_4 = 0x47;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_W3 = 0x400;
        constexpr   int QFVI_MMODE_4_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_4_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_4_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_4_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_W2 = 0x80;
        constexpr   int QFVI_MMODE_4_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_4_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_4_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_W1 = 0x8;
        constexpr   int QFVI_MMODE_4_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_4_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_4_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_W0 = 0x2;
        constexpr   int QFVI_MMODE_4_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_FLT = 0x1;
        constexpr   int QFVI_MMODE_4_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_4_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_5 = 0x117;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_W3 = 0x400;
        constexpr   int QFVI_MMODE_5_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_5_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_5_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_5_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_W2 = 0x80;
        constexpr   int QFVI_MMODE_5_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_5_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_5_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_W1 = 0x8;
        constexpr   int QFVI_MMODE_5_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_5_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_5_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_5_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_W0 = 0x2;
        constexpr   int QFVI_MMODE_5_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_FLT = 0x1;
        constexpr   int QFVI_MMODE_5_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_5_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_6 = 0x127;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_W3 = 0x400;
        constexpr   int QFVI_MMODE_6_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_6_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_6_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_6_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_W2 = 0x80;
        constexpr   int QFVI_MMODE_6_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_6_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_6_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_W1 = 0x8;
        constexpr   int QFVI_MMODE_6_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_6_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_6_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_6_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_W0 = 0x2;
        constexpr   int QFVI_MMODE_6_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_FLT = 0x1;
        constexpr   int QFVI_MMODE_6_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_6_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_7 = 0x137;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_W3 = 0x400;
        constexpr   int QFVI_MMODE_7_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_7_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_7_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_7_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_W2 = 0x80;
        constexpr   int QFVI_MMODE_7_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_7_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_7_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_W1 = 0x8;
        constexpr   int QFVI_MMODE_7_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_7_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_7_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_7_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_W0 = 0x2;
        constexpr   int QFVI_MMODE_7_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_FLT = 0x1;
        constexpr   int QFVI_MMODE_7_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_7_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_8 = 0x147;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_W3 = 0x400;
        constexpr   int QFVI_MMODE_8_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_8_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_8_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_8_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_W2 = 0x80;
        constexpr   int QFVI_MMODE_8_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_8_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_8_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_W1 = 0x8;
        constexpr   int QFVI_MMODE_8_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_8_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_8_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_8_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_W0 = 0x2;
        constexpr   int QFVI_MMODE_8_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_FLT = 0x1;
        constexpr   int QFVI_MMODE_8_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_8_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_1 = 0x18;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_1_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_1_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_1_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_2 = 0x28;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_2_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_2_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_2_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_3 = 0x38;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_3_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_3_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_3_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_4 = 0x48;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_4_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_4_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_4_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_5 = 0x118;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_5_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_5_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_5_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_6 = 0x128;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_6_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_6_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_6_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_7 = 0x138;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_7_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_7_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_7_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_8 = 0x148;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_8_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_8_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_8_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_1 = 0x19;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_1_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_1_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_1_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_2 = 0x29;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_2_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_2_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_2_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_3 = 0x39;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_3_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_3_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_3_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_4 = 0x49;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_4_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_4_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_4_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_5 = 0x119;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_5_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_5_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_5_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_6 = 0x129;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_6_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_6_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_6_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_7 = 0x139;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_7_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_7_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_7_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_8 = 0x149;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_8_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_8_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_8_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_1 = 0x1a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_1_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_1_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_1_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_2 = 0x2a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_2_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_2_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_2_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_3 = 0x3a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_3_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_3_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_3_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_4 = 0x4a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_4_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_4_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_4_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_5 = 0x11a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_5_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_5_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_5_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_6 = 0x12a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_6_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_6_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_6_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_7 = 0x13a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_7_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_7_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_7_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_8 = 0x14a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_8_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_8_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_8_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_1 = 0x1b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_1_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_1_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_1_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_1_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_1_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_1_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_1_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_1_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_1_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_1_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_1_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_1_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_1_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_1_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_1_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_1_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_1_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_1_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_2 = 0x2b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_2_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_2_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_2_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_2_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_2_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_2_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_2_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_2_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_2_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_2_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_2_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_2_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_2_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_2_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_2_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_2_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_2_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_2_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_3 = 0x3b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_3_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_3_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_3_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_3_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_3_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_3_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_3_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_3_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_3_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_3_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_3_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_3_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_3_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_3_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_3_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_3_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_3_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_3_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_4 = 0x4b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_4_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_4_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_4_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_4_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_4_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_4_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_4_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_4_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_4_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_4_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_4_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_4_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_4_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_4_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_4_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_4_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_4_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_4_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_5 = 0x11b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_5_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_5_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_5_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_5_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_5_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_5_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_5_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_5_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_5_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_5_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_5_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_5_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_5_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_5_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_5_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_5_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_5_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_5_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_6 = 0x12b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_6_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_6_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_6_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_6_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_6_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_6_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_6_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_6_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_6_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_6_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_6_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_6_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_6_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_6_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_6_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_6_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_6_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_6_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_7 = 0x13b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_7_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_7_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_7_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_7_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_7_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_7_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_7_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_7_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_7_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_7_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_7_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_7_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_7_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_7_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_7_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_7_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_7_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_7_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_8 = 0x14b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_8_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_8_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_8_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_8_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_8_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_8_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_8_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_8_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_8_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_8_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_8_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_8_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_8_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_8_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_8_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_8_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_8_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_8_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_1 = 0x1c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_1_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_1_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_2 = 0x2c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_2_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_2_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_3 = 0x3c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_3_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_3_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_4 = 0x4c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_4_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_4_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_5 = 0x11c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_5_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_5_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_6 = 0x12c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_6_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_6_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_7 = 0x13c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_7_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_7_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_8 = 0x14c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_8_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_8_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_1 = 0x1d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_WE = 0x8000;
        constexpr   int QFVI_MONITOR_1_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_1_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_1_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_1_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_1_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_1_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_1_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_1_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_1_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_1_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_1_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_2 = 0x2d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_WE = 0x8000;
        constexpr   int QFVI_MONITOR_2_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_2_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_2_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_2_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_2_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_2_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_2_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_2_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_2_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_2_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_2_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_3 = 0x3d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_WE = 0x8000;
        constexpr   int QFVI_MONITOR_3_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_3_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_3_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_3_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_3_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_3_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_3_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_3_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_3_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_3_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_3_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_4 = 0x4d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_WE = 0x8000;
        constexpr   int QFVI_MONITOR_4_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_4_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_4_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_4_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_4_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_4_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_4_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_4_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_4_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_4_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_4_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_5 = 0x11d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_WE = 0x8000;
        constexpr   int QFVI_MONITOR_5_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_5_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_5_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_5_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_5_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_5_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_5_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_5_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_5_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_5_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_5_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_6 = 0x12d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_WE = 0x8000;
        constexpr   int QFVI_MONITOR_6_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_6_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_6_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_6_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_6_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_6_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_6_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_6_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_6_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_6_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_6_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_7 = 0x13d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_WE = 0x8000;
        constexpr   int QFVI_MONITOR_7_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_7_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_7_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_7_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_7_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_7_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_7_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_7_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_7_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_7_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_7_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_8 = 0x14d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_WE = 0x8000;
        constexpr   int QFVI_MONITOR_8_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_8_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_8_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_8_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_8_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_8_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_8_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_8_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_8_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_8_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_8_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_1 = 0x1e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_1_DATA = 0xffff;
        constexpr   int QFVI_MISC_1_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_2 = 0x2e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_2_DATA = 0xffff;
        constexpr   int QFVI_MISC_2_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_3 = 0x3e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_3_DATA = 0xffff;
        constexpr   int QFVI_MISC_3_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_4 = 0x4e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_4_DATA = 0xffff;
        constexpr   int QFVI_MISC_4_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_5 = 0x11e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_5_DATA = 0xffff;
        constexpr   int QFVI_MISC_5_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_6 = 0x12e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_6_DATA = 0xffff;
        constexpr   int QFVI_MISC_6_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_7 = 0x13e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_7_DATA = 0xffff;
        constexpr   int QFVI_MISC_7_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_8 = 0x14e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_8_DATA = 0xffff;
        constexpr   int QFVI_MISC_8_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_1 = 0x1f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_1_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_1_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_1_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_2 = 0x2f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_2_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_2_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_2_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_3 = 0x3f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_3_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_3_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_3_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_4 = 0x4f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_4_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_4_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_4_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_5 = 0x11f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_5_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_5_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_5_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_6 = 0x12f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_6_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_6_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_6_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_7 = 0x13f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_7_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_7_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_7_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_8 = 0x14f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_8_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_8_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_8_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_1 = 0x1a0;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_1_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_1_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_1 = 0x1a1;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_1_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_1_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_1_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_1_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_1_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_1_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_1_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_1_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_1_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_1_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_1_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_1_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_1_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_1_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_1_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_1_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_1_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_1_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_1_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_1_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_2 = 0x1a2;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_2_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_2_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_2 = 0x1a3;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_2_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_2_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_2_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_2_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_2_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_2_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_2_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_2_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_2_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_2_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_2_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_2_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_2_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_2_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_2_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_2_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_2_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_2_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_2_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_2_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_3 = 0x1a4;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_3_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_3_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_3 = 0x1a5;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_3_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_3_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_3_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_3_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_3_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_3_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_3_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_3_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_3_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_3_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_3_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_3_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_3_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_3_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_3_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_3_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_3_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_3_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_3_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_3_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_4 = 0x1a6;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_4_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_4_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_4 = 0x1a7;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_4_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_4_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_4_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_4_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_4_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_4_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_4_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_4_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_4_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_4_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_4_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_4_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_4_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_4_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_4_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_4_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_4_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_4_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_4_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_4_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_5 = 0x1a8;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_5_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_5_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_5 = 0x1a9;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_5_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_5_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_5_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_5_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_5_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_5_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_5_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_5_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_5_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_5_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_5_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_5_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_5_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_5_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_5_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_5_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_5_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_5_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_5_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_5_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_6 = 0x1aa;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_6_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_6_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_6 = 0x1ab;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_6_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_6_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_6_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_6_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_6_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_6_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_6_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_6_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_6_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_6_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_6_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_6_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_6_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_6_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_6_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_6_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_6_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_6_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_6_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_6_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_7 = 0x1ac;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_7_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_7_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_7 = 0x1ad;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_7_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_7_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_7_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_7_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_7_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_7_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_7_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_7_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_7_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_7_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_7_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_7_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_7_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_7_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_7_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_7_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_7_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_7_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_7_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_7_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_8 = 0x1ae;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_8_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_8_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_8 = 0x1af;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_8_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_8_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_8_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_8_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_8_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_8_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_8_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_8_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_8_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_8_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_8_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_8_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_8_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_8_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_8_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_8_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_8_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_8_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_8_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_8_MUX_RESET = 0x1;
        // End Module Big_Address
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("QFVI");
            // Module Big_Address
            myRegs.add(new XDB::RegisterInfo("QFVI_ANY_REG", QFVI_ANY_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BDEEPROM", QFVI_BDEEPROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("QFVI_BDID", QFVI_BDID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_BRD_CSR", QFVI_BRD_CSR, 0, 0xfab));
            myRegs.add(new XDB::RegisterInfo("QFVI_BRD_CSR_A", QFVI_BRD_CSR_A, 0, 0xf00));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_1", QFVI_BST_CNT_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_2", QFVI_BST_CNT_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_3", QFVI_BST_CNT_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_4", QFVI_BST_CNT_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_5", QFVI_BST_CNT_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_6", QFVI_BST_CNT_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_7", QFVI_BST_CNT_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_8", QFVI_BST_CNT_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_1", QFVI_CDAC_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_2", QFVI_CDAC_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_3", QFVI_CDAC_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_4", QFVI_CDAC_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_5", QFVI_CDAC_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_6", QFVI_CDAC_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_7", QFVI_CDAC_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_8", QFVI_CDAC_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_1", QFVI_CHAN_RW_STAT_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_2", QFVI_CHAN_RW_STAT_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_3", QFVI_CHAN_RW_STAT_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_4", QFVI_CHAN_RW_STAT_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_5", QFVI_CHAN_RW_STAT_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_6", QFVI_CHAN_RW_STAT_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_7", QFVI_CHAN_RW_STAT_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_8", QFVI_CHAN_RW_STAT_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CH_CSR_H", QFVI_CH_CSR_H, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_H_LOAD_DAC), static_cast<unsigned int>(QFVI_CH_CSR_H_LOAD_DAC),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_H_TC_MEAS), static_cast<unsigned int>(QFVI_CH_CSR_H_TC_MEAS),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_H_FIFO_RST), static_cast<unsigned int>(QFVI_CH_CSR_H_FIFO_RST),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_H_RST), static_cast<unsigned int>(QFVI_CH_CSR_H_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CH_CSR_L", QFVI_CH_CSR_L, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_L_LOAD_DAC), static_cast<unsigned int>(QFVI_CH_CSR_L_LOAD_DAC),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_L_TC_MEAS), static_cast<unsigned int>(QFVI_CH_CSR_L_TC_MEAS),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_L_FIFO_RST), static_cast<unsigned int>(QFVI_CH_CSR_L_FIFO_RST),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_L_RST), static_cast<unsigned int>(QFVI_CH_CSR_L_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_1", QFVI_CSR1_1, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_1_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_1_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_1_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_1_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_1_RST), static_cast<unsigned int>(QFVI_CSR1_1_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_2", QFVI_CSR1_2, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_2_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_2_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_2_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_2_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_2_RST), static_cast<unsigned int>(QFVI_CSR1_2_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_3", QFVI_CSR1_3, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_3_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_3_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_3_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_3_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_3_RST), static_cast<unsigned int>(QFVI_CSR1_3_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_4", QFVI_CSR1_4, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_4_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_4_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_4_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_4_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_4_RST), static_cast<unsigned int>(QFVI_CSR1_4_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_5", QFVI_CSR1_5, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_5_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_5_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_5_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_5_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_5_RST), static_cast<unsigned int>(QFVI_CSR1_5_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_6", QFVI_CSR1_6, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_6_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_6_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_6_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_6_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_6_RST), static_cast<unsigned int>(QFVI_CSR1_6_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_7", QFVI_CSR1_7, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_7_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_7_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_7_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_7_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_7_RST), static_cast<unsigned int>(QFVI_CSR1_7_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_8", QFVI_CSR1_8, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_8_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_8_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_8_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_8_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_8_RST), static_cast<unsigned int>(QFVI_CSR1_8_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_1", QFVI_CSR2_1, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W6), static_cast<unsigned int>(QFVI_CSR2_1_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W5), static_cast<unsigned int>(QFVI_CSR2_1_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W4), static_cast<unsigned int>(QFVI_CSR2_1_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W3), static_cast<unsigned int>(QFVI_CSR2_1_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W2), static_cast<unsigned int>(QFVI_CSR2_1_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W1), static_cast<unsigned int>(QFVI_CSR2_1_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W0), static_cast<unsigned int>(QFVI_CSR2_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_2", QFVI_CSR2_2, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W6), static_cast<unsigned int>(QFVI_CSR2_2_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W5), static_cast<unsigned int>(QFVI_CSR2_2_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W4), static_cast<unsigned int>(QFVI_CSR2_2_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W3), static_cast<unsigned int>(QFVI_CSR2_2_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W2), static_cast<unsigned int>(QFVI_CSR2_2_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W1), static_cast<unsigned int>(QFVI_CSR2_2_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W0), static_cast<unsigned int>(QFVI_CSR2_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_3", QFVI_CSR2_3, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W6), static_cast<unsigned int>(QFVI_CSR2_3_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W5), static_cast<unsigned int>(QFVI_CSR2_3_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W4), static_cast<unsigned int>(QFVI_CSR2_3_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W3), static_cast<unsigned int>(QFVI_CSR2_3_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W2), static_cast<unsigned int>(QFVI_CSR2_3_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W1), static_cast<unsigned int>(QFVI_CSR2_3_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W0), static_cast<unsigned int>(QFVI_CSR2_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_4", QFVI_CSR2_4, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W6), static_cast<unsigned int>(QFVI_CSR2_4_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W5), static_cast<unsigned int>(QFVI_CSR2_4_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W4), static_cast<unsigned int>(QFVI_CSR2_4_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W3), static_cast<unsigned int>(QFVI_CSR2_4_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W2), static_cast<unsigned int>(QFVI_CSR2_4_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W1), static_cast<unsigned int>(QFVI_CSR2_4_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W0), static_cast<unsigned int>(QFVI_CSR2_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_5", QFVI_CSR2_5, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W6), static_cast<unsigned int>(QFVI_CSR2_5_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W5), static_cast<unsigned int>(QFVI_CSR2_5_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W4), static_cast<unsigned int>(QFVI_CSR2_5_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W3), static_cast<unsigned int>(QFVI_CSR2_5_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W2), static_cast<unsigned int>(QFVI_CSR2_5_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W1), static_cast<unsigned int>(QFVI_CSR2_5_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W0), static_cast<unsigned int>(QFVI_CSR2_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_6", QFVI_CSR2_6, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W6), static_cast<unsigned int>(QFVI_CSR2_6_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W5), static_cast<unsigned int>(QFVI_CSR2_6_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W4), static_cast<unsigned int>(QFVI_CSR2_6_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W3), static_cast<unsigned int>(QFVI_CSR2_6_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W2), static_cast<unsigned int>(QFVI_CSR2_6_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W1), static_cast<unsigned int>(QFVI_CSR2_6_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W0), static_cast<unsigned int>(QFVI_CSR2_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_7", QFVI_CSR2_7, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W6), static_cast<unsigned int>(QFVI_CSR2_7_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W5), static_cast<unsigned int>(QFVI_CSR2_7_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W4), static_cast<unsigned int>(QFVI_CSR2_7_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W3), static_cast<unsigned int>(QFVI_CSR2_7_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W2), static_cast<unsigned int>(QFVI_CSR2_7_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W1), static_cast<unsigned int>(QFVI_CSR2_7_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W0), static_cast<unsigned int>(QFVI_CSR2_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_8", QFVI_CSR2_8, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W6), static_cast<unsigned int>(QFVI_CSR2_8_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W5), static_cast<unsigned int>(QFVI_CSR2_8_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W4), static_cast<unsigned int>(QFVI_CSR2_8_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W3), static_cast<unsigned int>(QFVI_CSR2_8_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W2), static_cast<unsigned int>(QFVI_CSR2_8_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W1), static_cast<unsigned int>(QFVI_CSR2_8_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W0), static_cast<unsigned int>(QFVI_CSR2_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_00", QFVI_DEBUG_REG_00, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_01", QFVI_DEBUG_REG_01, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_02", QFVI_DEBUG_REG_02, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_03", QFVI_DEBUG_REG_03, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_10", QFVI_DEBUG_REG_10, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_11", QFVI_DEBUG_REG_11, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_12", QFVI_DEBUG_REG_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_13", QFVI_DEBUG_REG_13, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_20", QFVI_DEBUG_REG_20, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_21", QFVI_DEBUG_REG_21, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_22", QFVI_DEBUG_REG_22, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_23", QFVI_DEBUG_REG_23, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_30", QFVI_DEBUG_REG_30, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_31", QFVI_DEBUG_REG_31, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_32", QFVI_DEBUG_REG_32, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_33", QFVI_DEBUG_REG_33, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_40", QFVI_DEBUG_REG_40, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_41", QFVI_DEBUG_REG_41, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_42", QFVI_DEBUG_REG_42, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_43", QFVI_DEBUG_REG_43, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_50", QFVI_DEBUG_REG_50, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_51", QFVI_DEBUG_REG_51, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_52", QFVI_DEBUG_REG_52, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_53", QFVI_DEBUG_REG_53, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_60", QFVI_DEBUG_REG_60, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_61", QFVI_DEBUG_REG_61, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_62", QFVI_DEBUG_REG_62, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_63", QFVI_DEBUG_REG_63, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_70", QFVI_DEBUG_REG_70, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_71", QFVI_DEBUG_REG_71, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_72", QFVI_DEBUG_REG_72, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_73", QFVI_DEBUG_REG_73, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_1", QFVI_FDAC_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_2", QFVI_FDAC_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_3", QFVI_FDAC_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_4", QFVI_FDAC_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_5", QFVI_FDAC_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_6", QFVI_FDAC_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_7", QFVI_FDAC_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_8", QFVI_FDAC_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_1", QFVI_FIFO_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_2", QFVI_FIFO_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_3", QFVI_FIFO_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_4", QFVI_FIFO_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_5", QFVI_FIFO_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_6", QFVI_FIFO_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_7", QFVI_FIFO_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_8", QFVI_FIFO_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_1", QFVI_FIFO_CH_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_1_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_1_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_2", QFVI_FIFO_CH_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_2_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_2_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_3", QFVI_FIFO_CH_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_3_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_3_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_4", QFVI_FIFO_CH_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_4_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_4_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_5", QFVI_FIFO_CH_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_5_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_5_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_6", QFVI_FIFO_CH_6, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_6_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_6_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_7", QFVI_FIFO_CH_7, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_7_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_7_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_8", QFVI_FIFO_CH_8, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_8_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_8_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_1", QFVI_FIFO_SMPL_CNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_2", QFVI_FIFO_SMPL_CNT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_3", QFVI_FIFO_SMPL_CNT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_4", QFVI_FIFO_SMPL_CNT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_5", QFVI_FIFO_SMPL_CNT_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_6", QFVI_FIFO_SMPL_CNT_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_7", QFVI_FIFO_SMPL_CNT_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_8", QFVI_FIFO_SMPL_CNT_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_STAT_41", QFVI_FIFO_STAT_41, 0, 0xff00));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_STAT_85", QFVI_FIFO_STAT_85, 0, 0xff00));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_1", QFVI_FIFO_WR_DATA_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_2", QFVI_FIFO_WR_DATA_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_3", QFVI_FIFO_WR_DATA_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_4", QFVI_FIFO_WR_DATA_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_5", QFVI_FIFO_WR_DATA_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_6", QFVI_FIFO_WR_DATA_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_7", QFVI_FIFO_WR_DATA_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_8", QFVI_FIFO_WR_DATA_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_1", QFVI_FMODE_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_1_LD), static_cast<unsigned int>(QFVI_FMODE_1_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_1_W3), static_cast<unsigned int>(QFVI_FMODE_1_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_1_W2), static_cast<unsigned int>(QFVI_FMODE_1_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_1_W1), static_cast<unsigned int>(QFVI_FMODE_1_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_1_W0), static_cast<unsigned int>(QFVI_FMODE_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_2", QFVI_FMODE_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_2_LD), static_cast<unsigned int>(QFVI_FMODE_2_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_2_W3), static_cast<unsigned int>(QFVI_FMODE_2_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_2_W2), static_cast<unsigned int>(QFVI_FMODE_2_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_2_W1), static_cast<unsigned int>(QFVI_FMODE_2_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_2_W0), static_cast<unsigned int>(QFVI_FMODE_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_3", QFVI_FMODE_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_3_LD), static_cast<unsigned int>(QFVI_FMODE_3_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_3_W3), static_cast<unsigned int>(QFVI_FMODE_3_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_3_W2), static_cast<unsigned int>(QFVI_FMODE_3_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_3_W1), static_cast<unsigned int>(QFVI_FMODE_3_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_3_W0), static_cast<unsigned int>(QFVI_FMODE_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_4", QFVI_FMODE_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_4_LD), static_cast<unsigned int>(QFVI_FMODE_4_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_4_W3), static_cast<unsigned int>(QFVI_FMODE_4_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_4_W2), static_cast<unsigned int>(QFVI_FMODE_4_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_4_W1), static_cast<unsigned int>(QFVI_FMODE_4_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_4_W0), static_cast<unsigned int>(QFVI_FMODE_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_5", QFVI_FMODE_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_5_LD), static_cast<unsigned int>(QFVI_FMODE_5_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_5_W3), static_cast<unsigned int>(QFVI_FMODE_5_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_5_W2), static_cast<unsigned int>(QFVI_FMODE_5_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_5_W1), static_cast<unsigned int>(QFVI_FMODE_5_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_5_W0), static_cast<unsigned int>(QFVI_FMODE_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_6", QFVI_FMODE_6, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_6_LD), static_cast<unsigned int>(QFVI_FMODE_6_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_6_W3), static_cast<unsigned int>(QFVI_FMODE_6_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_6_W2), static_cast<unsigned int>(QFVI_FMODE_6_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_6_W1), static_cast<unsigned int>(QFVI_FMODE_6_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_6_W0), static_cast<unsigned int>(QFVI_FMODE_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_7", QFVI_FMODE_7, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_7_LD), static_cast<unsigned int>(QFVI_FMODE_7_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_7_W3), static_cast<unsigned int>(QFVI_FMODE_7_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_7_W2), static_cast<unsigned int>(QFVI_FMODE_7_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_7_W1), static_cast<unsigned int>(QFVI_FMODE_7_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_7_W0), static_cast<unsigned int>(QFVI_FMODE_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_8", QFVI_FMODE_8, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_8_LD), static_cast<unsigned int>(QFVI_FMODE_8_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_8_W3), static_cast<unsigned int>(QFVI_FMODE_8_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_8_W2), static_cast<unsigned int>(QFVI_FMODE_8_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_8_W1), static_cast<unsigned int>(QFVI_FMODE_8_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_8_W0), static_cast<unsigned int>(QFVI_FMODE_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_1", QFVI_GATE_OFF_1, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_1_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_1_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_1_W108), static_cast<unsigned int>(QFVI_GATE_OFF_1_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_1_W54), static_cast<unsigned int>(QFVI_GATE_OFF_1_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_1_W0), static_cast<unsigned int>(QFVI_GATE_OFF_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_2", QFVI_GATE_OFF_2, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_2_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_2_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_2_W108), static_cast<unsigned int>(QFVI_GATE_OFF_2_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_2_W54), static_cast<unsigned int>(QFVI_GATE_OFF_2_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_2_W0), static_cast<unsigned int>(QFVI_GATE_OFF_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_3", QFVI_GATE_OFF_3, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_3_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_3_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_3_W108), static_cast<unsigned int>(QFVI_GATE_OFF_3_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_3_W54), static_cast<unsigned int>(QFVI_GATE_OFF_3_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_3_W0), static_cast<unsigned int>(QFVI_GATE_OFF_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_4", QFVI_GATE_OFF_4, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_4_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_4_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_4_W108), static_cast<unsigned int>(QFVI_GATE_OFF_4_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_4_W54), static_cast<unsigned int>(QFVI_GATE_OFF_4_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_4_W0), static_cast<unsigned int>(QFVI_GATE_OFF_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_5", QFVI_GATE_OFF_5, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_5_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_5_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_5_W108), static_cast<unsigned int>(QFVI_GATE_OFF_5_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_5_W54), static_cast<unsigned int>(QFVI_GATE_OFF_5_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_5_W0), static_cast<unsigned int>(QFVI_GATE_OFF_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_6", QFVI_GATE_OFF_6, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_6_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_6_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_6_W108), static_cast<unsigned int>(QFVI_GATE_OFF_6_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_6_W54), static_cast<unsigned int>(QFVI_GATE_OFF_6_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_6_W0), static_cast<unsigned int>(QFVI_GATE_OFF_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_7", QFVI_GATE_OFF_7, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_7_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_7_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_7_W108), static_cast<unsigned int>(QFVI_GATE_OFF_7_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_7_W54), static_cast<unsigned int>(QFVI_GATE_OFF_7_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_7_W0), static_cast<unsigned int>(QFVI_GATE_OFF_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_8", QFVI_GATE_OFF_8, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_8_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_8_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_8_W108), static_cast<unsigned int>(QFVI_GATE_OFF_8_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_8_W54), static_cast<unsigned int>(QFVI_GATE_OFF_8_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_8_W0), static_cast<unsigned int>(QFVI_GATE_OFF_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_ON", QFVI_GATE_ON, 0, 0xb0ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_LIKE_POWER_UP_RESET), static_cast<unsigned int>(QFVI_GATE_ON_LIKE_POWER_UP_RESET),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_W5), static_cast<unsigned int>(QFVI_GATE_ON_W5),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_W4), static_cast<unsigned int>(QFVI_GATE_ON_W4),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_W3), static_cast<unsigned int>(QFVI_GATE_ON_W3),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_W2), static_cast<unsigned int>(QFVI_GATE_ON_W2),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_W1), static_cast<unsigned int>(QFVI_GATE_ON_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_ON_A", QFVI_GATE_ON_A, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_A_W4), static_cast<unsigned int>(QFVI_GATE_ON_A_W4),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_A_W3), static_cast<unsigned int>(QFVI_GATE_ON_A_W3),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_A_W2), static_cast<unsigned int>(QFVI_GATE_ON_A_W2),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_A_W1), static_cast<unsigned int>(QFVI_GATE_ON_A_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_1", QFVI_GATE_TIME_HI_1, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_1_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_2", QFVI_GATE_TIME_HI_2, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_2_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_3", QFVI_GATE_TIME_HI_3, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_3_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_4", QFVI_GATE_TIME_HI_4, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_4_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_5", QFVI_GATE_TIME_HI_5, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_5_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_6", QFVI_GATE_TIME_HI_6, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_6_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_7", QFVI_GATE_TIME_HI_7, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_7_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_8", QFVI_GATE_TIME_HI_8, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_8_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_1", QFVI_GATE_TIME_LO_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_2", QFVI_GATE_TIME_LO_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_3", QFVI_GATE_TIME_LO_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_4", QFVI_GATE_TIME_LO_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_5", QFVI_GATE_TIME_LO_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_6", QFVI_GATE_TIME_LO_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_7", QFVI_GATE_TIME_LO_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_8", QFVI_GATE_TIME_LO_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_1", QFVI_GDAC_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_2", QFVI_GDAC_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_3", QFVI_GDAC_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_4", QFVI_GDAC_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_5", QFVI_GDAC_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_6", QFVI_GDAC_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_7", QFVI_GDAC_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_8", QFVI_GDAC_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_1", QFVI_MDLY_1, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_2", QFVI_MDLY_2, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_3", QFVI_MDLY_3, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_4", QFVI_MDLY_4, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_5", QFVI_MDLY_5, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_6", QFVI_MDLY_6, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_7", QFVI_MDLY_7, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_8", QFVI_MDLY_8, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_1", QFVI_MEAS_GATE_1, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_1_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_1_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_1_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_1_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_1_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_2", QFVI_MEAS_GATE_2, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_2_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_2_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_2_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_2_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_2_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_3", QFVI_MEAS_GATE_3, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_3_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_3_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_3_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_3_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_3_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_4", QFVI_MEAS_GATE_4, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_4_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_4_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_4_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_4_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_4_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_5", QFVI_MEAS_GATE_5, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_5_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_5_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_5_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_5_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_5_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_6", QFVI_MEAS_GATE_6, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_6_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_6_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_6_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_6_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_6_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_7", QFVI_MEAS_GATE_7, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_7_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_7_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_7_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_7_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_7_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_8", QFVI_MEAS_GATE_8, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_8_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_8_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_8_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_8_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_8_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_STAT", QFVI_MEAS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_1", QFVI_MISC_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_2", QFVI_MISC_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_3", QFVI_MISC_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_4", QFVI_MISC_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_5", QFVI_MISC_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_6", QFVI_MISC_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_7", QFVI_MISC_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_8", QFVI_MISC_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_1", QFVI_MMODE_1, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_1_W3), static_cast<unsigned int>(QFVI_MMODE_1_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_1_W2), static_cast<unsigned int>(QFVI_MMODE_1_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_1_W1), static_cast<unsigned int>(QFVI_MMODE_1_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_1_W0), static_cast<unsigned int>(QFVI_MMODE_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_2", QFVI_MMODE_2, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_2_W3), static_cast<unsigned int>(QFVI_MMODE_2_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_2_W2), static_cast<unsigned int>(QFVI_MMODE_2_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_2_W1), static_cast<unsigned int>(QFVI_MMODE_2_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_2_W0), static_cast<unsigned int>(QFVI_MMODE_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_3", QFVI_MMODE_3, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_3_W3), static_cast<unsigned int>(QFVI_MMODE_3_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_3_W2), static_cast<unsigned int>(QFVI_MMODE_3_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_3_W1), static_cast<unsigned int>(QFVI_MMODE_3_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_3_W0), static_cast<unsigned int>(QFVI_MMODE_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_4", QFVI_MMODE_4, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_4_W3), static_cast<unsigned int>(QFVI_MMODE_4_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_4_W2), static_cast<unsigned int>(QFVI_MMODE_4_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_4_W1), static_cast<unsigned int>(QFVI_MMODE_4_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_4_W0), static_cast<unsigned int>(QFVI_MMODE_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_5", QFVI_MMODE_5, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_5_W3), static_cast<unsigned int>(QFVI_MMODE_5_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_5_W2), static_cast<unsigned int>(QFVI_MMODE_5_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_5_W1), static_cast<unsigned int>(QFVI_MMODE_5_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_5_W0), static_cast<unsigned int>(QFVI_MMODE_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_6", QFVI_MMODE_6, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_6_W3), static_cast<unsigned int>(QFVI_MMODE_6_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_6_W2), static_cast<unsigned int>(QFVI_MMODE_6_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_6_W1), static_cast<unsigned int>(QFVI_MMODE_6_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_6_W0), static_cast<unsigned int>(QFVI_MMODE_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_7", QFVI_MMODE_7, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_7_W3), static_cast<unsigned int>(QFVI_MMODE_7_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_7_W2), static_cast<unsigned int>(QFVI_MMODE_7_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_7_W1), static_cast<unsigned int>(QFVI_MMODE_7_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_7_W0), static_cast<unsigned int>(QFVI_MMODE_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_8", QFVI_MMODE_8, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_8_W3), static_cast<unsigned int>(QFVI_MMODE_8_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_8_W2), static_cast<unsigned int>(QFVI_MMODE_8_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_8_W1), static_cast<unsigned int>(QFVI_MMODE_8_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_8_W0), static_cast<unsigned int>(QFVI_MMODE_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_1", QFVI_MONITOR_1, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_1_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_1_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_2", QFVI_MONITOR_2, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_2_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_2_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_3", QFVI_MONITOR_3, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_3_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_3_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_4", QFVI_MONITOR_4, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_4_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_4_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_5", QFVI_MONITOR_5, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_5_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_5_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_6", QFVI_MONITOR_6, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_6_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_6_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_7", QFVI_MONITOR_7, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_7_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_7_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_8", QFVI_MONITOR_8, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_8_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_8_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_1", QFVI_MSMPL_1, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_2", QFVI_MSMPL_2, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_3", QFVI_MSMPL_3, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_4", QFVI_MSMPL_4, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_5", QFVI_MSMPL_5, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_6", QFVI_MSMPL_6, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_7", QFVI_MSMPL_7, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_8", QFVI_MSMPL_8, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_1", QFVI_MSMPL_CNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_2", QFVI_MSMPL_CNT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_3", QFVI_MSMPL_CNT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_4", QFVI_MSMPL_CNT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_5", QFVI_MSMPL_CNT_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_6", QFVI_MSMPL_CNT_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_7", QFVI_MSMPL_CNT_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_8", QFVI_MSMPL_CNT_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_1", QFVI_MSMPL_SHADOW_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_2", QFVI_MSMPL_SHADOW_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_3", QFVI_MSMPL_SHADOW_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_4", QFVI_MSMPL_SHADOW_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_5", QFVI_MSMPL_SHADOW_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_6", QFVI_MSMPL_SHADOW_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_7", QFVI_MSMPL_SHADOW_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_8", QFVI_MSMPL_SHADOW_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_RAIL_MISC_1", QFVI_RAIL_MISC_1, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_1_W1), static_cast<unsigned int>(QFVI_RAIL_MISC_1_W1),
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_1_W0), static_cast<unsigned int>(QFVI_RAIL_MISC_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RAIL_MISC_2", QFVI_RAIL_MISC_2, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_2_W1), static_cast<unsigned int>(QFVI_RAIL_MISC_2_W1),
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_2_W0), static_cast<unsigned int>(QFVI_RAIL_MISC_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RAIL_MISC_3", QFVI_RAIL_MISC_3, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_3_W1), static_cast<unsigned int>(QFVI_RAIL_MISC_3_W1),
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_3_W0), static_cast<unsigned int>(QFVI_RAIL_MISC_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RAIL_MISC_4", QFVI_RAIL_MISC_4, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_4_W1), static_cast<unsigned int>(QFVI_RAIL_MISC_4_W1),
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_4_W0), static_cast<unsigned int>(QFVI_RAIL_MISC_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RDAC_DATA_1", QFVI_RDAC_DATA_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RDAC_DATA_1_R0), static_cast<unsigned int>(QFVI_RDAC_DATA_1_R0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RDAC_DATA_2", QFVI_RDAC_DATA_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RDAC_DATA_2_R0), static_cast<unsigned int>(QFVI_RDAC_DATA_2_R0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RDAC_DATA_3", QFVI_RDAC_DATA_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RDAC_DATA_3_R0), static_cast<unsigned int>(QFVI_RDAC_DATA_3_R0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RDAC_DATA_4", QFVI_RDAC_DATA_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RDAC_DATA_4_R0), static_cast<unsigned int>(QFVI_RDAC_DATA_4_R0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_1", QFVI_REV_1, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_2", QFVI_REV_2, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_3", QFVI_REV_3, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_4", QFVI_REV_4, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_5", QFVI_REV_5, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_6", QFVI_REV_6, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_7", QFVI_REV_7, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_8", QFVI_REV_8, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_1", QFVI_RLY_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W7), static_cast<unsigned int>(QFVI_RLY_1_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W6), static_cast<unsigned int>(QFVI_RLY_1_W6),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W5), static_cast<unsigned int>(QFVI_RLY_1_W5),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W4), static_cast<unsigned int>(QFVI_RLY_1_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W3), static_cast<unsigned int>(QFVI_RLY_1_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W2), static_cast<unsigned int>(QFVI_RLY_1_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W1), static_cast<unsigned int>(QFVI_RLY_1_W1),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W0), static_cast<unsigned int>(QFVI_RLY_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_2", QFVI_RLY_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W7), static_cast<unsigned int>(QFVI_RLY_2_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W6), static_cast<unsigned int>(QFVI_RLY_2_W6),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W5), static_cast<unsigned int>(QFVI_RLY_2_W5),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W4), static_cast<unsigned int>(QFVI_RLY_2_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W3), static_cast<unsigned int>(QFVI_RLY_2_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W2), static_cast<unsigned int>(QFVI_RLY_2_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W1), static_cast<unsigned int>(QFVI_RLY_2_W1),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W0), static_cast<unsigned int>(QFVI_RLY_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_3", QFVI_RLY_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W7), static_cast<unsigned int>(QFVI_RLY_3_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W6), static_cast<unsigned int>(QFVI_RLY_3_W6),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W5), static_cast<unsigned int>(QFVI_RLY_3_W5),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W4), static_cast<unsigned int>(QFVI_RLY_3_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W3), static_cast<unsigned int>(QFVI_RLY_3_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W2), static_cast<unsigned int>(QFVI_RLY_3_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W1), static_cast<unsigned int>(QFVI_RLY_3_W1),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W0), static_cast<unsigned int>(QFVI_RLY_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_4", QFVI_RLY_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W7), static_cast<unsigned int>(QFVI_RLY_4_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W6), static_cast<unsigned int>(QFVI_RLY_4_W6),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W5), static_cast<unsigned int>(QFVI_RLY_4_W5),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W4), static_cast<unsigned int>(QFVI_RLY_4_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W3), static_cast<unsigned int>(QFVI_RLY_4_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W2), static_cast<unsigned int>(QFVI_RLY_4_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W1), static_cast<unsigned int>(QFVI_RLY_4_W1),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W0), static_cast<unsigned int>(QFVI_RLY_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_5", QFVI_RLY_5, 0, 0xc3fc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_5_W7), static_cast<unsigned int>(QFVI_RLY_5_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_5_W4), static_cast<unsigned int>(QFVI_RLY_5_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_5_W3), static_cast<unsigned int>(QFVI_RLY_5_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_5_W2), static_cast<unsigned int>(QFVI_RLY_5_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_5_W1), static_cast<unsigned int>(QFVI_RLY_5_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_6", QFVI_RLY_6, 0, 0xc3fc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_6_W7), static_cast<unsigned int>(QFVI_RLY_6_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_6_W4), static_cast<unsigned int>(QFVI_RLY_6_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_6_W3), static_cast<unsigned int>(QFVI_RLY_6_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_6_W2), static_cast<unsigned int>(QFVI_RLY_6_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_6_W1), static_cast<unsigned int>(QFVI_RLY_6_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_7", QFVI_RLY_7, 0, 0xc3fc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_7_W7), static_cast<unsigned int>(QFVI_RLY_7_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_7_W4), static_cast<unsigned int>(QFVI_RLY_7_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_7_W3), static_cast<unsigned int>(QFVI_RLY_7_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_7_W2), static_cast<unsigned int>(QFVI_RLY_7_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_7_W1), static_cast<unsigned int>(QFVI_RLY_7_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_8", QFVI_RLY_8, 0, 0xc3fc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_8_W7), static_cast<unsigned int>(QFVI_RLY_8_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_8_W4), static_cast<unsigned int>(QFVI_RLY_8_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_8_W3), static_cast<unsigned int>(QFVI_RLY_8_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_8_W2), static_cast<unsigned int>(QFVI_RLY_8_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_8_W1), static_cast<unsigned int>(QFVI_RLY_8_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_FORCE_CAL_L_DLY", QFVI_RLY_FORCE_CAL_L_DLY, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_I_SHARE_ERR", QFVI_RLY_I_SHARE_ERR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_I_SHARE_H", QFVI_RLY_I_SHARE_H, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_H_CH5MSTR_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_H_CH6MSTR_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_H_CH7MSTR_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_H_CH8MSTR_WE), static_cast<unsigned int>(QFVI_RLY_I_SHARE_H_CH8MSTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_I_SHARE_L", QFVI_RLY_I_SHARE_L, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_L_CH2MSTR_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_L_CH3MSTR_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_L_CH4MSTR_WE), static_cast<unsigned int>(QFVI_RLY_I_SHARE_L_CH4MSTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_LF_CAL_DELAY", QFVI_RLY_LF_CAL_DELAY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_SHADOW_REG", QFVI_SHADOW_REG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_SYNC_DRV", QFVI_SYNC_DRV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W8), static_cast<unsigned int>(QFVI_SYNC_DRV_W8),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W7), static_cast<unsigned int>(QFVI_SYNC_DRV_W7),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W6), static_cast<unsigned int>(QFVI_SYNC_DRV_W6),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W5), static_cast<unsigned int>(QFVI_SYNC_DRV_W5),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W4), static_cast<unsigned int>(QFVI_SYNC_DRV_W4),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W3), static_cast<unsigned int>(QFVI_SYNC_DRV_W3),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W2), static_cast<unsigned int>(QFVI_SYNC_DRV_W2),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W1), static_cast<unsigned int>(QFVI_SYNC_DRV_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_SYNC_RCV", QFVI_SYNC_RCV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W8), static_cast<unsigned int>(QFVI_SYNC_RCV_W8),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W7), static_cast<unsigned int>(QFVI_SYNC_RCV_W7),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W6), static_cast<unsigned int>(QFVI_SYNC_RCV_W6),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W5), static_cast<unsigned int>(QFVI_SYNC_RCV_W5),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W4), static_cast<unsigned int>(QFVI_SYNC_RCV_W4),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W3), static_cast<unsigned int>(QFVI_SYNC_RCV_W3),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W2), static_cast<unsigned int>(QFVI_SYNC_RCV_W2),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W1), static_cast<unsigned int>(QFVI_SYNC_RCV_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_SYNC_READ", QFVI_SYNC_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_SYNC_TEST", QFVI_SYNC_TEST, 0, 0x101));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_1", QFVI_TDAC_DATA_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_2", QFVI_TDAC_DATA_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_3", QFVI_TDAC_DATA_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_4", QFVI_TDAC_DATA_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_5", QFVI_TDAC_DATA_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_6", QFVI_TDAC_DATA_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_7", QFVI_TDAC_DATA_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_8", QFVI_TDAC_DATA_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG", QFVI_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_1", QFVI_TEST_REG_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_2", QFVI_TEST_REG_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_3", QFVI_TEST_REG_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_4", QFVI_TEST_REG_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_5", QFVI_TEST_REG_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_6", QFVI_TEST_REG_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_7", QFVI_TEST_REG_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_8", QFVI_TEST_REG_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_1", QFVI_THR_CTRL_1, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_1_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_1_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_1_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_1_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_2", QFVI_THR_CTRL_2, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_2_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_2_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_2_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_2_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_3", QFVI_THR_CTRL_3, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_3_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_3_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_3_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_3_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_4", QFVI_THR_CTRL_4, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_4_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_4_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_4_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_4_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_5", QFVI_THR_CTRL_5, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_5_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_5_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_5_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_5_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_6", QFVI_THR_CTRL_6, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_6_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_6_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_6_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_6_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_7", QFVI_THR_CTRL_7, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_7_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_7_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_7_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_7_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_8", QFVI_THR_CTRL_8, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_8_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_8_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_8_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_8_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_M), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End QFVI

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        QFVI::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
  } // namespace PHX_QFVI
} // namespace LTXC

#endif   // end of file
