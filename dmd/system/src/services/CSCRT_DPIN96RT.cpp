/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN96RT - low level RT library methods.
 *
 *  @author Gary L. Schaps
 *  @version 2Dec04
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   8/17/04	0.1		gschaps		created	
 *
 *  **********************************************************************
 */
//##ModelId=418ACA3B02B9
#include <cmath>
//#define APG_DEBUG_MODE
#include "DPIN96FixtureCalLoader.h"

using namespace std;
using namespace LTXC;

DPIN96RT::DPIN96RT(Core::InstrumentInfo const * instInfo)
{
    m_pReaderWriterRT = new DPIN96ReaderWriterRT(instInfo);
    m_pVPRT           = new DPIN96VirtualPinmapRT(m_pReaderWriterRT);
    m_pPGCommRam      = new DPIN96PGCommRamRT(m_pReaderWriterRT);
    m_pHistRT         = new DPIN96HistoryRamRT(m_pReaderWriterRT, m_pVPRT);
    m_pTGRT           = new DPIN96TimingGeneratorRT(instInfo, m_pReaderWriterRT, m_pHistRT, m_pVPRT); 
    m_pPGRT           = new DPIN96PatternGeneratorRT(m_pReaderWriterRT, m_pHistRT, m_pVPRT, m_pPGCommRam); 
    m_pPGCount        = new DPIN96PGCounterRT(m_pReaderWriterRT );
    m_pPGDg           = new DPIN96PGDataGeneratorRT(m_pReaderWriterRT );
    m_pPGChanMux      = new DPIN96PGChanMuxRT(m_pReaderWriterRT, m_pVPRT);
    m_pPGScram        = new DPIN96PGScramRT(m_pReaderWriterRT );
    m_pPGTopo         = new DPIN96PGTopoRT( m_pReaderWriterRT );
    init_vars();
}

//##ModelId=418ACA3B02B8
DPIN96RT::~DPIN96RT()
{
    if (m_pReaderWriterRT){    
        delete m_pReaderWriterRT;
        m_pReaderWriterRT =0;
    }
    if (m_pTGRT){    
        delete m_pTGRT;
        m_pTGRT = 0;
    }
    if (m_pPGCommRam){
      delete m_pPGCommRam;
      m_pPGCommRam = 0;
    }

    if (m_pHistRT){    
        delete m_pHistRT;
        m_pHistRT = 0;
    }
    if (m_pVPRT){    
        delete m_pVPRT;
        m_pVPRT = 0;
    }

    if (m_pPGRT){    
        delete m_pPGRT;
        m_pPGRT = 0;
    }
    if (m_pPGCount) {
        delete m_pPGCount;
        m_pPGCount = 0;
    }
    if (m_pPGDg) {
        delete m_pPGDg;
        m_pPGDg = 0;
    }
    if (m_pPGChanMux) {
        delete m_pPGChanMux;
        m_pPGChanMux = 0;
    }
    if (m_pPGScram ) {
        delete m_pPGScram;
        m_pPGScram  = 0;
    }
    if (m_pPGTopo) {
        delete m_pPGTopo;
        m_pPGTopo = 0;
    }
}
// 32_to_64_porting
//##ModelId=418ACA3B02CC
STATUS
DPIN96RT::tg_set_period(csc::UINT32 section, csc::UINT32 per_mem_addr, csc::UINT32 period)
{
    return m_pTGRT->tg_set_period(section, per_mem_addr, period);
}
// 32_to_64_porting
STATUS
DPIN96RT::tg_set_period(csc::UINT32 section, csc::UINT32 per_mem_addr, double period)
{
    return m_pTGRT->tg_set_period(section, per_mem_addr, period);
}

// 32_to_64_porting
//##ModelId=418ACA3B02D7
STATUS
DPIN96RT::tg_set_chan_ena_dis_edge(csc::UINT32* vplist, RtTgEnaDis* enaDisFlag) 
{
    return m_pTGRT->tg_set_chan_ena_dis_edge(vplist, enaDisFlag);
}
// 32_to_64_porting
//##ModelId=418ACA3B02EA
STATUS
DPIN96RT::tg_set_t1(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal) 
{
    return m_pTGRT->tg_set_t1(vplist, tset_addr, timVal);
}

//##ModelId=418ACA3C013E
STATUS
DPIN96RT::hist_get_tg(csc::UINT32 *vplist, csc::UINT32 startaddr, csc::UINT32 endaddr, csc::UINT32 *datalist)
{
    return m_pHistRT->hist_get_tg(vplist, startaddr, endaddr, datalist, m_pVPRT);
}


