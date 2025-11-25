#if !defined(_DMD_DPS16_H_)
#define _DMD_DPS16_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace DMD_DPS16 {
    namespace DMD {
      namespace DPS16_BI { 
     // Begin Module DPS16_BI
        // Definitions for DPS16_BI::ARRAYREVREG
        constexpr  XDB::REG_ADDR_TYPE ARRAYREVREG = 0x0;
        constexpr   XDB::REG_MASK_TYPE ARRAYREVREG_REV = 0xff;
        constexpr   int ARRAYREVREG_REV_OFFSET = 0;
        constexpr   int ARRAYREVREG_REV_RESET = 0x0;
        // Definitions for DPS16_BI::RESETSTATUSREG
        constexpr  XDB::REG_ADDR_TYPE RESETSTATUSREG = 0x8;
        constexpr   XDB::REG_MASK_TYPE RESETSTATUSREG_D13 = 0x2000;
        constexpr   int RESETSTATUSREG_D13_OFFSET = 13;
        constexpr   int RESETSTATUSREG_D13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RESETSTATUSREG_D8 = 0x100;
        constexpr   int RESETSTATUSREG_D8_OFFSET = 8;
        constexpr   int RESETSTATUSREG_D8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RESETSTATUSREG_D6 = 0x40;
        constexpr   int RESETSTATUSREG_D6_OFFSET = 6;
        constexpr   int RESETSTATUSREG_D6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RESETSTATUSREG_D5 = 0x20;
        constexpr   int RESETSTATUSREG_D5_OFFSET = 5;
        constexpr   int RESETSTATUSREG_D5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RESETSTATUSREG_D4 = 0x10;
        constexpr   int RESETSTATUSREG_D4_OFFSET = 4;
        constexpr   int RESETSTATUSREG_D4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RESETSTATUSREG_D2 = 0x4;
        constexpr   int RESETSTATUSREG_D2_OFFSET = 2;
        constexpr   int RESETSTATUSREG_D2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RESETSTATUSREG_D1 = 0x2;
        constexpr   int RESETSTATUSREG_D1_OFFSET = 1;
        constexpr   int RESETSTATUSREG_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RESETSTATUSREG_D0 = 0x1;
        constexpr   int RESETSTATUSREG_D0_OFFSET = 0;
        constexpr   int RESETSTATUSREG_D0_RESET = 0x0;
        // Definitions for DPS16_BI::IICDATAREG
        constexpr  XDB::REG_ADDR_TYPE IICDATAREG = 0x10;
        constexpr   XDB::REG_MASK_TYPE IICDATAREG_DEV = 0x30000;
        constexpr   int IICDATAREG_DEV_OFFSET = 16;
        constexpr   int IICDATAREG_DEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IICDATAREG_TEMP = 0xffff;
        constexpr   int IICDATAREG_TEMP_OFFSET = 0;
        constexpr   int IICDATAREG_TEMP_RESET = 0x0;
        // Definitions for DPS16_BI::CMDWRITEPTERREG
        constexpr  XDB::REG_ADDR_TYPE CMDWRITEPTERREG = 0x20;
        constexpr   XDB::REG_MASK_TYPE CMDWRITEPTERREG_MSB = 0x30000;
        constexpr   int CMDWRITEPTERREG_MSB_OFFSET = 16;
        constexpr   int CMDWRITEPTERREG_MSB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CMDWRITEPTERREG_PTER = 0xffff;
        constexpr   int CMDWRITEPTERREG_PTER_OFFSET = 0;
        constexpr   int CMDWRITEPTERREG_PTER_RESET = 0x0;
        // Definitions for DPS16_BI::READPTERREG
        constexpr  XDB::REG_ADDR_TYPE READPTERREG = 0x28;
        constexpr   XDB::REG_MASK_TYPE READPTERREG_MSB = 0x30000;
        constexpr   int READPTERREG_MSB_OFFSET = 16;
        constexpr   int READPTERREG_MSB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE READPTERREG_PTER = 0xffff;
        constexpr   int READPTERREG_PTER_OFFSET = 0;
        constexpr   int READPTERREG_PTER_RESET = 0x0;
        // Definitions for DPS16_BI::TRIGSRCOUTPUTSELECTREG
        constexpr  XDB::REG_ADDR_TYPE TRIGSRCOUTPUTSELECTREG = 0x30;
        constexpr   XDB::REG_MASK_TYPE TRIGSRCOUTPUTSELECTREG_OUT = 0x30000;
        constexpr   int TRIGSRCOUTPUTSELECTREG_OUT_OFFSET = 16;
        constexpr   int TRIGSRCOUTPUTSELECTREG_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIGSRCOUTPUTSELECTREG_SRC = 0xffff;
        constexpr   int TRIGSRCOUTPUTSELECTREG_SRC_OFFSET = 0;
        constexpr   int TRIGSRCOUTPUTSELECTREG_SRC_RESET = 0x0;
        // Definitions for DPS16_BI::BUSCHECKREG
        constexpr  XDB::REG_ADDR_TYPE BUSCHECKREG = 0x38;
        constexpr   XDB::REG_MASK_TYPE BUSCHECKREG_DATA = 0xffffffff;
        constexpr   int BUSCHECKREG_DATA_OFFSET = 0;
        constexpr   int BUSCHECKREG_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::SEQUENCERREADBACKREG
        constexpr  XDB::REG_ADDR_TYPE SEQUENCERREADBACKREG = 0x40;
        constexpr   XDB::REG_MASK_TYPE SEQUENCERREADBACKREG_D31 = 0xf0000000;
        constexpr   int SEQUENCERREADBACKREG_D31_OFFSET = 28;
        constexpr   int SEQUENCERREADBACKREG_D31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQUENCERREADBACKREG_D27 = 0xf000000;
        constexpr   int SEQUENCERREADBACKREG_D27_OFFSET = 24;
        constexpr   int SEQUENCERREADBACKREG_D27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQUENCERREADBACKREG_D23 = 0xf00000;
        constexpr   int SEQUENCERREADBACKREG_D23_OFFSET = 20;
        constexpr   int SEQUENCERREADBACKREG_D23_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQUENCERREADBACKREG_D19 = 0xf0000;
        constexpr   int SEQUENCERREADBACKREG_D19_OFFSET = 16;
        constexpr   int SEQUENCERREADBACKREG_D19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQUENCERREADBACKREG_D15 = 0xf000;
        constexpr   int SEQUENCERREADBACKREG_D15_OFFSET = 12;
        constexpr   int SEQUENCERREADBACKREG_D15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQUENCERREADBACKREG_D11 = 0xf80;
        constexpr   int SEQUENCERREADBACKREG_D11_OFFSET = 7;
        constexpr   int SEQUENCERREADBACKREG_D11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQUENCERREADBACKREG_D6 = 0x70;
        constexpr   int SEQUENCERREADBACKREG_D6_OFFSET = 4;
        constexpr   int SEQUENCERREADBACKREG_D6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQUENCERREADBACKREG_D3 = 0xf;
        constexpr   int SEQUENCERREADBACKREG_D3_OFFSET = 0;
        constexpr   int SEQUENCERREADBACKREG_D3_RESET = 0x0;
        // Definitions for DPS16_BI::LASTCRCERRREG
        constexpr  XDB::REG_ADDR_TYPE LASTCRCERRREG = 0x48;
        constexpr   XDB::REG_MASK_TYPE LASTCRCERRREG_CRC = 0xffffffff;
        constexpr   int LASTCRCERRREG_CRC_OFFSET = 0;
        constexpr   int LASTCRCERRREG_CRC_RESET = 0x0;
        // Definitions for DPS16_BI::MASTERHOSTDATABASEADDRESSREG
        constexpr  XDB::REG_ADDR_TYPE MASTERHOSTDATABASEADDRESSREG = 0x58;
        constexpr   XDB::REG_MASK_TYPE MASTERHOSTDATABASEADDRESSREG_BASE = 0xffff;
        constexpr   int MASTERHOSTDATABASEADDRESSREG_BASE_OFFSET = 0;
        constexpr   int MASTERHOSTDATABASEADDRESSREG_BASE_RESET = 0x0;
        // Definitions for DPS16_BI::HOSTDATASIZE
        constexpr  XDB::REG_ADDR_TYPE HOSTDATASIZE = 0x60;
        constexpr   XDB::REG_MASK_TYPE HOSTDATASIZE_SIZE = 0x7fff;
        constexpr   int HOSTDATASIZE_SIZE_OFFSET = 0;
        constexpr   int HOSTDATASIZE_SIZE_RESET = 0x0;
        // Definitions for DPS16_BI::MASTERHOSTMESSAGEBASEHIGHREG
        constexpr  XDB::REG_ADDR_TYPE MASTERHOSTMESSAGEBASEHIGHREG = 0x68;
        constexpr   XDB::REG_MASK_TYPE MASTERHOSTMESSAGEBASEHIGHREG_ADDR = 0xffff;
        constexpr   int MASTERHOSTMESSAGEBASEHIGHREG_ADDR_OFFSET = 0;
        constexpr   int MASTERHOSTMESSAGEBASEHIGHREG_ADDR_RESET = 0x0;
        // Definitions for DPS16_BI::MASTERCTRLREG
        constexpr  XDB::REG_ADDR_TYPE MASTERCTRLREG = 0x78;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_DIS = 0x20000;
        constexpr   int MASTERCTRLREG_DIS_OFFSET = 17;
        constexpr   int MASTERCTRLREG_DIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_EN = 0x10000;
        constexpr   int MASTERCTRLREG_EN_OFFSET = 16;
        constexpr   int MASTERCTRLREG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_D10 = 0x400;
        constexpr   int MASTERCTRLREG_D10_OFFSET = 10;
        constexpr   int MASTERCTRLREG_D10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_D9 = 0x200;
        constexpr   int MASTERCTRLREG_D9_OFFSET = 9;
        constexpr   int MASTERCTRLREG_D9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_D8 = 0x100;
        constexpr   int MASTERCTRLREG_D8_OFFSET = 8;
        constexpr   int MASTERCTRLREG_D8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_D7 = 0x80;
        constexpr   int MASTERCTRLREG_D7_OFFSET = 7;
        constexpr   int MASTERCTRLREG_D7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_D6 = 0x40;
        constexpr   int MASTERCTRLREG_D6_OFFSET = 6;
        constexpr   int MASTERCTRLREG_D6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_D5 = 0x20;
        constexpr   int MASTERCTRLREG_D5_OFFSET = 5;
        constexpr   int MASTERCTRLREG_D5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_D4 = 0x10;
        constexpr   int MASTERCTRLREG_D4_OFFSET = 4;
        constexpr   int MASTERCTRLREG_D4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_D3 = 0x8;
        constexpr   int MASTERCTRLREG_D3_OFFSET = 3;
        constexpr   int MASTERCTRLREG_D3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_D1 = 0x2;
        constexpr   int MASTERCTRLREG_D1_OFFSET = 1;
        constexpr   int MASTERCTRLREG_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERCTRLREG_D0 = 0x1;
        constexpr   int MASTERCTRLREG_D0_OFFSET = 0;
        constexpr   int MASTERCTRLREG_D0_RESET = 0x0;
        // Definitions for DPS16_BI::MASTERSEQUENSTATEREADBACKREG
        constexpr  XDB::REG_ADDR_TYPE MASTERSEQUENSTATEREADBACKREG = 0x80;
        constexpr   XDB::REG_MASK_TYPE MASTERSEQUENSTATEREADBACKREG_CCS = 0x1f000;
        constexpr   int MASTERSEQUENSTATEREADBACKREG_CCS_OFFSET = 12;
        constexpr   int MASTERSEQUENSTATEREADBACKREG_CCS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERSEQUENSTATEREADBACKREG_FMS = 0xf00;
        constexpr   int MASTERSEQUENSTATEREADBACKREG_FMS_OFFSET = 8;
        constexpr   int MASTERSEQUENSTATEREADBACKREG_FMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERSEQUENSTATEREADBACKREG_PS = 0xf0;
        constexpr   int MASTERSEQUENSTATEREADBACKREG_PS_OFFSET = 4;
        constexpr   int MASTERSEQUENSTATEREADBACKREG_PS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MASTERSEQUENSTATEREADBACKREG_DATA = 0xf;
        constexpr   int MASTERSEQUENSTATEREADBACKREG_DATA_OFFSET = 0;
        constexpr   int MASTERSEQUENSTATEREADBACKREG_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::IICSTATES
        constexpr  XDB::REG_ADDR_TYPE IICSTATES = 0x88;
        constexpr   XDB::REG_MASK_TYPE IICSTATES_DATA = 0xffffffff;
        constexpr   int IICSTATES_DATA_OFFSET = 0;
        constexpr   int IICSTATES_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::CURCONFIGREG
        constexpr  XDB::REG_ADDR_TYPE CURCONFIGREG = 0x90;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D29 = 0x20000000;
        constexpr   int CURCONFIGREG_D29_OFFSET = 29;
        constexpr   int CURCONFIGREG_D29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D28 = 0x10000000;
        constexpr   int CURCONFIGREG_D28_OFFSET = 28;
        constexpr   int CURCONFIGREG_D28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D27 = 0x8000000;
        constexpr   int CURCONFIGREG_D27_OFFSET = 27;
        constexpr   int CURCONFIGREG_D27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D26 = 0x4000000;
        constexpr   int CURCONFIGREG_D26_OFFSET = 26;
        constexpr   int CURCONFIGREG_D26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D25 = 0x2000000;
        constexpr   int CURCONFIGREG_D25_OFFSET = 25;
        constexpr   int CURCONFIGREG_D25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D24 = 0x1000000;
        constexpr   int CURCONFIGREG_D24_OFFSET = 24;
        constexpr   int CURCONFIGREG_D24_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D23 = 0x800000;
        constexpr   int CURCONFIGREG_D23_OFFSET = 23;
        constexpr   int CURCONFIGREG_D23_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D22 = 0x400000;
        constexpr   int CURCONFIGREG_D22_OFFSET = 22;
        constexpr   int CURCONFIGREG_D22_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D21 = 0x200000;
        constexpr   int CURCONFIGREG_D21_OFFSET = 21;
        constexpr   int CURCONFIGREG_D21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D20 = 0x100000;
        constexpr   int CURCONFIGREG_D20_OFFSET = 20;
        constexpr   int CURCONFIGREG_D20_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D19 = 0x80000;
        constexpr   int CURCONFIGREG_D19_OFFSET = 19;
        constexpr   int CURCONFIGREG_D19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D18 = 0x40000;
        constexpr   int CURCONFIGREG_D18_OFFSET = 18;
        constexpr   int CURCONFIGREG_D18_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D17 = 0x20000;
        constexpr   int CURCONFIGREG_D17_OFFSET = 17;
        constexpr   int CURCONFIGREG_D17_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D16 = 0x10000;
        constexpr   int CURCONFIGREG_D16_OFFSET = 16;
        constexpr   int CURCONFIGREG_D16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D15 = 0x8000;
        constexpr   int CURCONFIGREG_D15_OFFSET = 15;
        constexpr   int CURCONFIGREG_D15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D14 = 0x4000;
        constexpr   int CURCONFIGREG_D14_OFFSET = 14;
        constexpr   int CURCONFIGREG_D14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D13 = 0x2000;
        constexpr   int CURCONFIGREG_D13_OFFSET = 13;
        constexpr   int CURCONFIGREG_D13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D12 = 0x1000;
        constexpr   int CURCONFIGREG_D12_OFFSET = 12;
        constexpr   int CURCONFIGREG_D12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D11 = 0x800;
        constexpr   int CURCONFIGREG_D11_OFFSET = 11;
        constexpr   int CURCONFIGREG_D11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D10 = 0x400;
        constexpr   int CURCONFIGREG_D10_OFFSET = 10;
        constexpr   int CURCONFIGREG_D10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D9 = 0x200;
        constexpr   int CURCONFIGREG_D9_OFFSET = 9;
        constexpr   int CURCONFIGREG_D9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D8 = 0x100;
        constexpr   int CURCONFIGREG_D8_OFFSET = 8;
        constexpr   int CURCONFIGREG_D8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D7 = 0x80;
        constexpr   int CURCONFIGREG_D7_OFFSET = 7;
        constexpr   int CURCONFIGREG_D7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D6 = 0x40;
        constexpr   int CURCONFIGREG_D6_OFFSET = 6;
        constexpr   int CURCONFIGREG_D6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D5 = 0x20;
        constexpr   int CURCONFIGREG_D5_OFFSET = 5;
        constexpr   int CURCONFIGREG_D5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D4 = 0x10;
        constexpr   int CURCONFIGREG_D4_OFFSET = 4;
        constexpr   int CURCONFIGREG_D4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D3 = 0x8;
        constexpr   int CURCONFIGREG_D3_OFFSET = 3;
        constexpr   int CURCONFIGREG_D3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D2 = 0x4;
        constexpr   int CURCONFIGREG_D2_OFFSET = 2;
        constexpr   int CURCONFIGREG_D2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D1 = 0x2;
        constexpr   int CURCONFIGREG_D1_OFFSET = 1;
        constexpr   int CURCONFIGREG_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURCONFIGREG_D0 = 0x1;
        constexpr   int CURCONFIGREG_D0_OFFSET = 0;
        constexpr   int CURCONFIGREG_D0_RESET = 0x0;
        // Definitions for DPS16_BI::SHADOWREG
        constexpr  XDB::REG_ADDR_TYPE SHADOWREG = 0x98;
        constexpr   XDB::REG_MASK_TYPE SHADOWREG_IDDQRANGE = 0xf000000;
        constexpr   int SHADOWREG_IDDQRANGE_OFFSET = 24;
        constexpr   int SHADOWREG_IDDQRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SHADOWREG_CURRANGE = 0xf00000;
        constexpr   int SHADOWREG_CURRANGE_OFFSET = 20;
        constexpr   int SHADOWREG_CURRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SHADOWREG_ADCMEASSRC = 0xf0000;
        constexpr   int SHADOWREG_ADCMEASSRC_OFFSET = 16;
        constexpr   int SHADOWREG_ADCMEASSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SHADOWREG_ADCFILTER = 0xf000;
        constexpr   int SHADOWREG_ADCFILTER_OFFSET = 12;
        constexpr   int SHADOWREG_ADCFILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SHADOWREG_IDDQRANGEEN = 0x200;
        constexpr   int SHADOWREG_IDDQRANGEEN_OFFSET = 9;
        constexpr   int SHADOWREG_IDDQRANGEEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SHADOWREG_ONOFF = 0x100;
        constexpr   int SHADOWREG_ONOFF_OFFSET = 8;
        constexpr   int SHADOWREG_ONOFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SHADOWREG_DPSSEL = 0x1f;
        constexpr   int SHADOWREG_DPSSEL_OFFSET = 0;
        constexpr   int SHADOWREG_DPSSEL_RESET = 0x0;
        // Definitions for DPS16_BI::CURRSITEENABLEREG
        constexpr  XDB::REG_ADDR_TYPE CURRSITEENABLEREG = 0xa0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D29 = 0x20000000;
        constexpr   int CURRSITEENABLEREG_D29_OFFSET = 29;
        constexpr   int CURRSITEENABLEREG_D29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D28 = 0x10000000;
        constexpr   int CURRSITEENABLEREG_D28_OFFSET = 28;
        constexpr   int CURRSITEENABLEREG_D28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D27 = 0x8000000;
        constexpr   int CURRSITEENABLEREG_D27_OFFSET = 27;
        constexpr   int CURRSITEENABLEREG_D27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D26 = 0x4000000;
        constexpr   int CURRSITEENABLEREG_D26_OFFSET = 26;
        constexpr   int CURRSITEENABLEREG_D26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D25 = 0x2000000;
        constexpr   int CURRSITEENABLEREG_D25_OFFSET = 25;
        constexpr   int CURRSITEENABLEREG_D25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D24 = 0x1000000;
        constexpr   int CURRSITEENABLEREG_D24_OFFSET = 24;
        constexpr   int CURRSITEENABLEREG_D24_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D23 = 0x800000;
        constexpr   int CURRSITEENABLEREG_D23_OFFSET = 23;
        constexpr   int CURRSITEENABLEREG_D23_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D22 = 0x400000;
        constexpr   int CURRSITEENABLEREG_D22_OFFSET = 22;
        constexpr   int CURRSITEENABLEREG_D22_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D21 = 0x200000;
        constexpr   int CURRSITEENABLEREG_D21_OFFSET = 21;
        constexpr   int CURRSITEENABLEREG_D21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D20 = 0x100000;
        constexpr   int CURRSITEENABLEREG_D20_OFFSET = 20;
        constexpr   int CURRSITEENABLEREG_D20_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D19 = 0x80000;
        constexpr   int CURRSITEENABLEREG_D19_OFFSET = 19;
        constexpr   int CURRSITEENABLEREG_D19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D18 = 0x40000;
        constexpr   int CURRSITEENABLEREG_D18_OFFSET = 18;
        constexpr   int CURRSITEENABLEREG_D18_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D17 = 0x20000;
        constexpr   int CURRSITEENABLEREG_D17_OFFSET = 17;
        constexpr   int CURRSITEENABLEREG_D17_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D16 = 0x10000;
        constexpr   int CURRSITEENABLEREG_D16_OFFSET = 16;
        constexpr   int CURRSITEENABLEREG_D16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D15 = 0x8000;
        constexpr   int CURRSITEENABLEREG_D15_OFFSET = 15;
        constexpr   int CURRSITEENABLEREG_D15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D14 = 0x4000;
        constexpr   int CURRSITEENABLEREG_D14_OFFSET = 14;
        constexpr   int CURRSITEENABLEREG_D14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D13 = 0x2000;
        constexpr   int CURRSITEENABLEREG_D13_OFFSET = 13;
        constexpr   int CURRSITEENABLEREG_D13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D12 = 0x1000;
        constexpr   int CURRSITEENABLEREG_D12_OFFSET = 12;
        constexpr   int CURRSITEENABLEREG_D12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D11 = 0x800;
        constexpr   int CURRSITEENABLEREG_D11_OFFSET = 11;
        constexpr   int CURRSITEENABLEREG_D11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D10 = 0x400;
        constexpr   int CURRSITEENABLEREG_D10_OFFSET = 10;
        constexpr   int CURRSITEENABLEREG_D10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D9 = 0x200;
        constexpr   int CURRSITEENABLEREG_D9_OFFSET = 9;
        constexpr   int CURRSITEENABLEREG_D9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D8 = 0x100;
        constexpr   int CURRSITEENABLEREG_D8_OFFSET = 8;
        constexpr   int CURRSITEENABLEREG_D8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D7 = 0x80;
        constexpr   int CURRSITEENABLEREG_D7_OFFSET = 7;
        constexpr   int CURRSITEENABLEREG_D7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D6 = 0x40;
        constexpr   int CURRSITEENABLEREG_D6_OFFSET = 6;
        constexpr   int CURRSITEENABLEREG_D6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D5 = 0x20;
        constexpr   int CURRSITEENABLEREG_D5_OFFSET = 5;
        constexpr   int CURRSITEENABLEREG_D5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D4 = 0x10;
        constexpr   int CURRSITEENABLEREG_D4_OFFSET = 4;
        constexpr   int CURRSITEENABLEREG_D4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D3 = 0x8;
        constexpr   int CURRSITEENABLEREG_D3_OFFSET = 3;
        constexpr   int CURRSITEENABLEREG_D3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D2 = 0x4;
        constexpr   int CURRSITEENABLEREG_D2_OFFSET = 2;
        constexpr   int CURRSITEENABLEREG_D2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D1 = 0x2;
        constexpr   int CURRSITEENABLEREG_D1_OFFSET = 1;
        constexpr   int CURRSITEENABLEREG_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CURRSITEENABLEREG_D0 = 0x1;
        constexpr   int CURRSITEENABLEREG_D0_OFFSET = 0;
        constexpr   int CURRSITEENABLEREG_D0_RESET = 0x0;
        // Definitions for DPS16_BI::CURRELEMENTREG
        constexpr  XDB::REG_ADDR_TYPE CURRELEMENTREG = 0xa8;
        constexpr   XDB::REG_MASK_TYPE CURRELEMENTREG_DPSSEL = 0x1f;
        constexpr   int CURRELEMENTREG_DPSSEL_OFFSET = 0;
        constexpr   int CURRELEMENTREG_DPSSEL_RESET = 0x0;
        // Definitions for DPS16_BI::MESSAGECOUNTREG
        constexpr  XDB::REG_ADDR_TYPE MESSAGECOUNTREG = 0xb0;
        constexpr   XDB::REG_MASK_TYPE MESSAGECOUNTREG_COUNT = 0x7ff;
        constexpr   int MESSAGECOUNTREG_COUNT_OFFSET = 0;
        constexpr   int MESSAGECOUNTREG_COUNT_RESET = 0x0;
        // Definitions for DPS16_BI::ADCWRITEPTER
        constexpr  XDB::REG_ADDR_TYPE ADCWRITEPTER = 0xc0;
        constexpr   XDB::REG_MASK_TYPE ADCWRITEPTER_ADDR = 0x1ffff;
        constexpr   int ADCWRITEPTER_ADDR_OFFSET = 0;
        constexpr   int ADCWRITEPTER_ADDR_RESET = 0x0;
        // Definitions for DPS16_BI::MEMORYTOBUSPTERREADBACKREG
        constexpr  XDB::REG_ADDR_TYPE MEMORYTOBUSPTERREADBACKREG = 0xc8;
        constexpr   XDB::REG_MASK_TYPE MEMORYTOBUSPTERREADBACKREG_ADDR = 0x3ffff;
        constexpr   int MEMORYTOBUSPTERREADBACKREG_ADDR_OFFSET = 0;
        constexpr   int MEMORYTOBUSPTERREADBACKREG_ADDR_RESET = 0x0;
        // Definitions for DPS16_BI::LASTGRPINDEXREG
        constexpr  XDB::REG_ADDR_TYPE LASTGRPINDEXREG = 0xd0;
        constexpr   XDB::REG_MASK_TYPE LASTGRPINDEXREG_IDX = 0xfff;
        constexpr   int LASTGRPINDEXREG_IDX_OFFSET = 0;
        constexpr   int LASTGRPINDEXREG_IDX_RESET = 0x0;
        // Definitions for DPS16_BI::GROUPCACHEREG
        constexpr  XDB::REG_ADDR_TYPE GROUPCACHEREG = 0xd8;
        constexpr   XDB::REG_MASK_TYPE GROUPCACHEREG_DATA = 0x3fffffff;
        constexpr   int GROUPCACHEREG_DATA_OFFSET = 0;
        constexpr   int GROUPCACHEREG_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::CURRENTRANGE
        constexpr  XDB::REG_ADDR_TYPE CURRENTRANGE = 0xe0;
        constexpr   XDB::REG_MASK_TYPE CURRENTRANGE_DATA = 0xffffffff;
        constexpr   int CURRENTRANGE_DATA_OFFSET = 0;
        constexpr   int CURRENTRANGE_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::MESSFIFODATA
        constexpr  XDB::REG_ADDR_TYPE MESSFIFODATA = 0xe8;
        constexpr   XDB::REG_MASK_TYPE MESSFIFODATA_DATA = 0xffffffff;
        constexpr   int MESSFIFODATA_DATA_OFFSET = 0;
        constexpr   int MESSFIFODATA_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::MESSFIFOADD
        constexpr  XDB::REG_ADDR_TYPE MESSFIFOADD = 0xf0;
        constexpr   XDB::REG_MASK_TYPE MESSFIFOADD_DATA = 0xffffffff;
        constexpr   int MESSFIFOADD_DATA_OFFSET = 0;
        constexpr   int MESSFIFOADD_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::SYSTEMSUPPLYTEMPREG
        constexpr  XDB::REG_ADDR_TYPE SYSTEMSUPPLYTEMPREG = 0xf8;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D22 = 0x400000;
        constexpr   int SYSTEMSUPPLYTEMPREG_D22_OFFSET = 22;
        constexpr   int SYSTEMSUPPLYTEMPREG_D22_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D21 = 0x200000;
        constexpr   int SYSTEMSUPPLYTEMPREG_D21_OFFSET = 21;
        constexpr   int SYSTEMSUPPLYTEMPREG_D21_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D20 = 0x100000;
        constexpr   int SYSTEMSUPPLYTEMPREG_D20_OFFSET = 20;
        constexpr   int SYSTEMSUPPLYTEMPREG_D20_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D19 = 0x80000;
        constexpr   int SYSTEMSUPPLYTEMPREG_D19_OFFSET = 19;
        constexpr   int SYSTEMSUPPLYTEMPREG_D19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D18 = 0x40000;
        constexpr   int SYSTEMSUPPLYTEMPREG_D18_OFFSET = 18;
        constexpr   int SYSTEMSUPPLYTEMPREG_D18_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D17 = 0x20000;
        constexpr   int SYSTEMSUPPLYTEMPREG_D17_OFFSET = 17;
        constexpr   int SYSTEMSUPPLYTEMPREG_D17_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D16 = 0x10000;
        constexpr   int SYSTEMSUPPLYTEMPREG_D16_OFFSET = 16;
        constexpr   int SYSTEMSUPPLYTEMPREG_D16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D14 = 0x4000;
        constexpr   int SYSTEMSUPPLYTEMPREG_D14_OFFSET = 14;
        constexpr   int SYSTEMSUPPLYTEMPREG_D14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D13 = 0x2000;
        constexpr   int SYSTEMSUPPLYTEMPREG_D13_OFFSET = 13;
        constexpr   int SYSTEMSUPPLYTEMPREG_D13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D12 = 0x1000;
        constexpr   int SYSTEMSUPPLYTEMPREG_D12_OFFSET = 12;
        constexpr   int SYSTEMSUPPLYTEMPREG_D12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D7 = 0x80;
        constexpr   int SYSTEMSUPPLYTEMPREG_D7_OFFSET = 7;
        constexpr   int SYSTEMSUPPLYTEMPREG_D7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D6 = 0x40;
        constexpr   int SYSTEMSUPPLYTEMPREG_D6_OFFSET = 6;
        constexpr   int SYSTEMSUPPLYTEMPREG_D6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D5 = 0x20;
        constexpr   int SYSTEMSUPPLYTEMPREG_D5_OFFSET = 5;
        constexpr   int SYSTEMSUPPLYTEMPREG_D5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D4 = 0x10;
        constexpr   int SYSTEMSUPPLYTEMPREG_D4_OFFSET = 4;
        constexpr   int SYSTEMSUPPLYTEMPREG_D4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D3 = 0x8;
        constexpr   int SYSTEMSUPPLYTEMPREG_D3_OFFSET = 3;
        constexpr   int SYSTEMSUPPLYTEMPREG_D3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D2 = 0x4;
        constexpr   int SYSTEMSUPPLYTEMPREG_D2_OFFSET = 2;
        constexpr   int SYSTEMSUPPLYTEMPREG_D2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D1 = 0x2;
        constexpr   int SYSTEMSUPPLYTEMPREG_D1_OFFSET = 1;
        constexpr   int SYSTEMSUPPLYTEMPREG_D1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SYSTEMSUPPLYTEMPREG_D0 = 0x1;
        constexpr   int SYSTEMSUPPLYTEMPREG_D0_OFFSET = 0;
        constexpr   int SYSTEMSUPPLYTEMPREG_D0_RESET = 0x0;
        // Definitions for DPS16_BI::CMDWRITESERIALIZER
        constexpr  XDB::REG_ADDR_TYPE CMDWRITESERIALIZER = 0x100;
        constexpr   XDB::REG_MASK_TYPE CMDWRITESERIALIZER_DATA = 0xffffffff;
        constexpr   int CMDWRITESERIALIZER_DATA_OFFSET = 0;
        constexpr   int CMDWRITESERIALIZER_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::CMDREADSERIALIZER
        constexpr  XDB::REG_ADDR_TYPE CMDREADSERIALIZER = 0x200;
        constexpr   XDB::REG_MASK_TYPE CMDREADSERIALIZER_DATA = 0xffffffff;
        constexpr   int CMDREADSERIALIZER_DATA_OFFSET = 0;
        constexpr   int CMDREADSERIALIZER_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::CMDREADRESULTSERIALIZER
        constexpr  XDB::REG_ADDR_TYPE CMDREADRESULTSERIALIZER = 0x300;
        constexpr   XDB::REG_MASK_TYPE CMDREADRESULTSERIALIZER_DATA = 0xffffffff;
        constexpr   int CMDREADRESULTSERIALIZER_DATA_OFFSET = 0;
        constexpr   int CMDREADRESULTSERIALIZER_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::EEPROM
        constexpr  XDB::REG_ADDR_TYPE EEPROM = 0x40000;
        constexpr   XDB::REG_MASK_TYPE EEPROM_DATA = 0xffffffff;
        constexpr   int EEPROM_DATA_OFFSET = 0;
        constexpr   int EEPROM_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::STATICMEMADC
        constexpr  XDB::REG_ADDR_TYPE STATICMEMADC = 0x100000;
        constexpr   XDB::REG_MASK_TYPE STATICMEMADC_DATA = 0xffffffff;
        constexpr   int STATICMEMADC_DATA_OFFSET = 0;
        constexpr   int STATICMEMADC_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::STATICMEMGRPMEM
        constexpr  XDB::REG_ADDR_TYPE STATICMEMGRPMEM = 0x180000;
        constexpr   XDB::REG_MASK_TYPE STATICMEMGRPMEM_DATA = 0xffffffff;
        constexpr   int STATICMEMGRPMEM_DATA_OFFSET = 0;
        constexpr   int STATICMEMGRPMEM_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::STATICMEMSITEMEM
        constexpr  XDB::REG_ADDR_TYPE STATICMEMSITEMEM = 0x184000;
        constexpr   XDB::REG_MASK_TYPE STATICMEMSITEMEM_DATA = 0xffffffff;
        constexpr   int STATICMEMSITEMEM_DATA_OFFSET = 0;
        constexpr   int STATICMEMSITEMEM_DATA_RESET = 0x0;
        // Definitions for DPS16_BI::STATICMEMCMDSEQMEM
        constexpr  XDB::REG_ADDR_TYPE STATICMEMCMDSEQMEM = 0x1c0000;
        constexpr   XDB::REG_MASK_TYPE STATICMEMCMDSEQMEM_DATA = 0xffffffff;
        constexpr   int STATICMEMCMDSEQMEM_DATA_OFFSET = 0;
        constexpr   int STATICMEMCMDSEQMEM_DATA_RESET = 0x0;
        // End Module DPS16_BI
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DPS16_BI");
            // Module DPS16_BI
            myRegs.add(new XDB::RegisterInfo("ADCWRITEPTER", ADCWRITEPTER, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ARRAYREVREG", ARRAYREVREG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BUSCHECKREG", BUSCHECKREG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CMDREADRESULTSERIALIZER", CMDREADRESULTSERIALIZER, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CMDREADSERIALIZER", CMDREADSERIALIZER, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CMDREADSERIALIZER_DATA), static_cast<unsigned int>(CMDREADSERIALIZER_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMDWRITEPTERREG", CMDWRITEPTERREG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CMDWRITESERIALIZER", CMDWRITESERIALIZER, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CMDWRITESERIALIZER_DATA), static_cast<unsigned int>(CMDWRITESERIALIZER_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CURCONFIGREG", CURCONFIGREG, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("CURRELEMENTREG", CURRELEMENTREG, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CURRENTRANGE", CURRENTRANGE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CURRSITEENABLEREG", CURRSITEENABLEREG, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("EEPROM", EEPROM, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("GROUPCACHEREG", GROUPCACHEREG, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("HOSTDATASIZE", HOSTDATASIZE, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HOSTDATASIZE_SIZE), static_cast<unsigned int>(HOSTDATASIZE_SIZE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IICDATAREG", IICDATAREG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IICSTATES", IICSTATES, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LASTCRCERRREG", LASTCRCERRREG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LASTGRPINDEXREG", LASTGRPINDEXREG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MASTERCTRLREG", MASTERCTRLREG, 0, 0x307fb));
            myRegs.add(new XDB::RegisterInfo("MASTERHOSTDATABASEADDRESSREG", MASTERHOSTDATABASEADDRESSREG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MASTERHOSTMESSAGEBASEHIGHREG", MASTERHOSTMESSAGEBASEHIGHREG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MASTERSEQUENSTATEREADBACKREG", MASTERSEQUENSTATEREADBACKREG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MEMORYTOBUSPTERREADBACKREG", MEMORYTOBUSPTERREADBACKREG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MESSAGECOUNTREG", MESSAGECOUNTREG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MESSFIFOADD", MESSFIFOADD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MESSFIFODATA", MESSFIFODATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("READPTERREG", READPTERREG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RESETSTATUSREG", RESETSTATUSREG, 0, 0x77),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RESETSTATUSREG_D4), static_cast<unsigned int>(RESETSTATUSREG_D4), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEQUENCERREADBACKREG", SEQUENCERREADBACKREG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SHADOWREG", SHADOWREG, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("STATICMEMADC", STATICMEMADC, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("STATICMEMCMDSEQMEM", STATICMEMCMDSEQMEM, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("STATICMEMGRPMEM", STATICMEMGRPMEM, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("STATICMEMSITEMEM", STATICMEMSITEMEM, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SYSTEMSUPPLYTEMPREG", SYSTEMSUPPLYTEMPREG, 0, 0x707000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SYSTEMSUPPLYTEMPREG_D22), static_cast<unsigned int>(SYSTEMSUPPLYTEMPREG_D22),
                           "W", static_cast<unsigned int>(SYSTEMSUPPLYTEMPREG_D21), static_cast<unsigned int>(SYSTEMSUPPLYTEMPREG_D21),
                           "W", static_cast<unsigned int>(SYSTEMSUPPLYTEMPREG_D14), static_cast<unsigned int>(SYSTEMSUPPLYTEMPREG_D14),
                           "W", static_cast<unsigned int>(SYSTEMSUPPLYTEMPREG_D13), static_cast<unsigned int>(SYSTEMSUPPLYTEMPREG_D13),
                           "W", static_cast<unsigned int>(SYSTEMSUPPLYTEMPREG_D12), static_cast<unsigned int>(SYSTEMSUPPLYTEMPREG_D12), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TRIGSRCOUTPUTSELECTREG", TRIGSRCOUTPUTSELECTREG, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End DPS16_BI

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        DPS16_BI::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace DMD
  } // namespace DMD_DPS16
} // namespace LTXC

#endif   // end of file
