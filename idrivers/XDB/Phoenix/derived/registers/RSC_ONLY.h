#if !defined(_RSC_ONLY_H_)
#define _RSC_ONLY_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace RSC_ONLY {
    namespace RSCC {
      namespace RSC { 
     // Begin Module RSC_CTRL
        // Definitions for RSC_CTRL::RSC_CSR
        constexpr  XDB::REG_ADDR_TYPE RSC_CSR = 0x1d00;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_OVF = 0x1000000;
        constexpr   int RSC_CSR_FIFO_OVF_OFFSET = 24;
        constexpr   int RSC_CSR_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_UNF = 0x800000;
        constexpr   int RSC_CSR_FIFO_UNF_OFFSET = 23;
        constexpr   int RSC_CSR_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_FULL = 0x200000;
        constexpr   int RSC_CSR_FIFO_FULL_OFFSET = 21;
        constexpr   int RSC_CSR_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_EMPTY = 0x100000;
        constexpr   int RSC_CSR_FIFO_EMPTY_OFFSET = 20;
        constexpr   int RSC_CSR_FIFO_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_ACCU_BSY = 0x80000;
        constexpr   int RSC_CSR_ACCU_BSY_OFFSET = 19;
        constexpr   int RSC_CSR_ACCU_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_CTRL_BSY = 0x40000;
        constexpr   int RSC_CSR_I2C_CTRL_BSY_OFFSET = 18;
        constexpr   int RSC_CSR_I2C_CTRL_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_BSY = 0x20000;
        constexpr   int RSC_CSR_I2C_BSY_OFFSET = 17;
        constexpr   int RSC_CSR_I2C_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_RSC_BSY = 0x10000;
        constexpr   int RSC_CSR_RSC_BSY_OFFSET = 16;
        constexpr   int RSC_CSR_RSC_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_CTRL_RST = 0x20;
        constexpr   int RSC_CSR_I2C_CTRL_RST_OFFSET = 5;
        constexpr   int RSC_CSR_I2C_CTRL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_RSC_RST = 0x10;
        constexpr   int RSC_CSR_RSC_RST_OFFSET = 4;
        constexpr   int RSC_CSR_RSC_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FACTORY_MODE_WE = 0x8;
        constexpr   int RSC_CSR_FACTORY_MODE_WE_OFFSET = 3;
        constexpr   int RSC_CSR_FACTORY_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FACTORY_MODE = 0x4;
        constexpr   int RSC_CSR_FACTORY_MODE_OFFSET = 2;
        constexpr   int RSC_CSR_FACTORY_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_STORE_ALL = 0x1;
        constexpr   int RSC_CSR_STORE_ALL_OFFSET = 0;
        constexpr   int RSC_CSR_STORE_ALL_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_CPI_FIFO
        constexpr  XDB::REG_ADDR_TYPE RSC_CPI_FIFO = 0x1d04;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_CNT_FIFO_WR = 0xfe000000;
        constexpr   int RSC_CPI_FIFO_CNT_FIFO_WR_OFFSET = 25;
        constexpr   int RSC_CPI_FIFO_CNT_FIFO_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_CNT_STORE_ALL = 0x1e00000;
        constexpr   int RSC_CPI_FIFO_CNT_STORE_ALL_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_DATA = 0x1fffff;
        constexpr   int RSC_CPI_FIFO_DATA_OFFSET = 0;
        constexpr   int RSC_CPI_FIFO_DATA_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_FRAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE RSC_FRAMDAT_P = 0x1d08;
        constexpr   XDB::REG_MASK_TYPE RSC_FRAMDAT_P_ADR = 0xffff;
        constexpr   int RSC_FRAMDAT_P_ADR_OFFSET = 0;
        constexpr   int RSC_FRAMDAT_P_ADR_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_FRAMDAT
        constexpr  XDB::REG_ADDR_TYPE RSC_FRAMDAT = 0x1d0c;
        constexpr   XDB::REG_MASK_TYPE RSC_FRAMDAT_VAL = 0xffffffff;
        constexpr   int RSC_FRAMDAT_VAL_OFFSET = 0;
        constexpr   int RSC_FRAMDAT_VAL_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_CSR = 0x1d70;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_BUSY = 0x80000000;
        constexpr   int RSC_I2C_CSR_BUSY_OFFSET = 31;
        constexpr   int RSC_I2C_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_ACT_IDLE = 0x40000000;
        constexpr   int RSC_I2C_CSR_ACT_IDLE_OFFSET = 30;
        constexpr   int RSC_I2C_CSR_ACT_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SM = 0xf000000;
        constexpr   int RSC_I2C_CSR_SM_OFFSET = 24;
        constexpr   int RSC_I2C_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RD_PTR = 0xc00000;
        constexpr   int RSC_I2C_CSR_RD_PTR_OFFSET = 22;
        constexpr   int RSC_I2C_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_COL_ERR = 0x200000;
        constexpr   int RSC_I2C_CSR_COL_ERR_OFFSET = 21;
        constexpr   int RSC_I2C_CSR_COL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_NAK_ERR = 0x100000;
        constexpr   int RSC_I2C_CSR_NAK_ERR_OFFSET = 20;
        constexpr   int RSC_I2C_CSR_NAK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_NSI_ERR = 0x80000;
        constexpr   int RSC_I2C_CSR_NSI_ERR_OFFSET = 19;
        constexpr   int RSC_I2C_CSR_NSI_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RD_ERR = 0x40000;
        constexpr   int RSC_I2C_CSR_RD_ERR_OFFSET = 18;
        constexpr   int RSC_I2C_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_WR_ERR = 0x10000;
        constexpr   int RSC_I2C_CSR_WR_ERR_OFFSET = 16;
        constexpr   int RSC_I2C_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SDA_DLY_WE = 0x400;
        constexpr   int RSC_I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        constexpr   int RSC_I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SDA_DLY = 0x300;
        constexpr   int RSC_I2C_CSR_SDA_DLY_OFFSET = 8;
        constexpr   int RSC_I2C_CSR_SDA_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RST = 0x80;
        constexpr   int RSC_I2C_CSR_RST_OFFSET = 7;
        constexpr   int RSC_I2C_CSR_RST_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_WR
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_WR = 0x1d74;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_RD_RST = 0x20000000;
        constexpr   int RSC_I2C_WR_RD_RST_OFFSET = 29;
        constexpr   int RSC_I2C_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_START = 0x10000000;
        constexpr   int RSC_I2C_WR_START_OFFSET = 28;
        constexpr   int RSC_I2C_WR_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_STOP = 0x8000000;
        constexpr   int RSC_I2C_WR_STOP_OFFSET = 27;
        constexpr   int RSC_I2C_WR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_MODE = 0x4000000;
        constexpr   int RSC_I2C_WR_MODE_OFFSET = 26;
        constexpr   int RSC_I2C_WR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_SHFT_CNT = 0x3000000;
        constexpr   int RSC_I2C_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int RSC_I2C_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE2 = 0xff0000;
        constexpr   int RSC_I2C_WR_BYTE2_OFFSET = 16;
        constexpr   int RSC_I2C_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE1 = 0xff00;
        constexpr   int RSC_I2C_WR_BYTE1_OFFSET = 8;
        constexpr   int RSC_I2C_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE0 = 0xff;
        constexpr   int RSC_I2C_WR_BYTE0_OFFSET = 0;
        constexpr   int RSC_I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_RD
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_RD = 0x1d78;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_RD_DAT = 0xffffffff;
        constexpr   int RSC_I2C_RD_DAT_OFFSET = 0;
        constexpr   int RSC_I2C_RD_DAT_RESET = 0x0;
        // Definitions for RSC_CTRL::DBG_RAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE DBG_RAMDAT_P = 0x1df0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_ADR = 0x3ff00;
        constexpr   int DBG_RAMDAT_P_ADR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_DBG_EN_WE = 0x80;
        constexpr   int DBG_RAMDAT_P_DBG_EN_WE_OFFSET = 7;
        constexpr   int DBG_RAMDAT_P_DBG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_DBG_EN = 0x40;
        constexpr   int DBG_RAMDAT_P_DBG_EN_OFFSET = 6;
        constexpr   int DBG_RAMDAT_P_DBG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_INDEX = 0x3f;
        constexpr   int DBG_RAMDAT_P_INDEX_OFFSET = 0;
        constexpr   int DBG_RAMDAT_P_INDEX_RESET = 0x0;
        // Definitions for RSC_CTRL::DBG_RAMDAT
        constexpr  XDB::REG_ADDR_TYPE DBG_RAMDAT = 0x1df4;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_VAL = 0xff;
        constexpr   int DBG_RAMDAT_VAL_OFFSET = 0;
        constexpr   int DBG_RAMDAT_VAL_RESET = 0x0;
        // Definitions for RSC_CTRL::STORAGE_LIMIT
        constexpr  XDB::REG_ADDR_TYPE STORAGE_LIMIT = 0x1df8;
        constexpr   XDB::REG_MASK_TYPE STORAGE_LIMIT_VAL = 0x7fffffff;
        constexpr   int STORAGE_LIMIT_VAL_OFFSET = 0;
        constexpr   int STORAGE_LIMIT_VAL_RESET = 0x2fffffff;
        // End Module RSC_CTRL
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RSC");
            // Module RSC_CTRL
            myRegs.add(new XDB::RegisterInfo("DBG_RAMDAT", DBG_RAMDAT, 0, 0xff),
                       new XDB::MemHydrant(1024,DBG_RAMDAT_P,DBG_RAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RAMDAT_P", DBG_RAMDAT_P, 0, 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_RAMDAT_P_DBG_EN_WE), static_cast<unsigned int>(DBG_RAMDAT_P_DBG_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_CPI_FIFO", RSC_CPI_FIFO, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_CPI_FIFO_CNT_FIFO_WR), static_cast<unsigned int>(RSC_CPI_FIFO_CNT_FIFO_WR),
                           "RC", static_cast<unsigned int>(RSC_CPI_FIFO_CNT_STORE_ALL), static_cast<unsigned int>(RSC_CPI_FIFO_CNT_STORE_ALL),
                           "W", static_cast<unsigned int>(RSC_CPI_FIFO_DATA), static_cast<unsigned int>(RSC_CPI_FIFO_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_CSR", RSC_CSR, 0, 0x180003d),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_CSR_FIFO_OVF), static_cast<unsigned int>(RSC_CSR_FIFO_OVF),
                           "RC", static_cast<unsigned int>(RSC_CSR_FIFO_UNF), static_cast<unsigned int>(RSC_CSR_FIFO_UNF),
                           "W", static_cast<unsigned int>(RSC_CSR_I2C_CTRL_RST), static_cast<unsigned int>(RSC_CSR_I2C_CTRL_RST),
                           "W", static_cast<unsigned int>(RSC_CSR_RSC_RST), static_cast<unsigned int>(RSC_CSR_RSC_RST),
                           "WE", static_cast<unsigned int>(RSC_CSR_FACTORY_MODE_WE), static_cast<unsigned int>(RSC_CSR_FACTORY_MODE),
                           "W", static_cast<unsigned int>(RSC_CSR_STORE_ALL), static_cast<unsigned int>(RSC_CSR_STORE_ALL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_FRAMDAT", RSC_FRAMDAT, 0, 0xffffffff),
                       new XDB::MemHydrant(8192,RSC_FRAMDAT_P,RSC_FRAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSC_FRAMDAT_P", RSC_FRAMDAT_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_CSR", RSC_I2C_CSR, 0, 0x3d0780),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_COL_ERR), static_cast<unsigned int>(RSC_I2C_CSR_COL_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_NAK_ERR), static_cast<unsigned int>(RSC_I2C_CSR_NAK_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_NSI_ERR), static_cast<unsigned int>(RSC_I2C_CSR_NSI_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_RD_ERR), static_cast<unsigned int>(RSC_I2C_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_WR_ERR), static_cast<unsigned int>(RSC_I2C_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(RSC_I2C_CSR_SDA_DLY_WE), static_cast<unsigned int>(RSC_I2C_CSR_SDA_DLY),
                           "W", static_cast<unsigned int>(RSC_I2C_CSR_RST), static_cast<unsigned int>(RSC_I2C_CSR_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_RD", RSC_I2C_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_WR", RSC_I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("STORAGE_LIMIT", STORAGE_LIMIT, 0, 0x7fffffff));
        }
#endif // INSTALL_REGTABLE
      } // End RSC

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RSC::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace RSCC
  } // namespace RSC_ONLY
} // namespace LTXC

#endif   // end of file