//##ModelId=418ACA3B02BB
STATUS
DPIN96RT::kalos_init( CSC::DMD::VenusDieId venusDieId, CSC::Services::eBpmType bpmType )
{
    STATUS retval=0; 

    m_pVPRT ->vp_init(0);
    retval = m_pTGRT->tg_init( venusDieId, bpmType ); 
    retval |= m_pPGRT->pg_init();
    return retval;
}
// 32_to_64_porting
//##ModelId=418ACA3C0044
STATUS
DPIN96RT::tg_set_get_tset(csc::UINT32 channel, RtTgEdge edge, csc::UINT32 fset_start_addr,
    csc::UINT32 fset_end_addr, csc::UINT32* pData, bool read)
{
    return m_pTGRT->tg_set_get_tset(channel, edge, fset_start_addr, fset_end_addr, pData, read);
}

// 32_to_64_porting
//##ModelId=418ACA3C0062
STATUS
DPIN96RT::tg_set_rng_dmd(csc::UINT32 vp, csc::UINT32 fset_start_addr, csc::UINT32 fsets,
    csc::UINT32 *fmtlist)
{
    return m_pTGRT->tg_set_get_fset_rng_dmd(vp, fset_start_addr, fsets, fmtlist, 0);
}

//##ModelId=418ACA3C0094
STATUS
DPIN96RT::tg_set_kalos_periods(csc::UINT32 omni_section, csc::UINT32 eset_addr_start, csc::UINT32 eset_addr_end, csc::UINT32 *period)
{
    return m_pTGRT->tg_set_kalos_periods(omni_section, eset_addr_start, eset_addr_end, period);
}

STATUS
DPIN96RT::tg_set_fail_mode(csc::UINT32 * vplist, csc::UINT32 mode)
{
  return m_pTGRT->tg_set_fail_mode(vplist, mode);
}

#if 0
//##ModelId=418ACA3C00A8
void
DPIN96RT::tg_mask_expect_fmts(csc::UINT32 grpID)
{
    return m_pTGRT->tg_mask_expect_fmts(grpID);
}

//##ModelId=418ACA3C00B2
void
DPIN96RT::tg_unmask_expect_fmts(csc::UINT32 grpID)
{
    return m_pTGRT->tg_unmask_expect_fmts(grpID);
}

//##ModelId=418ACA3C00BB
bool
DPIN96RT::tg_expect_fmts_is_masked(csc::UINT32 grpID)
{
    return m_pTGRT->tg_expect_fmts_is_masked(grpID);
}
#endif

void
DPIN96RT::tg_enableComparator(csc::UINT32 grpID){
  m_pTGRT->tg_enableComparator(grpID);
}

void
DPIN96RT::tg_disableComparator(csc::UINT32 grpID){
  m_pTGRT->tg_disableComparator(grpID);
}

bool
DPIN96RT::tg_comparatorDisabled(csc::UINT32 grpID){
  return m_pTGRT->tg_comparatorDisabled(grpID);
}

// 32_to_64_porting
STATUS
DPIN96RT::tg_get_fcnt_reg(csc::UINT32 *vplist, csc::UINT32 *failCountList, RtAddress reg)
{
    return m_pTGRT->tg_get_fcnt_reg(vplist, failCountList, reg);
}


//##ModelId=418ACA3C007F
STATUS
DPIN96RT::tg_set_rng(csc::UINT32* vplist, csc::UINT32 fset_start_addr, csc::UINT32 fsets, csc::UINT32 *fmtlist)
{
    return m_pTGRT->tg_set_rng(vplist, fset_start_addr, fsets, fmtlist);
}


//##ModelId=418ACA3C015B
STATUS 
DPIN96RT::hist_set_arm_first_cyc(csc::UINT32 omni, bool first_cyc)
{
    return m_pHistRT->hist_set_arm_first_cyc(omni, first_cyc); 
}

STATUS 
DPIN96RT::hist_set_arm_control(csc::UINT32 omni, std::vector< CSC::DMD::CSCHistArm>& arm_en,
                                                  std::vector<unsigned long long>& arm_val)
{
    STATUS status;
    csc::UINT32 arm=0,i,j;
    unsigned long long arm_value[16];

    std::vector <CSC::DMD::CSCHistArm>::iterator pos;
    std::vector <unsigned long long>::iterator posVal;
     
    memset(arm_value,0,sizeof(arm_value));
    for (i=0, pos = arm_en.begin(),posVal=arm_val.begin(); pos != arm_en.end();++i, ++pos,++posVal) {
        arm |=static_cast<csc::UINT32>( *pos);
        j=static_cast<csc::UINT32>(::log2(*pos));
        arm_value[j]=*posVal;
    }
#ifdef  APG_DEBUG_MODE 
    std::cout << showbase << hex;
    std::cout<<"arm_en=" << arm << endl;
   
    for(i=0;i<16;i++){
     std::cout<<"i="<< i << "\t arm_value="<< arm_value[i]<<endl;
    }
#endif
    status=m_pHistRT->hist_set_arm_en(omni, 0xFFFF, arm);
    //status |=m_pHistRT->hist_set_arm_val(omni,arm,arm_value);
    status |=m_pHistRT->hist_set_arm_val(omni,0xFFFF,arm_value);

#ifdef APG_DEBUG_MODE
     arm=0;
     memset(arm_value,0,sizeof(arm_value));
     m_pHistRT->hist_get_arm_en(OMNI0,0xFFFF,&arm); 
     std:: cout<<"Get arm_en="<< hex <<arm << endl;
     m_pHistRT->hist_get_arm_val(OMNI0,0xFFFF,arm_value);
    for(i=0;i<16;i++){
     std::cout<<"i="<< i << "\t get arm_value=" << arm_value[i] <<endl;
    }
#endif

    return status;
}


