#pragma once
/*! @file
 *
 *  Manually created SV3D register table.
 *  from SV3D_02 CommandInterface 
 *   Rev1.2 2016/11/08
*/

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace HELIOS {
	namespace SV3D {

    // Software register used for setting usage model
      const LTXC::XDB::REG_ADDR_TYPE REG_USE_MODEL_DIGITAL      = 0x001;
      const LTXC::XDB::REG_ADDR_TYPE REG_USE_MODEL_SERDES       = 0x002;

    // Global register section (0x01xx)
      const LTXC::XDB::REG_ADDR_TYPE GBL_STAT      = 0x0102;
      const LTXC::XDB::REG_ADDR_TYPE GBL_STAT_EMSK = 0x0104;
      const LTXC::XDB::REG_ADDR_TYPE GBL_STAT_CLR  = 0x0106;
      const LTXC::XDB::REG_ADDR_TYPE GBL_TEMP      = 0x0110;
      const LTXC::XDB::REG_ADDR_TYPE GBL_DELAY     = 0x0120;
      const LTXC::XDB::REG_ADDR_TYPE GBL_UNDERFLW  = 0x0144;
      const LTXC::XDB::REG_ADDR_TYPE GBL_TX_FANOUT = 0x0146;
      const LTXC::XDB::REG_ADDR_TYPE GBL_PTI_STAT  = 0x01C0;
      const LTXC::XDB::REG_ADDR_TYPE GBL_PTI_LEN   = 0x01C4;
      const LTXC::XDB::REG_ADDR_TYPE GBL_PTI_START = 0x01C6;
      const LTXC::XDB::REG_ADDR_TYPE GBL_PTI_RST   = 0x01C8;

    // Config register section (0x02xx)
      const LTXC::XDB::REG_ADDR_TYPE CFG_REVID     = 0x0202;
      const LTXC::XDB::REG_ADDR_TYPE CFG_MOD_REV   = 0x0206;
      const LTXC::XDB::REG_ADDR_TYPE CFG_PERS_ID   = 0x0208;
      const LTXC::XDB::REG_ADDR_TYPE CFG_CAL_VER   = 0x0209;
      const LTXC::XDB::REG_ADDR_TYPE CFG_SER_NUM   = 0x020e;
      const LTXC::XDB::REG_ADDR_TYPE CFG_TARGT_MSK = 0x0232;
      const LTXC::XDB::REG_ADDR_TYPE CFG_SOFT_RST  = 0x02f0;
      const LTXC::XDB::REG_ADDR_TYPE CFG_RST_DFLT  = 0x02fe;

    // Pattern source register section (0x03xx)
      const LTXC::XDB::REG_ADDR_TYPE PAT_START_CND = 0x0304;
      const LTXC::XDB::REG_ADDR_TYPE PAT_STOP      = 0x0306;
      const LTXC::XDB::REG_ADDR_TYPE PAT_START_TRG = 0x0307;
      const LTXC::XDB::REG_ADDR_TYPE PAT_ISSTR_CND = 0x0308;
      const LTXC::XDB::REG_ADDR_TYPE PAT_DATA_MEM  = 0x0310;
      const LTXC::XDB::REG_ADDR_TYPE PAT_DATA_LEN  = 0x0311;
      const LTXC::XDB::REG_ADDR_TYPE PAT_DATA_ALOC = 0x0314;
      const LTXC::XDB::REG_ADDR_TYPE PAT_DATA_CLR  = 0x0316;
      const LTXC::XDB::REG_ADDR_TYPE PAT_SEQ_MEM   = 0x0320;
      const LTXC::XDB::REG_ADDR_TYPE PAT_SEQ_LEN   = 0x0321;
      const LTXC::XDB::REG_ADDR_TYPE PAT_PRBS_TX   = 0x0330;
      const LTXC::XDB::REG_ADDR_TYPE PAT_PRBS_RX   = 0x0332;
      const LTXC::XDB::REG_ADDR_TYPE PAT_TXDIS_SEL = 0x0334;
      const LTXC::XDB::REG_ADDR_TYPE PAT_TXCTL_MOD = 0x0336;
      const LTXC::XDB::REG_ADDR_TYPE PAT_ISFRC_TRG = 0x0338;
      const LTXC::XDB::REG_ADDR_TYPE PAT_RDAT_MEM  = 0x0360;
      const LTXC::XDB::REG_ADDR_TYPE PAT_RDAT_LEN  = 0x0362;
      const LTXC::XDB::REG_ADDR_TYPE PAT_RDAT_ALOC = 0x0364;
      const LTXC::XDB::REG_ADDR_TYPE PAT_RDAT_CLR  = 0x0366;
      const LTXC::XDB::REG_ADDR_TYPE PAT_PTI_MEM   = 0x0370;

    // Rx config register section (0x04xx)
      const LTXC::XDB::REG_ADDR_TYPE RX_POL_INV    = 0x0402;
      const LTXC::XDB::REG_ADDR_TYPE RX_CMP_THRESV = 0x0410;
      const LTXC::XDB::REG_ADDR_TYPE RX_CDR_PATH   = 0x0432;
      const LTXC::XDB::REG_ADDR_TYPE RX_CDR_STAT   = 0x0434;
      const LTXC::XDB::REG_ADDR_TYPE RX_REFCLK_SRC = 0x043c;
      const LTXC::XDB::REG_ADDR_TYPE RX_CORCLK_SRC = 0x043f;
      const LTXC::XDB::REG_ADDR_TYPE RX_PHS_DELAY  = 0x0440;
      const LTXC::XDB::REG_ADDR_TYPE RX_PHS_DINC   = 0x0444;
      const LTXC::XDB::REG_ADDR_TYPE RX_FIFO_RST   = 0x0452;
      const LTXC::XDB::REG_ADDR_TYPE RX_PHS_STEP   = 0x0454;
      const LTXC::XDB::REG_ADDR_TYPE RX_EQ_DCGAIN  = 0x0456;
      const LTXC::XDB::REG_ADDR_TYPE RX_EQ_CTRL    = 0x0458;
      const LTXC::XDB::REG_ADDR_TYPE RX_BWDTH_CTRL = 0x0460;
      const LTXC::XDB::REG_ADDR_TYPE RX_CLKMON     = 0x0462;

    // Tx config register section (0x05xx)
      const LTXC::XDB::REG_ADDR_TYPE TX_POL_INV    = 0x0502;
      const LTXC::XDB::REG_ADDR_TYPE TX_PAT_SELCT  = 0x0504;
      const LTXC::XDB::REG_ADDR_TYPE TX_ISEQ_SELCT = 0x0506;
      const LTXC::XDB::REG_ADDR_TYPE TX_VSWING     = 0x0510;
      const LTXC::XDB::REG_ADDR_TYPE TX_PREEMPH    = 0x0536;
      const LTXC::XDB::REG_ADDR_TYPE TX_REFCLK_SRC = 0x053c;
      const LTXC::XDB::REG_ADDR_TYPE TX_FIN_DELAY  = 0x0550;
      const LTXC::XDB::REG_ADDR_TYPE TX_FIN_CALMEM = 0x0551;
      const LTXC::XDB::REG_ADDR_TYPE TX_CRS_DELAY  = 0x0552;
      const LTXC::XDB::REG_ADDR_TYPE TX_CRS_CALMEM = 0x0553;
      const LTXC::XDB::REG_ADDR_TYPE TX_JT_AMP     = 0x0560;
      const LTXC::XDB::REG_ADDR_TYPE TX_JT_FREQ    = 0x0562;
      const LTXC::XDB::REG_ADDR_TYPE TX_JT_RAND    = 0x0564;
      const LTXC::XDB::REG_ADDR_TYPE TX_JT_START   = 0x0566;
      const LTXC::XDB::REG_ADDR_TYPE TX_JT_STOP    = 0x0568;
      const LTXC::XDB::REG_ADDR_TYPE TX_DCYC_DIST  = 0x0570;
      const LTXC::XDB::REG_ADDR_TYPE TX_PAT_STAT   = 0x0582;
      const LTXC::XDB::REG_ADDR_TYPE TX_FORCE_ZERO = 0x0584;
      const LTXC::XDB::REG_ADDR_TYPE JT_OFFSET     = 0x0591; // jitter offset
      const LTXC::XDB::REG_ADDR_TYPE JT_SLOPE      = 0x0593; // jitter gain
      const LTXC::XDB::REG_ADDR_TYPE JT_SQUARE     = 0x0595; // jitter 2nd order
      const LTXC::XDB::REG_ADDR_TYPE JT_CUBIC      = 0x0597; // jitter 3rd order

    // BERT config register section (0x06xx)
      const LTXC::XDB::REG_ADDR_TYPE BRT_PAT_SELCT = 0x0604;
      const LTXC::XDB::REG_ADDR_TYPE BRT_MASK      = 0x0606;
      const LTXC::XDB::REG_ADDR_TYPE BRT_CMP_MODE  = 0x0608;
      const LTXC::XDB::REG_ADDR_TYPE BRT_CNT_MODE  = 0x0610;
      const LTXC::XDB::REG_ADDR_TYPE BRT_SST_DUR   = 0x0612;
      const LTXC::XDB::REG_ADDR_TYPE BRT_SYNC_STRT = 0x0620;
      const LTXC::XDB::REG_ADDR_TYPE BRT_SYNC_RSLT = 0x0622;
      const LTXC::XDB::REG_ADDR_TYPE BRT_SYNC_ETHS = 0x0624;
      const LTXC::XDB::REG_ADDR_TYPE BRT_START     = 0x0630;
      const LTXC::XDB::REG_ADDR_TYPE BRT_ERRCNT    = 0x0632;
      const LTXC::XDB::REG_ADDR_TYPE BRT_FER_BCNT  = 0x0634;
      const LTXC::XDB::REG_ADDR_TYPE BRT_RCV_BCNT  = 0x0636;
      const LTXC::XDB::REG_ADDR_TYPE BRT_OVF_BCNT  = 0x0638;
      const LTXC::XDB::REG_ADDR_TYPE BRT_STOP      = 0x063a;
      const LTXC::XDB::REG_ADDR_TYPE STB_SYNC_STRT = 0x0640;
      const LTXC::XDB::REG_ADDR_TYPE STB_SYNC_RSLT = 0x0642;
      const LTXC::XDB::REG_ADDR_TYPE BRT_SYNC_OFFS = 0x0643;
      const LTXC::XDB::REG_ADDR_TYPE SCN_SYNC_STRT = 0x0650;
      const LTXC::XDB::REG_ADDR_TYPE SCN_SYNC_RSLT = 0x0652;
      const LTXC::XDB::REG_ADDR_TYPE BRT_SCN_RST   = 0x0654;
      const LTXC::XDB::REG_ADDR_TYPE BRT_SCN_LEN   = 0x0656;
      const LTXC::XDB::REG_ADDR_TYPE ANACAP_START  = 0x0660;
      const LTXC::XDB::REG_ADDR_TYPE ANACAP_RSLT   = 0x0662;
      const LTXC::XDB::REG_ADDR_TYPE ANACAP_RD_RST = 0x0664;
      const LTXC::XDB::REG_ADDR_TYPE BRT_BIT_POS   = 0x0678;
      const LTXC::XDB::REG_ADDR_TYPE BRT_VSCN_STRT = 0x0680;
      const LTXC::XDB::REG_ADDR_TYPE BRT_VSCN_RSLT = 0x0682;
      const LTXC::XDB::REG_ADDR_TYPE BRT_VSCN_RRST = 0x0684;
      const LTXC::XDB::REG_ADDR_TYPE BRT_VSCN_LEN  = 0x0686;

    // UserFlag register section (0x07xx)
      const LTXC::XDB::REG_ADDR_TYPE UFLG_WR_LED   = 0x0730;
      const LTXC::XDB::REG_ADDR_TYPE UFLG_STATE    = 0x0732;

    // Clock config register section (0x08xx)
      const LTXC::XDB::REG_ADDR_TYPE CLK_REF_SRC   = 0x0810;
      const LTXC::XDB::REG_ADDR_TYPE CLK_REF_FREQ  = 0x0812;
      const LTXC::XDB::REG_ADDR_TYPE CLK_SSC_ENAB  = 0x0822;
      const LTXC::XDB::REG_ADDR_TYPE CLK_SSC_FREQ  = 0x0824;
      const LTXC::XDB::REG_ADDR_TYPE CLK_SSC_DOWN  = 0x0826;
      const LTXC::XDB::REG_ADDR_TYPE SYS_DATA_RATE = 0x0830;
      const LTXC::XDB::REG_ADDR_TYPE DATA_RATE_RD  = 0x0831;
      const LTXC::XDB::REG_ADDR_TYPE PAT_RATIO_RD  = 0x0840;
      const LTXC::XDB::REG_ADDR_TYPE RX_RATIO_RD   = 0x0841;
      const LTXC::XDB::REG_ADDR_TYPE CLK_CMT_CHG   = 0x0880;
      const LTXC::XDB::REG_ADDR_TYPE SYS_SPEED_GRD = 0x0894;

    // Calibration register section (0x09xx)
      const LTXC::XDB::REG_ADDR_TYPE MAX_DATA_RATE = 0x0926;
      const LTXC::XDB::REG_ADDR_TYPE CAL_PATMEM_SZ = 0x0950;
      const LTXC::XDB::REG_ADDR_TYPE CAL_RXMEM_SZ  = 0x0952;
      const LTXC::XDB::REG_ADDR_TYPE TX_AMP_STATE  = 0x0956;

    // Scripting register section (0x0Bxx)
      const LTXC::XDB::REG_ADDR_TYPE SCR_REC_STRT  = 0x0b02;
      const LTXC::XDB::REG_ADDR_TYPE SCR_REC_STOP  = 0x0b04;
      const LTXC::XDB::REG_ADDR_TYPE SCR_EXEC      = 0x0b10;
      const LTXC::XDB::REG_ADDR_TYPE SCR_STAT      = 0x0b12;
      const LTXC::XDB::REG_ADDR_TYPE SCR_RSLT_BUF  = 0x0b20;
      const LTXC::XDB::REG_ADDR_TYPE SCR_RSLT_LEN  = 0x0b21;
      const LTXC::XDB::REG_ADDR_TYPE SCR_RSLT_CLR  = 0x0b22;
      const LTXC::XDB::REG_ADDR_TYPE SCR_RDBK      = 0x0b30;
      const LTXC::XDB::REG_ADDR_TYPE SCR_RD_LEN    = 0x0b31;

    // Diagnostic register section (0xfexx)
      const LTXC::XDB::REG_ADDR_TYPE DCV_LPBK_EN   = 0xfe20;
      const LTXC::XDB::REG_ADDR_TYPE DCV_DCAP_TARG = 0xfe22;
      const LTXC::XDB::REG_ADDR_TYPE DCV_DCAP_STRT = 0xfe24;
      const LTXC::XDB::REG_ADDR_TYPE DCV_DCAP_MEM  = 0xfe26;
      const LTXC::XDB::REG_ADDR_TYPE DCV_DCAP_STAT = 0xfe27;
      const LTXC::XDB::REG_ADDR_TYPE DCV_DCAP_STOP = 0xfe28;
      const LTXC::XDB::REG_ADDR_TYPE DCV_HSTAT     = 0xfe32;
      const LTXC::XDB::REG_ADDR_TYPE DCV_HSTAT_MSK = 0xfe34;
      const LTXC::XDB::REG_ADDR_TYPE DCV_HSTAT_CLR = 0xfe36;

#ifdef INSTALL_REGTABLE
	  void	installRegTable(LTXC::XDB::RegisterTable *tbl) {
		  LTXC::XDB::RegisterTable &myRegs = tbl->addLevel("SV3D_SERDES");
          myRegs.add(new LTXC::XDB::RegisterInfo("GBL_STAT",      GBL_STAT     , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("GBL_STAT_EMSK", GBL_STAT_EMSK, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("GBL_STAT_CLR",  GBL_STAT_CLR , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("GBL_TEMP",      GBL_TEMP     , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("GBL_DELAY",     GBL_DELAY    , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("GBL_UNDERFLW",  GBL_UNDERFLW , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("GBL_TX_FANOUT", GBL_TX_FANOUT, 0, 0xfL));
          myRegs.add(new LTXC::XDB::RegisterInfo("GBL_PTI_STAT",  GBL_PTI_STAT,  0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("GBL_PTI_LEN",   GBL_PTI_LEN,   0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("GBL_PTI_START", GBL_PTI_START, 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("GBL_PTI_RST",   GBL_PTI_RST,   0, 0));

          myRegs.add(new LTXC::XDB::RegisterInfo("CFG_REVID",     CFG_REVID    , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("CFG_MOD_REV",   CFG_MOD_REV  , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("CFG_PERS_ID",   CFG_PERS_ID  , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("CFG_CAL_VER",   CFG_CAL_VER  , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("CFG_SER_NUM",   CFG_SER_NUM  , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("CFG_TARGT_MSK", CFG_TARGT_MSK, 0, 0xffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("CFG_SOFT_RST",  CFG_SOFT_RST , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("CFG_RST_DFLT",  CFG_RST_DFLT , 0, 0xffffffffL));

          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_START_CND", PAT_START_CND, "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_STOP",      PAT_STOP     , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_START_TRG", PAT_START_TRG, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_ISSTR_CND", PAT_ISSTR_CND, 0, 0xff));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_DATA_MEM",  PAT_DATA_MEM , 0, 0xffffffffL),
					 new LTXC::XDB::MemHydrant(32768,PAT_DATA_LEN,0x7fff)); // No ptr mask, 
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_DATA_LEN",  PAT_DATA_LEN , 0, 0xffff));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_DATA_ALOC", PAT_DATA_ALOC, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_DATA_CLR",  PAT_DATA_CLR , 0, 0)); // Write only.
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_SEQ_MEM",   PAT_SEQ_MEM  , 0, 0xffffffffL),
					 new LTXC::XDB::MemHydrant(1024,PAT_SEQ_LEN,0xfff)); // No ptr mask, 
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_SEQ_LEN",   PAT_SEQ_LEN  , 0, 0xfff));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_PRBS_TX",   PAT_PRBS_TX  , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_PRBS_RX",   PAT_PRBS_RX  , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_TXDIS_SEL", PAT_TXDIS_SEL, 0, 0xff));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_TXCTL_MOD", PAT_TXCTL_MOD, 0, 0xff));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_ISFRC_TRG", PAT_ISFRC_TRG, 0, 0)); // Write only.
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_RDAT_MEM",  PAT_RDAT_MEM , 0, 0xffffffffL),
					 new LTXC::XDB::MemHydrant(32768,PAT_RDAT_LEN,0x7fff)); // No ptr mask, 
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_RDAT_LEN",  PAT_RDAT_LEN , 0, 0xffff));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_RDAT_ALOC", PAT_RDAT_ALOC, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_RDAT_CLR",  PAT_RDAT_CLR , 0, 0)); // Write only.
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_PTI_MEM",   PAT_PTI_MEM , 0, 0)); 

          myRegs.add(new LTXC::XDB::RegisterInfo("RX_POL_INV",    RX_POL_INV   , "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_CMP_THRESV", RX_CMP_THRESV, "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_CDR_PATH",   RX_CDR_PATH  , "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_CDR_STAT",   RX_CDR_STAT  , 0, 0xffff));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_REFCLK_SRC", RX_REFCLK_SRC, "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_CORCLK_SRC", RX_CORCLK_SRC, "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_PHS_DELAY",  RX_PHS_DELAY , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_PHS_DINC",   RX_PHS_DINC  , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_FIFO_RST",   RX_FIFO_RST  , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_PHS_STEP",   RX_PHS_STEP  , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_EQ_DCGAIN",  RX_EQ_DCGAIN , "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_EQ_CTRL",    RX_EQ_CTRL   , "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_BWDTH_CTRL", RX_BWDTH_CTRL, "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_CLKMON",     RX_CLKMON    , "0-15", 0xffL));

          myRegs.add(new LTXC::XDB::RegisterInfo("TX_POL_INV",    TX_POL_INV   , "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_PAT_SELCT",  TX_PAT_SELCT , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_ISEQ_SELCT", TX_ISEQ_SELCT, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_VSWING",     TX_VSWING    , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_PREEMPH",    TX_PREEMPH   , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_REFCLK_SRC", TX_REFCLK_SRC, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_FIN_DELAY",  TX_FIN_DELAY , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_FIN_CALMEM", TX_FIN_CALMEM, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_CRS_DELAY",  TX_CRS_DELAY , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_CRS_CALMEM", TX_CRS_CALMEM, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_JT_AMP",     TX_JT_AMP    , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_JT_FREQ",    TX_JT_FREQ   , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_JT_RAND",    TX_JT_RAND   , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_JT_START",   TX_JT_START  , "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_JT_STOP",    TX_JT_STOP   , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_DCYC_DIST",  TX_DCYC_DIST , "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_PAT_STAT",   TX_PAT_STAT  , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_FORCE_ZERO", TX_FORCE_ZERO, 0, 0xffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("JT_OFFSET",     JT_OFFSET    , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("JT_SLOPE",      JT_SLOPE     , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("JT_SQUARE",     JT_SQUARE    , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("JT_CUBIC",      JT_CUBIC     , 0, 0xffffffffL));

          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_PAT_SELCT", BRT_PAT_SELCT, "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_MASK",      BRT_MASK     , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_CMP_MODE",  BRT_CMP_MODE , "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_CNT_MODE",  BRT_CNT_MODE , "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_SST_DUR",   BRT_SST_DUR  , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_SYNC_STRT", BRT_SYNC_STRT, "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_SYNC_RSLT", BRT_SYNC_RSLT, 0,  0xffff));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_SYNC_ETHS", BRT_SYNC_ETHS, "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_START",     BRT_START    , "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_ERRCNT",    BRT_ERRCNT   , "0-15", 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_FER_BCNT",  BRT_FER_BCNT , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_RCV_BCNT",  BRT_RCV_BCNT , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_OVF_BCNT",  BRT_OVF_BCNT , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_STOP",      BRT_STOP     , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("STB_SYNC_STRT", STB_SYNC_STRT, "0-15", 0xffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("STB_SYNC_RSLT", STB_SYNC_RSLT, 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_SYNC_OFFS", BRT_SYNC_OFFS, "0-15", 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("SCN_SYNC_STRT", SCN_SYNC_STRT, "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("SCN_SYNC_RSLT", SCN_SYNC_RSLT, "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_SCN_RST",   BRT_SCN_RST  , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_SCN_LEN",   BRT_SCN_LEN  , "0-15", 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("ANACAP_START",  ANACAP_START , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("ANACAP_RSLT",   ANACAP_RSLT  , "0-15", 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("ANACAP_RD_RST", ANACAP_RD_RST, "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_BIT_POS",   BRT_BIT_POS  , "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_VSCN_STRT", BRT_VSCN_STRT, 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_VSCN_RSLT", BRT_VSCN_RSLT, 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_VSCN_RRST", BRT_VSCN_RRST, 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("BRT_VSCN_LEN",  BRT_VSCN_LEN , "0-15", 0));

          myRegs.add(new LTXC::XDB::RegisterInfo("UFLG_WR_LED",   UFLG_WR_LED  , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("UFLG_STATE",    UFLG_STATE   , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("CLK_REF_SRC",   CLK_REF_SRC  , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("CLK_REF_FREQ",  CLK_REF_FREQ , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("CLK_SSC_ENAB",  CLK_SSC_ENAB , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("CLK_SSC_FREQ",  CLK_SSC_FREQ , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("CLK_SSC_DOWN",  CLK_SSC_DOWN , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("SYS_DATA_RATE", SYS_DATA_RATE, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("DATA_RATE_RD",  DATA_RATE_RD,  0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("PAT_RATIO_RD",  PAT_RATIO_RD,  0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("RX_RATIO_RD",   RX_RATIO_RD  , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("CLK_CMT_CHG",   CLK_CMT_CHG  , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("SYS_SPEED_GRD", SYS_SPEED_GRD, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("MAX_DATA_RATE", MAX_DATA_RATE, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("CAL_PATMEM_SZ", CAL_PATMEM_SZ, 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("CAL_RXMEM_SZ",  CAL_RXMEM_SZ,  0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("TX_AMP_STATE",  TX_AMP_STATE,  "0-15", 0xfL));

          myRegs.add(new LTXC::XDB::RegisterInfo("SCR_REC_STRT",  SCR_REC_STRT , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("SCR_REC_STOP",  SCR_REC_STOP , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("SCR_EXEC",      SCR_EXEC     , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("SCR_STAT",      SCR_STAT     , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("SCR_RSLT_BUF",  SCR_RSLT_BUF , "0-15", 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("SCR_RSLT_LEN",  SCR_RSLT_LEN , "0-15", 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("SCR_RSLT_CLR",  SCR_RSLT_CLR , "0-15", 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("SCR_RDBK",      SCR_RDBK     , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("SCR_RD_LEN",    SCR_RD_LEN   , 0, 0));

          myRegs.add(new LTXC::XDB::RegisterInfo("DCV_LPBK_EN",   DCV_LPBK_EN  , 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("DCV_DCAP_TARG", DCV_DCAP_TARG, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("DCV_DCAP_STRT", DCV_DCAP_STRT, "0-15", 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("DCV_DCAP_MEM",  DCV_DCAP_MEM , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("DCV_DCAP_STAT", DCV_DCAP_STAT, 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("DCV_DCAP_STOP", DCV_DCAP_STOP, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("DCV_HSTAT",     DCV_HSTAT    , 0, 0));
          myRegs.add(new LTXC::XDB::RegisterInfo("DCV_HSTAT_MSK", DCV_HSTAT_MSK, 0, 0xffffffffL));
          myRegs.add(new LTXC::XDB::RegisterInfo("DCV_HSTAT_CLR", DCV_HSTAT_CLR, 0, 0));
		  return;
	  }
#endif // INSTALL_REGTABLE
	} // End SV3D_SERDES
  } // End HELIOS
} // End LTXC
