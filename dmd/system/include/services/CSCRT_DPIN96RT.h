/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN96RT - low level RT library functions.
 *
 *  @author Gary L. Schaps
 *  @version 29Nov04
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
#ifndef DPIN96RT_H
#define DPIN96RT_H

#include <iostream>
#include <map>
#include <vector>
#include "CSCRT_DPIN96TimingGeneratorRT.h"
#include "CSCRT_DPIN96PatternGeneratorRT.h"
#include "CSCRT_DPIN96PGCounterRT.h"
#include "CSCRT_DPIN96PGDataGeneratorRT.h"
#include "CSCRT_DPIN96PGChanMuxRT.h"
#include "CSCRT_DPIN96PGScramRT.h"
#include "CSCRT_DPIN96PGTopoRT.h"


#include "OmniUramImage.h"


class DPIN96HistoryRamRT;

//##ModelId=418ACA3901F7
class DPIN96RT : public DPIN96MiscServicesRT {

    public:

   //##ModelId=418ACA390251
    typedef int             STATUS;

    // methods
   //##ModelId=418ACA3B02B8
    ~DPIN96RT();
   //##ModelId=418ACA3B02B9
    DPIN96RT(LTXC::Core::InstrumentInfo const * instInfo);

   //##ModelId=418ACA3B02BB
    STATUS kalos_init( CSC::DMD::VenusDieId venusDieId, CSC::Services::eBpmType bpmType );