STATUS 
DPIN96RT::hist_set_trig_control(csc::UINT32 omni,std::vector< CSC::DMD::CSCHistTrig>& trig_en, 
                                                  std::vector<unsigned long long>& trig_val)
{
    STATUS status;
    csc::UINT32 trig=0,i,j;
    unsigned long long trig_value[17];
    
    std::vector <CSC::DMD::CSCHistTrig>::iterator pos;
    std::vector <unsigned long long>::iterator posVal;

    memset(trig_value,0,sizeof(trig_value));
    for (i=0, pos = trig_en.begin(),posVal=trig_val.begin(); pos != trig_en.end();++i, ++pos,++posVal) {
        trig |=static_cast<csc::UINT32>( *pos);
        j=static_cast<csc::UINT32>(::log2(*pos));
        if(j!=16)
            trig_value[j]=*posVal;
    }

#ifdef APG_DEBUG_MODE
    std::cout << showbase << hex;
    //std:: cout<<"trig_en="<< hex << "0x" <<trig<<endl;
    std:: cout<<"trig_en=" << trig <<std::endl;
   
    for(i=0;i<16;i++){
     std::cout<<"i="<< i << "\t trig_value="<< trig_value[i] <<std::endl;
    }
#endif
    status = m_pHistRT->hist_set_trig_en(omni,0x1FFFF,trig); 
    status|= m_pHistRT->hist_set_trig_val(omni,0x1FFFF,trig_value);



#ifdef APG_DEBUG_MODE
     trig=0;
     memset(trig_value,0,sizeof(trig_value));
     m_pHistRT->hist_get_trig_en(OMNI0,0x1FFFF,&trig); 
     std:: cout<<"Get trig_en="<<trig << std::endl;
     m_pHistRT->hist_get_trig_val(OMNI0,0x1FFFF,trig_value);
     for(i=0;i<16;i++){
     std::cout<<"i="<< i << "\t get trig_value="<< trig_value[i] <<std::endl;
    }
#endif
    return status;
}


#if 0




STATUS 
DPIN96RT::hist_set_arm_control(csc::UINT32 omni, std::vector< CSC::DMD::CSCHistArm>& arm_en,
                                                  std::vector<unsigned long long>& arm_val)
{
    STATUS status;
    csc::UINT32 arm=0,i,arm_tmp;
    unsigned long long arm_value[16];

    std::vector <CSC::DMD::CSCHistArm>::iterator pos;
    std::vector <unsigned long long>::iterator posVal;
    std::map<csc::UINT32,unsigned long long> armMap;
    std::map<csc::UINT32,unsigned long long>::iterator posMap;
 
     
    memset(arm_value,0,sizeof(arm_value));
    for (i=0, pos = arm_en.begin(),posVal=arm_val.begin(); pos != arm_en.end();++i, ++pos,++posVal) {
        
        arm_tmp=static_cast<csc::UINT32>( *pos);
        arm |=arm_tmp;
        armMap.insert(make_pair(arm_tmp,*posVal));
        //csc::UINT32 j;
        //j=static_cast<csc::UINT32>(::log2(*pos));
    }
    //Need to sort the elements according to the element's key to meet the requirement 
    //of kalos rt functions
    for (i=0,posMap = armMap.begin(); posMap != armMap.end();++i,++posMap) {
        arm_value[i]=posMap->second;
    }
#ifdef APG_DEBUG_MODE 
    std::cout << showbase << hex;
    std::cout<<"arm_en=" << arm << std::endl;
   
    for(i=0;i<16;i++){
     std::cout<<"i="<< i << "\t arm_value="<< arm_value[i]<<std::endl;
    }
#endif
    status=m_pHistRT->hist_set_arm_en(omni, 0xFFFF, arm);
    status |=m_pHistRT->hist_set_arm_val(omni,arm,arm_value);
    //status |=m_pHistRT->hist_set_arm_val(omni,0xFFFF,arm_value);

#ifdef APG_DEBUG_MODE
     arm=0;
     memset(arm_value,0,sizeof(arm_value));
     m_pHistRT->hist_get_arm_en(OMNI0,0xFFFF,&arm); 
     std:: cout<<"Get arm_en="<< hex <<arm << std::endl;
     m_pHistRT->hist_get_arm_val(OMNI0,0xFFFF,arm_value);
    for(i=0;i<16;i++){
     std::cout<<"i="<< i << "\t get arm_value=" << arm_value[i] <<std::endl;
    }
#endif

    return status;
}


