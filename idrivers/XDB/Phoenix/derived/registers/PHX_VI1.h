#if !defined(_PHX_VI1x_H_)
#define _PHX_VI1x_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_VI1x {
    namespace SEG0 {
      namespace CPID { 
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
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_POA_STATUS = 0xff0000;
        constexpr   int SEG0_STATL_POA_STATUS_OFFSET = 16;
        constexpr   int SEG0_STATL_POA_STATUS_RESET = 0x40;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_PTP_STATUS = 0xff00;
        constexpr   int SEG0_STATL_PTP_STATUS_OFFSET = 8;
        constexpr   int SEG0_STATL_PTP_STATUS_RESET = 0x40;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_WCHDOG = 0x4;
        constexpr   int SEG0_STATL_WCHDOG_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_TIMEOUT_STATUS = 0x2;
        constexpr   int SEG0_STATL_TIMEOUT_STATUS_OFFSET = 1;
        constexpr   int SEG0_STATL_TIMEOUT_STATUS_RESET = 0x0;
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
        constexpr   XDB::REG_MASK_TYPE CKR_RST_SDR_RST = 0x4;
        constexpr   int CKR_RST_SDR_RST_OFFSET = 2;
        constexpr   int CKR_RST_SDR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_LCL_RST = 0x2;
        constexpr   int CKR_RST_LCL_RST_OFFSET = 1;
        constexpr   int CKR_RST_LCL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_GLBL_RST = 0x1;
        constexpr   int CKR_RST_GLBL_RST_OFFSET = 0;
        constexpr   int CKR_RST_GLBL_RST_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::VTP
        constexpr  XDB::REG_ADDR_TYPE VTP = 0x1c;
        constexpr   XDB::REG_MASK_TYPE VTP_SEL_WE = 0x8;
        constexpr   int VTP_SEL_WE_OFFSET = 3;
        constexpr   int VTP_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VTP_SEL = 0x4;
        constexpr   int VTP_SEL_OFFSET = 2;
        constexpr   int VTP_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VTP_SET_WE = 0x2;
        constexpr   int VTP_SET_WE_OFFSET = 1;
        constexpr   int VTP_SET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VTP_SET = 0x1;
        constexpr   int VTP_SET_OFFSET = 0;
        constexpr   int VTP_SET_RESET = 0x0;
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
        // Definitions for CPI_Seg0_Page01::MSI_ADDR
        constexpr  XDB::REG_ADDR_TYPE MSI_ADDR = 0x150;
        constexpr   XDB::REG_MASK_TYPE MSI_ADDR_ADDR = 0xffffffff;
        constexpr   int MSI_ADDR_ADDR_OFFSET = 0;
        constexpr   int MSI_ADDR_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::MSI_DATA
        constexpr  XDB::REG_ADDR_TYPE MSI_DATA = 0x154;
        constexpr   XDB::REG_MASK_TYPE MSI_DATA_DATA = 0xffffffff;
        constexpr   int MSI_DATA_DATA_OFFSET = 0;
        constexpr   int MSI_DATA_DATA_RESET = 0x0;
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
      // End Module CPI_Seg0_Event
      // Begin Module CPI_Seg0_Debug
        // Definitions for CPI_Seg0_Debug::PTP_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_CSR = 0x300;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CSR_BAR_MSK_WE = 0x80000000;
        constexpr   int PTP_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        constexpr   int PTP_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CSR_BAR_MSK = 0x6000000;
        constexpr   int PTP_LOG_CSR_BAR_MSK_OFFSET = 25;
        constexpr   int PTP_LOG_CSR_BAR_MSK_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int PTP_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int PTP_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CSR_BAR_CMP = 0xc0000;
        constexpr   int PTP_LOG_CSR_BAR_CMP_OFFSET = 18;
        constexpr   int PTP_LOG_CSR_BAR_CMP_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int PTP_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int PTP_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int PTP_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int PTP_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int PTP_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int PTP_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CSR_GBL = 0x8;
        constexpr   int PTP_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int PTP_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CSR_SEL = 0x4;
        constexpr   int PTP_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int PTP_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CSR_EN_WE = 0x2;
        constexpr   int PTP_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int PTP_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CSR_EN = 0x1;
        constexpr   int PTP_LOG_CSR_EN_OFFSET = 0;
        constexpr   int PTP_LOG_CSR_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::PTP_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_FILT = 0x304;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_FILT_BAR_WE = 0x8000;
        constexpr   int PTP_LOG_FILT_BAR_WE_OFFSET = 15;
        constexpr   int PTP_LOG_FILT_BAR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_FILT_BAR = 0x600;
        constexpr   int PTP_LOG_FILT_BAR_OFFSET = 9;
        constexpr   int PTP_LOG_FILT_BAR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int PTP_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int PTP_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_FILT_MW32_EN = 0x8;
        constexpr   int PTP_LOG_FILT_MW32_EN_OFFSET = 3;
        constexpr   int PTP_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_FILT_MR32_EN = 0x4;
        constexpr   int PTP_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int PTP_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_FILT_EN_WE = 0x2;
        constexpr   int PTP_LOG_FILT_EN_WE_OFFSET = 1;
        constexpr   int PTP_LOG_FILT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_FILT_EN = 0x1;
        constexpr   int PTP_LOG_FILT_EN_OFFSET = 0;
        constexpr   int PTP_LOG_FILT_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::PTP_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_CMP0 = 0x308;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CMP0_TPD0_CMP = 0xffffffff;
        constexpr   int PTP_LOG_CMP0_TPD0_CMP_OFFSET = 0;
        constexpr   int PTP_LOG_CMP0_TPD0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::PTP_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_CMP1 = 0x30c;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CMP1_CMD0_CMP = 0xf;
        constexpr   int PTP_LOG_CMP1_CMD0_CMP_OFFSET = 0;
        constexpr   int PTP_LOG_CMP1_CMD0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::PTP_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_CMP2 = 0x310;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CMP2_TPD1_CMP = 0xffffffff;
        constexpr   int PTP_LOG_CMP2_TPD1_CMP_OFFSET = 0;
        constexpr   int PTP_LOG_CMP2_TPD1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::PTP_LOG_CMP3
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_CMP3 = 0x314;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_CMP3_CMD1_CMP = 0xf;
        constexpr   int PTP_LOG_CMP3_CMD1_CMP_OFFSET = 0;
        constexpr   int PTP_LOG_CMP3_CMD1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::PTP_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_MSK0 = 0x318;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_MSK0_TPD0_MSK = 0xffffffff;
        constexpr   int PTP_LOG_MSK0_TPD0_MSK_OFFSET = 0;
        constexpr   int PTP_LOG_MSK0_TPD0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::PTP_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_MSK1 = 0x31c;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_MSK1_CMD0_MSK = 0xf;
        constexpr   int PTP_LOG_MSK1_CMD0_MSK_OFFSET = 0;
        constexpr   int PTP_LOG_MSK1_CMD0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::PTP_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_MSK2 = 0x320;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_MSK2_TPD1_MSK = 0xffffffff;
        constexpr   int PTP_LOG_MSK2_TPD1_MSK_OFFSET = 0;
        constexpr   int PTP_LOG_MSK2_TPD1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::PTP_LOG_MSK3
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_MSK3 = 0x324;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_MSK3_CMD1_MSK = 0xf;
        constexpr   int PTP_LOG_MSK3_CMD1_MSK_OFFSET = 0;
        constexpr   int PTP_LOG_MSK3_CMD1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::PTP_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_PTR = 0x328;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int PTP_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_PTR_WADR = 0x1ff0000;
        constexpr   int PTP_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int PTP_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int PTP_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_PTR_RADR = 0x3ff;
        constexpr   int PTP_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int PTP_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::PTP_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE PTP_LOG_RDAT = 0x330;
        constexpr   XDB::REG_MASK_TYPE PTP_LOG_RDAT_DAT = 0xffffffff;
        constexpr   int PTP_LOG_RDAT_DAT_OFFSET = 0;
        constexpr   int PTP_LOG_RDAT_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::PTP_ERR
        constexpr  XDB::REG_ADDR_TYPE PTP_ERR = 0x334;
        constexpr   XDB::REG_MASK_TYPE PTP_ERR_DISC = 0x4;
        constexpr   int PTP_ERR_DISC_OFFSET = 2;
        constexpr   int PTP_ERR_DISC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_ERR_BE = 0x2;
        constexpr   int PTP_ERR_BE_OFFSET = 1;
        constexpr   int PTP_ERR_BE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PTP_ERR_PCI = 0x1;
        constexpr   int PTP_ERR_PCI_OFFSET = 0;
        constexpr   int PTP_ERR_PCI_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_CSR = 0x338;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CSR_BAR_MSK_WE = 0x80000000;
        constexpr   int POA_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        constexpr   int POA_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CSR_BAR_MASK = 0x6000000;
        constexpr   int POA_LOG_CSR_BAR_MASK_OFFSET = 25;
        constexpr   int POA_LOG_CSR_BAR_MASK_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int POA_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int POA_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CSR_BAR_CMP = 0xc0000;
        constexpr   int POA_LOG_CSR_BAR_CMP_OFFSET = 18;
        constexpr   int POA_LOG_CSR_BAR_CMP_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int POA_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int POA_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int POA_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int POA_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int POA_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int POA_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CSR_GBL = 0x8;
        constexpr   int POA_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int POA_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CSR_SEL = 0x4;
        constexpr   int POA_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int POA_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CSR_EN_WE = 0x2;
        constexpr   int POA_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int POA_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CSR_EN = 0x1;
        constexpr   int POA_LOG_CSR_EN_OFFSET = 0;
        constexpr   int POA_LOG_CSR_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::POA_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_FILT = 0x33c;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_FILT_BAR_WE = 0x8000;
        constexpr   int POA_LOG_FILT_BAR_WE_OFFSET = 15;
        constexpr   int POA_LOG_FILT_BAR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_FILT_BAR = 0x600;
        constexpr   int POA_LOG_FILT_BAR_OFFSET = 9;
        constexpr   int POA_LOG_FILT_BAR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int POA_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int POA_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_FILT_MW32_EN = 0x8;
        constexpr   int POA_LOG_FILT_MW32_EN_OFFSET = 3;
        constexpr   int POA_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_FILT_MR32_EN = 0x4;
        constexpr   int POA_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int POA_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_FILT_CAP_EN_WE = 0x2;
        constexpr   int POA_LOG_FILT_CAP_EN_WE_OFFSET = 1;
        constexpr   int POA_LOG_FILT_CAP_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_FILT_CAP_EN = 0x1;
        constexpr   int POA_LOG_FILT_CAP_EN_OFFSET = 0;
        constexpr   int POA_LOG_FILT_CAP_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_CMP0 = 0x340;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CMP0_TPD0_CMP = 0xffffffff;
        constexpr   int POA_LOG_CMP0_TPD0_CMP_OFFSET = 0;
        constexpr   int POA_LOG_CMP0_TPD0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_CMP1 = 0x344;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CMP1_CMD0_CMP = 0xf;
        constexpr   int POA_LOG_CMP1_CMD0_CMP_OFFSET = 0;
        constexpr   int POA_LOG_CMP1_CMD0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_CMP2 = 0x348;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CMP2_TPD1_CMP = 0xffffffff;
        constexpr   int POA_LOG_CMP2_TPD1_CMP_OFFSET = 0;
        constexpr   int POA_LOG_CMP2_TPD1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_LOG_CMP3
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_CMP3 = 0x34c;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_CMP3_CMD1_CMP = 0xf;
        constexpr   int POA_LOG_CMP3_CMD1_CMP_OFFSET = 0;
        constexpr   int POA_LOG_CMP3_CMD1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_MSK0 = 0x350;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_MSK0_TPD0_MSK = 0xffffffff;
        constexpr   int POA_LOG_MSK0_TPD0_MSK_OFFSET = 0;
        constexpr   int POA_LOG_MSK0_TPD0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_MSK1 = 0x354;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_MSK1_CMD0_MSK = 0xf;
        constexpr   int POA_LOG_MSK1_CMD0_MSK_OFFSET = 0;
        constexpr   int POA_LOG_MSK1_CMD0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_MSK2 = 0x358;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_MSK2_TPD1_MSK = 0xffffffff;
        constexpr   int POA_LOG_MSK2_TPD1_MSK_OFFSET = 0;
        constexpr   int POA_LOG_MSK2_TPD1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_LOG_MSK3
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_MSK3 = 0x35c;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_MSK3_CMD1_MSK = 0xf;
        constexpr   int POA_LOG_MSK3_CMD1_MSK_OFFSET = 0;
        constexpr   int POA_LOG_MSK3_CMD1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_PTR = 0x364;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int POA_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_PTR_WADR = 0x1ff0000;
        constexpr   int POA_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int POA_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int POA_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_PTR_RADR = 0x3ff;
        constexpr   int POA_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int POA_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE POA_LOG_RDAT = 0x360;
        constexpr   XDB::REG_MASK_TYPE POA_LOG_RDAT_DATA = 0xffffffff;
        constexpr   int POA_LOG_RDAT_DATA_OFFSET = 0;
        constexpr   int POA_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_ERR_ADR
        constexpr  XDB::REG_ADDR_TYPE POA_ERR_ADR = 0x368;
        constexpr   XDB::REG_MASK_TYPE POA_ERR_ADR_ADR = 0xffffffff;
        constexpr   int POA_ERR_ADR_ADR_OFFSET = 0;
        constexpr   int POA_ERR_ADR_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::POA_ERR
        constexpr  XDB::REG_ADDR_TYPE POA_ERR = 0x36c;
        constexpr   XDB::REG_MASK_TYPE POA_ERR_LEN = 0x10;
        constexpr   int POA_ERR_LEN_OFFSET = 4;
        constexpr   int POA_ERR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_ERR_END = 0x8;
        constexpr   int POA_ERR_END_OFFSET = 3;
        constexpr   int POA_ERR_END_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_ERR_ABRT = 0x4;
        constexpr   int POA_ERR_ABRT_OFFSET = 2;
        constexpr   int POA_ERR_ABRT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_ERR_ARB = 0x2;
        constexpr   int POA_ERR_ARB_OFFSET = 1;
        constexpr   int POA_ERR_ARB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE POA_ERR_CMD = 0x1;
        constexpr   int POA_ERR_CMD_OFFSET = 0;
        constexpr   int POA_ERR_CMD_RESET = 0x0;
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
        constexpr   XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_INFWRDCTR = 0x3ff;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_OFFSET = 0;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_RESET = 0x0;
      // End Module CPI_Seg0_Debug
      // Begin Module CPI_Seg0_Pg4_to_SegIF_pg0
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::TAGDELAY_S1
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S1 = 0x404;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S1_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S1_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::SEG_STATL_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S1 = 0x408;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::SEG_STATU_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S1 = 0x40c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::CMDQ_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE CMDQ_CTL_S1 = 0x410;
        constexpr   XDB::REG_MASK_TYPE CMDQ_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int CMDQ_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int CMDQ_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::CMDQ_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE CMDQ_STAT_S1 = 0x414;
        constexpr   XDB::REG_MASK_TYPE CMDQ_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int CMDQ_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int CMDQ_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DMA_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S1 = 0x420;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DMA_CPUL_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S1 = 0x424;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DMA_CPUU_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S1 = 0x428;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S1 = 0x430;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S1 = 0x434;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_BASE_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S1 = 0x438;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_MCTR_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S1 = 0x43c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_MFIFO_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S1 = 0x444;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::DSQ_MEM_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S1 = 0x44c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::STP_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S1 = 0x458;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::STP_INSTR_P_S1
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S1 = 0x454;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::JTAG_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S1 = 0x460;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::JTAG_WR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S1 = 0x464;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::JTAG_RD0_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S1 = 0x468;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::JTAG_RD1_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S1 = 0x46c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::RA_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE RA_CSR_S1 = 0x490;
        constexpr   XDB::REG_MASK_TYPE RA_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int RA_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int RA_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::RA_CPU_S1
        constexpr  XDB::REG_ADDR_TYPE RA_CPU_S1 = 0x494;
        constexpr   XDB::REG_MASK_TYPE RA_CPU_S1_RO_DAT = 0xffffffff;
        constexpr   int RA_CPU_S1_RO_DAT_OFFSET = 0;
        constexpr   int RA_CPU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::RA_DIA_S1
        constexpr  XDB::REG_ADDR_TYPE RA_DIA_S1 = 0x498;
        constexpr   XDB::REG_MASK_TYPE RA_DIA_S1_RO_DAT = 0xffffffff;
        constexpr   int RA_DIA_S1_RO_DAT_OFFSET = 0;
        constexpr   int RA_DIA_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::RA_DATA_S1
        constexpr  XDB::REG_ADDR_TYPE RA_DATA_S1 = 0x49c;
        constexpr   XDB::REG_MASK_TYPE RA_DATA_S1_RO_DAT = 0xffffffff;
        constexpr   int RA_DATA_S1_RO_DAT_OFFSET = 0;
        constexpr   int RA_DATA_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::EVTRG_DLY_S1
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY_S1 = 0x4cc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_S1_RO_DAT = 0xffffffff;
        constexpr   int EVTRG_DLY_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVTRG_DLY_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::EVDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S1 = 0x4d0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S1_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::EVMAP_S1
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S1 = 0x4d4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S1_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::EVGEN_S1
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S1 = 0x4d8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S1_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::MOON_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE MOON_CTL_S1 = 0x4dc;
        constexpr   XDB::REG_MASK_TYPE MOON_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int MOON_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int MOON_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::PAT_ST_PM_S1
        constexpr  XDB::REG_ADDR_TYPE PAT_ST_PM_S1 = 0x4e0;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_PM_S1_RO_DAT = 0xffffffff;
        constexpr   int PAT_ST_PM_S1_RO_DAT_OFFSET = 0;
        constexpr   int PAT_ST_PM_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::PAT_ST_LAT_S1
        constexpr  XDB::REG_ADDR_TYPE PAT_ST_LAT_S1 = 0x4e4;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_LAT_S1_RO_DAT = 0xffffffff;
        constexpr   int PAT_ST_LAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int PAT_ST_LAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::PAT_ST_MCNT_S1
        constexpr  XDB::REG_ADDR_TYPE PAT_ST_MCNT_S1 = 0x4e8;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_MCNT_S1_RO_DAT = 0xffffffff;
        constexpr   int PAT_ST_MCNT_S1_RO_DAT_OFFSET = 0;
        constexpr   int PAT_ST_MCNT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::PAT_ST_CCNT_S1
        constexpr  XDB::REG_ADDR_TYPE PAT_ST_CCNT_S1 = 0x4ec;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_CCNT_S1_RO_DAT = 0xffffffff;
        constexpr   int PAT_ST_CCNT_S1_RO_DAT_OFFSET = 0;
        constexpr   int PAT_ST_CCNT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::MSYNC_DLY_S1
        constexpr  XDB::REG_ADDR_TYPE MSYNC_DLY_S1 = 0x4f4;
        constexpr   XDB::REG_MASK_TYPE MSYNC_DLY_S1_RO_DAT = 0xffffffff;
        constexpr   int MSYNC_DLY_S1_RO_DAT_OFFSET = 0;
        constexpr   int MSYNC_DLY_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::PAT_ST_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE PAT_ST_CSR_S1 = 0x4f8;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int PAT_ST_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int PAT_ST_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::RESUME_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE RESUME_CSR_S1 = 0x4fc;
        constexpr   XDB::REG_MASK_TYPE RESUME_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int RESUME_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int RESUME_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::I2C_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR_S1 = 0x470;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::I2C_WR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_WR_S1 = 0x474;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::I2C_RD_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_RD_S1 = 0x478;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_RD_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::GPIO_S1
        constexpr  XDB::REG_ADDR_TYPE GPIO_S1 = 0x47c;
        constexpr   XDB::REG_MASK_TYPE GPIO_S1_RO_DAT = 0xffffffff;
        constexpr   int GPIO_S1_RO_DAT_OFFSET = 0;
        constexpr   int GPIO_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::SPI_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_CSR_S1 = 0x480;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::SPI_WR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_WR_S1 = 0x484;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_SegIF_pg0::SPI_RD_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_S1 = 0x48c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_RD_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg4_to_SegIF_pg0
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
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S1_INFCNT = 0x1ff;
        constexpr   int SST_MAXIO_S1_INFCNT_OFFSET = 0;
        constexpr   int SST_MAXIO_S1_INFCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXQ_S1
        constexpr  XDB::REG_ADDR_TYPE SST_MAXQ_S1 = 0x744;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S1_XCNT = 0x1ff00000;
        constexpr   int SST_MAXQ_S1_XCNT_OFFSET = 20;
        constexpr   int SST_MAXQ_S1_XCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S1_HTIM = 0x7f000;
        constexpr   int SST_MAXQ_S1_HTIM_OFFSET = 12;
        constexpr   int SST_MAXQ_S1_HTIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S1_WCNT = 0x1ff;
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
        // Definitions for CPI_Dbg_Segment::DBG_INT_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_INT_S1 = 0x778;
        constexpr   XDB::REG_MASK_TYPE DBG_INT_S1_DATA = 0xffffffff;
        constexpr   int DBG_INT_S1_DATA_OFFSET = 0;
        constexpr   int DBG_INT_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INT_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_INT_P_S1 = 0x77c;
        constexpr   XDB::REG_MASK_TYPE DBG_INT_P_S1_ADR = 0x1ff;
        constexpr   int DBG_INT_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_INT_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_S1 = 0x780;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_S1_DATA = 0xffffffff;
        constexpr   int DBG_INF_S1_DATA_OFFSET = 0;
        constexpr   int DBG_INF_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_P_S1 = 0x784;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_P_S1_ADR = 0x1ff;
        constexpr   int DBG_INF_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_INF_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_EXT_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_EXT_S1 = 0x788;
        constexpr   XDB::REG_MASK_TYPE DBG_EXT_S1_DATA = 0xffffffff;
        constexpr   int DBG_EXT_S1_DATA_OFFSET = 0;
        constexpr   int DBG_EXT_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_EXT_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_EXT_P_S1 = 0x78c;
        constexpr   XDB::REG_MASK_TYPE DBG_EXT_P_S1_ADR = 0x1ff;
        constexpr   int DBG_EXT_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_EXT_P_S1_ADR_RESET = 0x0;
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
        // Definitions for CPI_Dbg_Segment::SLGE_MEM_S1
        constexpr  XDB::REG_ADDR_TYPE SLGE_MEM_S1 = 0x7d0;
        constexpr   XDB::REG_MASK_TYPE SLGE_MEM_S1_DATA = 0xffffffff;
        constexpr   int SLGE_MEM_S1_DATA_OFFSET = 0;
        constexpr   int SLGE_MEM_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLGE_MEM_P_S1
        constexpr  XDB::REG_ADDR_TYPE SLGE_MEM_P_S1 = 0x7d4;
        constexpr   XDB::REG_MASK_TYPE SLGE_MEM_P_S1_WADR_WE = 0x80000000;
        constexpr   int SLGE_MEM_P_S1_WADR_WE_OFFSET = 31;
        constexpr   int SLGE_MEM_P_S1_WADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_MEM_P_S1_WADR = 0x1ff0000;
        constexpr   int SLGE_MEM_P_S1_WADR_OFFSET = 16;
        constexpr   int SLGE_MEM_P_S1_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_MEM_P_S1_RADR_WE = 0x8000;
        constexpr   int SLGE_MEM_P_S1_RADR_WE_OFFSET = 15;
        constexpr   int SLGE_MEM_P_S1_RADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_MEM_P_S1_RADR = 0x3ff;
        constexpr   int SLGE_MEM_P_S1_RADR_OFFSET = 0;
        constexpr   int SLGE_MEM_P_S1_RADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLGE_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE SLGE_CSR_S1 = 0x7d8;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_TRG = 0x80000000;
        constexpr   int SLGE_CSR_S1_TRG_OFFSET = 31;
        constexpr   int SLGE_CSR_S1_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_TRGAD = 0x40000000;
        constexpr   int SLGE_CSR_S1_TRGAD_OFFSET = 30;
        constexpr   int SLGE_CSR_S1_TRGAD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_TRGRD = 0x20000000;
        constexpr   int SLGE_CSR_S1_TRGRD_OFFSET = 29;
        constexpr   int SLGE_CSR_S1_TRGRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_TRGWR = 0x10000000;
        constexpr   int SLGE_CSR_S1_TRGWR_OFFSET = 28;
        constexpr   int SLGE_CSR_S1_TRGWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_TRG_EN_WE = 0x4000000;
        constexpr   int SLGE_CSR_S1_TRG_EN_WE_OFFSET = 26;
        constexpr   int SLGE_CSR_S1_TRG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_RDT_EN = 0x2000000;
        constexpr   int SLGE_CSR_S1_RDT_EN_OFFSET = 25;
        constexpr   int SLGE_CSR_S1_RDT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_WRT_EN = 0x1000000;
        constexpr   int SLGE_CSR_S1_WRT_EN_OFFSET = 24;
        constexpr   int SLGE_CSR_S1_WRT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_HDRFLT_WE = 0x80000;
        constexpr   int SLGE_CSR_S1_HDRFLT_WE_OFFSET = 19;
        constexpr   int SLGE_CSR_S1_HDRFLT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_HDRFLT = 0x40000;
        constexpr   int SLGE_CSR_S1_HDRFLT_OFFSET = 18;
        constexpr   int SLGE_CSR_S1_HDRFLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_CP_SZ_WE = 0x20000;
        constexpr   int SLGE_CSR_S1_CP_SZ_WE_OFFSET = 17;
        constexpr   int SLGE_CSR_S1_CP_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_CP_SZ = 0x3fe0;
        constexpr   int SLGE_CSR_S1_CP_SZ_OFFSET = 5;
        constexpr   int SLGE_CSR_S1_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_TRIG_WE = 0x10;
        constexpr   int SLGE_CSR_S1_TRIG_WE_OFFSET = 4;
        constexpr   int SLGE_CSR_S1_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_GBL = 0x8;
        constexpr   int SLGE_CSR_S1_GBL_OFFSET = 3;
        constexpr   int SLGE_CSR_S1_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_SEL = 0x4;
        constexpr   int SLGE_CSR_S1_SEL_OFFSET = 2;
        constexpr   int SLGE_CSR_S1_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_EN_WE = 0x2;
        constexpr   int SLGE_CSR_S1_EN_WE_OFFSET = 1;
        constexpr   int SLGE_CSR_S1_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_CSR_S1_EN = 0x1;
        constexpr   int SLGE_CSR_S1_EN_OFFSET = 0;
        constexpr   int SLGE_CSR_S1_EN_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLGE_HLDOFF_S1
        constexpr  XDB::REG_ADDR_TYPE SLGE_HLDOFF_S1 = 0x7dc;
        constexpr   XDB::REG_MASK_TYPE SLGE_HLDOFF_S1_TCNT = 0xffff0000;
        constexpr   int SLGE_HLDOFF_S1_TCNT_OFFSET = 16;
        constexpr   int SLGE_HLDOFF_S1_TCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_HLDOFF_S1_TVAL = 0xffff;
        constexpr   int SLGE_HLDOFF_S1_TVAL_OFFSET = 0;
        constexpr   int SLGE_HLDOFF_S1_TVAL_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLGE_TADR_S1
        constexpr  XDB::REG_ADDR_TYPE SLGE_TADR_S1 = 0x7e0;
        constexpr   XDB::REG_MASK_TYPE SLGE_TADR_S1_RSRC = 0xffe000;
        constexpr   int SLGE_TADR_S1_RSRC_OFFSET = 13;
        constexpr   int SLGE_TADR_S1_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_TADR_S1_FUNC = 0x1fff;
        constexpr   int SLGE_TADR_S1_FUNC_OFFSET = 0;
        constexpr   int SLGE_TADR_S1_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLGE_AMSK_S1
        constexpr  XDB::REG_ADDR_TYPE SLGE_AMSK_S1 = 0x7e4;
        constexpr   XDB::REG_MASK_TYPE SLGE_AMSK_S1_RSRC = 0xffe000;
        constexpr   int SLGE_AMSK_S1_RSRC_OFFSET = 13;
        constexpr   int SLGE_AMSK_S1_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLGE_AMSK_S1_FUNC = 0x1fff;
        constexpr   int SLGE_AMSK_S1_FUNC_OFFSET = 0;
        constexpr   int SLGE_AMSK_S1_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLGE_DTRG_S1
        constexpr  XDB::REG_ADDR_TYPE SLGE_DTRG_S1 = 0x7e8;
        constexpr   XDB::REG_MASK_TYPE SLGE_DTRG_S1_DATA = 0xffffffff;
        constexpr   int SLGE_DTRG_S1_DATA_OFFSET = 0;
        constexpr   int SLGE_DTRG_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLGE_DMSK_S1
        constexpr  XDB::REG_ADDR_TYPE SLGE_DMSK_S1 = 0x7ec;
        constexpr   XDB::REG_MASK_TYPE SLGE_DMSK_S1_MASK = 0xffffffff;
        constexpr   int SLGE_DMSK_S1_MASK_OFFSET = 0;
        constexpr   int SLGE_DMSK_S1_MASK_RESET = 0x0;
      // End Module CPI_Dbg_Segment
      // Begin Module CPI_Seg0_Pg8_to_SegIF_pg1
        // Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::INST_CSR_S0
        constexpr  XDB::REG_ADDR_TYPE INST_CSR_S0 = 0x800;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_S0_RO_DAT = 0xffffffff;
        constexpr   int INST_CSR_S0_RO_DAT_OFFSET = 0;
        constexpr   int INST_CSR_S0_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::CAL_CSR_S0
        constexpr  XDB::REG_ADDR_TYPE CAL_CSR_S0 = 0x804;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_S0_RO_DAT = 0xffffffff;
        constexpr   int CAL_CSR_S0_RO_DAT_OFFSET = 0;
        constexpr   int CAL_CSR_S0_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::CAL_TMR_S0
        constexpr  XDB::REG_ADDR_TYPE CAL_TMR_S0 = 0x808;
        constexpr   XDB::REG_MASK_TYPE CAL_TMR_S0_RO_DAT = 0xffffffff;
        constexpr   int CAL_TMR_S0_RO_DAT_OFFSET = 0;
        constexpr   int CAL_TMR_S0_RO_DAT_RESET = 0x1388;
        // Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::CAL_STAT_S0
        constexpr  XDB::REG_ADDR_TYPE CAL_STAT_S0 = 0x80c;
        constexpr   XDB::REG_MASK_TYPE CAL_STAT_S0_RO_DAT = 0xffffffff;
        constexpr   int CAL_STAT_S0_RO_DAT_OFFSET = 0;
        constexpr   int CAL_STAT_S0_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::CLK_DCSYNC_S0
        constexpr  XDB::REG_ADDR_TYPE CLK_DCSYNC_S0 = 0x810;
        constexpr   XDB::REG_MASK_TYPE CLK_DCSYNC_S0_RO_DAT = 0xffffffff;
        constexpr   int CLK_DCSYNC_S0_RO_DAT_OFFSET = 0;
        constexpr   int CLK_DCSYNC_S0_RO_DAT_RESET = 0x140;
        // Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::JTAG2_CSR_S0
        constexpr  XDB::REG_ADDR_TYPE JTAG2_CSR_S0 = 0x860;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_S0_RO_DAT = 0xffffffff;
        constexpr   int JTAG2_CSR_S0_RO_DAT_OFFSET = 0;
        constexpr   int JTAG2_CSR_S0_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::JTAG2_WR_S0
        constexpr  XDB::REG_ADDR_TYPE JTAG2_WR_S0 = 0x864;
        constexpr   XDB::REG_MASK_TYPE JTAG2_WR_S0_RO_DAT = 0xffffffff;
        constexpr   int JTAG2_WR_S0_RO_DAT_OFFSET = 0;
        constexpr   int JTAG2_WR_S0_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::JTAG2_RD0_S0
        constexpr  XDB::REG_ADDR_TYPE JTAG2_RD0_S0 = 0x868;
        constexpr   XDB::REG_MASK_TYPE JTAG2_RD0_S0_RO_DAT = 0xffffffff;
        constexpr   int JTAG2_RD0_S0_RO_DAT_OFFSET = 0;
        constexpr   int JTAG2_RD0_S0_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_SegIF_pg1::JTAG2_RD1_S0
        constexpr  XDB::REG_ADDR_TYPE JTAG2_RD1_S0 = 0x86c;
        constexpr   XDB::REG_MASK_TYPE JTAG2_RD1_S0_RO_DAT = 0xffffffff;
        constexpr   int JTAG2_RD1_S0_RO_DAT_OFFSET = 0;
        constexpr   int JTAG2_RD1_S0_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg8_to_SegIF_pg1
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
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPID");
            // Module CPI_Seg0_Page01
            myRegs.add(new XDB::RegisterInfo("CKR_RST", CKR_RST, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CKR_RST_SDR_RST), static_cast<unsigned int>(CKR_RST_SDR_RST),
                           "W", static_cast<unsigned int>(CKR_RST_LCL_RST), static_cast<unsigned int>(CKR_RST_LCL_RST),
                           "W", static_cast<unsigned int>(CKR_RST_GLBL_RST), static_cast<unsigned int>(CKR_RST_GLBL_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ITR_CTL", ITR_CTL, 0, 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_MSI_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_MSI),
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_EN_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_MIR_EN_WE), static_cast<unsigned int>(ITR_CTL_MIR_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_CLR_ERR_WE), static_cast<unsigned int>(0x100),
                           "W", static_cast<unsigned int>(ITR_CTL_CLR_ERR), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "WE", static_cast<unsigned int>(ITR_CTL_HOLD_OFF_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(ITR_CTL_WD_TIMER_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUL", MIR_CPUL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MSI_ADDR", MSI_ADDR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MSI_DATA", MSI_DATA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG0_CTL", SEG0_CTL, 0, 0x3e7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SEG0_CTL_BP_HVAUTHZD_NC_WE), static_cast<unsigned int>(SEG0_CTL_BP_HVAUTHZD_NC),
                           "WE", static_cast<unsigned int>(SEG0_CTL_HVAUTHZD_OVR_WE), static_cast<unsigned int>(SEG0_CTL_HVAUTHZD_OVR),
                           "WE", static_cast<unsigned int>(SEG0_CTL_TMO_WE), static_cast<unsigned int>(SEG0_CTL_TMO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG0_STATL", SEG0_STATL, 0, 0x2),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SEG0_STATL_TIMEOUT_STATUS), static_cast<unsigned int>(SEG0_STATL_TIMEOUT_STATUS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG0_STATU", SEG0_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VTP", VTP, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(VTP_SEL_WE), static_cast<unsigned int>(VTP_SEL),
                           "WE", static_cast<unsigned int>(VTP_SET_WE), static_cast<unsigned int>(VTP_SET), static_cast<const char*>(0)));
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
            myRegs.add(new XDB::RegisterInfo("ELOGTRG", ELOGTRG, 0, 0x37f3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ELOGTRG_SHRD_WE), static_cast<unsigned int>(ELOGTRG_SHRD),
                           "WE", static_cast<unsigned int>(ELOGTRG_TRGT_WE), static_cast<unsigned int>(0x60000),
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
            myRegs.add(new XDB::RegisterInfo("EV1DBG", EV1DBG, 0, 0xffbfff00),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV1DBG_ALGN_EN), static_cast<unsigned int>(EV1DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV1DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV1DBG_FAIL), static_cast<unsigned int>(EV1DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV1DBG_OPC), static_cast<unsigned int>(EV1DBG_OPC),
                           "RC", static_cast<unsigned int>(EV1DBG_OPR), static_cast<unsigned int>(EV1DBG_OPR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV1FRMCTR", EV1FRMCTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EV2DBG", EV2DBG, 0, 0xffbfff00),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV2DBG_ALGN_EN), static_cast<unsigned int>(EV2DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV2DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV2DBG_FAIL), static_cast<unsigned int>(EV2DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV2DBG_OPC), static_cast<unsigned int>(EV2DBG_OPC),
                           "RC", static_cast<unsigned int>(EV2DBG_OPR), static_cast<unsigned int>(EV2DBG_OPR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV2FRMCTR", EV2FRMCTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVDONE_DBG", EVDONE_DBG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVFRM_DBG", EVFRM_DBG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RTC", RTC, 0, 0x0));
            // Module CPI_Seg0_Debug
            myRegs.add(new XDB::RegisterInfo("POA_ERR", POA_ERR, 0, 0x1f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(POA_ERR_LEN), static_cast<unsigned int>(POA_ERR_LEN),
                           "RC", static_cast<unsigned int>(POA_ERR_END), static_cast<unsigned int>(POA_ERR_END),
                           "RC", static_cast<unsigned int>(POA_ERR_ABRT), static_cast<unsigned int>(POA_ERR_ABRT),
                           "RC", static_cast<unsigned int>(POA_ERR_ARB), static_cast<unsigned int>(POA_ERR_ARB),
                           "RC", static_cast<unsigned int>(POA_ERR_CMD), static_cast<unsigned int>(POA_ERR_CMD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("POA_ERR_ADR", POA_ERR_ADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_CMP0", POA_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_CMP1", POA_LOG_CMP1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_CMP2", POA_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_CMP3", POA_LOG_CMP3, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_CSR", POA_LOG_CSR, 0, 0x870e1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(POA_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x3f000000),
                           "WE", static_cast<unsigned int>(POA_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0x7e0000),
                           "WE", static_cast<unsigned int>(POA_LOG_CSR_SIZE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(POA_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(POA_LOG_CSR_EN_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_FILT", POA_LOG_FILT, 0, 0x870f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(POA_LOG_FILT_BAR_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(POA_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(POA_LOG_FILT_CAP_EN_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_MSK0", POA_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_MSK1", POA_LOG_MSK1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_MSK2", POA_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_MSK3", POA_LOG_MSK3, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_PTR", POA_LOG_PTR, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(POA_LOG_PTR_WADR_WE), static_cast<unsigned int>(0x7fff0000),
                           "WE", static_cast<unsigned int>(POA_LOG_PTR_RADR_WE), static_cast<unsigned int>(0x7fff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("POA_LOG_RDAT", POA_LOG_RDAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PTP_ERR", PTP_ERR, 0, 0x7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(PTP_ERR_DISC), static_cast<unsigned int>(PTP_ERR_DISC),
                           "RC", static_cast<unsigned int>(PTP_ERR_BE), static_cast<unsigned int>(PTP_ERR_BE),
                           "RC", static_cast<unsigned int>(PTP_ERR_PCI), static_cast<unsigned int>(PTP_ERR_PCI), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_CMP0", PTP_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_CMP1", PTP_LOG_CMP1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_CMP2", PTP_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_CMP3", PTP_LOG_CMP3, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_CSR", PTP_LOG_CSR, 0, 0x870e1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PTP_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x3f000000),
                           "WE", static_cast<unsigned int>(PTP_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0x7e0000),
                           "WE", static_cast<unsigned int>(PTP_LOG_CSR_SIZE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(PTP_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(PTP_LOG_CSR_EN_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_FILT", PTP_LOG_FILT, 0, 0x870f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PTP_LOG_FILT_BAR_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(PTP_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(PTP_LOG_FILT_EN_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_MSK0", PTP_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_MSK1", PTP_LOG_MSK1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_MSK2", PTP_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_MSK3", PTP_LOG_MSK3, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_PTR", PTP_LOG_PTR, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PTP_LOG_PTR_WADR_WE), static_cast<unsigned int>(0x7fff0000),
                           "WE", static_cast<unsigned int>(PTP_LOG_PTR_RADR_WE), static_cast<unsigned int>(0x7fff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PTP_LOG_RDAT", PTP_LOG_RDAT, 0, 0xffffffff));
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
            myRegs.add(new XDB::RegisterInfo("SQR_SG0_DPDAT", SQR_SG0_DPDAT, 0, 0x0));
            // Module CPI_Seg0_Pg4_to_SegIF_pg0_S1
            myRegs.add(new XDB::RegisterInfo("CMDQ_CTL_S1", CMDQ_CTL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CMDQ_STAT_S1", CMDQ_STAT_S1, 0, 0x0));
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
            myRegs.add(new XDB::RegisterInfo("GPIO_S1", GPIO_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_CSR_S1", I2C_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_RD_S1", I2C_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_WR_S1", I2C_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S1", JTAG_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S1", JTAG_RD0_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S1", JTAG_RD1_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S1", JTAG_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MOON_CTL_S1", MOON_CTL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MSYNC_DLY_S1", MSYNC_DLY_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAT_ST_CCNT_S1", PAT_ST_CCNT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAT_ST_CSR_S1", PAT_ST_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAT_ST_LAT_S1", PAT_ST_LAT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAT_ST_MCNT_S1", PAT_ST_MCNT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAT_ST_PM_S1", PAT_ST_PM_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RA_CPU_S1", RA_CPU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RA_CSR_S1", RA_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RA_DATA_S1", RA_DATA_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RA_DIA_S1", RA_DIA_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RESUME_CSR_S1", RESUME_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S1", SEG_STATL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S1", SEG_STATU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR_S1", SPI_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_S1", SPI_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR_S1", SPI_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S1", STP_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S1", STP_INSTR_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S1", TAGDELAY_S1, 0, 0x0));
            // Module CPI_Dbg_Segment_S1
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
            myRegs.add(new XDB::RegisterInfo("DBG_EXT_P_S1", DBG_EXT_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_EXT_S1", DBG_EXT_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_EXT_P_S1,DBG_EXT_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_P_S1", DBG_ICDC_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_S1", DBG_ICDC_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ICDC_P_S1,DBG_ICDC_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_P_S1", DBG_INF_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_S1", DBG_INF_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_INF_P_S1,DBG_INF_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_INT_P_S1", DBG_INT_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_INT_S1", DBG_INT_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_INT_P_S1,DBG_INT_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_P_S1", DBG_ISDC_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_S1", DBG_ISDC_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ISDC_P_S1,DBG_ISDC_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_P_S1", DBG_STP_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_S1", DBG_STP_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_STP_P_S1,DBG_STP_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("SLGE_AMSK_S1", SLGE_AMSK_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SLGE_CSR_S1", SLGE_CSR_S1, 0, 0x70e3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SLGE_CSR_S1_TRG_EN_WE), static_cast<unsigned int>(SLGE_CSR_S1_TRG_EN_WE),
                           "W", static_cast<unsigned int>(SLGE_CSR_S1_HDRFLT_WE), static_cast<unsigned int>(SLGE_CSR_S1_HDRFLT_WE),
                           "W", static_cast<unsigned int>(SLGE_CSR_S1_CP_SZ_WE), static_cast<unsigned int>(SLGE_CSR_S1_CP_SZ_WE),
                           "W", static_cast<unsigned int>(SLGE_CSR_S1_TRIG_WE), static_cast<unsigned int>(SLGE_CSR_S1_TRIG_WE),
                           "W", static_cast<unsigned int>(SLGE_CSR_S1_EN_WE), static_cast<unsigned int>(SLGE_CSR_S1_EN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLGE_DMSK_S1", SLGE_DMSK_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLGE_DTRG_S1", SLGE_DTRG_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLGE_HLDOFF_S1", SLGE_HLDOFF_S1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLGE_MEM_P_S1", SLGE_MEM_P_S1, 0, 0x800083ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SLGE_MEM_P_S1_WADR_WE), static_cast<unsigned int>(SLGE_MEM_P_S1_WADR_WE),
                           "W", static_cast<unsigned int>(SLGE_MEM_P_S1_RADR_WE), static_cast<unsigned int>(SLGE_MEM_P_S1_RADR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLGE_MEM_S1", SLGE_MEM_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,SLGE_MEM_P_S1,SLGE_MEM_P_S1_RADR));
            myRegs.add(new XDB::RegisterInfo("SLGE_TADR_S1", SLGE_TADR_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_AMSK_S1", SLG_AMSK_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_CSR_S1", SLG_CSR_S1, 0, 0x70e3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SLG_CSR_S1_TRG_EN_WE), static_cast<unsigned int>(SLG_CSR_S1_TRG_EN_WE),
                           "W", static_cast<unsigned int>(SLG_CSR_S1_HDRFLT_WE), static_cast<unsigned int>(SLG_CSR_S1_HDRFLT_WE),
                           "W", static_cast<unsigned int>(SLG_CSR_S1_CP_SZ_WE), static_cast<unsigned int>(SLG_CSR_S1_CP_SZ_WE),
                           "W", static_cast<unsigned int>(SLG_CSR_S1_TRIG_WE), static_cast<unsigned int>(SLG_CSR_S1_TRIG_WE),
                           "W", static_cast<unsigned int>(SLG_CSR_S1_EN_WE), static_cast<unsigned int>(SLG_CSR_S1_EN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_DMSK_S1", SLG_DMSK_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_DTRG_S1", SLG_DTRG_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_HLDOFF_S1", SLG_HLDOFF_S1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_P_S1", SLG_MEM_P_S1, 0, 0x800083ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SLG_MEM_P_S1_WADR_WE), static_cast<unsigned int>(SLG_MEM_P_S1_WADR_WE),
                           "W", static_cast<unsigned int>(SLG_MEM_P_S1_RADR_WE), static_cast<unsigned int>(SLG_MEM_P_S1_RADR_WE), static_cast<const char*>(0)));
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
            // Module CPI_Seg0_Pg8_to_SegIF_pg1_S0
            myRegs.add(new XDB::RegisterInfo("CAL_CSR_S0", CAL_CSR_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CAL_STAT_S0", CAL_STAT_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CAL_TMR_S0", CAL_TMR_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CLK_DCSYNC_S0", CLK_DCSYNC_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("INST_CSR_S0", INST_CSR_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG2_CSR_S0", JTAG2_CSR_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG2_RD0_S0", JTAG2_RD0_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG2_RD1_S0", JTAG2_RD1_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG2_WR_S0", JTAG2_WR_S0, 0, 0x0));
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
        }
#endif // INSTALL_REGTABLE
      } // End CPID

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPID::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG0
    namespace SEG1 {
      namespace CPID { 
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
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_CAL_BUSY = 0x100;
        constexpr   int SEG_STATL_CAL_BUSY_OFFSET = 8;
        constexpr   int SEG_STATL_CAL_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_RA_ERR = 0x80;
        constexpr   int SEG_STATL_RA_ERR_OFFSET = 7;
        constexpr   int SEG_STATL_RA_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_RA_BUSY = 0x40;
        constexpr   int SEG_STATL_RA_BUSY_OFFSET = 6;
        constexpr   int SEG_STATL_RA_BUSY_RESET = 0x0;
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
        // Definitions for CPI_SegIF_Page0::CMDQ_CTL
        constexpr  XDB::REG_ADDR_TYPE CMDQ_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE CMDQ_CTL_ST_DSQ_WE = 0x8000;
        constexpr   int CMDQ_CTL_ST_DSQ_WE_OFFSET = 15;
        constexpr   int CMDQ_CTL_ST_DSQ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_CTL_ST_DSQ = 0x4000;
        constexpr   int CMDQ_CTL_ST_DSQ_OFFSET = 14;
        constexpr   int CMDQ_CTL_ST_DSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_CTL_ST_STP_WE = 0x2000;
        constexpr   int CMDQ_CTL_ST_STP_WE_OFFSET = 13;
        constexpr   int CMDQ_CTL_ST_STP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_CTL_ST_STP = 0x1000;
        constexpr   int CMDQ_CTL_ST_STP_OFFSET = 12;
        constexpr   int CMDQ_CTL_ST_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_CTL_TMO_WE = 0x80;
        constexpr   int CMDQ_CTL_TMO_WE_OFFSET = 7;
        constexpr   int CMDQ_CTL_TMO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_CTL_TMO = 0x7f;
        constexpr   int CMDQ_CTL_TMO_OFFSET = 0;
        constexpr   int CMDQ_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_SegIF_Page0::CMDQ_STAT
        constexpr  XDB::REG_ADDR_TYPE CMDQ_STAT = 0x14;
        constexpr   XDB::REG_MASK_TYPE CMDQ_STAT_ECQ_G3Q = 0x800;
        constexpr   int CMDQ_STAT_ECQ_G3Q_OFFSET = 11;
        constexpr   int CMDQ_STAT_ECQ_G3Q_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_STAT_ECQ_L1Q = 0x400;
        constexpr   int CMDQ_STAT_ECQ_L1Q_OFFSET = 10;
        constexpr   int CMDQ_STAT_ECQ_L1Q_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_STAT_ICQ_G3Q = 0x200;
        constexpr   int CMDQ_STAT_ICQ_G3Q_OFFSET = 9;
        constexpr   int CMDQ_STAT_ICQ_G3Q_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_STAT_ICQ_L1Q = 0x100;
        constexpr   int CMDQ_STAT_ICQ_L1Q_OFFSET = 8;
        constexpr   int CMDQ_STAT_ICQ_L1Q_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_STAT_RD_TO = 0x40;
        constexpr   int CMDQ_STAT_RD_TO_OFFSET = 6;
        constexpr   int CMDQ_STAT_RD_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_STAT_EACK_ERR = 0x20;
        constexpr   int CMDQ_STAT_EACK_ERR_OFFSET = 5;
        constexpr   int CMDQ_STAT_EACK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_STAT_IACK_ERR = 0x10;
        constexpr   int CMDQ_STAT_IACK_ERR_OFFSET = 4;
        constexpr   int CMDQ_STAT_IACK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_STAT_P01_TO = 0x8;
        constexpr   int CMDQ_STAT_P01_TO_OFFSET = 3;
        constexpr   int CMDQ_STAT_P01_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDQ_STAT_LFSR_ERR = 0x2;
        constexpr   int CMDQ_STAT_LFSR_ERR_OFFSET = 1;
        constexpr   int CMDQ_STAT_LFSR_ERR_RESET = 0x0;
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
        // Definitions for CPI_SegIF_Page0::RA_CSR
        constexpr  XDB::REG_ADDR_TYPE RA_CSR = 0x90;
        constexpr   XDB::REG_MASK_TYPE RA_CSR_BSY = 0x80000000;
        constexpr   int RA_CSR_BSY_OFFSET = 31;
        constexpr   int RA_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RA_CSR_SM = 0x7000000;
        constexpr   int RA_CSR_SM_OFFSET = 24;
        constexpr   int RA_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RA_CSR_WERR = 0x10000;
        constexpr   int RA_CSR_WERR_OFFSET = 16;
        constexpr   int RA_CSR_WERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RA_CSR_EN_WE = 0x2;
        constexpr   int RA_CSR_EN_WE_OFFSET = 1;
        constexpr   int RA_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RA_CSR_EN = 0x1;
        constexpr   int RA_CSR_EN_OFFSET = 0;
        constexpr   int RA_CSR_EN_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::RA_CPU
        constexpr  XDB::REG_ADDR_TYPE RA_CPU = 0x94;
        constexpr   XDB::REG_MASK_TYPE RA_CPU_ADR = 0xfffffffc;
        constexpr   int RA_CPU_ADR_OFFSET = 2;
        constexpr   int RA_CPU_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::RA_DIA
        constexpr  XDB::REG_ADDR_TYPE RA_DIA = 0x98;
        constexpr   XDB::REG_MASK_TYPE RA_DIA_ADR = 0xffffff;
        constexpr   int RA_DIA_ADR_OFFSET = 0;
        constexpr   int RA_DIA_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::RA_DATA
        constexpr  XDB::REG_ADDR_TYPE RA_DATA = 0x9c;
        constexpr   XDB::REG_MASK_TYPE RA_DATA_DAT = 0xffffffff;
        constexpr   int RA_DATA_DAT_OFFSET = 0;
        constexpr   int RA_DATA_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVTRG_DLY
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY = 0xcc;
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
        // Definitions for CPI_SegIF_Page0::MOON_CTL
        constexpr  XDB::REG_ADDR_TYPE MOON_CTL = 0xdc;
        constexpr   XDB::REG_MASK_TYPE MOON_CTL_MSYNC_EN_WE = 0x80000000;
        constexpr   int MOON_CTL_MSYNC_EN_WE_OFFSET = 31;
        constexpr   int MOON_CTL_MSYNC_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOON_CTL_MSYNC_EN = 0x40000000;
        constexpr   int MOON_CTL_MSYNC_EN_OFFSET = 30;
        constexpr   int MOON_CTL_MSYNC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOON_CTL_CVAL_WE = 0x10000;
        constexpr   int MOON_CTL_CVAL_WE_OFFSET = 16;
        constexpr   int MOON_CTL_CVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOON_CTL_CVAL = 0xffff;
        constexpr   int MOON_CTL_CVAL_OFFSET = 0;
        constexpr   int MOON_CTL_CVAL_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::PAT_ST_PM
        constexpr  XDB::REG_ADDR_TYPE PAT_ST_PM = 0xe0;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_PM_DLY = 0xffff;
        constexpr   int PAT_ST_PM_DLY_OFFSET = 0;
        constexpr   int PAT_ST_PM_DLY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::PAT_ST_LAT
        constexpr  XDB::REG_ADDR_TYPE PAT_ST_LAT = 0xe4;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_LAT_VAL = 0x7f;
        constexpr   int PAT_ST_LAT_VAL_OFFSET = 0;
        constexpr   int PAT_ST_LAT_VAL_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::PAT_ST_MCNT
        constexpr  XDB::REG_ADDR_TYPE PAT_ST_MCNT = 0xe8;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_MCNT_MSYNC_EN_WE = 0x80000000;
        constexpr   int PAT_ST_MCNT_MSYNC_EN_WE_OFFSET = 31;
        constexpr   int PAT_ST_MCNT_MSYNC_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_MCNT_MSYNC_EN = 0x40000000;
        constexpr   int PAT_ST_MCNT_MSYNC_EN_OFFSET = 30;
        constexpr   int PAT_ST_MCNT_MSYNC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_MCNT_VAL = 0xfffff;
        constexpr   int PAT_ST_MCNT_VAL_OFFSET = 0;
        constexpr   int PAT_ST_MCNT_VAL_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::PAT_ST_CCNT
        constexpr  XDB::REG_ADDR_TYPE PAT_ST_CCNT = 0xec;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_CCNT_VAL = 0xffff;
        constexpr   int PAT_ST_CCNT_VAL_OFFSET = 0;
        constexpr   int PAT_ST_CCNT_VAL_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::MSYNC_DLY
        constexpr  XDB::REG_ADDR_TYPE MSYNC_DLY = 0xf4;
        constexpr   XDB::REG_MASK_TYPE MSYNC_DLY_DLY = 0xffff;
        constexpr   int MSYNC_DLY_DLY_OFFSET = 0;
        constexpr   int MSYNC_DLY_DLY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::PAT_ST_CSR
        constexpr  XDB::REG_ADDR_TYPE PAT_ST_CSR = 0xf8;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_CSR_PSCTR = 0xf0;
        constexpr   int PAT_ST_CSR_PSCTR_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_CSR_MOON_WE = 0x2;
        constexpr   int PAT_ST_CSR_MOON_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE PAT_ST_CSR_MOON = 0x1;
        constexpr   int PAT_ST_CSR_MOON_OFFSET = 0;
        constexpr   int PAT_ST_CSR_MOON_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::RESUME_CSR
        constexpr  XDB::REG_ADDR_TYPE RESUME_CSR = 0xfc;
        constexpr   XDB::REG_MASK_TYPE RESUME_CSR_RESCTR = 0xf0;
        constexpr   int RESUME_CSR_RESCTR_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE RESUME_CSR_MOON_WE = 0x2;
        constexpr   int RESUME_CSR_MOON_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE RESUME_CSR_MOON = 0x1;
        constexpr   int RESUME_CSR_MOON_OFFSET = 0;
        constexpr   int RESUME_CSR_MOON_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEGBAR
        constexpr  XDB::REG_ADDR_TYPE SEGBAR = 0xf0;
        constexpr   XDB::REG_MASK_TYPE SEGBAR_BAR = 0xfffffff0;
        constexpr   int SEGBAR_BAR_OFFSET = 4;
        constexpr   int SEGBAR_BAR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::I2C_CSR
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
        // Definitions for CPI_SegIF_Page0::I2C_WR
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
        // Definitions for CPI_SegIF_Page0::I2C_RD
        constexpr  XDB::REG_ADDR_TYPE I2C_RD = 0x78;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffff;
        constexpr   int I2C_RD_DAT_OFFSET = 0;
        constexpr   int I2C_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::GPIO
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
        // Definitions for CPI_SegIF_Page0::SPI_CSR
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
        // Definitions for CPI_SegIF_Page0::SPI_WR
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
        // Definitions for CPI_SegIF_Page0::SPI_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_RD = 0x8c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DAT = 0xffffffff;
        constexpr   int SPI_RD_DAT_OFFSET = 0;
        constexpr   int SPI_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_DMA = 0x88;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_RD_DMA_DAT_RESET = 0x0;
      // End Module CPI_SegIF_Page0
      // Begin Module CPI_Inst_Page1
        // Definitions for CPI_Inst_Page1::INST_CSR
        constexpr  XDB::REG_ADDR_TYPE INST_CSR = 0x100;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_PROGB_WE = 0x8000;
        constexpr   int INST_CSR_PROGB_WE_OFFSET = 15;
        constexpr   int INST_CSR_PROGB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_PROGB = 0x4000;
        constexpr   int INST_CSR_PROGB_OFFSET = 14;
        constexpr   int INST_CSR_PROGB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_PLL_RST_WE = 0x2000;
        constexpr   int INST_CSR_PLL_RST_WE_OFFSET = 13;
        constexpr   int INST_CSR_PLL_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_PLL_RST = 0x1000;
        constexpr   int INST_CSR_PLL_RST_OFFSET = 12;
        constexpr   int INST_CSR_PLL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_PLL_SYNC = 0x800;
        constexpr   int INST_CSR_PLL_SYNC_OFFSET = 11;
        constexpr   int INST_CSR_PLL_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_PLL_LOCK = 0x400;
        constexpr   int INST_CSR_PLL_LOCK_OFFSET = 10;
        constexpr   int INST_CSR_PLL_LOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_TMP_FLT = 0x200;
        constexpr   int INST_CSR_TMP_FLT_OFFSET = 9;
        constexpr   int INST_CSR_TMP_FLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_PWR_FLT = 0x100;
        constexpr   int INST_CSR_PWR_FLT_OFFSET = 8;
        constexpr   int INST_CSR_PWR_FLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_HVATHZD = 0x80;
        constexpr   int INST_CSR_HVATHZD_OFFSET = 7;
        constexpr   int INST_CSR_HVATHZD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_CLK_MUX_RB = 0x40;
        constexpr   int INST_CSR_CLK_MUX_RB_OFFSET = 6;
        constexpr   int INST_CSR_CLK_MUX_RB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_CLK_MUX_WE = 0x20;
        constexpr   int INST_CSR_CLK_MUX_WE_OFFSET = 5;
        constexpr   int INST_CSR_CLK_MUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_CLK_MUX = 0x10;
        constexpr   int INST_CSR_CLK_MUX_OFFSET = 4;
        constexpr   int INST_CSR_CLK_MUX_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_PWR_DN_WE = 0x8;
        constexpr   int INST_CSR_PWR_DN_WE_OFFSET = 3;
        constexpr   int INST_CSR_PWR_DN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_PWR_DN = 0x4;
        constexpr   int INST_CSR_PWR_DN_OFFSET = 2;
        constexpr   int INST_CSR_PWR_DN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_COVER_WE = 0x2;
        constexpr   int INST_CSR_COVER_WE_OFFSET = 1;
        constexpr   int INST_CSR_COVER_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INST_CSR_COVER = 0x1;
        constexpr   int INST_CSR_COVER_OFFSET = 0;
        constexpr   int INST_CSR_COVER_RESET = 0x0;
        // Definitions for CPI_Inst_Page1::CAL_CSR
        constexpr  XDB::REG_ADDR_TYPE CAL_CSR = 0x104;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_RST = 0x800;
        constexpr   int CAL_CSR_RST_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_BUSY = 0x400;
        constexpr   int CAL_CSR_BUSY_OFFSET = 10;
        constexpr   int CAL_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_R_HG_WE = 0x200;
        constexpr   int CAL_CSR_R_HG_WE_OFFSET = 9;
        constexpr   int CAL_CSR_R_HG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_R_HG = 0x100;
        constexpr   int CAL_CSR_R_HG_OFFSET = 8;
        constexpr   int CAL_CSR_R_HG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_R_LS_WE = 0x80;
        constexpr   int CAL_CSR_R_LS_WE_OFFSET = 7;
        constexpr   int CAL_CSR_R_LS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_R_LS = 0x40;
        constexpr   int CAL_CSR_R_LS_OFFSET = 6;
        constexpr   int CAL_CSR_R_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_R_HS_WE = 0x20;
        constexpr   int CAL_CSR_R_HS_WE_OFFSET = 5;
        constexpr   int CAL_CSR_R_HS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_R_HS = 0x10;
        constexpr   int CAL_CSR_R_HS_OFFSET = 4;
        constexpr   int CAL_CSR_R_HS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_R_LF_WE = 0x8;
        constexpr   int CAL_CSR_R_LF_WE_OFFSET = 3;
        constexpr   int CAL_CSR_R_LF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_R_LF = 0x4;
        constexpr   int CAL_CSR_R_LF_OFFSET = 2;
        constexpr   int CAL_CSR_R_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_R_HF_WE = 0x2;
        constexpr   int CAL_CSR_R_HF_WE_OFFSET = 1;
        constexpr   int CAL_CSR_R_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_CSR_R_HF = 0x1;
        constexpr   int CAL_CSR_R_HF_OFFSET = 0;
        constexpr   int CAL_CSR_R_HF_RESET = 0x0;
        // Definitions for CPI_Inst_Page1::CAL_TMR
        constexpr  XDB::REG_ADDR_TYPE CAL_TMR = 0x108;
        constexpr   XDB::REG_MASK_TYPE CAL_TMR_VAL = 0xfffff;
        constexpr   int CAL_TMR_VAL_OFFSET = 0;
        constexpr   int CAL_TMR_VAL_RESET = 0x1388;
        // Definitions for CPI_Inst_Page1::CAL_STAT
        constexpr  XDB::REG_ADDR_TYPE CAL_STAT = 0x10c;
        constexpr   XDB::REG_MASK_TYPE CAL_STAT_TMR_RB = 0xfffff;
        constexpr   int CAL_STAT_TMR_RB_OFFSET = 0;
        constexpr   int CAL_STAT_TMR_RB_RESET = 0x0;
        // Definitions for CPI_Inst_Page1::CLK_DCSYNC
        constexpr  XDB::REG_ADDR_TYPE CLK_DCSYNC = 0x110;
        constexpr   XDB::REG_MASK_TYPE CLK_DCSYNC_CNT = 0xffff;
        constexpr   int CLK_DCSYNC_CNT_OFFSET = 0;
        constexpr   int CLK_DCSYNC_CNT_RESET = 0x140;
        // Definitions for CPI_Inst_Page1::JTAG2_CSR
        constexpr  XDB::REG_ADDR_TYPE JTAG2_CSR = 0x160;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_BUSY = 0x80000000;
        constexpr   int JTAG2_CSR_BUSY_OFFSET = 31;
        constexpr   int JTAG2_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_SM = 0x7000000;
        constexpr   int JTAG2_CSR_SM_OFFSET = 24;
        constexpr   int JTAG2_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_RD1_ERR = 0x40000;
        constexpr   int JTAG2_CSR_RD1_ERR_OFFSET = 18;
        constexpr   int JTAG2_CSR_RD1_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_RD0_ERR = 0x20000;
        constexpr   int JTAG2_CSR_RD0_ERR_OFFSET = 17;
        constexpr   int JTAG2_CSR_RD0_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_WR_ERR = 0x10000;
        constexpr   int JTAG2_CSR_WR_ERR_OFFSET = 16;
        constexpr   int JTAG2_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_GLBL_WE = 0x200;
        constexpr   int JTAG2_CSR_GLBL_WE_OFFSET = 9;
        constexpr   int JTAG2_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_GLBL_OE1 = 0x100;
        constexpr   int JTAG2_CSR_GLBL_OE1_OFFSET = 8;
        constexpr   int JTAG2_CSR_GLBL_OE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_GLBL_OE0 = 0x80;
        constexpr   int JTAG2_CSR_GLBL_OE0_OFFSET = 7;
        constexpr   int JTAG2_CSR_GLBL_OE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_PORT_WE = 0x40;
        constexpr   int JTAG2_CSR_PORT_WE_OFFSET = 6;
        constexpr   int JTAG2_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_PORT1_EN = 0x20;
        constexpr   int JTAG2_CSR_PORT1_EN_OFFSET = 5;
        constexpr   int JTAG2_CSR_PORT1_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_PORT0_EN = 0x10;
        constexpr   int JTAG2_CSR_PORT0_EN_OFFSET = 4;
        constexpr   int JTAG2_CSR_PORT0_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_SPEED_WE = 0x4;
        constexpr   int JTAG2_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int JTAG2_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_CSR_SPEED = 0x3;
        constexpr   int JTAG2_CSR_SPEED_OFFSET = 0;
        constexpr   int JTAG2_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_Inst_Page1::JTAG2_WR
        constexpr  XDB::REG_ADDR_TYPE JTAG2_WR = 0x164;
        constexpr   XDB::REG_MASK_TYPE JTAG2_WR_SHFT_CNT = 0x70000;
        constexpr   int JTAG2_WR_SHFT_CNT_OFFSET = 16;
        constexpr   int JTAG2_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_WR_TMS = 0xff00;
        constexpr   int JTAG2_WR_TMS_OFFSET = 8;
        constexpr   int JTAG2_WR_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_WR_TDI = 0xff;
        constexpr   int JTAG2_WR_TDI_OFFSET = 0;
        constexpr   int JTAG2_WR_TDI_RESET = 0x0;
        // Definitions for CPI_Inst_Page1::JTAG2_RD0
        constexpr  XDB::REG_ADDR_TYPE JTAG2_RD0 = 0x168;
        constexpr   XDB::REG_MASK_TYPE JTAG2_RD0_DAT = 0xffffffff;
        constexpr   int JTAG2_RD0_DAT_OFFSET = 0;
        constexpr   int JTAG2_RD0_DAT_RESET = 0x0;
        // Definitions for CPI_Inst_Page1::JTAG2_RD1
        constexpr  XDB::REG_ADDR_TYPE JTAG2_RD1 = 0x16c;
        constexpr   XDB::REG_MASK_TYPE JTAG2_RD1_DAT = 0xffffffff;
        constexpr   int JTAG2_RD1_DAT_OFFSET = 0;
        constexpr   int JTAG2_RD1_DAT_RESET = 0x0;
        // Definitions for CPI_Inst_Page1::DIATRGDLY
        constexpr  XDB::REG_ADDR_TYPE DIATRGDLY = 0x170;
        constexpr   XDB::REG_MASK_TYPE DIATRGDLY_PTR_WE = 0x40000000;
        constexpr   int DIATRGDLY_PTR_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE DIATRGDLY_PTR = 0x30000000;
        constexpr   int DIATRGDLY_PTR_OFFSET = 28;
        constexpr   int DIATRGDLY_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIATRGDLY_PAT_SEL_WE = 0x4000000;
        constexpr   int DIATRGDLY_PAT_SEL_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE DIATRGDLY_PAT_SEL = 0x2000000;
        constexpr   int DIATRGDLY_PAT_SEL_OFFSET = 25;
        constexpr   int DIATRGDLY_PAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIATRGDLY_DAT_WE = 0x1000000;
        constexpr   int DIATRGDLY_DAT_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE DIATRGDLY_EN = 0x800000;
        constexpr   int DIATRGDLY_EN_OFFSET = 23;
        constexpr   int DIATRGDLY_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIATRGDLY_OPC = 0xf0000;
        constexpr   int DIATRGDLY_OPC_OFFSET = 16;
        constexpr   int DIATRGDLY_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIATRGDLY_DLY = 0xffff;
        constexpr   int DIATRGDLY_DLY_OFFSET = 0;
        constexpr   int DIATRGDLY_DLY_RESET = 0x0;
        // Definitions for CPI_Inst_Page1::DIATRGDBG
        constexpr  XDB::REG_ADDR_TYPE DIATRGDBG = 0x174;
        constexpr   XDB::REG_MASK_TYPE DIATRGDBG_FRC_WE = 0x800;
        constexpr   int DIATRGDBG_FRC_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DIATRGDBG_FRC = 0x400;
        constexpr   int DIATRGDBG_FRC_OFFSET = 10;
        constexpr   int DIATRGDBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIATRGDBG_XDAT = 0x3ff;
        constexpr   int DIATRGDBG_XDAT_OFFSET = 0;
        // Definitions for CPI_Inst_Page1::DIATRGFRM
        constexpr  XDB::REG_ADDR_TYPE DIATRGFRM = 0x178;
        constexpr   XDB::REG_MASK_TYPE DIATRGFRM_EN_WE = 0x10;
        constexpr   int DIATRGFRM_EN_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DIATRGFRM_EN = 0x8;
        constexpr   int DIATRGFRM_EN_OFFSET = 3;
        constexpr   int DIATRGFRM_EN_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DIATRGFRM_SEL = 0x7;
        constexpr   int DIATRGFRM_SEL_OFFSET = 0;
        constexpr   int DIATRGFRM_SEL_RESET = 0x7;
        // End Module CPI_Inst_Page1
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPID");
            // Module CPI_SegIF_Page0
            myRegs.add(new XDB::RegisterInfo("CMDQ_CTL", CMDQ_CTL, 0, 0xf0ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CMDQ_CTL_ST_DSQ_WE), static_cast<unsigned int>(CMDQ_CTL_ST_DSQ),
                           "WE", static_cast<unsigned int>(CMDQ_CTL_ST_STP_WE), static_cast<unsigned int>(CMDQ_CTL_ST_STP),
                           "WE", static_cast<unsigned int>(CMDQ_CTL_TMO_WE), static_cast<unsigned int>(CMDQ_CTL_TMO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMDQ_STAT", CMDQ_STAT, 0, 0x7a),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(CMDQ_STAT_RD_TO), static_cast<unsigned int>(CMDQ_STAT_RD_TO),
                           "RC", static_cast<unsigned int>(CMDQ_STAT_EACK_ERR), static_cast<unsigned int>(CMDQ_STAT_EACK_ERR),
                           "RC", static_cast<unsigned int>(CMDQ_STAT_IACK_ERR), static_cast<unsigned int>(CMDQ_STAT_IACK_ERR),
                           "RC", static_cast<unsigned int>(CMDQ_STAT_P01_TO), static_cast<unsigned int>(CMDQ_STAT_P01_TO),
                           "RC", static_cast<unsigned int>(CMDQ_STAT_LFSR_ERR), static_cast<unsigned int>(CMDQ_STAT_LFSR_ERR), static_cast<const char*>(0)));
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
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM", DSQ_MEM, 0, 0xffffffff));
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
            myRegs.add(new XDB::RegisterInfo("MOON_CTL", MOON_CTL, 0, 0xc001ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MOON_CTL_MSYNC_EN_WE), static_cast<unsigned int>(MOON_CTL_MSYNC_EN),
                           "WE", static_cast<unsigned int>(MOON_CTL_CVAL_WE), static_cast<unsigned int>(MOON_CTL_CVAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MSYNC_DLY", MSYNC_DLY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAT_ST_CCNT", PAT_ST_CCNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAT_ST_CSR", PAT_ST_CSR, 0, 0x3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAT_ST_CSR_MOON_WE), static_cast<unsigned int>(PAT_ST_CSR_MOON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAT_ST_LAT", PAT_ST_LAT, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("PAT_ST_MCNT", PAT_ST_MCNT, 0, 0xc0000000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAT_ST_MCNT_MSYNC_EN_WE), static_cast<unsigned int>(PAT_ST_MCNT_MSYNC_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAT_ST_PM", PAT_ST_PM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RA_CPU", RA_CPU, 0, 0xfffffffc));
            myRegs.add(new XDB::RegisterInfo("RA_CSR", RA_CSR, 0, 0x10002),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RA_CSR_WERR), static_cast<unsigned int>(RA_CSR_WERR),
                           "WE", static_cast<unsigned int>(RA_CSR_EN_WE), static_cast<unsigned int>(RA_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RA_DATA", RA_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RA_DIA", RA_DIA, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("RESUME_CSR", RESUME_CSR, 0, 0x3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RESUME_CSR_MOON_WE), static_cast<unsigned int>(RESUME_CSR_MOON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEGBAR", SEGBAR, 0, 0xfffffff0));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSR", SEG_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSRU", SEG_LFSRU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL", SEG_STATL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU", SEG_STATU, 0, 0x0));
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
            myRegs.add(new XDB::RegisterInfo("STP_CSR", STP_CSR, 0, 0x7dff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(STP_CSR_RD_ERR), static_cast<unsigned int>(STP_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_P0_ERR), static_cast<unsigned int>(STP_CSR_P0_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_SQ_ERR), static_cast<unsigned int>(STP_CSR_SQ_ERR),
                           "WE", static_cast<unsigned int>(STP_CSR_EN_WE), static_cast<unsigned int>(STP_CSR_EN),
                           "WE", static_cast<unsigned int>(STP_CSR_TSZ_WE), static_cast<unsigned int>(STP_CSR_TSZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR", STP_INSTR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P", STP_INSTR_P, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xffffffff));
            // Module CPI_Inst_Page1
            myRegs.add(new XDB::RegisterInfo("CAL_CSR", CAL_CSR, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CAL_CSR_R_HG_WE), static_cast<unsigned int>(CAL_CSR_R_HG),
                           "WE", static_cast<unsigned int>(CAL_CSR_R_LS_WE), static_cast<unsigned int>(CAL_CSR_R_LS),
                           "WE", static_cast<unsigned int>(CAL_CSR_R_HS_WE), static_cast<unsigned int>(CAL_CSR_R_HS),
                           "WE", static_cast<unsigned int>(CAL_CSR_R_LF_WE), static_cast<unsigned int>(CAL_CSR_R_LF),
                           "WE", static_cast<unsigned int>(CAL_CSR_R_HF_WE), static_cast<unsigned int>(CAL_CSR_R_HF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CAL_STAT", CAL_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CAL_TMR", CAL_TMR, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("CLK_DCSYNC", CLK_DCSYNC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIATRGDBG", DIATRGDBG, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIATRGDBG_FRC_WE), static_cast<unsigned int>(0x7ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIATRGDLY", DIATRGDLY, 0, 0x778fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIATRGDLY_PTR_WE), static_cast<unsigned int>(DIATRGDLY_PTR),
                           "WE", static_cast<unsigned int>(DIATRGDLY_PAT_SEL_WE), static_cast<unsigned int>(DIATRGDLY_PAT_SEL),
                           "WE", static_cast<unsigned int>(DIATRGDLY_DAT_WE), static_cast<unsigned int>(0x1ffffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIATRGFRM", DIATRGFRM, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIATRGFRM_EN_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INST_CSR", INST_CSR, 0, 0xf83f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(INST_CSR_PROGB_WE), static_cast<unsigned int>(INST_CSR_PROGB),
                           "WE", static_cast<unsigned int>(INST_CSR_PLL_RST_WE), static_cast<unsigned int>(INST_CSR_PLL_RST),
                           "W", static_cast<unsigned int>(INST_CSR_PLL_SYNC), static_cast<unsigned int>(INST_CSR_PLL_SYNC),
                           "WE", static_cast<unsigned int>(INST_CSR_CLK_MUX_WE), static_cast<unsigned int>(INST_CSR_CLK_MUX),
                           "WE", static_cast<unsigned int>(INST_CSR_PWR_DN_WE), static_cast<unsigned int>(INST_CSR_PWR_DN),
                           "WE", static_cast<unsigned int>(INST_CSR_COVER_WE), static_cast<unsigned int>(INST_CSR_COVER), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG2_CSR", JTAG2_CSR, 0, 0x703f7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(JTAG2_CSR_RD1_ERR), static_cast<unsigned int>(JTAG2_CSR_RD1_ERR),
                           "RC", static_cast<unsigned int>(JTAG2_CSR_RD0_ERR), static_cast<unsigned int>(JTAG2_CSR_RD0_ERR),
                           "RC", static_cast<unsigned int>(JTAG2_CSR_WR_ERR), static_cast<unsigned int>(JTAG2_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(JTAG2_CSR_GLBL_WE), static_cast<unsigned int>(0x180),
                           "WE", static_cast<unsigned int>(JTAG2_CSR_PORT_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(JTAG2_CSR_SPEED_WE), static_cast<unsigned int>(JTAG2_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG2_RD0", JTAG2_RD0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG2_RD1", JTAG2_RD1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG2_WR", JTAG2_WR, 0, 0x7ffff));
        }
#endif // INSTALL_REGTABLE
      } // End CPID

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPID::installRegTable(tbl);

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
    namespace DMD {
      namespace VIS16_BI { 
     // Begin Module Cal
        // Definitions for Cal_Cal::BI_CALS_DMM_RLYS
        constexpr  XDB::REG_ADDR_TYPE BI_CALS_DMM_RLYS = 0x44;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_LO = 0x1;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_LO_OFFSET = 0;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_LO = 0x2;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_LO_OFFSET = 1;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_LO = 0x4;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_LO_OFFSET = 2;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_HI = 0x8;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_HI_OFFSET = 3;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_HI = 0x10;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_HI_OFFSET = 4;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_HI = 0x20;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_HI_OFFSET = 5;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_HI_RESET = 0x0;
        // Definitions for Cal_Cal::BI_CALS_CAL_RLYS
        constexpr  XDB::REG_ADDR_TYPE BI_CALS_CAL_RLYS = 0x48;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_LO = 0x1;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_LO_OFFSET = 0;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_LO = 0x2;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_LO_OFFSET = 1;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_HI = 0x4;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_HI_OFFSET = 2;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_HI = 0x8;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_HI_OFFSET = 3;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_LO = 0x10;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_LO_OFFSET = 4;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_HI = 0x20;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_HI_OFFSET = 5;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_HI_RESET = 0x0;
        // Definitions for Cal_Cal::BI_CAL_EEPROM_MODE
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_EEPROM_MODE = 0x50;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_WR = 0x1;
        constexpr   int BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_WR_OFFSET = 0;
        constexpr   int BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_RD = 0x2;
        constexpr   int BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_RD_OFFSET = 1;
        constexpr   int BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_RD_RESET = 0x0;
        // Definitions for Cal_Cal::BI_CAL_EEPROM_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_EEPROM_ADDR = 0x54;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_ADDR_BI_CAL_EEPROM_ADDR = 0xfff;
        constexpr   int BI_CAL_EEPROM_ADDR_BI_CAL_EEPROM_ADDR_OFFSET = 0;
        constexpr   int BI_CAL_EEPROM_ADDR_BI_CAL_EEPROM_ADDR_RESET = 0x0;
        // Definitions for Cal_Cal::BI_CAL_EEPROM_DATA
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_EEPROM_DATA = 0x58;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_DATA_BI_CAL_EEPROM_DATA = 0xffff;
        constexpr   int BI_CAL_EEPROM_DATA_BI_CAL_EEPROM_DATA_OFFSET = 0;
        constexpr   int BI_CAL_EEPROM_DATA_BI_CAL_EEPROM_DATA_RESET = 0x0;
        // Definitions for Cal_Cal::BI_CAL_EEPROM_STATUS
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_EEPROM_STATUS = 0x5c;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WIP = 0x1;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WIP_OFFSET = 0;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WIP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WEL = 0x2;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WEL_OFFSET = 1;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL0 = 0x4;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL0_OFFSET = 2;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL1 = 0x8;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL1_OFFSET = 3;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WPEN = 0x80;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WPEN_OFFSET = 7;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WPEN_RESET = 0x0;
      // End Module Cal
      // Begin Module Debug
        // Definitions for Debug_Debug::BI_REG_TEST
        constexpr  XDB::REG_ADDR_TYPE BI_REG_TEST = 0x38;
        constexpr   XDB::REG_MASK_TYPE BI_REG_TEST_BI_REG_TEST = 0xffffffff;
        constexpr   int BI_REG_TEST_BI_REG_TEST_OFFSET = 0;
        constexpr   int BI_REG_TEST_BI_REG_TEST_RESET = 0x0;
        // Definitions for Debug_Debug::BI_PCB_ID
        constexpr  XDB::REG_ADDR_TYPE BI_PCB_ID = 0x6c;
        constexpr   XDB::REG_MASK_TYPE BI_PCB_ID_BI_PCB_ID = 0x7;
        constexpr   int BI_PCB_ID_BI_PCB_ID_OFFSET = 0;
        constexpr   int BI_PCB_ID_BI_PCB_ID_RESET = 0x0;
        // Definitions for Debug_Debug::BI_SERBUS_TX_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_SERBUS_TX_CNT = 0xe0;
        constexpr   XDB::REG_MASK_TYPE BI_SERBUS_TX_CNT_BI_SERBUS_TX_CNT = 0xffff;
        constexpr   int BI_SERBUS_TX_CNT_BI_SERBUS_TX_CNT_OFFSET = 0;
        constexpr   int BI_SERBUS_TX_CNT_BI_SERBUS_TX_CNT_RESET = 0x0;
        // Definitions for Debug_Debug::BI_SERBUS_RX_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_SERBUS_RX_CNT = 0xe4;
        constexpr   XDB::REG_MASK_TYPE BI_SERBUS_RX_CNT_BI_SERBUS_RX_CNT = 0xffff;
        constexpr   int BI_SERBUS_RX_CNT_BI_SERBUS_RX_CNT_OFFSET = 0;
        constexpr   int BI_SERBUS_RX_CNT_BI_SERBUS_RX_CNT_RESET = 0x0;
        // Definitions for Debug_Debug::BI_SERBUS_ERR_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_SERBUS_ERR_CNT = 0xe8;
        constexpr   XDB::REG_MASK_TYPE BI_SERBUS_ERR_CNT_BI_SERBUS_ERR_CNT = 0xffff;
        constexpr   int BI_SERBUS_ERR_CNT_BI_SERBUS_ERR_CNT_OFFSET = 0;
        constexpr   int BI_SERBUS_ERR_CNT_BI_SERBUS_ERR_CNT_RESET = 0x0;
        // Definitions for Debug_Debug::BI_CLK_SHIFT_TEST
        constexpr  XDB::REG_ADDR_TYPE BI_CLK_SHIFT_TEST = 0xf4;
        constexpr   XDB::REG_MASK_TYPE BI_CLK_SHIFT_TEST_BI_CLK_SHIFT_TEST = 0xffffffff;
        constexpr   int BI_CLK_SHIFT_TEST_BI_CLK_SHIFT_TEST_OFFSET = 0;
        constexpr   int BI_CLK_SHIFT_TEST_BI_CLK_SHIFT_TEST_RESET = 0x0;
        // Definitions for Debug_Debug::BI_CLK_COUNT_TEST
        constexpr  XDB::REG_ADDR_TYPE BI_CLK_COUNT_TEST = 0xf8;
        constexpr   XDB::REG_MASK_TYPE BI_CLK_COUNT_TEST_BI_CLK_COUNT_TEST = 0xffffffff;
        constexpr   int BI_CLK_COUNT_TEST_BI_CLK_COUNT_TEST_OFFSET = 0;
        constexpr   int BI_CLK_COUNT_TEST_BI_CLK_COUNT_TEST_RESET = 0x0;
        // Definitions for Debug_Debug::BI_PIN_TEST
        constexpr  XDB::REG_ADDR_TYPE BI_PIN_TEST = 0xfc;
        constexpr   XDB::REG_MASK_TYPE BI_PIN_TEST_BI_PIN_TEST = 0xf;
        constexpr   int BI_PIN_TEST_BI_PIN_TEST_OFFSET = 0;
        constexpr   int BI_PIN_TEST_BI_PIN_TEST_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRIG_RSFF_RB
        constexpr  XDB::REG_ADDR_TYPE BI_TRIG_RSFF_RB = 0xa0c;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_DIRECT = 0xff;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_DIRECT_OFFSET = 0;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_DIRECT = 0xff00;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_DIRECT_OFFSET = 8;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_PULSE = 0xff0000;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_PULSE_OFFSET = 16;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_PULSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_PULSE = 0xff000000;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_PULSE_OFFSET = 24;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_PULSE_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRIG_CNT_RB
        constexpr  XDB::REG_ADDR_TYPE BI_TRIG_CNT_RB = 0xa10;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_TX = 0xffff;
        constexpr   int BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_TX_OFFSET = 0;
        constexpr   int BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_TX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_RX = 0xffff0000;
        constexpr   int BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_RX_OFFSET = 16;
        constexpr   int BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_RX_RESET = 0x0;
      // End Module Debug
      // Begin Module JTAG
        // Definitions for JTAG_JTAG::BI_JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_CSR = 0x200;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_CSR_BI_JTAG_CSR_WAIT = 0x1;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_WAIT_OFFSET = 0;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_WAIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_CSR_BI_JTAG_CSR_TX = 0x2;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_TX_OFFSET = 1;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_TX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_CSR_BI_JTAG_CSR_EOT = 0x4;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_EOT_OFFSET = 2;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_EOT_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_BIT_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_BIT_CNT = 0x204;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT = 0xffff;
        constexpr   int BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_OFFSET = 0;
        constexpr   int BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TMS
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TMS = 0x208;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TMS_BI_JTAG_TMS = 0xffff;
        constexpr   int BI_JTAG_TMS_BI_JTAG_TMS_OFFSET = 0;
        constexpr   int BI_JTAG_TMS_BI_JTAG_TMS_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TDI
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TDI = 0x20c;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TDI_BI_JTAG_TDI = 0xffff;
        constexpr   int BI_JTAG_TDI_BI_JTAG_TDI_OFFSET = 0;
        constexpr   int BI_JTAG_TDI_BI_JTAG_TDI_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TDO
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TDO = 0x210;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TDO_BI_JTAG_TDO = 0xffff;
        constexpr   int BI_JTAG_TDO_BI_JTAG_TDO_OFFSET = 0;
        constexpr   int BI_JTAG_TDO_BI_JTAG_TDO_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TCK
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TCK = 0x214;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TCK_BI_JTAG_TCK = 0xffff;
        constexpr   int BI_JTAG_TCK_BI_JTAG_TCK_OFFSET = 0;
        constexpr   int BI_JTAG_TCK_BI_JTAG_TCK_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_DIR
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_DIR = 0x218;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_DIR_BI_JTAG_DIR = 0x1;
        constexpr   int BI_JTAG_DIR_BI_JTAG_DIR_OFFSET = 0;
        constexpr   int BI_JTAG_DIR_BI_JTAG_DIR_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_BITCNT
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_BITCNT = 0x21c;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_BITCNT_BI_JTAG_BITCNT = 0x3fff;
        constexpr   int BI_JTAG_BITCNT_BI_JTAG_BITCNT_OFFSET = 0;
        constexpr   int BI_JTAG_BITCNT_BI_JTAG_BITCNT_RESET = 0x0;
      // End Module JTAG
      // Begin Module Status
        // Definitions for Status_Status::BI_ALARM
        constexpr  XDB::REG_ADDR_TYPE BI_ALARM = 0x80;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_BI_ALARM = 0xff;
        constexpr   int BI_ALARM_BI_ALARM_OFFSET = 0;
        constexpr   int BI_ALARM_BI_ALARM_RESET = 0x0;
        // Definitions for Status_Status::BI_STORED_ALARM
        constexpr  XDB::REG_ADDR_TYPE BI_STORED_ALARM = 0x84;
        constexpr   XDB::REG_MASK_TYPE BI_STORED_ALARM_BI_STORED_ALARM = 0x7;
        constexpr   int BI_STORED_ALARM_BI_STORED_ALARM_OFFSET = 0;
        constexpr   int BI_STORED_ALARM_BI_STORED_ALARM_RESET = 0x0;
        // Definitions for Status_Status::BI_SUM_ALARM_EN
        constexpr  XDB::REG_ADDR_TYPE BI_SUM_ALARM_EN = 0x88;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_ALARM_EN_BI_SUM_ALARM_EN = 0x7;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OFFSET = 0;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_RESET = 0x0;
        // Definitions for Status_Status::BI_STORE_ALARM_EN
        constexpr  XDB::REG_ADDR_TYPE BI_STORE_ALARM_EN = 0x90;
        constexpr   XDB::REG_MASK_TYPE BI_STORE_ALARM_EN_BI_STORE_ALARM_EN = 0x7;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OFFSET = 0;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_RESET = 0x0;
        // Definitions for Status_Status::BI_ALARM_CLEAR
        constexpr  XDB::REG_ADDR_TYPE BI_ALARM_CLEAR = 0x94;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_CLEAR_BI_ALARM_CLEAR = 0x1;
        constexpr   int BI_ALARM_CLEAR_BI_ALARM_CLEAR_OFFSET = 0;
        constexpr   int BI_ALARM_CLEAR_BI_ALARM_CLEAR_RESET = 0x0;
        // Definitions for Status_Status::BI_ALARM_CLEAR2
        constexpr  XDB::REG_ADDR_TYPE BI_ALARM_CLEAR2 = 0x98;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_CLEAR2_BI_ALARM_CLEAR2 = 0x1;
        constexpr   int BI_ALARM_CLEAR2_BI_ALARM_CLEAR2_OFFSET = 0;
        constexpr   int BI_ALARM_CLEAR2_BI_ALARM_CLEAR2_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_SENSOR = 0x100;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_SENSOR_BI_TEMP1_SENSOR = 0xff80;
        constexpr   int BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_CFG = 0x104;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_CFG_BI_TEMP1_CFG = 0xff;
        constexpr   int BI_TEMP1_CFG_BI_TEMP1_CFG_OFFSET = 0;
        constexpr   int BI_TEMP1_CFG_BI_TEMP1_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_LOW_LIMIT = 0x108;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_HIGH_LIMIT = 0x10c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_SENSOR = 0x110;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_SENSOR_BI_TEMP2_SENSOR = 0xff80;
        constexpr   int BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_CFG = 0x114;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_CFG_BI_TEMP2_CFG = 0xff;
        constexpr   int BI_TEMP2_CFG_BI_TEMP2_CFG_OFFSET = 0;
        constexpr   int BI_TEMP2_CFG_BI_TEMP2_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_LOW_LIMIT = 0x118;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_HIGH_LIMIT = 0x11c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_SENSOR = 0x120;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_SENSOR_BI_TEMP3_SENSOR = 0xff80;
        constexpr   int BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_CFG = 0x124;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_CFG_BI_TEMP3_CFG = 0xff;
        constexpr   int BI_TEMP3_CFG_BI_TEMP3_CFG_OFFSET = 0;
        constexpr   int BI_TEMP3_CFG_BI_TEMP3_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_LOW_LIMIT = 0x128;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_HIGH_LIMIT = 0x12c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_SENSOR = 0x130;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_SENSOR_BI_TEMP4_SENSOR = 0xff80;
        constexpr   int BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_CFG = 0x134;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_CFG_BI_TEMP4_CFG = 0xff;
        constexpr   int BI_TEMP4_CFG_BI_TEMP4_CFG_OFFSET = 0;
        constexpr   int BI_TEMP4_CFG_BI_TEMP4_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_LOW_LIMIT = 0x138;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_HIGH_LIMIT = 0x13c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_OVR_TEMP
        constexpr  XDB::REG_ADDR_TYPE BI_OVR_TEMP = 0x140;
        constexpr   XDB::REG_MASK_TYPE BI_OVR_TEMP_BI_OVR_TEMP = 0xf;
        constexpr   int BI_OVR_TEMP_BI_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_OVR_TEMP_BI_OVR_TEMP_RESET = 0x0;
      // End Module Status
      // Begin Module System
        // Definitions for System_System::BI_REV
        constexpr  XDB::REG_ADDR_TYPE BI_REV = 0x30;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_REVISION = 0xff;
        constexpr   int BI_REV_BI_REV_REVISION_OFFSET = 0;
        constexpr   int BI_REV_BI_REV_REVISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_VERSION = 0xff00;
        constexpr   int BI_REV_BI_REV_VERSION_OFFSET = 8;
        constexpr   int BI_REV_BI_REV_VERSION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_TYPE = 0xff0000;
        constexpr   int BI_REV_BI_REV_TYPE_OFFSET = 16;
        constexpr   int BI_REV_BI_REV_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_SLOT = 0xff000000;
        constexpr   int BI_REV_BI_REV_SLOT_OFFSET = 24;
        constexpr   int BI_REV_BI_REV_SLOT_RESET = 0x0;
        // Definitions for System_System::BI_PLD_VER
        constexpr  XDB::REG_ADDR_TYPE BI_PLD_VER = 0x34;
        constexpr   XDB::REG_MASK_TYPE BI_PLD_VER_BI_PLD_VER_SEL = 0xf;
        constexpr   int BI_PLD_VER_BI_PLD_VER_SEL_OFFSET = 0;
        constexpr   int BI_PLD_VER_BI_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_PLD_VER_BI_PLD_VER_RB = 0xffff;
        constexpr   int BI_PLD_VER_BI_PLD_VER_RB_OFFSET = 0;
        constexpr   int BI_PLD_VER_BI_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::BI_SUPPLY_EN
        constexpr  XDB::REG_ADDR_TYPE BI_SUPPLY_EN = 0x3c;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_N12 = 0x1;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N12_OFFSET = 0;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_N24 = 0x2;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N24_OFFSET = 1;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N24_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_N36 = 0x4;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N36_OFFSET = 2;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_N72 = 0x8;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N72_OFFSET = 3;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N72_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_P12 = 0x10;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P12_OFFSET = 4;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_P24 = 0x20;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P24_OFFSET = 5;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P24_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_P36 = 0x40;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P36_OFFSET = 6;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_P72 = 0x80;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P72_OFFSET = 7;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P72_RESET = 0x0;
        // Definitions for System_System::BI_COVER_CLOSE_DISABLE
        constexpr  XDB::REG_ADDR_TYPE BI_COVER_CLOSE_DISABLE = 0x4c;
        constexpr   XDB::REG_MASK_TYPE BI_COVER_CLOSE_DISABLE_BI_COVER_CLOSE_DISABLE = 0x1;
        constexpr   int BI_COVER_CLOSE_DISABLE_BI_COVER_CLOSE_DISABLE_OFFSET = 0;
        constexpr   int BI_COVER_CLOSE_DISABLE_BI_COVER_CLOSE_DISABLE_RESET = 0x0;
        // Definitions for System_System::BI_PIC_CTRL
        constexpr  XDB::REG_ADDR_TYPE BI_PIC_CTRL = 0x70;
        constexpr   XDB::REG_MASK_TYPE BI_PIC_CTRL_BI_PIC_CTRL = 0x3;
        constexpr   int BI_PIC_CTRL_BI_PIC_CTRL_OFFSET = 0;
        constexpr   int BI_PIC_CTRL_BI_PIC_CTRL_RESET = 0x0;
        // Definitions for System_System::BI_RST
        constexpr  XDB::REG_ADDR_TYPE BI_RST = 0x74;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_RESET_IF = 0x1;
        constexpr   int BI_RST_BI_RST_RESET_IF_OFFSET = 0;
        constexpr   int BI_RST_BI_RST_RESET_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_REG_IF = 0x2;
        constexpr   int BI_RST_BI_RST_INIT_REG_IF_OFFSET = 1;
        constexpr   int BI_RST_BI_RST_INIT_REG_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_OPT_IF = 0x4;
        constexpr   int BI_RST_BI_RST_INIT_OPT_IF_OFFSET = 2;
        constexpr   int BI_RST_BI_RST_INIT_OPT_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_WAIT_POW = 0x8;
        constexpr   int BI_RST_BI_RST_WAIT_POW_OFFSET = 3;
        constexpr   int BI_RST_BI_RST_WAIT_POW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_RESET_F = 0x10;
        constexpr   int BI_RST_BI_RST_RESET_F_OFFSET = 4;
        constexpr   int BI_RST_BI_RST_RESET_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_REG_F = 0x20;
        constexpr   int BI_RST_BI_RST_INIT_REG_F_OFFSET = 5;
        constexpr   int BI_RST_BI_RST_INIT_REG_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_OPT_F = 0x40;
        constexpr   int BI_RST_BI_RST_INIT_OPT_F_OFFSET = 6;
        constexpr   int BI_RST_BI_RST_INIT_OPT_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_RDY = 0x80;
        constexpr   int BI_RST_BI_RST_RDY_OFFSET = 7;
        constexpr   int BI_RST_BI_RST_RDY_RESET = 0x0;
        // Definitions for System_System::BI_PLD_BUILD
        constexpr  XDB::REG_ADDR_TYPE BI_PLD_BUILD = 0xec;
        constexpr   XDB::REG_MASK_TYPE BI_PLD_BUILD_BI_PLD_BUILD = 0xffffffff;
        constexpr   int BI_PLD_BUILD_BI_PLD_BUILD_OFFSET = 0;
        constexpr   int BI_PLD_BUILD_BI_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::BI_CH_MASK
        constexpr  XDB::REG_ADDR_TYPE BI_CH_MASK = 0x3f4;
        constexpr   XDB::REG_MASK_TYPE BI_CH_MASK_BI_CH_MASK = 0xffff;
        constexpr   int BI_CH_MASK_BI_CH_MASK_OFFSET = 0;
        constexpr   int BI_CH_MASK_BI_CH_MASK_RESET = 0x0;
      // End Module System
      // Begin Module Trigger
        // Definitions for Trigger_Trigger::BI_TRIG_EXT_EN
        constexpr  XDB::REG_ADDR_TYPE BI_TRIG_EXT_EN = 0xa00;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_IN = 0xff;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_IN_OFFSET = 0;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT = 0xff00;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_OFFSET = 8;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_DRIVER = 0xff0000;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_DRIVER_OFFSET = 16;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_DRIVER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_LOOPBACK = 0xff000000;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_LOOPBACK_OFFSET = 24;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_LOOPBACK_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_TRIG_IC_RB
        constexpr  XDB::REG_ADDR_TYPE BI_TRIG_IC_RB = 0xa04;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_DIRECT = 0xff;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_DIRECT_OFFSET = 0;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_DIRECT = 0xff00;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_DIRECT_OFFSET = 8;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_PULSE = 0xff0000;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_PULSE_OFFSET = 16;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_PULSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_PULSE = 0xff000000;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_PULSE_OFFSET = 24;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_PULSE_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_TRIG_BP_RB
        constexpr  XDB::REG_ADDR_TYPE BI_TRIG_BP_RB = 0xa08;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_DIRECT = 0xff;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_DIRECT_OFFSET = 0;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_DIRECT = 0xff00;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_DIRECT_OFFSET = 8;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_PULSE = 0xff0000;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_PULSE_OFFSET = 16;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_PULSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_PULSE = 0xff000000;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_PULSE_OFFSET = 24;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_PULSE_RESET = 0x0;
        // End Module Trigger
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("VIS16_BI");
            // Module Cal
            myRegs.add(new XDB::RegisterInfo("BI_CALS_CAL_RLYS", BI_CALS_CAL_RLYS, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_CALS_DMM_RLYS", BI_CALS_DMM_RLYS, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_EEPROM_ADDR", BI_CAL_EEPROM_ADDR, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_EEPROM_DATA", BI_CAL_EEPROM_DATA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_EEPROM_MODE", BI_CAL_EEPROM_MODE, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_EEPROM_STATUS", BI_CAL_EEPROM_STATUS, 0, 0x0));
            // Module Debug
            myRegs.add(new XDB::RegisterInfo("BI_CLK_COUNT_TEST", BI_CLK_COUNT_TEST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_CLK_SHIFT_TEST", BI_CLK_SHIFT_TEST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_PCB_ID", BI_PCB_ID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_PIN_TEST", BI_PIN_TEST, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("BI_REG_TEST", BI_REG_TEST, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_SERBUS_ERR_CNT", BI_SERBUS_ERR_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SERBUS_RX_CNT", BI_SERBUS_RX_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SERBUS_TX_CNT", BI_SERBUS_TX_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRIG_CNT_RB", BI_TRIG_CNT_RB, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRIG_RSFF_RB", BI_TRIG_RSFF_RB, 0, 0x0));
            // Module JTAG
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_BITCNT", BI_JTAG_BITCNT, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_BIT_CNT", BI_JTAG_BIT_CNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_CSR", BI_JTAG_CSR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_DIR", BI_JTAG_DIR, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TCK", BI_JTAG_TCK, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TDI", BI_JTAG_TDI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TDO", BI_JTAG_TDO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TMS", BI_JTAG_TMS, 0, 0xffff));
            // Module Status
            myRegs.add(new XDB::RegisterInfo("BI_ALARM", BI_ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_ALARM_CLEAR", BI_ALARM_CLEAR, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BI_ALARM_CLEAR_BI_ALARM_CLEAR), static_cast<unsigned int>(BI_ALARM_CLEAR_BI_ALARM_CLEAR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BI_ALARM_CLEAR2", BI_ALARM_CLEAR2, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BI_ALARM_CLEAR2_BI_ALARM_CLEAR2), static_cast<unsigned int>(BI_ALARM_CLEAR2_BI_ALARM_CLEAR2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BI_OVR_TEMP", BI_OVR_TEMP, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_STORED_ALARM", BI_STORED_ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_STORE_ALARM_EN", BI_STORE_ALARM_EN, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("BI_SUM_ALARM_EN", BI_SUM_ALARM_EN, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BI_SUM_ALARM_EN_BI_SUM_ALARM_EN), static_cast<unsigned int>(BI_SUM_ALARM_EN_BI_SUM_ALARM_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_CFG", BI_TEMP1_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_HIGH_LIMIT", BI_TEMP1_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_LOW_LIMIT", BI_TEMP1_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_SENSOR", BI_TEMP1_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_CFG", BI_TEMP2_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_HIGH_LIMIT", BI_TEMP2_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_LOW_LIMIT", BI_TEMP2_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_SENSOR", BI_TEMP2_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_CFG", BI_TEMP3_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_HIGH_LIMIT", BI_TEMP3_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_LOW_LIMIT", BI_TEMP3_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_SENSOR", BI_TEMP3_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_CFG", BI_TEMP4_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_HIGH_LIMIT", BI_TEMP4_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_LOW_LIMIT", BI_TEMP4_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_SENSOR", BI_TEMP4_SENSOR, 0, 0x0));
            // Module System
            myRegs.add(new XDB::RegisterInfo("BI_CH_MASK", BI_CH_MASK, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_COVER_CLOSE_DISABLE", BI_COVER_CLOSE_DISABLE, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_PIC_CTRL", BI_PIC_CTRL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_PLD_BUILD", BI_PLD_BUILD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_PLD_VER", BI_PLD_VER, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("BI_REV", BI_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_RST", BI_RST, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_SUPPLY_EN", BI_SUPPLY_EN, 0, 0xff));
            // Module Trigger
            myRegs.add(new XDB::RegisterInfo("BI_TRIG_BP_RB", BI_TRIG_BP_RB, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRIG_EXT_EN", BI_TRIG_EXT_EN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_TRIG_IC_RB", BI_TRIG_IC_RB, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End VIS16_BI
      namespace VIS16_IC { 
     // Begin Module Cal
        // Definitions for Cal_Cal::IC_CAL_GAIN_OFFSET
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_GAIN_OFFSET = 0x180800;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_GAIN_OFFSET_IC_CAL_GAIN_OFFSET = 0x7ff;
        constexpr   int IC_CAL_GAIN_OFFSET_IC_CAL_GAIN_OFFSET_OFFSET = 0;
        constexpr   int IC_CAL_GAIN_OFFSET_IC_CAL_GAIN_OFFSET_RESET = 0x0;
        // Definitions for Cal_Cal::IC_CAL_VOLTAGE_CMRR
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_VOLTAGE_CMRR = 0x1809e0;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_VOLTAGE_CMRR_IC_CAL_VOLTAGE_CMRR = 0xff;
        constexpr   int IC_CAL_VOLTAGE_CMRR_IC_CAL_VOLTAGE_CMRR_OFFSET = 0;
        constexpr   int IC_CAL_VOLTAGE_CMRR_IC_CAL_VOLTAGE_CMRR_RESET = 0x0;
        // Definitions for Cal_Cal::IC_CAL_CURRENT_CMRR
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_CURRENT_CMRR = 0x1809e4;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_CURRENT_CMRR_IC_CAL_CURRENT_CMRR = 0xff;
        constexpr   int IC_CAL_CURRENT_CMRR_IC_CAL_CURRENT_CMRR_OFFSET = 0;
        constexpr   int IC_CAL_CURRENT_CMRR_IC_CAL_CURRENT_CMRR_RESET = 0x0;
        // Definitions for Cal_Cal::IC_CAL_DIFFAMP_CMRR
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_DIFFAMP_CMRR = 0x1809e8;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_DIFFAMP_CMRR_IC_CAL_DIFFAMP_CMRR = 0xffff;
        constexpr   int IC_CAL_DIFFAMP_CMRR_IC_CAL_DIFFAMP_CMRR_OFFSET = 0;
        constexpr   int IC_CAL_DIFFAMP_CMRR_IC_CAL_DIFFAMP_CMRR_RESET = 0x0;
      // End Module Cal
      // Begin Module Comparator
        // Definitions for Comparator_Comparator::IC_COMP_V1_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_V1_DAC = 0x180500;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_V1_DAC_IC_COMP_V1_DAC = 0xffff;
        constexpr   int IC_COMP_V1_DAC_IC_COMP_V1_DAC_OFFSET = 0;
        constexpr   int IC_COMP_V1_DAC_IC_COMP_V1_DAC_RESET = 0x0;
        // Definitions for Comparator_Comparator::IC_COMP_V2_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_V2_DAC = 0x180504;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_V2_DAC_IC_COMP_V2_DAC = 0xffff;
        constexpr   int IC_COMP_V2_DAC_IC_COMP_V2_DAC_OFFSET = 0;
        constexpr   int IC_COMP_V2_DAC_IC_COMP_V2_DAC_RESET = 0x0;
        // Definitions for Comparator_Comparator::IC_COMP_I1_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_I1_DAC = 0x180508;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_I1_DAC_IC_COMP_I1_DAC = 0xffff;
        constexpr   int IC_COMP_I1_DAC_IC_COMP_I1_DAC_OFFSET = 0;
        constexpr   int IC_COMP_I1_DAC_IC_COMP_I1_DAC_RESET = 0x0;
        // Definitions for Comparator_Comparator::IC_COMP_I2_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_I2_DAC = 0x18050c;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_I2_DAC_IC_COMP_I2_DAC = 0xffff;
        constexpr   int IC_COMP_I2_DAC_IC_COMP_I2_DAC_OFFSET = 0;
        constexpr   int IC_COMP_I2_DAC_IC_COMP_I2_DAC_RESET = 0x0;
      // End Module Comparator
      // Begin Module Gate
        // Definitions for Gate_Gate::IC_SGT_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_EXT_SELECT = 0x180100;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_EXT_SELECT_EXT_START_SEL = 0x1f;
        constexpr   int IC_SGT_EXT_SELECT_EXT_START_SEL_OFFSET = 0;
        constexpr   int IC_SGT_EXT_SELECT_EXT_START_SEL_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_SELECT = 0x180104;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_SELECT_IC_SGT_SELECT = 0x7;
        constexpr   int IC_SGT_SELECT_IC_SGT_SELECT_OFFSET = 0;
        constexpr   int IC_SGT_SELECT_IC_SGT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_TIMER = 0x180108;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_TIMER_TIMER_START_IN_SEL = 0x3;
        constexpr   int IC_SGT_TIMER_TIMER_START_IN_SEL_OFFSET = 0;
        constexpr   int IC_SGT_TIMER_TIMER_START_IN_SEL_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_TIMER_PULSE_LOW = 0x18010c;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_TIMER_PULSE_LOW_IC_SGT_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_SGT_TIMER_PULSE_LOW_IC_SGT_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_SGT_TIMER_PULSE_LOW_IC_SGT_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_TIMER_PULSE_HIGH = 0x180110;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_TIMER_PULSE_HIGH_IC_SGT_TIMER_PULSE_HIGH = 0x3ff;
        constexpr   int IC_SGT_TIMER_PULSE_HIGH_IC_SGT_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_SGT_TIMER_PULSE_HIGH_IC_SGT_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_TIMER_DELAY_LOW = 0x180114;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_TIMER_DELAY_LOW_IC_SGT_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_SGT_TIMER_DELAY_LOW_IC_SGT_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_SGT_TIMER_DELAY_LOW_IC_SGT_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_TIMER_DELAY_HIGH = 0x180118;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_TIMER_DELAY_HIGH_IC_SGT_TIMER_DELAY_HIGH = 0x3ff;
        constexpr   int IC_SGT_TIMER_DELAY_HIGH_IC_SGT_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_SGT_TIMER_DELAY_HIGH_IC_SGT_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_POLARITY = 0x18011c;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_POLARITY_IC_SGT_POLARITY = 0xffff;
        constexpr   int IC_SGT_POLARITY_IC_SGT_POLARITY_OFFSET = 0;
        constexpr   int IC_SGT_POLARITY_IC_SGT_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_EXT_SELECT = 0x180120;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_EXT_SELECT_IC_CGT_EXT_SELECT = 0xffff;
        constexpr   int IC_CGT_EXT_SELECT_IC_CGT_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_CGT_EXT_SELECT_IC_CGT_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_SELECT = 0x180124;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_SELECT_IC_CGT_SELECT = 0xffff;
        constexpr   int IC_CGT_SELECT_IC_CGT_SELECT_OFFSET = 0;
        constexpr   int IC_CGT_SELECT_IC_CGT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_TIMER = 0x180128;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_TIMER_IC_CGT_TIMER = 0xffff;
        constexpr   int IC_CGT_TIMER_IC_CGT_TIMER_OFFSET = 0;
        constexpr   int IC_CGT_TIMER_IC_CGT_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_TIMER_PULSE_LOW = 0x18012c;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_TIMER_PULSE_LOW_IC_CGT_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_CGT_TIMER_PULSE_LOW_IC_CGT_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_CGT_TIMER_PULSE_LOW_IC_CGT_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_TIMER_PULSE_HIGH = 0x180130;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_TIMER_PULSE_HIGH_IC_CGT_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_CGT_TIMER_PULSE_HIGH_IC_CGT_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_CGT_TIMER_PULSE_HIGH_IC_CGT_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_TIMER_DELAY_LOW = 0x180134;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_TIMER_DELAY_LOW_IC_CGT_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_CGT_TIMER_DELAY_LOW_IC_CGT_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_CGT_TIMER_DELAY_LOW_IC_CGT_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_TIMER_DELAY_HIGH = 0x180138;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_TIMER_DELAY_HIGH_IC_CGT_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_CGT_TIMER_DELAY_HIGH_IC_CGT_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_CGT_TIMER_DELAY_HIGH_IC_CGT_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_POLARITY = 0x18013c;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_POLARITY_IC_CGT_POLARITY = 0xffff;
        constexpr   int IC_CGT_POLARITY_IC_CGT_POLARITY_OFFSET = 0;
        constexpr   int IC_CGT_POLARITY_IC_CGT_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_EXT_SELECT = 0x180140;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_EXT_SELECT_IC_MGT_EXT_SELECT = 0xffff;
        constexpr   int IC_MGT_EXT_SELECT_IC_MGT_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_MGT_EXT_SELECT_IC_MGT_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_SELECT = 0x180144;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_SELECT_IC_MGT_SELECT = 0xffff;
        constexpr   int IC_MGT_SELECT_IC_MGT_SELECT_OFFSET = 0;
        constexpr   int IC_MGT_SELECT_IC_MGT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_TIMER = 0x180148;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_TIMER_IC_MGT_TIMER = 0xffff;
        constexpr   int IC_MGT_TIMER_IC_MGT_TIMER_OFFSET = 0;
        constexpr   int IC_MGT_TIMER_IC_MGT_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_TIMER_PULSE_LOW = 0x18014c;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_TIMER_PULSE_LOW_IC_MGT_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_MGT_TIMER_PULSE_LOW_IC_MGT_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_MGT_TIMER_PULSE_LOW_IC_MGT_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_TIMER_PULSE_HIGH = 0x180150;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_TIMER_PULSE_HIGH_IC_MGT_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_MGT_TIMER_PULSE_HIGH_IC_MGT_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_MGT_TIMER_PULSE_HIGH_IC_MGT_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_TIMER_DELAY_LOW = 0x180154;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_TIMER_DELAY_LOW_IC_MGT_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_MGT_TIMER_DELAY_LOW_IC_MGT_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_MGT_TIMER_DELAY_LOW_IC_MGT_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_TIMER_DELAY_HIGH = 0x180158;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_TIMER_DELAY_HIGH_IC_MGT_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_MGT_TIMER_DELAY_HIGH_IC_MGT_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_MGT_TIMER_DELAY_HIGH_IC_MGT_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_POLARITY = 0x18015c;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_POLARITY_IC_MGT_POLARITY = 0xffff;
        constexpr   int IC_MGT_POLARITY_IC_MGT_POLARITY_OFFSET = 0;
        constexpr   int IC_MGT_POLARITY_IC_MGT_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_EXT_SELECT = 0x180160;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_EXT_SELECT_IC_OGTL_EXT_SELECT = 0xffff;
        constexpr   int IC_OGTL_EXT_SELECT_IC_OGTL_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_OGTL_EXT_SELECT_IC_OGTL_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_SELECT = 0x180164;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_SELECT_IC_OGTL_SELECT = 0xffff;
        constexpr   int IC_OGTL_SELECT_IC_OGTL_SELECT_OFFSET = 0;
        constexpr   int IC_OGTL_SELECT_IC_OGTL_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_TIMER = 0x180168;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_TIMER_IC_OGTL_TIMER = 0xffff;
        constexpr   int IC_OGTL_TIMER_IC_OGTL_TIMER_OFFSET = 0;
        constexpr   int IC_OGTL_TIMER_IC_OGTL_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_TIMER_PULSE_LOW = 0x18016c;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_TIMER_PULSE_LOW_IC_OGTL_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_OGTL_TIMER_PULSE_LOW_IC_OGTL_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_OGTL_TIMER_PULSE_LOW_IC_OGTL_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_TIMER_PULSE_HIGH = 0x180170;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_TIMER_PULSE_HIGH_IC_OGTL_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_OGTL_TIMER_PULSE_HIGH_IC_OGTL_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_OGTL_TIMER_PULSE_HIGH_IC_OGTL_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_TIMER__DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_TIMER__DELAY_LOW = 0x180174;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_TIMER__DELAY_LOW_IC_OGTL_TIMER__DELAY_LOW = 0xffff;
        constexpr   int IC_OGTL_TIMER__DELAY_LOW_IC_OGTL_TIMER__DELAY_LOW_OFFSET = 0;
        constexpr   int IC_OGTL_TIMER__DELAY_LOW_IC_OGTL_TIMER__DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_TIMER_DELAY_HIGH = 0x180178;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_TIMER_DELAY_HIGH_IC_OGTL_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_OGTL_TIMER_DELAY_HIGH_IC_OGTL_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_OGTL_TIMER_DELAY_HIGH_IC_OGTL_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_POLARITY = 0x18017c;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_POLARITY_IC_OGTL_POLARITY = 0xffff;
        constexpr   int IC_OGTL_POLARITY_IC_OGTL_POLARITY_OFFSET = 0;
        constexpr   int IC_OGTL_POLARITY_IC_OGTL_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_EXT_SELECT = 0x180180;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_EXT_SELECT_IC_OGTH_EXT_SELECT = 0xffff;
        constexpr   int IC_OGTH_EXT_SELECT_IC_OGTH_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_OGTH_EXT_SELECT_IC_OGTH_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_SELECT = 0x180184;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_SELECT_IC_OGTH_SELECT = 0xffff;
        constexpr   int IC_OGTH_SELECT_IC_OGTH_SELECT_OFFSET = 0;
        constexpr   int IC_OGTH_SELECT_IC_OGTH_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_TIMER = 0x180188;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_TIMER_IC_OGTH_TIMER = 0xffff;
        constexpr   int IC_OGTH_TIMER_IC_OGTH_TIMER_OFFSET = 0;
        constexpr   int IC_OGTH_TIMER_IC_OGTH_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_TIMER_PULSE_LOW = 0x18018c;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_TIMER_PULSE_LOW_IC_OGTH_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_OGTH_TIMER_PULSE_LOW_IC_OGTH_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_OGTH_TIMER_PULSE_LOW_IC_OGTH_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_TIMER_PULSE_HIGH = 0x180190;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_TIMER_PULSE_HIGH_IC_OGTH_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_OGTH_TIMER_PULSE_HIGH_IC_OGTH_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_OGTH_TIMER_PULSE_HIGH_IC_OGTH_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_TIMER_DELAY_LOW = 0x180194;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_TIMER_DELAY_LOW_IC_OGTH_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_OGTH_TIMER_DELAY_LOW_IC_OGTH_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_OGTH_TIMER_DELAY_LOW_IC_OGTH_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_TIMER_DELAY_HIGH = 0x180198;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_TIMER_DELAY_HIGH_IC_OGTH_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_OGTH_TIMER_DELAY_HIGH_IC_OGTH_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_OGTH_TIMER_DELAY_HIGH_IC_OGTH_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_POLARITY = 0x18019c;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_POLARITY_IC_OGTH_POLARITY = 0xffff;
        constexpr   int IC_OGTH_POLARITY_IC_OGTH_POLARITY_OFFSET = 0;
        constexpr   int IC_OGTH_POLARITY_IC_OGTH_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_SELECT = 0x180364;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_SELECT_SEL0 = 0x1;
        constexpr   int IC_MEAS_SELECT_SEL0_OFFSET = 0;
        constexpr   int IC_MEAS_SELECT_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_SELECT_SEL1 = 0x2;
        constexpr   int IC_MEAS_SELECT_SEL1_OFFSET = 1;
        constexpr   int IC_MEAS_SELECT_SEL1_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TIMER = 0x180368;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TIMER_TIMER_IN_SEL = 0x1;
        constexpr   int IC_MEAS_TIMER_TIMER_IN_SEL_OFFSET = 0;
        constexpr   int IC_MEAS_TIMER_TIMER_IN_SEL_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TIMER_PULSE_LOW = 0x18036c;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TIMER_PULSE_LOW_IC_MEAS_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_MEAS_TIMER_PULSE_LOW_IC_MEAS_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_TIMER_PULSE_LOW_IC_MEAS_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TIMER_PULSE_HIGH = 0x180370;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TIMER_PULSE_HIGH_MEAS_PULSE = 0x3ff;
        constexpr   int IC_MEAS_TIMER_PULSE_HIGH_MEAS_PULSE_OFFSET = 0;
        constexpr   int IC_MEAS_TIMER_PULSE_HIGH_MEAS_PULSE_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TIMER_DELAY_LOW = 0x180374;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TIMER_DELAY_LOW_IC_MEAS_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_MEAS_TIMER_DELAY_LOW_IC_MEAS_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_TIMER_DELAY_LOW_IC_MEAS_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TIMER_DELAY_HIGH = 0x180378;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TIMER_DELAY_HIGH_MEAS_DELAY = 0x3ff;
        constexpr   int IC_MEAS_TIMER_DELAY_HIGH_MEAS_DELAY_OFFSET = 0;
        constexpr   int IC_MEAS_TIMER_DELAY_HIGH_MEAS_DELAY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_POLARITY = 0x18037c;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_POLARITY_TIMER_OUT_POLARITY = 0x1;
        constexpr   int IC_MEAS_POLARITY_TIMER_OUT_POLARITY_OFFSET = 0;
        constexpr   int IC_MEAS_POLARITY_TIMER_OUT_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_EXT_SELECT = 0x180440;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_EXT_SELECT_EXT_SEL = 0x1f;
        constexpr   int IC_GEN_EXT_SELECT_EXT_SEL_OFFSET = 0;
        constexpr   int IC_GEN_EXT_SELECT_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_EXT_SELECT_EXT_INVERT = 0x20;
        constexpr   int IC_GEN_EXT_SELECT_EXT_INVERT_OFFSET = 5;
        constexpr   int IC_GEN_EXT_SELECT_EXT_INVERT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_SELECT = 0x180444;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_SELECT_SEL0 = 0x1;
        constexpr   int IC_GEN_SELECT_SEL0_OFFSET = 0;
        constexpr   int IC_GEN_SELECT_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_SELECT_SEL1 = 0x2;
        constexpr   int IC_GEN_SELECT_SEL1_OFFSET = 1;
        constexpr   int IC_GEN_SELECT_SEL1_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_TIMER = 0x180448;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_TIMER_TIMER_IN_SEL = 0x1;
        constexpr   int IC_GEN_TIMER_TIMER_IN_SEL_OFFSET = 0;
        constexpr   int IC_GEN_TIMER_TIMER_IN_SEL_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_TIMER_PULSE_LOW = 0x18044c;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_TIMER_PULSE_LOW_IC_GEN_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_GEN_TIMER_PULSE_LOW_IC_GEN_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_GEN_TIMER_PULSE_LOW_IC_GEN_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_TIMER_PULSE_HIGH = 0x180450;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_TIMER_PULSE_HIGH_IC_GEN_TIMER_PULSE_HIGH = 0x3ff;
        constexpr   int IC_GEN_TIMER_PULSE_HIGH_IC_GEN_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_GEN_TIMER_PULSE_HIGH_IC_GEN_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_TIMER_DELAY_LOW = 0x180454;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_TIMER_DELAY_LOW_IC_GEN_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_GEN_TIMER_DELAY_LOW_IC_GEN_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_GEN_TIMER_DELAY_LOW_IC_GEN_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_TIMER_DELAY_HIGH = 0x180458;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_TIMER_DELAY_HIGH_GEN_DELAY = 0x3ff;
        constexpr   int IC_GEN_TIMER_DELAY_HIGH_GEN_DELAY_OFFSET = 0;
        constexpr   int IC_GEN_TIMER_DELAY_HIGH_GEN_DELAY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_POLARITY = 0x18045c;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_POLARITY_TIMER_OUT_POLARITY = 0x1;
        constexpr   int IC_GEN_POLARITY_TIMER_OUT_POLARITY_OFFSET = 0;
        constexpr   int IC_GEN_POLARITY_TIMER_OUT_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_EXT_SELECT = 0x180640;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_EXT_SELECT_IC_TMU_EXT_SELECT = 0xffff;
        constexpr   int IC_TMU_EXT_SELECT_IC_TMU_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_TMU_EXT_SELECT_IC_TMU_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_SELECT = 0x180644;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_SELECT_IC_TMU_SELECT = 0xffff;
        constexpr   int IC_TMU_SELECT_IC_TMU_SELECT_OFFSET = 0;
        constexpr   int IC_TMU_SELECT_IC_TMU_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_TIMER = 0x180648;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_TIMER_IC_TMU_TIMER = 0xffff;
        constexpr   int IC_TMU_TIMER_IC_TMU_TIMER_OFFSET = 0;
        constexpr   int IC_TMU_TIMER_IC_TMU_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_TIMER_PULSE_LOW = 0x18064c;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_TIMER_PULSE_LOW_IC_TMU_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_TMU_TIMER_PULSE_LOW_IC_TMU_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_TMU_TIMER_PULSE_LOW_IC_TMU_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_TIMER_PULSE_HIGH = 0x180650;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_TIMER_PULSE_HIGH_IC_TMU_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_TMU_TIMER_PULSE_HIGH_IC_TMU_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_TMU_TIMER_PULSE_HIGH_IC_TMU_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_TIMER_DELAY_LOW = 0x180654;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_TIMER_DELAY_LOW_IC_TMU_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_TMU_TIMER_DELAY_LOW_IC_TMU_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_TMU_TIMER_DELAY_LOW_IC_TMU_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_TIMER_DELAY_HIGH = 0x180658;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_TIMER_DELAY_HIGH_IC_TMU_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_TMU_TIMER_DELAY_HIGH_IC_TMU_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_TMU_TIMER_DELAY_HIGH_IC_TMU_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_POLARITY = 0x18065c;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_POLARITY_IC_TMU_POLARITY = 0xffff;
        constexpr   int IC_TMU_POLARITY_IC_TMU_POLARITY_OFFSET = 0;
        constexpr   int IC_TMU_POLARITY_IC_TMU_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_EXT_SELECT = 0x180460;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_EXT_SELECT_IC_GCLK_EXT_SELECT = 0xffff;
        constexpr   int IC_GCLK_EXT_SELECT_IC_GCLK_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_GCLK_EXT_SELECT_IC_GCLK_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_SELECT = 0x180464;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_SELECT_IC_GCLK_SELECT = 0xffff;
        constexpr   int IC_GCLK_SELECT_IC_GCLK_SELECT_OFFSET = 0;
        constexpr   int IC_GCLK_SELECT_IC_GCLK_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_TIMER = 0x180468;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_TIMER_IC_GCLK_TIMER = 0xffff;
        constexpr   int IC_GCLK_TIMER_IC_GCLK_TIMER_OFFSET = 0;
        constexpr   int IC_GCLK_TIMER_IC_GCLK_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_TIMER_PULSE_LOW = 0x18046c;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_TIMER_PULSE_LOW_IC_GCLK_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_GCLK_TIMER_PULSE_LOW_IC_GCLK_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_GCLK_TIMER_PULSE_LOW_IC_GCLK_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_TIMER_PULSE_HIGH = 0x180470;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_TIMER_PULSE_HIGH_IC_GCLK_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_GCLK_TIMER_PULSE_HIGH_IC_GCLK_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_GCLK_TIMER_PULSE_HIGH_IC_GCLK_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_TIMER_DELAY_LOW = 0x180474;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_TIMER_DELAY_LOW_IC_GCLK_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_GCLK_TIMER_DELAY_LOW_IC_GCLK_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_GCLK_TIMER_DELAY_LOW_IC_GCLK_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_TIMER_DELAY_HIGH = 0x180478;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_TIMER_DELAY_HIGH_IC_GCLK_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_GCLK_TIMER_DELAY_HIGH_IC_GCLK_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_GCLK_TIMER_DELAY_HIGH_IC_GCLK_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_POLARITY = 0x18047c;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_POLARITY_IC_GCLK_POLARITY = 0xffff;
        constexpr   int IC_GCLK_POLARITY_IC_GCLK_POLARITY_OFFSET = 0;
        constexpr   int IC_GCLK_POLARITY_IC_GCLK_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_ERS_ARM_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_ERS_ARM_TIMER = 0x180660;
        constexpr   XDB::REG_MASK_TYPE IC_ERS_ARM_TIMER_IC_ERS_ARM_TIMER = 0xffff;
        constexpr   int IC_ERS_ARM_TIMER_IC_ERS_ARM_TIMER_OFFSET = 0;
        constexpr   int IC_ERS_ARM_TIMER_IC_ERS_ARM_TIMER_RESET = 0x0;
      // End Module Gate
      // Begin Module Generator
        // Definitions for Generator_Generator::IC_GEN_FREQ_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_FREQ_LOW = 0x180400;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_FREQ_LOW_IC_GEN_FREQ_LOW = 0xffff;
        constexpr   int IC_GEN_FREQ_LOW_IC_GEN_FREQ_LOW_OFFSET = 0;
        constexpr   int IC_GEN_FREQ_LOW_IC_GEN_FREQ_LOW_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_FREQ_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_FREQ_HIGH = 0x180404;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_FREQ_HIGH_IC_GEN_FREQ_HIGH = 0x3ff;
        constexpr   int IC_GEN_FREQ_HIGH_IC_GEN_FREQ_HIGH_OFFSET = 0;
        constexpr   int IC_GEN_FREQ_HIGH_IC_GEN_FREQ_HIGH_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_START_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_START_VALUE = 0x180408;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_START_VALUE_IC_GEN_START_VALUE = 0xffff;
        constexpr   int IC_GEN_START_VALUE_IC_GEN_START_VALUE_OFFSET = 0;
        constexpr   int IC_GEN_START_VALUE_IC_GEN_START_VALUE_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_STOP_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_STOP_VALUE = 0x18040c;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_STOP_VALUE_IC_GEN_STOP_VALUE = 0xffff;
        constexpr   int IC_GEN_STOP_VALUE_IC_GEN_STOP_VALUE_OFFSET = 0;
        constexpr   int IC_GEN_STOP_VALUE_IC_GEN_STOP_VALUE_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_AMPLITUDE
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_AMPLITUDE = 0x180410;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_AMPLITUDE_IC_GEN_AMPLITUDE = 0xffff;
        constexpr   int IC_GEN_AMPLITUDE_IC_GEN_AMPLITUDE_OFFSET = 0;
        constexpr   int IC_GEN_AMPLITUDE_IC_GEN_AMPLITUDE_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_INITIAL_POS
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_INITIAL_POS = 0x180414;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_INITIAL_POS_IC_GEN_INITIAL_POS = 0xffff;
        constexpr   int IC_GEN_INITIAL_POS_IC_GEN_INITIAL_POS_OFFSET = 0;
        constexpr   int IC_GEN_INITIAL_POS_IC_GEN_INITIAL_POS_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_MODE
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_MODE = 0x180418;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_UPDN_EXT_SEL = 0x1;
        constexpr   int IC_GEN_MODE_UPDN_EXT_SEL_OFFSET = 0;
        constexpr   int IC_GEN_MODE_UPDN_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_UP_DNN_SEL = 0x2;
        constexpr   int IC_GEN_MODE_UP_DNN_SEL_OFFSET = 1;
        constexpr   int IC_GEN_MODE_UP_DNN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_UNUSED = 0x4;
        constexpr   int IC_GEN_MODE_UNUSED_OFFSET = 2;
        constexpr   int IC_GEN_MODE_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_USE_LOOPCNT = 0x8;
        constexpr   int IC_GEN_MODE_USE_LOOPCNT_OFFSET = 3;
        constexpr   int IC_GEN_MODE_USE_LOOPCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_CLK_EXT_SEL = 0x10;
        constexpr   int IC_GEN_MODE_CLK_EXT_SEL_OFFSET = 4;
        constexpr   int IC_GEN_MODE_CLK_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_MODE_SEL = 0x60;
        constexpr   int IC_GEN_MODE_MODE_SEL_OFFSET = 5;
        constexpr   int IC_GEN_MODE_MODE_SEL_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_INCREMENT
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_INCREMENT = 0x18041c;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_INCREMENT_GEN_INCR_UP = 0xff;
        constexpr   int IC_GEN_INCREMENT_GEN_INCR_UP_OFFSET = 0;
        constexpr   int IC_GEN_INCREMENT_GEN_INCR_UP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_INCREMENT_GEN_INCR_DN = 0xff00;
        constexpr   int IC_GEN_INCREMENT_GEN_INCR_DN_OFFSET = 8;
        constexpr   int IC_GEN_INCREMENT_GEN_INCR_DN_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_LOOPCNT_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_LOOPCNT_LOW = 0x180420;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_LOOPCNT_LOW_IC_GEN_LOOPCNT_LOW = 0xffff;
        constexpr   int IC_GEN_LOOPCNT_LOW_IC_GEN_LOOPCNT_LOW_OFFSET = 0;
        constexpr   int IC_GEN_LOOPCNT_LOW_IC_GEN_LOOPCNT_LOW_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_LOOPCNT_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_LOOPCNT_HIGH = 0x180424;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_LOOPCNT_HIGH_IC_GEN_LOOPCNT_HIGH = 0xffff;
        constexpr   int IC_GEN_LOOPCNT_HIGH_IC_GEN_LOOPCNT_HIGH_OFFSET = 0;
        constexpr   int IC_GEN_LOOPCNT_HIGH_IC_GEN_LOOPCNT_HIGH_RESET = 0x0;
      // End Module Generator
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_RAM_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_ADDR = 0x1804a0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_RAM_ADDR = 0x1fff;
        constexpr   int IC_RAM_ADDR_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_RAM_ADDR_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_RAM_ACCESS_MODE = 0x6000;
        constexpr   int IC_RAM_ADDR_RAM_ACCESS_MODE_OFFSET = 13;
        constexpr   int IC_RAM_ADDR_RAM_ACCESS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_UP_DN = 0x8000;
        constexpr   int IC_RAM_ADDR_UP_DN_OFFSET = 15;
        constexpr   int IC_RAM_ADDR_UP_DN_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA = 0x1804a4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_IC_RAM_DATA = 0xffff;
        constexpr   int IC_RAM_DATA_IC_RAM_DATA_OFFSET = 0;
        constexpr   int IC_RAM_DATA_IC_RAM_DATA_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_HIGH = 0x1804a8;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_HIGH_IC_RAM_DATA_HIGH = 0x3;
        constexpr   int IC_RAM_DATA_HIGH_IC_RAM_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_RAM_DATA_HIGH_IC_RAM_DATA_HIGH_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DISTRIBUTION
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DISTRIBUTION = 0x1804ac;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK0 = 0x3;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK0_OFFSET = 0;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK1 = 0xc;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK1_OFFSET = 2;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK2 = 0x30;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK2_OFFSET = 4;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK3 = 0xc0;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK3_OFFSET = 6;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK4 = 0x300;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK4_OFFSET = 8;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK5 = 0xc00;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK5_OFFSET = 10;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK6 = 0x3000;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK6_OFFSET = 12;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK7 = 0xc000;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK7_OFFSET = 14;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK7_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_GEN_ADDR_OFS = 0x1804b0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_GEN_ADDR_OFS_IC_RAM_GEN_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_GEN_ADDR_OFS_IC_RAM_GEN_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_GEN_ADDR_OFS_IC_RAM_GEN_ADDR_OFS_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_TMU_ADDR_OFS = 0x1804b4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_TMU_ADDR_OFS_IC_RAM_TMU_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_TMU_ADDR_OFS_IC_RAM_TMU_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_TMU_ADDR_OFS_IC_RAM_TMU_ADDR_OFS_RESET = 0x0;
      // End Module Memory
      // Begin Module Mux
        // Definitions for Mux_Mux::IC_FS_LINK_RLYS
        constexpr  XDB::REG_ADDR_TYPE IC_FS_LINK_RLYS = 0x180040;
        constexpr   XDB::REG_MASK_TYPE IC_FS_LINK_RLYS_IC_FS_LINK_RLYS = 0x1;
        constexpr   int IC_FS_LINK_RLYS_IC_FS_LINK_RLYS_OFFSET = 0;
        constexpr   int IC_FS_LINK_RLYS_IC_FS_LINK_RLYS_RESET = 0x0;
      // End Module Mux
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER = 0x180034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_IC_PLD_VER_SEL = 0x7;
        constexpr   int IC_PLD_VER_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST = 0x180038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_IC_REG_TEST = 0xffff;
        constexpr   int IC_REG_TEST_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_RLYS
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_RLYS = 0x18003c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_RLYS_IC_KELVIN_RLYS = 0x1;
        constexpr   int IC_KELVIN_RLYS_IC_KELVIN_RLYS_OFFSET = 0;
        constexpr   int IC_KELVIN_RLYS_IC_KELVIN_RLYS_RESET = 0x0;
        // Definitions for System_System::IC_REG_ST
        constexpr  XDB::REG_ADDR_TYPE IC_REG_ST = 0x180044;
        constexpr   XDB::REG_MASK_TYPE IC_REG_ST_IC_REG_ST = 0x3;
        constexpr   int IC_REG_ST_IC_REG_ST_OFFSET = 0;
        constexpr   int IC_REG_ST_IC_REG_ST_RESET = 0x0;
        // Definitions for System_System::IC_CAL_HI_GUARD
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_HI_GUARD = 0x180048;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_HI_GUARD_IC_CAL_HI_GUARD = 0x1;
        constexpr   int IC_CAL_HI_GUARD_IC_CAL_HI_GUARD_OFFSET = 0;
        constexpr   int IC_CAL_HI_GUARD_IC_CAL_HI_GUARD_RESET = 0x0;
        // Definitions for System_System::IC_REG_SR
        constexpr  XDB::REG_ADDR_TYPE IC_REG_SR = 0x18004c;
        constexpr   XDB::REG_MASK_TYPE IC_REG_SR_IC_REG_SR = 0x1;
        constexpr   int IC_REG_SR_IC_REG_SR_OFFSET = 0;
        constexpr   int IC_REG_SR_IC_REG_SR_RESET = 0x0;
        // Definitions for System_System::IC_FS_CLAMP_REG
        constexpr  XDB::REG_ADDR_TYPE IC_FS_CLAMP_REG = 0x180050;
        constexpr   XDB::REG_MASK_TYPE IC_FS_CLAMP_REG_IC_FS_CLAMP_REG = 0x1;
        constexpr   int IC_FS_CLAMP_REG_IC_FS_CLAMP_REG_OFFSET = 0;
        constexpr   int IC_FS_CLAMP_REG_IC_FS_CLAMP_REG_RESET = 0x0;
        // Definitions for System_System::IC_HI_LO_S_SHORT
        constexpr  XDB::REG_ADDR_TYPE IC_HI_LO_S_SHORT = 0x180054;
        constexpr   XDB::REG_MASK_TYPE IC_HI_LO_S_SHORT_IC_HI_LO_S_SHORT = 0xf;
        constexpr   int IC_HI_LO_S_SHORT_IC_HI_LO_S_SHORT_OFFSET = 0;
        constexpr   int IC_HI_LO_S_SHORT_IC_HI_LO_S_SHORT_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_SECURITY_ALARM
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_SECURITY_ALARM = 0x180058;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM = 0x1;
        constexpr   int IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM_OFFSET = 0;
        constexpr   int IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_ALARMS
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_ALARMS = 0x18005c;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CLP = 0x1;
        constexpr   int IC_FORCE_ALARMS_CLP_OFFSET = 0;
        constexpr   int IC_FORCE_ALARMS_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CLN = 0x2;
        constexpr   int IC_FORCE_ALARMS_CLN_OFFSET = 1;
        constexpr   int IC_FORCE_ALARMS_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_SNRD = 0x4;
        constexpr   int IC_FORCE_ALARMS_SNRD_OFFSET = 2;
        constexpr   int IC_FORCE_ALARMS_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_TOV_AMP = 0x8;
        constexpr   int IC_FORCE_ALARMS_TOV_AMP_OFFSET = 3;
        constexpr   int IC_FORCE_ALARMS_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_ADC_OVERFLOW = 0x10;
        constexpr   int IC_FORCE_ALARMS_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_FORCE_ALARMS_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_FORCE_ALARMS_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_FORCE_ALARMS_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_SV_OVERFLOW = 0x40;
        constexpr   int IC_FORCE_ALARMS_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_FORCE_ALARMS_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_SV_UNDERFLOW = 0x80;
        constexpr   int IC_FORCE_ALARMS_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_FORCE_ALARMS_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CP_OVERFLOW = 0x100;
        constexpr   int IC_FORCE_ALARMS_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_FORCE_ALARMS_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CP_UNDERFLOW = 0x200;
        constexpr   int IC_FORCE_ALARMS_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_FORCE_ALARMS_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CN_OVERFLOW = 0x400;
        constexpr   int IC_FORCE_ALARMS_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_FORCE_ALARMS_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CN_UNDERFLOW = 0x800;
        constexpr   int IC_FORCE_ALARMS_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_FORCE_ALARMS_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_SECURITY_ALARM = 0x1000;
        constexpr   int IC_FORCE_ALARMS_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_FORCE_ALARMS_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_ALARM
        constexpr  XDB::REG_ADDR_TYPE IC_READ_ALARM = 0x180060;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CLP = 0x1;
        constexpr   int IC_READ_ALARM_CLP_OFFSET = 0;
        constexpr   int IC_READ_ALARM_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CLN = 0x2;
        constexpr   int IC_READ_ALARM_CLN_OFFSET = 1;
        constexpr   int IC_READ_ALARM_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_SNRD = 0x4;
        constexpr   int IC_READ_ALARM_SNRD_OFFSET = 2;
        constexpr   int IC_READ_ALARM_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_TOV_AMP = 0x8;
        constexpr   int IC_READ_ALARM_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_ALARM_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_ALARM_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_ALARM_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_ALARM_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_ALARM_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_ALARM_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_ALARM_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_ALARM_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_ALARM_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_ALARM_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_ALARM_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_ALARM_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_ALARM_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_ALARM_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_ALARM_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_ALARM_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_ALARM_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_SECURITY_ALARM = 0x1000;
        constexpr   int IC_READ_ALARM_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_READ_ALARM_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_STORED_ALARM
        constexpr  XDB::REG_ADDR_TYPE IC_READ_STORED_ALARM = 0x180064;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CLP = 0x1;
        constexpr   int IC_READ_STORED_ALARM_CLP_OFFSET = 0;
        constexpr   int IC_READ_STORED_ALARM_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CLN = 0x2;
        constexpr   int IC_READ_STORED_ALARM_CLN_OFFSET = 1;
        constexpr   int IC_READ_STORED_ALARM_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_SNRD = 0x4;
        constexpr   int IC_READ_STORED_ALARM_SNRD_OFFSET = 2;
        constexpr   int IC_READ_STORED_ALARM_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_TOV_AMP = 0x8;
        constexpr   int IC_READ_STORED_ALARM_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_STORED_ALARM_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_TURNED_OFF_GATES = 0x10;
        constexpr   int IC_READ_STORED_ALARM_TURNED_OFF_GATES_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_TURNED_OFF_GATES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_STORED_ALARM_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_STORED_ALARM_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_STORED_ALARM_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_STORED_ALARM_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_STORED_ALARM_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_STORED_ALARM_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_STORED_ALARM_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_STORED_ALARM_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_STORED_ALARM_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_STORED_ALARM_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_STORED_ALARM_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_STORED_ALARM_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_STORED_ALARM_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_STORED_ALARM_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_STORED_ALARM_CN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SUM_ALARM_ENABLE
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENABLE = 0x180068;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CLP = 0x1;
        constexpr   int IC_SUM_ALARM_ENABLE_CLP_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENABLE_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CLN = 0x2;
        constexpr   int IC_SUM_ALARM_ENABLE_CLN_OFFSET = 1;
        constexpr   int IC_SUM_ALARM_ENABLE_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_SNRD = 0x4;
        constexpr   int IC_SUM_ALARM_ENABLE_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_ALARM_ENABLE_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_TOV_AMP = 0x8;
        constexpr   int IC_SUM_ALARM_ENABLE_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_ALARM_ENABLE_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_ALARM_ENABLE_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_ALARM_ENABLE_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_ALARM_ENABLE_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_ALARM_ENABLE_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_ALARM_ENABLE_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_ALARM_ENABLE_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_ALARM_ENABLE_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_ALARM_ENABLE_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_ALARM_ENABLE_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_ALARM_ENABLE_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_ALARM_ENABLE_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_ALARM_ENABLE_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_ALARM_ENABLE_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_ALARM_ENABLE_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_ALARM_ENABLE_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_ALARM_ENABLE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_SUM_STORE_ENABLE
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORE_ENABLE = 0x18006c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CLP = 0x1;
        constexpr   int IC_SUM_STORE_ENABLE_CLP_OFFSET = 0;
        constexpr   int IC_SUM_STORE_ENABLE_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CLN = 0x2;
        constexpr   int IC_SUM_STORE_ENABLE_CLN_OFFSET = 1;
        constexpr   int IC_SUM_STORE_ENABLE_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_SNRD = 0x4;
        constexpr   int IC_SUM_STORE_ENABLE_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_STORE_ENABLE_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_TOV_AMP = 0x8;
        constexpr   int IC_SUM_STORE_ENABLE_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_STORE_ENABLE_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_STORE_ENABLE_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_STORE_ENABLE_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_STORE_ENABLE_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_STORE_ENABLE_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_STORE_ENABLE_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_STORE_ENABLE_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_STORE_ENABLE_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_STORE_ENABLE_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_STORE_ENABLE_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_STORE_ENABLE_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_STORE_ENABLE_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_STORE_ENABLE_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_STORE_ENABLE_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_STORE_ENABLE_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_STORE_ENABLE_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_STORE_ENABLE_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_STORE_ENABLE_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_STORE_ENABLE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_STORE_ALARM_ENABLE
        constexpr  XDB::REG_ADDR_TYPE IC_STORE_ALARM_ENABLE = 0x180070;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CLP = 0x1;
        constexpr   int IC_STORE_ALARM_ENABLE_CLP_OFFSET = 0;
        constexpr   int IC_STORE_ALARM_ENABLE_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CLN = 0x2;
        constexpr   int IC_STORE_ALARM_ENABLE_CLN_OFFSET = 1;
        constexpr   int IC_STORE_ALARM_ENABLE_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_SNRD = 0x4;
        constexpr   int IC_STORE_ALARM_ENABLE_SNRD_OFFSET = 2;
        constexpr   int IC_STORE_ALARM_ENABLE_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_TOV_AMP = 0x8;
        constexpr   int IC_STORE_ALARM_ENABLE_TOV_AMP_OFFSET = 3;
        constexpr   int IC_STORE_ALARM_ENABLE_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_ADC_OVERFLOW = 0x10;
        constexpr   int IC_STORE_ALARM_ENABLE_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_STORE_ALARM_ENABLE_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_STORE_ALARM_ENABLE_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_STORE_ALARM_ENABLE_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_SV_OVERFLOW = 0x40;
        constexpr   int IC_STORE_ALARM_ENABLE_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_STORE_ALARM_ENABLE_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_SV_UNDERFLOW = 0x80;
        constexpr   int IC_STORE_ALARM_ENABLE_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_STORE_ALARM_ENABLE_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CP_OVERFLOW = 0x100;
        constexpr   int IC_STORE_ALARM_ENABLE_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_STORE_ALARM_ENABLE_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CP_UNDERFLOW = 0x200;
        constexpr   int IC_STORE_ALARM_ENABLE_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_STORE_ALARM_ENABLE_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CN_OVERFLOW = 0x400;
        constexpr   int IC_STORE_ALARM_ENABLE_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_STORE_ALARM_ENABLE_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CN_UNDERFLOW = 0x800;
        constexpr   int IC_STORE_ALARM_ENABLE_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_STORE_ALARM_ENABLE_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_SECURITY_ALARM = 0x1000;
        constexpr   int IC_STORE_ALARM_ENABLE_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_STORE_ALARM_ENABLE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_CLEAR_ALARMS
        constexpr  XDB::REG_ADDR_TYPE IC_CLEAR_ALARMS = 0x180074;
        constexpr   XDB::REG_MASK_TYPE IC_CLEAR_ALARMS_CLEAR = 0x1;
        constexpr   int IC_CLEAR_ALARMS_CLEAR_OFFSET = 0;
        constexpr   int IC_CLEAR_ALARMS_CLEAR_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_LO
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_LO = 0x180078;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_LO_IC_SERBUS_TX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_LO_IC_SERBUS_TX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_LO_IC_SERBUS_TX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_HI
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_HI = 0x18007c;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_HI_IC_SERBUS_TX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_HI_IC_SERBUS_TX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_HI_IC_SERBUS_TX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_I_RANGE
        constexpr  XDB::REG_ADDR_TYPE IC_I_RANGE = 0x180080;
        constexpr   XDB::REG_MASK_TYPE IC_I_RANGE_IC_I_RANGE = 0x3ff;
        constexpr   int IC_I_RANGE_IC_I_RANGE_OFFSET = 0;
        constexpr   int IC_I_RANGE_IC_I_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_V_RANGE
        constexpr  XDB::REG_ADDR_TYPE IC_V_RANGE = 0x180084;
        constexpr   XDB::REG_MASK_TYPE IC_V_RANGE_IC_V_RANGE = 0xf;
        constexpr   int IC_V_RANGE_IC_V_RANGE_OFFSET = 0;
        constexpr   int IC_V_RANGE_IC_V_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_HOLD_REGISTER
        constexpr  XDB::REG_ADDR_TYPE IC_HOLD_REGISTER = 0x180088;
        constexpr   XDB::REG_MASK_TYPE IC_HOLD_REGISTER_SOURCE_HOLD = 0x1;
        constexpr   int IC_HOLD_REGISTER_SOURCE_HOLD_OFFSET = 0;
        constexpr   int IC_HOLD_REGISTER_SOURCE_HOLD_RESET = 0x0;
        // Definitions for System_System::IC_MODULATION_MODE
        constexpr  XDB::REG_ADDR_TYPE IC_MODULATION_MODE = 0x18008c;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_V_MODE = 0x1;
        constexpr   int IC_MODULATION_MODE_V_MODE_OFFSET = 0;
        constexpr   int IC_MODULATION_MODE_V_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_I_MODE = 0x2;
        constexpr   int IC_MODULATION_MODE_I_MODE_OFFSET = 1;
        constexpr   int IC_MODULATION_MODE_I_MODE_RESET = 0x0;
        // Definitions for System_System::IC_POWER_SUPPLY
        constexpr  XDB::REG_ADDR_TYPE IC_POWER_SUPPLY = 0x180090;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_P36V_ON = 0x1;
        constexpr   int IC_POWER_SUPPLY_P36V_ON_OFFSET = 0;
        constexpr   int IC_POWER_SUPPLY_P36V_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_P72V_ON = 0x2;
        constexpr   int IC_POWER_SUPPLY_P72V_ON_OFFSET = 1;
        constexpr   int IC_POWER_SUPPLY_P72V_ON_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_READ
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_READ = 0x180094;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_KEL_HI_READ = 0x1;
        constexpr   int IC_KELVIN_READ_KEL_HI_READ_OFFSET = 0;
        constexpr   int IC_KELVIN_READ_KEL_HI_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_KEL_LO_READ = 0x2;
        constexpr   int IC_KELVIN_READ_KEL_LO_READ_OFFSET = 1;
        constexpr   int IC_KELVIN_READ_KEL_LO_READ_RESET = 0x0;
        // Definitions for System_System::IC_COMP_READ
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_READ = 0x180098;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_V1 = 0x1;
        constexpr   int IC_COMP_READ_COMP_V1_OFFSET = 0;
        constexpr   int IC_COMP_READ_COMP_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_V2 = 0x2;
        constexpr   int IC_COMP_READ_COMP_V2_OFFSET = 1;
        constexpr   int IC_COMP_READ_COMP_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_I1 = 0x4;
        constexpr   int IC_COMP_READ_COMP_I1_OFFSET = 2;
        constexpr   int IC_COMP_READ_COMP_I1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_I2 = 0x8;
        constexpr   int IC_COMP_READ_COMP_I2_OFFSET = 3;
        constexpr   int IC_COMP_READ_COMP_I2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_V_HYST = 0x10;
        constexpr   int IC_COMP_READ_COMP_V_HYST_OFFSET = 4;
        constexpr   int IC_COMP_READ_COMP_V_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_I_HYST = 0x20;
        constexpr   int IC_COMP_READ_COMP_I_HYST_OFFSET = 5;
        constexpr   int IC_COMP_READ_COMP_I_HYST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_LATCH
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_LATCH = 0x18009c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_KEL_HI_LATCH = 0x1;
        constexpr   int IC_KELVIN_LATCH_KEL_HI_LATCH_OFFSET = 0;
        constexpr   int IC_KELVIN_LATCH_KEL_HI_LATCH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_KEL_LO_LATCH = 0x2;
        constexpr   int IC_KELVIN_LATCH_KEL_LO_LATCH_OFFSET = 1;
        constexpr   int IC_KELVIN_LATCH_KEL_LO_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_DAC = 0x1800a0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC = 0xffff;
        constexpr   int IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_DAC = 0x1800a4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC = 0xffff;
        constexpr   int IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_DAC = 0x1800a8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_DAC_IC_CLAMP_NEG_DAC = 0xffff;
        constexpr   int IC_CLAMP_NEG_DAC_IC_CLAMP_NEG_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_DAC_IC_CLAMP_NEG_DAC_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_TARGET
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_TARGET = 0x1800b0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_TARGET_IC_SOURCE_VALUE_TARGET = 0xffff;
        constexpr   int IC_SOURCE_VALUE_TARGET_IC_SOURCE_VALUE_TARGET_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_TARGET_IC_SOURCE_VALUE_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_TARGET
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_TARGET = 0x1800b4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_TARGET_IC_CLAMP_POS_TARGET = 0xffff;
        constexpr   int IC_CLAMP_POS_TARGET_IC_CLAMP_POS_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_TARGET_IC_CLAMP_POS_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_TARGET
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_TARGET = 0x1800b8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_TARGET_IC_CLAMP_NEG_TARGET = 0xffff;
        constexpr   int IC_CLAMP_NEG_TARGET_IC_CLAMP_NEG_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_TARGET_IC_CLAMP_NEG_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_LO
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_LO = 0x1800e0;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_LO_IC_SERBUS_RX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_LO_IC_SERBUS_RX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_LO_IC_SERBUS_RX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_HI
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_HI = 0x1800e4;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_HI_IC_SERBUS_RX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_HI_IC_SERBUS_RX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_HI_IC_SERBUS_RX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_PLD_BUILD
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_BUILD = 0x1800ec;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_BUILD_IC_PLD_BUILD = 0xffff;
        constexpr   int IC_PLD_BUILD_IC_PLD_BUILD_OFFSET = 0;
        constexpr   int IC_PLD_BUILD_IC_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_OF_RANGE
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_OF_RANGE = 0x1800f0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_SV_OVERFLOW = 0x1;
        constexpr   int IC_SV_OUT_OF_RANGE_SV_OVERFLOW_OFFSET = 0;
        constexpr   int IC_SV_OUT_OF_RANGE_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_SV_UNDERFLOW = 0x2;
        constexpr   int IC_SV_OUT_OF_RANGE_SV_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_SV_OUT_OF_RANGE_SV_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT = 0x1800f4;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_IC_SV_OUT = 0xffff;
        constexpr   int IC_SV_OUT_IC_SV_OUT_OFFSET = 0;
        constexpr   int IC_SV_OUT_IC_SV_OUT_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_OF_RANGE
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_OF_RANGE = 0x1800f8;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_CLP_OVERFLOW = 0x1;
        constexpr   int IC_CL_OUT_OF_RANGE_CLP_OVERFLOW_OFFSET = 0;
        constexpr   int IC_CL_OUT_OF_RANGE_CLP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_CLP_UNDERFLOW = 0x2;
        constexpr   int IC_CL_OUT_OF_RANGE_CLP_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_CL_OUT_OF_RANGE_CLP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_CLN_OVERFLOW = 0x4;
        constexpr   int IC_CL_OUT_OF_RANGE_CLN_OVERFLOW_OFFSET = 2;
        constexpr   int IC_CL_OUT_OF_RANGE_CLN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_CLN_UNDERFLOW = 0x8;
        constexpr   int IC_CL_OUT_OF_RANGE_CLN_UNDERFLOW_OFFSET = 3;
        constexpr   int IC_CL_OUT_OF_RANGE_CLN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT = 0x1800fc;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_IC_CL_OUT = 0xffff;
        constexpr   int IC_CL_OUT_IC_CL_OUT_OFFSET = 0;
        constexpr   int IC_CL_OUT_IC_CL_OUT_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_TRIGGER
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_TRIGGER = 0x180200;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT = 0x1;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT = 0x2;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT = 0x4;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL = 0x8;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH = 0x10;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG = 0x20;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG = 0x40;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG_OFFSET = 6;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU = 0x100;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_STOP
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_STOP = 0x180204;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_RES = 0x40;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_RES_OFFSET = 6;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_RES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_OGT_SELFTEST
        constexpr  XDB::REG_ADDR_TYPE IC_OGT_SELFTEST = 0x180208;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_OGT_SELFTEST_ENA = 0x1;
        constexpr   int IC_OGT_SELFTEST_OGT_SELFTEST_ENA_OFFSET = 0;
        constexpr   int IC_OGT_SELFTEST_OGT_SELFTEST_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_OGT_HIGH_FORCE = 0x2;
        constexpr   int IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET = 1;
        constexpr   int IC_OGT_SELFTEST_OGT_HIGH_FORCE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_OGT_HIGH_SENSE = 0x4;
        constexpr   int IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET = 2;
        constexpr   int IC_OGT_SELFTEST_OGT_HIGH_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_GUARD = 0x8;
        constexpr   int IC_OGT_SELFTEST_GUARD_OFFSET = 3;
        constexpr   int IC_OGT_SELFTEST_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_OGT_LOW_SENSE = 0x10;
        constexpr   int IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET = 4;
        constexpr   int IC_OGT_SELFTEST_OGT_LOW_SENSE_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_STATUS
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_STATUS = 0x18020c;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_STATUS_IC_TIMER_STATUS = 0x7f;
        constexpr   int IC_TIMER_STATUS_IC_TIMER_STATUS_OFFSET = 0;
        constexpr   int IC_TIMER_STATUS_IC_TIMER_STATUS_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_RESET
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_RESET = 0x180210;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_NONAME = 0x40;
        constexpr   int IC_TIMER_RESET_NONAME_OFFSET = 6;
        constexpr   int IC_TIMER_RESET_NONAME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_LOW = 0x180300;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_LOW_IC_MEAS_DATA_LOW = 0xffff;
        constexpr   int IC_MEAS_DATA_LOW_IC_MEAS_DATA_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_LOW_IC_MEAS_DATA_LOW_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_HIGH = 0x180304;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_HIGH_IC_MEAS_DATA_HIGH = 0xffff;
        constexpr   int IC_MEAS_DATA_HIGH_IC_MEAS_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_HIGH_IC_MEAS_DATA_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_ADC_IN_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_IN_SELECT = 0x180308;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_ADC_IN_SEL0 = 0x1;
        constexpr   int IC_ADC_IN_SELECT_ADC_IN_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_IN_SELECT_ADC_IN_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_ADC_IN_SEL1 = 0x2;
        constexpr   int IC_ADC_IN_SELECT_ADC_IN_SEL1_OFFSET = 1;
        constexpr   int IC_ADC_IN_SELECT_ADC_IN_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_FILTER_SEL
        constexpr  XDB::REG_ADDR_TYPE IC_FILTER_SEL = 0x18030c;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_FILTER_SEL0 = 0x1;
        constexpr   int IC_FILTER_SEL_FILTER_SEL0_OFFSET = 0;
        constexpr   int IC_FILTER_SEL_FILTER_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_FILTER_SEL1 = 0x2;
        constexpr   int IC_FILTER_SEL_FILTER_SEL1_OFFSET = 1;
        constexpr   int IC_FILTER_SEL_FILTER_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_NUM_SAMPLES
        constexpr  XDB::REG_ADDR_TYPE IC_NUM_SAMPLES = 0x180310;
        constexpr   XDB::REG_MASK_TYPE IC_NUM_SAMPLES_IC_NUM_SAMPLES = 0xffff;
        constexpr   int IC_NUM_SAMPLES_IC_NUM_SAMPLES_OFFSET = 0;
        constexpr   int IC_NUM_SAMPLES_IC_NUM_SAMPLES_RESET = 0x0;
        // Definitions for System_System::IC_DIGITIZER_MODE
        constexpr  XDB::REG_ADDR_TYPE IC_DIGITIZER_MODE = 0x180314;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_BUSY = 0x1;
        constexpr   int IC_DIGITIZER_MODE_BUSY_OFFSET = 0;
        constexpr   int IC_DIGITIZER_MODE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_UNDERFLOW = 0x2;
        constexpr   int IC_DIGITIZER_MODE_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DIGITIZER_MODE_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_OVERFLOW = 0x4;
        constexpr   int IC_DIGITIZER_MODE_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DIGITIZER_MODE_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_ADDR_RST_MODE = 0x8;
        constexpr   int IC_DIGITIZER_MODE_ADDR_RST_MODE_OFFSET = 3;
        constexpr   int IC_DIGITIZER_MODE_ADDR_RST_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_TRIGGER_LATCH = 0x10;
        constexpr   int IC_DIGITIZER_MODE_TRIGGER_LATCH_OFFSET = 4;
        constexpr   int IC_DIGITIZER_MODE_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_LOW = 0x180318;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_LOW_IC_SAMPLE_FREQ_LOW = 0xffff;
        constexpr   int IC_SAMPLE_FREQ_LOW_IC_SAMPLE_FREQ_LOW_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_LOW_IC_SAMPLE_FREQ_LOW_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_HIGH = 0x18031c;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_HIGH_IC_SAMPLE_FREQ_HIGH = 0x7f;
        constexpr   int IC_SAMPLE_FREQ_HIGH_IC_SAMPLE_FREQ_HIGH_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_HIGH_IC_SAMPLE_FREQ_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_COUNT = 0x180320;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_COUNT_IC_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_SAMPLE_COUNT_IC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_SAMPLE_COUNT_IC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for System_System::IC_RESET_RAM_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_RESET_RAM_ADDR = 0x180324;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR = 0x1;
        constexpr   int IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR_OFFSET = 0;
        constexpr   int IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR = 0x2;
        constexpr   int IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR_OFFSET = 1;
        constexpr   int IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH = 0x4;
        constexpr   int IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH_OFFSET = 2;
        constexpr   int IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_RAM_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_RAM_ADDR = 0x180328;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR = 0x1fff;
        constexpr   int IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_VALID = 0x2000;
        constexpr   int IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_VALID_OFFSET = 13;
        constexpr   int IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_VALID_RESET = 0x0;
        // Definitions for System_System::IC_DIG_RAM_POS
        constexpr  XDB::REG_ADDR_TYPE IC_DIG_RAM_POS = 0x18032c;
        constexpr   XDB::REG_MASK_TYPE IC_DIG_RAM_POS_IC_DIG_RAM_POS = 0x3fff;
        constexpr   int IC_DIG_RAM_POS_IC_DIG_RAM_POS_OFFSET = 0;
        constexpr   int IC_DIG_RAM_POS_IC_DIG_RAM_POS_RESET = 0x0;
        // Definitions for System_System::IC_ADC_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_VALUE = 0x180330;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_VALUE_IC_ADC_VALUE = 0xffff;
        constexpr   int IC_ADC_VALUE_IC_ADC_VALUE_OFFSET = 0;
        constexpr   int IC_ADC_VALUE_IC_ADC_VALUE_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TESTREG2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TESTREG2 = 0x180334;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TESTREG2_IC_ADC_TESTREG2 = 0xffff;
        constexpr   int IC_ADC_TESTREG2_IC_ADC_TESTREG2_OFFSET = 0;
        constexpr   int IC_ADC_TESTREG2_IC_ADC_TESTREG2_RESET = 0x0;
        // Definitions for System_System::IC_DA_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE IC_DA_TEST_REG = 0x180338;
        constexpr   XDB::REG_MASK_TYPE IC_DA_TEST_REG_IC_DA_TEST_REG = 0xff;
        constexpr   int IC_DA_TEST_REG_IC_DA_TEST_REG_OFFSET = 0;
        constexpr   int IC_DA_TEST_REG_IC_DA_TEST_REG_RESET = 0x0;
        // Definitions for System_System::IC_DIFF_AMP_RANGE
        constexpr  XDB::REG_ADDR_TYPE IC_DIFF_AMP_RANGE = 0x180340;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_RANGE0 = 0x1;
        constexpr   int IC_DIFF_AMP_RANGE_RANGE0_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_RANGE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_RANGE1 = 0x2;
        constexpr   int IC_DIFF_AMP_RANGE_RANGE1_OFFSET = 1;
        constexpr   int IC_DIFF_AMP_RANGE_RANGE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_EXT_SEL = 0x1f;
        constexpr   int IC_DIFF_AMP_RANGE_EXT_SEL_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_EXT_INVERT = 0x20;
        constexpr   int IC_DIFF_AMP_RANGE_EXT_INVERT_OFFSET = 5;
        constexpr   int IC_DIFF_AMP_RANGE_EXT_INVERT_RESET = 0x0;
      // End Module System
      // Begin Module Tmu
        // Definitions for Tmu_Tmu::IC_TMU_MODE
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_MODE = 0x180600;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_MODE_TMU_MODE = 0x1;
        constexpr   int IC_TMU_MODE_TMU_MODE_OFFSET = 0;
        constexpr   int IC_TMU_MODE_TMU_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_MODE_IC_START_POLARITY = 0x2;
        constexpr   int IC_TMU_MODE_IC_START_POLARITY_OFFSET = 1;
        constexpr   int IC_TMU_MODE_IC_START_POLARITY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_MODE_IC_STOP_POLARITY = 0x4;
        constexpr   int IC_TMU_MODE_IC_STOP_POLARITY_OFFSET = 2;
        constexpr   int IC_TMU_MODE_IC_STOP_POLARITY_RESET = 0x0;
        // Definitions for Tmu_Tmu::IC_TMU_START_STOP_SEL
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_START_STOP_SEL = 0x180604;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_START_STOP_SEL_IC_TMU_START_STOP_SEL = 0xffff;
        constexpr   int IC_TMU_START_STOP_SEL_IC_TMU_START_STOP_SEL_OFFSET = 0;
        constexpr   int IC_TMU_START_STOP_SEL_IC_TMU_START_STOP_SEL_RESET = 0x0;
        // Definitions for Tmu_Tmu::IC_TMU_DATA_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_DATA_HIGH = 0x180608;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_DATA_HIGH_IC_TMU_DATA_HIGH = 0xffff;
        constexpr   int IC_TMU_DATA_HIGH_IC_TMU_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_TMU_DATA_HIGH_IC_TMU_DATA_HIGH_RESET = 0x0;
        // Definitions for Tmu_Tmu::IC_TMU_DATA_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_DATA_LOW = 0x18060c;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_DATA_LOW_IC_TMU_DATA_LOW = 0xffff;
        constexpr   int IC_TMU_DATA_LOW_IC_TMU_DATA_LOW_OFFSET = 0;
        constexpr   int IC_TMU_DATA_LOW_IC_TMU_DATA_LOW_RESET = 0x0;
        // Definitions for Tmu_Tmu::IC_TMU_STOP_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_STOP_CNT = 0x180610;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_STOP_CNT_IC_TMU_STOP_CNT = 0xffff;
        constexpr   int IC_TMU_STOP_CNT_IC_TMU_STOP_CNT_OFFSET = 0;
        constexpr   int IC_TMU_STOP_CNT_IC_TMU_STOP_CNT_RESET = 0x0;
      // End Module Tmu
      // Begin Module Trigger
        // Definitions for Trigger_Trigger::IC_TRIGGER_DIR_RD
        constexpr  XDB::REG_ADDR_TYPE IC_TRIGGER_DIR_RD = 0x180a00;
        constexpr   XDB::REG_MASK_TYPE IC_TRIGGER_DIR_RD_IC_TRIGGER_DIR_RD = 0xffff;
        constexpr   int IC_TRIGGER_DIR_RD_IC_TRIGGER_DIR_RD_OFFSET = 0;
        constexpr   int IC_TRIGGER_DIR_RD_IC_TRIGGER_DIR_RD_RESET = 0x0;
        // Definitions for Trigger_Trigger::IC_TRIGGER_MUX
        constexpr  XDB::REG_ADDR_TYPE IC_TRIGGER_MUX = 0x180a40;
        constexpr   XDB::REG_MASK_TYPE IC_TRIGGER_MUX_TRIGGERX_MUX = 0x7;
        constexpr   int IC_TRIGGER_MUX_TRIGGERX_MUX_OFFSET = 0;
        constexpr   int IC_TRIGGER_MUX_TRIGGERX_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TRIGGER_MUX_TRIGGERX_INV = 0x8;
        constexpr   int IC_TRIGGER_MUX_TRIGGERX_INV_OFFSET = 3;
        constexpr   int IC_TRIGGER_MUX_TRIGGERX_INV_RESET = 0x0;
      // End Module Trigger
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_RAM_ADDR_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_ADDR_4 = 0x1a04a0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_4_RAM_ADDR = 0x1fff;
        constexpr   int IC_RAM_ADDR_4_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_RAM_ADDR_4_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_4_RAM_ACCESS_MODE = 0x6000;
        constexpr   int IC_RAM_ADDR_4_RAM_ACCESS_MODE_OFFSET = 13;
        constexpr   int IC_RAM_ADDR_4_RAM_ACCESS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_4_UP_DN = 0x8000;
        constexpr   int IC_RAM_ADDR_4_UP_DN_OFFSET = 15;
        constexpr   int IC_RAM_ADDR_4_UP_DN_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_4 = 0x1a04a4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_4_IC_RAM_DATA = 0xffff;
        constexpr   int IC_RAM_DATA_4_IC_RAM_DATA_OFFSET = 0;
        constexpr   int IC_RAM_DATA_4_IC_RAM_DATA_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_HIGH_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_HIGH_4 = 0x1a04a8;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_HIGH_4_IC_RAM_DATA_HIGH = 0x3;
        constexpr   int IC_RAM_DATA_HIGH_4_IC_RAM_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_RAM_DATA_HIGH_4_IC_RAM_DATA_HIGH_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DISTRIBUTION_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DISTRIBUTION_4 = 0x1a04ac;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK0 = 0x3;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK0_OFFSET = 0;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK1 = 0xc;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK1_OFFSET = 2;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK2 = 0x30;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK2_OFFSET = 4;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK3 = 0xc0;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK3_OFFSET = 6;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK4 = 0x300;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK4_OFFSET = 8;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK5 = 0xc00;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK5_OFFSET = 10;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK6 = 0x3000;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK6_OFFSET = 12;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK7 = 0xc000;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK7_OFFSET = 14;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK7_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_GEN_ADDR_OFS_4 = 0x1a04b0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_GEN_ADDR_OFS_4_IC_RAM_GEN_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_GEN_ADDR_OFS_4_IC_RAM_GEN_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_GEN_ADDR_OFS_4_IC_RAM_GEN_ADDR_OFS_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_TMU_ADDR_OFS_4 = 0x1a04b4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_TMU_ADDR_OFS_4_IC_RAM_TMU_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_TMU_ADDR_OFS_4_IC_RAM_TMU_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_TMU_ADDR_OFS_4_IC_RAM_TMU_ADDR_OFS_RESET = 0x0;
      // End Module Memory
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_RAM_ADDR_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_ADDR_8 = 0x1c04a0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_8_RAM_ADDR = 0x1fff;
        constexpr   int IC_RAM_ADDR_8_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_RAM_ADDR_8_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_8_RAM_ACCESS_MODE = 0x6000;
        constexpr   int IC_RAM_ADDR_8_RAM_ACCESS_MODE_OFFSET = 13;
        constexpr   int IC_RAM_ADDR_8_RAM_ACCESS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_8_UP_DN = 0x8000;
        constexpr   int IC_RAM_ADDR_8_UP_DN_OFFSET = 15;
        constexpr   int IC_RAM_ADDR_8_UP_DN_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_8 = 0x1c04a4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_8_IC_RAM_DATA = 0xffff;
        constexpr   int IC_RAM_DATA_8_IC_RAM_DATA_OFFSET = 0;
        constexpr   int IC_RAM_DATA_8_IC_RAM_DATA_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_HIGH_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_HIGH_8 = 0x1c04a8;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_HIGH_8_IC_RAM_DATA_HIGH = 0x3;
        constexpr   int IC_RAM_DATA_HIGH_8_IC_RAM_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_RAM_DATA_HIGH_8_IC_RAM_DATA_HIGH_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DISTRIBUTION_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DISTRIBUTION_8 = 0x1c04ac;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK0 = 0x3;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK0_OFFSET = 0;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK1 = 0xc;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK1_OFFSET = 2;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK2 = 0x30;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK2_OFFSET = 4;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK3 = 0xc0;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK3_OFFSET = 6;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK4 = 0x300;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK4_OFFSET = 8;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK5 = 0xc00;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK5_OFFSET = 10;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK6 = 0x3000;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK6_OFFSET = 12;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK7 = 0xc000;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK7_OFFSET = 14;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK7_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_GEN_ADDR_OFS_8 = 0x1c04b0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_GEN_ADDR_OFS_8_IC_RAM_GEN_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_GEN_ADDR_OFS_8_IC_RAM_GEN_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_GEN_ADDR_OFS_8_IC_RAM_GEN_ADDR_OFS_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_TMU_ADDR_OFS_8 = 0x1c04b4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_TMU_ADDR_OFS_8_IC_RAM_TMU_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_TMU_ADDR_OFS_8_IC_RAM_TMU_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_TMU_ADDR_OFS_8_IC_RAM_TMU_ADDR_OFS_RESET = 0x0;
      // End Module Memory
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_RAM_ADDR_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_ADDR_12 = 0x1e04a0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_12_RAM_ADDR = 0x1fff;
        constexpr   int IC_RAM_ADDR_12_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_RAM_ADDR_12_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_12_RAM_ACCESS_MODE = 0x6000;
        constexpr   int IC_RAM_ADDR_12_RAM_ACCESS_MODE_OFFSET = 13;
        constexpr   int IC_RAM_ADDR_12_RAM_ACCESS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_12_UP_DN = 0x8000;
        constexpr   int IC_RAM_ADDR_12_UP_DN_OFFSET = 15;
        constexpr   int IC_RAM_ADDR_12_UP_DN_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_12 = 0x1e04a4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_12_IC_RAM_DATA = 0xffff;
        constexpr   int IC_RAM_DATA_12_IC_RAM_DATA_OFFSET = 0;
        constexpr   int IC_RAM_DATA_12_IC_RAM_DATA_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_HIGH_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_HIGH_12 = 0x1e04a8;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_HIGH_12_IC_RAM_DATA_HIGH = 0x3;
        constexpr   int IC_RAM_DATA_HIGH_12_IC_RAM_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_RAM_DATA_HIGH_12_IC_RAM_DATA_HIGH_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DISTRIBUTION_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DISTRIBUTION_12 = 0x1e04ac;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK0 = 0x3;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK0_OFFSET = 0;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK1 = 0xc;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK1_OFFSET = 2;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK2 = 0x30;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK2_OFFSET = 4;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK3 = 0xc0;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK3_OFFSET = 6;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK4 = 0x300;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK4_OFFSET = 8;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK5 = 0xc00;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK5_OFFSET = 10;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK6 = 0x3000;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK6_OFFSET = 12;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK7 = 0xc000;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK7_OFFSET = 14;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK7_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_GEN_ADDR_OFS_12 = 0x1e04b0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_GEN_ADDR_OFS_12_IC_RAM_GEN_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_GEN_ADDR_OFS_12_IC_RAM_GEN_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_GEN_ADDR_OFS_12_IC_RAM_GEN_ADDR_OFS_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_TMU_ADDR_OFS_12 = 0x1e04b4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_TMU_ADDR_OFS_12_IC_RAM_TMU_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_TMU_ADDR_OFS_12_IC_RAM_TMU_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_TMU_ADDR_OFS_12_IC_RAM_TMU_ADDR_OFS_RESET = 0x0;
      // End Module Memory
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_4
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_4 = 0x1a0034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_4_IC_PLD_VER_SEL = 0x7;
        constexpr   int IC_PLD_VER_4_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_4_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_4_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_4_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_4_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_4
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_4 = 0x1a0038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_4_IC_REG_TEST = 0xffff;
        constexpr   int IC_REG_TEST_4_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_4_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_RLYS_4
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_RLYS_4 = 0x1a003c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_RLYS_4_IC_KELVIN_RLYS = 0x1;
        constexpr   int IC_KELVIN_RLYS_4_IC_KELVIN_RLYS_OFFSET = 0;
        constexpr   int IC_KELVIN_RLYS_4_IC_KELVIN_RLYS_RESET = 0x0;
        // Definitions for System_System::IC_REG_ST_4
        constexpr  XDB::REG_ADDR_TYPE IC_REG_ST_4 = 0x1a0044;
        constexpr   XDB::REG_MASK_TYPE IC_REG_ST_4_IC_REG_ST = 0x3;
        constexpr   int IC_REG_ST_4_IC_REG_ST_OFFSET = 0;
        constexpr   int IC_REG_ST_4_IC_REG_ST_RESET = 0x0;
        // Definitions for System_System::IC_CAL_HI_GUARD_4
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_HI_GUARD_4 = 0x1a0048;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_HI_GUARD_4_IC_CAL_HI_GUARD = 0x1;
        constexpr   int IC_CAL_HI_GUARD_4_IC_CAL_HI_GUARD_OFFSET = 0;
        constexpr   int IC_CAL_HI_GUARD_4_IC_CAL_HI_GUARD_RESET = 0x0;
        // Definitions for System_System::IC_REG_SR_4
        constexpr  XDB::REG_ADDR_TYPE IC_REG_SR_4 = 0x1a004c;
        constexpr   XDB::REG_MASK_TYPE IC_REG_SR_4_IC_REG_SR = 0x1;
        constexpr   int IC_REG_SR_4_IC_REG_SR_OFFSET = 0;
        constexpr   int IC_REG_SR_4_IC_REG_SR_RESET = 0x0;
        // Definitions for System_System::IC_FS_CLAMP_REG_4
        constexpr  XDB::REG_ADDR_TYPE IC_FS_CLAMP_REG_4 = 0x1a0050;
        constexpr   XDB::REG_MASK_TYPE IC_FS_CLAMP_REG_4_IC_FS_CLAMP_REG = 0x1;
        constexpr   int IC_FS_CLAMP_REG_4_IC_FS_CLAMP_REG_OFFSET = 0;
        constexpr   int IC_FS_CLAMP_REG_4_IC_FS_CLAMP_REG_RESET = 0x0;
        // Definitions for System_System::IC_HI_LO_S_SHORT_4
        constexpr  XDB::REG_ADDR_TYPE IC_HI_LO_S_SHORT_4 = 0x1a0054;
        constexpr   XDB::REG_MASK_TYPE IC_HI_LO_S_SHORT_4_IC_HI_LO_S_SHORT = 0xf;
        constexpr   int IC_HI_LO_S_SHORT_4_IC_HI_LO_S_SHORT_OFFSET = 0;
        constexpr   int IC_HI_LO_S_SHORT_4_IC_HI_LO_S_SHORT_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_SECURITY_ALARM_4
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_SECURITY_ALARM_4 = 0x1a0058;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM = 0x1;
        constexpr   int IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM_OFFSET = 0;
        constexpr   int IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_ALARMS_4
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_ALARMS_4 = 0x1a005c;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CLP = 0x1;
        constexpr   int IC_FORCE_ALARMS_4_CLP_OFFSET = 0;
        constexpr   int IC_FORCE_ALARMS_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CLN = 0x2;
        constexpr   int IC_FORCE_ALARMS_4_CLN_OFFSET = 1;
        constexpr   int IC_FORCE_ALARMS_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_SNRD = 0x4;
        constexpr   int IC_FORCE_ALARMS_4_SNRD_OFFSET = 2;
        constexpr   int IC_FORCE_ALARMS_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_TOV_AMP = 0x8;
        constexpr   int IC_FORCE_ALARMS_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_FORCE_ALARMS_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_FORCE_ALARMS_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_FORCE_ALARMS_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_FORCE_ALARMS_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_FORCE_ALARMS_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_FORCE_ALARMS_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_FORCE_ALARMS_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_FORCE_ALARMS_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_FORCE_ALARMS_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_FORCE_ALARMS_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_FORCE_ALARMS_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_FORCE_ALARMS_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_FORCE_ALARMS_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_FORCE_ALARMS_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_FORCE_ALARMS_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_FORCE_ALARMS_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_FORCE_ALARMS_4_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_SECURITY_ALARM = 0x1000;
        constexpr   int IC_FORCE_ALARMS_4_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_FORCE_ALARMS_4_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_ALARM_4
        constexpr  XDB::REG_ADDR_TYPE IC_READ_ALARM_4 = 0x1a0060;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CLP = 0x1;
        constexpr   int IC_READ_ALARM_4_CLP_OFFSET = 0;
        constexpr   int IC_READ_ALARM_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CLN = 0x2;
        constexpr   int IC_READ_ALARM_4_CLN_OFFSET = 1;
        constexpr   int IC_READ_ALARM_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_SNRD = 0x4;
        constexpr   int IC_READ_ALARM_4_SNRD_OFFSET = 2;
        constexpr   int IC_READ_ALARM_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_TOV_AMP = 0x8;
        constexpr   int IC_READ_ALARM_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_ALARM_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_ALARM_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_ALARM_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_ALARM_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_ALARM_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_ALARM_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_ALARM_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_ALARM_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_ALARM_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_ALARM_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_ALARM_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_ALARM_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_ALARM_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_ALARM_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_ALARM_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_ALARM_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_ALARM_4_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_SECURITY_ALARM = 0x1000;
        constexpr   int IC_READ_ALARM_4_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_READ_ALARM_4_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_STORED_ALARM_4
        constexpr  XDB::REG_ADDR_TYPE IC_READ_STORED_ALARM_4 = 0x1a0064;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CLP = 0x1;
        constexpr   int IC_READ_STORED_ALARM_4_CLP_OFFSET = 0;
        constexpr   int IC_READ_STORED_ALARM_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CLN = 0x2;
        constexpr   int IC_READ_STORED_ALARM_4_CLN_OFFSET = 1;
        constexpr   int IC_READ_STORED_ALARM_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_SNRD = 0x4;
        constexpr   int IC_READ_STORED_ALARM_4_SNRD_OFFSET = 2;
        constexpr   int IC_READ_STORED_ALARM_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_TOV_AMP = 0x8;
        constexpr   int IC_READ_STORED_ALARM_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_STORED_ALARM_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_TURNED_OFF_GATES = 0x10;
        constexpr   int IC_READ_STORED_ALARM_4_TURNED_OFF_GATES_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_4_TURNED_OFF_GATES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_STORED_ALARM_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_STORED_ALARM_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_STORED_ALARM_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_STORED_ALARM_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_STORED_ALARM_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_STORED_ALARM_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_STORED_ALARM_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_STORED_ALARM_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_STORED_ALARM_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_STORED_ALARM_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_STORED_ALARM_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_STORED_ALARM_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_STORED_ALARM_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_STORED_ALARM_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_STORED_ALARM_4_CN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SUM_ALARM_ENABLE_4
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENABLE_4 = 0x1a0068;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CLP = 0x1;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CLP_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CLN = 0x2;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CLN_OFFSET = 1;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_SNRD = 0x4;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_TOV_AMP = 0x8;
        constexpr   int IC_SUM_ALARM_ENABLE_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_ALARM_ENABLE_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_SUM_STORE_ENABLE_4
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORE_ENABLE_4 = 0x1a006c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CLP = 0x1;
        constexpr   int IC_SUM_STORE_ENABLE_4_CLP_OFFSET = 0;
        constexpr   int IC_SUM_STORE_ENABLE_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CLN = 0x2;
        constexpr   int IC_SUM_STORE_ENABLE_4_CLN_OFFSET = 1;
        constexpr   int IC_SUM_STORE_ENABLE_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_SNRD = 0x4;
        constexpr   int IC_SUM_STORE_ENABLE_4_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_STORE_ENABLE_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_TOV_AMP = 0x8;
        constexpr   int IC_SUM_STORE_ENABLE_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_STORE_ENABLE_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_STORE_ENABLE_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_STORE_ENABLE_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_STORE_ENABLE_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_STORE_ENABLE_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_STORE_ENABLE_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_STORE_ENABLE_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_STORE_ENABLE_4_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_STORE_ENABLE_4_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_STORE_ALARM_ENABLE_4
        constexpr  XDB::REG_ADDR_TYPE IC_STORE_ALARM_ENABLE_4 = 0x1a0070;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CLP = 0x1;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CLP_OFFSET = 0;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CLN = 0x2;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CLN_OFFSET = 1;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_SNRD = 0x4;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SNRD_OFFSET = 2;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_TOV_AMP = 0x8;
        constexpr   int IC_STORE_ALARM_ENABLE_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_STORE_ALARM_ENABLE_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_STORE_ALARM_ENABLE_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_STORE_ALARM_ENABLE_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_STORE_ALARM_ENABLE_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_STORE_ALARM_ENABLE_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_SECURITY_ALARM = 0x1000;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_CLEAR_ALARMS_4
        constexpr  XDB::REG_ADDR_TYPE IC_CLEAR_ALARMS_4 = 0x1a0074;
        constexpr   XDB::REG_MASK_TYPE IC_CLEAR_ALARMS_4_CLEAR = 0x1;
        constexpr   int IC_CLEAR_ALARMS_4_CLEAR_OFFSET = 0;
        constexpr   int IC_CLEAR_ALARMS_4_CLEAR_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_LO_4
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_LO_4 = 0x1a0078;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_LO_4_IC_SERBUS_TX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_LO_4_IC_SERBUS_TX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_LO_4_IC_SERBUS_TX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_HI_4
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_HI_4 = 0x1a007c;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_HI_4_IC_SERBUS_TX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_HI_4_IC_SERBUS_TX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_HI_4_IC_SERBUS_TX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_I_RANGE_4
        constexpr  XDB::REG_ADDR_TYPE IC_I_RANGE_4 = 0x1a0080;
        constexpr   XDB::REG_MASK_TYPE IC_I_RANGE_4_IC_I_RANGE = 0x3ff;
        constexpr   int IC_I_RANGE_4_IC_I_RANGE_OFFSET = 0;
        constexpr   int IC_I_RANGE_4_IC_I_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_V_RANGE_4
        constexpr  XDB::REG_ADDR_TYPE IC_V_RANGE_4 = 0x1a0084;
        constexpr   XDB::REG_MASK_TYPE IC_V_RANGE_4_IC_V_RANGE = 0xf;
        constexpr   int IC_V_RANGE_4_IC_V_RANGE_OFFSET = 0;
        constexpr   int IC_V_RANGE_4_IC_V_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_HOLD_REGISTER_4
        constexpr  XDB::REG_ADDR_TYPE IC_HOLD_REGISTER_4 = 0x1a0088;
        constexpr   XDB::REG_MASK_TYPE IC_HOLD_REGISTER_4_SOURCE_HOLD = 0x1;
        constexpr   int IC_HOLD_REGISTER_4_SOURCE_HOLD_OFFSET = 0;
        constexpr   int IC_HOLD_REGISTER_4_SOURCE_HOLD_RESET = 0x0;
        // Definitions for System_System::IC_MODULATION_MODE_4
        constexpr  XDB::REG_ADDR_TYPE IC_MODULATION_MODE_4 = 0x1a008c;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_4_V_MODE = 0x1;
        constexpr   int IC_MODULATION_MODE_4_V_MODE_OFFSET = 0;
        constexpr   int IC_MODULATION_MODE_4_V_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_4_I_MODE = 0x2;
        constexpr   int IC_MODULATION_MODE_4_I_MODE_OFFSET = 1;
        constexpr   int IC_MODULATION_MODE_4_I_MODE_RESET = 0x0;
        // Definitions for System_System::IC_POWER_SUPPLY_4
        constexpr  XDB::REG_ADDR_TYPE IC_POWER_SUPPLY_4 = 0x1a0090;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_4_P36V_ON = 0x1;
        constexpr   int IC_POWER_SUPPLY_4_P36V_ON_OFFSET = 0;
        constexpr   int IC_POWER_SUPPLY_4_P36V_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_4_P72V_ON = 0x2;
        constexpr   int IC_POWER_SUPPLY_4_P72V_ON_OFFSET = 1;
        constexpr   int IC_POWER_SUPPLY_4_P72V_ON_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_READ_4
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_READ_4 = 0x1a0094;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_4_KEL_HI_READ = 0x1;
        constexpr   int IC_KELVIN_READ_4_KEL_HI_READ_OFFSET = 0;
        constexpr   int IC_KELVIN_READ_4_KEL_HI_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_4_KEL_LO_READ = 0x2;
        constexpr   int IC_KELVIN_READ_4_KEL_LO_READ_OFFSET = 1;
        constexpr   int IC_KELVIN_READ_4_KEL_LO_READ_RESET = 0x0;
        // Definitions for System_System::IC_COMP_READ_4
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_READ_4 = 0x1a0098;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_V1 = 0x1;
        constexpr   int IC_COMP_READ_4_COMP_V1_OFFSET = 0;
        constexpr   int IC_COMP_READ_4_COMP_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_V2 = 0x2;
        constexpr   int IC_COMP_READ_4_COMP_V2_OFFSET = 1;
        constexpr   int IC_COMP_READ_4_COMP_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_I1 = 0x4;
        constexpr   int IC_COMP_READ_4_COMP_I1_OFFSET = 2;
        constexpr   int IC_COMP_READ_4_COMP_I1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_I2 = 0x8;
        constexpr   int IC_COMP_READ_4_COMP_I2_OFFSET = 3;
        constexpr   int IC_COMP_READ_4_COMP_I2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_V_HYST = 0x10;
        constexpr   int IC_COMP_READ_4_COMP_V_HYST_OFFSET = 4;
        constexpr   int IC_COMP_READ_4_COMP_V_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_I_HYST = 0x20;
        constexpr   int IC_COMP_READ_4_COMP_I_HYST_OFFSET = 5;
        constexpr   int IC_COMP_READ_4_COMP_I_HYST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_LATCH_4
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_LATCH_4 = 0x1a009c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_4_KEL_HI_LATCH = 0x1;
        constexpr   int IC_KELVIN_LATCH_4_KEL_HI_LATCH_OFFSET = 0;
        constexpr   int IC_KELVIN_LATCH_4_KEL_HI_LATCH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_4_KEL_LO_LATCH = 0x2;
        constexpr   int IC_KELVIN_LATCH_4_KEL_LO_LATCH_OFFSET = 1;
        constexpr   int IC_KELVIN_LATCH_4_KEL_LO_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_DAC_4
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_DAC_4 = 0x1a00a0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC = 0xffff;
        constexpr   int IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_DAC_4
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_DAC_4 = 0x1a00a4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC = 0xffff;
        constexpr   int IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_DAC_4
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_DAC_4 = 0x1a00a8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_DAC_4_IC_CLAMP_NEG_DAC = 0xffff;
        constexpr   int IC_CLAMP_NEG_DAC_4_IC_CLAMP_NEG_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_DAC_4_IC_CLAMP_NEG_DAC_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_TARGET_4
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_TARGET_4 = 0x1a00b0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_TARGET_4_IC_SOURCE_VALUE_TARGET = 0xffff;
        constexpr   int IC_SOURCE_VALUE_TARGET_4_IC_SOURCE_VALUE_TARGET_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_TARGET_4_IC_SOURCE_VALUE_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_TARGET_4
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_TARGET_4 = 0x1a00b4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_TARGET_4_IC_CLAMP_POS_TARGET = 0xffff;
        constexpr   int IC_CLAMP_POS_TARGET_4_IC_CLAMP_POS_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_TARGET_4_IC_CLAMP_POS_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_TARGET_4
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_TARGET_4 = 0x1a00b8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_TARGET_4_IC_CLAMP_NEG_TARGET = 0xffff;
        constexpr   int IC_CLAMP_NEG_TARGET_4_IC_CLAMP_NEG_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_TARGET_4_IC_CLAMP_NEG_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_LO_4
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_LO_4 = 0x1a00e0;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_LO_4_IC_SERBUS_RX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_LO_4_IC_SERBUS_RX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_LO_4_IC_SERBUS_RX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_HI_4
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_HI_4 = 0x1a00e4;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_HI_4_IC_SERBUS_RX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_HI_4_IC_SERBUS_RX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_HI_4_IC_SERBUS_RX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_PLD_BUILD_4
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_BUILD_4 = 0x1a00ec;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_BUILD_4_IC_PLD_BUILD = 0xffff;
        constexpr   int IC_PLD_BUILD_4_IC_PLD_BUILD_OFFSET = 0;
        constexpr   int IC_PLD_BUILD_4_IC_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_OF_RANGE_4
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_OF_RANGE_4 = 0x1a00f0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_4_SV_OVERFLOW = 0x1;
        constexpr   int IC_SV_OUT_OF_RANGE_4_SV_OVERFLOW_OFFSET = 0;
        constexpr   int IC_SV_OUT_OF_RANGE_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_4_SV_UNDERFLOW = 0x2;
        constexpr   int IC_SV_OUT_OF_RANGE_4_SV_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_SV_OUT_OF_RANGE_4_SV_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_4
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_4 = 0x1a00f4;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_4_IC_SV_OUT = 0xffff;
        constexpr   int IC_SV_OUT_4_IC_SV_OUT_OFFSET = 0;
        constexpr   int IC_SV_OUT_4_IC_SV_OUT_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_OF_RANGE_4
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_OF_RANGE_4 = 0x1a00f8;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_4_CLP_OVERFLOW = 0x1;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLP_OVERFLOW_OFFSET = 0;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_4_CLP_UNDERFLOW = 0x2;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLP_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_4_CLN_OVERFLOW = 0x4;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLN_OVERFLOW_OFFSET = 2;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_4_CLN_UNDERFLOW = 0x8;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLN_UNDERFLOW_OFFSET = 3;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_4
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_4 = 0x1a00fc;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_4_IC_CL_OUT = 0xffff;
        constexpr   int IC_CL_OUT_4_IC_CL_OUT_OFFSET = 0;
        constexpr   int IC_CL_OUT_4_IC_CL_OUT_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_TRIGGER_4
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_TRIGGER_4 = 0x1a0200;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT = 0x1;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT = 0x2;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT = 0x4;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL = 0x8;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH = 0x10;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG = 0x20;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG = 0x40;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG_OFFSET = 6;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU = 0x100;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_STOP_4
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_STOP_4 = 0x1a0204;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_RES = 0x40;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_RES_OFFSET = 6;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_RES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_OGT_SELFTEST_4
        constexpr  XDB::REG_ADDR_TYPE IC_OGT_SELFTEST_4 = 0x1a0208;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_4_OGT_SELFTEST_ENA = 0x1;
        constexpr   int IC_OGT_SELFTEST_4_OGT_SELFTEST_ENA_OFFSET = 0;
        constexpr   int IC_OGT_SELFTEST_4_OGT_SELFTEST_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_4_OGT_HIGH_FORCE = 0x2;
        constexpr   int IC_OGT_SELFTEST_4_OGT_HIGH_FORCE_OFFSET = 1;
        constexpr   int IC_OGT_SELFTEST_4_OGT_HIGH_FORCE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_4_OGT_HIGH_SENSE = 0x4;
        constexpr   int IC_OGT_SELFTEST_4_OGT_HIGH_SENSE_OFFSET = 2;
        constexpr   int IC_OGT_SELFTEST_4_OGT_HIGH_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_4_GUARD = 0x8;
        constexpr   int IC_OGT_SELFTEST_4_GUARD_OFFSET = 3;
        constexpr   int IC_OGT_SELFTEST_4_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_4_OGT_LOW_SENSE = 0x10;
        constexpr   int IC_OGT_SELFTEST_4_OGT_LOW_SENSE_OFFSET = 4;
        constexpr   int IC_OGT_SELFTEST_4_OGT_LOW_SENSE_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_STATUS_4
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_STATUS_4 = 0x1a020c;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_STATUS_4_IC_TIMER_STATUS = 0x7f;
        constexpr   int IC_TIMER_STATUS_4_IC_TIMER_STATUS_OFFSET = 0;
        constexpr   int IC_TIMER_STATUS_4_IC_TIMER_STATUS_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_RESET_4
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_RESET_4 = 0x1a0210;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_NONAME = 0x40;
        constexpr   int IC_TIMER_RESET_4_NONAME_OFFSET = 6;
        constexpr   int IC_TIMER_RESET_4_NONAME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_LOW_4
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_LOW_4 = 0x1a0300;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_LOW_4_IC_MEAS_DATA_LOW = 0xffff;
        constexpr   int IC_MEAS_DATA_LOW_4_IC_MEAS_DATA_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_LOW_4_IC_MEAS_DATA_LOW_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_HIGH_4
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_HIGH_4 = 0x1a0304;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_HIGH_4_IC_MEAS_DATA_HIGH = 0xffff;
        constexpr   int IC_MEAS_DATA_HIGH_4_IC_MEAS_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_HIGH_4_IC_MEAS_DATA_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_ADC_IN_SELECT_4
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_IN_SELECT_4 = 0x1a0308;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_4_ADC_IN_SEL0 = 0x1;
        constexpr   int IC_ADC_IN_SELECT_4_ADC_IN_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_IN_SELECT_4_ADC_IN_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_4_ADC_IN_SEL1 = 0x2;
        constexpr   int IC_ADC_IN_SELECT_4_ADC_IN_SEL1_OFFSET = 1;
        constexpr   int IC_ADC_IN_SELECT_4_ADC_IN_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_FILTER_SEL_4
        constexpr  XDB::REG_ADDR_TYPE IC_FILTER_SEL_4 = 0x1a030c;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_4_FILTER_SEL0 = 0x1;
        constexpr   int IC_FILTER_SEL_4_FILTER_SEL0_OFFSET = 0;
        constexpr   int IC_FILTER_SEL_4_FILTER_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_4_FILTER_SEL1 = 0x2;
        constexpr   int IC_FILTER_SEL_4_FILTER_SEL1_OFFSET = 1;
        constexpr   int IC_FILTER_SEL_4_FILTER_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_NUM_SAMPLES_4
        constexpr  XDB::REG_ADDR_TYPE IC_NUM_SAMPLES_4 = 0x1a0310;
        constexpr   XDB::REG_MASK_TYPE IC_NUM_SAMPLES_4_IC_NUM_SAMPLES = 0xffff;
        constexpr   int IC_NUM_SAMPLES_4_IC_NUM_SAMPLES_OFFSET = 0;
        constexpr   int IC_NUM_SAMPLES_4_IC_NUM_SAMPLES_RESET = 0x0;
        // Definitions for System_System::IC_DIGITIZER_MODE_4
        constexpr  XDB::REG_ADDR_TYPE IC_DIGITIZER_MODE_4 = 0x1a0314;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_4_BUSY = 0x1;
        constexpr   int IC_DIGITIZER_MODE_4_BUSY_OFFSET = 0;
        constexpr   int IC_DIGITIZER_MODE_4_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_4_UNDERFLOW = 0x2;
        constexpr   int IC_DIGITIZER_MODE_4_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DIGITIZER_MODE_4_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_4_OVERFLOW = 0x4;
        constexpr   int IC_DIGITIZER_MODE_4_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DIGITIZER_MODE_4_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_4_ADDR_RST_MODE = 0x8;
        constexpr   int IC_DIGITIZER_MODE_4_ADDR_RST_MODE_OFFSET = 3;
        constexpr   int IC_DIGITIZER_MODE_4_ADDR_RST_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_4_TRIGGER_LATCH = 0x10;
        constexpr   int IC_DIGITIZER_MODE_4_TRIGGER_LATCH_OFFSET = 4;
        constexpr   int IC_DIGITIZER_MODE_4_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_LOW_4
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_LOW_4 = 0x1a0318;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_LOW_4_IC_SAMPLE_FREQ_LOW = 0xffff;
        constexpr   int IC_SAMPLE_FREQ_LOW_4_IC_SAMPLE_FREQ_LOW_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_LOW_4_IC_SAMPLE_FREQ_LOW_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_HIGH_4
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_HIGH_4 = 0x1a031c;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_HIGH_4_IC_SAMPLE_FREQ_HIGH = 0x7f;
        constexpr   int IC_SAMPLE_FREQ_HIGH_4_IC_SAMPLE_FREQ_HIGH_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_HIGH_4_IC_SAMPLE_FREQ_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_COUNT_4
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_COUNT_4 = 0x1a0320;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_COUNT_4_IC_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_SAMPLE_COUNT_4_IC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_SAMPLE_COUNT_4_IC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for System_System::IC_RESET_RAM_ADDR_4
        constexpr  XDB::REG_ADDR_TYPE IC_RESET_RAM_ADDR_4 = 0x1a0324;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR = 0x1;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR_OFFSET = 0;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR = 0x2;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR_OFFSET = 1;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH = 0x4;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH_OFFSET = 2;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_RAM_ADDR_4
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_RAM_ADDR_4 = 0x1a0328;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR = 0x1fff;
        constexpr   int IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_VALID = 0x2000;
        constexpr   int IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_VALID_OFFSET = 13;
        constexpr   int IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_VALID_RESET = 0x0;
        // Definitions for System_System::IC_DIG_RAM_POS_4
        constexpr  XDB::REG_ADDR_TYPE IC_DIG_RAM_POS_4 = 0x1a032c;
        constexpr   XDB::REG_MASK_TYPE IC_DIG_RAM_POS_4_IC_DIG_RAM_POS = 0x3fff;
        constexpr   int IC_DIG_RAM_POS_4_IC_DIG_RAM_POS_OFFSET = 0;
        constexpr   int IC_DIG_RAM_POS_4_IC_DIG_RAM_POS_RESET = 0x0;
        // Definitions for System_System::IC_ADC_VALUE_4
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_VALUE_4 = 0x1a0330;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_VALUE_4_IC_ADC_VALUE = 0xffff;
        constexpr   int IC_ADC_VALUE_4_IC_ADC_VALUE_OFFSET = 0;
        constexpr   int IC_ADC_VALUE_4_IC_ADC_VALUE_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TESTREG2_4
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TESTREG2_4 = 0x1a0334;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TESTREG2_4_IC_ADC_TESTREG2 = 0xffff;
        constexpr   int IC_ADC_TESTREG2_4_IC_ADC_TESTREG2_OFFSET = 0;
        constexpr   int IC_ADC_TESTREG2_4_IC_ADC_TESTREG2_RESET = 0x0;
        // Definitions for System_System::IC_DA_TEST_REG_4
        constexpr  XDB::REG_ADDR_TYPE IC_DA_TEST_REG_4 = 0x1a0338;
        constexpr   XDB::REG_MASK_TYPE IC_DA_TEST_REG_4_IC_DA_TEST_REG = 0xff;
        constexpr   int IC_DA_TEST_REG_4_IC_DA_TEST_REG_OFFSET = 0;
        constexpr   int IC_DA_TEST_REG_4_IC_DA_TEST_REG_RESET = 0x0;
        // Definitions for System_System::IC_DIFF_AMP_RANGE_4
        constexpr  XDB::REG_ADDR_TYPE IC_DIFF_AMP_RANGE_4 = 0x1a0340;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_4_RANGE0 = 0x1;
        constexpr   int IC_DIFF_AMP_RANGE_4_RANGE0_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_4_RANGE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_4_RANGE1 = 0x2;
        constexpr   int IC_DIFF_AMP_RANGE_4_RANGE1_OFFSET = 1;
        constexpr   int IC_DIFF_AMP_RANGE_4_RANGE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_4_EXT_SEL = 0x1f;
        constexpr   int IC_DIFF_AMP_RANGE_4_EXT_SEL_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_4_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_4_EXT_INVERT = 0x20;
        constexpr   int IC_DIFF_AMP_RANGE_4_EXT_INVERT_OFFSET = 5;
        constexpr   int IC_DIFF_AMP_RANGE_4_EXT_INVERT_RESET = 0x0;
      // End Module System
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_8
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_8 = 0x1c0034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_8_IC_PLD_VER_SEL = 0x7;
        constexpr   int IC_PLD_VER_8_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_8_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_8_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_8_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_8_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_8
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_8 = 0x1c0038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_8_IC_REG_TEST = 0xffff;
        constexpr   int IC_REG_TEST_8_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_8_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_RLYS_8
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_RLYS_8 = 0x1c003c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_RLYS_8_IC_KELVIN_RLYS = 0x1;
        constexpr   int IC_KELVIN_RLYS_8_IC_KELVIN_RLYS_OFFSET = 0;
        constexpr   int IC_KELVIN_RLYS_8_IC_KELVIN_RLYS_RESET = 0x0;
        // Definitions for System_System::IC_REG_ST_8
        constexpr  XDB::REG_ADDR_TYPE IC_REG_ST_8 = 0x1c0044;
        constexpr   XDB::REG_MASK_TYPE IC_REG_ST_8_IC_REG_ST = 0x3;
        constexpr   int IC_REG_ST_8_IC_REG_ST_OFFSET = 0;
        constexpr   int IC_REG_ST_8_IC_REG_ST_RESET = 0x0;
        // Definitions for System_System::IC_CAL_HI_GUARD_8
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_HI_GUARD_8 = 0x1c0048;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_HI_GUARD_8_IC_CAL_HI_GUARD = 0x1;
        constexpr   int IC_CAL_HI_GUARD_8_IC_CAL_HI_GUARD_OFFSET = 0;
        constexpr   int IC_CAL_HI_GUARD_8_IC_CAL_HI_GUARD_RESET = 0x0;
        // Definitions for System_System::IC_REG_SR_8
        constexpr  XDB::REG_ADDR_TYPE IC_REG_SR_8 = 0x1c004c;
        constexpr   XDB::REG_MASK_TYPE IC_REG_SR_8_IC_REG_SR = 0x1;
        constexpr   int IC_REG_SR_8_IC_REG_SR_OFFSET = 0;
        constexpr   int IC_REG_SR_8_IC_REG_SR_RESET = 0x0;
        // Definitions for System_System::IC_FS_CLAMP_REG_8
        constexpr  XDB::REG_ADDR_TYPE IC_FS_CLAMP_REG_8 = 0x1c0050;
        constexpr   XDB::REG_MASK_TYPE IC_FS_CLAMP_REG_8_IC_FS_CLAMP_REG = 0x1;
        constexpr   int IC_FS_CLAMP_REG_8_IC_FS_CLAMP_REG_OFFSET = 0;
        constexpr   int IC_FS_CLAMP_REG_8_IC_FS_CLAMP_REG_RESET = 0x0;
        // Definitions for System_System::IC_HI_LO_S_SHORT_8
        constexpr  XDB::REG_ADDR_TYPE IC_HI_LO_S_SHORT_8 = 0x1c0054;
        constexpr   XDB::REG_MASK_TYPE IC_HI_LO_S_SHORT_8_IC_HI_LO_S_SHORT = 0xf;
        constexpr   int IC_HI_LO_S_SHORT_8_IC_HI_LO_S_SHORT_OFFSET = 0;
        constexpr   int IC_HI_LO_S_SHORT_8_IC_HI_LO_S_SHORT_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_SECURITY_ALARM_8
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_SECURITY_ALARM_8 = 0x1c0058;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM = 0x1;
        constexpr   int IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM_OFFSET = 0;
        constexpr   int IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_ALARMS_8
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_ALARMS_8 = 0x1c005c;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CLP = 0x1;
        constexpr   int IC_FORCE_ALARMS_8_CLP_OFFSET = 0;
        constexpr   int IC_FORCE_ALARMS_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CLN = 0x2;
        constexpr   int IC_FORCE_ALARMS_8_CLN_OFFSET = 1;
        constexpr   int IC_FORCE_ALARMS_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_SNRD = 0x4;
        constexpr   int IC_FORCE_ALARMS_8_SNRD_OFFSET = 2;
        constexpr   int IC_FORCE_ALARMS_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_TOV_AMP = 0x8;
        constexpr   int IC_FORCE_ALARMS_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_FORCE_ALARMS_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_FORCE_ALARMS_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_FORCE_ALARMS_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_FORCE_ALARMS_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_FORCE_ALARMS_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_FORCE_ALARMS_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_FORCE_ALARMS_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_FORCE_ALARMS_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_FORCE_ALARMS_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_FORCE_ALARMS_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_FORCE_ALARMS_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_FORCE_ALARMS_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_FORCE_ALARMS_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_FORCE_ALARMS_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_FORCE_ALARMS_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_FORCE_ALARMS_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_FORCE_ALARMS_8_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_SECURITY_ALARM = 0x1000;
        constexpr   int IC_FORCE_ALARMS_8_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_FORCE_ALARMS_8_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_ALARM_8
        constexpr  XDB::REG_ADDR_TYPE IC_READ_ALARM_8 = 0x1c0060;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CLP = 0x1;
        constexpr   int IC_READ_ALARM_8_CLP_OFFSET = 0;
        constexpr   int IC_READ_ALARM_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CLN = 0x2;
        constexpr   int IC_READ_ALARM_8_CLN_OFFSET = 1;
        constexpr   int IC_READ_ALARM_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_SNRD = 0x4;
        constexpr   int IC_READ_ALARM_8_SNRD_OFFSET = 2;
        constexpr   int IC_READ_ALARM_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_TOV_AMP = 0x8;
        constexpr   int IC_READ_ALARM_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_ALARM_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_ALARM_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_ALARM_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_ALARM_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_ALARM_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_ALARM_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_ALARM_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_ALARM_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_ALARM_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_ALARM_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_ALARM_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_ALARM_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_ALARM_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_ALARM_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_ALARM_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_ALARM_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_ALARM_8_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_SECURITY_ALARM = 0x1000;
        constexpr   int IC_READ_ALARM_8_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_READ_ALARM_8_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_STORED_ALARM_8
        constexpr  XDB::REG_ADDR_TYPE IC_READ_STORED_ALARM_8 = 0x1c0064;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CLP = 0x1;
        constexpr   int IC_READ_STORED_ALARM_8_CLP_OFFSET = 0;
        constexpr   int IC_READ_STORED_ALARM_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CLN = 0x2;
        constexpr   int IC_READ_STORED_ALARM_8_CLN_OFFSET = 1;
        constexpr   int IC_READ_STORED_ALARM_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_SNRD = 0x4;
        constexpr   int IC_READ_STORED_ALARM_8_SNRD_OFFSET = 2;
        constexpr   int IC_READ_STORED_ALARM_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_TOV_AMP = 0x8;
        constexpr   int IC_READ_STORED_ALARM_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_STORED_ALARM_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_TURNED_OFF_GATES = 0x10;
        constexpr   int IC_READ_STORED_ALARM_8_TURNED_OFF_GATES_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_8_TURNED_OFF_GATES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_STORED_ALARM_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_STORED_ALARM_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_STORED_ALARM_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_STORED_ALARM_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_STORED_ALARM_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_STORED_ALARM_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_STORED_ALARM_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_STORED_ALARM_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_STORED_ALARM_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_STORED_ALARM_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_STORED_ALARM_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_STORED_ALARM_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_STORED_ALARM_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_STORED_ALARM_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_STORED_ALARM_8_CN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SUM_ALARM_ENABLE_8
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENABLE_8 = 0x1c0068;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CLP = 0x1;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CLP_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CLN = 0x2;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CLN_OFFSET = 1;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_SNRD = 0x4;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_TOV_AMP = 0x8;
        constexpr   int IC_SUM_ALARM_ENABLE_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_ALARM_ENABLE_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_SUM_STORE_ENABLE_8
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORE_ENABLE_8 = 0x1c006c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CLP = 0x1;
        constexpr   int IC_SUM_STORE_ENABLE_8_CLP_OFFSET = 0;
        constexpr   int IC_SUM_STORE_ENABLE_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CLN = 0x2;
        constexpr   int IC_SUM_STORE_ENABLE_8_CLN_OFFSET = 1;
        constexpr   int IC_SUM_STORE_ENABLE_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_SNRD = 0x4;
        constexpr   int IC_SUM_STORE_ENABLE_8_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_STORE_ENABLE_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_TOV_AMP = 0x8;
        constexpr   int IC_SUM_STORE_ENABLE_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_STORE_ENABLE_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_STORE_ENABLE_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_STORE_ENABLE_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_STORE_ENABLE_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_STORE_ENABLE_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_STORE_ENABLE_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_STORE_ENABLE_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_STORE_ENABLE_8_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_STORE_ENABLE_8_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_STORE_ALARM_ENABLE_8
        constexpr  XDB::REG_ADDR_TYPE IC_STORE_ALARM_ENABLE_8 = 0x1c0070;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CLP = 0x1;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CLP_OFFSET = 0;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CLN = 0x2;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CLN_OFFSET = 1;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_SNRD = 0x4;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SNRD_OFFSET = 2;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_TOV_AMP = 0x8;
        constexpr   int IC_STORE_ALARM_ENABLE_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_STORE_ALARM_ENABLE_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_STORE_ALARM_ENABLE_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_STORE_ALARM_ENABLE_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_STORE_ALARM_ENABLE_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_STORE_ALARM_ENABLE_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_SECURITY_ALARM = 0x1000;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_CLEAR_ALARMS_8
        constexpr  XDB::REG_ADDR_TYPE IC_CLEAR_ALARMS_8 = 0x1c0074;
        constexpr   XDB::REG_MASK_TYPE IC_CLEAR_ALARMS_8_CLEAR = 0x1;
        constexpr   int IC_CLEAR_ALARMS_8_CLEAR_OFFSET = 0;
        constexpr   int IC_CLEAR_ALARMS_8_CLEAR_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_LO_8
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_LO_8 = 0x1c0078;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_LO_8_IC_SERBUS_TX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_LO_8_IC_SERBUS_TX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_LO_8_IC_SERBUS_TX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_HI_8
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_HI_8 = 0x1c007c;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_HI_8_IC_SERBUS_TX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_HI_8_IC_SERBUS_TX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_HI_8_IC_SERBUS_TX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_I_RANGE_8
        constexpr  XDB::REG_ADDR_TYPE IC_I_RANGE_8 = 0x1c0080;
        constexpr   XDB::REG_MASK_TYPE IC_I_RANGE_8_IC_I_RANGE = 0x3ff;
        constexpr   int IC_I_RANGE_8_IC_I_RANGE_OFFSET = 0;
        constexpr   int IC_I_RANGE_8_IC_I_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_V_RANGE_8
        constexpr  XDB::REG_ADDR_TYPE IC_V_RANGE_8 = 0x1c0084;
        constexpr   XDB::REG_MASK_TYPE IC_V_RANGE_8_IC_V_RANGE = 0xf;
        constexpr   int IC_V_RANGE_8_IC_V_RANGE_OFFSET = 0;
        constexpr   int IC_V_RANGE_8_IC_V_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_HOLD_REGISTER_8
        constexpr  XDB::REG_ADDR_TYPE IC_HOLD_REGISTER_8 = 0x1c0088;
        constexpr   XDB::REG_MASK_TYPE IC_HOLD_REGISTER_8_SOURCE_HOLD = 0x1;
        constexpr   int IC_HOLD_REGISTER_8_SOURCE_HOLD_OFFSET = 0;
        constexpr   int IC_HOLD_REGISTER_8_SOURCE_HOLD_RESET = 0x0;
        // Definitions for System_System::IC_MODULATION_MODE_8
        constexpr  XDB::REG_ADDR_TYPE IC_MODULATION_MODE_8 = 0x1c008c;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_8_V_MODE = 0x1;
        constexpr   int IC_MODULATION_MODE_8_V_MODE_OFFSET = 0;
        constexpr   int IC_MODULATION_MODE_8_V_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_8_I_MODE = 0x2;
        constexpr   int IC_MODULATION_MODE_8_I_MODE_OFFSET = 1;
        constexpr   int IC_MODULATION_MODE_8_I_MODE_RESET = 0x0;
        // Definitions for System_System::IC_POWER_SUPPLY_8
        constexpr  XDB::REG_ADDR_TYPE IC_POWER_SUPPLY_8 = 0x1c0090;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_8_P36V_ON = 0x1;
        constexpr   int IC_POWER_SUPPLY_8_P36V_ON_OFFSET = 0;
        constexpr   int IC_POWER_SUPPLY_8_P36V_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_8_P72V_ON = 0x2;
        constexpr   int IC_POWER_SUPPLY_8_P72V_ON_OFFSET = 1;
        constexpr   int IC_POWER_SUPPLY_8_P72V_ON_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_READ_8
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_READ_8 = 0x1c0094;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_8_KEL_HI_READ = 0x1;
        constexpr   int IC_KELVIN_READ_8_KEL_HI_READ_OFFSET = 0;
        constexpr   int IC_KELVIN_READ_8_KEL_HI_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_8_KEL_LO_READ = 0x2;
        constexpr   int IC_KELVIN_READ_8_KEL_LO_READ_OFFSET = 1;
        constexpr   int IC_KELVIN_READ_8_KEL_LO_READ_RESET = 0x0;
        // Definitions for System_System::IC_COMP_READ_8
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_READ_8 = 0x1c0098;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_V1 = 0x1;
        constexpr   int IC_COMP_READ_8_COMP_V1_OFFSET = 0;
        constexpr   int IC_COMP_READ_8_COMP_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_V2 = 0x2;
        constexpr   int IC_COMP_READ_8_COMP_V2_OFFSET = 1;
        constexpr   int IC_COMP_READ_8_COMP_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_I1 = 0x4;
        constexpr   int IC_COMP_READ_8_COMP_I1_OFFSET = 2;
        constexpr   int IC_COMP_READ_8_COMP_I1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_I2 = 0x8;
        constexpr   int IC_COMP_READ_8_COMP_I2_OFFSET = 3;
        constexpr   int IC_COMP_READ_8_COMP_I2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_V_HYST = 0x10;
        constexpr   int IC_COMP_READ_8_COMP_V_HYST_OFFSET = 4;
        constexpr   int IC_COMP_READ_8_COMP_V_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_I_HYST = 0x20;
        constexpr   int IC_COMP_READ_8_COMP_I_HYST_OFFSET = 5;
        constexpr   int IC_COMP_READ_8_COMP_I_HYST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_LATCH_8
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_LATCH_8 = 0x1c009c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_8_KEL_HI_LATCH = 0x1;
        constexpr   int IC_KELVIN_LATCH_8_KEL_HI_LATCH_OFFSET = 0;
        constexpr   int IC_KELVIN_LATCH_8_KEL_HI_LATCH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_8_KEL_LO_LATCH = 0x2;
        constexpr   int IC_KELVIN_LATCH_8_KEL_LO_LATCH_OFFSET = 1;
        constexpr   int IC_KELVIN_LATCH_8_KEL_LO_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_DAC_8
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_DAC_8 = 0x1c00a0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC = 0xffff;
        constexpr   int IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_DAC_8
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_DAC_8 = 0x1c00a4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC = 0xffff;
        constexpr   int IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_DAC_8
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_DAC_8 = 0x1c00a8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_DAC_8_IC_CLAMP_NEG_DAC = 0xffff;
        constexpr   int IC_CLAMP_NEG_DAC_8_IC_CLAMP_NEG_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_DAC_8_IC_CLAMP_NEG_DAC_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_TARGET_8
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_TARGET_8 = 0x1c00b0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_TARGET_8_IC_SOURCE_VALUE_TARGET = 0xffff;
        constexpr   int IC_SOURCE_VALUE_TARGET_8_IC_SOURCE_VALUE_TARGET_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_TARGET_8_IC_SOURCE_VALUE_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_TARGET_8
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_TARGET_8 = 0x1c00b4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_TARGET_8_IC_CLAMP_POS_TARGET = 0xffff;
        constexpr   int IC_CLAMP_POS_TARGET_8_IC_CLAMP_POS_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_TARGET_8_IC_CLAMP_POS_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_TARGET_8
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_TARGET_8 = 0x1c00b8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_TARGET_8_IC_CLAMP_NEG_TARGET = 0xffff;
        constexpr   int IC_CLAMP_NEG_TARGET_8_IC_CLAMP_NEG_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_TARGET_8_IC_CLAMP_NEG_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_LO_8
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_LO_8 = 0x1c00e0;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_LO_8_IC_SERBUS_RX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_LO_8_IC_SERBUS_RX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_LO_8_IC_SERBUS_RX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_HI_8
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_HI_8 = 0x1c00e4;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_HI_8_IC_SERBUS_RX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_HI_8_IC_SERBUS_RX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_HI_8_IC_SERBUS_RX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_PLD_BUILD_8
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_BUILD_8 = 0x1c00ec;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_BUILD_8_IC_PLD_BUILD = 0xffff;
        constexpr   int IC_PLD_BUILD_8_IC_PLD_BUILD_OFFSET = 0;
        constexpr   int IC_PLD_BUILD_8_IC_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_OF_RANGE_8
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_OF_RANGE_8 = 0x1c00f0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_8_SV_OVERFLOW = 0x1;
        constexpr   int IC_SV_OUT_OF_RANGE_8_SV_OVERFLOW_OFFSET = 0;
        constexpr   int IC_SV_OUT_OF_RANGE_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_8_SV_UNDERFLOW = 0x2;
        constexpr   int IC_SV_OUT_OF_RANGE_8_SV_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_SV_OUT_OF_RANGE_8_SV_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_8
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_8 = 0x1c00f4;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_8_IC_SV_OUT = 0xffff;
        constexpr   int IC_SV_OUT_8_IC_SV_OUT_OFFSET = 0;
        constexpr   int IC_SV_OUT_8_IC_SV_OUT_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_OF_RANGE_8
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_OF_RANGE_8 = 0x1c00f8;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_8_CLP_OVERFLOW = 0x1;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLP_OVERFLOW_OFFSET = 0;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_8_CLP_UNDERFLOW = 0x2;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLP_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_8_CLN_OVERFLOW = 0x4;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLN_OVERFLOW_OFFSET = 2;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_8_CLN_UNDERFLOW = 0x8;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLN_UNDERFLOW_OFFSET = 3;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_8
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_8 = 0x1c00fc;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_8_IC_CL_OUT = 0xffff;
        constexpr   int IC_CL_OUT_8_IC_CL_OUT_OFFSET = 0;
        constexpr   int IC_CL_OUT_8_IC_CL_OUT_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_TRIGGER_8
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_TRIGGER_8 = 0x1c0200;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT = 0x1;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT = 0x2;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT = 0x4;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL = 0x8;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH = 0x10;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG = 0x20;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG = 0x40;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG_OFFSET = 6;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU = 0x100;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_STOP_8
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_STOP_8 = 0x1c0204;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_RES = 0x40;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_RES_OFFSET = 6;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_RES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_OGT_SELFTEST_8
        constexpr  XDB::REG_ADDR_TYPE IC_OGT_SELFTEST_8 = 0x1c0208;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_8_OGT_SELFTEST_ENA = 0x1;
        constexpr   int IC_OGT_SELFTEST_8_OGT_SELFTEST_ENA_OFFSET = 0;
        constexpr   int IC_OGT_SELFTEST_8_OGT_SELFTEST_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_8_OGT_HIGH_FORCE = 0x2;
        constexpr   int IC_OGT_SELFTEST_8_OGT_HIGH_FORCE_OFFSET = 1;
        constexpr   int IC_OGT_SELFTEST_8_OGT_HIGH_FORCE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_8_OGT_HIGH_SENSE = 0x4;
        constexpr   int IC_OGT_SELFTEST_8_OGT_HIGH_SENSE_OFFSET = 2;
        constexpr   int IC_OGT_SELFTEST_8_OGT_HIGH_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_8_GUARD = 0x8;
        constexpr   int IC_OGT_SELFTEST_8_GUARD_OFFSET = 3;
        constexpr   int IC_OGT_SELFTEST_8_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_8_OGT_LOW_SENSE = 0x10;
        constexpr   int IC_OGT_SELFTEST_8_OGT_LOW_SENSE_OFFSET = 4;
        constexpr   int IC_OGT_SELFTEST_8_OGT_LOW_SENSE_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_STATUS_8
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_STATUS_8 = 0x1c020c;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_STATUS_8_IC_TIMER_STATUS = 0x7f;
        constexpr   int IC_TIMER_STATUS_8_IC_TIMER_STATUS_OFFSET = 0;
        constexpr   int IC_TIMER_STATUS_8_IC_TIMER_STATUS_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_RESET_8
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_RESET_8 = 0x1c0210;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_NONAME = 0x40;
        constexpr   int IC_TIMER_RESET_8_NONAME_OFFSET = 6;
        constexpr   int IC_TIMER_RESET_8_NONAME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_LOW_8
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_LOW_8 = 0x1c0300;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_LOW_8_IC_MEAS_DATA_LOW = 0xffff;
        constexpr   int IC_MEAS_DATA_LOW_8_IC_MEAS_DATA_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_LOW_8_IC_MEAS_DATA_LOW_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_HIGH_8
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_HIGH_8 = 0x1c0304;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_HIGH_8_IC_MEAS_DATA_HIGH = 0xffff;
        constexpr   int IC_MEAS_DATA_HIGH_8_IC_MEAS_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_HIGH_8_IC_MEAS_DATA_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_ADC_IN_SELECT_8
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_IN_SELECT_8 = 0x1c0308;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_8_ADC_IN_SEL0 = 0x1;
        constexpr   int IC_ADC_IN_SELECT_8_ADC_IN_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_IN_SELECT_8_ADC_IN_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_8_ADC_IN_SEL1 = 0x2;
        constexpr   int IC_ADC_IN_SELECT_8_ADC_IN_SEL1_OFFSET = 1;
        constexpr   int IC_ADC_IN_SELECT_8_ADC_IN_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_FILTER_SEL_8
        constexpr  XDB::REG_ADDR_TYPE IC_FILTER_SEL_8 = 0x1c030c;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_8_FILTER_SEL0 = 0x1;
        constexpr   int IC_FILTER_SEL_8_FILTER_SEL0_OFFSET = 0;
        constexpr   int IC_FILTER_SEL_8_FILTER_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_8_FILTER_SEL1 = 0x2;
        constexpr   int IC_FILTER_SEL_8_FILTER_SEL1_OFFSET = 1;
        constexpr   int IC_FILTER_SEL_8_FILTER_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_NUM_SAMPLES_8
        constexpr  XDB::REG_ADDR_TYPE IC_NUM_SAMPLES_8 = 0x1c0310;
        constexpr   XDB::REG_MASK_TYPE IC_NUM_SAMPLES_8_IC_NUM_SAMPLES = 0xffff;
        constexpr   int IC_NUM_SAMPLES_8_IC_NUM_SAMPLES_OFFSET = 0;
        constexpr   int IC_NUM_SAMPLES_8_IC_NUM_SAMPLES_RESET = 0x0;
        // Definitions for System_System::IC_DIGITIZER_MODE_8
        constexpr  XDB::REG_ADDR_TYPE IC_DIGITIZER_MODE_8 = 0x1c0314;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_8_BUSY = 0x1;
        constexpr   int IC_DIGITIZER_MODE_8_BUSY_OFFSET = 0;
        constexpr   int IC_DIGITIZER_MODE_8_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_8_UNDERFLOW = 0x2;
        constexpr   int IC_DIGITIZER_MODE_8_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DIGITIZER_MODE_8_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_8_OVERFLOW = 0x4;
        constexpr   int IC_DIGITIZER_MODE_8_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DIGITIZER_MODE_8_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_8_ADDR_RST_MODE = 0x8;
        constexpr   int IC_DIGITIZER_MODE_8_ADDR_RST_MODE_OFFSET = 3;
        constexpr   int IC_DIGITIZER_MODE_8_ADDR_RST_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_8_TRIGGER_LATCH = 0x10;
        constexpr   int IC_DIGITIZER_MODE_8_TRIGGER_LATCH_OFFSET = 4;
        constexpr   int IC_DIGITIZER_MODE_8_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_LOW_8
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_LOW_8 = 0x1c0318;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_LOW_8_IC_SAMPLE_FREQ_LOW = 0xffff;
        constexpr   int IC_SAMPLE_FREQ_LOW_8_IC_SAMPLE_FREQ_LOW_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_LOW_8_IC_SAMPLE_FREQ_LOW_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_HIGH_8
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_HIGH_8 = 0x1c031c;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_HIGH_8_IC_SAMPLE_FREQ_HIGH = 0x7f;
        constexpr   int IC_SAMPLE_FREQ_HIGH_8_IC_SAMPLE_FREQ_HIGH_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_HIGH_8_IC_SAMPLE_FREQ_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_COUNT_8
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_COUNT_8 = 0x1c0320;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_COUNT_8_IC_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_SAMPLE_COUNT_8_IC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_SAMPLE_COUNT_8_IC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for System_System::IC_RESET_RAM_ADDR_8
        constexpr  XDB::REG_ADDR_TYPE IC_RESET_RAM_ADDR_8 = 0x1c0324;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR = 0x1;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR_OFFSET = 0;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR = 0x2;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR_OFFSET = 1;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH = 0x4;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH_OFFSET = 2;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_RAM_ADDR_8
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_RAM_ADDR_8 = 0x1c0328;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR = 0x1fff;
        constexpr   int IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_VALID = 0x2000;
        constexpr   int IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_VALID_OFFSET = 13;
        constexpr   int IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_VALID_RESET = 0x0;
        // Definitions for System_System::IC_DIG_RAM_POS_8
        constexpr  XDB::REG_ADDR_TYPE IC_DIG_RAM_POS_8 = 0x1c032c;
        constexpr   XDB::REG_MASK_TYPE IC_DIG_RAM_POS_8_IC_DIG_RAM_POS = 0x3fff;
        constexpr   int IC_DIG_RAM_POS_8_IC_DIG_RAM_POS_OFFSET = 0;
        constexpr   int IC_DIG_RAM_POS_8_IC_DIG_RAM_POS_RESET = 0x0;
        // Definitions for System_System::IC_ADC_VALUE_8
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_VALUE_8 = 0x1c0330;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_VALUE_8_IC_ADC_VALUE = 0xffff;
        constexpr   int IC_ADC_VALUE_8_IC_ADC_VALUE_OFFSET = 0;
        constexpr   int IC_ADC_VALUE_8_IC_ADC_VALUE_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TESTREG2_8
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TESTREG2_8 = 0x1c0334;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TESTREG2_8_IC_ADC_TESTREG2 = 0xffff;
        constexpr   int IC_ADC_TESTREG2_8_IC_ADC_TESTREG2_OFFSET = 0;
        constexpr   int IC_ADC_TESTREG2_8_IC_ADC_TESTREG2_RESET = 0x0;
        // Definitions for System_System::IC_DA_TEST_REG_8
        constexpr  XDB::REG_ADDR_TYPE IC_DA_TEST_REG_8 = 0x1c0338;
        constexpr   XDB::REG_MASK_TYPE IC_DA_TEST_REG_8_IC_DA_TEST_REG = 0xff;
        constexpr   int IC_DA_TEST_REG_8_IC_DA_TEST_REG_OFFSET = 0;
        constexpr   int IC_DA_TEST_REG_8_IC_DA_TEST_REG_RESET = 0x0;
        // Definitions for System_System::IC_DIFF_AMP_RANGE_8
        constexpr  XDB::REG_ADDR_TYPE IC_DIFF_AMP_RANGE_8 = 0x1c0340;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_8_RANGE0 = 0x1;
        constexpr   int IC_DIFF_AMP_RANGE_8_RANGE0_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_8_RANGE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_8_RANGE1 = 0x2;
        constexpr   int IC_DIFF_AMP_RANGE_8_RANGE1_OFFSET = 1;
        constexpr   int IC_DIFF_AMP_RANGE_8_RANGE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_8_EXT_SEL = 0x1f;
        constexpr   int IC_DIFF_AMP_RANGE_8_EXT_SEL_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_8_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_8_EXT_INVERT = 0x20;
        constexpr   int IC_DIFF_AMP_RANGE_8_EXT_INVERT_OFFSET = 5;
        constexpr   int IC_DIFF_AMP_RANGE_8_EXT_INVERT_RESET = 0x0;
      // End Module System
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_12
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_12 = 0x1e0034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_12_IC_PLD_VER_SEL = 0x7;
        constexpr   int IC_PLD_VER_12_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_12_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_12_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_12_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_12_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_12
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_12 = 0x1e0038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_12_IC_REG_TEST = 0xffff;
        constexpr   int IC_REG_TEST_12_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_12_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_RLYS_12
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_RLYS_12 = 0x1e003c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_RLYS_12_IC_KELVIN_RLYS = 0x1;
        constexpr   int IC_KELVIN_RLYS_12_IC_KELVIN_RLYS_OFFSET = 0;
        constexpr   int IC_KELVIN_RLYS_12_IC_KELVIN_RLYS_RESET = 0x0;
        // Definitions for System_System::IC_REG_ST_12
        constexpr  XDB::REG_ADDR_TYPE IC_REG_ST_12 = 0x1e0044;
        constexpr   XDB::REG_MASK_TYPE IC_REG_ST_12_IC_REG_ST = 0x3;
        constexpr   int IC_REG_ST_12_IC_REG_ST_OFFSET = 0;
        constexpr   int IC_REG_ST_12_IC_REG_ST_RESET = 0x0;
        // Definitions for System_System::IC_CAL_HI_GUARD_12
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_HI_GUARD_12 = 0x1e0048;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_HI_GUARD_12_IC_CAL_HI_GUARD = 0x1;
        constexpr   int IC_CAL_HI_GUARD_12_IC_CAL_HI_GUARD_OFFSET = 0;
        constexpr   int IC_CAL_HI_GUARD_12_IC_CAL_HI_GUARD_RESET = 0x0;
        // Definitions for System_System::IC_REG_SR_12
        constexpr  XDB::REG_ADDR_TYPE IC_REG_SR_12 = 0x1e004c;
        constexpr   XDB::REG_MASK_TYPE IC_REG_SR_12_IC_REG_SR = 0x1;
        constexpr   int IC_REG_SR_12_IC_REG_SR_OFFSET = 0;
        constexpr   int IC_REG_SR_12_IC_REG_SR_RESET = 0x0;
        // Definitions for System_System::IC_FS_CLAMP_REG_12
        constexpr  XDB::REG_ADDR_TYPE IC_FS_CLAMP_REG_12 = 0x1e0050;
        constexpr   XDB::REG_MASK_TYPE IC_FS_CLAMP_REG_12_IC_FS_CLAMP_REG = 0x1;
        constexpr   int IC_FS_CLAMP_REG_12_IC_FS_CLAMP_REG_OFFSET = 0;
        constexpr   int IC_FS_CLAMP_REG_12_IC_FS_CLAMP_REG_RESET = 0x0;
        // Definitions for System_System::IC_HI_LO_S_SHORT_12
        constexpr  XDB::REG_ADDR_TYPE IC_HI_LO_S_SHORT_12 = 0x1e0054;
        constexpr   XDB::REG_MASK_TYPE IC_HI_LO_S_SHORT_12_IC_HI_LO_S_SHORT = 0xf;
        constexpr   int IC_HI_LO_S_SHORT_12_IC_HI_LO_S_SHORT_OFFSET = 0;
        constexpr   int IC_HI_LO_S_SHORT_12_IC_HI_LO_S_SHORT_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_SECURITY_ALARM_12
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_SECURITY_ALARM_12 = 0x1e0058;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM = 0x1;
        constexpr   int IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM_OFFSET = 0;
        constexpr   int IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_ALARMS_12
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_ALARMS_12 = 0x1e005c;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CLP = 0x1;
        constexpr   int IC_FORCE_ALARMS_12_CLP_OFFSET = 0;
        constexpr   int IC_FORCE_ALARMS_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CLN = 0x2;
        constexpr   int IC_FORCE_ALARMS_12_CLN_OFFSET = 1;
        constexpr   int IC_FORCE_ALARMS_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_SNRD = 0x4;
        constexpr   int IC_FORCE_ALARMS_12_SNRD_OFFSET = 2;
        constexpr   int IC_FORCE_ALARMS_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_TOV_AMP = 0x8;
        constexpr   int IC_FORCE_ALARMS_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_FORCE_ALARMS_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_FORCE_ALARMS_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_FORCE_ALARMS_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_FORCE_ALARMS_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_FORCE_ALARMS_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_FORCE_ALARMS_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_FORCE_ALARMS_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_FORCE_ALARMS_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_FORCE_ALARMS_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_FORCE_ALARMS_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_FORCE_ALARMS_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_FORCE_ALARMS_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_FORCE_ALARMS_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_FORCE_ALARMS_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_FORCE_ALARMS_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_FORCE_ALARMS_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_FORCE_ALARMS_12_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_SECURITY_ALARM = 0x1000;
        constexpr   int IC_FORCE_ALARMS_12_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_FORCE_ALARMS_12_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_ALARM_12
        constexpr  XDB::REG_ADDR_TYPE IC_READ_ALARM_12 = 0x1e0060;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CLP = 0x1;
        constexpr   int IC_READ_ALARM_12_CLP_OFFSET = 0;
        constexpr   int IC_READ_ALARM_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CLN = 0x2;
        constexpr   int IC_READ_ALARM_12_CLN_OFFSET = 1;
        constexpr   int IC_READ_ALARM_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_SNRD = 0x4;
        constexpr   int IC_READ_ALARM_12_SNRD_OFFSET = 2;
        constexpr   int IC_READ_ALARM_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_TOV_AMP = 0x8;
        constexpr   int IC_READ_ALARM_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_ALARM_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_ALARM_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_ALARM_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_ALARM_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_ALARM_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_ALARM_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_ALARM_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_ALARM_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_ALARM_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_ALARM_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_ALARM_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_ALARM_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_ALARM_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_ALARM_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_ALARM_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_ALARM_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_ALARM_12_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_SECURITY_ALARM = 0x1000;
        constexpr   int IC_READ_ALARM_12_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_READ_ALARM_12_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_STORED_ALARM_12
        constexpr  XDB::REG_ADDR_TYPE IC_READ_STORED_ALARM_12 = 0x1e0064;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CLP = 0x1;
        constexpr   int IC_READ_STORED_ALARM_12_CLP_OFFSET = 0;
        constexpr   int IC_READ_STORED_ALARM_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CLN = 0x2;
        constexpr   int IC_READ_STORED_ALARM_12_CLN_OFFSET = 1;
        constexpr   int IC_READ_STORED_ALARM_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_SNRD = 0x4;
        constexpr   int IC_READ_STORED_ALARM_12_SNRD_OFFSET = 2;
        constexpr   int IC_READ_STORED_ALARM_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_TOV_AMP = 0x8;
        constexpr   int IC_READ_STORED_ALARM_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_STORED_ALARM_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_TURNED_OFF_GATES = 0x10;
        constexpr   int IC_READ_STORED_ALARM_12_TURNED_OFF_GATES_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_12_TURNED_OFF_GATES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_STORED_ALARM_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_STORED_ALARM_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_STORED_ALARM_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_STORED_ALARM_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_STORED_ALARM_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_STORED_ALARM_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_STORED_ALARM_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_STORED_ALARM_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_STORED_ALARM_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_STORED_ALARM_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_STORED_ALARM_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_STORED_ALARM_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_STORED_ALARM_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_STORED_ALARM_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_STORED_ALARM_12_CN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SUM_ALARM_ENABLE_12
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENABLE_12 = 0x1e0068;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CLP = 0x1;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CLP_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CLN = 0x2;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CLN_OFFSET = 1;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_SNRD = 0x4;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_TOV_AMP = 0x8;
        constexpr   int IC_SUM_ALARM_ENABLE_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_ALARM_ENABLE_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_SUM_STORE_ENABLE_12
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORE_ENABLE_12 = 0x1e006c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CLP = 0x1;
        constexpr   int IC_SUM_STORE_ENABLE_12_CLP_OFFSET = 0;
        constexpr   int IC_SUM_STORE_ENABLE_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CLN = 0x2;
        constexpr   int IC_SUM_STORE_ENABLE_12_CLN_OFFSET = 1;
        constexpr   int IC_SUM_STORE_ENABLE_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_SNRD = 0x4;
        constexpr   int IC_SUM_STORE_ENABLE_12_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_STORE_ENABLE_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_TOV_AMP = 0x8;
        constexpr   int IC_SUM_STORE_ENABLE_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_STORE_ENABLE_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_STORE_ENABLE_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_STORE_ENABLE_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_STORE_ENABLE_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_STORE_ENABLE_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_STORE_ENABLE_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_STORE_ENABLE_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_STORE_ENABLE_12_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_STORE_ENABLE_12_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_STORE_ALARM_ENABLE_12
        constexpr  XDB::REG_ADDR_TYPE IC_STORE_ALARM_ENABLE_12 = 0x1e0070;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CLP = 0x1;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CLP_OFFSET = 0;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CLN = 0x2;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CLN_OFFSET = 1;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_SNRD = 0x4;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SNRD_OFFSET = 2;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_TOV_AMP = 0x8;
        constexpr   int IC_STORE_ALARM_ENABLE_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_STORE_ALARM_ENABLE_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_STORE_ALARM_ENABLE_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_STORE_ALARM_ENABLE_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_STORE_ALARM_ENABLE_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_STORE_ALARM_ENABLE_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_SECURITY_ALARM = 0x1000;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_CLEAR_ALARMS_12
        constexpr  XDB::REG_ADDR_TYPE IC_CLEAR_ALARMS_12 = 0x1e0074;
        constexpr   XDB::REG_MASK_TYPE IC_CLEAR_ALARMS_12_CLEAR = 0x1;
        constexpr   int IC_CLEAR_ALARMS_12_CLEAR_OFFSET = 0;
        constexpr   int IC_CLEAR_ALARMS_12_CLEAR_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_LO_12
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_LO_12 = 0x1e0078;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_LO_12_IC_SERBUS_TX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_LO_12_IC_SERBUS_TX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_LO_12_IC_SERBUS_TX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_HI_12
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_HI_12 = 0x1e007c;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_HI_12_IC_SERBUS_TX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_HI_12_IC_SERBUS_TX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_HI_12_IC_SERBUS_TX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_I_RANGE_12
        constexpr  XDB::REG_ADDR_TYPE IC_I_RANGE_12 = 0x1e0080;
        constexpr   XDB::REG_MASK_TYPE IC_I_RANGE_12_IC_I_RANGE = 0x3ff;
        constexpr   int IC_I_RANGE_12_IC_I_RANGE_OFFSET = 0;
        constexpr   int IC_I_RANGE_12_IC_I_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_V_RANGE_12
        constexpr  XDB::REG_ADDR_TYPE IC_V_RANGE_12 = 0x1e0084;
        constexpr   XDB::REG_MASK_TYPE IC_V_RANGE_12_IC_V_RANGE = 0xf;
        constexpr   int IC_V_RANGE_12_IC_V_RANGE_OFFSET = 0;
        constexpr   int IC_V_RANGE_12_IC_V_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_HOLD_REGISTER_12
        constexpr  XDB::REG_ADDR_TYPE IC_HOLD_REGISTER_12 = 0x1e0088;
        constexpr   XDB::REG_MASK_TYPE IC_HOLD_REGISTER_12_SOURCE_HOLD = 0x1;
        constexpr   int IC_HOLD_REGISTER_12_SOURCE_HOLD_OFFSET = 0;
        constexpr   int IC_HOLD_REGISTER_12_SOURCE_HOLD_RESET = 0x0;
        // Definitions for System_System::IC_MODULATION_MODE_12
        constexpr  XDB::REG_ADDR_TYPE IC_MODULATION_MODE_12 = 0x1e008c;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_12_V_MODE = 0x1;
        constexpr   int IC_MODULATION_MODE_12_V_MODE_OFFSET = 0;
        constexpr   int IC_MODULATION_MODE_12_V_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_12_I_MODE = 0x2;
        constexpr   int IC_MODULATION_MODE_12_I_MODE_OFFSET = 1;
        constexpr   int IC_MODULATION_MODE_12_I_MODE_RESET = 0x0;
        // Definitions for System_System::IC_POWER_SUPPLY_12
        constexpr  XDB::REG_ADDR_TYPE IC_POWER_SUPPLY_12 = 0x1e0090;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_12_P36V_ON = 0x1;
        constexpr   int IC_POWER_SUPPLY_12_P36V_ON_OFFSET = 0;
        constexpr   int IC_POWER_SUPPLY_12_P36V_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_12_P72V_ON = 0x2;
        constexpr   int IC_POWER_SUPPLY_12_P72V_ON_OFFSET = 1;
        constexpr   int IC_POWER_SUPPLY_12_P72V_ON_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_READ_12
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_READ_12 = 0x1e0094;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_12_KEL_HI_READ = 0x1;
        constexpr   int IC_KELVIN_READ_12_KEL_HI_READ_OFFSET = 0;
        constexpr   int IC_KELVIN_READ_12_KEL_HI_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_12_KEL_LO_READ = 0x2;
        constexpr   int IC_KELVIN_READ_12_KEL_LO_READ_OFFSET = 1;
        constexpr   int IC_KELVIN_READ_12_KEL_LO_READ_RESET = 0x0;
        // Definitions for System_System::IC_COMP_READ_12
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_READ_12 = 0x1e0098;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_V1 = 0x1;
        constexpr   int IC_COMP_READ_12_COMP_V1_OFFSET = 0;
        constexpr   int IC_COMP_READ_12_COMP_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_V2 = 0x2;
        constexpr   int IC_COMP_READ_12_COMP_V2_OFFSET = 1;
        constexpr   int IC_COMP_READ_12_COMP_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_I1 = 0x4;
        constexpr   int IC_COMP_READ_12_COMP_I1_OFFSET = 2;
        constexpr   int IC_COMP_READ_12_COMP_I1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_I2 = 0x8;
        constexpr   int IC_COMP_READ_12_COMP_I2_OFFSET = 3;
        constexpr   int IC_COMP_READ_12_COMP_I2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_V_HYST = 0x10;
        constexpr   int IC_COMP_READ_12_COMP_V_HYST_OFFSET = 4;
        constexpr   int IC_COMP_READ_12_COMP_V_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_I_HYST = 0x20;
        constexpr   int IC_COMP_READ_12_COMP_I_HYST_OFFSET = 5;
        constexpr   int IC_COMP_READ_12_COMP_I_HYST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_LATCH_12
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_LATCH_12 = 0x1e009c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_12_KEL_HI_LATCH = 0x1;
        constexpr   int IC_KELVIN_LATCH_12_KEL_HI_LATCH_OFFSET = 0;
        constexpr   int IC_KELVIN_LATCH_12_KEL_HI_LATCH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_12_KEL_LO_LATCH = 0x2;
        constexpr   int IC_KELVIN_LATCH_12_KEL_LO_LATCH_OFFSET = 1;
        constexpr   int IC_KELVIN_LATCH_12_KEL_LO_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_DAC_12
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_DAC_12 = 0x1e00a0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC = 0xffff;
        constexpr   int IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_DAC_12
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_DAC_12 = 0x1e00a4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC = 0xffff;
        constexpr   int IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_DAC_12
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_DAC_12 = 0x1e00a8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_DAC_12_IC_CLAMP_NEG_DAC = 0xffff;
        constexpr   int IC_CLAMP_NEG_DAC_12_IC_CLAMP_NEG_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_DAC_12_IC_CLAMP_NEG_DAC_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_TARGET_12
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_TARGET_12 = 0x1e00b0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_TARGET_12_IC_SOURCE_VALUE_TARGET = 0xffff;
        constexpr   int IC_SOURCE_VALUE_TARGET_12_IC_SOURCE_VALUE_TARGET_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_TARGET_12_IC_SOURCE_VALUE_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_TARGET_12
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_TARGET_12 = 0x1e00b4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_TARGET_12_IC_CLAMP_POS_TARGET = 0xffff;
        constexpr   int IC_CLAMP_POS_TARGET_12_IC_CLAMP_POS_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_TARGET_12_IC_CLAMP_POS_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_TARGET_12
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_TARGET_12 = 0x1e00b8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_TARGET_12_IC_CLAMP_NEG_TARGET = 0xffff;
        constexpr   int IC_CLAMP_NEG_TARGET_12_IC_CLAMP_NEG_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_TARGET_12_IC_CLAMP_NEG_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_LO_12
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_LO_12 = 0x1e00e0;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_LO_12_IC_SERBUS_RX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_LO_12_IC_SERBUS_RX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_LO_12_IC_SERBUS_RX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_HI_12
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_HI_12 = 0x1e00e4;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_HI_12_IC_SERBUS_RX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_HI_12_IC_SERBUS_RX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_HI_12_IC_SERBUS_RX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_PLD_BUILD_12
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_BUILD_12 = 0x1e00ec;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_BUILD_12_IC_PLD_BUILD = 0xffff;
        constexpr   int IC_PLD_BUILD_12_IC_PLD_BUILD_OFFSET = 0;
        constexpr   int IC_PLD_BUILD_12_IC_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_OF_RANGE_12
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_OF_RANGE_12 = 0x1e00f0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_12_SV_OVERFLOW = 0x1;
        constexpr   int IC_SV_OUT_OF_RANGE_12_SV_OVERFLOW_OFFSET = 0;
        constexpr   int IC_SV_OUT_OF_RANGE_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_12_SV_UNDERFLOW = 0x2;
        constexpr   int IC_SV_OUT_OF_RANGE_12_SV_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_SV_OUT_OF_RANGE_12_SV_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_12
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_12 = 0x1e00f4;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_12_IC_SV_OUT = 0xffff;
        constexpr   int IC_SV_OUT_12_IC_SV_OUT_OFFSET = 0;
        constexpr   int IC_SV_OUT_12_IC_SV_OUT_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_OF_RANGE_12
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_OF_RANGE_12 = 0x1e00f8;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_12_CLP_OVERFLOW = 0x1;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLP_OVERFLOW_OFFSET = 0;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_12_CLP_UNDERFLOW = 0x2;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLP_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_12_CLN_OVERFLOW = 0x4;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLN_OVERFLOW_OFFSET = 2;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_12_CLN_UNDERFLOW = 0x8;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLN_UNDERFLOW_OFFSET = 3;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_12
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_12 = 0x1e00fc;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_12_IC_CL_OUT = 0xffff;
        constexpr   int IC_CL_OUT_12_IC_CL_OUT_OFFSET = 0;
        constexpr   int IC_CL_OUT_12_IC_CL_OUT_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_TRIGGER_12
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_TRIGGER_12 = 0x1e0200;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT = 0x1;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT = 0x2;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT = 0x4;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL = 0x8;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH = 0x10;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG = 0x20;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG = 0x40;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG_OFFSET = 6;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU = 0x100;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_STOP_12
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_STOP_12 = 0x1e0204;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_RES = 0x40;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_RES_OFFSET = 6;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_RES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_OGT_SELFTEST_12
        constexpr  XDB::REG_ADDR_TYPE IC_OGT_SELFTEST_12 = 0x1e0208;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_12_OGT_SELFTEST_ENA = 0x1;
        constexpr   int IC_OGT_SELFTEST_12_OGT_SELFTEST_ENA_OFFSET = 0;
        constexpr   int IC_OGT_SELFTEST_12_OGT_SELFTEST_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_12_OGT_HIGH_FORCE = 0x2;
        constexpr   int IC_OGT_SELFTEST_12_OGT_HIGH_FORCE_OFFSET = 1;
        constexpr   int IC_OGT_SELFTEST_12_OGT_HIGH_FORCE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_12_OGT_HIGH_SENSE = 0x4;
        constexpr   int IC_OGT_SELFTEST_12_OGT_HIGH_SENSE_OFFSET = 2;
        constexpr   int IC_OGT_SELFTEST_12_OGT_HIGH_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_12_GUARD = 0x8;
        constexpr   int IC_OGT_SELFTEST_12_GUARD_OFFSET = 3;
        constexpr   int IC_OGT_SELFTEST_12_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_12_OGT_LOW_SENSE = 0x10;
        constexpr   int IC_OGT_SELFTEST_12_OGT_LOW_SENSE_OFFSET = 4;
        constexpr   int IC_OGT_SELFTEST_12_OGT_LOW_SENSE_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_STATUS_12
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_STATUS_12 = 0x1e020c;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_STATUS_12_IC_TIMER_STATUS = 0x7f;
        constexpr   int IC_TIMER_STATUS_12_IC_TIMER_STATUS_OFFSET = 0;
        constexpr   int IC_TIMER_STATUS_12_IC_TIMER_STATUS_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_RESET_12
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_RESET_12 = 0x1e0210;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_NONAME = 0x40;
        constexpr   int IC_TIMER_RESET_12_NONAME_OFFSET = 6;
        constexpr   int IC_TIMER_RESET_12_NONAME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_LOW_12
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_LOW_12 = 0x1e0300;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_LOW_12_IC_MEAS_DATA_LOW = 0xffff;
        constexpr   int IC_MEAS_DATA_LOW_12_IC_MEAS_DATA_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_LOW_12_IC_MEAS_DATA_LOW_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_HIGH_12
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_HIGH_12 = 0x1e0304;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_HIGH_12_IC_MEAS_DATA_HIGH = 0xffff;
        constexpr   int IC_MEAS_DATA_HIGH_12_IC_MEAS_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_HIGH_12_IC_MEAS_DATA_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_ADC_IN_SELECT_12
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_IN_SELECT_12 = 0x1e0308;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_12_ADC_IN_SEL0 = 0x1;
        constexpr   int IC_ADC_IN_SELECT_12_ADC_IN_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_IN_SELECT_12_ADC_IN_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_12_ADC_IN_SEL1 = 0x2;
        constexpr   int IC_ADC_IN_SELECT_12_ADC_IN_SEL1_OFFSET = 1;
        constexpr   int IC_ADC_IN_SELECT_12_ADC_IN_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_FILTER_SEL_12
        constexpr  XDB::REG_ADDR_TYPE IC_FILTER_SEL_12 = 0x1e030c;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_12_FILTER_SEL0 = 0x1;
        constexpr   int IC_FILTER_SEL_12_FILTER_SEL0_OFFSET = 0;
        constexpr   int IC_FILTER_SEL_12_FILTER_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_12_FILTER_SEL1 = 0x2;
        constexpr   int IC_FILTER_SEL_12_FILTER_SEL1_OFFSET = 1;
        constexpr   int IC_FILTER_SEL_12_FILTER_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_NUM_SAMPLES_12
        constexpr  XDB::REG_ADDR_TYPE IC_NUM_SAMPLES_12 = 0x1e0310;
        constexpr   XDB::REG_MASK_TYPE IC_NUM_SAMPLES_12_IC_NUM_SAMPLES = 0xffff;
        constexpr   int IC_NUM_SAMPLES_12_IC_NUM_SAMPLES_OFFSET = 0;
        constexpr   int IC_NUM_SAMPLES_12_IC_NUM_SAMPLES_RESET = 0x0;
        // Definitions for System_System::IC_DIGITIZER_MODE_12
        constexpr  XDB::REG_ADDR_TYPE IC_DIGITIZER_MODE_12 = 0x1e0314;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_12_BUSY = 0x1;
        constexpr   int IC_DIGITIZER_MODE_12_BUSY_OFFSET = 0;
        constexpr   int IC_DIGITIZER_MODE_12_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_12_UNDERFLOW = 0x2;
        constexpr   int IC_DIGITIZER_MODE_12_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DIGITIZER_MODE_12_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_12_OVERFLOW = 0x4;
        constexpr   int IC_DIGITIZER_MODE_12_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DIGITIZER_MODE_12_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_12_ADDR_RST_MODE = 0x8;
        constexpr   int IC_DIGITIZER_MODE_12_ADDR_RST_MODE_OFFSET = 3;
        constexpr   int IC_DIGITIZER_MODE_12_ADDR_RST_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_12_TRIGGER_LATCH = 0x10;
        constexpr   int IC_DIGITIZER_MODE_12_TRIGGER_LATCH_OFFSET = 4;
        constexpr   int IC_DIGITIZER_MODE_12_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_LOW_12
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_LOW_12 = 0x1e0318;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_LOW_12_IC_SAMPLE_FREQ_LOW = 0xffff;
        constexpr   int IC_SAMPLE_FREQ_LOW_12_IC_SAMPLE_FREQ_LOW_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_LOW_12_IC_SAMPLE_FREQ_LOW_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_HIGH_12
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_HIGH_12 = 0x1e031c;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_HIGH_12_IC_SAMPLE_FREQ_HIGH = 0x7f;
        constexpr   int IC_SAMPLE_FREQ_HIGH_12_IC_SAMPLE_FREQ_HIGH_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_HIGH_12_IC_SAMPLE_FREQ_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_COUNT_12
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_COUNT_12 = 0x1e0320;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_COUNT_12_IC_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_SAMPLE_COUNT_12_IC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_SAMPLE_COUNT_12_IC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for System_System::IC_RESET_RAM_ADDR_12
        constexpr  XDB::REG_ADDR_TYPE IC_RESET_RAM_ADDR_12 = 0x1e0324;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR = 0x1;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR_OFFSET = 0;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR = 0x2;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR_OFFSET = 1;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH = 0x4;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH_OFFSET = 2;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_RAM_ADDR_12
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_RAM_ADDR_12 = 0x1e0328;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR = 0x1fff;
        constexpr   int IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_VALID = 0x2000;
        constexpr   int IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_VALID_OFFSET = 13;
        constexpr   int IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_VALID_RESET = 0x0;
        // Definitions for System_System::IC_DIG_RAM_POS_12
        constexpr  XDB::REG_ADDR_TYPE IC_DIG_RAM_POS_12 = 0x1e032c;
        constexpr   XDB::REG_MASK_TYPE IC_DIG_RAM_POS_12_IC_DIG_RAM_POS = 0x3fff;
        constexpr   int IC_DIG_RAM_POS_12_IC_DIG_RAM_POS_OFFSET = 0;
        constexpr   int IC_DIG_RAM_POS_12_IC_DIG_RAM_POS_RESET = 0x0;
        // Definitions for System_System::IC_ADC_VALUE_12
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_VALUE_12 = 0x1e0330;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_VALUE_12_IC_ADC_VALUE = 0xffff;
        constexpr   int IC_ADC_VALUE_12_IC_ADC_VALUE_OFFSET = 0;
        constexpr   int IC_ADC_VALUE_12_IC_ADC_VALUE_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TESTREG2_12
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TESTREG2_12 = 0x1e0334;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TESTREG2_12_IC_ADC_TESTREG2 = 0xffff;
        constexpr   int IC_ADC_TESTREG2_12_IC_ADC_TESTREG2_OFFSET = 0;
        constexpr   int IC_ADC_TESTREG2_12_IC_ADC_TESTREG2_RESET = 0x0;
        // Definitions for System_System::IC_DA_TEST_REG_12
        constexpr  XDB::REG_ADDR_TYPE IC_DA_TEST_REG_12 = 0x1e0338;
        constexpr   XDB::REG_MASK_TYPE IC_DA_TEST_REG_12_IC_DA_TEST_REG = 0xff;
        constexpr   int IC_DA_TEST_REG_12_IC_DA_TEST_REG_OFFSET = 0;
        constexpr   int IC_DA_TEST_REG_12_IC_DA_TEST_REG_RESET = 0x0;
        // Definitions for System_System::IC_DIFF_AMP_RANGE_12
        constexpr  XDB::REG_ADDR_TYPE IC_DIFF_AMP_RANGE_12 = 0x1e0340;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_12_RANGE0 = 0x1;
        constexpr   int IC_DIFF_AMP_RANGE_12_RANGE0_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_12_RANGE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_12_RANGE1 = 0x2;
        constexpr   int IC_DIFF_AMP_RANGE_12_RANGE1_OFFSET = 1;
        constexpr   int IC_DIFF_AMP_RANGE_12_RANGE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_12_EXT_SEL = 0x1f;
        constexpr   int IC_DIFF_AMP_RANGE_12_EXT_SEL_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_12_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_12_EXT_INVERT = 0x20;
        constexpr   int IC_DIFF_AMP_RANGE_12_EXT_INVERT_OFFSET = 5;
        constexpr   int IC_DIFF_AMP_RANGE_12_EXT_INVERT_RESET = 0x0;
        // End Module System
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("VIS16_IC");
            // Module Cal
            myRegs.add(new XDB::RegisterInfo("IC_CAL_CURRENT_CMRR", IC_CAL_CURRENT_CMRR, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_DIFFAMP_CMRR", IC_CAL_DIFFAMP_CMRR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_GAIN_OFFSET", IC_CAL_GAIN_OFFSET, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_VOLTAGE_CMRR", IC_CAL_VOLTAGE_CMRR, 0, 0xff));
            // Module Comparator
            myRegs.add(new XDB::RegisterInfo("IC_COMP_I1_DAC", IC_COMP_I1_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_I2_DAC", IC_COMP_I2_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_V1_DAC", IC_COMP_V1_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_V2_DAC", IC_COMP_V2_DAC, 0, 0xffff));
            // Module Gate
            myRegs.add(new XDB::RegisterInfo("IC_CGT_EXT_SELECT", IC_CGT_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_POLARITY", IC_CGT_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_SELECT", IC_CGT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_TIMER", IC_CGT_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_TIMER_DELAY_HIGH", IC_CGT_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_TIMER_DELAY_LOW", IC_CGT_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_TIMER_PULSE_HIGH", IC_CGT_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_TIMER_PULSE_LOW", IC_CGT_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ERS_ARM_TIMER", IC_ERS_ARM_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_EXT_SELECT", IC_GCLK_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_POLARITY", IC_GCLK_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_SELECT", IC_GCLK_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_TIMER", IC_GCLK_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_TIMER_DELAY_HIGH", IC_GCLK_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_TIMER_DELAY_LOW", IC_GCLK_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_TIMER_PULSE_HIGH", IC_GCLK_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_TIMER_PULSE_LOW", IC_GCLK_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_EXT_SELECT", IC_GEN_EXT_SELECT, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_POLARITY", IC_GEN_POLARITY, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_SELECT", IC_GEN_SELECT, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_TIMER", IC_GEN_TIMER, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_TIMER_DELAY_HIGH", IC_GEN_TIMER_DELAY_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_TIMER_DELAY_LOW", IC_GEN_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_TIMER_PULSE_HIGH", IC_GEN_TIMER_PULSE_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_TIMER_PULSE_LOW", IC_GEN_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_POLARITY", IC_MEAS_POLARITY, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_SELECT", IC_MEAS_SELECT, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TIMER", IC_MEAS_TIMER, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TIMER_DELAY_HIGH", IC_MEAS_TIMER_DELAY_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TIMER_DELAY_LOW", IC_MEAS_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TIMER_PULSE_HIGH", IC_MEAS_TIMER_PULSE_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TIMER_PULSE_LOW", IC_MEAS_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_EXT_SELECT", IC_MGT_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_POLARITY", IC_MGT_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_SELECT", IC_MGT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_TIMER", IC_MGT_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_TIMER_DELAY_HIGH", IC_MGT_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_TIMER_DELAY_LOW", IC_MGT_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_TIMER_PULSE_HIGH", IC_MGT_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_TIMER_PULSE_LOW", IC_MGT_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_EXT_SELECT", IC_OGTH_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_POLARITY", IC_OGTH_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_SELECT", IC_OGTH_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_TIMER", IC_OGTH_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_TIMER_DELAY_HIGH", IC_OGTH_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_TIMER_DELAY_LOW", IC_OGTH_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_TIMER_PULSE_HIGH", IC_OGTH_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_TIMER_PULSE_LOW", IC_OGTH_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_EXT_SELECT", IC_OGTL_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_POLARITY", IC_OGTL_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_SELECT", IC_OGTL_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_TIMER", IC_OGTL_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_TIMER_DELAY_HIGH", IC_OGTL_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_TIMER_PULSE_HIGH", IC_OGTL_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_TIMER_PULSE_LOW", IC_OGTL_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_TIMER__DELAY_LOW", IC_OGTL_TIMER__DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_EXT_SELECT", IC_SGT_EXT_SELECT, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_POLARITY", IC_SGT_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_SELECT", IC_SGT_SELECT, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_TIMER", IC_SGT_TIMER, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_TIMER_DELAY_HIGH", IC_SGT_TIMER_DELAY_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_TIMER_DELAY_LOW", IC_SGT_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_TIMER_PULSE_HIGH", IC_SGT_TIMER_PULSE_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_TIMER_PULSE_LOW", IC_SGT_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_EXT_SELECT", IC_TMU_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_POLARITY", IC_TMU_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_SELECT", IC_TMU_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_TIMER", IC_TMU_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_TIMER_DELAY_HIGH", IC_TMU_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_TIMER_DELAY_LOW", IC_TMU_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_TIMER_PULSE_HIGH", IC_TMU_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_TIMER_PULSE_LOW", IC_TMU_TIMER_PULSE_LOW, 0, 0xffff));
            // Module Generator
            myRegs.add(new XDB::RegisterInfo("IC_GEN_AMPLITUDE", IC_GEN_AMPLITUDE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_FREQ_HIGH", IC_GEN_FREQ_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_FREQ_LOW", IC_GEN_FREQ_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_INCREMENT", IC_GEN_INCREMENT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_INITIAL_POS", IC_GEN_INITIAL_POS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_LOOPCNT_HIGH", IC_GEN_LOOPCNT_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_LOOPCNT_LOW", IC_GEN_LOOPCNT_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_MODE", IC_GEN_MODE, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_START_VALUE", IC_GEN_START_VALUE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_STOP_VALUE", IC_GEN_STOP_VALUE, 0, 0xffff));
            // Module Memory
            myRegs.add(new XDB::RegisterInfo("IC_RAM_ADDR", IC_RAM_ADDR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA", IC_RAM_DATA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_HIGH", IC_RAM_DATA_HIGH, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DISTRIBUTION", IC_RAM_DISTRIBUTION, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_GEN_ADDR_OFS", IC_RAM_GEN_ADDR_OFS, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_TMU_ADDR_OFS", IC_RAM_TMU_ADDR_OFS, 0, 0x1fff));
            // Module Mux
            myRegs.add(new XDB::RegisterInfo("IC_FS_LINK_RLYS", IC_FS_LINK_RLYS, 0, 0x1));
            // Module System
            myRegs.add(new XDB::RegisterInfo("IC_ADC_IN_SELECT", IC_ADC_IN_SELECT, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TESTREG2", IC_ADC_TESTREG2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_VALUE", IC_ADC_VALUE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_HI_GUARD", IC_CAL_HI_GUARD, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_DAC", IC_CLAMP_NEG_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_TARGET", IC_CLAMP_NEG_TARGET, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_DAC", IC_CLAMP_POS_DAC, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC), static_cast<unsigned int>(IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_TARGET", IC_CLAMP_POS_TARGET, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLEAR_ALARMS", IC_CLEAR_ALARMS, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLEAR_ALARMS_CLEAR), static_cast<unsigned int>(IC_CLEAR_ALARMS_CLEAR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT", IC_CL_OUT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_OF_RANGE", IC_CL_OUT_OF_RANGE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_READ", IC_COMP_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DA_TEST_REG", IC_DA_TEST_REG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DIFF_AMP_RANGE", IC_DIFF_AMP_RANGE, 0, 0x42));
            myRegs.add(new XDB::RegisterInfo("IC_DIGITIZER_MODE", IC_DIGITIZER_MODE, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_DIG_RAM_POS", IC_DIG_RAM_POS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_FILTER_SEL", IC_FILTER_SEL, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_ALARMS", IC_FORCE_ALARMS, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CLP), static_cast<unsigned int>(IC_FORCE_ALARMS_CLP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CLN), static_cast<unsigned int>(IC_FORCE_ALARMS_CLN),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_SNRD), static_cast<unsigned int>(IC_FORCE_ALARMS_SNRD),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_TOV_AMP), static_cast<unsigned int>(IC_FORCE_ALARMS_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_ADC_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_ADC_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_SV_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_SV_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CP_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CP_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CN_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CN_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_ALARMS_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_SECURITY_ALARM", IC_FORCE_SECURITY_ALARM, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FS_CLAMP_REG", IC_FS_CLAMP_REG, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_HI_LO_S_SHORT", IC_HI_LO_S_SHORT, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_HOLD_REGISTER", IC_HOLD_REGISTER, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_I_RANGE", IC_I_RANGE, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_LATCH", IC_KELVIN_LATCH, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_READ", IC_KELVIN_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_RLYS", IC_KELVIN_RLYS, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_HIGH", IC_MEAS_DATA_HIGH, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_LOW", IC_MEAS_DATA_LOW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_RAM_ADDR", IC_MEAS_RAM_ADDR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MODULATION_MODE", IC_MODULATION_MODE, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_V_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_V_MODE),
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_I_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_I_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_NUM_SAMPLES", IC_NUM_SAMPLES, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGT_SELFTEST", IC_OGT_SELFTEST, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_BUILD", IC_PLD_BUILD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER", IC_PLD_VER, 0, 0x10006));
            myRegs.add(new XDB::RegisterInfo("IC_POWER_SUPPLY", IC_POWER_SUPPLY, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_READ_ALARM", IC_READ_ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_READ_STORED_ALARM", IC_READ_STORED_ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_REG_SR", IC_REG_SR, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_REG_ST", IC_REG_ST, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST", IC_REG_TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RESET_RAM_ADDR", IC_RESET_RAM_ADDR, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH), static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_COUNT", IC_SAMPLE_COUNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_HIGH", IC_SAMPLE_FREQ_HIGH, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_LOW", IC_SAMPLE_FREQ_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_HI", IC_SERBUS_RX_CNT_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_LO", IC_SERBUS_RX_CNT_LO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_HI", IC_SERBUS_TX_CNT_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_LO", IC_SERBUS_TX_CNT_LO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_STOP", IC_SOFT_STOP, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_SGT), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_CGT), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_MGT), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_RES), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_RES),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_TMU), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_TRIGGER", IC_SOFT_TRIGGER, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_DAC", IC_SOURCE_VALUE_DAC, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC), static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_TARGET", IC_SOURCE_VALUE_TARGET, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORE_ALARM_ENABLE", IC_STORE_ALARM_ENABLE, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENABLE", IC_SUM_ALARM_ENABLE, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CLP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CLN), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SNRD), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_TOV_AMP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORE_ENABLE", IC_SUM_STORE_ENABLE, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CLP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CLN), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SNRD), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_TOV_AMP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT", IC_SV_OUT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_OF_RANGE", IC_SV_OUT_OF_RANGE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_RESET", IC_TIMER_RESET, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_SGT), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_CGT), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_MGT), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_NONAME), static_cast<unsigned int>(IC_TIMER_RESET_NONAME),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_TMU), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_STATUS", IC_TIMER_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_V_RANGE", IC_V_RANGE, 0, 0xf));
            // Module Tmu
            myRegs.add(new XDB::RegisterInfo("IC_TMU_DATA_HIGH", IC_TMU_DATA_HIGH, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_DATA_LOW", IC_TMU_DATA_LOW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_MODE", IC_TMU_MODE, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_START_STOP_SEL", IC_TMU_START_STOP_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_STOP_CNT", IC_TMU_STOP_CNT, 0, 0xffff));
            // Module Trigger
            myRegs.add(new XDB::RegisterInfo("IC_TRIGGER_DIR_RD", IC_TRIGGER_DIR_RD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TRIGGER_MUX", IC_TRIGGER_MUX, 0, 0xf));
            // Module Memory_4
            myRegs.add(new XDB::RegisterInfo("IC_RAM_ADDR_4", IC_RAM_ADDR_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_4", IC_RAM_DATA_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_HIGH_4", IC_RAM_DATA_HIGH_4, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DISTRIBUTION_4", IC_RAM_DISTRIBUTION_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_GEN_ADDR_OFS_4", IC_RAM_GEN_ADDR_OFS_4, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_TMU_ADDR_OFS_4", IC_RAM_TMU_ADDR_OFS_4, 0, 0x1fff));
            // Module Memory_8
            myRegs.add(new XDB::RegisterInfo("IC_RAM_ADDR_8", IC_RAM_ADDR_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_8", IC_RAM_DATA_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_HIGH_8", IC_RAM_DATA_HIGH_8, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DISTRIBUTION_8", IC_RAM_DISTRIBUTION_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_GEN_ADDR_OFS_8", IC_RAM_GEN_ADDR_OFS_8, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_TMU_ADDR_OFS_8", IC_RAM_TMU_ADDR_OFS_8, 0, 0x1fff));
            // Module Memory_12
            myRegs.add(new XDB::RegisterInfo("IC_RAM_ADDR_12", IC_RAM_ADDR_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_12", IC_RAM_DATA_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_HIGH_12", IC_RAM_DATA_HIGH_12, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DISTRIBUTION_12", IC_RAM_DISTRIBUTION_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_GEN_ADDR_OFS_12", IC_RAM_GEN_ADDR_OFS_12, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_TMU_ADDR_OFS_12", IC_RAM_TMU_ADDR_OFS_12, 0, 0x1fff));
            // Module System_4
            myRegs.add(new XDB::RegisterInfo("IC_ADC_IN_SELECT_4", IC_ADC_IN_SELECT_4, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TESTREG2_4", IC_ADC_TESTREG2_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_VALUE_4", IC_ADC_VALUE_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_HI_GUARD_4", IC_CAL_HI_GUARD_4, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_DAC_4", IC_CLAMP_NEG_DAC_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_TARGET_4", IC_CLAMP_NEG_TARGET_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_DAC_4", IC_CLAMP_POS_DAC_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC), static_cast<unsigned int>(IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_TARGET_4", IC_CLAMP_POS_TARGET_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLEAR_ALARMS_4", IC_CLEAR_ALARMS_4, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLEAR_ALARMS_4_CLEAR), static_cast<unsigned int>(IC_CLEAR_ALARMS_4_CLEAR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_4", IC_CL_OUT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_OF_RANGE_4", IC_CL_OUT_OF_RANGE_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_READ_4", IC_COMP_READ_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DA_TEST_REG_4", IC_DA_TEST_REG_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DIFF_AMP_RANGE_4", IC_DIFF_AMP_RANGE_4, 0, 0x42));
            myRegs.add(new XDB::RegisterInfo("IC_DIGITIZER_MODE_4", IC_DIGITIZER_MODE_4, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_DIG_RAM_POS_4", IC_DIG_RAM_POS_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_FILTER_SEL_4", IC_FILTER_SEL_4, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_ALARMS_4", IC_FORCE_ALARMS_4, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CLP), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CLP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CLN), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CLN),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_SNRD), static_cast<unsigned int>(IC_FORCE_ALARMS_4_SNRD),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_TOV_AMP), static_cast<unsigned int>(IC_FORCE_ALARMS_4_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_ADC_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_ADC_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_SV_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_SV_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CP_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CP_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CN_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CN_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_ALARMS_4_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_SECURITY_ALARM_4", IC_FORCE_SECURITY_ALARM_4, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FS_CLAMP_REG_4", IC_FS_CLAMP_REG_4, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_HI_LO_S_SHORT_4", IC_HI_LO_S_SHORT_4, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_HOLD_REGISTER_4", IC_HOLD_REGISTER_4, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_I_RANGE_4", IC_I_RANGE_4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_LATCH_4", IC_KELVIN_LATCH_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_READ_4", IC_KELVIN_READ_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_RLYS_4", IC_KELVIN_RLYS_4, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_HIGH_4", IC_MEAS_DATA_HIGH_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_LOW_4", IC_MEAS_DATA_LOW_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_RAM_ADDR_4", IC_MEAS_RAM_ADDR_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MODULATION_MODE_4", IC_MODULATION_MODE_4, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_4_V_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_4_V_MODE),
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_4_I_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_4_I_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_NUM_SAMPLES_4", IC_NUM_SAMPLES_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGT_SELFTEST_4", IC_OGT_SELFTEST_4, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_BUILD_4", IC_PLD_BUILD_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_4", IC_PLD_VER_4, 0, 0x10006));
            myRegs.add(new XDB::RegisterInfo("IC_POWER_SUPPLY_4", IC_POWER_SUPPLY_4, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_READ_ALARM_4", IC_READ_ALARM_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_READ_STORED_ALARM_4", IC_READ_STORED_ALARM_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_REG_SR_4", IC_REG_SR_4, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_REG_ST_4", IC_REG_ST_4, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_4", IC_REG_TEST_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RESET_RAM_ADDR_4", IC_RESET_RAM_ADDR_4, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH), static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_COUNT_4", IC_SAMPLE_COUNT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_HIGH_4", IC_SAMPLE_FREQ_HIGH_4, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_LOW_4", IC_SAMPLE_FREQ_LOW_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_HI_4", IC_SERBUS_RX_CNT_HI_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_LO_4", IC_SERBUS_RX_CNT_LO_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_HI_4", IC_SERBUS_TX_CNT_HI_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_LO_4", IC_SERBUS_TX_CNT_LO_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_STOP_4", IC_SOFT_STOP_4, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_SGT), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_CGT), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_MGT), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_RES), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_RES),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_TMU), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_TRIGGER_4", IC_SOFT_TRIGGER_4, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_DAC_4", IC_SOURCE_VALUE_DAC_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC), static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_TARGET_4", IC_SOURCE_VALUE_TARGET_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORE_ALARM_ENABLE_4", IC_STORE_ALARM_ENABLE_4, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENABLE_4", IC_SUM_ALARM_ENABLE_4, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CLP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CLN), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SNRD), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_TOV_AMP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORE_ENABLE_4", IC_SUM_STORE_ENABLE_4, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CLP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CLN), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SNRD), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_TOV_AMP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_4", IC_SV_OUT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_OF_RANGE_4", IC_SV_OUT_OF_RANGE_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_RESET_4", IC_TIMER_RESET_4, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_SGT), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_CGT), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_MGT), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_NONAME), static_cast<unsigned int>(IC_TIMER_RESET_4_NONAME),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_TMU), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_STATUS_4", IC_TIMER_STATUS_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_V_RANGE_4", IC_V_RANGE_4, 0, 0xf));
            // Module System_8
            myRegs.add(new XDB::RegisterInfo("IC_ADC_IN_SELECT_8", IC_ADC_IN_SELECT_8, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TESTREG2_8", IC_ADC_TESTREG2_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_VALUE_8", IC_ADC_VALUE_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_HI_GUARD_8", IC_CAL_HI_GUARD_8, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_DAC_8", IC_CLAMP_NEG_DAC_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_TARGET_8", IC_CLAMP_NEG_TARGET_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_DAC_8", IC_CLAMP_POS_DAC_8, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC), static_cast<unsigned int>(IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_TARGET_8", IC_CLAMP_POS_TARGET_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLEAR_ALARMS_8", IC_CLEAR_ALARMS_8, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLEAR_ALARMS_8_CLEAR), static_cast<unsigned int>(IC_CLEAR_ALARMS_8_CLEAR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_8", IC_CL_OUT_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_OF_RANGE_8", IC_CL_OUT_OF_RANGE_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_READ_8", IC_COMP_READ_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DA_TEST_REG_8", IC_DA_TEST_REG_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DIFF_AMP_RANGE_8", IC_DIFF_AMP_RANGE_8, 0, 0x42));
            myRegs.add(new XDB::RegisterInfo("IC_DIGITIZER_MODE_8", IC_DIGITIZER_MODE_8, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_DIG_RAM_POS_8", IC_DIG_RAM_POS_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_FILTER_SEL_8", IC_FILTER_SEL_8, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_ALARMS_8", IC_FORCE_ALARMS_8, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CLP), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CLP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CLN), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CLN),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_SNRD), static_cast<unsigned int>(IC_FORCE_ALARMS_8_SNRD),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_TOV_AMP), static_cast<unsigned int>(IC_FORCE_ALARMS_8_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_ADC_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_ADC_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_SV_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_SV_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CP_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CP_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CN_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CN_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_ALARMS_8_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_SECURITY_ALARM_8", IC_FORCE_SECURITY_ALARM_8, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FS_CLAMP_REG_8", IC_FS_CLAMP_REG_8, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_HI_LO_S_SHORT_8", IC_HI_LO_S_SHORT_8, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_HOLD_REGISTER_8", IC_HOLD_REGISTER_8, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_I_RANGE_8", IC_I_RANGE_8, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_LATCH_8", IC_KELVIN_LATCH_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_READ_8", IC_KELVIN_READ_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_RLYS_8", IC_KELVIN_RLYS_8, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_HIGH_8", IC_MEAS_DATA_HIGH_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_LOW_8", IC_MEAS_DATA_LOW_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_RAM_ADDR_8", IC_MEAS_RAM_ADDR_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MODULATION_MODE_8", IC_MODULATION_MODE_8, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_8_V_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_8_V_MODE),
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_8_I_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_8_I_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_NUM_SAMPLES_8", IC_NUM_SAMPLES_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGT_SELFTEST_8", IC_OGT_SELFTEST_8, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_BUILD_8", IC_PLD_BUILD_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_8", IC_PLD_VER_8, 0, 0x10006));
            myRegs.add(new XDB::RegisterInfo("IC_POWER_SUPPLY_8", IC_POWER_SUPPLY_8, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_READ_ALARM_8", IC_READ_ALARM_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_READ_STORED_ALARM_8", IC_READ_STORED_ALARM_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_REG_SR_8", IC_REG_SR_8, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_REG_ST_8", IC_REG_ST_8, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_8", IC_REG_TEST_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RESET_RAM_ADDR_8", IC_RESET_RAM_ADDR_8, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH), static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_COUNT_8", IC_SAMPLE_COUNT_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_HIGH_8", IC_SAMPLE_FREQ_HIGH_8, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_LOW_8", IC_SAMPLE_FREQ_LOW_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_HI_8", IC_SERBUS_RX_CNT_HI_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_LO_8", IC_SERBUS_RX_CNT_LO_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_HI_8", IC_SERBUS_TX_CNT_HI_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_LO_8", IC_SERBUS_TX_CNT_LO_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_STOP_8", IC_SOFT_STOP_8, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_SGT), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_CGT), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_MGT), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_RES), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_RES),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_TMU), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_TRIGGER_8", IC_SOFT_TRIGGER_8, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_DAC_8", IC_SOURCE_VALUE_DAC_8, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC), static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_TARGET_8", IC_SOURCE_VALUE_TARGET_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORE_ALARM_ENABLE_8", IC_STORE_ALARM_ENABLE_8, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENABLE_8", IC_SUM_ALARM_ENABLE_8, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CLP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CLN), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SNRD), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_TOV_AMP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORE_ENABLE_8", IC_SUM_STORE_ENABLE_8, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CLP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CLN), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SNRD), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_TOV_AMP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_8", IC_SV_OUT_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_OF_RANGE_8", IC_SV_OUT_OF_RANGE_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_RESET_8", IC_TIMER_RESET_8, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_SGT), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_CGT), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_MGT), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_NONAME), static_cast<unsigned int>(IC_TIMER_RESET_8_NONAME),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_TMU), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_STATUS_8", IC_TIMER_STATUS_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_V_RANGE_8", IC_V_RANGE_8, 0, 0xf));
            // Module System_12
            myRegs.add(new XDB::RegisterInfo("IC_ADC_IN_SELECT_12", IC_ADC_IN_SELECT_12, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TESTREG2_12", IC_ADC_TESTREG2_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_VALUE_12", IC_ADC_VALUE_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_HI_GUARD_12", IC_CAL_HI_GUARD_12, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_DAC_12", IC_CLAMP_NEG_DAC_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_TARGET_12", IC_CLAMP_NEG_TARGET_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_DAC_12", IC_CLAMP_POS_DAC_12, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC), static_cast<unsigned int>(IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_TARGET_12", IC_CLAMP_POS_TARGET_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLEAR_ALARMS_12", IC_CLEAR_ALARMS_12, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLEAR_ALARMS_12_CLEAR), static_cast<unsigned int>(IC_CLEAR_ALARMS_12_CLEAR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_12", IC_CL_OUT_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_OF_RANGE_12", IC_CL_OUT_OF_RANGE_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_READ_12", IC_COMP_READ_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DA_TEST_REG_12", IC_DA_TEST_REG_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DIFF_AMP_RANGE_12", IC_DIFF_AMP_RANGE_12, 0, 0x42));
            myRegs.add(new XDB::RegisterInfo("IC_DIGITIZER_MODE_12", IC_DIGITIZER_MODE_12, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_DIG_RAM_POS_12", IC_DIG_RAM_POS_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_FILTER_SEL_12", IC_FILTER_SEL_12, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_ALARMS_12", IC_FORCE_ALARMS_12, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CLP), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CLP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CLN), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CLN),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_SNRD), static_cast<unsigned int>(IC_FORCE_ALARMS_12_SNRD),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_TOV_AMP), static_cast<unsigned int>(IC_FORCE_ALARMS_12_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_ADC_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_ADC_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_SV_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_SV_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CP_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CP_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CN_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CN_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_ALARMS_12_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_SECURITY_ALARM_12", IC_FORCE_SECURITY_ALARM_12, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FS_CLAMP_REG_12", IC_FS_CLAMP_REG_12, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_HI_LO_S_SHORT_12", IC_HI_LO_S_SHORT_12, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_HOLD_REGISTER_12", IC_HOLD_REGISTER_12, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_I_RANGE_12", IC_I_RANGE_12, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_LATCH_12", IC_KELVIN_LATCH_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_READ_12", IC_KELVIN_READ_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_RLYS_12", IC_KELVIN_RLYS_12, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_HIGH_12", IC_MEAS_DATA_HIGH_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_LOW_12", IC_MEAS_DATA_LOW_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_RAM_ADDR_12", IC_MEAS_RAM_ADDR_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MODULATION_MODE_12", IC_MODULATION_MODE_12, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_12_V_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_12_V_MODE),
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_12_I_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_12_I_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_NUM_SAMPLES_12", IC_NUM_SAMPLES_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGT_SELFTEST_12", IC_OGT_SELFTEST_12, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_BUILD_12", IC_PLD_BUILD_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_12", IC_PLD_VER_12, 0, 0x10006));
            myRegs.add(new XDB::RegisterInfo("IC_POWER_SUPPLY_12", IC_POWER_SUPPLY_12, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_READ_ALARM_12", IC_READ_ALARM_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_READ_STORED_ALARM_12", IC_READ_STORED_ALARM_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_REG_SR_12", IC_REG_SR_12, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_REG_ST_12", IC_REG_ST_12, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_12", IC_REG_TEST_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RESET_RAM_ADDR_12", IC_RESET_RAM_ADDR_12, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH), static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_COUNT_12", IC_SAMPLE_COUNT_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_HIGH_12", IC_SAMPLE_FREQ_HIGH_12, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_LOW_12", IC_SAMPLE_FREQ_LOW_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_HI_12", IC_SERBUS_RX_CNT_HI_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_LO_12", IC_SERBUS_RX_CNT_LO_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_HI_12", IC_SERBUS_TX_CNT_HI_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_LO_12", IC_SERBUS_TX_CNT_LO_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_STOP_12", IC_SOFT_STOP_12, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_SGT), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_CGT), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_MGT), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_RES), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_RES),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_TMU), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_TRIGGER_12", IC_SOFT_TRIGGER_12, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_DAC_12", IC_SOURCE_VALUE_DAC_12, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC), static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_TARGET_12", IC_SOURCE_VALUE_TARGET_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORE_ALARM_ENABLE_12", IC_STORE_ALARM_ENABLE_12, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENABLE_12", IC_SUM_ALARM_ENABLE_12, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CLP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CLN), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SNRD), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_TOV_AMP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORE_ENABLE_12", IC_SUM_STORE_ENABLE_12, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CLP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CLN), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SNRD), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_TOV_AMP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_12", IC_SV_OUT_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_OF_RANGE_12", IC_SV_OUT_OF_RANGE_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_RESET_12", IC_TIMER_RESET_12, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_SGT), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_CGT), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_MGT), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_NONAME), static_cast<unsigned int>(IC_TIMER_RESET_12_NONAME),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_TMU), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_STATUS_12", IC_TIMER_STATUS_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_V_RANGE_12", IC_V_RANGE_12, 0, 0xf));
        }
#endif // INSTALL_REGTABLE
      } // End VIS16_IC
      namespace VIS16_LS { 
     // Begin Module Cal
        // Definitions for Cal_Cal::LS_CAL_RLYS1
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_RLYS1 = 0x178040;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH9 = 0x1;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH9_OFFSET = 0;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH9 = 0x2;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH9_OFFSET = 1;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH9 = 0x4;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH9_OFFSET = 2;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH10 = 0x8;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH10_OFFSET = 3;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH10 = 0x10;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH10_OFFSET = 4;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH10 = 0x20;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH10_OFFSET = 5;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH11 = 0x40;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH11_OFFSET = 6;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH11 = 0x80;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH11_OFFSET = 7;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH6 = 0x100;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH6_OFFSET = 8;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH6 = 0x200;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH6_OFFSET = 9;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH7 = 0x400;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH7_OFFSET = 10;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH7 = 0x800;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH7_OFFSET = 11;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH7 = 0x1000;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH7_OFFSET = 12;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH8 = 0x2000;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH8_OFFSET = 13;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH8 = 0x4000;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH8_OFFSET = 14;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH8 = 0x8000;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH8_OFFSET = 15;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH8_RESET = 0x0;
        // Definitions for Cal_Cal::LS_CAL_RLYS2
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_RLYS2 = 0x178044;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH3 = 0x1;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH3_OFFSET = 0;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH4 = 0x2;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH4_OFFSET = 1;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH4 = 0x4;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH4_OFFSET = 2;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH4 = 0x8;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH4_OFFSET = 3;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH5 = 0x10;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH5_OFFSET = 4;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH5 = 0x20;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH5_OFFSET = 5;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH5 = 0x40;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH5_OFFSET = 6;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH6 = 0x80;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH6_OFFSET = 7;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH1 = 0x100;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH1_OFFSET = 8;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH1 = 0x200;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH1_OFFSET = 9;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH1 = 0x400;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH1_OFFSET = 10;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH2 = 0x800;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH2_OFFSET = 11;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH2 = 0x1000;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH2_OFFSET = 12;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH2 = 0x2000;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH2_OFFSET = 13;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH3 = 0x4000;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH3_OFFSET = 14;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH3 = 0x8000;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH3_OFFSET = 15;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH3_RESET = 0x0;
        // Definitions for Cal_Cal::LS_CAL_RLYS3
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_RLYS3 = 0x178048;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH12 = 0x1;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH12_OFFSET = 0;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH12 = 0x2;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH12_OFFSET = 1;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH12 = 0x4;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH12_OFFSET = 2;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH13 = 0x8;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH13_OFFSET = 3;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH13 = 0x10;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH13_OFFSET = 4;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH13 = 0x20;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH13_OFFSET = 5;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH14 = 0x40;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH14_OFFSET = 6;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH11 = 0x80;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH11_OFFSET = 7;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH14 = 0x100;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH14_OFFSET = 8;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH15 = 0x200;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH15_OFFSET = 9;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH15 = 0x400;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH15_OFFSET = 10;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH15 = 0x800;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH15_OFFSET = 11;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH16 = 0x1000;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH16_OFFSET = 12;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH16 = 0x2000;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH16_OFFSET = 13;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH16 = 0x4000;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH16_OFFSET = 14;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH14 = 0x8000;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH14_OFFSET = 15;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH14_RESET = 0x0;
        // Definitions for Cal_Cal::LS_CAL_LOADS
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_LOADS = 0x17804c;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_10R = 0x1;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_OFFSET = 0;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_100R = 0x2;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_100R_OFFSET = 1;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_100R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_10K = 0x4;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10K_OFFSET = 2;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10K_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_1M = 0x8;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_OFFSET = 3;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_10M = 0x10;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10M_OFFSET = 4;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_10R_10K_S = 0x20;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_10K_S_OFFSET = 5;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_10K_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_1M_10M_S = 0x40;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_10M_S_OFFSET = 6;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_10M_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_10R_10K_F = 0x80;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_10K_F_OFFSET = 7;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_10K_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_1M_10M_HI_S = 0x100;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_10M_HI_S_OFFSET = 8;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_10M_HI_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_1K = 0x200;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1K_OFFSET = 9;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1K_RESET = 0x0;
        // Definitions for Cal_Cal::LS_CAL_GND_RLYS
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_GND_RLYS = 0x178050;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_GND_RLYS_CAL_LO_F_AGND = 0x1;
        constexpr   int LS_CAL_GND_RLYS_CAL_LO_F_AGND_OFFSET = 0;
        constexpr   int LS_CAL_GND_RLYS_CAL_LO_F_AGND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_GND_RLYS_CAL_LO_GUARD_AGND = 0x2;
        constexpr   int LS_CAL_GND_RLYS_CAL_LO_GUARD_AGND_OFFSET = 1;
        constexpr   int LS_CAL_GND_RLYS_CAL_LO_GUARD_AGND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_GND_RLYS_SPARE = 0x4;
        constexpr   int LS_CAL_GND_RLYS_SPARE_OFFSET = 2;
        constexpr   int LS_CAL_GND_RLYS_SPARE_RESET = 0x0;
        // Definitions for Cal_Cal::LS_CAL_ST_MUX
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_ST_MUX = 0x178060;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_ST_MUX_CAL_GND_SP_LO_S = 0x1;
        constexpr   int LS_CAL_ST_MUX_CAL_GND_SP_LO_S_OFFSET = 0;
        constexpr   int LS_CAL_ST_MUX_CAL_GND_SP_LO_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_ST_MUX_CAL_STMUX_HI_S = 0x2;
        constexpr   int LS_CAL_ST_MUX_CAL_STMUX_HI_S_OFFSET = 1;
        constexpr   int LS_CAL_ST_MUX_CAL_STMUX_HI_S_RESET = 0x0;
      // End Module Cal
      // Begin Module JTAG
        // Definitions for JTAG_JTAG::LS_JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_CSR = 0x178200;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_CSR_LS_JTAG_CSR_WAIT = 0x1;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_WAIT_OFFSET = 0;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_WAIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_CSR_LS_JTAG_CSR_TX = 0x2;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_TX_OFFSET = 1;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_TX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_CSR_LS_JTAG_CSR_EOT = 0x4;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_EOT_OFFSET = 2;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_EOT_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_BIT_CNT
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_BIT_CNT = 0x178204;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_BIT_CNT_LS_JTAG_BIT_CNT = 0xffff;
        constexpr   int LS_JTAG_BIT_CNT_LS_JTAG_BIT_CNT_OFFSET = 0;
        constexpr   int LS_JTAG_BIT_CNT_LS_JTAG_BIT_CNT_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_TMS
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_TMS = 0x178208;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_TMS_LS_JTAG_TMS = 0xffff;
        constexpr   int LS_JTAG_TMS_LS_JTAG_TMS_OFFSET = 0;
        constexpr   int LS_JTAG_TMS_LS_JTAG_TMS_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_TDI
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_TDI = 0x17820c;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_TDI_LS_JTAG_TDI = 0xffff;
        constexpr   int LS_JTAG_TDI_LS_JTAG_TDI_OFFSET = 0;
        constexpr   int LS_JTAG_TDI_LS_JTAG_TDI_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_TDO
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_TDO = 0x178210;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_TDO_LS_JTAG_TDO = 0xffff;
        constexpr   int LS_JTAG_TDO_LS_JTAG_TDO_OFFSET = 0;
        constexpr   int LS_JTAG_TDO_LS_JTAG_TDO_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_TCK
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_TCK = 0x178214;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_TCK_LS_JTAG_TCK = 0xffff;
        constexpr   int LS_JTAG_TCK_LS_JTAG_TCK_OFFSET = 0;
        constexpr   int LS_JTAG_TCK_LS_JTAG_TCK_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_DIR
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_DIR = 0x178218;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_DIR_LS_JTAG_DIR = 0x1;
        constexpr   int LS_JTAG_DIR_LS_JTAG_DIR_OFFSET = 0;
        constexpr   int LS_JTAG_DIR_LS_JTAG_DIR_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_BITCNT
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_BITCNT = 0x17821c;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_BITCNT_LS_JTAG_BITCNT = 0x3fff;
        constexpr   int LS_JTAG_BITCNT_LS_JTAG_BITCNT_OFFSET = 0;
        constexpr   int LS_JTAG_BITCNT_LS_JTAG_BITCNT_RESET = 0x0;
      // End Module JTAG
      // Begin Module Localbus
        // Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSIF_LO
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_TX_CNT_LSIF_LO = 0x1780a0;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_TX_CNT_LSIF_LO_LS_SERBUS_TX_CNT_LSIF_LO = 0xffff;
        constexpr   int LS_SERBUS_TX_CNT_LSIF_LO_LS_SERBUS_TX_CNT_LSIF_LO_OFFSET = 0;
        constexpr   int LS_SERBUS_TX_CNT_LSIF_LO_LS_SERBUS_TX_CNT_LSIF_LO_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSIF_HI
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_TX_CNT_LSIF_HI = 0x1780a4;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_TX_CNT_LSIF_HI_LS_SERBUS_TX_CNT_LSIF_HI = 0xffff;
        constexpr   int LS_SERBUS_TX_CNT_LSIF_HI_LS_SERBUS_TX_CNT_LSIF_HI_OFFSET = 0;
        constexpr   int LS_SERBUS_TX_CNT_LSIF_HI_LS_SERBUS_TX_CNT_LSIF_HI_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSIF_LO
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_RX_CNT_LSIF_LO = 0x1780a8;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_RX_CNT_LSIF_LO_LS_SERBUS_RX_CNT_LSIF_LO = 0xffff;
        constexpr   int LS_SERBUS_RX_CNT_LSIF_LO_LS_SERBUS_RX_CNT_LSIF_LO_OFFSET = 0;
        constexpr   int LS_SERBUS_RX_CNT_LSIF_LO_LS_SERBUS_RX_CNT_LSIF_LO_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSIF_HI
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_RX_CNT_LSIF_HI = 0x1780ac;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_RX_CNT_LSIF_HI_LS_SERBUS_RX_CNT_LSIF_HI = 0xffff;
        constexpr   int LS_SERBUS_RX_CNT_LSIF_HI_LS_SERBUS_RX_CNT_LSIF_HI_OFFSET = 0;
        constexpr   int LS_SERBUS_RX_CNT_LSIF_HI_LS_SERBUS_RX_CNT_LSIF_HI_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSCH_LO
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_TX_CNT_LSCH_LO = 0x1780e0;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_TX_CNT_LSCH_LO_LS_SERBUS_TX_CNT_LSCH_LO = 0xffff;
        constexpr   int LS_SERBUS_TX_CNT_LSCH_LO_LS_SERBUS_TX_CNT_LSCH_LO_OFFSET = 0;
        constexpr   int LS_SERBUS_TX_CNT_LSCH_LO_LS_SERBUS_TX_CNT_LSCH_LO_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSCH_HI
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_TX_CNT_LSCH_HI = 0x1780e4;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_TX_CNT_LSCH_HI_LS_SERBUS_TX_CNT_LSCH_HI = 0xffff;
        constexpr   int LS_SERBUS_TX_CNT_LSCH_HI_LS_SERBUS_TX_CNT_LSCH_HI_OFFSET = 0;
        constexpr   int LS_SERBUS_TX_CNT_LSCH_HI_LS_SERBUS_TX_CNT_LSCH_HI_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSCH_LO
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_RX_CNT_LSCH_LO = 0x1780f0;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_RX_CNT_LSCH_LO_LS_SERBUS_RX_CNT_LSCH_LO = 0xffff;
        constexpr   int LS_SERBUS_RX_CNT_LSCH_LO_LS_SERBUS_RX_CNT_LSCH_LO_OFFSET = 0;
        constexpr   int LS_SERBUS_RX_CNT_LSCH_LO_LS_SERBUS_RX_CNT_LSCH_LO_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSCH_HI
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_RX_CNT_LSCH_HI = 0x1780f4;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_RX_CNT_LSCH_HI_LS_SERBUS_RX_CNT_LSCH_HI = 0xffff;
        constexpr   int LS_SERBUS_RX_CNT_LSCH_HI_LS_SERBUS_RX_CNT_LSCH_HI_OFFSET = 0;
        constexpr   int LS_SERBUS_RX_CNT_LSCH_HI_LS_SERBUS_RX_CNT_LSCH_HI_RESET = 0x0;
      // End Module Localbus
      // Begin Module Mux
        // Definitions for Mux_Mux::LS_ST_MUX1
        constexpr  XDB::REG_ADDR_TYPE LS_ST_MUX1 = 0x178064;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P3V3 = 0x1;
        constexpr   int LS_ST_MUX1_P3V3_OFFSET = 0;
        constexpr   int LS_ST_MUX1_P3V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P2V5 = 0x2;
        constexpr   int LS_ST_MUX1_P2V5_OFFSET = 1;
        constexpr   int LS_ST_MUX1_P2V5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P1V8 = 0x4;
        constexpr   int LS_ST_MUX1_P1V8_OFFSET = 2;
        constexpr   int LS_ST_MUX1_P1V8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P1V2 = 0x8;
        constexpr   int LS_ST_MUX1_P1V2_OFFSET = 3;
        constexpr   int LS_ST_MUX1_P1V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_PCI_GND = 0x10;
        constexpr   int LS_ST_MUX1_PCI_GND_OFFSET = 4;
        constexpr   int LS_ST_MUX1_PCI_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_NOT_USED_1 = 0x20;
        constexpr   int LS_ST_MUX1_NOT_USED_1_OFFSET = 5;
        constexpr   int LS_ST_MUX1_NOT_USED_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_NOT_USED_2 = 0x40;
        constexpr   int LS_ST_MUX1_NOT_USED_2_OFFSET = 6;
        constexpr   int LS_ST_MUX1_NOT_USED_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_REF3V0 = 0x80;
        constexpr   int LS_ST_MUX1_REF3V0_OFFSET = 7;
        constexpr   int LS_ST_MUX1_REF3V0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P72V = 0x100;
        constexpr   int LS_ST_MUX1_P72V_OFFSET = 8;
        constexpr   int LS_ST_MUX1_P72V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P36V = 0x200;
        constexpr   int LS_ST_MUX1_P36V_OFFSET = 9;
        constexpr   int LS_ST_MUX1_P36V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P24V = 0x400;
        constexpr   int LS_ST_MUX1_P24V_OFFSET = 10;
        constexpr   int LS_ST_MUX1_P24V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_N72V = 0x800;
        constexpr   int LS_ST_MUX1_N72V_OFFSET = 11;
        constexpr   int LS_ST_MUX1_N72V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_N36V = 0x1000;
        constexpr   int LS_ST_MUX1_N36V_OFFSET = 12;
        constexpr   int LS_ST_MUX1_N36V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_N24V = 0x2000;
        constexpr   int LS_ST_MUX1_N24V_OFFSET = 13;
        constexpr   int LS_ST_MUX1_N24V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P15V0 = 0x4000;
        constexpr   int LS_ST_MUX1_P15V0_OFFSET = 14;
        constexpr   int LS_ST_MUX1_P15V0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_N15V0 = 0x8000;
        constexpr   int LS_ST_MUX1_N15V0_OFFSET = 15;
        constexpr   int LS_ST_MUX1_N15V0_RESET = 0x0;
        // Definitions for Mux_Mux::LS_ST_MUX2
        constexpr  XDB::REG_ADDR_TYPE LS_ST_MUX2 = 0x178068;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_P6V0 = 0x1;
        constexpr   int LS_ST_MUX2_P6V0_OFFSET = 0;
        constexpr   int LS_ST_MUX2_P6V0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_REF2V5 = 0x2;
        constexpr   int LS_ST_MUX2_REF2V5_OFFSET = 1;
        constexpr   int LS_ST_MUX2_REF2V5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_SPCAL = 0x4;
        constexpr   int LS_ST_MUX2_SPCAL_OFFSET = 2;
        constexpr   int LS_ST_MUX2_SPCAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_DAC_CH0 = 0x8;
        constexpr   int LS_ST_MUX2_DAC_CH0_OFFSET = 3;
        constexpr   int LS_ST_MUX2_DAC_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_N6V0_CH0_3 = 0x10;
        constexpr   int LS_ST_MUX2_N6V0_CH0_3_OFFSET = 4;
        constexpr   int LS_ST_MUX2_N6V0_CH0_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_N6V0_CH4_7 = 0x20;
        constexpr   int LS_ST_MUX2_N6V0_CH4_7_OFFSET = 5;
        constexpr   int LS_ST_MUX2_N6V0_CH4_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_N6V0_CH8_11 = 0x40;
        constexpr   int LS_ST_MUX2_N6V0_CH8_11_OFFSET = 6;
        constexpr   int LS_ST_MUX2_N6V0_CH8_11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_N6V0_CH12_15 = 0x80;
        constexpr   int LS_ST_MUX2_N6V0_CH12_15_OFFSET = 7;
        constexpr   int LS_ST_MUX2_N6V0_CH12_15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_100US = 0x100;
        constexpr   int LS_ST_MUX2_100US_OFFSET = 8;
        constexpr   int LS_ST_MUX2_100US_RESET = 0x0;
      // End Module Mux
      // Begin Module Status
        // Definitions for Status_Status::LS_TEMP1_SENSOR
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP1_SENSOR = 0x178100;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP1_SENSOR_LS_TEMP1_SENSOR = 0xff80;
        constexpr   int LS_TEMP1_SENSOR_LS_TEMP1_SENSOR_OFFSET = 7;
        constexpr   int LS_TEMP1_SENSOR_LS_TEMP1_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP1_CFG
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP1_CFG = 0x178104;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP1_CFG_LS_TEMP1_CFG = 0xff;
        constexpr   int LS_TEMP1_CFG_LS_TEMP1_CFG_OFFSET = 0;
        constexpr   int LS_TEMP1_CFG_LS_TEMP1_CFG_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP1_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP1_LOW_LIMIT = 0x178108;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP1_LOW_LIMIT_LS_TEMP1_LOW_LIMIT = 0xff80;
        constexpr   int LS_TEMP1_LOW_LIMIT_LS_TEMP1_LOW_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP1_LOW_LIMIT_LS_TEMP1_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP1_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP1_HIGH_LIMIT = 0x17810c;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP1_HIGH_LIMIT_LS_TEMP1_HIGH_LIMIT = 0xff80;
        constexpr   int LS_TEMP1_HIGH_LIMIT_LS_TEMP1_HIGH_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP1_HIGH_LIMIT_LS_TEMP1_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP2_SENSOR
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP2_SENSOR = 0x178110;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP2_SENSOR_LS_TEMP2_SENSOR = 0xff80;
        constexpr   int LS_TEMP2_SENSOR_LS_TEMP2_SENSOR_OFFSET = 7;
        constexpr   int LS_TEMP2_SENSOR_LS_TEMP2_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP2_CFG
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP2_CFG = 0x178114;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP2_CFG_LS_TEMP2_CFG = 0xff;
        constexpr   int LS_TEMP2_CFG_LS_TEMP2_CFG_OFFSET = 0;
        constexpr   int LS_TEMP2_CFG_LS_TEMP2_CFG_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP2_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP2_LOW_LIMIT = 0x178118;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP2_LOW_LIMIT_LS_TEMP2_LOW_LIMIT = 0xff80;
        constexpr   int LS_TEMP2_LOW_LIMIT_LS_TEMP2_LOW_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP2_LOW_LIMIT_LS_TEMP2_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP2_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP2_HIGH_LIMIT = 0x17811c;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP2_HIGH_LIMIT_LS_TEMP2_HIGH_LIMIT = 0xff80;
        constexpr   int LS_TEMP2_HIGH_LIMIT_LS_TEMP2_HIGH_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP2_HIGH_LIMIT_LS_TEMP2_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP3_SENSOR
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP3_SENSOR = 0x178120;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP3_SENSOR_LS_TEMP3_SENSOR = 0xff80;
        constexpr   int LS_TEMP3_SENSOR_LS_TEMP3_SENSOR_OFFSET = 7;
        constexpr   int LS_TEMP3_SENSOR_LS_TEMP3_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP3_CFG
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP3_CFG = 0x178124;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP3_CFG_LS_TEMP3_CFG = 0xff;
        constexpr   int LS_TEMP3_CFG_LS_TEMP3_CFG_OFFSET = 0;
        constexpr   int LS_TEMP3_CFG_LS_TEMP3_CFG_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP3_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP3_LOW_LIMIT = 0x178128;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP3_LOW_LIMIT_LS_TEMP3_LOW_LIMIT = 0xff80;
        constexpr   int LS_TEMP3_LOW_LIMIT_LS_TEMP3_LOW_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP3_LOW_LIMIT_LS_TEMP3_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP3_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP3_HIGH_LIMIT = 0x17812c;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP3_HIGH_LIMIT_LS_TEMP3_HIGH_LIMIT = 0xff80;
        constexpr   int LS_TEMP3_HIGH_LIMIT_LS_TEMP3_HIGH_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP3_HIGH_LIMIT_LS_TEMP3_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP4_SENSOR
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP4_SENSOR = 0x178130;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP4_SENSOR_LS_TEMP4_SENSOR = 0xff80;
        constexpr   int LS_TEMP4_SENSOR_LS_TEMP4_SENSOR_OFFSET = 7;
        constexpr   int LS_TEMP4_SENSOR_LS_TEMP4_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP4_CFG
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP4_CFG = 0x178134;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP4_CFG_LS_TEMP4_CFG = 0xff;
        constexpr   int LS_TEMP4_CFG_LS_TEMP4_CFG_OFFSET = 0;
        constexpr   int LS_TEMP4_CFG_LS_TEMP4_CFG_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP4_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP4_LOW_LIMIT = 0x178138;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP4_LOW_LIMIT_LS_TEMP4_LOW_LIMIT = 0xff80;
        constexpr   int LS_TEMP4_LOW_LIMIT_LS_TEMP4_LOW_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP4_LOW_LIMIT_LS_TEMP4_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP4_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP4_HIGH_LIMIT = 0x17813c;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP4_HIGH_LIMIT_LS_TEMP4_HIGH_LIMIT = 0xff80;
        constexpr   int LS_TEMP4_HIGH_LIMIT_LS_TEMP4_HIGH_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP4_HIGH_LIMIT_LS_TEMP4_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_OFS_REG
        constexpr  XDB::REG_ADDR_TYPE LS_OFS_REG = 0x180510;
        constexpr   XDB::REG_MASK_TYPE LS_OFS_REG_LS_OFS_REG = 0xffff;
        constexpr   int LS_OFS_REG_LS_OFS_REG_OFFSET = 0;
        constexpr   int LS_OFS_REG_LS_OFS_REG_RESET = 0x0;
        // Definitions for Status_Status::LS_COMP_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE LS_COMP_TEST_REG = 0x180514;
        constexpr   XDB::REG_MASK_TYPE LS_COMP_TEST_REG_LS_COMP_TEST_REG = 0xffff;
        constexpr   int LS_COMP_TEST_REG_LS_COMP_TEST_REG_OFFSET = 0;
        constexpr   int LS_COMP_TEST_REG_LS_COMP_TEST_REG_RESET = 0x0;
        // Definitions for Status_Status::LS_RAM_OFFSET
        constexpr  XDB::REG_ADDR_TYPE LS_RAM_OFFSET = 0x180900;
        constexpr   XDB::REG_MASK_TYPE LS_RAM_OFFSET_LS_RAM_OFFSET = 0xffff;
        constexpr   int LS_RAM_OFFSET_LS_RAM_OFFSET_OFFSET = 0;
        constexpr   int LS_RAM_OFFSET_LS_RAM_OFFSET_RESET = 0x0;
      // End Module Status
      // Begin Module System
        // Definitions for System_System::LS_PLD_VER
        constexpr  XDB::REG_ADDR_TYPE LS_PLD_VER = 0x178034;
        constexpr   XDB::REG_MASK_TYPE LS_PLD_VER_LS_PLD_VER = 0xffff;
        constexpr   int LS_PLD_VER_LS_PLD_VER_OFFSET = 0;
        constexpr   int LS_PLD_VER_LS_PLD_VER_RESET = 0x0;
        // Definitions for System_System::LS_REG_TEST
        constexpr  XDB::REG_ADDR_TYPE LS_REG_TEST = 0x178038;
        constexpr   XDB::REG_MASK_TYPE LS_REG_TEST_LS_REG_TEST = 0xffff;
        constexpr   int LS_REG_TEST_LS_REG_TEST_OFFSET = 0;
        constexpr   int LS_REG_TEST_LS_REG_TEST_RESET = 0x0;
        // Definitions for System_System::LS_SUPPLY_STATUS
        constexpr  XDB::REG_ADDR_TYPE LS_SUPPLY_STATUS = 0x178070;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_P6V0_FAIL = 0x1;
        constexpr   int LS_SUPPLY_STATUS_P6V0_FAIL_OFFSET = 0;
        constexpr   int LS_SUPPLY_STATUS_P6V0_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_P12V_FAIL = 0x2;
        constexpr   int LS_SUPPLY_STATUS_P12V_FAIL_OFFSET = 1;
        constexpr   int LS_SUPPLY_STATUS_P12V_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_P36V_FAIL = 0x4;
        constexpr   int LS_SUPPLY_STATUS_P36V_FAIL_OFFSET = 2;
        constexpr   int LS_SUPPLY_STATUS_P36V_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_P72V_FAIL = 0x8;
        constexpr   int LS_SUPPLY_STATUS_P72V_FAIL_OFFSET = 3;
        constexpr   int LS_SUPPLY_STATUS_P72V_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_N6V0_CH1_FAIL = 0x10;
        constexpr   int LS_SUPPLY_STATUS_N6V0_CH1_FAIL_OFFSET = 4;
        constexpr   int LS_SUPPLY_STATUS_N6V0_CH1_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_N36V_FAIL = 0x20;
        constexpr   int LS_SUPPLY_STATUS_N36V_FAIL_OFFSET = 5;
        constexpr   int LS_SUPPLY_STATUS_N36V_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_N72V_FAIL = 0x40;
        constexpr   int LS_SUPPLY_STATUS_N72V_FAIL_OFFSET = 6;
        constexpr   int LS_SUPPLY_STATUS_N72V_FAIL_RESET = 0x0;
        // Definitions for System_System::LS_PLD_BUILD
        constexpr  XDB::REG_ADDR_TYPE LS_PLD_BUILD = 0x1780ec;
        constexpr   XDB::REG_MASK_TYPE LS_PLD_BUILD_LS_PLD_BUILD = 0xffff;
        constexpr   int LS_PLD_BUILD_LS_PLD_BUILD_OFFSET = 0;
        constexpr   int LS_PLD_BUILD_LS_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::LS_PIN_TEST_CR
        constexpr  XDB::REG_ADDR_TYPE LS_PIN_TEST_CR = 0x1780f8;
        constexpr   XDB::REG_MASK_TYPE LS_PIN_TEST_CR_LS_PIN_TEST_CR = 0xffff;
        constexpr   int LS_PIN_TEST_CR_LS_PIN_TEST_CR_OFFSET = 0;
        constexpr   int LS_PIN_TEST_CR_LS_PIN_TEST_CR_RESET = 0x0;
        // Definitions for System_System::LS_PIN_TEST_TO
        constexpr  XDB::REG_ADDR_TYPE LS_PIN_TEST_TO = 0x1780fc;
        constexpr   XDB::REG_MASK_TYPE LS_PIN_TEST_TO_LS_PIN_TEST_TO = 0xffff;
        constexpr   int LS_PIN_TEST_TO_LS_PIN_TEST_TO_OFFSET = 0;
        constexpr   int LS_PIN_TEST_TO_LS_PIN_TEST_TO_RESET = 0x0;
      // End Module System
      // Begin Module Trigger
        // Definitions for Trigger_Trigger::LS_TRIG_IC_RB
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_IC_RB = 0x1780b4;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_IC_RB_LS_TRIG_IC_RB = 0xffff;
        constexpr   int LS_TRIG_IC_RB_LS_TRIG_IC_RB_OFFSET = 0;
        constexpr   int LS_TRIG_IC_RB_LS_TRIG_IC_RB_RESET = 0x0;
        // Definitions for Trigger_Trigger::LS_TRIG_TX_CNT
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_TX_CNT = 0x1780b8;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_TX_CNT_LS_TRIG_TX_CNT = 0xffff;
        constexpr   int LS_TRIG_TX_CNT_LS_TRIG_TX_CNT_OFFSET = 0;
        constexpr   int LS_TRIG_TX_CNT_LS_TRIG_TX_CNT_RESET = 0x0;
        // Definitions for Trigger_Trigger::LS_TRIG_RX_CNT
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_RX_CNT = 0x1780bc;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_RX_CNT_LS_TRIG_RX_CNT = 0xffff;
        constexpr   int LS_TRIG_RX_CNT_LS_TRIG_RX_CNT_OFFSET = 0;
        constexpr   int LS_TRIG_RX_CNT_LS_TRIG_RX_CNT_RESET = 0x0;
        // Definitions for Trigger_Trigger::LS_TRIG_DIRECT
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_DIRECT = 0x178a00;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_DIRECT_TRIGGERX_DIR = 0x7;
        constexpr   int LS_TRIG_DIRECT_TRIGGERX_DIR_OFFSET = 0;
        constexpr   int LS_TRIG_DIRECT_TRIGGERX_DIR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_DIRECT_CH_SELECTION = 0x18;
        constexpr   int LS_TRIG_DIRECT_CH_SELECTION_OFFSET = 3;
        constexpr   int LS_TRIG_DIRECT_CH_SELECTION_RESET = 0x0;
        // Definitions for Trigger_Trigger::LS_TRIG_IN
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_IN = 0x178a40;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_IN_LS_TRIG_IN_MUX = 0x7;
        constexpr   int LS_TRIG_IN_LS_TRIG_IN_MUX_OFFSET = 0;
        constexpr   int LS_TRIG_IN_LS_TRIG_IN_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_IN_LS_TRIG_IN_MODE = 0x30;
        constexpr   int LS_TRIG_IN_LS_TRIG_IN_MODE_OFFSET = 4;
        constexpr   int LS_TRIG_IN_LS_TRIG_IN_MODE_RESET = 0x0;
        // Definitions for Trigger_Trigger::LS_TRIG_OUT
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_OUT = 0x178a80;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_OUT_LS_TRIG_OUT_MUX = 0xf;
        constexpr   int LS_TRIG_OUT_LS_TRIG_OUT_MUX_OFFSET = 0;
        constexpr   int LS_TRIG_OUT_LS_TRIG_OUT_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_OUT_LS_TRIG_OUT_MODE = 0x30;
        constexpr   int LS_TRIG_OUT_LS_TRIG_OUT_MODE_OFFSET = 4;
        constexpr   int LS_TRIG_OUT_LS_TRIG_OUT_MODE_RESET = 0x0;
        // End Module Trigger
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("VIS16_LS");
            // Module Cal
            myRegs.add(new XDB::RegisterInfo("LS_CAL_GND_RLYS", LS_CAL_GND_RLYS, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("LS_CAL_LOADS", LS_CAL_LOADS, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("LS_CAL_RLYS1", LS_CAL_RLYS1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_CAL_RLYS2", LS_CAL_RLYS2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_CAL_RLYS3", LS_CAL_RLYS3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_CAL_ST_MUX", LS_CAL_ST_MUX, 0, 0x3));
            // Module JTAG
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_BITCNT", LS_JTAG_BITCNT, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_BIT_CNT", LS_JTAG_BIT_CNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_CSR", LS_JTAG_CSR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_DIR", LS_JTAG_DIR, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_TCK", LS_JTAG_TCK, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_TDI", LS_JTAG_TDI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_TDO", LS_JTAG_TDO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_TMS", LS_JTAG_TMS, 0, 0xffff));
            // Module Localbus
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_RX_CNT_LSCH_HI", LS_SERBUS_RX_CNT_LSCH_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_RX_CNT_LSCH_LO", LS_SERBUS_RX_CNT_LSCH_LO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_RX_CNT_LSIF_HI", LS_SERBUS_RX_CNT_LSIF_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_RX_CNT_LSIF_LO", LS_SERBUS_RX_CNT_LSIF_LO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_TX_CNT_LSCH_HI", LS_SERBUS_TX_CNT_LSCH_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_TX_CNT_LSCH_LO", LS_SERBUS_TX_CNT_LSCH_LO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_TX_CNT_LSIF_HI", LS_SERBUS_TX_CNT_LSIF_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_TX_CNT_LSIF_LO", LS_SERBUS_TX_CNT_LSIF_LO, 0, 0x0));
            // Module Mux
            myRegs.add(new XDB::RegisterInfo("LS_ST_MUX1", LS_ST_MUX1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_ST_MUX2", LS_ST_MUX2, 0, 0x1ff));
            // Module Status
            myRegs.add(new XDB::RegisterInfo("LS_COMP_TEST_REG", LS_COMP_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_OFS_REG", LS_OFS_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_RAM_OFFSET", LS_RAM_OFFSET, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP1_CFG", LS_TEMP1_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP1_HIGH_LIMIT", LS_TEMP1_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP1_LOW_LIMIT", LS_TEMP1_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP1_SENSOR", LS_TEMP1_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP2_CFG", LS_TEMP2_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP2_HIGH_LIMIT", LS_TEMP2_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP2_LOW_LIMIT", LS_TEMP2_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP2_SENSOR", LS_TEMP2_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP3_CFG", LS_TEMP3_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP3_HIGH_LIMIT", LS_TEMP3_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP3_LOW_LIMIT", LS_TEMP3_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP3_SENSOR", LS_TEMP3_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP4_CFG", LS_TEMP4_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP4_HIGH_LIMIT", LS_TEMP4_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP4_LOW_LIMIT", LS_TEMP4_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP4_SENSOR", LS_TEMP4_SENSOR, 0, 0x0));
            // Module System
            myRegs.add(new XDB::RegisterInfo("LS_PIN_TEST_CR", LS_PIN_TEST_CR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_PIN_TEST_TO", LS_PIN_TEST_TO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_PLD_BUILD", LS_PLD_BUILD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_PLD_VER", LS_PLD_VER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_REG_TEST", LS_REG_TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_SUPPLY_STATUS", LS_SUPPLY_STATUS, 0, 0x0));
            // Module Trigger
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_DIRECT", LS_TRIG_DIRECT, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_IC_RB", LS_TRIG_IC_RB, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_IN", LS_TRIG_IN, 0, 0x37));
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_OUT", LS_TRIG_OUT, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_RX_CNT", LS_TRIG_RX_CNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_TX_CNT", LS_TRIG_TX_CNT, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End VIS16_LS

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        VIS16_BI::installRegTable(tbl);

        VIS16_IC::installRegTable(tbl);

        VIS16_LS::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace DMD
  } // namespace PHX_VI1x
} // namespace LTXC

#endif   // end of file
