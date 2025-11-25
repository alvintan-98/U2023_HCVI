#if !defined(_PHX_UCST_H_)
#define _PHX_UCST_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_UCST {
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
        }
#endif // INSTALL_REGTABLE
      } // End CPIN
      namespace COBT { 
     // Begin Module COBT_CTL_Pg1
        // Definitions for COBT_CTL_Pg1_rev0::STATUS
        constexpr  XDB::REG_ADDR_TYPE STATUS = 0x100;
        constexpr   XDB::REG_MASK_TYPE STATUS_CC_FBPRSNT = 0x8;
        constexpr   int STATUS_CC_FBPRSNT_OFFSET = 3;
        constexpr   int STATUS_CC_FBPRSNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DCM_SEGMSTR_LOCK = 0x4;
        constexpr   int STATUS_DCM_SEGMSTR_LOCK_OFFSET = 2;
        constexpr   int STATUS_DCM_SEGMSTR_LOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DCM_SEGSLV_LOCK = 0x2;
        constexpr   int STATUS_DCM_SEGSLV_LOCK_OFFSET = 1;
        constexpr   int STATUS_DCM_SEGSLV_LOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DCM_CLK50_LOCK = 0x1;
        constexpr   int STATUS_DCM_CLK50_LOCK_OFFSET = 0;
        constexpr   int STATUS_DCM_CLK50_LOCK_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::RST
        constexpr  XDB::REG_ADDR_TYPE RST = 0x104;
        constexpr   XDB::REG_MASK_TYPE RST_M_SEGBUS_EN_WE = 0x20;
        constexpr   int RST_M_SEGBUS_EN_WE_OFFSET = 5;
        constexpr   int RST_M_SEGBUS_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RST_M_SEGBUS_EN = 0x10;
        constexpr   int RST_M_SEGBUS_EN_OFFSET = 4;
        constexpr   int RST_M_SEGBUS_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RST_FRC_CC_FB_PRSNT_WE = 0x8;
        constexpr   int RST_FRC_CC_FB_PRSNT_WE_OFFSET = 3;
        constexpr   int RST_FRC_CC_FB_PRSNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RST_FRC_CC_FB_PRSNT = 0x4;
        constexpr   int RST_FRC_CC_FB_PRSNT_OFFSET = 2;
        constexpr   int RST_FRC_CC_FB_PRSNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RST_FPGA_RST_WE = 0x2;
        constexpr   int RST_FPGA_RST_WE_OFFSET = 1;
        constexpr   int RST_FPGA_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RST_FPGA_RST = 0x1;
        constexpr   int RST_FPGA_RST_OFFSET = 0;
        constexpr   int RST_FPGA_RST_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::SPI_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_CSR = 0x108;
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
        // Definitions for COBT_CTL_Pg1_rev0::SPI_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_WR = 0x10c;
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
        // Definitions for COBT_CTL_Pg1_rev0::SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_DMA = 0x110;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_RD_DMA_DAT_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::SPI_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_RD = 0x114;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DAT = 0xffffffff;
        constexpr   int SPI_RD_DAT_OFFSET = 0;
        constexpr   int SPI_RD_DAT_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::SPI_DIAG_CTL
        constexpr  XDB::REG_ADDR_TYPE SPI_DIAG_CTL = 0x118;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_CTL_FRC_DIAG_EN_WE = 0x20000;
        constexpr   int SPI_DIAG_CTL_FRC_DIAG_EN_WE_OFFSET = 17;
        constexpr   int SPI_DIAG_CTL_FRC_DIAG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_CTL_FRC_DIAG_EN = 0x10000;
        constexpr   int SPI_DIAG_CTL_FRC_DIAG_EN_OFFSET = 16;
        constexpr   int SPI_DIAG_CTL_FRC_DIAG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_CTL_FRC_P0_MISO_WE = 0x80;
        constexpr   int SPI_DIAG_CTL_FRC_P0_MISO_WE_OFFSET = 7;
        constexpr   int SPI_DIAG_CTL_FRC_P0_MISO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_CTL_FRC_P0_MISO = 0x40;
        constexpr   int SPI_DIAG_CTL_FRC_P0_MISO_OFFSET = 6;
        constexpr   int SPI_DIAG_CTL_FRC_P0_MISO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_CTL_FRC_P0_MOSI_WE = 0x20;
        constexpr   int SPI_DIAG_CTL_FRC_P0_MOSI_WE_OFFSET = 5;
        constexpr   int SPI_DIAG_CTL_FRC_P0_MOSI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_CTL_FRC_P0_MOSI = 0x10;
        constexpr   int SPI_DIAG_CTL_FRC_P0_MOSI_OFFSET = 4;
        constexpr   int SPI_DIAG_CTL_FRC_P0_MOSI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_CTL_FRC_P0_CSN_WE = 0x8;
        constexpr   int SPI_DIAG_CTL_FRC_P0_CSN_WE_OFFSET = 3;
        constexpr   int SPI_DIAG_CTL_FRC_P0_CSN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_CTL_FRC_P0_CSN = 0x4;
        constexpr   int SPI_DIAG_CTL_FRC_P0_CSN_OFFSET = 2;
        constexpr   int SPI_DIAG_CTL_FRC_P0_CSN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_CTL_FRC_P0_SCLK_WE = 0x2;
        constexpr   int SPI_DIAG_CTL_FRC_P0_SCLK_WE_OFFSET = 1;
        constexpr   int SPI_DIAG_CTL_FRC_P0_SCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_CTL_FRC_P0_SCLK = 0x1;
        constexpr   int SPI_DIAG_CTL_FRC_P0_SCLK_OFFSET = 0;
        constexpr   int SPI_DIAG_CTL_FRC_P0_SCLK_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::SPI_DIAG_RB
        constexpr  XDB::REG_ADDR_TYPE SPI_DIAG_RB = 0x11c;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_RB_P1_MISO_RB = 0x80;
        constexpr   int SPI_DIAG_RB_P1_MISO_RB_OFFSET = 7;
        constexpr   int SPI_DIAG_RB_P1_MISO_RB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_RB_P1_MOSI_RB = 0x40;
        constexpr   int SPI_DIAG_RB_P1_MOSI_RB_OFFSET = 6;
        constexpr   int SPI_DIAG_RB_P1_MOSI_RB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_RB_P1_CSN_RB = 0x20;
        constexpr   int SPI_DIAG_RB_P1_CSN_RB_OFFSET = 5;
        constexpr   int SPI_DIAG_RB_P1_CSN_RB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_DIAG_RB_P1_SCLK_RB = 0x10;
        constexpr   int SPI_DIAG_RB_P1_SCLK_RB_OFFSET = 4;
        constexpr   int SPI_DIAG_RB_P1_SCLK_RB_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR = 0x120;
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
        // Definitions for COBT_CTL_Pg1_rev0::I2C_WR
        constexpr  XDB::REG_ADDR_TYPE I2C_WR = 0x124;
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
        // Definitions for COBT_CTL_Pg1_rev0::I2C_RD
        constexpr  XDB::REG_ADDR_TYPE I2C_RD = 0x128;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffff;
        constexpr   int I2C_RD_DAT_OFFSET = 0;
        constexpr   int I2C_RD_DAT_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::I2C_DIAG
        constexpr  XDB::REG_ADDR_TYPE I2C_DIAG = 0x12c;
        constexpr   XDB::REG_MASK_TYPE I2C_DIAG_P0D_RB = 0x200;
        constexpr   int I2C_DIAG_P0D_RB_OFFSET = 9;
        constexpr   int I2C_DIAG_P0D_RB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_DIAG_P0C_RB = 0x100;
        constexpr   int I2C_DIAG_P0C_RB_OFFSET = 8;
        constexpr   int I2C_DIAG_P0C_RB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_DIAG_EN_WE = 0x20;
        constexpr   int I2C_DIAG_EN_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE I2C_DIAG_EN = 0x10;
        constexpr   int I2C_DIAG_EN_OFFSET = 4;
        constexpr   int I2C_DIAG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_DIAG_P0FD_WE = 0x8;
        constexpr   int I2C_DIAG_P0FD_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE I2C_DIAG_P0FD = 0x4;
        constexpr   int I2C_DIAG_P0FD_OFFSET = 2;
        constexpr   int I2C_DIAG_P0FD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_DIAG_P0FC_WE = 0x2;
        constexpr   int I2C_DIAG_P0FC_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE I2C_DIAG_P0FC = 0x1;
        constexpr   int I2C_DIAG_P0FC_OFFSET = 0;
        constexpr   int I2C_DIAG_P0FC_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::SEG_DIAG_RB
        constexpr  XDB::REG_ADDR_TYPE SEG_DIAG_RB = 0x130;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_RB_RB_SEG_DATA = 0x1fffe0;
        constexpr   int SEG_DIAG_RB_RB_SEG_DATA_OFFSET = 5;
        constexpr   int SEG_DIAG_RB_RB_SEG_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_RB_RB_SEG_EVNT = 0x1c;
        constexpr   int SEG_DIAG_RB_RB_SEG_EVNT_OFFSET = 2;
        constexpr   int SEG_DIAG_RB_RB_SEG_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_RB_RB_SEG_FRM = 0x2;
        constexpr   int SEG_DIAG_RB_RB_SEG_FRM_OFFSET = 1;
        constexpr   int SEG_DIAG_RB_RB_SEG_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_RB_RB_SEG_CLK = 0x1;
        constexpr   int SEG_DIAG_RB_RB_SEG_CLK_OFFSET = 0;
        constexpr   int SEG_DIAG_RB_RB_SEG_CLK_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::SEG_DIAG_FRC
        constexpr  XDB::REG_ADDR_TYPE SEG_DIAG_FRC = 0x134;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_FRC_EN_WE = 0x20000000;
        constexpr   int SEG_DIAG_FRC_EN_WE_OFFSET = 29;
        constexpr   int SEG_DIAG_FRC_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_FRC_EN = 0x10000000;
        constexpr   int SEG_DIAG_FRC_EN_OFFSET = 28;
        constexpr   int SEG_DIAG_FRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_FRC_DATA_WE = 0x1000000;
        constexpr   int SEG_DIAG_FRC_DATA_WE_OFFSET = 24;
        constexpr   int SEG_DIAG_FRC_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_FRC_DATA = 0xffff00;
        constexpr   int SEG_DIAG_FRC_DATA_OFFSET = 8;
        constexpr   int SEG_DIAG_FRC_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_FRC_EVNT_WE = 0x80;
        constexpr   int SEG_DIAG_FRC_EVNT_WE_OFFSET = 7;
        constexpr   int SEG_DIAG_FRC_EVNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_FRC_EVNT = 0x70;
        constexpr   int SEG_DIAG_FRC_EVNT_OFFSET = 4;
        constexpr   int SEG_DIAG_FRC_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_FRC_FRM_WE = 0x8;
        constexpr   int SEG_DIAG_FRC_FRM_WE_OFFSET = 3;
        constexpr   int SEG_DIAG_FRC_FRM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_FRC_FRM = 0x4;
        constexpr   int SEG_DIAG_FRC_FRM_OFFSET = 2;
        constexpr   int SEG_DIAG_FRC_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_FRC_CLK_WE = 0x2;
        constexpr   int SEG_DIAG_FRC_CLK_WE_OFFSET = 1;
        constexpr   int SEG_DIAG_FRC_CLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_FRC_CLK = 0x1;
        constexpr   int SEG_DIAG_FRC_CLK_OFFSET = 0;
        constexpr   int SEG_DIAG_FRC_CLK_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::EVNTO_CSR
        constexpr  XDB::REG_ADDR_TYPE EVNTO_CSR = 0x138;
        constexpr   XDB::REG_MASK_TYPE EVNTO_CSR_DIAG1_WE = 0x80000;
        constexpr   int EVNTO_CSR_DIAG1_WE_OFFSET = 19;
        constexpr   int EVNTO_CSR_DIAG1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTO_CSR_DIAG1 = 0x40000;
        constexpr   int EVNTO_CSR_DIAG1_OFFSET = 18;
        constexpr   int EVNTO_CSR_DIAG1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTO_CSR_DIAG0_WE = 0x20000;
        constexpr   int EVNTO_CSR_DIAG0_WE_OFFSET = 17;
        constexpr   int EVNTO_CSR_DIAG0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTO_CSR_DIAG0 = 0x10000;
        constexpr   int EVNTO_CSR_DIAG0_OFFSET = 16;
        constexpr   int EVNTO_CSR_DIAG0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTO_CSR_DIAG_EN_WE = 0x200;
        constexpr   int EVNTO_CSR_DIAG_EN_WE_OFFSET = 9;
        constexpr   int EVNTO_CSR_DIAG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTO_CSR_DIAG_EN = 0x100;
        constexpr   int EVNTO_CSR_DIAG_EN_OFFSET = 8;
        constexpr   int EVNTO_CSR_DIAG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTO_CSR_SEL1_WE = 0x80;
        constexpr   int EVNTO_CSR_SEL1_WE_OFFSET = 7;
        constexpr   int EVNTO_CSR_SEL1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTO_CSR_SEL1 = 0x70;
        constexpr   int EVNTO_CSR_SEL1_OFFSET = 4;
        constexpr   int EVNTO_CSR_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTO_CSR_SEL0_WE = 0x8;
        constexpr   int EVNTO_CSR_SEL0_WE_OFFSET = 3;
        constexpr   int EVNTO_CSR_SEL0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTO_CSR_SEL0 = 0x7;
        constexpr   int EVNTO_CSR_SEL0_OFFSET = 0;
        constexpr   int EVNTO_CSR_SEL0_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::EVNTI_CSR
        constexpr  XDB::REG_ADDR_TYPE EVNTI_CSR = 0x13c;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_RB1 = 0x40000;
        constexpr   int EVNTI_CSR_RB1_OFFSET = 18;
        constexpr   int EVNTI_CSR_RB1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_RB0 = 0x10000;
        constexpr   int EVNTI_CSR_RB0_OFFSET = 16;
        constexpr   int EVNTI_CSR_RB0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL7_WE = 0x8000;
        constexpr   int EVNTI_CSR_SEL7_WE_OFFSET = 15;
        constexpr   int EVNTI_CSR_SEL7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL7 = 0x4000;
        constexpr   int EVNTI_CSR_SEL7_OFFSET = 14;
        constexpr   int EVNTI_CSR_SEL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL6_WE = 0x2000;
        constexpr   int EVNTI_CSR_SEL6_WE_OFFSET = 13;
        constexpr   int EVNTI_CSR_SEL6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL6 = 0x1000;
        constexpr   int EVNTI_CSR_SEL6_OFFSET = 12;
        constexpr   int EVNTI_CSR_SEL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL5_WE = 0x800;
        constexpr   int EVNTI_CSR_SEL5_WE_OFFSET = 11;
        constexpr   int EVNTI_CSR_SEL5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL5 = 0x400;
        constexpr   int EVNTI_CSR_SEL5_OFFSET = 10;
        constexpr   int EVNTI_CSR_SEL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL4_WE = 0x200;
        constexpr   int EVNTI_CSR_SEL4_WE_OFFSET = 9;
        constexpr   int EVNTI_CSR_SEL4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL4 = 0x100;
        constexpr   int EVNTI_CSR_SEL4_OFFSET = 8;
        constexpr   int EVNTI_CSR_SEL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL3_WE = 0x80;
        constexpr   int EVNTI_CSR_SEL3_WE_OFFSET = 7;
        constexpr   int EVNTI_CSR_SEL3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL3 = 0x40;
        constexpr   int EVNTI_CSR_SEL3_OFFSET = 6;
        constexpr   int EVNTI_CSR_SEL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL2_WE = 0x20;
        constexpr   int EVNTI_CSR_SEL2_WE_OFFSET = 5;
        constexpr   int EVNTI_CSR_SEL2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL2 = 0x10;
        constexpr   int EVNTI_CSR_SEL2_OFFSET = 4;
        constexpr   int EVNTI_CSR_SEL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL1_WE = 0x8;
        constexpr   int EVNTI_CSR_SEL1_WE_OFFSET = 3;
        constexpr   int EVNTI_CSR_SEL1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL1 = 0x4;
        constexpr   int EVNTI_CSR_SEL1_OFFSET = 2;
        constexpr   int EVNTI_CSR_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL0_WE = 0x2;
        constexpr   int EVNTI_CSR_SEL0_WE_OFFSET = 1;
        constexpr   int EVNTI_CSR_SEL0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNTI_CSR_SEL0 = 0x1;
        constexpr   int EVNTI_CSR_SEL0_OFFSET = 0;
        constexpr   int EVNTI_CSR_SEL0_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::GPIO_IO_SEL
        constexpr  XDB::REG_ADDR_TYPE GPIO_IO_SEL = 0x140;
        constexpr   XDB::REG_MASK_TYPE GPIO_IO_SEL_RW_SEL_WE = 0xffff0000;
        constexpr   int GPIO_IO_SEL_RW_SEL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE GPIO_IO_SEL_RW_SEL = 0xffff;
        constexpr   int GPIO_IO_SEL_RW_SEL_OFFSET = 0;
        constexpr   int GPIO_IO_SEL_RW_SEL_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::GPIO_WR
        constexpr  XDB::REG_ADDR_TYPE GPIO_WR = 0x144;
        constexpr   XDB::REG_MASK_TYPE GPIO_WR_GPIO_D_WE = 0xffff0000;
        constexpr   int GPIO_WR_GPIO_D_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE GPIO_WR_GPIO_D = 0xffff;
        constexpr   int GPIO_WR_GPIO_D_OFFSET = 0;
        constexpr   int GPIO_WR_GPIO_D_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::GPIO_RD
        constexpr  XDB::REG_ADDR_TYPE GPIO_RD = 0x148;
        constexpr   XDB::REG_MASK_TYPE GPIO_RD_GPIO_RB = 0xffff;
        constexpr   int GPIO_RD_GPIO_RB_OFFSET = 0;
        constexpr   int GPIO_RD_GPIO_RB_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::JTAG_DIAG_RB
        constexpr  XDB::REG_ADDR_TYPE JTAG_DIAG_RB = 0x14c;
        constexpr   XDB::REG_MASK_TYPE JTAG_DIAG_RB_TRAN_CLR_WE = 0x80;
        constexpr   int JTAG_DIAG_RB_TRAN_CLR_WE_OFFSET = 7;
        constexpr   int JTAG_DIAG_RB_TRAN_CLR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_DIAG_RB_TRAN_CLR = 0x40;
        constexpr   int JTAG_DIAG_RB_TRAN_CLR_OFFSET = 6;
        constexpr   int JTAG_DIAG_RB_TRAN_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_DIAG_RB_TCK_HL = 0x20;
        constexpr   int JTAG_DIAG_RB_TCK_HL_OFFSET = 5;
        constexpr   int JTAG_DIAG_RB_TCK_HL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_DIAG_RB_TCK_LH = 0x10;
        constexpr   int JTAG_DIAG_RB_TCK_LH_OFFSET = 4;
        constexpr   int JTAG_DIAG_RB_TCK_LH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_DIAG_RB_RB_TCK = 0x8;
        constexpr   int JTAG_DIAG_RB_RB_TCK_OFFSET = 3;
        constexpr   int JTAG_DIAG_RB_RB_TCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_DIAG_RB_RB_TMS = 0x4;
        constexpr   int JTAG_DIAG_RB_RB_TMS_OFFSET = 2;
        constexpr   int JTAG_DIAG_RB_RB_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_DIAG_RB_RB_TDO = 0x2;
        constexpr   int JTAG_DIAG_RB_RB_TDO_OFFSET = 1;
        constexpr   int JTAG_DIAG_RB_RB_TDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_DIAG_RB_RB_TDI = 0x1;
        constexpr   int JTAG_DIAG_RB_RB_TDI_OFFSET = 0;
        constexpr   int JTAG_DIAG_RB_RB_TDI_RESET = 0x0;
        // Definitions for COBT_CTL_Pg1_rev0::CAL_DIAG
        constexpr  XDB::REG_ADDR_TYPE CAL_DIAG = 0x150;
        constexpr   XDB::REG_MASK_TYPE CAL_DIAG_SH_GND_WE = 0x20;
        constexpr   int CAL_DIAG_SH_GND_WE_OFFSET = 5;
        constexpr   int CAL_DIAG_SH_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_DIAG_SH_GND = 0x10;
        constexpr   int CAL_DIAG_SH_GND_OFFSET = 4;
        constexpr   int CAL_DIAG_SH_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_DIAG_SH_SL_WE = 0x8;
        constexpr   int CAL_DIAG_SH_SL_WE_OFFSET = 3;
        constexpr   int CAL_DIAG_SH_SL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_DIAG_SH_SL = 0x4;
        constexpr   int CAL_DIAG_SH_SL_OFFSET = 2;
        constexpr   int CAL_DIAG_SH_SL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_DIAG_FH_FL_WE = 0x2;
        constexpr   int CAL_DIAG_FH_FL_WE_OFFSET = 1;
        constexpr   int CAL_DIAG_FH_FL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_DIAG_FH_FL = 0x1;
        constexpr   int CAL_DIAG_FH_FL_OFFSET = 0;
        constexpr   int CAL_DIAG_FH_FL_RESET = 0x0;
        // End Module COBT_CTL_Pg1
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("COBT");
            // Module COBT_CTL_Pg1
            myRegs.add(new XDB::RegisterInfo("CAL_DIAG", CAL_DIAG, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CAL_DIAG_SH_GND_WE), static_cast<unsigned int>(CAL_DIAG_SH_GND),
                           "WE", static_cast<unsigned int>(CAL_DIAG_SH_SL_WE), static_cast<unsigned int>(CAL_DIAG_SH_SL),
                           "WE", static_cast<unsigned int>(CAL_DIAG_FH_FL_WE), static_cast<unsigned int>(CAL_DIAG_FH_FL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVNTI_CSR", EVNTI_CSR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVNTI_CSR_SEL7_WE), static_cast<unsigned int>(EVNTI_CSR_SEL7),
                           "WE", static_cast<unsigned int>(EVNTI_CSR_SEL6_WE), static_cast<unsigned int>(EVNTI_CSR_SEL6),
                           "WE", static_cast<unsigned int>(EVNTI_CSR_SEL5_WE), static_cast<unsigned int>(EVNTI_CSR_SEL5),
                           "WE", static_cast<unsigned int>(EVNTI_CSR_SEL4_WE), static_cast<unsigned int>(EVNTI_CSR_SEL4),
                           "WE", static_cast<unsigned int>(EVNTI_CSR_SEL3_WE), static_cast<unsigned int>(EVNTI_CSR_SEL3),
                           "WE", static_cast<unsigned int>(EVNTI_CSR_SEL2_WE), static_cast<unsigned int>(EVNTI_CSR_SEL2),
                           "WE", static_cast<unsigned int>(EVNTI_CSR_SEL1_WE), static_cast<unsigned int>(EVNTI_CSR_SEL1),
                           "WE", static_cast<unsigned int>(EVNTI_CSR_SEL0_WE), static_cast<unsigned int>(EVNTI_CSR_SEL0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVNTO_CSR", EVNTO_CSR, 0, 0xf03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVNTO_CSR_DIAG1_WE), static_cast<unsigned int>(EVNTO_CSR_DIAG1),
                           "WE", static_cast<unsigned int>(EVNTO_CSR_DIAG0_WE), static_cast<unsigned int>(EVNTO_CSR_DIAG0),
                           "WE", static_cast<unsigned int>(EVNTO_CSR_DIAG_EN_WE), static_cast<unsigned int>(EVNTO_CSR_DIAG_EN),
                           "WE", static_cast<unsigned int>(EVNTO_CSR_SEL1_WE), static_cast<unsigned int>(EVNTO_CSR_SEL1),
                           "WE", static_cast<unsigned int>(EVNTO_CSR_SEL0_WE), static_cast<unsigned int>(EVNTO_CSR_SEL0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("GPIO_IO_SEL", GPIO_IO_SEL, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GPIO_IO_SEL_RW_SEL_WE), static_cast<unsigned int>(GPIO_IO_SEL_RW_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("GPIO_RD", GPIO_RD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("GPIO_WR", GPIO_WR, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GPIO_WR_GPIO_D_WE), static_cast<unsigned int>(GPIO_WR_GPIO_D), static_cast<const char*>(0)));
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
            myRegs.add(new XDB::RegisterInfo("I2C_DIAG", I2C_DIAG, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(I2C_DIAG_EN_WE), static_cast<unsigned int>(I2C_DIAG_EN),
                           "WE", static_cast<unsigned int>(I2C_DIAG_P0FD_WE), static_cast<unsigned int>(I2C_DIAG_P0FD),
                           "WE", static_cast<unsigned int>(I2C_DIAG_P0FC_WE), static_cast<unsigned int>(I2C_DIAG_P0FC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("I2C_RD", I2C_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("I2C_WR", I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_DIAG_RB", JTAG_DIAG_RB, 0, 0xc0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(JTAG_DIAG_RB_TRAN_CLR_WE), static_cast<unsigned int>(JTAG_DIAG_RB_TRAN_CLR),
                           "W", static_cast<unsigned int>(JTAG_DIAG_RB_TRAN_CLR), static_cast<unsigned int>(JTAG_DIAG_RB_TRAN_CLR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RST", RST, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RST_M_SEGBUS_EN_WE), static_cast<unsigned int>(RST_M_SEGBUS_EN),
                           "WE", static_cast<unsigned int>(RST_FRC_CC_FB_PRSNT_WE), static_cast<unsigned int>(RST_FRC_CC_FB_PRSNT),
                           "WE", static_cast<unsigned int>(RST_FPGA_RST_WE), static_cast<unsigned int>(RST_FPGA_RST),
                           "W", static_cast<unsigned int>(RST_FPGA_RST), static_cast<unsigned int>(RST_FPGA_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG_FRC", SEG_DIAG_FRC, 0, 0x31ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SEG_DIAG_FRC_EN_WE), static_cast<unsigned int>(SEG_DIAG_FRC_EN),
                           "WE", static_cast<unsigned int>(SEG_DIAG_FRC_DATA_WE), static_cast<unsigned int>(SEG_DIAG_FRC_DATA),
                           "WE", static_cast<unsigned int>(SEG_DIAG_FRC_EVNT_WE), static_cast<unsigned int>(SEG_DIAG_FRC_EVNT),
                           "WE", static_cast<unsigned int>(SEG_DIAG_FRC_FRM_WE), static_cast<unsigned int>(SEG_DIAG_FRC_FRM),
                           "WE", static_cast<unsigned int>(SEG_DIAG_FRC_CLK_WE), static_cast<unsigned int>(SEG_DIAG_FRC_CLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG_RB", SEG_DIAG_RB, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR", SPI_CSR, 0, 0x3cff7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SPI_CSR_RD_ERR), static_cast<unsigned int>(SPI_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_CSR_WR_ERR), static_cast<unsigned int>(SPI_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_CSR_MODE_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(SPI_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_CSR_PORT_WE), static_cast<unsigned int>(SPI_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_CSR_SPEED_WE), static_cast<unsigned int>(SPI_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_DIAG_CTL", SPI_DIAG_CTL, 0, 0x300ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPI_DIAG_CTL_FRC_DIAG_EN_WE), static_cast<unsigned int>(SPI_DIAG_CTL_FRC_DIAG_EN),
                           "WE", static_cast<unsigned int>(SPI_DIAG_CTL_FRC_P0_MISO_WE), static_cast<unsigned int>(SPI_DIAG_CTL_FRC_P0_MISO),
                           "WE", static_cast<unsigned int>(SPI_DIAG_CTL_FRC_P0_MOSI_WE), static_cast<unsigned int>(SPI_DIAG_CTL_FRC_P0_MOSI),
                           "WE", static_cast<unsigned int>(SPI_DIAG_CTL_FRC_P0_CSN_WE), static_cast<unsigned int>(SPI_DIAG_CTL_FRC_P0_CSN),
                           "WE", static_cast<unsigned int>(SPI_DIAG_CTL_FRC_P0_SCLK_WE), static_cast<unsigned int>(SPI_DIAG_CTL_FRC_P0_SCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_DIAG_RB", SPI_DIAG_RB, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_RD", SPI_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_DMA", SPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR", SPI_WR, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("STATUS", STATUS, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End COBT
      namespace UCST_B { 
     // Begin Module UCST_B_SegIF_Pg0_Pg10
        // Definitions for UCST_B_SegIF_Pg0_Pg10_rev0::TH_EVRGEN
        constexpr  XDB::REG_ADDR_TYPE TH_EVRGEN = 0x10e0;
        constexpr   XDB::REG_MASK_TYPE TH_EVRGEN_FLDBG = 0x1000000;
        constexpr   int TH_EVRGEN_FLDBG_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE TH_EVRGEN_DONE_WE = 0x800000;
        constexpr   int TH_EVRGEN_DONE_WE_OFFSET = 23;
        constexpr   int TH_EVRGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVRGEN_DONE = 0x300000;
        constexpr   int TH_EVRGEN_DONE_OFFSET = 20;
        constexpr   int TH_EVRGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVRGEN_EV_WE = 0x10000;
        constexpr   int TH_EVRGEN_EV_WE_OFFSET = 16;
        constexpr   int TH_EVRGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVRGEN_LEV = 0xff00;
        constexpr   int TH_EVRGEN_LEV_OFFSET = 8;
        constexpr   int TH_EVRGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVRGEN_EV = 0xff;
        constexpr   int TH_EVRGEN_EV_OFFSET = 0;
        constexpr   int TH_EVRGEN_EV_RESET = 0x0;
        // Definitions for UCST_B_SegIF_Pg0_Pg10_rev0::TH_EVRDBG
        constexpr  XDB::REG_ADDR_TYPE TH_EVRDBG = 0x10e4;
        constexpr   XDB::REG_MASK_TYPE TH_EVRDBG_ALGN_EN = 0x80000000;
        constexpr   int TH_EVRDBG_ALGN_EN_OFFSET = 31;
        constexpr   int TH_EVRDBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVRDBG_FRC_WE = 0x40000000;
        constexpr   int TH_EVRDBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE TH_EVRDBG_FRC = 0x20000000;
        constexpr   int TH_EVRDBG_FRC_OFFSET = 29;
        constexpr   int TH_EVRDBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVRDBG_XDAT = 0x1f800000;
        constexpr   int TH_EVRDBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE TH_EVRDBG_FAIL = 0x300000;
        constexpr   int TH_EVRDBG_FAIL_OFFSET = 20;
        constexpr   int TH_EVRDBG_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVRDBG_OPC = 0xf0000;
        constexpr   int TH_EVRDBG_OPC_OFFSET = 16;
        constexpr   int TH_EVRDBG_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVRDBG_OPR = 0xff00;
        constexpr   int TH_EVRDBG_OPR_OFFSET = 8;
        constexpr   int TH_EVRDBG_OPR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_EVRDBG_EV = 0xff;
        constexpr   int TH_EVRDBG_EV_OFFSET = 0;
        constexpr   int TH_EVRDBG_EV_RESET = 0x0;
        // Definitions for UCST_B_SegIF_Pg0_Pg10_rev0::TH_SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE TH_SBUS_LFSR = 0x10e8;
        constexpr   XDB::REG_MASK_TYPE TH_SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int TH_SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int TH_SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for UCST_B_SegIF_Pg0_Pg10_rev0::TH_SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE TH_SBUS_LFSRU = 0x10ec;
        constexpr   XDB::REG_MASK_TYPE TH_SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int TH_SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int TH_SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for UCST_B_SegIF_Pg0_Pg10_rev0::TH_RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE TH_RSRC_MSK = 0x10f0;
        constexpr   XDB::REG_MASK_TYPE TH_RSRC_MSK_DATA = 0xffffffff;
        constexpr   int TH_RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int TH_RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for UCST_B_SegIF_Pg0_Pg10_rev0::TH_RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE TH_RSRC_MSK_P = 0x10f4;
        constexpr   XDB::REG_MASK_TYPE TH_RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        constexpr   int TH_RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE TH_RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        constexpr   int TH_RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        constexpr   int TH_RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        constexpr   int TH_RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        constexpr   int TH_RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_RSRC_MSK_P_MAXR = 0x3ff00;
        constexpr   int TH_RSRC_MSK_P_MAXR_OFFSET = 8;
        constexpr   int TH_RSRC_MSK_P_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_RSRC_MSK_P_CLR = 0x80;
        constexpr   int TH_RSRC_MSK_P_CLR_OFFSET = 7;
        constexpr   int TH_RSRC_MSK_P_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_RSRC_MSK_P_ADR_WE = 0x40;
        constexpr   int TH_RSRC_MSK_P_ADR_WE_OFFSET = 6;
        constexpr   int TH_RSRC_MSK_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_RSRC_MSK_P_ADR = 0x3f;
        constexpr   int TH_RSRC_MSK_P_ADR_OFFSET = 0;
        constexpr   int TH_RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for UCST_B_SegIF_Pg0_Pg10_rev0::TH_FPGA_DIAG
        constexpr  XDB::REG_ADDR_TYPE TH_FPGA_DIAG = 0x10f8;
        constexpr   XDB::REG_MASK_TYPE TH_FPGA_DIAG_B3 = 0xff000000;
        constexpr   int TH_FPGA_DIAG_B3_OFFSET = 24;
        constexpr   int TH_FPGA_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FPGA_DIAG_B2 = 0xff0000;
        constexpr   int TH_FPGA_DIAG_B2_OFFSET = 16;
        constexpr   int TH_FPGA_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FPGA_DIAG_B1 = 0xff00;
        constexpr   int TH_FPGA_DIAG_B1_OFFSET = 8;
        constexpr   int TH_FPGA_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FPGA_DIAG_N1 = 0xf0;
        constexpr   int TH_FPGA_DIAG_N1_OFFSET = 4;
        constexpr   int TH_FPGA_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TH_FPGA_DIAG_N0 = 0xf;
        constexpr   int TH_FPGA_DIAG_N0_OFFSET = 0;
        constexpr   int TH_FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for UCST_B_SegIF_Pg0_Pg10_rev0::TH_FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE TH_FPGA_REV = 0x10fc;
        constexpr   XDB::REG_MASK_TYPE TH_FPGA_REV_MAJOR = 0xff0000;
        constexpr   int TH_FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE TH_FPGA_REV_MINOR = 0xff00;
        constexpr   int TH_FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE TH_FPGA_REV_REV = 0xff;
        constexpr   int TH_FPGA_REV_REV_OFFSET = 0;
      // End Module UCST_B_SegIF_Pg0_Pg10
      // Begin Module UCST_B_CTL_Pg11
        // Definitions for UCST_B_CTL_Pg11_rev0::STATUS
        constexpr  XDB::REG_ADDR_TYPE STATUS = 0x1100;
        constexpr   XDB::REG_MASK_TYPE STATUS_EC_STATE = 0xe0000000;
        constexpr   int STATUS_EC_STATE_OFFSET = 29;
        constexpr   int STATUS_EC_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_EC_STATE_SEL = 0x1e000000;
        constexpr   int STATUS_EC_STATE_SEL_OFFSET = 25;
        constexpr   int STATUS_EC_STATE_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_EVNT_DET_9 = 0x1000000;
        constexpr   int STATUS_EVNT_DET_9_OFFSET = 24;
        constexpr   int STATUS_EVNT_DET_9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_EVNT_DET_8 = 0x800000;
        constexpr   int STATUS_EVNT_DET_8_OFFSET = 23;
        constexpr   int STATUS_EVNT_DET_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_EVNT_DET_7 = 0x400000;
        constexpr   int STATUS_EVNT_DET_7_OFFSET = 22;
        constexpr   int STATUS_EVNT_DET_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_EVNT_DET_6 = 0x200000;
        constexpr   int STATUS_EVNT_DET_6_OFFSET = 21;
        constexpr   int STATUS_EVNT_DET_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_EVNT_DET_5 = 0x100000;
        constexpr   int STATUS_EVNT_DET_5_OFFSET = 20;
        constexpr   int STATUS_EVNT_DET_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_EVNT_DET_4 = 0x80000;
        constexpr   int STATUS_EVNT_DET_4_OFFSET = 19;
        constexpr   int STATUS_EVNT_DET_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_EVNT_DET_3 = 0x40000;
        constexpr   int STATUS_EVNT_DET_3_OFFSET = 18;
        constexpr   int STATUS_EVNT_DET_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_EVNT_DET_2 = 0x20000;
        constexpr   int STATUS_EVNT_DET_2_OFFSET = 17;
        constexpr   int STATUS_EVNT_DET_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_EVNT_DET_1 = 0x10000;
        constexpr   int STATUS_EVNT_DET_1_OFFSET = 16;
        constexpr   int STATUS_EVNT_DET_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_EVNT_DET_0 = 0x8000;
        constexpr   int STATUS_EVNT_DET_0_OFFSET = 15;
        constexpr   int STATUS_EVNT_DET_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DLY_BSY_9 = 0x4000;
        constexpr   int STATUS_DLY_BSY_9_OFFSET = 14;
        constexpr   int STATUS_DLY_BSY_9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DLY_BSY_8 = 0x2000;
        constexpr   int STATUS_DLY_BSY_8_OFFSET = 13;
        constexpr   int STATUS_DLY_BSY_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DLY_BSY_7 = 0x1000;
        constexpr   int STATUS_DLY_BSY_7_OFFSET = 12;
        constexpr   int STATUS_DLY_BSY_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DLY_BSY_6 = 0x800;
        constexpr   int STATUS_DLY_BSY_6_OFFSET = 11;
        constexpr   int STATUS_DLY_BSY_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DLY_BSY_5 = 0x400;
        constexpr   int STATUS_DLY_BSY_5_OFFSET = 10;
        constexpr   int STATUS_DLY_BSY_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DLY_BSY_4 = 0x200;
        constexpr   int STATUS_DLY_BSY_4_OFFSET = 9;
        constexpr   int STATUS_DLY_BSY_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DLY_BSY_3 = 0x100;
        constexpr   int STATUS_DLY_BSY_3_OFFSET = 8;
        constexpr   int STATUS_DLY_BSY_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DLY_BSY_2 = 0x80;
        constexpr   int STATUS_DLY_BSY_2_OFFSET = 7;
        constexpr   int STATUS_DLY_BSY_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DLY_BSY_1 = 0x40;
        constexpr   int STATUS_DLY_BSY_1_OFFSET = 6;
        constexpr   int STATUS_DLY_BSY_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DLY_BSY_0 = 0x20;
        constexpr   int STATUS_DLY_BSY_0_OFFSET = 5;
        constexpr   int STATUS_DLY_BSY_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SPI_RD_ERR = 0x10;
        constexpr   int STATUS_SPI_RD_ERR_OFFSET = 4;
        constexpr   int STATUS_SPI_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SPI_WR_ERR = 0x8;
        constexpr   int STATUS_SPI_WR_ERR_OFFSET = 3;
        constexpr   int STATUS_SPI_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SPI_BSY = 0x4;
        constexpr   int STATUS_SPI_BSY_OFFSET = 2;
        constexpr   int STATUS_SPI_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DCM_SEGSLV_LOCK = 0x2;
        constexpr   int STATUS_DCM_SEGSLV_LOCK_OFFSET = 1;
        constexpr   int STATUS_DCM_SEGSLV_LOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DCM_CLK50_LOCK = 0x1;
        constexpr   int STATUS_DCM_CLK50_LOCK_OFFSET = 0;
        constexpr   int STATUS_DCM_CLK50_LOCK_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::RST
        constexpr  XDB::REG_ADDR_TYPE RST = 0x1104;
        constexpr   XDB::REG_MASK_TYPE RST_FPGA_RST = 0x1;
        constexpr   int RST_FPGA_RST_OFFSET = 0;
        constexpr   int RST_FPGA_RST_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::EVNT_CSR
        constexpr  XDB::REG_ADDR_TYPE EVNT_CSR = 0x1108;
        constexpr   XDB::REG_MASK_TYPE EVNT_CSR_EVNT_SRC_WE = 0x800;
        constexpr   int EVNT_CSR_EVNT_SRC_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE EVNT_CSR_EVNT_SRC = 0x400;
        constexpr   int EVNT_CSR_EVNT_SRC_OFFSET = 10;
        constexpr   int EVNT_CSR_EVNT_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CSR_FRC_EC_WE = 0x200;
        constexpr   int EVNT_CSR_FRC_EC_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE EVNT_CSR_FRC_EC = 0x100;
        constexpr   int EVNT_CSR_FRC_EC_OFFSET = 8;
        constexpr   int EVNT_CSR_FRC_EC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CSR_FRC_LVL_EN_WE = 0x80;
        constexpr   int EVNT_CSR_FRC_LVL_EN_WE_OFFSET = 7;
        constexpr   int EVNT_CSR_FRC_LVL_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CSR_FRC_LVL_EN = 0x40;
        constexpr   int EVNT_CSR_FRC_LVL_EN_OFFSET = 6;
        constexpr   int EVNT_CSR_FRC_LVL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CSR_FRC_LVL_WE = 0x20;
        constexpr   int EVNT_CSR_FRC_LVL_WE_OFFSET = 5;
        constexpr   int EVNT_CSR_FRC_LVL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CSR_FRC_LVL = 0x10;
        constexpr   int EVNT_CSR_FRC_LVL_OFFSET = 4;
        constexpr   int EVNT_CSR_FRC_LVL_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::EVNT_CTRL_EN
        constexpr  XDB::REG_ADDR_TYPE EVNT_CTRL_EN = 0x110c;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH9_WE = 0x2000000;
        constexpr   int EVNT_CTRL_EN_CH9_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH8_WE = 0x1000000;
        constexpr   int EVNT_CTRL_EN_CH8_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH7_WE = 0x800000;
        constexpr   int EVNT_CTRL_EN_CH7_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH6_WE = 0x400000;
        constexpr   int EVNT_CTRL_EN_CH6_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH5_WE = 0x200000;
        constexpr   int EVNT_CTRL_EN_CH5_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH4_WE = 0x100000;
        constexpr   int EVNT_CTRL_EN_CH4_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH3_WE = 0x80000;
        constexpr   int EVNT_CTRL_EN_CH3_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH2_WE = 0x40000;
        constexpr   int EVNT_CTRL_EN_CH2_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH1_WE = 0x20000;
        constexpr   int EVNT_CTRL_EN_CH1_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH0_WE = 0x10000;
        constexpr   int EVNT_CTRL_EN_CH0_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH9 = 0x200;
        constexpr   int EVNT_CTRL_EN_CH9_OFFSET = 9;
        constexpr   int EVNT_CTRL_EN_CH9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH8 = 0x100;
        constexpr   int EVNT_CTRL_EN_CH8_OFFSET = 8;
        constexpr   int EVNT_CTRL_EN_CH8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH7 = 0x80;
        constexpr   int EVNT_CTRL_EN_CH7_OFFSET = 7;
        constexpr   int EVNT_CTRL_EN_CH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH6 = 0x40;
        constexpr   int EVNT_CTRL_EN_CH6_OFFSET = 6;
        constexpr   int EVNT_CTRL_EN_CH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH5 = 0x20;
        constexpr   int EVNT_CTRL_EN_CH5_OFFSET = 5;
        constexpr   int EVNT_CTRL_EN_CH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH4 = 0x10;
        constexpr   int EVNT_CTRL_EN_CH4_OFFSET = 4;
        constexpr   int EVNT_CTRL_EN_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH3 = 0x8;
        constexpr   int EVNT_CTRL_EN_CH3_OFFSET = 3;
        constexpr   int EVNT_CTRL_EN_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH2 = 0x4;
        constexpr   int EVNT_CTRL_EN_CH2_OFFSET = 2;
        constexpr   int EVNT_CTRL_EN_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH1 = 0x2;
        constexpr   int EVNT_CTRL_EN_CH1_OFFSET = 1;
        constexpr   int EVNT_CTRL_EN_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVNT_CTRL_EN_CH0 = 0x1;
        constexpr   int EVNT_CTRL_EN_CH0_OFFSET = 0;
        constexpr   int EVNT_CTRL_EN_CH0_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::ST_SW_ON_DLY
        constexpr  XDB::REG_ADDR_TYPE ST_SW_ON_DLY = 0x1110;
        constexpr   XDB::REG_MASK_TYPE ST_SW_ON_DLY_DATA = 0xffffff;
        constexpr   int ST_SW_ON_DLY_DATA_OFFSET = 0;
        constexpr   int ST_SW_ON_DLY_DATA_RESET = 0x61a8;
        // Definitions for UCST_B_CTL_Pg11_rev0::ST_SW_OFF_DLY
        constexpr  XDB::REG_ADDR_TYPE ST_SW_OFF_DLY = 0x1114;
        constexpr   XDB::REG_MASK_TYPE ST_SW_OFF_DLY_DATA = 0xffffff;
        constexpr   int ST_SW_OFF_DLY_DATA_OFFSET = 0;
        constexpr   int ST_SW_OFF_DLY_DATA_RESET = 0x9c4;
        // Definitions for UCST_B_CTL_Pg11_rev0::HV_SW_ON_DLY
        constexpr  XDB::REG_ADDR_TYPE HV_SW_ON_DLY = 0x1118;
        constexpr   XDB::REG_MASK_TYPE HV_SW_ON_DLY_DATA = 0xffffff;
        constexpr   int HV_SW_ON_DLY_DATA_OFFSET = 0;
        constexpr   int HV_SW_ON_DLY_DATA_RESET = 0xc;
        // Definitions for UCST_B_CTL_Pg11_rev0::HV_SW_OFF_DLY
        constexpr  XDB::REG_ADDR_TYPE HV_SW_OFF_DLY = 0x111c;
        constexpr   XDB::REG_MASK_TYPE HV_SW_OFF_DLY_DATA = 0xffffff;
        constexpr   int HV_SW_OFF_DLY_DATA_OFFSET = 0;
        constexpr   int HV_SW_OFF_DLY_DATA_RESET = 0x9;
        // Definitions for UCST_B_CTL_Pg11_rev0::FRC_ST_CTRL
        constexpr  XDB::REG_ADDR_TYPE FRC_ST_CTRL = 0x1120;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH9_WE = 0x2000000;
        constexpr   int FRC_ST_CTRL_CH9_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH8_WE = 0x1000000;
        constexpr   int FRC_ST_CTRL_CH8_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH7_WE = 0x800000;
        constexpr   int FRC_ST_CTRL_CH7_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH6_WE = 0x400000;
        constexpr   int FRC_ST_CTRL_CH6_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH5_WE = 0x200000;
        constexpr   int FRC_ST_CTRL_CH5_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH4_WE = 0x100000;
        constexpr   int FRC_ST_CTRL_CH4_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH3_WE = 0x80000;
        constexpr   int FRC_ST_CTRL_CH3_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH2_WE = 0x40000;
        constexpr   int FRC_ST_CTRL_CH2_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH1_WE = 0x20000;
        constexpr   int FRC_ST_CTRL_CH1_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH0_WE = 0x10000;
        constexpr   int FRC_ST_CTRL_CH0_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH9 = 0x200;
        constexpr   int FRC_ST_CTRL_CH9_OFFSET = 9;
        constexpr   int FRC_ST_CTRL_CH9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH8 = 0x100;
        constexpr   int FRC_ST_CTRL_CH8_OFFSET = 8;
        constexpr   int FRC_ST_CTRL_CH8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH7 = 0x80;
        constexpr   int FRC_ST_CTRL_CH7_OFFSET = 7;
        constexpr   int FRC_ST_CTRL_CH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH6 = 0x40;
        constexpr   int FRC_ST_CTRL_CH6_OFFSET = 6;
        constexpr   int FRC_ST_CTRL_CH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH5 = 0x20;
        constexpr   int FRC_ST_CTRL_CH5_OFFSET = 5;
        constexpr   int FRC_ST_CTRL_CH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH4 = 0x10;
        constexpr   int FRC_ST_CTRL_CH4_OFFSET = 4;
        constexpr   int FRC_ST_CTRL_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH3 = 0x8;
        constexpr   int FRC_ST_CTRL_CH3_OFFSET = 3;
        constexpr   int FRC_ST_CTRL_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH2 = 0x4;
        constexpr   int FRC_ST_CTRL_CH2_OFFSET = 2;
        constexpr   int FRC_ST_CTRL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH1 = 0x2;
        constexpr   int FRC_ST_CTRL_CH1_OFFSET = 1;
        constexpr   int FRC_ST_CTRL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_ST_CTRL_CH0 = 0x1;
        constexpr   int FRC_ST_CTRL_CH0_OFFSET = 0;
        constexpr   int FRC_ST_CTRL_CH0_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::FRC_HV_CTRL
        constexpr  XDB::REG_ADDR_TYPE FRC_HV_CTRL = 0x1124;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH9_WE = 0x2000000;
        constexpr   int FRC_HV_CTRL_CH9_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH8_WE = 0x1000000;
        constexpr   int FRC_HV_CTRL_CH8_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH7_WE = 0x800000;
        constexpr   int FRC_HV_CTRL_CH7_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH6_WE = 0x400000;
        constexpr   int FRC_HV_CTRL_CH6_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH5_WE = 0x200000;
        constexpr   int FRC_HV_CTRL_CH5_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH4_WE = 0x100000;
        constexpr   int FRC_HV_CTRL_CH4_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH3_WE = 0x80000;
        constexpr   int FRC_HV_CTRL_CH3_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH2_WE = 0x40000;
        constexpr   int FRC_HV_CTRL_CH2_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH1_WE = 0x20000;
        constexpr   int FRC_HV_CTRL_CH1_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH0_WE = 0x10000;
        constexpr   int FRC_HV_CTRL_CH0_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH9 = 0x200;
        constexpr   int FRC_HV_CTRL_CH9_OFFSET = 9;
        constexpr   int FRC_HV_CTRL_CH9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH8 = 0x100;
        constexpr   int FRC_HV_CTRL_CH8_OFFSET = 8;
        constexpr   int FRC_HV_CTRL_CH8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH7 = 0x80;
        constexpr   int FRC_HV_CTRL_CH7_OFFSET = 7;
        constexpr   int FRC_HV_CTRL_CH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH6 = 0x40;
        constexpr   int FRC_HV_CTRL_CH6_OFFSET = 6;
        constexpr   int FRC_HV_CTRL_CH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH5 = 0x20;
        constexpr   int FRC_HV_CTRL_CH5_OFFSET = 5;
        constexpr   int FRC_HV_CTRL_CH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH4 = 0x10;
        constexpr   int FRC_HV_CTRL_CH4_OFFSET = 4;
        constexpr   int FRC_HV_CTRL_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH3 = 0x8;
        constexpr   int FRC_HV_CTRL_CH3_OFFSET = 3;
        constexpr   int FRC_HV_CTRL_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH2 = 0x4;
        constexpr   int FRC_HV_CTRL_CH2_OFFSET = 2;
        constexpr   int FRC_HV_CTRL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH1 = 0x2;
        constexpr   int FRC_HV_CTRL_CH1_OFFSET = 1;
        constexpr   int FRC_HV_CTRL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FRC_HV_CTRL_CH0 = 0x1;
        constexpr   int FRC_HV_CTRL_CH0_OFFSET = 0;
        constexpr   int FRC_HV_CTRL_CH0_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::DAC_SPI
        constexpr  XDB::REG_ADDR_TYPE DAC_SPI = 0x112c;
        constexpr   XDB::REG_MASK_TYPE DAC_SPI_BUSY = 0x10000;
        constexpr   int DAC_SPI_BUSY_OFFSET = 16;
        constexpr   int DAC_SPI_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DAC_SPI_DATA = 0xffff;
        constexpr   int DAC_SPI_DATA_OFFSET = 0;
        constexpr   int DAC_SPI_DATA_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::GPIO_IO_SEL
        constexpr  XDB::REG_ADDR_TYPE GPIO_IO_SEL = 0x1138;
        constexpr   XDB::REG_MASK_TYPE GPIO_IO_SEL_RW_SEL_WE = 0xffff0000;
        constexpr   int GPIO_IO_SEL_RW_SEL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE GPIO_IO_SEL_RW_SEL = 0xffff;
        constexpr   int GPIO_IO_SEL_RW_SEL_OFFSET = 0;
        constexpr   int GPIO_IO_SEL_RW_SEL_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::GPIO_WR
        constexpr  XDB::REG_ADDR_TYPE GPIO_WR = 0x113c;
        constexpr   XDB::REG_MASK_TYPE GPIO_WR_GPIO_D_WE = 0xffff0000;
        constexpr   int GPIO_WR_GPIO_D_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE GPIO_WR_GPIO_D = 0xffff;
        constexpr   int GPIO_WR_GPIO_D_OFFSET = 0;
        constexpr   int GPIO_WR_GPIO_D_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::GPIO_RD
        constexpr  XDB::REG_ADDR_TYPE GPIO_RD = 0x1140;
        constexpr   XDB::REG_MASK_TYPE GPIO_RD_GPIO_RB = 0xffff;
        constexpr   int GPIO_RD_GPIO_RB_OFFSET = 0;
        constexpr   int GPIO_RD_GPIO_RB_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::JTAG_SEL
        constexpr  XDB::REG_ADDR_TYPE JTAG_SEL = 0x1144;
        constexpr   XDB::REG_MASK_TYPE JTAG_SEL_CH_WE = 0x8;
        constexpr   int JTAG_SEL_CH_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE JTAG_SEL_CH = 0x7;
        constexpr   int JTAG_SEL_CH_OFFSET = 0;
        constexpr   int JTAG_SEL_CH_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::EVNT_TO_HV_OFF_DLY
        constexpr  XDB::REG_ADDR_TYPE EVNT_TO_HV_OFF_DLY = 0x1148;
        constexpr   XDB::REG_MASK_TYPE EVNT_TO_HV_OFF_DLY_DATA = 0xffffff;
        constexpr   int EVNT_TO_HV_OFF_DLY_DATA_OFFSET = 0;
        constexpr   int EVNT_TO_HV_OFF_DLY_DATA_RESET = 0x1388;
        // Definitions for UCST_B_CTL_Pg11_rev0::PREC_HV_ATTEN_TO_CAL
        constexpr  XDB::REG_ADDR_TYPE PREC_HV_ATTEN_TO_CAL = 0x114c;
        constexpr   XDB::REG_MASK_TYPE PREC_HV_ATTEN_TO_CAL_DATA = 0xf;
        constexpr   int PREC_HV_ATTEN_TO_CAL_DATA_OFFSET = 0;
        constexpr   int PREC_HV_ATTEN_TO_CAL_DATA_RESET = 0x0;
        // Definitions for UCST_B_CTL_Pg11_rev0::DISCONNECT
        constexpr  XDB::REG_ADDR_TYPE DISCONNECT = 0x1150;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH9_WE = 0x2000000;
        constexpr   int DISCONNECT_CH9_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH8_WE = 0x1000000;
        constexpr   int DISCONNECT_CH8_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH7_WE = 0x800000;
        constexpr   int DISCONNECT_CH7_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH6_WE = 0x400000;
        constexpr   int DISCONNECT_CH6_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH5_WE = 0x200000;
        constexpr   int DISCONNECT_CH5_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH4_WE = 0x100000;
        constexpr   int DISCONNECT_CH4_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH3_WE = 0x80000;
        constexpr   int DISCONNECT_CH3_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH2_WE = 0x40000;
        constexpr   int DISCONNECT_CH2_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH1_WE = 0x20000;
        constexpr   int DISCONNECT_CH1_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH0_WE = 0x10000;
        constexpr   int DISCONNECT_CH0_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH9 = 0x200;
        constexpr   int DISCONNECT_CH9_OFFSET = 9;
        constexpr   int DISCONNECT_CH9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH8 = 0x100;
        constexpr   int DISCONNECT_CH8_OFFSET = 8;
        constexpr   int DISCONNECT_CH8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH7 = 0x80;
        constexpr   int DISCONNECT_CH7_OFFSET = 7;
        constexpr   int DISCONNECT_CH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH6 = 0x40;
        constexpr   int DISCONNECT_CH6_OFFSET = 6;
        constexpr   int DISCONNECT_CH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH5 = 0x20;
        constexpr   int DISCONNECT_CH5_OFFSET = 5;
        constexpr   int DISCONNECT_CH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH4 = 0x10;
        constexpr   int DISCONNECT_CH4_OFFSET = 4;
        constexpr   int DISCONNECT_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH3 = 0x8;
        constexpr   int DISCONNECT_CH3_OFFSET = 3;
        constexpr   int DISCONNECT_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH2 = 0x4;
        constexpr   int DISCONNECT_CH2_OFFSET = 2;
        constexpr   int DISCONNECT_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH1 = 0x2;
        constexpr   int DISCONNECT_CH1_OFFSET = 1;
        constexpr   int DISCONNECT_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISCONNECT_CH0 = 0x1;
        constexpr   int DISCONNECT_CH0_OFFSET = 0;
        constexpr   int DISCONNECT_CH0_RESET = 0x0;
      // End Module UCST_B_CTL_Pg11
      // Begin Module UCST_B_SPI_0_Pg12
        // Definitions for UCST_B_SPI_0_Pg12_rev0::SPI_0_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_0_CSR = 0x1200;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_BUSY = 0x80000000;
        constexpr   int SPI_0_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_0_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_SEL_EVNT_WE = 0x40000000;
        constexpr   int SPI_0_CSR_SEL_EVNT_WE_OFFSET = 30;
        constexpr   int SPI_0_CSR_SEL_EVNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_SEL_EVNT = 0x38000000;
        constexpr   int SPI_0_CSR_SEL_EVNT_OFFSET = 27;
        constexpr   int SPI_0_CSR_SEL_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_SM = 0x7000000;
        constexpr   int SPI_0_CSR_SM_OFFSET = 24;
        constexpr   int SPI_0_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_0_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_0_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_0_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_0_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_0_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_0_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_0_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_0_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_0_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_0_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_MODE_WE = 0x800;
        constexpr   int SPI_0_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_0_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_MODE = 0x600;
        constexpr   int SPI_0_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_0_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_0_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_0_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_0_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_0_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_PORT_WE = 0x40;
        constexpr   int SPI_0_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_0_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_PORT = 0x30;
        constexpr   int SPI_0_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_0_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_0_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_0_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_CSR_SPEED = 0x3;
        constexpr   int SPI_0_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_0_CSR_SPEED_RESET = 0x0;
        // Definitions for UCST_B_SPI_0_Pg12_rev0::SPI_0_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_0_WR = 0x1204;
        constexpr   XDB::REG_MASK_TYPE SPI_0_WR_RD_RST = 0x8000000;
        constexpr   int SPI_0_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_0_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_WR_CS = 0x4000000;
        constexpr   int SPI_0_WR_CS_OFFSET = 26;
        constexpr   int SPI_0_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_0_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_0_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_0_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_0_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_WR_BYTE1 = 0xff00;
        constexpr   int SPI_0_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_0_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_0_WR_BYTE0 = 0xff;
        constexpr   int SPI_0_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_0_WR_BYTE0_RESET = 0x0;
        // Definitions for UCST_B_SPI_0_Pg12_rev0::SPI_0_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_0_RD_DMA = 0x1208;
        constexpr   XDB::REG_MASK_TYPE SPI_0_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_0_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_0_RD_DMA_DAT_RESET = 0x0;
        // Definitions for UCST_B_SPI_0_Pg12_rev0::SPI_0_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_0_RD = 0x120c;
        constexpr   XDB::REG_MASK_TYPE SPI_0_RD_DAT = 0xffffffff;
        constexpr   int SPI_0_RD_DAT_OFFSET = 0;
        constexpr   int SPI_0_RD_DAT_RESET = 0x0;
      // End Module UCST_B_SPI_0_Pg12
      // Begin Module UCST_B_SPI_1_Pg13
        // Definitions for UCST_B_SPI_1_Pg13_rev0::SPI_1_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_1_CSR = 0x1300;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_BUSY = 0x80000000;
        constexpr   int SPI_1_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_1_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_SEL_EVNT_WE = 0x40000000;
        constexpr   int SPI_1_CSR_SEL_EVNT_WE_OFFSET = 30;
        constexpr   int SPI_1_CSR_SEL_EVNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_SEL_EVNT = 0x38000000;
        constexpr   int SPI_1_CSR_SEL_EVNT_OFFSET = 27;
        constexpr   int SPI_1_CSR_SEL_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_SM = 0x7000000;
        constexpr   int SPI_1_CSR_SM_OFFSET = 24;
        constexpr   int SPI_1_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_1_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_1_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_1_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_1_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_1_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_1_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_1_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_1_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_1_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_1_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_MODE_WE = 0x800;
        constexpr   int SPI_1_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_1_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_MODE = 0x600;
        constexpr   int SPI_1_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_1_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_1_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_1_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_1_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_1_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_PORT_WE = 0x40;
        constexpr   int SPI_1_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_1_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_PORT = 0x30;
        constexpr   int SPI_1_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_1_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_1_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_1_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_CSR_SPEED = 0x3;
        constexpr   int SPI_1_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_1_CSR_SPEED_RESET = 0x0;
        // Definitions for UCST_B_SPI_1_Pg13_rev0::SPI_1_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_1_WR = 0x1304;
        constexpr   XDB::REG_MASK_TYPE SPI_1_WR_RD_RST = 0x8000000;
        constexpr   int SPI_1_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_1_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_WR_CS = 0x4000000;
        constexpr   int SPI_1_WR_CS_OFFSET = 26;
        constexpr   int SPI_1_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_1_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_1_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_1_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_1_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_WR_BYTE1 = 0xff00;
        constexpr   int SPI_1_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_1_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_1_WR_BYTE0 = 0xff;
        constexpr   int SPI_1_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_1_WR_BYTE0_RESET = 0x0;
        // Definitions for UCST_B_SPI_1_Pg13_rev0::SPI_1_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_1_RD_DMA = 0x1308;
        constexpr   XDB::REG_MASK_TYPE SPI_1_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_1_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_1_RD_DMA_DAT_RESET = 0x0;
        // Definitions for UCST_B_SPI_1_Pg13_rev0::SPI_1_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_1_RD = 0x130c;
        constexpr   XDB::REG_MASK_TYPE SPI_1_RD_DAT = 0xffffffff;
        constexpr   int SPI_1_RD_DAT_OFFSET = 0;
        constexpr   int SPI_1_RD_DAT_RESET = 0x0;
      // End Module UCST_B_SPI_1_Pg13
      // Begin Module UCST_B_SPI_2_Pg14
        // Definitions for UCST_B_SPI_2_Pg14_rev0::SPI_2_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_2_CSR = 0x1400;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_BUSY = 0x80000000;
        constexpr   int SPI_2_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_2_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_SEL_EVNT_WE = 0x40000000;
        constexpr   int SPI_2_CSR_SEL_EVNT_WE_OFFSET = 30;
        constexpr   int SPI_2_CSR_SEL_EVNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_SEL_EVNT = 0x38000000;
        constexpr   int SPI_2_CSR_SEL_EVNT_OFFSET = 27;
        constexpr   int SPI_2_CSR_SEL_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_SM = 0x7000000;
        constexpr   int SPI_2_CSR_SM_OFFSET = 24;
        constexpr   int SPI_2_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_2_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_2_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_2_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_2_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_2_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_2_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_2_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_2_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_2_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_2_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_MODE_WE = 0x800;
        constexpr   int SPI_2_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_2_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_MODE = 0x600;
        constexpr   int SPI_2_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_2_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_2_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_2_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_2_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_2_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_PORT_WE = 0x40;
        constexpr   int SPI_2_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_2_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_PORT = 0x30;
        constexpr   int SPI_2_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_2_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_2_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_2_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_CSR_SPEED = 0x3;
        constexpr   int SPI_2_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_2_CSR_SPEED_RESET = 0x0;
        // Definitions for UCST_B_SPI_2_Pg14_rev0::SPI_2_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_2_WR = 0x1404;
        constexpr   XDB::REG_MASK_TYPE SPI_2_WR_RD_RST = 0x8000000;
        constexpr   int SPI_2_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_2_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_WR_CS = 0x4000000;
        constexpr   int SPI_2_WR_CS_OFFSET = 26;
        constexpr   int SPI_2_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_2_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_2_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_2_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_2_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_WR_BYTE1 = 0xff00;
        constexpr   int SPI_2_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_2_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_2_WR_BYTE0 = 0xff;
        constexpr   int SPI_2_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_2_WR_BYTE0_RESET = 0x0;
        // Definitions for UCST_B_SPI_2_Pg14_rev0::SPI_2_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_2_RD_DMA = 0x1408;
        constexpr   XDB::REG_MASK_TYPE SPI_2_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_2_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_2_RD_DMA_DAT_RESET = 0x0;
        // Definitions for UCST_B_SPI_2_Pg14_rev0::SPI_2_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_2_RD = 0x140c;
        constexpr   XDB::REG_MASK_TYPE SPI_2_RD_DAT = 0xffffffff;
        constexpr   int SPI_2_RD_DAT_OFFSET = 0;
        constexpr   int SPI_2_RD_DAT_RESET = 0x0;
      // End Module UCST_B_SPI_2_Pg14
      // Begin Module UCST_B_SPI_3_Pg15
        // Definitions for UCST_B_SPI_3_Pg15_rev0::SPI_3_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_3_CSR = 0x1500;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_BUSY = 0x80000000;
        constexpr   int SPI_3_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_3_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_SEL_EVNT_WE = 0x40000000;
        constexpr   int SPI_3_CSR_SEL_EVNT_WE_OFFSET = 30;
        constexpr   int SPI_3_CSR_SEL_EVNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_SEL_EVNT = 0x38000000;
        constexpr   int SPI_3_CSR_SEL_EVNT_OFFSET = 27;
        constexpr   int SPI_3_CSR_SEL_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_SM = 0x7000000;
        constexpr   int SPI_3_CSR_SM_OFFSET = 24;
        constexpr   int SPI_3_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_3_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_3_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_3_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_3_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_3_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_3_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_3_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_3_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_3_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_3_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_MODE_WE = 0x800;
        constexpr   int SPI_3_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_3_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_MODE = 0x600;
        constexpr   int SPI_3_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_3_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_3_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_3_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_3_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_3_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_PORT_WE = 0x40;
        constexpr   int SPI_3_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_3_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_PORT = 0x30;
        constexpr   int SPI_3_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_3_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_3_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_3_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_CSR_SPEED = 0x3;
        constexpr   int SPI_3_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_3_CSR_SPEED_RESET = 0x0;
        // Definitions for UCST_B_SPI_3_Pg15_rev0::SPI_3_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_3_WR = 0x1504;
        constexpr   XDB::REG_MASK_TYPE SPI_3_WR_RD_RST = 0x8000000;
        constexpr   int SPI_3_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_3_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_WR_CS = 0x4000000;
        constexpr   int SPI_3_WR_CS_OFFSET = 26;
        constexpr   int SPI_3_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_3_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_3_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_3_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_3_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_WR_BYTE1 = 0xff00;
        constexpr   int SPI_3_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_3_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_3_WR_BYTE0 = 0xff;
        constexpr   int SPI_3_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_3_WR_BYTE0_RESET = 0x0;
        // Definitions for UCST_B_SPI_3_Pg15_rev0::SPI_3_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_3_RD_DMA = 0x1508;
        constexpr   XDB::REG_MASK_TYPE SPI_3_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_3_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_3_RD_DMA_DAT_RESET = 0x0;
        // Definitions for UCST_B_SPI_3_Pg15_rev0::SPI_3_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_3_RD = 0x150c;
        constexpr   XDB::REG_MASK_TYPE SPI_3_RD_DAT = 0xffffffff;
        constexpr   int SPI_3_RD_DAT_OFFSET = 0;
        constexpr   int SPI_3_RD_DAT_RESET = 0x0;
      // End Module UCST_B_SPI_3_Pg15
      // Begin Module UCST_B_SPI_4_Pg16
        // Definitions for UCST_B_SPI_4_Pg16_rev0::SPI_4_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_4_CSR = 0x1600;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_BUSY = 0x80000000;
        constexpr   int SPI_4_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_4_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_SEL_EVNT_WE = 0x40000000;
        constexpr   int SPI_4_CSR_SEL_EVNT_WE_OFFSET = 30;
        constexpr   int SPI_4_CSR_SEL_EVNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_SEL_EVNT = 0x38000000;
        constexpr   int SPI_4_CSR_SEL_EVNT_OFFSET = 27;
        constexpr   int SPI_4_CSR_SEL_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_SM = 0x7000000;
        constexpr   int SPI_4_CSR_SM_OFFSET = 24;
        constexpr   int SPI_4_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_4_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_4_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_4_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_4_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_4_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_4_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_4_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_4_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_4_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_4_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_MODE_WE = 0x800;
        constexpr   int SPI_4_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_4_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_MODE = 0x600;
        constexpr   int SPI_4_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_4_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_4_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_4_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_4_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_4_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_PORT_WE = 0x40;
        constexpr   int SPI_4_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_4_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_PORT = 0x30;
        constexpr   int SPI_4_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_4_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_4_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_4_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_CSR_SPEED = 0x3;
        constexpr   int SPI_4_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_4_CSR_SPEED_RESET = 0x0;
        // Definitions for UCST_B_SPI_4_Pg16_rev0::SPI_4_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_4_WR = 0x1604;
        constexpr   XDB::REG_MASK_TYPE SPI_4_WR_RD_RST = 0x8000000;
        constexpr   int SPI_4_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_4_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_WR_CS = 0x4000000;
        constexpr   int SPI_4_WR_CS_OFFSET = 26;
        constexpr   int SPI_4_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_4_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_4_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_4_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_4_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_WR_BYTE1 = 0xff00;
        constexpr   int SPI_4_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_4_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_4_WR_BYTE0 = 0xff;
        constexpr   int SPI_4_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_4_WR_BYTE0_RESET = 0x0;
        // Definitions for UCST_B_SPI_4_Pg16_rev0::SPI_4_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_4_RD_DMA = 0x1608;
        constexpr   XDB::REG_MASK_TYPE SPI_4_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_4_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_4_RD_DMA_DAT_RESET = 0x0;
        // Definitions for UCST_B_SPI_4_Pg16_rev0::SPI_4_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_4_RD = 0x160c;
        constexpr   XDB::REG_MASK_TYPE SPI_4_RD_DAT = 0xffffffff;
        constexpr   int SPI_4_RD_DAT_OFFSET = 0;
        constexpr   int SPI_4_RD_DAT_RESET = 0x0;
      // End Module UCST_B_SPI_4_Pg16
      // Begin Module UCST_B_SPI_5_Pg17
        // Definitions for UCST_B_SPI_5_Pg17_rev0::SPI_5_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_5_CSR = 0x1700;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_BUSY = 0x80000000;
        constexpr   int SPI_5_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_5_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_SEL_EVNT_WE = 0x40000000;
        constexpr   int SPI_5_CSR_SEL_EVNT_WE_OFFSET = 30;
        constexpr   int SPI_5_CSR_SEL_EVNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_SEL_EVNT = 0x38000000;
        constexpr   int SPI_5_CSR_SEL_EVNT_OFFSET = 27;
        constexpr   int SPI_5_CSR_SEL_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_SM = 0x7000000;
        constexpr   int SPI_5_CSR_SM_OFFSET = 24;
        constexpr   int SPI_5_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_5_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_5_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_5_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_5_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_5_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_5_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_5_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_5_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_5_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_5_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_MODE_WE = 0x800;
        constexpr   int SPI_5_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_5_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_MODE = 0x600;
        constexpr   int SPI_5_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_5_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_5_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_5_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_5_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_5_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_PORT_WE = 0x40;
        constexpr   int SPI_5_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_5_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_PORT = 0x30;
        constexpr   int SPI_5_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_5_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_5_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_5_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_CSR_SPEED = 0x3;
        constexpr   int SPI_5_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_5_CSR_SPEED_RESET = 0x0;
        // Definitions for UCST_B_SPI_5_Pg17_rev0::SPI_5_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_5_WR = 0x1704;
        constexpr   XDB::REG_MASK_TYPE SPI_5_WR_RD_RST = 0x8000000;
        constexpr   int SPI_5_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_5_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_WR_CS = 0x4000000;
        constexpr   int SPI_5_WR_CS_OFFSET = 26;
        constexpr   int SPI_5_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_5_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_5_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_5_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_5_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_WR_BYTE1 = 0xff00;
        constexpr   int SPI_5_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_5_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_5_WR_BYTE0 = 0xff;
        constexpr   int SPI_5_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_5_WR_BYTE0_RESET = 0x0;
        // Definitions for UCST_B_SPI_5_Pg17_rev0::SPI_5_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_5_RD_DMA = 0x1708;
        constexpr   XDB::REG_MASK_TYPE SPI_5_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_5_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_5_RD_DMA_DAT_RESET = 0x0;
        // Definitions for UCST_B_SPI_5_Pg17_rev0::SPI_5_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_5_RD = 0x170c;
        constexpr   XDB::REG_MASK_TYPE SPI_5_RD_DAT = 0xffffffff;
        constexpr   int SPI_5_RD_DAT_OFFSET = 0;
        constexpr   int SPI_5_RD_DAT_RESET = 0x0;
      // End Module UCST_B_SPI_5_Pg17
      // Begin Module UCST_B_SPI_6_Pg18
        // Definitions for UCST_B_SPI_6_Pg18_rev0::SPI_6_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_6_CSR = 0x1800;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_BUSY = 0x80000000;
        constexpr   int SPI_6_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_6_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_SEL_EVNT_WE = 0x40000000;
        constexpr   int SPI_6_CSR_SEL_EVNT_WE_OFFSET = 30;
        constexpr   int SPI_6_CSR_SEL_EVNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_SEL_EVNT = 0x38000000;
        constexpr   int SPI_6_CSR_SEL_EVNT_OFFSET = 27;
        constexpr   int SPI_6_CSR_SEL_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_SM = 0x7000000;
        constexpr   int SPI_6_CSR_SM_OFFSET = 24;
        constexpr   int SPI_6_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_6_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_6_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_6_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_6_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_6_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_6_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_6_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_6_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_6_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_6_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_MODE_WE = 0x800;
        constexpr   int SPI_6_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_6_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_MODE = 0x600;
        constexpr   int SPI_6_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_6_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_6_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_6_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_6_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_6_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_PORT_WE = 0x40;
        constexpr   int SPI_6_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_6_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_PORT = 0x30;
        constexpr   int SPI_6_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_6_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_6_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_6_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_CSR_SPEED = 0x3;
        constexpr   int SPI_6_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_6_CSR_SPEED_RESET = 0x0;
        // Definitions for UCST_B_SPI_6_Pg18_rev0::SPI_6_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_6_WR = 0x1804;
        constexpr   XDB::REG_MASK_TYPE SPI_6_WR_RD_RST = 0x8000000;
        constexpr   int SPI_6_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_6_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_WR_CS = 0x4000000;
        constexpr   int SPI_6_WR_CS_OFFSET = 26;
        constexpr   int SPI_6_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_6_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_6_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_6_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_6_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_WR_BYTE1 = 0xff00;
        constexpr   int SPI_6_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_6_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_6_WR_BYTE0 = 0xff;
        constexpr   int SPI_6_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_6_WR_BYTE0_RESET = 0x0;
        // Definitions for UCST_B_SPI_6_Pg18_rev0::SPI_6_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_6_RD_DMA = 0x1808;
        constexpr   XDB::REG_MASK_TYPE SPI_6_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_6_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_6_RD_DMA_DAT_RESET = 0x0;
        // Definitions for UCST_B_SPI_6_Pg18_rev0::SPI_6_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_6_RD = 0x180c;
        constexpr   XDB::REG_MASK_TYPE SPI_6_RD_DAT = 0xffffffff;
        constexpr   int SPI_6_RD_DAT_OFFSET = 0;
        constexpr   int SPI_6_RD_DAT_RESET = 0x0;
      // End Module UCST_B_SPI_6_Pg18
      // Begin Module UCST_B_SPI_7_Pg19
        // Definitions for UCST_B_SPI_7_Pg19_rev0::SPI_7_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_7_CSR = 0x1900;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_BUSY = 0x80000000;
        constexpr   int SPI_7_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_7_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_SEL_EVNT_WE = 0x40000000;
        constexpr   int SPI_7_CSR_SEL_EVNT_WE_OFFSET = 30;
        constexpr   int SPI_7_CSR_SEL_EVNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_SEL_EVNT = 0x38000000;
        constexpr   int SPI_7_CSR_SEL_EVNT_OFFSET = 27;
        constexpr   int SPI_7_CSR_SEL_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_SM = 0x7000000;
        constexpr   int SPI_7_CSR_SM_OFFSET = 24;
        constexpr   int SPI_7_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_7_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_7_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_7_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_7_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_7_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_7_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_7_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_7_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_7_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_7_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_MODE_WE = 0x800;
        constexpr   int SPI_7_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_7_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_MODE = 0x600;
        constexpr   int SPI_7_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_7_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_7_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_7_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_7_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_7_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_PORT_WE = 0x40;
        constexpr   int SPI_7_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_7_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_PORT = 0x30;
        constexpr   int SPI_7_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_7_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_7_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_7_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_CSR_SPEED = 0x3;
        constexpr   int SPI_7_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_7_CSR_SPEED_RESET = 0x0;
        // Definitions for UCST_B_SPI_7_Pg19_rev0::SPI_7_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_7_WR = 0x1904;
        constexpr   XDB::REG_MASK_TYPE SPI_7_WR_RD_RST = 0x8000000;
        constexpr   int SPI_7_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_7_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_WR_CS = 0x4000000;
        constexpr   int SPI_7_WR_CS_OFFSET = 26;
        constexpr   int SPI_7_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_7_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_7_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_7_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_7_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_WR_BYTE1 = 0xff00;
        constexpr   int SPI_7_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_7_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_7_WR_BYTE0 = 0xff;
        constexpr   int SPI_7_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_7_WR_BYTE0_RESET = 0x0;
        // Definitions for UCST_B_SPI_7_Pg19_rev0::SPI_7_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_7_RD_DMA = 0x1908;
        constexpr   XDB::REG_MASK_TYPE SPI_7_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_7_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_7_RD_DMA_DAT_RESET = 0x0;
        // Definitions for UCST_B_SPI_7_Pg19_rev0::SPI_7_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_7_RD = 0x190c;
        constexpr   XDB::REG_MASK_TYPE SPI_7_RD_DAT = 0xffffffff;
        constexpr   int SPI_7_RD_DAT_OFFSET = 0;
        constexpr   int SPI_7_RD_DAT_RESET = 0x0;
      // End Module UCST_B_SPI_7_Pg19
      // Begin Module UCST_B_SPI_8_Pg1A
        // Definitions for UCST_B_SPI_8_Pg1A_rev0::SPI_8_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_8_CSR = 0x1a00;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_BUSY = 0x80000000;
        constexpr   int SPI_8_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_8_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_SEL_EVNT_WE = 0x40000000;
        constexpr   int SPI_8_CSR_SEL_EVNT_WE_OFFSET = 30;
        constexpr   int SPI_8_CSR_SEL_EVNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_SEL_EVNT = 0x38000000;
        constexpr   int SPI_8_CSR_SEL_EVNT_OFFSET = 27;
        constexpr   int SPI_8_CSR_SEL_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_SM = 0x7000000;
        constexpr   int SPI_8_CSR_SM_OFFSET = 24;
        constexpr   int SPI_8_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_8_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_8_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_8_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_8_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_8_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_8_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_8_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_8_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_8_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_8_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_MODE_WE = 0x800;
        constexpr   int SPI_8_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_8_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_MODE = 0x600;
        constexpr   int SPI_8_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_8_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_8_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_8_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_8_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_8_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_PORT_WE = 0x40;
        constexpr   int SPI_8_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_8_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_PORT = 0x30;
        constexpr   int SPI_8_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_8_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_8_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_8_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_CSR_SPEED = 0x3;
        constexpr   int SPI_8_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_8_CSR_SPEED_RESET = 0x0;
        // Definitions for UCST_B_SPI_8_Pg1A_rev0::SPI_8_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_8_WR = 0x1a04;
        constexpr   XDB::REG_MASK_TYPE SPI_8_WR_RD_RST = 0x8000000;
        constexpr   int SPI_8_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_8_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_WR_CS = 0x4000000;
        constexpr   int SPI_8_WR_CS_OFFSET = 26;
        constexpr   int SPI_8_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_8_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_8_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_8_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_8_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_WR_BYTE1 = 0xff00;
        constexpr   int SPI_8_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_8_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_8_WR_BYTE0 = 0xff;
        constexpr   int SPI_8_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_8_WR_BYTE0_RESET = 0x0;
        // Definitions for UCST_B_SPI_8_Pg1A_rev0::SPI_8_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_8_RD_DMA = 0x1a08;
        constexpr   XDB::REG_MASK_TYPE SPI_8_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_8_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_8_RD_DMA_DAT_RESET = 0x0;
        // Definitions for UCST_B_SPI_8_Pg1A_rev0::SPI_8_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_8_RD = 0x1a0c;
        constexpr   XDB::REG_MASK_TYPE SPI_8_RD_DAT = 0xffffffff;
        constexpr   int SPI_8_RD_DAT_OFFSET = 0;
        constexpr   int SPI_8_RD_DAT_RESET = 0x0;
      // End Module UCST_B_SPI_8_Pg1A
      // Begin Module UCST_B_SPI_9_Pg1B
        // Definitions for UCST_B_SPI_9_Pg1B_rev0::SPI_9_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_9_CSR = 0x1b00;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_BUSY = 0x80000000;
        constexpr   int SPI_9_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_9_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_SEL_EVNT_WE = 0x40000000;
        constexpr   int SPI_9_CSR_SEL_EVNT_WE_OFFSET = 30;
        constexpr   int SPI_9_CSR_SEL_EVNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_SEL_EVNT = 0x38000000;
        constexpr   int SPI_9_CSR_SEL_EVNT_OFFSET = 27;
        constexpr   int SPI_9_CSR_SEL_EVNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_SM = 0x7000000;
        constexpr   int SPI_9_CSR_SM_OFFSET = 24;
        constexpr   int SPI_9_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_9_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_9_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_9_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_9_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_9_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_9_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_9_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_9_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_9_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_9_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_MODE_WE = 0x800;
        constexpr   int SPI_9_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_9_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_MODE = 0x600;
        constexpr   int SPI_9_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_9_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_9_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_9_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_9_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_9_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_PORT_WE = 0x40;
        constexpr   int SPI_9_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_9_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_PORT = 0x30;
        constexpr   int SPI_9_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_9_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_9_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_9_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_CSR_SPEED = 0x3;
        constexpr   int SPI_9_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_9_CSR_SPEED_RESET = 0x0;
        // Definitions for UCST_B_SPI_9_Pg1B_rev0::SPI_9_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_9_WR = 0x1b04;
        constexpr   XDB::REG_MASK_TYPE SPI_9_WR_RD_RST = 0x8000000;
        constexpr   int SPI_9_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_9_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_WR_CS = 0x4000000;
        constexpr   int SPI_9_WR_CS_OFFSET = 26;
        constexpr   int SPI_9_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_9_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_9_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_9_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_9_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_WR_BYTE1 = 0xff00;
        constexpr   int SPI_9_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_9_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_9_WR_BYTE0 = 0xff;
        constexpr   int SPI_9_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_9_WR_BYTE0_RESET = 0x0;
        // Definitions for UCST_B_SPI_9_Pg1B_rev0::SPI_9_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_9_RD_DMA = 0x1b08;
        constexpr   XDB::REG_MASK_TYPE SPI_9_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_9_RD_DMA_DAT_OFFSET = 0;
        constexpr   int SPI_9_RD_DMA_DAT_RESET = 0x0;
        // Definitions for UCST_B_SPI_9_Pg1B_rev0::SPI_9_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_9_RD = 0x1b0c;
        constexpr   XDB::REG_MASK_TYPE SPI_9_RD_DAT = 0xffffffff;
        constexpr   int SPI_9_RD_DAT_OFFSET = 0;
        constexpr   int SPI_9_RD_DAT_RESET = 0x0;
        // End Module UCST_B_SPI_9_Pg1B
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("UCST_B");
            // Module UCST_B_SegIF_Pg0_Pg10
            myRegs.add(new XDB::RegisterInfo("TH_EVRDBG", TH_EVRDBG, 0, 0xff800000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(TH_EVRDBG_ALGN_EN), static_cast<unsigned int>(TH_EVRDBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(TH_EVRDBG_FRC_WE), static_cast<unsigned int>(0x3f800000), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_EVRGEN", TH_EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(TH_EVRGEN_FLDBG), static_cast<unsigned int>(TH_EVRGEN_FLDBG),
                           "WE", static_cast<unsigned int>(TH_EVRGEN_DONE_WE), static_cast<unsigned int>(TH_EVRGEN_DONE),
                           "WE", static_cast<unsigned int>(TH_EVRGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_FPGA_DIAG", TH_FPGA_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TH_FPGA_REV", TH_FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TH_RSRC_MSK", TH_RSRC_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(8,TH_RSRC_MSK_P,TH_RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("TH_RSRC_MSK_P", TH_RSRC_MSK_P, 0, 0x3c00ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(TH_RSRC_MSK_P_SBUS_LFSR_SPD_WE), static_cast<unsigned int>(TH_RSRC_MSK_P_SBUS_LFSR_SPD_WE),
                           "RC", static_cast<unsigned int>(TH_RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<unsigned int>(TH_RSRC_MSK_P_SBUS_LFSR_ERR),
                           "W", static_cast<unsigned int>(TH_RSRC_MSK_P_CLR), static_cast<unsigned int>(TH_RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(TH_RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(TH_RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TH_SBUS_LFSR", TH_SBUS_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TH_SBUS_LFSRU", TH_SBUS_LFSRU, 0, 0xffffffff));
            // Module UCST_B_CTL_Pg11
            myRegs.add(new XDB::RegisterInfo("DAC_SPI", DAC_SPI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DISCONNECT", DISCONNECT, 0, 0x3ff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISCONNECT_CH9_WE), static_cast<unsigned int>(DISCONNECT_CH9),
                           "WE", static_cast<unsigned int>(DISCONNECT_CH8_WE), static_cast<unsigned int>(DISCONNECT_CH8),
                           "WE", static_cast<unsigned int>(DISCONNECT_CH7_WE), static_cast<unsigned int>(DISCONNECT_CH7),
                           "WE", static_cast<unsigned int>(DISCONNECT_CH6_WE), static_cast<unsigned int>(DISCONNECT_CH6),
                           "WE", static_cast<unsigned int>(DISCONNECT_CH5_WE), static_cast<unsigned int>(DISCONNECT_CH5),
                           "WE", static_cast<unsigned int>(DISCONNECT_CH4_WE), static_cast<unsigned int>(DISCONNECT_CH4),
                           "WE", static_cast<unsigned int>(DISCONNECT_CH3_WE), static_cast<unsigned int>(DISCONNECT_CH3),
                           "WE", static_cast<unsigned int>(DISCONNECT_CH2_WE), static_cast<unsigned int>(DISCONNECT_CH2),
                           "WE", static_cast<unsigned int>(DISCONNECT_CH1_WE), static_cast<unsigned int>(DISCONNECT_CH1),
                           "WE", static_cast<unsigned int>(DISCONNECT_CH0_WE), static_cast<unsigned int>(DISCONNECT_CH0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVNT_CSR", EVNT_CSR, 0, 0xff0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVNT_CSR_EVNT_SRC_WE), static_cast<unsigned int>(EVNT_CSR_EVNT_SRC),
                           "WE", static_cast<unsigned int>(EVNT_CSR_FRC_EC_WE), static_cast<unsigned int>(EVNT_CSR_FRC_EC),
                           "WE", static_cast<unsigned int>(EVNT_CSR_FRC_LVL_EN_WE), static_cast<unsigned int>(EVNT_CSR_FRC_LVL_EN),
                           "WE", static_cast<unsigned int>(EVNT_CSR_FRC_LVL_WE), static_cast<unsigned int>(EVNT_CSR_FRC_LVL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVNT_CTRL_EN", EVNT_CTRL_EN, 0, 0x3ff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVNT_CTRL_EN_CH9_WE), static_cast<unsigned int>(EVNT_CTRL_EN_CH9),
                           "WE", static_cast<unsigned int>(EVNT_CTRL_EN_CH8_WE), static_cast<unsigned int>(EVNT_CTRL_EN_CH8),
                           "WE", static_cast<unsigned int>(EVNT_CTRL_EN_CH7_WE), static_cast<unsigned int>(EVNT_CTRL_EN_CH7),
                           "WE", static_cast<unsigned int>(EVNT_CTRL_EN_CH6_WE), static_cast<unsigned int>(EVNT_CTRL_EN_CH6),
                           "WE", static_cast<unsigned int>(EVNT_CTRL_EN_CH5_WE), static_cast<unsigned int>(EVNT_CTRL_EN_CH5),
                           "WE", static_cast<unsigned int>(EVNT_CTRL_EN_CH4_WE), static_cast<unsigned int>(EVNT_CTRL_EN_CH4),
                           "WE", static_cast<unsigned int>(EVNT_CTRL_EN_CH3_WE), static_cast<unsigned int>(EVNT_CTRL_EN_CH3),
                           "WE", static_cast<unsigned int>(EVNT_CTRL_EN_CH2_WE), static_cast<unsigned int>(EVNT_CTRL_EN_CH2),
                           "WE", static_cast<unsigned int>(EVNT_CTRL_EN_CH1_WE), static_cast<unsigned int>(EVNT_CTRL_EN_CH1),
                           "WE", static_cast<unsigned int>(EVNT_CTRL_EN_CH0_WE), static_cast<unsigned int>(EVNT_CTRL_EN_CH0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVNT_TO_HV_OFF_DLY", EVNT_TO_HV_OFF_DLY, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("FRC_HV_CTRL", FRC_HV_CTRL, 0, 0x3ff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FRC_HV_CTRL_CH9_WE), static_cast<unsigned int>(FRC_HV_CTRL_CH9),
                           "WE", static_cast<unsigned int>(FRC_HV_CTRL_CH8_WE), static_cast<unsigned int>(FRC_HV_CTRL_CH8),
                           "WE", static_cast<unsigned int>(FRC_HV_CTRL_CH7_WE), static_cast<unsigned int>(FRC_HV_CTRL_CH7),
                           "WE", static_cast<unsigned int>(FRC_HV_CTRL_CH6_WE), static_cast<unsigned int>(FRC_HV_CTRL_CH6),
                           "WE", static_cast<unsigned int>(FRC_HV_CTRL_CH5_WE), static_cast<unsigned int>(FRC_HV_CTRL_CH5),
                           "WE", static_cast<unsigned int>(FRC_HV_CTRL_CH4_WE), static_cast<unsigned int>(FRC_HV_CTRL_CH4),
                           "WE", static_cast<unsigned int>(FRC_HV_CTRL_CH3_WE), static_cast<unsigned int>(FRC_HV_CTRL_CH3),
                           "WE", static_cast<unsigned int>(FRC_HV_CTRL_CH2_WE), static_cast<unsigned int>(FRC_HV_CTRL_CH2),
                           "WE", static_cast<unsigned int>(FRC_HV_CTRL_CH1_WE), static_cast<unsigned int>(FRC_HV_CTRL_CH1),
                           "WE", static_cast<unsigned int>(FRC_HV_CTRL_CH0_WE), static_cast<unsigned int>(FRC_HV_CTRL_CH0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FRC_ST_CTRL", FRC_ST_CTRL, 0, 0x3ff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FRC_ST_CTRL_CH9_WE), static_cast<unsigned int>(FRC_ST_CTRL_CH9),
                           "WE", static_cast<unsigned int>(FRC_ST_CTRL_CH8_WE), static_cast<unsigned int>(FRC_ST_CTRL_CH8),
                           "WE", static_cast<unsigned int>(FRC_ST_CTRL_CH7_WE), static_cast<unsigned int>(FRC_ST_CTRL_CH7),
                           "WE", static_cast<unsigned int>(FRC_ST_CTRL_CH6_WE), static_cast<unsigned int>(FRC_ST_CTRL_CH6),
                           "WE", static_cast<unsigned int>(FRC_ST_CTRL_CH5_WE), static_cast<unsigned int>(FRC_ST_CTRL_CH5),
                           "WE", static_cast<unsigned int>(FRC_ST_CTRL_CH4_WE), static_cast<unsigned int>(FRC_ST_CTRL_CH4),
                           "WE", static_cast<unsigned int>(FRC_ST_CTRL_CH3_WE), static_cast<unsigned int>(FRC_ST_CTRL_CH3),
                           "WE", static_cast<unsigned int>(FRC_ST_CTRL_CH2_WE), static_cast<unsigned int>(FRC_ST_CTRL_CH2),
                           "WE", static_cast<unsigned int>(FRC_ST_CTRL_CH1_WE), static_cast<unsigned int>(FRC_ST_CTRL_CH1),
                           "WE", static_cast<unsigned int>(FRC_ST_CTRL_CH0_WE), static_cast<unsigned int>(FRC_ST_CTRL_CH0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("GPIO_IO_SEL", GPIO_IO_SEL, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GPIO_IO_SEL_RW_SEL_WE), static_cast<unsigned int>(GPIO_IO_SEL_RW_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("GPIO_RD", GPIO_RD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("GPIO_WR", GPIO_WR, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GPIO_WR_GPIO_D_WE), static_cast<unsigned int>(GPIO_WR_GPIO_D), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_SW_OFF_DLY", HV_SW_OFF_DLY, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("HV_SW_ON_DLY", HV_SW_ON_DLY, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_SEL", JTAG_SEL, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(JTAG_SEL_CH_WE), static_cast<unsigned int>(JTAG_SEL_CH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PREC_HV_ATTEN_TO_CAL", PREC_HV_ATTEN_TO_CAL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("RST", RST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RST_FPGA_RST), static_cast<unsigned int>(RST_FPGA_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STATUS", STATUS, 0, 0x1e000000));
            myRegs.add(new XDB::RegisterInfo("ST_SW_OFF_DLY", ST_SW_OFF_DLY, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ST_SW_ON_DLY", ST_SW_ON_DLY, 0, 0xffffff));
            // Module UCST_B_SPI_0_Pg12
            myRegs.add(new XDB::RegisterInfo("SPI_0_CSR", SPI_0_CSR, 0, 0x7803cff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPI_0_CSR_SEL_EVNT_WE), static_cast<unsigned int>(SPI_0_CSR_SEL_EVNT),
                           "RC", static_cast<unsigned int>(SPI_0_CSR_RD_ERR), static_cast<unsigned int>(SPI_0_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_0_CSR_WR_ERR), static_cast<unsigned int>(SPI_0_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_0_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_0_CSR_MODE_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(SPI_0_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_0_CSR_PORT_WE), static_cast<unsigned int>(SPI_0_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_0_CSR_SPEED_WE), static_cast<unsigned int>(SPI_0_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_0_RD", SPI_0_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_0_RD_DMA", SPI_0_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_0_WR", SPI_0_WR, 0, 0xfffffff));
            // Module UCST_B_SPI_1_Pg13
            myRegs.add(new XDB::RegisterInfo("SPI_1_CSR", SPI_1_CSR, 0, 0x7803cff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPI_1_CSR_SEL_EVNT_WE), static_cast<unsigned int>(SPI_1_CSR_SEL_EVNT),
                           "RC", static_cast<unsigned int>(SPI_1_CSR_RD_ERR), static_cast<unsigned int>(SPI_1_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_1_CSR_WR_ERR), static_cast<unsigned int>(SPI_1_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_1_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_1_CSR_MODE_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(SPI_1_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_1_CSR_PORT_WE), static_cast<unsigned int>(SPI_1_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_1_CSR_SPEED_WE), static_cast<unsigned int>(SPI_1_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_1_RD", SPI_1_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_1_RD_DMA", SPI_1_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_1_WR", SPI_1_WR, 0, 0xfffffff));
            // Module UCST_B_SPI_2_Pg14
            myRegs.add(new XDB::RegisterInfo("SPI_2_CSR", SPI_2_CSR, 0, 0x7803cff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPI_2_CSR_SEL_EVNT_WE), static_cast<unsigned int>(SPI_2_CSR_SEL_EVNT),
                           "RC", static_cast<unsigned int>(SPI_2_CSR_RD_ERR), static_cast<unsigned int>(SPI_2_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_2_CSR_WR_ERR), static_cast<unsigned int>(SPI_2_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_2_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_2_CSR_MODE_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(SPI_2_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_2_CSR_PORT_WE), static_cast<unsigned int>(SPI_2_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_2_CSR_SPEED_WE), static_cast<unsigned int>(SPI_2_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_2_RD", SPI_2_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_2_RD_DMA", SPI_2_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_2_WR", SPI_2_WR, 0, 0xfffffff));
            // Module UCST_B_SPI_3_Pg15
            myRegs.add(new XDB::RegisterInfo("SPI_3_CSR", SPI_3_CSR, 0, 0x7803cff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPI_3_CSR_SEL_EVNT_WE), static_cast<unsigned int>(SPI_3_CSR_SEL_EVNT),
                           "RC", static_cast<unsigned int>(SPI_3_CSR_RD_ERR), static_cast<unsigned int>(SPI_3_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_3_CSR_WR_ERR), static_cast<unsigned int>(SPI_3_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_3_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_3_CSR_MODE_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(SPI_3_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_3_CSR_PORT_WE), static_cast<unsigned int>(SPI_3_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_3_CSR_SPEED_WE), static_cast<unsigned int>(SPI_3_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_3_RD", SPI_3_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_3_RD_DMA", SPI_3_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_3_WR", SPI_3_WR, 0, 0xfffffff));
            // Module UCST_B_SPI_4_Pg16
            myRegs.add(new XDB::RegisterInfo("SPI_4_CSR", SPI_4_CSR, 0, 0x7803cff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPI_4_CSR_SEL_EVNT_WE), static_cast<unsigned int>(SPI_4_CSR_SEL_EVNT),
                           "RC", static_cast<unsigned int>(SPI_4_CSR_RD_ERR), static_cast<unsigned int>(SPI_4_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_4_CSR_WR_ERR), static_cast<unsigned int>(SPI_4_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_4_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_4_CSR_MODE_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(SPI_4_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_4_CSR_PORT_WE), static_cast<unsigned int>(SPI_4_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_4_CSR_SPEED_WE), static_cast<unsigned int>(SPI_4_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_4_RD", SPI_4_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_4_RD_DMA", SPI_4_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_4_WR", SPI_4_WR, 0, 0xfffffff));
            // Module UCST_B_SPI_5_Pg17
            myRegs.add(new XDB::RegisterInfo("SPI_5_CSR", SPI_5_CSR, 0, 0x7803cff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPI_5_CSR_SEL_EVNT_WE), static_cast<unsigned int>(SPI_5_CSR_SEL_EVNT),
                           "RC", static_cast<unsigned int>(SPI_5_CSR_RD_ERR), static_cast<unsigned int>(SPI_5_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_5_CSR_WR_ERR), static_cast<unsigned int>(SPI_5_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_5_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_5_CSR_MODE_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(SPI_5_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_5_CSR_PORT_WE), static_cast<unsigned int>(SPI_5_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_5_CSR_SPEED_WE), static_cast<unsigned int>(SPI_5_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_5_RD", SPI_5_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_5_RD_DMA", SPI_5_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_5_WR", SPI_5_WR, 0, 0xfffffff));
            // Module UCST_B_SPI_6_Pg18
            myRegs.add(new XDB::RegisterInfo("SPI_6_CSR", SPI_6_CSR, 0, 0x7803cff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPI_6_CSR_SEL_EVNT_WE), static_cast<unsigned int>(SPI_6_CSR_SEL_EVNT),
                           "RC", static_cast<unsigned int>(SPI_6_CSR_RD_ERR), static_cast<unsigned int>(SPI_6_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_6_CSR_WR_ERR), static_cast<unsigned int>(SPI_6_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_6_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_6_CSR_MODE_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(SPI_6_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_6_CSR_PORT_WE), static_cast<unsigned int>(SPI_6_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_6_CSR_SPEED_WE), static_cast<unsigned int>(SPI_6_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_6_RD", SPI_6_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_6_RD_DMA", SPI_6_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_6_WR", SPI_6_WR, 0, 0xfffffff));
            // Module UCST_B_SPI_7_Pg19
            myRegs.add(new XDB::RegisterInfo("SPI_7_CSR", SPI_7_CSR, 0, 0x7803cff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPI_7_CSR_SEL_EVNT_WE), static_cast<unsigned int>(SPI_7_CSR_SEL_EVNT),
                           "RC", static_cast<unsigned int>(SPI_7_CSR_RD_ERR), static_cast<unsigned int>(SPI_7_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_7_CSR_WR_ERR), static_cast<unsigned int>(SPI_7_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_7_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_7_CSR_MODE_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(SPI_7_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_7_CSR_PORT_WE), static_cast<unsigned int>(SPI_7_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_7_CSR_SPEED_WE), static_cast<unsigned int>(SPI_7_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_7_RD", SPI_7_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_7_RD_DMA", SPI_7_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_7_WR", SPI_7_WR, 0, 0xfffffff));
            // Module UCST_B_SPI_8_Pg1A
            myRegs.add(new XDB::RegisterInfo("SPI_8_CSR", SPI_8_CSR, 0, 0x7803cff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPI_8_CSR_SEL_EVNT_WE), static_cast<unsigned int>(SPI_8_CSR_SEL_EVNT),
                           "RC", static_cast<unsigned int>(SPI_8_CSR_RD_ERR), static_cast<unsigned int>(SPI_8_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_8_CSR_WR_ERR), static_cast<unsigned int>(SPI_8_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_8_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_8_CSR_MODE_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(SPI_8_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_8_CSR_PORT_WE), static_cast<unsigned int>(SPI_8_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_8_CSR_SPEED_WE), static_cast<unsigned int>(SPI_8_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_8_RD", SPI_8_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_8_RD_DMA", SPI_8_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_8_WR", SPI_8_WR, 0, 0xfffffff));
            // Module UCST_B_SPI_9_Pg1B
            myRegs.add(new XDB::RegisterInfo("SPI_9_CSR", SPI_9_CSR, 0, 0x7803cff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SPI_9_CSR_SEL_EVNT_WE), static_cast<unsigned int>(SPI_9_CSR_SEL_EVNT),
                           "RC", static_cast<unsigned int>(SPI_9_CSR_RD_ERR), static_cast<unsigned int>(SPI_9_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_9_CSR_WR_ERR), static_cast<unsigned int>(SPI_9_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_9_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_9_CSR_MODE_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(SPI_9_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_9_CSR_PORT_WE), static_cast<unsigned int>(SPI_9_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_9_CSR_SPEED_WE), static_cast<unsigned int>(SPI_9_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_9_RD", SPI_9_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_9_RD_DMA", SPI_9_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_9_WR", SPI_9_WR, 0, 0xfffffff));
        }
#endif // INSTALL_REGTABLE
      } // End UCST_B

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        COBT::installRegTable(tbl);

        UCST_B::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG1
    namespace SPIBUS {
      namespace UCST_C { 
     // Begin Module SpiIP
        // Definitions for SpiIP::STATUS
        constexpr  XDB::REG_ADDR_TYPE STATUS = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_ST_CTRL = 0x2000;
        constexpr   int STATUS_ST_CTRL_OFFSET = 13;
        constexpr   int STATUS_ST_CTRL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_HV_CTRL = 0x1000;
        constexpr   int STATUS_HV_CTRL_OFFSET = 12;
        constexpr   int STATUS_HV_CTRL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_FRC_DIAG_MODE = 0x200;
        constexpr   int STATUS_FRC_DIAG_MODE_OFFSET = 9;
        constexpr   int STATUS_FRC_DIAG_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_HV_CFG = 0x100;
        constexpr   int STATUS_HV_CFG_OFFSET = 8;
        constexpr   int STATUS_HV_CFG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DCM_LOCKED = 0x1;
        constexpr   int STATUS_DCM_LOCKED_OFFSET = 0;
        constexpr   int STATUS_DCM_LOCKED_RESET = 0x0;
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
      // Begin Module UCST_C
        // Definitions for UCST_C::RST
        constexpr  XDB::REG_ADDR_TYPE RST = 0x20;
        constexpr   XDB::REG_MASK_TYPE RST_RST = 0x1;
        constexpr   int RST_RST_OFFSET = 0;
        constexpr   int RST_RST_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_0
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_0 = 0x24;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_0_DATA_WE = 0xff00;
        constexpr   int HV_MODE_0_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_0_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_0_DATA = 0xff;
        constexpr   int HV_MODE_0_DATA_OFFSET = 0;
        constexpr   int HV_MODE_0_DATA_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_1
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_1 = 0x28;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_1_DATA_WE = 0xff00;
        constexpr   int HV_MODE_1_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_1_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_1_DATA = 0xff;
        constexpr   int HV_MODE_1_DATA_OFFSET = 0;
        constexpr   int HV_MODE_1_DATA_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_2
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_2 = 0x2c;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_2_DATA_WE = 0xff00;
        constexpr   int HV_MODE_2_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_2_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_2_DATA = 0xff;
        constexpr   int HV_MODE_2_DATA_OFFSET = 0;
        constexpr   int HV_MODE_2_DATA_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_3
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_3 = 0x30;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_3_DATA_WE = 0xff00;
        constexpr   int HV_MODE_3_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_3_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_3_DATA = 0xff;
        constexpr   int HV_MODE_3_DATA_OFFSET = 0;
        constexpr   int HV_MODE_3_DATA_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_4
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_4 = 0x34;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_4_DATA_WE = 0xff00;
        constexpr   int HV_MODE_4_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_4_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_4_DATA = 0xff;
        constexpr   int HV_MODE_4_DATA_OFFSET = 0;
        constexpr   int HV_MODE_4_DATA_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_5
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_5 = 0x38;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_5_DATA_WE = 0xff00;
        constexpr   int HV_MODE_5_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_5_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_5_DATA = 0xff;
        constexpr   int HV_MODE_5_DATA_OFFSET = 0;
        constexpr   int HV_MODE_5_DATA_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_6
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_6 = 0x3c;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_6_DATA_WE = 0xff00;
        constexpr   int HV_MODE_6_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_6_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_6_DATA = 0xff;
        constexpr   int HV_MODE_6_DATA_OFFSET = 0;
        constexpr   int HV_MODE_6_DATA_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_7
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_7 = 0x40;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_7_DATA_WE = 0xff00;
        constexpr   int HV_MODE_7_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_7_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_7_DATA = 0xff;
        constexpr   int HV_MODE_7_DATA_OFFSET = 0;
        constexpr   int HV_MODE_7_DATA_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_8
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_8 = 0x44;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_8_DATA_WE = 0xff00;
        constexpr   int HV_MODE_8_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_8_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_8_DATA = 0xff;
        constexpr   int HV_MODE_8_DATA_OFFSET = 0;
        constexpr   int HV_MODE_8_DATA_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_9
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_9 = 0x48;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_9_DATA_WE = 0xff00;
        constexpr   int HV_MODE_9_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_9_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_9_DATA = 0xff;
        constexpr   int HV_MODE_9_DATA_OFFSET = 0;
        constexpr   int HV_MODE_9_DATA_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_10
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_10 = 0x4c;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_10_DATA_WE = 0xff00;
        constexpr   int HV_MODE_10_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_10_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_10_DATA = 0xff;
        constexpr   int HV_MODE_10_DATA_OFFSET = 0;
        constexpr   int HV_MODE_10_DATA_RESET = 0x0;
        // Definitions for UCST_C::HV_MODE_11
        constexpr  XDB::REG_ADDR_TYPE HV_MODE_11 = 0x50;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_11_DATA_WE = 0xff00;
        constexpr   int HV_MODE_11_DATA_WE_OFFSET = 8;
        constexpr   int HV_MODE_11_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HV_MODE_11_DATA = 0xff;
        constexpr   int HV_MODE_11_DATA_OFFSET = 0;
        constexpr   int HV_MODE_11_DATA_RESET = 0x0;
        // Definitions for UCST_C::NODE_0_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_0_SW = 0x54;
        constexpr   XDB::REG_MASK_TYPE NODE_0_SW_HV = 0xff00;
        constexpr   int NODE_0_SW_HV_OFFSET = 8;
        constexpr   int NODE_0_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_0_SW_ST = 0xff;
        constexpr   int NODE_0_SW_ST_OFFSET = 0;
        constexpr   int NODE_0_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::NODE_1_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_1_SW = 0x58;
        constexpr   XDB::REG_MASK_TYPE NODE_1_SW_HV = 0xff00;
        constexpr   int NODE_1_SW_HV_OFFSET = 8;
        constexpr   int NODE_1_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_1_SW_ST = 0xff;
        constexpr   int NODE_1_SW_ST_OFFSET = 0;
        constexpr   int NODE_1_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::NODE_2_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_2_SW = 0x5c;
        constexpr   XDB::REG_MASK_TYPE NODE_2_SW_HV = 0xff00;
        constexpr   int NODE_2_SW_HV_OFFSET = 8;
        constexpr   int NODE_2_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_2_SW_ST = 0xff;
        constexpr   int NODE_2_SW_ST_OFFSET = 0;
        constexpr   int NODE_2_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::NODE_3_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_3_SW = 0x60;
        constexpr   XDB::REG_MASK_TYPE NODE_3_SW_HV = 0xff00;
        constexpr   int NODE_3_SW_HV_OFFSET = 8;
        constexpr   int NODE_3_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_3_SW_ST = 0xff;
        constexpr   int NODE_3_SW_ST_OFFSET = 0;
        constexpr   int NODE_3_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::NODE_4_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_4_SW = 0x64;
        constexpr   XDB::REG_MASK_TYPE NODE_4_SW_HV = 0xff00;
        constexpr   int NODE_4_SW_HV_OFFSET = 8;
        constexpr   int NODE_4_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_4_SW_ST = 0xff;
        constexpr   int NODE_4_SW_ST_OFFSET = 0;
        constexpr   int NODE_4_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::NODE_5_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_5_SW = 0x68;
        constexpr   XDB::REG_MASK_TYPE NODE_5_SW_HV = 0xff00;
        constexpr   int NODE_5_SW_HV_OFFSET = 8;
        constexpr   int NODE_5_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_5_SW_ST = 0xff;
        constexpr   int NODE_5_SW_ST_OFFSET = 0;
        constexpr   int NODE_5_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::NODE_6_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_6_SW = 0x6c;
        constexpr   XDB::REG_MASK_TYPE NODE_6_SW_HV = 0xff00;
        constexpr   int NODE_6_SW_HV_OFFSET = 8;
        constexpr   int NODE_6_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_6_SW_ST = 0xff;
        constexpr   int NODE_6_SW_ST_OFFSET = 0;
        constexpr   int NODE_6_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::NODE_7_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_7_SW = 0x70;
        constexpr   XDB::REG_MASK_TYPE NODE_7_SW_HV = 0xff00;
        constexpr   int NODE_7_SW_HV_OFFSET = 8;
        constexpr   int NODE_7_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_7_SW_ST = 0xff;
        constexpr   int NODE_7_SW_ST_OFFSET = 0;
        constexpr   int NODE_7_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::NODE_8_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_8_SW = 0x74;
        constexpr   XDB::REG_MASK_TYPE NODE_8_SW_HV = 0xff00;
        constexpr   int NODE_8_SW_HV_OFFSET = 8;
        constexpr   int NODE_8_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_8_SW_ST = 0xff;
        constexpr   int NODE_8_SW_ST_OFFSET = 0;
        constexpr   int NODE_8_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::NODE_9_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_9_SW = 0x78;
        constexpr   XDB::REG_MASK_TYPE NODE_9_SW_HV = 0xff00;
        constexpr   int NODE_9_SW_HV_OFFSET = 8;
        constexpr   int NODE_9_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_9_SW_ST = 0xff;
        constexpr   int NODE_9_SW_ST_OFFSET = 0;
        constexpr   int NODE_9_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::NODE_10_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_10_SW = 0x7c;
        constexpr   XDB::REG_MASK_TYPE NODE_10_SW_HV = 0xff00;
        constexpr   int NODE_10_SW_HV_OFFSET = 8;
        constexpr   int NODE_10_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_10_SW_ST = 0xff;
        constexpr   int NODE_10_SW_ST_OFFSET = 0;
        constexpr   int NODE_10_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::NODE_11_SW
        constexpr  XDB::REG_ADDR_TYPE NODE_11_SW = 0x80;
        constexpr   XDB::REG_MASK_TYPE NODE_11_SW_HV = 0xff00;
        constexpr   int NODE_11_SW_HV_OFFSET = 8;
        constexpr   int NODE_11_SW_HV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE NODE_11_SW_ST = 0xff;
        constexpr   int NODE_11_SW_ST_OFFSET = 0;
        constexpr   int NODE_11_SW_ST_RESET = 0x0;
        // Definitions for UCST_C::DISC_0
        constexpr  XDB::REG_ADDR_TYPE DISC_0 = 0x84;
        constexpr   XDB::REG_MASK_TYPE DISC_0_DATA_WE = 0xff00;
        constexpr   int DISC_0_DATA_WE_OFFSET = 8;
        constexpr   int DISC_0_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_0_DATA = 0xff;
        constexpr   int DISC_0_DATA_OFFSET = 0;
        constexpr   int DISC_0_DATA_RESET = 0x0;
        // Definitions for UCST_C::DISC_1
        constexpr  XDB::REG_ADDR_TYPE DISC_1 = 0x88;
        constexpr   XDB::REG_MASK_TYPE DISC_1_DATA_WE = 0xff00;
        constexpr   int DISC_1_DATA_WE_OFFSET = 8;
        constexpr   int DISC_1_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_1_DATA = 0xff;
        constexpr   int DISC_1_DATA_OFFSET = 0;
        constexpr   int DISC_1_DATA_RESET = 0x0;
        // Definitions for UCST_C::DISC_2
        constexpr  XDB::REG_ADDR_TYPE DISC_2 = 0x8c;
        constexpr   XDB::REG_MASK_TYPE DISC_2_DATA_WE = 0xff00;
        constexpr   int DISC_2_DATA_WE_OFFSET = 8;
        constexpr   int DISC_2_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_2_DATA = 0xff;
        constexpr   int DISC_2_DATA_OFFSET = 0;
        constexpr   int DISC_2_DATA_RESET = 0x0;
        // Definitions for UCST_C::DISC_3
        constexpr  XDB::REG_ADDR_TYPE DISC_3 = 0x90;
        constexpr   XDB::REG_MASK_TYPE DISC_3_DATA_WE = 0xff00;
        constexpr   int DISC_3_DATA_WE_OFFSET = 8;
        constexpr   int DISC_3_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_3_DATA = 0xff;
        constexpr   int DISC_3_DATA_OFFSET = 0;
        constexpr   int DISC_3_DATA_RESET = 0x0;
        // Definitions for UCST_C::DISC_4
        constexpr  XDB::REG_ADDR_TYPE DISC_4 = 0x94;
        constexpr   XDB::REG_MASK_TYPE DISC_4_DATA_WE = 0xff00;
        constexpr   int DISC_4_DATA_WE_OFFSET = 8;
        constexpr   int DISC_4_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_4_DATA = 0xff;
        constexpr   int DISC_4_DATA_OFFSET = 0;
        constexpr   int DISC_4_DATA_RESET = 0x0;
        // Definitions for UCST_C::DISC_5
        constexpr  XDB::REG_ADDR_TYPE DISC_5 = 0x98;
        constexpr   XDB::REG_MASK_TYPE DISC_5_DATA_WE = 0xff00;
        constexpr   int DISC_5_DATA_WE_OFFSET = 8;
        constexpr   int DISC_5_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_5_DATA = 0xff;
        constexpr   int DISC_5_DATA_OFFSET = 0;
        constexpr   int DISC_5_DATA_RESET = 0x0;
        // Definitions for UCST_C::DISC_6
        constexpr  XDB::REG_ADDR_TYPE DISC_6 = 0x9c;
        constexpr   XDB::REG_MASK_TYPE DISC_6_DATA_WE = 0xff00;
        constexpr   int DISC_6_DATA_WE_OFFSET = 8;
        constexpr   int DISC_6_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_6_DATA = 0xff;
        constexpr   int DISC_6_DATA_OFFSET = 0;
        constexpr   int DISC_6_DATA_RESET = 0x0;
        // Definitions for UCST_C::DISC_7
        constexpr  XDB::REG_ADDR_TYPE DISC_7 = 0xa0;
        constexpr   XDB::REG_MASK_TYPE DISC_7_DATA_WE = 0xff00;
        constexpr   int DISC_7_DATA_WE_OFFSET = 8;
        constexpr   int DISC_7_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_7_DATA = 0xff;
        constexpr   int DISC_7_DATA_OFFSET = 0;
        constexpr   int DISC_7_DATA_RESET = 0x0;
        // Definitions for UCST_C::DISC_8
        constexpr  XDB::REG_ADDR_TYPE DISC_8 = 0xa4;
        constexpr   XDB::REG_MASK_TYPE DISC_8_DATA_WE = 0xff00;
        constexpr   int DISC_8_DATA_WE_OFFSET = 8;
        constexpr   int DISC_8_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_8_DATA = 0xff;
        constexpr   int DISC_8_DATA_OFFSET = 0;
        constexpr   int DISC_8_DATA_RESET = 0x0;
        // Definitions for UCST_C::DISC_9
        constexpr  XDB::REG_ADDR_TYPE DISC_9 = 0xa8;
        constexpr   XDB::REG_MASK_TYPE DISC_9_DATA_WE = 0xff00;
        constexpr   int DISC_9_DATA_WE_OFFSET = 8;
        constexpr   int DISC_9_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_9_DATA = 0xff;
        constexpr   int DISC_9_DATA_OFFSET = 0;
        constexpr   int DISC_9_DATA_RESET = 0x0;
        // Definitions for UCST_C::DISC_10
        constexpr  XDB::REG_ADDR_TYPE DISC_10 = 0xac;
        constexpr   XDB::REG_MASK_TYPE DISC_10_DATA_WE = 0xff00;
        constexpr   int DISC_10_DATA_WE_OFFSET = 8;
        constexpr   int DISC_10_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_10_DATA = 0xff;
        constexpr   int DISC_10_DATA_OFFSET = 0;
        constexpr   int DISC_10_DATA_RESET = 0x0;
        // Definitions for UCST_C::DISC_11
        constexpr  XDB::REG_ADDR_TYPE DISC_11 = 0xb0;
        constexpr   XDB::REG_MASK_TYPE DISC_11_DATA_WE = 0xff00;
        constexpr   int DISC_11_DATA_WE_OFFSET = 8;
        constexpr   int DISC_11_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DISC_11_DATA = 0xff;
        constexpr   int DISC_11_DATA_OFFSET = 0;
        constexpr   int DISC_11_DATA_RESET = 0x0;
        // End Module UCST_C
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("UCST_C");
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
            myRegs.add(new XDB::RegisterInfo("STATUS", STATUS, 0, 0x0));
            // Module UCST_C
            myRegs.add(new XDB::RegisterInfo("DISC_0", DISC_0, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_0_DATA_WE), static_cast<unsigned int>(DISC_0_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DISC_1", DISC_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_1_DATA_WE), static_cast<unsigned int>(DISC_1_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DISC_10", DISC_10, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_10_DATA_WE), static_cast<unsigned int>(DISC_10_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DISC_11", DISC_11, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_11_DATA_WE), static_cast<unsigned int>(DISC_11_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DISC_2", DISC_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_2_DATA_WE), static_cast<unsigned int>(DISC_2_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DISC_3", DISC_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_3_DATA_WE), static_cast<unsigned int>(DISC_3_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DISC_4", DISC_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_4_DATA_WE), static_cast<unsigned int>(DISC_4_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DISC_5", DISC_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_5_DATA_WE), static_cast<unsigned int>(DISC_5_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DISC_6", DISC_6, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_6_DATA_WE), static_cast<unsigned int>(DISC_6_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DISC_7", DISC_7, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_7_DATA_WE), static_cast<unsigned int>(DISC_7_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DISC_8", DISC_8, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_8_DATA_WE), static_cast<unsigned int>(DISC_8_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DISC_9", DISC_9, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DISC_9_DATA_WE), static_cast<unsigned int>(DISC_9_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_0", HV_MODE_0, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_0_DATA_WE), static_cast<unsigned int>(HV_MODE_0_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_1", HV_MODE_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_1_DATA_WE), static_cast<unsigned int>(HV_MODE_1_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_10", HV_MODE_10, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_10_DATA_WE), static_cast<unsigned int>(HV_MODE_10_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_11", HV_MODE_11, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_11_DATA_WE), static_cast<unsigned int>(HV_MODE_11_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_2", HV_MODE_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_2_DATA_WE), static_cast<unsigned int>(HV_MODE_2_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_3", HV_MODE_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_3_DATA_WE), static_cast<unsigned int>(HV_MODE_3_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_4", HV_MODE_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_4_DATA_WE), static_cast<unsigned int>(HV_MODE_4_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_5", HV_MODE_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_5_DATA_WE), static_cast<unsigned int>(HV_MODE_5_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_6", HV_MODE_6, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_6_DATA_WE), static_cast<unsigned int>(HV_MODE_6_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_7", HV_MODE_7, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_7_DATA_WE), static_cast<unsigned int>(HV_MODE_7_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_8", HV_MODE_8, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_8_DATA_WE), static_cast<unsigned int>(HV_MODE_8_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HV_MODE_9", HV_MODE_9, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(HV_MODE_9_DATA_WE), static_cast<unsigned int>(HV_MODE_9_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("NODE_0_SW", NODE_0_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("NODE_10_SW", NODE_10_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("NODE_11_SW", NODE_11_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("NODE_1_SW", NODE_1_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("NODE_2_SW", NODE_2_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("NODE_3_SW", NODE_3_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("NODE_4_SW", NODE_4_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("NODE_5_SW", NODE_5_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("NODE_6_SW", NODE_6_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("NODE_7_SW", NODE_7_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("NODE_8_SW", NODE_8_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("NODE_9_SW", NODE_9_SW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RST", RST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RST_RST), static_cast<unsigned int>(RST_RST), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End UCST_C

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        UCST_C::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SPIBUS
  } // namespace PHX_UCST
} // namespace LTXC

#endif   // end of file