STATUS 
DPIN96RT::hist_set_trig_control(csc::UINT32 omni,std::vector< CSC::DMD::CSCHistTrig>& trig_en, 
                                                  std::vector<unsigned long long>& trig_val)
{
    STATUS status;
    csc::UINT32 trig=0,i,trig_tmp;
    unsigned long long trig_value[17];
    
    std::vector <CSC::DMD::CSCHistTrig>::iterator pos;
    std::vector <unsigned long long>::iterator posVal;
    std::map<csc::UINT32,unsigned long long> trigMap;
    std::map<csc::UINT32,unsigned long long>::iterator posMap;

    memset(trig_value,0,sizeof(trig_value));
    for (i=0, pos = trig_en.begin(),posVal=trig_val.begin(); pos != trig_en.end();++i, ++pos,++posVal) {
        trig_tmp=static_cast<csc::UINT32>( *pos);
        trig |=trig_tmp;
        trigMap.insert(make_pair(trig_tmp,*posVal));
    }
    //Need to sort the elements according to the element's key to meet the requirement 
    //of kalos rt functions
    for (i=0,posMap = trigMap.begin(); posMap != trigMap.end();++i,++posMap) {

        trig_value[i]=posMap->second;
    }

#ifdef DEBUG_MODE
    std::cout << showbase << hex;
    //std:: cout<<"trig_en="<< hex << "0x" <<trig<<endl;
    std:: cout<<"trig_en=" << trig <<endl;
   
    for(i=0;i<16;i++){
     std::cout<<"i="<< i << "\t trig_value="<< trig_value[i] <<endl;
    }
#endif
    status = m_pHistRT->hist_set_trig_en(omni,0x1FFFF,trig); 
    status|= m_pHistRT->hist_set_trig_val(omni,trig,trig_value);

#ifdef DEBUG_MODE
     trig=0;
     memset(trig_value,0,sizeof(trig_value));
     m_pHistRT->hist_get_trig_en(OMNI0,0x1FFFF,&trig); 
     //std:: cout<<"Get trig_en="<< hex <<trig << endl;
     std:: cout<<"Get trig_en="<<trig << endl;
     m_pHistRT->hist_get_trig_val(OMNI0,0x1FFFF,trig_value);
    for(i=0;i<16;i++){
     std::cout<<"i="<< i << "\t get trig_value="<< trig_value[i] <<endl;
    }
#endif
    return status;
}
#endif
//##ModelId=418ACA3C0165
STATUS
DPIN96RT::hist_set_cyc_ctr(csc::UINT32 omni, csc::UINT32 cyc_cnt)
{
    return m_pHistRT->hist_set_cyc_ctr(omni, cyc_cnt); 
}

//##ModelId=418ACA3C0170
STATUS
DPIN96RT::hist_set_trig_first_cyc(csc::UINT32 omni, bool first_cyc)
{
    return m_pHistRT->hist_set_trig_first_cyc(omni, first_cyc); 
}

//##ModelId=418ACA3C0183
STATUS
DPIN96RT::hist_get_pg(csc::UINT32 omni, csc::UINT32 histPg, csc::UINT32 startaddr, csc::UINT32 endaddr, csc::UINT32 *datalist)
{
    return m_pHistRT->hist_get_pg(omni, histPg, startaddr, endaddr, datalist); 
}


//##ModelId=418ACA3B02FE
STATUS
DPIN96RT::tg_get_t1(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
  STATUS status= OK;
    m_pTGRT->tg_get_t1(vplist, tset_addr, timVal);
    return status;
}

//##ModelId=418ACA3B031D
STATUS
DPIN96RT::tg_get_t2(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
  STATUS status =OK;
    m_pTGRT->tg_get_t2(vplist, tset_addr, timVal);
    return status;
}

//##ModelId=418ACA3B0346
STATUS
DPIN96RT::tg_get_t3(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
  STATUS status = OK;
    m_pTGRT->tg_get_t3(vplist, tset_addr, timVal);
    return status;
}

//##ModelId=418ACA3B0377
STATUS
DPIN96RT::tg_get_t4(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
  STATUS status = OK;
    m_pTGRT->tg_get_t4(vplist, tset_addr, timVal);
    return status;
}


//##ModelId=4191649C01BF
STATUS 
DPIN96RT::init_vars()
{
    csc::UINT32 n_ch=0, n_utch=0;
    //csc::UINT32 *pinList;
    
    /* Lisa: 7/15/2004  multi-DPIN96 board system */
    csc::teOnlineMode tMode = (CSCTesterMode::getInstance())->getTesterMode();
    if ((tMode == csc::keOnline) || (tMode == csc::keOffline))
    {
        // g_tester_mapped is initialized as FALSE in rt_i960.cpp.
        setTesterMapped(true);
        CSCTHConfigMap *THCM = CSCTHConfigMap::getInstance();
        setNumberOfOmni(0);
        setNumberOfEmu(0);
        CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(THCM->getConfigTable());
        for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
            if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96){
                // Each DPin96 board has 2 OMNIs.
                n_ch += N_BOARD_CHNL;
                n_utch += N_BOARD_UTCHNL;
            }
        }
        setNumberOfChannels(n_ch);
        setNumberOfUtilityChannels(n_utch);
    }
    setNumberOfOmni(N_OMNI);
    setNumberOfEmu(N_EMU);
    setNumberOfBoardChannels(N_BOARD_CHNL);
    setNumberOfBoardUtilityChannels(N_BOARD_UTCHNL);

