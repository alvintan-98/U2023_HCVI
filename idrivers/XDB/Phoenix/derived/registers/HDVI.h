#if !defined(_PHX_HDVI_H_)
#define _PHX_HDVI_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_HDVI {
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
      namespace HDVI { 
     // Begin Module Hdvi
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_FPGAREVISION
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_FPGAREVISION = 0x0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_FPGAREVISION_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_FPGAREVISION_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_FPGAREVISION_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_FWREVISION
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_FWREVISION = 0x4;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_FWREVISION_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_FWREVISION_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_FWREVISION_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_RESET
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_RESET = 0x8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_RESET_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_RESET_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_RESET_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_PAGE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_PAGE = 0x10;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_PAGE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_PAGE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_PAGE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_TALARMVALUE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_TALARMVALUE = 0x18;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_TALARMVALUE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_TALARMVALUE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_TALARMVALUE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRIGGERENABLE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_TRIGGERENABLE = 0x20;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_TRIGGERENABLE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_TRIGGERENABLE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_TRIGGERENABLE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_LBUSCLK
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_LBUSCLK = 0x38;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_LBUSCLK_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_LBUSCLK_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_LBUSCLK_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_ALARMLATCH
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_ALARMLATCH = 0x40;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_ALARMLATCH_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_ALARMLATCH_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_ALARMLATCH_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMHOSTBASEADDR
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MMHOSTBASEADDR = 0x58;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MMHOSTBASEADDR_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MMHOSTBASEADDR_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MMHOSTBASEADDR_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMHOSTDATASIZE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MMHOSTDATASIZE = 0x60;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MMHOSTDATASIZE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MMHOSTDATASIZE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MMHOSTDATASIZE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMHOSTMSGBSE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MMHOSTMSGBSE = 0x68;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MMHOSTMSGBSE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MMHOSTMSGBSE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MMHOSTMSGBSE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMMODECNTL
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MMMODECNTL = 0x78;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MMMODECNTL_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MMMODECNTL_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MMMODECNTL_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MSTRSTATES
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MSTRSTATES = 0x80;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MSTRSTATES_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MSTRSTATES_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MSTRSTATES_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_ALARM
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_ALARM = 0x98;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_ALARM_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_ALARM_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_ALARM_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG0
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_RTRIG0 = 0xa0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_RTRIG0_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_RTRIG0_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_RTRIG0_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG1
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_RTRIG1 = 0xa4;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_RTRIG1_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_RTRIG1_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_RTRIG1_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG2
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_RTRIG2 = 0xa8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_RTRIG2_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_RTRIG2_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_RTRIG2_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG3
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_RTRIG3 = 0xac;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_RTRIG3_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_RTRIG3_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_RTRIG3_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG4
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_RTRIG4 = 0xb0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_RTRIG4_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_RTRIG4_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_RTRIG4_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG5
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_RTRIG5 = 0xb4;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_RTRIG5_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_RTRIG5_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_RTRIG5_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG6
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_RTRIG6 = 0xb8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_RTRIG6_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_RTRIG6_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_RTRIG6_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_RTRIG7
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_RTRIG7 = 0xbc;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_RTRIG7_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_RTRIG7_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_RTRIG7_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRGWRDLY
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_TRGWRDLY = 0xe0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_TRGWRDLY_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_TRGWRDLY_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_TRGWRDLY_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRGRDDLY
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_TRGRDDLY = 0xe8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_TRGRDDLY_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_TRGRDDLY_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_TRGRDDLY_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRIGDLY
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_TRIGDLY = 0xf0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_TRIGDLY_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_TRIGDLY_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_TRIGDLY_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRIGINSTRRATE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_TRIGINSTRRATE = 0xf8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_TRIGINSTRRATE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_TRIGINSTRRATE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_TRIGINSTRRATE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_FIFODEPTH
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_FIFODEPTH = 0x100;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_FIFODEPTH_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_FIFODEPTH_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_FIFODEPTH_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_BURSTSTART
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_BURSTSTART = 0x108;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_BURSTSTART_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_BURSTSTART_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_BURSTSTART_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_BURSTCOUNTREQUEST
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_BURSTCOUNTREQUEST = 0x110;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_BURSTCOUNTREQUEST_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_BURSTCOUNTREQUEST_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_BURSTCOUNTREQUEST_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_BURSTCOUNTEND
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_BURSTCOUNTEND = 0x118;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_BURSTCOUNTEND_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_BURSTCOUNTEND_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_BURSTCOUNTEND_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_BURSTRDMOD
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_BURSTRDMOD = 0x120;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_BURSTRDMOD_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_BURSTRDMOD_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_BURSTRDMOD_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_PECNTRRD
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_PECNTRRD = 0x128;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_PECNTRRD_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_PECNTRRD_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_PECNTRRD_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_CALBUSRLY
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_CALBUSRLY = 0x130;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_CALBUSRLY_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_CALBUSRLY_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_CALBUSRLY_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_SCOPEMUXA
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_SCOPEMUXA = 0x138;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_SCOPEMUXA_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_SCOPEMUXA_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_SCOPEMUXA_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_SCOPEMUXB
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_SCOPEMUXB = 0x140;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_SCOPEMUXB_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_SCOPEMUXB_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_SCOPEMUXB_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_TRIGOUTSELGEN
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_TRIGOUTSELGEN = 0x148;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_TRIGOUTSELGEN_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_TRIGOUTSELGEN_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_TRIGOUTSELGEN_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_XXXXXXXX
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_XXXXXXXX = 0x150;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_XXXXXXXX_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_XXXXXXXX_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_XXXXXXXX_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MODREVISION
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MODREVISION = 0x158;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MODREVISION_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MODREVISION_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MODREVISION_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_INSTFDTA
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_INSTFDTA = 0x160;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_INSTFDTA_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_INSTFDTA_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_INSTFDTA_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_INSTFCNT
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_INSTFCNT = 0x168;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_INSTFCNT_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_INSTFCNT_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_INSTFCNT_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_INSTFCCC
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_INSTFCCC = 0x170;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_INSTFCCC_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_INSTFCCC_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_INSTFCCC_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMSTADD
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MMSTADD = 0x178;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MMSTADD_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MMSTADD_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MMSTADD_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMSPADD
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MMSPADD = 0x180;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MMSPADD_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MMSPADD_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MMSPADD_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MMID
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MMID = 0x188;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MMID_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MMID_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MMID_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_DPIN96ID
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_DPIN96ID = 0x190;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_DPIN96ID_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_DPIN96ID_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_DPIN96ID_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_FAILSTAT
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_FAILSTAT = 0x198;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_FAILSTAT_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_FAILSTAT_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_FAILSTAT_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_NULLVEC
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_NULLVEC = 0x1a0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_NULLVEC_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_NULLVEC_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_NULLVEC_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_TIMER1
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_TIMER1 = 0x1a4;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_TIMER1_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_TIMER1_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_TIMER1_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_TIMER2
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_TIMER2 = 0x1a8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_TIMER2_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_TIMER2_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_TIMER2_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MASTERPHYSADDR
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MASTERPHYSADDR = 0x1c0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MASTERPHYSADDR_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MASTERPHYSADDR_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MASTERPHYSADDR_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MASTERCURRADDR
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MASTERCURRADDR = 0x1c4;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MASTERCURRADDR_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MASTERCURRADDR_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MASTERCURRADDR_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MASTERMODECSR0
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MASTERMODECSR0 = 0x1c8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MASTERMODECSR0_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MASTERMODECSR0_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MASTERMODECSR0_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_MASTERMODECRC32
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_MASTERMODECRC32 = 0x1cc;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_MASTERMODECRC32_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_MASTERMODECRC32_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_MASTERMODECRC32_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_JTAGCSR
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_JTAGCSR = 0x1e0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_JTAGCSR_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_JTAGCSR_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_JTAGCSR_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_IC2BIINT
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_IC2BIINT = 0x1e4;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_IC2BIINT_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_IC2BIINT_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_IC2BIINT_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_BISTAT
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_BISTAT = 0x1e8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_BISTAT_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_BISTAT_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_BISTAT_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_BI_DMACOUNT
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_BI_DMACOUNT = 0x1f0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_BI_DMACOUNT_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_BI_DMACOUNT_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_BI_DMACOUNT_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_FPGAREVISION
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_FPGAREVISION = 0x800000;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_FPGAREVISION_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_FPGAREVISION_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_FPGAREVISION_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_FPGABUILDDATE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_FPGABUILDDATE = 0x800004;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_FPGABUILDDATE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_FPGABUILDDATE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_FPGABUILDDATE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_MEMORYBANKSELECT
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_MEMORYBANKSELECT = 0x800008;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_MEMORYBANKSELECT_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_MEMORYBANKSELECT_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_MEMORYBANKSELECT_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_ICSTATUS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_ICSTATUS = 0x800010;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_ICSTATUS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_ICSTATUS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_ICSTATUS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_ICSTATUS2
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_ICSTATUS2 = 0x800014;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_ICSTATUS2_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_ICSTATUS2_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_ICSTATUS2_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_CALRELAYS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_CALRELAYS = 0x800020;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_CALRELAYS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_CALRELAYS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_CALRELAYS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_CALLOAD
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_CALLOAD = 0x800024;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_CALLOAD_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_CALLOAD_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_CALLOAD_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_GANGRELAYS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_GANGRELAYS = 0x800028;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_GANGRELAYS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_GANGRELAYS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_GANGRELAYS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VOLTAGECLAMPS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_VOLTAGECLAMPS = 0x801000;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_VOLTAGECLAMPS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_VOLTAGECLAMPS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_VOLTAGECLAMPS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASUREMENTUNIT
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_MEASUREMENTUNIT = 0x801004;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_MEASUREMENTUNIT_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_MEASUREMENTUNIT_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_MEASUREMENTUNIT_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_CMRRADJUST
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_CMRRADJUST = 0x801008;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_CMRRADJUST_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_CMRRADJUST_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_CMRRADJUST_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_FORCEVOLTAGE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_FORCEVOLTAGE = 0x80100c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_FORCEVOLTAGE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_FORCEVOLTAGE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_FORCEVOLTAGE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MONITORFEEDBACK
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_MONITORFEEDBACK = 0x801010;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_MONITORFEEDBACK_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_MONITORFEEDBACK_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_MONITORFEEDBACK_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MODE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_MODE = 0x801014;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_MODE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_MODE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_MODE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_FORCESENCE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_FORCESENCE = 0x801018;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_FORCESENCE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_FORCESENCE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_FORCESENCE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_SLEWRATEOPTIONS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_SLEWRATEOPTIONS = 0x80101c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_SLEWRATEOPTIONS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_SLEWRATEOPTIONS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_SLEWRATEOPTIONS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_DACCALUPPERBITS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_DACCALUPPERBITS = 0x801020;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_DACCALUPPERBITS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_DACCALUPPERBITS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_DACCALUPPERBITS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_DACCALMIDDLEBITS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_DACCALMIDDLEBITS = 0x801024;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_DACCALMIDDLEBITS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_DACCALMIDDLEBITS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_DACCALMIDDLEBITS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_KELVINCLAMPALARMS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_KELVINCLAMPALARMS = 0x801028;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_KELVINCLAMPALARMS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_KELVINCLAMPALARMS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_KELVINCLAMPALARMS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_TEMPERATUREALARM
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_TEMPERATUREALARM = 0x80102c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_TEMPERATUREALARM_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_TEMPERATUREALARM_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_TEMPERATUREALARM_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ALARMCONTROL
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_ALARMCONTROL = 0x801030;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_ALARMCONTROL_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_ALARMCONTROL_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_ALARMCONTROL_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_EXTDACGAIN
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_EXTDACGAIN = 0x801034;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_EXTDACGAIN_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_EXTDACGAIN_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_EXTDACGAIN_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_LU_ADCOFFSET
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_LU_ADCOFFSET = 0x801038;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_LU_ADCOFFSET_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_LU_ADCOFFSET_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_LU_ADCOFFSET_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_LU_ADCGAIN
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_LU_ADCGAIN = 0x80103c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_LU_ADCGAIN_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_LU_ADCGAIN_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_LU_ADCGAIN_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACRANGESEL
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDACRANGESEL = 0x801040;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDACRANGESEL_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDACRANGESEL_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDACRANGESEL_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ADDERSTARTADDR
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_ADDERSTARTADDR = 0x801044;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_ADDERSTARTADDR_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_ADDERSTARTADDR_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_ADDERSTARTADDR_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ADDERINCADDR
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_ADDERINCADDR = 0x801048;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_ADDERINCADDR_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_ADDERINCADDR_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_ADDERINCADDR_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACCONTROL
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDACCONTROL = 0x80104c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDACCONTROL_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDACCONTROL_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDACCONTROL_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACLEVEL
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDACLEVEL = 0x801050;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDACLEVEL_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDACLEVEL_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDACLEVEL_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDELTA
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDELTA = 0x801054;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDELTA_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDELTA_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDELTA_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE0VALUE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDACFORCE0VALUE = 0x801058;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDACFORCE0VALUE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDACFORCE0VALUE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDACFORCE0VALUE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE1VALUE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDACFORCE1VALUE = 0x80105c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDACFORCE1VALUE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDACFORCE1VALUE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDACFORCE1VALUE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSOURCE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_ICLSOURCE = 0x801060;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_ICLSOURCE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_ICLSOURCE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_ICLSOURCE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSINK
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_ICLSINK = 0x801064;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_ICLSINK_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_ICLSINK_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_ICLSINK_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSOURCE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_VCLSOURCE = 0x801068;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_VCLSOURCE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_VCLSOURCE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_VCLSOURCE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSINK
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_VCLSINK = 0x80106c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_VCLSINK_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_VCLSINK_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_VCLSINK_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACCALUPPERBITS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDACCALUPPERBITS = 0x801070;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDACCALUPPERBITS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDACCALUPPERBITS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDACCALUPPERBITS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACCALMIDDLEBITS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDACCALMIDDLEBITS = 0x801074;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDACCALMIDDLEBITS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDACCALMIDDLEBITS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDACCALMIDDLEBITS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VMID
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_VMID = 0x801078;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_VMID_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_VMID_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_VMID_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_DIEID
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_DIEID = 0x80107c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_DIEID_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_DIEID_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_DIEID_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE0OFFSET
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDACFORCE0OFFSET = 0x801080;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDACFORCE0OFFSET_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDACFORCE0OFFSET_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDACFORCE0OFFSET_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE1OFFSET
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDACFORCE1OFFSET = 0x801084;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDACFORCE1OFFSET_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDACFORCE1OFFSET_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDACFORCE1OFFSET_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE0GAIN
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDACFORCE0GAIN = 0x801088;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDACFORCE0GAIN_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDACFORCE0GAIN_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDACFORCE0GAIN_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RTDACFORCE1GAIN
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RTDACFORCE1GAIN = 0x80108c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RTDACFORCE1GAIN_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RTDACFORCE1GAIN_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RTDACFORCE1GAIN_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSOURCEOFFSET
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_ICLSOURCEOFFSET = 0x801090;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_ICLSOURCEOFFSET_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_ICLSOURCEOFFSET_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_ICLSOURCEOFFSET_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSOURCEGAIN
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_ICLSOURCEGAIN = 0x801094;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_ICLSOURCEGAIN_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_ICLSOURCEGAIN_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_ICLSOURCEGAIN_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSINKOFFSET
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_ICLSINKOFFSET = 0x801098;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_ICLSINKOFFSET_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_ICLSINKOFFSET_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_ICLSINKOFFSET_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ICLSINKGAIN
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_ICLSINKGAIN = 0x80109c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_ICLSINKGAIN_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_ICLSINKGAIN_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_ICLSINKGAIN_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSOURCEOFFSET
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_VCLSOURCEOFFSET = 0x8010a0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_VCLSOURCEOFFSET_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_VCLSOURCEOFFSET_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_VCLSOURCEOFFSET_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSOURCEGAIN
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_VCLSOURCEGAIN = 0x8010a4;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_VCLSOURCEGAIN_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_VCLSOURCEGAIN_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_VCLSOURCEGAIN_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSINKOFFSET
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_VCLSINKOFFSET = 0x8010a8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_VCLSINKOFFSET_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_VCLSINKOFFSET_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_VCLSINKOFFSET_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_VCLSINKGAIN
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_VCLSINKGAIN = 0x8010ac;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_VCLSINKGAIN_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_VCLSINKGAIN_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_VCLSINKGAIN_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_LU_PASOFFSET
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_LU_PASOFFSET = 0x8010c0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_LU_PASOFFSET_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_LU_PASOFFSET_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_LU_PASOFFSET_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_LU_PASGAIN
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_LU_PASGAIN = 0x8010c4;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_LU_PASGAIN_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_LU_PASGAIN_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_LU_PASGAIN_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_STARTMEASUREMENT
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_STARTMEASUREMENT = 0x8010c8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_STARTMEASUREMENT_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_STARTMEASUREMENT_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_STARTMEASUREMENT_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_TESTCOMMAND
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_TESTCOMMAND = 0x8010cc;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_TESTCOMMAND_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_TESTCOMMAND_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_TESTCOMMAND_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASUREDVALUELOW
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_MEASUREDVALUELOW = 0x8010d0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_MEASUREDVALUELOW_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_MEASUREDVALUELOW_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_MEASUREDVALUELOW_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASUREDVALUEHIGH
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_MEASUREDVALUEHIGH = 0x8010d4;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_MEASUREDVALUEHIGH_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_MEASUREDVALUEHIGH_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_MEASUREDVALUEHIGH_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_RELAYS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_RELAYS = 0x8010d8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_RELAYS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_RELAYS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_RELAYS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASBUFPOINTER
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_MEASBUFPOINTER = 0x8010dc;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_MEASBUFPOINTER_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_MEASBUFPOINTER_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_MEASBUFPOINTER_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_WAVEBUFPOINTER
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_WAVEBUFPOINTER = 0x8010e0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_WAVEBUFPOINTER_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_WAVEBUFPOINTER_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_WAVEBUFPOINTER_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_WAVEBUFSTART
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_WAVEBUFSTART = 0x8010e4;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_WAVEBUFSTART_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_WAVEBUFSTART_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_WAVEBUFSTART_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_WAVEBUFEND
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_WAVEBUFEND = 0x8010e8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_WAVEBUFEND_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_WAVEBUFEND_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_WAVEBUFEND_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_EVENTS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_EVENTS = 0x8010ec;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_EVENTS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_EVENTS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_EVENTS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT0_RO
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_GROUP_VISSELECT0_RO = 0x8010f0;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_GROUP_VISSELECT0_RO_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT0_RO_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT0_RO_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT32_RO
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_GROUP_VISSELECT32_RO = 0x8010f4;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_GROUP_VISSELECT32_RO_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT32_RO_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT32_RO_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT64_RO
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_GROUP_VISSELECT64_RO = 0x8010f8;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_GROUP_VISSELECT64_RO_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT64_RO_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT64_RO_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_EVENTSTATUS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_EVENTSTATUS = 0x8010fc;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_EVENTSTATUS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_EVENTSTATUS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_EVENTSTATUS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_ALARMSTATUS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_ALARMSTATUS = 0x801100;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_ALARMSTATUS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_ALARMSTATUS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_ALARMSTATUS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_LM_TEMPERATURE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_LM_TEMPERATURE = 0x801104;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_LM_TEMPERATURE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_LM_TEMPERATURE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_LM_TEMPERATURE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_DACCORRECTION
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_DACCORRECTION = 0x80111c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_DACCORRECTION_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_DACCORRECTION_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_DACCORRECTION_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASUREMENT_CONFIG
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_MEASUREMENT_CONFIG = 0x801150;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_MEASUREMENT_CONFIG_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_MEASUREMENT_CONFIG_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_MEASUREMENT_CONFIG_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_TEMP_ALARM_CONTROL
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_TEMP_ALARM_CONTROL = 0x801154;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_TEMP_ALARM_CONTROL_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_TEMP_ALARM_CONTROL_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_TEMP_ALARM_CONTROL_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_VIS_MEASBUFCONTROL
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_VIS_MEASBUFCONTROL = 0x801158;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_VIS_MEASBUFCONTROL_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_VIS_MEASBUFCONTROL_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_VIS_MEASBUFCONTROL_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_MMODE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_MMODE = 0x802004;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_MMODE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_MMODE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_MMODE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_SWTRIGGER
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_SWTRIGGER = 0x802008;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_SWTRIGGER_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_SWTRIGGER_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_SWTRIGGER_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_TESTLED
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_TESTLED = 0x80200c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_TESTLED_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_TESTLED_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_TESTLED_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_REVISION
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_REVISION = 0x802010;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_REVISION_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_REVISION_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_REVISION_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_MODULEMEMORY
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_MODULEMEMORY = 0x802014;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_MODULEMEMORY_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_MODULEMEMORY_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_MODULEMEMORY_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_STARTADDRESS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_STARTADDRESS = 0x802018;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_STARTADDRESS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_STARTADDRESS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_STARTADDRESS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_ENDADDRESS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_ENDADDRESS = 0x80201c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_ENDADDRESS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_ENDADDRESS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_ENDADDRESS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_ADDRESSCOUNTER
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_ADDRESSCOUNTER = 0x802020;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_ADDRESSCOUNTER_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_ADDRESSCOUNTER_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_ADDRESSCOUNTER_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_TRIGGERCLOCKSELECT
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_TRIGGERCLOCKSELECT = 0x802024;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_TRIGGERCLOCKSELECT_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_TRIGGERCLOCKSELECT_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_TRIGGERCLOCKSELECT_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_DAC
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_DAC = 0x802028;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_DAC_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_DAC_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_DAC_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_RANGE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_RANGE = 0x80202c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_RANGE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_RANGE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_RANGE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_LOOPMODE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_LOOPMODE = 0x802030;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_LOOPMODE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_LOOPMODE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_LOOPMODE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_IDLESTATUSCONTROL
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_IDLESTATUSCONTROL = 0x802034;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_IDLESTATUSCONTROL_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_IDLESTATUSCONTROL_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_IDLESTATUSCONTROL_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_MANUALDDS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_MANUALDDS = 0x802038;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_MANUALDDS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_MANUALDDS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_MANUALDDS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_DDSCONTROL
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_DDSCONTROL = 0x80203c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_DDSCONTROL_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_DDSCONTROL_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_DDSCONTROL_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_RESETADDRESSCOUNTER
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_RESETADDRESSCOUNTER = 0x802040;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_RESETADDRESSCOUNTER_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_RESETADDRESSCOUNTER_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_RESETADDRESSCOUNTER_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_RETRIGGERMODE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_RETRIGGERMODE = 0x802044;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_RETRIGGERMODE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_RETRIGGERMODE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_RETRIGGERMODE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_DDSREGISTERBASE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_DDSREGISTERBASE = 0x802100;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_DDSREGISTERBASE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_DDSREGISTERBASE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_DDSREGISTERBASE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_SAMPLECLOCKDEVIDER
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_SAMPLECLOCKDEVIDER = 0x802400;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_SAMPLECLOCKDEVIDER_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_SAMPLECLOCKDEVIDER_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_SAMPLECLOCKDEVIDER_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_TRIGGERMUX
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_TRIGGERMUX = 0x802404;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_TRIGGERMUX_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_TRIGGERMUX_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_TRIGGERMUX_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_MODULEBUSY
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_MODULEBUSY = 0x802408;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_MODULEBUSY_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_MODULEBUSY_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_MODULEBUSY_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_STARTSTOPMODE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_STARTSTOPMODE = 0x80240c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_STARTSTOPMODE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_STARTSTOPMODE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_STARTSTOPMODE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_OFFSETCOURSE_3V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_A_OFFSETCOURSE_3V = 0x802500;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_A_OFFSETCOURSE_3V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_A_OFFSETCOURSE_3V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_A_OFFSETCOURSE_3V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_OFFSETFINE_3V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_A_OFFSETFINE_3V = 0x802504;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_A_OFFSETFINE_3V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_A_OFFSETFINE_3V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_A_OFFSETFINE_3V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_GAINCOURSE_3V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_A_GAINCOURSE_3V = 0x802508;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_A_GAINCOURSE_3V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_A_GAINCOURSE_3V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_A_GAINCOURSE_3V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_GAINFINE_3V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_A_GAINFINE_3V = 0x80250c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_A_GAINFINE_3V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_A_GAINFINE_3V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_A_GAINFINE_3V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_OFFSETCOURSE_3V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_B_OFFSETCOURSE_3V = 0x802510;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_B_OFFSETCOURSE_3V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_B_OFFSETCOURSE_3V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_B_OFFSETCOURSE_3V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_OFFSETFINE_3V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_B_OFFSETFINE_3V = 0x802514;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_B_OFFSETFINE_3V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_B_OFFSETFINE_3V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_B_OFFSETFINE_3V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_GAINCOURSE_3V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_B_GAINCOURSE_3V = 0x802518;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_B_GAINCOURSE_3V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_B_GAINCOURSE_3V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_B_GAINCOURSE_3V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_GAINFINE_3V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_B_GAINFINE_3V = 0x80251c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_B_GAINFINE_3V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_B_GAINFINE_3V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_B_GAINFINE_3V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_OFFSETCOURSE_6V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_A_OFFSETCOURSE_6V = 0x802520;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_A_OFFSETCOURSE_6V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_A_OFFSETCOURSE_6V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_A_OFFSETCOURSE_6V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_OFFSETFINE_6V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_A_OFFSETFINE_6V = 0x802524;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_A_OFFSETFINE_6V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_A_OFFSETFINE_6V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_A_OFFSETFINE_6V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_GAINCOURSE_6V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_A_GAINCOURSE_6V = 0x802528;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_A_GAINCOURSE_6V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_A_GAINCOURSE_6V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_A_GAINCOURSE_6V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_A_GAINFINE_6V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_A_GAINFINE_6V = 0x80252c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_A_GAINFINE_6V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_A_GAINFINE_6V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_A_GAINFINE_6V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_OFFSETCOURSE_6V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_B_OFFSETCOURSE_6V = 0x802530;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_B_OFFSETCOURSE_6V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_B_OFFSETCOURSE_6V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_B_OFFSETCOURSE_6V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_OFFSETFINE_6V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_B_OFFSETFINE_6V = 0x802534;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_B_OFFSETFINE_6V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_B_OFFSETFINE_6V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_B_OFFSETFINE_6V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_GAINCOURSE_6V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_B_GAINCOURSE_6V = 0x802538;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_B_GAINCOURSE_6V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_B_GAINCOURSE_6V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_B_GAINCOURSE_6V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_B_GAINFINE_6V
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_B_GAINFINE_6V = 0x80253c;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_B_GAINFINE_6V_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_B_GAINFINE_6V_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_B_GAINFINE_6V_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_I2C_PAGEADDRESS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_I2C_PAGEADDRESS = 0x802540;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_I2C_PAGEADDRESS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_I2C_PAGEADDRESS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_I2C_PAGEADDRESS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_I2C_DATA
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_I2C_DATA = 0x802800;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_I2C_DATA_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_I2C_DATA_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_I2C_DATA_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_PAS_TEMPERATURE
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_PAS_TEMPERATURE = 0x802bfc;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_PAS_TEMPERATURE_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_PAS_TEMPERATURE_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_PAS_TEMPERATURE_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_DATA
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_GROUP_DATA = 0xa00000;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_GROUP_DATA_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_GROUP_DATA_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_GROUP_DATA_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_ACTIVESITES
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_GROUP_ACTIVESITES = 0x840000;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_GROUP_ACTIVESITES_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_GROUP_ACTIVESITES_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_GROUP_ACTIVESITES_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_SELECT
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_GROUP_SELECT = 0x840200;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_GROUP_SELECT_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_GROUP_SELECT_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_GROUP_SELECT_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_SITEIDS
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_GROUP_SITEIDS = 0x840400;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_GROUP_SITEIDS_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_GROUP_SITEIDS_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_GROUP_SITEIDS_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT0
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_GROUP_VISSELECT0 = 0x840600;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_GROUP_VISSELECT0_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT0_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT0_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT32
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_GROUP_VISSELECT32 = 0x840604;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_GROUP_VISSELECT32_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT32_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT32_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_IC_GROUP_VISSELECT64
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_IC_GROUP_VISSELECT64 = 0x840608;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_IC_GROUP_VISSELECT64_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT64_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_IC_GROUP_VISSELECT64_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_SW_LIMITVHI
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_SW_LIMITVHI = 0x10000001;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_SW_LIMITVHI_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_SW_LIMITVHI_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_SW_LIMITVHI_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_SW_LIMITVLO
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_SW_LIMITVLO = 0x10000002;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_SW_LIMITVLO_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_SW_LIMITVLO_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_SW_LIMITVLO_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_SW_LIMITIHI
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_SW_LIMITIHI = 0x10000003;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_SW_LIMITIHI_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_SW_LIMITIHI_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_SW_LIMITIHI_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_SW_LIMITILO
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_SW_LIMITILO = 0x10000004;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_SW_LIMITILO_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_SW_LIMITILO_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_SW_LIMITILO_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_SW_VISSELECT
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_SW_VISSELECT = 0x10000005;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_SW_VISSELECT_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_SW_VISSELECT_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_SW_VISSELECT_BITFIELD_RESET = 0x0;
        // Definitions for Hdvi_Hdvi::CSCHDVI_SW_DIFFPAIR
        constexpr  XDB::REG_ADDR_TYPE CSCHDVI_SW_DIFFPAIR = 0x10000007;
        constexpr   XDB::REG_MASK_TYPE CSCHDVI_SW_DIFFPAIR_BITFIELD = 0xffffffff;
        constexpr   int CSCHDVI_SW_DIFFPAIR_BITFIELD_OFFSET = 0;
        constexpr   int CSCHDVI_SW_DIFFPAIR_BITFIELD_RESET = 0x0;
        // End Module Hdvi
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("HDVI");
            // Module Hdvi
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_ALARM", CSCHDVI_BI_ALARM, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_ALARMLATCH", CSCHDVI_BI_ALARMLATCH, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_BISTAT", CSCHDVI_BI_BISTAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_BURSTCOUNTEND", CSCHDVI_BI_BURSTCOUNTEND, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_BURSTCOUNTREQUEST", CSCHDVI_BI_BURSTCOUNTREQUEST, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_BURSTRDMOD", CSCHDVI_BI_BURSTRDMOD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_BURSTSTART", CSCHDVI_BI_BURSTSTART, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_CALBUSRLY", CSCHDVI_BI_CALBUSRLY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_DMACOUNT", CSCHDVI_BI_DMACOUNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_DPIN96ID", CSCHDVI_BI_DPIN96ID, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_FAILSTAT", CSCHDVI_BI_FAILSTAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_FIFODEPTH", CSCHDVI_BI_FIFODEPTH, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_FPGAREVISION", CSCHDVI_BI_FPGAREVISION, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_FWREVISION", CSCHDVI_BI_FWREVISION, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_IC2BIINT", CSCHDVI_BI_IC2BIINT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_INSTFCCC", CSCHDVI_BI_INSTFCCC, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_INSTFCNT", CSCHDVI_BI_INSTFCNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_INSTFDTA", CSCHDVI_BI_INSTFDTA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_JTAGCSR", CSCHDVI_BI_JTAGCSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_LBUSCLK", CSCHDVI_BI_LBUSCLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MASTERCURRADDR", CSCHDVI_BI_MASTERCURRADDR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MASTERMODECRC32", CSCHDVI_BI_MASTERMODECRC32, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MASTERMODECSR0", CSCHDVI_BI_MASTERMODECSR0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MASTERPHYSADDR", CSCHDVI_BI_MASTERPHYSADDR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MMHOSTBASEADDR", CSCHDVI_BI_MMHOSTBASEADDR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MMHOSTDATASIZE", CSCHDVI_BI_MMHOSTDATASIZE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MMHOSTMSGBSE", CSCHDVI_BI_MMHOSTMSGBSE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MMID", CSCHDVI_BI_MMID, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MMMODECNTL", CSCHDVI_BI_MMMODECNTL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MMSPADD", CSCHDVI_BI_MMSPADD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MMSTADD", CSCHDVI_BI_MMSTADD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MODREVISION", CSCHDVI_BI_MODREVISION, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_MSTRSTATES", CSCHDVI_BI_MSTRSTATES, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_NULLVEC", CSCHDVI_BI_NULLVEC, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_PAGE", CSCHDVI_BI_PAGE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_PECNTRRD", CSCHDVI_BI_PECNTRRD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_RESET", CSCHDVI_BI_RESET, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_RTRIG0", CSCHDVI_BI_RTRIG0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_RTRIG1", CSCHDVI_BI_RTRIG1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_RTRIG2", CSCHDVI_BI_RTRIG2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_RTRIG3", CSCHDVI_BI_RTRIG3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_RTRIG4", CSCHDVI_BI_RTRIG4, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_RTRIG5", CSCHDVI_BI_RTRIG5, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_RTRIG6", CSCHDVI_BI_RTRIG6, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_RTRIG7", CSCHDVI_BI_RTRIG7, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_SCOPEMUXA", CSCHDVI_BI_SCOPEMUXA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_SCOPEMUXB", CSCHDVI_BI_SCOPEMUXB, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_TALARMVALUE", CSCHDVI_BI_TALARMVALUE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_TIMER1", CSCHDVI_BI_TIMER1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_TIMER2", CSCHDVI_BI_TIMER2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_TRGRDDLY", CSCHDVI_BI_TRGRDDLY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_TRGWRDLY", CSCHDVI_BI_TRGWRDLY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_TRIGDLY", CSCHDVI_BI_TRIGDLY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_TRIGGERENABLE", CSCHDVI_BI_TRIGGERENABLE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_TRIGINSTRRATE", CSCHDVI_BI_TRIGINSTRRATE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_TRIGOUTSELGEN", CSCHDVI_BI_TRIGOUTSELGEN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_BI_XXXXXXXX", CSCHDVI_BI_XXXXXXXX, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_CALLOAD", CSCHDVI_IC_CALLOAD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_CALRELAYS", CSCHDVI_IC_CALRELAYS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_FPGABUILDDATE", CSCHDVI_IC_FPGABUILDDATE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_FPGAREVISION", CSCHDVI_IC_FPGAREVISION, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_GANGRELAYS", CSCHDVI_IC_GANGRELAYS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_GROUP_ACTIVESITES", CSCHDVI_IC_GROUP_ACTIVESITES, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_GROUP_DATA", CSCHDVI_IC_GROUP_DATA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_GROUP_SELECT", CSCHDVI_IC_GROUP_SELECT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_GROUP_SITEIDS", CSCHDVI_IC_GROUP_SITEIDS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_GROUP_VISSELECT0", CSCHDVI_IC_GROUP_VISSELECT0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_GROUP_VISSELECT0_RO", CSCHDVI_IC_GROUP_VISSELECT0_RO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_GROUP_VISSELECT32", CSCHDVI_IC_GROUP_VISSELECT32, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_GROUP_VISSELECT32_RO", CSCHDVI_IC_GROUP_VISSELECT32_RO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_GROUP_VISSELECT64", CSCHDVI_IC_GROUP_VISSELECT64, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_GROUP_VISSELECT64_RO", CSCHDVI_IC_GROUP_VISSELECT64_RO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_ICSTATUS", CSCHDVI_IC_ICSTATUS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_ICSTATUS2", CSCHDVI_IC_ICSTATUS2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_IC_MEMORYBANKSELECT", CSCHDVI_IC_MEMORYBANKSELECT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_ADDRESSCOUNTER", CSCHDVI_PAS_ADDRESSCOUNTER, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_A_GAINCOURSE_3V", CSCHDVI_PAS_A_GAINCOURSE_3V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_A_GAINCOURSE_6V", CSCHDVI_PAS_A_GAINCOURSE_6V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_A_GAINFINE_3V", CSCHDVI_PAS_A_GAINFINE_3V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_A_GAINFINE_6V", CSCHDVI_PAS_A_GAINFINE_6V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_A_OFFSETCOURSE_3V", CSCHDVI_PAS_A_OFFSETCOURSE_3V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_A_OFFSETCOURSE_6V", CSCHDVI_PAS_A_OFFSETCOURSE_6V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_A_OFFSETFINE_3V", CSCHDVI_PAS_A_OFFSETFINE_3V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_A_OFFSETFINE_6V", CSCHDVI_PAS_A_OFFSETFINE_6V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_B_GAINCOURSE_3V", CSCHDVI_PAS_B_GAINCOURSE_3V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_B_GAINCOURSE_6V", CSCHDVI_PAS_B_GAINCOURSE_6V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_B_GAINFINE_3V", CSCHDVI_PAS_B_GAINFINE_3V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_B_GAINFINE_6V", CSCHDVI_PAS_B_GAINFINE_6V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_B_OFFSETCOURSE_3V", CSCHDVI_PAS_B_OFFSETCOURSE_3V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_B_OFFSETCOURSE_6V", CSCHDVI_PAS_B_OFFSETCOURSE_6V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_B_OFFSETFINE_3V", CSCHDVI_PAS_B_OFFSETFINE_3V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_B_OFFSETFINE_6V", CSCHDVI_PAS_B_OFFSETFINE_6V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_DAC", CSCHDVI_PAS_DAC, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_DDSCONTROL", CSCHDVI_PAS_DDSCONTROL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_DDSREGISTERBASE", CSCHDVI_PAS_DDSREGISTERBASE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_ENDADDRESS", CSCHDVI_PAS_ENDADDRESS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_I2C_DATA", CSCHDVI_PAS_I2C_DATA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_I2C_PAGEADDRESS", CSCHDVI_PAS_I2C_PAGEADDRESS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_IDLESTATUSCONTROL", CSCHDVI_PAS_IDLESTATUSCONTROL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_LOOPMODE", CSCHDVI_PAS_LOOPMODE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_MANUALDDS", CSCHDVI_PAS_MANUALDDS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_MMODE", CSCHDVI_PAS_MMODE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_MODULEBUSY", CSCHDVI_PAS_MODULEBUSY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_MODULEMEMORY", CSCHDVI_PAS_MODULEMEMORY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_RANGE", CSCHDVI_PAS_RANGE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_RESETADDRESSCOUNTER", CSCHDVI_PAS_RESETADDRESSCOUNTER, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_RETRIGGERMODE", CSCHDVI_PAS_RETRIGGERMODE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_REVISION", CSCHDVI_PAS_REVISION, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_SAMPLECLOCKDEVIDER", CSCHDVI_PAS_SAMPLECLOCKDEVIDER, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_STARTADDRESS", CSCHDVI_PAS_STARTADDRESS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_STARTSTOPMODE", CSCHDVI_PAS_STARTSTOPMODE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_SWTRIGGER", CSCHDVI_PAS_SWTRIGGER, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_TEMPERATURE", CSCHDVI_PAS_TEMPERATURE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_TESTLED", CSCHDVI_PAS_TESTLED, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_TRIGGERCLOCKSELECT", CSCHDVI_PAS_TRIGGERCLOCKSELECT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_PAS_TRIGGERMUX", CSCHDVI_PAS_TRIGGERMUX, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_SW_DIFFPAIR", CSCHDVI_SW_DIFFPAIR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_SW_LIMITIHI", CSCHDVI_SW_LIMITIHI, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_SW_LIMITILO", CSCHDVI_SW_LIMITILO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_SW_LIMITVHI", CSCHDVI_SW_LIMITVHI, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_SW_LIMITVLO", CSCHDVI_SW_LIMITVLO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_SW_VISSELECT", CSCHDVI_SW_VISSELECT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_TEMP_ALARM_CONTROL", CSCHDVI_TEMP_ALARM_CONTROL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_ADDERINCADDR", CSCHDVI_VIS_ADDERINCADDR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_ADDERSTARTADDR", CSCHDVI_VIS_ADDERSTARTADDR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_ALARMCONTROL", CSCHDVI_VIS_ALARMCONTROL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_ALARMSTATUS", CSCHDVI_VIS_ALARMSTATUS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_CMRRADJUST", CSCHDVI_VIS_CMRRADJUST, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_DACCALMIDDLEBITS", CSCHDVI_VIS_DACCALMIDDLEBITS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_DACCALUPPERBITS", CSCHDVI_VIS_DACCALUPPERBITS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_DACCORRECTION", CSCHDVI_VIS_DACCORRECTION, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_DIEID", CSCHDVI_VIS_DIEID, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_EVENTS", CSCHDVI_VIS_EVENTS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_EVENTSTATUS", CSCHDVI_VIS_EVENTSTATUS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_EXTDACGAIN", CSCHDVI_VIS_EXTDACGAIN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_FORCESENCE", CSCHDVI_VIS_FORCESENCE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_FORCEVOLTAGE", CSCHDVI_VIS_FORCEVOLTAGE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_ICLSINK", CSCHDVI_VIS_ICLSINK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_ICLSINKGAIN", CSCHDVI_VIS_ICLSINKGAIN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_ICLSINKOFFSET", CSCHDVI_VIS_ICLSINKOFFSET, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_ICLSOURCE", CSCHDVI_VIS_ICLSOURCE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_ICLSOURCEGAIN", CSCHDVI_VIS_ICLSOURCEGAIN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_ICLSOURCEOFFSET", CSCHDVI_VIS_ICLSOURCEOFFSET, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_KELVINCLAMPALARMS", CSCHDVI_VIS_KELVINCLAMPALARMS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_LM_TEMPERATURE", CSCHDVI_VIS_LM_TEMPERATURE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_LU_ADCGAIN", CSCHDVI_VIS_LU_ADCGAIN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_LU_ADCOFFSET", CSCHDVI_VIS_LU_ADCOFFSET, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_LU_PASGAIN", CSCHDVI_VIS_LU_PASGAIN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_LU_PASOFFSET", CSCHDVI_VIS_LU_PASOFFSET, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_MEASBUFCONTROL", CSCHDVI_VIS_MEASBUFCONTROL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_MEASBUFPOINTER", CSCHDVI_VIS_MEASBUFPOINTER, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_MEASUREDVALUEHIGH", CSCHDVI_VIS_MEASUREDVALUEHIGH, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_MEASUREDVALUELOW", CSCHDVI_VIS_MEASUREDVALUELOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_MEASUREMENTUNIT", CSCHDVI_VIS_MEASUREMENTUNIT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_MEASUREMENT_CONFIG", CSCHDVI_VIS_MEASUREMENT_CONFIG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_MODE", CSCHDVI_VIS_MODE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_MONITORFEEDBACK", CSCHDVI_VIS_MONITORFEEDBACK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RELAYS", CSCHDVI_VIS_RELAYS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDACCALMIDDLEBITS", CSCHDVI_VIS_RTDACCALMIDDLEBITS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDACCALUPPERBITS", CSCHDVI_VIS_RTDACCALUPPERBITS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDACCONTROL", CSCHDVI_VIS_RTDACCONTROL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDACFORCE0GAIN", CSCHDVI_VIS_RTDACFORCE0GAIN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDACFORCE0OFFSET", CSCHDVI_VIS_RTDACFORCE0OFFSET, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDACFORCE0VALUE", CSCHDVI_VIS_RTDACFORCE0VALUE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDACFORCE1GAIN", CSCHDVI_VIS_RTDACFORCE1GAIN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDACFORCE1OFFSET", CSCHDVI_VIS_RTDACFORCE1OFFSET, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDACFORCE1VALUE", CSCHDVI_VIS_RTDACFORCE1VALUE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDACLEVEL", CSCHDVI_VIS_RTDACLEVEL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDACRANGESEL", CSCHDVI_VIS_RTDACRANGESEL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_RTDELTA", CSCHDVI_VIS_RTDELTA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_SLEWRATEOPTIONS", CSCHDVI_VIS_SLEWRATEOPTIONS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_STARTMEASUREMENT", CSCHDVI_VIS_STARTMEASUREMENT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_TEMPERATUREALARM", CSCHDVI_VIS_TEMPERATUREALARM, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_TESTCOMMAND", CSCHDVI_VIS_TESTCOMMAND, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_VCLSINK", CSCHDVI_VIS_VCLSINK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_VCLSINKGAIN", CSCHDVI_VIS_VCLSINKGAIN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_VCLSINKOFFSET", CSCHDVI_VIS_VCLSINKOFFSET, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_VCLSOURCE", CSCHDVI_VIS_VCLSOURCE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_VCLSOURCEGAIN", CSCHDVI_VIS_VCLSOURCEGAIN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_VCLSOURCEOFFSET", CSCHDVI_VIS_VCLSOURCEOFFSET, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_VMID", CSCHDVI_VIS_VMID, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_VOLTAGECLAMPS", CSCHDVI_VIS_VOLTAGECLAMPS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_WAVEBUFEND", CSCHDVI_VIS_WAVEBUFEND, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_WAVEBUFPOINTER", CSCHDVI_VIS_WAVEBUFPOINTER, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSCHDVI_VIS_WAVEBUFSTART", CSCHDVI_VIS_WAVEBUFSTART, 0, 0xffffffff));
        }
#endif // INSTALL_REGTABLE
      } // End HDVI

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        HDVI::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace DMD
  } // namespace PHX_HDVI
} // namespace LTXC

#endif   // end of file
