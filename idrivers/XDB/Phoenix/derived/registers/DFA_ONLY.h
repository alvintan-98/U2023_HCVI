#if !defined(_DFA_ONLY_H_)
#define _DFA_ONLY_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace DFA_ONLY {
    namespace DFABUS {
      namespace DFA { 
     // Begin Module DFA
        // Definitions for DFA_rev0::DFA_CSR
        constexpr  XDB::REG_ADDR_TYPE DFA_CSR = 0x1e00;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_LFSR_ERR = 0x80000000;
        constexpr   int DFA_CSR_LFSR_ERR_OFFSET = 31;
        constexpr   int DFA_CSR_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_CBEMT = 0x40000000;
        constexpr   int DFA_CSR_CBEMT_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_LNK_UP = 0x20000000;
        constexpr   int DFA_CSR_LNK_UP_OFFSET = 29;
        constexpr   int DFA_CSR_LNK_UP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_DRST = 0x400;
        constexpr   int DFA_CSR_DRST_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_REX_WE = 0x200;
        constexpr   int DFA_CSR_REX_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_REX = 0x1f0;
        constexpr   int DFA_CSR_REX_OFFSET = 4;
        constexpr   int DFA_CSR_REX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_DBG_DT_WE = 0x8;
        constexpr   int DFA_CSR_DBG_DT_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_DBG_DT = 0x4;
        constexpr   int DFA_CSR_DBG_DT_OFFSET = 2;
        constexpr   int DFA_CSR_DBG_DT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_DBG_WE = 0x2;
        constexpr   int DFA_CSR_DBG_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DFA_CSR_DBG = 0x1;
        constexpr   int DFA_CSR_DBG_OFFSET = 0;
        constexpr   int DFA_CSR_DBG_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DMA_CSR
        constexpr  XDB::REG_ADDR_TYPE DFA_DMA_CSR = 0x1e04;
        XDB__REG_STRING_TYPE  DFA_DMA_CSR_EXCLUDE = "EN";
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_MRX_ERR = 0x200000;
        constexpr   int DFA_DMA_CSR_MRX_ERR_OFFSET = 21;
        constexpr   int DFA_DMA_CSR_MRX_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_RDR_ERR = 0x100000;
        constexpr   int DFA_DMA_CSR_RDR_ERR_OFFSET = 20;
        constexpr   int DFA_DMA_CSR_RDR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_CPL_ERR = 0x40000;
        constexpr   int DFA_DMA_CSR_CPL_ERR_OFFSET = 18;
        constexpr   int DFA_DMA_CSR_CPL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_SEQ_ERR = 0x20000;
        constexpr   int DFA_DMA_CSR_SEQ_ERR_OFFSET = 17;
        constexpr   int DFA_DMA_CSR_SEQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_BSY = 0x10000;
        constexpr   int DFA_DMA_CSR_BSY_OFFSET = 16;
        constexpr   int DFA_DMA_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_EN_WE = 0x2000;
        constexpr   int DFA_DMA_CSR_EN_WE_OFFSET = 13;
        constexpr   int DFA_DMA_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_EN = 0x1000;
        constexpr   int DFA_DMA_CSR_EN_OFFSET = 12;
        constexpr   int DFA_DMA_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_SZ_WE = 0x800;
        constexpr   int DFA_DMA_CSR_SZ_WE_OFFSET = 11;
        constexpr   int DFA_DMA_CSR_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CSR_SZ = 0x7ff;
        constexpr   int DFA_DMA_CSR_SZ_OFFSET = 0;
        constexpr   int DFA_DMA_CSR_SZ_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DMA_CPU_L
        constexpr  XDB::REG_ADDR_TYPE DFA_DMA_CPU_L = 0x1e08;
        constexpr   int  DFA_DMA_CPU_L_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CPU_L_ADR = 0xfffffffc;
        constexpr   int DFA_DMA_CPU_L_ADR_OFFSET = 2;
        constexpr   int DFA_DMA_CPU_L_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DMA_CPU_U
        constexpr  XDB::REG_ADDR_TYPE DFA_DMA_CPU_U = 0x1e0c;
        constexpr   int  DFA_DMA_CPU_U_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DFA_DMA_CPU_U_ADR = 0xffffffff;
        constexpr   int DFA_DMA_CPU_U_ADR_OFFSET = 0;
        constexpr   int DFA_DMA_CPU_U_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_LFSR
        constexpr  XDB::REG_ADDR_TYPE DFA_LFSR = 0x1e10;
        constexpr   int  DFA_LFSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DFA_LFSR_SEED = 0xffffffff;
        constexpr   int DFA_LFSR_SEED_OFFSET = 0;
        constexpr   int DFA_LFSR_SEED_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_CSR = 0x1e40;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int DFA_IPP_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int DFA_IPP_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int DFA_IPP_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int DFA_IPP_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int DFA_IPP_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int DFA_IPP_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_GBL = 0x8;
        constexpr   int DFA_IPP_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int DFA_IPP_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_SEL = 0x4;
        constexpr   int DFA_IPP_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int DFA_IPP_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_EN_WE = 0x2;
        constexpr   int DFA_IPP_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int DFA_IPP_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CSR_EN = 0x1;
        constexpr   int DFA_IPP_LOG_CSR_EN_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_CSR_EN_RESET = 0x1;
        // Definitions for DFA_rev0::DFA_IPP_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_FILT = 0x1e44;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int DFA_IPP_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int DFA_IPP_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_CPLD_EN = 0x80;
        constexpr   int DFA_IPP_LOG_FILT_CPLD_EN_OFFSET = 7;
        constexpr   int DFA_IPP_LOG_FILT_CPLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_CPL_EN = 0x40;
        constexpr   int DFA_IPP_LOG_FILT_CPL_EN_OFFSET = 6;
        constexpr   int DFA_IPP_LOG_FILT_CPL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_MW64_EN = 0x20;
        constexpr   int DFA_IPP_LOG_FILT_MW64_EN_OFFSET = 5;
        constexpr   int DFA_IPP_LOG_FILT_MW64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_MW32_EN = 0x10;
        constexpr   int DFA_IPP_LOG_FILT_MW32_EN_OFFSET = 4;
        constexpr   int DFA_IPP_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_MR64_EN = 0x8;
        constexpr   int DFA_IPP_LOG_FILT_MR64_EN_OFFSET = 3;
        constexpr   int DFA_IPP_LOG_FILT_MR64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_MR32_EN = 0x4;
        constexpr   int DFA_IPP_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int DFA_IPP_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_EN_WE = 0x2;
        constexpr   int DFA_IPP_LOG_FILT_EN_WE_OFFSET = 1;
        constexpr   int DFA_IPP_LOG_FILT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_FILT_EN = 0x1;
        constexpr   int DFA_IPP_LOG_FILT_EN_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_FILT_EN_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_CMP0 = 0x1e48;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CMP0_CMP = 0xffffffff;
        constexpr   int DFA_IPP_LOG_CMP0_CMP_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_CMP1 = 0x1e4c;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CMP1_CMP = 0xffffffff;
        constexpr   int DFA_IPP_LOG_CMP1_CMP_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_CMP2 = 0x1e50;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_CMP2_CMP = 0xffffffff;
        constexpr   int DFA_IPP_LOG_CMP2_CMP_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_MSK0 = 0x1e58;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_MSK0_MSK = 0xffffffff;
        constexpr   int DFA_IPP_LOG_MSK0_MSK_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_MSK1 = 0x1e5c;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_MSK1_MSK = 0xffffffff;
        constexpr   int DFA_IPP_LOG_MSK1_MSK_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_MSK2 = 0x1e60;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_MSK2_MSK = 0xffffffff;
        constexpr   int DFA_IPP_LOG_MSK2_MSK_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_PTR = 0x1e68;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int DFA_IPP_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_PTR_WADR = 0x3ff0000;
        constexpr   int DFA_IPP_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int DFA_IPP_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int DFA_IPP_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_PTR_RADR = 0x1fff;
        constexpr   int DFA_IPP_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_LOG_RDAT = 0x1e70;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_LOG_RDAT_DATA = 0xffffffff;
        constexpr   int DFA_IPP_LOG_RDAT_DATA_OFFSET = 0;
        constexpr   int DFA_IPP_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_IPP_PKT_ERR
        constexpr  XDB::REG_ADDR_TYPE DFA_IPP_PKT_ERR = 0x1e74;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_BYTE = 0x20;
        constexpr   int DFA_IPP_PKT_ERR_BYTE_OFFSET = 5;
        constexpr   int DFA_IPP_PKT_ERR_BYTE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_TYPE = 0x10;
        constexpr   int DFA_IPP_PKT_ERR_TYPE_OFFSET = 4;
        constexpr   int DFA_IPP_PKT_ERR_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_POIS = 0x8;
        constexpr   int DFA_IPP_PKT_ERR_POIS_OFFSET = 3;
        constexpr   int DFA_IPP_PKT_ERR_POIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_LEN = 0x4;
        constexpr   int DFA_IPP_PKT_ERR_LEN_OFFSET = 2;
        constexpr   int DFA_IPP_PKT_ERR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_FRM = 0x2;
        constexpr   int DFA_IPP_PKT_ERR_FRM_OFFSET = 1;
        constexpr   int DFA_IPP_PKT_ERR_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_IPP_PKT_ERR_PCIE = 0x1;
        constexpr   int DFA_IPP_PKT_ERR_PCIE_OFFSET = 0;
        constexpr   int DFA_IPP_PKT_ERR_PCIE_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_CSR = 0x1e78;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int DFA_OPA_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int DFA_OPA_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int DFA_OPA_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int DFA_OPA_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int DFA_OPA_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int DFA_OPA_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_GBL = 0x8;
        constexpr   int DFA_OPA_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int DFA_OPA_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_SEL = 0x4;
        constexpr   int DFA_OPA_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int DFA_OPA_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_EN_WE = 0x2;
        constexpr   int DFA_OPA_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int DFA_OPA_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CSR_EN = 0x1;
        constexpr   int DFA_OPA_LOG_CSR_EN_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_CSR_EN_RESET = 0x1;
        // Definitions for DFA_rev0::DFA_OPA_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_FILT = 0x1e7c;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int DFA_OPA_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int DFA_OPA_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_CPLD_EN = 0x80;
        constexpr   int DFA_OPA_LOG_FILT_CPLD_EN_OFFSET = 7;
        constexpr   int DFA_OPA_LOG_FILT_CPLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_CPL_EN = 0x40;
        constexpr   int DFA_OPA_LOG_FILT_CPL_EN_OFFSET = 6;
        constexpr   int DFA_OPA_LOG_FILT_CPL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_MW64_EN = 0x20;
        constexpr   int DFA_OPA_LOG_FILT_MW64_EN_OFFSET = 5;
        constexpr   int DFA_OPA_LOG_FILT_MW64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_MW32_EN = 0x10;
        constexpr   int DFA_OPA_LOG_FILT_MW32_EN_OFFSET = 4;
        constexpr   int DFA_OPA_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_MR64_EN = 0x8;
        constexpr   int DFA_OPA_LOG_FILT_MR64_EN_OFFSET = 3;
        constexpr   int DFA_OPA_LOG_FILT_MR64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_MR32_EN = 0x4;
        constexpr   int DFA_OPA_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int DFA_OPA_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_CAP_EN_WE = 0x2;
        constexpr   int DFA_OPA_LOG_FILT_CAP_EN_WE_OFFSET = 1;
        constexpr   int DFA_OPA_LOG_FILT_CAP_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_FILT_CAP_EN = 0x1;
        constexpr   int DFA_OPA_LOG_FILT_CAP_EN_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_FILT_CAP_EN_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_CMP0 = 0x1e80;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CMP0_CMP = 0xffffffff;
        constexpr   int DFA_OPA_LOG_CMP0_CMP_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_CMP1 = 0x1e84;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CMP1_CMP = 0xffffffff;
        constexpr   int DFA_OPA_LOG_CMP1_CMP_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_CMP2 = 0x1e88;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CMP2_CMP = 0xffffffff;
        constexpr   int DFA_OPA_LOG_CMP2_CMP_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_CMP3
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_CMP3 = 0x1e8c;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_CMP3_CMP = 0xffffffff;
        constexpr   int DFA_OPA_LOG_CMP3_CMP_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_CMP3_CMP_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_MSK0 = 0x1e90;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_MSK0_MSK = 0xffffffff;
        constexpr   int DFA_OPA_LOG_MSK0_MSK_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_MSK1 = 0x1e94;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_MSK1_MSK = 0xffffffff;
        constexpr   int DFA_OPA_LOG_MSK1_MSK_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_MSK2 = 0x1e98;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_MSK2_MSK = 0xffffffff;
        constexpr   int DFA_OPA_LOG_MSK2_MSK_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_MSK3
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_MSK3 = 0x1e9c;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_MSK3_MSK = 0xffffffff;
        constexpr   int DFA_OPA_LOG_MSK3_MSK_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_MSK3_MSK_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_PTR = 0x1ea0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int DFA_OPA_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_PTR_WADR = 0x3ff0000;
        constexpr   int DFA_OPA_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int DFA_OPA_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int DFA_OPA_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_PTR_RADR = 0x1fff;
        constexpr   int DFA_OPA_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_LOG_RDAT = 0x1ea8;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_LOG_RDAT_DATA = 0xffffffff;
        constexpr   int DFA_OPA_LOG_RDAT_DATA_OFFSET = 0;
        constexpr   int DFA_OPA_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_OPA_PKT_ERR
        constexpr  XDB::REG_ADDR_TYPE DFA_OPA_PKT_ERR = 0x1eac;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_PKT_ERR_LEN = 0x2;
        constexpr   int DFA_OPA_PKT_ERR_LEN_OFFSET = 1;
        constexpr   int DFA_OPA_PKT_ERR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_OPA_PKT_ERR_CMD = 0x1;
        constexpr   int DFA_OPA_PKT_ERR_CMD_OFFSET = 0;
        constexpr   int DFA_OPA_PKT_ERR_CMD_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DTA
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DTA = 0x1eb0;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DTA_DATA = 0xffffffff;
        constexpr   int DFA_DBG_DTA_DATA_OFFSET = 0;
        constexpr   int DFA_DBG_DTA_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DTA_P
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DTA_P = 0x1eb4;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DTA_P_ADR = 0x1fff;
        constexpr   int DFA_DBG_DTA_P_ADR_OFFSET = 0;
        constexpr   int DFA_DBG_DTA_P_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DCPL
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DCPL = 0x1eb8;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DCPL_DATA = 0xffffffff;
        constexpr   int DFA_DBG_DCPL_DATA_OFFSET = 0;
        constexpr   int DFA_DBG_DCPL_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DCPL_P
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DCPL_P = 0x1ebc;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DCPL_P_ADR = 0x3fff;
        constexpr   int DFA_DBG_DCPL_P_ADR_OFFSET = 0;
        constexpr   int DFA_DBG_DCPL_P_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DMRX
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DMRX = 0x1ec0;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DMRX_DATA = 0xffffffff;
        constexpr   int DFA_DBG_DMRX_DATA_OFFSET = 0;
        constexpr   int DFA_DBG_DMRX_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_DMRX_P
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_DMRX_P = 0x1ec4;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_DMRX_P_ADR = 0x7ff;
        constexpr   int DFA_DBG_DMRX_P_ADR_OFFSET = 0;
        constexpr   int DFA_DBG_DMRX_P_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_ISDC
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_ISDC = 0x1ec8;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_ISDC_DATA = 0xffffffff;
        constexpr   int DFA_DBG_ISDC_DATA_OFFSET = 0;
        constexpr   int DFA_DBG_ISDC_DATA_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_DBG_ISDC_P
        constexpr  XDB::REG_ADDR_TYPE DFA_DBG_ISDC_P = 0x1ecc;
        constexpr   XDB::REG_MASK_TYPE DFA_DBG_ISDC_P_ADR = 0x7f;
        constexpr   int DFA_DBG_ISDC_P_ADR_OFFSET = 0;
        constexpr   int DFA_DBG_ISDC_P_ADR_RESET = 0x0;
        // Definitions for DFA_rev0::DFA_LINK_STAT0
        constexpr  XDB::REG_ADDR_TYPE DFA_LINK_STAT0 = 0x1ed0;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_LTSSM = 0x3f000000;
        constexpr   int DFA_LINK_STAT0_LTSSM_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_LEC = 0x7c0000;
        constexpr   int DFA_LINK_STAT0_LEC_OFFSET = 18;
        constexpr   int DFA_LINK_STAT0_LEC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_FED = 0x20000;
        constexpr   int DFA_LINK_STAT0_FED_OFFSET = 17;
        constexpr   int DFA_LINK_STAT0_FED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_NFED = 0x10000;
        constexpr   int DFA_LINK_STAT0_NFED_OFFSET = 16;
        constexpr   int DFA_LINK_STAT0_NFED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_CED = 0x8000;
        constexpr   int DFA_LINK_STAT0_CED_OFFSET = 15;
        constexpr   int DFA_LINK_STAT0_CED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_PWR_STATE = 0x6000;
        constexpr   int DFA_LINK_STAT0_PWR_STATE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_MXRDREQ = 0x1c00;
        constexpr   int DFA_LINK_STAT0_MXRDREQ_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_MXPAYLD = 0x300;
        constexpr   int DFA_LINK_STAT0_MXPAYLD_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_SPEED = 0xc0;
        constexpr   int DFA_LINK_STAT0_SPEED_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_WIDTH = 0x30;
        constexpr   int DFA_LINK_STAT0_WIDTH_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_STAT = 0xc;
        constexpr   int DFA_LINK_STAT0_STAT_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT0_DWN = 0x1;
        constexpr   int DFA_LINK_STAT0_DWN_OFFSET = 0;
        // Definitions for DFA_rev0::DFA_LINK_STAT1
        constexpr  XDB::REG_ADDR_TYPE DFA_LINK_STAT1 = 0x1ed4;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT1_BUSN = 0xff0;
        constexpr   int DFA_LINK_STAT1_BUSN_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT1_TXSTATE = 0xc;
        constexpr   int DFA_LINK_STAT1_TXSTATE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DFA_LINK_STAT1_RXSTATE = 0x3;
        constexpr   int DFA_LINK_STAT1_RXSTATE_OFFSET = 0;
        // Definitions for DFA_rev0::DFA_CFG_MEM
        constexpr  XDB::REG_ADDR_TYPE DFA_CFG_MEM = 0x1ed8;
        constexpr   XDB::REG_MASK_TYPE DFA_CFG_MEM_DAT = 0xffffffff;
        constexpr   int DFA_CFG_MEM_DAT_OFFSET = 0;
        // Definitions for DFA_rev0::DFA_CFG_MEM_P
        constexpr  XDB::REG_ADDR_TYPE DFA_CFG_MEM_P = 0x1edc;
        constexpr   XDB::REG_MASK_TYPE DFA_CFG_MEM_P_ADR = 0x3ff;
        constexpr   int DFA_CFG_MEM_P_ADR_OFFSET = 0;
        // End Module DFA
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DFA");
            // Module DFA
            myRegs.add(new XDB::RegisterInfo("DFA_CFG_MEM", DFA_CFG_MEM, 0, 0x0),
                       new XDB::MemHydrant(1024,DFA_CFG_MEM_P,DFA_CFG_MEM_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DFA_CFG_MEM_P", DFA_CFG_MEM_P, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DFA_CSR", DFA_CSR, 0, 0x800007ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DFA_CSR_LFSR_ERR), static_cast<unsigned int>(DFA_CSR_LFSR_ERR),
                           "W", static_cast<unsigned int>(DFA_CSR_DRST), static_cast<unsigned int>(DFA_CSR_DRST),
                           "WE", static_cast<unsigned int>(DFA_CSR_REX_WE), static_cast<unsigned int>(DFA_CSR_REX),
                           "WE", static_cast<unsigned int>(DFA_CSR_DBG_DT_WE), static_cast<unsigned int>(DFA_CSR_DBG_DT),
                           "WE", static_cast<unsigned int>(DFA_CSR_DBG_WE), static_cast<unsigned int>(DFA_CSR_DBG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DCPL", DFA_DBG_DCPL, 0, 0x0),
                       new XDB::MemHydrant(16384,DFA_DBG_DCPL_P,DFA_DBG_DCPL_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DCPL_P", DFA_DBG_DCPL_P, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DMRX", DFA_DBG_DMRX, 0, 0x0),
                       new XDB::MemHydrant(2048,DFA_DBG_DMRX_P,DFA_DBG_DMRX_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DMRX_P", DFA_DBG_DMRX_P, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DTA", DFA_DBG_DTA, 0, 0x0),
                       new XDB::MemHydrant(8192,DFA_DBG_DTA_P,DFA_DBG_DTA_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_DTA_P", DFA_DBG_DTA_P, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_ISDC", DFA_DBG_ISDC, 0, 0x0),
                       new XDB::MemHydrant(128,DFA_DBG_ISDC_P,DFA_DBG_ISDC_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DFA_DBG_ISDC_P", DFA_DBG_ISDC_P, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("DFA_DMA_CPU_L", DFA_DMA_CPU_L, 0, 0xfffffffc));
            myRegs.add(new XDB::RegisterInfo("DFA_DMA_CPU_U", DFA_DMA_CPU_U, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_DMA_CSR", DFA_DMA_CSR, 0, 0x363fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DFA_DMA_CSR_MRX_ERR), static_cast<unsigned int>(DFA_DMA_CSR_MRX_ERR),
                           "RC", static_cast<unsigned int>(DFA_DMA_CSR_RDR_ERR), static_cast<unsigned int>(DFA_DMA_CSR_RDR_ERR),
                           "RC", static_cast<unsigned int>(DFA_DMA_CSR_CPL_ERR), static_cast<unsigned int>(DFA_DMA_CSR_CPL_ERR),
                           "RC", static_cast<unsigned int>(DFA_DMA_CSR_SEQ_ERR), static_cast<unsigned int>(DFA_DMA_CSR_SEQ_ERR),
                           "WE", static_cast<unsigned int>(DFA_DMA_CSR_EN_WE), static_cast<unsigned int>(DFA_DMA_CSR_EN),
                           "WE", static_cast<unsigned int>(DFA_DMA_CSR_SZ_WE), static_cast<unsigned int>(DFA_DMA_CSR_SZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_CMP0", DFA_IPP_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_CMP1", DFA_IPP_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_CMP2", DFA_IPP_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_CSR", DFA_IPP_LOG_CSR, 0, 0x21fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_CSR_SIZE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_CSR_EN_WE), static_cast<unsigned int>(DFA_IPP_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_FILT", DFA_IPP_LOG_FILT, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_FILT_EN_WE), static_cast<unsigned int>(DFA_IPP_LOG_FILT_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_MSK0", DFA_IPP_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_MSK1", DFA_IPP_LOG_MSK1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_MSK2", DFA_IPP_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_PTR", DFA_IPP_LOG_PTR, 0, 0x80009fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_PTR_WADR_WE), static_cast<unsigned int>(DFA_IPP_LOG_PTR_WADR),
                           "WE", static_cast<unsigned int>(DFA_IPP_LOG_PTR_RADR_WE), static_cast<unsigned int>(DFA_IPP_LOG_PTR_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_LOG_RDAT", DFA_IPP_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(8192,DFA_IPP_LOG_PTR,DFA_IPP_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("DFA_IPP_PKT_ERR", DFA_IPP_PKT_ERR, 0, 0x3f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_BYTE), static_cast<unsigned int>(DFA_IPP_PKT_ERR_BYTE),
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_TYPE), static_cast<unsigned int>(DFA_IPP_PKT_ERR_TYPE),
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_POIS), static_cast<unsigned int>(DFA_IPP_PKT_ERR_POIS),
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_LEN), static_cast<unsigned int>(DFA_IPP_PKT_ERR_LEN),
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_FRM), static_cast<unsigned int>(DFA_IPP_PKT_ERR_FRM),
                           "RC", static_cast<unsigned int>(DFA_IPP_PKT_ERR_PCIE), static_cast<unsigned int>(DFA_IPP_PKT_ERR_PCIE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_LFSR", DFA_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_LINK_STAT0", DFA_LINK_STAT0, 0, 0x7f8000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DFA_LINK_STAT0_LEC), static_cast<unsigned int>(DFA_LINK_STAT0_LEC),
                           "RC", static_cast<unsigned int>(DFA_LINK_STAT0_FED), static_cast<unsigned int>(DFA_LINK_STAT0_FED),
                           "RC", static_cast<unsigned int>(DFA_LINK_STAT0_NFED), static_cast<unsigned int>(DFA_LINK_STAT0_NFED),
                           "RC", static_cast<unsigned int>(DFA_LINK_STAT0_CED), static_cast<unsigned int>(DFA_LINK_STAT0_CED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_LINK_STAT1", DFA_LINK_STAT1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_CMP0", DFA_OPA_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_CMP1", DFA_OPA_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_CMP2", DFA_OPA_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_CMP3", DFA_OPA_LOG_CMP3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_CSR", DFA_OPA_LOG_CSR, 0, 0x21fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_CSR_SIZE_WE), static_cast<unsigned int>(DFA_OPA_LOG_CSR_SIZE),
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_CSR_EN_WE), static_cast<unsigned int>(DFA_OPA_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_FILT", DFA_OPA_LOG_FILT, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_FILT_CAP_EN_WE), static_cast<unsigned int>(DFA_OPA_LOG_FILT_CAP_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_MSK0", DFA_OPA_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_MSK1", DFA_OPA_LOG_MSK1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_MSK2", DFA_OPA_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_MSK3", DFA_OPA_LOG_MSK3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_PTR", DFA_OPA_LOG_PTR, 0, 0x80009fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_PTR_WADR_WE), static_cast<unsigned int>(DFA_OPA_LOG_PTR_WADR),
                           "WE", static_cast<unsigned int>(DFA_OPA_LOG_PTR_RADR_WE), static_cast<unsigned int>(DFA_OPA_LOG_PTR_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_LOG_RDAT", DFA_OPA_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(8192,DFA_OPA_LOG_PTR,DFA_OPA_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("DFA_OPA_PKT_ERR", DFA_OPA_PKT_ERR, 0, 0x3),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DFA_OPA_PKT_ERR_LEN), static_cast<unsigned int>(DFA_OPA_PKT_ERR_LEN),
                           "RC", static_cast<unsigned int>(DFA_OPA_PKT_ERR_CMD), static_cast<unsigned int>(DFA_OPA_PKT_ERR_CMD), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End DFA

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        DFA::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace DFABUS
  } // namespace DFA_ONLY
} // namespace LTXC

#endif   // end of file