#ifdef DSIM
    // DSIM can only simulate one DPIN96 board as of 7/16/004.
    // For simulation mode, get m_iNChnl and m_iNOmni from DSIM user
    // input which was stored inside $DMD/dsim_temp_file.txt.
    if (((CSCTesterMode::getInstance())->getTesterMode()) == csc::keSimulation)
    {
        std::string filename = "dsim_temp_file.txt";
        std::string dmd_home = "$DMD";
        if (getenv("DMD") != 0)
            dmd_home = getenv("DMD");
        std::string pathname = dmd_home + "/" + filename;

        std::ifstream fin;
        fin.open(pathname.c_str(), std::ios_base::in);

        if (!fin.is_open()) {
            std::cerr << "Cannot open file " << pathname << " to read." << std::endl;
            exit(1);
        }
           
        fin >> n_ch >> n_om;

        fin.close();

        setNumberOfBoardChannels(n_ch);
        setNumberOfEmu(n_om);
              
	setNumberOfUtilityChannels(n_om * N_OMNI_UTCHNL);
        setNumberOfBoardChannels(n_ut);
    }
#endif

    setNumberOfPSChannels(m_iNUtchnl);
    setNumberOfElcChannels(N_ELCHNL);
    setNumberOfBoards(1);

    return OK;
}

//##ModelId=41DDCAAD023B
void
DPIN96RT::K2writeOffset(csc::UINT32 section, RtAddress Reg, csc::UINT32 offset, csc::UINT32 data)
{
    m_pReaderWriterRT->K2writeOffset(section, Reg, offset, data);
}

//##ModelId=41DDCAAD02C8
void
DPIN96RT::K2write(csc::UINT32 section, RtAddress Reg, csc::UINT32 data)
{
    m_pReaderWriterRT->K2write(section, Reg, data);
}

//##ModelId=41DDCAAD0336
csc::UINT32
DPIN96RT::K2maskRead(csc::UINT32 section, RtAddress reg, csc::UINT32 mask)
{
    return m_pReaderWriterRT->K2maskRead(section, reg, mask);
}

//##ModelId=41DDCAAD03A4
csc::UINT32
DPIN96RT::K2read(csc::UINT32 section, RtAddress Reg)
{
    return m_pReaderWriterRT->K2read(section, Reg);
}

//##ModelId=41DDCAAE000C
void
DPIN96RT::K2burstwrite(csc::UINT32 section, RtAddress Reg, csc::UINT32 offset,
    csc::UINT32 nElements, csc::UINT32* pData)
{
    return m_pReaderWriterRT->K2burstwrite(section, Reg, offset, nElements, pData);
}

//##ModelId=41DDCAAD0213
STATUS
DPIN96RT::vp_set_vp(csc::UINT32 vp)
{
    return m_pVPRT->vp_set_vp(vp);
}


STATUS
DPIN96RT::tg_set_t2(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal) 
{
    return m_pTGRT->tg_set_t2(vplist, tset_addr, timVal);
}

STATUS
DPIN96RT::tg_set_t3(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal) 
{
    return m_pTGRT->tg_set_t3(vplist, tset_addr, timVal);
}

STATUS
DPIN96RT::tg_set_t4(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal) 
{
    return m_pTGRT->tg_set_t4(vplist, tset_addr, timVal);
}


STATUS
DPIN96RT::tg_get_period(csc::UINT32 section, csc::UINT32 per_mem_addr, csc::UINT32 *period)
{
    return m_pTGRT->tg_get_period(section, per_mem_addr, period);
}


STATUS
DPIN96RT::tg_get_period(csc::UINT32 section, csc::UINT32 per_mem_addr, double *period)
{
    return m_pTGRT->tg_get_period(section, per_mem_addr, period);
}

void DPIN96RT::tg_setFormatLogic(csc::UINT32* vplist, 
                                 int offset, 
                                 fmtLgcMem& ram0,
				 fmtLgcMem& ram1)
{
	m_pTGRT->tg_setFormatLogic(vplist, offset, ram0, ram1);
}

//##ModelId=41DDCAAD00E7
STATUS
DPIN96RT::tg_get_rng(csc::UINT32* vplist, csc::UINT32 fset_start_addr, csc::UINT32 fsets, csc::UINT32 *fmtlist)
{
    return m_pTGRT->tg_get_rng(vplist, fset_start_addr, fsets, fmtlist);
}

// APG - APIs

