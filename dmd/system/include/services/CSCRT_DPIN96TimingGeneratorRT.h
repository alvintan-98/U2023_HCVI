/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN96TimingGeneratorRT - low level RT library functions.
 *
 *  @author Gary L. Schaps
 *  @version 7Jan05
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   8/10/04	0.1		gschaps		created	
 *
 *  **********************************************************************
 */
#ifndef CSCRT_DPIN96TimingGeneratorRT_H
#define CSCRT_DPIN96TimingGeneratorRT_H

#include <memory>
#include <string>
#include <bitset>
#include <iostream>
#include <map>

#include "CInstrumentType.h"
#include <set>
#include <vector>
#include "CSCRT_DPIN96HistoryRamRT.h"
#include "CDPIN96NvmStructs.h"
#include <sstream>                      // ostream
#include <iosfwd>                       // stream classes
#include <iomanip>                      // stream manipulators
#include <time.h>
#include <fstream>                      // ofstream, ifsream
#include "Dpin96AcCalReader.h"    // for ac calibration

#include "BPMInterface.h"

//#include "CSCFormatLogic.h"    
//#include "CSCFormatLogicRAM.h" 


class CSCRT_DPIN96MiscServicesRT;
class CSCRT_DPIN96VirtualPinmapRT;

#define DRV_EXP_CAL_INIT_VAL	0x80

#define READ_NUM        10
#define STABLE_NUM      7
#define INC_DLY         1       /* USE ONLY GATES (1 Gate_delay~=(100..164) ps) - DON'T CHANGE !!! */
#define TRY_NUM         (3000/(INC_DLY*100))    /* must be great than (2.5ns/(INC_DLY*100ps)) */

#define _read_FF()              m_pReaderWriter->K2read(OMNI0, R_TG_CLK10_2P5_CAL_RDBK)

//#if 0
//##ModelId=418ACA3A00AE
#define L	0
#define H	(unsigned)1
#define AD_M 2
#define AD_N 3
#define DG_M 4
#define DG_N 5
#define DG_O 6
#define DG_P 7
#define LV_M 8
#define LV_N 9
#define LV_O 10
#define LV_P 11
#define SRC1 12
#define SRC2 13
#define FMUX 14 /*use same cycle fail as data for format */
#define PREV 15 /*use previous cycle data to format current cycle*/

/* invert data listed above */
#define INV_ 0x10
#define LC_INV_ 0x1

/*effect data listed above to a particular data mux, use as shift count into */
/*  logic ram 0 */
#define DD_	0
#define MSC_	5
#define HZ_	10
#define HC_	15
#define LC_	20

/*effect above data to a particular data mux, use as shift count into */
/* logic ram 1 */
#define OW_	1
#define CW_	(OW_+5)
#define FF_	(CW_+5)
#define IGNF_ (FF_+5)
#define SCAL_ (IGNF_+5)
#define FMX_	(SCAL_+5)
#define DE_	31
//#endif

#define FMT_LGC_ENTERIES 64
#define FMT_LGC_INDX_MASK 0x3f

#define DEF_VAL_MUX_MODE          0   /* default value to set ch to NORMAL mode */

#define RtTgGetTsetReg(T) ((T==T1)?R_TG_TS_RAM_A:(T==T2)?R_TG_TS_RAM_B:((T==T3)?R_TG_TS_RAM_C:((T==T4)?R_TG_TS_RAM_D:R_SYS_DUMMY)))
#define RtTgGetFsetReg(T) ((T==T1)?R_TG_FS_RAM_A:(T==T2)?R_TG_FS_RAM_B:((T==T3)?R_TG_FS_RAM_C:((T==T4)?R_TG_FS_RAM_D:R_SYS_DUMMY)))

#define lMin(a,b) ((a>b)?b:a)
#define lMax(a,b) ((b>a)?b:a)



class DPIN96TimingGeneratorRT : public DPIN96MiscServicesRT {

    public:

   //##ModelId=418ACA3A0112
    typedef int             STATUS;

   //##ModelId=418ACA3A013B
    typedef struct {
        int fmt_lgc_mem_indx;
        csc::UINT32 fmt_lgc0;
        csc::UINT32 fmt_lgc1;
        const char* fmt_nmemonic;
        const char* fmt_desc;
    }FmtLgcData;

   //##ModelId=418ACA3A016C
    typedef struct {
        int short val:15;
        WORD valid:1;
    } CalTlsbTime;

    // methods
    //##ModelId=418ACA3D024D
   DPIN96TimingGeneratorRT(
        LTXC::Core::InstrumentInfo const * instInfo,
        DPIN96ReaderWriterRT* pReaderWriter,
        DPIN96HistoryRamRT* pHistoryRam,
        DPIN96VirtualPinmapRT* pVPRT);

   //##ModelId=418ACA3D026B
    ~DPIN96TimingGeneratorRT();

   //##ModelId=418ACA3D026C
    STATUS tg_init( CSC::DMD::VenusDieId venusType, CSC::Services::eBpmType bpmType );


