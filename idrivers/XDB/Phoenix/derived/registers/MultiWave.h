#if !defined(_PHX_MULTIWAVE_H_)
#define _PHX_MULTIWAVE_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_MULTIWAVE {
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
    namespace DMD {
      namespace MW_BI { 
     // Begin Module Calprom
        // Definitions for Calprom_Calprom::BI_CAL_PROM_MODE
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_PROM_MODE = 0x1240;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_W = 0x1;
        constexpr   int BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_W_OFFSET = 0;
        constexpr   int BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_W_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_R = 0x2;
        constexpr   int BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_R_OFFSET = 1;
        constexpr   int BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_R_RESET = 0x0;
        // Definitions for Calprom_Calprom::BI_CAL_PROM_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_PROM_ADDR = 0x1244;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_ADDR_BI_CAL_PROM_ADDR = 0xfff;
        constexpr   int BI_CAL_PROM_ADDR_BI_CAL_PROM_ADDR_OFFSET = 0;
        constexpr   int BI_CAL_PROM_ADDR_BI_CAL_PROM_ADDR_RESET = 0x0;
        // Definitions for Calprom_Calprom::BI_CAL_PROM_DATA
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_PROM_DATA = 0x1248;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_DATA_BI_CAL_PROM_DATA = 0xffffff;
        constexpr   int BI_CAL_PROM_DATA_BI_CAL_PROM_DATA_OFFSET = 0;
        constexpr   int BI_CAL_PROM_DATA_BI_CAL_PROM_DATA_RESET = 0x0;
        // Definitions for Calprom_Calprom::BI_CAL_PROM_STAT
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_PROM_STAT = 0x124c;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WIP = 0x1;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WIP_OFFSET = 0;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WIP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WEL = 0x2;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WEL_OFFSET = 1;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL0 = 0x4;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL0_OFFSET = 2;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL1 = 0x8;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL1_OFFSET = 3;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WPEN = 0x80;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WPEN_OFFSET = 7;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WPEN_RESET = 0x0;
      // End Module Calprom
      // Begin Module Channel
        // Definitions for Channel_Channel::BI_CH_MASK
        constexpr  XDB::REG_ADDR_TYPE BI_CH_MASK = 0x1040;
        constexpr   XDB::REG_MASK_TYPE BI_CH_MASK_BI_IC0_SELECT = 0x1;
        constexpr   int BI_CH_MASK_BI_IC0_SELECT_OFFSET = 0;
        constexpr   int BI_CH_MASK_BI_IC0_SELECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CH_MASK_BI_IC1_SELECT = 0x2;
        constexpr   int BI_CH_MASK_BI_IC1_SELECT_OFFSET = 1;
        constexpr   int BI_CH_MASK_BI_IC1_SELECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CH_MASK_BI_IC2_SELECT = 0x4;
        constexpr   int BI_CH_MASK_BI_IC2_SELECT_OFFSET = 2;
        constexpr   int BI_CH_MASK_BI_IC2_SELECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CH_MASK_BI_IC3_SELECT = 0x8;
        constexpr   int BI_CH_MASK_BI_IC3_SELECT_OFFSET = 3;
        constexpr   int BI_CH_MASK_BI_IC3_SELECT_RESET = 0x0;
      // End Module Channel
      // Begin Module Debug
        // Definitions for Debug_Debug::BI_REG_TEST
        constexpr  XDB::REG_ADDR_TYPE BI_REG_TEST = 0x1038;
        constexpr   XDB::REG_MASK_TYPE BI_REG_TEST_BI_REG_TEST = 0xffffffff;
        constexpr   int BI_REG_TEST_BI_REG_TEST_OFFSET = 0;
        constexpr   int BI_REG_TEST_BI_REG_TEST_RESET = 0x0;
        // Definitions for Debug_Debug::BI_STATUS
        constexpr  XDB::REG_ADDR_TYPE BI_STATUS = 0x1048;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_FLOAT_ALIVE = 0x1;
        constexpr   int BI_STATUS_BI_FLOAT_ALIVE_OFFSET = 0;
        constexpr   int BI_STATUS_BI_FLOAT_ALIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_MGT_READY0 = 0x2;
        constexpr   int BI_STATUS_BI_MGT_READY0_OFFSET = 1;
        constexpr   int BI_STATUS_BI_MGT_READY0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_MGT_READY1 = 0x4;
        constexpr   int BI_STATUS_BI_MGT_READY1_OFFSET = 2;
        constexpr   int BI_STATUS_BI_MGT_READY1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_MGT_READY2 = 0x8;
        constexpr   int BI_STATUS_BI_MGT_READY2_OFFSET = 3;
        constexpr   int BI_STATUS_BI_MGT_READY2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_MGT_READY3 = 0x10;
        constexpr   int BI_STATUS_BI_MGT_READY3_OFFSET = 4;
        constexpr   int BI_STATUS_BI_MGT_READY3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_ALL_MGT_READY = 0x20;
        constexpr   int BI_STATUS_BI_ALL_MGT_READY_OFFSET = 5;
        constexpr   int BI_STATUS_BI_ALL_MGT_READY_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRG_IC_READ
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_IC_READ = 0x10a0;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_IC_READ_BI_TRG_IC_READ = 0xffffffff;
        constexpr   int BI_TRG_IC_READ_BI_TRG_IC_READ_OFFSET = 0;
        constexpr   int BI_TRG_IC_READ_BI_TRG_IC_READ_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRG_BP_READ
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_BP_READ = 0x10b0;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_BP_READ_BI_TRG_BP_READ = 0x3fffffff;
        constexpr   int BI_TRG_BP_READ_BI_TRG_BP_READ_OFFSET = 0;
        constexpr   int BI_TRG_BP_READ_BI_TRG_BP_READ_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRG_PULSE
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_PULSE = 0x10b4;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_PULSE_BI_TRG_PULSE = 0xfffff;
        constexpr   int BI_TRG_PULSE_BI_TRG_PULSE_OFFSET = 0;
        constexpr   int BI_TRG_PULSE_BI_TRG_PULSE_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRG_RSFF
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_RSFF = 0x10b8;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_RSFF_BI_TRG_RSFF = 0xfffff;
        constexpr   int BI_TRG_RSFF_BI_TRG_RSFF_OFFSET = 0;
        constexpr   int BI_TRG_RSFF_BI_TRG_RSFF_RESET = 0x0;
        // Definitions for Debug_Debug::BI_MGT0_ADDR_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_MGT0_ADDR_CNT = 0x10c8;
        constexpr   XDB::REG_MASK_TYPE BI_MGT0_ADDR_CNT_BI_MGT0_ADDR_CNT = 0xfffff;
        constexpr   int BI_MGT0_ADDR_CNT_BI_MGT0_ADDR_CNT_OFFSET = 0;
        constexpr   int BI_MGT0_ADDR_CNT_BI_MGT0_ADDR_CNT_RESET = 0x0;
        // Definitions for Debug_Debug::BI_MGT0_DATA_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_MGT0_DATA_CNT = 0x10cc;
        constexpr   XDB::REG_MASK_TYPE BI_MGT0_DATA_CNT_BI_MGT0_DATA_CNT = 0xfffff;
        constexpr   int BI_MGT0_DATA_CNT_BI_MGT0_DATA_CNT_OFFSET = 0;
        constexpr   int BI_MGT0_DATA_CNT_BI_MGT0_DATA_CNT_RESET = 0x0;
        // Definitions for Debug_Debug::BI_MGT0_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_MGT0_ADDR = 0x10c0;
        constexpr   XDB::REG_MASK_TYPE BI_MGT0_ADDR_BI_MGT0_ADDR = 0xfffff;
        constexpr   int BI_MGT0_ADDR_BI_MGT0_ADDR_OFFSET = 0;
        constexpr   int BI_MGT0_ADDR_BI_MGT0_ADDR_RESET = 0x0;
        // Definitions for Debug_Debug::BI_MGT0_DATA
        constexpr  XDB::REG_ADDR_TYPE BI_MGT0_DATA = 0x10c4;
        constexpr   XDB::REG_MASK_TYPE BI_MGT0_DATA_BI_MGT0_DATA = 0xfffff;
        constexpr   int BI_MGT0_DATA_BI_MGT0_DATA_OFFSET = 0;
        constexpr   int BI_MGT0_DATA_BI_MGT0_DATA_RESET = 0x0;
      // End Module Debug
      // Begin Module JTAG
        // Definitions for JTAG_JTAG::BI_JTAG_IF_VER
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_IF_VER = 0x1200;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_IF_VER_BI_JTAG_IF_VER = 0xffff;
        constexpr   int BI_JTAG_IF_VER_BI_JTAG_IF_VER_OFFSET = 0;
        constexpr   int BI_JTAG_IF_VER_BI_JTAG_IF_VER_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_CSR = 0x1204;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_CSR_BI_JTAG_CSR_TRIG = 0x1;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_TRIG_OFFSET = 0;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_CSR_BI_JTAG_CSR_STAT = 0x7ff;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_STAT_OFFSET = 0;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_STAT_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TMS
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TMS = 0x1208;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TMS_BI_JTAG_TMS = 0xffffffff;
        constexpr   int BI_JTAG_TMS_BI_JTAG_TMS_OFFSET = 0;
        constexpr   int BI_JTAG_TMS_BI_JTAG_TMS_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TDI
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TDI = 0x120c;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TDI_BI_JTAG_TDI = 0xffffffff;
        constexpr   int BI_JTAG_TDI_BI_JTAG_TDI_OFFSET = 0;
        constexpr   int BI_JTAG_TDI_BI_JTAG_TDI_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TDO
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TDO = 0x1210;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TDO_BI_JTAG_TDO = 0xffffffff;
        constexpr   int BI_JTAG_TDO_BI_JTAG_TDO_OFFSET = 0;
        constexpr   int BI_JTAG_TDO_BI_JTAG_TDO_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TCK
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TCK = 0x1214;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TCK_BI_JTAG_TCK = 0x1ff;
        constexpr   int BI_JTAG_TCK_BI_JTAG_TCK_OFFSET = 0;
        constexpr   int BI_JTAG_TCK_BI_JTAG_TCK_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_PORT
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_PORT = 0x1218;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_PORT_BI_JTAG_PORT = 0x1;
        constexpr   int BI_JTAG_PORT_BI_JTAG_PORT_OFFSET = 0;
        constexpr   int BI_JTAG_PORT_BI_JTAG_PORT_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_BIT_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_BIT_CNT = 0x121c;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT = 0x1f;
        constexpr   int BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_OFFSET = 0;
        constexpr   int BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_MODE
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_MODE = 0x1220;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_MODE_BI_JTAG_MODE = 0x1;
        constexpr   int BI_JTAG_MODE_BI_JTAG_MODE_OFFSET = 0;
        constexpr   int BI_JTAG_MODE_BI_JTAG_MODE_RESET = 0x0;
      // End Module JTAG
      // Begin Module Localbus
        // Definitions for Localbus_Localbus::BI_READ_WRITE_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_READ_WRITE_CNT = 0x24;
        constexpr   XDB::REG_MASK_TYPE BI_READ_WRITE_CNT_BI_READ_CNT = 0xffff;
        constexpr   int BI_READ_WRITE_CNT_BI_READ_CNT_OFFSET = 0;
        constexpr   int BI_READ_WRITE_CNT_BI_READ_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_READ_WRITE_CNT_BI_WRITE_CNT = 0xffff0000;
        constexpr   int BI_READ_WRITE_CNT_BI_WRITE_CNT_OFFSET = 16;
        constexpr   int BI_READ_WRITE_CNT_BI_WRITE_CNT_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_TIMEOUT_INFO
        constexpr  XDB::REG_ADDR_TYPE BI_TIMEOUT_INFO = 0x28;
        constexpr   XDB::REG_MASK_TYPE BI_TIMEOUT_INFO_BI_TIMEOUT_WR_ADDR = 0xffffff;
        constexpr   int BI_TIMEOUT_INFO_BI_TIMEOUT_WR_ADDR_OFFSET = 0;
        constexpr   int BI_TIMEOUT_INFO_BI_TIMEOUT_WR_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TIMEOUT_INFO_BI_WRITE_TIMEOUT_CNT = 0xf000000;
        constexpr   int BI_TIMEOUT_INFO_BI_WRITE_TIMEOUT_CNT_OFFSET = 24;
        constexpr   int BI_TIMEOUT_INFO_BI_WRITE_TIMEOUT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TIMEOUT_INFO_BI_READ_TIMEOUT_CNT = 0xf0000000;
        constexpr   int BI_TIMEOUT_INFO_BI_READ_TIMEOUT_CNT_OFFSET = 28;
        constexpr   int BI_TIMEOUT_INFO_BI_READ_TIMEOUT_CNT_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_CLK50_DEL_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_CLK50_DEL_CNT = 0x2c;
        constexpr   XDB::REG_MASK_TYPE BI_CLK50_DEL_CNT_BI_CLK50_DEL_CNT = 0xf;
        constexpr   int BI_CLK50_DEL_CNT_BI_CLK50_DEL_CNT_OFFSET = 0;
        constexpr   int BI_CLK50_DEL_CNT_BI_CLK50_DEL_CNT_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_PHYS_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_PHYS_ADDR = 0x1c0;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR = 0xffffffff;
        constexpr   int BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR_OFFSET = 0;
        constexpr   int BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_CURR_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_CURR_ADDR = 0x1c4;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR = 0xffffffff;
        constexpr   int BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR_OFFSET = 0;
        constexpr   int BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_CSR0
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_CSR0 = 0x1c8;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_CSR0_BI_MASTER_ENA = 0x1;
        constexpr   int BI_MASTER_CSR0_BI_MASTER_ENA_OFFSET = 0;
        constexpr   int BI_MASTER_CSR0_BI_MASTER_ENA_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_BURST_PAGE_CSR0
        constexpr  XDB::REG_ADDR_TYPE BI_BURST_PAGE_CSR0 = 0x1d0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_CSR0_BI_BURST_PAGE_RST = 0x1;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_RST_OFFSET = 0;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_CSR0_BI_BURST_PAGE_FORCE_FLUSH = 0x2;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_FORCE_FLUSH_OFFSET = 1;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_FORCE_FLUSH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_CSR0_BI_BURST_PAGE_DEST_AUTOINC = 0x4;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_DEST_AUTOINC_OFFSET = 2;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_DEST_AUTOINC_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_BURST_PAGE_DEST_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_BURST_PAGE_DEST_ADDR = 0x1d4;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_DEST_ADDR_BI_BURST_PAGE_DEST_ADDR = 0xffffff;
        constexpr   int BI_BURST_PAGE_DEST_ADDR_BI_BURST_PAGE_DEST_ADDR_OFFSET = 0;
        constexpr   int BI_BURST_PAGE_DEST_ADDR_BI_BURST_PAGE_DEST_ADDR_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_BURST_PAGE_INFO1
        constexpr  XDB::REG_ADDR_TYPE BI_BURST_PAGE_INFO1 = 0x1d8;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO1_BI_BURST_PAGE_NUM = 0xf000000;
        constexpr   int BI_BURST_PAGE_INFO1_BI_BURST_PAGE_NUM_OFFSET = 24;
        constexpr   int BI_BURST_PAGE_INFO1_BI_BURST_PAGE_NUM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO1_BI_BURST_PAGE_BASE_ADDR = 0xffffff;
        constexpr   int BI_BURST_PAGE_INFO1_BI_BURST_PAGE_BASE_ADDR_OFFSET = 0;
        constexpr   int BI_BURST_PAGE_INFO1_BI_BURST_PAGE_BASE_ADDR_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_BURST_PAGE_INFO2
        constexpr  XDB::REG_ADDR_TYPE BI_BURST_PAGE_INFO2 = 0x1dc;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE0_STATE = 0x3;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE0_STATE_OFFSET = 0;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE0_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE1_STATE = 0xc;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE1_STATE_OFFSET = 2;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE1_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE2_STATE = 0x30;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE2_STATE_OFFSET = 4;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE2_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE3_STATE = 0xc0;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE3_STATE_OFFSET = 6;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE3_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE4_STATE = 0x300;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE4_STATE_OFFSET = 8;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE4_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE5_STATE = 0xc00;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE5_STATE_OFFSET = 10;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE5_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE6_STATE = 0x3000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE6_STATE_OFFSET = 12;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE6_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE7_STATE = 0xc000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE7_STATE_OFFSET = 14;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE7_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE8_STATE = 0x30000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE8_STATE_OFFSET = 16;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE8_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE9_STATE = 0xc0000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE9_STATE_OFFSET = 18;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE9_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE10_STATE = 0x300000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE10_STATE_OFFSET = 20;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE10_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE11_STATE = 0xc00000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE11_STATE_OFFSET = 22;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE11_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE12_STATE = 0x3000000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE12_STATE_OFFSET = 24;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE12_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE13_STATE = 0xc000000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE13_STATE_OFFSET = 26;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE13_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE14_STATE = 0x30000000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE14_STATE_OFFSET = 28;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE14_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE15_STATE = 0xc0000000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE15_STATE_OFFSET = 30;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE15_STATE_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_BURST_LEN
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_BURST_LEN = 0x1f4;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_BURST_LEN_BI_MASTER_BURST_LEN = 0xf;
        constexpr   int BI_MASTER_BURST_LEN_BI_MASTER_BURST_LEN_OFFSET = 0;
        constexpr   int BI_MASTER_BURST_LEN_BI_MASTER_BURST_LEN_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_TEST_REG = 0x1f8;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_TEST_REG_BI_MASTER_TEST_REG_VAL = 0x7fffffff;
        constexpr   int BI_MASTER_TEST_REG_BI_MASTER_TEST_REG_VAL_OFFSET = 0;
        constexpr   int BI_MASTER_TEST_REG_BI_MASTER_TEST_REG_VAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_TEST_REG_BI_MASTER_FORCE_SB = 0x80000000;
        constexpr   int BI_MASTER_TEST_REG_BI_MASTER_FORCE_SB_OFFSET = 31;
        constexpr   int BI_MASTER_TEST_REG_BI_MASTER_FORCE_SB_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_TEST_REG2
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_TEST_REG2 = 0x1fc;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_TEST_REG2_BI_MASTER_TEST_REG2 = 0x1ffffff;
        constexpr   int BI_MASTER_TEST_REG2_BI_MASTER_TEST_REG2_OFFSET = 0;
        constexpr   int BI_MASTER_TEST_REG2_BI_MASTER_TEST_REG2_RESET = 0x0;
      // End Module Localbus
      // Begin Module Status
        // Definitions for Status_Status::BI_TEMP5_IIC
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP5_IIC = 0x1050;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_RWN = 0x1;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_RWN_OFFSET = 0;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_POINTER_REG = 0xff00;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_POINTER_REG_OFFSET = 8;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_POINTER_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_DATA = 0xff0000;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_DATA_OFFSET = 16;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_ADDR = 0xfe;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_ADDR_OFFSET = 1;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_DATA = 0xff0000;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_DATA_OFFSET = 16;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_READ_WR_BUSY = 0x1000000;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_WR_BUSY_OFFSET = 24;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_WR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_READ_RD_BUSY = 0x2000000;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_RD_BUSY_OFFSET = 25;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_RD_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_READ_INITIALIZED = 0x4000000;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_INITIALIZED_OFFSET = 26;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_INITIALIZED_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_SENSOR = 0x1100;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_SENSOR_BI_TEMP1_SENSOR = 0xff80;
        constexpr   int BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_CFG = 0x1104;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_CFG_BI_TEMP1_CFG = 0xff;
        constexpr   int BI_TEMP1_CFG_BI_TEMP1_CFG_OFFSET = 0;
        constexpr   int BI_TEMP1_CFG_BI_TEMP1_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_LOW_LIMIT = 0x1108;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_HIGH_LIMIT = 0x110c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_SENSOR = 0x1110;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_SENSOR_BI_TEMP2_SENSOR = 0xff80;
        constexpr   int BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_CFG = 0x1114;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_CFG_BI_TEMP2_CFG = 0xff;
        constexpr   int BI_TEMP2_CFG_BI_TEMP2_CFG_OFFSET = 0;
        constexpr   int BI_TEMP2_CFG_BI_TEMP2_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_LOW_LIMIT = 0x1118;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_HIGH_LIMIT = 0x111c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_SENSOR = 0x1120;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_SENSOR_BI_TEMP3_SENSOR = 0xff80;
        constexpr   int BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_CFG = 0x1124;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_CFG_BI_TEMP3_CFG = 0xff;
        constexpr   int BI_TEMP3_CFG_BI_TEMP3_CFG_OFFSET = 0;
        constexpr   int BI_TEMP3_CFG_BI_TEMP3_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_LOW_LIMIT = 0x1128;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_HIGH_LIMIT = 0x112c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_SENSOR = 0x1130;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_SENSOR_BI_TEMP4_SENSOR = 0xff80;
        constexpr   int BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_CFG = 0x1134;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_CFG_BI_TEMP4_CFG = 0xff;
        constexpr   int BI_TEMP4_CFG_BI_TEMP4_CFG_OFFSET = 0;
        constexpr   int BI_TEMP4_CFG_BI_TEMP4_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_LOW_LIMIT = 0x1138;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_HIGH_LIMIT = 0x113c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_OVR_TEMP
        constexpr  XDB::REG_ADDR_TYPE BI_OVR_TEMP = 0x1140;
        constexpr   XDB::REG_MASK_TYPE BI_OVR_TEMP_BI_OVR_TEMP = 0xf;
        constexpr   int BI_OVR_TEMP_BI_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_OVR_TEMP_BI_OVR_TEMP_RESET = 0x0;
        // Definitions for Status_Status::BI_ALARM
        constexpr  XDB::REG_ADDR_TYPE BI_ALARM = 0x1310;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_BI_ALARM_OVR_TEMP = 0xf;
        constexpr   int BI_ALARM_BI_ALARM_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_ALARM_BI_ALARM_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_BI_ALARM_SUPPLY = 0x10;
        constexpr   int BI_ALARM_BI_ALARM_SUPPLY_OFFSET = 4;
        constexpr   int BI_ALARM_BI_ALARM_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_BI_ALARM_GND = 0x60;
        constexpr   int BI_ALARM_BI_ALARM_GND_OFFSET = 5;
        constexpr   int BI_ALARM_BI_ALARM_GND_RESET = 0x0;
        // Definitions for Status_Status::BI_ALARM_STORE
        constexpr  XDB::REG_ADDR_TYPE BI_ALARM_STORE = 0x1314;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_STORE_BI_ALARM_STORE_OVR_TEMP = 0xf;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_STORE_BI_ALARM_STORE_SUPPLY = 0x10;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_SUPPLY_OFFSET = 4;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_STORE_BI_ALARM_STORE_GND = 0x60;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_GND_OFFSET = 5;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_GND_RESET = 0x0;
        // Definitions for Status_Status::BI_SUM_ALARM_EN
        constexpr  XDB::REG_ADDR_TYPE BI_SUM_ALARM_EN = 0x1318;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OVR_TEMP = 0xf;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_SUPPLY = 0x10;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_SUPPLY_OFFSET = 4;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_GND = 0x60;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_GND_OFFSET = 5;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_GND_RESET = 0x0;
        // Definitions for Status_Status::BI_SUM_STORE_EN
        constexpr  XDB::REG_ADDR_TYPE BI_SUM_STORE_EN = 0x131c;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_STORE_EN_BI_SUM_STORE_EN_OVR_TEMP = 0xf;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_STORE_EN_BI_SUM_STORE_EN_SUPPLY = 0x10;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_SUPPLY_OFFSET = 4;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_STORE_EN_BI_SUM_STORE_EN_GND = 0x60;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_GND_OFFSET = 5;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_GND_RESET = 0x0;
        // Definitions for Status_Status::BI_STORE_ALARM_EN
        constexpr  XDB::REG_ADDR_TYPE BI_STORE_ALARM_EN = 0x1320;
        constexpr   XDB::REG_MASK_TYPE BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OVR_TEMP = 0xf;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_SUPPLY = 0x10;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_SUPPLY_OFFSET = 4;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_GND = 0x60;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_GND_OFFSET = 5;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_GND_RESET = 0x0;
        // Definitions for Status_Status::BI_CLEAR_ALARMS
        constexpr  XDB::REG_ADDR_TYPE BI_CLEAR_ALARMS = 0x1324;
        constexpr   XDB::REG_MASK_TYPE BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_OVR_TEMP = 0xf;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_SUPPLY = 0x10;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_SUPPLY_OFFSET = 4;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_GND = 0x60;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_GND_OFFSET = 5;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_GND_RESET = 0x0;
      // End Module Status
      // Begin Module System
        // Definitions for System_System::BI_REV_LEGACY
        constexpr  XDB::REG_ADDR_TYPE BI_REV_LEGACY = 0x30;
        constexpr   XDB::REG_MASK_TYPE BI_REV_LEGACY_BI_REV_LEGACY = 0xffffffff;
        constexpr   int BI_REV_LEGACY_BI_REV_LEGACY_OFFSET = 0;
        constexpr   int BI_REV_LEGACY_BI_REV_LEGACY_RESET = 0x0;
        // Definitions for System_System::BI_REV
        constexpr  XDB::REG_ADDR_TYPE BI_REV = 0x1030;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_BOARD_REV = 0xf;
        constexpr   int BI_REV_BI_REV_BOARD_REV_OFFSET = 0;
        constexpr   int BI_REV_BI_REV_BOARD_REV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_SLOT_NUMBER = 0xf000000;
        constexpr   int BI_REV_BI_REV_SLOT_NUMBER_OFFSET = 24;
        constexpr   int BI_REV_BI_REV_SLOT_NUMBER_RESET = 0x0;
        // Definitions for System_System::BI_PLD_VER
        constexpr  XDB::REG_ADDR_TYPE BI_PLD_VER = 0x1034;
        constexpr   XDB::REG_MASK_TYPE BI_PLD_VER_BI_PLD_VER_SEL = 0xf;
        constexpr   int BI_PLD_VER_BI_PLD_VER_SEL_OFFSET = 0;
        constexpr   int BI_PLD_VER_BI_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_PLD_VER_BI_PLD_VER_RB = 0xffff;
        constexpr   int BI_PLD_VER_BI_PLD_VER_RB_OFFSET = 0;
        constexpr   int BI_PLD_VER_BI_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::BI_RST
        constexpr  XDB::REG_ADDR_TYPE BI_RST = 0x1074;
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
        // Definitions for System_System::BI_CONNECT_GND
        constexpr  XDB::REG_ADDR_TYPE BI_CONNECT_GND = 0x1328;
        constexpr   XDB::REG_MASK_TYPE BI_CONNECT_GND_BI_CONNECT_GND = 0x1;
        constexpr   int BI_CONNECT_GND_BI_CONNECT_GND_OFFSET = 0;
        constexpr   int BI_CONNECT_GND_BI_CONNECT_GND_RESET = 0x0;
        // Definitions for System_System::BI_CAL_RLYS
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_RLYS = 0x19d0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_HI_GUARD = 0x1;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_HI_GUARD_OFFSET = 0;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_HI_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_LO_GUARD = 0x2;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_LO_GUARD_OFFSET = 1;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_LO_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_FH = 0x4;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_FH_OFFSET = 2;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_FH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_FL = 0x8;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_FL_OFFSET = 3;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_FL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_SL = 0x10;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_SL_OFFSET = 4;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_SL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_SH = 0x20;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_SH_OFFSET = 5;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_SH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_LO_F_AGND = 0x40;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_LO_F_AGND_OFFSET = 6;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_LO_F_AGND_RESET = 0x0;
      // End Module System
      // Begin Module Supply
        // Definitions for Supply_Supply::BI_SUP_MON_TRSH_33_48
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_MON_TRSH_33_48 = 0x1600;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MIN = 0xfff;
        constexpr   int BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MIN_OFFSET = 0;
        constexpr   int BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MAX = 0xfff000;
        constexpr   int BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MAX_OFFSET = 12;
        constexpr   int BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MAX_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_MEAS_33_48
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_MEAS_33_48 = 0x1680;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MEAS_33_48_BI_SUP_MEAS_33_48 = 0xfff;
        constexpr   int BI_SUP_MEAS_33_48_BI_SUP_MEAS_33_48_OFFSET = 0;
        constexpr   int BI_SUP_MEAS_33_48_BI_SUP_MEAS_33_48_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_STO_33_48
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_STO_33_48 = 0x1700;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STO_33_48_BI_SUP_STO_33_48 = 0xfff;
        constexpr   int BI_SUP_STO_33_48_BI_SUP_STO_33_48_OFFSET = 0;
        constexpr   int BI_SUP_STO_33_48_BI_SUP_STO_33_48_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_ALARM_33_48
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_ALARM_33_48 = 0x1780;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_ALARM_33_48_BI_SUP_ALARM_33_48 = 0xffff;
        constexpr   int BI_SUP_ALARM_33_48_BI_SUP_ALARM_33_48_OFFSET = 0;
        constexpr   int BI_SUP_ALARM_33_48_BI_SUP_ALARM_33_48_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_MON_TRSH_1_32
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_MON_TRSH_1_32 = 0x1800;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MIN = 0xfff;
        constexpr   int BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MIN_OFFSET = 0;
        constexpr   int BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MAX = 0xfff000;
        constexpr   int BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MAX_OFFSET = 12;
        constexpr   int BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MAX_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_MEAS_1_32
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_MEAS_1_32 = 0x1880;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MEAS_1_32_BI_SUP_MEAS_1_32 = 0xfff;
        constexpr   int BI_SUP_MEAS_1_32_BI_SUP_MEAS_1_32_OFFSET = 0;
        constexpr   int BI_SUP_MEAS_1_32_BI_SUP_MEAS_1_32_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_STO_1_32
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_STO_1_32 = 0x1900;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STO_1_32_BI_SUP_STO_1_32 = 0xfff;
        constexpr   int BI_SUP_STO_1_32_BI_SUP_STO_1_32_OFFSET = 0;
        constexpr   int BI_SUP_STO_1_32_BI_SUP_STO_1_32_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_ALARM_1_32
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_ALARM_1_32 = 0x1980;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_ALARM_1_32_BI_SUP_ALARM_1_32 = 0xffffffff;
        constexpr   int BI_SUP_ALARM_1_32_BI_SUP_ALARM_1_32_OFFSET = 0;
        constexpr   int BI_SUP_ALARM_1_32_BI_SUP_ALARM_1_32_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_STO_MEAS
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_STO_MEAS = 0x1984;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STO_MEAS_BI_SUP_STO_MEAS = 0x3f;
        constexpr   int BI_SUP_STO_MEAS_BI_SUP_STO_MEAS_OFFSET = 0;
        constexpr   int BI_SUP_STO_MEAS_BI_SUP_STO_MEAS_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_SW
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_SW = 0x1988;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_SW_BI_SUP_SW = 0xffff;
        constexpr   int BI_SUP_SW_BI_SUP_SW_OFFSET = 0;
        constexpr   int BI_SUP_SW_BI_SUP_SW_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_MEAS_CNTR
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_MEAS_CNTR = 0x198c;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_CNT = 0x3f;
        constexpr   int BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_CNT_OFFSET = 0;
        constexpr   int BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_EN = 0x80;
        constexpr   int BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_EN_OFFSET = 7;
        constexpr   int BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_EN_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_SW_COMMON
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_SW_COMMON = 0x19c0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_EN = 0x1;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_EN_OFFSET = 0;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_OFF = 0x2;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_OFF_OFFSET = 1;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_MON = 0x4;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_MON_OFFSET = 2;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_NOMON = 0x8;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_NOMON_OFFSET = 3;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_NOMON_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_STAT
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_STAT = 0x19c4;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STAT_BI_SUP_STAT_ALARM = 0x1;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_ALARM_OFFSET = 0;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_ALARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STAT_BI_SUP_STAT_OK = 0x2;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_OK_OFFSET = 1;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_OK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STAT_BI_SUP_STAT_ON = 0x4;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_ON_OFFSET = 2;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STAT_BI_SUP_STAT_SUM_ALM = 0x8;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_SUM_ALM_OFFSET = 3;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_SUM_ALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STAT_BI_SUP_STAT_PWR_DN = 0x10;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_PWR_DN_OFFSET = 4;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_PWR_DN_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_PHASE
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_PHASE = 0x1a00;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_PHASE_BI_SUP_PHASE = 0x7fffff;
        constexpr   int BI_SUP_PHASE_BI_SUP_PHASE_OFFSET = 0;
        constexpr   int BI_SUP_PHASE_BI_SUP_PHASE_RESET = 0x0;
      // End Module Supply
      // Begin Module Trigger
        // Definitions for Trigger_Trigger::BI_DAC_START_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_DAC_START_SEL = 0x1500;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_START_SEL_BI_DAC_START_SEL_CH0 = 0xf;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH0_OFFSET = 0;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_START_SEL_BI_DAC_START_SEL_CH1 = 0xf0;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH1_OFFSET = 4;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_START_SEL_BI_DAC_START_SEL_CH2 = 0xf00;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH2_OFFSET = 8;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_START_SEL_BI_DAC_START_SEL_CH3 = 0xf000;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH3_OFFSET = 12;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_DAC_TRIG_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_DAC_TRIG_SEL = 0x1504;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH0 = 0xf;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH0_OFFSET = 0;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH1 = 0xf0;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH1_OFFSET = 4;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH2 = 0xf00;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH2_OFFSET = 8;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH3 = 0xf000;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH3_OFFSET = 12;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_DAC_LOOP_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_DAC_LOOP_SEL = 0x1508;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH0 = 0xf;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH0_OFFSET = 0;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH1 = 0xf0;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH1_OFFSET = 4;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH2 = 0xf00;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH2_OFFSET = 8;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH3 = 0xf000;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH3_OFFSET = 12;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_ADC_START_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_ADC_START_SEL = 0x150c;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_START_SEL_BI_ADC_START_SEL_CH0 = 0xf;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH0_OFFSET = 0;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_START_SEL_BI_ADC_START_SEL_CH1 = 0xf0;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH1_OFFSET = 4;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_START_SEL_BI_ADC_START_SEL_CH2 = 0xf00;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH2_OFFSET = 8;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_START_SEL_BI_ADC_START_SEL_CH3 = 0xf000;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH3_OFFSET = 12;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_ADC_TRIG_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_ADC_TRIG_SEL = 0x1510;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH0 = 0xf;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH0_OFFSET = 0;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH1 = 0xf0;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH1_OFFSET = 4;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH2 = 0xf00;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH2_OFFSET = 8;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH3 = 0xf000;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH3_OFFSET = 12;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_DAC_PMU_GATE_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_DAC_PMU_GATE_SEL = 0x1514;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH0 = 0xf;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH0_OFFSET = 0;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH1 = 0xf0;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH1_OFFSET = 4;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH2 = 0xf00;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH2_OFFSET = 8;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH3 = 0xf000;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH3_OFFSET = 12;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_DAC_PMU_TRIG_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_DAC_PMU_TRIG_SEL = 0x1518;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH0 = 0xf;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH0_OFFSET = 0;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH1 = 0xf0;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH1_OFFSET = 4;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH2 = 0xf00;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH2_OFFSET = 8;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH3 = 0xf000;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH3_OFFSET = 12;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_ADC_PMU_GATE_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_ADC_PMU_GATE_SEL = 0x151c;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH0 = 0xf;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH0_OFFSET = 0;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH1 = 0xf0;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH1_OFFSET = 4;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH2 = 0xf00;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH2_OFFSET = 8;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH3 = 0xf000;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH3_OFFSET = 12;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_ADC_PMU_TRIG_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_ADC_PMU_TRIG_SEL = 0x1520;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH0 = 0xf;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH0_OFFSET = 0;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH1 = 0xf0;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH1_OFFSET = 4;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH2 = 0xf00;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH2_OFFSET = 8;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH3 = 0xf000;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH3_OFFSET = 12;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE0_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE0_SRC = 0x1540;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_SEL = 0xfe;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_INV = 0x100;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_INV_OFFSET = 8;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT = 0x200;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_OFFSET = 9;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_LOOPBACK = 0x400;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_LOOPBACK_OFFSET = 10;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_LOOPBACK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_INV = 0x800;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_INV_OFFSET = 11;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN = 0x1000;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_OFFSET = 12;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE1_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE1_SRC = 0x1544;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE2_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE2_SRC = 0x1548;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE3_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE3_SRC = 0x154c;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE4_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE4_SRC = 0x1550;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE5_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE5_SRC = 0x1554;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE6_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE6_SRC = 0x1558;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE7_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE7_SRC = 0x155c;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE8_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE8_SRC = 0x1560;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE9_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE9_SRC = 0x1564;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_SEL_RESET = 0x0;
        // End Module Trigger
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("MW_BI");
            // Module Calprom
            myRegs.add(new XDB::RegisterInfo("BI_CAL_PROM_ADDR", BI_CAL_PROM_ADDR, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_PROM_DATA", BI_CAL_PROM_DATA, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_PROM_MODE", BI_CAL_PROM_MODE, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_PROM_STAT", BI_CAL_PROM_STAT, 0, 0x0));
            // Module Channel
            myRegs.add(new XDB::RegisterInfo("BI_CH_MASK", BI_CH_MASK, 0, 0xf));
            // Module Debug
            myRegs.add(new XDB::RegisterInfo("BI_MGT0_ADDR", BI_MGT0_ADDR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_MGT0_ADDR_CNT", BI_MGT0_ADDR_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_MGT0_DATA", BI_MGT0_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_MGT0_DATA_CNT", BI_MGT0_DATA_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_REG_TEST", BI_REG_TEST, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_STATUS", BI_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_BP_READ", BI_TRG_BP_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_IC_READ", BI_TRG_IC_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_PULSE", BI_TRG_PULSE, 0, 0xfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BI_TRG_PULSE_BI_TRG_PULSE), static_cast<unsigned int>(BI_TRG_PULSE_BI_TRG_PULSE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_RSFF", BI_TRG_RSFF, 0, 0xfffff));
            // Module JTAG
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_BIT_CNT", BI_JTAG_BIT_CNT, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_CSR", BI_JTAG_CSR, 0, 0x800));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_IF_VER", BI_JTAG_IF_VER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_MODE", BI_JTAG_MODE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_PORT", BI_JTAG_PORT, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TCK", BI_JTAG_TCK, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TDI", BI_JTAG_TDI, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TDO", BI_JTAG_TDO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TMS", BI_JTAG_TMS, 0, 0xffffffff));
            // Module Localbus
            myRegs.add(new XDB::RegisterInfo("BI_BURST_PAGE_CSR0", BI_BURST_PAGE_CSR0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("BI_BURST_PAGE_DEST_ADDR", BI_BURST_PAGE_DEST_ADDR, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_BURST_PAGE_INFO1", BI_BURST_PAGE_INFO1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_BURST_PAGE_INFO2", BI_BURST_PAGE_INFO2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_CLK50_DEL_CNT", BI_CLK50_DEL_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_BURST_LEN", BI_MASTER_BURST_LEN, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_CSR0", BI_MASTER_CSR0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_CURR_ADDR", BI_MASTER_CURR_ADDR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_PHYS_ADDR", BI_MASTER_PHYS_ADDR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_TEST_REG", BI_MASTER_TEST_REG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_TEST_REG2", BI_MASTER_TEST_REG2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("BI_READ_WRITE_CNT", BI_READ_WRITE_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TIMEOUT_INFO", BI_TIMEOUT_INFO, 0, 0x0));
            // Module Status
            myRegs.add(new XDB::RegisterInfo("BI_ALARM", BI_ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_ALARM_STORE", BI_ALARM_STORE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_CLEAR_ALARMS", BI_CLEAR_ALARMS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_OVR_TEMP", BI_OVR_TEMP, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_STORE_ALARM_EN", BI_STORE_ALARM_EN, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUM_ALARM_EN", BI_SUM_ALARM_EN, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUM_STORE_EN", BI_SUM_STORE_EN, 0, 0x0));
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
            myRegs.add(new XDB::RegisterInfo("BI_TEMP5_IIC", BI_TEMP5_IIC, 0, 0x8feffff));
            // Module System
            myRegs.add(new XDB::RegisterInfo("BI_CAL_RLYS", BI_CAL_RLYS, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("BI_CONNECT_GND", BI_CONNECT_GND, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_PLD_VER", BI_PLD_VER, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("BI_REV", BI_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_REV_LEGACY", BI_REV_LEGACY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_RST", BI_RST, 0, 0xff));
            // Module Supply
            myRegs.add(new XDB::RegisterInfo("BI_SUP_ALARM_1_32", BI_SUP_ALARM_1_32, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_ALARM_33_48", BI_SUP_ALARM_33_48, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_MEAS_1_32", BI_SUP_MEAS_1_32, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_MEAS_33_48", BI_SUP_MEAS_33_48, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_MEAS_CNTR", BI_SUP_MEAS_CNTR, 0, 0xbf));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_MON_TRSH_1_32", BI_SUP_MON_TRSH_1_32, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_MON_TRSH_33_48", BI_SUP_MON_TRSH_33_48, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_PHASE", BI_SUP_PHASE, 0, 0x7fffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_STAT", BI_SUP_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_STO_1_32", BI_SUP_STO_1_32, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_STO_33_48", BI_SUP_STO_33_48, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_STO_MEAS", BI_SUP_STO_MEAS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_SW", BI_SUP_SW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_SW_COMMON", BI_SUP_SW_COMMON, 0, 0xf));
            // Module Trigger
            myRegs.add(new XDB::RegisterInfo("BI_ADC_PMU_GATE_SEL", BI_ADC_PMU_GATE_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_ADC_PMU_TRIG_SEL", BI_ADC_PMU_TRIG_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_ADC_START_SEL", BI_ADC_START_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_ADC_TRIG_SEL", BI_ADC_TRIG_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE0_SRC", BI_BP_LINE0_SRC, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE1_SRC", BI_BP_LINE1_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE2_SRC", BI_BP_LINE2_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE3_SRC", BI_BP_LINE3_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE4_SRC", BI_BP_LINE4_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE5_SRC", BI_BP_LINE5_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE6_SRC", BI_BP_LINE6_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE7_SRC", BI_BP_LINE7_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE8_SRC", BI_BP_LINE8_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE9_SRC", BI_BP_LINE9_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_DAC_LOOP_SEL", BI_DAC_LOOP_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_DAC_PMU_GATE_SEL", BI_DAC_PMU_GATE_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_DAC_PMU_TRIG_SEL", BI_DAC_PMU_TRIG_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_DAC_START_SEL", BI_DAC_START_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_DAC_TRIG_SEL", BI_DAC_TRIG_SEL, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End MW_BI
      namespace MW_IC { 
     // Begin Module CalLoads
        // Definitions for CalLoads_CalLoads::IC_CAL_LOADS
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_LOADS = 0x48300;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_LOADS_IC_CAL_LOADS_R = 0x7;
        constexpr   int IC_CAL_LOADS_IC_CAL_LOADS_R_OFFSET = 0;
        constexpr   int IC_CAL_LOADS_IC_CAL_LOADS_R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_LOADS_IC_CAL_LOADS_ENA = 0x8;
        constexpr   int IC_CAL_LOADS_IC_CAL_LOADS_ENA_OFFSET = 3;
        constexpr   int IC_CAL_LOADS_IC_CAL_LOADS_ENA_RESET = 0x0;
        // Definitions for CalLoads_CalLoads::IC_PMU_RELAYS_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_RELAYS_CAL = 0x50304;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_SENSE = 0x7;
        constexpr   int IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_SENSE_OFFSET = 0;
        constexpr   int IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_ENA = 0x8;
        constexpr   int IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_ENA_OFFSET = 3;
        constexpr   int IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_ENA_RESET = 0x0;
      // End Module CalLoads
      // Begin Module Alarm
        // Definitions for Alarm_Alarm::IC_ALARM_READ
        constexpr  XDB::REG_ADDR_TYPE IC_ALARM_READ = 0x40310;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_5P = 0x1;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_5N = 0x2;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_12P = 0x4;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_12N = 0x8;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_18P = 0x10;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_18N = 0x20;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_DDS_LSYNC = 0x100;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_DATA_STATUS = 0x6000;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_STORED_ALARM_READ
        constexpr  XDB::REG_ADDR_TYPE IC_STORED_ALARM_READ = 0x40314;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5P = 0x1;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5N = 0x2;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12P = 0x4;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12N = 0x8;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18P = 0x10;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18N = 0x20;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DDS_LSYNC = 0x100;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DATA_STATUS = 0x6000;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_SUM_ALARM_ENA
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENA = 0x40318;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENA_IC_SUM_ALARM_ENA = 0xffff;
        constexpr   int IC_SUM_ALARM_ENA_IC_SUM_ALARM_ENA_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENA_IC_SUM_ALARM_ENA_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_SUM_STORED_ENA
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORED_ENA = 0x4031c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORED_ENA_IC_SUM_STORED_ENA = 0xffff;
        constexpr   int IC_SUM_STORED_ENA_IC_SUM_STORED_ENA_OFFSET = 0;
        constexpr   int IC_SUM_STORED_ENA_IC_SUM_STORED_ENA_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_STORED_ALARM_ENA
        constexpr  XDB::REG_ADDR_TYPE IC_STORED_ALARM_ENA = 0x40320;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5P = 0x1;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5N = 0x2;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12P = 0x4;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12N = 0x8;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18P = 0x10;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18N = 0x20;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DDS_LSYNC = 0x100;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DATA_STATUS = 0x6000;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_ALARM_CLEAR
        constexpr  XDB::REG_ADDR_TYPE IC_ALARM_CLEAR = 0x40324;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5P = 0x1;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5N = 0x2;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12P = 0x4;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12N = 0x8;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18P = 0x10;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18N = 0x20;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_DDS_LSYNC = 0x100;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_DATA_STATUS = 0x6000;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_RESET = 0x0;
      // End Module Alarm
      // Begin Module Alarm
        // Definitions for Alarm_Alarm::IC_ALARM_READ_1
        constexpr  XDB::REG_ADDR_TYPE IC_ALARM_READ_1 = 0x48310;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5P = 0x1;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5N = 0x2;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12P = 0x4;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12N = 0x8;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18P = 0x10;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18N = 0x20;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_DDS_LSYNC = 0x100;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_DATA_STATUS = 0x6000;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_ALARM_READ_1_IC_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_STORED_ALARM_READ_1
        constexpr  XDB::REG_ADDR_TYPE IC_STORED_ALARM_READ_1 = 0x48314;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5P = 0x1;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5N = 0x2;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12P = 0x4;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12N = 0x8;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18P = 0x10;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18N = 0x20;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DDS_LSYNC = 0x100;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DATA_STATUS = 0x6000;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_STORED_ALARM_READ_1_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_SUM_ALARM_ENA_1
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENA_1 = 0x48318;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENA_1_IC_SUM_ALARM_ENA = 0xffff;
        constexpr   int IC_SUM_ALARM_ENA_1_IC_SUM_ALARM_ENA_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENA_1_IC_SUM_ALARM_ENA_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_SUM_STORED_ENA_1
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORED_ENA_1 = 0x4831c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORED_ENA_1_IC_SUM_STORED_ENA = 0xffff;
        constexpr   int IC_SUM_STORED_ENA_1_IC_SUM_STORED_ENA_OFFSET = 0;
        constexpr   int IC_SUM_STORED_ENA_1_IC_SUM_STORED_ENA_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_STORED_ALARM_ENA_1
        constexpr  XDB::REG_ADDR_TYPE IC_STORED_ALARM_ENA_1 = 0x48320;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5P = 0x1;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5N = 0x2;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12P = 0x4;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12N = 0x8;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18P = 0x10;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18N = 0x20;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DDS_LSYNC = 0x100;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DATA_STATUS = 0x6000;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_STORED_ALARM_ENA_1_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_ALARM_CLEAR_1
        constexpr  XDB::REG_ADDR_TYPE IC_ALARM_CLEAR_1 = 0x48324;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5P = 0x1;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5N = 0x2;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12P = 0x4;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12N = 0x8;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18P = 0x10;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18N = 0x20;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DDS_LSYNC = 0x100;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DATA_STATUS = 0x6000;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_ALARM_CLEAR_1_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_RESET = 0x0;
      // End Module Alarm
      // Begin Module Alarm
        // Definitions for Alarm_Alarm::IC_ALARM_READ_2
        constexpr  XDB::REG_ADDR_TYPE IC_ALARM_READ_2 = 0x50310;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5P = 0x1;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5N = 0x2;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12P = 0x4;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12N = 0x8;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18P = 0x10;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18N = 0x20;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_DDS_LSYNC = 0x100;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_DATA_STATUS = 0x6000;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_ALARM_READ_2_IC_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_STORED_ALARM_READ_2
        constexpr  XDB::REG_ADDR_TYPE IC_STORED_ALARM_READ_2 = 0x50314;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5P = 0x1;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5N = 0x2;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12P = 0x4;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12N = 0x8;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18P = 0x10;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18N = 0x20;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DDS_LSYNC = 0x100;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DATA_STATUS = 0x6000;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_STORED_ALARM_READ_2_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_SUM_ALARM_ENA_2
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENA_2 = 0x50318;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENA_2_IC_SUM_ALARM_ENA = 0xffff;
        constexpr   int IC_SUM_ALARM_ENA_2_IC_SUM_ALARM_ENA_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENA_2_IC_SUM_ALARM_ENA_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_SUM_STORED_ENA_2
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORED_ENA_2 = 0x5031c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORED_ENA_2_IC_SUM_STORED_ENA = 0xffff;
        constexpr   int IC_SUM_STORED_ENA_2_IC_SUM_STORED_ENA_OFFSET = 0;
        constexpr   int IC_SUM_STORED_ENA_2_IC_SUM_STORED_ENA_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_STORED_ALARM_ENA_2
        constexpr  XDB::REG_ADDR_TYPE IC_STORED_ALARM_ENA_2 = 0x50320;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5P = 0x1;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5N = 0x2;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12P = 0x4;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12N = 0x8;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18P = 0x10;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18N = 0x20;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DDS_LSYNC = 0x100;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DATA_STATUS = 0x6000;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_STORED_ALARM_ENA_2_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_ALARM_CLEAR_2
        constexpr  XDB::REG_ADDR_TYPE IC_ALARM_CLEAR_2 = 0x50324;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5P = 0x1;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5N = 0x2;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12P = 0x4;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12N = 0x8;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18P = 0x10;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18N = 0x20;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DDS_LSYNC = 0x100;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DATA_STATUS = 0x6000;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_ALARM_CLEAR_2_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_RESET = 0x0;
      // End Module Alarm
      // Begin Module Alarm
        // Definitions for Alarm_Alarm::IC_ALARM_READ_3
        constexpr  XDB::REG_ADDR_TYPE IC_ALARM_READ_3 = 0x58310;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5P = 0x1;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5N = 0x2;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12P = 0x4;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12N = 0x8;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18P = 0x10;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18N = 0x20;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_DDS_LSYNC = 0x100;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_DATA_STATUS = 0x6000;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_ALARM_READ_3_IC_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_STORED_ALARM_READ_3
        constexpr  XDB::REG_ADDR_TYPE IC_STORED_ALARM_READ_3 = 0x58314;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5P = 0x1;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5N = 0x2;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12P = 0x4;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12N = 0x8;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18P = 0x10;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18N = 0x20;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DDS_LSYNC = 0x100;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DATA_STATUS = 0x6000;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_STORED_ALARM_READ_3_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_SUM_ALARM_ENA_3
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENA_3 = 0x58318;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENA_3_IC_SUM_ALARM_ENA = 0xffff;
        constexpr   int IC_SUM_ALARM_ENA_3_IC_SUM_ALARM_ENA_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENA_3_IC_SUM_ALARM_ENA_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_SUM_STORED_ENA_3
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORED_ENA_3 = 0x5831c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORED_ENA_3_IC_SUM_STORED_ENA = 0xffff;
        constexpr   int IC_SUM_STORED_ENA_3_IC_SUM_STORED_ENA_OFFSET = 0;
        constexpr   int IC_SUM_STORED_ENA_3_IC_SUM_STORED_ENA_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_STORED_ALARM_ENA_3
        constexpr  XDB::REG_ADDR_TYPE IC_STORED_ALARM_ENA_3 = 0x58320;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5P = 0x1;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5N = 0x2;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12P = 0x4;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12N = 0x8;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18P = 0x10;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18N = 0x20;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DDS_LSYNC = 0x100;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DATA_STATUS = 0x6000;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_STORED_ALARM_ENA_3_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_ALARM_CLEAR_3
        constexpr  XDB::REG_ADDR_TYPE IC_ALARM_CLEAR_3 = 0x58324;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5P = 0x1;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5N = 0x2;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12P = 0x4;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12N = 0x8;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18P = 0x10;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18N = 0x20;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DDS_LSYNC = 0x100;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DATA_STATUS = 0x6000;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_ALARM_CLEAR_3_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_RESET = 0x0;
      // End Module Alarm
      // Begin Module Analog
        // Definitions for Analog_Analog::IC_DAC_TRIGGER_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_TRIGGER_CTRL = 0x40060;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_SRC = 0x100;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_SRC_OFFSET = 8;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_MODE = 0x600;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_MODE_OFFSET = 9;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CTRL = 0x401c4;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_CLK_PD = 0x1;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_CLK_PD_OFFSET = 0;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_CLK_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_CLK_SEL = 0x2;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_CLK_SEL_OFFSET = 1;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_LF_ENA = 0x4;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_LF_ENA_OFFSET = 2;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_LF_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_ARM = 0x8;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_ARM_OFFSET = 3;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_SAMPLE = 0x10;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_SAMPLE_OFFSET = 4;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_DIRECTION = 0x20;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_DIRECTION_OFFSET = 5;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_DIRECTION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_RAM = 0x40;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_RAM_OFFSET = 6;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_RAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_TYPE = 0x80;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_TYPE_OFFSET = 7;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_WAVE = 0x100;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_WAVE_OFFSET = 8;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_WAVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_RAM_CLK_RESET = 0x200;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_RAM_CLK_RESET_OFFSET = 9;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_RAM_CLK_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_DAC_CLK_RESET = 0x400;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_DAC_CLK_RESET_OFFSET = 10;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_DAC_CLK_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_UP_DN_MODE = 0x800;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_UP_DN_MODE_OFFSET = 11;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_UP_DN_MODE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_PMU_DAC_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_AC_PMU_DAC_CTRL = 0x401e0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE = 0x1;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_OFFSET = 0;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE = 0x2;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_OFFSET = 1;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE = 0x4;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_OFFSET = 2;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE = 0x8;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_OFFSET = 3;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE = 0x10;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_OFFSET = 4;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE = 0x20;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_OFFSET = 5;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_DDS = 0x40;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_DDS_OFFSET = 6;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_DDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE = 0x80;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_OFFSET = 7;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM = 0x100;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_OFFSET = 8;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER = 0xe00;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_OFFSET = 9;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE = 0x3000;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_OFFSET = 12;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM = 0x4000;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_OFFSET = 14;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_PD = 0x8000;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_OFFSET = 15;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_LF_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_AC_LF_CTRL = 0x401e4;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_DDS = 0x1;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_DDS_OFFSET = 0;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_DDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_GND_SENSE = 0x2;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_GND_SENSE_OFFSET = 1;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_GND_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_DIFF = 0xc;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_DIFF_OFFSET = 2;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_DIFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_FILTER = 0x70;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_FILTER_OFFSET = 4;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_GND = 0x80;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_GND_OFFSET = 7;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_INPUT = 0x100;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_INPUT_OFFSET = 8;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_INPUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_RANGE = 0x600;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_RANGE_OFFSET = 9;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_HF_SHDN = 0x800;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_HF_SHDN_OFFSET = 11;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_HF_SHDN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_GBS_CLK = 0x1000;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_GBS_CLK_OFFSET = 12;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_GBS_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_P = 0x2000;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_P_OFFSET = 13;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_N = 0x4000;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_N_OFFSET = 14;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_X1001 = 0x8000;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_X1001_OFFSET = 15;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_X1001_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_HF_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_AC_HF_CTRL = 0x40208;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_RANGE = 0xff;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_RANGE_OFFSET = 0;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_FILTER = 0x3c;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_FILTER_OFFSET = 2;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_RANGE = 0x300;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_RANGE_OFFSET = 8;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_FILTER = 0x3c00;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_FILTER_OFFSET = 10;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_FILTER_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_LF_BASE_P
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P = 0x40340;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_IC_DAC_LF_BASE_P = 0xffff;
        constexpr   int IC_DAC_LF_BASE_P_IC_DAC_LF_BASE_P_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_IC_DAC_LF_BASE_P_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_LF_BASE_N
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N = 0x40344;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_IC_DAC_LF_BASE_N = 0xffff;
        constexpr   int IC_DAC_LF_BASE_N_IC_DAC_LF_BASE_N_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_IC_DAC_LF_BASE_N_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_HF_BASE_P
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P = 0x40348;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_IC_DAC_HF_BASE_P = 0xffff;
        constexpr   int IC_DAC_HF_BASE_P_IC_DAC_HF_BASE_P_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_IC_DAC_HF_BASE_P_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_HF_BASE_N
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N = 0x4034c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_IC_DAC_HF_BASE_N = 0xffff;
        constexpr   int IC_DAC_HF_BASE_N_IC_DAC_HF_BASE_N_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_IC_DAC_HF_BASE_N_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_CTRL_REG1 = 0x40404;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR2 = 0x7;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR2_OFFSET = 0;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR1 = 0x8;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR1_OFFSET = 3;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR3 = 0x10;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR3_OFFSET = 4;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR3_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_CTRL_REG2 = 0x40408;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_D1PD = 0x1;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_D1PD_OFFSET = 0;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_D1PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_BIT1 = 0x2;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_BIT1_OFFSET = 1;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_BIT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_LPWR = 0x4;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_LPWR_OFFSET = 2;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_LPWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_PD = 0x8;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_PD_OFFSET = 3;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_CDIV = 0x20;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_CDIV_OFFSET = 5;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_CDIV_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_RESET_REG
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_RESET_REG = 0x40418;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_RESET_ = 0x1;
        constexpr   int IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_RESET__OFFSET = 0;
        constexpr   int IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_RESET__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_SYNC = 0x2;
        constexpr   int IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_SYNC_OFFSET = 1;
        constexpr   int IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_SYNC_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_LF_DIRECT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_DIRECT = 0x40420;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_DIRECT_IC_ADC_LF_DIRECT = 0xffffffff;
        constexpr   int IC_ADC_LF_DIRECT_IC_ADC_LF_DIRECT_OFFSET = 0;
        constexpr   int IC_ADC_LF_DIRECT_IC_ADC_LF_DIRECT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_HF_DIRECT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_DIRECT = 0x40480;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_DIRECT_IC_ADC_HF_DIRECT = 0xffff;
        constexpr   int IC_ADC_HF_DIRECT_IC_ADC_HF_DIRECT_OFFSET = 0;
        constexpr   int IC_ADC_HF_DIRECT_IC_ADC_HF_DIRECT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACCU_DATA_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACCU_DATA_LOW = 0x40540;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACCU_DATA_LOW_IC_ADC_ACCU_DATA_LOW = 0xffffffff;
        constexpr   int IC_ADC_ACCU_DATA_LOW_IC_ADC_ACCU_DATA_LOW_OFFSET = 0;
        constexpr   int IC_ADC_ACCU_DATA_LOW_IC_ADC_ACCU_DATA_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACCU_DATA_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACCU_DATA_HIGH = 0x40544;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACCU_DATA_HIGH_IC_ADC_ACCU_DATA_HIGH = 0xffff;
        constexpr   int IC_ADC_ACCU_DATA_HIGH_IC_ADC_ACCU_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_ACCU_DATA_HIGH_IC_ADC_ACCU_DATA_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP_MIN
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP_MIN = 0x40548;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_DATA = 0x1ffffff;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_DATA_OFFSET = 0;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_HYST = 0xc000000;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_HYST_OFFSET = 26;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_LINES = 0xf0000000;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_LINES_OFFSET = 28;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_LINES_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_MAX
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MAX = 0x4054c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MAX_IC_ADC_MAX = 0x1ffffff;
        constexpr   int IC_ADC_MAX_IC_ADC_MAX_OFFSET = 0;
        constexpr   int IC_ADC_MAX_IC_ADC_MAX_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP1_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP1_LOW = 0x40550;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP1_LOW_IC_ADC_COMP1_LOW = 0x1ffffff;
        constexpr   int IC_ADC_COMP1_LOW_IC_ADC_COMP1_LOW_OFFSET = 0;
        constexpr   int IC_ADC_COMP1_LOW_IC_ADC_COMP1_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP1_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP1_HIGH = 0x40554;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP1_HIGH_IC_ADC_COMP1_HIGH = 0x1ffffff;
        constexpr   int IC_ADC_COMP1_HIGH_IC_ADC_COMP1_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_COMP1_HIGH_IC_ADC_COMP1_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP2_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP2_LOW = 0x40558;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP2_LOW_IC_ADC_COMP2_LOW = 0x1ffffff;
        constexpr   int IC_ADC_COMP2_LOW_IC_ADC_COMP2_LOW_OFFSET = 0;
        constexpr   int IC_ADC_COMP2_LOW_IC_ADC_COMP2_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP2_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP2_HIGH = 0x4055c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP2_HIGH_IC_ADC_COMP2_HIGH = 0x1ffffff;
        constexpr   int IC_ADC_COMP2_HIGH_IC_ADC_COMP2_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_COMP2_HIGH_IC_ADC_COMP2_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CTRL = 0x40580;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_CLK_SEL = 0x2;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_CLK_SEL_OFFSET = 1;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_LF_ENA = 0x4;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_LF_ENA_OFFSET = 2;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_LF_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_ARM = 0x8;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_ARM_OFFSET = 3;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_SAMPLE = 0x10;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_SAMPLE_OFFSET = 4;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_RAM = 0x20;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_RAM_OFFSET = 5;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_RAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_LF_READY = 0x40;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_LF_READY_OFFSET = 6;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_LF_READY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_COMP1 = 0x80;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_COMP1_OFFSET = 7;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_COMP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_COMP2 = 0x100;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_COMP2_OFFSET = 8;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_COMP2_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SAMPLE_START_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SAMPLE_START_ADDR = 0x40584;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SAMPLE_START_ADDR_IC_ADC_SAMPLE_START_ADDR = 0x1fffff;
        constexpr   int IC_ADC_SAMPLE_START_ADDR_IC_ADC_SAMPLE_START_ADDR_OFFSET = 0;
        constexpr   int IC_ADC_SAMPLE_START_ADDR_IC_ADC_SAMPLE_START_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SAMPLE_COUNT = 0x40588;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SAMPLE_COUNT_IC_ADC_SAMPLE_COUNT = 0xffffffff;
        constexpr   int IC_ADC_SAMPLE_COUNT_IC_ADC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_SAMPLE_COUNT_IC_ADC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_DECIMATION
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_DECIMATION = 0x4058c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_DECIMATION_IC_ADC_DECIMATION = 0xffffffff;
        constexpr   int IC_ADC_DECIMATION_IC_ADC_DECIMATION_OFFSET = 0;
        constexpr   int IC_ADC_DECIMATION_IC_ADC_DECIMATION_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACTUAL_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACTUAL_SAMPLE_COUNT = 0x40590;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACTUAL_SAMPLE_COUNT_IC_ADC_ACTUAL_SAMPLE_COUNT = 0xffffffff;
        constexpr   int IC_ADC_ACTUAL_SAMPLE_COUNT_IC_ADC_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_ACTUAL_SAMPLE_COUNT_IC_ADC_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_RAM_SIZE
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_RAM_SIZE = 0x40594;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_RAM_SIZE_IC_ADC_RAM_SIZE = 0xffffffff;
        constexpr   int IC_ADC_RAM_SIZE_IC_ADC_RAM_SIZE_OFFSET = 0;
        constexpr   int IC_ADC_RAM_SIZE_IC_ADC_RAM_SIZE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SEGMENT_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SEGMENT_COUNT = 0x40598;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SEGMENT_COUNT_IC_ADC_SEGMENT_COUNT = 0xffff;
        constexpr   int IC_ADC_SEGMENT_COUNT_IC_ADC_SEGMENT_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_SEGMENT_COUNT_IC_ADC_SEGMENT_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_START_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_START_ADDR = 0x40740;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_START_ADDR_IC_DAC_SAMPLE_START_ADDR = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_START_ADDR_IC_DAC_SAMPLE_START_ADDR_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_START_ADDR_IC_DAC_SAMPLE_START_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_END_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_END_ADDR = 0x40744;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_END_ADDR_IC_DAC_SAMPLE_END_ADDR = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_END_ADDR_IC_DAC_SAMPLE_END_ADDR_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_END_ADDR_IC_DAC_SAMPLE_END_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_INCREMENT_POS
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_INCREMENT_POS = 0x40748;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_INCREMENT_POS_IC_DAC_SAMPLE_INCREMENT_POS = 0xffffffff;
        constexpr   int IC_DAC_SAMPLE_INCREMENT_POS_IC_DAC_SAMPLE_INCREMENT_POS_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_INCREMENT_POS_IC_DAC_SAMPLE_INCREMENT_POS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_START_OFFSET
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_START_OFFSET = 0x4074c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_START_OFFSET_IC_DAC_SAMPLE_START_OFFSET = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_START_OFFSET_IC_DAC_SAMPLE_START_OFFSET_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_START_OFFSET_IC_DAC_SAMPLE_START_OFFSET_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_COUNT_LOW = 0x40750;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_LOW_IC_DAC_SAMPLE_COUNT_LOW = 0xffffffff;
        constexpr   int IC_DAC_SAMPLE_COUNT_LOW_IC_DAC_SAMPLE_COUNT_LOW_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_COUNT_LOW_IC_DAC_SAMPLE_COUNT_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_COUNT_HIGH = 0x40754;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_COUNT = 0x1f;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_ENA = 0x20;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_ENA_OFFSET = 5;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_ENA_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_ACTUAL_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_ACTUAL_SAMPLE_COUNT = 0x40758;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_ACTUAL_SAMPLE_COUNT_IC_DAC_ACTUAL_SAMPLE_COUNT = 0x1fffff;
        constexpr   int IC_DAC_ACTUAL_SAMPLE_COUNT_IC_DAC_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_ACTUAL_SAMPLE_COUNT_IC_DAC_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_START_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_START_VALUE = 0x40760;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_START_VALUE_IC_DAC_RAMP_START_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_START_VALUE_IC_DAC_RAMP_START_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_START_VALUE_IC_DAC_RAMP_START_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_END_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_END_VALUE = 0x40764;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_END_VALUE_IC_DAC_RAMP_END_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_END_VALUE_IC_DAC_RAMP_END_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_END_VALUE_IC_DAC_RAMP_END_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_POS
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_INCREMENT_POS = 0x40768;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_INCREMENT_POS_IC_DAC_RAMP_INCREMENT_POS = 0xffffff;
        constexpr   int IC_DAC_RAMP_INCREMENT_POS_IC_DAC_RAMP_INCREMENT_POS_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_INCREMENT_POS_IC_DAC_RAMP_INCREMENT_POS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_START_OFFSET_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_START_OFFSET_VALUE = 0x4076c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_START_OFFSET_VALUE_IC_DAC_RAMP_START_OFFSET_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_START_OFFSET_VALUE_IC_DAC_RAMP_START_OFFSET_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_START_OFFSET_VALUE_IC_DAC_RAMP_START_OFFSET_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_NEG
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_INCREMENT_NEG = 0x40770;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_INCREMENT_NEG_IC_DAC_RAMP_INCREMENT_NEG = 0xffffff;
        constexpr   int IC_DAC_RAMP_INCREMENT_NEG_IC_DAC_RAMP_INCREMENT_NEG_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_INCREMENT_NEG_IC_DAC_RAMP_INCREMENT_NEG_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SCALE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SCALE = 0x40780;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SCALE_IC_DAC_SCALE = 0x1ffff;
        constexpr   int IC_DAC_SCALE_IC_DAC_SCALE_OFFSET = 0;
        constexpr   int IC_DAC_SCALE_IC_DAC_SCALE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_UP_DOWN_CHANGE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_UP_DOWN_CHANGE_COUNT = 0x40784;
        constexpr   XDB::REG_MASK_TYPE IC_UP_DOWN_CHANGE_COUNT_IC_UP_DOWN_CHANGE_COUNT = 0xff;
        constexpr   int IC_UP_DOWN_CHANGE_COUNT_IC_UP_DOWN_CHANGE_COUNT_OFFSET = 0;
        constexpr   int IC_UP_DOWN_CHANGE_COUNT_IC_UP_DOWN_CHANGE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_STATUS
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_STATUS = 0x40788;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_STATUS_IC_DAC_STATUS = 0x1;
        constexpr   int IC_DAC_STATUS_IC_DAC_STATUS_OFFSET = 0;
        constexpr   int IC_DAC_STATUS_IC_DAC_STATUS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_PICO
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PICO = 0x4078c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PICO_IC_DAC_PICO = 0xffffffff;
        constexpr   int IC_DAC_PICO_IC_DAC_PICO_OFFSET = 0;
        constexpr   int IC_DAC_PICO_IC_DAC_PICO_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAM_SIZE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAM_SIZE = 0x40790;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAM_SIZE_IC_DAC_RAM_SIZE = 0xffffffff;
        constexpr   int IC_DAC_RAM_SIZE_IC_DAC_RAM_SIZE_OFFSET = 0;
        constexpr   int IC_DAC_RAM_SIZE_IC_DAC_RAM_SIZE_RESET = 0x0;
      // End Module Analog
      // Begin Module Analog
        // Definitions for Analog_Analog::IC_DAC_TRIGGER_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_TRIGGER_CTRL_1 = 0x48060;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_SRC = 0x100;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_SRC_OFFSET = 8;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_MODE = 0x600;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_MODE_OFFSET = 9;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_LOOP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_DAC_TRIGGER_CTRL_1_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CTRL_1 = 0x481c4;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_PD = 0x1;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_PD_OFFSET = 0;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_SEL = 0x2;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_SEL_OFFSET = 1;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_LF_ENA = 0x4;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_LF_ENA_OFFSET = 2;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_LF_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_ARM = 0x8;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_ARM_OFFSET = 3;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_SAMPLE = 0x10;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_SAMPLE_OFFSET = 4;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_DIRECTION = 0x20;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_DIRECTION_OFFSET = 5;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_DIRECTION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_RAM = 0x40;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_RAM_OFFSET = 6;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_RAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_TYPE = 0x80;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_TYPE_OFFSET = 7;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_WAVE = 0x100;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_WAVE_OFFSET = 8;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_WAVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_RAM_CLK_RESET = 0x200;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_RAM_CLK_RESET_OFFSET = 9;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_RAM_CLK_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_DAC_CLK_RESET = 0x400;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_DAC_CLK_RESET_OFFSET = 10;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_DAC_CLK_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_1_IC_DAC_CTRL_UP_DN_MODE = 0x800;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_UP_DN_MODE_OFFSET = 11;
        constexpr   int IC_DAC_CTRL_1_IC_DAC_CTRL_UP_DN_MODE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_PMU_DAC_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_AC_PMU_DAC_CTRL_1 = 0x481e0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE = 0x1;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_OFFSET = 0;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE = 0x2;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_OFFSET = 1;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE = 0x4;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_OFFSET = 2;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE = 0x8;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_OFFSET = 3;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE = 0x10;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_OFFSET = 4;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE = 0x20;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_OFFSET = 5;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_DDS = 0x40;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_DDS_OFFSET = 6;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_DDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE = 0x80;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_OFFSET = 7;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM = 0x100;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_OFFSET = 8;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER = 0xe00;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_OFFSET = 9;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE = 0x3000;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_OFFSET = 12;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM = 0x4000;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_OFFSET = 14;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_PD = 0x8000;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_OFFSET = 15;
        constexpr   int IC_AC_PMU_DAC_CTRL_1_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_LF_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_AC_LF_CTRL_1 = 0x481e4;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_DDS = 0x1;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_DDS_OFFSET = 0;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_DDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_GND_SENSE = 0x2;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_GND_SENSE_OFFSET = 1;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_GND_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_DIFF = 0xc;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_DIFF_OFFSET = 2;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_DIFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_FILTER = 0x70;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_FILTER_OFFSET = 4;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_GND = 0x80;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_GND_OFFSET = 7;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_INPUT = 0x100;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_INPUT_OFFSET = 8;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_INPUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_RANGE = 0x600;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_RANGE_OFFSET = 9;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_LF_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_HF_SHDN = 0x800;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_HF_SHDN_OFFSET = 11;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_ADC_HF_SHDN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_GBS_CLK = 0x1000;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_GBS_CLK_OFFSET = 12;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_GBS_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_P = 0x2000;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_P_OFFSET = 13;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_N = 0x4000;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_N_OFFSET = 14;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_DAC_KELVIN_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_X1001 = 0x8000;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_X1001_OFFSET = 15;
        constexpr   int IC_AC_LF_CTRL_1_IC_AC_LF_CTRL_X1001_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_HF_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_AC_HF_CTRL_1 = 0x48208;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_RANGE = 0xff;
        constexpr   int IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_RANGE_OFFSET = 0;
        constexpr   int IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_FILTER = 0x3c;
        constexpr   int IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_FILTER_OFFSET = 2;
        constexpr   int IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_ADC_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_RANGE = 0x300;
        constexpr   int IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_RANGE_OFFSET = 8;
        constexpr   int IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_FILTER = 0x3c00;
        constexpr   int IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_FILTER_OFFSET = 10;
        constexpr   int IC_AC_HF_CTRL_1_IC_AC_HF_CTRL_DAC_FILTER_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_LF_BASE_P_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_1 = 0x48340;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_1_IC_DAC_LF_BASE_P = 0xffff;
        constexpr   int IC_DAC_LF_BASE_P_1_IC_DAC_LF_BASE_P_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_1_IC_DAC_LF_BASE_P_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_LF_BASE_N_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_1 = 0x48344;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_1_IC_DAC_LF_BASE_N = 0xffff;
        constexpr   int IC_DAC_LF_BASE_N_1_IC_DAC_LF_BASE_N_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_1_IC_DAC_LF_BASE_N_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_HF_BASE_P_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_1 = 0x48348;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_1_IC_DAC_HF_BASE_P = 0xffff;
        constexpr   int IC_DAC_HF_BASE_P_1_IC_DAC_HF_BASE_P_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_1_IC_DAC_HF_BASE_P_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_HF_BASE_N_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_1 = 0x4834c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_1_IC_DAC_HF_BASE_N = 0xffff;
        constexpr   int IC_DAC_HF_BASE_N_1_IC_DAC_HF_BASE_N_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_1_IC_DAC_HF_BASE_N_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG1_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_CTRL_REG1_1 = 0x48404;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR2 = 0x7;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR2_OFFSET = 0;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR1 = 0x8;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR1_OFFSET = 3;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR3 = 0x10;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR3_OFFSET = 4;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_1_IC_ADC_AD7760_CTRL_REG1_FIR3_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG2_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_CTRL_REG2_1 = 0x48408;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_D1PD = 0x1;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_D1PD_OFFSET = 0;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_D1PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_BIT1 = 0x2;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_BIT1_OFFSET = 1;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_BIT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_LPWR = 0x4;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_LPWR_OFFSET = 2;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_LPWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_PD = 0x8;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_PD_OFFSET = 3;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_CDIV = 0x20;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_CDIV_OFFSET = 5;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_1_IC_ADC_AD7760_CTRL_REG2_CDIV_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_RESET_REG_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_RESET_REG_1 = 0x48418;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_RESET_ = 0x1;
        constexpr   int IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_RESET__OFFSET = 0;
        constexpr   int IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_RESET__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_SYNC = 0x2;
        constexpr   int IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_SYNC_OFFSET = 1;
        constexpr   int IC_ADC_AD7760_RESET_REG_1_IC_ADC_AD7760_RESET_REG_SYNC_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_LF_DIRECT_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_DIRECT_1 = 0x48420;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_DIRECT_1_IC_ADC_LF_DIRECT = 0xffffffff;
        constexpr   int IC_ADC_LF_DIRECT_1_IC_ADC_LF_DIRECT_OFFSET = 0;
        constexpr   int IC_ADC_LF_DIRECT_1_IC_ADC_LF_DIRECT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_HF_DIRECT_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_DIRECT_1 = 0x48480;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_DIRECT_1_IC_ADC_HF_DIRECT = 0xffff;
        constexpr   int IC_ADC_HF_DIRECT_1_IC_ADC_HF_DIRECT_OFFSET = 0;
        constexpr   int IC_ADC_HF_DIRECT_1_IC_ADC_HF_DIRECT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACCU_DATA_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACCU_DATA_LOW_1 = 0x48540;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACCU_DATA_LOW_1_IC_ADC_ACCU_DATA_LOW = 0xffffffff;
        constexpr   int IC_ADC_ACCU_DATA_LOW_1_IC_ADC_ACCU_DATA_LOW_OFFSET = 0;
        constexpr   int IC_ADC_ACCU_DATA_LOW_1_IC_ADC_ACCU_DATA_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACCU_DATA_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACCU_DATA_HIGH_1 = 0x48544;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACCU_DATA_HIGH_1_IC_ADC_ACCU_DATA_HIGH = 0xffff;
        constexpr   int IC_ADC_ACCU_DATA_HIGH_1_IC_ADC_ACCU_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_ACCU_DATA_HIGH_1_IC_ADC_ACCU_DATA_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP_MIN_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP_MIN_1 = 0x48548;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_DATA = 0x1ffffff;
        constexpr   int IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_DATA_OFFSET = 0;
        constexpr   int IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_HYST = 0xc000000;
        constexpr   int IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_HYST_OFFSET = 26;
        constexpr   int IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_LINES = 0xf0000000;
        constexpr   int IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_LINES_OFFSET = 28;
        constexpr   int IC_ADC_COMP_MIN_1_IC_ADC_COMP_MIN_LINES_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_MAX_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MAX_1 = 0x4854c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MAX_1_IC_ADC_MAX = 0x1ffffff;
        constexpr   int IC_ADC_MAX_1_IC_ADC_MAX_OFFSET = 0;
        constexpr   int IC_ADC_MAX_1_IC_ADC_MAX_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP1_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP1_LOW_1 = 0x48550;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP1_LOW_1_IC_ADC_COMP1_LOW = 0x1ffffff;
        constexpr   int IC_ADC_COMP1_LOW_1_IC_ADC_COMP1_LOW_OFFSET = 0;
        constexpr   int IC_ADC_COMP1_LOW_1_IC_ADC_COMP1_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP1_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP1_HIGH_1 = 0x48554;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP1_HIGH_1_IC_ADC_COMP1_HIGH = 0x1ffffff;
        constexpr   int IC_ADC_COMP1_HIGH_1_IC_ADC_COMP1_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_COMP1_HIGH_1_IC_ADC_COMP1_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP2_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP2_LOW_1 = 0x48558;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP2_LOW_1_IC_ADC_COMP2_LOW = 0x1ffffff;
        constexpr   int IC_ADC_COMP2_LOW_1_IC_ADC_COMP2_LOW_OFFSET = 0;
        constexpr   int IC_ADC_COMP2_LOW_1_IC_ADC_COMP2_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP2_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP2_HIGH_1 = 0x4855c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP2_HIGH_1_IC_ADC_COMP2_HIGH = 0x1ffffff;
        constexpr   int IC_ADC_COMP2_HIGH_1_IC_ADC_COMP2_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_COMP2_HIGH_1_IC_ADC_COMP2_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CTRL_1 = 0x48580;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_1_IC_ADC_CTRL_CLK_SEL = 0x2;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_CLK_SEL_OFFSET = 1;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_1_IC_ADC_CTRL_LF_ENA = 0x4;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_LF_ENA_OFFSET = 2;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_LF_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_1_IC_ADC_CTRL_ARM = 0x8;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_ARM_OFFSET = 3;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_1_IC_ADC_CTRL_SAMPLE = 0x10;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_SAMPLE_OFFSET = 4;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_1_IC_ADC_CTRL_RAM = 0x20;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_RAM_OFFSET = 5;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_RAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_1_IC_ADC_CTRL_LF_READY = 0x40;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_LF_READY_OFFSET = 6;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_LF_READY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_1_IC_ADC_CTRL_COMP1 = 0x80;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_COMP1_OFFSET = 7;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_COMP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_1_IC_ADC_CTRL_COMP2 = 0x100;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_COMP2_OFFSET = 8;
        constexpr   int IC_ADC_CTRL_1_IC_ADC_CTRL_COMP2_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SAMPLE_START_ADDR_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SAMPLE_START_ADDR_1 = 0x48584;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SAMPLE_START_ADDR_1_IC_ADC_SAMPLE_START_ADDR = 0x1fffff;
        constexpr   int IC_ADC_SAMPLE_START_ADDR_1_IC_ADC_SAMPLE_START_ADDR_OFFSET = 0;
        constexpr   int IC_ADC_SAMPLE_START_ADDR_1_IC_ADC_SAMPLE_START_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SAMPLE_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SAMPLE_COUNT_1 = 0x48588;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SAMPLE_COUNT_1_IC_ADC_SAMPLE_COUNT = 0xffffffff;
        constexpr   int IC_ADC_SAMPLE_COUNT_1_IC_ADC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_SAMPLE_COUNT_1_IC_ADC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_DECIMATION_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_DECIMATION_1 = 0x4858c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_DECIMATION_1_IC_ADC_DECIMATION = 0xffffffff;
        constexpr   int IC_ADC_DECIMATION_1_IC_ADC_DECIMATION_OFFSET = 0;
        constexpr   int IC_ADC_DECIMATION_1_IC_ADC_DECIMATION_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACTUAL_SAMPLE_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACTUAL_SAMPLE_COUNT_1 = 0x48590;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACTUAL_SAMPLE_COUNT_1_IC_ADC_ACTUAL_SAMPLE_COUNT = 0xffffffff;
        constexpr   int IC_ADC_ACTUAL_SAMPLE_COUNT_1_IC_ADC_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_ACTUAL_SAMPLE_COUNT_1_IC_ADC_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_RAM_SIZE_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_RAM_SIZE_1 = 0x48594;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_RAM_SIZE_1_IC_ADC_RAM_SIZE = 0xffffffff;
        constexpr   int IC_ADC_RAM_SIZE_1_IC_ADC_RAM_SIZE_OFFSET = 0;
        constexpr   int IC_ADC_RAM_SIZE_1_IC_ADC_RAM_SIZE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SEGMENT_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SEGMENT_COUNT_1 = 0x48598;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SEGMENT_COUNT_1_IC_ADC_SEGMENT_COUNT = 0xffff;
        constexpr   int IC_ADC_SEGMENT_COUNT_1_IC_ADC_SEGMENT_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_SEGMENT_COUNT_1_IC_ADC_SEGMENT_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_START_ADDR_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_START_ADDR_1 = 0x48740;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_START_ADDR_1_IC_DAC_SAMPLE_START_ADDR = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_START_ADDR_1_IC_DAC_SAMPLE_START_ADDR_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_START_ADDR_1_IC_DAC_SAMPLE_START_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_END_ADDR_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_END_ADDR_1 = 0x48744;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_END_ADDR_1_IC_DAC_SAMPLE_END_ADDR = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_END_ADDR_1_IC_DAC_SAMPLE_END_ADDR_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_END_ADDR_1_IC_DAC_SAMPLE_END_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_INCREMENT_POS_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_INCREMENT_POS_1 = 0x48748;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_INCREMENT_POS_1_IC_DAC_SAMPLE_INCREMENT_POS = 0xffffffff;
        constexpr   int IC_DAC_SAMPLE_INCREMENT_POS_1_IC_DAC_SAMPLE_INCREMENT_POS_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_INCREMENT_POS_1_IC_DAC_SAMPLE_INCREMENT_POS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_START_OFFSET_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_START_OFFSET_1 = 0x4874c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_START_OFFSET_1_IC_DAC_SAMPLE_START_OFFSET = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_START_OFFSET_1_IC_DAC_SAMPLE_START_OFFSET_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_START_OFFSET_1_IC_DAC_SAMPLE_START_OFFSET_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_COUNT_LOW_1 = 0x48750;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_LOW_1_IC_DAC_SAMPLE_COUNT_LOW = 0xffffffff;
        constexpr   int IC_DAC_SAMPLE_COUNT_LOW_1_IC_DAC_SAMPLE_COUNT_LOW_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_COUNT_LOW_1_IC_DAC_SAMPLE_COUNT_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_COUNT_HIGH_1 = 0x48754;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_COUNT = 0x1f;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_ENA = 0x20;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_ENA_OFFSET = 5;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_1_IC_DAC_SAMPLE_COUNT_HIGH_ENA_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_ACTUAL_SAMPLE_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_ACTUAL_SAMPLE_COUNT_1 = 0x48758;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_ACTUAL_SAMPLE_COUNT_1_IC_DAC_ACTUAL_SAMPLE_COUNT = 0x1fffff;
        constexpr   int IC_DAC_ACTUAL_SAMPLE_COUNT_1_IC_DAC_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_ACTUAL_SAMPLE_COUNT_1_IC_DAC_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_START_VALUE_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_START_VALUE_1 = 0x48760;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_START_VALUE_1_IC_DAC_RAMP_START_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_START_VALUE_1_IC_DAC_RAMP_START_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_START_VALUE_1_IC_DAC_RAMP_START_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_END_VALUE_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_END_VALUE_1 = 0x48764;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_END_VALUE_1_IC_DAC_RAMP_END_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_END_VALUE_1_IC_DAC_RAMP_END_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_END_VALUE_1_IC_DAC_RAMP_END_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_POS_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_INCREMENT_POS_1 = 0x48768;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_INCREMENT_POS_1_IC_DAC_RAMP_INCREMENT_POS = 0xffffff;
        constexpr   int IC_DAC_RAMP_INCREMENT_POS_1_IC_DAC_RAMP_INCREMENT_POS_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_INCREMENT_POS_1_IC_DAC_RAMP_INCREMENT_POS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_START_OFFSET_VALUE_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_START_OFFSET_VALUE_1 = 0x4876c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_START_OFFSET_VALUE_1_IC_DAC_RAMP_START_OFFSET_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_START_OFFSET_VALUE_1_IC_DAC_RAMP_START_OFFSET_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_START_OFFSET_VALUE_1_IC_DAC_RAMP_START_OFFSET_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_NEG_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_INCREMENT_NEG_1 = 0x48770;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_INCREMENT_NEG_1_IC_DAC_RAMP_INCREMENT_NEG = 0xffffff;
        constexpr   int IC_DAC_RAMP_INCREMENT_NEG_1_IC_DAC_RAMP_INCREMENT_NEG_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_INCREMENT_NEG_1_IC_DAC_RAMP_INCREMENT_NEG_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SCALE_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SCALE_1 = 0x48780;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SCALE_1_IC_DAC_SCALE = 0x1ffff;
        constexpr   int IC_DAC_SCALE_1_IC_DAC_SCALE_OFFSET = 0;
        constexpr   int IC_DAC_SCALE_1_IC_DAC_SCALE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_UP_DOWN_CHANGE_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_UP_DOWN_CHANGE_COUNT_1 = 0x48784;
        constexpr   XDB::REG_MASK_TYPE IC_UP_DOWN_CHANGE_COUNT_1_IC_UP_DOWN_CHANGE_COUNT = 0xff;
        constexpr   int IC_UP_DOWN_CHANGE_COUNT_1_IC_UP_DOWN_CHANGE_COUNT_OFFSET = 0;
        constexpr   int IC_UP_DOWN_CHANGE_COUNT_1_IC_UP_DOWN_CHANGE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_STATUS_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_STATUS_1 = 0x48788;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_STATUS_1_IC_DAC_STATUS = 0x1;
        constexpr   int IC_DAC_STATUS_1_IC_DAC_STATUS_OFFSET = 0;
        constexpr   int IC_DAC_STATUS_1_IC_DAC_STATUS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_PICO_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PICO_1 = 0x4878c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PICO_1_IC_DAC_PICO = 0xffffffff;
        constexpr   int IC_DAC_PICO_1_IC_DAC_PICO_OFFSET = 0;
        constexpr   int IC_DAC_PICO_1_IC_DAC_PICO_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAM_SIZE_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAM_SIZE_1 = 0x48790;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAM_SIZE_1_IC_DAC_RAM_SIZE = 0xffffffff;
        constexpr   int IC_DAC_RAM_SIZE_1_IC_DAC_RAM_SIZE_OFFSET = 0;
        constexpr   int IC_DAC_RAM_SIZE_1_IC_DAC_RAM_SIZE_RESET = 0x0;
      // End Module Analog
      // Begin Module Analog
        // Definitions for Analog_Analog::IC_DAC_TRIGGER_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_TRIGGER_CTRL_2 = 0x50060;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_SRC = 0x100;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_SRC_OFFSET = 8;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_MODE = 0x600;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_MODE_OFFSET = 9;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_LOOP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_DAC_TRIGGER_CTRL_2_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CTRL_2 = 0x501c4;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_PD = 0x1;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_PD_OFFSET = 0;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_SEL = 0x2;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_SEL_OFFSET = 1;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_LF_ENA = 0x4;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_LF_ENA_OFFSET = 2;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_LF_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_ARM = 0x8;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_ARM_OFFSET = 3;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_SAMPLE = 0x10;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_SAMPLE_OFFSET = 4;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_DIRECTION = 0x20;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_DIRECTION_OFFSET = 5;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_DIRECTION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_RAM = 0x40;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_RAM_OFFSET = 6;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_RAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_TYPE = 0x80;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_TYPE_OFFSET = 7;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_WAVE = 0x100;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_WAVE_OFFSET = 8;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_WAVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_RAM_CLK_RESET = 0x200;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_RAM_CLK_RESET_OFFSET = 9;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_RAM_CLK_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_DAC_CLK_RESET = 0x400;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_DAC_CLK_RESET_OFFSET = 10;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_DAC_CLK_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_2_IC_DAC_CTRL_UP_DN_MODE = 0x800;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_UP_DN_MODE_OFFSET = 11;
        constexpr   int IC_DAC_CTRL_2_IC_DAC_CTRL_UP_DN_MODE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_PMU_DAC_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE IC_AC_PMU_DAC_CTRL_2 = 0x501e0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE = 0x1;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_OFFSET = 0;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE = 0x2;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_OFFSET = 1;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE = 0x4;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_OFFSET = 2;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE = 0x8;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_OFFSET = 3;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE = 0x10;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_OFFSET = 4;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE = 0x20;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_OFFSET = 5;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_DDS = 0x40;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_DDS_OFFSET = 6;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_DDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE = 0x80;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_OFFSET = 7;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM = 0x100;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_OFFSET = 8;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER = 0xe00;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_OFFSET = 9;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE = 0x3000;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_OFFSET = 12;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM = 0x4000;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_OFFSET = 14;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_PD = 0x8000;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_OFFSET = 15;
        constexpr   int IC_AC_PMU_DAC_CTRL_2_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_LF_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE IC_AC_LF_CTRL_2 = 0x501e4;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_DDS = 0x1;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_DDS_OFFSET = 0;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_DDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_GND_SENSE = 0x2;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_GND_SENSE_OFFSET = 1;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_GND_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_DIFF = 0xc;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_DIFF_OFFSET = 2;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_DIFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_FILTER = 0x70;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_FILTER_OFFSET = 4;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_GND = 0x80;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_GND_OFFSET = 7;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_INPUT = 0x100;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_INPUT_OFFSET = 8;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_INPUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_RANGE = 0x600;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_RANGE_OFFSET = 9;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_LF_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_HF_SHDN = 0x800;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_HF_SHDN_OFFSET = 11;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_ADC_HF_SHDN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_GBS_CLK = 0x1000;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_GBS_CLK_OFFSET = 12;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_GBS_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_P = 0x2000;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_P_OFFSET = 13;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_N = 0x4000;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_N_OFFSET = 14;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_DAC_KELVIN_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_X1001 = 0x8000;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_X1001_OFFSET = 15;
        constexpr   int IC_AC_LF_CTRL_2_IC_AC_LF_CTRL_X1001_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_HF_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE IC_AC_HF_CTRL_2 = 0x50208;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_RANGE = 0xff;
        constexpr   int IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_RANGE_OFFSET = 0;
        constexpr   int IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_FILTER = 0x3c;
        constexpr   int IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_FILTER_OFFSET = 2;
        constexpr   int IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_ADC_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_RANGE = 0x300;
        constexpr   int IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_RANGE_OFFSET = 8;
        constexpr   int IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_FILTER = 0x3c00;
        constexpr   int IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_FILTER_OFFSET = 10;
        constexpr   int IC_AC_HF_CTRL_2_IC_AC_HF_CTRL_DAC_FILTER_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_LF_BASE_P_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_2 = 0x50340;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_2_IC_DAC_LF_BASE_P = 0xffff;
        constexpr   int IC_DAC_LF_BASE_P_2_IC_DAC_LF_BASE_P_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_2_IC_DAC_LF_BASE_P_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_LF_BASE_N_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_2 = 0x50344;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_2_IC_DAC_LF_BASE_N = 0xffff;
        constexpr   int IC_DAC_LF_BASE_N_2_IC_DAC_LF_BASE_N_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_2_IC_DAC_LF_BASE_N_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_HF_BASE_P_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_2 = 0x50348;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_2_IC_DAC_HF_BASE_P = 0xffff;
        constexpr   int IC_DAC_HF_BASE_P_2_IC_DAC_HF_BASE_P_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_2_IC_DAC_HF_BASE_P_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_HF_BASE_N_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_2 = 0x5034c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_2_IC_DAC_HF_BASE_N = 0xffff;
        constexpr   int IC_DAC_HF_BASE_N_2_IC_DAC_HF_BASE_N_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_2_IC_DAC_HF_BASE_N_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG1_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_CTRL_REG1_2 = 0x50404;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR2 = 0x7;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR2_OFFSET = 0;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR1 = 0x8;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR1_OFFSET = 3;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR3 = 0x10;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR3_OFFSET = 4;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_2_IC_ADC_AD7760_CTRL_REG1_FIR3_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG2_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_CTRL_REG2_2 = 0x50408;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_D1PD = 0x1;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_D1PD_OFFSET = 0;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_D1PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_BIT1 = 0x2;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_BIT1_OFFSET = 1;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_BIT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_LPWR = 0x4;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_LPWR_OFFSET = 2;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_LPWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_PD = 0x8;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_PD_OFFSET = 3;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_CDIV = 0x20;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_CDIV_OFFSET = 5;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_2_IC_ADC_AD7760_CTRL_REG2_CDIV_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_RESET_REG_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_RESET_REG_2 = 0x50418;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_RESET_ = 0x1;
        constexpr   int IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_RESET__OFFSET = 0;
        constexpr   int IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_RESET__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_SYNC = 0x2;
        constexpr   int IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_SYNC_OFFSET = 1;
        constexpr   int IC_ADC_AD7760_RESET_REG_2_IC_ADC_AD7760_RESET_REG_SYNC_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_LF_DIRECT_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_DIRECT_2 = 0x50420;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_DIRECT_2_IC_ADC_LF_DIRECT = 0xffffffff;
        constexpr   int IC_ADC_LF_DIRECT_2_IC_ADC_LF_DIRECT_OFFSET = 0;
        constexpr   int IC_ADC_LF_DIRECT_2_IC_ADC_LF_DIRECT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_HF_DIRECT_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_DIRECT_2 = 0x50480;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_DIRECT_2_IC_ADC_HF_DIRECT = 0xffff;
        constexpr   int IC_ADC_HF_DIRECT_2_IC_ADC_HF_DIRECT_OFFSET = 0;
        constexpr   int IC_ADC_HF_DIRECT_2_IC_ADC_HF_DIRECT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACCU_DATA_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACCU_DATA_LOW_2 = 0x50540;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACCU_DATA_LOW_2_IC_ADC_ACCU_DATA_LOW = 0xffffffff;
        constexpr   int IC_ADC_ACCU_DATA_LOW_2_IC_ADC_ACCU_DATA_LOW_OFFSET = 0;
        constexpr   int IC_ADC_ACCU_DATA_LOW_2_IC_ADC_ACCU_DATA_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACCU_DATA_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACCU_DATA_HIGH_2 = 0x50544;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACCU_DATA_HIGH_2_IC_ADC_ACCU_DATA_HIGH = 0xffff;
        constexpr   int IC_ADC_ACCU_DATA_HIGH_2_IC_ADC_ACCU_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_ACCU_DATA_HIGH_2_IC_ADC_ACCU_DATA_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP_MIN_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP_MIN_2 = 0x50548;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_DATA = 0x1ffffff;
        constexpr   int IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_DATA_OFFSET = 0;
        constexpr   int IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_HYST = 0xc000000;
        constexpr   int IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_HYST_OFFSET = 26;
        constexpr   int IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_LINES = 0xf0000000;
        constexpr   int IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_LINES_OFFSET = 28;
        constexpr   int IC_ADC_COMP_MIN_2_IC_ADC_COMP_MIN_LINES_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_MAX_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MAX_2 = 0x5054c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MAX_2_IC_ADC_MAX = 0x1ffffff;
        constexpr   int IC_ADC_MAX_2_IC_ADC_MAX_OFFSET = 0;
        constexpr   int IC_ADC_MAX_2_IC_ADC_MAX_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP1_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP1_LOW_2 = 0x50550;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP1_LOW_2_IC_ADC_COMP1_LOW = 0x1ffffff;
        constexpr   int IC_ADC_COMP1_LOW_2_IC_ADC_COMP1_LOW_OFFSET = 0;
        constexpr   int IC_ADC_COMP1_LOW_2_IC_ADC_COMP1_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP1_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP1_HIGH_2 = 0x50554;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP1_HIGH_2_IC_ADC_COMP1_HIGH = 0x1ffffff;
        constexpr   int IC_ADC_COMP1_HIGH_2_IC_ADC_COMP1_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_COMP1_HIGH_2_IC_ADC_COMP1_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP2_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP2_LOW_2 = 0x50558;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP2_LOW_2_IC_ADC_COMP2_LOW = 0x1ffffff;
        constexpr   int IC_ADC_COMP2_LOW_2_IC_ADC_COMP2_LOW_OFFSET = 0;
        constexpr   int IC_ADC_COMP2_LOW_2_IC_ADC_COMP2_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP2_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP2_HIGH_2 = 0x5055c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP2_HIGH_2_IC_ADC_COMP2_HIGH = 0x1ffffff;
        constexpr   int IC_ADC_COMP2_HIGH_2_IC_ADC_COMP2_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_COMP2_HIGH_2_IC_ADC_COMP2_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CTRL_2 = 0x50580;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_2_IC_ADC_CTRL_CLK_SEL = 0x2;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_CLK_SEL_OFFSET = 1;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_2_IC_ADC_CTRL_LF_ENA = 0x4;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_LF_ENA_OFFSET = 2;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_LF_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_2_IC_ADC_CTRL_ARM = 0x8;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_ARM_OFFSET = 3;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_2_IC_ADC_CTRL_SAMPLE = 0x10;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_SAMPLE_OFFSET = 4;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_2_IC_ADC_CTRL_RAM = 0x20;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_RAM_OFFSET = 5;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_RAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_2_IC_ADC_CTRL_LF_READY = 0x40;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_LF_READY_OFFSET = 6;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_LF_READY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_2_IC_ADC_CTRL_COMP1 = 0x80;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_COMP1_OFFSET = 7;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_COMP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_2_IC_ADC_CTRL_COMP2 = 0x100;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_COMP2_OFFSET = 8;
        constexpr   int IC_ADC_CTRL_2_IC_ADC_CTRL_COMP2_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SAMPLE_START_ADDR_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SAMPLE_START_ADDR_2 = 0x50584;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SAMPLE_START_ADDR_2_IC_ADC_SAMPLE_START_ADDR = 0x1fffff;
        constexpr   int IC_ADC_SAMPLE_START_ADDR_2_IC_ADC_SAMPLE_START_ADDR_OFFSET = 0;
        constexpr   int IC_ADC_SAMPLE_START_ADDR_2_IC_ADC_SAMPLE_START_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SAMPLE_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SAMPLE_COUNT_2 = 0x50588;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SAMPLE_COUNT_2_IC_ADC_SAMPLE_COUNT = 0xffffffff;
        constexpr   int IC_ADC_SAMPLE_COUNT_2_IC_ADC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_SAMPLE_COUNT_2_IC_ADC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_DECIMATION_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_DECIMATION_2 = 0x5058c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_DECIMATION_2_IC_ADC_DECIMATION = 0xffffffff;
        constexpr   int IC_ADC_DECIMATION_2_IC_ADC_DECIMATION_OFFSET = 0;
        constexpr   int IC_ADC_DECIMATION_2_IC_ADC_DECIMATION_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACTUAL_SAMPLE_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACTUAL_SAMPLE_COUNT_2 = 0x50590;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACTUAL_SAMPLE_COUNT_2_IC_ADC_ACTUAL_SAMPLE_COUNT = 0xffffffff;
        constexpr   int IC_ADC_ACTUAL_SAMPLE_COUNT_2_IC_ADC_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_ACTUAL_SAMPLE_COUNT_2_IC_ADC_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_RAM_SIZE_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_RAM_SIZE_2 = 0x50594;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_RAM_SIZE_2_IC_ADC_RAM_SIZE = 0xffffffff;
        constexpr   int IC_ADC_RAM_SIZE_2_IC_ADC_RAM_SIZE_OFFSET = 0;
        constexpr   int IC_ADC_RAM_SIZE_2_IC_ADC_RAM_SIZE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SEGMENT_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SEGMENT_COUNT_2 = 0x50598;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SEGMENT_COUNT_2_IC_ADC_SEGMENT_COUNT = 0xffff;
        constexpr   int IC_ADC_SEGMENT_COUNT_2_IC_ADC_SEGMENT_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_SEGMENT_COUNT_2_IC_ADC_SEGMENT_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_START_ADDR_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_START_ADDR_2 = 0x50740;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_START_ADDR_2_IC_DAC_SAMPLE_START_ADDR = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_START_ADDR_2_IC_DAC_SAMPLE_START_ADDR_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_START_ADDR_2_IC_DAC_SAMPLE_START_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_END_ADDR_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_END_ADDR_2 = 0x50744;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_END_ADDR_2_IC_DAC_SAMPLE_END_ADDR = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_END_ADDR_2_IC_DAC_SAMPLE_END_ADDR_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_END_ADDR_2_IC_DAC_SAMPLE_END_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_INCREMENT_POS_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_INCREMENT_POS_2 = 0x50748;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_INCREMENT_POS_2_IC_DAC_SAMPLE_INCREMENT_POS = 0xffffffff;
        constexpr   int IC_DAC_SAMPLE_INCREMENT_POS_2_IC_DAC_SAMPLE_INCREMENT_POS_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_INCREMENT_POS_2_IC_DAC_SAMPLE_INCREMENT_POS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_START_OFFSET_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_START_OFFSET_2 = 0x5074c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_START_OFFSET_2_IC_DAC_SAMPLE_START_OFFSET = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_START_OFFSET_2_IC_DAC_SAMPLE_START_OFFSET_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_START_OFFSET_2_IC_DAC_SAMPLE_START_OFFSET_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_COUNT_LOW_2 = 0x50750;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_LOW_2_IC_DAC_SAMPLE_COUNT_LOW = 0xffffffff;
        constexpr   int IC_DAC_SAMPLE_COUNT_LOW_2_IC_DAC_SAMPLE_COUNT_LOW_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_COUNT_LOW_2_IC_DAC_SAMPLE_COUNT_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_COUNT_HIGH_2 = 0x50754;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_COUNT = 0x1f;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_ENA = 0x20;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_ENA_OFFSET = 5;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_2_IC_DAC_SAMPLE_COUNT_HIGH_ENA_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_ACTUAL_SAMPLE_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_ACTUAL_SAMPLE_COUNT_2 = 0x50758;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_ACTUAL_SAMPLE_COUNT_2_IC_DAC_ACTUAL_SAMPLE_COUNT = 0x1fffff;
        constexpr   int IC_DAC_ACTUAL_SAMPLE_COUNT_2_IC_DAC_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_ACTUAL_SAMPLE_COUNT_2_IC_DAC_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_START_VALUE_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_START_VALUE_2 = 0x50760;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_START_VALUE_2_IC_DAC_RAMP_START_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_START_VALUE_2_IC_DAC_RAMP_START_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_START_VALUE_2_IC_DAC_RAMP_START_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_END_VALUE_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_END_VALUE_2 = 0x50764;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_END_VALUE_2_IC_DAC_RAMP_END_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_END_VALUE_2_IC_DAC_RAMP_END_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_END_VALUE_2_IC_DAC_RAMP_END_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_POS_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_INCREMENT_POS_2 = 0x50768;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_INCREMENT_POS_2_IC_DAC_RAMP_INCREMENT_POS = 0xffffff;
        constexpr   int IC_DAC_RAMP_INCREMENT_POS_2_IC_DAC_RAMP_INCREMENT_POS_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_INCREMENT_POS_2_IC_DAC_RAMP_INCREMENT_POS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_START_OFFSET_VALUE_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_START_OFFSET_VALUE_2 = 0x5076c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_START_OFFSET_VALUE_2_IC_DAC_RAMP_START_OFFSET_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_START_OFFSET_VALUE_2_IC_DAC_RAMP_START_OFFSET_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_START_OFFSET_VALUE_2_IC_DAC_RAMP_START_OFFSET_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_NEG_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_INCREMENT_NEG_2 = 0x50770;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_INCREMENT_NEG_2_IC_DAC_RAMP_INCREMENT_NEG = 0xffffff;
        constexpr   int IC_DAC_RAMP_INCREMENT_NEG_2_IC_DAC_RAMP_INCREMENT_NEG_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_INCREMENT_NEG_2_IC_DAC_RAMP_INCREMENT_NEG_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SCALE_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SCALE_2 = 0x50780;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SCALE_2_IC_DAC_SCALE = 0x1ffff;
        constexpr   int IC_DAC_SCALE_2_IC_DAC_SCALE_OFFSET = 0;
        constexpr   int IC_DAC_SCALE_2_IC_DAC_SCALE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_UP_DOWN_CHANGE_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_UP_DOWN_CHANGE_COUNT_2 = 0x50784;
        constexpr   XDB::REG_MASK_TYPE IC_UP_DOWN_CHANGE_COUNT_2_IC_UP_DOWN_CHANGE_COUNT = 0xff;
        constexpr   int IC_UP_DOWN_CHANGE_COUNT_2_IC_UP_DOWN_CHANGE_COUNT_OFFSET = 0;
        constexpr   int IC_UP_DOWN_CHANGE_COUNT_2_IC_UP_DOWN_CHANGE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_STATUS_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_STATUS_2 = 0x50788;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_STATUS_2_IC_DAC_STATUS = 0x1;
        constexpr   int IC_DAC_STATUS_2_IC_DAC_STATUS_OFFSET = 0;
        constexpr   int IC_DAC_STATUS_2_IC_DAC_STATUS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_PICO_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PICO_2 = 0x5078c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PICO_2_IC_DAC_PICO = 0xffffffff;
        constexpr   int IC_DAC_PICO_2_IC_DAC_PICO_OFFSET = 0;
        constexpr   int IC_DAC_PICO_2_IC_DAC_PICO_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAM_SIZE_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAM_SIZE_2 = 0x50790;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAM_SIZE_2_IC_DAC_RAM_SIZE = 0xffffffff;
        constexpr   int IC_DAC_RAM_SIZE_2_IC_DAC_RAM_SIZE_OFFSET = 0;
        constexpr   int IC_DAC_RAM_SIZE_2_IC_DAC_RAM_SIZE_RESET = 0x0;
      // End Module Analog
      // Begin Module Analog
        // Definitions for Analog_Analog::IC_DAC_TRIGGER_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_TRIGGER_CTRL_3 = 0x58060;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_SRC = 0x100;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_SRC_OFFSET = 8;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_MODE = 0x600;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_MODE_OFFSET = 9;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_LOOP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_DAC_TRIGGER_CTRL_3_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CTRL_3 = 0x581c4;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_PD = 0x1;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_PD_OFFSET = 0;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_SEL = 0x2;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_SEL_OFFSET = 1;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_LF_ENA = 0x4;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_LF_ENA_OFFSET = 2;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_LF_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_ARM = 0x8;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_ARM_OFFSET = 3;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_SAMPLE = 0x10;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_SAMPLE_OFFSET = 4;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_DIRECTION = 0x20;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_DIRECTION_OFFSET = 5;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_DIRECTION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_RAM = 0x40;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_RAM_OFFSET = 6;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_RAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_TYPE = 0x80;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_TYPE_OFFSET = 7;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_WAVE = 0x100;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_WAVE_OFFSET = 8;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_WAVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_RAM_CLK_RESET = 0x200;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_RAM_CLK_RESET_OFFSET = 9;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_RAM_CLK_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_DAC_CLK_RESET = 0x400;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_DAC_CLK_RESET_OFFSET = 10;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_DAC_CLK_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_3_IC_DAC_CTRL_UP_DN_MODE = 0x800;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_UP_DN_MODE_OFFSET = 11;
        constexpr   int IC_DAC_CTRL_3_IC_DAC_CTRL_UP_DN_MODE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_PMU_DAC_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE IC_AC_PMU_DAC_CTRL_3 = 0x581e0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE = 0x1;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_OFFSET = 0;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE = 0x2;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_OFFSET = 1;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE = 0x4;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_OFFSET = 2;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE = 0x8;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_OFFSET = 3;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE = 0x10;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_OFFSET = 4;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE = 0x20;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_OFFSET = 5;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_DDS = 0x40;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_DDS_OFFSET = 6;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_DDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE = 0x80;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_OFFSET = 7;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM = 0x100;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_OFFSET = 8;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER = 0xe00;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_OFFSET = 9;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE = 0x3000;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_OFFSET = 12;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM = 0x4000;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_OFFSET = 14;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_PD = 0x8000;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_OFFSET = 15;
        constexpr   int IC_AC_PMU_DAC_CTRL_3_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_LF_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE IC_AC_LF_CTRL_3 = 0x581e4;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_DDS = 0x1;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_DDS_OFFSET = 0;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_DDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_GND_SENSE = 0x2;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_GND_SENSE_OFFSET = 1;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_GND_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_DIFF = 0xc;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_DIFF_OFFSET = 2;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_DIFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_FILTER = 0x70;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_FILTER_OFFSET = 4;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_GND = 0x80;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_GND_OFFSET = 7;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_INPUT = 0x100;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_INPUT_OFFSET = 8;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_INPUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_RANGE = 0x600;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_RANGE_OFFSET = 9;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_LF_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_HF_SHDN = 0x800;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_HF_SHDN_OFFSET = 11;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_ADC_HF_SHDN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_GBS_CLK = 0x1000;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_GBS_CLK_OFFSET = 12;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_GBS_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_P = 0x2000;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_P_OFFSET = 13;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_N = 0x4000;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_N_OFFSET = 14;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_DAC_KELVIN_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_X1001 = 0x8000;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_X1001_OFFSET = 15;
        constexpr   int IC_AC_LF_CTRL_3_IC_AC_LF_CTRL_X1001_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_HF_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE IC_AC_HF_CTRL_3 = 0x58208;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_RANGE = 0xff;
        constexpr   int IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_RANGE_OFFSET = 0;
        constexpr   int IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_FILTER = 0x3c;
        constexpr   int IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_FILTER_OFFSET = 2;
        constexpr   int IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_ADC_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_RANGE = 0x300;
        constexpr   int IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_RANGE_OFFSET = 8;
        constexpr   int IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_FILTER = 0x3c00;
        constexpr   int IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_FILTER_OFFSET = 10;
        constexpr   int IC_AC_HF_CTRL_3_IC_AC_HF_CTRL_DAC_FILTER_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_LF_BASE_P_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_3 = 0x58340;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_3_IC_DAC_LF_BASE_P = 0xffff;
        constexpr   int IC_DAC_LF_BASE_P_3_IC_DAC_LF_BASE_P_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_3_IC_DAC_LF_BASE_P_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_LF_BASE_N_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_3 = 0x58344;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_3_IC_DAC_LF_BASE_N = 0xffff;
        constexpr   int IC_DAC_LF_BASE_N_3_IC_DAC_LF_BASE_N_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_3_IC_DAC_LF_BASE_N_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_HF_BASE_P_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_3 = 0x58348;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_3_IC_DAC_HF_BASE_P = 0xffff;
        constexpr   int IC_DAC_HF_BASE_P_3_IC_DAC_HF_BASE_P_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_3_IC_DAC_HF_BASE_P_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_HF_BASE_N_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_3 = 0x5834c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_3_IC_DAC_HF_BASE_N = 0xffff;
        constexpr   int IC_DAC_HF_BASE_N_3_IC_DAC_HF_BASE_N_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_3_IC_DAC_HF_BASE_N_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG1_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_CTRL_REG1_3 = 0x58404;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR2 = 0x7;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR2_OFFSET = 0;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR1 = 0x8;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR1_OFFSET = 3;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR3 = 0x10;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR3_OFFSET = 4;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_3_IC_ADC_AD7760_CTRL_REG1_FIR3_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG2_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_CTRL_REG2_3 = 0x58408;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_D1PD = 0x1;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_D1PD_OFFSET = 0;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_D1PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_BIT1 = 0x2;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_BIT1_OFFSET = 1;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_BIT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_LPWR = 0x4;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_LPWR_OFFSET = 2;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_LPWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_PD = 0x8;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_PD_OFFSET = 3;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_CDIV = 0x20;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_CDIV_OFFSET = 5;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_3_IC_ADC_AD7760_CTRL_REG2_CDIV_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_RESET_REG_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_RESET_REG_3 = 0x58418;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_RESET_ = 0x1;
        constexpr   int IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_RESET__OFFSET = 0;
        constexpr   int IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_RESET__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_SYNC = 0x2;
        constexpr   int IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_SYNC_OFFSET = 1;
        constexpr   int IC_ADC_AD7760_RESET_REG_3_IC_ADC_AD7760_RESET_REG_SYNC_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_LF_DIRECT_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_DIRECT_3 = 0x58420;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_DIRECT_3_IC_ADC_LF_DIRECT = 0xffffffff;
        constexpr   int IC_ADC_LF_DIRECT_3_IC_ADC_LF_DIRECT_OFFSET = 0;
        constexpr   int IC_ADC_LF_DIRECT_3_IC_ADC_LF_DIRECT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_HF_DIRECT_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_DIRECT_3 = 0x58480;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_DIRECT_3_IC_ADC_HF_DIRECT = 0xffff;
        constexpr   int IC_ADC_HF_DIRECT_3_IC_ADC_HF_DIRECT_OFFSET = 0;
        constexpr   int IC_ADC_HF_DIRECT_3_IC_ADC_HF_DIRECT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACCU_DATA_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACCU_DATA_LOW_3 = 0x58540;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACCU_DATA_LOW_3_IC_ADC_ACCU_DATA_LOW = 0xffffffff;
        constexpr   int IC_ADC_ACCU_DATA_LOW_3_IC_ADC_ACCU_DATA_LOW_OFFSET = 0;
        constexpr   int IC_ADC_ACCU_DATA_LOW_3_IC_ADC_ACCU_DATA_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACCU_DATA_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACCU_DATA_HIGH_3 = 0x58544;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACCU_DATA_HIGH_3_IC_ADC_ACCU_DATA_HIGH = 0xffff;
        constexpr   int IC_ADC_ACCU_DATA_HIGH_3_IC_ADC_ACCU_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_ACCU_DATA_HIGH_3_IC_ADC_ACCU_DATA_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP_MIN_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP_MIN_3 = 0x58548;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_DATA = 0x1ffffff;
        constexpr   int IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_DATA_OFFSET = 0;
        constexpr   int IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_HYST = 0xc000000;
        constexpr   int IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_HYST_OFFSET = 26;
        constexpr   int IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_LINES = 0xf0000000;
        constexpr   int IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_LINES_OFFSET = 28;
        constexpr   int IC_ADC_COMP_MIN_3_IC_ADC_COMP_MIN_LINES_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_MAX_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MAX_3 = 0x5854c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MAX_3_IC_ADC_MAX = 0x1ffffff;
        constexpr   int IC_ADC_MAX_3_IC_ADC_MAX_OFFSET = 0;
        constexpr   int IC_ADC_MAX_3_IC_ADC_MAX_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP1_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP1_LOW_3 = 0x58550;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP1_LOW_3_IC_ADC_COMP1_LOW = 0x1ffffff;
        constexpr   int IC_ADC_COMP1_LOW_3_IC_ADC_COMP1_LOW_OFFSET = 0;
        constexpr   int IC_ADC_COMP1_LOW_3_IC_ADC_COMP1_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP1_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP1_HIGH_3 = 0x58554;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP1_HIGH_3_IC_ADC_COMP1_HIGH = 0x1ffffff;
        constexpr   int IC_ADC_COMP1_HIGH_3_IC_ADC_COMP1_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_COMP1_HIGH_3_IC_ADC_COMP1_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP2_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP2_LOW_3 = 0x58558;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP2_LOW_3_IC_ADC_COMP2_LOW = 0x1ffffff;
        constexpr   int IC_ADC_COMP2_LOW_3_IC_ADC_COMP2_LOW_OFFSET = 0;
        constexpr   int IC_ADC_COMP2_LOW_3_IC_ADC_COMP2_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP2_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP2_HIGH_3 = 0x5855c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP2_HIGH_3_IC_ADC_COMP2_HIGH = 0x1ffffff;
        constexpr   int IC_ADC_COMP2_HIGH_3_IC_ADC_COMP2_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_COMP2_HIGH_3_IC_ADC_COMP2_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CTRL_3 = 0x58580;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_3_IC_ADC_CTRL_CLK_SEL = 0x2;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_CLK_SEL_OFFSET = 1;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_3_IC_ADC_CTRL_LF_ENA = 0x4;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_LF_ENA_OFFSET = 2;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_LF_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_3_IC_ADC_CTRL_ARM = 0x8;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_ARM_OFFSET = 3;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_3_IC_ADC_CTRL_SAMPLE = 0x10;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_SAMPLE_OFFSET = 4;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_3_IC_ADC_CTRL_RAM = 0x20;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_RAM_OFFSET = 5;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_RAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_3_IC_ADC_CTRL_LF_READY = 0x40;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_LF_READY_OFFSET = 6;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_LF_READY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_3_IC_ADC_CTRL_COMP1 = 0x80;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_COMP1_OFFSET = 7;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_COMP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_3_IC_ADC_CTRL_COMP2 = 0x100;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_COMP2_OFFSET = 8;
        constexpr   int IC_ADC_CTRL_3_IC_ADC_CTRL_COMP2_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SAMPLE_START_ADDR_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SAMPLE_START_ADDR_3 = 0x58584;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SAMPLE_START_ADDR_3_IC_ADC_SAMPLE_START_ADDR = 0x1fffff;
        constexpr   int IC_ADC_SAMPLE_START_ADDR_3_IC_ADC_SAMPLE_START_ADDR_OFFSET = 0;
        constexpr   int IC_ADC_SAMPLE_START_ADDR_3_IC_ADC_SAMPLE_START_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SAMPLE_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SAMPLE_COUNT_3 = 0x58588;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SAMPLE_COUNT_3_IC_ADC_SAMPLE_COUNT = 0xffffffff;
        constexpr   int IC_ADC_SAMPLE_COUNT_3_IC_ADC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_SAMPLE_COUNT_3_IC_ADC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_DECIMATION_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_DECIMATION_3 = 0x5858c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_DECIMATION_3_IC_ADC_DECIMATION = 0xffffffff;
        constexpr   int IC_ADC_DECIMATION_3_IC_ADC_DECIMATION_OFFSET = 0;
        constexpr   int IC_ADC_DECIMATION_3_IC_ADC_DECIMATION_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACTUAL_SAMPLE_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACTUAL_SAMPLE_COUNT_3 = 0x58590;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACTUAL_SAMPLE_COUNT_3_IC_ADC_ACTUAL_SAMPLE_COUNT = 0xffffffff;
        constexpr   int IC_ADC_ACTUAL_SAMPLE_COUNT_3_IC_ADC_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_ACTUAL_SAMPLE_COUNT_3_IC_ADC_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_RAM_SIZE_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_RAM_SIZE_3 = 0x58594;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_RAM_SIZE_3_IC_ADC_RAM_SIZE = 0xffffffff;
        constexpr   int IC_ADC_RAM_SIZE_3_IC_ADC_RAM_SIZE_OFFSET = 0;
        constexpr   int IC_ADC_RAM_SIZE_3_IC_ADC_RAM_SIZE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SEGMENT_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SEGMENT_COUNT_3 = 0x58598;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SEGMENT_COUNT_3_IC_ADC_SEGMENT_COUNT = 0xffff;
        constexpr   int IC_ADC_SEGMENT_COUNT_3_IC_ADC_SEGMENT_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_SEGMENT_COUNT_3_IC_ADC_SEGMENT_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_START_ADDR_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_START_ADDR_3 = 0x58740;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_START_ADDR_3_IC_DAC_SAMPLE_START_ADDR = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_START_ADDR_3_IC_DAC_SAMPLE_START_ADDR_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_START_ADDR_3_IC_DAC_SAMPLE_START_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_END_ADDR_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_END_ADDR_3 = 0x58744;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_END_ADDR_3_IC_DAC_SAMPLE_END_ADDR = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_END_ADDR_3_IC_DAC_SAMPLE_END_ADDR_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_END_ADDR_3_IC_DAC_SAMPLE_END_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_INCREMENT_POS_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_INCREMENT_POS_3 = 0x58748;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_INCREMENT_POS_3_IC_DAC_SAMPLE_INCREMENT_POS = 0xffffffff;
        constexpr   int IC_DAC_SAMPLE_INCREMENT_POS_3_IC_DAC_SAMPLE_INCREMENT_POS_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_INCREMENT_POS_3_IC_DAC_SAMPLE_INCREMENT_POS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_START_OFFSET_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_START_OFFSET_3 = 0x5874c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_START_OFFSET_3_IC_DAC_SAMPLE_START_OFFSET = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_START_OFFSET_3_IC_DAC_SAMPLE_START_OFFSET_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_START_OFFSET_3_IC_DAC_SAMPLE_START_OFFSET_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_COUNT_LOW_3 = 0x58750;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_LOW_3_IC_DAC_SAMPLE_COUNT_LOW = 0xffffffff;
        constexpr   int IC_DAC_SAMPLE_COUNT_LOW_3_IC_DAC_SAMPLE_COUNT_LOW_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_COUNT_LOW_3_IC_DAC_SAMPLE_COUNT_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_COUNT_HIGH_3 = 0x58754;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_COUNT = 0x1f;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_ENA = 0x20;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_ENA_OFFSET = 5;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_3_IC_DAC_SAMPLE_COUNT_HIGH_ENA_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_ACTUAL_SAMPLE_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_ACTUAL_SAMPLE_COUNT_3 = 0x58758;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_ACTUAL_SAMPLE_COUNT_3_IC_DAC_ACTUAL_SAMPLE_COUNT = 0x1fffff;
        constexpr   int IC_DAC_ACTUAL_SAMPLE_COUNT_3_IC_DAC_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_ACTUAL_SAMPLE_COUNT_3_IC_DAC_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_START_VALUE_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_START_VALUE_3 = 0x58760;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_START_VALUE_3_IC_DAC_RAMP_START_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_START_VALUE_3_IC_DAC_RAMP_START_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_START_VALUE_3_IC_DAC_RAMP_START_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_END_VALUE_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_END_VALUE_3 = 0x58764;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_END_VALUE_3_IC_DAC_RAMP_END_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_END_VALUE_3_IC_DAC_RAMP_END_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_END_VALUE_3_IC_DAC_RAMP_END_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_POS_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_INCREMENT_POS_3 = 0x58768;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_INCREMENT_POS_3_IC_DAC_RAMP_INCREMENT_POS = 0xffffff;
        constexpr   int IC_DAC_RAMP_INCREMENT_POS_3_IC_DAC_RAMP_INCREMENT_POS_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_INCREMENT_POS_3_IC_DAC_RAMP_INCREMENT_POS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_START_OFFSET_VALUE_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_START_OFFSET_VALUE_3 = 0x5876c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_START_OFFSET_VALUE_3_IC_DAC_RAMP_START_OFFSET_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_START_OFFSET_VALUE_3_IC_DAC_RAMP_START_OFFSET_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_START_OFFSET_VALUE_3_IC_DAC_RAMP_START_OFFSET_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_NEG_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_INCREMENT_NEG_3 = 0x58770;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_INCREMENT_NEG_3_IC_DAC_RAMP_INCREMENT_NEG = 0xffffff;
        constexpr   int IC_DAC_RAMP_INCREMENT_NEG_3_IC_DAC_RAMP_INCREMENT_NEG_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_INCREMENT_NEG_3_IC_DAC_RAMP_INCREMENT_NEG_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SCALE_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SCALE_3 = 0x58780;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SCALE_3_IC_DAC_SCALE = 0x1ffff;
        constexpr   int IC_DAC_SCALE_3_IC_DAC_SCALE_OFFSET = 0;
        constexpr   int IC_DAC_SCALE_3_IC_DAC_SCALE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_UP_DOWN_CHANGE_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_UP_DOWN_CHANGE_COUNT_3 = 0x58784;
        constexpr   XDB::REG_MASK_TYPE IC_UP_DOWN_CHANGE_COUNT_3_IC_UP_DOWN_CHANGE_COUNT = 0xff;
        constexpr   int IC_UP_DOWN_CHANGE_COUNT_3_IC_UP_DOWN_CHANGE_COUNT_OFFSET = 0;
        constexpr   int IC_UP_DOWN_CHANGE_COUNT_3_IC_UP_DOWN_CHANGE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_STATUS_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_STATUS_3 = 0x58788;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_STATUS_3_IC_DAC_STATUS = 0x1;
        constexpr   int IC_DAC_STATUS_3_IC_DAC_STATUS_OFFSET = 0;
        constexpr   int IC_DAC_STATUS_3_IC_DAC_STATUS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_PICO_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PICO_3 = 0x5878c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PICO_3_IC_DAC_PICO = 0xffffffff;
        constexpr   int IC_DAC_PICO_3_IC_DAC_PICO_OFFSET = 0;
        constexpr   int IC_DAC_PICO_3_IC_DAC_PICO_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAM_SIZE_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAM_SIZE_3 = 0x58790;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAM_SIZE_3_IC_DAC_RAM_SIZE = 0xffffffff;
        constexpr   int IC_DAC_RAM_SIZE_3_IC_DAC_RAM_SIZE_OFFSET = 0;
        constexpr   int IC_DAC_RAM_SIZE_3_IC_DAC_RAM_SIZE_RESET = 0x0;
      // End Module Analog
      // Begin Module Cal
        // Definitions for Cal_Cal::IC_TESTLOADS_SPI
        constexpr  XDB::REG_ADDR_TYPE IC_TESTLOADS_SPI = 0x40048;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_RESETN = 0x1;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_RESETN_OFFSET = 0;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_RESETN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_CLK = 0x2;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_CLK_OFFSET = 1;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDI = 0x4;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDI_OFFSET = 2;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDO = 0x8;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDO_OFFSET = 3;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDO_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_LF_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_GAIN_CAL = 0x40800;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_GAIN_CAL_IC_ADC_LF_GAIN_CAL = 0xfffff;
        constexpr   int IC_ADC_LF_GAIN_CAL_IC_ADC_LF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_LF_GAIN_CAL_IC_ADC_LF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_LF_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_OFFSET_CAL = 0x40900;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_OFFSET_CAL_IC_ADC_LF_OFFSET_CAL = 0xfffff;
        constexpr   int IC_ADC_LF_OFFSET_CAL_IC_ADC_LF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_LF_OFFSET_CAL_IC_ADC_LF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_HF_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_GAIN_CAL = 0x40a00;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_GAIN_CAL_IC_ADC_HF_GAIN_CAL = 0x1fff;
        constexpr   int IC_ADC_HF_GAIN_CAL_IC_ADC_HF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_HF_GAIN_CAL_IC_ADC_HF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_HF_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_OFFSET_CAL = 0x40a80;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_OFFSET_CAL_IC_ADC_HF_OFFSET_CAL = 0x1fff;
        constexpr   int IC_ADC_HF_OFFSET_CAL_IC_ADC_HF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_HF_OFFSET_CAL_IC_ADC_HF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_GAIN_CAL = 0x40b00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_GAIN_CAL_IC_DAC_LF_GAIN_CAL = 0x3ffff;
        constexpr   int IC_DAC_LF_GAIN_CAL_IC_DAC_LF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_GAIN_CAL_IC_DAC_LF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_OFFSET_CAL = 0x40b80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_OFFSET_CAL_IC_DAC_LF_OFFSET_CAL = 0xfffff;
        constexpr   int IC_DAC_LF_OFFSET_CAL_IC_DAC_LF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_OFFSET_CAL_IC_DAC_LF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_GAIN_CAL = 0x40c00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_GAIN_CAL_IC_DAC_HF_GAIN_CAL = 0xfff;
        constexpr   int IC_DAC_HF_GAIN_CAL_IC_DAC_HF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_GAIN_CAL_IC_DAC_HF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_OFFSET_CAL = 0x40c40;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_OFFSET_CAL_IC_DAC_HF_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_OFFSET_CAL_IC_DAC_HF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_OFFSET_CAL_IC_DAC_HF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_PMU_MEAS_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_MEAS_GAIN_CAL = 0x40c80;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_MEAS_GAIN_CAL_IC_ADC_PMU_MEAS_GAIN_CAL = 0xfff;
        constexpr   int IC_ADC_PMU_MEAS_GAIN_CAL_IC_ADC_PMU_MEAS_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_PMU_MEAS_GAIN_CAL_IC_ADC_PMU_MEAS_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_PMU_MEAS_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_MEAS_OFFSET_CAL = 0x40ca0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_MEAS_OFFSET_CAL_IC_ADC_PMU_MEAS_OFFSET_CAL = 0xfff;
        constexpr   int IC_ADC_PMU_MEAS_OFFSET_CAL_IC_ADC_PMU_MEAS_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_PMU_MEAS_OFFSET_CAL_IC_ADC_PMU_MEAS_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_PMU_MEAS_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_MEAS_GAIN_CAL = 0x40cc0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_MEAS_GAIN_CAL_IC_DAC_PMU_MEAS_GAIN_CAL = 0xfff;
        constexpr   int IC_DAC_PMU_MEAS_GAIN_CAL_IC_DAC_PMU_MEAS_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_PMU_MEAS_GAIN_CAL_IC_DAC_PMU_MEAS_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_PMU_MEAS_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_MEAS_OFFSET_CAL = 0x40ce0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_MEAS_OFFSET_CAL_IC_DAC_PMU_MEAS_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_PMU_MEAS_OFFSET_CAL_IC_DAC_PMU_MEAS_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_PMU_MEAS_OFFSET_CAL_IC_DAC_PMU_MEAS_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_PMU_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_GAIN_CAL = 0x40d00;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_GAIN_CAL_IC_PMU_GAIN_CAL = 0xfff;
        constexpr   int IC_PMU_GAIN_CAL_IC_PMU_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_PMU_GAIN_CAL_IC_PMU_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_PMU_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_OFFSET_CAL = 0x40d40;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_OFFSET_CAL_IC_PMU_OFFSET_CAL = 0xfff;
        constexpr   int IC_PMU_OFFSET_CAL_IC_PMU_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_PMU_OFFSET_CAL_IC_PMU_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_N_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_OFFSET_CAL = 0x40d80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_OFFSET_CAL_IC_DAC_HF_BASE_N_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_BASE_N_OFFSET_CAL_IC_DAC_HF_BASE_N_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_OFFSET_CAL_IC_DAC_HF_BASE_N_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_P_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_OFFSET_CAL = 0x40dc0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_OFFSET_CAL_IC_DAC_HF_BASE_P_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_BASE_P_OFFSET_CAL_IC_DAC_HF_BASE_P_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_OFFSET_CAL_IC_DAC_HF_BASE_P_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_N_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_OFFSET_CAL = 0x40e00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_OFFSET_CAL_IC_DAC_LF_BASE_N_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_LF_BASE_N_OFFSET_CAL_IC_DAC_LF_BASE_N_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_OFFSET_CAL_IC_DAC_LF_BASE_N_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_P_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_OFFSET_CAL = 0x40e80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_OFFSET_CAL_IC_DAC_LF_BASE_P_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_LF_BASE_P_OFFSET_CAL_IC_DAC_LF_BASE_P_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_OFFSET_CAL_IC_DAC_LF_BASE_P_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_N_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_GAIN_CAL = 0x40f00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_GAIN_CAL_IC_DAC_HF_BASE_N_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_HF_BASE_N_GAIN_CAL_IC_DAC_HF_BASE_N_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_GAIN_CAL_IC_DAC_HF_BASE_N_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_P_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_GAIN_CAL = 0x40f04;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_GAIN_CAL_IC_DAC_HF_BASE_P_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_HF_BASE_P_GAIN_CAL_IC_DAC_HF_BASE_P_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_GAIN_CAL_IC_DAC_HF_BASE_P_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_N_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_GAIN_CAL = 0x40f08;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_GAIN_CAL_IC_DAC_LF_BASE_N_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_LF_BASE_N_GAIN_CAL_IC_DAC_LF_BASE_N_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_GAIN_CAL_IC_DAC_LF_BASE_N_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_P_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_GAIN_CAL = 0x40f0c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_GAIN_CAL_IC_DAC_LF_BASE_P_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_LF_BASE_P_GAIN_CAL_IC_DAC_LF_BASE_P_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_GAIN_CAL_IC_DAC_LF_BASE_P_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_IDELAY
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_IDELAY = 0x40f80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE0 = 0x3f;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT0 = 0x40;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT0_OFFSET = 6;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN0 = 0x80;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN0_OFFSET = 7;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE1 = 0x3f00;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT1 = 0x4000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT1_OFFSET = 14;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN1 = 0x8000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN1_OFFSET = 15;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT2 = 0x400000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT2_OFFSET = 22;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN2 = 0x800000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN2_OFFSET = 23;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT3 = 0x40000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT3_OFFSET = 30;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN3 = 0x80000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN3_OFFSET = 31;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN3_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_PIPE_SEL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_PIPE_SEL = 0x40fa4;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL0 = 0x3;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL0_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE0 = 0x4;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL1 = 0x18;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL1_OFFSET = 3;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE1 = 0x20;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL2 = 0xc0;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL2_OFFSET = 6;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE2 = 0x100;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL3 = 0x600;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL3_OFFSET = 9;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE3 = 0x800;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL4 = 0x3000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL4_OFFSET = 12;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE4 = 0x4000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL5 = 0x18000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL5_OFFSET = 15;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE5 = 0x20000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL6 = 0xc0000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL6_OFFSET = 18;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE6 = 0x100000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL7 = 0x600000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL7_OFFSET = 21;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE7 = 0x800000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL8 = 0x3000000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL8_OFFSET = 24;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_CSR = 0x40fbc;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE = 0x1;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_BUSY = 0x4;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_BUSY_OFFSET = 2;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_BUSY_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_IDELAY
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_IDELAY = 0x40fc0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE0 = 0x3f;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT0 = 0x40;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT0_OFFSET = 6;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN0 = 0x80;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN0_OFFSET = 7;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE1 = 0x3f00;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT1 = 0x4000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT1_OFFSET = 14;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN1 = 0x8000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN1_OFFSET = 15;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT2 = 0x400000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT2_OFFSET = 22;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN2 = 0x800000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN2_OFFSET = 23;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT3 = 0x40000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT3_OFFSET = 30;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN3 = 0x80000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN3_OFFSET = 31;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN3_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_PIPE_SEL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_PIPE_SEL = 0x40fe4;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL0 = 0x3;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE0 = 0x4;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL1 = 0x18;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL1_OFFSET = 3;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE1 = 0x20;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL2 = 0xc0;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL2_OFFSET = 6;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE2 = 0x100;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL3 = 0x600;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL3_OFFSET = 9;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE3 = 0x800;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL4 = 0x3000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL4_OFFSET = 12;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE4 = 0x4000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL5 = 0x18000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL5_OFFSET = 15;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE5 = 0x20000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL6 = 0xc0000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL6_OFFSET = 18;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE6 = 0x100000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL7 = 0x600000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL7_OFFSET = 21;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE7 = 0x800000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL8 = 0x3000000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL8_OFFSET = 24;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_CSR = 0x40ffc;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE = 0x1;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_BUSY = 0x4;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_BUSY_OFFSET = 2;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_BUSY_RESET = 0x0;
      // End Module Cal
      // Begin Module Cal
        // Definitions for Cal_Cal::IC_TESTLOADS_SPI_1
        constexpr  XDB::REG_ADDR_TYPE IC_TESTLOADS_SPI_1 = 0x48048;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_RESETN = 0x1;
        constexpr   int IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_RESETN_OFFSET = 0;
        constexpr   int IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_RESETN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_CLK = 0x2;
        constexpr   int IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_CLK_OFFSET = 1;
        constexpr   int IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDI = 0x4;
        constexpr   int IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDI_OFFSET = 2;
        constexpr   int IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDO = 0x8;
        constexpr   int IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDO_OFFSET = 3;
        constexpr   int IC_TESTLOADS_SPI_1_IC_TESTLOADS_SPI_SDO_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_LF_GAIN_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_GAIN_CAL_1 = 0x48800;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_GAIN_CAL_1_IC_ADC_LF_GAIN_CAL = 0xfffff;
        constexpr   int IC_ADC_LF_GAIN_CAL_1_IC_ADC_LF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_LF_GAIN_CAL_1_IC_ADC_LF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_LF_OFFSET_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_OFFSET_CAL_1 = 0x48900;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_OFFSET_CAL_1_IC_ADC_LF_OFFSET_CAL = 0xfffff;
        constexpr   int IC_ADC_LF_OFFSET_CAL_1_IC_ADC_LF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_LF_OFFSET_CAL_1_IC_ADC_LF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_HF_GAIN_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_GAIN_CAL_1 = 0x48a00;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_GAIN_CAL_1_IC_ADC_HF_GAIN_CAL = 0x1fff;
        constexpr   int IC_ADC_HF_GAIN_CAL_1_IC_ADC_HF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_HF_GAIN_CAL_1_IC_ADC_HF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_HF_OFFSET_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_OFFSET_CAL_1 = 0x48a80;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_OFFSET_CAL_1_IC_ADC_HF_OFFSET_CAL = 0x1fff;
        constexpr   int IC_ADC_HF_OFFSET_CAL_1_IC_ADC_HF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_HF_OFFSET_CAL_1_IC_ADC_HF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_GAIN_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_GAIN_CAL_1 = 0x48b00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_GAIN_CAL_1_IC_DAC_LF_GAIN_CAL = 0x3ffff;
        constexpr   int IC_DAC_LF_GAIN_CAL_1_IC_DAC_LF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_GAIN_CAL_1_IC_DAC_LF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_OFFSET_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_OFFSET_CAL_1 = 0x48b80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_OFFSET_CAL_1_IC_DAC_LF_OFFSET_CAL = 0xfffff;
        constexpr   int IC_DAC_LF_OFFSET_CAL_1_IC_DAC_LF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_OFFSET_CAL_1_IC_DAC_LF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_GAIN_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_GAIN_CAL_1 = 0x48c00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_GAIN_CAL_1_IC_DAC_HF_GAIN_CAL = 0xfff;
        constexpr   int IC_DAC_HF_GAIN_CAL_1_IC_DAC_HF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_GAIN_CAL_1_IC_DAC_HF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_OFFSET_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_OFFSET_CAL_1 = 0x48c40;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_OFFSET_CAL_1_IC_DAC_HF_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_OFFSET_CAL_1_IC_DAC_HF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_OFFSET_CAL_1_IC_DAC_HF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_PMU_MEAS_GAIN_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_MEAS_GAIN_CAL_1 = 0x48c80;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_MEAS_GAIN_CAL_1_IC_ADC_PMU_MEAS_GAIN_CAL = 0xfff;
        constexpr   int IC_ADC_PMU_MEAS_GAIN_CAL_1_IC_ADC_PMU_MEAS_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_PMU_MEAS_GAIN_CAL_1_IC_ADC_PMU_MEAS_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_PMU_MEAS_OFFSET_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_MEAS_OFFSET_CAL_1 = 0x48ca0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_MEAS_OFFSET_CAL_1_IC_ADC_PMU_MEAS_OFFSET_CAL = 0xfff;
        constexpr   int IC_ADC_PMU_MEAS_OFFSET_CAL_1_IC_ADC_PMU_MEAS_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_PMU_MEAS_OFFSET_CAL_1_IC_ADC_PMU_MEAS_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_PMU_MEAS_GAIN_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_MEAS_GAIN_CAL_1 = 0x48cc0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_MEAS_GAIN_CAL_1_IC_DAC_PMU_MEAS_GAIN_CAL = 0xfff;
        constexpr   int IC_DAC_PMU_MEAS_GAIN_CAL_1_IC_DAC_PMU_MEAS_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_PMU_MEAS_GAIN_CAL_1_IC_DAC_PMU_MEAS_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_PMU_MEAS_OFFSET_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_MEAS_OFFSET_CAL_1 = 0x48ce0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_MEAS_OFFSET_CAL_1_IC_DAC_PMU_MEAS_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_PMU_MEAS_OFFSET_CAL_1_IC_DAC_PMU_MEAS_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_PMU_MEAS_OFFSET_CAL_1_IC_DAC_PMU_MEAS_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_PMU_GAIN_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_GAIN_CAL_1 = 0x48d00;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_GAIN_CAL_1_IC_PMU_GAIN_CAL = 0xfff;
        constexpr   int IC_PMU_GAIN_CAL_1_IC_PMU_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_PMU_GAIN_CAL_1_IC_PMU_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_PMU_OFFSET_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_OFFSET_CAL_1 = 0x48d40;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_OFFSET_CAL_1_IC_PMU_OFFSET_CAL = 0xfff;
        constexpr   int IC_PMU_OFFSET_CAL_1_IC_PMU_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_PMU_OFFSET_CAL_1_IC_PMU_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_N_OFFSET_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_OFFSET_CAL_1 = 0x48d80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_OFFSET_CAL_1_IC_DAC_HF_BASE_N_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_BASE_N_OFFSET_CAL_1_IC_DAC_HF_BASE_N_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_OFFSET_CAL_1_IC_DAC_HF_BASE_N_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_P_OFFSET_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_OFFSET_CAL_1 = 0x48dc0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_OFFSET_CAL_1_IC_DAC_HF_BASE_P_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_BASE_P_OFFSET_CAL_1_IC_DAC_HF_BASE_P_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_OFFSET_CAL_1_IC_DAC_HF_BASE_P_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_N_OFFSET_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_OFFSET_CAL_1 = 0x48e00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_OFFSET_CAL_1_IC_DAC_LF_BASE_N_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_LF_BASE_N_OFFSET_CAL_1_IC_DAC_LF_BASE_N_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_OFFSET_CAL_1_IC_DAC_LF_BASE_N_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_P_OFFSET_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_OFFSET_CAL_1 = 0x48e80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_OFFSET_CAL_1_IC_DAC_LF_BASE_P_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_LF_BASE_P_OFFSET_CAL_1_IC_DAC_LF_BASE_P_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_OFFSET_CAL_1_IC_DAC_LF_BASE_P_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_N_GAIN_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_GAIN_CAL_1 = 0x48f00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_GAIN_CAL_1_IC_DAC_HF_BASE_N_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_HF_BASE_N_GAIN_CAL_1_IC_DAC_HF_BASE_N_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_GAIN_CAL_1_IC_DAC_HF_BASE_N_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_P_GAIN_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_GAIN_CAL_1 = 0x48f04;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_GAIN_CAL_1_IC_DAC_HF_BASE_P_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_HF_BASE_P_GAIN_CAL_1_IC_DAC_HF_BASE_P_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_GAIN_CAL_1_IC_DAC_HF_BASE_P_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_N_GAIN_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_GAIN_CAL_1 = 0x48f08;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_GAIN_CAL_1_IC_DAC_LF_BASE_N_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_LF_BASE_N_GAIN_CAL_1_IC_DAC_LF_BASE_N_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_GAIN_CAL_1_IC_DAC_LF_BASE_N_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_P_GAIN_CAL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_GAIN_CAL_1 = 0x48f0c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_GAIN_CAL_1_IC_DAC_LF_BASE_P_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_LF_BASE_P_GAIN_CAL_1_IC_DAC_LF_BASE_P_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_GAIN_CAL_1_IC_DAC_LF_BASE_P_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_IDELAY_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_IDELAY_1 = 0x48f80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE0 = 0x3f;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT0 = 0x40;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT0_OFFSET = 6;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN0 = 0x80;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN0_OFFSET = 7;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE1 = 0x3f00;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT1 = 0x4000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT1_OFFSET = 14;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN1 = 0x8000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN1_OFFSET = 15;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT2 = 0x400000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT2_OFFSET = 22;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN2 = 0x800000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN2_OFFSET = 23;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT3 = 0x40000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT3_OFFSET = 30;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_DEFAULT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN3 = 0x80000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN3_OFFSET = 31;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_1_IC_DAC_RAM_IDELAY_WR_EN3_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_PIPE_SEL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1 = 0x48fa4;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL0 = 0x3;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL0_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE0 = 0x4;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL1 = 0x18;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL1_OFFSET = 3;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE1 = 0x20;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL2 = 0xc0;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL2_OFFSET = 6;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE2 = 0x100;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL3 = 0x600;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL3_OFFSET = 9;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE3 = 0x800;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL4 = 0x3000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL4_OFFSET = 12;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE4 = 0x4000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL5 = 0x18000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL5_OFFSET = 15;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE5 = 0x20000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL6 = 0xc0000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL6_OFFSET = 18;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE6 = 0x100000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL7 = 0x600000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL7_OFFSET = 21;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE7 = 0x800000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL8 = 0x3000000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL8_OFFSET = 24;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_1_IC_DAC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_CSR_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_CSR_1 = 0x48fbc;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE = 0x1;
        constexpr   int IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2;
        constexpr   int IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1;
        constexpr   int IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_BUSY = 0x4;
        constexpr   int IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_BUSY_OFFSET = 2;
        constexpr   int IC_DAC_CAL_RAM_CSR_1_IC_DAC_CAL_RAM_CSR_BUSY_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_IDELAY_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_IDELAY_1 = 0x48fc0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE0 = 0x3f;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT0 = 0x40;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT0_OFFSET = 6;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN0 = 0x80;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN0_OFFSET = 7;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE1 = 0x3f00;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT1 = 0x4000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT1_OFFSET = 14;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN1 = 0x8000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN1_OFFSET = 15;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT2 = 0x400000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT2_OFFSET = 22;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN2 = 0x800000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN2_OFFSET = 23;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT3 = 0x40000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT3_OFFSET = 30;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_DEFAULT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN3 = 0x80000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN3_OFFSET = 31;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_1_IC_ADC_RAM_IDELAY_WR_EN3_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_PIPE_SEL_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1 = 0x48fe4;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL0 = 0x3;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE0 = 0x4;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL1 = 0x18;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL1_OFFSET = 3;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE1 = 0x20;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL2 = 0xc0;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL2_OFFSET = 6;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE2 = 0x100;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL3 = 0x600;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL3_OFFSET = 9;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE3 = 0x800;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL4 = 0x3000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL4_OFFSET = 12;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE4 = 0x4000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL5 = 0x18000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL5_OFFSET = 15;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE5 = 0x20000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL6 = 0xc0000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL6_OFFSET = 18;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE6 = 0x100000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL7 = 0x600000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL7_OFFSET = 21;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE7 = 0x800000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL8 = 0x3000000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL8_OFFSET = 24;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_1_IC_ADC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_CSR_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_CSR_1 = 0x48ffc;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE = 0x1;
        constexpr   int IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2;
        constexpr   int IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1;
        constexpr   int IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_BUSY = 0x4;
        constexpr   int IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_BUSY_OFFSET = 2;
        constexpr   int IC_ADC_CAL_RAM_CSR_1_IC_ADC_CAL_RAM_CSR_BUSY_RESET = 0x0;
      // End Module Cal
      // Begin Module Cal
        // Definitions for Cal_Cal::IC_TESTLOADS_SPI_2
        constexpr  XDB::REG_ADDR_TYPE IC_TESTLOADS_SPI_2 = 0x50048;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_RESETN = 0x1;
        constexpr   int IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_RESETN_OFFSET = 0;
        constexpr   int IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_RESETN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_CLK = 0x2;
        constexpr   int IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_CLK_OFFSET = 1;
        constexpr   int IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDI = 0x4;
        constexpr   int IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDI_OFFSET = 2;
        constexpr   int IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDO = 0x8;
        constexpr   int IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDO_OFFSET = 3;
        constexpr   int IC_TESTLOADS_SPI_2_IC_TESTLOADS_SPI_SDO_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_LF_GAIN_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_GAIN_CAL_2 = 0x50800;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_GAIN_CAL_2_IC_ADC_LF_GAIN_CAL = 0xfffff;
        constexpr   int IC_ADC_LF_GAIN_CAL_2_IC_ADC_LF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_LF_GAIN_CAL_2_IC_ADC_LF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_LF_OFFSET_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_OFFSET_CAL_2 = 0x50900;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_OFFSET_CAL_2_IC_ADC_LF_OFFSET_CAL = 0xfffff;
        constexpr   int IC_ADC_LF_OFFSET_CAL_2_IC_ADC_LF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_LF_OFFSET_CAL_2_IC_ADC_LF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_HF_GAIN_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_GAIN_CAL_2 = 0x50a00;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_GAIN_CAL_2_IC_ADC_HF_GAIN_CAL = 0x1fff;
        constexpr   int IC_ADC_HF_GAIN_CAL_2_IC_ADC_HF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_HF_GAIN_CAL_2_IC_ADC_HF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_HF_OFFSET_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_OFFSET_CAL_2 = 0x50a80;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_OFFSET_CAL_2_IC_ADC_HF_OFFSET_CAL = 0x1fff;
        constexpr   int IC_ADC_HF_OFFSET_CAL_2_IC_ADC_HF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_HF_OFFSET_CAL_2_IC_ADC_HF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_GAIN_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_GAIN_CAL_2 = 0x50b00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_GAIN_CAL_2_IC_DAC_LF_GAIN_CAL = 0x3ffff;
        constexpr   int IC_DAC_LF_GAIN_CAL_2_IC_DAC_LF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_GAIN_CAL_2_IC_DAC_LF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_OFFSET_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_OFFSET_CAL_2 = 0x50b80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_OFFSET_CAL_2_IC_DAC_LF_OFFSET_CAL = 0xfffff;
        constexpr   int IC_DAC_LF_OFFSET_CAL_2_IC_DAC_LF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_OFFSET_CAL_2_IC_DAC_LF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_GAIN_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_GAIN_CAL_2 = 0x50c00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_GAIN_CAL_2_IC_DAC_HF_GAIN_CAL = 0xfff;
        constexpr   int IC_DAC_HF_GAIN_CAL_2_IC_DAC_HF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_GAIN_CAL_2_IC_DAC_HF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_OFFSET_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_OFFSET_CAL_2 = 0x50c40;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_OFFSET_CAL_2_IC_DAC_HF_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_OFFSET_CAL_2_IC_DAC_HF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_OFFSET_CAL_2_IC_DAC_HF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_PMU_MEAS_GAIN_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_MEAS_GAIN_CAL_2 = 0x50c80;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_MEAS_GAIN_CAL_2_IC_ADC_PMU_MEAS_GAIN_CAL = 0xfff;
        constexpr   int IC_ADC_PMU_MEAS_GAIN_CAL_2_IC_ADC_PMU_MEAS_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_PMU_MEAS_GAIN_CAL_2_IC_ADC_PMU_MEAS_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_PMU_MEAS_OFFSET_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_MEAS_OFFSET_CAL_2 = 0x50ca0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_MEAS_OFFSET_CAL_2_IC_ADC_PMU_MEAS_OFFSET_CAL = 0xfff;
        constexpr   int IC_ADC_PMU_MEAS_OFFSET_CAL_2_IC_ADC_PMU_MEAS_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_PMU_MEAS_OFFSET_CAL_2_IC_ADC_PMU_MEAS_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_PMU_MEAS_GAIN_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_MEAS_GAIN_CAL_2 = 0x50cc0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_MEAS_GAIN_CAL_2_IC_DAC_PMU_MEAS_GAIN_CAL = 0xfff;
        constexpr   int IC_DAC_PMU_MEAS_GAIN_CAL_2_IC_DAC_PMU_MEAS_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_PMU_MEAS_GAIN_CAL_2_IC_DAC_PMU_MEAS_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_PMU_MEAS_OFFSET_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_MEAS_OFFSET_CAL_2 = 0x50ce0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_MEAS_OFFSET_CAL_2_IC_DAC_PMU_MEAS_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_PMU_MEAS_OFFSET_CAL_2_IC_DAC_PMU_MEAS_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_PMU_MEAS_OFFSET_CAL_2_IC_DAC_PMU_MEAS_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_PMU_GAIN_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_GAIN_CAL_2 = 0x50d00;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_GAIN_CAL_2_IC_PMU_GAIN_CAL = 0xfff;
        constexpr   int IC_PMU_GAIN_CAL_2_IC_PMU_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_PMU_GAIN_CAL_2_IC_PMU_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_PMU_OFFSET_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_OFFSET_CAL_2 = 0x50d40;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_OFFSET_CAL_2_IC_PMU_OFFSET_CAL = 0xfff;
        constexpr   int IC_PMU_OFFSET_CAL_2_IC_PMU_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_PMU_OFFSET_CAL_2_IC_PMU_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_N_OFFSET_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_OFFSET_CAL_2 = 0x50d80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_OFFSET_CAL_2_IC_DAC_HF_BASE_N_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_BASE_N_OFFSET_CAL_2_IC_DAC_HF_BASE_N_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_OFFSET_CAL_2_IC_DAC_HF_BASE_N_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_P_OFFSET_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_OFFSET_CAL_2 = 0x50dc0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_OFFSET_CAL_2_IC_DAC_HF_BASE_P_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_BASE_P_OFFSET_CAL_2_IC_DAC_HF_BASE_P_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_OFFSET_CAL_2_IC_DAC_HF_BASE_P_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_N_OFFSET_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_OFFSET_CAL_2 = 0x50e00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_OFFSET_CAL_2_IC_DAC_LF_BASE_N_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_LF_BASE_N_OFFSET_CAL_2_IC_DAC_LF_BASE_N_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_OFFSET_CAL_2_IC_DAC_LF_BASE_N_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_P_OFFSET_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_OFFSET_CAL_2 = 0x50e80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_OFFSET_CAL_2_IC_DAC_LF_BASE_P_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_LF_BASE_P_OFFSET_CAL_2_IC_DAC_LF_BASE_P_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_OFFSET_CAL_2_IC_DAC_LF_BASE_P_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_N_GAIN_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_GAIN_CAL_2 = 0x50f00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_GAIN_CAL_2_IC_DAC_HF_BASE_N_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_HF_BASE_N_GAIN_CAL_2_IC_DAC_HF_BASE_N_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_GAIN_CAL_2_IC_DAC_HF_BASE_N_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_P_GAIN_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_GAIN_CAL_2 = 0x50f04;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_GAIN_CAL_2_IC_DAC_HF_BASE_P_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_HF_BASE_P_GAIN_CAL_2_IC_DAC_HF_BASE_P_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_GAIN_CAL_2_IC_DAC_HF_BASE_P_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_N_GAIN_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_GAIN_CAL_2 = 0x50f08;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_GAIN_CAL_2_IC_DAC_LF_BASE_N_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_LF_BASE_N_GAIN_CAL_2_IC_DAC_LF_BASE_N_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_GAIN_CAL_2_IC_DAC_LF_BASE_N_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_P_GAIN_CAL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_GAIN_CAL_2 = 0x50f0c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_GAIN_CAL_2_IC_DAC_LF_BASE_P_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_LF_BASE_P_GAIN_CAL_2_IC_DAC_LF_BASE_P_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_GAIN_CAL_2_IC_DAC_LF_BASE_P_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_IDELAY_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_IDELAY_2 = 0x50f80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE0 = 0x3f;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT0 = 0x40;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT0_OFFSET = 6;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN0 = 0x80;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN0_OFFSET = 7;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE1 = 0x3f00;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT1 = 0x4000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT1_OFFSET = 14;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN1 = 0x8000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN1_OFFSET = 15;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT2 = 0x400000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT2_OFFSET = 22;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN2 = 0x800000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN2_OFFSET = 23;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT3 = 0x40000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT3_OFFSET = 30;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_DEFAULT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN3 = 0x80000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN3_OFFSET = 31;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_2_IC_DAC_RAM_IDELAY_WR_EN3_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_PIPE_SEL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2 = 0x50fa4;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL0 = 0x3;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL0_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE0 = 0x4;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL1 = 0x18;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL1_OFFSET = 3;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE1 = 0x20;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL2 = 0xc0;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL2_OFFSET = 6;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE2 = 0x100;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL3 = 0x600;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL3_OFFSET = 9;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE3 = 0x800;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL4 = 0x3000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL4_OFFSET = 12;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE4 = 0x4000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL5 = 0x18000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL5_OFFSET = 15;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE5 = 0x20000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL6 = 0xc0000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL6_OFFSET = 18;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE6 = 0x100000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL7 = 0x600000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL7_OFFSET = 21;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE7 = 0x800000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL8 = 0x3000000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL8_OFFSET = 24;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_2_IC_DAC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_CSR_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_CSR_2 = 0x50fbc;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE = 0x1;
        constexpr   int IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2;
        constexpr   int IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1;
        constexpr   int IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_BUSY = 0x4;
        constexpr   int IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_BUSY_OFFSET = 2;
        constexpr   int IC_DAC_CAL_RAM_CSR_2_IC_DAC_CAL_RAM_CSR_BUSY_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_IDELAY_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_IDELAY_2 = 0x50fc0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE0 = 0x3f;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT0 = 0x40;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT0_OFFSET = 6;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN0 = 0x80;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN0_OFFSET = 7;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE1 = 0x3f00;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT1 = 0x4000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT1_OFFSET = 14;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN1 = 0x8000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN1_OFFSET = 15;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT2 = 0x400000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT2_OFFSET = 22;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN2 = 0x800000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN2_OFFSET = 23;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT3 = 0x40000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT3_OFFSET = 30;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_DEFAULT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN3 = 0x80000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN3_OFFSET = 31;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_2_IC_ADC_RAM_IDELAY_WR_EN3_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_PIPE_SEL_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2 = 0x50fe4;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL0 = 0x3;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE0 = 0x4;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL1 = 0x18;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL1_OFFSET = 3;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE1 = 0x20;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL2 = 0xc0;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL2_OFFSET = 6;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE2 = 0x100;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL3 = 0x600;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL3_OFFSET = 9;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE3 = 0x800;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL4 = 0x3000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL4_OFFSET = 12;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE4 = 0x4000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL5 = 0x18000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL5_OFFSET = 15;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE5 = 0x20000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL6 = 0xc0000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL6_OFFSET = 18;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE6 = 0x100000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL7 = 0x600000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL7_OFFSET = 21;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE7 = 0x800000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL8 = 0x3000000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL8_OFFSET = 24;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_2_IC_ADC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_CSR_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_CSR_2 = 0x50ffc;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE = 0x1;
        constexpr   int IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2;
        constexpr   int IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1;
        constexpr   int IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_BUSY = 0x4;
        constexpr   int IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_BUSY_OFFSET = 2;
        constexpr   int IC_ADC_CAL_RAM_CSR_2_IC_ADC_CAL_RAM_CSR_BUSY_RESET = 0x0;
      // End Module Cal
      // Begin Module Cal
        // Definitions for Cal_Cal::IC_TESTLOADS_SPI_3
        constexpr  XDB::REG_ADDR_TYPE IC_TESTLOADS_SPI_3 = 0x58048;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_RESETN = 0x1;
        constexpr   int IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_RESETN_OFFSET = 0;
        constexpr   int IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_RESETN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_CLK = 0x2;
        constexpr   int IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_CLK_OFFSET = 1;
        constexpr   int IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDI = 0x4;
        constexpr   int IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDI_OFFSET = 2;
        constexpr   int IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDO = 0x8;
        constexpr   int IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDO_OFFSET = 3;
        constexpr   int IC_TESTLOADS_SPI_3_IC_TESTLOADS_SPI_SDO_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_LF_GAIN_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_GAIN_CAL_3 = 0x58800;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_GAIN_CAL_3_IC_ADC_LF_GAIN_CAL = 0xfffff;
        constexpr   int IC_ADC_LF_GAIN_CAL_3_IC_ADC_LF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_LF_GAIN_CAL_3_IC_ADC_LF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_LF_OFFSET_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_OFFSET_CAL_3 = 0x58900;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_OFFSET_CAL_3_IC_ADC_LF_OFFSET_CAL = 0xfffff;
        constexpr   int IC_ADC_LF_OFFSET_CAL_3_IC_ADC_LF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_LF_OFFSET_CAL_3_IC_ADC_LF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_HF_GAIN_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_GAIN_CAL_3 = 0x58a00;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_GAIN_CAL_3_IC_ADC_HF_GAIN_CAL = 0x1fff;
        constexpr   int IC_ADC_HF_GAIN_CAL_3_IC_ADC_HF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_HF_GAIN_CAL_3_IC_ADC_HF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_HF_OFFSET_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_OFFSET_CAL_3 = 0x58a80;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_OFFSET_CAL_3_IC_ADC_HF_OFFSET_CAL = 0x1fff;
        constexpr   int IC_ADC_HF_OFFSET_CAL_3_IC_ADC_HF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_HF_OFFSET_CAL_3_IC_ADC_HF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_GAIN_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_GAIN_CAL_3 = 0x58b00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_GAIN_CAL_3_IC_DAC_LF_GAIN_CAL = 0x3ffff;
        constexpr   int IC_DAC_LF_GAIN_CAL_3_IC_DAC_LF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_GAIN_CAL_3_IC_DAC_LF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_OFFSET_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_OFFSET_CAL_3 = 0x58b80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_OFFSET_CAL_3_IC_DAC_LF_OFFSET_CAL = 0xfffff;
        constexpr   int IC_DAC_LF_OFFSET_CAL_3_IC_DAC_LF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_OFFSET_CAL_3_IC_DAC_LF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_GAIN_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_GAIN_CAL_3 = 0x58c00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_GAIN_CAL_3_IC_DAC_HF_GAIN_CAL = 0xfff;
        constexpr   int IC_DAC_HF_GAIN_CAL_3_IC_DAC_HF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_GAIN_CAL_3_IC_DAC_HF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_OFFSET_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_OFFSET_CAL_3 = 0x58c40;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_OFFSET_CAL_3_IC_DAC_HF_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_OFFSET_CAL_3_IC_DAC_HF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_OFFSET_CAL_3_IC_DAC_HF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_PMU_MEAS_GAIN_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_MEAS_GAIN_CAL_3 = 0x58c80;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_MEAS_GAIN_CAL_3_IC_ADC_PMU_MEAS_GAIN_CAL = 0xfff;
        constexpr   int IC_ADC_PMU_MEAS_GAIN_CAL_3_IC_ADC_PMU_MEAS_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_PMU_MEAS_GAIN_CAL_3_IC_ADC_PMU_MEAS_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_PMU_MEAS_OFFSET_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_MEAS_OFFSET_CAL_3 = 0x58ca0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_MEAS_OFFSET_CAL_3_IC_ADC_PMU_MEAS_OFFSET_CAL = 0xfff;
        constexpr   int IC_ADC_PMU_MEAS_OFFSET_CAL_3_IC_ADC_PMU_MEAS_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_PMU_MEAS_OFFSET_CAL_3_IC_ADC_PMU_MEAS_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_PMU_MEAS_GAIN_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_MEAS_GAIN_CAL_3 = 0x58cc0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_MEAS_GAIN_CAL_3_IC_DAC_PMU_MEAS_GAIN_CAL = 0xfff;
        constexpr   int IC_DAC_PMU_MEAS_GAIN_CAL_3_IC_DAC_PMU_MEAS_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_PMU_MEAS_GAIN_CAL_3_IC_DAC_PMU_MEAS_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_PMU_MEAS_OFFSET_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_MEAS_OFFSET_CAL_3 = 0x58ce0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_MEAS_OFFSET_CAL_3_IC_DAC_PMU_MEAS_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_PMU_MEAS_OFFSET_CAL_3_IC_DAC_PMU_MEAS_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_PMU_MEAS_OFFSET_CAL_3_IC_DAC_PMU_MEAS_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_PMU_GAIN_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_GAIN_CAL_3 = 0x58d00;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_GAIN_CAL_3_IC_PMU_GAIN_CAL = 0xfff;
        constexpr   int IC_PMU_GAIN_CAL_3_IC_PMU_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_PMU_GAIN_CAL_3_IC_PMU_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_PMU_OFFSET_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_OFFSET_CAL_3 = 0x58d40;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_OFFSET_CAL_3_IC_PMU_OFFSET_CAL = 0xfff;
        constexpr   int IC_PMU_OFFSET_CAL_3_IC_PMU_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_PMU_OFFSET_CAL_3_IC_PMU_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_N_OFFSET_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_OFFSET_CAL_3 = 0x58d80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_OFFSET_CAL_3_IC_DAC_HF_BASE_N_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_BASE_N_OFFSET_CAL_3_IC_DAC_HF_BASE_N_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_OFFSET_CAL_3_IC_DAC_HF_BASE_N_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_P_OFFSET_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_OFFSET_CAL_3 = 0x58dc0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_OFFSET_CAL_3_IC_DAC_HF_BASE_P_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_BASE_P_OFFSET_CAL_3_IC_DAC_HF_BASE_P_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_OFFSET_CAL_3_IC_DAC_HF_BASE_P_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_N_OFFSET_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_OFFSET_CAL_3 = 0x58e00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_OFFSET_CAL_3_IC_DAC_LF_BASE_N_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_LF_BASE_N_OFFSET_CAL_3_IC_DAC_LF_BASE_N_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_OFFSET_CAL_3_IC_DAC_LF_BASE_N_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_P_OFFSET_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_OFFSET_CAL_3 = 0x58e80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_OFFSET_CAL_3_IC_DAC_LF_BASE_P_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_LF_BASE_P_OFFSET_CAL_3_IC_DAC_LF_BASE_P_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_OFFSET_CAL_3_IC_DAC_LF_BASE_P_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_N_GAIN_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_GAIN_CAL_3 = 0x58f00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_GAIN_CAL_3_IC_DAC_HF_BASE_N_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_HF_BASE_N_GAIN_CAL_3_IC_DAC_HF_BASE_N_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_GAIN_CAL_3_IC_DAC_HF_BASE_N_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_P_GAIN_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_GAIN_CAL_3 = 0x58f04;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_GAIN_CAL_3_IC_DAC_HF_BASE_P_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_HF_BASE_P_GAIN_CAL_3_IC_DAC_HF_BASE_P_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_GAIN_CAL_3_IC_DAC_HF_BASE_P_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_N_GAIN_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_GAIN_CAL_3 = 0x58f08;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_GAIN_CAL_3_IC_DAC_LF_BASE_N_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_LF_BASE_N_GAIN_CAL_3_IC_DAC_LF_BASE_N_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_GAIN_CAL_3_IC_DAC_LF_BASE_N_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_P_GAIN_CAL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_GAIN_CAL_3 = 0x58f0c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_GAIN_CAL_3_IC_DAC_LF_BASE_P_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_LF_BASE_P_GAIN_CAL_3_IC_DAC_LF_BASE_P_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_GAIN_CAL_3_IC_DAC_LF_BASE_P_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_IDELAY_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_IDELAY_3 = 0x58f80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE0 = 0x3f;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT0 = 0x40;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT0_OFFSET = 6;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN0 = 0x80;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN0_OFFSET = 7;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE1 = 0x3f00;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT1 = 0x4000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT1_OFFSET = 14;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN1 = 0x8000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN1_OFFSET = 15;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT2 = 0x400000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT2_OFFSET = 22;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN2 = 0x800000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN2_OFFSET = 23;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT3 = 0x40000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT3_OFFSET = 30;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_DEFAULT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN3 = 0x80000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN3_OFFSET = 31;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_3_IC_DAC_RAM_IDELAY_WR_EN3_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_PIPE_SEL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3 = 0x58fa4;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL0 = 0x3;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL0_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE0 = 0x4;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL1 = 0x18;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL1_OFFSET = 3;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE1 = 0x20;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL2 = 0xc0;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL2_OFFSET = 6;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE2 = 0x100;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL3 = 0x600;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL3_OFFSET = 9;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE3 = 0x800;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL4 = 0x3000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL4_OFFSET = 12;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE4 = 0x4000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL5 = 0x18000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL5_OFFSET = 15;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE5 = 0x20000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL6 = 0xc0000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL6_OFFSET = 18;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE6 = 0x100000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL7 = 0x600000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL7_OFFSET = 21;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE7 = 0x800000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL8 = 0x3000000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL8_OFFSET = 24;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_3_IC_DAC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_CSR_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_CSR_3 = 0x58fbc;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE = 0x1;
        constexpr   int IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2;
        constexpr   int IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1;
        constexpr   int IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_BUSY = 0x4;
        constexpr   int IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_BUSY_OFFSET = 2;
        constexpr   int IC_DAC_CAL_RAM_CSR_3_IC_DAC_CAL_RAM_CSR_BUSY_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_IDELAY_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_IDELAY_3 = 0x58fc0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE0 = 0x3f;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT0 = 0x40;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT0_OFFSET = 6;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN0 = 0x80;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN0_OFFSET = 7;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE1 = 0x3f00;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT1 = 0x4000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT1_OFFSET = 14;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN1 = 0x8000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN1_OFFSET = 15;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT2 = 0x400000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT2_OFFSET = 22;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN2 = 0x800000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN2_OFFSET = 23;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT3 = 0x40000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT3_OFFSET = 30;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_DEFAULT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN3 = 0x80000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN3_OFFSET = 31;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_3_IC_ADC_RAM_IDELAY_WR_EN3_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_PIPE_SEL_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3 = 0x58fe4;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL0 = 0x3;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE0 = 0x4;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL1 = 0x18;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL1_OFFSET = 3;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE1 = 0x20;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL2 = 0xc0;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL2_OFFSET = 6;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE2 = 0x100;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL3 = 0x600;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL3_OFFSET = 9;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE3 = 0x800;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL4 = 0x3000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL4_OFFSET = 12;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE4 = 0x4000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL5 = 0x18000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL5_OFFSET = 15;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE5 = 0x20000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL6 = 0xc0000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL6_OFFSET = 18;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE6 = 0x100000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL7 = 0x600000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL7_OFFSET = 21;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE7 = 0x800000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL8 = 0x3000000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL8_OFFSET = 24;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_3_IC_ADC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_CSR_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_CSR_3 = 0x58ffc;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE = 0x1;
        constexpr   int IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2;
        constexpr   int IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1;
        constexpr   int IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_BUSY = 0x4;
        constexpr   int IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_BUSY_OFFSET = 2;
        constexpr   int IC_ADC_CAL_RAM_CSR_3_IC_ADC_CAL_RAM_CSR_BUSY_RESET = 0x0;
      // End Module Cal
      // Begin Module Clock
        // Definitions for Clock_Clock::IC_CLK_ENA
        constexpr  XDB::REG_ADDR_TYPE IC_CLK_ENA = 0x40220;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_ADC_HF = 0x1;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_ADC_HF_OFFSET = 0;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_ADC_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_ADC_LF = 0x2;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_ADC_LF_OFFSET = 1;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_ADC_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_DAC_HF = 0x4;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_DAC_HF_OFFSET = 2;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_DAC_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_DAC_LF = 0x8;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_DAC_LF_OFFSET = 3;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_DAC_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_GBS_SEL = 0x10;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_GBS_SEL_OFFSET = 4;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_GBS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_GBS = 0x20;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_GBS_OFFSET = 5;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_GBS_RESET = 0x0;
        // Definitions for Clock_Clock::IC_CLK_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_CLK_CTRL = 0x40224;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_DAC_LD = 0x1;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_LD_OFFSET = 0;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_DAC_ENA = 0x2;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_ENA_OFFSET = 1;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_DAC_MGT_PWR_DOWN = 0x4;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_OFFSET = 2;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_GGS_LD = 0x10;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_LD_OFFSET = 4;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_GGS_ENA = 0x20;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_ENA_OFFSET = 5;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_GGS_MGT_PWR_DOWN = 0x40;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_OFFSET = 6;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_ADC_LD = 0x100;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_LD_OFFSET = 8;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_ADC_ENA = 0x200;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_ENA_OFFSET = 9;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_ADC_MGT_PWR_DOWN = 0x400;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_OFFSET = 10;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_HIGH_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HIGH_CNT = 0x40240;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HIGH_CNT_IC_DAC_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_DAC_HIGH_CNT_IC_DAC_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_DAC_HIGH_CNT_IC_DAC_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_LOW_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LOW_CNT = 0x40244;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LOW_CNT_IC_DAC_LOW_CNT = 0x1ffffff;
        constexpr   int IC_DAC_LOW_CNT_IC_DAC_LOW_CNT_OFFSET = 0;
        constexpr   int IC_DAC_LOW_CNT_IC_DAC_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_CLK_START_PHASE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CLK_START_PHASE = 0x4024c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CLK_START_PHASE_IC_DAC_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_DAC_CLK_START_PHASE_IC_DAC_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_DAC_CLK_START_PHASE_IC_DAC_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_HIGH_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HIGH_CNT = 0x40260;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HIGH_CNT_IC_ADC_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_ADC_HIGH_CNT_IC_ADC_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_ADC_HIGH_CNT_IC_ADC_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_LOW_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LOW_CNT = 0x40264;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LOW_CNT_IC_ADC_LOW_CNT = 0x1ffffff;
        constexpr   int IC_ADC_LOW_CNT_IC_ADC_LOW_CNT_OFFSET = 0;
        constexpr   int IC_ADC_LOW_CNT_IC_ADC_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_CLK_START_PHASE
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CLK_START_PHASE = 0x4026c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CLK_START_PHASE_IC_ADC_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_ADC_CLK_START_PHASE_IC_ADC_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_ADC_CLK_START_PHASE_IC_ADC_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_HIGH_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_HIGH_CNT = 0x40270;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_HIGH_CNT_IC_GGS_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_GGS_HIGH_CNT_IC_GGS_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_GGS_HIGH_CNT_IC_GGS_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_LOW_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_LOW_CNT = 0x40274;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_LOW_CNT_IC_GGS_LOW_CNT = 0x1ffffff;
        constexpr   int IC_GGS_LOW_CNT_IC_GGS_LOW_CNT_OFFSET = 0;
        constexpr   int IC_GGS_LOW_CNT_IC_GGS_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_CLK_START_PHASE
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_CLK_START_PHASE = 0x4027c;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_CLK_START_PHASE_IC_GGS_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_GGS_CLK_START_PHASE_IC_GGS_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_GGS_CLK_START_PHASE_IC_GGS_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_CLK = 0x40380;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_CLK_IC_MEAS_ADC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_CLK_IC_MEAS_ADC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_CLK_IC_MEAS_ADC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_CLK = 0x40384;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_CLK_IC_MEAS_DAC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_CLK_IC_MEAS_DAC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_CLK_IC_MEAS_DAC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_PAR_CLK = 0x40388;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_PAR_CLK_IC_MEAS_ADC_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_PAR_CLK_IC_MEAS_ADC_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_PAR_CLK_IC_MEAS_ADC_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_PAR_CLK = 0x4038c;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_PAR_CLK_IC_MEAS_DAC_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_PAR_CLK_IC_MEAS_DAC_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_PAR_CLK_IC_MEAS_DAC_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_RAM_DATA_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_RAM_DATA_CLK = 0x40390;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_RAM_DATA_CLK_IC_MEAS_DAC_RAM_DATA_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_RAM_DATA_CLK_IC_MEAS_DAC_RAM_DATA_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_RAM_DATA_CLK_IC_MEAS_DAC_RAM_DATA_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DCM_DAC_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DCM_DAC_CLK = 0x40394;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DCM_DAC_CLK_IC_MEAS_DCM_DAC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DCM_DAC_CLK_IC_MEAS_DCM_DAC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DCM_DAC_CLK_IC_MEAS_DCM_DAC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_RAM_DATA_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_RAM_DATA_CLK = 0x40398;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_RAM_DATA_CLK_IC_MEAS_ADC_RAM_DATA_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_RAM_DATA_CLK_IC_MEAS_ADC_RAM_DATA_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_RAM_DATA_CLK_IC_MEAS_ADC_RAM_DATA_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DATA_TX_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_TX_PAR_CLK = 0x403a0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_TX_PAR_CLK_IC_MEAS_DATA_TX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DATA_TX_PAR_CLK_IC_MEAS_DATA_TX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_TX_PAR_CLK_IC_MEAS_DATA_TX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DATA_RX_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_RX_PAR_CLK = 0x403a4;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_RX_PAR_CLK_IC_MEAS_DATA_RX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DATA_RX_PAR_CLK_IC_MEAS_DATA_RX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_RX_PAR_CLK_IC_MEAS_DATA_RX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_TRIGGER_TX_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TRIGGER_TX_PAR_CLK = 0x403a8;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TRIGGER_TX_PAR_CLK_IC_MEAS_TRIGGER_TX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_TRIGGER_TX_PAR_CLK_IC_MEAS_TRIGGER_TX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_TRIGGER_TX_PAR_CLK_IC_MEAS_TRIGGER_TX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_TRIGGER_RX_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TRIGGER_RX_PAR_CLK = 0x403ac;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TRIGGER_RX_PAR_CLK_IC_MEAS_TRIGGER_RX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_TRIGGER_RX_PAR_CLK_IC_MEAS_TRIGGER_RX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_TRIGGER_RX_PAR_CLK_IC_MEAS_TRIGGER_RX_PAR_CLK_RESET = 0x0;
      // End Module Clock
      // Begin Module Clock
        // Definitions for Clock_Clock::IC_CLK_ENA_1
        constexpr  XDB::REG_ADDR_TYPE IC_CLK_ENA_1 = 0x48220;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_1_IC_CLK_ENA_ADC_HF = 0x1;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_ADC_HF_OFFSET = 0;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_ADC_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_1_IC_CLK_ENA_ADC_LF = 0x2;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_ADC_LF_OFFSET = 1;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_ADC_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_1_IC_CLK_ENA_DAC_HF = 0x4;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_DAC_HF_OFFSET = 2;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_DAC_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_1_IC_CLK_ENA_DAC_LF = 0x8;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_DAC_LF_OFFSET = 3;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_DAC_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_1_IC_CLK_ENA_GBS_SEL = 0x10;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_GBS_SEL_OFFSET = 4;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_GBS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_1_IC_CLK_ENA_GBS = 0x20;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_GBS_OFFSET = 5;
        constexpr   int IC_CLK_ENA_1_IC_CLK_ENA_GBS_RESET = 0x0;
        // Definitions for Clock_Clock::IC_CLK_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_CLK_CTRL_1 = 0x48224;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_LD = 0x1;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_LD_OFFSET = 0;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_ENA = 0x2;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_ENA_OFFSET = 1;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_MGT_PWR_DOWN = 0x4;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_OFFSET = 2;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_LD = 0x10;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_LD_OFFSET = 4;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_ENA = 0x20;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_ENA_OFFSET = 5;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_MGT_PWR_DOWN = 0x40;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_OFFSET = 6;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_LD = 0x100;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_LD_OFFSET = 8;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_ENA = 0x200;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_ENA_OFFSET = 9;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_MGT_PWR_DOWN = 0x400;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_OFFSET = 10;
        constexpr   int IC_CLK_CTRL_1_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_HIGH_CNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HIGH_CNT_1 = 0x48240;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HIGH_CNT_1_IC_DAC_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_DAC_HIGH_CNT_1_IC_DAC_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_DAC_HIGH_CNT_1_IC_DAC_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_LOW_CNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LOW_CNT_1 = 0x48244;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LOW_CNT_1_IC_DAC_LOW_CNT = 0x1ffffff;
        constexpr   int IC_DAC_LOW_CNT_1_IC_DAC_LOW_CNT_OFFSET = 0;
        constexpr   int IC_DAC_LOW_CNT_1_IC_DAC_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_CLK_START_PHASE_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CLK_START_PHASE_1 = 0x4824c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CLK_START_PHASE_1_IC_DAC_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_DAC_CLK_START_PHASE_1_IC_DAC_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_DAC_CLK_START_PHASE_1_IC_DAC_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_HIGH_CNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HIGH_CNT_1 = 0x48260;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HIGH_CNT_1_IC_ADC_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_ADC_HIGH_CNT_1_IC_ADC_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_ADC_HIGH_CNT_1_IC_ADC_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_LOW_CNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LOW_CNT_1 = 0x48264;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LOW_CNT_1_IC_ADC_LOW_CNT = 0x1ffffff;
        constexpr   int IC_ADC_LOW_CNT_1_IC_ADC_LOW_CNT_OFFSET = 0;
        constexpr   int IC_ADC_LOW_CNT_1_IC_ADC_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_CLK_START_PHASE_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CLK_START_PHASE_1 = 0x4826c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CLK_START_PHASE_1_IC_ADC_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_ADC_CLK_START_PHASE_1_IC_ADC_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_ADC_CLK_START_PHASE_1_IC_ADC_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_HIGH_CNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_HIGH_CNT_1 = 0x48270;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_HIGH_CNT_1_IC_GGS_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_GGS_HIGH_CNT_1_IC_GGS_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_GGS_HIGH_CNT_1_IC_GGS_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_LOW_CNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_LOW_CNT_1 = 0x48274;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_LOW_CNT_1_IC_GGS_LOW_CNT = 0x1ffffff;
        constexpr   int IC_GGS_LOW_CNT_1_IC_GGS_LOW_CNT_OFFSET = 0;
        constexpr   int IC_GGS_LOW_CNT_1_IC_GGS_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_CLK_START_PHASE_1
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_CLK_START_PHASE_1 = 0x4827c;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_CLK_START_PHASE_1_IC_GGS_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_GGS_CLK_START_PHASE_1_IC_GGS_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_GGS_CLK_START_PHASE_1_IC_GGS_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_CLK_1
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_CLK_1 = 0x48380;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_CLK_1_IC_MEAS_ADC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_CLK_1_IC_MEAS_ADC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_CLK_1_IC_MEAS_ADC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_CLK_1
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_CLK_1 = 0x48384;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_CLK_1_IC_MEAS_DAC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_CLK_1_IC_MEAS_DAC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_CLK_1_IC_MEAS_DAC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_PAR_CLK_1
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_PAR_CLK_1 = 0x48388;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_PAR_CLK_1_IC_MEAS_ADC_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_PAR_CLK_1_IC_MEAS_ADC_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_PAR_CLK_1_IC_MEAS_ADC_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_PAR_CLK_1
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_PAR_CLK_1 = 0x4838c;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_PAR_CLK_1_IC_MEAS_DAC_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_PAR_CLK_1_IC_MEAS_DAC_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_PAR_CLK_1_IC_MEAS_DAC_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_RAM_DATA_CLK_1
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_RAM_DATA_CLK_1 = 0x48390;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_RAM_DATA_CLK_1_IC_MEAS_DAC_RAM_DATA_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_RAM_DATA_CLK_1_IC_MEAS_DAC_RAM_DATA_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_RAM_DATA_CLK_1_IC_MEAS_DAC_RAM_DATA_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DCM_DAC_CLK_1
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DCM_DAC_CLK_1 = 0x48394;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DCM_DAC_CLK_1_IC_MEAS_DCM_DAC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DCM_DAC_CLK_1_IC_MEAS_DCM_DAC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DCM_DAC_CLK_1_IC_MEAS_DCM_DAC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_RAM_DATA_CLK_1
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_RAM_DATA_CLK_1 = 0x48398;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_RAM_DATA_CLK_1_IC_MEAS_ADC_RAM_DATA_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_RAM_DATA_CLK_1_IC_MEAS_ADC_RAM_DATA_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_RAM_DATA_CLK_1_IC_MEAS_ADC_RAM_DATA_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DATA_TX_PAR_CLK_1
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_TX_PAR_CLK_1 = 0x483a0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_TX_PAR_CLK_1_IC_MEAS_DATA_TX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DATA_TX_PAR_CLK_1_IC_MEAS_DATA_TX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_TX_PAR_CLK_1_IC_MEAS_DATA_TX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DATA_RX_PAR_CLK_1
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_RX_PAR_CLK_1 = 0x483a4;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_RX_PAR_CLK_1_IC_MEAS_DATA_RX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DATA_RX_PAR_CLK_1_IC_MEAS_DATA_RX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_RX_PAR_CLK_1_IC_MEAS_DATA_RX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_TRIGGER_TX_PAR_CLK_1
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TRIGGER_TX_PAR_CLK_1 = 0x483a8;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TRIGGER_TX_PAR_CLK_1_IC_MEAS_TRIGGER_TX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_TRIGGER_TX_PAR_CLK_1_IC_MEAS_TRIGGER_TX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_TRIGGER_TX_PAR_CLK_1_IC_MEAS_TRIGGER_TX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_TRIGGER_RX_PAR_CLK_1
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TRIGGER_RX_PAR_CLK_1 = 0x483ac;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TRIGGER_RX_PAR_CLK_1_IC_MEAS_TRIGGER_RX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_TRIGGER_RX_PAR_CLK_1_IC_MEAS_TRIGGER_RX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_TRIGGER_RX_PAR_CLK_1_IC_MEAS_TRIGGER_RX_PAR_CLK_RESET = 0x0;
      // End Module Clock
      // Begin Module Clock
        // Definitions for Clock_Clock::IC_CLK_ENA_2
        constexpr  XDB::REG_ADDR_TYPE IC_CLK_ENA_2 = 0x50220;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_2_IC_CLK_ENA_ADC_HF = 0x1;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_ADC_HF_OFFSET = 0;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_ADC_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_2_IC_CLK_ENA_ADC_LF = 0x2;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_ADC_LF_OFFSET = 1;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_ADC_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_2_IC_CLK_ENA_DAC_HF = 0x4;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_DAC_HF_OFFSET = 2;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_DAC_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_2_IC_CLK_ENA_DAC_LF = 0x8;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_DAC_LF_OFFSET = 3;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_DAC_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_2_IC_CLK_ENA_GBS_SEL = 0x10;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_GBS_SEL_OFFSET = 4;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_GBS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_2_IC_CLK_ENA_GBS = 0x20;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_GBS_OFFSET = 5;
        constexpr   int IC_CLK_ENA_2_IC_CLK_ENA_GBS_RESET = 0x0;
        // Definitions for Clock_Clock::IC_CLK_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE IC_CLK_CTRL_2 = 0x50224;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_LD = 0x1;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_LD_OFFSET = 0;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_ENA = 0x2;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_ENA_OFFSET = 1;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_MGT_PWR_DOWN = 0x4;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_OFFSET = 2;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_LD = 0x10;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_LD_OFFSET = 4;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_ENA = 0x20;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_ENA_OFFSET = 5;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_MGT_PWR_DOWN = 0x40;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_OFFSET = 6;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_LD = 0x100;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_LD_OFFSET = 8;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_ENA = 0x200;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_ENA_OFFSET = 9;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_MGT_PWR_DOWN = 0x400;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_OFFSET = 10;
        constexpr   int IC_CLK_CTRL_2_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_HIGH_CNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HIGH_CNT_2 = 0x50240;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HIGH_CNT_2_IC_DAC_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_DAC_HIGH_CNT_2_IC_DAC_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_DAC_HIGH_CNT_2_IC_DAC_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_LOW_CNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LOW_CNT_2 = 0x50244;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LOW_CNT_2_IC_DAC_LOW_CNT = 0x1ffffff;
        constexpr   int IC_DAC_LOW_CNT_2_IC_DAC_LOW_CNT_OFFSET = 0;
        constexpr   int IC_DAC_LOW_CNT_2_IC_DAC_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_CLK_START_PHASE_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CLK_START_PHASE_2 = 0x5024c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CLK_START_PHASE_2_IC_DAC_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_DAC_CLK_START_PHASE_2_IC_DAC_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_DAC_CLK_START_PHASE_2_IC_DAC_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_HIGH_CNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HIGH_CNT_2 = 0x50260;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HIGH_CNT_2_IC_ADC_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_ADC_HIGH_CNT_2_IC_ADC_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_ADC_HIGH_CNT_2_IC_ADC_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_LOW_CNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LOW_CNT_2 = 0x50264;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LOW_CNT_2_IC_ADC_LOW_CNT = 0x1ffffff;
        constexpr   int IC_ADC_LOW_CNT_2_IC_ADC_LOW_CNT_OFFSET = 0;
        constexpr   int IC_ADC_LOW_CNT_2_IC_ADC_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_CLK_START_PHASE_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CLK_START_PHASE_2 = 0x5026c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CLK_START_PHASE_2_IC_ADC_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_ADC_CLK_START_PHASE_2_IC_ADC_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_ADC_CLK_START_PHASE_2_IC_ADC_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_HIGH_CNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_HIGH_CNT_2 = 0x50270;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_HIGH_CNT_2_IC_GGS_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_GGS_HIGH_CNT_2_IC_GGS_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_GGS_HIGH_CNT_2_IC_GGS_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_LOW_CNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_LOW_CNT_2 = 0x50274;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_LOW_CNT_2_IC_GGS_LOW_CNT = 0x1ffffff;
        constexpr   int IC_GGS_LOW_CNT_2_IC_GGS_LOW_CNT_OFFSET = 0;
        constexpr   int IC_GGS_LOW_CNT_2_IC_GGS_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_CLK_START_PHASE_2
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_CLK_START_PHASE_2 = 0x5027c;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_CLK_START_PHASE_2_IC_GGS_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_GGS_CLK_START_PHASE_2_IC_GGS_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_GGS_CLK_START_PHASE_2_IC_GGS_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_CLK_2
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_CLK_2 = 0x50380;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_CLK_2_IC_MEAS_ADC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_CLK_2_IC_MEAS_ADC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_CLK_2_IC_MEAS_ADC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_CLK_2
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_CLK_2 = 0x50384;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_CLK_2_IC_MEAS_DAC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_CLK_2_IC_MEAS_DAC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_CLK_2_IC_MEAS_DAC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_PAR_CLK_2
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_PAR_CLK_2 = 0x50388;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_PAR_CLK_2_IC_MEAS_ADC_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_PAR_CLK_2_IC_MEAS_ADC_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_PAR_CLK_2_IC_MEAS_ADC_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_PAR_CLK_2
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_PAR_CLK_2 = 0x5038c;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_PAR_CLK_2_IC_MEAS_DAC_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_PAR_CLK_2_IC_MEAS_DAC_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_PAR_CLK_2_IC_MEAS_DAC_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_RAM_DATA_CLK_2
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_RAM_DATA_CLK_2 = 0x50390;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_RAM_DATA_CLK_2_IC_MEAS_DAC_RAM_DATA_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_RAM_DATA_CLK_2_IC_MEAS_DAC_RAM_DATA_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_RAM_DATA_CLK_2_IC_MEAS_DAC_RAM_DATA_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DCM_DAC_CLK_2
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DCM_DAC_CLK_2 = 0x50394;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DCM_DAC_CLK_2_IC_MEAS_DCM_DAC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DCM_DAC_CLK_2_IC_MEAS_DCM_DAC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DCM_DAC_CLK_2_IC_MEAS_DCM_DAC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_RAM_DATA_CLK_2
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_RAM_DATA_CLK_2 = 0x50398;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_RAM_DATA_CLK_2_IC_MEAS_ADC_RAM_DATA_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_RAM_DATA_CLK_2_IC_MEAS_ADC_RAM_DATA_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_RAM_DATA_CLK_2_IC_MEAS_ADC_RAM_DATA_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DATA_TX_PAR_CLK_2
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_TX_PAR_CLK_2 = 0x503a0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_TX_PAR_CLK_2_IC_MEAS_DATA_TX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DATA_TX_PAR_CLK_2_IC_MEAS_DATA_TX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_TX_PAR_CLK_2_IC_MEAS_DATA_TX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DATA_RX_PAR_CLK_2
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_RX_PAR_CLK_2 = 0x503a4;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_RX_PAR_CLK_2_IC_MEAS_DATA_RX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DATA_RX_PAR_CLK_2_IC_MEAS_DATA_RX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_RX_PAR_CLK_2_IC_MEAS_DATA_RX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_TRIGGER_TX_PAR_CLK_2
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TRIGGER_TX_PAR_CLK_2 = 0x503a8;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TRIGGER_TX_PAR_CLK_2_IC_MEAS_TRIGGER_TX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_TRIGGER_TX_PAR_CLK_2_IC_MEAS_TRIGGER_TX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_TRIGGER_TX_PAR_CLK_2_IC_MEAS_TRIGGER_TX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_TRIGGER_RX_PAR_CLK_2
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TRIGGER_RX_PAR_CLK_2 = 0x503ac;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TRIGGER_RX_PAR_CLK_2_IC_MEAS_TRIGGER_RX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_TRIGGER_RX_PAR_CLK_2_IC_MEAS_TRIGGER_RX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_TRIGGER_RX_PAR_CLK_2_IC_MEAS_TRIGGER_RX_PAR_CLK_RESET = 0x0;
      // End Module Clock
      // Begin Module Clock
        // Definitions for Clock_Clock::IC_CLK_ENA_3
        constexpr  XDB::REG_ADDR_TYPE IC_CLK_ENA_3 = 0x58220;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_3_IC_CLK_ENA_ADC_HF = 0x1;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_ADC_HF_OFFSET = 0;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_ADC_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_3_IC_CLK_ENA_ADC_LF = 0x2;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_ADC_LF_OFFSET = 1;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_ADC_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_3_IC_CLK_ENA_DAC_HF = 0x4;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_DAC_HF_OFFSET = 2;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_DAC_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_3_IC_CLK_ENA_DAC_LF = 0x8;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_DAC_LF_OFFSET = 3;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_DAC_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_3_IC_CLK_ENA_GBS_SEL = 0x10;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_GBS_SEL_OFFSET = 4;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_GBS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_3_IC_CLK_ENA_GBS = 0x20;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_GBS_OFFSET = 5;
        constexpr   int IC_CLK_ENA_3_IC_CLK_ENA_GBS_RESET = 0x0;
        // Definitions for Clock_Clock::IC_CLK_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE IC_CLK_CTRL_3 = 0x58224;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_LD = 0x1;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_LD_OFFSET = 0;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_ENA = 0x2;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_ENA_OFFSET = 1;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_MGT_PWR_DOWN = 0x4;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_OFFSET = 2;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_LD = 0x10;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_LD_OFFSET = 4;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_ENA = 0x20;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_ENA_OFFSET = 5;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_MGT_PWR_DOWN = 0x40;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_OFFSET = 6;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_LD = 0x100;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_LD_OFFSET = 8;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_ENA = 0x200;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_ENA_OFFSET = 9;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_MGT_PWR_DOWN = 0x400;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_OFFSET = 10;
        constexpr   int IC_CLK_CTRL_3_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_HIGH_CNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HIGH_CNT_3 = 0x58240;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HIGH_CNT_3_IC_DAC_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_DAC_HIGH_CNT_3_IC_DAC_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_DAC_HIGH_CNT_3_IC_DAC_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_LOW_CNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LOW_CNT_3 = 0x58244;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LOW_CNT_3_IC_DAC_LOW_CNT = 0x1ffffff;
        constexpr   int IC_DAC_LOW_CNT_3_IC_DAC_LOW_CNT_OFFSET = 0;
        constexpr   int IC_DAC_LOW_CNT_3_IC_DAC_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_CLK_START_PHASE_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CLK_START_PHASE_3 = 0x5824c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CLK_START_PHASE_3_IC_DAC_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_DAC_CLK_START_PHASE_3_IC_DAC_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_DAC_CLK_START_PHASE_3_IC_DAC_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_HIGH_CNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HIGH_CNT_3 = 0x58260;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HIGH_CNT_3_IC_ADC_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_ADC_HIGH_CNT_3_IC_ADC_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_ADC_HIGH_CNT_3_IC_ADC_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_LOW_CNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LOW_CNT_3 = 0x58264;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LOW_CNT_3_IC_ADC_LOW_CNT = 0x1ffffff;
        constexpr   int IC_ADC_LOW_CNT_3_IC_ADC_LOW_CNT_OFFSET = 0;
        constexpr   int IC_ADC_LOW_CNT_3_IC_ADC_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_CLK_START_PHASE_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CLK_START_PHASE_3 = 0x5826c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CLK_START_PHASE_3_IC_ADC_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_ADC_CLK_START_PHASE_3_IC_ADC_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_ADC_CLK_START_PHASE_3_IC_ADC_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_HIGH_CNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_HIGH_CNT_3 = 0x58270;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_HIGH_CNT_3_IC_GGS_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_GGS_HIGH_CNT_3_IC_GGS_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_GGS_HIGH_CNT_3_IC_GGS_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_LOW_CNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_LOW_CNT_3 = 0x58274;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_LOW_CNT_3_IC_GGS_LOW_CNT = 0x1ffffff;
        constexpr   int IC_GGS_LOW_CNT_3_IC_GGS_LOW_CNT_OFFSET = 0;
        constexpr   int IC_GGS_LOW_CNT_3_IC_GGS_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_CLK_START_PHASE_3
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_CLK_START_PHASE_3 = 0x5827c;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_CLK_START_PHASE_3_IC_GGS_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_GGS_CLK_START_PHASE_3_IC_GGS_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_GGS_CLK_START_PHASE_3_IC_GGS_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_CLK_3
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_CLK_3 = 0x58380;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_CLK_3_IC_MEAS_ADC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_CLK_3_IC_MEAS_ADC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_CLK_3_IC_MEAS_ADC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_CLK_3
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_CLK_3 = 0x58384;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_CLK_3_IC_MEAS_DAC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_CLK_3_IC_MEAS_DAC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_CLK_3_IC_MEAS_DAC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_PAR_CLK_3
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_PAR_CLK_3 = 0x58388;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_PAR_CLK_3_IC_MEAS_ADC_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_PAR_CLK_3_IC_MEAS_ADC_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_PAR_CLK_3_IC_MEAS_ADC_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_PAR_CLK_3
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_PAR_CLK_3 = 0x5838c;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_PAR_CLK_3_IC_MEAS_DAC_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_PAR_CLK_3_IC_MEAS_DAC_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_PAR_CLK_3_IC_MEAS_DAC_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_RAM_DATA_CLK_3
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_RAM_DATA_CLK_3 = 0x58390;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_RAM_DATA_CLK_3_IC_MEAS_DAC_RAM_DATA_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_RAM_DATA_CLK_3_IC_MEAS_DAC_RAM_DATA_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_RAM_DATA_CLK_3_IC_MEAS_DAC_RAM_DATA_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DCM_DAC_CLK_3
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DCM_DAC_CLK_3 = 0x58394;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DCM_DAC_CLK_3_IC_MEAS_DCM_DAC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DCM_DAC_CLK_3_IC_MEAS_DCM_DAC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DCM_DAC_CLK_3_IC_MEAS_DCM_DAC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_RAM_DATA_CLK_3
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_RAM_DATA_CLK_3 = 0x58398;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_RAM_DATA_CLK_3_IC_MEAS_ADC_RAM_DATA_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_RAM_DATA_CLK_3_IC_MEAS_ADC_RAM_DATA_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_RAM_DATA_CLK_3_IC_MEAS_ADC_RAM_DATA_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DATA_TX_PAR_CLK_3
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_TX_PAR_CLK_3 = 0x583a0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_TX_PAR_CLK_3_IC_MEAS_DATA_TX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DATA_TX_PAR_CLK_3_IC_MEAS_DATA_TX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_TX_PAR_CLK_3_IC_MEAS_DATA_TX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DATA_RX_PAR_CLK_3
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_RX_PAR_CLK_3 = 0x583a4;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_RX_PAR_CLK_3_IC_MEAS_DATA_RX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DATA_RX_PAR_CLK_3_IC_MEAS_DATA_RX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_RX_PAR_CLK_3_IC_MEAS_DATA_RX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_TRIGGER_TX_PAR_CLK_3
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TRIGGER_TX_PAR_CLK_3 = 0x583a8;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TRIGGER_TX_PAR_CLK_3_IC_MEAS_TRIGGER_TX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_TRIGGER_TX_PAR_CLK_3_IC_MEAS_TRIGGER_TX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_TRIGGER_TX_PAR_CLK_3_IC_MEAS_TRIGGER_TX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_TRIGGER_RX_PAR_CLK_3
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TRIGGER_RX_PAR_CLK_3 = 0x583ac;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TRIGGER_RX_PAR_CLK_3_IC_MEAS_TRIGGER_RX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_TRIGGER_RX_PAR_CLK_3_IC_MEAS_TRIGGER_RX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_TRIGGER_RX_PAR_CLK_3_IC_MEAS_TRIGGER_RX_PAR_CLK_RESET = 0x0;
      // End Module Clock
      // Begin Module Dds
        // Definitions for Dds_Dds::IC_CFR1
        constexpr  XDB::REG_ADDR_TYPE IC_CFR1 = 0x40280;
        constexpr   XDB::REG_MASK_TYPE IC_CFR1_IC_CFR1 = 0xffffffff;
        constexpr   int IC_CFR1_IC_CFR1_OFFSET = 0;
        constexpr   int IC_CFR1_IC_CFR1_RESET = 0x0;
        // Definitions for Dds_Dds::IC_CFR2_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_CFR2_LOW = 0x40288;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CHARGE_PUMP = 0x38;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CHARGE_PUMP_OFFSET = 3;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CHARGE_PUMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK2_DIVIDER = 0xf00;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK2_DIVIDER_OFFSET = 8;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK2_DIVIDER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_REFIN_DIVIDER = 0xf000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_REFIN_DIVIDER_OFFSET = 12;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_REFIN_DIVIDER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_SYS_CLK_SEL = 0x10000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_SYS_CLK_SEL_OFFSET = 16;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_SYS_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_INPUT = 0xc0000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_INPUT_OFFSET = 18;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_INPUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN = 0x100000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_OFFSET = 20;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_RATIO = 0x600000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_RATIO_OFFSET = 21;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_RATIO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN = 0x800000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_OFFSET = 23;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_MODE = 0x1000000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_MODE_OFFSET = 24;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_ENA = 0x2000000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_ENA_OFFSET = 25;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE = 0x1c000000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_OFFSET = 26;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE = 0xe0000000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_OFFSET = 29;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_RESET = 0x0;
        // Definitions for Dds_Dds::IC_CFR2_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_CFR2_HIGH = 0x4028c;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_HIGH_IC_CFR2_HIGH = 0xffffffff;
        constexpr   int IC_CFR2_HIGH_IC_CFR2_HIGH_OFFSET = 0;
        constexpr   int IC_CFR2_HIGH_IC_CFR2_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_RDFTW
        constexpr  XDB::REG_ADDR_TYPE IC_RDFTW = 0x40290;
        constexpr   XDB::REG_MASK_TYPE IC_RDFTW_IC_RDFTW = 0xffffffff;
        constexpr   int IC_RDFTW_IC_RDFTW_OFFSET = 0;
        constexpr   int IC_RDFTW_IC_RDFTW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_FDFTW
        constexpr  XDB::REG_ADDR_TYPE IC_FDFTW = 0x40298;
        constexpr   XDB::REG_MASK_TYPE IC_FDFTW_IC_FDFTW = 0xffffffff;
        constexpr   int IC_FDFTW_IC_FDFTW_OFFSET = 0;
        constexpr   int IC_FDFTW_IC_FDFTW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_RSRR
        constexpr  XDB::REG_ADDR_TYPE IC_RSRR = 0x402a0;
        constexpr   XDB::REG_MASK_TYPE IC_RSRR_IC_RSRR = 0xffffffff;
        constexpr   int IC_RSRR_IC_RSRR_OFFSET = 0;
        constexpr   int IC_RSRR_IC_RSRR_RESET = 0x0;
        // Definitions for Dds_Dds::IC_FSRR
        constexpr  XDB::REG_ADDR_TYPE IC_FSRR = 0x402a8;
        constexpr   XDB::REG_MASK_TYPE IC_FSRR_IC_FSRR = 0xffffffff;
        constexpr   int IC_FSRR_IC_FSRR_OFFSET = 0;
        constexpr   int IC_FSRR_IC_FSRR_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR0_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR0_LOW = 0x402b0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR0_LOW_IC_PCR0_LOW = 0xffffffff;
        constexpr   int IC_PCR0_LOW_IC_PCR0_LOW_OFFSET = 0;
        constexpr   int IC_PCR0_LOW_IC_PCR0_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR0_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR0_HIGH = 0x402b4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR0_HIGH_IC_PCR0_HIGH = 0x1ffff;
        constexpr   int IC_PCR0_HIGH_IC_PCR0_HIGH_OFFSET = 0;
        constexpr   int IC_PCR0_HIGH_IC_PCR0_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR1_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR1_LOW = 0x402b8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR1_LOW_IC_PCR1_LOW = 0xffffffff;
        constexpr   int IC_PCR1_LOW_IC_PCR1_LOW_OFFSET = 0;
        constexpr   int IC_PCR1_LOW_IC_PCR1_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR1_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR1_HIGH = 0x402bc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR1_HIGH_IC_PCR1_HIGH = 0x1ffff;
        constexpr   int IC_PCR1_HIGH_IC_PCR1_HIGH_OFFSET = 0;
        constexpr   int IC_PCR1_HIGH_IC_PCR1_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR2_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR2_LOW = 0x402c0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR2_LOW_IC_PCR2_LOW = 0xffffffff;
        constexpr   int IC_PCR2_LOW_IC_PCR2_LOW_OFFSET = 0;
        constexpr   int IC_PCR2_LOW_IC_PCR2_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR2_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR2_HIGH = 0x402c4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR2_HIGH_IC_PCR2_HIGH = 0x1ffff;
        constexpr   int IC_PCR2_HIGH_IC_PCR2_HIGH_OFFSET = 0;
        constexpr   int IC_PCR2_HIGH_IC_PCR2_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR3_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR3_LOW = 0x402c8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR3_LOW_IC_PCR3_LOW = 0xffffffff;
        constexpr   int IC_PCR3_LOW_IC_PCR3_LOW_OFFSET = 0;
        constexpr   int IC_PCR3_LOW_IC_PCR3_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR3_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR3_HIGH = 0x402cc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR3_HIGH_IC_PCR3_HIGH = 0x1ffff;
        constexpr   int IC_PCR3_HIGH_IC_PCR3_HIGH_OFFSET = 0;
        constexpr   int IC_PCR3_HIGH_IC_PCR3_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR4_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR4_LOW = 0x402d0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR4_LOW_IC_PCR4_LOW = 0xffffffff;
        constexpr   int IC_PCR4_LOW_IC_PCR4_LOW_OFFSET = 0;
        constexpr   int IC_PCR4_LOW_IC_PCR4_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR4_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR4_HIGH = 0x402d4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR4_HIGH_IC_PCR4_HIGH = 0x1ffff;
        constexpr   int IC_PCR4_HIGH_IC_PCR4_HIGH_OFFSET = 0;
        constexpr   int IC_PCR4_HIGH_IC_PCR4_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR5_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR5_LOW = 0x402d8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR5_LOW_IC_PCR5_LOW = 0xffffffff;
        constexpr   int IC_PCR5_LOW_IC_PCR5_LOW_OFFSET = 0;
        constexpr   int IC_PCR5_LOW_IC_PCR5_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR5_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR5_HIGH = 0x402dc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR5_HIGH_IC_PCR5_HIGH = 0x1ffff;
        constexpr   int IC_PCR5_HIGH_IC_PCR5_HIGH_OFFSET = 0;
        constexpr   int IC_PCR5_HIGH_IC_PCR5_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR6_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR6_LOW = 0x402e0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR6_LOW_IC_PCR6_LOW = 0xffffffff;
        constexpr   int IC_PCR6_LOW_IC_PCR6_LOW_OFFSET = 0;
        constexpr   int IC_PCR6_LOW_IC_PCR6_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR6_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR6_HIGH = 0x402e4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR6_HIGH_IC_PCR6_HIGH = 0x1ffff;
        constexpr   int IC_PCR6_HIGH_IC_PCR6_HIGH_OFFSET = 0;
        constexpr   int IC_PCR6_HIGH_IC_PCR6_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR7_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR7_LOW = 0x402e8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_LOW_IC_PCR7_LOW = 0xffffffff;
        constexpr   int IC_PCR7_LOW_IC_PCR7_LOW_OFFSET = 0;
        constexpr   int IC_PCR7_LOW_IC_PCR7_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR7_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR7_HIGH = 0x402ec;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_FREQ = 0xffff;
        constexpr   int IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_FREQ_OFFSET = 0;
        constexpr   int IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_FREQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_PHASE = 0x3fff0000;
        constexpr   int IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_PHASE_OFFSET = 16;
        constexpr   int IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_PHASE_RESET = 0x0;
      // End Module Dds
      // Begin Module Dds
        // Definitions for Dds_Dds::IC_CFR1_1
        constexpr  XDB::REG_ADDR_TYPE IC_CFR1_1 = 0x48280;
        constexpr   XDB::REG_MASK_TYPE IC_CFR1_1_IC_CFR1 = 0xffffffff;
        constexpr   int IC_CFR1_1_IC_CFR1_OFFSET = 0;
        constexpr   int IC_CFR1_1_IC_CFR1_RESET = 0x0;
        // Definitions for Dds_Dds::IC_CFR2_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_CFR2_LOW_1 = 0x48288;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_CHARGE_PUMP = 0x38;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CHARGE_PUMP_OFFSET = 3;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CHARGE_PUMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_CLK2_DIVIDER = 0xf00;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK2_DIVIDER_OFFSET = 8;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK2_DIVIDER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_REFIN_DIVIDER = 0xf000;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_REFIN_DIVIDER_OFFSET = 12;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_REFIN_DIVIDER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_SYS_CLK_SEL = 0x10000;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_SYS_CLK_SEL_OFFSET = 16;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_SYS_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_INPUT = 0xc0000;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_INPUT_OFFSET = 18;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_INPUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN = 0x100000;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_OFFSET = 20;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_RATIO = 0x600000;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_RATIO_OFFSET = 21;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_RATIO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN = 0x800000;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_OFFSET = 23;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_MODE = 0x1000000;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_MODE_OFFSET = 24;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_ENA = 0x2000000;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_ENA_OFFSET = 25;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_LOCK_DETECT_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE = 0x1c000000;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_OFFSET = 26;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE = 0xe0000000;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_OFFSET = 29;
        constexpr   int IC_CFR2_LOW_1_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_RESET = 0x0;
        // Definitions for Dds_Dds::IC_CFR2_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_CFR2_HIGH_1 = 0x4828c;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_HIGH_1_IC_CFR2_HIGH = 0xffffffff;
        constexpr   int IC_CFR2_HIGH_1_IC_CFR2_HIGH_OFFSET = 0;
        constexpr   int IC_CFR2_HIGH_1_IC_CFR2_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_RDFTW_1
        constexpr  XDB::REG_ADDR_TYPE IC_RDFTW_1 = 0x48290;
        constexpr   XDB::REG_MASK_TYPE IC_RDFTW_1_IC_RDFTW = 0xffffffff;
        constexpr   int IC_RDFTW_1_IC_RDFTW_OFFSET = 0;
        constexpr   int IC_RDFTW_1_IC_RDFTW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_FDFTW_1
        constexpr  XDB::REG_ADDR_TYPE IC_FDFTW_1 = 0x48298;
        constexpr   XDB::REG_MASK_TYPE IC_FDFTW_1_IC_FDFTW = 0xffffffff;
        constexpr   int IC_FDFTW_1_IC_FDFTW_OFFSET = 0;
        constexpr   int IC_FDFTW_1_IC_FDFTW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_RSRR_1
        constexpr  XDB::REG_ADDR_TYPE IC_RSRR_1 = 0x482a0;
        constexpr   XDB::REG_MASK_TYPE IC_RSRR_1_IC_RSRR = 0xffffffff;
        constexpr   int IC_RSRR_1_IC_RSRR_OFFSET = 0;
        constexpr   int IC_RSRR_1_IC_RSRR_RESET = 0x0;
        // Definitions for Dds_Dds::IC_FSRR_1
        constexpr  XDB::REG_ADDR_TYPE IC_FSRR_1 = 0x482a8;
        constexpr   XDB::REG_MASK_TYPE IC_FSRR_1_IC_FSRR = 0xffffffff;
        constexpr   int IC_FSRR_1_IC_FSRR_OFFSET = 0;
        constexpr   int IC_FSRR_1_IC_FSRR_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR0_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR0_LOW_1 = 0x482b0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR0_LOW_1_IC_PCR0_LOW = 0xffffffff;
        constexpr   int IC_PCR0_LOW_1_IC_PCR0_LOW_OFFSET = 0;
        constexpr   int IC_PCR0_LOW_1_IC_PCR0_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR0_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR0_HIGH_1 = 0x482b4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR0_HIGH_1_IC_PCR0_HIGH = 0x1ffff;
        constexpr   int IC_PCR0_HIGH_1_IC_PCR0_HIGH_OFFSET = 0;
        constexpr   int IC_PCR0_HIGH_1_IC_PCR0_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR1_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR1_LOW_1 = 0x482b8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR1_LOW_1_IC_PCR1_LOW = 0xffffffff;
        constexpr   int IC_PCR1_LOW_1_IC_PCR1_LOW_OFFSET = 0;
        constexpr   int IC_PCR1_LOW_1_IC_PCR1_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR1_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR1_HIGH_1 = 0x482bc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR1_HIGH_1_IC_PCR1_HIGH = 0x1ffff;
        constexpr   int IC_PCR1_HIGH_1_IC_PCR1_HIGH_OFFSET = 0;
        constexpr   int IC_PCR1_HIGH_1_IC_PCR1_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR2_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR2_LOW_1 = 0x482c0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR2_LOW_1_IC_PCR2_LOW = 0xffffffff;
        constexpr   int IC_PCR2_LOW_1_IC_PCR2_LOW_OFFSET = 0;
        constexpr   int IC_PCR2_LOW_1_IC_PCR2_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR2_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR2_HIGH_1 = 0x482c4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR2_HIGH_1_IC_PCR2_HIGH = 0x1ffff;
        constexpr   int IC_PCR2_HIGH_1_IC_PCR2_HIGH_OFFSET = 0;
        constexpr   int IC_PCR2_HIGH_1_IC_PCR2_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR3_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR3_LOW_1 = 0x482c8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR3_LOW_1_IC_PCR3_LOW = 0xffffffff;
        constexpr   int IC_PCR3_LOW_1_IC_PCR3_LOW_OFFSET = 0;
        constexpr   int IC_PCR3_LOW_1_IC_PCR3_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR3_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR3_HIGH_1 = 0x482cc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR3_HIGH_1_IC_PCR3_HIGH = 0x1ffff;
        constexpr   int IC_PCR3_HIGH_1_IC_PCR3_HIGH_OFFSET = 0;
        constexpr   int IC_PCR3_HIGH_1_IC_PCR3_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR4_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR4_LOW_1 = 0x482d0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR4_LOW_1_IC_PCR4_LOW = 0xffffffff;
        constexpr   int IC_PCR4_LOW_1_IC_PCR4_LOW_OFFSET = 0;
        constexpr   int IC_PCR4_LOW_1_IC_PCR4_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR4_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR4_HIGH_1 = 0x482d4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR4_HIGH_1_IC_PCR4_HIGH = 0x1ffff;
        constexpr   int IC_PCR4_HIGH_1_IC_PCR4_HIGH_OFFSET = 0;
        constexpr   int IC_PCR4_HIGH_1_IC_PCR4_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR5_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR5_LOW_1 = 0x482d8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR5_LOW_1_IC_PCR5_LOW = 0xffffffff;
        constexpr   int IC_PCR5_LOW_1_IC_PCR5_LOW_OFFSET = 0;
        constexpr   int IC_PCR5_LOW_1_IC_PCR5_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR5_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR5_HIGH_1 = 0x482dc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR5_HIGH_1_IC_PCR5_HIGH = 0x1ffff;
        constexpr   int IC_PCR5_HIGH_1_IC_PCR5_HIGH_OFFSET = 0;
        constexpr   int IC_PCR5_HIGH_1_IC_PCR5_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR6_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR6_LOW_1 = 0x482e0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR6_LOW_1_IC_PCR6_LOW = 0xffffffff;
        constexpr   int IC_PCR6_LOW_1_IC_PCR6_LOW_OFFSET = 0;
        constexpr   int IC_PCR6_LOW_1_IC_PCR6_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR6_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR6_HIGH_1 = 0x482e4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR6_HIGH_1_IC_PCR6_HIGH = 0x1ffff;
        constexpr   int IC_PCR6_HIGH_1_IC_PCR6_HIGH_OFFSET = 0;
        constexpr   int IC_PCR6_HIGH_1_IC_PCR6_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR7_LOW_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR7_LOW_1 = 0x482e8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_LOW_1_IC_PCR7_LOW = 0xffffffff;
        constexpr   int IC_PCR7_LOW_1_IC_PCR7_LOW_OFFSET = 0;
        constexpr   int IC_PCR7_LOW_1_IC_PCR7_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR7_HIGH_1
        constexpr  XDB::REG_ADDR_TYPE IC_PCR7_HIGH_1 = 0x482ec;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_FREQ = 0xffff;
        constexpr   int IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_FREQ_OFFSET = 0;
        constexpr   int IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_FREQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_PHASE = 0x3fff0000;
        constexpr   int IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_PHASE_OFFSET = 16;
        constexpr   int IC_PCR7_HIGH_1_IC_PCR7_HIGH_CLK_PHASE_RESET = 0x0;
      // End Module Dds
      // Begin Module Dds
        // Definitions for Dds_Dds::IC_CFR1_2
        constexpr  XDB::REG_ADDR_TYPE IC_CFR1_2 = 0x50280;
        constexpr   XDB::REG_MASK_TYPE IC_CFR1_2_IC_CFR1 = 0xffffffff;
        constexpr   int IC_CFR1_2_IC_CFR1_OFFSET = 0;
        constexpr   int IC_CFR1_2_IC_CFR1_RESET = 0x0;
        // Definitions for Dds_Dds::IC_CFR2_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_CFR2_LOW_2 = 0x50288;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_CHARGE_PUMP = 0x38;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CHARGE_PUMP_OFFSET = 3;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CHARGE_PUMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_CLK2_DIVIDER = 0xf00;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK2_DIVIDER_OFFSET = 8;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK2_DIVIDER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_REFIN_DIVIDER = 0xf000;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_REFIN_DIVIDER_OFFSET = 12;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_REFIN_DIVIDER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_SYS_CLK_SEL = 0x10000;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_SYS_CLK_SEL_OFFSET = 16;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_SYS_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_INPUT = 0xc0000;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_INPUT_OFFSET = 18;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_INPUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN = 0x100000;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_OFFSET = 20;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_RATIO = 0x600000;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_RATIO_OFFSET = 21;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_RATIO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN = 0x800000;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_OFFSET = 23;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_MODE = 0x1000000;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_MODE_OFFSET = 24;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_ENA = 0x2000000;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_ENA_OFFSET = 25;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_LOCK_DETECT_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE = 0x1c000000;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_OFFSET = 26;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE = 0xe0000000;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_OFFSET = 29;
        constexpr   int IC_CFR2_LOW_2_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_RESET = 0x0;
        // Definitions for Dds_Dds::IC_CFR2_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_CFR2_HIGH_2 = 0x5028c;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_HIGH_2_IC_CFR2_HIGH = 0xffffffff;
        constexpr   int IC_CFR2_HIGH_2_IC_CFR2_HIGH_OFFSET = 0;
        constexpr   int IC_CFR2_HIGH_2_IC_CFR2_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_RDFTW_2
        constexpr  XDB::REG_ADDR_TYPE IC_RDFTW_2 = 0x50290;
        constexpr   XDB::REG_MASK_TYPE IC_RDFTW_2_IC_RDFTW = 0xffffffff;
        constexpr   int IC_RDFTW_2_IC_RDFTW_OFFSET = 0;
        constexpr   int IC_RDFTW_2_IC_RDFTW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_FDFTW_2
        constexpr  XDB::REG_ADDR_TYPE IC_FDFTW_2 = 0x50298;
        constexpr   XDB::REG_MASK_TYPE IC_FDFTW_2_IC_FDFTW = 0xffffffff;
        constexpr   int IC_FDFTW_2_IC_FDFTW_OFFSET = 0;
        constexpr   int IC_FDFTW_2_IC_FDFTW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_RSRR_2
        constexpr  XDB::REG_ADDR_TYPE IC_RSRR_2 = 0x502a0;
        constexpr   XDB::REG_MASK_TYPE IC_RSRR_2_IC_RSRR = 0xffffffff;
        constexpr   int IC_RSRR_2_IC_RSRR_OFFSET = 0;
        constexpr   int IC_RSRR_2_IC_RSRR_RESET = 0x0;
        // Definitions for Dds_Dds::IC_FSRR_2
        constexpr  XDB::REG_ADDR_TYPE IC_FSRR_2 = 0x502a8;
        constexpr   XDB::REG_MASK_TYPE IC_FSRR_2_IC_FSRR = 0xffffffff;
        constexpr   int IC_FSRR_2_IC_FSRR_OFFSET = 0;
        constexpr   int IC_FSRR_2_IC_FSRR_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR0_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR0_LOW_2 = 0x502b0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR0_LOW_2_IC_PCR0_LOW = 0xffffffff;
        constexpr   int IC_PCR0_LOW_2_IC_PCR0_LOW_OFFSET = 0;
        constexpr   int IC_PCR0_LOW_2_IC_PCR0_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR0_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR0_HIGH_2 = 0x502b4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR0_HIGH_2_IC_PCR0_HIGH = 0x1ffff;
        constexpr   int IC_PCR0_HIGH_2_IC_PCR0_HIGH_OFFSET = 0;
        constexpr   int IC_PCR0_HIGH_2_IC_PCR0_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR1_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR1_LOW_2 = 0x502b8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR1_LOW_2_IC_PCR1_LOW = 0xffffffff;
        constexpr   int IC_PCR1_LOW_2_IC_PCR1_LOW_OFFSET = 0;
        constexpr   int IC_PCR1_LOW_2_IC_PCR1_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR1_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR1_HIGH_2 = 0x502bc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR1_HIGH_2_IC_PCR1_HIGH = 0x1ffff;
        constexpr   int IC_PCR1_HIGH_2_IC_PCR1_HIGH_OFFSET = 0;
        constexpr   int IC_PCR1_HIGH_2_IC_PCR1_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR2_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR2_LOW_2 = 0x502c0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR2_LOW_2_IC_PCR2_LOW = 0xffffffff;
        constexpr   int IC_PCR2_LOW_2_IC_PCR2_LOW_OFFSET = 0;
        constexpr   int IC_PCR2_LOW_2_IC_PCR2_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR2_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR2_HIGH_2 = 0x502c4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR2_HIGH_2_IC_PCR2_HIGH = 0x1ffff;
        constexpr   int IC_PCR2_HIGH_2_IC_PCR2_HIGH_OFFSET = 0;
        constexpr   int IC_PCR2_HIGH_2_IC_PCR2_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR3_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR3_LOW_2 = 0x502c8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR3_LOW_2_IC_PCR3_LOW = 0xffffffff;
        constexpr   int IC_PCR3_LOW_2_IC_PCR3_LOW_OFFSET = 0;
        constexpr   int IC_PCR3_LOW_2_IC_PCR3_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR3_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR3_HIGH_2 = 0x502cc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR3_HIGH_2_IC_PCR3_HIGH = 0x1ffff;
        constexpr   int IC_PCR3_HIGH_2_IC_PCR3_HIGH_OFFSET = 0;
        constexpr   int IC_PCR3_HIGH_2_IC_PCR3_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR4_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR4_LOW_2 = 0x502d0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR4_LOW_2_IC_PCR4_LOW = 0xffffffff;
        constexpr   int IC_PCR4_LOW_2_IC_PCR4_LOW_OFFSET = 0;
        constexpr   int IC_PCR4_LOW_2_IC_PCR4_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR4_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR4_HIGH_2 = 0x502d4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR4_HIGH_2_IC_PCR4_HIGH = 0x1ffff;
        constexpr   int IC_PCR4_HIGH_2_IC_PCR4_HIGH_OFFSET = 0;
        constexpr   int IC_PCR4_HIGH_2_IC_PCR4_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR5_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR5_LOW_2 = 0x502d8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR5_LOW_2_IC_PCR5_LOW = 0xffffffff;
        constexpr   int IC_PCR5_LOW_2_IC_PCR5_LOW_OFFSET = 0;
        constexpr   int IC_PCR5_LOW_2_IC_PCR5_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR5_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR5_HIGH_2 = 0x502dc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR5_HIGH_2_IC_PCR5_HIGH = 0x1ffff;
        constexpr   int IC_PCR5_HIGH_2_IC_PCR5_HIGH_OFFSET = 0;
        constexpr   int IC_PCR5_HIGH_2_IC_PCR5_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR6_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR6_LOW_2 = 0x502e0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR6_LOW_2_IC_PCR6_LOW = 0xffffffff;
        constexpr   int IC_PCR6_LOW_2_IC_PCR6_LOW_OFFSET = 0;
        constexpr   int IC_PCR6_LOW_2_IC_PCR6_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR6_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR6_HIGH_2 = 0x502e4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR6_HIGH_2_IC_PCR6_HIGH = 0x1ffff;
        constexpr   int IC_PCR6_HIGH_2_IC_PCR6_HIGH_OFFSET = 0;
        constexpr   int IC_PCR6_HIGH_2_IC_PCR6_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR7_LOW_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR7_LOW_2 = 0x502e8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_LOW_2_IC_PCR7_LOW = 0xffffffff;
        constexpr   int IC_PCR7_LOW_2_IC_PCR7_LOW_OFFSET = 0;
        constexpr   int IC_PCR7_LOW_2_IC_PCR7_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR7_HIGH_2
        constexpr  XDB::REG_ADDR_TYPE IC_PCR7_HIGH_2 = 0x502ec;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_FREQ = 0xffff;
        constexpr   int IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_FREQ_OFFSET = 0;
        constexpr   int IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_FREQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_PHASE = 0x3fff0000;
        constexpr   int IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_PHASE_OFFSET = 16;
        constexpr   int IC_PCR7_HIGH_2_IC_PCR7_HIGH_CLK_PHASE_RESET = 0x0;
      // End Module Dds
      // Begin Module Dds
        // Definitions for Dds_Dds::IC_CFR1_3
        constexpr  XDB::REG_ADDR_TYPE IC_CFR1_3 = 0x58280;
        constexpr   XDB::REG_MASK_TYPE IC_CFR1_3_IC_CFR1 = 0xffffffff;
        constexpr   int IC_CFR1_3_IC_CFR1_OFFSET = 0;
        constexpr   int IC_CFR1_3_IC_CFR1_RESET = 0x0;
        // Definitions for Dds_Dds::IC_CFR2_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_CFR2_LOW_3 = 0x58288;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_CHARGE_PUMP = 0x38;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CHARGE_PUMP_OFFSET = 3;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CHARGE_PUMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_CLK2_DIVIDER = 0xf00;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK2_DIVIDER_OFFSET = 8;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK2_DIVIDER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_REFIN_DIVIDER = 0xf000;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_REFIN_DIVIDER_OFFSET = 12;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_REFIN_DIVIDER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_SYS_CLK_SEL = 0x10000;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_SYS_CLK_SEL_OFFSET = 16;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_SYS_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_INPUT = 0xc0000;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_INPUT_OFFSET = 18;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_INPUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN = 0x100000;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_OFFSET = 20;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_RATIO = 0x600000;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_RATIO_OFFSET = 21;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_RATIO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN = 0x800000;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_OFFSET = 23;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_MODE = 0x1000000;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_MODE_OFFSET = 24;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_ENA = 0x2000000;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_ENA_OFFSET = 25;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_LOCK_DETECT_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE = 0x1c000000;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_OFFSET = 26;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE = 0xe0000000;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_OFFSET = 29;
        constexpr   int IC_CFR2_LOW_3_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_RESET = 0x0;
        // Definitions for Dds_Dds::IC_CFR2_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_CFR2_HIGH_3 = 0x5828c;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_HIGH_3_IC_CFR2_HIGH = 0xffffffff;
        constexpr   int IC_CFR2_HIGH_3_IC_CFR2_HIGH_OFFSET = 0;
        constexpr   int IC_CFR2_HIGH_3_IC_CFR2_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_RDFTW_3
        constexpr  XDB::REG_ADDR_TYPE IC_RDFTW_3 = 0x58290;
        constexpr   XDB::REG_MASK_TYPE IC_RDFTW_3_IC_RDFTW = 0xffffffff;
        constexpr   int IC_RDFTW_3_IC_RDFTW_OFFSET = 0;
        constexpr   int IC_RDFTW_3_IC_RDFTW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_FDFTW_3
        constexpr  XDB::REG_ADDR_TYPE IC_FDFTW_3 = 0x58298;
        constexpr   XDB::REG_MASK_TYPE IC_FDFTW_3_IC_FDFTW = 0xffffffff;
        constexpr   int IC_FDFTW_3_IC_FDFTW_OFFSET = 0;
        constexpr   int IC_FDFTW_3_IC_FDFTW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_RSRR_3
        constexpr  XDB::REG_ADDR_TYPE IC_RSRR_3 = 0x582a0;
        constexpr   XDB::REG_MASK_TYPE IC_RSRR_3_IC_RSRR = 0xffffffff;
        constexpr   int IC_RSRR_3_IC_RSRR_OFFSET = 0;
        constexpr   int IC_RSRR_3_IC_RSRR_RESET = 0x0;
        // Definitions for Dds_Dds::IC_FSRR_3
        constexpr  XDB::REG_ADDR_TYPE IC_FSRR_3 = 0x582a8;
        constexpr   XDB::REG_MASK_TYPE IC_FSRR_3_IC_FSRR = 0xffffffff;
        constexpr   int IC_FSRR_3_IC_FSRR_OFFSET = 0;
        constexpr   int IC_FSRR_3_IC_FSRR_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR0_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR0_LOW_3 = 0x582b0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR0_LOW_3_IC_PCR0_LOW = 0xffffffff;
        constexpr   int IC_PCR0_LOW_3_IC_PCR0_LOW_OFFSET = 0;
        constexpr   int IC_PCR0_LOW_3_IC_PCR0_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR0_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR0_HIGH_3 = 0x582b4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR0_HIGH_3_IC_PCR0_HIGH = 0x1ffff;
        constexpr   int IC_PCR0_HIGH_3_IC_PCR0_HIGH_OFFSET = 0;
        constexpr   int IC_PCR0_HIGH_3_IC_PCR0_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR1_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR1_LOW_3 = 0x582b8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR1_LOW_3_IC_PCR1_LOW = 0xffffffff;
        constexpr   int IC_PCR1_LOW_3_IC_PCR1_LOW_OFFSET = 0;
        constexpr   int IC_PCR1_LOW_3_IC_PCR1_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR1_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR1_HIGH_3 = 0x582bc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR1_HIGH_3_IC_PCR1_HIGH = 0x1ffff;
        constexpr   int IC_PCR1_HIGH_3_IC_PCR1_HIGH_OFFSET = 0;
        constexpr   int IC_PCR1_HIGH_3_IC_PCR1_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR2_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR2_LOW_3 = 0x582c0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR2_LOW_3_IC_PCR2_LOW = 0xffffffff;
        constexpr   int IC_PCR2_LOW_3_IC_PCR2_LOW_OFFSET = 0;
        constexpr   int IC_PCR2_LOW_3_IC_PCR2_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR2_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR2_HIGH_3 = 0x582c4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR2_HIGH_3_IC_PCR2_HIGH = 0x1ffff;
        constexpr   int IC_PCR2_HIGH_3_IC_PCR2_HIGH_OFFSET = 0;
        constexpr   int IC_PCR2_HIGH_3_IC_PCR2_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR3_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR3_LOW_3 = 0x582c8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR3_LOW_3_IC_PCR3_LOW = 0xffffffff;
        constexpr   int IC_PCR3_LOW_3_IC_PCR3_LOW_OFFSET = 0;
        constexpr   int IC_PCR3_LOW_3_IC_PCR3_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR3_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR3_HIGH_3 = 0x582cc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR3_HIGH_3_IC_PCR3_HIGH = 0x1ffff;
        constexpr   int IC_PCR3_HIGH_3_IC_PCR3_HIGH_OFFSET = 0;
        constexpr   int IC_PCR3_HIGH_3_IC_PCR3_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR4_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR4_LOW_3 = 0x582d0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR4_LOW_3_IC_PCR4_LOW = 0xffffffff;
        constexpr   int IC_PCR4_LOW_3_IC_PCR4_LOW_OFFSET = 0;
        constexpr   int IC_PCR4_LOW_3_IC_PCR4_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR4_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR4_HIGH_3 = 0x582d4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR4_HIGH_3_IC_PCR4_HIGH = 0x1ffff;
        constexpr   int IC_PCR4_HIGH_3_IC_PCR4_HIGH_OFFSET = 0;
        constexpr   int IC_PCR4_HIGH_3_IC_PCR4_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR5_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR5_LOW_3 = 0x582d8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR5_LOW_3_IC_PCR5_LOW = 0xffffffff;
        constexpr   int IC_PCR5_LOW_3_IC_PCR5_LOW_OFFSET = 0;
        constexpr   int IC_PCR5_LOW_3_IC_PCR5_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR5_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR5_HIGH_3 = 0x582dc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR5_HIGH_3_IC_PCR5_HIGH = 0x1ffff;
        constexpr   int IC_PCR5_HIGH_3_IC_PCR5_HIGH_OFFSET = 0;
        constexpr   int IC_PCR5_HIGH_3_IC_PCR5_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR6_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR6_LOW_3 = 0x582e0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR6_LOW_3_IC_PCR6_LOW = 0xffffffff;
        constexpr   int IC_PCR6_LOW_3_IC_PCR6_LOW_OFFSET = 0;
        constexpr   int IC_PCR6_LOW_3_IC_PCR6_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR6_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR6_HIGH_3 = 0x582e4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR6_HIGH_3_IC_PCR6_HIGH = 0x1ffff;
        constexpr   int IC_PCR6_HIGH_3_IC_PCR6_HIGH_OFFSET = 0;
        constexpr   int IC_PCR6_HIGH_3_IC_PCR6_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR7_LOW_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR7_LOW_3 = 0x582e8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_LOW_3_IC_PCR7_LOW = 0xffffffff;
        constexpr   int IC_PCR7_LOW_3_IC_PCR7_LOW_OFFSET = 0;
        constexpr   int IC_PCR7_LOW_3_IC_PCR7_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR7_HIGH_3
        constexpr  XDB::REG_ADDR_TYPE IC_PCR7_HIGH_3 = 0x582ec;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_FREQ = 0xffff;
        constexpr   int IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_FREQ_OFFSET = 0;
        constexpr   int IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_FREQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_PHASE = 0x3fff0000;
        constexpr   int IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_PHASE_OFFSET = 16;
        constexpr   int IC_PCR7_HIGH_3_IC_PCR7_HIGH_CLK_PHASE_RESET = 0x0;
      // End Module Dds
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_W = 0x40500;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_W_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_R = 0x40504;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_W
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_W = 0x40508;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_W_IC_ADC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_W_IC_ADC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_W_IC_ADC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_W = 0x4050c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_W_IC_ADC_MEM_SYNC_W = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_W_IC_ADC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_W_IC_ADC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_R
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_R = 0x40510;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_R_IC_ADC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_R_IC_ADC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_R_IC_ADC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_R = 0x40514;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_R_IC_ADC_MEM_SYNC_R = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_R_IC_ADC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_R_IC_ADC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT = 0x40518;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_BLOCK_XFER_CSR = 0x4051c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_W = 0x40700;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_W_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_R = 0x40704;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_W
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_W = 0x40708;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_W_IC_DAC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_W_IC_DAC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_W_IC_DAC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_W = 0x4070c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_W_IC_DAC_MEM_SYNC_W = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_W_IC_DAC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_W_IC_DAC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_R
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_R = 0x40710;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_R_IC_DAC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_R_IC_DAC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_R_IC_DAC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_R = 0x40714;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_R_IC_DAC_MEM_SYNC_R = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_R_IC_DAC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_R_IC_DAC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT = 0x40718;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_BLOCK_XFER_CSR = 0x4071c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
      // End Module Memory
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_W_1 = 0x48500;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_W_1_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_1_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_1_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_R_1 = 0x48504;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_W_1 = 0x48508;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_W_1_IC_ADC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_W_1_IC_ADC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_W_1_IC_ADC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_W_1 = 0x4850c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_W_1_IC_ADC_MEM_SYNC_W = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_W_1_IC_ADC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_W_1_IC_ADC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_R_1 = 0x48510;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_R_1_IC_ADC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_R_1_IC_ADC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_R_1_IC_ADC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_R_1 = 0x48514;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_R_1_IC_ADC_MEM_SYNC_R = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_R_1_IC_ADC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_R_1_IC_ADC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_1 = 0x48518;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_1_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_1_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_1_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_1 = 0x4851c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_1_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_1_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_1_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_W_1 = 0x48700;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_W_1_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_1_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_1_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_R_1 = 0x48704;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_W_1 = 0x48708;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_W_1_IC_DAC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_W_1_IC_DAC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_W_1_IC_DAC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_W_1 = 0x4870c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_W_1_IC_DAC_MEM_SYNC_W = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_W_1_IC_DAC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_W_1_IC_DAC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_R_1 = 0x48710;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_R_1_IC_DAC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_R_1_IC_DAC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_R_1_IC_DAC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_R_1 = 0x48714;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_R_1_IC_DAC_MEM_SYNC_R = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_R_1_IC_DAC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_R_1_IC_DAC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_1 = 0x48718;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_1_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_1_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_1_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_1 = 0x4871c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_1_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_1_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_1_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
      // End Module Memory
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_W_2 = 0x50500;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_W_2_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_2_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_2_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_R_2 = 0x50504;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_W_2 = 0x50508;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_W_2_IC_ADC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_W_2_IC_ADC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_W_2_IC_ADC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_W_2 = 0x5050c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_W_2_IC_ADC_MEM_SYNC_W = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_W_2_IC_ADC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_W_2_IC_ADC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_R_2 = 0x50510;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_R_2_IC_ADC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_R_2_IC_ADC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_R_2_IC_ADC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_R_2 = 0x50514;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_R_2_IC_ADC_MEM_SYNC_R = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_R_2_IC_ADC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_R_2_IC_ADC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_2 = 0x50518;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_2_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_2_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_2_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_2 = 0x5051c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_2_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_2_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_2_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_W_2 = 0x50700;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_W_2_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_2_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_2_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_R_2 = 0x50704;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_W_2 = 0x50708;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_W_2_IC_DAC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_W_2_IC_DAC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_W_2_IC_DAC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_W_2 = 0x5070c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_W_2_IC_DAC_MEM_SYNC_W = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_W_2_IC_DAC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_W_2_IC_DAC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_R_2 = 0x50710;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_R_2_IC_DAC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_R_2_IC_DAC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_R_2_IC_DAC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_R_2 = 0x50714;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_R_2_IC_DAC_MEM_SYNC_R = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_R_2_IC_DAC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_R_2_IC_DAC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_2 = 0x50718;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_2_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_2_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_2_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_2 = 0x5071c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_2_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_2_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_2_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
      // End Module Memory
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_W_3 = 0x58500;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_W_3_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_3_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_3_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_R_3 = 0x58504;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_W_3 = 0x58508;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_W_3_IC_ADC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_W_3_IC_ADC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_W_3_IC_ADC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_W_3 = 0x5850c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_W_3_IC_ADC_MEM_SYNC_W = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_W_3_IC_ADC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_W_3_IC_ADC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_R_3 = 0x58510;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_R_3_IC_ADC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_R_3_IC_ADC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_R_3_IC_ADC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_R_3 = 0x58514;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_R_3_IC_ADC_MEM_SYNC_R = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_R_3_IC_ADC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_R_3_IC_ADC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_3 = 0x58518;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_3_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_3_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_3_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_3 = 0x5851c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_3_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_3_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_3_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_W_3 = 0x58700;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_W_3_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_3_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_3_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_R_3 = 0x58704;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_W_3 = 0x58708;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_W_3_IC_DAC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_W_3_IC_DAC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_W_3_IC_DAC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_W_3 = 0x5870c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_W_3_IC_DAC_MEM_SYNC_W = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_W_3_IC_DAC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_W_3_IC_DAC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_R_3 = 0x58710;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_R_3_IC_DAC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_R_3_IC_DAC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_R_3_IC_DAC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_R_3 = 0x58714;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_R_3_IC_DAC_MEM_SYNC_R = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_R_3_IC_DAC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_R_3_IC_DAC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_3 = 0x58718;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_3_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_3_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_3_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_3 = 0x5871c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_3_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_3_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_3_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
      // End Module Memory
      // Begin Module Mux
        // Definitions for Mux_Mux::IC_IO_MUX_RELAYS1
        constexpr  XDB::REG_ADDR_TYPE IC_IO_MUX_RELAYS1 = 0x40200;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_ADC_CH = 0x1;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_ADC_CH_OFFSET = 0;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_ADC_CH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_P_LOOP = 0x2;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_P_LOOP_OFFSET = 1;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_HI = 0x4;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_HI_OFFSET = 2;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HI = 0x8;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HI_OFFSET = 3;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P = 0x10;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_OFFSET = 4;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P = 0x20;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_OFFSET = 5;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P = 0x40;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_OFFSET = 6;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_S_P = 0x80;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_S_P_OFFSET = 7;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_S_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH = 0x100;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_OFFSET = 8;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_LO = 0x200;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_LO_OFFSET = 9;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_N_LOOP = 0x400;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_N_LOOP_OFFSET = 10;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LO = 0x800;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LO_OFFSET = 11;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LS = 0x1000;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LS_OFFSET = 12;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N = 0x2000;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_OFFSET = 13;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N = 0x4000;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_OFFSET = 14;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_COMM = 0x8000;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_COMM_OFFSET = 15;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_COMM_RESET = 0x0;
        // Definitions for Mux_Mux::IC_IO_MUX_RELAYS2
        constexpr  XDB::REG_ADDR_TYPE IC_IO_MUX_RELAYS2 = 0x40204;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P = 0x1;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_OFFSET = 0;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P = 0x2;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_OFFSET = 1;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_P_LOOP = 0x4;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_P_LOOP_OFFSET = 2;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_HI = 0x8;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_HI_OFFSET = 3;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI = 0x10;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_OFFSET = 4;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_LO = 0x20;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_LO_OFFSET = 5;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO = 0x40;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_OFFSET = 6;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_N_LOOP = 0x80;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_N_LOOP_OFFSET = 7;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N = 0x100;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_OFFSET = 8;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N = 0x200;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_OFFSET = 9;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_P_LOOP = 0x400;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_P_LOOP_OFFSET = 10;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_N_LOOP = 0x800;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_N_LOOP_OFFSET = 11;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE = 0x1000;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_OFFSET = 12;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM = 0x2000;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_OFFSET = 13;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM = 0x4000;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_OFFSET = 14;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_DAC_CH_S_N = 0x8000;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_DAC_CH_S_N_OFFSET = 15;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_DAC_CH_S_N_RESET = 0x0;
      // End Module Mux
      // Begin Module Mux
        // Definitions for Mux_Mux::IC_IO_MUX_RELAYS1_1
        constexpr  XDB::REG_ADDR_TYPE IC_IO_MUX_RELAYS1_1 = 0x48200;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_ADC_CH = 0x1;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_ADC_CH_OFFSET = 0;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_ADC_CH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_P_LOOP = 0x2;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_P_LOOP_OFFSET = 1;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_HI = 0x4;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_HI_OFFSET = 2;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HI = 0x8;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HI_OFFSET = 3;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P = 0x10;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_OFFSET = 4;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P = 0x20;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_OFFSET = 5;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P = 0x40;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_OFFSET = 6;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH_S_P = 0x80;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH_S_P_OFFSET = 7;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH_S_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH = 0x100;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH_OFFSET = 8;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_CH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_LO = 0x200;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_LO_OFFSET = 9;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_HF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_N_LOOP = 0x400;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_N_LOOP_OFFSET = 10;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LO = 0x800;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LO_OFFSET = 11;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LS = 0x1000;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LS_OFFSET = 12;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_LF_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N = 0x2000;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_OFFSET = 13;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N = 0x4000;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_OFFSET = 14;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_COMM = 0x8000;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_COMM_OFFSET = 15;
        constexpr   int IC_IO_MUX_RELAYS1_1_IC_IO_MUX_RELAYS1_DAC_COMM_RESET = 0x0;
        // Definitions for Mux_Mux::IC_IO_MUX_RELAYS2_1
        constexpr  XDB::REG_ADDR_TYPE IC_IO_MUX_RELAYS2_1 = 0x48204;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_P = 0x1;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_OFFSET = 0;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_P = 0x2;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_OFFSET = 1;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_P_LOOP = 0x4;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_P_LOOP_OFFSET = 2;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_HI = 0x8;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_HI_OFFSET = 3;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI = 0x10;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI_OFFSET = 4;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_LO = 0x20;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_LO_OFFSET = 5;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_LF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO = 0x40;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO_OFFSET = 6;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_N_LOOP = 0x80;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_N_LOOP_OFFSET = 7;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_N = 0x100;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_OFFSET = 8;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_N = 0x200;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_OFFSET = 9;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_P_LOOP = 0x400;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_P_LOOP_OFFSET = 10;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_N_LOOP = 0x800;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_N_LOOP_OFFSET = 11;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_CAL_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE = 0x1000;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_OFFSET = 12;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM = 0x2000;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_OFFSET = 13;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM = 0x4000;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_OFFSET = 14;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_DAC_CH_S_N = 0x8000;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_DAC_CH_S_N_OFFSET = 15;
        constexpr   int IC_IO_MUX_RELAYS2_1_IC_IO_MUX_RELAYS2_DAC_CH_S_N_RESET = 0x0;
      // End Module Mux
      // Begin Module Mux
        // Definitions for Mux_Mux::IC_IO_MUX_RELAYS1_2
        constexpr  XDB::REG_ADDR_TYPE IC_IO_MUX_RELAYS1_2 = 0x50200;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_ADC_CH = 0x1;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_ADC_CH_OFFSET = 0;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_ADC_CH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_P_LOOP = 0x2;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_P_LOOP_OFFSET = 1;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_HI = 0x4;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_HI_OFFSET = 2;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HI = 0x8;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HI_OFFSET = 3;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HS_P = 0x10;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_OFFSET = 4;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_P = 0x20;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_OFFSET = 5;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_P = 0x40;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_OFFSET = 6;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH_S_P = 0x80;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH_S_P_OFFSET = 7;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH_S_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH = 0x100;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH_OFFSET = 8;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_CH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_LO = 0x200;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_LO_OFFSET = 9;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_HF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_N_LOOP = 0x400;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_N_LOOP_OFFSET = 10;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LO = 0x800;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LO_OFFSET = 11;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LS = 0x1000;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LS_OFFSET = 12;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_LF_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_N = 0x2000;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_OFFSET = 13;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_N = 0x4000;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_OFFSET = 14;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_COMM = 0x8000;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_COMM_OFFSET = 15;
        constexpr   int IC_IO_MUX_RELAYS1_2_IC_IO_MUX_RELAYS1_DAC_COMM_RESET = 0x0;
        // Definitions for Mux_Mux::IC_IO_MUX_RELAYS2_2
        constexpr  XDB::REG_ADDR_TYPE IC_IO_MUX_RELAYS2_2 = 0x50204;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P = 0x1;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_OFFSET = 0;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P = 0x2;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_OFFSET = 1;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_P_LOOP = 0x4;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_P_LOOP_OFFSET = 2;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_HI = 0x8;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_HI_OFFSET = 3;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI = 0x10;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI_OFFSET = 4;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_LO = 0x20;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_LO_OFFSET = 5;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_LF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO = 0x40;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO_OFFSET = 6;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_N_LOOP = 0x80;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_N_LOOP_OFFSET = 7;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N = 0x100;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_OFFSET = 8;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N = 0x200;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_OFFSET = 9;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_P_LOOP = 0x400;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_P_LOOP_OFFSET = 10;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_N_LOOP = 0x800;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_N_LOOP_OFFSET = 11;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_CAL_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE = 0x1000;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_OFFSET = 12;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM = 0x2000;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_OFFSET = 13;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM = 0x4000;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_OFFSET = 14;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_DAC_CH_S_N = 0x8000;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_DAC_CH_S_N_OFFSET = 15;
        constexpr   int IC_IO_MUX_RELAYS2_2_IC_IO_MUX_RELAYS2_DAC_CH_S_N_RESET = 0x0;
      // End Module Mux
      // Begin Module Mux
        // Definitions for Mux_Mux::IC_IO_MUX_RELAYS1_3
        constexpr  XDB::REG_ADDR_TYPE IC_IO_MUX_RELAYS1_3 = 0x58200;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_ADC_CH = 0x1;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_ADC_CH_OFFSET = 0;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_ADC_CH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_P_LOOP = 0x2;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_P_LOOP_OFFSET = 1;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_HI = 0x4;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_HI_OFFSET = 2;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HI = 0x8;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HI_OFFSET = 3;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HS_P = 0x10;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_OFFSET = 4;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_P = 0x20;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_OFFSET = 5;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_P = 0x40;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_OFFSET = 6;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH_S_P = 0x80;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH_S_P_OFFSET = 7;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH_S_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH = 0x100;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH_OFFSET = 8;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_CH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_LO = 0x200;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_LO_OFFSET = 9;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_HF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_N_LOOP = 0x400;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_N_LOOP_OFFSET = 10;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LO = 0x800;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LO_OFFSET = 11;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LS = 0x1000;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LS_OFFSET = 12;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_LF_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_N = 0x2000;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_OFFSET = 13;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_N = 0x4000;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_OFFSET = 14;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_COMM = 0x8000;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_COMM_OFFSET = 15;
        constexpr   int IC_IO_MUX_RELAYS1_3_IC_IO_MUX_RELAYS1_DAC_COMM_RESET = 0x0;
        // Definitions for Mux_Mux::IC_IO_MUX_RELAYS2_3
        constexpr  XDB::REG_ADDR_TYPE IC_IO_MUX_RELAYS2_3 = 0x58204;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_P = 0x1;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_OFFSET = 0;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_P = 0x2;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_OFFSET = 1;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_P_LOOP = 0x4;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_P_LOOP_OFFSET = 2;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_HI = 0x8;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_HI_OFFSET = 3;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI = 0x10;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI_OFFSET = 4;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_LO = 0x20;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_LO_OFFSET = 5;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_LF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO = 0x40;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO_OFFSET = 6;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_N_LOOP = 0x80;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_N_LOOP_OFFSET = 7;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_N = 0x100;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_OFFSET = 8;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_N = 0x200;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_OFFSET = 9;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_P_LOOP = 0x400;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_P_LOOP_OFFSET = 10;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_N_LOOP = 0x800;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_N_LOOP_OFFSET = 11;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_CAL_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE = 0x1000;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_OFFSET = 12;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM = 0x2000;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_OFFSET = 13;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM = 0x4000;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_OFFSET = 14;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_DAC_CH_S_N = 0x8000;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_DAC_CH_S_N_OFFSET = 15;
        constexpr   int IC_IO_MUX_RELAYS2_3_IC_IO_MUX_RELAYS2_DAC_CH_S_N_RESET = 0x0;
      // End Module Mux
      // Begin Module Pmu
        // Definitions for Pmu_Pmu::IC_DAC_PMU_VFORCE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_VFORCE = 0x40100;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_VFORCE_IC_DAC_PMU_VFORCE = 0xffff;
        constexpr   int IC_DAC_PMU_VFORCE_IC_DAC_PMU_VFORCE_OFFSET = 0;
        constexpr   int IC_DAC_PMU_VFORCE_IC_DAC_PMU_VFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_IFORCE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_IFORCE = 0x40104;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_IFORCE_IC_DAC_PMU_IFORCE = 0xffff;
        constexpr   int IC_DAC_PMU_IFORCE_IC_DAC_PMU_IFORCE_OFFSET = 0;
        constexpr   int IC_DAC_PMU_IFORCE_IC_DAC_PMU_IFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_P
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CLAMP_P = 0x40108;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CLAMP_P_IC_DAC_PMU_CLAMP_P = 0xffff;
        constexpr   int IC_DAC_PMU_CLAMP_P_IC_DAC_PMU_CLAMP_P_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CLAMP_P_IC_DAC_PMU_CLAMP_P_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_N
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CLAMP_N = 0x4010c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CLAMP_N_IC_DAC_PMU_CLAMP_N = 0xffff;
        constexpr   int IC_DAC_PMU_CLAMP_N_IC_DAC_PMU_CLAMP_N_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CLAMP_N_IC_DAC_PMU_CLAMP_N_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_VFORCE
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_VFORCE = 0x40110;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_VFORCE_IC_ADC_PMU_VFORCE = 0xffff;
        constexpr   int IC_ADC_PMU_VFORCE_IC_ADC_PMU_VFORCE_OFFSET = 0;
        constexpr   int IC_ADC_PMU_VFORCE_IC_ADC_PMU_VFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_IFORCE
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_IFORCE = 0x40114;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_IFORCE_IC_ADC_PMU_IFORCE = 0xffff;
        constexpr   int IC_ADC_PMU_IFORCE_IC_ADC_PMU_IFORCE_OFFSET = 0;
        constexpr   int IC_ADC_PMU_IFORCE_IC_ADC_PMU_IFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_P
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CLAMP_P = 0x40118;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CLAMP_P_IC_ADC_PMU_CLAMP_P = 0xffff;
        constexpr   int IC_ADC_PMU_CLAMP_P_IC_ADC_PMU_CLAMP_P_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CLAMP_P_IC_ADC_PMU_CLAMP_P_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_N
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CLAMP_N = 0x4011c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CLAMP_N_IC_ADC_PMU_CLAMP_N = 0xffff;
        constexpr   int IC_ADC_PMU_CLAMP_N_IC_ADC_PMU_CLAMP_N_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CLAMP_N_IC_ADC_PMU_CLAMP_N_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CTRL = 0x40120;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_ENA = 0xf;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_ENA_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_RANGE = 0x70;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_RANGE_OFFSET = 4;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_MODE = 0x380;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_MODE_OFFSET = 7;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_MODE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CTRL = 0x40124;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_ENA = 0xf;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_ENA_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE = 0x70;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE_OFFSET = 4;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_MODE = 0x380;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_MODE_OFFSET = 7;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_MODE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RD
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RD = 0x40128;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RD_IC_PMU_DBG_RD_DAT = 0xffffffff;
        constexpr   int IC_PMU_DBG_RD_IC_PMU_DBG_RD_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RD_IC_PMU_DBG_RD_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_DAT
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_DAT = 0x4012c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT = 0xffffff;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV = 0x40000000;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV_OFFSET = 30;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE = 0x80000000;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE_OFFSET = 31;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_WRREQ
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_WRREQ = 0x40130;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_WRREQ_IC_PMU_DBG_WRREQ_VAL = 0xffffffff;
        constexpr   int IC_PMU_DBG_WRREQ_IC_PMU_DBG_WRREQ_VAL_OFFSET = 0;
        constexpr   int IC_PMU_DBG_WRREQ_IC_PMU_DBG_WRREQ_VAL_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_V
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_CLMP_V = 0x40134;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_IOTH
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_CLMP_IOTH = 0x40138;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_V
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_V = 0x4013c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_DATA
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_DATA = 0x40140;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_DATA_IC_DAC_PMU_DATA = 0xffffffff;
        constexpr   int IC_DAC_PMU_DATA_IC_DAC_PMU_DATA_OFFSET = 0;
        constexpr   int IC_DAC_PMU_DATA_IC_DAC_PMU_DATA_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_I2UA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_I2UA = 0x40144;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_SAMPLE_COUNT = 0x40148;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_SAMPLE_COUNT_IC_DAC_PMU_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_DAC_PMU_SAMPLE_COUNT_IC_DAC_PMU_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_PMU_SAMPLE_COUNT_IC_DAC_PMU_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_STATUS
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_STATUS = 0x4014c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_BUSY = 0x1;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_UNDERFLOW = 0x2;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_OVERFLOW = 0x4;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_OVERFLOW_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_FREQ
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_SAMPLE_FREQ = 0x40150;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_SAMPLE_FREQ_IC_DAC_PMU_SAMPLE_FREQ = 0xffffffff;
        constexpr   int IC_DAC_PMU_SAMPLE_FREQ_IC_DAC_PMU_SAMPLE_FREQ_OFFSET = 0;
        constexpr   int IC_DAC_PMU_SAMPLE_FREQ_IC_DAC_PMU_SAMPLE_FREQ_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_ACTUAL_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0x40154;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_IOTH
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_IOTH = 0x40158;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_OFFSET_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_OFFSET_DAC = 0x4015c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_OFFSET_DAC_IC_PMU_DBG_OFFSET_DAC_OFFSET = 0xffff;
        constexpr   int IC_PMU_DBG_OFFSET_DAC_IC_PMU_DBG_OFFSET_DAC_OFFSET_OFFSET = 0;
        constexpr   int IC_PMU_DBG_OFFSET_DAC_IC_PMU_DBG_OFFSET_DAC_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_CSR = 0x40160;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_MC = 0x1;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_MC_OFFSET = 0;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_MC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_SCR = 0x2;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_SCR_OFFSET = 1;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_SCR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_RST = 0x4;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_RST_OFFSET = 2;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_MC = 0x8;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_MC_OFFSET = 3;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_MC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_SCR = 0x10;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_SCR_OFFSET = 4;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_SCR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_ACTIVE = 0x20;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_ACTIVE_OFFSET = 5;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_ACTIVE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_SCR
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_SCR = 0x40164;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_SCR_IC_PMU_DBG_SCR_DAT = 0x3fffff;
        constexpr   int IC_PMU_DBG_SCR_IC_PMU_DBG_SCR_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_SCR_IC_PMU_DBG_SCR_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_PMUCNTR
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_PMUCNTR = 0x40168;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_PMUCNTR_IC_PMU_DBG_PMUCNTR_DAT = 0x3fffff;
        constexpr   int IC_PMU_DBG_PMUCNTR_IC_PMU_DBG_PMUCNTR_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_PMUCNTR_IC_PMU_DBG_PMUCNTR_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_VM
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_VM = 0x4016c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_VM_IC_PMU_DBG_RAWGAIN_VM_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_VM_IC_PMU_DBG_RAWGAIN_VM_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_VM_IC_PMU_DBG_RAWGAIN_VM_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2UA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I2UA = 0x40170;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I2UA_IC_PMU_DBG_RAWGAIN_I2UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2UA_IC_PMU_DBG_RAWGAIN_I2UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2UA_IC_PMU_DBG_RAWGAIN_I2UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I20UA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I20UA = 0x40174;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I20UA_IC_PMU_DBG_RAWGAIN_I20UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I20UA_IC_PMU_DBG_RAWGAIN_I20UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I20UA_IC_PMU_DBG_RAWGAIN_I20UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I200UA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I200UA = 0x40178;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I200UA_IC_PMU_DBG_RAWGAIN_I200UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I200UA_IC_PMU_DBG_RAWGAIN_I200UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I200UA_IC_PMU_DBG_RAWGAIN_I200UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2MA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I2MA = 0x4017c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I2MA_IC_PMU_DBG_RAWGAIN_I2MA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2MA_IC_PMU_DBG_RAWGAIN_I2MA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2MA_IC_PMU_DBG_RAWGAIN_I2MA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_DATA
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_DATA = 0x40180;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_DATA_IC_ADC_PMU_DATA = 0xffffffff;
        constexpr   int IC_ADC_PMU_DATA_IC_ADC_PMU_DATA_OFFSET = 0;
        constexpr   int IC_ADC_PMU_DATA_IC_ADC_PMU_DATA_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I25MA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I25MA = 0x40184;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I25MA_IC_PMU_DBG_RAWGAIN_I25MA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I25MA_IC_PMU_DBG_RAWGAIN_I25MA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I25MA_IC_PMU_DBG_RAWGAIN_I25MA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_SAMPLE_COUNT = 0x40188;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_SAMPLE_COUNT_IC_ADC_PMU_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_ADC_PMU_SAMPLE_COUNT_IC_ADC_PMU_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_PMU_SAMPLE_COUNT_IC_ADC_PMU_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_STATUS
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_STATUS = 0x4018c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_BUSY = 0x1;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_UNDERFLOW = 0x2;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_OVERFLOW = 0x4;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_OVERFLOW_OFFSET = 2;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_OVERFLOW_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_FREQ
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_SAMPLE_FREQ = 0x40190;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ = 0xffffffff;
        constexpr   int IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ_OFFSET = 0;
        constexpr   int IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_ACTUAL_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0x40194;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_MEAS_START
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_MEAS_START = 0x401b0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_MEAS_START_IC_PMU_MEAS_START_DAC = 0x1;
        constexpr   int IC_PMU_MEAS_START_IC_PMU_MEAS_START_DAC_OFFSET = 0;
        constexpr   int IC_PMU_MEAS_START_IC_PMU_MEAS_START_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_MEAS_START_IC_PMU_MEAS_START_ADC = 0x2;
        constexpr   int IC_PMU_MEAS_START_IC_PMU_MEAS_START_ADC_OFFSET = 1;
        constexpr   int IC_PMU_MEAS_START_IC_PMU_MEAS_START_ADC_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_START_DLY
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_START_DLY = 0x401ac;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_START_DLY_IC_DAC_PMU_START_DLY_DLY = 0x1ff;
        constexpr   int IC_DAC_PMU_START_DLY_IC_DAC_PMU_START_DLY_DLY_OFFSET = 0;
        constexpr   int IC_DAC_PMU_START_DLY_IC_DAC_PMU_START_DLY_DLY_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_START_DLY
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_START_DLY = 0x401b4;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_START_DLY_IC_ADC_PMU_START_DLY_DLY = 0x1ff;
        constexpr   int IC_ADC_PMU_START_DLY_IC_ADC_PMU_START_DLY_DLY_OFFSET = 0;
        constexpr   int IC_ADC_PMU_START_DLY_IC_ADC_PMU_START_DLY_DLY_RESET = 0x0;
      // End Module Pmu
      // Begin Module Pmu
        // Definitions for Pmu_Pmu::IC_DAC_PMU_VFORCE_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_VFORCE_1 = 0x48100;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_VFORCE_1_IC_DAC_PMU_VFORCE = 0xffff;
        constexpr   int IC_DAC_PMU_VFORCE_1_IC_DAC_PMU_VFORCE_OFFSET = 0;
        constexpr   int IC_DAC_PMU_VFORCE_1_IC_DAC_PMU_VFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_IFORCE_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_IFORCE_1 = 0x48104;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_IFORCE_1_IC_DAC_PMU_IFORCE = 0xffff;
        constexpr   int IC_DAC_PMU_IFORCE_1_IC_DAC_PMU_IFORCE_OFFSET = 0;
        constexpr   int IC_DAC_PMU_IFORCE_1_IC_DAC_PMU_IFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_P_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CLAMP_P_1 = 0x48108;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CLAMP_P_1_IC_DAC_PMU_CLAMP_P = 0xffff;
        constexpr   int IC_DAC_PMU_CLAMP_P_1_IC_DAC_PMU_CLAMP_P_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CLAMP_P_1_IC_DAC_PMU_CLAMP_P_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_N_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CLAMP_N_1 = 0x4810c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CLAMP_N_1_IC_DAC_PMU_CLAMP_N = 0xffff;
        constexpr   int IC_DAC_PMU_CLAMP_N_1_IC_DAC_PMU_CLAMP_N_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CLAMP_N_1_IC_DAC_PMU_CLAMP_N_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_VFORCE_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_VFORCE_1 = 0x48110;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_VFORCE_1_IC_ADC_PMU_VFORCE = 0xffff;
        constexpr   int IC_ADC_PMU_VFORCE_1_IC_ADC_PMU_VFORCE_OFFSET = 0;
        constexpr   int IC_ADC_PMU_VFORCE_1_IC_ADC_PMU_VFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_IFORCE_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_IFORCE_1 = 0x48114;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_IFORCE_1_IC_ADC_PMU_IFORCE = 0xffff;
        constexpr   int IC_ADC_PMU_IFORCE_1_IC_ADC_PMU_IFORCE_OFFSET = 0;
        constexpr   int IC_ADC_PMU_IFORCE_1_IC_ADC_PMU_IFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_P_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CLAMP_P_1 = 0x48118;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CLAMP_P_1_IC_ADC_PMU_CLAMP_P = 0xffff;
        constexpr   int IC_ADC_PMU_CLAMP_P_1_IC_ADC_PMU_CLAMP_P_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CLAMP_P_1_IC_ADC_PMU_CLAMP_P_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_N_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CLAMP_N_1 = 0x4811c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CLAMP_N_1_IC_ADC_PMU_CLAMP_N = 0xffff;
        constexpr   int IC_ADC_PMU_CLAMP_N_1_IC_ADC_PMU_CLAMP_N_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CLAMP_N_1_IC_ADC_PMU_CLAMP_N_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CTRL_1 = 0x48120;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_ENA = 0xf;
        constexpr   int IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_ENA_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_RANGE = 0x70;
        constexpr   int IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_RANGE_OFFSET = 4;
        constexpr   int IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_MODE = 0x380;
        constexpr   int IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_MODE_OFFSET = 7;
        constexpr   int IC_DAC_PMU_CTRL_1_IC_DAC_PMU_CTRL_MODE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CTRL_1 = 0x48124;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_ENA = 0xf;
        constexpr   int IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_ENA_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_RANGE = 0x70;
        constexpr   int IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_RANGE_OFFSET = 4;
        constexpr   int IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_MODE = 0x380;
        constexpr   int IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_MODE_OFFSET = 7;
        constexpr   int IC_ADC_PMU_CTRL_1_IC_ADC_PMU_CTRL_MODE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RD_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RD_1 = 0x48128;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RD_1_IC_PMU_DBG_RD_DAT = 0xffffffff;
        constexpr   int IC_PMU_DBG_RD_1_IC_PMU_DBG_RD_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RD_1_IC_PMU_DBG_RD_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_DAT_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_DAT_1 = 0x4812c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAT = 0xffffff;
        constexpr   int IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAV = 0x40000000;
        constexpr   int IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAV_OFFSET = 30;
        constexpr   int IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_RDAV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_ACTIVE = 0x80000000;
        constexpr   int IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_ACTIVE_OFFSET = 31;
        constexpr   int IC_PMU_DBG_DAT_1_IC_PMU_DBG_DAT_ACTIVE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_WRREQ_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_WRREQ_1 = 0x48130;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_WRREQ_1_IC_PMU_DBG_WRREQ_VAL = 0xffffffff;
        constexpr   int IC_PMU_DBG_WRREQ_1_IC_PMU_DBG_WRREQ_VAL_OFFSET = 0;
        constexpr   int IC_PMU_DBG_WRREQ_1_IC_PMU_DBG_WRREQ_VAL_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_V_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_CLMP_V_1 = 0x48134;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_1_IC_PMU_DBG_GO_CLMP_V_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_IOTH_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_CLMP_IOTH_1 = 0x48138;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_1_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_V_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_V_1 = 0x4813c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_V_1_IC_PMU_DBG_GO_FRC_V_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_DATA_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_DATA_1 = 0x48140;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_DATA_1_IC_DAC_PMU_DATA = 0xffffffff;
        constexpr   int IC_DAC_PMU_DATA_1_IC_DAC_PMU_DATA_OFFSET = 0;
        constexpr   int IC_DAC_PMU_DATA_1_IC_DAC_PMU_DATA_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_I2UA_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_I2UA_1 = 0x48144;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_1_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_SAMPLE_COUNT_1 = 0x48148;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_SAMPLE_COUNT_1_IC_DAC_PMU_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_DAC_PMU_SAMPLE_COUNT_1_IC_DAC_PMU_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_PMU_SAMPLE_COUNT_1_IC_DAC_PMU_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_STATUS_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_STATUS_1 = 0x4814c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_BUSY = 0x1;
        constexpr   int IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_UNDERFLOW = 0x2;
        constexpr   int IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_OVERFLOW = 0x4;
        constexpr   int IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DAC_PMU_STATUS_1_IC_DAC_PMU_STATUS_OVERFLOW_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_FREQ_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_SAMPLE_FREQ_1 = 0x48150;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_SAMPLE_FREQ_1_IC_DAC_PMU_SAMPLE_FREQ = 0xffffffff;
        constexpr   int IC_DAC_PMU_SAMPLE_FREQ_1_IC_DAC_PMU_SAMPLE_FREQ_OFFSET = 0;
        constexpr   int IC_DAC_PMU_SAMPLE_FREQ_1_IC_DAC_PMU_SAMPLE_FREQ_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1 = 0x48154;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_IOTH_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_IOTH_1 = 0x48158;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_1_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_OFFSET_DAC_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_OFFSET_DAC_1 = 0x4815c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_OFFSET_DAC_1_IC_PMU_DBG_OFFSET_DAC_OFFSET = 0xffff;
        constexpr   int IC_PMU_DBG_OFFSET_DAC_1_IC_PMU_DBG_OFFSET_DAC_OFFSET_OFFSET = 0;
        constexpr   int IC_PMU_DBG_OFFSET_DAC_1_IC_PMU_DBG_OFFSET_DAC_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_CSR_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_CSR_1 = 0x48160;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_MC = 0x1;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_MC_OFFSET = 0;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_MC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_SCR = 0x2;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_SCR_OFFSET = 1;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_LOAD_SCR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_RST = 0x4;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_RST_OFFSET = 2;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_MC = 0x8;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_MC_OFFSET = 3;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_MC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_SCR = 0x10;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_SCR_OFFSET = 4;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_DIRTY_SCR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_1_IC_PMU_DBG_ACTIVE = 0x20;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_ACTIVE_OFFSET = 5;
        constexpr   int IC_PMU_DBG_CSR_1_IC_PMU_DBG_ACTIVE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_SCR_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_SCR_1 = 0x48164;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_SCR_1_IC_PMU_DBG_SCR_DAT = 0x3fffff;
        constexpr   int IC_PMU_DBG_SCR_1_IC_PMU_DBG_SCR_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_SCR_1_IC_PMU_DBG_SCR_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_PMUCNTR_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_PMUCNTR_1 = 0x48168;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_PMUCNTR_1_IC_PMU_DBG_PMUCNTR_DAT = 0x3fffff;
        constexpr   int IC_PMU_DBG_PMUCNTR_1_IC_PMU_DBG_PMUCNTR_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_PMUCNTR_1_IC_PMU_DBG_PMUCNTR_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_VM_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_VM_1 = 0x4816c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_VM_1_IC_PMU_DBG_RAWGAIN_VM_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_VM_1_IC_PMU_DBG_RAWGAIN_VM_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_VM_1_IC_PMU_DBG_RAWGAIN_VM_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2UA_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I2UA_1 = 0x48170;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I2UA_1_IC_PMU_DBG_RAWGAIN_I2UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2UA_1_IC_PMU_DBG_RAWGAIN_I2UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2UA_1_IC_PMU_DBG_RAWGAIN_I2UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I20UA_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I20UA_1 = 0x48174;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I20UA_1_IC_PMU_DBG_RAWGAIN_I20UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I20UA_1_IC_PMU_DBG_RAWGAIN_I20UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I20UA_1_IC_PMU_DBG_RAWGAIN_I20UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I200UA_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I200UA_1 = 0x48178;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I200UA_1_IC_PMU_DBG_RAWGAIN_I200UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I200UA_1_IC_PMU_DBG_RAWGAIN_I200UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I200UA_1_IC_PMU_DBG_RAWGAIN_I200UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2MA_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I2MA_1 = 0x4817c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I2MA_1_IC_PMU_DBG_RAWGAIN_I2MA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2MA_1_IC_PMU_DBG_RAWGAIN_I2MA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2MA_1_IC_PMU_DBG_RAWGAIN_I2MA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_DATA_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_DATA_1 = 0x48180;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_DATA_1_IC_ADC_PMU_DATA = 0xffffffff;
        constexpr   int IC_ADC_PMU_DATA_1_IC_ADC_PMU_DATA_OFFSET = 0;
        constexpr   int IC_ADC_PMU_DATA_1_IC_ADC_PMU_DATA_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I25MA_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I25MA_1 = 0x48184;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I25MA_1_IC_PMU_DBG_RAWGAIN_I25MA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I25MA_1_IC_PMU_DBG_RAWGAIN_I25MA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I25MA_1_IC_PMU_DBG_RAWGAIN_I25MA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_SAMPLE_COUNT_1 = 0x48188;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_SAMPLE_COUNT_1_IC_ADC_PMU_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_ADC_PMU_SAMPLE_COUNT_1_IC_ADC_PMU_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_PMU_SAMPLE_COUNT_1_IC_ADC_PMU_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_STATUS_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_STATUS_1 = 0x4818c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_BUSY = 0x1;
        constexpr   int IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_UNDERFLOW = 0x2;
        constexpr   int IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_OVERFLOW = 0x4;
        constexpr   int IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_OVERFLOW_OFFSET = 2;
        constexpr   int IC_ADC_PMU_STATUS_1_IC_ADC_PMU_STATUS_OVERFLOW_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_FREQ_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_SAMPLE_FREQ_1 = 0x48190;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_SAMPLE_FREQ_1_IC_ADC_PMU_SAMPLE_FREQ = 0xffffffff;
        constexpr   int IC_ADC_PMU_SAMPLE_FREQ_1_IC_ADC_PMU_SAMPLE_FREQ_OFFSET = 0;
        constexpr   int IC_ADC_PMU_SAMPLE_FREQ_1_IC_ADC_PMU_SAMPLE_FREQ_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1 = 0x48194;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_MEAS_START_1
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_MEAS_START_1 = 0x481b0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_DAC = 0x1;
        constexpr   int IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_DAC_OFFSET = 0;
        constexpr   int IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_ADC = 0x2;
        constexpr   int IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_ADC_OFFSET = 1;
        constexpr   int IC_PMU_MEAS_START_1_IC_PMU_MEAS_START_ADC_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_START_DLY_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_START_DLY_1 = 0x481ac;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_START_DLY_1_IC_DAC_PMU_START_DLY_DLY = 0x1ff;
        constexpr   int IC_DAC_PMU_START_DLY_1_IC_DAC_PMU_START_DLY_DLY_OFFSET = 0;
        constexpr   int IC_DAC_PMU_START_DLY_1_IC_DAC_PMU_START_DLY_DLY_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_START_DLY_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_START_DLY_1 = 0x481b4;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_START_DLY_1_IC_ADC_PMU_START_DLY_DLY = 0x1ff;
        constexpr   int IC_ADC_PMU_START_DLY_1_IC_ADC_PMU_START_DLY_DLY_OFFSET = 0;
        constexpr   int IC_ADC_PMU_START_DLY_1_IC_ADC_PMU_START_DLY_DLY_RESET = 0x0;
      // End Module Pmu
      // Begin Module Pmu
        // Definitions for Pmu_Pmu::IC_DAC_PMU_VFORCE_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_VFORCE_2 = 0x50100;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_VFORCE_2_IC_DAC_PMU_VFORCE = 0xffff;
        constexpr   int IC_DAC_PMU_VFORCE_2_IC_DAC_PMU_VFORCE_OFFSET = 0;
        constexpr   int IC_DAC_PMU_VFORCE_2_IC_DAC_PMU_VFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_IFORCE_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_IFORCE_2 = 0x50104;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_IFORCE_2_IC_DAC_PMU_IFORCE = 0xffff;
        constexpr   int IC_DAC_PMU_IFORCE_2_IC_DAC_PMU_IFORCE_OFFSET = 0;
        constexpr   int IC_DAC_PMU_IFORCE_2_IC_DAC_PMU_IFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_P_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CLAMP_P_2 = 0x50108;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CLAMP_P_2_IC_DAC_PMU_CLAMP_P = 0xffff;
        constexpr   int IC_DAC_PMU_CLAMP_P_2_IC_DAC_PMU_CLAMP_P_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CLAMP_P_2_IC_DAC_PMU_CLAMP_P_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_N_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CLAMP_N_2 = 0x5010c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CLAMP_N_2_IC_DAC_PMU_CLAMP_N = 0xffff;
        constexpr   int IC_DAC_PMU_CLAMP_N_2_IC_DAC_PMU_CLAMP_N_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CLAMP_N_2_IC_DAC_PMU_CLAMP_N_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_VFORCE_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_VFORCE_2 = 0x50110;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_VFORCE_2_IC_ADC_PMU_VFORCE = 0xffff;
        constexpr   int IC_ADC_PMU_VFORCE_2_IC_ADC_PMU_VFORCE_OFFSET = 0;
        constexpr   int IC_ADC_PMU_VFORCE_2_IC_ADC_PMU_VFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_IFORCE_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_IFORCE_2 = 0x50114;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_IFORCE_2_IC_ADC_PMU_IFORCE = 0xffff;
        constexpr   int IC_ADC_PMU_IFORCE_2_IC_ADC_PMU_IFORCE_OFFSET = 0;
        constexpr   int IC_ADC_PMU_IFORCE_2_IC_ADC_PMU_IFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_P_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CLAMP_P_2 = 0x50118;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CLAMP_P_2_IC_ADC_PMU_CLAMP_P = 0xffff;
        constexpr   int IC_ADC_PMU_CLAMP_P_2_IC_ADC_PMU_CLAMP_P_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CLAMP_P_2_IC_ADC_PMU_CLAMP_P_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_N_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CLAMP_N_2 = 0x5011c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CLAMP_N_2_IC_ADC_PMU_CLAMP_N = 0xffff;
        constexpr   int IC_ADC_PMU_CLAMP_N_2_IC_ADC_PMU_CLAMP_N_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CLAMP_N_2_IC_ADC_PMU_CLAMP_N_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CTRL_2 = 0x50120;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_ENA = 0xf;
        constexpr   int IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_ENA_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_RANGE = 0x70;
        constexpr   int IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_RANGE_OFFSET = 4;
        constexpr   int IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_MODE = 0x380;
        constexpr   int IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_MODE_OFFSET = 7;
        constexpr   int IC_DAC_PMU_CTRL_2_IC_DAC_PMU_CTRL_MODE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CTRL_2 = 0x50124;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_ENA = 0xf;
        constexpr   int IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_ENA_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_RANGE = 0x70;
        constexpr   int IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_RANGE_OFFSET = 4;
        constexpr   int IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_MODE = 0x380;
        constexpr   int IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_MODE_OFFSET = 7;
        constexpr   int IC_ADC_PMU_CTRL_2_IC_ADC_PMU_CTRL_MODE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RD_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RD_2 = 0x50128;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RD_2_IC_PMU_DBG_RD_DAT = 0xffffffff;
        constexpr   int IC_PMU_DBG_RD_2_IC_PMU_DBG_RD_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RD_2_IC_PMU_DBG_RD_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_DAT_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_DAT_2 = 0x5012c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAT = 0xffffff;
        constexpr   int IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAV = 0x40000000;
        constexpr   int IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAV_OFFSET = 30;
        constexpr   int IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_RDAV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_ACTIVE = 0x80000000;
        constexpr   int IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_ACTIVE_OFFSET = 31;
        constexpr   int IC_PMU_DBG_DAT_2_IC_PMU_DBG_DAT_ACTIVE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_WRREQ_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_WRREQ_2 = 0x50130;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_WRREQ_2_IC_PMU_DBG_WRREQ_VAL = 0xffffffff;
        constexpr   int IC_PMU_DBG_WRREQ_2_IC_PMU_DBG_WRREQ_VAL_OFFSET = 0;
        constexpr   int IC_PMU_DBG_WRREQ_2_IC_PMU_DBG_WRREQ_VAL_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_V_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_CLMP_V_2 = 0x50134;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_2_IC_PMU_DBG_GO_CLMP_V_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_IOTH_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_CLMP_IOTH_2 = 0x50138;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_2_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_V_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_V_2 = 0x5013c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_V_2_IC_PMU_DBG_GO_FRC_V_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_DATA_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_DATA_2 = 0x50140;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_DATA_2_IC_DAC_PMU_DATA = 0xffffffff;
        constexpr   int IC_DAC_PMU_DATA_2_IC_DAC_PMU_DATA_OFFSET = 0;
        constexpr   int IC_DAC_PMU_DATA_2_IC_DAC_PMU_DATA_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_I2UA_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_I2UA_2 = 0x50144;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_2_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_SAMPLE_COUNT_2 = 0x50148;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_SAMPLE_COUNT_2_IC_DAC_PMU_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_DAC_PMU_SAMPLE_COUNT_2_IC_DAC_PMU_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_PMU_SAMPLE_COUNT_2_IC_DAC_PMU_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_STATUS_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_STATUS_2 = 0x5014c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_BUSY = 0x1;
        constexpr   int IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_UNDERFLOW = 0x2;
        constexpr   int IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_OVERFLOW = 0x4;
        constexpr   int IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DAC_PMU_STATUS_2_IC_DAC_PMU_STATUS_OVERFLOW_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_FREQ_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_SAMPLE_FREQ_2 = 0x50150;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_SAMPLE_FREQ_2_IC_DAC_PMU_SAMPLE_FREQ = 0xffffffff;
        constexpr   int IC_DAC_PMU_SAMPLE_FREQ_2_IC_DAC_PMU_SAMPLE_FREQ_OFFSET = 0;
        constexpr   int IC_DAC_PMU_SAMPLE_FREQ_2_IC_DAC_PMU_SAMPLE_FREQ_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2 = 0x50154;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_IOTH_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_IOTH_2 = 0x50158;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_2_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_OFFSET_DAC_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_OFFSET_DAC_2 = 0x5015c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_OFFSET_DAC_2_IC_PMU_DBG_OFFSET_DAC_OFFSET = 0xffff;
        constexpr   int IC_PMU_DBG_OFFSET_DAC_2_IC_PMU_DBG_OFFSET_DAC_OFFSET_OFFSET = 0;
        constexpr   int IC_PMU_DBG_OFFSET_DAC_2_IC_PMU_DBG_OFFSET_DAC_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_CSR_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_CSR_2 = 0x50160;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_MC = 0x1;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_MC_OFFSET = 0;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_MC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_SCR = 0x2;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_SCR_OFFSET = 1;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_LOAD_SCR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_RST = 0x4;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_RST_OFFSET = 2;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_MC = 0x8;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_MC_OFFSET = 3;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_MC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_SCR = 0x10;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_SCR_OFFSET = 4;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_DIRTY_SCR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_2_IC_PMU_DBG_ACTIVE = 0x20;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_ACTIVE_OFFSET = 5;
        constexpr   int IC_PMU_DBG_CSR_2_IC_PMU_DBG_ACTIVE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_SCR_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_SCR_2 = 0x50164;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_SCR_2_IC_PMU_DBG_SCR_DAT = 0x3fffff;
        constexpr   int IC_PMU_DBG_SCR_2_IC_PMU_DBG_SCR_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_SCR_2_IC_PMU_DBG_SCR_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_PMUCNTR_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_PMUCNTR_2 = 0x50168;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_PMUCNTR_2_IC_PMU_DBG_PMUCNTR_DAT = 0x3fffff;
        constexpr   int IC_PMU_DBG_PMUCNTR_2_IC_PMU_DBG_PMUCNTR_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_PMUCNTR_2_IC_PMU_DBG_PMUCNTR_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_VM_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_VM_2 = 0x5016c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_VM_2_IC_PMU_DBG_RAWGAIN_VM_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_VM_2_IC_PMU_DBG_RAWGAIN_VM_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_VM_2_IC_PMU_DBG_RAWGAIN_VM_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2UA_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I2UA_2 = 0x50170;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I2UA_2_IC_PMU_DBG_RAWGAIN_I2UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2UA_2_IC_PMU_DBG_RAWGAIN_I2UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2UA_2_IC_PMU_DBG_RAWGAIN_I2UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I20UA_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I20UA_2 = 0x50174;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I20UA_2_IC_PMU_DBG_RAWGAIN_I20UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I20UA_2_IC_PMU_DBG_RAWGAIN_I20UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I20UA_2_IC_PMU_DBG_RAWGAIN_I20UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I200UA_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I200UA_2 = 0x50178;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I200UA_2_IC_PMU_DBG_RAWGAIN_I200UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I200UA_2_IC_PMU_DBG_RAWGAIN_I200UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I200UA_2_IC_PMU_DBG_RAWGAIN_I200UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2MA_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I2MA_2 = 0x5017c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I2MA_2_IC_PMU_DBG_RAWGAIN_I2MA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2MA_2_IC_PMU_DBG_RAWGAIN_I2MA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2MA_2_IC_PMU_DBG_RAWGAIN_I2MA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_DATA_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_DATA_2 = 0x50180;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_DATA_2_IC_ADC_PMU_DATA = 0xffffffff;
        constexpr   int IC_ADC_PMU_DATA_2_IC_ADC_PMU_DATA_OFFSET = 0;
        constexpr   int IC_ADC_PMU_DATA_2_IC_ADC_PMU_DATA_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I25MA_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I25MA_2 = 0x50184;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I25MA_2_IC_PMU_DBG_RAWGAIN_I25MA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I25MA_2_IC_PMU_DBG_RAWGAIN_I25MA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I25MA_2_IC_PMU_DBG_RAWGAIN_I25MA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_SAMPLE_COUNT_2 = 0x50188;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_SAMPLE_COUNT_2_IC_ADC_PMU_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_ADC_PMU_SAMPLE_COUNT_2_IC_ADC_PMU_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_PMU_SAMPLE_COUNT_2_IC_ADC_PMU_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_STATUS_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_STATUS_2 = 0x5018c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_BUSY = 0x1;
        constexpr   int IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_UNDERFLOW = 0x2;
        constexpr   int IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_OVERFLOW = 0x4;
        constexpr   int IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_OVERFLOW_OFFSET = 2;
        constexpr   int IC_ADC_PMU_STATUS_2_IC_ADC_PMU_STATUS_OVERFLOW_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_FREQ_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_SAMPLE_FREQ_2 = 0x50190;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_SAMPLE_FREQ_2_IC_ADC_PMU_SAMPLE_FREQ = 0xffffffff;
        constexpr   int IC_ADC_PMU_SAMPLE_FREQ_2_IC_ADC_PMU_SAMPLE_FREQ_OFFSET = 0;
        constexpr   int IC_ADC_PMU_SAMPLE_FREQ_2_IC_ADC_PMU_SAMPLE_FREQ_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2 = 0x50194;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_MEAS_START_2
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_MEAS_START_2 = 0x501b0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_DAC = 0x1;
        constexpr   int IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_DAC_OFFSET = 0;
        constexpr   int IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_ADC = 0x2;
        constexpr   int IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_ADC_OFFSET = 1;
        constexpr   int IC_PMU_MEAS_START_2_IC_PMU_MEAS_START_ADC_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_START_DLY_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_START_DLY_2 = 0x501ac;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_START_DLY_2_IC_DAC_PMU_START_DLY_DLY = 0x1ff;
        constexpr   int IC_DAC_PMU_START_DLY_2_IC_DAC_PMU_START_DLY_DLY_OFFSET = 0;
        constexpr   int IC_DAC_PMU_START_DLY_2_IC_DAC_PMU_START_DLY_DLY_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_START_DLY_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_START_DLY_2 = 0x501b4;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_START_DLY_2_IC_ADC_PMU_START_DLY_DLY = 0x1ff;
        constexpr   int IC_ADC_PMU_START_DLY_2_IC_ADC_PMU_START_DLY_DLY_OFFSET = 0;
        constexpr   int IC_ADC_PMU_START_DLY_2_IC_ADC_PMU_START_DLY_DLY_RESET = 0x0;
      // End Module Pmu
      // Begin Module Pmu
        // Definitions for Pmu_Pmu::IC_DAC_PMU_VFORCE_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_VFORCE_3 = 0x58100;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_VFORCE_3_IC_DAC_PMU_VFORCE = 0xffff;
        constexpr   int IC_DAC_PMU_VFORCE_3_IC_DAC_PMU_VFORCE_OFFSET = 0;
        constexpr   int IC_DAC_PMU_VFORCE_3_IC_DAC_PMU_VFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_IFORCE_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_IFORCE_3 = 0x58104;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_IFORCE_3_IC_DAC_PMU_IFORCE = 0xffff;
        constexpr   int IC_DAC_PMU_IFORCE_3_IC_DAC_PMU_IFORCE_OFFSET = 0;
        constexpr   int IC_DAC_PMU_IFORCE_3_IC_DAC_PMU_IFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_P_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CLAMP_P_3 = 0x58108;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CLAMP_P_3_IC_DAC_PMU_CLAMP_P = 0xffff;
        constexpr   int IC_DAC_PMU_CLAMP_P_3_IC_DAC_PMU_CLAMP_P_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CLAMP_P_3_IC_DAC_PMU_CLAMP_P_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_N_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CLAMP_N_3 = 0x5810c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CLAMP_N_3_IC_DAC_PMU_CLAMP_N = 0xffff;
        constexpr   int IC_DAC_PMU_CLAMP_N_3_IC_DAC_PMU_CLAMP_N_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CLAMP_N_3_IC_DAC_PMU_CLAMP_N_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_VFORCE_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_VFORCE_3 = 0x58110;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_VFORCE_3_IC_ADC_PMU_VFORCE = 0xffff;
        constexpr   int IC_ADC_PMU_VFORCE_3_IC_ADC_PMU_VFORCE_OFFSET = 0;
        constexpr   int IC_ADC_PMU_VFORCE_3_IC_ADC_PMU_VFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_IFORCE_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_IFORCE_3 = 0x58114;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_IFORCE_3_IC_ADC_PMU_IFORCE = 0xffff;
        constexpr   int IC_ADC_PMU_IFORCE_3_IC_ADC_PMU_IFORCE_OFFSET = 0;
        constexpr   int IC_ADC_PMU_IFORCE_3_IC_ADC_PMU_IFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_P_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CLAMP_P_3 = 0x58118;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CLAMP_P_3_IC_ADC_PMU_CLAMP_P = 0xffff;
        constexpr   int IC_ADC_PMU_CLAMP_P_3_IC_ADC_PMU_CLAMP_P_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CLAMP_P_3_IC_ADC_PMU_CLAMP_P_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_N_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CLAMP_N_3 = 0x5811c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CLAMP_N_3_IC_ADC_PMU_CLAMP_N = 0xffff;
        constexpr   int IC_ADC_PMU_CLAMP_N_3_IC_ADC_PMU_CLAMP_N_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CLAMP_N_3_IC_ADC_PMU_CLAMP_N_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CTRL_3 = 0x58120;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_ENA = 0xf;
        constexpr   int IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_ENA_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_RANGE = 0x70;
        constexpr   int IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_RANGE_OFFSET = 4;
        constexpr   int IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_MODE = 0x380;
        constexpr   int IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_MODE_OFFSET = 7;
        constexpr   int IC_DAC_PMU_CTRL_3_IC_DAC_PMU_CTRL_MODE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CTRL_3 = 0x58124;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_ENA = 0xf;
        constexpr   int IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_ENA_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_RANGE = 0x70;
        constexpr   int IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_RANGE_OFFSET = 4;
        constexpr   int IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_MODE = 0x380;
        constexpr   int IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_MODE_OFFSET = 7;
        constexpr   int IC_ADC_PMU_CTRL_3_IC_ADC_PMU_CTRL_MODE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RD_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RD_3 = 0x58128;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RD_3_IC_PMU_DBG_RD_DAT = 0xffffffff;
        constexpr   int IC_PMU_DBG_RD_3_IC_PMU_DBG_RD_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RD_3_IC_PMU_DBG_RD_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_DAT_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_DAT_3 = 0x5812c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAT = 0xffffff;
        constexpr   int IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAV = 0x40000000;
        constexpr   int IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAV_OFFSET = 30;
        constexpr   int IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_RDAV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_ACTIVE = 0x80000000;
        constexpr   int IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_ACTIVE_OFFSET = 31;
        constexpr   int IC_PMU_DBG_DAT_3_IC_PMU_DBG_DAT_ACTIVE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_WRREQ_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_WRREQ_3 = 0x58130;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_WRREQ_3_IC_PMU_DBG_WRREQ_VAL = 0xffffffff;
        constexpr   int IC_PMU_DBG_WRREQ_3_IC_PMU_DBG_WRREQ_VAL_OFFSET = 0;
        constexpr   int IC_PMU_DBG_WRREQ_3_IC_PMU_DBG_WRREQ_VAL_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_V_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_CLMP_V_3 = 0x58134;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_3_IC_PMU_DBG_GO_CLMP_V_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_IOTH_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_CLMP_IOTH_3 = 0x58138;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_3_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_V_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_V_3 = 0x5813c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_V_3_IC_PMU_DBG_GO_FRC_V_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_DATA_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_DATA_3 = 0x58140;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_DATA_3_IC_DAC_PMU_DATA = 0xffffffff;
        constexpr   int IC_DAC_PMU_DATA_3_IC_DAC_PMU_DATA_OFFSET = 0;
        constexpr   int IC_DAC_PMU_DATA_3_IC_DAC_PMU_DATA_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_I2UA_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_I2UA_3 = 0x58144;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_3_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_SAMPLE_COUNT_3 = 0x58148;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_SAMPLE_COUNT_3_IC_DAC_PMU_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_DAC_PMU_SAMPLE_COUNT_3_IC_DAC_PMU_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_PMU_SAMPLE_COUNT_3_IC_DAC_PMU_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_STATUS_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_STATUS_3 = 0x5814c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_BUSY = 0x1;
        constexpr   int IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_UNDERFLOW = 0x2;
        constexpr   int IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_OVERFLOW = 0x4;
        constexpr   int IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DAC_PMU_STATUS_3_IC_DAC_PMU_STATUS_OVERFLOW_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_FREQ_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_SAMPLE_FREQ_3 = 0x58150;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_SAMPLE_FREQ_3_IC_DAC_PMU_SAMPLE_FREQ = 0xffffffff;
        constexpr   int IC_DAC_PMU_SAMPLE_FREQ_3_IC_DAC_PMU_SAMPLE_FREQ_OFFSET = 0;
        constexpr   int IC_DAC_PMU_SAMPLE_FREQ_3_IC_DAC_PMU_SAMPLE_FREQ_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3 = 0x58154;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_IOTH_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_IOTH_3 = 0x58158;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_3_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_OFFSET_DAC_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_OFFSET_DAC_3 = 0x5815c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_OFFSET_DAC_3_IC_PMU_DBG_OFFSET_DAC_OFFSET = 0xffff;
        constexpr   int IC_PMU_DBG_OFFSET_DAC_3_IC_PMU_DBG_OFFSET_DAC_OFFSET_OFFSET = 0;
        constexpr   int IC_PMU_DBG_OFFSET_DAC_3_IC_PMU_DBG_OFFSET_DAC_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_CSR_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_CSR_3 = 0x58160;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_MC = 0x1;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_MC_OFFSET = 0;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_MC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_SCR = 0x2;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_SCR_OFFSET = 1;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_LOAD_SCR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_RST = 0x4;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_RST_OFFSET = 2;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_MC = 0x8;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_MC_OFFSET = 3;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_MC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_SCR = 0x10;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_SCR_OFFSET = 4;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_DIRTY_SCR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_3_IC_PMU_DBG_ACTIVE = 0x20;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_ACTIVE_OFFSET = 5;
        constexpr   int IC_PMU_DBG_CSR_3_IC_PMU_DBG_ACTIVE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_SCR_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_SCR_3 = 0x58164;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_SCR_3_IC_PMU_DBG_SCR_DAT = 0x3fffff;
        constexpr   int IC_PMU_DBG_SCR_3_IC_PMU_DBG_SCR_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_SCR_3_IC_PMU_DBG_SCR_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_PMUCNTR_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_PMUCNTR_3 = 0x58168;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_PMUCNTR_3_IC_PMU_DBG_PMUCNTR_DAT = 0x3fffff;
        constexpr   int IC_PMU_DBG_PMUCNTR_3_IC_PMU_DBG_PMUCNTR_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_PMUCNTR_3_IC_PMU_DBG_PMUCNTR_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_VM_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_VM_3 = 0x5816c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_VM_3_IC_PMU_DBG_RAWGAIN_VM_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_VM_3_IC_PMU_DBG_RAWGAIN_VM_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_VM_3_IC_PMU_DBG_RAWGAIN_VM_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2UA_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I2UA_3 = 0x58170;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I2UA_3_IC_PMU_DBG_RAWGAIN_I2UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2UA_3_IC_PMU_DBG_RAWGAIN_I2UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2UA_3_IC_PMU_DBG_RAWGAIN_I2UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I20UA_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I20UA_3 = 0x58174;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I20UA_3_IC_PMU_DBG_RAWGAIN_I20UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I20UA_3_IC_PMU_DBG_RAWGAIN_I20UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I20UA_3_IC_PMU_DBG_RAWGAIN_I20UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I200UA_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I200UA_3 = 0x58178;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I200UA_3_IC_PMU_DBG_RAWGAIN_I200UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I200UA_3_IC_PMU_DBG_RAWGAIN_I200UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I200UA_3_IC_PMU_DBG_RAWGAIN_I200UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2MA_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I2MA_3 = 0x5817c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I2MA_3_IC_PMU_DBG_RAWGAIN_I2MA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2MA_3_IC_PMU_DBG_RAWGAIN_I2MA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2MA_3_IC_PMU_DBG_RAWGAIN_I2MA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_DATA_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_DATA_3 = 0x58180;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_DATA_3_IC_ADC_PMU_DATA = 0xffffffff;
        constexpr   int IC_ADC_PMU_DATA_3_IC_ADC_PMU_DATA_OFFSET = 0;
        constexpr   int IC_ADC_PMU_DATA_3_IC_ADC_PMU_DATA_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I25MA_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I25MA_3 = 0x58184;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I25MA_3_IC_PMU_DBG_RAWGAIN_I25MA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I25MA_3_IC_PMU_DBG_RAWGAIN_I25MA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I25MA_3_IC_PMU_DBG_RAWGAIN_I25MA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_SAMPLE_COUNT_3 = 0x58188;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_SAMPLE_COUNT_3_IC_ADC_PMU_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_ADC_PMU_SAMPLE_COUNT_3_IC_ADC_PMU_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_PMU_SAMPLE_COUNT_3_IC_ADC_PMU_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_STATUS_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_STATUS_3 = 0x5818c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_BUSY = 0x1;
        constexpr   int IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_UNDERFLOW = 0x2;
        constexpr   int IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_OVERFLOW = 0x4;
        constexpr   int IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_OVERFLOW_OFFSET = 2;
        constexpr   int IC_ADC_PMU_STATUS_3_IC_ADC_PMU_STATUS_OVERFLOW_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_FREQ_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_SAMPLE_FREQ_3 = 0x58190;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_SAMPLE_FREQ_3_IC_ADC_PMU_SAMPLE_FREQ = 0xffffffff;
        constexpr   int IC_ADC_PMU_SAMPLE_FREQ_3_IC_ADC_PMU_SAMPLE_FREQ_OFFSET = 0;
        constexpr   int IC_ADC_PMU_SAMPLE_FREQ_3_IC_ADC_PMU_SAMPLE_FREQ_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3 = 0x58194;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_MEAS_START_3
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_MEAS_START_3 = 0x581b0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_DAC = 0x1;
        constexpr   int IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_DAC_OFFSET = 0;
        constexpr   int IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_ADC = 0x2;
        constexpr   int IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_ADC_OFFSET = 1;
        constexpr   int IC_PMU_MEAS_START_3_IC_PMU_MEAS_START_ADC_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_START_DLY_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_START_DLY_3 = 0x581ac;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_START_DLY_3_IC_DAC_PMU_START_DLY_DLY = 0x1ff;
        constexpr   int IC_DAC_PMU_START_DLY_3_IC_DAC_PMU_START_DLY_DLY_OFFSET = 0;
        constexpr   int IC_DAC_PMU_START_DLY_3_IC_DAC_PMU_START_DLY_DLY_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_START_DLY_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_START_DLY_3 = 0x581b4;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_START_DLY_3_IC_ADC_PMU_START_DLY_DLY = 0x1ff;
        constexpr   int IC_ADC_PMU_START_DLY_3_IC_ADC_PMU_START_DLY_DLY_OFFSET = 0;
        constexpr   int IC_ADC_PMU_START_DLY_3_IC_ADC_PMU_START_DLY_DLY_RESET = 0x0;
      // End Module Pmu
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER = 0x40034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_IC_PLD_VER_SEL = 0xf;
        constexpr   int IC_PLD_VER_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST = 0x40038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_IC_REG_TEST = 0xffffffff;
        constexpr   int IC_REG_TEST_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_POWERDOWN_REG
        constexpr  XDB::REG_ADDR_TYPE IC_POWERDOWN_REG = 0x40040;
        constexpr   XDB::REG_MASK_TYPE IC_POWERDOWN_REG_IC_POWERDOWN_REG = 0xffffffff;
        constexpr   int IC_POWERDOWN_REG_IC_POWERDOWN_REG_OFFSET = 0;
        constexpr   int IC_POWERDOWN_REG_IC_POWERDOWN_REG_RESET = 0x0;
        // Definitions for System_System::IC_TOP_CSR0
        constexpr  XDB::REG_ADDR_TYPE IC_TOP_CSR0 = 0x40044;
        constexpr   XDB::REG_MASK_TYPE IC_TOP_CSR0_IC_TOP_CSR0_DAC_DCM_CLK = 0x1;
        constexpr   int IC_TOP_CSR0_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0;
        constexpr   int IC_TOP_CSR0_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TRIGGER_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TRIGGER_CTRL = 0x40070;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
      // End Module System
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_1
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_1 = 0x48034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_1_IC_PLD_VER_SEL = 0xf;
        constexpr   int IC_PLD_VER_1_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_1_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_1_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_1_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_1_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_1
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_1 = 0x48038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_1_IC_REG_TEST = 0xffffffff;
        constexpr   int IC_REG_TEST_1_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_1_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_POWERDOWN_REG_1
        constexpr  XDB::REG_ADDR_TYPE IC_POWERDOWN_REG_1 = 0x48040;
        constexpr   XDB::REG_MASK_TYPE IC_POWERDOWN_REG_1_IC_POWERDOWN_REG = 0xffffffff;
        constexpr   int IC_POWERDOWN_REG_1_IC_POWERDOWN_REG_OFFSET = 0;
        constexpr   int IC_POWERDOWN_REG_1_IC_POWERDOWN_REG_RESET = 0x0;
        // Definitions for System_System::IC_TOP_CSR0_1
        constexpr  XDB::REG_ADDR_TYPE IC_TOP_CSR0_1 = 0x48044;
        constexpr   XDB::REG_MASK_TYPE IC_TOP_CSR0_1_IC_TOP_CSR0_DAC_DCM_CLK = 0x1;
        constexpr   int IC_TOP_CSR0_1_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0;
        constexpr   int IC_TOP_CSR0_1_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TRIGGER_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TRIGGER_CTRL_1 = 0x48070;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
      // End Module System
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_2
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_2 = 0x50034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_2_IC_PLD_VER_SEL = 0xf;
        constexpr   int IC_PLD_VER_2_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_2_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_2_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_2_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_2_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_2
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_2 = 0x50038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_2_IC_REG_TEST = 0xffffffff;
        constexpr   int IC_REG_TEST_2_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_2_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_POWERDOWN_REG_2
        constexpr  XDB::REG_ADDR_TYPE IC_POWERDOWN_REG_2 = 0x50040;
        constexpr   XDB::REG_MASK_TYPE IC_POWERDOWN_REG_2_IC_POWERDOWN_REG = 0xffffffff;
        constexpr   int IC_POWERDOWN_REG_2_IC_POWERDOWN_REG_OFFSET = 0;
        constexpr   int IC_POWERDOWN_REG_2_IC_POWERDOWN_REG_RESET = 0x0;
        // Definitions for System_System::IC_TOP_CSR0_2
        constexpr  XDB::REG_ADDR_TYPE IC_TOP_CSR0_2 = 0x50044;
        constexpr   XDB::REG_MASK_TYPE IC_TOP_CSR0_2_IC_TOP_CSR0_DAC_DCM_CLK = 0x1;
        constexpr   int IC_TOP_CSR0_2_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0;
        constexpr   int IC_TOP_CSR0_2_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TRIGGER_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TRIGGER_CTRL_2 = 0x50070;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
      // End Module System
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_3
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_3 = 0x58034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_3_IC_PLD_VER_SEL = 0xf;
        constexpr   int IC_PLD_VER_3_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_3_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_3_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_3_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_3_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_3
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_3 = 0x58038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_3_IC_REG_TEST = 0xffffffff;
        constexpr   int IC_REG_TEST_3_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_3_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_POWERDOWN_REG_3
        constexpr  XDB::REG_ADDR_TYPE IC_POWERDOWN_REG_3 = 0x58040;
        constexpr   XDB::REG_MASK_TYPE IC_POWERDOWN_REG_3_IC_POWERDOWN_REG = 0xffffffff;
        constexpr   int IC_POWERDOWN_REG_3_IC_POWERDOWN_REG_OFFSET = 0;
        constexpr   int IC_POWERDOWN_REG_3_IC_POWERDOWN_REG_RESET = 0x0;
        // Definitions for System_System::IC_TOP_CSR0_3
        constexpr  XDB::REG_ADDR_TYPE IC_TOP_CSR0_3 = 0x58044;
        constexpr   XDB::REG_MASK_TYPE IC_TOP_CSR0_3_IC_TOP_CSR0_DAC_DCM_CLK = 0x1;
        constexpr   int IC_TOP_CSR0_3_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0;
        constexpr   int IC_TOP_CSR0_3_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TRIGGER_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TRIGGER_CTRL_3 = 0x58070;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
        // End Module System
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("MW_IC");
            // Module CalLoads
            myRegs.add(new XDB::RegisterInfo("IC_CAL_LOADS", IC_CAL_LOADS, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_RELAYS_CAL", IC_PMU_RELAYS_CAL, 0, 0xf));
            // Module Alarm
            myRegs.add(new XDB::RegisterInfo("IC_ALARM_CLEAR", IC_ALARM_CLEAR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ALARM_READ", IC_ALARM_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORED_ALARM_ENA", IC_STORED_ALARM_ENA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORED_ALARM_READ", IC_STORED_ALARM_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENA", IC_SUM_ALARM_ENA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORED_ENA", IC_SUM_STORED_ENA, 0, 0xffff));
            // Module Alarm_1
            myRegs.add(new XDB::RegisterInfo("IC_ALARM_CLEAR_1", IC_ALARM_CLEAR_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ALARM_READ_1", IC_ALARM_READ_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORED_ALARM_ENA_1", IC_STORED_ALARM_ENA_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORED_ALARM_READ_1", IC_STORED_ALARM_READ_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENA_1", IC_SUM_ALARM_ENA_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORED_ENA_1", IC_SUM_STORED_ENA_1, 0, 0xffff));
            // Module Alarm_2
            myRegs.add(new XDB::RegisterInfo("IC_ALARM_CLEAR_2", IC_ALARM_CLEAR_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ALARM_READ_2", IC_ALARM_READ_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORED_ALARM_ENA_2", IC_STORED_ALARM_ENA_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORED_ALARM_READ_2", IC_STORED_ALARM_READ_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENA_2", IC_SUM_ALARM_ENA_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORED_ENA_2", IC_SUM_STORED_ENA_2, 0, 0xffff));
            // Module Alarm_3
            myRegs.add(new XDB::RegisterInfo("IC_ALARM_CLEAR_3", IC_ALARM_CLEAR_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ALARM_READ_3", IC_ALARM_READ_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORED_ALARM_ENA_3", IC_STORED_ALARM_ENA_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORED_ALARM_READ_3", IC_STORED_ALARM_READ_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENA_3", IC_SUM_ALARM_ENA_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORED_ENA_3", IC_SUM_STORED_ENA_3, 0, 0xffff));
            // Module Analog
            myRegs.add(new XDB::RegisterInfo("IC_AC_HF_CTRL", IC_AC_HF_CTRL, 0, 0x403b));
            myRegs.add(new XDB::RegisterInfo("IC_AC_LF_CTRL", IC_AC_LF_CTRL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_AC_PMU_DAC_CTRL", IC_AC_PMU_DAC_CTRL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACCU_DATA_HIGH", IC_ADC_ACCU_DATA_HIGH, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACCU_DATA_LOW", IC_ADC_ACCU_DATA_LOW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACTUAL_SAMPLE_COUNT", IC_ADC_ACTUAL_SAMPLE_COUNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_CTRL_REG1", IC_ADC_AD7760_CTRL_REG1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_CTRL_REG2", IC_ADC_AD7760_CTRL_REG2, 0, 0x2f));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_RESET_REG", IC_ADC_AD7760_RESET_REG, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP1_HIGH", IC_ADC_COMP1_HIGH, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP1_LOW", IC_ADC_COMP1_LOW, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP2_HIGH", IC_ADC_COMP2_HIGH, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP2_LOW", IC_ADC_COMP2_LOW, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP_MIN", IC_ADC_COMP_MIN, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CTRL", IC_ADC_CTRL, 0, 0x1fe));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_DECIMATION", IC_ADC_DECIMATION, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_DIRECT", IC_ADC_HF_DIRECT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_DIRECT", IC_ADC_LF_DIRECT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MAX", IC_ADC_MAX, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_RAM_SIZE", IC_ADC_RAM_SIZE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SAMPLE_COUNT", IC_ADC_SAMPLE_COUNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SAMPLE_START_ADDR", IC_ADC_SAMPLE_START_ADDR, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SEGMENT_COUNT", IC_ADC_SEGMENT_COUNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_ACTUAL_SAMPLE_COUNT", IC_DAC_ACTUAL_SAMPLE_COUNT, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CTRL", IC_DAC_CTRL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N", IC_DAC_HF_BASE_N, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P", IC_DAC_HF_BASE_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N", IC_DAC_LF_BASE_N, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P", IC_DAC_LF_BASE_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PICO", IC_DAC_PICO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_END_VALUE", IC_DAC_RAMP_END_VALUE, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_INCREMENT_NEG", IC_DAC_RAMP_INCREMENT_NEG, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_INCREMENT_POS", IC_DAC_RAMP_INCREMENT_POS, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_START_OFFSET_VALUE", IC_DAC_RAMP_START_OFFSET_VALUE, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_START_VALUE", IC_DAC_RAMP_START_VALUE, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAM_SIZE", IC_DAC_RAM_SIZE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_COUNT_HIGH", IC_DAC_SAMPLE_COUNT_HIGH, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_COUNT_LOW", IC_DAC_SAMPLE_COUNT_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_END_ADDR", IC_DAC_SAMPLE_END_ADDR, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_INCREMENT_POS", IC_DAC_SAMPLE_INCREMENT_POS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_START_ADDR", IC_DAC_SAMPLE_START_ADDR, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_START_OFFSET", IC_DAC_SAMPLE_START_OFFSET, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SCALE", IC_DAC_SCALE, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_STATUS", IC_DAC_STATUS, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_TRIGGER_CTRL", IC_DAC_TRIGGER_CTRL, 0, 0x8fff));
            myRegs.add(new XDB::RegisterInfo("IC_UP_DOWN_CHANGE_COUNT", IC_UP_DOWN_CHANGE_COUNT, 0, 0xff));
            // Module Analog_1
            myRegs.add(new XDB::RegisterInfo("IC_AC_HF_CTRL_1", IC_AC_HF_CTRL_1, 0, 0x403b));
            myRegs.add(new XDB::RegisterInfo("IC_AC_LF_CTRL_1", IC_AC_LF_CTRL_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_AC_PMU_DAC_CTRL_1", IC_AC_PMU_DAC_CTRL_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACCU_DATA_HIGH_1", IC_ADC_ACCU_DATA_HIGH_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACCU_DATA_LOW_1", IC_ADC_ACCU_DATA_LOW_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACTUAL_SAMPLE_COUNT_1", IC_ADC_ACTUAL_SAMPLE_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_CTRL_REG1_1", IC_ADC_AD7760_CTRL_REG1_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_CTRL_REG2_1", IC_ADC_AD7760_CTRL_REG2_1, 0, 0x2f));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_RESET_REG_1", IC_ADC_AD7760_RESET_REG_1, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP1_HIGH_1", IC_ADC_COMP1_HIGH_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP1_LOW_1", IC_ADC_COMP1_LOW_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP2_HIGH_1", IC_ADC_COMP2_HIGH_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP2_LOW_1", IC_ADC_COMP2_LOW_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP_MIN_1", IC_ADC_COMP_MIN_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CTRL_1", IC_ADC_CTRL_1, 0, 0x1fe));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_DECIMATION_1", IC_ADC_DECIMATION_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_DIRECT_1", IC_ADC_HF_DIRECT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_DIRECT_1", IC_ADC_LF_DIRECT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MAX_1", IC_ADC_MAX_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_RAM_SIZE_1", IC_ADC_RAM_SIZE_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SAMPLE_COUNT_1", IC_ADC_SAMPLE_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SAMPLE_START_ADDR_1", IC_ADC_SAMPLE_START_ADDR_1, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SEGMENT_COUNT_1", IC_ADC_SEGMENT_COUNT_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_ACTUAL_SAMPLE_COUNT_1", IC_DAC_ACTUAL_SAMPLE_COUNT_1, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CTRL_1", IC_DAC_CTRL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_1", IC_DAC_HF_BASE_N_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_1", IC_DAC_HF_BASE_P_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_1", IC_DAC_LF_BASE_N_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_1", IC_DAC_LF_BASE_P_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PICO_1", IC_DAC_PICO_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_END_VALUE_1", IC_DAC_RAMP_END_VALUE_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_INCREMENT_NEG_1", IC_DAC_RAMP_INCREMENT_NEG_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_INCREMENT_POS_1", IC_DAC_RAMP_INCREMENT_POS_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_START_OFFSET_VALUE_1", IC_DAC_RAMP_START_OFFSET_VALUE_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_START_VALUE_1", IC_DAC_RAMP_START_VALUE_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAM_SIZE_1", IC_DAC_RAM_SIZE_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_COUNT_HIGH_1", IC_DAC_SAMPLE_COUNT_HIGH_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_COUNT_LOW_1", IC_DAC_SAMPLE_COUNT_LOW_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_END_ADDR_1", IC_DAC_SAMPLE_END_ADDR_1, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_INCREMENT_POS_1", IC_DAC_SAMPLE_INCREMENT_POS_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_START_ADDR_1", IC_DAC_SAMPLE_START_ADDR_1, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_START_OFFSET_1", IC_DAC_SAMPLE_START_OFFSET_1, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SCALE_1", IC_DAC_SCALE_1, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_STATUS_1", IC_DAC_STATUS_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_TRIGGER_CTRL_1", IC_DAC_TRIGGER_CTRL_1, 0, 0x8fff));
            myRegs.add(new XDB::RegisterInfo("IC_UP_DOWN_CHANGE_COUNT_1", IC_UP_DOWN_CHANGE_COUNT_1, 0, 0xff));
            // Module Analog_2
            myRegs.add(new XDB::RegisterInfo("IC_AC_HF_CTRL_2", IC_AC_HF_CTRL_2, 0, 0x403b));
            myRegs.add(new XDB::RegisterInfo("IC_AC_LF_CTRL_2", IC_AC_LF_CTRL_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_AC_PMU_DAC_CTRL_2", IC_AC_PMU_DAC_CTRL_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACCU_DATA_HIGH_2", IC_ADC_ACCU_DATA_HIGH_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACCU_DATA_LOW_2", IC_ADC_ACCU_DATA_LOW_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACTUAL_SAMPLE_COUNT_2", IC_ADC_ACTUAL_SAMPLE_COUNT_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_CTRL_REG1_2", IC_ADC_AD7760_CTRL_REG1_2, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_CTRL_REG2_2", IC_ADC_AD7760_CTRL_REG2_2, 0, 0x2f));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_RESET_REG_2", IC_ADC_AD7760_RESET_REG_2, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP1_HIGH_2", IC_ADC_COMP1_HIGH_2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP1_LOW_2", IC_ADC_COMP1_LOW_2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP2_HIGH_2", IC_ADC_COMP2_HIGH_2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP2_LOW_2", IC_ADC_COMP2_LOW_2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP_MIN_2", IC_ADC_COMP_MIN_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CTRL_2", IC_ADC_CTRL_2, 0, 0x1fe));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_DECIMATION_2", IC_ADC_DECIMATION_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_DIRECT_2", IC_ADC_HF_DIRECT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_DIRECT_2", IC_ADC_LF_DIRECT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MAX_2", IC_ADC_MAX_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_RAM_SIZE_2", IC_ADC_RAM_SIZE_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SAMPLE_COUNT_2", IC_ADC_SAMPLE_COUNT_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SAMPLE_START_ADDR_2", IC_ADC_SAMPLE_START_ADDR_2, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SEGMENT_COUNT_2", IC_ADC_SEGMENT_COUNT_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_ACTUAL_SAMPLE_COUNT_2", IC_DAC_ACTUAL_SAMPLE_COUNT_2, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CTRL_2", IC_DAC_CTRL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_2", IC_DAC_HF_BASE_N_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_2", IC_DAC_HF_BASE_P_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_2", IC_DAC_LF_BASE_N_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_2", IC_DAC_LF_BASE_P_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PICO_2", IC_DAC_PICO_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_END_VALUE_2", IC_DAC_RAMP_END_VALUE_2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_INCREMENT_NEG_2", IC_DAC_RAMP_INCREMENT_NEG_2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_INCREMENT_POS_2", IC_DAC_RAMP_INCREMENT_POS_2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_START_OFFSET_VALUE_2", IC_DAC_RAMP_START_OFFSET_VALUE_2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_START_VALUE_2", IC_DAC_RAMP_START_VALUE_2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAM_SIZE_2", IC_DAC_RAM_SIZE_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_COUNT_HIGH_2", IC_DAC_SAMPLE_COUNT_HIGH_2, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_COUNT_LOW_2", IC_DAC_SAMPLE_COUNT_LOW_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_END_ADDR_2", IC_DAC_SAMPLE_END_ADDR_2, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_INCREMENT_POS_2", IC_DAC_SAMPLE_INCREMENT_POS_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_START_ADDR_2", IC_DAC_SAMPLE_START_ADDR_2, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_START_OFFSET_2", IC_DAC_SAMPLE_START_OFFSET_2, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SCALE_2", IC_DAC_SCALE_2, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_STATUS_2", IC_DAC_STATUS_2, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_TRIGGER_CTRL_2", IC_DAC_TRIGGER_CTRL_2, 0, 0x8fff));
            myRegs.add(new XDB::RegisterInfo("IC_UP_DOWN_CHANGE_COUNT_2", IC_UP_DOWN_CHANGE_COUNT_2, 0, 0xff));
            // Module Analog_3
            myRegs.add(new XDB::RegisterInfo("IC_AC_HF_CTRL_3", IC_AC_HF_CTRL_3, 0, 0x403b));
            myRegs.add(new XDB::RegisterInfo("IC_AC_LF_CTRL_3", IC_AC_LF_CTRL_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_AC_PMU_DAC_CTRL_3", IC_AC_PMU_DAC_CTRL_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACCU_DATA_HIGH_3", IC_ADC_ACCU_DATA_HIGH_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACCU_DATA_LOW_3", IC_ADC_ACCU_DATA_LOW_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACTUAL_SAMPLE_COUNT_3", IC_ADC_ACTUAL_SAMPLE_COUNT_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_CTRL_REG1_3", IC_ADC_AD7760_CTRL_REG1_3, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_CTRL_REG2_3", IC_ADC_AD7760_CTRL_REG2_3, 0, 0x2f));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_RESET_REG_3", IC_ADC_AD7760_RESET_REG_3, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP1_HIGH_3", IC_ADC_COMP1_HIGH_3, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP1_LOW_3", IC_ADC_COMP1_LOW_3, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP2_HIGH_3", IC_ADC_COMP2_HIGH_3, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP2_LOW_3", IC_ADC_COMP2_LOW_3, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP_MIN_3", IC_ADC_COMP_MIN_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CTRL_3", IC_ADC_CTRL_3, 0, 0x1fe));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_DECIMATION_3", IC_ADC_DECIMATION_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_DIRECT_3", IC_ADC_HF_DIRECT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_DIRECT_3", IC_ADC_LF_DIRECT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MAX_3", IC_ADC_MAX_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_RAM_SIZE_3", IC_ADC_RAM_SIZE_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SAMPLE_COUNT_3", IC_ADC_SAMPLE_COUNT_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SAMPLE_START_ADDR_3", IC_ADC_SAMPLE_START_ADDR_3, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SEGMENT_COUNT_3", IC_ADC_SEGMENT_COUNT_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_ACTUAL_SAMPLE_COUNT_3", IC_DAC_ACTUAL_SAMPLE_COUNT_3, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CTRL_3", IC_DAC_CTRL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_3", IC_DAC_HF_BASE_N_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_3", IC_DAC_HF_BASE_P_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_3", IC_DAC_LF_BASE_N_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_3", IC_DAC_LF_BASE_P_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PICO_3", IC_DAC_PICO_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_END_VALUE_3", IC_DAC_RAMP_END_VALUE_3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_INCREMENT_NEG_3", IC_DAC_RAMP_INCREMENT_NEG_3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_INCREMENT_POS_3", IC_DAC_RAMP_INCREMENT_POS_3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_START_OFFSET_VALUE_3", IC_DAC_RAMP_START_OFFSET_VALUE_3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_START_VALUE_3", IC_DAC_RAMP_START_VALUE_3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAM_SIZE_3", IC_DAC_RAM_SIZE_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_COUNT_HIGH_3", IC_DAC_SAMPLE_COUNT_HIGH_3, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_COUNT_LOW_3", IC_DAC_SAMPLE_COUNT_LOW_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_END_ADDR_3", IC_DAC_SAMPLE_END_ADDR_3, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_INCREMENT_POS_3", IC_DAC_SAMPLE_INCREMENT_POS_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_START_ADDR_3", IC_DAC_SAMPLE_START_ADDR_3, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_START_OFFSET_3", IC_DAC_SAMPLE_START_OFFSET_3, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SCALE_3", IC_DAC_SCALE_3, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_STATUS_3", IC_DAC_STATUS_3, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_TRIGGER_CTRL_3", IC_DAC_TRIGGER_CTRL_3, 0, 0x8fff));
            myRegs.add(new XDB::RegisterInfo("IC_UP_DOWN_CHANGE_COUNT_3", IC_UP_DOWN_CHANGE_COUNT_3, 0, 0xff));
            // Module Cal
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_CSR", IC_ADC_CAL_RAM_CSR, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_IDELAY", IC_ADC_CAL_RAM_IDELAY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_PIPE_SEL", IC_ADC_CAL_RAM_PIPE_SEL, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_GAIN_CAL", IC_ADC_HF_GAIN_CAL, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_OFFSET_CAL", IC_ADC_HF_OFFSET_CAL, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_GAIN_CAL", IC_ADC_LF_GAIN_CAL, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_OFFSET_CAL", IC_ADC_LF_OFFSET_CAL, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_MEAS_GAIN_CAL", IC_ADC_PMU_MEAS_GAIN_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_MEAS_OFFSET_CAL", IC_ADC_PMU_MEAS_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_CSR", IC_DAC_CAL_RAM_CSR, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_IDELAY", IC_DAC_CAL_RAM_IDELAY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_PIPE_SEL", IC_DAC_CAL_RAM_PIPE_SEL, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_GAIN_CAL", IC_DAC_HF_BASE_N_GAIN_CAL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_OFFSET_CAL", IC_DAC_HF_BASE_N_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_GAIN_CAL", IC_DAC_HF_BASE_P_GAIN_CAL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_OFFSET_CAL", IC_DAC_HF_BASE_P_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_GAIN_CAL", IC_DAC_HF_GAIN_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_OFFSET_CAL", IC_DAC_HF_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_GAIN_CAL", IC_DAC_LF_BASE_N_GAIN_CAL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_OFFSET_CAL", IC_DAC_LF_BASE_N_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_GAIN_CAL", IC_DAC_LF_BASE_P_GAIN_CAL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_OFFSET_CAL", IC_DAC_LF_BASE_P_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_GAIN_CAL", IC_DAC_LF_GAIN_CAL, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_OFFSET_CAL", IC_DAC_LF_OFFSET_CAL, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_MEAS_GAIN_CAL", IC_DAC_PMU_MEAS_GAIN_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_MEAS_OFFSET_CAL", IC_DAC_PMU_MEAS_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_GAIN_CAL", IC_PMU_GAIN_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_OFFSET_CAL", IC_PMU_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_TESTLOADS_SPI", IC_TESTLOADS_SPI, 0, 0xf));
            // Module Cal_1
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_CSR_1", IC_ADC_CAL_RAM_CSR_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_IDELAY_1", IC_ADC_CAL_RAM_IDELAY_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_PIPE_SEL_1", IC_ADC_CAL_RAM_PIPE_SEL_1, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_GAIN_CAL_1", IC_ADC_HF_GAIN_CAL_1, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_OFFSET_CAL_1", IC_ADC_HF_OFFSET_CAL_1, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_GAIN_CAL_1", IC_ADC_LF_GAIN_CAL_1, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_OFFSET_CAL_1", IC_ADC_LF_OFFSET_CAL_1, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_MEAS_GAIN_CAL_1", IC_ADC_PMU_MEAS_GAIN_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_MEAS_OFFSET_CAL_1", IC_ADC_PMU_MEAS_OFFSET_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_CSR_1", IC_DAC_CAL_RAM_CSR_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_IDELAY_1", IC_DAC_CAL_RAM_IDELAY_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_PIPE_SEL_1", IC_DAC_CAL_RAM_PIPE_SEL_1, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_GAIN_CAL_1", IC_DAC_HF_BASE_N_GAIN_CAL_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_OFFSET_CAL_1", IC_DAC_HF_BASE_N_OFFSET_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_GAIN_CAL_1", IC_DAC_HF_BASE_P_GAIN_CAL_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_OFFSET_CAL_1", IC_DAC_HF_BASE_P_OFFSET_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_GAIN_CAL_1", IC_DAC_HF_GAIN_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_OFFSET_CAL_1", IC_DAC_HF_OFFSET_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_GAIN_CAL_1", IC_DAC_LF_BASE_N_GAIN_CAL_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_OFFSET_CAL_1", IC_DAC_LF_BASE_N_OFFSET_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_GAIN_CAL_1", IC_DAC_LF_BASE_P_GAIN_CAL_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_OFFSET_CAL_1", IC_DAC_LF_BASE_P_OFFSET_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_GAIN_CAL_1", IC_DAC_LF_GAIN_CAL_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_OFFSET_CAL_1", IC_DAC_LF_OFFSET_CAL_1, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_MEAS_GAIN_CAL_1", IC_DAC_PMU_MEAS_GAIN_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_MEAS_OFFSET_CAL_1", IC_DAC_PMU_MEAS_OFFSET_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_GAIN_CAL_1", IC_PMU_GAIN_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_OFFSET_CAL_1", IC_PMU_OFFSET_CAL_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_TESTLOADS_SPI_1", IC_TESTLOADS_SPI_1, 0, 0xf));
            // Module Cal_2
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_CSR_2", IC_ADC_CAL_RAM_CSR_2, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_IDELAY_2", IC_ADC_CAL_RAM_IDELAY_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_PIPE_SEL_2", IC_ADC_CAL_RAM_PIPE_SEL_2, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_GAIN_CAL_2", IC_ADC_HF_GAIN_CAL_2, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_OFFSET_CAL_2", IC_ADC_HF_OFFSET_CAL_2, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_GAIN_CAL_2", IC_ADC_LF_GAIN_CAL_2, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_OFFSET_CAL_2", IC_ADC_LF_OFFSET_CAL_2, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_MEAS_GAIN_CAL_2", IC_ADC_PMU_MEAS_GAIN_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_MEAS_OFFSET_CAL_2", IC_ADC_PMU_MEAS_OFFSET_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_CSR_2", IC_DAC_CAL_RAM_CSR_2, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_IDELAY_2", IC_DAC_CAL_RAM_IDELAY_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_PIPE_SEL_2", IC_DAC_CAL_RAM_PIPE_SEL_2, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_GAIN_CAL_2", IC_DAC_HF_BASE_N_GAIN_CAL_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_OFFSET_CAL_2", IC_DAC_HF_BASE_N_OFFSET_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_GAIN_CAL_2", IC_DAC_HF_BASE_P_GAIN_CAL_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_OFFSET_CAL_2", IC_DAC_HF_BASE_P_OFFSET_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_GAIN_CAL_2", IC_DAC_HF_GAIN_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_OFFSET_CAL_2", IC_DAC_HF_OFFSET_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_GAIN_CAL_2", IC_DAC_LF_BASE_N_GAIN_CAL_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_OFFSET_CAL_2", IC_DAC_LF_BASE_N_OFFSET_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_GAIN_CAL_2", IC_DAC_LF_BASE_P_GAIN_CAL_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_OFFSET_CAL_2", IC_DAC_LF_BASE_P_OFFSET_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_GAIN_CAL_2", IC_DAC_LF_GAIN_CAL_2, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_OFFSET_CAL_2", IC_DAC_LF_OFFSET_CAL_2, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_MEAS_GAIN_CAL_2", IC_DAC_PMU_MEAS_GAIN_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_MEAS_OFFSET_CAL_2", IC_DAC_PMU_MEAS_OFFSET_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_GAIN_CAL_2", IC_PMU_GAIN_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_OFFSET_CAL_2", IC_PMU_OFFSET_CAL_2, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_TESTLOADS_SPI_2", IC_TESTLOADS_SPI_2, 0, 0xf));
            // Module Cal_3
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_CSR_3", IC_ADC_CAL_RAM_CSR_3, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_IDELAY_3", IC_ADC_CAL_RAM_IDELAY_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_PIPE_SEL_3", IC_ADC_CAL_RAM_PIPE_SEL_3, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_GAIN_CAL_3", IC_ADC_HF_GAIN_CAL_3, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_OFFSET_CAL_3", IC_ADC_HF_OFFSET_CAL_3, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_GAIN_CAL_3", IC_ADC_LF_GAIN_CAL_3, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_OFFSET_CAL_3", IC_ADC_LF_OFFSET_CAL_3, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_MEAS_GAIN_CAL_3", IC_ADC_PMU_MEAS_GAIN_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_MEAS_OFFSET_CAL_3", IC_ADC_PMU_MEAS_OFFSET_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_CSR_3", IC_DAC_CAL_RAM_CSR_3, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_IDELAY_3", IC_DAC_CAL_RAM_IDELAY_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_PIPE_SEL_3", IC_DAC_CAL_RAM_PIPE_SEL_3, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_GAIN_CAL_3", IC_DAC_HF_BASE_N_GAIN_CAL_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_OFFSET_CAL_3", IC_DAC_HF_BASE_N_OFFSET_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_GAIN_CAL_3", IC_DAC_HF_BASE_P_GAIN_CAL_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_OFFSET_CAL_3", IC_DAC_HF_BASE_P_OFFSET_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_GAIN_CAL_3", IC_DAC_HF_GAIN_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_OFFSET_CAL_3", IC_DAC_HF_OFFSET_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_GAIN_CAL_3", IC_DAC_LF_BASE_N_GAIN_CAL_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_OFFSET_CAL_3", IC_DAC_LF_BASE_N_OFFSET_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_GAIN_CAL_3", IC_DAC_LF_BASE_P_GAIN_CAL_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_OFFSET_CAL_3", IC_DAC_LF_BASE_P_OFFSET_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_GAIN_CAL_3", IC_DAC_LF_GAIN_CAL_3, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_OFFSET_CAL_3", IC_DAC_LF_OFFSET_CAL_3, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_MEAS_GAIN_CAL_3", IC_DAC_PMU_MEAS_GAIN_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_MEAS_OFFSET_CAL_3", IC_DAC_PMU_MEAS_OFFSET_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_GAIN_CAL_3", IC_PMU_GAIN_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_OFFSET_CAL_3", IC_PMU_OFFSET_CAL_3, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_TESTLOADS_SPI_3", IC_TESTLOADS_SPI_3, 0, 0xf));
            // Module Clock
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CLK_START_PHASE", IC_ADC_CLK_START_PHASE, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HIGH_CNT", IC_ADC_HIGH_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LOW_CNT", IC_ADC_LOW_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLK_CTRL", IC_CLK_CTRL, 0, 0x777));
            myRegs.add(new XDB::RegisterInfo("IC_CLK_ENA", IC_CLK_ENA, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CLK_START_PHASE", IC_DAC_CLK_START_PHASE, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HIGH_CNT", IC_DAC_HIGH_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LOW_CNT", IC_DAC_LOW_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_CLK_START_PHASE", IC_GGS_CLK_START_PHASE, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_HIGH_CNT", IC_GGS_HIGH_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_LOW_CNT", IC_GGS_LOW_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_CLK", IC_MEAS_ADC_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_PAR_CLK", IC_MEAS_ADC_PAR_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_RAM_DATA_CLK", IC_MEAS_ADC_RAM_DATA_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_CLK", IC_MEAS_DAC_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_PAR_CLK", IC_MEAS_DAC_PAR_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_RAM_DATA_CLK", IC_MEAS_DAC_RAM_DATA_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_RX_PAR_CLK", IC_MEAS_DATA_RX_PAR_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_TX_PAR_CLK", IC_MEAS_DATA_TX_PAR_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DCM_DAC_CLK", IC_MEAS_DCM_DAC_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TRIGGER_RX_PAR_CLK", IC_MEAS_TRIGGER_RX_PAR_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TRIGGER_TX_PAR_CLK", IC_MEAS_TRIGGER_TX_PAR_CLK, 0, 0xffffffff));
            // Module Clock_1
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CLK_START_PHASE_1", IC_ADC_CLK_START_PHASE_1, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HIGH_CNT_1", IC_ADC_HIGH_CNT_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LOW_CNT_1", IC_ADC_LOW_CNT_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLK_CTRL_1", IC_CLK_CTRL_1, 0, 0x777));
            myRegs.add(new XDB::RegisterInfo("IC_CLK_ENA_1", IC_CLK_ENA_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CLK_START_PHASE_1", IC_DAC_CLK_START_PHASE_1, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HIGH_CNT_1", IC_DAC_HIGH_CNT_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LOW_CNT_1", IC_DAC_LOW_CNT_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_CLK_START_PHASE_1", IC_GGS_CLK_START_PHASE_1, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_HIGH_CNT_1", IC_GGS_HIGH_CNT_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_LOW_CNT_1", IC_GGS_LOW_CNT_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_CLK_1", IC_MEAS_ADC_CLK_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_PAR_CLK_1", IC_MEAS_ADC_PAR_CLK_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_RAM_DATA_CLK_1", IC_MEAS_ADC_RAM_DATA_CLK_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_CLK_1", IC_MEAS_DAC_CLK_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_PAR_CLK_1", IC_MEAS_DAC_PAR_CLK_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_RAM_DATA_CLK_1", IC_MEAS_DAC_RAM_DATA_CLK_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_RX_PAR_CLK_1", IC_MEAS_DATA_RX_PAR_CLK_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_TX_PAR_CLK_1", IC_MEAS_DATA_TX_PAR_CLK_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DCM_DAC_CLK_1", IC_MEAS_DCM_DAC_CLK_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TRIGGER_RX_PAR_CLK_1", IC_MEAS_TRIGGER_RX_PAR_CLK_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TRIGGER_TX_PAR_CLK_1", IC_MEAS_TRIGGER_TX_PAR_CLK_1, 0, 0xffffffff));
            // Module Clock_2
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CLK_START_PHASE_2", IC_ADC_CLK_START_PHASE_2, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HIGH_CNT_2", IC_ADC_HIGH_CNT_2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LOW_CNT_2", IC_ADC_LOW_CNT_2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLK_CTRL_2", IC_CLK_CTRL_2, 0, 0x777));
            myRegs.add(new XDB::RegisterInfo("IC_CLK_ENA_2", IC_CLK_ENA_2, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CLK_START_PHASE_2", IC_DAC_CLK_START_PHASE_2, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HIGH_CNT_2", IC_DAC_HIGH_CNT_2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LOW_CNT_2", IC_DAC_LOW_CNT_2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_CLK_START_PHASE_2", IC_GGS_CLK_START_PHASE_2, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_HIGH_CNT_2", IC_GGS_HIGH_CNT_2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_LOW_CNT_2", IC_GGS_LOW_CNT_2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_CLK_2", IC_MEAS_ADC_CLK_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_PAR_CLK_2", IC_MEAS_ADC_PAR_CLK_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_RAM_DATA_CLK_2", IC_MEAS_ADC_RAM_DATA_CLK_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_CLK_2", IC_MEAS_DAC_CLK_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_PAR_CLK_2", IC_MEAS_DAC_PAR_CLK_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_RAM_DATA_CLK_2", IC_MEAS_DAC_RAM_DATA_CLK_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_RX_PAR_CLK_2", IC_MEAS_DATA_RX_PAR_CLK_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_TX_PAR_CLK_2", IC_MEAS_DATA_TX_PAR_CLK_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DCM_DAC_CLK_2", IC_MEAS_DCM_DAC_CLK_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TRIGGER_RX_PAR_CLK_2", IC_MEAS_TRIGGER_RX_PAR_CLK_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TRIGGER_TX_PAR_CLK_2", IC_MEAS_TRIGGER_TX_PAR_CLK_2, 0, 0xffffffff));
            // Module Clock_3
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CLK_START_PHASE_3", IC_ADC_CLK_START_PHASE_3, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HIGH_CNT_3", IC_ADC_HIGH_CNT_3, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LOW_CNT_3", IC_ADC_LOW_CNT_3, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLK_CTRL_3", IC_CLK_CTRL_3, 0, 0x777));
            myRegs.add(new XDB::RegisterInfo("IC_CLK_ENA_3", IC_CLK_ENA_3, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CLK_START_PHASE_3", IC_DAC_CLK_START_PHASE_3, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HIGH_CNT_3", IC_DAC_HIGH_CNT_3, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LOW_CNT_3", IC_DAC_LOW_CNT_3, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_CLK_START_PHASE_3", IC_GGS_CLK_START_PHASE_3, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_HIGH_CNT_3", IC_GGS_HIGH_CNT_3, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_LOW_CNT_3", IC_GGS_LOW_CNT_3, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_CLK_3", IC_MEAS_ADC_CLK_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_PAR_CLK_3", IC_MEAS_ADC_PAR_CLK_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_RAM_DATA_CLK_3", IC_MEAS_ADC_RAM_DATA_CLK_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_CLK_3", IC_MEAS_DAC_CLK_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_PAR_CLK_3", IC_MEAS_DAC_PAR_CLK_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_RAM_DATA_CLK_3", IC_MEAS_DAC_RAM_DATA_CLK_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_RX_PAR_CLK_3", IC_MEAS_DATA_RX_PAR_CLK_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_TX_PAR_CLK_3", IC_MEAS_DATA_TX_PAR_CLK_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DCM_DAC_CLK_3", IC_MEAS_DCM_DAC_CLK_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TRIGGER_RX_PAR_CLK_3", IC_MEAS_TRIGGER_RX_PAR_CLK_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TRIGGER_TX_PAR_CLK_3", IC_MEAS_TRIGGER_TX_PAR_CLK_3, 0, 0xffffffff));
            // Module Dds
            myRegs.add(new XDB::RegisterInfo("IC_CFR1", IC_CFR1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CFR2_HIGH", IC_CFR2_HIGH, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CFR2_LOW", IC_CFR2_LOW, 0, 0xfffdff38));
            myRegs.add(new XDB::RegisterInfo("IC_FDFTW", IC_FDFTW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_FSRR", IC_FSRR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR0_HIGH", IC_PCR0_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR0_LOW", IC_PCR0_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR1_HIGH", IC_PCR1_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR1_LOW", IC_PCR1_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR2_HIGH", IC_PCR2_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR2_LOW", IC_PCR2_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR3_HIGH", IC_PCR3_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR3_LOW", IC_PCR3_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR4_HIGH", IC_PCR4_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR4_LOW", IC_PCR4_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR5_HIGH", IC_PCR5_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR5_LOW", IC_PCR5_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR6_HIGH", IC_PCR6_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR6_LOW", IC_PCR6_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR7_HIGH", IC_PCR7_HIGH, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR7_LOW", IC_PCR7_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_RDFTW", IC_RDFTW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_RSRR", IC_RSRR, 0, 0xffffffff));
            // Module Dds_1
            myRegs.add(new XDB::RegisterInfo("IC_CFR1_1", IC_CFR1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CFR2_HIGH_1", IC_CFR2_HIGH_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CFR2_LOW_1", IC_CFR2_LOW_1, 0, 0xfffdff38));
            myRegs.add(new XDB::RegisterInfo("IC_FDFTW_1", IC_FDFTW_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_FSRR_1", IC_FSRR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR0_HIGH_1", IC_PCR0_HIGH_1, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR0_LOW_1", IC_PCR0_LOW_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR1_HIGH_1", IC_PCR1_HIGH_1, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR1_LOW_1", IC_PCR1_LOW_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR2_HIGH_1", IC_PCR2_HIGH_1, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR2_LOW_1", IC_PCR2_LOW_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR3_HIGH_1", IC_PCR3_HIGH_1, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR3_LOW_1", IC_PCR3_LOW_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR4_HIGH_1", IC_PCR4_HIGH_1, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR4_LOW_1", IC_PCR4_LOW_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR5_HIGH_1", IC_PCR5_HIGH_1, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR5_LOW_1", IC_PCR5_LOW_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR6_HIGH_1", IC_PCR6_HIGH_1, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR6_LOW_1", IC_PCR6_LOW_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR7_HIGH_1", IC_PCR7_HIGH_1, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR7_LOW_1", IC_PCR7_LOW_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_RDFTW_1", IC_RDFTW_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_RSRR_1", IC_RSRR_1, 0, 0xffffffff));
            // Module Dds_2
            myRegs.add(new XDB::RegisterInfo("IC_CFR1_2", IC_CFR1_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CFR2_HIGH_2", IC_CFR2_HIGH_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CFR2_LOW_2", IC_CFR2_LOW_2, 0, 0xfffdff38));
            myRegs.add(new XDB::RegisterInfo("IC_FDFTW_2", IC_FDFTW_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_FSRR_2", IC_FSRR_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR0_HIGH_2", IC_PCR0_HIGH_2, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR0_LOW_2", IC_PCR0_LOW_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR1_HIGH_2", IC_PCR1_HIGH_2, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR1_LOW_2", IC_PCR1_LOW_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR2_HIGH_2", IC_PCR2_HIGH_2, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR2_LOW_2", IC_PCR2_LOW_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR3_HIGH_2", IC_PCR3_HIGH_2, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR3_LOW_2", IC_PCR3_LOW_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR4_HIGH_2", IC_PCR4_HIGH_2, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR4_LOW_2", IC_PCR4_LOW_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR5_HIGH_2", IC_PCR5_HIGH_2, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR5_LOW_2", IC_PCR5_LOW_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR6_HIGH_2", IC_PCR6_HIGH_2, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR6_LOW_2", IC_PCR6_LOW_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR7_HIGH_2", IC_PCR7_HIGH_2, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR7_LOW_2", IC_PCR7_LOW_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_RDFTW_2", IC_RDFTW_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_RSRR_2", IC_RSRR_2, 0, 0xffffffff));
            // Module Dds_3
            myRegs.add(new XDB::RegisterInfo("IC_CFR1_3", IC_CFR1_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CFR2_HIGH_3", IC_CFR2_HIGH_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CFR2_LOW_3", IC_CFR2_LOW_3, 0, 0xfffdff38));
            myRegs.add(new XDB::RegisterInfo("IC_FDFTW_3", IC_FDFTW_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_FSRR_3", IC_FSRR_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR0_HIGH_3", IC_PCR0_HIGH_3, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR0_LOW_3", IC_PCR0_LOW_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR1_HIGH_3", IC_PCR1_HIGH_3, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR1_LOW_3", IC_PCR1_LOW_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR2_HIGH_3", IC_PCR2_HIGH_3, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR2_LOW_3", IC_PCR2_LOW_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR3_HIGH_3", IC_PCR3_HIGH_3, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR3_LOW_3", IC_PCR3_LOW_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR4_HIGH_3", IC_PCR4_HIGH_3, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR4_LOW_3", IC_PCR4_LOW_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR5_HIGH_3", IC_PCR5_HIGH_3, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR5_LOW_3", IC_PCR5_LOW_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR6_HIGH_3", IC_PCR6_HIGH_3, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR6_LOW_3", IC_PCR6_LOW_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR7_HIGH_3", IC_PCR7_HIGH_3, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR7_LOW_3", IC_PCR7_LOW_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_RDFTW_3", IC_RDFTW_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_RSRR_3", IC_RSRR_3, 0, 0xffffffff));
            // Module Memory
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BLOCK_COUNT", IC_ADC_MEM_ADDR_BLOCK_COUNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_R", IC_ADC_MEM_ADDR_BUS_R, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_W", IC_ADC_MEM_ADDR_BUS_W, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_BLOCK_XFER_CSR", IC_ADC_MEM_BLOCK_XFER_CSR, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_R", IC_ADC_MEM_DATA_R, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_W", IC_ADC_MEM_DATA_W, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_R", IC_ADC_MEM_SYNC_R, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_W", IC_ADC_MEM_SYNC_W, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BLOCK_COUNT", IC_DAC_MEM_ADDR_BLOCK_COUNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_R", IC_DAC_MEM_ADDR_BUS_R, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_W", IC_DAC_MEM_ADDR_BUS_W, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_BLOCK_XFER_CSR", IC_DAC_MEM_BLOCK_XFER_CSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_R", IC_DAC_MEM_DATA_R, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_W", IC_DAC_MEM_DATA_W, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_R", IC_DAC_MEM_SYNC_R, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_W", IC_DAC_MEM_SYNC_W, 0, 0xf));
            // Module Memory_1
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BLOCK_COUNT_1", IC_ADC_MEM_ADDR_BLOCK_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_R_1", IC_ADC_MEM_ADDR_BUS_R_1, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_W_1", IC_ADC_MEM_ADDR_BUS_W_1, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_BLOCK_XFER_CSR_1", IC_ADC_MEM_BLOCK_XFER_CSR_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_R_1", IC_ADC_MEM_DATA_R_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_W_1", IC_ADC_MEM_DATA_W_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_R_1", IC_ADC_MEM_SYNC_R_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_W_1", IC_ADC_MEM_SYNC_W_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BLOCK_COUNT_1", IC_DAC_MEM_ADDR_BLOCK_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_R_1", IC_DAC_MEM_ADDR_BUS_R_1, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_W_1", IC_DAC_MEM_ADDR_BUS_W_1, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_BLOCK_XFER_CSR_1", IC_DAC_MEM_BLOCK_XFER_CSR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_R_1", IC_DAC_MEM_DATA_R_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_W_1", IC_DAC_MEM_DATA_W_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_R_1", IC_DAC_MEM_SYNC_R_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_W_1", IC_DAC_MEM_SYNC_W_1, 0, 0xf));
            // Module Memory_2
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BLOCK_COUNT_2", IC_ADC_MEM_ADDR_BLOCK_COUNT_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_R_2", IC_ADC_MEM_ADDR_BUS_R_2, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_W_2", IC_ADC_MEM_ADDR_BUS_W_2, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_BLOCK_XFER_CSR_2", IC_ADC_MEM_BLOCK_XFER_CSR_2, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_R_2", IC_ADC_MEM_DATA_R_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_W_2", IC_ADC_MEM_DATA_W_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_R_2", IC_ADC_MEM_SYNC_R_2, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_W_2", IC_ADC_MEM_SYNC_W_2, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BLOCK_COUNT_2", IC_DAC_MEM_ADDR_BLOCK_COUNT_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_R_2", IC_DAC_MEM_ADDR_BUS_R_2, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_W_2", IC_DAC_MEM_ADDR_BUS_W_2, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_BLOCK_XFER_CSR_2", IC_DAC_MEM_BLOCK_XFER_CSR_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_R_2", IC_DAC_MEM_DATA_R_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_W_2", IC_DAC_MEM_DATA_W_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_R_2", IC_DAC_MEM_SYNC_R_2, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_W_2", IC_DAC_MEM_SYNC_W_2, 0, 0xf));
            // Module Memory_3
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BLOCK_COUNT_3", IC_ADC_MEM_ADDR_BLOCK_COUNT_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_R_3", IC_ADC_MEM_ADDR_BUS_R_3, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_W_3", IC_ADC_MEM_ADDR_BUS_W_3, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_BLOCK_XFER_CSR_3", IC_ADC_MEM_BLOCK_XFER_CSR_3, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_R_3", IC_ADC_MEM_DATA_R_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_W_3", IC_ADC_MEM_DATA_W_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_R_3", IC_ADC_MEM_SYNC_R_3, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_W_3", IC_ADC_MEM_SYNC_W_3, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BLOCK_COUNT_3", IC_DAC_MEM_ADDR_BLOCK_COUNT_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_R_3", IC_DAC_MEM_ADDR_BUS_R_3, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_W_3", IC_DAC_MEM_ADDR_BUS_W_3, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_BLOCK_XFER_CSR_3", IC_DAC_MEM_BLOCK_XFER_CSR_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_R_3", IC_DAC_MEM_DATA_R_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_W_3", IC_DAC_MEM_DATA_W_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_R_3", IC_DAC_MEM_SYNC_R_3, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_W_3", IC_DAC_MEM_SYNC_W_3, 0, 0xf));
            // Module Mux
            myRegs.add(new XDB::RegisterInfo("IC_IO_MUX_RELAYS1", IC_IO_MUX_RELAYS1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_IO_MUX_RELAYS2", IC_IO_MUX_RELAYS2, 0, 0xffff));
            // Module Mux_1
            myRegs.add(new XDB::RegisterInfo("IC_IO_MUX_RELAYS1_1", IC_IO_MUX_RELAYS1_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_IO_MUX_RELAYS2_1", IC_IO_MUX_RELAYS2_1, 0, 0xffff));
            // Module Mux_2
            myRegs.add(new XDB::RegisterInfo("IC_IO_MUX_RELAYS1_2", IC_IO_MUX_RELAYS1_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_IO_MUX_RELAYS2_2", IC_IO_MUX_RELAYS2_2, 0, 0xffff));
            // Module Mux_3
            myRegs.add(new XDB::RegisterInfo("IC_IO_MUX_RELAYS1_3", IC_IO_MUX_RELAYS1_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_IO_MUX_RELAYS2_3", IC_IO_MUX_RELAYS2_3, 0, 0xffff));
            // Module Pmu
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_ACTUAL_SAMPLE_COUNT", IC_ADC_PMU_ACTUAL_SAMPLE_COUNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CLAMP_N", IC_ADC_PMU_CLAMP_N, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CLAMP_P", IC_ADC_PMU_CLAMP_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CTRL", IC_ADC_PMU_CTRL, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_DATA", IC_ADC_PMU_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_IFORCE", IC_ADC_PMU_IFORCE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_SAMPLE_COUNT", IC_ADC_PMU_SAMPLE_COUNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_SAMPLE_FREQ", IC_ADC_PMU_SAMPLE_FREQ, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_START_DLY", IC_ADC_PMU_START_DLY, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_STATUS", IC_ADC_PMU_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_VFORCE", IC_ADC_PMU_VFORCE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_ACTUAL_SAMPLE_COUNT", IC_DAC_PMU_ACTUAL_SAMPLE_COUNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CLAMP_N", IC_DAC_PMU_CLAMP_N, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CLAMP_P", IC_DAC_PMU_CLAMP_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CTRL", IC_DAC_PMU_CTRL, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_DATA", IC_DAC_PMU_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_IFORCE", IC_DAC_PMU_IFORCE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_SAMPLE_COUNT", IC_DAC_PMU_SAMPLE_COUNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_SAMPLE_FREQ", IC_DAC_PMU_SAMPLE_FREQ, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_START_DLY", IC_DAC_PMU_START_DLY, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_STATUS", IC_DAC_PMU_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_VFORCE", IC_DAC_PMU_VFORCE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_CSR", IC_PMU_DBG_CSR, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_DAT", IC_PMU_DBG_DAT, 0, 0xc0ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_CLMP_IOTH", IC_PMU_DBG_GO_CLMP_IOTH, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_CLMP_V", IC_PMU_DBG_GO_CLMP_V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_I2UA", IC_PMU_DBG_GO_FRC_I2UA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_IOTH", IC_PMU_DBG_GO_FRC_IOTH, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_V", IC_PMU_DBG_GO_FRC_V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_OFFSET_DAC", IC_PMU_DBG_OFFSET_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_PMUCNTR", IC_PMU_DBG_PMUCNTR, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I200UA", IC_PMU_DBG_RAWGAIN_I200UA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I20UA", IC_PMU_DBG_RAWGAIN_I20UA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I25MA", IC_PMU_DBG_RAWGAIN_I25MA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I2MA", IC_PMU_DBG_RAWGAIN_I2MA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I2UA", IC_PMU_DBG_RAWGAIN_I2UA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_VM", IC_PMU_DBG_RAWGAIN_VM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RD", IC_PMU_DBG_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_SCR", IC_PMU_DBG_SCR, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_WRREQ", IC_PMU_DBG_WRREQ, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_MEAS_START", IC_PMU_MEAS_START, 0, 0x3));
            // Module Pmu_1
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1", IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CLAMP_N_1", IC_ADC_PMU_CLAMP_N_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CLAMP_P_1", IC_ADC_PMU_CLAMP_P_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CTRL_1", IC_ADC_PMU_CTRL_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_DATA_1", IC_ADC_PMU_DATA_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_IFORCE_1", IC_ADC_PMU_IFORCE_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_SAMPLE_COUNT_1", IC_ADC_PMU_SAMPLE_COUNT_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_SAMPLE_FREQ_1", IC_ADC_PMU_SAMPLE_FREQ_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_START_DLY_1", IC_ADC_PMU_START_DLY_1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_STATUS_1", IC_ADC_PMU_STATUS_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_VFORCE_1", IC_ADC_PMU_VFORCE_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1", IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CLAMP_N_1", IC_DAC_PMU_CLAMP_N_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CLAMP_P_1", IC_DAC_PMU_CLAMP_P_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CTRL_1", IC_DAC_PMU_CTRL_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_DATA_1", IC_DAC_PMU_DATA_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_IFORCE_1", IC_DAC_PMU_IFORCE_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_SAMPLE_COUNT_1", IC_DAC_PMU_SAMPLE_COUNT_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_SAMPLE_FREQ_1", IC_DAC_PMU_SAMPLE_FREQ_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_START_DLY_1", IC_DAC_PMU_START_DLY_1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_STATUS_1", IC_DAC_PMU_STATUS_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_VFORCE_1", IC_DAC_PMU_VFORCE_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_CSR_1", IC_PMU_DBG_CSR_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_DAT_1", IC_PMU_DBG_DAT_1, 0, 0xc0ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_CLMP_IOTH_1", IC_PMU_DBG_GO_CLMP_IOTH_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_CLMP_V_1", IC_PMU_DBG_GO_CLMP_V_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_I2UA_1", IC_PMU_DBG_GO_FRC_I2UA_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_IOTH_1", IC_PMU_DBG_GO_FRC_IOTH_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_V_1", IC_PMU_DBG_GO_FRC_V_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_OFFSET_DAC_1", IC_PMU_DBG_OFFSET_DAC_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_PMUCNTR_1", IC_PMU_DBG_PMUCNTR_1, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I200UA_1", IC_PMU_DBG_RAWGAIN_I200UA_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I20UA_1", IC_PMU_DBG_RAWGAIN_I20UA_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I25MA_1", IC_PMU_DBG_RAWGAIN_I25MA_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I2MA_1", IC_PMU_DBG_RAWGAIN_I2MA_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I2UA_1", IC_PMU_DBG_RAWGAIN_I2UA_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_VM_1", IC_PMU_DBG_RAWGAIN_VM_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RD_1", IC_PMU_DBG_RD_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_SCR_1", IC_PMU_DBG_SCR_1, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_WRREQ_1", IC_PMU_DBG_WRREQ_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_MEAS_START_1", IC_PMU_MEAS_START_1, 0, 0x3));
            // Module Pmu_2
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2", IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CLAMP_N_2", IC_ADC_PMU_CLAMP_N_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CLAMP_P_2", IC_ADC_PMU_CLAMP_P_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CTRL_2", IC_ADC_PMU_CTRL_2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_DATA_2", IC_ADC_PMU_DATA_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_IFORCE_2", IC_ADC_PMU_IFORCE_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_SAMPLE_COUNT_2", IC_ADC_PMU_SAMPLE_COUNT_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_SAMPLE_FREQ_2", IC_ADC_PMU_SAMPLE_FREQ_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_START_DLY_2", IC_ADC_PMU_START_DLY_2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_STATUS_2", IC_ADC_PMU_STATUS_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_VFORCE_2", IC_ADC_PMU_VFORCE_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2", IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CLAMP_N_2", IC_DAC_PMU_CLAMP_N_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CLAMP_P_2", IC_DAC_PMU_CLAMP_P_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CTRL_2", IC_DAC_PMU_CTRL_2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_DATA_2", IC_DAC_PMU_DATA_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_IFORCE_2", IC_DAC_PMU_IFORCE_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_SAMPLE_COUNT_2", IC_DAC_PMU_SAMPLE_COUNT_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_SAMPLE_FREQ_2", IC_DAC_PMU_SAMPLE_FREQ_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_START_DLY_2", IC_DAC_PMU_START_DLY_2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_STATUS_2", IC_DAC_PMU_STATUS_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_VFORCE_2", IC_DAC_PMU_VFORCE_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_CSR_2", IC_PMU_DBG_CSR_2, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_DAT_2", IC_PMU_DBG_DAT_2, 0, 0xc0ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_CLMP_IOTH_2", IC_PMU_DBG_GO_CLMP_IOTH_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_CLMP_V_2", IC_PMU_DBG_GO_CLMP_V_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_I2UA_2", IC_PMU_DBG_GO_FRC_I2UA_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_IOTH_2", IC_PMU_DBG_GO_FRC_IOTH_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_V_2", IC_PMU_DBG_GO_FRC_V_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_OFFSET_DAC_2", IC_PMU_DBG_OFFSET_DAC_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_PMUCNTR_2", IC_PMU_DBG_PMUCNTR_2, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I200UA_2", IC_PMU_DBG_RAWGAIN_I200UA_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I20UA_2", IC_PMU_DBG_RAWGAIN_I20UA_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I25MA_2", IC_PMU_DBG_RAWGAIN_I25MA_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I2MA_2", IC_PMU_DBG_RAWGAIN_I2MA_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I2UA_2", IC_PMU_DBG_RAWGAIN_I2UA_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_VM_2", IC_PMU_DBG_RAWGAIN_VM_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RD_2", IC_PMU_DBG_RD_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_SCR_2", IC_PMU_DBG_SCR_2, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_WRREQ_2", IC_PMU_DBG_WRREQ_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_MEAS_START_2", IC_PMU_MEAS_START_2, 0, 0x3));
            // Module Pmu_3
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3", IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CLAMP_N_3", IC_ADC_PMU_CLAMP_N_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CLAMP_P_3", IC_ADC_PMU_CLAMP_P_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CTRL_3", IC_ADC_PMU_CTRL_3, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_DATA_3", IC_ADC_PMU_DATA_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_IFORCE_3", IC_ADC_PMU_IFORCE_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_SAMPLE_COUNT_3", IC_ADC_PMU_SAMPLE_COUNT_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_SAMPLE_FREQ_3", IC_ADC_PMU_SAMPLE_FREQ_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_START_DLY_3", IC_ADC_PMU_START_DLY_3, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_STATUS_3", IC_ADC_PMU_STATUS_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_VFORCE_3", IC_ADC_PMU_VFORCE_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3", IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CLAMP_N_3", IC_DAC_PMU_CLAMP_N_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CLAMP_P_3", IC_DAC_PMU_CLAMP_P_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CTRL_3", IC_DAC_PMU_CTRL_3, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_DATA_3", IC_DAC_PMU_DATA_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_IFORCE_3", IC_DAC_PMU_IFORCE_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_SAMPLE_COUNT_3", IC_DAC_PMU_SAMPLE_COUNT_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_SAMPLE_FREQ_3", IC_DAC_PMU_SAMPLE_FREQ_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_START_DLY_3", IC_DAC_PMU_START_DLY_3, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_STATUS_3", IC_DAC_PMU_STATUS_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_VFORCE_3", IC_DAC_PMU_VFORCE_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_CSR_3", IC_PMU_DBG_CSR_3, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_DAT_3", IC_PMU_DBG_DAT_3, 0, 0xc0ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_CLMP_IOTH_3", IC_PMU_DBG_GO_CLMP_IOTH_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_CLMP_V_3", IC_PMU_DBG_GO_CLMP_V_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_I2UA_3", IC_PMU_DBG_GO_FRC_I2UA_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_IOTH_3", IC_PMU_DBG_GO_FRC_IOTH_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_V_3", IC_PMU_DBG_GO_FRC_V_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_OFFSET_DAC_3", IC_PMU_DBG_OFFSET_DAC_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_PMUCNTR_3", IC_PMU_DBG_PMUCNTR_3, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I200UA_3", IC_PMU_DBG_RAWGAIN_I200UA_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I20UA_3", IC_PMU_DBG_RAWGAIN_I20UA_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I25MA_3", IC_PMU_DBG_RAWGAIN_I25MA_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I2MA_3", IC_PMU_DBG_RAWGAIN_I2MA_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I2UA_3", IC_PMU_DBG_RAWGAIN_I2UA_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_VM_3", IC_PMU_DBG_RAWGAIN_VM_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RD_3", IC_PMU_DBG_RD_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_SCR_3", IC_PMU_DBG_SCR_3, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_WRREQ_3", IC_PMU_DBG_WRREQ_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_MEAS_START_3", IC_PMU_MEAS_START_3, 0, 0x3));
            // Module System
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TRIGGER_CTRL", IC_ADC_TRIGGER_CTRL, 0, 0x88ff));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER", IC_PLD_VER, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("IC_POWERDOWN_REG", IC_POWERDOWN_REG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST", IC_REG_TEST, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TOP_CSR0", IC_TOP_CSR0, 0, 0x1));
            // Module System_1
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TRIGGER_CTRL_1", IC_ADC_TRIGGER_CTRL_1, 0, 0x88ff));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_1", IC_PLD_VER_1, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("IC_POWERDOWN_REG_1", IC_POWERDOWN_REG_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_1", IC_REG_TEST_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TOP_CSR0_1", IC_TOP_CSR0_1, 0, 0x1));
            // Module System_2
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TRIGGER_CTRL_2", IC_ADC_TRIGGER_CTRL_2, 0, 0x88ff));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_2", IC_PLD_VER_2, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("IC_POWERDOWN_REG_2", IC_POWERDOWN_REG_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_2", IC_REG_TEST_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TOP_CSR0_2", IC_TOP_CSR0_2, 0, 0x1));
            // Module System_3
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TRIGGER_CTRL_3", IC_ADC_TRIGGER_CTRL_3, 0, 0x88ff));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_3", IC_PLD_VER_3, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("IC_POWERDOWN_REG_3", IC_POWERDOWN_REG_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_3", IC_REG_TEST_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TOP_CSR0_3", IC_TOP_CSR0_3, 0, 0x1));
        }
#endif // INSTALL_REGTABLE
      } // End MW_IC

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        MW_BI::installRegTable(tbl);

        MW_IC::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace DMD
  } // namespace PHX_MULTIWAVE
} // namespace LTXC

#endif   // end of file