STATUS 
DPIN96RT::getAPGCounterGroupCounter (csc::UINT32 omni,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
    switch(cg)
    {
    case CSC::DMD::APG_CGA:
        return m_pPGCount->getCounterGroupA(omni, z, y, x);

    //cout << "DPIN96RT counter Gourp A get x:" << x << endl;
    break;
    case CSC::DMD::APG_CGB:
        return m_pPGCount->getCounterGroupB(omni, z, y, x);
    break;
    case CSC::DMD::APG_CGC:
        return m_pPGCount->getCounterGroupC(omni, z, y, x);
    break;
    case CSC::DMD::APG_CGD:
        return m_pPGCount->getCounterGroupD(omni, z, y, x);
    break;
    case CSC::DMD::APG_CGE:
        return m_pPGCount->getCounterGroupE(omni, z, y, x);
    break;
    case CSC::DMD::APG_CGF:
        return m_pPGCount->getCounterGroupF(omni, z, y, x);
    break;
    }

    return ERROR;
  
}
STATUS 
DPIN96RT::setAPGCounterGroupCounter (csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x)
{
    return m_pPGCount->setCounterGroupCounter(omni, cg, z, y, x);
    //cout << "DPIN96RT counter Gourp A set x:" << x << endl;

  
}

STATUS 
DPIN96RT::getAPGCounterGroupIdx(csc::UINT32 omni,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
    return m_pPGCount->getCounterGroupIdx(omni, cg, z, y, x);

}
STATUS 
DPIN96RT::setAPGCounterGroupIdx ( csc::UINT32 omni,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x)
{

    return m_pPGCount->setCounterGroupIdx(omni, cg, z, y, x);

  
}


STATUS 
DPIN96RT::getAPGCounterGroupCmp(csc::UINT32 omni,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
    return m_pPGCount->getCounterGroupCmp(omni, cg, z, y, x);

}
STATUS 
DPIN96RT::setAPGCounterGroupCmp ( csc::UINT32 omni,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x)
{

    return m_pPGCount->setCounterGroupCmp(omni, cg, z, y, x);

  
}
STATUS 
DPIN96RT::getAPGCounterGroupMsk (csc::UINT32 omni,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
    return m_pPGCount->getCounterGroupMsk(omni, cg, z, y, x);
  
}
STATUS 
DPIN96RT::setAPGCounterGroupMsk( csc::UINT32 omni,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x)
{
    return m_pPGCount->setCounterGroupMsk(omni, cg, z, y, x);
  
}
STATUS 
DPIN96RT::getAPGCounterGroupPre(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
    return m_pPGCount->getCounterGroupPre(omni, cg, z, y, x);

}
STATUS 
DPIN96RT::setAPGCounterGroupPre( csc::UINT32 omni,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x)
{
    return m_pPGCount->setCounterGroupPre(omni, cg, z, y, x);

  
}
STATUS 
DPIN96RT::getUramLoadValField ( csc::UINT32 omni,csc::UINT32 addr, CSC::DMD::CSCUramLoadField field, csc::UINT32 & loadval)
{
    UINT val[2];
    STATUS status=OK;


    switch (field) {
    case CSC::DMD::X_LOADFIELD: // X field
        m_pReaderWriterRT->K2burstread(omni, R_PG_URAM6, addr, 1, &val[0]);
        loadval=(val[0]&0xFFFF);
        break;
    case CSC::DMD::Y_LOADFIELD:
        m_pReaderWriterRT->K2burstread(omni, R_PG_URAM6, addr, 1, &val[0]);
        loadval=(val[0]>>16); 
       break;
    case CSC::DMD::Z_LOADFIELD:
        m_pReaderWriterRT->K2burstread(omni, R_PG_URAM7, addr, 1, &val[1]);
        loadval=(val[1]&0xFF);
        break;
    default:
        status=ERROR;

    }
    return status;
  
}

STATUS DPIN96RT::loadUramImage ( csc::UINT32        omni, 
				 const OmniUramImage& omniUramImage )
{
    for ( unsigned int ramNumber = 0; ramNumber < omniUramImage.size ( ); ++ramNumber ) {
	    
	const OmniOneUramImage& oneUramImage = omniUramImage.getOneUramImage ( ramNumber );

	RtAddress    rtAddress = oneUramImage.rtAddress ( );

	unsigned int offset    = oneUramImage.offset( );

	unsigned int nElements  = oneUramImage.size( );

	const OmniOneUramImage::OneUramImageBuffer& imageBuffer = oneUramImage.imageBuffer( );

 	K2burstwrite( OMNI, rtAddress, offset, nElements, 
 		      const_cast<csc::UINT32*>(&imageBuffer[ 0 ]) );

    }

    return OK;
}