   //##ModelId=418ACA3D0281
    void init_cal_ram( CSC::DMD::VenusDieId venusType );


   //##ModelId=418ACA3D028A
    void reset_per_osc();
   //##ModelId=418ACA3D028B
    STATUS tg_init_fs_ts_value_ram();
   //##ModelId=418ACA3D0293
    void tg_init_fmt_logic_rams();

    void tg_setFormatLogic(csc::UINT32* vplist, 
                                 int offset, 
                                 fmtLgcMem& ram0,
				 fmtLgcMem& ram1);
#if 0
  //hcai Jan, 2006 EventBasedTranslation
  void tg_init_fmt_logic_rams_new();
  void get_Fmt_Logic_RAM_Entry(csc::UINT32 fmt, 
                               csc::UINT32& ram0,
                               csc::UINT32& ram1);
  
  void write_Fmt_Logic_RAM();
  //void init_Fmt_Logic_RAM_Content();
#endif
   //##ModelId=418ACA3D029D
    void tg_reset_fifos();
   //##ModelId=418ACA3D02A7
    void tg_init_misc();
   //##ModelId=418ACA3D02A8
    void tg_init_ss();
   //##ModelId=418ACA3D02A9
    STATUS tg_init_period_mem();
   //##ModelId=418ACA3D02AA
    void set_sf_pf_anc(CSC::Services::eBpmType bpmType);
   //##ModelId=418ACA3D02B1
    void init_CALRAM_TDR_structures( CSC::DMD::VenusDieId venusType );
    // 32_to_64_porting
   //##ModelId=418ACA3D02B2
    STATUS tg_set_chan_ena_dis_edge(csc::UINT32* vplist, RtTgEnaDis* enaDisFlag);
    // 32_to_64_porting
   //##ModelId=418ACA3D02C5
    STATUS tg_set_t1(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3D02E3
    STATUS tg_get_t1(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3D0301
    STATUS tg_set_t2(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3D031F
    STATUS tg_get_t2(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3D0334
    STATUS tg_set_t3(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3D0351
    STATUS tg_get_t3(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3D036F
    STATUS tg_set_t4(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3D038D
    STATUS tg_get_t4(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3D03A1
    STATUS tg_set_get_Tn(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal, RtTgEdge tn, int read);
   //##ModelId=418ACA3D03D4
    int invalidTn(RtTgEdge tn); 
    // 32_to_64_porting
   //##ModelId=418ACA3D03DE
    STATUS tg_set_period(csc::UINT32 section, csc::UINT32 per_mem_addr, csc::UINT32 period); 
   //##ModelId=418ACA3E000B
    STATUS tg_get_period(csc::UINT32 omni, csc::UINT32 per_mem_addr, csc::UINT32 *periodp);
    // 32_to_64_porting
   //##ModelId=418ACA3E0028
    STATUS tg_set_get_period(csc::UINT32 omni, csc::UINT32 eset_addr, csc::UINT32 *period, int read);
    // 32_to_64_porting
    // set period by raw value
    STATUS tg_set_period(csc::UINT32 section, csc::UINT32 per_mem_addr, double period);
    // get period by raw value
    STATUS tg_get_period(csc::UINT32 omni, csc::UINT32 per_mem_addr, double *periodp);
    // 32_to_64_porting
    // set/get period by raw value
    STATUS tg_set_get_period(csc::UINT32 omni, csc::UINT32 eset_addr, double *period, int read);

    // 32_to_64_porting
   //##ModelId=418ACA3E014B
    STATUS tg_set_get_tset(csc::UINT32 channel, RtTgEdge edge, csc::UINT32 fset_start_addr,
        csc::UINT32 fset_end_addr, csc::UINT32* pData, bool read);
   //##ModelId=418ACA3E0186
    STATUS tg_set_rng_dmd(csc::UINT32 vp, csc::UINT32 fset_staaddr, csc::UINT32 fsets,
        csc::UINT32 *fmtlist);
   //##ModelId=418ACA3E01A4
    STATUS tg_set_rng(csc::UINT32* vplist, csc::UINT32 fset_start_addr, csc::UINT32 fsets, csc::UINT32 *fmtlist);

   //##ModelId=41DDCAB0000F
    STATUS tg_get_rng(csc::UINT32* vplist, csc::UINT32 fset_start_addr, csc::UINT32 fsets, csc::UINT32 *fmtlist);
    // 32_to_64_porting
   //##ModelId=418ACA3E01CC
    STATUS tg_set_get_fset_rng_dmd(csc::UINT32 vp, csc::UINT32 fset_start_addr, csc::UINT32 fsets,
        csc::UINT32 *fmtlist, int read);
   //##ModelId=418ACA3E01F4
    STATUS tg_set_kalos_periods(csc::UINT32 omni_section, csc::UINT32 eset_addr_start,
        csc::UINT32 eset_addr_end, csc::UINT32 *period);
   //##ModelId=418ACA3E021C
    STATUS tg_set_get_periods(csc::UINT32 omni_section,csc::UINT32 eset_addr_start, csc::UINT32 eset_addr_end,
        csc::UINT32 *period, int read);
    STATUS tg_set_fail_mode(csc::UINT32 * vplist, csc::UINT32 mode);
   //##ModelId=418ACA3E0244
  //void   tg_mask_expect_fmts(csc::UINT32 grpID);
   //##ModelId=418ACA3E024E
  //void   tg_unmask_expect_fmts(csc::UINT32 grpID);
  //##ModelId=418ACA3E0258
  //bool   tg_expect_fmts_is_masked(csc::UINT32 grpID);
  void tg_enableComparator(csc::UINT32 grpID);
  void tg_disableComparator(csc::UINT32 grpID);
  bool tg_comparatorDisabled(csc::UINT32 grpID);

    // 32_to_64_porting    
   //##ModelId=418ACA3E0276
    STATUS tg_get_fcnt_reg(csc::UINT32 *vplist, csc::UINT32 *FailCountList, RtAddress reg);
   //##ModelId=418ACA3E0294
    STATUS tg_set_get_fset_rng(csc::UINT32* vplist, csc::UINT32 fset_start_addr,
        csc::UINT32 fsets, csc::UINT32 *fmtlist, int read);


   //##ModelId=41DDCAB002C2
    void cal_10_2p5();

   //##ModelId=41DDCAB002D6
  //void init_cvrn_ram_VSSver111();
  void init_vernier_cal_ram( );


   //##ModelId=41DDCAB002F4
    void BestFit3(int nano_v[], int pico_v[], csc::UINT32 cvrn[]);
   //##ModelId=41DDCAB00394
    int wait_lvl(csc::UINT32 lvl);
   //##ModelId=41DDCAB003D0
    void cal_10_2p5_disp_error(csc::UINT32 stage, csc::UINT32 ch);
   //##ModelId=41DDCAB10060
    int read_FF();
   //##ModelId=41DDCAB1006A
    csc::UINT32 set_dly(csc::UINT32 dly);

    private:

   //##ModelId=418ACA3D0186
    LTXC::Core::InstrumentInfo const *m_pInstInfo;
   //##ModelId=418ACA3D0190
    DPIN96ReaderWriterRT* m_pReaderWriter;
   //##ModelId=418ACA3D01A4
    DPIN96HistoryRamRT* m_pHistoryRam;
   //##ModelId=418ACA3D01AE
    DPIN96VirtualPinmapRT* m_pVPRT;
   //##ModelId=418ACA3D01C1
    FmtLgcData m_fmtLgcData[FMT_LGC_ENTERIES];
   //##ModelId=418ACA3D01CB
    csc::UINT32 lastFmt;
   //##ModelId=418ACA3D01D6
    CalTlsbTime F_RiseTimeRef[N_OMNI_CHNL];
   //##ModelId=418ACA3D01EA
    CalTlsbTime F_Paths[N_SLICES_x18][N_OMNI_CHNL];
   //##ModelId=418ACA3D01FE
    RtTgMuxMode g_muxMode[N_SLICES_x18][N_OMNI_CHNL];
   //##ModelId=418ACA3D0212
    CalTlsbTime F_CAL_RAM_MUX_OFF[N_SLICES_x18][N_OMNI_CHNL][4][TG_FMT_IN_SIZE];
   //##ModelId=418ACA3D0226
    CalTlsbTime F_CAL_RAM_MUX_ON[N_SLICES_x18][N_OMNI_CHNL][4][TG_FMT_IN_SIZE];

    csc::UINT32 m_cal10_delays[N_OMNI_CHNL+3];
    csc::UINT32 m_delay10;
   //##ModelId=42015DF300FB
    T_CLK10_CLK2P5 F_CLK10_CLK2P5_Chan[N_OMNI_CHNL];
   //##ModelId=42015DF3011A
    T_CLK10_CLK2P5 F_CLK10_CLK2P5_Util[N_OMNI_UTCHNL];
   //##ModelId=42015DF30139
    static T_CLK10_CLK2P5 F_CLK10_CLK2P5_Default[];
    unsigned char m_GateDelay[N_OMNI_CHNL+2];

   //##ModelId=418ACA3D0243
    static int SyncMode;

  bool m_bIsExpectFmtMasked;


private:
  //Some helper functions and structures
  template <class T>
  class BitCmp{
  public:
    bool operator()(const T& t1, const T& t2) const{
      return (t1.BitWeight > t2.BitWeight);
    }
  };
  
  class VernierBit{
    //weight in ps
  public:
    VernierBit(){
      BitWeight = 0;
      BitIndex = 0;
    }
    
    VernierBit(csc::UINT32 bitWeight,
               csc::UINT32 bitIndex){
      BitWeight = bitWeight;
      BitIndex = bitIndex;
    }
    
    csc::UINT32 BitWeight;
    csc::UINT32 BitIndex;
  };


};
#endif
