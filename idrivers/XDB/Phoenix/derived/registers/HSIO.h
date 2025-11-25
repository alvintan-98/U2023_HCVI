#if !defined(_PHX_HSIO_H_)
#define _PHX_HSIO_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_HSIO {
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
    namespace HSIO_HUGE {
      namespace FX1 { 
     // Begin Module HSIO
        // Definitions for HSIO_HSIO::BREVHS
        constexpr  XDB::REG_ADDR_TYPE BREVHS = 0xe0020080;
        constexpr   XDB::REG_MASK_TYPE BREVHS_MINOR = 0xff00;
        constexpr   int BREVHS_MINOR_OFFSET = 8;
        constexpr   int BREVHS_MINOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BREVHS_MAJOR = 0xff;
        constexpr   int BREVHS_MAJOR_OFFSET = 0;
        constexpr   int BREVHS_MAJOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDIAGHS
        constexpr  XDB::REG_ADDR_TYPE BDIAGHS = 0xe0028080;
        constexpr   XDB::REG_MASK_TYPE BDIAGHS_DIAGREGHS = 0xffffffff;
        constexpr   int BDIAGHS_DIAGREGHS_OFFSET = 0;
        constexpr   int BDIAGHS_DIAGREGHS_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDUTRLYCTL
        constexpr  XDB::REG_ADDR_TYPE BDUTRLYCTL = 0xe0610004;
        constexpr   XDB::REG_MASK_TYPE BDUTRLYCTL_W1 = 0x2;
        constexpr   int BDUTRLYCTL_W1_OFFSET = 1;
        constexpr   int BDUTRLYCTL_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BDUTRLYCTL_RI = 0x1;
        constexpr   int BDUTRLYCTL_RI_OFFSET = 0;
        constexpr   int BDUTRLYCTL_RI_RESET = 0x0;
        // Definitions for HSIO_HSIO::BCALRLYCTL
        constexpr  XDB::REG_ADDR_TYPE BCALRLYCTL = 0xe0008080;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_W15 = 0x8000;
        constexpr   int BCALRLYCTL_W15_OFFSET = 15;
        constexpr   int BCALRLYCTL_W15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_F3 = 0x4000;
        constexpr   int BCALRLYCTL_F3_OFFSET = 14;
        constexpr   int BCALRLYCTL_F3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_F8 = 0x2000;
        constexpr   int BCALRLYCTL_F8_OFFSET = 13;
        constexpr   int BCALRLYCTL_F8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_F2 = 0x1000;
        constexpr   int BCALRLYCTL_F2_OFFSET = 12;
        constexpr   int BCALRLYCTL_F2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_F5 = 0x800;
        constexpr   int BCALRLYCTL_F5_OFFSET = 11;
        constexpr   int BCALRLYCTL_F5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_W10 = 0x400;
        constexpr   int BCALRLYCTL_W10_OFFSET = 10;
        constexpr   int BCALRLYCTL_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_S3 = 0x200;
        constexpr   int BCALRLYCTL_S3_OFFSET = 9;
        constexpr   int BCALRLYCTL_S3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_S8 = 0x100;
        constexpr   int BCALRLYCTL_S8_OFFSET = 8;
        constexpr   int BCALRLYCTL_S8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_S2 = 0x80;
        constexpr   int BCALRLYCTL_S2_OFFSET = 7;
        constexpr   int BCALRLYCTL_S2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_S5 = 0x40;
        constexpr   int BCALRLYCTL_S5_OFFSET = 6;
        constexpr   int BCALRLYCTL_S5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_W5 = 0x20;
        constexpr   int BCALRLYCTL_W5_OFFSET = 5;
        constexpr   int BCALRLYCTL_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_LS = 0x10;
        constexpr   int BCALRLYCTL_LS_OFFSET = 4;
        constexpr   int BCALRLYCTL_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_W3 = 0x8;
        constexpr   int BCALRLYCTL_W3_OFFSET = 3;
        constexpr   int BCALRLYCTL_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_KF = 0x4;
        constexpr   int BCALRLYCTL_KF_OFFSET = 2;
        constexpr   int BCALRLYCTL_KF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_W1 = 0x2;
        constexpr   int BCALRLYCTL_W1_OFFSET = 1;
        constexpr   int BCALRLYCTL_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCALRLYCTL_KS = 0x1;
        constexpr   int BCALRLYCTL_KS_OFFSET = 0;
        constexpr   int BCALRLYCTL_KS_RESET = 0x0;
        // Definitions for HSIO_HSIO::BADCMUXHI
        constexpr  XDB::REG_ADDR_TYPE BADCMUXHI = 0xe0010080;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_N3 = 0x8000000;
        constexpr   int BADCMUXHI_N3_OFFSET = 27;
        constexpr   int BADCMUXHI_N3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_N3_1 = 0x4000000;
        constexpr   int BADCMUXHI_N3_1_OFFSET = 26;
        constexpr   int BADCMUXHI_N3_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_N3_1_1 = 0x2000000;
        constexpr   int BADCMUXHI_N3_1_1_OFFSET = 25;
        constexpr   int BADCMUXHI_N3_1_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_N3_1_1_1 = 0x1000000;
        constexpr   int BADCMUXHI_N3_1_1_1_OFFSET = 24;
        constexpr   int BADCMUXHI_N3_1_1_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_T7 = 0x800000;
        constexpr   int BADCMUXHI_T7_OFFSET = 23;
        constexpr   int BADCMUXHI_T7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_T6 = 0x400000;
        constexpr   int BADCMUXHI_T6_OFFSET = 22;
        constexpr   int BADCMUXHI_T6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_T5 = 0x200000;
        constexpr   int BADCMUXHI_T5_OFFSET = 21;
        constexpr   int BADCMUXHI_T5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_T4 = 0x100000;
        constexpr   int BADCMUXHI_T4_OFFSET = 20;
        constexpr   int BADCMUXHI_T4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_T3 = 0x80000;
        constexpr   int BADCMUXHI_T3_OFFSET = 19;
        constexpr   int BADCMUXHI_T3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_T2 = 0x40000;
        constexpr   int BADCMUXHI_T2_OFFSET = 18;
        constexpr   int BADCMUXHI_T2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_T1 = 0x20000;
        constexpr   int BADCMUXHI_T1_OFFSET = 17;
        constexpr   int BADCMUXHI_T1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_T0 = 0x10000;
        constexpr   int BADCMUXHI_T0_OFFSET = 16;
        constexpr   int BADCMUXHI_T0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_J3 = 0x8000;
        constexpr   int BADCMUXHI_J3_OFFSET = 15;
        constexpr   int BADCMUXHI_J3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_J2 = 0x4000;
        constexpr   int BADCMUXHI_J2_OFFSET = 14;
        constexpr   int BADCMUXHI_J2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_J1 = 0x2000;
        constexpr   int BADCMUXHI_J1_OFFSET = 13;
        constexpr   int BADCMUXHI_J1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_J0 = 0x1000;
        constexpr   int BADCMUXHI_J0_OFFSET = 12;
        constexpr   int BADCMUXHI_J0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_V3 = 0x800;
        constexpr   int BADCMUXHI_V3_OFFSET = 11;
        constexpr   int BADCMUXHI_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_I2 = 0x400;
        constexpr   int BADCMUXHI_I2_OFFSET = 10;
        constexpr   int BADCMUXHI_I2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_L2 = 0x200;
        constexpr   int BADCMUXHI_L2_OFFSET = 9;
        constexpr   int BADCMUXHI_L2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_V2 = 0x100;
        constexpr   int BADCMUXHI_V2_OFFSET = 8;
        constexpr   int BADCMUXHI_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_U0 = 0x80;
        constexpr   int BADCMUXHI_U0_OFFSET = 7;
        constexpr   int BADCMUXHI_U0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_S1 = 0x40;
        constexpr   int BADCMUXHI_S1_OFFSET = 6;
        constexpr   int BADCMUXHI_S1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_S0 = 0x20;
        constexpr   int BADCMUXHI_S0_OFFSET = 5;
        constexpr   int BADCMUXHI_S0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_HS = 0x10;
        constexpr   int BADCMUXHI_HS_OFFSET = 4;
        constexpr   int BADCMUXHI_HS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_HF = 0x8;
        constexpr   int BADCMUXHI_HF_OFFSET = 3;
        constexpr   int BADCMUXHI_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_PM = 0x4;
        constexpr   int BADCMUXHI_PM_OFFSET = 2;
        constexpr   int BADCMUXHI_PM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_D1 = 0x2;
        constexpr   int BADCMUXHI_D1_OFFSET = 1;
        constexpr   int BADCMUXHI_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXHI_D0 = 0x1;
        constexpr   int BADCMUXHI_D0_OFFSET = 0;
        constexpr   int BADCMUXHI_D0_RESET = 0x0;
        // Definitions for HSIO_HSIO::BADCMUXLO
        constexpr  XDB::REG_ADDR_TYPE BADCMUXLO = 0xe0018080;
        constexpr   XDB::REG_MASK_TYPE BADCMUXLO_GD = 0x8;
        constexpr   int BADCMUXLO_GD_OFFSET = 3;
        constexpr   int BADCMUXLO_GD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXLO_NS = 0x4;
        constexpr   int BADCMUXLO_NS_OFFSET = 2;
        constexpr   int BADCMUXLO_NS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXLO_DZ = 0x2;
        constexpr   int BADCMUXLO_DZ_OFFSET = 1;
        constexpr   int BADCMUXLO_DZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMUXLO_LS = 0x1;
        constexpr   int BADCMUXLO_LS_OFFSET = 0;
        constexpr   int BADCMUXLO_LS_RESET = 0x0;
        // Definitions for HSIO_HSIO::BCHCTL
        constexpr  XDB::REG_ADDR_TYPE BCHCTL = 0xe0030080;
        constexpr   XDB::REG_MASK_TYPE BCHCTL_W1 = 0x2;
        constexpr   int BCHCTL_W1_OFFSET = 1;
        constexpr   int BCHCTL_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BCHCTL_CE = 0x1;
        constexpr   int BCHCTL_CE_OFFSET = 0;
        constexpr   int BCHCTL_CE_RESET = 0x0;
        // Definitions for HSIO_HSIO::BCHSEL
        constexpr  XDB::REG_ADDR_TYPE BCHSEL = 0xe0038080;
        constexpr   XDB::REG_MASK_TYPE BCHSEL_CHSEL = 0xffffffff;
        constexpr   int BCHSEL_CHSEL_OFFSET = 0;
        constexpr   int BCHSEL_CHSEL_RESET = 0x0;
        // Definitions for HSIO_HSIO::BRSTCTRL
        constexpr  XDB::REG_ADDR_TYPE BRSTCTRL = 0xe0048080;
        constexpr   XDB::REG_MASK_TYPE BRSTCTRL_DR = 0x100;
        constexpr   int BRSTCTRL_DR_OFFSET = 8;
        constexpr   int BRSTCTRL_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRSTCTRL_PR = 0x80;
        constexpr   int BRSTCTRL_PR_OFFSET = 7;
        constexpr   int BRSTCTRL_PR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRSTCTRL_RR = 0x40;
        constexpr   int BRSTCTRL_RR_OFFSET = 6;
        constexpr   int BRSTCTRL_RR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRSTCTRL_S1 = 0x20;
        constexpr   int BRSTCTRL_S1_OFFSET = 5;
        constexpr   int BRSTCTRL_S1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRSTCTRL_S0 = 0x10;
        constexpr   int BRSTCTRL_S0_OFFSET = 4;
        constexpr   int BRSTCTRL_S0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRSTCTRL_PU = 0x4;
        constexpr   int BRSTCTRL_PU_OFFSET = 2;
        constexpr   int BRSTCTRL_PU_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUMON
        constexpr  XDB::REG_ADDR_TYPE BPMUMON = 0xe0008020;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_W15 = 0x8000;
        constexpr   int BPMUMON_W15_OFFSET = 15;
        constexpr   int BPMUMON_W15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_OT = 0x4000;
        constexpr   int BPMUMON_OT_OFFSET = 14;
        constexpr   int BPMUMON_OT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_TJ = 0x2000;
        constexpr   int BPMUMON_TJ_OFFSET = 13;
        constexpr   int BPMUMON_TJ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_W12 = 0x1000;
        constexpr   int BPMUMON_W12_OFFSET = 12;
        constexpr   int BPMUMON_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_MS = 0x800;
        constexpr   int BPMUMON_MS_OFFSET = 11;
        constexpr   int BPMUMON_MS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_W10 = 0x400;
        constexpr   int BPMUMON_W10_OFFSET = 10;
        constexpr   int BPMUMON_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_ME = 0x200;
        constexpr   int BPMUMON_ME_OFFSET = 9;
        constexpr   int BPMUMON_ME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_W8 = 0x100;
        constexpr   int BPMUMON_W8_OFFSET = 8;
        constexpr   int BPMUMON_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_DG = 0x80;
        constexpr   int BPMUMON_DG_OFFSET = 7;
        constexpr   int BPMUMON_DG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_GE = 0x40;
        constexpr   int BPMUMON_GE_OFFSET = 6;
        constexpr   int BPMUMON_GE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_W5 = 0x20;
        constexpr   int BPMUMON_W5_OFFSET = 5;
        constexpr   int BPMUMON_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_CE = 0x10;
        constexpr   int BPMUMON_CE_OFFSET = 4;
        constexpr   int BPMUMON_CE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_W3 = 0x8;
        constexpr   int BPMUMON_W3_OFFSET = 3;
        constexpr   int BPMUMON_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_S2 = 0x4;
        constexpr   int BPMUMON_S2_OFFSET = 2;
        constexpr   int BPMUMON_S2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_S1 = 0x2;
        constexpr   int BPMUMON_S1_OFFSET = 1;
        constexpr   int BPMUMON_S1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMON_S0 = 0x1;
        constexpr   int BPMUMON_S0_OFFSET = 0;
        constexpr   int BPMUMON_S0_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMURESET
        constexpr  XDB::REG_ADDR_TYPE BPMURESET = 0xe0010020;
        constexpr   XDB::REG_MASK_TYPE BPMURESET_RS = 0x1;
        constexpr   int BPMURESET_RS_OFFSET = 0;
        constexpr   int BPMURESET_RS_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUDIAG
        constexpr  XDB::REG_ADDR_TYPE BPMUDIAG = 0xe0018020;
        constexpr   XDB::REG_MASK_TYPE BPMUDIAG_W3 = 0x8;
        constexpr   int BPMUDIAG_W3_OFFSET = 3;
        constexpr   int BPMUDIAG_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDIAG_D2 = 0x4;
        constexpr   int BPMUDIAG_D2_OFFSET = 2;
        constexpr   int BPMUDIAG_D2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDIAG_D1 = 0x2;
        constexpr   int BPMUDIAG_D1_OFFSET = 1;
        constexpr   int BPMUDIAG_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDIAG_D0 = 0x1;
        constexpr   int BPMUDIAG_D0_OFFSET = 0;
        constexpr   int BPMUDIAG_D0_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUUDCAL
        constexpr  XDB::REG_ADDR_TYPE BPMUUDCAL = 0xe0028020;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_W12 = 0x1000;
        constexpr   int BPMUUDCAL_W12_OFFSET = 12;
        constexpr   int BPMUUDCAL_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_D4 = 0x800;
        constexpr   int BPMUUDCAL_D4_OFFSET = 11;
        constexpr   int BPMUUDCAL_D4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_D3 = 0x400;
        constexpr   int BPMUUDCAL_D3_OFFSET = 10;
        constexpr   int BPMUUDCAL_D3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_D2 = 0x200;
        constexpr   int BPMUUDCAL_D2_OFFSET = 9;
        constexpr   int BPMUUDCAL_D2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_D1 = 0x100;
        constexpr   int BPMUUDCAL_D1_OFFSET = 8;
        constexpr   int BPMUUDCAL_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_D0 = 0x80;
        constexpr   int BPMUUDCAL_D0_OFFSET = 7;
        constexpr   int BPMUUDCAL_D0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_W6 = 0x40;
        constexpr   int BPMUUDCAL_W6_OFFSET = 6;
        constexpr   int BPMUUDCAL_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_D5 = 0x20;
        constexpr   int BPMUUDCAL_D5_OFFSET = 5;
        constexpr   int BPMUUDCAL_D5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_D4_1 = 0x10;
        constexpr   int BPMUUDCAL_D4_1_OFFSET = 4;
        constexpr   int BPMUUDCAL_D4_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_D3_1 = 0x8;
        constexpr   int BPMUUDCAL_D3_1_OFFSET = 3;
        constexpr   int BPMUUDCAL_D3_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_D2_1 = 0x4;
        constexpr   int BPMUUDCAL_D2_1_OFFSET = 2;
        constexpr   int BPMUUDCAL_D2_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_D1_1 = 0x2;
        constexpr   int BPMUUDCAL_D1_1_OFFSET = 1;
        constexpr   int BPMUUDCAL_D1_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUUDCAL_D0_1 = 0x1;
        constexpr   int BPMUUDCAL_D0_1_OFFSET = 0;
        constexpr   int BPMUUDCAL_D0_1_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUMDCAL
        constexpr  XDB::REG_ADDR_TYPE BPMUMDCAL = 0xe0030020;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_W11 = 0x800;
        constexpr   int BPMUMDCAL_W11_OFFSET = 11;
        constexpr   int BPMUMDCAL_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_D8 = 0x400;
        constexpr   int BPMUMDCAL_D8_OFFSET = 10;
        constexpr   int BPMUMDCAL_D8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_D7 = 0x200;
        constexpr   int BPMUMDCAL_D7_OFFSET = 9;
        constexpr   int BPMUMDCAL_D7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_W8 = 0x100;
        constexpr   int BPMUMDCAL_W8_OFFSET = 8;
        constexpr   int BPMUMDCAL_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_D6 = 0x80;
        constexpr   int BPMUMDCAL_D6_OFFSET = 7;
        constexpr   int BPMUMDCAL_D6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_D5 = 0x40;
        constexpr   int BPMUMDCAL_D5_OFFSET = 6;
        constexpr   int BPMUMDCAL_D5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_D4 = 0x20;
        constexpr   int BPMUMDCAL_D4_OFFSET = 5;
        constexpr   int BPMUMDCAL_D4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_W4 = 0x10;
        constexpr   int BPMUMDCAL_W4_OFFSET = 4;
        constexpr   int BPMUMDCAL_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_D3 = 0x8;
        constexpr   int BPMUMDCAL_D3_OFFSET = 3;
        constexpr   int BPMUMDCAL_D3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_D2 = 0x4;
        constexpr   int BPMUMDCAL_D2_OFFSET = 2;
        constexpr   int BPMUMDCAL_D2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_D1 = 0x2;
        constexpr   int BPMUMDCAL_D1_OFFSET = 1;
        constexpr   int BPMUMDCAL_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMDCAL_D0 = 0x1;
        constexpr   int BPMUMDCAL_D0_OFFSET = 0;
        constexpr   int BPMUMDCAL_D0_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUID
        constexpr  XDB::REG_ADDR_TYPE BPMUID = 0xe0020020;
        constexpr   XDB::REG_MASK_TYPE BPMUID_PPID = 0xfff0;
        constexpr   int BPMUID_PPID_OFFSET = 4;
        constexpr   int BPMUID_PPID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUID_PDR = 0xf;
        constexpr   int BPMUID_PDR_OFFSET = 0;
        constexpr   int BPMUID_PDR_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUDRVCFG
        constexpr  XDB::REG_ADDR_TYPE BPMUDRVCFG = 0xe0618004;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_W14 = 0x4000;
        constexpr   int BPMUDRVCFG_W14_OFFSET = 14;
        constexpr   int BPMUDRVCFG_W14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_DC = 0x2000;
        constexpr   int BPMUDRVCFG_DC_OFFSET = 13;
        constexpr   int BPMUDRVCFG_DC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_DM = 0x1000;
        constexpr   int BPMUDRVCFG_DM_OFFSET = 12;
        constexpr   int BPMUDRVCFG_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_W11 = 0x800;
        constexpr   int BPMUDRVCFG_W11_OFFSET = 11;
        constexpr   int BPMUDRVCFG_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_RT = 0x400;
        constexpr   int BPMUDRVCFG_RT_OFFSET = 10;
        constexpr   int BPMUDRVCFG_RT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_PCPCON = 0x200;
        constexpr   int BPMUDRVCFG_PCPCON_OFFSET = 9;
        constexpr   int BPMUDRVCFG_PCPCON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_XO = 0x100;
        constexpr   int BPMUDRVCFG_XO_OFFSET = 8;
        constexpr   int BPMUDRVCFG_XO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_W7 = 0x80;
        constexpr   int BPMUDRVCFG_W7_OFFSET = 7;
        constexpr   int BPMUDRVCFG_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_RE = 0x40;
        constexpr   int BPMUDRVCFG_RE_OFFSET = 6;
        constexpr   int BPMUDRVCFG_RE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_CE = 0x20;
        constexpr   int BPMUDRVCFG_CE_OFFSET = 5;
        constexpr   int BPMUDRVCFG_CE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_W4 = 0x10;
        constexpr   int BPMUDRVCFG_W4_OFFSET = 4;
        constexpr   int BPMUDRVCFG_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_RD = 0x8;
        constexpr   int BPMUDRVCFG_RD_OFFSET = 3;
        constexpr   int BPMUDRVCFG_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_CD = 0x4;
        constexpr   int BPMUDRVCFG_CD_OFFSET = 2;
        constexpr   int BPMUDRVCFG_CD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_W1 = 0x2;
        constexpr   int BPMUDRVCFG_W1_OFFSET = 1;
        constexpr   int BPMUDRVCFG_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVCFG_RC = 0x1;
        constexpr   int BPMUDRVCFG_RC_OFFSET = 0;
        constexpr   int BPMUDRVCFG_RC_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUIRANGE
        constexpr  XDB::REG_ADDR_TYPE BPMUIRANGE = 0xe0620004;
        constexpr   XDB::REG_MASK_TYPE BPMUIRANGE_W8 = 0x100;
        constexpr   int BPMUIRANGE_W8_OFFSET = 8;
        constexpr   int BPMUIRANGE_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUIRANGE_IR = 0xff;
        constexpr   int BPMUIRANGE_IR_OFFSET = 0;
        constexpr   int BPMUIRANGE_IR_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUCFG
        constexpr  XDB::REG_ADDR_TYPE BPMUCFG = 0xe0628004;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_W15 = 0x8000;
        constexpr   int BPMUCFG_W15_OFFSET = 15;
        constexpr   int BPMUCFG_W15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_CE = 0x4000;
        constexpr   int BPMUCFG_CE_OFFSET = 14;
        constexpr   int BPMUCFG_CE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_W13 = 0x2000;
        constexpr   int BPMUCFG_W13_OFFSET = 13;
        constexpr   int BPMUCFG_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_SD = 0x1000;
        constexpr   int BPMUCFG_SD_OFFSET = 12;
        constexpr   int BPMUCFG_SD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_W11 = 0x800;
        constexpr   int BPMUCFG_W11_OFFSET = 11;
        constexpr   int BPMUCFG_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_VC = 0x400;
        constexpr   int BPMUCFG_VC_OFFSET = 10;
        constexpr   int BPMUCFG_VC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_W9 = 0x200;
        constexpr   int BPMUCFG_W9_OFFSET = 9;
        constexpr   int BPMUCFG_W9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_BV = 0x100;
        constexpr   int BPMUCFG_BV_OFFSET = 8;
        constexpr   int BPMUCFG_BV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_W7 = 0x80;
        constexpr   int BPMUCFG_W7_OFFSET = 7;
        constexpr   int BPMUCFG_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_LS = 0x40;
        constexpr   int BPMUCFG_LS_OFFSET = 6;
        constexpr   int BPMUCFG_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_W5 = 0x20;
        constexpr   int BPMUCFG_W5_OFFSET = 5;
        constexpr   int BPMUCFG_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_LP = 0x10;
        constexpr   int BPMUCFG_LP_OFFSET = 4;
        constexpr   int BPMUCFG_LP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_W3 = 0x8;
        constexpr   int BPMUCFG_W3_OFFSET = 3;
        constexpr   int BPMUCFG_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_MS = 0x4;
        constexpr   int BPMUCFG_MS_OFFSET = 2;
        constexpr   int BPMUCFG_MS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_W1 = 0x2;
        constexpr   int BPMUCFG_W1_OFFSET = 1;
        constexpr   int BPMUCFG_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCFG_FR = 0x1;
        constexpr   int BPMUCFG_FR_OFFSET = 0;
        constexpr   int BPMUCFG_FR_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUCHDIAG
        constexpr  XDB::REG_ADDR_TYPE BPMUCHDIAG = 0xe0630004;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_WB = 0x4000;
        constexpr   int BPMUCHDIAG_WB_OFFSET = 14;
        constexpr   int BPMUCHDIAG_WB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_WA = 0x2000;
        constexpr   int BPMUCHDIAG_WA_OFFSET = 13;
        constexpr   int BPMUCHDIAG_WA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_W12 = 0x1000;
        constexpr   int BPMUCHDIAG_W12_OFFSET = 12;
        constexpr   int BPMUCHDIAG_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_FS = 0x800;
        constexpr   int BPMUCHDIAG_FS_OFFSET = 11;
        constexpr   int BPMUCHDIAG_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_W10 = 0x400;
        constexpr   int BPMUCHDIAG_W10_OFFSET = 10;
        constexpr   int BPMUCHDIAG_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_CO = 0x200;
        constexpr   int BPMUCHDIAG_CO_OFFSET = 9;
        constexpr   int BPMUCHDIAG_CO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_CB = 0x100;
        constexpr   int BPMUCHDIAG_CB_OFFSET = 8;
        constexpr   int BPMUCHDIAG_CB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_CA = 0x80;
        constexpr   int BPMUCHDIAG_CA_OFFSET = 7;
        constexpr   int BPMUCHDIAG_CA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_W6 = 0x40;
        constexpr   int BPMUCHDIAG_W6_OFFSET = 6;
        constexpr   int BPMUCHDIAG_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_DM = 0x20;
        constexpr   int BPMUCHDIAG_DM_OFFSET = 5;
        constexpr   int BPMUCHDIAG_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_W4 = 0x10;
        constexpr   int BPMUCHDIAG_W4_OFFSET = 4;
        constexpr   int BPMUCHDIAG_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUCHDIAG_CHDIAG = 0xf;
        constexpr   int BPMUCHDIAG_CHDIAG_OFFSET = 0;
        constexpr   int BPMUCHDIAG_CHDIAG_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUVRANGE
        constexpr  XDB::REG_ADDR_TYPE BPMUVRANGE = 0xe0638004;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_W13 = 0x2000;
        constexpr   int BPMUVRANGE_W13_OFFSET = 13;
        constexpr   int BPMUVRANGE_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_SC = 0x1000;
        constexpr   int BPMUVRANGE_SC_OFFSET = 12;
        constexpr   int BPMUVRANGE_SC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_W11 = 0x800;
        constexpr   int BPMUVRANGE_W11_OFFSET = 11;
        constexpr   int BPMUVRANGE_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_RZ = 0x400;
        constexpr   int BPMUVRANGE_RZ_OFFSET = 10;
        constexpr   int BPMUVRANGE_RZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_CZ = 0x200;
        constexpr   int BPMUVRANGE_CZ_OFFSET = 9;
        constexpr   int BPMUVRANGE_CZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_W8 = 0x100;
        constexpr   int BPMUVRANGE_W8_OFFSET = 8;
        constexpr   int BPMUVRANGE_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_D1 = 0x80;
        constexpr   int BPMUVRANGE_D1_OFFSET = 7;
        constexpr   int BPMUVRANGE_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_D0 = 0x40;
        constexpr   int BPMUVRANGE_D0_OFFSET = 6;
        constexpr   int BPMUVRANGE_D0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_W5 = 0x20;
        constexpr   int BPMUVRANGE_W5_OFFSET = 5;
        constexpr   int BPMUVRANGE_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_F1 = 0x10;
        constexpr   int BPMUVRANGE_F1_OFFSET = 4;
        constexpr   int BPMUVRANGE_F1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_F0 = 0x8;
        constexpr   int BPMUVRANGE_F0_OFFSET = 3;
        constexpr   int BPMUVRANGE_F0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_W2 = 0x4;
        constexpr   int BPMUVRANGE_W2_OFFSET = 2;
        constexpr   int BPMUVRANGE_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_P1 = 0x2;
        constexpr   int BPMUVRANGE_P1_OFFSET = 1;
        constexpr   int BPMUVRANGE_P1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUVRANGE_P0 = 0x1;
        constexpr   int BPMUVRANGE_P0_OFFSET = 0;
        constexpr   int BPMUVRANGE_P0_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUFSCOMP
        constexpr  XDB::REG_ADDR_TYPE BPMUFSCOMP = 0xe0640004;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_W12 = 0x1000;
        constexpr   int BPMUFSCOMP_W12_OFFSET = 12;
        constexpr   int BPMUFSCOMP_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_RS = 0x800;
        constexpr   int BPMUFSCOMP_RS_OFFSET = 11;
        constexpr   int BPMUFSCOMP_RS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_W10 = 0x400;
        constexpr   int BPMUFSCOMP_W10_OFFSET = 10;
        constexpr   int BPMUFSCOMP_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_D2 = 0x200;
        constexpr   int BPMUFSCOMP_D2_OFFSET = 9;
        constexpr   int BPMUFSCOMP_D2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_D1 = 0x100;
        constexpr   int BPMUFSCOMP_D1_OFFSET = 8;
        constexpr   int BPMUFSCOMP_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_D0 = 0x80;
        constexpr   int BPMUFSCOMP_D0_OFFSET = 7;
        constexpr   int BPMUFSCOMP_D0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_W6 = 0x40;
        constexpr   int BPMUFSCOMP_W6_OFFSET = 6;
        constexpr   int BPMUFSCOMP_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_SS = 0x20;
        constexpr   int BPMUFSCOMP_SS_OFFSET = 5;
        constexpr   int BPMUFSCOMP_SS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_W4 = 0x10;
        constexpr   int BPMUFSCOMP_W4_OFFSET = 4;
        constexpr   int BPMUFSCOMP_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_FS = 0x8;
        constexpr   int BPMUFSCOMP_FS_OFFSET = 3;
        constexpr   int BPMUFSCOMP_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_W2 = 0x4;
        constexpr   int BPMUFSCOMP_W2_OFFSET = 2;
        constexpr   int BPMUFSCOMP_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_RF = 0x2;
        constexpr   int BPMUFSCOMP_RF_OFFSET = 1;
        constexpr   int BPMUFSCOMP_RF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUFSCOMP_FF = 0x1;
        constexpr   int BPMUFSCOMP_FF_OFFSET = 0;
        constexpr   int BPMUFSCOMP_FF_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUPWRDN
        constexpr  XDB::REG_ADDR_TYPE BPMUPWRDN = 0xe0648004;
        constexpr   XDB::REG_MASK_TYPE BPMUPWRDN_W9 = 0x200;
        constexpr   int BPMUPWRDN_W9_OFFSET = 9;
        constexpr   int BPMUPWRDN_W9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUPWRDN_M1 = 0x100;
        constexpr   int BPMUPWRDN_M1_OFFSET = 8;
        constexpr   int BPMUPWRDN_M1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUPWRDN_M0 = 0x80;
        constexpr   int BPMUPWRDN_M0_OFFSET = 7;
        constexpr   int BPMUPWRDN_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUPWRDN_W6 = 0x40;
        constexpr   int BPMUPWRDN_W6_OFFSET = 6;
        constexpr   int BPMUPWRDN_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUPWRDN_GE = 0x20;
        constexpr   int BPMUPWRDN_GE_OFFSET = 5;
        constexpr   int BPMUPWRDN_GE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUPWRDN_DB = 0x10;
        constexpr   int BPMUPWRDN_DB_OFFSET = 4;
        constexpr   int BPMUPWRDN_DB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUPWRDN_EC = 0x8;
        constexpr   int BPMUPWRDN_EC_OFFSET = 3;
        constexpr   int BPMUPWRDN_EC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUPWRDN_W2 = 0x4;
        constexpr   int BPMUPWRDN_W2_OFFSET = 2;
        constexpr   int BPMUPWRDN_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUPWRDN_CM = 0x2;
        constexpr   int BPMUPWRDN_CM_OFFSET = 1;
        constexpr   int BPMUPWRDN_CM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUPWRDN_DM = 0x1;
        constexpr   int BPMUPWRDN_DM_OFFSET = 0;
        constexpr   int BPMUPWRDN_DM_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUMD
        constexpr  XDB::REG_ADDR_TYPE BPMUMD = 0xe0050080;
        constexpr   XDB::REG_MASK_TYPE BPMUMD_W31 = 0x80000000;
        constexpr   int BPMUMD_W31_OFFSET = 31;
        constexpr   int BPMUMD_W31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMD_SCKDIS = 0x40000000;
        constexpr   int BPMUMD_SCKDIS_OFFSET = 30;
        constexpr   int BPMUMD_SCKDIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMD_W10 = 0x400;
        constexpr   int BPMUMD_W10_OFFSET = 10;
        constexpr   int BPMUMD_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMD_BC = 0x200;
        constexpr   int BPMUMD_BC_OFFSET = 9;
        constexpr   int BPMUMD_BC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMD_W6 = 0x40;
        constexpr   int BPMUMD_W6_OFFSET = 6;
        constexpr   int BPMUMD_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMD_CM = 0x20;
        constexpr   int BPMUMD_CM_OFFSET = 5;
        constexpr   int BPMUMD_CM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMD_W4 = 0x10;
        constexpr   int BPMUMD_W4_OFFSET = 4;
        constexpr   int BPMUMD_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMD_CRANGE = 0xc;
        constexpr   int BPMUMD_CRANGE_OFFSET = 2;
        constexpr   int BPMUMD_CRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMD_W1 = 0x2;
        constexpr   int BPMUMD_W1_OFFSET = 1;
        constexpr   int BPMUMD_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPMUMD_FC = 0x1;
        constexpr   int BPMUMD_FC_OFFSET = 0;
        constexpr   int BPMUMD_FC_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUVF
        constexpr  XDB::REG_ADDR_TYPE BPMUVF = 0xe0650004;
        constexpr   XDB::REG_MASK_TYPE BPMUVF_VF = 0xffff;
        constexpr   int BPMUVF_VF_OFFSET = 0;
        constexpr   int BPMUVF_VF_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUIF
        constexpr  XDB::REG_ADDR_TYPE BPMUIF = 0xe0658004;
        constexpr   XDB::REG_MASK_TYPE BPMUIF_IF = 0xffff;
        constexpr   int BPMUIF_IF_OFFSET = 0;
        constexpr   int BPMUIF_IF_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUADC
        constexpr  XDB::REG_ADDR_TYPE BPMUADC = 0xe0660004;
        constexpr   XDB::REG_MASK_TYPE BPMUADC_ADC = 0xffff;
        constexpr   int BPMUADC_ADC_OFFSET = 0;
        constexpr   int BPMUADC_ADC_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUVCH
        constexpr  XDB::REG_ADDR_TYPE BPMUVCH = 0xe0668004;
        constexpr   XDB::REG_MASK_TYPE BPMUVCH_VCH = 0xffff;
        constexpr   int BPMUVCH_VCH_OFFSET = 0;
        constexpr   int BPMUVCH_VCH_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUVCL
        constexpr  XDB::REG_ADDR_TYPE BPMUVCL = 0xe0670004;
        constexpr   XDB::REG_MASK_TYPE BPMUVCL_VCL = 0xffff;
        constexpr   int BPMUVCL_VCL_OFFSET = 0;
        constexpr   int BPMUVCL_VCL_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUICH
        constexpr  XDB::REG_ADDR_TYPE BPMUICH = 0xe0678004;
        constexpr   XDB::REG_MASK_TYPE BPMUICH_ICH = 0xffff;
        constexpr   int BPMUICH_ICH_OFFSET = 0;
        constexpr   int BPMUICH_ICH_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUICL
        constexpr  XDB::REG_ADDR_TYPE BPMUICL = 0xe0680004;
        constexpr   XDB::REG_MASK_TYPE BPMUICL_ICL = 0xffff;
        constexpr   int BPMUICL_ICL_OFFSET = 0;
        constexpr   int BPMUICL_ICL_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUCHCALG
        constexpr  XDB::REG_ADDR_TYPE BPMUCHCALG = 0xe0688004;
        constexpr   XDB::REG_MASK_TYPE BPMUCHCALG_GAIN = 0xffff;
        constexpr   int BPMUCHCALG_GAIN_OFFSET = 0;
        constexpr   int BPMUCHCALG_GAIN_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUCHCALO
        constexpr  XDB::REG_ADDR_TYPE BPMUCHCALO = 0xe0690004;
        constexpr   XDB::REG_MASK_TYPE BPMUCHCALO_OFFSET = 0xffff;
        constexpr   int BPMUCHCALO_OFFSET_OFFSET = 0;
        constexpr   int BPMUCHCALO_OFFSET_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUCLCALG
        constexpr  XDB::REG_ADDR_TYPE BPMUCLCALG = 0xe0698004;
        constexpr   XDB::REG_MASK_TYPE BPMUCLCALG_GAIN = 0xffff;
        constexpr   int BPMUCLCALG_GAIN_OFFSET = 0;
        constexpr   int BPMUCLCALG_GAIN_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUCLCALO
        constexpr  XDB::REG_ADDR_TYPE BPMUCLCALO = 0xe06a0004;
        constexpr   XDB::REG_MASK_TYPE BPMUCLCALO_OFFSET = 0xffff;
        constexpr   int BPMUCLCALO_OFFSET_OFFSET = 0;
        constexpr   int BPMUCLCALO_OFFSET_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUFCALG
        constexpr  XDB::REG_ADDR_TYPE BPMUFCALG = 0xe06a8004;
        constexpr   XDB::REG_MASK_TYPE BPMUFCALG_GAIN = 0xffff;
        constexpr   int BPMUFCALG_GAIN_OFFSET = 0;
        constexpr   int BPMUFCALG_GAIN_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUFCALO
        constexpr  XDB::REG_ADDR_TYPE BPMUFCALO = 0xe06b0004;
        constexpr   XDB::REG_MASK_TYPE BPMUFCALO_OFFSET = 0xffff;
        constexpr   int BPMUFCALO_OFFSET_OFFSET = 0;
        constexpr   int BPMUFCALO_OFFSET_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUACALG
        constexpr  XDB::REG_ADDR_TYPE BPMUACALG = 0xe06b8004;
        constexpr   XDB::REG_MASK_TYPE BPMUACALG_GAIN = 0xffff;
        constexpr   int BPMUACALG_GAIN_OFFSET = 0;
        constexpr   int BPMUACALG_GAIN_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUACALO
        constexpr  XDB::REG_ADDR_TYPE BPMUACALO = 0xe06c0004;
        constexpr   XDB::REG_MASK_TYPE BPMUACALO_OFFSET = 0xffff;
        constexpr   int BPMUACALO_OFFSET_OFFSET = 0;
        constexpr   int BPMUACALO_OFFSET_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUACALCM
        constexpr  XDB::REG_ADDR_TYPE BPMUACALCM = 0xe0700004;
        constexpr   XDB::REG_MASK_TYPE BPMUACALCM_CM = 0xffff;
        constexpr   int BPMUACALCM_CM_OFFSET = 0;
        constexpr   int BPMUACALCM_CM_RESET = 0x0;
        // Definitions for HSIO_HSIO::BADCMIND
        constexpr  XDB::REG_ADDR_TYPE BADCMIND = 0xe0058080;
        constexpr   XDB::REG_MASK_TYPE BADCMIND_INDEX = 0x3ff;
        constexpr   int BADCMIND_INDEX_OFFSET = 0;
        constexpr   int BADCMIND_INDEX_RESET = 0x0;
        // Definitions for HSIO_HSIO::BADCMDATA
        constexpr  XDB::REG_ADDR_TYPE BADCMDATA = 0xe0060080;
        constexpr   XDB::REG_MASK_TYPE BADCMDATA_DATA = 0xffff;
        constexpr   int BADCMDATA_DATA_OFFSET = 0;
        constexpr   int BADCMDATA_DATA_RESET = 0x0;
        // Definitions for HSIO_HSIO::BADCMST
        constexpr  XDB::REG_ADDR_TYPE BADCMST = 0xe0068080;
        constexpr   XDB::REG_MASK_TYPE BADCMST_MSTIME = 0xffff;
        constexpr   int BADCMST_MSTIME_OFFSET = 0;
        constexpr   int BADCMST_MSTIME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMST_K0 = 0xffff8000;
        constexpr   int BADCMST_K0_OFFSET = 15;
        constexpr   int BADCMST_K0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BADCMST_K0_1 = 0xffff8000;
        constexpr   int BADCMST_K0_1_OFFSET = 15;
        constexpr   int BADCMST_K0_1_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUDRVEN
        constexpr  XDB::REG_ADDR_TYPE BPMUDRVEN = 0xe0038020;
        constexpr   XDB::REG_MASK_TYPE BPMUDRVEN_PMUDRVEN = 0x1;
        constexpr   int BPMUDRVEN_PMUDRVEN_OFFSET = 0;
        constexpr   int BPMUDRVEN_PMUDRVEN_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUVFCR
        constexpr  XDB::REG_ADDR_TYPE BPMUVFCR = 0xe06c8004;
        constexpr   XDB::REG_MASK_TYPE BPMUVFCR_VFCOR = 0xffff;
        constexpr   int BPMUVFCR_VFCOR_OFFSET = 0;
        constexpr   int BPMUVFCR_VFCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUIFCR
        constexpr  XDB::REG_ADDR_TYPE BPMUIFCR = 0xe06d0004;
        constexpr   XDB::REG_MASK_TYPE BPMUIFCR_IFCOR = 0xffff;
        constexpr   int BPMUIFCR_IFCOR_OFFSET = 0;
        constexpr   int BPMUIFCR_IFCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUVCHCR
        constexpr  XDB::REG_ADDR_TYPE BPMUVCHCR = 0xe06d8004;
        constexpr   XDB::REG_MASK_TYPE BPMUVCHCR_VCHCOR = 0xffff;
        constexpr   int BPMUVCHCR_VCHCOR_OFFSET = 0;
        constexpr   int BPMUVCHCR_VCHCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUVCLCR
        constexpr  XDB::REG_ADDR_TYPE BPMUVCLCR = 0xe06e0004;
        constexpr   XDB::REG_MASK_TYPE BPMUVCLCR_VCLCOR = 0xffff;
        constexpr   int BPMUVCLCR_VCLCOR_OFFSET = 0;
        constexpr   int BPMUVCLCR_VCLCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUICHCR
        constexpr  XDB::REG_ADDR_TYPE BPMUICHCR = 0xe06e8004;
        constexpr   XDB::REG_MASK_TYPE BPMUICHCR_ICHCOR = 0xffff;
        constexpr   int BPMUICHCR_ICHCOR_OFFSET = 0;
        constexpr   int BPMUICHCR_ICHCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUICLCR
        constexpr  XDB::REG_ADDR_TYPE BPMUICLCR = 0xe06f0004;
        constexpr   XDB::REG_MASK_TYPE BPMUICLCR_ICLCOR = 0xffff;
        constexpr   int BPMUICLCR_ICLCOR_OFFSET = 0;
        constexpr   int BPMUICLCR_ICLCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPMUVTTCR
        constexpr  XDB::REG_ADDR_TYPE BPMUVTTCR = 0xe06f8004;
        constexpr   XDB::REG_MASK_TYPE BPMUVTTCR_VTTCOR = 0xffff;
        constexpr   int BPMUVTTCR_VTTCOR_OFFSET = 0;
        constexpr   int BPMUVTTCR_VTTCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::BLAPVBG
        constexpr  XDB::REG_ADDR_TYPE BLAPVBG = 0xe0e40040;
        constexpr   XDB::REG_MASK_TYPE BLAPVBG_LVBG = 0xffff;
        constexpr   int BLAPVBG_LVBG_OFFSET = 0;
        constexpr   int BLAPVBG_LVBG_RESET = 0x0;
        // Definitions for HSIO_HSIO::BREFDAC
        constexpr  XDB::REG_ADDR_TYPE BREFDAC = 0xe0e48040;
        constexpr   XDB::REG_MASK_TYPE BREFDAC_RD = 0xffff;
        constexpr   int BREFDAC_RD_OFFSET = 0;
        constexpr   int BREFDAC_RD_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPEST
        constexpr  XDB::REG_ADDR_TYPE BPEST = 0xe0088080;
        constexpr   XDB::REG_MASK_TYPE BPEST_BY = 0x80000000;
        constexpr   int BPEST_BY_OFFSET = 31;
        constexpr   int BPEST_BY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_W13 = 0x2000;
        constexpr   int BPEST_W13_OFFSET = 13;
        constexpr   int BPEST_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_OR = 0x1000;
        constexpr   int BPEST_OR_OFFSET = 12;
        constexpr   int BPEST_OR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_FE = 0x800;
        constexpr   int BPEST_FE_OFFSET = 11;
        constexpr   int BPEST_FE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_DO = 0x400;
        constexpr   int BPEST_DO_OFFSET = 10;
        constexpr   int BPEST_DO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_PY = 0x200;
        constexpr   int BPEST_PY_OFFSET = 9;
        constexpr   int BPEST_PY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_BR = 0x80;
        constexpr   int BPEST_BR_OFFSET = 7;
        constexpr   int BPEST_BR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_SB = 0x20;
        constexpr   int BPEST_SB_OFFSET = 5;
        constexpr   int BPEST_SB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_MY = 0x10;
        constexpr   int BPEST_MY_OFFSET = 4;
        constexpr   int BPEST_MY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_AY = 0x8;
        constexpr   int BPEST_AY_OFFSET = 3;
        constexpr   int BPEST_AY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_DY = 0x4;
        constexpr   int BPEST_DY_OFFSET = 2;
        constexpr   int BPEST_DY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_CY = 0x2;
        constexpr   int BPEST_CY_OFFSET = 1;
        constexpr   int BPEST_CY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEST_RY = 0x1;
        constexpr   int BPEST_RY_OFFSET = 0;
        constexpr   int BPEST_RY_RESET = 0x0;
        // Definitions for HSIO_HSIO::BFAULT
        constexpr  XDB::REG_ADDR_TYPE BFAULT = 0xe0098080;
        constexpr   XDB::REG_MASK_TYPE BFAULT_AF = 0x80000000;
        constexpr   int BFAULT_AF_OFFSET = 31;
        constexpr   int BFAULT_AF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BFAULT_CF = 0x400;
        constexpr   int BFAULT_CF_OFFSET = 10;
        constexpr   int BFAULT_CF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BFAULT_SF = 0x200;
        constexpr   int BFAULT_SF_OFFSET = 9;
        constexpr   int BFAULT_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BFAULT_LF = 0x100;
        constexpr   int BFAULT_LF_OFFSET = 8;
        constexpr   int BFAULT_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BFAULT_O7 = 0x80;
        constexpr   int BFAULT_O7_OFFSET = 7;
        constexpr   int BFAULT_O7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BFAULT_O6 = 0x40;
        constexpr   int BFAULT_O6_OFFSET = 6;
        constexpr   int BFAULT_O6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BFAULT_O5 = 0x20;
        constexpr   int BFAULT_O5_OFFSET = 5;
        constexpr   int BFAULT_O5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BFAULT_O4 = 0x10;
        constexpr   int BFAULT_O4_OFFSET = 4;
        constexpr   int BFAULT_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BFAULT_O3 = 0x8;
        constexpr   int BFAULT_O3_OFFSET = 3;
        constexpr   int BFAULT_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BFAULT_O2 = 0x4;
        constexpr   int BFAULT_O2_OFFSET = 2;
        constexpr   int BFAULT_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BFAULT_O1 = 0x2;
        constexpr   int BFAULT_O1_OFFSET = 1;
        constexpr   int BFAULT_O1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BFAULT_O0 = 0x1;
        constexpr   int BFAULT_O0_OFFSET = 0;
        constexpr   int BFAULT_O0_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPEINH
        constexpr  XDB::REG_ADDR_TYPE BPEINH = 0xe0090080;
        constexpr   XDB::REG_MASK_TYPE BPEINH_W1 = 0x2;
        constexpr   int BPEINH_W1_OFFSET = 1;
        constexpr   int BPEINH_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPEINH_LI = 0x1;
        constexpr   int BPEINH_LI_OFFSET = 0;
        constexpr   int BPEINH_LI_RESET = 0x0;
        // Definitions for HSIO_HSIO::BLVLINHL
        constexpr  XDB::REG_ADDR_TYPE BLVLINHL = 0xe00c8080;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W31 = 0x80000000;
        constexpr   int BLVLINHL_W31_OFFSET = 31;
        constexpr   int BLVLINHL_W31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_IF = 0x40000000;
        constexpr   int BLVLINHL_IF_OFFSET = 30;
        constexpr   int BLVLINHL_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W29 = 0x20000000;
        constexpr   int BLVLINHL_W29_OFFSET = 29;
        constexpr   int BLVLINHL_W29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_IE = 0x10000000;
        constexpr   int BLVLINHL_IE_OFFSET = 28;
        constexpr   int BLVLINHL_IE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W27 = 0x8000000;
        constexpr   int BLVLINHL_W27_OFFSET = 27;
        constexpr   int BLVLINHL_W27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_ID = 0x4000000;
        constexpr   int BLVLINHL_ID_OFFSET = 26;
        constexpr   int BLVLINHL_ID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W25 = 0x2000000;
        constexpr   int BLVLINHL_W25_OFFSET = 25;
        constexpr   int BLVLINHL_W25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_IC = 0x1000000;
        constexpr   int BLVLINHL_IC_OFFSET = 24;
        constexpr   int BLVLINHL_IC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W23 = 0x800000;
        constexpr   int BLVLINHL_W23_OFFSET = 23;
        constexpr   int BLVLINHL_W23_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_IB = 0x400000;
        constexpr   int BLVLINHL_IB_OFFSET = 22;
        constexpr   int BLVLINHL_IB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W21 = 0x200000;
        constexpr   int BLVLINHL_W21_OFFSET = 21;
        constexpr   int BLVLINHL_W21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_IA = 0x100000;
        constexpr   int BLVLINHL_IA_OFFSET = 20;
        constexpr   int BLVLINHL_IA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W19 = 0x80000;
        constexpr   int BLVLINHL_W19_OFFSET = 19;
        constexpr   int BLVLINHL_W19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_I9 = 0x40000;
        constexpr   int BLVLINHL_I9_OFFSET = 18;
        constexpr   int BLVLINHL_I9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W17 = 0x20000;
        constexpr   int BLVLINHL_W17_OFFSET = 17;
        constexpr   int BLVLINHL_W17_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_I8 = 0x10000;
        constexpr   int BLVLINHL_I8_OFFSET = 16;
        constexpr   int BLVLINHL_I8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W15 = 0x8000;
        constexpr   int BLVLINHL_W15_OFFSET = 15;
        constexpr   int BLVLINHL_W15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_I7 = 0x4000;
        constexpr   int BLVLINHL_I7_OFFSET = 14;
        constexpr   int BLVLINHL_I7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W13 = 0x2000;
        constexpr   int BLVLINHL_W13_OFFSET = 13;
        constexpr   int BLVLINHL_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_I6 = 0x1000;
        constexpr   int BLVLINHL_I6_OFFSET = 12;
        constexpr   int BLVLINHL_I6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W11 = 0x800;
        constexpr   int BLVLINHL_W11_OFFSET = 11;
        constexpr   int BLVLINHL_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_I5 = 0x400;
        constexpr   int BLVLINHL_I5_OFFSET = 10;
        constexpr   int BLVLINHL_I5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W9 = 0x200;
        constexpr   int BLVLINHL_W9_OFFSET = 9;
        constexpr   int BLVLINHL_W9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_I4 = 0x100;
        constexpr   int BLVLINHL_I4_OFFSET = 8;
        constexpr   int BLVLINHL_I4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W7 = 0x80;
        constexpr   int BLVLINHL_W7_OFFSET = 7;
        constexpr   int BLVLINHL_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_I3 = 0x40;
        constexpr   int BLVLINHL_I3_OFFSET = 6;
        constexpr   int BLVLINHL_I3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W5 = 0x20;
        constexpr   int BLVLINHL_W5_OFFSET = 5;
        constexpr   int BLVLINHL_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_I2 = 0x10;
        constexpr   int BLVLINHL_I2_OFFSET = 4;
        constexpr   int BLVLINHL_I2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W3 = 0x8;
        constexpr   int BLVLINHL_W3_OFFSET = 3;
        constexpr   int BLVLINHL_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_I1 = 0x4;
        constexpr   int BLVLINHL_I1_OFFSET = 2;
        constexpr   int BLVLINHL_I1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_W1 = 0x2;
        constexpr   int BLVLINHL_W1_OFFSET = 1;
        constexpr   int BLVLINHL_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHL_I0 = 0x1;
        constexpr   int BLVLINHL_I0_OFFSET = 0;
        constexpr   int BLVLINHL_I0_RESET = 0x0;
        // Definitions for HSIO_HSIO::BLVLINHH
        constexpr  XDB::REG_ADDR_TYPE BLVLINHH = 0xe00d0080;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W31 = 0x80000000;
        constexpr   int BLVLINHH_W31_OFFSET = 31;
        constexpr   int BLVLINHH_W31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_IF = 0x40000000;
        constexpr   int BLVLINHH_IF_OFFSET = 30;
        constexpr   int BLVLINHH_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W29 = 0x20000000;
        constexpr   int BLVLINHH_W29_OFFSET = 29;
        constexpr   int BLVLINHH_W29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_IE = 0x10000000;
        constexpr   int BLVLINHH_IE_OFFSET = 28;
        constexpr   int BLVLINHH_IE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W27 = 0x8000000;
        constexpr   int BLVLINHH_W27_OFFSET = 27;
        constexpr   int BLVLINHH_W27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_ID = 0x4000000;
        constexpr   int BLVLINHH_ID_OFFSET = 26;
        constexpr   int BLVLINHH_ID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W25 = 0x2000000;
        constexpr   int BLVLINHH_W25_OFFSET = 25;
        constexpr   int BLVLINHH_W25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_IC = 0x1000000;
        constexpr   int BLVLINHH_IC_OFFSET = 24;
        constexpr   int BLVLINHH_IC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W23 = 0x800000;
        constexpr   int BLVLINHH_W23_OFFSET = 23;
        constexpr   int BLVLINHH_W23_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_IB = 0x400000;
        constexpr   int BLVLINHH_IB_OFFSET = 22;
        constexpr   int BLVLINHH_IB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W21 = 0x200000;
        constexpr   int BLVLINHH_W21_OFFSET = 21;
        constexpr   int BLVLINHH_W21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_IA = 0x100000;
        constexpr   int BLVLINHH_IA_OFFSET = 20;
        constexpr   int BLVLINHH_IA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W19 = 0x80000;
        constexpr   int BLVLINHH_W19_OFFSET = 19;
        constexpr   int BLVLINHH_W19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_I9 = 0x40000;
        constexpr   int BLVLINHH_I9_OFFSET = 18;
        constexpr   int BLVLINHH_I9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W17 = 0x20000;
        constexpr   int BLVLINHH_W17_OFFSET = 17;
        constexpr   int BLVLINHH_W17_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_I8 = 0x10000;
        constexpr   int BLVLINHH_I8_OFFSET = 16;
        constexpr   int BLVLINHH_I8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W15 = 0x8000;
        constexpr   int BLVLINHH_W15_OFFSET = 15;
        constexpr   int BLVLINHH_W15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_I7 = 0x4000;
        constexpr   int BLVLINHH_I7_OFFSET = 14;
        constexpr   int BLVLINHH_I7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W13 = 0x2000;
        constexpr   int BLVLINHH_W13_OFFSET = 13;
        constexpr   int BLVLINHH_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_I6 = 0x1000;
        constexpr   int BLVLINHH_I6_OFFSET = 12;
        constexpr   int BLVLINHH_I6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W11 = 0x800;
        constexpr   int BLVLINHH_W11_OFFSET = 11;
        constexpr   int BLVLINHH_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_I5 = 0x400;
        constexpr   int BLVLINHH_I5_OFFSET = 10;
        constexpr   int BLVLINHH_I5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W9 = 0x200;
        constexpr   int BLVLINHH_W9_OFFSET = 9;
        constexpr   int BLVLINHH_W9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_I4 = 0x100;
        constexpr   int BLVLINHH_I4_OFFSET = 8;
        constexpr   int BLVLINHH_I4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W7 = 0x80;
        constexpr   int BLVLINHH_W7_OFFSET = 7;
        constexpr   int BLVLINHH_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_I3 = 0x40;
        constexpr   int BLVLINHH_I3_OFFSET = 6;
        constexpr   int BLVLINHH_I3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W5 = 0x20;
        constexpr   int BLVLINHH_W5_OFFSET = 5;
        constexpr   int BLVLINHH_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_I2 = 0x10;
        constexpr   int BLVLINHH_I2_OFFSET = 4;
        constexpr   int BLVLINHH_I2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W3 = 0x8;
        constexpr   int BLVLINHH_W3_OFFSET = 3;
        constexpr   int BLVLINHH_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_I1 = 0x4;
        constexpr   int BLVLINHH_I1_OFFSET = 2;
        constexpr   int BLVLINHH_I1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_W1 = 0x2;
        constexpr   int BLVLINHH_W1_OFFSET = 1;
        constexpr   int BLVLINHH_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BLVLINHH_I0 = 0x1;
        constexpr   int BLVLINHH_I0_OFFSET = 0;
        constexpr   int BLVLINHH_I0_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDRHREF
        constexpr  XDB::REG_ADDR_TYPE BDRHREF = 0xe0648010;
        constexpr   XDB::REG_MASK_TYPE BDRHREF_DRHREF = 0xffff;
        constexpr   int BDRHREF_DRHREF_OFFSET = 0;
        constexpr   int BDRHREF_DRHREF_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDRSREF
        constexpr  XDB::REG_ADDR_TYPE BDRSREF = 0xe0650010;
        constexpr   XDB::REG_MASK_TYPE BDRSREF_DRSREF = 0xffff;
        constexpr   int BDRSREF_DRSREF_OFFSET = 0;
        constexpr   int BDRSREF_DRSREF_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDCRHREF
        constexpr  XDB::REG_ADDR_TYPE BDCRHREF = 0xe0658010;
        constexpr   XDB::REG_MASK_TYPE BDCRHREF_DCRHREF = 0xffff;
        constexpr   int BDCRHREF_DCRHREF_OFFSET = 0;
        constexpr   int BDCRHREF_DCRHREF_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDCRHREFU
        constexpr  XDB::REG_ADDR_TYPE BDCRHREFU = 0xe0660010;
        constexpr   XDB::REG_MASK_TYPE BDCRHREFU_DCRHREFUP = 0xffff;
        constexpr   int BDCRHREFU_DCRHREFUP_OFFSET = 0;
        constexpr   int BDCRHREFU_DCRHREFUP_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDCRHREFD
        constexpr  XDB::REG_ADDR_TYPE BDCRHREFD = 0xe0668010;
        constexpr   XDB::REG_MASK_TYPE BDCRHREFD_DCRHREFDN = 0xffff;
        constexpr   int BDCRHREFD_DCRHREFDN_OFFSET = 0;
        constexpr   int BDCRHREFD_DCRHREFDN_RESET = 0x0;
        // Definitions for HSIO_HSIO::BVCTRMREF
        constexpr  XDB::REG_ADDR_TYPE BVCTRMREF = 0xe0670010;
        constexpr   XDB::REG_MASK_TYPE BVCTRMREF_VCTERMREF = 0xffff;
        constexpr   int BVCTRMREF_VCTERMREF_OFFSET = 0;
        constexpr   int BVCTRMREF_VCTERMREF_RESET = 0x0;
        // Definitions for HSIO_HSIO::BVSFTP
        constexpr  XDB::REG_ADDR_TYPE BVSFTP = 0xe0678010;
        constexpr   XDB::REG_MASK_TYPE BVSFTP_VSHIFTP = 0xffff;
        constexpr   int BVSFTP_VSHIFTP_OFFSET = 0;
        constexpr   int BVSFTP_VSHIFTP_RESET = 0x0;
        // Definitions for HSIO_HSIO::BVSFTN
        constexpr  XDB::REG_ADDR_TYPE BVSFTN = 0xe0680010;
        constexpr   XDB::REG_MASK_TYPE BVSFTN_VSHIFTN = 0xffff;
        constexpr   int BVSFTN_VSHIFTN_OFFSET = 0;
        constexpr   int BVSFTN_VSHIFTN_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDRHCAL
        constexpr  XDB::REG_ADDR_TYPE BDRHCAL = 0xe0688010;
        constexpr   XDB::REG_MASK_TYPE BDRHCAL_DRHCAL = 0xffff;
        constexpr   int BDRHCAL_DRHCAL_OFFSET = 0;
        constexpr   int BDRHCAL_DRHCAL_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDRSCAL
        constexpr  XDB::REG_ADDR_TYPE BDRSCAL = 0xe0690010;
        constexpr   XDB::REG_MASK_TYPE BDRSCAL_DRSCAL = 0xffff;
        constexpr   int BDRSCAL_DRSCAL_OFFSET = 0;
        constexpr   int BDRSCAL_DRSCAL_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDCRHCAL
        constexpr  XDB::REG_ADDR_TYPE BDCRHCAL = 0xe0698010;
        constexpr   XDB::REG_MASK_TYPE BDCRHCAL_DCRHCAL = 0xffff;
        constexpr   int BDCRHCAL_DCRHCAL_OFFSET = 0;
        constexpr   int BDCRHCAL_DCRHCAL_RESET = 0x0;
        // Definitions for HSIO_HSIO::BVSFTPCAL
        constexpr  XDB::REG_ADDR_TYPE BVSFTPCAL = 0xe06a0010;
        constexpr   XDB::REG_MASK_TYPE BVSFTPCAL_VSHIFTPCAL = 0xffff;
        constexpr   int BVSFTPCAL_VSHIFTPCAL_OFFSET = 0;
        constexpr   int BVSFTPCAL_VSHIFTPCAL_RESET = 0x0;
        // Definitions for HSIO_HSIO::BVSFTNCAL
        constexpr  XDB::REG_ADDR_TYPE BVSFTNCAL = 0xe06a8010;
        constexpr   XDB::REG_MASK_TYPE BVSFTNCAL_VSHIFTNCAL = 0xffff;
        constexpr   int BVSFTNCAL_VSHIFTNCAL_OFFSET = 0;
        constexpr   int BVSFTNCAL_VSHIFTNCAL_RESET = 0x0;
        // Definitions for HSIO_HSIO::BVCTRMCAL
        constexpr  XDB::REG_ADDR_TYPE BVCTRMCAL = 0xe06b0010;
        constexpr   XDB::REG_MASK_TYPE BVCTRMCAL_VCTERMCAL = 0xffff;
        constexpr   int BVCTRMCAL_VCTERMCAL_OFFSET = 0;
        constexpr   int BVCTRMCAL_VCTERMCAL_RESET = 0x0;
        // Definitions for HSIO_HSIO::BCALMD
        constexpr  XDB::REG_ADDR_TYPE BCALMD = 0xe0070080;
        constexpr   XDB::REG_MASK_TYPE BCALMD_MD = 0x1;
        constexpr   int BCALMD_MD_OFFSET = 0;
        constexpr   int BCALMD_MD_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPESWINGIX
        constexpr  XDB::REG_ADDR_TYPE BPESWINGIX = 0xe0078080;
        constexpr   XDB::REG_MASK_TYPE BPESWINGIX_PES_IND = 0x1f;
        constexpr   int BPESWINGIX_PES_IND_OFFSET = 0;
        constexpr   int BPESWINGIX_PES_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::BPECALSEL
        constexpr  XDB::REG_ADDR_TYPE BPECALSEL = 0xe0080080;
        constexpr   XDB::REG_MASK_TYPE BPECALSEL_W5 = 0x20;
        constexpr   int BPECALSEL_W5_OFFSET = 5;
        constexpr   int BPECALSEL_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BPECALSEL_PCS = 0x1f;
        constexpr   int BPECALSEL_PCS_OFFSET = 0;
        constexpr   int BPECALSEL_PCS_RESET = 0x0;
        // Definitions for HSIO_HSIO::BRCIDEEPRM
        constexpr  XDB::REG_ADDR_TYPE BRCIDEEPRM = 0xe00a0080;
        constexpr   XDB::REG_MASK_TYPE BRCIDEEPRM_RD = 0x80;
        constexpr   int BRCIDEEPRM_RD_OFFSET = 7;
        constexpr   int BRCIDEEPRM_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRCIDEEPRM_W2 = 0x4;
        constexpr   int BRCIDEEPRM_W2_OFFSET = 2;
        constexpr   int BRCIDEEPRM_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRCIDEEPRM_CK = 0x2;
        constexpr   int BRCIDEEPRM_CK_OFFSET = 1;
        constexpr   int BRCIDEEPRM_CK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRCIDEEPRM_WD = 0x1;
        constexpr   int BRCIDEEPRM_WD_OFFSET = 0;
        constexpr   int BRCIDEEPRM_WD_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDDSCSR
        constexpr  XDB::REG_ADDR_TYPE BDDSCSR = 0xe00a8080;
        constexpr   XDB::REG_MASK_TYPE BDDSCSR_W2 = 0x4;
        constexpr   int BDDSCSR_W2_OFFSET = 2;
        constexpr   int BDDSCSR_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BDDSCSR_RE = 0x2;
        constexpr   int BDDSCSR_RE_OFFSET = 1;
        constexpr   int BDDSCSR_RE_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDDSINST
        constexpr  XDB::REG_ADDR_TYPE BDDSINST = 0xe00b0080;
        constexpr   XDB::REG_MASK_TYPE BDDSINST_W11 = 0x800;
        constexpr   int BDDSINST_W11_OFFSET = 11;
        constexpr   int BDDSINST_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BDDSINST_SL = 0x200;
        constexpr   int BDDSINST_SL_OFFSET = 9;
        constexpr   int BDDSINST_SL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BDDSINST_W8 = 0x100;
        constexpr   int BDDSINST_W8_OFFSET = 8;
        constexpr   int BDDSINST_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BDDSINST_RW = 0x80;
        constexpr   int BDDSINST_RW_OFFSET = 7;
        constexpr   int BDDSINST_RW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BDDSINST_DDSINST = 0x7f;
        constexpr   int BDDSINST_DDSINST_OFFSET = 0;
        constexpr   int BDDSINST_DDSINST_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDDSDAT0
        constexpr  XDB::REG_ADDR_TYPE BDDSDAT0 = 0xe00b8080;
        constexpr   XDB::REG_MASK_TYPE BDDSDAT0_DDSDATA0 = 0xffffffff;
        constexpr   int BDDSDAT0_DDSDATA0_OFFSET = 0;
        constexpr   int BDDSDAT0_DDSDATA0_RESET = 0x0;
        // Definitions for HSIO_HSIO::BDDSDAT1
        constexpr  XDB::REG_ADDR_TYPE BDDSDAT1 = 0xe00c0080;
        constexpr   XDB::REG_MASK_TYPE BDDSDAT1_DDSDATA1 = 0xffffffff;
        constexpr   int BDDSDAT1_DDSDATA1_OFFSET = 0;
        constexpr   int BDDSDAT1_DDSDATA1_RESET = 0x0;
        // Definitions for HSIO_HSIO::BSWMODE
        constexpr  XDB::REG_ADDR_TYPE BSWMODE = 0xe00d8080;
        constexpr   XDB::REG_MASK_TYPE BSWMODE_W1 = 0x2;
        constexpr   int BSWMODE_W1_OFFSET = 1;
        constexpr   int BSWMODE_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BSWMODE_PG = 0x1;
        constexpr   int BSWMODE_PG_OFFSET = 0;
        constexpr   int BSWMODE_PG_RESET = 0x0;
        // Definitions for HSIO_HSIO::SFPGAREV
        constexpr  XDB::REG_ADDR_TYPE SFPGAREV = 0xe0a50040;
        constexpr   XDB::REG_MASK_TYPE SFPGAREV_MINOR = 0xff00;
        constexpr   int SFPGAREV_MINOR_OFFSET = 8;
        constexpr   int SFPGAREV_MINOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SFPGAREV_MAJOR = 0xff;
        constexpr   int SFPGAREV_MAJOR_OFFSET = 0;
        constexpr   int SFPGAREV_MAJOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDIAG
        constexpr  XDB::REG_ADDR_TYPE SDIAG = 0xe0a58040;
        constexpr   XDB::REG_MASK_TYPE SDIAG_DIAG = 0xffffffff;
        constexpr   int SDIAG_DIAG_OFFSET = 0;
        constexpr   int SDIAG_DIAG_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRESET
        constexpr  XDB::REG_ADDR_TYPE SRESET = 0xe0a60040;
        constexpr   XDB::REG_MASK_TYPE SRESET_SR = 0x10;
        constexpr   int SRESET_SR_OFFSET = 4;
        constexpr   int SRESET_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRESET_EM = 0x8;
        constexpr   int SRESET_EM_OFFSET = 3;
        constexpr   int SRESET_EM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRESET_RP = 0x2;
        constexpr   int SRESET_RP_OFFSET = 1;
        constexpr   int SRESET_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRESET_TP = 0x1;
        constexpr   int SRESET_TP_OFFSET = 0;
        constexpr   int SRESET_TP_RESET = 0x0;
        // Definitions for HSIO_HSIO::STRIGCTRL
        constexpr  XDB::REG_ADDR_TYPE STRIGCTRL = 0xe0a68040;
        constexpr   XDB::REG_MASK_TYPE STRIGCTRL_OP = 0x100;
        constexpr   int STRIGCTRL_OP_OFFSET = 8;
        constexpr   int STRIGCTRL_OP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STRIGCTRL_W7 = 0x80;
        constexpr   int STRIGCTRL_W7_OFFSET = 7;
        constexpr   int STRIGCTRL_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STRIGCTRL_OC = 0x40;
        constexpr   int STRIGCTRL_OC_OFFSET = 6;
        constexpr   int STRIGCTRL_OC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STRIGCTRL_W5 = 0x20;
        constexpr   int STRIGCTRL_W5_OFFSET = 5;
        constexpr   int STRIGCTRL_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STRIGCTRL_RI = 0x18;
        constexpr   int STRIGCTRL_RI_OFFSET = 3;
        constexpr   int STRIGCTRL_RI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STRIGCTRL_W2 = 0x4;
        constexpr   int STRIGCTRL_W2_OFFSET = 2;
        constexpr   int STRIGCTRL_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STRIGCTRL_TI = 0x3;
        constexpr   int STRIGCTRL_TI_OFFSET = 0;
        constexpr   int STRIGCTRL_TI_RESET = 0x0;
        // Definitions for HSIO_HSIO::SLNCHCTL
        constexpr  XDB::REG_ADDR_TYPE SLNCHCTL = 0xe0a70040;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_W29 = 0x20000000;
        constexpr   int SLNCHCTL_W29_OFFSET = 29;
        constexpr   int SLNCHCTL_W29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_TW = 0x10000000;
        constexpr   int SLNCHCTL_TW_OFFSET = 28;
        constexpr   int SLNCHCTL_TW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_W27 = 0x8000000;
        constexpr   int SLNCHCTL_W27_OFFSET = 27;
        constexpr   int SLNCHCTL_W27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_R3 = 0x4000000;
        constexpr   int SLNCHCTL_R3_OFFSET = 26;
        constexpr   int SLNCHCTL_R3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_W25 = 0x2000000;
        constexpr   int SLNCHCTL_W25_OFFSET = 25;
        constexpr   int SLNCHCTL_W25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_R2 = 0x1000000;
        constexpr   int SLNCHCTL_R2_OFFSET = 24;
        constexpr   int SLNCHCTL_R2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_W23 = 0x800000;
        constexpr   int SLNCHCTL_W23_OFFSET = 23;
        constexpr   int SLNCHCTL_W23_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_R1 = 0x400000;
        constexpr   int SLNCHCTL_R1_OFFSET = 22;
        constexpr   int SLNCHCTL_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_W21 = 0x200000;
        constexpr   int SLNCHCTL_W21_OFFSET = 21;
        constexpr   int SLNCHCTL_W21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_R0 = 0x100000;
        constexpr   int SLNCHCTL_R0_OFFSET = 20;
        constexpr   int SLNCHCTL_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_HA = 0x40000;
        constexpr   int SLNCHCTL_HA_OFFSET = 18;
        constexpr   int SLNCHCTL_HA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_RK = 0x20000;
        constexpr   int SLNCHCTL_RK_OFFSET = 17;
        constexpr   int SLNCHCTL_RK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_RC = 0x10000;
        constexpr   int SLNCHCTL_RC_OFFSET = 16;
        constexpr   int SLNCHCTL_RC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_W13 = 0x2000;
        constexpr   int SLNCHCTL_W13_OFFSET = 13;
        constexpr   int SLNCHCTL_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_TW_1 = 0x1000;
        constexpr   int SLNCHCTL_TW_1_OFFSET = 12;
        constexpr   int SLNCHCTL_TW_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_W11 = 0x800;
        constexpr   int SLNCHCTL_W11_OFFSET = 11;
        constexpr   int SLNCHCTL_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_T3 = 0x400;
        constexpr   int SLNCHCTL_T3_OFFSET = 10;
        constexpr   int SLNCHCTL_T3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_W9 = 0x200;
        constexpr   int SLNCHCTL_W9_OFFSET = 9;
        constexpr   int SLNCHCTL_W9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_T2 = 0x100;
        constexpr   int SLNCHCTL_T2_OFFSET = 8;
        constexpr   int SLNCHCTL_T2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_W7 = 0x80;
        constexpr   int SLNCHCTL_W7_OFFSET = 7;
        constexpr   int SLNCHCTL_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_T1 = 0x40;
        constexpr   int SLNCHCTL_T1_OFFSET = 6;
        constexpr   int SLNCHCTL_T1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_W5 = 0x20;
        constexpr   int SLNCHCTL_W5_OFFSET = 5;
        constexpr   int SLNCHCTL_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_T0 = 0x10;
        constexpr   int SLNCHCTL_T0_OFFSET = 4;
        constexpr   int SLNCHCTL_T0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_HA_1 = 0x4;
        constexpr   int SLNCHCTL_HA_1_OFFSET = 2;
        constexpr   int SLNCHCTL_HA_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_TK = 0x2;
        constexpr   int SLNCHCTL_TK_OFFSET = 1;
        constexpr   int SLNCHCTL_TK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLNCHCTL_TC = 0x1;
        constexpr   int SLNCHCTL_TC_OFFSET = 0;
        constexpr   int SLNCHCTL_TC_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXLNCHST
        constexpr  XDB::REG_ADDR_TYPE STXLNCHST = 0xe0a78040;
        constexpr   XDB::REG_MASK_TYPE STXLNCHST_TX_SO = 0x3ff0;
        constexpr   int STXLNCHST_TX_SO_OFFSET = 4;
        constexpr   int STXLNCHST_TX_SO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXLNCHST_SMST = 0xe;
        constexpr   int STXLNCHST_SMST_OFFSET = 1;
        constexpr   int STXLNCHST_SMST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXLNCHST_RL = 0x1;
        constexpr   int STXLNCHST_RL_OFFSET = 0;
        constexpr   int STXLNCHST_RL_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXLNCHST
        constexpr  XDB::REG_ADDR_TYPE SRXLNCHST = 0xe0710010;
        constexpr   XDB::REG_MASK_TYPE SRXLNCHST_LV = 0x4000;
        constexpr   int SRXLNCHST_LV_OFFSET = 14;
        constexpr   int SRXLNCHST_LV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXLNCHST_RX_SO = 0x3ff0;
        constexpr   int SRXLNCHST_RX_SO_OFFSET = 4;
        constexpr   int SRXLNCHST_RX_SO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXLNCHST_SMST = 0xe;
        constexpr   int SRXLNCHST_SMST_OFFSET = 1;
        constexpr   int SRXLNCHST_SMST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXLNCHST_RL = 0x1;
        constexpr   int SRXLNCHST_RL_OFFSET = 0;
        constexpr   int SRXLNCHST_RL_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDONEST
        constexpr  XDB::REG_ADDR_TYPE SDONEST = 0xe0a80040;
        constexpr   XDB::REG_MASK_TYPE SDONEST_R3 = 0x200;
        constexpr   int SDONEST_R3_OFFSET = 9;
        constexpr   int SDONEST_R3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDONEST_R2 = 0x100;
        constexpr   int SDONEST_R2_OFFSET = 8;
        constexpr   int SDONEST_R2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDONEST_R1 = 0x80;
        constexpr   int SDONEST_R1_OFFSET = 7;
        constexpr   int SDONEST_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDONEST_R0 = 0x40;
        constexpr   int SDONEST_R0_OFFSET = 6;
        constexpr   int SDONEST_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDONEST_T3 = 0x20;
        constexpr   int SDONEST_T3_OFFSET = 5;
        constexpr   int SDONEST_T3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDONEST_T2 = 0x10;
        constexpr   int SDONEST_T2_OFFSET = 4;
        constexpr   int SDONEST_T2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDONEST_T1 = 0x8;
        constexpr   int SDONEST_T1_OFFSET = 3;
        constexpr   int SDONEST_T1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDONEST_T0 = 0x4;
        constexpr   int SDONEST_T0_OFFSET = 2;
        constexpr   int SDONEST_T0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDONEST_RD = 0x2;
        constexpr   int SDONEST_RD_OFFSET = 1;
        constexpr   int SDONEST_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDONEST_TD = 0x1;
        constexpr   int SDONEST_TD_OFFSET = 0;
        constexpr   int SDONEST_TD_RESET = 0x0;
        // Definitions for HSIO_HSIO::SCPUCSR
        constexpr  XDB::REG_ADDR_TYPE SCPUCSR = 0xe0a88040;
        constexpr   XDB::REG_MASK_TYPE SCPUCSR_RR = 0x100;
        constexpr   int SCPUCSR_RR_OFFSET = 8;
        constexpr   int SCPUCSR_RR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCPUCSR_OB = 0x80;
        constexpr   int SCPUCSR_OB_OFFSET = 7;
        constexpr   int SCPUCSR_OB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCPUCSR_LB = 0x40;
        constexpr   int SCPUCSR_LB_OFFSET = 6;
        constexpr   int SCPUCSR_LB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCPUCSR_W5 = 0x20;
        constexpr   int SCPUCSR_W5_OFFSET = 5;
        constexpr   int SCPUCSR_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCPUCSR_ME = 0x10;
        constexpr   int SCPUCSR_ME_OFFSET = 4;
        constexpr   int SCPUCSR_ME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCPUCSR_W3 = 0x8;
        constexpr   int SCPUCSR_W3_OFFSET = 3;
        constexpr   int SCPUCSR_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCPUCSR_HS = 0x4;
        constexpr   int SCPUCSR_HS_OFFSET = 2;
        constexpr   int SCPUCSR_HS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCPUCSR_W1 = 0x2;
        constexpr   int SCPUCSR_W1_OFFSET = 1;
        constexpr   int SCPUCSR_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCPUCSR_RB = 0x1;
        constexpr   int SCPUCSR_RB_OFFSET = 0;
        constexpr   int SCPUCSR_RB_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXBSTCTL
        constexpr  XDB::REG_ADDR_TYPE STXBSTCTL = 0xe0718010;
        constexpr   XDB::REG_MASK_TYPE STXBSTCTL_W14 = 0x4000;
        constexpr   int STXBSTCTL_W14_OFFSET = 14;
        constexpr   int STXBSTCTL_W14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXBSTCTL_BS = 0x2000;
        constexpr   int STXBSTCTL_BS_OFFSET = 13;
        constexpr   int STXBSTCTL_BS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXBSTCTL_W12 = 0x1000;
        constexpr   int STXBSTCTL_W12_OFFSET = 12;
        constexpr   int STXBSTCTL_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXBSTCTL_BG = 0x800;
        constexpr   int STXBSTCTL_BG_OFFSET = 11;
        constexpr   int STXBSTCTL_BG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXBSTCTL_W10 = 0x400;
        constexpr   int STXBSTCTL_W10_OFFSET = 10;
        constexpr   int STXBSTCTL_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXBSTCTL_BST_SD = 0x3ff;
        constexpr   int STXBSTCTL_BST_SD_OFFSET = 0;
        constexpr   int STXBSTCTL_BST_SD_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXBSTCTL
        constexpr  XDB::REG_ADDR_TYPE SRXBSTCTL = 0xe0720010;
        constexpr   XDB::REG_MASK_TYPE SRXBSTCTL_EC = 0x4000;
        constexpr   int SRXBSTCTL_EC_OFFSET = 14;
        constexpr   int SRXBSTCTL_EC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXBSTCTL_ER = 0x2000;
        constexpr   int SRXBSTCTL_ER_OFFSET = 13;
        constexpr   int SRXBSTCTL_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXBSTCTL_W12 = 0x1000;
        constexpr   int SRXBSTCTL_W12_OFFSET = 12;
        constexpr   int SRXBSTCTL_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXBSTCTL_BC = 0x800;
        constexpr   int SRXBSTCTL_BC_OFFSET = 11;
        constexpr   int SRXBSTCTL_BC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXBSTCTL_W10 = 0x400;
        constexpr   int SRXBSTCTL_W10_OFFSET = 10;
        constexpr   int SRXBSTCTL_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXBSTCTL_RXBSTSD = 0x3ff;
        constexpr   int SRXBSTCTL_RXBSTSD_OFFSET = 0;
        constexpr   int SRXBSTCTL_RXBSTSD_RESET = 0x0;
        // Definitions for HSIO_HSIO::SLVDSIDLY
        constexpr  XDB::REG_ADDR_TYPE SLVDSIDLY = 0xe0a90040;
        constexpr   XDB::REG_MASK_TYPE SLVDSIDLY_BU = 0x4000;
        constexpr   int SLVDSIDLY_BU_OFFSET = 14;
        constexpr   int SLVDSIDLY_BU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLVDSIDLY_W13 = 0x2000;
        constexpr   int SLVDSIDLY_W13_OFFSET = 13;
        constexpr   int SLVDSIDLY_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLVDSIDLY_IDLY_DATA = 0x1f80;
        constexpr   int SLVDSIDLY_IDLY_DATA_OFFSET = 7;
        constexpr   int SLVDSIDLY_IDLY_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLVDSIDLY_W6 = 0x40;
        constexpr   int SLVDSIDLY_W6_OFFSET = 6;
        constexpr   int SLVDSIDLY_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLVDSIDLY_IDLY_ADDR = 0x3f;
        constexpr   int SLVDSIDLY_IDLY_ADDR_OFFSET = 0;
        constexpr   int SLVDSIDLY_IDLY_ADDR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSCCNTCSR
        constexpr  XDB::REG_ADDR_TYPE SSCCNTCSR = 0xe0a98040;
        constexpr   XDB::REG_MASK_TYPE SSCCNTCSR_SCRB = 0x3fff8000;
        constexpr   int SSCCNTCSR_SCRB_OFFSET = 15;
        constexpr   int SSCCNTCSR_SCRB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSCCNTCSR_W14 = 0x4000;
        constexpr   int SSCCNTCSR_W14_OFFSET = 14;
        constexpr   int SSCCNTCSR_W14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSCCNTCSR_SC_WNDW = 0x3ffe;
        constexpr   int SSCCNTCSR_SC_WNDW_OFFSET = 1;
        constexpr   int SSCCNTCSR_SC_WNDW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSCCNTCSR_SR = 0x1;
        constexpr   int SSCCNTCSR_SR_OFFSET = 0;
        constexpr   int SSCCNTCSR_SR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SCLOCKCSR
        constexpr  XDB::REG_ADDR_TYPE SCLOCKCSR = 0xe0aa0040;
        constexpr   XDB::REG_MASK_TYPE SCLOCKCSR_LL = 0x400;
        constexpr   int SCLOCKCSR_LL_OFFSET = 10;
        constexpr   int SCLOCKCSR_LL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCLOCKCSR_LE = 0x200;
        constexpr   int SCLOCKCSR_LE_OFFSET = 9;
        constexpr   int SCLOCKCSR_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCLOCKCSR_LR = 0x100;
        constexpr   int SCLOCKCSR_LR_OFFSET = 8;
        constexpr   int SCLOCKCSR_LR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCLOCKCSR_CD = 0x80;
        constexpr   int SCLOCKCSR_CD_OFFSET = 7;
        constexpr   int SCLOCKCSR_CD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCLOCKCSR_W6 = 0x40;
        constexpr   int SCLOCKCSR_W6_OFFSET = 6;
        constexpr   int SCLOCKCSR_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCLOCKCSR_SCD_RST = 0x20;
        constexpr   int SCLOCKCSR_SCD_RST_OFFSET = 5;
        constexpr   int SCLOCKCSR_SCD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCLOCKCSR_SD = 0x10;
        constexpr   int SCLOCKCSR_SD_OFFSET = 4;
        constexpr   int SCLOCKCSR_SD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCLOCKCSR_W3 = 0x8;
        constexpr   int SCLOCKCSR_W3_OFFSET = 3;
        constexpr   int SCLOCKCSR_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCLOCKCSR_RR = 0x4;
        constexpr   int SCLOCKCSR_RR_OFFSET = 2;
        constexpr   int SCLOCKCSR_RR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCLOCKCSR_W1 = 0x2;
        constexpr   int SCLOCKCSR_W1_OFFSET = 1;
        constexpr   int SCLOCKCSR_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCLOCKCSR_SR = 0x1;
        constexpr   int SCLOCKCSR_SR_OFFSET = 0;
        constexpr   int SCLOCKCSR_SR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDCMST
        constexpr  XDB::REG_ADDR_TYPE SDCMST = 0xe0aa8040;
        constexpr   XDB::REG_MASK_TYPE SDCMST_W14 = 0x4000;
        constexpr   int SDCMST_W14_OFFSET = 14;
        constexpr   int SDCMST_W14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_E3 = 0x2000;
        constexpr   int SDCMST_E3_OFFSET = 13;
        constexpr   int SDCMST_E3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_CL = 0x1000;
        constexpr   int SDCMST_CL_OFFSET = 12;
        constexpr   int SDCMST_CL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_W11 = 0x800;
        constexpr   int SDCMST_W11_OFFSET = 11;
        constexpr   int SDCMST_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_E1 = 0x400;
        constexpr   int SDCMST_E1_OFFSET = 10;
        constexpr   int SDCMST_E1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_L1 = 0x200;
        constexpr   int SDCMST_L1_OFFSET = 9;
        constexpr   int SDCMST_L1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_W8 = 0x100;
        constexpr   int SDCMST_W8_OFFSET = 8;
        constexpr   int SDCMST_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_E9 = 0x80;
        constexpr   int SDCMST_E9_OFFSET = 7;
        constexpr   int SDCMST_E9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_L9 = 0x40;
        constexpr   int SDCMST_L9_OFFSET = 6;
        constexpr   int SDCMST_L9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_W5 = 0x20;
        constexpr   int SDCMST_W5_OFFSET = 5;
        constexpr   int SDCMST_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_SE = 0x10;
        constexpr   int SDCMST_SE_OFFSET = 4;
        constexpr   int SDCMST_SE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_SL = 0x8;
        constexpr   int SDCMST_SL_OFFSET = 3;
        constexpr   int SDCMST_SL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_W2 = 0x4;
        constexpr   int SDCMST_W2_OFFSET = 2;
        constexpr   int SDCMST_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_TE = 0x2;
        constexpr   int SDCMST_TE_OFFSET = 1;
        constexpr   int SDCMST_TE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMST_TL = 0x1;
        constexpr   int SDCMST_TL_OFFSET = 0;
        constexpr   int SDCMST_TL_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDCMCSR
        constexpr  XDB::REG_ADDR_TYPE SDCMCSR = 0xe0ab0040;
        constexpr   XDB::REG_MASK_TYPE SDCMCSR_RO = 0x800000;
        constexpr   int SDCMCSR_RO_OFFSET = 23;
        constexpr   int SDCMCSR_RO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMCSR_RV = 0x400000;
        constexpr   int SDCMCSR_RV_OFFSET = 22;
        constexpr   int SDCMCSR_RV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMCSR_W21 = 0x200000;
        constexpr   int SDCMCSR_W21_OFFSET = 21;
        constexpr   int SDCMCSR_W21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMCSR_PR = 0x1ff000;
        constexpr   int SDCMCSR_PR_OFFSET = 12;
        constexpr   int SDCMCSR_PR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMCSR_TO = 0x800;
        constexpr   int SDCMCSR_TO_OFFSET = 11;
        constexpr   int SDCMCSR_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMCSR_TV = 0x400;
        constexpr   int SDCMCSR_TV_OFFSET = 10;
        constexpr   int SDCMCSR_TV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMCSR_W9 = 0x200;
        constexpr   int SDCMCSR_W9_OFFSET = 9;
        constexpr   int SDCMCSR_W9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDCMCSR_TR = 0x1ff;
        constexpr   int SDCMCSR_TR_OFFSET = 0;
        constexpr   int SDCMCSR_TR_RESET = 0x0;
        // Definitions for HSIO_HSIO::STX40MPER
        constexpr  XDB::REG_ADDR_TYPE STX40MPER = 0xe0ab8040;
        constexpr   XDB::REG_MASK_TYPE STX40MPER_TX40_PER = 0x1ffffff;
        constexpr   int STX40MPER_TX40_PER_OFFSET = 0;
        constexpr   int STX40MPER_TX40_PER_RESET = 0x0;
        // Definitions for HSIO_HSIO::STX40PPH
        constexpr  XDB::REG_ADDR_TYPE STX40PPH = 0xe0ac0040;
        constexpr   XDB::REG_MASK_TYPE STX40PPH_PRM_PH = 0x1ffffff;
        constexpr   int STX40PPH_PRM_PH_OFFSET = 0;
        constexpr   int STX40PPH_PRM_PH_RESET = 0x0;
        // Definitions for HSIO_HSIO::STX40LAT
        constexpr  XDB::REG_ADDR_TYPE STX40LAT = 0xe0ac8040;
        constexpr   XDB::REG_MASK_TYPE STX40LAT_TX40_LAT = 0x1ffffff;
        constexpr   int STX40LAT_TX40_LAT_OFFSET = 0;
        constexpr   int STX40LAT_TX40_LAT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRX40LAT
        constexpr  XDB::REG_ADDR_TYPE SRX40LAT = 0xe0ad0040;
        constexpr   XDB::REG_MASK_TYPE SRX40LAT_RX40_LAT = 0x1ffffff;
        constexpr   int SRX40LAT_RX40_LAT_OFFSET = 0;
        constexpr   int SRX40LAT_RX40_LAT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SLAPPHASE
        constexpr  XDB::REG_ADDR_TYPE SLAPPHASE = 0xe0ad8040;
        constexpr   XDB::REG_MASK_TYPE SLAPPHASE_LAP_PH = 0x1ffffff;
        constexpr   int SLAPPHASE_LAP_PH_OFFSET = 0;
        constexpr   int SLAPPHASE_LAP_PH_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSUBRT
        constexpr  XDB::REG_ADDR_TYPE SSUBRT = 0xe0ae0040;
        constexpr   XDB::REG_MASK_TYPE SSUBRT_SUBRAT = 0x7;
        constexpr   int SSUBRT_SUBRAT_OFFSET = 0;
        constexpr   int SSUBRT_SUBRAT_RESET = 0x0;
        // Definitions for HSIO_HSIO::STREPDECRT
        constexpr  XDB::REG_ADDR_TYPE STREPDECRT = 0xe0ae8040;
        constexpr   XDB::REG_MASK_TYPE STREPDECRT_TXREPDEC = 0xff;
        constexpr   int STREPDECRT_TXREPDEC_OFFSET = 0;
        constexpr   int STREPDECRT_TXREPDEC_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRREPDECRT
        constexpr  XDB::REG_ADDR_TYPE SRREPDECRT = 0xe0af0040;
        constexpr   XDB::REG_MASK_TYPE SRREPDECRT_RXREPDEC = 0xff;
        constexpr   int SRREPDECRT_RXREPDEC_OFFSET = 0;
        constexpr   int SRREPDECRT_RXREPDEC_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXSOSTADR
        constexpr  XDB::REG_ADDR_TYPE STXSOSTADR = 0xe0ce8040;
        constexpr   XDB::REG_MASK_TYPE STXSOSTADR_SO_TX_STADDR = 0x3ff;
        constexpr   int STXSOSTADR_SO_TX_STADDR_OFFSET = 0;
        constexpr   int STXSOSTADR_SO_TX_STADDR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXSOSTADR
        constexpr  XDB::REG_ADDR_TYPE SRXSOSTADR = 0xe0cf0040;
        constexpr   XDB::REG_MASK_TYPE SRXSOSTADR_SO_RX_STADDR = 0x3ff;
        constexpr   int SRXSOSTADR_SO_RX_STADDR_OFFSET = 0;
        constexpr   int SRXSOSTADR_SO_RX_STADDR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSDRTXSA
        constexpr  XDB::REG_ADDR_TYPE SSDRTXSA = 0xe0cf8040;
        constexpr   XDB::REG_MASK_TYPE SSDRTXSA_SDR_TSA = 0x3ffffff;
        constexpr   int SSDRTXSA_SDR_TSA_OFFSET = 0;
        constexpr   int SSDRTXSA_SDR_TSA_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSDRCMPSA
        constexpr  XDB::REG_ADDR_TYPE SSDRCMPSA = 0xe0d00040;
        constexpr   XDB::REG_MASK_TYPE SSDRCMPSA_SDR_CSA = 0x3ffffff;
        constexpr   int SSDRCMPSA_SDR_CSA_OFFSET = 0;
        constexpr   int SSDRCMPSA_SDR_CSA_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXSOIX
        constexpr  XDB::REG_ADDR_TYPE STXSOIX = 0xe0d08040;
        constexpr   XDB::REG_MASK_TYPE STXSOIX_TX_SO_IND = 0x3ff;
        constexpr   int STXSOIX_TX_SO_IND_OFFSET = 0;
        constexpr   int STXSOIX_TX_SO_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXSODA
        constexpr  XDB::REG_ADDR_TYPE STXSODA = 0xe0d10040;
        constexpr   XDB::REG_MASK_TYPE STXSODA_W29 = 0x20000000;
        constexpr   int STXSODA_W29_OFFSET = 29;
        constexpr   int STXSODA_W29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSODA_TX_SRCNT = 0x1fffe000;
        constexpr   int STXSODA_TX_SRCNT_OFFSET = 13;
        constexpr   int STXSODA_TX_SRCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSODA_W12 = 0x1000;
        constexpr   int STXSODA_W12_OFFSET = 12;
        constexpr   int STXSODA_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSODA_LS = 0x800;
        constexpr   int STXSODA_LS_OFFSET = 11;
        constexpr   int STXSODA_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSODA_W10 = 0x400;
        constexpr   int STXSODA_W10_OFFSET = 10;
        constexpr   int STXSODA_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSODA_TX_SDA = 0x3ff;
        constexpr   int STXSODA_TX_SDA_OFFSET = 0;
        constexpr   int STXSODA_TX_SDA_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXSOIX
        constexpr  XDB::REG_ADDR_TYPE SRXSOIX = 0xe0728010;
        constexpr   XDB::REG_MASK_TYPE SRXSOIX_RX_SO_IND = 0x3ff;
        constexpr   int SRXSOIX_RX_SO_IND_OFFSET = 0;
        constexpr   int SRXSOIX_RX_SO_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXSODA
        constexpr  XDB::REG_ADDR_TYPE SRXSODA = 0xe0730010;
        constexpr   XDB::REG_MASK_TYPE SRXSODA_W29 = 0x20000000;
        constexpr   int SRXSODA_W29_OFFSET = 29;
        constexpr   int SRXSODA_W29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSODA_RX_SRCNT = 0x1fffe000;
        constexpr   int SRXSODA_RX_SRCNT_OFFSET = 13;
        constexpr   int SRXSODA_RX_SRCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSODA_W12 = 0x1000;
        constexpr   int SRXSODA_W12_OFFSET = 12;
        constexpr   int SRXSODA_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSODA_LS = 0x800;
        constexpr   int SRXSODA_LS_OFFSET = 11;
        constexpr   int SRXSODA_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSODA_W10 = 0x400;
        constexpr   int SRXSODA_W10_OFFSET = 10;
        constexpr   int SRXSODA_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSODA_RX_SDA = 0x3ff;
        constexpr   int SRXSODA_RX_SDA_OFFSET = 0;
        constexpr   int SRXSODA_RX_SDA_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXSLIX
        constexpr  XDB::REG_ADDR_TYPE STXSLIX = 0xe0d18040;
        constexpr   XDB::REG_MASK_TYPE STXSLIX_TX_SL_IND = 0x3ff;
        constexpr   int STXSLIX_TX_SL_IND_OFFSET = 0;
        constexpr   int STXSLIX_TX_SL_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXSLDA
        constexpr  XDB::REG_ADDR_TYPE STXSLDA = 0xe0d20040;
        constexpr   XDB::REG_MASK_TYPE STXSLDA_TX_SL = 0xffffffff;
        constexpr   int STXSLDA_TX_SL_OFFSET = 0;
        constexpr   int STXSLDA_TX_SL_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXSLIX
        constexpr  XDB::REG_ADDR_TYPE SRXSLIX = 0xe0738010;
        constexpr   XDB::REG_MASK_TYPE SRXSLIX_RX_SL_IND = 0x3ff;
        constexpr   int SRXSLIX_RX_SL_IND_OFFSET = 0;
        constexpr   int SRXSLIX_RX_SL_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXSLDA
        constexpr  XDB::REG_ADDR_TYPE SRXSLDA = 0xe0740010;
        constexpr   XDB::REG_MASK_TYPE SRXSLDA_RX_SL = 0xffffffff;
        constexpr   int SRXSLDA_RX_SL_OFFSET = 0;
        constexpr   int SRXSLDA_RX_SL_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXSPIX
        constexpr  XDB::REG_ADDR_TYPE STXSPIX = 0xe0748010;
        constexpr   XDB::REG_MASK_TYPE STXSPIX_TX_SP_IND = 0x3ff;
        constexpr   int STXSPIX_TX_SP_IND_OFFSET = 0;
        constexpr   int STXSPIX_TX_SP_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXSPDA
        constexpr  XDB::REG_ADDR_TYPE STXSPDA = 0xe0750010;
        constexpr   XDB::REG_MASK_TYPE STXSPDA_TX_SP = 0xffffffff;
        constexpr   int STXSPDA_TX_SP_OFFSET = 0;
        constexpr   int STXSPDA_TX_SP_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXSPIX
        constexpr  XDB::REG_ADDR_TYPE SRXSPIX = 0xe0758010;
        constexpr   XDB::REG_MASK_TYPE SRXSPIX_RX_SP_IND = 0x3ff;
        constexpr   int SRXSPIX_RX_SP_IND_OFFSET = 0;
        constexpr   int SRXSPIX_RX_SP_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXSPDA
        constexpr  XDB::REG_ADDR_TYPE SRXSPDA = 0xe0760010;
        constexpr   XDB::REG_MASK_TYPE SRXSPDA_RX_SP = 0xffffffff;
        constexpr   int SRXSPDA_RX_SP_OFFSET = 0;
        constexpr   int SRXSPDA_RX_SP_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXSAIX
        constexpr  XDB::REG_ADDR_TYPE STXSAIX = 0xe0d28040;
        constexpr   XDB::REG_MASK_TYPE STXSAIX_TX_SA_IND = 0x3ff;
        constexpr   int STXSAIX_TX_SA_IND_OFFSET = 0;
        constexpr   int STXSAIX_TX_SA_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXSADA
        constexpr  XDB::REG_ADDR_TYPE STXSADA = 0xe0d30040;
        constexpr   XDB::REG_MASK_TYPE STXSADA_W12 = 0x1000;
        constexpr   int STXSADA_W12_OFFSET = 12;
        constexpr   int STXSADA_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSADA_PL = 0x800;
        constexpr   int STXSADA_PL_OFFSET = 11;
        constexpr   int STXSADA_PL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSADA_W10 = 0x400;
        constexpr   int STXSADA_W10_OFFSET = 10;
        constexpr   int STXSADA_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSADA_RE = 0x200;
        constexpr   int STXSADA_RE_OFFSET = 9;
        constexpr   int STXSADA_RE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSADA_W8 = 0x100;
        constexpr   int STXSADA_W8_OFFSET = 8;
        constexpr   int STXSADA_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSADA_JE = 0x80;
        constexpr   int STXSADA_JE_OFFSET = 7;
        constexpr   int STXSADA_JE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSADA_W6 = 0x40;
        constexpr   int STXSADA_W6_OFFSET = 6;
        constexpr   int STXSADA_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSADA_DSS = 0x3c;
        constexpr   int STXSADA_DSS_OFFSET = 2;
        constexpr   int STXSADA_DSS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSADA_W1 = 0x2;
        constexpr   int STXSADA_W1_OFFSET = 1;
        constexpr   int STXSADA_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXSADA_OO = 0x1;
        constexpr   int STXSADA_OO_OFFSET = 0;
        constexpr   int STXSADA_OO_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXDSRCIX
        constexpr  XDB::REG_ADDR_TYPE STXDSRCIX = 0xe0768010;
        constexpr   XDB::REG_MASK_TYPE STXDSRCIX_TXDSIND = 0xf;
        constexpr   int STXDSRCIX_TXDSIND_OFFSET = 0;
        constexpr   int STXDSRCIX_TXDSIND_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXDSRCDA
        constexpr  XDB::REG_ADDR_TYPE STXDSRCDA = 0xe0770010;
        constexpr   XDB::REG_MASK_TYPE STXDSRCDA_TXDSDA = 0xf;
        constexpr   int STXDSRCDA_TXDSDA_OFFSET = 0;
        constexpr   int STXDSRCDA_TXDSDA_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXSAIX
        constexpr  XDB::REG_ADDR_TYPE SRXSAIX = 0xe0778010;
        constexpr   XDB::REG_MASK_TYPE SRXSAIX_RX_SA_IND = 0x3ff;
        constexpr   int SRXSAIX_RX_SA_IND_OFFSET = 0;
        constexpr   int SRXSAIX_RX_SA_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXSADA
        constexpr  XDB::REG_ADDR_TYPE SRXSADA = 0xe0780010;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_W25 = 0x2000000;
        constexpr   int SRXSADA_W25_OFFSET = 25;
        constexpr   int SRXSADA_W25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_TR = 0x1000000;
        constexpr   int SRXSADA_TR_OFFSET = 24;
        constexpr   int SRXSADA_TR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_W23 = 0x800000;
        constexpr   int SRXSADA_W23_OFFSET = 23;
        constexpr   int SRXSADA_W23_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_TR_1 = 0x700000;
        constexpr   int SRXSADA_TR_1_OFFSET = 20;
        constexpr   int SRXSADA_TR_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_W19 = 0x80000;
        constexpr   int SRXSADA_W19_OFFSET = 19;
        constexpr   int SRXSADA_W19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_DE = 0x40000;
        constexpr   int SRXSADA_DE_OFFSET = 18;
        constexpr   int SRXSADA_DE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_W17 = 0x20000;
        constexpr   int SRXSADA_W17_OFFSET = 17;
        constexpr   int SRXSADA_W17_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_DL = 0x10000;
        constexpr   int SRXSADA_DL_OFFSET = 16;
        constexpr   int SRXSADA_DL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_W15 = 0x8000;
        constexpr   int SRXSADA_W15_OFFSET = 15;
        constexpr   int SRXSADA_W15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_OO = 0x4000;
        constexpr   int SRXSADA_OO_OFFSET = 14;
        constexpr   int SRXSADA_OO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_W13 = 0x2000;
        constexpr   int SRXSADA_W13_OFFSET = 13;
        constexpr   int SRXSADA_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_MKS = 0x1800;
        constexpr   int SRXSADA_MKS_OFFSET = 11;
        constexpr   int SRXSADA_MKS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_W10 = 0x400;
        constexpr   int SRXSADA_W10_OFFSET = 10;
        constexpr   int SRXSADA_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_SS = 0x200;
        constexpr   int SRXSADA_SS_OFFSET = 9;
        constexpr   int SRXSADA_SS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_W8 = 0x100;
        constexpr   int SRXSADA_W8_OFFSET = 8;
        constexpr   int SRXSADA_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_MS = 0x80;
        constexpr   int SRXSADA_MS_OFFSET = 7;
        constexpr   int SRXSADA_MS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_W6 = 0x40;
        constexpr   int SRXSADA_W6_OFFSET = 6;
        constexpr   int SRXSADA_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_DS = 0x3c;
        constexpr   int SRXSADA_DS_OFFSET = 2;
        constexpr   int SRXSADA_DS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_W1 = 0x2;
        constexpr   int SRXSADA_W1_OFFSET = 1;
        constexpr   int SRXSADA_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXSADA_CA = 0x1;
        constexpr   int SRXSADA_CA_OFFSET = 0;
        constexpr   int SRXSADA_CA_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXBRIX
        constexpr  XDB::REG_ADDR_TYPE STXBRIX = 0xe0788010;
        constexpr   XDB::REG_MASK_TYPE STXBRIX_TX_BR_IND = 0x1fff;
        constexpr   int STXBRIX_TX_BR_IND_OFFSET = 0;
        constexpr   int STXBRIX_TX_BR_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXBRD
        constexpr  XDB::REG_ADDR_TYPE STXBRD = 0xe0790010;
        constexpr   XDB::REG_MASK_TYPE STXBRD_TX_BRAMS1 = 0x3ff0000;
        constexpr   int STXBRD_TX_BRAMS1_OFFSET = 16;
        constexpr   int STXBRD_TX_BRAMS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXBRD_TX_BRAMS0 = 0x3ff;
        constexpr   int STXBRD_TX_BRAMS0_OFFSET = 0;
        constexpr   int STXBRD_TX_BRAMS0_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXIDSYM
        constexpr  XDB::REG_ADDR_TYPE STXIDSYM = 0xe0798010;
        constexpr   XDB::REG_MASK_TYPE STXIDSYM_TX_ID_SYM = 0x3ff;
        constexpr   int STXIDSYM_TX_ID_SYM_OFFSET = 0;
        constexpr   int STXIDSYM_TX_ID_SYM_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXIDSYM
        constexpr  XDB::REG_ADDR_TYPE SRXIDSYM = 0xe07a0010;
        constexpr   XDB::REG_MASK_TYPE SRXIDSYM_RX_ID_SYM = 0x3ff;
        constexpr   int SRXIDSYM_RX_ID_SYM_OFFSET = 0;
        constexpr   int SRXIDSYM_RX_ID_SYM_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXBRIX
        constexpr  XDB::REG_ADDR_TYPE SRXBRIX = 0xe07a8010;
        constexpr   XDB::REG_MASK_TYPE SRXBRIX_RX_BR_IND = 0x1fff;
        constexpr   int SRXBRIX_RX_BR_IND_OFFSET = 0;
        constexpr   int SRXBRIX_RX_BR_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXBRD
        constexpr  XDB::REG_ADDR_TYPE SRXBRD = 0xe07b0010;
        constexpr   XDB::REG_MASK_TYPE SRXBRD_M1 = 0x4000000;
        constexpr   int SRXBRD_M1_OFFSET = 26;
        constexpr   int SRXBRD_M1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXBRD_S1 = 0x3ff0000;
        constexpr   int SRXBRD_S1_OFFSET = 16;
        constexpr   int SRXBRD_S1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXBRD_M0 = 0x400;
        constexpr   int SRXBRD_M0_OFFSET = 10;
        constexpr   int SRXBRD_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXBRD_S0 = 0x3ff;
        constexpr   int SRXBRD_S0_OFFSET = 0;
        constexpr   int SRXBRD_S0_RESET = 0x0;
        // Definitions for HSIO_HSIO::SPLOGCTL
        constexpr  XDB::REG_ADDR_TYPE SPLOGCTL = 0xe07b8010;
        constexpr   XDB::REG_MASK_TYPE SPLOGCTL_W31 = 0x80000000;
        constexpr   int SPLOGCTL_W31_OFFSET = 31;
        constexpr   int SPLOGCTL_W31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPLOGCTL_PLSCT = 0x7ffffff8;
        constexpr   int SPLOGCTL_PLSCT_OFFSET = 3;
        constexpr   int SPLOGCTL_PLSCT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPLOGCTL_W2 = 0x4;
        constexpr   int SPLOGCTL_W2_OFFSET = 2;
        constexpr   int SPLOGCTL_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPLOGCTL_PLSM = 0x3;
        constexpr   int SPLOGCTL_PLSM_OFFSET = 0;
        constexpr   int SPLOGCTL_PLSM_RESET = 0x0;
        // Definitions for HSIO_HSIO::SPLOGIX
        constexpr  XDB::REG_ADDR_TYPE SPLOGIX = 0xe07c0010;
        constexpr   XDB::REG_MASK_TYPE SPLOGIX_PW = 0x40;
        constexpr   int SPLOGIX_PW_OFFSET = 6;
        constexpr   int SPLOGIX_PW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPLOGIX_PL_IND = 0x3f;
        constexpr   int SPLOGIX_PL_IND_OFFSET = 0;
        constexpr   int SPLOGIX_PL_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SPLOGDA0
        constexpr  XDB::REG_ADDR_TYPE SPLOGDA0 = 0xe07c8010;
        constexpr   XDB::REG_MASK_TYPE SPLOGDA0_TX_DATALO = 0xffffffff;
        constexpr   int SPLOGDA0_TX_DATALO_OFFSET = 0;
        constexpr   int SPLOGDA0_TX_DATALO_RESET = 0x0;
        // Definitions for HSIO_HSIO::SPLOGDA1
        constexpr  XDB::REG_ADDR_TYPE SPLOGDA1 = 0xe07d0010;
        constexpr   XDB::REG_MASK_TYPE SPLOGDA1_PL_SSC23_0 = 0xffffff00;
        constexpr   int SPLOGDA1_PL_SSC23_0_OFFSET = 8;
        constexpr   int SPLOGDA1_PL_SSC23_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPLOGDA1_TX_DATA_HI = 0xff;
        constexpr   int SPLOGDA1_TX_DATA_HI_OFFSET = 0;
        constexpr   int SPLOGDA1_TX_DATA_HI_RESET = 0x0;
        // Definitions for HSIO_HSIO::SPLOGDA2
        constexpr  XDB::REG_ADDR_TYPE SPLOGDA2 = 0xe07d8010;
        constexpr   XDB::REG_MASK_TYPE SPLOGDA2_PL_RC = 0xffff0000;
        constexpr   int SPLOGDA2_PL_RC_OFFSET = 16;
        constexpr   int SPLOGDA2_PL_RC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPLOGDA2_PL_SO_AD = 0xffc0;
        constexpr   int SPLOGDA2_PL_SO_AD_OFFSET = 6;
        constexpr   int SPLOGDA2_PL_SO_AD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPLOGDA2_PL_SC29_24 = 0x3f;
        constexpr   int SPLOGDA2_PL_SC29_24_OFFSET = 0;
        constexpr   int SPLOGDA2_PL_SC29_24_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXDPCTL
        constexpr  XDB::REG_ADDR_TYPE STXDPCTL = 0xe07e0010;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_W21 = 0x200000;
        constexpr   int STXDPCTL_W21_OFFSET = 21;
        constexpr   int STXDPCTL_W21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_PI = 0x100000;
        constexpr   int STXDPCTL_PI_OFFSET = 20;
        constexpr   int STXDPCTL_PI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_W19 = 0x80000;
        constexpr   int STXDPCTL_W19_OFFSET = 19;
        constexpr   int STXDPCTL_W19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_TX = 0x40000;
        constexpr   int STXDPCTL_TX_OFFSET = 18;
        constexpr   int STXDPCTL_TX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_W17 = 0x20000;
        constexpr   int STXDPCTL_W17_OFFSET = 17;
        constexpr   int STXDPCTL_W17_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_DO = 0x10000;
        constexpr   int STXDPCTL_DO_OFFSET = 16;
        constexpr   int STXDPCTL_DO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_W15 = 0x8000;
        constexpr   int STXDPCTL_W15_OFFSET = 15;
        constexpr   int STXDPCTL_W15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_OE = 0x4000;
        constexpr   int STXDPCTL_OE_OFFSET = 14;
        constexpr   int STXDPCTL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_W13 = 0x2000;
        constexpr   int STXDPCTL_W13_OFFSET = 13;
        constexpr   int STXDPCTL_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_TI = 0x1000;
        constexpr   int STXDPCTL_TI_OFFSET = 12;
        constexpr   int STXDPCTL_TI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_W11 = 0x800;
        constexpr   int STXDPCTL_W11_OFFSET = 11;
        constexpr   int STXDPCTL_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_STS = 0x7e0;
        constexpr   int STXDPCTL_STS_OFFSET = 5;
        constexpr   int STXDPCTL_STS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_W4 = 0x10;
        constexpr   int STXDPCTL_W4_OFFSET = 4;
        constexpr   int STXDPCTL_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_TD = 0x8;
        constexpr   int STXDPCTL_TD_OFFSET = 3;
        constexpr   int STXDPCTL_TD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_W2 = 0x4;
        constexpr   int STXDPCTL_W2_OFFSET = 2;
        constexpr   int STXDPCTL_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STXDPCTL_PSEL = 0x3;
        constexpr   int STXDPCTL_PSEL_OFFSET = 0;
        constexpr   int STXDPCTL_PSEL_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXDPCTL
        constexpr  XDB::REG_ADDR_TYPE SRXDPCTL = 0xe07e8010;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_W19 = 0x80000;
        constexpr   int SRXDPCTL_W19_OFFSET = 19;
        constexpr   int SRXDPCTL_W19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_PI = 0x40000;
        constexpr   int SRXDPCTL_PI_OFFSET = 18;
        constexpr   int SRXDPCTL_PI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_RX = 0x20000;
        constexpr   int SRXDPCTL_RX_OFFSET = 17;
        constexpr   int SRXDPCTL_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_W16 = 0x10000;
        constexpr   int SRXDPCTL_W16_OFFSET = 16;
        constexpr   int SRXDPCTL_W16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_TD = 0x8000;
        constexpr   int SRXDPCTL_TD_OFFSET = 15;
        constexpr   int SRXDPCTL_TD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_W14 = 0x4000;
        constexpr   int SRXDPCTL_W14_OFFSET = 14;
        constexpr   int SRXDPCTL_W14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_TI = 0x2000;
        constexpr   int SRXDPCTL_TI_OFFSET = 13;
        constexpr   int SRXDPCTL_TI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_W12 = 0x1000;
        constexpr   int SRXDPCTL_W12_OFFSET = 12;
        constexpr   int SRXDPCTL_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_STS = 0xfc0;
        constexpr   int SRXDPCTL_STS_OFFSET = 6;
        constexpr   int SRXDPCTL_STS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_W5 = 0x20;
        constexpr   int SRXDPCTL_W5_OFFSET = 5;
        constexpr   int SRXDPCTL_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_CAM = 0x18;
        constexpr   int SRXDPCTL_CAM_OFFSET = 3;
        constexpr   int SRXDPCTL_CAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_W2 = 0x4;
        constexpr   int SRXDPCTL_W2_OFFSET = 2;
        constexpr   int SRXDPCTL_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SRXDPCTL_PSEL = 0x3;
        constexpr   int SRXDPCTL_PSEL_OFFSET = 0;
        constexpr   int SRXDPCTL_PSEL_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDLOGCTL
        constexpr  XDB::REG_ADDR_TYPE SDLOGCTL = 0xe07f0010;
        constexpr   XDB::REG_MASK_TYPE SDLOGCTL_W31 = 0x80000000;
        constexpr   int SDLOGCTL_W31_OFFSET = 31;
        constexpr   int SDLOGCTL_W31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDLOGCTL_DL_FTC = 0x7ffffff0;
        constexpr   int SDLOGCTL_DL_FTC_OFFSET = 4;
        constexpr   int SDLOGCTL_DL_FTC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDLOGCTL_W3 = 0x8;
        constexpr   int SDLOGCTL_W3_OFFSET = 3;
        constexpr   int SDLOGCTL_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDLOGCTL_DL_SM = 0x7;
        constexpr   int SDLOGCTL_DL_SM_OFFSET = 0;
        constexpr   int SDLOGCTL_DL_SM_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDLOGIX
        constexpr  XDB::REG_ADDR_TYPE SDLOGIX = 0xe07f8010;
        constexpr   XDB::REG_MASK_TYPE SDLOGIX_DW = 0x40;
        constexpr   int SDLOGIX_DW_OFFSET = 6;
        constexpr   int SDLOGIX_DW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDLOGIX_DL_IND = 0x3f;
        constexpr   int SDLOGIX_DL_IND_OFFSET = 0;
        constexpr   int SDLOGIX_DL_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDLOGDA0
        constexpr  XDB::REG_ADDR_TYPE SDLOGDA0 = 0xe0800010;
        constexpr   XDB::REG_MASK_TYPE SDLOGDA0_FLS_LO = 0xffffffff;
        constexpr   int SDLOGDA0_FLS_LO_OFFSET = 0;
        constexpr   int SDLOGDA0_FLS_LO_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDLOGDA1
        constexpr  XDB::REG_ADDR_TYPE SDLOGDA1 = 0xe0808010;
        constexpr   XDB::REG_MASK_TYPE SDLOGDA1_ED_LO = 0xffffff00;
        constexpr   int SDLOGDA1_ED_LO_OFFSET = 8;
        constexpr   int SDLOGDA1_ED_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDLOGDA1_FLS_HI = 0xff;
        constexpr   int SDLOGDA1_FLS_HI_OFFSET = 0;
        constexpr   int SDLOGDA1_FLS_HI_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDLOGDA2
        constexpr  XDB::REG_ADDR_TYPE SDLOGDA2 = 0xe0810010;
        constexpr   XDB::REG_MASK_TYPE SDLOGDA2_RPT_CNTR = 0xffff0000;
        constexpr   int SDLOGDA2_RPT_CNTR_OFFSET = 16;
        constexpr   int SDLOGDA2_RPT_CNTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDLOGDA2_EDATA_HI = 0xffff;
        constexpr   int SDLOGDA2_EDATA_HI_OFFSET = 0;
        constexpr   int SDLOGDA2_EDATA_HI_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDLOGDA3
        constexpr  XDB::REG_ADDR_TYPE SDLOGDA3 = 0xe0818010;
        constexpr   XDB::REG_MASK_TYPE SDLOGDA3_EMASK = 0x3c00;
        constexpr   int SDLOGDA3_EMASK_OFFSET = 10;
        constexpr   int SDLOGDA3_EMASK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDLOGDA3_SO_ADDR = 0x3ff;
        constexpr   int SDLOGDA3_SO_ADDR_OFFSET = 0;
        constexpr   int SDLOGDA3_SO_ADDR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDLOGDA4
        constexpr  XDB::REG_ADDR_TYPE SDLOGDA4 = 0xe0820010;
        constexpr   XDB::REG_MASK_TYPE SDLOGDA4_DL_SMC = 0xffffffff;
        constexpr   int SDLOGDA4_DL_SMC_OFFSET = 0;
        constexpr   int SDLOGDA4_DL_SMC_RESET = 0x0;
        // Definitions for HSIO_HSIO::STRANSCNT
        constexpr  XDB::REG_ADDR_TYPE STRANSCNT = 0xe0d38040;
        constexpr   XDB::REG_MASK_TYPE STRANSCNT_TRANS_CNT = 0x3fff;
        constexpr   int STRANSCNT_TRANS_CNT_OFFSET = 0;
        constexpr   int STRANSCNT_TRANS_CNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SERRORST
        constexpr  XDB::REG_ADDR_TYPE SERRORST = 0xe0d68040;
        constexpr   XDB::REG_MASK_TYPE SERRORST_S3 = 0x1000000;
        constexpr   int SERRORST_S3_OFFSET = 24;
        constexpr   int SERRORST_S3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_S2 = 0x800000;
        constexpr   int SERRORST_S2_OFFSET = 23;
        constexpr   int SERRORST_S2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_S1 = 0x400000;
        constexpr   int SERRORST_S1_OFFSET = 22;
        constexpr   int SERRORST_S1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_S0 = 0x200000;
        constexpr   int SERRORST_S0_OFFSET = 21;
        constexpr   int SERRORST_S0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_W20 = 0x100000;
        constexpr   int SERRORST_W20_OFFSET = 20;
        constexpr   int SERRORST_W20_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_CF = 0x80000;
        constexpr   int SERRORST_CF_OFFSET = 19;
        constexpr   int SERRORST_CF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_TE = 0x40000;
        constexpr   int SERRORST_TE_OFFSET = 18;
        constexpr   int SERRORST_TE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_SD = 0x20000;
        constexpr   int SERRORST_SD_OFFSET = 17;
        constexpr   int SERRORST_SD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_CL = 0x10000;
        constexpr   int SERRORST_CL_OFFSET = 16;
        constexpr   int SERRORST_CL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_M3 = 0x8000;
        constexpr   int SERRORST_M3_OFFSET = 15;
        constexpr   int SERRORST_M3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_M2 = 0x4000;
        constexpr   int SERRORST_M2_OFFSET = 14;
        constexpr   int SERRORST_M2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_M1 = 0x2000;
        constexpr   int SERRORST_M1_OFFSET = 13;
        constexpr   int SERRORST_M1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_M0 = 0x1000;
        constexpr   int SERRORST_M0_OFFSET = 12;
        constexpr   int SERRORST_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_O3 = 0x800;
        constexpr   int SERRORST_O3_OFFSET = 11;
        constexpr   int SERRORST_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_O2 = 0x400;
        constexpr   int SERRORST_O2_OFFSET = 10;
        constexpr   int SERRORST_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_O1 = 0x200;
        constexpr   int SERRORST_O1_OFFSET = 9;
        constexpr   int SERRORST_O1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_O0 = 0x100;
        constexpr   int SERRORST_O0_OFFSET = 8;
        constexpr   int SERRORST_O0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_U3 = 0x80;
        constexpr   int SERRORST_U3_OFFSET = 7;
        constexpr   int SERRORST_U3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_U2 = 0x40;
        constexpr   int SERRORST_U2_OFFSET = 6;
        constexpr   int SERRORST_U2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_U1 = 0x20;
        constexpr   int SERRORST_U1_OFFSET = 5;
        constexpr   int SERRORST_U1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_U0 = 0x10;
        constexpr   int SERRORST_U0_OFFSET = 4;
        constexpr   int SERRORST_U0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_F3 = 0x8;
        constexpr   int SERRORST_F3_OFFSET = 3;
        constexpr   int SERRORST_F3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_F2 = 0x4;
        constexpr   int SERRORST_F2_OFFSET = 2;
        constexpr   int SERRORST_F2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_F1 = 0x2;
        constexpr   int SERRORST_F1_OFFSET = 1;
        constexpr   int SERRORST_F1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SERRORST_F0 = 0x1;
        constexpr   int SERRORST_F0_OFFSET = 0;
        constexpr   int SERRORST_F0_RESET = 0x0;
        // Definitions for HSIO_HSIO::SFLCOUNT
        constexpr  XDB::REG_ADDR_TYPE SFLCOUNT = 0xe0828010;
        constexpr   XDB::REG_MASK_TYPE SFLCOUNT_FL_CNT = 0xffffffff;
        constexpr   int SFLCOUNT_FL_CNT_OFFSET = 0;
        constexpr   int SFLCOUNT_FL_CNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SFIRSTFL0
        constexpr  XDB::REG_ADDR_TYPE SFIRSTFL0 = 0xe0830010;
        constexpr   XDB::REG_MASK_TYPE SFIRSTFL0_FF_SSCNT = 0xfffffff0;
        constexpr   int SFIRSTFL0_FF_SSCNT_OFFSET = 4;
        constexpr   int SFIRSTFL0_FF_SSCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SFIRSTFL0_FF_SO = 0xf;
        constexpr   int SFIRSTFL0_FF_SO_OFFSET = 0;
        constexpr   int SFIRSTFL0_FF_SO_RESET = 0x0;
        // Definitions for HSIO_HSIO::SFIRSTFL1
        constexpr  XDB::REG_ADDR_TYPE SFIRSTFL1 = 0xe0838010;
        constexpr   XDB::REG_MASK_TYPE SFIRSTFL1_FF_SRC = 0x3fffc00;
        constexpr   int SFIRSTFL1_FF_SRC_OFFSET = 10;
        constexpr   int SFIRSTFL1_FF_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SFIRSTFL1_FF_SOA = 0x3ff;
        constexpr   int SFIRSTFL1_FF_SOA_OFFSET = 0;
        constexpr   int SFIRSTFL1_FF_SOA_RESET = 0x0;
        // Definitions for HSIO_HSIO::SCMPCHMSK
        constexpr  XDB::REG_ADDR_TYPE SCMPCHMSK = 0xe0d70040;
        constexpr   XDB::REG_MASK_TYPE SCMPCHMSK_W7 = 0x80;
        constexpr   int SCMPCHMSK_W7_OFFSET = 7;
        constexpr   int SCMPCHMSK_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCMPCHMSK_M3 = 0x40;
        constexpr   int SCMPCHMSK_M3_OFFSET = 6;
        constexpr   int SCMPCHMSK_M3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCMPCHMSK_W5 = 0x20;
        constexpr   int SCMPCHMSK_W5_OFFSET = 5;
        constexpr   int SCMPCHMSK_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCMPCHMSK_M2 = 0x10;
        constexpr   int SCMPCHMSK_M2_OFFSET = 4;
        constexpr   int SCMPCHMSK_M2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCMPCHMSK_W3 = 0x8;
        constexpr   int SCMPCHMSK_W3_OFFSET = 3;
        constexpr   int SCMPCHMSK_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCMPCHMSK_M1 = 0x4;
        constexpr   int SCMPCHMSK_M1_OFFSET = 2;
        constexpr   int SCMPCHMSK_M1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCMPCHMSK_W1 = 0x2;
        constexpr   int SCMPCHMSK_W1_OFFSET = 1;
        constexpr   int SCMPCHMSK_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCMPCHMSK_M0 = 0x1;
        constexpr   int SCMPCHMSK_M0_OFFSET = 0;
        constexpr   int SCMPCHMSK_M0_RESET = 0x0;
        // Definitions for HSIO_HSIO::STXPRBSSD
        constexpr  XDB::REG_ADDR_TYPE STXPRBSSD = 0xe0840010;
        constexpr   XDB::REG_MASK_TYPE STXPRBSSD_TX_PS = 0x7fffffff;
        constexpr   int STXPRBSSD_TX_PS_OFFSET = 0;
        constexpr   int STXPRBSSD_TX_PS_RESET = 0x0;
        // Definitions for HSIO_HSIO::SRXPRBSSD
        constexpr  XDB::REG_ADDR_TYPE SRXPRBSSD = 0xe0848010;
        constexpr   XDB::REG_MASK_TYPE SRXPRBSSD_RX_PS = 0x7fffffff;
        constexpr   int SRXPRBSSD_RX_PS_OFFSET = 0;
        constexpr   int SRXPRBSSD_RX_PS_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDRHCR
        constexpr  XDB::REG_ADDR_TYPE SDRHCR = 0xe0850010;
        constexpr   XDB::REG_MASK_TYPE SDRHCR_DRHCOR = 0xffff;
        constexpr   int SDRHCR_DRHCOR_OFFSET = 0;
        constexpr   int SDRHCR_DRHCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDRSCR
        constexpr  XDB::REG_ADDR_TYPE SDRSCR = 0xe0858010;
        constexpr   XDB::REG_MASK_TYPE SDRSCR_DRSCOR = 0xffff;
        constexpr   int SDRSCR_DRSCOR_OFFSET = 0;
        constexpr   int SDRSCR_DRSCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDCRHCR
        constexpr  XDB::REG_ADDR_TYPE SDCRHCR = 0xe0860010;
        constexpr   XDB::REG_MASK_TYPE SDCRHCR_DCRHCOR = 0xffff;
        constexpr   int SDCRHCR_DCRHCOR_OFFSET = 0;
        constexpr   int SDCRHCR_DCRHCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SVCTRMCR
        constexpr  XDB::REG_ADDR_TYPE SVCTRMCR = 0xe0868010;
        constexpr   XDB::REG_MASK_TYPE SVCTRMCR_VCTERMCOR = 0xffff;
        constexpr   int SVCTRMCR_VCTERMCOR_OFFSET = 0;
        constexpr   int SVCTRMCR_VCTERMCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SVSFTPCR
        constexpr  XDB::REG_ADDR_TYPE SVSFTPCR = 0xe0870010;
        constexpr   XDB::REG_MASK_TYPE SVSFTPCR_VSHIFTPCOR = 0xffff;
        constexpr   int SVSFTPCR_VSHIFTPCOR_OFFSET = 0;
        constexpr   int SVSFTPCR_VSHIFTPCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SVSFTNCR
        constexpr  XDB::REG_ADDR_TYPE SVSFTNCR = 0xe0878010;
        constexpr   XDB::REG_MASK_TYPE SVSFTNCR_VSHIFTNCOR = 0xffff;
        constexpr   int SVSFTNCR_VSHIFTNCOR_OFFSET = 0;
        constexpr   int SVSFTNCR_VSHIFTNCOR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SLAPVBGCR
        constexpr  XDB::REG_ADDR_TYPE SLAPVBGCR = 0xe0d78040;
        constexpr   XDB::REG_MASK_TYPE SLAPVBGCR_LVBG = 0xffff;
        constexpr   int SLAPVBGCR_LVBG_OFFSET = 0;
        constexpr   int SLAPVBGCR_LVBG_RESET = 0x0;
        // Definitions for HSIO_HSIO::SREFDACCR
        constexpr  XDB::REG_ADDR_TYPE SREFDACCR = 0xe0d80040;
        constexpr   XDB::REG_MASK_TYPE SREFDACCR_RD = 0xffff;
        constexpr   int SREFDACCR_RD_OFFSET = 0;
        constexpr   int SREFDACCR_RD_RESET = 0x0;
        // Definitions for HSIO_HSIO::SLVLCTRL
        constexpr  XDB::REG_ADDR_TYPE SLVLCTRL = 0xe0d88040;
        constexpr   XDB::REG_MASK_TYPE SLVLCTRL_W3 = 0x8;
        constexpr   int SLVLCTRL_W3_OFFSET = 3;
        constexpr   int SLVLCTRL_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLVLCTRL_LM = 0x4;
        constexpr   int SLVLCTRL_LM_OFFSET = 2;
        constexpr   int SLVLCTRL_LM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLVLCTRL_W1 = 0x2;
        constexpr   int SLVLCTRL_W1_OFFSET = 1;
        constexpr   int SLVLCTRL_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLVLCTRL_LI = 0x1;
        constexpr   int SLVLCTRL_LI_OFFSET = 0;
        constexpr   int SLVLCTRL_LI_RESET = 0x0;
        // Definitions for HSIO_HSIO::SOOBDLY
        constexpr  XDB::REG_ADDR_TYPE SOOBDLY = 0xe0d90040;
        constexpr   XDB::REG_MASK_TYPE SOOBDLY_OOB_DLY = 0xfff;
        constexpr   int SOOBDLY_OOB_DLY_OFFSET = 0;
        constexpr   int SOOBDLY_OOB_DLY_RESET = 0x0;
        // Definitions for HSIO_HSIO::STRACKCTL
        constexpr  XDB::REG_ADDR_TYPE STRACKCTL = 0xe0d98040;
        constexpr   XDB::REG_MASK_TYPE STRACKCTL_W27 = 0x8000000;
        constexpr   int STRACKCTL_W27_OFFSET = 27;
        constexpr   int STRACKCTL_W27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STRACKCTL_SD_TRACKING_SEL = 0x4000000;
        constexpr   int STRACKCTL_SD_TRACKING_SEL_OFFSET = 26;
        constexpr   int STRACKCTL_SD_TRACKING_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STRACKCTL_W25 = 0x2000000;
        constexpr   int STRACKCTL_W25_OFFSET = 25;
        constexpr   int STRACKCTL_W25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STRACKCTL_TRK_WIN = 0x1ffe000;
        constexpr   int STRACKCTL_TRK_WIN_OFFSET = 13;
        constexpr   int STRACKCTL_TRK_WIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STRACKCTL_W12 = 0x1000;
        constexpr   int STRACKCTL_W12_OFFSET = 12;
        constexpr   int STRACKCTL_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STRACKCTL_TRK_DLY = 0xfff;
        constexpr   int STRACKCTL_TRK_DLY_OFFSET = 0;
        constexpr   int STRACKCTL_TRK_DLY_RESET = 0x0;
        // Definitions for HSIO_HSIO::SJITTERCSR
        constexpr  XDB::REG_ADDR_TYPE SJITTERCSR = 0xe0da0040;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_W24 = 0x1000000;
        constexpr   int SJITTERCSR_W24_OFFSET = 24;
        constexpr   int SJITTERCSR_W24_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_DE = 0x800000;
        constexpr   int SJITTERCSR_DE_OFFSET = 23;
        constexpr   int SJITTERCSR_DE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_DU = 0x400000;
        constexpr   int SJITTERCSR_DU_OFFSET = 22;
        constexpr   int SJITTERCSR_DU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_DN = 0x200000;
        constexpr   int SJITTERCSR_DN_OFFSET = 21;
        constexpr   int SJITTERCSR_DN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_JB = 0x100000;
        constexpr   int SJITTERCSR_JB_OFFSET = 20;
        constexpr   int SJITTERCSR_JB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_W19 = 0x80000;
        constexpr   int SJITTERCSR_W19_OFFSET = 19;
        constexpr   int SJITTERCSR_W19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_DP = 0x40000;
        constexpr   int SJITTERCSR_DP_OFFSET = 18;
        constexpr   int SJITTERCSR_DP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_W17 = 0x20000;
        constexpr   int SJITTERCSR_W17_OFFSET = 17;
        constexpr   int SJITTERCSR_W17_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_SS = 0x10000;
        constexpr   int SJITTERCSR_SS_OFFSET = 16;
        constexpr   int SJITTERCSR_SS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_W15 = 0x8000;
        constexpr   int SJITTERCSR_W15_OFFSET = 15;
        constexpr   int SJITTERCSR_W15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_JE = 0x4000;
        constexpr   int SJITTERCSR_JE_OFFSET = 14;
        constexpr   int SJITTERCSR_JE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_W13 = 0x2000;
        constexpr   int SJITTERCSR_W13_OFFSET = 13;
        constexpr   int SJITTERCSR_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SJITTERCSR_DEPTH = 0x1fff;
        constexpr   int SJITTERCSR_DEPTH_OFFSET = 0;
        constexpr   int SJITTERCSR_DEPTH_RESET = 0x0;
        // Definitions for HSIO_HSIO::SJITTERIX
        constexpr  XDB::REG_ADDR_TYPE SJITTERIX = 0xe0da8040;
        constexpr   XDB::REG_MASK_TYPE SJITTERIX_JIT_IND = 0x1ff;
        constexpr   int SJITTERIX_JIT_IND_OFFSET = 0;
        constexpr   int SJITTERIX_JIT_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SJITTERDA
        constexpr  XDB::REG_ADDR_TYPE SJITTERDA = 0xe0db0040;
        constexpr   XDB::REG_MASK_TYPE SJITTERDA_JIT_DATA = 0xffffffff;
        constexpr   int SJITTERDA_JIT_DATA_OFFSET = 0;
        constexpr   int SJITTERDA_JIT_DATA_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSYNCKEY
        constexpr  XDB::REG_ADDR_TYPE SSYNCKEY = 0xe0880010;
        constexpr   XDB::REG_MASK_TYPE SSYNCKEY_W25 = 0x2000000;
        constexpr   int SSYNCKEY_W25_OFFSET = 25;
        constexpr   int SSYNCKEY_W25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCKEY_NE = 0x1000000;
        constexpr   int SSYNCKEY_NE_OFFSET = 24;
        constexpr   int SSYNCKEY_NE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCKEY_W23 = 0x800000;
        constexpr   int SSYNCKEY_W23_OFFSET = 23;
        constexpr   int SSYNCKEY_W23_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCKEY_PE = 0x400000;
        constexpr   int SSYNCKEY_PE_OFFSET = 22;
        constexpr   int SSYNCKEY_PE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCKEY_W21 = 0x200000;
        constexpr   int SSYNCKEY_W21_OFFSET = 21;
        constexpr   int SSYNCKEY_W21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCKEY_SYNCKEYN = 0x1ff800;
        constexpr   int SSYNCKEY_SYNCKEYN_OFFSET = 11;
        constexpr   int SSYNCKEY_SYNCKEYN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCKEY_W10 = 0x400;
        constexpr   int SSYNCKEY_W10_OFFSET = 10;
        constexpr   int SSYNCKEY_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCKEY_SYNCKEY = 0x3ff;
        constexpr   int SSYNCKEY_SYNCKEY_OFFSET = 0;
        constexpr   int SSYNCKEY_SYNCKEY_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSYNCMSK
        constexpr  XDB::REG_ADDR_TYPE SSYNCMSK = 0xe0888010;
        constexpr   XDB::REG_MASK_TYPE SSYNCMSK_W21 = 0x200000;
        constexpr   int SSYNCMSK_W21_OFFSET = 21;
        constexpr   int SSYNCMSK_W21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCMSK_SYNCMSKN = 0x1ff800;
        constexpr   int SSYNCMSK_SYNCMSKN_OFFSET = 11;
        constexpr   int SSYNCMSK_SYNCMSKN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCMSK_W10 = 0x400;
        constexpr   int SSYNCMSK_W10_OFFSET = 10;
        constexpr   int SSYNCMSK_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCMSK_SYNCMSKP = 0x3ff;
        constexpr   int SSYNCMSK_SYNCMSKP_OFFSET = 0;
        constexpr   int SSYNCMSK_SYNCMSKP_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSYNCFND
        constexpr  XDB::REG_ADDR_TYPE SSYNCFND = 0xe0890010;
        constexpr   XDB::REG_MASK_TYPE SSYNCFND_SD_SCNT = 0xffffffe0;
        constexpr   int SSYNCFND_SD_SCNT_OFFSET = 5;
        constexpr   int SSYNCFND_SD_SCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCFND_OFF = 0x1e;
        constexpr   int SSYNCFND_OFF_OFFSET = 1;
        constexpr   int SSYNCFND_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSYNCFND_FND = 0x1;
        constexpr   int SSYNCFND_FND_OFFSET = 0;
        constexpr   int SSYNCFND_FND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSYNCCTL
        constexpr  XDB::REG_ADDR_TYPE SSYNCCTL = 0xe0898010;
        constexpr   XDB::REG_MASK_TYPE SSYNCCTL_PS = 0x1;
        constexpr   int SSYNCCTL_PS_OFFSET = 0;
        constexpr   int SSYNCCTL_PS_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHSCHTO
        constexpr  XDB::REG_ADDR_TYPE SMCHSCHTO = 0xe08a0010;
        constexpr   XDB::REG_MASK_TYPE SMCHSCHTO_MCHSRCH_TO = 0xffffffff;
        constexpr   int SMCHSCHTO_MCHSRCH_TO_OFFSET = 0;
        constexpr   int SMCHSCHTO_MCHSRCH_TO_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHKEY0A
        constexpr  XDB::REG_ADDR_TYPE SMCHKEY0A = 0xe08a8010;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY0A_MCH_KEY1 = 0xffc00;
        constexpr   int SMCHKEY0A_MCH_KEY1_OFFSET = 10;
        constexpr   int SMCHKEY0A_MCH_KEY1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY0A_MCH_KEY0 = 0x3ff;
        constexpr   int SMCHKEY0A_MCH_KEY0_OFFSET = 0;
        constexpr   int SMCHKEY0A_MCH_KEY0_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHKEY0B
        constexpr  XDB::REG_ADDR_TYPE SMCHKEY0B = 0xe08b0010;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY0B_MCH_KEY3 = 0xffc00;
        constexpr   int SMCHKEY0B_MCH_KEY3_OFFSET = 10;
        constexpr   int SMCHKEY0B_MCH_KEY3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY0B_MCH_KEY2 = 0x3ff;
        constexpr   int SMCHKEY0B_MCH_KEY2_OFFSET = 0;
        constexpr   int SMCHKEY0B_MCH_KEY2_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHMSK0A
        constexpr  XDB::REG_ADDR_TYPE SMCHMSK0A = 0xe08b8010;
        constexpr   XDB::REG_MASK_TYPE SMCHMSK0A_MCH_MSK = 0xfffff;
        constexpr   int SMCHMSK0A_MCH_MSK_OFFSET = 0;
        constexpr   int SMCHMSK0A_MCH_MSK_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHMSK0B
        constexpr  XDB::REG_ADDR_TYPE SMCHMSK0B = 0xe08c0010;
        constexpr   XDB::REG_MASK_TYPE SMCHMSK0B_MCH_MASK = 0xfffff;
        constexpr   int SMCHMSK0B_MCH_MASK_OFFSET = 0;
        constexpr   int SMCHMSK0B_MCH_MASK_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHKEY1A
        constexpr  XDB::REG_ADDR_TYPE SMCHKEY1A = 0xe08c8010;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY1A_MCH_KEY1 = 0xffc00;
        constexpr   int SMCHKEY1A_MCH_KEY1_OFFSET = 10;
        constexpr   int SMCHKEY1A_MCH_KEY1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY1A_MCH_KEY0 = 0x3ff;
        constexpr   int SMCHKEY1A_MCH_KEY0_OFFSET = 0;
        constexpr   int SMCHKEY1A_MCH_KEY0_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHKEY1B
        constexpr  XDB::REG_ADDR_TYPE SMCHKEY1B = 0xe08d0010;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY1B_MCH_KEY3 = 0xffc00;
        constexpr   int SMCHKEY1B_MCH_KEY3_OFFSET = 10;
        constexpr   int SMCHKEY1B_MCH_KEY3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY1B_MCH_KEY2 = 0x3ff;
        constexpr   int SMCHKEY1B_MCH_KEY2_OFFSET = 0;
        constexpr   int SMCHKEY1B_MCH_KEY2_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHMSK1A
        constexpr  XDB::REG_ADDR_TYPE SMCHMSK1A = 0xe08d8010;
        constexpr   XDB::REG_MASK_TYPE SMCHMSK1A_MCH_MSK = 0xfffff;
        constexpr   int SMCHMSK1A_MCH_MSK_OFFSET = 0;
        constexpr   int SMCHMSK1A_MCH_MSK_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHMSK1B
        constexpr  XDB::REG_ADDR_TYPE SMCHMSK1B = 0xe08e0010;
        constexpr   XDB::REG_MASK_TYPE SMCHMSK1B_MCH_MSK = 0xfffff;
        constexpr   int SMCHMSK1B_MCH_MSK_OFFSET = 0;
        constexpr   int SMCHMSK1B_MCH_MSK_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHKEY2A
        constexpr  XDB::REG_ADDR_TYPE SMCHKEY2A = 0xe08e8010;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY2A_MCH_KEY1 = 0xffc00;
        constexpr   int SMCHKEY2A_MCH_KEY1_OFFSET = 10;
        constexpr   int SMCHKEY2A_MCH_KEY1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY2A_MCH_KEY0 = 0x3ff;
        constexpr   int SMCHKEY2A_MCH_KEY0_OFFSET = 0;
        constexpr   int SMCHKEY2A_MCH_KEY0_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHKEY2B
        constexpr  XDB::REG_ADDR_TYPE SMCHKEY2B = 0xe08f0010;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY2B_MCH_KEY3 = 0xffc00;
        constexpr   int SMCHKEY2B_MCH_KEY3_OFFSET = 10;
        constexpr   int SMCHKEY2B_MCH_KEY3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY2B_MCH_KEY2 = 0x3ff;
        constexpr   int SMCHKEY2B_MCH_KEY2_OFFSET = 0;
        constexpr   int SMCHKEY2B_MCH_KEY2_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHMSK2A
        constexpr  XDB::REG_ADDR_TYPE SMCHMSK2A = 0xe08f8010;
        constexpr   XDB::REG_MASK_TYPE SMCHMSK2A_MCH_MSK = 0xfffff;
        constexpr   int SMCHMSK2A_MCH_MSK_OFFSET = 0;
        constexpr   int SMCHMSK2A_MCH_MSK_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHMSK2B
        constexpr  XDB::REG_ADDR_TYPE SMCHMSK2B = 0xe0900010;
        constexpr   XDB::REG_MASK_TYPE SMCHMSK2B_MCH_MSK = 0xfffff;
        constexpr   int SMCHMSK2B_MCH_MSK_OFFSET = 0;
        constexpr   int SMCHMSK2B_MCH_MSK_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHKEY3A
        constexpr  XDB::REG_ADDR_TYPE SMCHKEY3A = 0xe0908010;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY3A_MCH_KEY1 = 0xffc00;
        constexpr   int SMCHKEY3A_MCH_KEY1_OFFSET = 10;
        constexpr   int SMCHKEY3A_MCH_KEY1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY3A_MCH_KEY0 = 0x3ff;
        constexpr   int SMCHKEY3A_MCH_KEY0_OFFSET = 0;
        constexpr   int SMCHKEY3A_MCH_KEY0_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHKEY3B
        constexpr  XDB::REG_ADDR_TYPE SMCHKEY3B = 0xe0910010;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY3B_MCH_KEY3 = 0xffc00;
        constexpr   int SMCHKEY3B_MCH_KEY3_OFFSET = 10;
        constexpr   int SMCHKEY3B_MCH_KEY3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHKEY3B_MCH_KEY2 = 0x3ff;
        constexpr   int SMCHKEY3B_MCH_KEY2_OFFSET = 0;
        constexpr   int SMCHKEY3B_MCH_KEY2_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHMSK3A
        constexpr  XDB::REG_ADDR_TYPE SMCHMSK3A = 0xe0918010;
        constexpr   XDB::REG_MASK_TYPE SMCHMSK3A_MCH_MSK = 0xfffff;
        constexpr   int SMCHMSK3A_MCH_MSK_OFFSET = 0;
        constexpr   int SMCHMSK3A_MCH_MSK_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHMSK3B
        constexpr  XDB::REG_ADDR_TYPE SMCHMSK3B = 0xe0920010;
        constexpr   XDB::REG_MASK_TYPE SMCHMSK3B_MCH_MSK = 0xfffff;
        constexpr   int SMCHMSK3B_MCH_MSK_OFFSET = 0;
        constexpr   int SMCHMSK3B_MCH_MSK_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHFNDCTL
        constexpr  XDB::REG_ADDR_TYPE SMCHFNDCTL = 0xe0928010;
        constexpr   XDB::REG_MASK_TYPE SMCHFNDCTL_WO = 0x4000;
        constexpr   int SMCHFNDCTL_WO_OFFSET = 14;
        constexpr   int SMCHFNDCTL_WO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHFNDCTL_MFC = 0x3f00;
        constexpr   int SMCHFNDCTL_MFC_OFFSET = 8;
        constexpr   int SMCHFNDCTL_MFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHFNDCTL_W7 = 0x80;
        constexpr   int SMCHFNDCTL_W7_OFFSET = 7;
        constexpr   int SMCHFNDCTL_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHFNDCTL_MM = 0x40;
        constexpr   int SMCHFNDCTL_MM_OFFSET = 6;
        constexpr   int SMCHFNDCTL_MM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHFNDCTL_W5 = 0x20;
        constexpr   int SMCHFNDCTL_W5_OFFSET = 5;
        constexpr   int SMCHFNDCTL_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHFNDCTL_MFI = 0x1f;
        constexpr   int SMCHFNDCTL_MFI_OFFSET = 0;
        constexpr   int SMCHFNDCTL_MFI_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHFNDD0
        constexpr  XDB::REG_ADDR_TYPE SMCHFNDD0 = 0xe0930010;
        constexpr   XDB::REG_MASK_TYPE SMCHFNDD0_MCH_CNT = 0xffffffff;
        constexpr   int SMCHFNDD0_MCH_CNT_OFFSET = 0;
        constexpr   int SMCHFNDD0_MCH_CNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHFNDD1
        constexpr  XDB::REG_ADDR_TYPE SMCHFNDD1 = 0xe0938010;
        constexpr   XDB::REG_MASK_TYPE SMCHFNDD1_MCH_KEY_FND = 0xfffff800;
        constexpr   int SMCHFNDD1_MCH_KEY_FND_OFFSET = 11;
        constexpr   int SMCHFNDD1_MCH_KEY_FND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHFNDD1_MCH_SOA = 0x7fe;
        constexpr   int SMCHFNDD1_MCH_SOA_OFFSET = 1;
        constexpr   int SMCHFNDD1_MCH_SOA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SMCHFNDD1_MF = 0x1;
        constexpr   int SMCHFNDD1_MF_OFFSET = 0;
        constexpr   int SMCHFNDD1_MF_RESET = 0x0;
        // Definitions for HSIO_HSIO::SMCHFNDD2
        constexpr  XDB::REG_ADDR_TYPE SMCHFNDD2 = 0xe0940010;
        constexpr   XDB::REG_MASK_TYPE SMCHFNDD2_MCH_KEY_FND = 0x7ffff;
        constexpr   int SMCHFNDD2_MCH_KEY_FND_OFFSET = 0;
        constexpr   int SMCHFNDD2_MCH_KEY_FND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SEMCTL
        constexpr  XDB::REG_ADDR_TYPE SEMCTL = 0xe0db8040;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_E3 = 0x40000;
        constexpr   int SEMCTL_E3_OFFSET = 18;
        constexpr   int SEMCTL_E3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_E2 = 0x20000;
        constexpr   int SEMCTL_E2_OFFSET = 17;
        constexpr   int SEMCTL_E2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_E1 = 0x10000;
        constexpr   int SEMCTL_E1_OFFSET = 16;
        constexpr   int SEMCTL_E1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_E0 = 0x8000;
        constexpr   int SEMCTL_E0_OFFSET = 15;
        constexpr   int SEMCTL_E0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_ES = 0x7800;
        constexpr   int SEMCTL_ES_OFFSET = 11;
        constexpr   int SEMCTL_ES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_EA = 0x400;
        constexpr   int SEMCTL_EA_OFFSET = 10;
        constexpr   int SEMCTL_EA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_W9 = 0x200;
        constexpr   int SEMCTL_W9_OFFSET = 9;
        constexpr   int SEMCTL_W9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_RI = 0x180;
        constexpr   int SEMCTL_RI_OFFSET = 7;
        constexpr   int SEMCTL_RI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_W6 = 0x40;
        constexpr   int SEMCTL_W6_OFFSET = 6;
        constexpr   int SEMCTL_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_RE = 0x20;
        constexpr   int SEMCTL_RE_OFFSET = 5;
        constexpr   int SEMCTL_RE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_W4 = 0x10;
        constexpr   int SEMCTL_W4_OFFSET = 4;
        constexpr   int SEMCTL_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_EMM = 0xc;
        constexpr   int SEMCTL_EMM_OFFSET = 2;
        constexpr   int SEMCTL_EMM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_W1 = 0x2;
        constexpr   int SEMCTL_W1_OFFSET = 1;
        constexpr   int SEMCTL_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMCTL_EE = 0x1;
        constexpr   int SEMCTL_EE_OFFSET = 0;
        constexpr   int SEMCTL_EE_RESET = 0x0;
        // Definitions for HSIO_HSIO::SEMFLST
        constexpr  XDB::REG_ADDR_TYPE SEMFLST = 0xe0948010;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_F6 = 0x800;
        constexpr   int SEMFLST_F6_OFFSET = 11;
        constexpr   int SEMFLST_F6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_E6 = 0x400;
        constexpr   int SEMFLST_E6_OFFSET = 10;
        constexpr   int SEMFLST_E6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_D6 = 0x200;
        constexpr   int SEMFLST_D6_OFFSET = 9;
        constexpr   int SEMFLST_D6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_C6 = 0x100;
        constexpr   int SEMFLST_C6_OFFSET = 8;
        constexpr   int SEMFLST_C6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_B6 = 0x80;
        constexpr   int SEMFLST_B6_OFFSET = 7;
        constexpr   int SEMFLST_B6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_A6 = 0x40;
        constexpr   int SEMFLST_A6_OFFSET = 6;
        constexpr   int SEMFLST_A6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_D4 = 0x20;
        constexpr   int SEMFLST_D4_OFFSET = 5;
        constexpr   int SEMFLST_D4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_C4 = 0x10;
        constexpr   int SEMFLST_C4_OFFSET = 4;
        constexpr   int SEMFLST_C4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_B4 = 0x8;
        constexpr   int SEMFLST_B4_OFFSET = 3;
        constexpr   int SEMFLST_B4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_A4 = 0x4;
        constexpr   int SEMFLST_A4_OFFSET = 2;
        constexpr   int SEMFLST_A4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_B2 = 0x2;
        constexpr   int SEMFLST_B2_OFFSET = 1;
        constexpr   int SEMFLST_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMFLST_A2 = 0x1;
        constexpr   int SEMFLST_A2_OFFSET = 0;
        constexpr   int SEMFLST_A2_RESET = 0x0;
        // Definitions for HSIO_HSIO::SEMFLCIX
        constexpr  XDB::REG_ADDR_TYPE SEMFLCIX = 0xe0950010;
        constexpr   XDB::REG_MASK_TYPE SEMFLCIX_EMFCIND = 0xf;
        constexpr   int SEMFLCIX_EMFCIND_OFFSET = 0;
        constexpr   int SEMFLCIX_EMFCIND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SEMFLCDA
        constexpr  XDB::REG_ADDR_TYPE SEMFLCDA = 0xe0958010;
        constexpr   XDB::REG_MASK_TYPE SEMFLCDA_EMF_CNT = 0xffffffff;
        constexpr   int SEMFLCDA_EMF_CNT_OFFSET = 0;
        constexpr   int SEMFLCDA_EMF_CNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDCRHCRUP
        constexpr  XDB::REG_ADDR_TYPE SDCRHCRUP = 0xe0960010;
        constexpr   XDB::REG_MASK_TYPE SDCRHCRUP_DCRHCOR_UP = 0xffff;
        constexpr   int SDCRHCRUP_DCRHCOR_UP_OFFSET = 0;
        constexpr   int SDCRHCRUP_DCRHCOR_UP_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDCRHCRDN
        constexpr  XDB::REG_ADDR_TYPE SDCRHCRDN = 0xe0968010;
        constexpr   XDB::REG_MASK_TYPE SDCRHCRDN_DCRHCOR_DN = 0xffff;
        constexpr   int SDCRHCRDN_DCRHCOR_DN_OFFSET = 0;
        constexpr   int SDCRHCRDN_DCRHCOR_DN_RESET = 0x0;
        // Definitions for HSIO_HSIO::SEMSTB0
        constexpr  XDB::REG_ADDR_TYPE SEMSTB0 = 0xe0970010;
        constexpr   XDB::REG_MASK_TYPE SEMSTB0_W21 = 0x200000;
        constexpr   int SEMSTB0_W21_OFFSET = 21;
        constexpr   int SEMSTB0_W21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMSTB0_EM_T1 = 0x1ff800;
        constexpr   int SEMSTB0_EM_T1_OFFSET = 11;
        constexpr   int SEMSTB0_EM_T1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMSTB0_W10 = 0x400;
        constexpr   int SEMSTB0_W10_OFFSET = 10;
        constexpr   int SEMSTB0_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMSTB0_EM_T0 = 0x3ff;
        constexpr   int SEMSTB0_EM_T0_OFFSET = 0;
        constexpr   int SEMSTB0_EM_T0_RESET = 0x0;
        // Definitions for HSIO_HSIO::SEMSTB1
        constexpr  XDB::REG_ADDR_TYPE SEMSTB1 = 0xe0978010;
        constexpr   XDB::REG_MASK_TYPE SEMSTB1_W21 = 0x200000;
        constexpr   int SEMSTB1_W21_OFFSET = 21;
        constexpr   int SEMSTB1_W21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMSTB1_EM_T3 = 0x1ff800;
        constexpr   int SEMSTB1_EM_T3_OFFSET = 11;
        constexpr   int SEMSTB1_EM_T3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMSTB1_W10 = 0x400;
        constexpr   int SEMSTB1_W10_OFFSET = 10;
        constexpr   int SEMSTB1_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEMSTB1_EM_T2 = 0x3ff;
        constexpr   int SEMSTB1_EM_T2_OFFSET = 0;
        constexpr   int SEMSTB1_EM_T2_RESET = 0x0;
        // Definitions for HSIO_HSIO::SEMLOGIX
        constexpr  XDB::REG_ADDR_TYPE SEMLOGIX = 0xe0d40040;
        constexpr   XDB::REG_MASK_TYPE SEMLOGIX_EM_IND = 0x3ff;
        constexpr   int SEMLOGIX_EM_IND_OFFSET = 0;
        constexpr   int SEMLOGIX_EM_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SEMLOGDA
        constexpr  XDB::REG_ADDR_TYPE SEMLOGDA = 0xe0d48040;
        constexpr   XDB::REG_MASK_TYPE SEMLOGDA_EM_DAT = 0xffff;
        constexpr   int SEMLOGDA_EM_DAT_OFFSET = 0;
        constexpr   int SEMLOGDA_EM_DAT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSDRCSR
        constexpr  XDB::REG_ADDR_TYPE SSDRCSR = 0xe0dc0040;
        constexpr   XDB::REG_MASK_TYPE SSDRCSR_PR = 0x10;
        constexpr   int SSDRCSR_PR_OFFSET = 4;
        constexpr   int SSDRCSR_PR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRCSR_W3 = 0x8;
        constexpr   int SSDRCSR_W3_OFFSET = 3;
        constexpr   int SSDRCSR_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRCSR_SC = 0x6;
        constexpr   int SSDRCSR_SC_OFFSET = 1;
        constexpr   int SSDRCSR_SC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRCSR_SB = 0x1;
        constexpr   int SSDRCSR_SB_OFFSET = 0;
        constexpr   int SSDRCSR_SB_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSDRIX
        constexpr  XDB::REG_ADDR_TYPE SSDRIX = 0xe0dc8040;
        constexpr   XDB::REG_MASK_TYPE SSDRIX_SDR_IND = 0x3ffffff;
        constexpr   int SSDRIX_SDR_IND_OFFSET = 0;
        constexpr   int SSDRIX_SDR_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSDRDA
        constexpr  XDB::REG_ADDR_TYPE SSDRDA = 0xe0980010;
        constexpr   XDB::REG_MASK_TYPE SSDRDA_M1 = 0x4000000;
        constexpr   int SSDRDA_M1_OFFSET = 26;
        constexpr   int SSDRDA_M1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRDA_D1 = 0x3ff0000;
        constexpr   int SSDRDA_D1_OFFSET = 16;
        constexpr   int SSDRDA_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRDA_M0 = 0x400;
        constexpr   int SSDRDA_M0_OFFSET = 10;
        constexpr   int SSDRDA_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRDA_D0 = 0x3ff;
        constexpr   int SSDRDA_D0_OFFSET = 0;
        constexpr   int SSDRDA_D0_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSDRBRST
        constexpr  XDB::REG_ADDR_TYPE SSDRBRST = 0xe0dd0040;
        constexpr   XDB::REG_MASK_TYPE SSDRBRST_SDR_BRST = 0xffff;
        constexpr   int SSDRBRST_SDR_BRST_OFFSET = 0;
        constexpr   int SSDRBRST_SDR_BRST_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSDRBCSR
        constexpr  XDB::REG_ADDR_TYPE SSDRBCSR = 0xe0dd8040;
        constexpr   XDB::REG_MASK_TYPE SSDRBCSR_W8 = 0x100;
        constexpr   int SSDRBCSR_W8_OFFSET = 8;
        constexpr   int SSDRBCSR_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRBCSR_BDSEL = 0xc0;
        constexpr   int SSDRBCSR_BDSEL_OFFSET = 6;
        constexpr   int SSDRBCSR_BDSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRBCSR_BE = 0x20;
        constexpr   int SSDRBCSR_BE_OFFSET = 5;
        constexpr   int SSDRBCSR_BE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRBCSR_BB = 0x10;
        constexpr   int SSDRBCSR_BB_OFFSET = 4;
        constexpr   int SSDRBCSR_BB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRBCSR_BS = 0x8;
        constexpr   int SSDRBCSR_BS_OFFSET = 3;
        constexpr   int SSDRBCSR_BS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRBCSR_W2 = 0x4;
        constexpr   int SSDRBCSR_W2_OFFSET = 2;
        constexpr   int SSDRBCSR_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRBCSR_BSEL = 0x3;
        constexpr   int SSDRBCSR_BSEL_OFFSET = 0;
        constexpr   int SSDRBCSR_BSEL_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSBCNT
        constexpr  XDB::REG_ADDR_TYPE SSBCNT = 0xe0de0040;
        constexpr   XDB::REG_MASK_TYPE SSBCNT_BIST_CNT = 0x3ffffff;
        constexpr   int SSBCNT_BIST_CNT_OFFSET = 0;
        constexpr   int SSBCNT_BIST_CNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSDRBEA
        constexpr  XDB::REG_ADDR_TYPE SSDRBEA = 0xe0de8040;
        constexpr   XDB::REG_MASK_TYPE SSDRBEA_BIST_ADDR = 0x3ffffff;
        constexpr   int SSDRBEA_BIST_ADDR_OFFSET = 0;
        constexpr   int SSDRBEA_BIST_ADDR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSDRBED
        constexpr  XDB::REG_ADDR_TYPE SSDRBED = 0xe0df0040;
        constexpr   XDB::REG_MASK_TYPE SSDRBED_BIST_ADDR = 0xffffffff;
        constexpr   int SSDRBED_BIST_ADDR_OFFSET = 0;
        constexpr   int SSDRBED_BIST_ADDR_RESET = 0x0;
        // Definitions for HSIO_HSIO::SACQSA
        constexpr  XDB::REG_ADDR_TYPE SACQSA = 0xe0df8040;
        constexpr   XDB::REG_MASK_TYPE SACQSA_ACQ_STA = 0xffffffff;
        constexpr   int SACQSA_ACQ_STA_OFFSET = 0;
        constexpr   int SACQSA_ACQ_STA_RESET = 0x0;
        // Definitions for HSIO_HSIO::SACQSZE
        constexpr  XDB::REG_ADDR_TYPE SACQSZE = 0xe0e00040;
        constexpr   XDB::REG_MASK_TYPE SACQSZE_ACQ_SIZE = 0xffffffff;
        constexpr   int SACQSZE_ACQ_SIZE_OFFSET = 0;
        constexpr   int SACQSZE_ACQ_SIZE_RESET = 0x0;
        // Definitions for HSIO_HSIO::SACQCNT
        constexpr  XDB::REG_ADDR_TYPE SACQCNT = 0xe0988010;
        constexpr   XDB::REG_MASK_TYPE SACQCNT_ACQ_CNT = 0xffffffff;
        constexpr   int SACQCNT_ACQ_CNT_OFFSET = 0;
        constexpr   int SACQCNT_ACQ_CNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SACQFLCNT
        constexpr  XDB::REG_ADDR_TYPE SACQFLCNT = 0xe0990010;
        constexpr   XDB::REG_MASK_TYPE SACQFLCNT_ACQ_FAIL_CNT = 0xffffffff;
        constexpr   int SACQFLCNT_ACQ_FAIL_CNT_OFFSET = 0;
        constexpr   int SACQFLCNT_ACQ_FAIL_CNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SCMPCNT
        constexpr  XDB::REG_ADDR_TYPE SCMPCNT = 0xe0998010;
        constexpr   XDB::REG_MASK_TYPE SCMPCNT_CMP_CNT = 0xffffffff;
        constexpr   int SCMPCNT_CMP_CNT_OFFSET = 0;
        constexpr   int SCMPCNT_CMP_CNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SCMPFLCNT
        constexpr  XDB::REG_ADDR_TYPE SCMPFLCNT = 0xe09a0010;
        constexpr   XDB::REG_MASK_TYPE SCMPFLCNT_CMP_FAIL_CNT = 0xffffffff;
        constexpr   int SCMPFLCNT_CMP_FAIL_CNT_OFFSET = 0;
        constexpr   int SCMPFLCNT_CMP_FAIL_CNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SLVDSIAD
        constexpr  XDB::REG_ADDR_TYPE SLVDSIAD = 0xe0e08040;
        constexpr   XDB::REG_MASK_TYPE SLVDSIAD_LVDS_IND = 0x7f;
        constexpr   int SLVDSIAD_LVDS_IND_OFFSET = 0;
        constexpr   int SLVDSIAD_LVDS_IND_RESET = 0x0;
        // Definitions for HSIO_HSIO::SLVDSIDA
        constexpr  XDB::REG_ADDR_TYPE SLVDSIDA = 0xe0e10040;
        constexpr   XDB::REG_MASK_TYPE SLVDSIDA_DA = 0x1;
        constexpr   int SLVDSIDA_DA_OFFSET = 0;
        constexpr   int SLVDSIDA_DA_RESET = 0x0;
        // Definitions for HSIO_HSIO::S10PN10PAD
        constexpr  XDB::REG_ADDR_TYPE S10PN10PAD = 0xe0e18040;
        constexpr   XDB::REG_MASK_TYPE S10PN10PAD_K10PN10P_ADDR = 0x3ff;
        constexpr   int S10PN10PAD_K10PN10P_ADDR_OFFSET = 0;
        constexpr   int S10PN10PAD_K10PN10P_ADDR_RESET = 0x0;
        // Definitions for HSIO_HSIO::S10PN10PDA
        constexpr  XDB::REG_ADDR_TYPE S10PN10PDA = 0xe0e20040;
        constexpr   XDB::REG_MASK_TYPE S10PN10PDA_K10PN10P_DATA = 0x3ff;
        constexpr   int S10PN10PDA_K10PN10P_DATA_OFFSET = 0;
        constexpr   int S10PN10PDA_K10PN10P_DATA_RESET = 0x0;
        // Definitions for HSIO_HSIO::S10P10PNAD
        constexpr  XDB::REG_ADDR_TYPE S10P10PNAD = 0xe0e28040;
        constexpr   XDB::REG_MASK_TYPE S10P10PNAD_K10P10P_ADDR = 0x3ff;
        constexpr   int S10P10PNAD_K10P10P_ADDR_OFFSET = 0;
        constexpr   int S10P10PNAD_K10P10P_ADDR_RESET = 0x0;
        // Definitions for HSIO_HSIO::S10P10PNDA
        constexpr  XDB::REG_ADDR_TYPE S10P10PNDA = 0xe0e30040;
        constexpr   XDB::REG_MASK_TYPE S10P10PNDA_K10P10PN_DATA = 0x3ff;
        constexpr   int S10P10PNDA_K10P10PN_DATA_OFFSET = 0;
        constexpr   int S10P10PNDA_K10P10PN_DATA_RESET = 0x0;
        // Definitions for HSIO_HSIO::SSDRAMIDLY
        constexpr  XDB::REG_ADDR_TYPE SSDRAMIDLY = 0xe0e38040;
        constexpr   XDB::REG_MASK_TYPE SSDRAMIDLY_BU = 0x10000;
        constexpr   int SSDRAMIDLY_BU_OFFSET = 16;
        constexpr   int SSDRAMIDLY_BU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRAMIDLY_W15 = 0x8000;
        constexpr   int SSDRAMIDLY_W15_OFFSET = 15;
        constexpr   int SSDRAMIDLY_W15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRAMIDLY_IDLY_DATA = 0x7f00;
        constexpr   int SSDRAMIDLY_IDLY_DATA_OFFSET = 8;
        constexpr   int SSDRAMIDLY_IDLY_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRAMIDLY_W7 = 0x80;
        constexpr   int SSDRAMIDLY_W7_OFFSET = 7;
        constexpr   int SSDRAMIDLY_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SSDRAMIDLY_IDLY_ADDR = 0x7f;
        constexpr   int SSDRAMIDLY_IDLY_ADDR_OFFSET = 0;
        constexpr   int SSDRAMIDLY_IDLY_ADDR_RESET = 0x0;
        // Definitions for HSIO_HSIO::LOID
        constexpr  XDB::REG_ADDR_TYPE LOID = 0xe0a30010;
        constexpr   XDB::REG_MASK_TYPE LOID_REV1 = 0xf;
        constexpr   int LOID_REV1_OFFSET = 0;
        constexpr   int LOID_REV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LOID_REV2 = 0xf0;
        constexpr   int LOID_REV2_OFFSET = 4;
        constexpr   int LOID_REV2_RESET = 0x0;
        // Definitions for HSIO_HSIO::LORXCSR
        constexpr  XDB::REG_ADDR_TYPE LORXCSR = 0xe0b00010;
        constexpr   XDB::REG_MASK_TYPE LORXCSR_CS = 0x1;
        constexpr   int LORXCSR_CS_OFFSET = 0;
        constexpr   int LORXCSR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXCSR_W1 = 0x2;
        constexpr   int LORXCSR_W1_OFFSET = 1;
        constexpr   int LORXCSR_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXCSR_TD = 0x4;
        constexpr   int LORXCSR_TD_OFFSET = 2;
        constexpr   int LORXCSR_TD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXCSR_W3 = 0x8;
        constexpr   int LORXCSR_W3_OFFSET = 3;
        constexpr   int LORXCSR_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXCSR_PE = 0x10;
        constexpr   int LORXCSR_PE_OFFSET = 4;
        constexpr   int LORXCSR_PE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXCSR_PV = 0x60;
        constexpr   int LORXCSR_PV_OFFSET = 5;
        constexpr   int LORXCSR_PV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXCSR_W7 = 0x80;
        constexpr   int LORXCSR_W7_OFFSET = 7;
        constexpr   int LORXCSR_W7_RESET = 0x0;
        // Definitions for HSIO_HSIO::LOLBDLY
        constexpr  XDB::REG_ADDR_TYPE LOLBDLY = 0xe0b08010;
        constexpr   XDB::REG_MASK_TYPE LOLBDLY_TX_DEL = 0x1f;
        constexpr   int LOLBDLY_TX_DEL_OFFSET = 0;
        constexpr   int LOLBDLY_TX_DEL_RESET = 0x0;
        // Definitions for HSIO_HSIO::LOOVCSR
        constexpr  XDB::REG_ADDR_TYPE LOOVCSR = 0xe0b10010;
        constexpr   XDB::REG_MASK_TYPE LOOVCSR_FL = 0x1;
        constexpr   int LOOVCSR_FL_OFFSET = 0;
        constexpr   int LOOVCSR_FL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LOOVCSR_EN = 0x2;
        constexpr   int LOOVCSR_EN_OFFSET = 1;
        constexpr   int LOOVCSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LOOVCSR_FLAG_RST = 0x4;
        constexpr   int LOOVCSR_FLAG_RST_OFFSET = 2;
        constexpr   int LOOVCSR_FLAG_RST_RESET = 0x0;
        // Definitions for HSIO_HSIO::LOIBCSR
        constexpr  XDB::REG_ADDR_TYPE LOIBCSR = 0xe0b20010;
        constexpr   XDB::REG_MASK_TYPE LOIBCSR_TE = 0x1;
        constexpr   int LOIBCSR_TE_OFFSET = 0;
        constexpr   int LOIBCSR_TE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LOIBCSR_SE = 0x8;
        constexpr   int LOIBCSR_SE_OFFSET = 3;
        constexpr   int LOIBCSR_SE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LOIBCSR_XD = 0x10;
        constexpr   int LOIBCSR_XD_OFFSET = 4;
        constexpr   int LOIBCSR_XD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LOIBCSR_RD = 0x20;
        constexpr   int LOIBCSR_RD_OFFSET = 5;
        constexpr   int LOIBCSR_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LOIBCSR_JD = 0x80;
        constexpr   int LOIBCSR_JD_OFFSET = 7;
        constexpr   int LOIBCSR_JD_RESET = 0x0;
        // Definitions for HSIO_HSIO::LORST
        constexpr  XDB::REG_ADDR_TYPE LORST = 0xe0b28010;
        constexpr   XDB::REG_MASK_TYPE LORST_PR = 0x1;
        constexpr   int LORST_PR_OFFSET = 0;
        constexpr   int LORST_PR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORST_JR = 0x2;
        constexpr   int LORST_JR_OFFSET = 1;
        constexpr   int LORST_JR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORST_OR = 0x8;
        constexpr   int LORST_OR_OFFSET = 3;
        constexpr   int LORST_OR_RESET = 0x0;
        // Definitions for HSIO_HSIO::LOTXIPK
        constexpr  XDB::REG_ADDR_TYPE LOTXIPK = 0xe0b40010;
        constexpr   XDB::REG_MASK_TYPE LOTXIPK_IPEAK = 0x1f;
        constexpr   int LOTXIPK_IPEAK_OFFSET = 0;
        constexpr   int LOTXIPK_IPEAK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LOTXIPK_W5 = 0x20;
        constexpr   int LOTXIPK_W5_OFFSET = 5;
        constexpr   int LOTXIPK_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LOTXIPK_IE = 0x40;
        constexpr   int LOTXIPK_IE_OFFSET = 6;
        constexpr   int LOTXIPK_IE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LOTXIPK_W7 = 0x80;
        constexpr   int LOTXIPK_W7_OFFSET = 7;
        constexpr   int LOTXIPK_W7_RESET = 0x0;
        // Definitions for HSIO_HSIO::LOTXPRPKSD
        constexpr  XDB::REG_ADDR_TYPE LOTXPRPKSD = 0xe0b50010;
        constexpr   XDB::REG_MASK_TYPE LOTXPRPKSD_XPEAK_SD = 0x1f;
        constexpr   int LOTXPRPKSD_XPEAK_SD_OFFSET = 0;
        constexpr   int LOTXPRPKSD_XPEAK_SD_RESET = 0x0;
        // Definitions for HSIO_HSIO::LOTXPRPKSI
        constexpr  XDB::REG_ADDR_TYPE LOTXPRPKSI = 0xe0b58010;
        constexpr   XDB::REG_MASK_TYPE LOTXPRPKSI_XPEAK_SI = 0x1f;
        constexpr   int LOTXPRPKSI_XPEAK_SI_OFFSET = 0;
        constexpr   int LOTXPRPKSI_XPEAK_SI_RESET = 0x0;
        // Definitions for HSIO_HSIO::LOTXSCPKTI
        constexpr  XDB::REG_ADDR_TYPE LOTXSCPKTI = 0xe0b60010;
        constexpr   XDB::REG_MASK_TYPE LOTXSCPKTI_PEAKTIME = 0xf;
        constexpr   int LOTXSCPKTI_PEAKTIME_OFFSET = 0;
        constexpr   int LOTXSCPKTI_PEAKTIME_RESET = 0x0;
        // Definitions for HSIO_HSIO::LOTXSCPKV
        constexpr  XDB::REG_ADDR_TYPE LOTXSCPKV = 0xe0b68010;
        constexpr   XDB::REG_MASK_TYPE LOTXSCPKV_PEAKVAL = 0xf;
        constexpr   int LOTXSCPKV_PEAKVAL_OFFSET = 0;
        constexpr   int LOTXSCPKV_PEAKVAL_RESET = 0x0;
        // Definitions for HSIO_HSIO::LORXMD
        constexpr  XDB::REG_ADDR_TYPE LORXMD = 0xe0b70010;
        constexpr   XDB::REG_MASK_TYPE LORXMD_CMOD_QH = 0xf;
        constexpr   int LORXMD_CMOD_QH_OFFSET = 0;
        constexpr   int LORXMD_CMOD_QH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXMD_CMOD_QL = 0xf0;
        constexpr   int LORXMD_CMOD_QL_OFFSET = 4;
        constexpr   int LORXMD_CMOD_QL_RESET = 0x0;
        // Definitions for HSIO_HSIO::LORXEQHYS
        constexpr  XDB::REG_ADDR_TYPE LORXEQHYS = 0xe0b78010;
        constexpr   XDB::REG_MASK_TYPE LORXEQHYS_CEQ = 0x3;
        constexpr   int LORXEQHYS_CEQ_OFFSET = 0;
        constexpr   int LORXEQHYS_CEQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXEQHYS_W3 = 0x8;
        constexpr   int LORXEQHYS_W3_OFFSET = 3;
        constexpr   int LORXEQHYS_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXEQHYS_HE = 0x10;
        constexpr   int LORXEQHYS_HE_OFFSET = 4;
        constexpr   int LORXEQHYS_HE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXEQHYS_W5 = 0x20;
        constexpr   int LORXEQHYS_W5_OFFSET = 5;
        constexpr   int LORXEQHYS_W5_RESET = 0x0;
        // Definitions for HSIO_HSIO::LORXOUTCTL
        constexpr  XDB::REG_ADDR_TYPE LORXOUTCTL = 0xe0b80010;
        constexpr   XDB::REG_MASK_TYPE LORXOUTCTL_DH = 0x1;
        constexpr   int LORXOUTCTL_DH_OFFSET = 0;
        constexpr   int LORXOUTCTL_DH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXOUTCTL_DL = 0x2;
        constexpr   int LORXOUTCTL_DL_OFFSET = 1;
        constexpr   int LORXOUTCTL_DL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LORXOUTCTL_DD = 0x4;
        constexpr   int LORXOUTCTL_DD_OFFSET = 2;
        constexpr   int LORXOUTCTL_DD_RESET = 0x0;
        // Definitions for HSIO_HSIO::IDLO
        constexpr  XDB::REG_ADDR_TYPE IDLO = 0xe0e50040;
        constexpr   XDB::REG_MASK_TYPE IDLO_S = 0x8000;
        constexpr   int IDLO_S_OFFSET = 15;
        constexpr   int IDLO_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IDLO_IDS = 0xf00;
        constexpr   int IDLO_IDS_OFFSET = 8;
        constexpr   int IDLO_IDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IDLO_IDC = 0xff;
        constexpr   int IDLO_IDC_OFFSET = 0;
        constexpr   int IDLO_IDC_RESET = 0x0;
        // Definitions for HSIO_HSIO::IDHI
        constexpr  XDB::REG_ADDR_TYPE IDHI = 0xe0e58040;
        constexpr   XDB::REG_MASK_TYPE IDHI_RS = 0x8000;
        constexpr   int IDHI_RS_OFFSET = 15;
        constexpr   int IDHI_RS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IDHI_IDS = 0xf00;
        constexpr   int IDHI_IDS_OFFSET = 8;
        constexpr   int IDHI_IDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IDHI_IDC = 0xff;
        constexpr   int IDHI_IDC_OFFSET = 0;
        constexpr   int IDHI_IDC_RESET = 0x0;
        // Definitions for HSIO_HSIO::PROTOCLLO
        constexpr  XDB::REG_ADDR_TYPE PROTOCLLO = 0xe0e60040;
        constexpr   XDB::REG_MASK_TYPE PROTOCLLO_CE = 0x1;
        constexpr   int PROTOCLLO_CE_OFFSET = 0;
        constexpr   int PROTOCLLO_CE_RESET = 0x0;
        // Definitions for HSIO_HSIO::PROTOCLHI
        constexpr  XDB::REG_ADDR_TYPE PROTOCLHI = 0xe0e68040;
        constexpr   XDB::REG_MASK_TYPE PROTOCLHI_PRCHI = 0xffff;
        constexpr   int PROTOCLHI_PRCHI_OFFSET = 0;
        constexpr   int PROTOCLHI_PRCHI_RESET = 0x0;
        // Definitions for HSIO_HSIO::MDLO
        constexpr  XDB::REG_ADDR_TYPE MDLO = 0xe0e70040;
        constexpr   XDB::REG_MASK_TYPE MDLO_CE = 0x8;
        constexpr   int MDLO_CE_OFFSET = 3;
        constexpr   int MDLO_CE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MDLO_EF = 0x4;
        constexpr   int MDLO_EF_OFFSET = 2;
        constexpr   int MDLO_EF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MDLO_CF_F = 0x2;
        constexpr   int MDLO_CF_F_OFFSET = 1;
        constexpr   int MDLO_CF_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MDLO_TS = 0x1;
        constexpr   int MDLO_TS_OFFSET = 0;
        constexpr   int MDLO_TS_RESET = 0x0;
        // Definitions for HSIO_HSIO::MDHI
        constexpr  XDB::REG_ADDR_TYPE MDHI = 0xe0e78040;
        constexpr   XDB::REG_MASK_TYPE MDHI_MODEHI = 0xffff;
        constexpr   int MDHI_MODEHI_OFFSET = 0;
        constexpr   int MDHI_MODEHI_RESET = 0x0;
        // Definitions for HSIO_HSIO::DIAGLO
        constexpr  XDB::REG_ADDR_TYPE DIAGLO = 0xe0e80040;
        constexpr   XDB::REG_MASK_TYPE DIAGLO_W15 = 0x8000;
        constexpr   int DIAGLO_W15_OFFSET = 15;
        constexpr   int DIAGLO_W15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIAGLO_DTBSL = 0x7f00;
        constexpr   int DIAGLO_DTBSL_OFFSET = 8;
        constexpr   int DIAGLO_DTBSL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIAGLO_W5 = 0x20;
        constexpr   int DIAGLO_W5_OFFSET = 5;
        constexpr   int DIAGLO_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIAGLO_ATBSL = 0x1f;
        constexpr   int DIAGLO_ATBSL_OFFSET = 0;
        constexpr   int DIAGLO_ATBSL_RESET = 0x0;
        // Definitions for HSIO_HSIO::DIAGHI
        constexpr  XDB::REG_ADDR_TYPE DIAGHI = 0xe0e88040;
        constexpr   XDB::REG_MASK_TYPE DIAGHI_DH = 0xffff;
        constexpr   int DIAGHI_DH_OFFSET = 0;
        constexpr   int DIAGHI_DH_RESET = 0x0;
        // Definitions for HSIO_HSIO::CMNCTL0
        constexpr  XDB::REG_ADDR_TYPE CMNCTL0 = 0xe0e90040;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_W13 = 0x2000;
        constexpr   int CMNCTL0_W13_OFFSET = 13;
        constexpr   int CMNCTL0_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_DIV = 0x1c00;
        constexpr   int CMNCTL0_DIV_OFFSET = 10;
        constexpr   int CMNCTL0_DIV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_W9 = 0x200;
        constexpr   int CMNCTL0_W9_OFFSET = 9;
        constexpr   int CMNCTL0_W9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_L2 = 0x100;
        constexpr   int CMNCTL0_L2_OFFSET = 8;
        constexpr   int CMNCTL0_L2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_W7 = 0x80;
        constexpr   int CMNCTL0_W7_OFFSET = 7;
        constexpr   int CMNCTL0_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_L1 = 0x40;
        constexpr   int CMNCTL0_L1_OFFSET = 6;
        constexpr   int CMNCTL0_L1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_W5 = 0x20;
        constexpr   int CMNCTL0_W5_OFFSET = 5;
        constexpr   int CMNCTL0_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_SR = 0x10;
        constexpr   int CMNCTL0_SR_OFFSET = 4;
        constexpr   int CMNCTL0_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_W3 = 0x8;
        constexpr   int CMNCTL0_W3_OFFSET = 3;
        constexpr   int CMNCTL0_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_QR = 0x4;
        constexpr   int CMNCTL0_QR_OFFSET = 2;
        constexpr   int CMNCTL0_QR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_W1 = 0x2;
        constexpr   int CMNCTL0_W1_OFFSET = 1;
        constexpr   int CMNCTL0_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL0_RR = 0x1;
        constexpr   int CMNCTL0_RR_OFFSET = 0;
        constexpr   int CMNCTL0_RR_RESET = 0x0;
        // Definitions for HSIO_HSIO::CMNCTL1
        constexpr  XDB::REG_ADDR_TYPE CMNCTL1 = 0xe0e98040;
        constexpr   XDB::REG_MASK_TYPE CMNCTL1_RO = 0x4000;
        constexpr   int CMNCTL1_RO_OFFSET = 14;
        constexpr   int CMNCTL1_RO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL1_RU = 0x2000;
        constexpr   int CMNCTL1_RU_OFFSET = 13;
        constexpr   int CMNCTL1_RU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL1_TO = 0x1000;
        constexpr   int CMNCTL1_TO_OFFSET = 12;
        constexpr   int CMNCTL1_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL1_TU = 0x800;
        constexpr   int CMNCTL1_TU_OFFSET = 11;
        constexpr   int CMNCTL1_TU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL1_ER = 0x400;
        constexpr   int CMNCTL1_ER_OFFSET = 10;
        constexpr   int CMNCTL1_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL1_W9 = 0x200;
        constexpr   int CMNCTL1_W9_OFFSET = 9;
        constexpr   int CMNCTL1_W9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL1_WCNT = 0x1e0;
        constexpr   int CMNCTL1_WCNT_OFFSET = 5;
        constexpr   int CMNCTL1_WCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL1_W4 = 0x10;
        constexpr   int CMNCTL1_W4_OFFSET = 4;
        constexpr   int CMNCTL1_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNCTL1_RCNT = 0xf;
        constexpr   int CMNCTL1_RCNT_OFFSET = 0;
        constexpr   int CMNCTL1_RCNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::CMNCTL2
        constexpr  XDB::REG_ADDR_TYPE CMNCTL2 = 0xe0ea0040;
        constexpr   XDB::REG_MASK_TYPE CMNCTL2_TRNTIMER = 0xfff;
        constexpr   int CMNCTL2_TRNTIMER_OFFSET = 0;
        constexpr   int CMNCTL2_TRNTIMER_RESET = 0x0;
        // Definitions for HSIO_HSIO::SIGDETMSK
        constexpr  XDB::REG_ADDR_TYPE SIGDETMSK = 0xe0ea8040;
        constexpr   XDB::REG_MASK_TYPE SIGDETMSK_SS = 0x8000;
        constexpr   int SIGDETMSK_SS_OFFSET = 15;
        constexpr   int SIGDETMSK_SS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SIGDETMSK_SMASK = 0x1ff;
        constexpr   int SIGDETMSK_SMASK_OFFSET = 0;
        constexpr   int SIGDETMSK_SMASK_RESET = 0x0;
        // Definitions for HSIO_HSIO::CDRLOCKMSK
        constexpr  XDB::REG_ADDR_TYPE CDRLOCKMSK = 0xe0eb0040;
        constexpr   XDB::REG_MASK_TYPE CDRLOCKMSK_CS = 0x8000;
        constexpr   int CDRLOCKMSK_CS_OFFSET = 15;
        constexpr   int CDRLOCKMSK_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CDRLOCKMSK_CDRLMASK = 0x1ff;
        constexpr   int CDRLOCKMSK_CDRLMASK_OFFSET = 0;
        constexpr   int CDRLOCKMSK_CDRLMASK_RESET = 0x0;
        // Definitions for HSIO_HSIO::CMNPICTL
        constexpr  XDB::REG_ADDR_TYPE CMNPICTL = 0xe0eb8040;
        constexpr   XDB::REG_MASK_TYPE CMNPICTL_RCV2ACK = 0xff00;
        constexpr   int CMNPICTL_RCV2ACK_OFFSET = 8;
        constexpr   int CMNPICTL_RCV2ACK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMNPICTL_RCV2LOSS = 0xff;
        constexpr   int CMNPICTL_RCV2LOSS_OFFSET = 0;
        constexpr   int CMNPICTL_RCV2LOSS_RESET = 0x0;
        // Definitions for HSIO_HSIO::POWERMGMT
        constexpr  XDB::REG_ADDR_TYPE POWERMGMT = 0xe0ec0040;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_DE = 0x2000;
        constexpr   int POWERMGMT_DE_OFFSET = 13;
        constexpr   int POWERMGMT_DE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_K3E = 0x1000;
        constexpr   int POWERMGMT_K3E_OFFSET = 12;
        constexpr   int POWERMGMT_K3E_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_K3E_1 = 0x800;
        constexpr   int POWERMGMT_K3E_1_OFFSET = 11;
        constexpr   int POWERMGMT_K3E_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_K1E = 0x400;
        constexpr   int POWERMGMT_K1E_OFFSET = 10;
        constexpr   int POWERMGMT_K1E_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_ME = 0x200;
        constexpr   int POWERMGMT_ME_OFFSET = 9;
        constexpr   int POWERMGMT_ME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_SE = 0x100;
        constexpr   int POWERMGMT_SE_OFFSET = 8;
        constexpr   int POWERMGMT_SE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_C2 = 0x80;
        constexpr   int POWERMGMT_C2_OFFSET = 7;
        constexpr   int POWERMGMT_C2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_C1 = 0x40;
        constexpr   int POWERMGMT_C1_OFFSET = 6;
        constexpr   int POWERMGMT_C1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_R1 = 0x20;
        constexpr   int POWERMGMT_R1_OFFSET = 5;
        constexpr   int POWERMGMT_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_R2 = 0x10;
        constexpr   int POWERMGMT_R2_OFFSET = 4;
        constexpr   int POWERMGMT_R2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_RC = 0x8;
        constexpr   int POWERMGMT_RC_OFFSET = 3;
        constexpr   int POWERMGMT_RC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_VC = 0x4;
        constexpr   int POWERMGMT_VC_OFFSET = 2;
        constexpr   int POWERMGMT_VC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_BE = 0x2;
        constexpr   int POWERMGMT_BE_OFFSET = 1;
        constexpr   int POWERMGMT_BE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POWERMGMT_PL = 0x1;
        constexpr   int POWERMGMT_PL_OFFSET = 0;
        constexpr   int POWERMGMT_PL_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDVCAL
        constexpr  XDB::REG_ADDR_TYPE SDVCAL = 0xe0ec8040;
        constexpr   XDB::REG_MASK_TYPE SDVCAL_VCAL = 0xf000;
        constexpr   int SDVCAL_VCAL_OFFSET = 12;
        constexpr   int SDVCAL_VCAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDVCAL_VCALD = 0x800;
        constexpr   int SDVCAL_VCALD_OFFSET = 11;
        constexpr   int SDVCAL_VCALD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDVCAL_W8 = 0x100;
        constexpr   int SDVCAL_W8_OFFSET = 8;
        constexpr   int SDVCAL_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDVCAL_VT = 0x80;
        constexpr   int SDVCAL_VT_OFFSET = 7;
        constexpr   int SDVCAL_VT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDVCAL_W6 = 0x40;
        constexpr   int SDVCAL_W6_OFFSET = 6;
        constexpr   int SDVCAL_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDVCAL_VR = 0x20;
        constexpr   int SDVCAL_VR_OFFSET = 5;
        constexpr   int SDVCAL_VR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDVCAL_W4 = 0x10;
        constexpr   int SDVCAL_W4_OFFSET = 4;
        constexpr   int SDVCAL_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDVCAL_VE = 0xf;
        constexpr   int SDVCAL_VE_OFFSET = 0;
        constexpr   int SDVCAL_VE_RESET = 0x0;
        // Definitions for HSIO_HSIO::SDRCAL
        constexpr  XDB::REG_ADDR_TYPE SDRCAL = 0xe0ed0040;
        constexpr   XDB::REG_MASK_TYPE SDRCAL_RCALYVAL = 0xc000;
        constexpr   int SDRCAL_RCALYVAL_OFFSET = 14;
        constexpr   int SDRCAL_RCALYVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDRCAL_RD = 0x2000;
        constexpr   int SDRCAL_RD_OFFSET = 13;
        constexpr   int SDRCAL_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDRCAL_W6 = 0x40;
        constexpr   int SDRCAL_W6_OFFSET = 6;
        constexpr   int SDRCAL_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDRCAL_RE = 0x20;
        constexpr   int SDRCAL_RE_OFFSET = 5;
        constexpr   int SDRCAL_RE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDRCAL_W4 = 0x10;
        constexpr   int SDRCAL_W4_OFFSET = 4;
        constexpr   int SDRCAL_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDRCAL_RR = 0x8;
        constexpr   int SDRCAL_RR_OFFSET = 3;
        constexpr   int SDRCAL_RR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDRCAL_W2 = 0x4;
        constexpr   int SDRCAL_W2_OFFSET = 2;
        constexpr   int SDRCAL_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SDRCAL_RT = 0x3;
        constexpr   int SDRCAL_RT_OFFSET = 0;
        constexpr   int SDRCAL_RT_RESET = 0x0;
        // Definitions for HSIO_HSIO::LVDS1RCAL
        constexpr  XDB::REG_ADDR_TYPE LVDS1RCAL = 0xe0ed8040;
        constexpr   XDB::REG_MASK_TYPE LVDS1RCAL_RD = 0x800;
        constexpr   int LVDS1RCAL_RD_OFFSET = 11;
        constexpr   int LVDS1RCAL_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS1RCAL_W8 = 0x100;
        constexpr   int LVDS1RCAL_W8_OFFSET = 8;
        constexpr   int LVDS1RCAL_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS1RCAL_RC = 0x80;
        constexpr   int LVDS1RCAL_RC_OFFSET = 7;
        constexpr   int LVDS1RCAL_RC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS1RCAL_W6 = 0x40;
        constexpr   int LVDS1RCAL_W6_OFFSET = 6;
        constexpr   int LVDS1RCAL_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS1RCAL_RR = 0x20;
        constexpr   int LVDS1RCAL_RR_OFFSET = 5;
        constexpr   int LVDS1RCAL_RR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS1RCAL_W4 = 0x10;
        constexpr   int LVDS1RCAL_W4_OFFSET = 4;
        constexpr   int LVDS1RCAL_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS1RCAL_RT = 0xf;
        constexpr   int LVDS1RCAL_RT_OFFSET = 0;
        constexpr   int LVDS1RCAL_RT_RESET = 0x0;
        // Definitions for HSIO_HSIO::LVDS2RCAL
        constexpr  XDB::REG_ADDR_TYPE LVDS2RCAL = 0xe0ee0040;
        constexpr   XDB::REG_MASK_TYPE LVDS2RCAL_RD = 0x800;
        constexpr   int LVDS2RCAL_RD_OFFSET = 11;
        constexpr   int LVDS2RCAL_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS2RCAL_W8 = 0x100;
        constexpr   int LVDS2RCAL_W8_OFFSET = 8;
        constexpr   int LVDS2RCAL_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS2RCAL_RE = 0x80;
        constexpr   int LVDS2RCAL_RE_OFFSET = 7;
        constexpr   int LVDS2RCAL_RE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS2RCAL_W6 = 0x40;
        constexpr   int LVDS2RCAL_W6_OFFSET = 6;
        constexpr   int LVDS2RCAL_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS2RCAL_RR = 0x20;
        constexpr   int LVDS2RCAL_RR_OFFSET = 5;
        constexpr   int LVDS2RCAL_RR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS2RCAL_W4 = 0x10;
        constexpr   int LVDS2RCAL_W4_OFFSET = 4;
        constexpr   int LVDS2RCAL_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVDS2RCAL_RT = 0xf;
        constexpr   int LVDS2RCAL_RT_OFFSET = 0;
        constexpr   int LVDS2RCAL_RT_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNSEL
        constexpr  XDB::REG_ADDR_TYPE LNSEL = 0xe0ee8040;
        constexpr   XDB::REG_MASK_TYPE LNSEL_L8 = 0x100;
        constexpr   int LNSEL_L8_OFFSET = 8;
        constexpr   int LNSEL_L8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSEL_L7 = 0x80;
        constexpr   int LNSEL_L7_OFFSET = 7;
        constexpr   int LNSEL_L7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSEL_L6 = 0x40;
        constexpr   int LNSEL_L6_OFFSET = 6;
        constexpr   int LNSEL_L6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSEL_L5 = 0x20;
        constexpr   int LNSEL_L5_OFFSET = 5;
        constexpr   int LNSEL_L5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSEL_L4 = 0x10;
        constexpr   int LNSEL_L4_OFFSET = 4;
        constexpr   int LNSEL_L4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSEL_L3 = 0x8;
        constexpr   int LNSEL_L3_OFFSET = 3;
        constexpr   int LNSEL_L3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSEL_L2 = 0x4;
        constexpr   int LNSEL_L2_OFFSET = 2;
        constexpr   int LNSEL_L2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSEL_L1 = 0x2;
        constexpr   int LNSEL_L1_OFFSET = 1;
        constexpr   int LNSEL_L1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSEL_L0 = 0x1;
        constexpr   int LNSEL_L0_OFFSET = 0;
        constexpr   int LNSEL_L0_RESET = 0x0;
        // Definitions for HSIO_HSIO::MASTERSEL
        constexpr  XDB::REG_ADDR_TYPE MASTERSEL = 0xe0ef0040;
        constexpr   XDB::REG_MASK_TYPE MASTERSEL_M3 = 0x40;
        constexpr   int MASTERSEL_M3_OFFSET = 6;
        constexpr   int MASTERSEL_M3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERSEL_M2 = 0x20;
        constexpr   int MASTERSEL_M2_OFFSET = 5;
        constexpr   int MASTERSEL_M2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERSEL_M1 = 0x10;
        constexpr   int MASTERSEL_M1_OFFSET = 4;
        constexpr   int MASTERSEL_M1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERSEL_MSSEL = 0xf;
        constexpr   int MASTERSEL_MSSEL_OFFSET = 0;
        constexpr   int MASTERSEL_MSSEL_RESET = 0x0;
        // Definitions for HSIO_HSIO::SYNTHCTRL
        constexpr  XDB::REG_ADDR_TYPE SYNTHCTRL = 0xe0ef8040;
        constexpr   XDB::REG_MASK_TYPE SYNTHCTRL_LC = 0x8000;
        constexpr   int SYNTHCTRL_LC_OFFSET = 15;
        constexpr   int SYNTHCTRL_LC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHCTRL_ST = 0x4000;
        constexpr   int SYNTHCTRL_ST_OFFSET = 14;
        constexpr   int SYNTHCTRL_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHCTRL_W7 = 0x80;
        constexpr   int SYNTHCTRL_W7_OFFSET = 7;
        constexpr   int SYNTHCTRL_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHCTRL_SDIV = 0x70;
        constexpr   int SYNTHCTRL_SDIV_OFFSET = 4;
        constexpr   int SYNTHCTRL_SDIV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHCTRL_W3 = 0x8;
        constexpr   int SYNTHCTRL_W3_OFFSET = 3;
        constexpr   int SYNTHCTRL_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHCTRL_HE = 0x4;
        constexpr   int SYNTHCTRL_HE_OFFSET = 2;
        constexpr   int SYNTHCTRL_HE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHCTRL_W1 = 0x2;
        constexpr   int SYNTHCTRL_W1_OFFSET = 1;
        constexpr   int SYNTHCTRL_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHCTRL_BY = 0x1;
        constexpr   int SYNTHCTRL_BY_OFFSET = 0;
        constexpr   int SYNTHCTRL_BY_RESET = 0x0;
        // Definitions for HSIO_HSIO::SYNTHFREQ
        constexpr  XDB::REG_ADDR_TYPE SYNTHFREQ = 0xe0f00040;
        constexpr   XDB::REG_MASK_TYPE SYNTHFREQ_W14 = 0x4000;
        constexpr   int SYNTHFREQ_W14_OFFSET = 14;
        constexpr   int SYNTHFREQ_W14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHFREQ_PS = 0x2000;
        constexpr   int SYNTHFREQ_PS_OFFSET = 13;
        constexpr   int SYNTHFREQ_PS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHFREQ_W12 = 0x1000;
        constexpr   int SYNTHFREQ_W12_OFFSET = 12;
        constexpr   int SYNTHFREQ_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHFREQ_N = 0xf00;
        constexpr   int SYNTHFREQ_N_OFFSET = 8;
        constexpr   int SYNTHFREQ_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHFREQ_W7 = 0x80;
        constexpr   int SYNTHFREQ_W7_OFFSET = 7;
        constexpr   int SYNTHFREQ_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHFREQ_VS = 0x40;
        constexpr   int SYNTHFREQ_VS_OFFSET = 6;
        constexpr   int SYNTHFREQ_VS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHFREQ_W5 = 0x20;
        constexpr   int SYNTHFREQ_W5_OFFSET = 5;
        constexpr   int SYNTHFREQ_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYNTHFREQ_M = 0x1f;
        constexpr   int SYNTHFREQ_M_OFFSET = 0;
        constexpr   int SYNTHFREQ_M_RESET = 0x0;
        // Definitions for HSIO_HSIO::SYNTHOS
        constexpr  XDB::REG_ADDR_TYPE SYNTHOS = 0xe0f08040;
        constexpr   XDB::REG_MASK_TYPE SYNTHOS_OFFSET = 0x3ff;
        constexpr   int SYNTHOS_OFFSET_OFFSET = 0;
        constexpr   int SYNTHOS_OFFSET_RESET = 0x0;
        // Definitions for HSIO_HSIO::SYNTHMNLO
        constexpr  XDB::REG_ADDR_TYPE SYNTHMNLO = 0xe0f10040;
        constexpr   XDB::REG_MASK_TYPE SYNTHMNLO_RCNT = 0xffff;
        constexpr   int SYNTHMNLO_RCNT_OFFSET = 0;
        constexpr   int SYNTHMNLO_RCNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::SYNTHMNHI
        constexpr  XDB::REG_ADDR_TYPE SYNTHMNHI = 0xe0f18040;
        constexpr   XDB::REG_MASK_TYPE SYNTHMNHI_RCNT = 0xff;
        constexpr   int SYNTHMNHI_RCNT_OFFSET = 0;
        constexpr   int SYNTHMNHI_RCNT_RESET = 0x0;
        // Definitions for HSIO_HSIO::MNSNCPERLO
        constexpr  XDB::REG_ADDR_TYPE MNSNCPERLO = 0xe0f20040;
        constexpr   XDB::REG_MASK_TYPE MNSNCPERLO_MNSPER = 0xffff;
        constexpr   int MNSNCPERLO_MNSPER_OFFSET = 0;
        constexpr   int MNSNCPERLO_MNSPER_RESET = 0x0;
        // Definitions for HSIO_HSIO::MNSNCPERHI
        constexpr  XDB::REG_ADDR_TYPE MNSNCPERHI = 0xe0f28040;
        constexpr   XDB::REG_MASK_TYPE MNSNCPERHI_MNSPER = 0x1ff;
        constexpr   int MNSNCPERHI_MNSPER_OFFSET = 0;
        constexpr   int MNSNCPERHI_MNSPER_RESET = 0x0;
        // Definitions for HSIO_HSIO::MNSNCOSLO
        constexpr  XDB::REG_ADDR_TYPE MNSNCOSLO = 0xe0f30040;
        constexpr   XDB::REG_MASK_TYPE MNSNCOSLO_MNSOFF = 0xffff;
        constexpr   int MNSNCOSLO_MNSOFF_OFFSET = 0;
        constexpr   int MNSNCOSLO_MNSOFF_RESET = 0x0;
        // Definitions for HSIO_HSIO::MNSNCOSHI
        constexpr  XDB::REG_ADDR_TYPE MNSNCOSHI = 0xe0f38040;
        constexpr   XDB::REG_MASK_TYPE MNSNCOSHI_MNSOFF = 0x1ff;
        constexpr   int MNSNCOSHI_MNSOFF_OFFSET = 0;
        constexpr   int MNSNCOSHI_MNSOFF_RESET = 0x0;
        // Definitions for HSIO_HSIO::MNSNCONPLO
        constexpr  XDB::REG_ADDR_TYPE MNSNCONPLO = 0xe0f40040;
        constexpr   XDB::REG_MASK_TYPE MNSNCONPLO_MNSONPH = 0xffff;
        constexpr   int MNSNCONPLO_MNSONPH_OFFSET = 0;
        constexpr   int MNSNCONPLO_MNSONPH_RESET = 0x0;
        // Definitions for HSIO_HSIO::MNSNCONPHI
        constexpr  XDB::REG_ADDR_TYPE MNSNCONPHI = 0xe0f48040;
        constexpr   XDB::REG_MASK_TYPE MNSNCONPHI_MNSONPH = 0x1ff;
        constexpr   int MNSNCONPHI_MNSONPH_OFFSET = 0;
        constexpr   int MNSNCONPHI_MNSONPH_RESET = 0x0;
        // Definitions for HSIO_HSIO::MNSNCPHOLO
        constexpr  XDB::REG_ADDR_TYPE MNSNCPHOLO = 0xe0f50040;
        constexpr   XDB::REG_MASK_TYPE MNSNCPHOLO_MNSOFFPH = 0xffff;
        constexpr   int MNSNCPHOLO_MNSOFFPH_OFFSET = 0;
        constexpr   int MNSNCPHOLO_MNSOFFPH_RESET = 0x0;
        // Definitions for HSIO_HSIO::MNSNCPHOHI
        constexpr  XDB::REG_ADDR_TYPE MNSNCPHOHI = 0xe0f58040;
        constexpr   XDB::REG_MASK_TYPE MNSNCPHOHI_MNSOFFPH = 0x1ff;
        constexpr   int MNSNCPHOHI_MNSOFFPH_OFFSET = 0;
        constexpr   int MNSNCPHOHI_MNSOFFPH_RESET = 0x0;
        // Definitions for HSIO_HSIO::TXMNPERLO
        constexpr  XDB::REG_ADDR_TYPE TXMNPERLO = 0xe0f60040;
        constexpr   XDB::REG_MASK_TYPE TXMNPERLO_TXMNPER = 0xffff;
        constexpr   int TXMNPERLO_TXMNPER_OFFSET = 0;
        constexpr   int TXMNPERLO_TXMNPER_RESET = 0x0;
        // Definitions for HSIO_HSIO::TXMNPERHI
        constexpr  XDB::REG_ADDR_TYPE TXMNPERHI = 0xe0f68040;
        constexpr   XDB::REG_MASK_TYPE TXMNPERHI_TXMNPER = 0x1ff;
        constexpr   int TXMNPERHI_TXMNPER_OFFSET = 0;
        constexpr   int TXMNPERHI_TXMNPER_RESET = 0x0;
        // Definitions for HSIO_HSIO::TXMNOSLO
        constexpr  XDB::REG_ADDR_TYPE TXMNOSLO = 0xe0f70040;
        constexpr   XDB::REG_MASK_TYPE TXMNOSLO_TXMNOFF = 0xffff;
        constexpr   int TXMNOSLO_TXMNOFF_OFFSET = 0;
        constexpr   int TXMNOSLO_TXMNOFF_RESET = 0x0;
        // Definitions for HSIO_HSIO::TXMNOSHI
        constexpr  XDB::REG_ADDR_TYPE TXMNOSHI = 0xe0f78040;
        constexpr   XDB::REG_MASK_TYPE TXMNOSHI_TXMNOFF = 0x1ff;
        constexpr   int TXMNOSHI_TXMNOFF_OFFSET = 0;
        constexpr   int TXMNOSHI_TXMNOFF_RESET = 0x0;
        // Definitions for HSIO_HSIO::TXMNPHLO
        constexpr  XDB::REG_ADDR_TYPE TXMNPHLO = 0xe0f80040;
        constexpr   XDB::REG_MASK_TYPE TXMNPHLO_TXMNPL = 0xffff;
        constexpr   int TXMNPHLO_TXMNPL_OFFSET = 0;
        constexpr   int TXMNPHLO_TXMNPL_RESET = 0x0;
        // Definitions for HSIO_HSIO::TXMNPHHI
        constexpr  XDB::REG_ADDR_TYPE TXMNPHHI = 0xe0f88040;
        constexpr   XDB::REG_MASK_TYPE TXMNPHHI_TXMNPH = 0x1ff;
        constexpr   int TXMNPHHI_TXMNPH_OFFSET = 0;
        constexpr   int TXMNPHHI_TXMNPH_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN0PERLO
        constexpr  XDB::REG_ADDR_TYPE RXMN0PERLO = 0xe0f90040;
        constexpr   XDB::REG_MASK_TYPE RXMN0PERLO_RXMN0PER = 0xffff;
        constexpr   int RXMN0PERLO_RXMN0PER_OFFSET = 0;
        constexpr   int RXMN0PERLO_RXMN0PER_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN0PERHI
        constexpr  XDB::REG_ADDR_TYPE RXMN0PERHI = 0xe0f98040;
        constexpr   XDB::REG_MASK_TYPE RXMN0PERHI_RXMN0PER = 0x1ff;
        constexpr   int RXMN0PERHI_RXMN0PER_OFFSET = 0;
        constexpr   int RXMN0PERHI_RXMN0PER_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN0OSLO
        constexpr  XDB::REG_ADDR_TYPE RXMN0OSLO = 0xe0fa0040;
        constexpr   XDB::REG_MASK_TYPE RXMN0OSLO_RXMN0OFF = 0xffff;
        constexpr   int RXMN0OSLO_RXMN0OFF_OFFSET = 0;
        constexpr   int RXMN0OSLO_RXMN0OFF_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN0OSHI
        constexpr  XDB::REG_ADDR_TYPE RXMN0OSHI = 0xe0fa8040;
        constexpr   XDB::REG_MASK_TYPE RXMN0OSHI_RXMN0OFF = 0x1ff;
        constexpr   int RXMN0OSHI_RXMN0OFF_OFFSET = 0;
        constexpr   int RXMN0OSHI_RXMN0OFF_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN0PHLO
        constexpr  XDB::REG_ADDR_TYPE RXMN0PHLO = 0xe0fb0040;
        constexpr   XDB::REG_MASK_TYPE RXMN0PHLO_RXMN0PH = 0xffff;
        constexpr   int RXMN0PHLO_RXMN0PH_OFFSET = 0;
        constexpr   int RXMN0PHLO_RXMN0PH_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN0PHHI
        constexpr  XDB::REG_ADDR_TYPE RXMN0PHHI = 0xe0fb8040;
        constexpr   XDB::REG_MASK_TYPE RXMN0PHHI_RSMN0PH = 0x1ff;
        constexpr   int RXMN0PHHI_RSMN0PH_OFFSET = 0;
        constexpr   int RXMN0PHHI_RSMN0PH_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN1PERLO
        constexpr  XDB::REG_ADDR_TYPE RXMN1PERLO = 0xe0fc0040;
        constexpr   XDB::REG_MASK_TYPE RXMN1PERLO_RXMN1PER = 0xffff;
        constexpr   int RXMN1PERLO_RXMN1PER_OFFSET = 0;
        constexpr   int RXMN1PERLO_RXMN1PER_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN1PERHI
        constexpr  XDB::REG_ADDR_TYPE RXMN1PERHI = 0xe0fc8040;
        constexpr   XDB::REG_MASK_TYPE RXMN1PERHI_RXMN1PER = 0x1ff;
        constexpr   int RXMN1PERHI_RXMN1PER_OFFSET = 0;
        constexpr   int RXMN1PERHI_RXMN1PER_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN1OSLO
        constexpr  XDB::REG_ADDR_TYPE RXMN1OSLO = 0xe0fd0040;
        constexpr   XDB::REG_MASK_TYPE RXMN1OSLO_RXMN1OFF = 0xffff;
        constexpr   int RXMN1OSLO_RXMN1OFF_OFFSET = 0;
        constexpr   int RXMN1OSLO_RXMN1OFF_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN1OSHI
        constexpr  XDB::REG_ADDR_TYPE RXMN1OSHI = 0xe0fd8040;
        constexpr   XDB::REG_MASK_TYPE RXMN1OSHI_RXMN1OFF = 0x1ff;
        constexpr   int RXMN1OSHI_RXMN1OFF_OFFSET = 0;
        constexpr   int RXMN1OSHI_RXMN1OFF_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN1PHLO
        constexpr  XDB::REG_ADDR_TYPE RXMN1PHLO = 0xe0fe8040;
        constexpr   XDB::REG_MASK_TYPE RXMN1PHLO_RXMN1PH = 0xffff;
        constexpr   int RXMN1PHLO_RXMN1PH_OFFSET = 0;
        constexpr   int RXMN1PHLO_RXMN1PH_RESET = 0x0;
        // Definitions for HSIO_HSIO::RXMN1PHHI
        constexpr  XDB::REG_ADDR_TYPE RXMN1PHHI = 0xe0ff0040;
        constexpr   XDB::REG_MASK_TYPE RXMN1PHHI_RXMN1PH = 0x1ff;
        constexpr   int RXMN1PHHI_RXMN1PH_OFFSET = 0;
        constexpr   int RXMN1PHHI_RXMN1PH_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNCTRL0
        constexpr  XDB::REG_ADDR_TYPE LNCTRL0 = 0xe0290008;
        constexpr   XDB::REG_MASK_TYPE LNCTRL0_W5 = 0x20;
        constexpr   int LNCTRL0_W5_OFFSET = 5;
        constexpr   int LNCTRL0_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCTRL0_BE = 0x10;
        constexpr   int LNCTRL0_BE_OFFSET = 4;
        constexpr   int LNCTRL0_BE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCTRL0_W3 = 0x8;
        constexpr   int LNCTRL0_W3_OFFSET = 3;
        constexpr   int LNCTRL0_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCTRL0_RP = 0x4;
        constexpr   int LNCTRL0_RP_OFFSET = 2;
        constexpr   int LNCTRL0_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCTRL0_W1 = 0x2;
        constexpr   int LNCTRL0_W1_OFFSET = 1;
        constexpr   int LNCTRL0_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCTRL0_TP = 0x1;
        constexpr   int LNCTRL0_TP_OFFSET = 0;
        constexpr   int LNCTRL0_TP_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNCTRL1
        constexpr  XDB::REG_ADDR_TYPE LNCTRL1 = 0xe0298008;
        constexpr   XDB::REG_MASK_TYPE LNCTRL1_RO = 0x40;
        constexpr   int LNCTRL1_RO_OFFSET = 6;
        constexpr   int LNCTRL1_RO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCTRL1_RU = 0x20;
        constexpr   int LNCTRL1_RU_OFFSET = 5;
        constexpr   int LNCTRL1_RU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCTRL1_TO = 0x10;
        constexpr   int LNCTRL1_TO_OFFSET = 4;
        constexpr   int LNCTRL1_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCTRL1_TU = 0x8;
        constexpr   int LNCTRL1_TU_OFFSET = 3;
        constexpr   int LNCTRL1_TU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCTRL1_ER = 0x4;
        constexpr   int LNCTRL1_ER_OFFSET = 2;
        constexpr   int LNCTRL1_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCTRL1_W1 = 0x2;
        constexpr   int LNCTRL1_W1_OFFSET = 1;
        constexpr   int LNCTRL1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCTRL1_MV = 0x1;
        constexpr   int LNCTRL1_MV_OFFSET = 0;
        constexpr   int LNCTRL1_MV_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNPWRMGMT
        constexpr  XDB::REG_ADDR_TYPE LNPWRMGMT = 0xe02a0008;
        constexpr   XDB::REG_MASK_TYPE LNPWRMGMT_PI = 0x10;
        constexpr   int LNPWRMGMT_PI_OFFSET = 4;
        constexpr   int LNPWRMGMT_PI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNPWRMGMT_RC = 0x8;
        constexpr   int LNPWRMGMT_RC_OFFSET = 3;
        constexpr   int LNPWRMGMT_RC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNPWRMGMT_SE = 0x4;
        constexpr   int LNPWRMGMT_SE_OFFSET = 2;
        constexpr   int LNPWRMGMT_SE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNPWRMGMT_DR = 0x2;
        constexpr   int LNPWRMGMT_DR_OFFSET = 1;
        constexpr   int LNPWRMGMT_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNPWRMGMT_LE = 0x1;
        constexpr   int LNPWRMGMT_LE_OFFSET = 0;
        constexpr   int LNPWRMGMT_LE_RESET = 0x0;
        // Definitions for HSIO_HSIO::LANELOOP
        constexpr  XDB::REG_ADDR_TYPE LANELOOP = 0xe02a8008;
        constexpr   XDB::REG_MASK_TYPE LANELOOP_SL = 0x4;
        constexpr   int LANELOOP_SL_OFFSET = 2;
        constexpr   int LANELOOP_SL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LANELOOP_LL = 0x2;
        constexpr   int LANELOOP_LL_OFFSET = 1;
        constexpr   int LANELOOP_LL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LANELOOP_PL = 0x1;
        constexpr   int LANELOOP_PL_OFFSET = 0;
        constexpr   int LANELOOP_PL_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNSDBIST
        constexpr  XDB::REG_ADDR_TYPE LNSDBIST = 0xe02b0008;
        constexpr   XDB::REG_MASK_TYPE LNSDBIST_BS = 0x4000;
        constexpr   int LNSDBIST_BS_OFFSET = 14;
        constexpr   int LNSDBIST_BS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSDBIST_BC = 0x3c00;
        constexpr   int LNSDBIST_BC_OFFSET = 10;
        constexpr   int LNSDBIST_BC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSDBIST_BT = 0x200;
        constexpr   int LNSDBIST_BT_OFFSET = 9;
        constexpr   int LNSDBIST_BT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSDBIST_BSEED = 0x1c0;
        constexpr   int LNSDBIST_BSEED_OFFSET = 6;
        constexpr   int LNSDBIST_BSEED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSDBIST_FE = 0x20;
        constexpr   int LNSDBIST_FE_OFFSET = 5;
        constexpr   int LNSDBIST_FE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSDBIST_ER = 0x10;
        constexpr   int LNSDBIST_ER_OFFSET = 4;
        constexpr   int LNSDBIST_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSDBIST_R = 0x8;
        constexpr   int LNSDBIST_R_OFFSET = 3;
        constexpr   int LNSDBIST_R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNSDBIST_BMODE = 0x7;
        constexpr   int LNSDBIST_BMODE_OFFSET = 0;
        constexpr   int LNSDBIST_BMODE_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNCDMBIST
        constexpr  XDB::REG_ADDR_TYPE LNCDMBIST = 0xe02b8008;
        constexpr   XDB::REG_MASK_TYPE LNCDMBIST_BE = 0x8000;
        constexpr   int LNCDMBIST_BE_OFFSET = 15;
        constexpr   int LNCDMBIST_BE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCDMBIST_W14 = 0x4000;
        constexpr   int LNCDMBIST_W14_OFFSET = 14;
        constexpr   int LNCDMBIST_W14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCDMBIST_BS = 0x2000;
        constexpr   int LNCDMBIST_BS_OFFSET = 13;
        constexpr   int LNCDMBIST_BS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCDMBIST_TC = 0x1000;
        constexpr   int LNCDMBIST_TC_OFFSET = 12;
        constexpr   int LNCDMBIST_TC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCDMBIST_GE = 0x800;
        constexpr   int LNCDMBIST_GE_OFFSET = 11;
        constexpr   int LNCDMBIST_GE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCDMBIST_W10 = 0x400;
        constexpr   int LNCDMBIST_W10_OFFSET = 10;
        constexpr   int LNCDMBIST_W10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNCDMBIST_SEED = 0x3ff;
        constexpr   int LNCDMBIST_SEED_OFFSET = 0;
        constexpr   int LNCDMBIST_SEED_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNPICTRL0
        constexpr  XDB::REG_ADDR_TYPE LNPICTRL0 = 0xe02c0008;
        constexpr   XDB::REG_MASK_TYPE LNPICTRL0_W11 = 0x800;
        constexpr   int LNPICTRL0_W11_OFFSET = 11;
        constexpr   int LNPICTRL0_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNPICTRL0_PS = 0x400;
        constexpr   int LNPICTRL0_PS_OFFSET = 10;
        constexpr   int LNPICTRL0_PS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNPICTRL0_PO = 0x3ff;
        constexpr   int LNPICTRL0_PO_OFFSET = 0;
        constexpr   int LNPICTRL0_PO_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNPICTRL1
        constexpr  XDB::REG_ADDR_TYPE LNPICTRL1 = 0xe02c8008;
        constexpr   XDB::REG_MASK_TYPE LNPICTRL1_W7 = 0x80;
        constexpr   int LNPICTRL1_W7_OFFSET = 7;
        constexpr   int LNPICTRL1_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNPICTRL1_SC = 0x40;
        constexpr   int LNPICTRL1_SC_OFFSET = 6;
        constexpr   int LNPICTRL1_SC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNPICTRL1_W3 = 0x8;
        constexpr   int LNPICTRL1_W3_OFFSET = 3;
        constexpr   int LNPICTRL1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNPICTRL1_PM = 0x7;
        constexpr   int LNPICTRL1_PM_OFFSET = 0;
        constexpr   int LNPICTRL1_PM_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNPICTRL2
        constexpr  XDB::REG_ADDR_TYPE LNPICTRL2 = 0xe02d0008;
        constexpr   XDB::REG_MASK_TYPE LNPICTRL2_PIPHASE = 0xffff;
        constexpr   int LNPICTRL2_PIPHASE_OFFSET = 0;
        constexpr   int LNPICTRL2_PIPHASE_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNPICTRL3
        constexpr  XDB::REG_ADDR_TYPE LNPICTRL3 = 0xe02d8008;
        constexpr   XDB::REG_MASK_TYPE LNPICTRL3_BIUIVAL = 0x3c0;
        constexpr   int LNPICTRL3_BIUIVAL_OFFSET = 6;
        constexpr   int LNPICTRL3_BIUIVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNPICTRL3_PIVAL = 0x3f;
        constexpr   int LNPICTRL3_PIVAL_OFFSET = 0;
        constexpr   int LNPICTRL3_PIVAL_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNTXCTL0
        constexpr  XDB::REG_ADDR_TYPE LNTXCTL0 = 0xe02e0008;
        constexpr   XDB::REG_MASK_TYPE LNTXCTL0_W13 = 0x2000;
        constexpr   int LNTXCTL0_W13_OFFSET = 13;
        constexpr   int LNTXCTL0_W13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNTXCTL0_PO = 0x1000;
        constexpr   int LNTXCTL0_PO_OFFSET = 12;
        constexpr   int LNTXCTL0_PO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNTXCTL0_W11 = 0x800;
        constexpr   int LNTXCTL0_W11_OFFSET = 11;
        constexpr   int LNTXCTL0_W11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNTXCTL0_PA = 0x400;
        constexpr   int LNTXCTL0_PA_OFFSET = 10;
        constexpr   int LNTXCTL0_PA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNTXCTL0_W9 = 0x200;
        constexpr   int LNTXCTL0_W9_OFFSET = 9;
        constexpr   int LNTXCTL0_W9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNTXCTL0_EMPLV = 0x1f0;
        constexpr   int LNTXCTL0_EMPLV_OFFSET = 4;
        constexpr   int LNTXCTL0_EMPLV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNTXCTL0_W3 = 0x8;
        constexpr   int LNTXCTL0_W3_OFFSET = 3;
        constexpr   int LNTXCTL0_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNTXCTL0_DMLV = 0x7;
        constexpr   int LNTXCTL0_DMLV_OFFSET = 0;
        constexpr   int LNTXCTL0_DMLV_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNRXCTL0
        constexpr  XDB::REG_ADDR_TYPE LNRXCTL0 = 0xe02e8008;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL0_SD = 0x8000;
        constexpr   int LNRXCTL0_SD_OFFSET = 15;
        constexpr   int LNRXCTL0_SD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL0_AD = 0x4000;
        constexpr   int LNRXCTL0_AD_OFFSET = 14;
        constexpr   int LNRXCTL0_AD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL0_FA = 0x2000;
        constexpr   int LNRXCTL0_FA_OFFSET = 13;
        constexpr   int LNRXCTL0_FA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL0_FREQOFF = 0x1fc0;
        constexpr   int LNRXCTL0_FREQOFF_OFFSET = 6;
        constexpr   int LNRXCTL0_FREQOFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL0_W4 = 0x10;
        constexpr   int LNRXCTL0_W4_OFFSET = 4;
        constexpr   int LNRXCTL0_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL0_AT = 0x8;
        constexpr   int LNRXCTL0_AT_OFFSET = 3;
        constexpr   int LNRXCTL0_AT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL0_W2 = 0x4;
        constexpr   int LNRXCTL0_W2_OFFSET = 2;
        constexpr   int LNRXCTL0_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL0_EQ = 0x3;
        constexpr   int LNRXCTL0_EQ_OFFSET = 0;
        constexpr   int LNRXCTL0_EQ_RESET = 0x0;
        // Definitions for HSIO_HSIO::LNRXCTL1
        constexpr  XDB::REG_ADDR_TYPE LNRXCTL1 = 0xe02f0008;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL1_W12 = 0x1000;
        constexpr   int LNRXCTL1_W12_OFFSET = 12;
        constexpr   int LNRXCTL1_W12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL1_CRE = 0xc00;
        constexpr   int LNRXCTL1_CRE_OFFSET = 10;
        constexpr   int LNRXCTL1_CRE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL1_W9 = 0x200;
        constexpr   int LNRXCTL1_W9_OFFSET = 9;
        constexpr   int LNRXCTL1_W9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LNRXCTL1_CRBW = 0x1ff;
        constexpr   int LNRXCTL1_CRBW_OFFSET = 0;
        constexpr   int LNRXCTL1_CRBW_RESET = 0x0;
        // End Module HSIO
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("FX1");
            // Module HSIO
            myRegs.add(new XDB::RegisterInfo("BADCMDATA", BADCMDATA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BADCMIND", BADCMIND, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("BADCMST", BADCMST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BADCMUXHI", BADCMUXHI, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("BADCMUXLO", BADCMUXLO, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("BCALMD", BCALMD, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BCALRLYCTL", BCALRLYCTL, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BCALRLYCTL_W15), static_cast<unsigned int>(BCALRLYCTL_W15),
                           "WE", static_cast<unsigned int>(BCALRLYCTL_W10), static_cast<unsigned int>(BCALRLYCTL_W10),
                           "WE", static_cast<unsigned int>(BCALRLYCTL_W5), static_cast<unsigned int>(BCALRLYCTL_W5),
                           "WE", static_cast<unsigned int>(BCALRLYCTL_W3), static_cast<unsigned int>(BCALRLYCTL_W3),
                           "WE", static_cast<unsigned int>(BCALRLYCTL_W1), static_cast<unsigned int>(BCALRLYCTL_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BCHCTL", BCHCTL, 0, 0x3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BCHCTL_W1), static_cast<unsigned int>(BCHCTL_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BCHSEL", BCHSEL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BDCRHCAL", BDCRHCAL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BDCRHREF", BDCRHREF, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BDCRHREFD", BDCRHREFD, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BDCRHREFU", BDCRHREFU, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BDDSCSR", BDDSCSR, 0, 0x6),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BDDSCSR_W2), static_cast<unsigned int>(BDDSCSR_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BDDSDAT0", BDDSDAT0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BDDSDAT1", BDDSDAT1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BDDSINST", BDDSINST, 0, 0xbff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BDDSINST_W11), static_cast<unsigned int>(BDDSINST_W11),
                           "WE", static_cast<unsigned int>(BDDSINST_W8), static_cast<unsigned int>(BDDSINST_W8), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BDIAGHS", BDIAGHS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BDRHCAL", BDRHCAL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BDRHREF", BDRHREF, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BDRSCAL", BDRSCAL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BDRSREF", BDRSREF, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BDUTRLYCTL", BDUTRLYCTL, 0, 0x3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BDUTRLYCTL_W1), static_cast<unsigned int>(BDUTRLYCTL_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BFAULT", BFAULT, 0, 0x4ff));
            myRegs.add(new XDB::RegisterInfo("BLAPVBG", BLAPVBG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BLVLINHH", BLVLINHH, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BLVLINHH_W31), static_cast<unsigned int>(BLVLINHH_W31),
                           "WE", static_cast<unsigned int>(BLVLINHH_W29), static_cast<unsigned int>(BLVLINHH_W29),
                           "WE", static_cast<unsigned int>(BLVLINHH_W27), static_cast<unsigned int>(BLVLINHH_W27),
                           "WE", static_cast<unsigned int>(BLVLINHH_W25), static_cast<unsigned int>(BLVLINHH_W25),
                           "WE", static_cast<unsigned int>(BLVLINHH_W23), static_cast<unsigned int>(BLVLINHH_W23),
                           "WE", static_cast<unsigned int>(BLVLINHH_W21), static_cast<unsigned int>(BLVLINHH_W21),
                           "WE", static_cast<unsigned int>(BLVLINHH_W19), static_cast<unsigned int>(BLVLINHH_W19),
                           "WE", static_cast<unsigned int>(BLVLINHH_W17), static_cast<unsigned int>(BLVLINHH_W17),
                           "WE", static_cast<unsigned int>(BLVLINHH_W15), static_cast<unsigned int>(BLVLINHH_W15),
                           "WE", static_cast<unsigned int>(BLVLINHH_W13), static_cast<unsigned int>(BLVLINHH_W13),
                           "WE", static_cast<unsigned int>(BLVLINHH_W11), static_cast<unsigned int>(BLVLINHH_W11),
                           "WE", static_cast<unsigned int>(BLVLINHH_W9), static_cast<unsigned int>(BLVLINHH_W9),
                           "WE", static_cast<unsigned int>(BLVLINHH_W7), static_cast<unsigned int>(BLVLINHH_W7),
                           "WE", static_cast<unsigned int>(BLVLINHH_W5), static_cast<unsigned int>(BLVLINHH_W5),
                           "WE", static_cast<unsigned int>(BLVLINHH_W3), static_cast<unsigned int>(BLVLINHH_W3),
                           "WE", static_cast<unsigned int>(BLVLINHH_W1), static_cast<unsigned int>(BLVLINHH_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BLVLINHL", BLVLINHL, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BLVLINHL_W31), static_cast<unsigned int>(BLVLINHL_W31),
                           "WE", static_cast<unsigned int>(BLVLINHL_W29), static_cast<unsigned int>(BLVLINHL_W29),
                           "WE", static_cast<unsigned int>(BLVLINHL_W27), static_cast<unsigned int>(BLVLINHL_W27),
                           "WE", static_cast<unsigned int>(BLVLINHL_W25), static_cast<unsigned int>(BLVLINHL_W25),
                           "WE", static_cast<unsigned int>(BLVLINHL_W23), static_cast<unsigned int>(BLVLINHL_W23),
                           "WE", static_cast<unsigned int>(BLVLINHL_W21), static_cast<unsigned int>(BLVLINHL_W21),
                           "WE", static_cast<unsigned int>(BLVLINHL_W19), static_cast<unsigned int>(BLVLINHL_W19),
                           "WE", static_cast<unsigned int>(BLVLINHL_W17), static_cast<unsigned int>(BLVLINHL_W17),
                           "WE", static_cast<unsigned int>(BLVLINHL_W15), static_cast<unsigned int>(BLVLINHL_W15),
                           "WE", static_cast<unsigned int>(BLVLINHL_W13), static_cast<unsigned int>(BLVLINHL_W13),
                           "WE", static_cast<unsigned int>(BLVLINHL_W11), static_cast<unsigned int>(BLVLINHL_W11),
                           "WE", static_cast<unsigned int>(BLVLINHL_W9), static_cast<unsigned int>(BLVLINHL_W9),
                           "WE", static_cast<unsigned int>(BLVLINHL_W7), static_cast<unsigned int>(BLVLINHL_W7),
                           "WE", static_cast<unsigned int>(BLVLINHL_W5), static_cast<unsigned int>(BLVLINHL_W5),
                           "WE", static_cast<unsigned int>(BLVLINHL_W3), static_cast<unsigned int>(BLVLINHL_W3),
                           "WE", static_cast<unsigned int>(BLVLINHL_W1), static_cast<unsigned int>(BLVLINHL_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPECALSEL", BPECALSEL, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPECALSEL_W5), static_cast<unsigned int>(BPECALSEL_W5), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPEINH", BPEINH, 0, 0x3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPEINH_W1), static_cast<unsigned int>(BPEINH_W1),
                           "W", static_cast<unsigned int>(BPEINH_LI), static_cast<unsigned int>(BPEINH_LI), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPEST", BPEST, 0, 0x3000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPEST_W13), static_cast<unsigned int>(BPEST_W13), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPESWINGIX", BPESWINGIX, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("BPMUACALCM", BPMUACALCM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUACALG", BPMUACALG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUACALO", BPMUACALO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUADC", BPMUADC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUCFG", BPMUCFG, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUCFG_W15), static_cast<unsigned int>(BPMUCFG_W15),
                           "WE", static_cast<unsigned int>(BPMUCFG_W13), static_cast<unsigned int>(BPMUCFG_W13),
                           "WE", static_cast<unsigned int>(BPMUCFG_W11), static_cast<unsigned int>(BPMUCFG_W11),
                           "WE", static_cast<unsigned int>(BPMUCFG_W9), static_cast<unsigned int>(BPMUCFG_W9),
                           "WE", static_cast<unsigned int>(BPMUCFG_W7), static_cast<unsigned int>(BPMUCFG_W7),
                           "WE", static_cast<unsigned int>(BPMUCFG_W5), static_cast<unsigned int>(BPMUCFG_W5),
                           "WE", static_cast<unsigned int>(BPMUCFG_W3), static_cast<unsigned int>(BPMUCFG_W3),
                           "WE", static_cast<unsigned int>(BPMUCFG_W1), static_cast<unsigned int>(BPMUCFG_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUCHCALG", BPMUCHCALG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUCHCALO", BPMUCHCALO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUCHDIAG", BPMUCHDIAG, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUCHDIAG_W12), static_cast<unsigned int>(BPMUCHDIAG_W12),
                           "WE", static_cast<unsigned int>(BPMUCHDIAG_W10), static_cast<unsigned int>(BPMUCHDIAG_W10),
                           "WE", static_cast<unsigned int>(BPMUCHDIAG_W6), static_cast<unsigned int>(BPMUCHDIAG_W6),
                           "WE", static_cast<unsigned int>(BPMUCHDIAG_W4), static_cast<unsigned int>(BPMUCHDIAG_W4), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUCLCALG", BPMUCLCALG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUCLCALO", BPMUCLCALO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUDIAG", BPMUDIAG, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUDIAG_W3), static_cast<unsigned int>(BPMUDIAG_W3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUDRVCFG", BPMUDRVCFG, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUDRVCFG_W14), static_cast<unsigned int>(BPMUDRVCFG_W14),
                           "WE", static_cast<unsigned int>(BPMUDRVCFG_W11), static_cast<unsigned int>(BPMUDRVCFG_W11),
                           "WE", static_cast<unsigned int>(BPMUDRVCFG_W7), static_cast<unsigned int>(BPMUDRVCFG_W7),
                           "WE", static_cast<unsigned int>(BPMUDRVCFG_W4), static_cast<unsigned int>(BPMUDRVCFG_W4),
                           "WE", static_cast<unsigned int>(BPMUDRVCFG_W1), static_cast<unsigned int>(BPMUDRVCFG_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUDRVEN", BPMUDRVEN, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BPMUFCALG", BPMUFCALG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUFCALO", BPMUFCALO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUFSCOMP", BPMUFSCOMP, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUFSCOMP_W12), static_cast<unsigned int>(BPMUFSCOMP_W12),
                           "WE", static_cast<unsigned int>(BPMUFSCOMP_W10), static_cast<unsigned int>(BPMUFSCOMP_W10),
                           "WE", static_cast<unsigned int>(BPMUFSCOMP_W6), static_cast<unsigned int>(BPMUFSCOMP_W6),
                           "WE", static_cast<unsigned int>(BPMUFSCOMP_W4), static_cast<unsigned int>(BPMUFSCOMP_W4),
                           "WE", static_cast<unsigned int>(BPMUFSCOMP_W2), static_cast<unsigned int>(BPMUFSCOMP_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUICH", BPMUICH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUICHCR", BPMUICHCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUICL", BPMUICL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUICLCR", BPMUICLCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUID", BPMUID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BPMUIF", BPMUIF, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUIFCR", BPMUIFCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUIRANGE", BPMUIRANGE, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUIRANGE_W8), static_cast<unsigned int>(BPMUIRANGE_W8), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUMD", BPMUMD, 0, 0xc000067f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUMD_W31), static_cast<unsigned int>(BPMUMD_W31),
                           "WE", static_cast<unsigned int>(BPMUMD_W10), static_cast<unsigned int>(BPMUMD_W10),
                           "WE", static_cast<unsigned int>(BPMUMD_W6), static_cast<unsigned int>(BPMUMD_W6),
                           "WE", static_cast<unsigned int>(BPMUMD_W4), static_cast<unsigned int>(BPMUMD_W4),
                           "WE", static_cast<unsigned int>(BPMUMD_W1), static_cast<unsigned int>(BPMUMD_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUMDCAL", BPMUMDCAL, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUMDCAL_W11), static_cast<unsigned int>(BPMUMDCAL_W11),
                           "WE", static_cast<unsigned int>(BPMUMDCAL_W8), static_cast<unsigned int>(BPMUMDCAL_W8),
                           "WE", static_cast<unsigned int>(BPMUMDCAL_W4), static_cast<unsigned int>(BPMUMDCAL_W4), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUMON", BPMUMON, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUMON_W15), static_cast<unsigned int>(BPMUMON_W15),
                           "WE", static_cast<unsigned int>(BPMUMON_W12), static_cast<unsigned int>(BPMUMON_W12),
                           "WE", static_cast<unsigned int>(BPMUMON_W10), static_cast<unsigned int>(BPMUMON_W10),
                           "WE", static_cast<unsigned int>(BPMUMON_W8), static_cast<unsigned int>(BPMUMON_W8),
                           "WE", static_cast<unsigned int>(BPMUMON_W5), static_cast<unsigned int>(BPMUMON_W5),
                           "WE", static_cast<unsigned int>(BPMUMON_W3), static_cast<unsigned int>(BPMUMON_W3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUPWRDN", BPMUPWRDN, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUPWRDN_W9), static_cast<unsigned int>(BPMUPWRDN_W9),
                           "WE", static_cast<unsigned int>(BPMUPWRDN_W6), static_cast<unsigned int>(BPMUPWRDN_W6),
                           "WE", static_cast<unsigned int>(BPMUPWRDN_W2), static_cast<unsigned int>(BPMUPWRDN_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMURESET", BPMURESET, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BPMURESET_RS), static_cast<unsigned int>(BPMURESET_RS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUUDCAL", BPMUUDCAL, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUUDCAL_W12), static_cast<unsigned int>(BPMUUDCAL_W12),
                           "WE", static_cast<unsigned int>(BPMUUDCAL_W6), static_cast<unsigned int>(BPMUUDCAL_W6), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUVCH", BPMUVCH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUVCHCR", BPMUVCHCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUVCL", BPMUVCL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUVCLCR", BPMUVCLCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUVF", BPMUVF, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUVFCR", BPMUVFCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BPMUVRANGE", BPMUVRANGE, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BPMUVRANGE_W13), static_cast<unsigned int>(BPMUVRANGE_W13),
                           "WE", static_cast<unsigned int>(BPMUVRANGE_W11), static_cast<unsigned int>(BPMUVRANGE_W11),
                           "WE", static_cast<unsigned int>(BPMUVRANGE_W8), static_cast<unsigned int>(BPMUVRANGE_W8),
                           "WE", static_cast<unsigned int>(BPMUVRANGE_W5), static_cast<unsigned int>(BPMUVRANGE_W5),
                           "WE", static_cast<unsigned int>(BPMUVRANGE_W2), static_cast<unsigned int>(BPMUVRANGE_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BPMUVTTCR", BPMUVTTCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BRCIDEEPRM", BRCIDEEPRM, 0, 0x7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BRCIDEEPRM_W2), static_cast<unsigned int>(BRCIDEEPRM_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BREFDAC", BREFDAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BREVHS", BREVHS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BRSTCTRL", BRSTCTRL, 0, 0x1f4),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BRSTCTRL_DR), static_cast<unsigned int>(BRSTCTRL_DR),
                           "W", static_cast<unsigned int>(BRSTCTRL_PR), static_cast<unsigned int>(BRSTCTRL_PR),
                           "W", static_cast<unsigned int>(BRSTCTRL_RR), static_cast<unsigned int>(BRSTCTRL_RR),
                           "W", static_cast<unsigned int>(BRSTCTRL_S1), static_cast<unsigned int>(BRSTCTRL_S1),
                           "W", static_cast<unsigned int>(BRSTCTRL_S0), static_cast<unsigned int>(BRSTCTRL_S0),
                           "W", static_cast<unsigned int>(BRSTCTRL_PU), static_cast<unsigned int>(BRSTCTRL_PU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BSWMODE", BSWMODE, 0, 0x3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BSWMODE_W1), static_cast<unsigned int>(BSWMODE_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BVCTRMCAL", BVCTRMCAL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BVCTRMREF", BVCTRMREF, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BVSFTN", BVSFTN, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BVSFTNCAL", BVSFTNCAL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BVSFTP", BVSFTP, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BVSFTPCAL", BVSFTPCAL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CDRLOCKMSK", CDRLOCKMSK, 0, 0x81ff));
            myRegs.add(new XDB::RegisterInfo("CMNCTL0", CMNCTL0, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CMNCTL0_W13), static_cast<unsigned int>(CMNCTL0_W13),
                           "WE", static_cast<unsigned int>(CMNCTL0_W9), static_cast<unsigned int>(CMNCTL0_W9),
                           "WE", static_cast<unsigned int>(CMNCTL0_W7), static_cast<unsigned int>(CMNCTL0_W7),
                           "WE", static_cast<unsigned int>(CMNCTL0_W5), static_cast<unsigned int>(CMNCTL0_W5),
                           "WE", static_cast<unsigned int>(CMNCTL0_W3), static_cast<unsigned int>(CMNCTL0_W3),
                           "WE", static_cast<unsigned int>(CMNCTL0_W1), static_cast<unsigned int>(CMNCTL0_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMNCTL1", CMNCTL1, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CMNCTL1_W9), static_cast<unsigned int>(CMNCTL1_W9),
                           "WE", static_cast<unsigned int>(CMNCTL1_W4), static_cast<unsigned int>(CMNCTL1_W4), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMNCTL2", CMNCTL2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CMNPICTL", CMNPICTL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIAGHI", DIAGHI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIAGLO", DIAGLO, 0, 0xff3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIAGLO_W15), static_cast<unsigned int>(DIAGLO_W15),
                           "WE", static_cast<unsigned int>(DIAGLO_W5), static_cast<unsigned int>(DIAGLO_W5), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IDHI", IDHI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IDLO", IDLO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LANELOOP", LANELOOP, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("LNCDMBIST", LNCDMBIST, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LNCDMBIST_W14), static_cast<unsigned int>(LNCDMBIST_W14),
                           "WE", static_cast<unsigned int>(LNCDMBIST_W10), static_cast<unsigned int>(LNCDMBIST_W10), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LNCTRL0", LNCTRL0, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LNCTRL0_W5), static_cast<unsigned int>(LNCTRL0_W5),
                           "WE", static_cast<unsigned int>(LNCTRL0_W3), static_cast<unsigned int>(LNCTRL0_W3),
                           "WE", static_cast<unsigned int>(LNCTRL0_W1), static_cast<unsigned int>(LNCTRL0_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LNCTRL1", LNCTRL1, 0, 0x3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LNCTRL1_W1), static_cast<unsigned int>(LNCTRL1_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LNPICTRL0", LNPICTRL0, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LNPICTRL0_W11), static_cast<unsigned int>(LNPICTRL0_W11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LNPICTRL1", LNPICTRL1, 0, 0xcf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LNPICTRL1_W7), static_cast<unsigned int>(LNPICTRL1_W7),
                           "WE", static_cast<unsigned int>(LNPICTRL1_W3), static_cast<unsigned int>(LNPICTRL1_W3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LNPICTRL2", LNPICTRL2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LNPICTRL3", LNPICTRL3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LNPWRMGMT", LNPWRMGMT, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("LNRXCTL0", LNRXCTL0, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LNRXCTL0_W4), static_cast<unsigned int>(LNRXCTL0_W4),
                           "WE", static_cast<unsigned int>(LNRXCTL0_W2), static_cast<unsigned int>(LNRXCTL0_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LNRXCTL1", LNRXCTL1, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LNRXCTL1_W12), static_cast<unsigned int>(LNRXCTL1_W12),
                           "WE", static_cast<unsigned int>(LNRXCTL1_W9), static_cast<unsigned int>(LNRXCTL1_W9), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LNSDBIST", LNSDBIST, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("LNSEL", LNSEL, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("LNTXCTL0", LNTXCTL0, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LNTXCTL0_W13), static_cast<unsigned int>(LNTXCTL0_W13),
                           "WE", static_cast<unsigned int>(LNTXCTL0_W11), static_cast<unsigned int>(LNTXCTL0_W11),
                           "WE", static_cast<unsigned int>(LNTXCTL0_W9), static_cast<unsigned int>(LNTXCTL0_W9),
                           "WE", static_cast<unsigned int>(LNTXCTL0_W3), static_cast<unsigned int>(LNTXCTL0_W3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LOIBCSR", LOIBCSR, 0, 0xb9));
            myRegs.add(new XDB::RegisterInfo("LOID", LOID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LOLBDLY", LOLBDLY, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("LOOVCSR", LOOVCSR, 0, 0x6),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(LOOVCSR_FLAG_RST), static_cast<unsigned int>(LOOVCSR_FLAG_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LORST", LORST, 0, 0xb),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(LORST_PR), static_cast<unsigned int>(LORST_PR),
                           "W", static_cast<unsigned int>(LORST_JR), static_cast<unsigned int>(LORST_JR),
                           "W", static_cast<unsigned int>(LORST_OR), static_cast<unsigned int>(LORST_OR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LORXCSR", LORXCSR, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LORXCSR_W1), static_cast<unsigned int>(LORXCSR_W1),
                           "WE", static_cast<unsigned int>(LORXCSR_W3), static_cast<unsigned int>(LORXCSR_W3),
                           "WE", static_cast<unsigned int>(LORXCSR_W7), static_cast<unsigned int>(LORXCSR_W7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LORXEQHYS", LORXEQHYS, 0, 0x3b),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LORXEQHYS_W3), static_cast<unsigned int>(LORXEQHYS_W3),
                           "WE", static_cast<unsigned int>(LORXEQHYS_W5), static_cast<unsigned int>(LORXEQHYS_W5), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LORXMD", LORXMD, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("LORXOUTCTL", LORXOUTCTL, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("LOTXIPK", LOTXIPK, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LOTXIPK_W5), static_cast<unsigned int>(LOTXIPK_W5),
                           "WE", static_cast<unsigned int>(LOTXIPK_W7), static_cast<unsigned int>(LOTXIPK_W7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LOTXPRPKSD", LOTXPRPKSD, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("LOTXPRPKSI", LOTXPRPKSI, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("LOTXSCPKTI", LOTXSCPKTI, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("LOTXSCPKV", LOTXSCPKV, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("LVDS1RCAL", LVDS1RCAL, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LVDS1RCAL_W8), static_cast<unsigned int>(LVDS1RCAL_W8),
                           "WE", static_cast<unsigned int>(LVDS1RCAL_W6), static_cast<unsigned int>(LVDS1RCAL_W6),
                           "WE", static_cast<unsigned int>(LVDS1RCAL_W4), static_cast<unsigned int>(LVDS1RCAL_W4), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LVDS2RCAL", LVDS2RCAL, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LVDS2RCAL_W8), static_cast<unsigned int>(LVDS2RCAL_W8),
                           "WE", static_cast<unsigned int>(LVDS2RCAL_W6), static_cast<unsigned int>(LVDS2RCAL_W6),
                           "WE", static_cast<unsigned int>(LVDS2RCAL_W4), static_cast<unsigned int>(LVDS2RCAL_W4), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MASTERSEL", MASTERSEL, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("MDHI", MDHI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MDLO", MDLO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MNSNCONPHI", MNSNCONPHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("MNSNCONPLO", MNSNCONPLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MNSNCOSHI", MNSNCOSHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("MNSNCOSLO", MNSNCOSLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MNSNCPERHI", MNSNCPERHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("MNSNCPERLO", MNSNCPERLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MNSNCPHOHI", MNSNCPHOHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("MNSNCPHOLO", MNSNCPHOLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("POWERMGMT", POWERMGMT, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("PROTOCLHI", PROTOCLHI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PROTOCLLO", PROTOCLLO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RXMN0OSHI", RXMN0OSHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("RXMN0OSLO", RXMN0OSLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RXMN0PERHI", RXMN0PERHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("RXMN0PERLO", RXMN0PERLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RXMN0PHHI", RXMN0PHHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("RXMN0PHLO", RXMN0PHLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RXMN1OSHI", RXMN1OSHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("RXMN1OSLO", RXMN1OSLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RXMN1PERHI", RXMN1PERHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("RXMN1PERLO", RXMN1PERLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RXMN1PHHI", RXMN1PHHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("RXMN1PHLO", RXMN1PHLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("S10P10PNAD", S10P10PNAD, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("S10P10PNDA", S10P10PNDA, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("S10PN10PAD", S10PN10PAD, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("S10PN10PDA", S10PN10PDA, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("SACQCNT", SACQCNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SACQFLCNT", SACQFLCNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SACQSA", SACQSA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SACQSZE", SACQSZE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SCLOCKCSR", SCLOCKCSR, 0, 0x16f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SCLOCKCSR_LR), static_cast<unsigned int>(SCLOCKCSR_LR),
                           "WE", static_cast<unsigned int>(SCLOCKCSR_W6), static_cast<unsigned int>(SCLOCKCSR_W6),
                           "WE", static_cast<unsigned int>(SCLOCKCSR_W3), static_cast<unsigned int>(SCLOCKCSR_W3),
                           "WE", static_cast<unsigned int>(SCLOCKCSR_W1), static_cast<unsigned int>(SCLOCKCSR_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SCMPCHMSK", SCMPCHMSK, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SCMPCHMSK_W7), static_cast<unsigned int>(SCMPCHMSK_W7),
                           "WE", static_cast<unsigned int>(SCMPCHMSK_W5), static_cast<unsigned int>(SCMPCHMSK_W5),
                           "WE", static_cast<unsigned int>(SCMPCHMSK_W3), static_cast<unsigned int>(SCMPCHMSK_W3),
                           "WE", static_cast<unsigned int>(SCMPCHMSK_W1), static_cast<unsigned int>(SCMPCHMSK_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SCMPCNT", SCMPCNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SCMPFLCNT", SCMPFLCNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SCPUCSR", SCPUCSR, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SCPUCSR_W5), static_cast<unsigned int>(SCPUCSR_W5),
                           "WE", static_cast<unsigned int>(SCPUCSR_W3), static_cast<unsigned int>(SCPUCSR_W3),
                           "WE", static_cast<unsigned int>(SCPUCSR_W1), static_cast<unsigned int>(SCPUCSR_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SDCMCSR", SDCMCSR, 0, 0x3ff3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SDCMCSR_W21), static_cast<unsigned int>(SDCMCSR_W21),
                           "WE", static_cast<unsigned int>(SDCMCSR_W9), static_cast<unsigned int>(SDCMCSR_W9), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SDCMST", SDCMST, 0, 0x6db6),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SDCMST_W14), static_cast<unsigned int>(SDCMST_W14),
                           "WE", static_cast<unsigned int>(SDCMST_W11), static_cast<unsigned int>(SDCMST_W11),
                           "WE", static_cast<unsigned int>(SDCMST_W8), static_cast<unsigned int>(SDCMST_W8),
                           "WE", static_cast<unsigned int>(SDCMST_W5), static_cast<unsigned int>(SDCMST_W5),
                           "WE", static_cast<unsigned int>(SDCMST_W2), static_cast<unsigned int>(SDCMST_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SDCRHCR", SDCRHCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SDCRHCRDN", SDCRHCRDN, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SDCRHCRUP", SDCRHCRUP, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SDIAG", SDIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SDLOGCTL", SDLOGCTL, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SDLOGCTL_W31), static_cast<unsigned int>(SDLOGCTL_W31),
                           "WE", static_cast<unsigned int>(SDLOGCTL_W3), static_cast<unsigned int>(SDLOGCTL_W3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SDLOGDA0", SDLOGDA0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SDLOGDA1", SDLOGDA1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SDLOGDA2", SDLOGDA2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SDLOGDA3", SDLOGDA3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SDLOGDA4", SDLOGDA4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SDLOGIX", SDLOGIX, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("SDONEST", SDONEST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SDRCAL", SDRCAL, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SDRCAL_W6), static_cast<unsigned int>(SDRCAL_W6),
                           "WE", static_cast<unsigned int>(SDRCAL_W4), static_cast<unsigned int>(SDRCAL_W4),
                           "WE", static_cast<unsigned int>(SDRCAL_W2), static_cast<unsigned int>(SDRCAL_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SDRHCR", SDRHCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SDRSCR", SDRSCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SDVCAL", SDVCAL, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SDVCAL_W8), static_cast<unsigned int>(SDVCAL_W8),
                           "WE", static_cast<unsigned int>(SDVCAL_W6), static_cast<unsigned int>(SDVCAL_W6),
                           "WE", static_cast<unsigned int>(SDVCAL_W4), static_cast<unsigned int>(SDVCAL_W4), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEMCTL", SEMCTL, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SEMCTL_W9), static_cast<unsigned int>(SEMCTL_W9),
                           "WE", static_cast<unsigned int>(SEMCTL_W6), static_cast<unsigned int>(SEMCTL_W6),
                           "WE", static_cast<unsigned int>(SEMCTL_W4), static_cast<unsigned int>(SEMCTL_W4),
                           "WE", static_cast<unsigned int>(SEMCTL_W1), static_cast<unsigned int>(SEMCTL_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEMFLCDA", SEMFLCDA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEMFLCIX", SEMFLCIX, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("SEMFLST", SEMFLST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEMLOGDA", SEMLOGDA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEMLOGIX", SEMLOGIX, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("SEMSTB0", SEMSTB0, 0, 0x3fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SEMSTB0_W21), static_cast<unsigned int>(SEMSTB0_W21),
                           "WE", static_cast<unsigned int>(SEMSTB0_W10), static_cast<unsigned int>(SEMSTB0_W10), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEMSTB1", SEMSTB1, 0, 0x3fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SEMSTB1_W21), static_cast<unsigned int>(SEMSTB1_W21),
                           "WE", static_cast<unsigned int>(SEMSTB1_W10), static_cast<unsigned int>(SEMSTB1_W10), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SERRORST", SERRORST, 0, 0x180000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SERRORST_W20), static_cast<unsigned int>(SERRORST_W20), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SFIRSTFL0", SFIRSTFL0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SFIRSTFL1", SFIRSTFL1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SFLCOUNT", SFLCOUNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SFPGAREV", SFPGAREV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SIGDETMSK", SIGDETMSK, 0, 0x81ff));
            myRegs.add(new XDB::RegisterInfo("SJITTERCSR", SJITTERCSR, 0, 0x1efffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SJITTERCSR_W24), static_cast<unsigned int>(SJITTERCSR_W24),
                           "W", static_cast<unsigned int>(SJITTERCSR_DU), static_cast<unsigned int>(SJITTERCSR_DU),
                           "W", static_cast<unsigned int>(SJITTERCSR_DN), static_cast<unsigned int>(SJITTERCSR_DN),
                           "WE", static_cast<unsigned int>(SJITTERCSR_W19), static_cast<unsigned int>(SJITTERCSR_W19),
                           "WE", static_cast<unsigned int>(SJITTERCSR_W17), static_cast<unsigned int>(SJITTERCSR_W17),
                           "WE", static_cast<unsigned int>(SJITTERCSR_W15), static_cast<unsigned int>(SJITTERCSR_W15),
                           "WE", static_cast<unsigned int>(SJITTERCSR_W13), static_cast<unsigned int>(SJITTERCSR_W13), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SJITTERDA", SJITTERDA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SJITTERIX", SJITTERIX, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("SLAPPHASE", SLAPPHASE, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("SLAPVBGCR", SLAPVBGCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLNCHCTL", SLNCHCTL, 0, 0x3ff73ff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLNCHCTL_W29), static_cast<unsigned int>(SLNCHCTL_W29),
                           "WE", static_cast<unsigned int>(SLNCHCTL_W27), static_cast<unsigned int>(SLNCHCTL_W27),
                           "WE", static_cast<unsigned int>(SLNCHCTL_W25), static_cast<unsigned int>(SLNCHCTL_W25),
                           "WE", static_cast<unsigned int>(SLNCHCTL_W23), static_cast<unsigned int>(SLNCHCTL_W23),
                           "WE", static_cast<unsigned int>(SLNCHCTL_W21), static_cast<unsigned int>(SLNCHCTL_W21),
                           "W", static_cast<unsigned int>(SLNCHCTL_HA), static_cast<unsigned int>(SLNCHCTL_HA),
                           "W", static_cast<unsigned int>(SLNCHCTL_RK), static_cast<unsigned int>(SLNCHCTL_RK),
                           "W", static_cast<unsigned int>(SLNCHCTL_RC), static_cast<unsigned int>(SLNCHCTL_RC),
                           "WE", static_cast<unsigned int>(SLNCHCTL_W13), static_cast<unsigned int>(SLNCHCTL_W13),
                           "WE", static_cast<unsigned int>(SLNCHCTL_W11), static_cast<unsigned int>(SLNCHCTL_W11),
                           "WE", static_cast<unsigned int>(SLNCHCTL_W9), static_cast<unsigned int>(SLNCHCTL_W9),
                           "WE", static_cast<unsigned int>(SLNCHCTL_W7), static_cast<unsigned int>(SLNCHCTL_W7),
                           "WE", static_cast<unsigned int>(SLNCHCTL_W5), static_cast<unsigned int>(SLNCHCTL_W5),
                           "W", static_cast<unsigned int>(SLNCHCTL_HA_1), static_cast<unsigned int>(SLNCHCTL_HA_1),
                           "W", static_cast<unsigned int>(SLNCHCTL_TK), static_cast<unsigned int>(SLNCHCTL_TK),
                           "W", static_cast<unsigned int>(SLNCHCTL_TC), static_cast<unsigned int>(SLNCHCTL_TC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLVDSIAD", SLVDSIAD, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("SLVDSIDA", SLVDSIDA, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("SLVDSIDLY", SLVDSIDLY, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLVDSIDLY_W13), static_cast<unsigned int>(SLVDSIDLY_W13),
                           "WE", static_cast<unsigned int>(SLVDSIDLY_W6), static_cast<unsigned int>(SLVDSIDLY_W6), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLVLCTRL", SLVLCTRL, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLVLCTRL_W3), static_cast<unsigned int>(SLVLCTRL_W3),
                           "WE", static_cast<unsigned int>(SLVLCTRL_W1), static_cast<unsigned int>(SLVLCTRL_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SMCHFNDCTL", SMCHFNDCTL, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SMCHFNDCTL_W7), static_cast<unsigned int>(SMCHFNDCTL_W7),
                           "WE", static_cast<unsigned int>(SMCHFNDCTL_W5), static_cast<unsigned int>(SMCHFNDCTL_W5), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SMCHFNDD0", SMCHFNDD0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SMCHFNDD1", SMCHFNDD1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SMCHFNDD2", SMCHFNDD2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SMCHKEY0A", SMCHKEY0A, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHKEY0B", SMCHKEY0B, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHKEY1A", SMCHKEY1A, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHKEY1B", SMCHKEY1B, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHKEY2A", SMCHKEY2A, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHKEY2B", SMCHKEY2B, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHKEY3A", SMCHKEY3A, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHKEY3B", SMCHKEY3B, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHMSK0A", SMCHMSK0A, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHMSK0B", SMCHMSK0B, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHMSK1A", SMCHMSK1A, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHMSK1B", SMCHMSK1B, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHMSK2A", SMCHMSK2A, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHMSK2B", SMCHMSK2B, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHMSK3A", SMCHMSK3A, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHMSK3B", SMCHMSK3B, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("SMCHSCHTO", SMCHSCHTO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SOOBDLY", SOOBDLY, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("SPLOGCTL", SPLOGCTL, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPLOGCTL_W31), static_cast<unsigned int>(SPLOGCTL_W31),
                           "WE", static_cast<unsigned int>(SPLOGCTL_W2), static_cast<unsigned int>(SPLOGCTL_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPLOGDA0", SPLOGDA0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPLOGDA1", SPLOGDA1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPLOGDA2", SPLOGDA2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPLOGIX", SPLOGIX, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("SREFDACCR", SREFDACCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SRESET", SRESET, 0, 0x1b),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SRESET_SR), static_cast<unsigned int>(SRESET_SR),
                           "W", static_cast<unsigned int>(SRESET_EM), static_cast<unsigned int>(SRESET_EM),
                           "W", static_cast<unsigned int>(SRESET_RP), static_cast<unsigned int>(SRESET_RP),
                           "W", static_cast<unsigned int>(SRESET_TP), static_cast<unsigned int>(SRESET_TP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SRREPDECRT", SRREPDECRT, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SRX40LAT", SRX40LAT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("SRXBRD", SRXBRD, 0, 0x7ff07ff));
            myRegs.add(new XDB::RegisterInfo("SRXBRIX", SRXBRIX, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("SRXBSTCTL", SRXBSTCTL, 0, 0x5fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SRXBSTCTL_EC), static_cast<unsigned int>(SRXBSTCTL_EC),
                           "WE", static_cast<unsigned int>(SRXBSTCTL_W12), static_cast<unsigned int>(SRXBSTCTL_W12),
                           "WE", static_cast<unsigned int>(SRXBSTCTL_W10), static_cast<unsigned int>(SRXBSTCTL_W10), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SRXDPCTL", SRXDPCTL, 0, 0xdffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SRXDPCTL_W19), static_cast<unsigned int>(SRXDPCTL_W19),
                           "WE", static_cast<unsigned int>(SRXDPCTL_W16), static_cast<unsigned int>(SRXDPCTL_W16),
                           "WE", static_cast<unsigned int>(SRXDPCTL_W14), static_cast<unsigned int>(SRXDPCTL_W14),
                           "WE", static_cast<unsigned int>(SRXDPCTL_W12), static_cast<unsigned int>(SRXDPCTL_W12),
                           "WE", static_cast<unsigned int>(SRXDPCTL_W5), static_cast<unsigned int>(SRXDPCTL_W5),
                           "WE", static_cast<unsigned int>(SRXDPCTL_W2), static_cast<unsigned int>(SRXDPCTL_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SRXIDSYM", SRXIDSYM, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("SRXLNCHST", SRXLNCHST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SRXPRBSSD", SRXPRBSSD, 0, 0x7fffffff));
            myRegs.add(new XDB::RegisterInfo("SRXSADA", SRXSADA, 0, 0x3ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SRXSADA_W25), static_cast<unsigned int>(SRXSADA_W25),
                           "WE", static_cast<unsigned int>(SRXSADA_W23), static_cast<unsigned int>(SRXSADA_W23),
                           "WE", static_cast<unsigned int>(SRXSADA_W19), static_cast<unsigned int>(SRXSADA_W19),
                           "WE", static_cast<unsigned int>(SRXSADA_W17), static_cast<unsigned int>(SRXSADA_W17),
                           "WE", static_cast<unsigned int>(SRXSADA_W15), static_cast<unsigned int>(SRXSADA_W15),
                           "WE", static_cast<unsigned int>(SRXSADA_W13), static_cast<unsigned int>(SRXSADA_W13),
                           "WE", static_cast<unsigned int>(SRXSADA_W10), static_cast<unsigned int>(SRXSADA_W10),
                           "WE", static_cast<unsigned int>(SRXSADA_W8), static_cast<unsigned int>(SRXSADA_W8),
                           "WE", static_cast<unsigned int>(SRXSADA_W6), static_cast<unsigned int>(SRXSADA_W6),
                           "WE", static_cast<unsigned int>(SRXSADA_W1), static_cast<unsigned int>(SRXSADA_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SRXSAIX", SRXSAIX, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("SRXSLDA", SRXSLDA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SRXSLIX", SRXSLIX, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("SRXSODA", SRXSODA, 0, 0x3fffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SRXSODA_W29), static_cast<unsigned int>(SRXSODA_W29),
                           "WE", static_cast<unsigned int>(SRXSODA_W12), static_cast<unsigned int>(SRXSODA_W12),
                           "WE", static_cast<unsigned int>(SRXSODA_W10), static_cast<unsigned int>(SRXSODA_W10), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SRXSOIX", SRXSOIX, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("SRXSOSTADR", SRXSOSTADR, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("SRXSPDA", SRXSPDA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SRXSPIX", SRXSPIX, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("SSBCNT", SSBCNT, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("SSCCNTCSR", SSCCNTCSR, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SSCCNTCSR_W14), static_cast<unsigned int>(SSCCNTCSR_W14),
                           "W", static_cast<unsigned int>(SSCCNTCSR_SR), static_cast<unsigned int>(SSCCNTCSR_SR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SSDRAMIDLY", SSDRAMIDLY, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SSDRAMIDLY_W15), static_cast<unsigned int>(SSDRAMIDLY_W15),
                           "WE", static_cast<unsigned int>(SSDRAMIDLY_W7), static_cast<unsigned int>(SSDRAMIDLY_W7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SSDRBCSR", SSDRBCSR, 0, 0x1cf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SSDRBCSR_W8), static_cast<unsigned int>(SSDRBCSR_W8),
                           "W", static_cast<unsigned int>(SSDRBCSR_BS), static_cast<unsigned int>(SSDRBCSR_BS),
                           "WE", static_cast<unsigned int>(SSDRBCSR_W2), static_cast<unsigned int>(SSDRBCSR_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SSDRBEA", SSDRBEA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SSDRBED", SSDRBED, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SSDRBRST", SSDRBRST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SSDRCMPSA", SSDRCMPSA, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("SSDRCSR", SSDRCSR, 0, 0x1e),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SSDRCSR_PR), static_cast<unsigned int>(SSDRCSR_PR),
                           "WE", static_cast<unsigned int>(SSDRCSR_W3), static_cast<unsigned int>(SSDRCSR_W3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SSDRDA", SSDRDA, 0, 0x7ff07ff));
            myRegs.add(new XDB::RegisterInfo("SSDRIX", SSDRIX, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("SSDRTXSA", SSDRTXSA, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("SSUBRT", SSUBRT, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("SSYNCCTL", SSYNCCTL, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("SSYNCFND", SSYNCFND, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SSYNCKEY", SSYNCKEY, 0, 0x3ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SSYNCKEY_W25), static_cast<unsigned int>(SSYNCKEY_W25),
                           "WE", static_cast<unsigned int>(SSYNCKEY_W23), static_cast<unsigned int>(SSYNCKEY_W23),
                           "WE", static_cast<unsigned int>(SSYNCKEY_W21), static_cast<unsigned int>(SSYNCKEY_W21),
                           "WE", static_cast<unsigned int>(SSYNCKEY_W10), static_cast<unsigned int>(SSYNCKEY_W10), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SSYNCMSK", SSYNCMSK, 0, 0x3fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SSYNCMSK_W21), static_cast<unsigned int>(SSYNCMSK_W21),
                           "WE", static_cast<unsigned int>(SSYNCMSK_W10), static_cast<unsigned int>(SSYNCMSK_W10), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STRACKCTL", STRACKCTL, 0, 0xfffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(STRACKCTL_W27), static_cast<unsigned int>(STRACKCTL_W27),
                           "WE", static_cast<unsigned int>(STRACKCTL_W25), static_cast<unsigned int>(STRACKCTL_W25),
                           "WE", static_cast<unsigned int>(STRACKCTL_W12), static_cast<unsigned int>(STRACKCTL_W12), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STRANSCNT", STRANSCNT, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("STREPDECRT", STREPDECRT, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("STRIGCTRL", STRIGCTRL, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(STRIGCTRL_OP), static_cast<unsigned int>(STRIGCTRL_OP),
                           "WE", static_cast<unsigned int>(STRIGCTRL_W7), static_cast<unsigned int>(STRIGCTRL_W7),
                           "WE", static_cast<unsigned int>(STRIGCTRL_W5), static_cast<unsigned int>(STRIGCTRL_W5),
                           "WE", static_cast<unsigned int>(STRIGCTRL_W2), static_cast<unsigned int>(STRIGCTRL_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STX40LAT", STX40LAT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("STX40MPER", STX40MPER, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("STX40PPH", STX40PPH, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("STXBRD", STXBRD, 0, 0x3ff03ff));
            myRegs.add(new XDB::RegisterInfo("STXBRIX", STXBRIX, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("STXBSTCTL", STXBSTCTL, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(STXBSTCTL_W14), static_cast<unsigned int>(STXBSTCTL_W14),
                           "WE", static_cast<unsigned int>(STXBSTCTL_W12), static_cast<unsigned int>(STXBSTCTL_W12),
                           "WE", static_cast<unsigned int>(STXBSTCTL_W10), static_cast<unsigned int>(STXBSTCTL_W10), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STXDPCTL", STXDPCTL, 0, 0x3fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(STXDPCTL_W21), static_cast<unsigned int>(STXDPCTL_W21),
                           "WE", static_cast<unsigned int>(STXDPCTL_W19), static_cast<unsigned int>(STXDPCTL_W19),
                           "W", static_cast<unsigned int>(STXDPCTL_TX), static_cast<unsigned int>(STXDPCTL_TX),
                           "WE", static_cast<unsigned int>(STXDPCTL_W17), static_cast<unsigned int>(STXDPCTL_W17),
                           "WE", static_cast<unsigned int>(STXDPCTL_W15), static_cast<unsigned int>(STXDPCTL_W15),
                           "WE", static_cast<unsigned int>(STXDPCTL_W13), static_cast<unsigned int>(STXDPCTL_W13),
                           "WE", static_cast<unsigned int>(STXDPCTL_W11), static_cast<unsigned int>(STXDPCTL_W11),
                           "WE", static_cast<unsigned int>(STXDPCTL_W4), static_cast<unsigned int>(STXDPCTL_W4),
                           "WE", static_cast<unsigned int>(STXDPCTL_W2), static_cast<unsigned int>(STXDPCTL_W2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STXDSRCDA", STXDSRCDA, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("STXDSRCIX", STXDSRCIX, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("STXIDSYM", STXIDSYM, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("STXLNCHST", STXLNCHST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STXPRBSSD", STXPRBSSD, 0, 0x7fffffff));
            myRegs.add(new XDB::RegisterInfo("STXSADA", STXSADA, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(STXSADA_W12), static_cast<unsigned int>(STXSADA_W12),
                           "WE", static_cast<unsigned int>(STXSADA_W10), static_cast<unsigned int>(STXSADA_W10),
                           "WE", static_cast<unsigned int>(STXSADA_W8), static_cast<unsigned int>(STXSADA_W8),
                           "WE", static_cast<unsigned int>(STXSADA_W6), static_cast<unsigned int>(STXSADA_W6),
                           "WE", static_cast<unsigned int>(STXSADA_W1), static_cast<unsigned int>(STXSADA_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STXSAIX", STXSAIX, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("STXSLDA", STXSLDA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("STXSLIX", STXSLIX, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("STXSODA", STXSODA, 0, 0x3fffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(STXSODA_W29), static_cast<unsigned int>(STXSODA_W29),
                           "WE", static_cast<unsigned int>(STXSODA_W12), static_cast<unsigned int>(STXSODA_W12),
                           "WE", static_cast<unsigned int>(STXSODA_W10), static_cast<unsigned int>(STXSODA_W10), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STXSOIX", STXSOIX, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("STXSOSTADR", STXSOSTADR, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("STXSPDA", STXSPDA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("STXSPIX", STXSPIX, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("SVCTRMCR", SVCTRMCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SVSFTNCR", SVSFTNCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SVSFTPCR", SVSFTPCR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SYNTHCTRL", SYNTHCTRL, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SYNTHCTRL_W7), static_cast<unsigned int>(SYNTHCTRL_W7),
                           "WE", static_cast<unsigned int>(SYNTHCTRL_W3), static_cast<unsigned int>(SYNTHCTRL_W3),
                           "WE", static_cast<unsigned int>(SYNTHCTRL_W1), static_cast<unsigned int>(SYNTHCTRL_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SYNTHFREQ", SYNTHFREQ, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SYNTHFREQ_W14), static_cast<unsigned int>(SYNTHFREQ_W14),
                           "WE", static_cast<unsigned int>(SYNTHFREQ_W12), static_cast<unsigned int>(SYNTHFREQ_W12),
                           "WE", static_cast<unsigned int>(SYNTHFREQ_W7), static_cast<unsigned int>(SYNTHFREQ_W7),
                           "WE", static_cast<unsigned int>(SYNTHFREQ_W5), static_cast<unsigned int>(SYNTHFREQ_W5), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SYNTHMNHI", SYNTHMNHI, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SYNTHMNLO", SYNTHMNLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SYNTHOS", SYNTHOS, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TXMNOSHI", TXMNOSHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TXMNOSLO", TXMNOSLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TXMNPERHI", TXMNPERHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TXMNPERLO", TXMNPERLO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TXMNPHHI", TXMNPHHI, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TXMNPHLO", TXMNPHLO, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End FX1

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        FX1::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace HSIO_HUGE
  } // namespace PHX_HSIO
} // namespace LTXC

#endif   // end of file