STATUS 
DPIN96RT::modifyUramLoadValField ( csc::UINT32 omni,csc::UINT32 addr, CSC::DMD::CSCUramLoadField field, csc::UINT32 loadval)
{
    STATUS status=OK;
    csc::UINT32 val;
    switch (field) {
    case CSC::DMD::X_LOADFIELD: // X field
        loadval&=0xFFFF;        
        m_pReaderWriterRT->K2burstread(omni, R_PG_URAM6, addr, 1, &val);
        val&=0xFFFF0000;
        val=(loadval|val);
        if (status==OK) {
         m_pReaderWriterRT->K2burstwrite(omni, R_PG_URAM6, addr, 1, &val);
        }
        break;
    case CSC::DMD::Y_LOADFIELD: // Y field
        loadval=(loadval<<16);
        m_pReaderWriterRT->K2burstread(omni, R_PG_URAM6, addr, 1, &val);
        val&=0x0000FFFF;
        val=(loadval|val);
        if (status==OK) {
        m_pReaderWriterRT->K2burstwrite(omni, R_PG_URAM6, addr, 1, &val);
        }
        break;
    case CSC::DMD::Z_LOADFIELD: // Z field
        loadval&=0xFF;        
        m_pReaderWriterRT->K2burstread(omni, R_PG_URAM7, addr, 1, &val);
        val&=0xFFFFFF00;
        val=(loadval|val);
        if (status==OK) {
            m_pReaderWriterRT->K2burstwrite(omni, R_PG_URAM7, addr, 1, &val);
        }
        break;
    default:
        status=ERROR;

    }

    return status;
  
}
STATUS 
DPIN96RT::getAPGDgramOutWord (csc::UINT32 omni,CSC::DMD::CSCAPGDG dg,  csc::UINT32 addr, unsigned long long& word)
{
   csc::UINT32 outword[2];
    STATUS status=OK;

    unsigned int  rt_dg=+dg+RT_DG_M;

    status = m_pPGDg->rt_pg_get_dgram((unsigned int )OMNI0, rt_dg, (unsigned int )addr, (unsigned int ) addr, RT_DGRAM7, (unsigned int*)&outword[0]);
    if (status==ERROR) {
        return ERROR;
    }
    status |=m_pPGDg->rt_pg_get_dgram((unsigned int)OMNI0, rt_dg, (unsigned int)addr, (unsigned int ) addr,RT_DGRAM8, (unsigned int*)&outword[1]);
    if (status==OK) {
        word = (unsigned long long )(outword[1]&0x3ffff);
        word =( (word<<18) | ((unsigned long long) (outword[0]&0x3ffff)) );
    }
    return status;
  
}
STATUS 
DPIN96RT::setAPGDgramOutWord (csc::UINT32 omni, CSC::DMD::CSCAPGDG dg,  csc::UINT32 addr, unsigned long long word)
{
    csc::UINT32 outword[2];
    STATUS status=OK;

    outword[0]=word&0x3FFFF;
    outword[1]=((word>>18)&0x3FFFF);
    unsigned int  rt_dg=+dg+RT_DG_M;

    status = m_pPGDg->rt_pg_set_dgram((unsigned int)omni,rt_dg, (unsigned int) addr, (unsigned int) addr, RT_DGRAM7, (unsigned int*) &outword[0]);
    if (status==ERROR) {
        return ERROR;
    }
    status |= m_pPGDg->rt_pg_set_dgram((unsigned int)omni, rt_dg, (unsigned int)addr, (unsigned int)addr, RT_DGRAM8, (unsigned int*) &outword[1]);
  
    return status;
  
}
STATUS 
DPIN96RT::getAPGDgramInWord (csc::UINT32 omni,CSC::DMD::CSCAPGDG dg,  csc::UINT32 addr, unsigned long long& word)
{
   csc::UINT32 inword[2];
    STATUS status=OK;

    unsigned int  rt_dg=+dg+RT_DG_M;

    status = m_pPGDg->rt_pg_get_dgram((unsigned int )OMNI0, rt_dg, (unsigned int )addr, (unsigned int ) addr, RT_DGRAM4, (unsigned int*)&inword[0]);
    if (status==ERROR) {
        return ERROR;
    }
    status |=m_pPGDg->rt_pg_get_dgram((unsigned int)OMNI0, rt_dg, (unsigned int)addr, (unsigned int ) addr,RT_DGRAM5, (unsigned int*)&inword[1]);
    if (status==OK) {
        word = (unsigned long long )(inword[1]&0x3ffff);
        word =( (word<<18) | ((unsigned long long) (inword[0]&0x3ffff)) );
    }
    return status;
  
}
STATUS 
DPIN96RT::setAPGDgramInWord (csc::UINT32 omni, CSC::DMD::CSCAPGDG dg,  csc::UINT32 addr, unsigned long long word)
{
    csc::UINT32 inword[2];
    STATUS status=OK;

    inword[0]=word&0x3FFFF;
    inword[1]=((word>>18)&0x3FFFF);
    unsigned int  rt_dg=+dg+RT_DG_M;

    status = m_pPGDg->rt_pg_set_dgram((unsigned int)omni,rt_dg, (unsigned int) addr, (unsigned int) addr, RT_DGRAM4, (unsigned int*) &inword[0]);
    if (status==ERROR) {
        return ERROR;
    }
    status |= m_pPGDg->rt_pg_set_dgram((unsigned int)omni, rt_dg, (unsigned int)addr, (unsigned int)addr, RT_DGRAM5, (unsigned int*) &inword[1]);
  
    return status;
  
}