   //##ModelId=4191649C01BF
    STATUS init_vars();
    // 32_to_64_porting
    // TG Methods
   //##ModelId=418ACA3B02CC
    STATUS tg_set_period(csc::UINT32 section, csc::UINT32 addr, csc::UINT32 period);
    // 32_to_64_porting
   // set period by raw value 
    STATUS tg_set_period(csc::UINT32 section, csc::UINT32 addr, double period);
    // 32_to_64_porting
   //##ModelId=418ACA3B02D7
    STATUS tg_set_chan_ena_dis_edge(csc::UINT32* vplist, RtTgEnaDis* enaDisFlag);
    // 32_to_64_porting
   //##ModelId=418ACA3B02EA
    STATUS tg_set_t1(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3B02FE
    STATUS tg_get_t1(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3B0312
    STATUS tg_set_t2(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3B031D
    STATUS tg_get_t2(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3B0331
    STATUS tg_set_t3(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3B0346
    STATUS tg_get_t3(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3B0363
    STATUS tg_set_t4(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3B0377
    STATUS tg_get_t4(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal);
   //##ModelId=418ACA3B038B
    STATUS tg_get_period(csc::UINT32 omni, csc::UINT32 per_mem_addr, csc::UINT32 *period);
   // get period by raw value
    STATUS tg_get_period(csc::UINT32 omni, csc::UINT32 per_mem_addr, double *period);

    // 32_to_64_porting
   //##ModelId=418ACA3C0044
    STATUS tg_set_get_tset(csc::UINT32 channel, RtTgEdge edge,csc::UINT32 fset_start_addr,
        csc::UINT32 fset_end_addr, csc::UINT32* pData, bool read);
    // 32_to_64_porting
   //##ModelId=418ACA3C0062
    STATUS tg_set_rng_dmd(csc::UINT32 vp, csc::UINT32 fset_staaddr, csc::UINT32 fsets,
        csc::UINT32 *fmtlist);
   //##ModelId=418ACA3C007F
    STATUS tg_set_rng(csc::UINT32* vplist, csc::UINT32 fset_start_addr, csc::UINT32 fsets, csc::UINT32 *fmtlist);
   //##ModelId=418ACA3C0094
    STATUS tg_set_kalos_periods(csc::UINT32 section, csc::UINT32 per_mem_addr_start,
        csc::UINT32 per_mem_addr_end, csc::UINT32 *period);
    STATUS tg_set_fail_mode(csc::UINT32 * vplist, csc::UINT32 mode); 
   //##ModelId=418ACA3C00A8
  //void   tg_mask_expect_fmts(csc::UINT32 grpID);
  void tg_enableComparator(csc::UINT32 grpID);
   //##ModelId=418ACA3C00B2
  //void   tg_unmask_expect_fmts(csc::UINT32 grpID);
  void tg_disableComparator(csc::UINT32 grpID);
   //##ModelId=418ACA3C00BB
  //bool   tg_expect_fmts_is_masked(csc::UINT32 grpID);
  bool tg_comparatorDisabled(csc::UINT32 grpID);

    // 32_to_64_porting
    STATUS tg_get_fcnt_reg(csc::UINT32 *vplist, csc::UINT32 *failCountList, RtAddress reg);


    void tg_setFormatLogic(csc::UINT32* vplist, int offset, fmtLgcMem& ram0, fmtLgcMem& ram1);

    //##ModelId=41DDCAAD00E7
    STATUS tg_get_rng(csc::UINT32* vplist, csc::UINT32 fset_start_addr, csc::UINT32 fsets, csc::UINT32 *fmtlist);


    // History Ram Methods
   //##ModelId=418ACA3C013E
    STATUS hist_get_tg(csc::UINT32 *vplist, csc::UINT32 startaddr, csc::UINT32 endaddr, csc::UINT32 *datalist); 
   //##ModelId=418ACA3C015B
    STATUS hist_set_arm_first_cyc(csc::UINT32 omni, bool first_cyc);
   //##ModelId=418ACA3C0165
    STATUS hist_set_cyc_ctr(csc::UINT32 omni, csc::UINT32 cyc_cnt);
   //##ModelId=418ACA3C0170
    STATUS hist_set_trig_first_cyc(csc::UINT32 omni, bool first_cyc);
   //##ModelId=418ACA3C0183
    STATUS hist_get_pg(csc::UINT32 omni, csc::UINT32 histPg, csc::UINT32 startaddr, csc::UINT32 endaddr, csc::UINT32 *datalist);

   //##ModelId=41DDCAAD0213
    STATUS vp_set_vp(csc::UINT32 vp);

    // Reader/Writer Methods
    //##ModelId=41DDCAAD023B
   void K2writeOffset(csc::UINT32 section, RtAddress Reg, csc::UINT32 offset, csc::UINT32 data);
   //##ModelId=41DDCAAD02C8
    void K2write(csc::UINT32 section, RtAddress Reg, csc::UINT32 data);
   //##ModelId=41DDCAAD0336
    csc::UINT32 K2maskRead(csc::UINT32 section, RtAddress Reg, csc::UINT32 data);
   //##ModelId=41DDCAAD03A4
    csc::UINT32 K2read(csc::UINT32 section, RtAddress Reg);
   //##ModelId=41DDCAAE000C
    void K2burstwrite(csc::UINT32 section, RtAddress Reg, csc::UINT32 offset,
        csc::UINT32 nElements, csc::UINT32* pData);


    STATUS loadAPGCounterGroups( CSCAPGCounterGroupBlockBase &apgCounterGrpBlk );

    STATUS loadAPGMiscCounters( CSCAPGMiscCountersGroupBase &miscCounter );

    STATUS loadAPGDataGenInMuxes( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase );

    STATUS loadAPGDataSetRAM( CSCAPGDataGenRamBlockBase &apgGenRamBlockBase );

    STATUS loadAPGScramTopoInMuxes(CSCAPGScramTopoInMuxGroupBase& scramTopoMuxes);

    STATUS loadAPGScrambleRam(CSCAPGScrambleRamGroupBase& scramRam);

    STATUS loadAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam);

  STATUS clearCommRam(csc::UINT32 omni);
  
  STATUS getCommRamContent(csc::UINT32 omni,
                           csc::UINT32 startAddr,
                           csc::UINT32 endAddr,
                           unsigned long long* content);

  STATUS setCommRamContent(csc::UINT32 omni,
                           csc::UINT32 startAddr,
                           csc::UINT32 endAddr,
                           unsigned long long* content);
  
  STATUS getCycleCounter(csc::UINT32 omni, csc::UINT32 &counter);

  STATUS getLoopCount0(csc::UINT32 omni, csc::UINT32 &loopVal);
  STATUS getLoopCount1(csc::UINT32 omni, csc::UINT32 &loopVal);
  STATUS getLoopCount2(csc::UINT32 omni, csc::UINT32 &loopVal);
  STATUS getLoopCount3(csc::UINT32 omni, csc::UINT32 &loopVal);

  STATUS getCounterGroupA(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
  STATUS getCounterGroupB(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
  STATUS getCounterGroupC(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
  STATUS getCounterGroupD(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
  STATUS getCounterGroupE(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
  STATUS getCounterGroupF(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);

  STATUS hist_set_arm_control(csc::UINT32 omni, std::vector< CSC::DMD::CSCHistArm>& arm_en,
                                                  std::vector<unsigned long long>& arm_val);
  STATUS hist_set_trig_control(csc::UINT32 omni,std::vector< CSC::DMD::CSCHistTrig>& trig_en, 
                                                  std::vector<unsigned long long>& trig_val);
  


//APG - API


  // APIs for APG
  STATUS getAPGCounterGroupCounter(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32& z, csc::UINT32 &y, csc::UINT32 &x) ;
  STATUS setAPGCounterGroupCounter(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;
  STATUS getAPGCounterGroupIdx(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;
  STATUS setAPGCounterGroupIdx(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;
  STATUS getAPGCounterGroupCmp(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;
  STATUS setAPGCounterGroupCmp(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;
  STATUS getAPGCounterGroupMsk(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 & y, csc::UINT32 &x) ;
  STATUS setAPGCounterGroupMsk(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;
  STATUS getAPGCounterGroupPre(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;
  STATUS setAPGCounterGroupPre(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;


  STATUS setLoopCount(csc::UINT32 omni, CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 loopval) ;
  STATUS setAPGDgramOutWord(csc::UINT32 omni, CSC::DMD::CSCAPGDG dg,  csc::UINT32 addr, unsigned long long word);
  STATUS getAPGDgramOutWord(csc::UINT32 omni, CSC::DMD::CSCAPGDG dg,  csc::UINT32 addr, unsigned long long &word);
  STATUS setAPGDgramInWord(csc::UINT32 omni, CSC::DMD::CSCAPGDG dg,  csc::UINT32 addr, unsigned long long word);
  STATUS getAPGDgramInWord(csc::UINT32 omni, CSC::DMD::CSCAPGDG dg,  csc::UINT32 addr, unsigned long long &word);
  STATUS modifyUramLoadValField(csc::UINT32 omni, csc::UINT32 addr, CSC::DMD::CSCUramLoadField field, csc::UINT32 word);
  STATUS getUramLoadValField(csc::UINT32 omni, csc::UINT32 addr, CSC::DMD::CSCUramLoadField field, csc::UINT32 &word);

  STATUS loadUramImage ( csc::UINT32 omni, const OmniUramImage& omniImage );

    private:
    //##ModelId=418ACA3B02AE
    DPIN96RT();
   //##ModelId=418ACA3B0256
   //##ModelId=418ACA3B0269
    DPIN96TimingGeneratorRT*  m_pTGRT;
   //##ModelId=418ACA3B0273
    DPIN96HistoryRamRT*       m_pHistRT;
   //##ModelId=418ACA3B0287
    DPIN96ReaderWriterRT*     m_pReaderWriterRT;
   //##ModelId=418ACA3B0291
    DPIN96VirtualPinmapRT*    m_pVPRT;
   //##ModelId=418ACA3B02A4
    DPIN96PatternGeneratorRT* m_pPGRT;

    DPIN96PGCounterRT*        m_pPGCount;

    DPIN96PGDataGeneratorRT*  m_pPGDg;

    DPIN96PGChanMuxRT*        m_pPGChanMux;

    DPIN96PGScramRT*          m_pPGScram;

    DPIN96PGTopoRT*           m_pPGTopo;

 DPIN96PGCommRamRT*          m_pPGCommRam;

};
#endif