//end of APG APIs


STATUS 
DPIN96RT::loadAPGCounterGroups( CSCAPGCounterGroupBlockBase &apgCounterGrpBlk )
{
    return m_pPGCount->loadAPGCounterGroups( apgCounterGrpBlk );
}

STATUS 
DPIN96RT::loadAPGMiscCounters( CSCAPGMiscCountersGroupBase &miscCounter )
{
    return m_pPGCount->loadAPGMiscCounters( miscCounter );
}

STATUS
DPIN96RT::loadAPGDataGenInMuxes( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase )
{
  return m_pPGDg->loadAPGDataGenInMuxes( apgInMuxGroupBase );

}

STATUS
DPIN96RT::loadAPGDataSetRAM( CSCAPGDataGenRamBlockBase &apgGenRamBlockBase )
{
    return m_pPGDg->loadAPGDataSetRAM( apgGenRamBlockBase );
}


STATUS 
DPIN96RT::loadAPGScramTopoInMuxes(CSCAPGScramTopoInMuxGroupBase& scramTopoMuxes)
{
    return (m_pPGScram->loadAPGScramTopoInMuxes( scramTopoMuxes));
}

STATUS 
DPIN96RT::loadAPGScrambleRam(CSCAPGScrambleRamGroupBase& scramRam)
{     
    return (m_pPGScram->loadAPGScrambleRam( scramRam ));
}

STATUS 
DPIN96RT::loadAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam)
{
    return (m_pPGTopo->loadAPGTopoRAM(topoRam));
}

STATUS
DPIN96RT::clearCommRam(csc::UINT32 omni){
  return m_pPGCommRam->clearRam(omni);
}

STATUS
DPIN96RT::getCommRamContent(csc::UINT32 omni,
                            csc::UINT32 startAddr,
                            csc::UINT32 endAddr,
                            unsigned long long* content){

  return m_pPGCommRam->getContent(omni, startAddr, endAddr, content);
}

STATUS
DPIN96RT::setCommRamContent(csc::UINT32 omni,
                            csc::UINT32 startAddr,
                            csc::UINT32 endAddr,
                            unsigned long long* content){

  return m_pPGCommRam->setContent(omni, startAddr, endAddr, content);
}

STATUS 
DPIN96RT::getCycleCounter( csc::UINT32 omni, csc::UINT32 &counter )
{
    return m_pPGCount->getCycCntr( omni, counter );
}

// APG - APIs
STATUS DPIN96RT::setLoopCount(csc::UINT32 omni, CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 loopval)
{

    switch(lc)
    {
    case CSC::DMD::APG_LC0 : // loop counter 0
        m_pPGCount->setLoopCount0(omni, loopval);
        break;
    case CSC::DMD::APG_LC1: // loop counter 1
        m_pPGCount->setLoopCount1(omni, loopval);
        break;
    case CSC::DMD::APG_LC2: // loop counter 2
        m_pPGCount->setLoopCount2(omni, loopval);
        break;
    case CSC::DMD::APG_LC3:
        m_pPGCount->setLoopCount3(omni, loopval);
        break;
    default:
        return ERROR;
    }
   return OK;
 
}

STATUS DPIN96RT::getLoopCount0(csc::UINT32 omni, csc::UINT32 &loopVal)
{
   return m_pPGCount->getLoopCount0(omni, loopVal);
}

STATUS DPIN96RT::getLoopCount1(csc::UINT32 omni, csc::UINT32 &loopVal)
{
   return m_pPGCount->getLoopCount1(omni, loopVal);
}

STATUS DPIN96RT::getLoopCount2(csc::UINT32 omni, csc::UINT32 &loopVal)
{
   return m_pPGCount->getLoopCount2(omni, loopVal);
}

STATUS DPIN96RT::getLoopCount3(csc::UINT32 omni, csc::UINT32 &loopVal)
{
   return m_pPGCount->getLoopCount3(omni, loopVal);
}

STATUS DPIN96RT::getCounterGroupA(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   return m_pPGCount->getCounterGroupA(omni, z, y, x);
}

STATUS DPIN96RT::getCounterGroupB( csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   return m_pPGCount->getCounterGroupB(omni, z, y, x);
}

STATUS DPIN96RT::getCounterGroupC( csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   return m_pPGCount->getCounterGroupC(omni, z, y, x);
}

STATUS DPIN96RT::getCounterGroupD(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   return m_pPGCount->getCounterGroupD(omni, z, y, x);
}

STATUS DPIN96RT::getCounterGroupE(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   return m_pPGCount->getCounterGroupE(omni, z, y, x);
}

STATUS DPIN96RT::getCounterGroupF(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   return m_pPGCount->getCounterGroupF(omni, z, y, x);
}

