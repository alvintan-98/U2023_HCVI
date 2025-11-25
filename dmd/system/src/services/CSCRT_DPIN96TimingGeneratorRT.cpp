/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN96TimingGeneratorRT - low level RT library methods.
 *
 *  @author Gary L. Schaps
 *  @version 7Dec04
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   08/11/04	0.1		gschaps		created	
 *   12/07/04   0.2             hcai            change the setting of the 
 *                                              fail mode to separate the 
 *                                              role of the High comparator
 *                                              and the low comparator
 *  **********************************************************************
 */
// #include <iostream>
//##ModelId=418ACA3D0243
#include <algorithm>
#include <vector>
#include <memory>
#include <sstream>

#include <iomanip>
#include <iostream>
#include <stdlib.h>



#include "DPIN96FixtureCalLoader.h"

#include <string>
#include <map>

//--------------------------------------------------------------------------------
//
using namespace std;
using namespace CSC::DMD;
using namespace LTXC;

//--------------------------------------------------------------------------------
//


int DPIN96TimingGeneratorRT::SyncMode = 0;

//##ModelId=42015DF30139
T_CLK10_CLK2P5 DPIN96TimingGeneratorRT::F_CLK10_CLK2P5_Default[] = {{0x140}, {0}, {0}, {(csc::UINT32) FALSE}};


//----------------------------------------------------------------

//##ModelId=418ACA3D024D
DPIN96TimingGeneratorRT::DPIN96TimingGeneratorRT(Core::InstrumentInfo const * instInfo,
    DPIN96ReaderWriterRT *pReaderWriter, DPIN96HistoryRamRT* pHistoryRam,
    DPIN96VirtualPinmapRT* pVPRT) :
    m_pInstInfo(instInfo), m_pReaderWriter(pReaderWriter),
    m_pHistoryRam(pHistoryRam), m_pVPRT(pVPRT)  
{
  m_bIsExpectFmtMasked = false;
}

//##ModelId=418ACA3D026B
DPIN96TimingGeneratorRT::~DPIN96TimingGeneratorRT()
{

}


//##ModelId=418ACA3D026C
STATUS
DPIN96TimingGeneratorRT::tg_init( VenusDieId venusDieId, CSC::Services::eBpmType bpmType )
{
    //csc::UINT32 dummy ;
#if 0 && TIMING_DEBUG
    printf("TG Init Start...\n");
#endif
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);/* block 'til verilog catches up */
    //  cko  02/27/04
    //  tg_init_vp() is empty function. Init VP is done in system_init.
    //  tg_init_vp();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);
    m_pHistoryRam->tg_clr_tg_hist_ram();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);
    cal_10_2p5();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);
    init_cal_ram( venusDieId );
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);/* watchdog */
    // init_cvrn_ram();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);
    // init_drv_exp_cal();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);
    reset_per_osc();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);
    tg_init_fs_ts_value_ram();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);    
    tg_init_fmt_logic_rams();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);
    tg_reset_fifos();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);
    tg_init_misc();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);
    tg_init_ss();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);
    tg_init_period_mem();
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);
    // tg_init_sync_chan();
    //dummy = K2read(OMNI0, R_OM_VP_RAM0);
    set_sf_pf_anc(bpmType);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0); 
    init_CALRAM_TDR_structures( venusDieId );
    return OK;
}


//##ModelId=418ACA3D0281
void
DPIN96TimingGeneratorRT::init_cal_ram( VenusDieId venusDieId )
{
    DPIN96FixtureCalLoader fixtureCalLoader ( m_pInstInfo );
    fixtureCalLoader.init_cal_ram ( venusDieId, 0, dpin96::IC_VPM_IO_CHAN_NUM );
}


//##ModelId=418ACA3D028A
void
DPIN96TimingGeneratorRT::reset_per_osc()
{
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_DFLT_PER_VAL, RT_TG_DEFAULT_PERIOD);
    m_pReaderWriter->K2write(ALL_OMNI,R_SYS_DUMMY, 0x0);
    m_pReaderWriter->K2write(ALL_OMNI,R_SYS_DUMMY, 0x0);
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_STRT_PER, 0x1);
}

//##ModelId=418ACA3D028B
STATUS
DPIN96TimingGeneratorRT::tg_init_fs_ts_value_ram()
{
    csc::UINT32 i ;
    csc::UINT32 timbuf[S_TG_TS_RAM_A] ;
    csc::UINT32 fmtbuf[S_TG_FS_RAM_A] ;
    m_pVPRT->vp_set_vp(RT_VP_SYS_CH);
    /* all DL */
    for ( i = 0; i < S_TG_TS_RAM_A; i++ ) {
        fmtbuf[i] = RT_FMT_DL; 
        timbuf[i]=(i%4)*RT_TG_DEFAULT_PERIOD/4;
    }

    /* cko fix for compilation error 
    K2burstwrite(ALL_OMNI, R_TG_FS_RAM_A, 0, S_TG_FS_RAM_A, (void*)fmtbuf);
    K2burstwrite(ALL_OMNI, R_TG_FS_RAM_B, 0, S_TG_FS_RAM_B, (void*)fmtbuf);
    K2burstwrite(ALL_OMNI, R_TG_FS_RAM_C, 0, S_TG_FS_RAM_C, (void*)fmtbuf);
    K2burstwrite(ALL_OMNI, R_TG_FS_RAM_D, 0, S_TG_FS_RAM_D, (void*)fmtbuf);
	
    K2burstwrite(ALL_OMNI, R_TG_TS_RAM_A, 0, S_TG_TS_RAM_A, (void*)timbuf);
    K2burstwrite(ALL_OMNI, R_TG_TS_RAM_B, 0, S_TG_TS_RAM_B, (void*)timbuf);
    K2burstwrite(ALL_OMNI, R_TG_TS_RAM_C, 0, S_TG_TS_RAM_C, (void*)timbuf);
    K2burstwrite(ALL_OMNI, R_TG_TS_RAM_D, 0, S_TG_TS_RAM_D, (void*)timbuf);
    */	
       	
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_FS_RAM_A, 0, S_TG_FS_RAM_A, (csc::UINT32*)fmtbuf);
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_FS_RAM_B, 0, S_TG_FS_RAM_B, (csc::UINT32*)fmtbuf);
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_FS_RAM_C, 0, S_TG_FS_RAM_C, (csc::UINT32*)fmtbuf);
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_FS_RAM_D, 0, S_TG_FS_RAM_D, (csc::UINT32*)fmtbuf);
	
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_TS_RAM_A, 0, S_TG_TS_RAM_A, (csc::UINT32*)timbuf);
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_TS_RAM_B, 0, S_TG_TS_RAM_B, (csc::UINT32*)timbuf);
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_TS_RAM_C, 0, S_TG_TS_RAM_C, (csc::UINT32*)timbuf);
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_TS_RAM_D, 0, S_TG_TS_RAM_D, (csc::UINT32*)timbuf);
	
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    return OK;
}

//##ModelId=418ACA3D0293
void
DPIN96TimingGeneratorRT::tg_init_fmt_logic_rams()
{
	/*Following the KI model (and a good measure of housekeeping, 
	drive formats occupy the lower half of format
	logic ram and expect formats take the upper half. There is nothing in OMNI
	that makes that a necessity, any location may be either a drive or an expect
	format and that is determined solely by content and not location. OC
	*/

//hcai 03/07/2005
  //IMPORT NOTE:
  //When updating the content of format logic ram, 
  //please make sure that image of fmt logic ram in the constructor of
  //the CSCTM_OmniFormatIndexMap class synches up with this in order for
  //diamond compiler and linker to work correctly, the change is done for
  //CR CSC00048061

	int i;
	unsigned long long ram0, ram1 ;
	RtTgFmt fmt ;
        
	m_pVPRT->vp_set_vp(RT_VP_SYS_CH);

        //DIAMOND USED FORMAT
        ram0 =  L<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_) ;
	fmt = RT_FMT_DL;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "DL" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2L - Drive Low";
	

        //DIAMOND USED FORMAT
        ram0 = H<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(H<<SCAL_) ;
	fmt = RT_FMT_DH;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "DH" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2H - Drive High";
	

	ram0 = AD_M<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(AD_M<<SCAL_) ;
	fmt = RT_FMT_DADDR_M;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_ADDR_M" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2ADDR_M - Drive Address Gen. M";	
	
	
	ram0 = AD_N<<DD_  ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(AD_N<<SCAL_) ;
	fmt = RT_FMT_DADDR_N;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_ADDR_N" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2ADDR_N - Drive Address Gen. N";
	
	
	ram0 = DG_M<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(DG_M<<SCAL_) ;
	fmt = RT_FMT_DDG_M;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_M" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2DG_M - Drive Data Gen M";
	
	
	ram0 = DG_N<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(DG_N<<SCAL_);
	fmt = RT_FMT_DDG_N;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_N" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2DG_N - Drive Data Gen N";
	
	
	ram0 = DG_O<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(DG_O<<SCAL_) ;
	fmt = RT_FMT_DDG_O;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_O" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2DG_O - Drive Data Gen O";
	
	
	ram0 = DG_P<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(DG_P<<SCAL_) ;
	fmt = RT_FMT_DDG_P;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_P" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2DG_P - Drive Data Gen P";


        //DIAMOND USED FORMAT
        //The HIZ state will not follow the previous, because
        //in the case of double pulse mode, the HIZ mode from
        //the previous edge might be high which will cause the
        //whole cycle to be HIZed instead of driver enabled
        ram0 = (LV_M<<DD_); 
	ram1 = (H<<DE_)|(H<<IGNF_)|(LV_M<<SCAL_) ;
	fmt = RT_FMT_DLV_M;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_M" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2LV_M - Drive LVM M";	
	

        //DIAMOND USED FORMAT
	ram0 = (LV_N<<DD_);
	ram1 = (H<<DE_)|(H<<IGNF_)|(LV_N<<SCAL_) ;
	fmt = RT_FMT_DLV_N;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_N" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2LV_N - Drive LVM N";
	
	
	ram0 = LV_O<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(LV_O<<SCAL_) ;
	fmt = RT_FMT_DLV_O;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_O" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2LV_O - Drive LVM O";
	
	
	//ram0 = LV_P<<DD_ ;
	//ram1 = (H<<DE_)|(H<<IGNF_)|(LV_P<<SCAL_) ;
	//fmt = RT_FMT_DLV_P;
	//m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	//m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	//m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	//m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	//m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	//m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_P" ;
	//m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2LV_P - Drive LVM P";
	
	
	ram0 = SRC1<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(SRC1<<SCAL_) ;
	fmt = RT_FMT_DSRC1;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_SS1" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2_SS1 - Drive Source Select Bit 1";	
	
	
	ram0 = SRC2<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(SRC2<<SCAL_) ;
	fmt = RT_FMT_DSRC2;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_SS2" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2_SS2 - Drive Source Select Bit 2";
		
	
	
	ram0 = FMUX<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(SRC1<<FMX_)|(SRC1<<SCAL_);
	fmt = RT_FMT_DDF;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_FMUX" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2FMUX - Drive Fail Mux - Flex Gate at mapinit default";
			
	ram0 = (H<<HZ_ )|( PREV << DD_) ;
	ram1 = (H<<DE_)|(H<<IGNF_) ;
	fmt = RT_FMT_DZ;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_HZ" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2HiZ";	

	ram0 = FMUX<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(SRC1<<FMX_)|(SRC1<<SCAL_);
	fmt = RT_FMT_DDF;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_FMUX" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2FMUX - Drive Fail Mux - Flex Gate at mapinit default";
			
	
	//This format is specifically made for Kalos as the misc bit
        //of the omni might be linked to the Pin Electronics to generate
        //a VIHH situation, for Diamond, VIHH is not done in this way 
        //use this spot for another format that Diamond would use
        //ram0 = (H<<MSC )|( PREV << DD);
	//ram1 = (H<<DE_)|(H<<IGNF_)|(H<<SCAL_);
	//fmt = RT_FMT_DVHH;
	//m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	//m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	//m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	//m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	//m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	//m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "DVHH" ;
	//m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2VHH - Drive VHH";

	ram0 = ((INV_|AD_M)<<DD_);
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|AD_M)<<SCAL_) ;
	fmt = RT_FMT_DADDR_M_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_ADR_M_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2ADR_M_ - Drive Invert Address Gen M";	
	
	ram0 = ((INV_|AD_N)<<DD_);
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|AD_N)<<SCAL_) ;
	fmt = RT_FMT_DADDR_N_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_ADR_N_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2ADR_N_ - Drive Invert Address Gen N";
	
        //DIAMOND USED FORMAT
	//This format does the same thing as DLV_N but keeping the 
        //HIZ state from the previous edge
        ram0 = (LV_N<<DD_)|(PREV<<HZ_);
	ram1 = (H<<DE_)|(H<<IGNF_)|(LV_N<<SCAL_) ;
	fmt = RT_FMT_DLV_N_PRE_Z;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_N_PRE_Z" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2LV_N_PRE_Z - Drive LVM N, keeping the HIZ state from the previous edge";

        //DIAMOND USED FORMAT
	//This format does the same thing as DLV_N_ but keeping the 
        //HIZ state from the previous edge
        ram0 = ((INV_|LV_N)<<DD_)|(PREV<<HZ_);
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|LV_N)<<SCAL_) ;
	fmt = RT_FMT_DLV_N__PRE_Z;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_N__PRE_Z" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2LV_N__PRE_Z - Drive Invert LVM N while keeping the previous HIZ";

	
        /* drv inv */		
	ram0 = (INV_|DG_M)<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|DG_M)<<SCAL_);
	fmt = RT_FMT_DDG_M_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_M_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2DG_M_ - Drive Invert Data Gen M";
	
	
	ram0 = (INV_|DG_N)<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|DG_N)<<SCAL_) ;
	fmt = RT_FMT_DDG_N_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_N_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2DG_N_ - Drive Invert Data Gen N";
	
	
	ram0 = (INV_|DG_O)<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|DG_O)<<SCAL_);
	fmt = RT_FMT_DDG_O_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_O_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2DG_O_ - Drive Invert Data Gen O";
	
	
	ram0 = (INV_|DG_P)<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|DG_P)<<SCAL_);
	fmt = RT_FMT_DDG_P_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_P_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2DG_P_ - Drive Invert Data Gen P";
	
	
	ram0 = ((INV_|LV_M)<<DD_);
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|LV_M)<<SCAL_);
	fmt = RT_FMT_DLV_M_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_M_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2LV_M_ - Drive Invert LVM M";
	
	//DIAMOND USED FORMAT
        ram0 = ((INV_|LV_N)<<DD_);

	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|LV_N)<<SCAL_) ;
	fmt = RT_FMT_DLV_N_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_N_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2LV_N_ - Drive Invert LVM N";
	
	
	ram0 = (INV_|LV_O)<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|LV_O)<<SCAL_) ;
	fmt = RT_FMT_DLV_O_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_O_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2LV_O_ - Drive Invert LVM O";
	
	
	ram0 = (INV_|LV_P)<<DD_  ;
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|LV_P)<<SCAL_) ;
	fmt = RT_FMT_DLV_P_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_P_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2LV_P_ - Drive Invert LVM P";	
	
	
	ram0 = (INV_|SRC1)<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|SRC1)<<SCAL_);
	fmt = RT_FMT_DSRC1_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_SS1_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2_SS1_ - Drive Invert Source Select Bit 1";
	
	
	ram0 = (INV_|SRC2)<<DD_ ;
	ram1 = (H<<DE_)|(H<<IGNF_)|((INV_|SRC2)<<SCAL_);
	fmt = RT_FMT_DSRC2_;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_SS2_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "G2_SS2_ - Drive Invert Source Select Bit 2";	
	
	
        //DIAMOND USED FORMAT
        ram0 = (LV_M<<HZ_ )|( PREV << DD_) ;
	ram1 = (H<<DE_)|(H<<IGNF_)|(LV_M<<SCAL_) ;
	fmt = RT_FMT_LVM_HIZ;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "LVM_HIZ" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "LVM HiZ";

#define PREV_D_Z_MSC ((PREV<< DD_)|(PREV<<HZ_)|(PREV<<MSC_))
	
	
	ram0 = PREV_D_Z_MSC ; 
	ram1 = (H<<CW_); 
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EL) ;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "EL" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Low";
	
	
	ram0 = (H<<LC_)|(H<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use        
	//ram1 = H<<CW_|H<<SCAL_|H<<FF_ ;
        //FAIL MODE changes
        ram1 = H<<CW_|H<<SCAL_;
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EH); 
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "EH" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect High";	
	
	
	ram0 = (AD_M<<LC_)|(AD_M<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(AD_M<<SCAL_)|(AD_M<<FF_);
        //FAIL MODE changes
        ram1 = (H<<CW_)|(AD_M<<SCAL_);
        fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EADDR_M); 
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_ADDR_M" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect address gen M";
	
	
	ram0 = (AD_N<<LC_)|(AD_N<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(AD_N<<SCAL_)|(AD_N<<FF_) ;
        //FAIL MODE changes
	ram1 = (H<<CW_)|(AD_N<<SCAL_);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EADDR_N);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_ADDR_N" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect address gen N";
	
	
	ram0 = (DG_M<<LC_)|(DG_M<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(DG_M<<SCAL_)|(DG_M<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|(DG_M<<SCAL_);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_M);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_M" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Data gen M";
	
	
	ram0 = (DG_N<<LC_)|(DG_N<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(DG_N<<SCAL_)|(DG_N<<FF_) ;
        //FAIL MODE changes
	ram1 = (H<<CW_)|(DG_N<<SCAL_);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_N);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_N" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Data gen N";
	
	
	ram0 = (DG_O<<LC_)|(DG_O<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(DG_O<<SCAL_)|(DG_O<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|(DG_O<<SCAL_);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_O);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_O" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Data gen O";
	
	
	ram0 = (DG_P<<LC_)|(DG_P<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(DG_P<<SCAL_)|(DG_P<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|(DG_P<<SCAL_);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_P);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_P" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Data gen P";
	
	
	ram0 = (LV_M<<LC_)|(LV_M<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(LV_M<<SCAL_)|(LV_M<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|(LV_M<<SCAL_);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_ELV_M);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_M" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect LV M";
	
	//DIAMOND USED FORMAT
	ram0 = (LV_N<<LC_)|(LV_N<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(LV_N<<SCAL_)|(LV_N<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|(LV_N<<SCAL_);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELV_N) ;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_N" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect LV N";
	
	
	ram0 = (LV_O<<LC_)|(LV_O<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(LV_O<<SCAL_)|(LV_O<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|(LV_O<<SCAL_);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_ELV_O);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_O" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect LV O";
	
	
	ram0 = (LV_P<<LC_)|(LV_P<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(LV_P<<SCAL_)|(LV_P<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|(LV_P<<SCAL_);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELV_P);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_P" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect LV P";
	
	
	ram0 = (SRC1<<LC_)|(SRC1<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(SRC1<<SCAL_)|(SRC1<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|(SRC1<<SCAL_);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_ESRC1);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_SS1" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Source Select Bit 1";
	
	
	ram0 = (SRC2<<LC_)|(SRC2<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(SRC2<<SCAL_)|(SRC2<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|(SRC2<<SCAL_);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ESRC2);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_SS2" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Source Select Bit 2";
	
	//DIAMOND USED FORMAT
	ram0 = PREV_D_Z_MSC ;
	ram1 = (H<<OW_)|(H<<IGNF_);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_OW);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "OW" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Open Window";
	
	//DIAMOND USED FORMAT
	ram0 = (L<<LC_)|(L<<HC_)|PREV_D_Z_MSC ;
	ram1 = (H<<IGNF_)|(H<<CW_) ;
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_DC);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "DC" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Don't Care";
	

        //DIAMOND USED FORMAT
	ram0 = (H<<LC_)|(L<<HC_)|PREV_D_Z_MSC ;
	ram1 = (H<<CW_)|(H<<SCAL_);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EM);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "EM" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Midband";

	/* exp inv */
	ram0 = ((INV_|AD_M)<<LC_)|((INV_|AD_M)<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|AD_M)<<SCAL_)|((INV_|AD_M)<<FF_) ;
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|AD_M)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EADDR_M_) ;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_AD_M_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert Address Gen M";

	ram0 = ((INV_|AD_N)<<LC_)|((INV_|AD_N)<<HC_)|PREV_D_Z_MSC;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|AD_N)<<SCAL_)|((INV_|AD_N)<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|AD_N)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EADDR_N_);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_AD_N_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert Address Gen N";
	
	ram0 = ((INV_|DG_M)<<LC_)|((INV_|DG_M)<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|DG_M)<<SCAL_)|((INV_|DG_M)<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|DG_M)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_M_) ;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_M_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert Data Gen M";
	
	ram0 = ((INV_|DG_N)<<LC_)|((INV_|DG_N)<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|DG_N)<<SCAL_)|((INV_|DG_N)<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|DG_N)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_N_);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_N_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert Data Gen N";
	
	ram0 = ((INV_|DG_O)<<LC_)|((INV_|DG_O)<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|DG_O)<<SCAL_)|((INV_|DG_O)<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|DG_O)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_EDG_O_);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_O_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert Data Gen O";
	
	ram0 = ((INV_|DG_P)<<LC_)|((INV_|DG_P)<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|DG_P)<<SCAL_)|((INV_|DG_P)<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|DG_P)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_EDG_P_);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_P_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert Data Gen P";
	
	ram0 = ((INV_|LV_M)<<LC_)|((INV_|LV_M)<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|LV_M)<<SCAL_)|((INV_|LV_M)<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|LV_M)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELV_M_);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_M_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert LV M";
	
	ram0 = ((INV_|LV_N)<<LC_)|((INV_|LV_N)<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|LV_N)<<SCAL_)|((INV_|LV_N)<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|LV_N)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELV_N_);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_N_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert LV N";
	
	ram0 = ((INV_|LV_O)<<LC_)|((INV_|LV_O)<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|LV_O)<<SCAL_)|((INV_|LV_O)<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|LV_O)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELV_O_);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_O_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert LV O";
	
	ram0 = ((INV_|LV_P)<<LC_)|((INV_|LV_P)<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|LV_P)<<SCAL_)|((INV_|LV_P)<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|LV_P)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_ELV_P_);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_P_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert LV P";

	ram0 = ((INV_|SRC1)<<LC_)|((INV_|SRC1)<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|SRC1)<<SCAL_)|((INV_|SRC1)<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|SRC1)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ESRC1_);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_SS1_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert Source Select 1";
	
	ram0 = ((INV_|SRC2)<<LC_)|((INV_|SRC2)<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|((INV_|SRC2)<<SCAL_)|((INV_|SRC2)<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|((INV_|SRC2)<<SCAL_);
	ram1 |= (ram0 & 0x1000000)?LC_INV_:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ESRC2_);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_SS2_" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Invert Source Select 2";
	
	
        //DIAMOND USED FORMAT
	ram0 = (LV_N<<LC_)|(LV_N<<HC_)|PREV_D_Z_MSC;
        //hcai 12/6/2004 modified for independent compare of the high comparator 
        //and low comparator CR CSC00046482
        //piped the data from LVN to the force fail bit so expect high will only
        //look at the high compare and expect low will only look at the low 
        //compare
	//ram1 = (H<<CW_)|(LV_O<<IGNF_)|(LV_N<<FF_)|(LV_N<<SCAL_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|(LV_O<<IGNF_)|(LV_N<<SCAL_);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELVN_MLO);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "ELVN_MLO" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Data Mask - Data from LV_N mask from LV_O";
	
	
	ram0 = (SRC1<<LC_)|(SRC1<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_)|(SRC2<<IGNF_)|(SRC1<<SCAL_)|(SRC1<<FF_);
        //FAIL MODE changes
	ram1 = (H<<CW_)|(SRC2<<IGNF_)|(SRC1<<SCAL_);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_EDMDUT);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "EDMDUT" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Data Mask Multi DUT - Data from SS1 mask from SS2";
	
/*	
	ram0 = (SRC1<<LC_)|PREV_D_Z_MSC ;
	ram1 = (H<<CW_);
	fmt = RT_TG_FMT_LGC_MASK&RT_FMT_ED_LC;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "ED_LC" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Data Lo Cmp,Ignore Hi Cmp, see TG_FMT_FAIL_MOD";

	ram0 = (SRC1<<HC_)|PREV_D_Z_MSC ;
	ram1 = (H<<CW_)|(H<<FF_)|(H<<SCAL_);
	fmt = RT_TG_FMT_LGC_MASK&RT_FMT_ED_HC;
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "ED_HC" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Data Hi Cmp,Ignore Lo Cmp, see TG_FMT_FAIL_MOD";

*/
	ram0 = (DG_M<<LC_)|(DG_M<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_) |(LV_M<<IGNF_)|(DG_M<<FF_) ;
        //FAIL MODE changes
	ram1 = (H<<CW_) |(LV_M<<IGNF_);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_MASK_M);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "MASK_M" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect DG_M, MASK LVM";

	ram0 = (DG_N<<LC_)|(DG_N<<HC_)|PREV_D_Z_MSC ;
        //The fail mode is set up to generate fail using only
        //1 voltage level, this mode uses FF to chose which 
        //voltage to use
	//ram1 = (H<<CW_) |(LV_M<<IGNF_)|(DG_N<<FF_) ;
        //FAIL MODE changes
	ram1 = (H<<CW_) |(LV_M<<IGNF_);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_MASK_N);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "MASK_N" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect DG_N, MASK LVM";


        //DIAMOND USED FORMAT
	ram0 = (H<<HC_)|PREV_D_Z_MSC ;
	ram1 = (H<<CW_)|(H<<FF_)|(H<<SCAL_);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_EV);
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "EV" ;
	m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Expect Valid";

	if ( RT_FMT_E_SPR > RT_FMT_E_SPR_END ){
            CSCWarningOutOfRangeException e;
            e.setFormattedMessage(e.getFormat(),
                                  "Format Logic Ram Entry",
                                  0,
                                  RT_FMT_E_SPR_END);
            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
            msg->output(csc::Warning_T, e.getMessage().c_str());
        }
	i = RT_FMT_E_SPR & RT_TG_FMT_LGC_MASK ;
	lastFmt = i-1 ;
	while ( i < ( RT_FMT_E_SPR_END & RT_TG_FMT_LGC_MASK ) ) {
		printf("spare format %d initialized to DC\n", i);
		ram0 =  PREV_D_Z_MSC ;
		ram1 = H<<IGNF_ ;
		fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & i);
		m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
		m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
		m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
		m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
		m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
		m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "DC" ;
		m_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc =  "Spare - initialized to DC";	
		i++;
	}
        
        //for debugging purposes only
        #ifdef TIMING_DEBUG
        for(i = 0; i<FMT_LGC_ENTERIES; i++){
          printf("fmt_nmemonic       : %s\n", m_fmtLgcData[i].fmt_nmemonic);
          //printf("fmt_desc           : %s\n", m_fmtLgcData[i].fmt_desc);
          printf("fmt_lgc_mem_index  : %d\n", m_fmtLgcData[i].fmt_lgc_mem_indx);
          cout <<"fmt_lgc_ram_0      : " << bitset<24>(m_fmtLgcData[i].fmt_lgc0) << endl;
          cout <<"fmt_lgc_ram_1      : " << bitset<32>(m_fmtLgcData[i].fmt_lgc1) << endl;
          cout << endl;
        }
        #endif

    m_pVPRT->vp_set_vp(RT_VP_NULL);
}

//##ModelId=418ACA3D029D
void
DPIN96TimingGeneratorRT::tg_reset_fifos()
{
    csc::UINT32 p[S_TG_A_FF_DRV_DAT] ;

    memset(p,'\0', S_TG_A_FF_DRV_DAT * sizeof(int) );	
    m_pVPRT->vp_set_vp(RT_VP_SYS_CH);
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_A_FF_DRV_DAT, 0, S_TG_A_FF_DRV_DAT, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_B_FF_DRV_DAT, 0, S_TG_B_FF_DRV_DAT, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_C_FF_DRV_DAT, 0, S_TG_C_FF_DRV_DAT, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_D_FF_DRV_DAT, 0, S_TG_D_FF_DRV_DAT, p );
	
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_A_FF_EXP_DAT, 0, S_TG_A_FF_EXP_DAT, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_B_FF_EXP_DAT, 0, S_TG_B_FF_EXP_DAT, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_C_FF_EXP_DAT, 0, S_TG_C_FF_EXP_DAT, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_D_FF_EXP_DAT, 0, S_TG_D_FF_EXP_DAT, p );

    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_A_FF_DRV_VRN, 0, S_TG_A_FF_DRV_VRN, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_B_FF_DRV_VRN, 0, S_TG_B_FF_DRV_VRN, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_C_FF_DRV_VRN, 0, S_TG_C_FF_DRV_VRN, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_D_FF_DRV_VRN, 0, S_TG_D_FF_DRV_VRN, p );
	
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_A_FF_EXP_VRN, 0, S_TG_A_FF_EXP_VRN, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_B_FF_EXP_VRN, 0, S_TG_B_FF_EXP_VRN, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_C_FF_EXP_VRN, 0, S_TG_C_FF_EXP_VRN, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_D_FF_EXP_VRN, 0, S_TG_D_FF_EXP_VRN, p );
	
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_A_FF_STB, 0, S_TG_A_FF_STB, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_B_FF_STB, 0, S_TG_B_FF_STB, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_C_FF_STB, 0, S_TG_C_FF_STB, p );
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_D_FF_STB, 0, S_TG_D_FF_STB, p );
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    return;
}

//##ModelId=418ACA3D02A7
void
DPIN96TimingGeneratorRT::tg_init_misc()
{
    int i ;
    m_pVPRT->vp_set_vp(RT_VP_SYS_CH);
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_FMT_DRV_DD, 0x0 ); /*init formatter flops*/
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_FMT_DRV_HIZ, 0x0 );
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_FMT_DRV_MISC, 0x0 );
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_FMT_EXP_HIZ, 0x0 );
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_FMT_EXP_WIND, 0x0 );
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_SW_CLK_SRC, 0x0 );
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_FMT_RST_EN, 0x0); /* Disable pg_reset of all formatter flip-flops */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_FMT_HIZ_MOD, 0x1); /* Enable hiz format control by drive edge */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_DBG_LO_CMPR, 0x0); /* normal operation of error loop - at PE */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_DBG_HI_CMPR, 0x0); /* normal operation of error loop - at PE */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_HST_MOD, 0xf); /* expect data gets stored in history ram */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_SCF_CMP, 0x17); /* scf - ask brian */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_EVEN_ODD_CH_MX_MOD, DEF_VAL_MUX_MODE); /* don't come out muxing */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_EDGES_DIS, 0x0); /* enable all edges */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_FAIL_MX_PF, RT_TG_FLEX_DDF); /* tb_init.v does 'OR' r18t5_fail_mux_bit and pf */
    for ( i = 0 ; i < S_TG_LATE_FF_RAM - 1 ; i++ )
        m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_LATE_FF_RAM, i, 0); /* debug only */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_DBG_SW_CFG, 0); /* mux0 and mux1, pw and setup times, cal to replace later */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_DBG_SW_MX, 0); /* starts state machine to control sw asic, bang on it for the hech of it */
    //hcai 12/6/2004 added for independent compare of the high comparator 
    //and low comparator CR CSC00046482 on the 'D' edge only
    //m_pReaderWriter->K2write(ALL_OMNI, R_TG_FMT_FAIL_MOD, RT_TG_INIT_IGN_FAIL_MOD_SEP_LC_HC_D);
    //revert the fail mode to normal or valid mode to see what the original reason for
    //separate HC/LC is
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_FMT_FAIL_MOD, RT_TG_INIT_IGN_FAIL_MOD_EXP_VLD);
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_OUT_MX_A, 0x2); /* this routes data into the omni (the tg slice) from  */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_OUT_MX_B, 0x3); /* four possible sources, i think... */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_OUT_MX_C, 0x4);
    //m_pReaderWriter->K2write(ALL_OMNI, R_TG_OUT_MX_D, 0x5); //Old timing system
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_OUT_MX_D, 0x1);   //New Timing system from 1.5.1
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_DBG_SS_DATA_MX, 0x0 ); /* format data inject from ss bus to replace
								      data that normally comes from pg data data
								      sources */
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_VRN_SDB_MOD, (SyncMode)?1:0 ); /* 5ns tg refire rate */
    m_pVPRT->vp_set_vp(RT_VP_NULL);
}

//##ModelId=418ACA3D02A8
void
DPIN96TimingGeneratorRT::tg_init_ss()
{
    int i;
    m_pVPRT->vp_set_vp(RT_VP_SYS_CH);
    /* this inits both ss bits to same selection */
    for ( i = 0; i < S_TG_SS_RAM; i++ )
        m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_SS_RAM, i, (i%16)|((i%16)<<4) );
    m_pVPRT->vp_set_vp(RT_VP_NULL);
}

//##ModelId=418ACA3D02A9
STATUS
DPIN96TimingGeneratorRT::tg_init_period_mem()
{
    int i, timbuf[S_TG_PER_RAM];
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    for ( i = 0 ; i < S_TG_PER_RAM ; i++ ) timbuf[i] = RT_TG_DEFAULT_PERIOD;
        m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_PER_RAM, 0, S_TG_PER_RAM, (csc::UINT32*)&timbuf);
    return OK;
}


/* this is to be called by the mode switching code AFTER
m_iNOmni has been assigned the final value.
The mode switching code is that code is is called upon
to change the 'ganging' of omni's  */
//##ModelId=418ACA3D02AA
void
DPIN96TimingGeneratorRT::set_sf_pf_anc(CSC::Services::eBpmType bpmType)
{
    csc::UINT32 omni = m_iNOmni ;

    if (bpmType == CSC::Services::ebpmVer2)
    {
        m_pReaderWriter->K2write( OMNI, R_PG_SF_DEL_2,     0x0 );
        m_pReaderWriter->K2write( OMNI, R_PG_SF_BACK_DEL_2,0x0 );
        m_pReaderWriter->K2write( OMNI, R_PG_PF_STRT,      0x1 );
        m_pReaderWriter->K2write( OMNI, R_PG_SF_STRT,      0x1 );
        m_pReaderWriter->K2write( OMNI, R_PG_PF_END,       0x0 );
        m_pReaderWriter->K2write( OMNI, R_PG_SF_END,       0x0 );
        for ( omni = OMNI0 ; omni < (csc::UINT32)m_iNOmni+OMNI0 ; omni++ ) {
            //  b - c = 21 (outside delay)
            //  a + b = 30
            m_pReaderWriter->K2write(omni, R_PG_SF_IN_DEL, 30 - omni );       // d
            m_pReaderWriter->K2write(OMNI, R_PG_SF_DEL, 0);                   // c
            m_pReaderWriter->K2write(OMNI, R_PG_SF_BACK_DEL, 30);             // b
            m_pReaderWriter->K2write(OMNI, R_PG_SF_BACK_OUT_DEL, 0);          // a
            m_pReaderWriter->K2write(OMNI0, R_PG_DEL_MX, 0x1); 
            m_pReaderWriter->K2write(OMNI1, R_PG_DEL_MX, 0x0); 
        }
    }
    else
    {
    // cko this is for DPIN96  CR25939
    m_pReaderWriter->K2write( OMNI, R_PG_SF_DEL_2,     0x0 );
    m_pReaderWriter->K2write( OMNI, R_PG_SF_BACK_DEL_2,0x0 );
    m_pReaderWriter->K2write( OMNI, R_PG_PF_STRT,      0x1 );
    m_pReaderWriter->K2write( OMNI, R_PG_SF_STRT,      0x1 );
    m_pReaderWriter->K2write( OMNI, R_PG_PF_END,       0x0 );
    m_pReaderWriter->K2write( OMNI, R_PG_SF_END,       0x0 );

    for ( omni = OMNI0 ; omni < (csc::UINT32)m_iNOmni+OMNI0 ; omni++ ) {
        m_pReaderWriter->K2write(omni, R_PG_SF_IN_DEL, 30 - omni );
        m_pReaderWriter->K2write(OMNI, R_PG_SF_DEL, 0x1); 
        m_pReaderWriter->K2write(OMNI, R_PG_SF_BACK_DEL, 0x16); 
        m_pReaderWriter->K2write(OMNI, R_PG_SF_BACK_OUT_DEL, 0x8); 
        m_pReaderWriter->K2write(OMNI0, R_PG_DEL_MX, 0x1); 
        m_pReaderWriter->K2write(OMNI1, R_PG_DEL_MX, 0x0); 
    }
}
}

//##ModelId=418ACA3D02B1
/* this function init CALRAM & TDR Flash structures */
void
DPIN96TimingGeneratorRT::init_CALRAM_TDR_structures( VenusDieId venusDieId )
{
    int ch, sl, fmt;
    UINT T;

    DPIN96FixtureCalLoader fixCalLoader ( m_pInstInfo );

    unsigned int defaultDrvCal = fixCalLoader.defaultCalValue ( venusDieId.getType ( ), "Drive" );
    unsigned int defaultCmpCal = fixCalLoader.defaultCalValue ( venusDieId.getType ( ), "Strobe" );

    for (ch=0; ch<N_OMNI_CHNL; ch++) {
        F_RiseTimeRef[ch].val = 0;
        F_RiseTimeRef[ch].valid = FALSE;
        for (sl=0; sl<N_SLICES_x18; sl++) {
            F_Paths[sl][ch].val = 0;
            F_Paths[sl][ch].valid = TRUE;
            g_muxMode[sl][ch] = MUX_MODE_OFF;
	    for (T=T1; T<=T4; T++ ) {
                for (fmt=0; fmt<4; fmt++) { /* init DRV base formats */
                    F_CAL_RAM_MUX_OFF[sl][ch][T][fmt].val	= defaultDrvCal;
                    F_CAL_RAM_MUX_OFF[sl][ch][T][fmt].valid = TRUE;
                    F_CAL_RAM_MUX_ON [sl][ch][T][fmt].val	= defaultDrvCal;
                    F_CAL_RAM_MUX_ON [sl][ch][T][fmt].valid	= TRUE;
                }
                for (fmt=4; fmt<7; fmt++) { /* init CMP base formats */
                    F_CAL_RAM_MUX_OFF[sl][ch][T][fmt].val	= defaultCmpCal;
                    F_CAL_RAM_MUX_OFF[sl][ch][T][fmt].valid = TRUE;
                    F_CAL_RAM_MUX_ON [sl][ch][T][fmt].val	= defaultCmpCal;
                    F_CAL_RAM_MUX_ON [sl][ch][T][fmt].valid = TRUE;
                }
            }
        }
    }
}

void
DPIN96TimingGeneratorRT::tg_setFormatLogic(csc::UINT32* vplist, 
                                 int offset, 
                                 fmtLgcMem& ram0,
				 fmtLgcMem& ram1)
{
#ifndef RT_TG_DISABLE_ERR_CHECK
	    if ( vplist == NULL ) {
		CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::rt_setFormatLogic() - bad vplist.");
		e.setFormattedMessage(e.getFormat(), " bad vplist.");
		THROW_FORMAT(e);
	    }
	    if ( ram0.size() != ram1.size() ) {
		CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::rt_setFormatLogic() - size mismach in ram images.");
		e.setFormattedMessage(e.getFormat(), " size mismach in ram images.");
		THROW_FORMAT(e);
	    }
	    if ( offset + ram0.size() > S_TG_FMT_LOG_RAM0 ) {
		CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::rt_setFormatLogic() - format logic memory boundary overflow requested");
		e.setFormattedMessage(e.getFormat(), " format logic memory boundary overflow requested.");
		THROW_FORMAT(e);
	    }
#endif
	m_pVPRT->vp_set_vp(vplist[1]);
	m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_FMT_LOG_RAM0, offset, ram0.size(), &ram0[0] );
	m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_FMT_LOG_RAM1, offset, ram1.size(), &ram1[0] );
}

// 32_to_64_porting
//##ModelId=418ACA3D02B2
STATUS 
DPIN96TimingGeneratorRT::tg_set_chan_ena_dis_edge(csc::UINT32* vplist, RtTgEnaDis* enaDisFlag)
{
    int chans, i;
    STATUS status = OK;
#ifndef RT_TG_DISABLE_ERR_CHECK
    if ( vplist == NULL ) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_chan_ena_dis_edge() - bad vplist.");
        e.setFormattedMessage(e.getFormat(), " bad vplist.");
        THROW_FORMAT(e);
    }
    if ( status != OK ) return ERROR;
#endif
    chans = *vplist; 
    vplist++;
    for ( i = 0; i < chans; i++, vplist++ ) {
        m_pVPRT->vp_set_vp(*vplist);
        m_pReaderWriter->K2write(ALL_OMNI, R_TG_EDGES_DIS, (*enaDisFlag==RT_TG_DISABLE)?M_TG_EDGES_DIS:0x0);
    }
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    return status; 
}

//##ModelId=418ACA3D02C5
STATUS
DPIN96TimingGeneratorRT::tg_set_t1(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
    return tg_set_get_Tn(vplist, tset_addr, timVal, T1, 0);
}

//##ModelId=418ACA3D0301
STATUS
DPIN96TimingGeneratorRT::tg_set_t2(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
    return tg_set_get_Tn(vplist, tset_addr, timVal, T2, 0);
}

//##ModelId=418ACA3D0334
STATUS
DPIN96TimingGeneratorRT::tg_set_t3(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
    return tg_set_get_Tn(vplist, tset_addr, timVal, T3, 0);
}

//##ModelId=418ACA3D036F
STATUS
DPIN96TimingGeneratorRT::tg_set_t4(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
    return tg_set_get_Tn(vplist, tset_addr, timVal, T4, 0);
}


//##ModelId=418ACA3D03A1
STATUS 
DPIN96TimingGeneratorRT::tg_set_get_Tn(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal, RtTgEdge tn, int read)
{
    csc::UINT32 tmpVal;
    STATUS status = OK;
    int chans, i;
#ifndef RT_TG_DISABLE_ERR_CHECK
    if ( vplist == NULL ) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_Tn() - bad vplist.");
        e.setFormattedMessage(e.getFormat(), " bad vplist.");
        THROW_FORMAT(e);
    }
    if ( invalidTn(tn) ){
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_Tn() - bad edge.");
        e.setFormattedMessage(e.getFormat(), " bad edge.");
        THROW_FORMAT(e);
    }
    if ( tset_addr >= RT_MAX_TSET ) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_Tn() - hiz_list null pointer.");
        e.setFormattedMessage(e.getFormat(), " hiz_list null pointer.");
        THROW_FORMAT(e);
    }
#endif
    chans = *vplist; 
    vplist++;
    if ( read ) {
        for ( i = 0; i < chans; i++, vplist++, timVal++ ) {
            m_pVPRT->vp_set_vp(*vplist);
            *timVal = m_pReaderWriter->K2readOffset(ALL_OMNI, RtTgGetTsetReg(tn), tset_addr );
            conv_kalos_to_int(RT_CONV_TG_TSET,*timVal, (int *)timVal);
        }
    }
    else{
        for ( i = 0; i < chans; i++, vplist++, timVal++ ) {
            m_pVPRT->vp_set_vp(*vplist);
            conv_int_to_kalos(RT_CONV_TG_TSET,*timVal, &tmpVal);
            if ( tmpVal >= RT_TG_MAX_TIM ) {
                CSCWarningOutOfRangeException e;
                e.setFormattedMessage(e.getFormat(),
                                      "Timing Value (in ps)",
                                      0,
                                      RT_TG_MAX_TIM);
                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
                msg->output(csc::Warning_T, e.getMessage().c_str());

            }
            m_pReaderWriter->K2writeOffset(ALL_OMNI, RtTgGetTsetReg(tn), tset_addr, tmpVal);
        }
    }
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    return status ;
}

//##ModelId=418ACA3D03D4
int
DPIN96TimingGeneratorRT::invalidTn(RtTgEdge tn)
{
    switch (tn) {
        case T1: case T2: case T3: case T4: return 0;
        default: return 1;
    }
}
// 32_to_64_porting
//##ModelId=418ACA3D03DE
STATUS
DPIN96TimingGeneratorRT::tg_set_period(csc::UINT32 omni, csc::UINT32 per_mem_addr, csc::UINT32 period)
{
    return tg_set_get_period(omni, per_mem_addr, &period, 0);
}

//##ModelId=418ACA3E000B
STATUS
DPIN96TimingGeneratorRT::tg_get_period(csc::UINT32 omni, csc::UINT32 per_mem_addr, csc::UINT32 *periodp)
{
    return tg_set_get_period(omni, per_mem_addr, periodp, 1);
}
// 32_to_64_porting
// set period by raw value
STATUS
DPIN96TimingGeneratorRT::tg_set_period(csc::UINT32 omni, csc::UINT32 per_mem_addr, double period)
{
    return tg_set_get_period(omni, per_mem_addr, &period, 0);
}

// get period by raw value
STATUS
DPIN96TimingGeneratorRT::tg_get_period(csc::UINT32 omni, csc::UINT32 per_mem_addr, double *periodp)
{
    return tg_set_get_period(omni, per_mem_addr, periodp, 1);
}


// 32_to_64_porting
//##ModelId=418ACA3E0028
STATUS 
DPIN96TimingGeneratorRT::tg_set_get_period(csc::UINT32 omni, csc::UINT32 eset_addr, csc::UINT32 *period, int read)
{
    unsigned int lPeriod=0;
    STATUS status = OK;
    if ( !read ) conv_int_to_kalos(RT_CONV_TG_TSET,*period, &lPeriod);
#ifndef RT_TG_DISABLE_ERR_CHECK
    if ( omni != ALL_OMNI ){
        if ( omni > OMNI15 ){
            CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_period() - invalid omni chip id.");
            e.setFormattedMessage(e.getFormat(), " invalid omni chip id.");
            THROW_FORMAT(e);
        }
    }
    if ( eset_addr >= S_TG_PER_RAM ){
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_period() - eset index too large.");
        e.setFormattedMessage(e.getFormat(), " eset index too large.");
        THROW_FORMAT(e);
    }
    if ( !read ){
        if ( lPeriod > M_TG_PER_RAM || lPeriod < RT_TG_MIN_PERIOD ){
            CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_period() - illegal period value.");
            e.setFormattedMessage(e.getFormat(), " illegal period value.");
            THROW_FORMAT(e);
        }
    }
    if ( status != OK ) return ERROR;
#endif
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    if ( read ){
        *period = m_pReaderWriter->K2readOffset(omni, R_TG_PER_RAM, eset_addr);
        conv_kalos_to_int(RT_CONV_TG_TSET,*period, (int *)period);
    }else{
        m_pReaderWriter->K2writeOffset(omni, R_TG_PER_RAM, eset_addr, lPeriod );
    }
    return status; 
}
    
// 32_to_64_porting
// set/get period by raw value
STATUS 
DPIN96TimingGeneratorRT::tg_set_get_period(csc::UINT32 omni, csc::UINT32 eset_addr, double *period, int read)
{
    unsigned int lPeriod=0;
    STATUS status = OK;
    if ( !read ) {
        double fval = (*period / RtActivePeriod::Instance()->getActivePeriodExpLSB()) + 0.5; // round to the nearest lsb
        lPeriod = (unsigned int) fval;
    }
#ifndef RT_TG_DISABLE_ERR_CHECK
    if ( omni != ALL_OMNI ){
        if ( omni > OMNI15 ){
            CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_period() - invalid omni chip id.");
            e.setFormattedMessage(e.getFormat(), " invalid omni chip id.");
            THROW_FORMAT(e);
        }
    }
    if ( eset_addr >= S_TG_PER_EXP_RAM ){
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_period() - eset index too large.");
        e.setFormattedMessage(e.getFormat(), " eset index too large.");
        THROW_FORMAT(e);
    }
    if ( !read ){
        if ( lPeriod > M_TG_PER_EXP_RAM || lPeriod < RT_TG_MIN_EXP_PERIOD ){
            CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_period() - illegal period value.");
            e.setFormattedMessage(e.getFormat(), " illegal period value.");
            THROW_FORMAT(e);
        }
    }
    if ( status != OK ) return ERROR;
#endif
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    if ( read ){
        lPeriod = m_pReaderWriter->K2readOffset(omni, R_TG_PER_EXP_RAM, eset_addr);
        *period = (double) lPeriod * RtActivePeriod::Instance()->getActivePeriodExpLSB();
    }else{
        m_pReaderWriter->K2writeOffset(omni, R_TG_PER_EXP_RAM, eset_addr, lPeriod );
    }
    return status; 
}

// 32_to_64_porting
//##ModelId=418ACA3E014B
STATUS
DPIN96TimingGeneratorRT::tg_set_get_tset(csc::UINT32 channel, RtTgEdge edge,csc::UINT32 fset_staaddr,
    csc::UINT32 fset_end_addr, csc::UINT32* pData, bool read)
{
    STATUS status = OK ;
    RtAddress reg ;
    csc::UINT32 start, end ;
    m_pVPRT->vp_set_vp(channel) ;
    reg = RtTgGetTsetReg(edge) ;
    start = lMin(fset_staaddr,fset_end_addr); end = lMax(fset_staaddr,fset_end_addr);
#ifndef RT_TG_DISABLE_ERR_CHECK
    if ( start >= S_OM_VP_RAM0 || end > S_OM_VP_RAM0 ){
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_tset() - illegal start or end.");
        e.setFormattedMessage(e.getFormat(), " illegal start or end.");
        THROW_FORMAT(e);
    }
    if ( reg == R_SYS_DUMMY ) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_tset() - bad edge.");
        e.setFormattedMessage(e.getFormat(), " illegal start or end.");
        THROW_FORMAT(e);
    }
    if ( channel > S_OM_VP_RAM0 ) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_tset() - illegal channel number.");
        e.setFormattedMessage(e.getFormat(), " illegal channel number.");
        THROW_FORMAT(e);
    }
    if ( pData == NULL   ){
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_tset() - null data pointer.");
        e.setFormattedMessage(e.getFormat(), " null data pointer.");
        THROW_FORMAT(e);
    }
    if ( status != OK ) return ERROR;
#endif
    if(read){
        m_pReaderWriter->K2burstread(ALL_OMNI,reg, start, end-start+1, pData);	
    }else{
        m_pReaderWriter->K2burstwrite(ALL_OMNI, reg, start, end-start+1, pData);
    }
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    return status;
}

// 32_to_64_porting
//##ModelId=418ACA3E01CC
STATUS
DPIN96TimingGeneratorRT::tg_set_get_fset_rng_dmd(csc::UINT32 vp, csc::UINT32 fset_staaddr, csc::UINT32 fsets, csc::UINT32 *fmtlist, int read)
{
    STATUS status=OK;

#ifndef RT_TG_DISABLE_ERR_CHECK
    if ( vp > M_OM_CH_REG  ) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_fset_rng_dmd() - illegal vp.");
        e.setFormattedMessage(e.getFormat(), " illegal vp.");
        THROW_FORMAT(e);
    }
    if ( fset_staaddr >= RT_MAX_FSET ) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_fset_rng_dmd() - illegal start address.");
        e.setFormattedMessage(e.getFormat(), " illegal start address.");
        THROW_FORMAT(e);
    }
    if ( fset_staaddr+fsets-1 >= RT_MAX_FSET ) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_fset_rng_dmd() - illegal fset range.");
        e.setFormattedMessage(e.getFormat(), " illegal fset range.");
        THROW_FORMAT(e);
    }
    if ( status != OK ) return ERROR;
#endif
    m_pVPRT->vp_set_vp(vp);
    if ( read )
        m_pReaderWriter->K2burstread(ALL_OMNI, R_TG_FS_RAM, fset_staaddr, fsets, fmtlist );
    else
        m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_FS_RAM, fset_staaddr, fsets, fmtlist );
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    return OK;
}

//##ModelId=418ACA3E01F4
STATUS 
DPIN96TimingGeneratorRT::tg_set_kalos_periods(csc::UINT32 omni_section, csc::UINT32 eset_addr_start, csc::UINT32 eset_addr_end, csc::UINT32 *period)
{
    csc::UINT32 tmpPer[S_TG_PER_RAM] ;
    int i, start, end ;
    start = lMin(eset_addr_start,eset_addr_end); end = lMax(eset_addr_start,eset_addr_end);
    for ( i = start ; i <= end ; i++ ){
#ifndef RT_TG_DISABLE_ERR_CHECK
        if ( period[i] < RT_TG_MIN_KPERIOD || period[i] > RT_TG_MAX_KPERIOD){
          CSCWarningOutOfRangeException e;
          e.setFormattedMessage(e.getFormat(),
                                "Period Value (in ps)",
                                RT_TG_MIN_KPERIOD,
                                RT_TG_MAX_KPERIOD);
          CSCOutputImpl *msg = CSCOutputImpl::getInstance();
          msg->output(csc::Warning_T, e.getMessage().c_str());
          
          period[i] = 20000 ; /* default period */
        }
#endif
        conv_int_to_kalos(RT_CONV_TG_TSET, period[i], &tmpPer[i]);
    }
    return tg_set_get_periods(omni_section, eset_addr_start, eset_addr_end, tmpPer, 0);	
}


//##ModelId=418ACA3E021C
STATUS 
DPIN96TimingGeneratorRT::tg_set_get_periods(csc::UINT32 omni_section,csc::UINT32 eset_addr_start,
    csc::UINT32 eset_addr_end, csc::UINT32 *period, int read)
{
    int i, start, end;
    STATUS status = OK;
#ifndef RT_TG_DISABLE_ERR_CHECK
    if ( omni_section != ALL_OMNI ){
        if ( omni_section > OMNI15 ){
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_periods() - invalid omni chip id.");
        e.setFormattedMessage(e.getFormat(), " invalid omni chip id.");
        THROW_FORMAT(e);
        }
    }
    if ( eset_addr_start >= S_TG_PER_RAM || eset_addr_end >= S_TG_PER_RAM) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_periods() - eset indicies too large.");
        e.setFormattedMessage(e.getFormat(), " eset indicies too large.");
        THROW_FORMAT(e);
    }
    if ( status != OK ) return ERROR;
#endif
	
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    start = lMin(eset_addr_start,eset_addr_end);
    end = lMax(eset_addr_start,eset_addr_end);
    if ( !read ) {
        for ( i = 0 ; i < (end-start+1); i++ ) {
            if ( period[i] > M_TG_PER_RAM || period[i] < RT_TG_MIN_PERIOD ) {
                CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_periods() - illegal period value.");
                e.setFormattedMessage(e.getFormat(), " illegal period value.");
                THROW_FORMAT(e);
            }
        }
    }
    if ( status != OK ) return ERROR;
    if ( read ){
        m_pReaderWriter->K2burstread(omni_section, R_TG_PER_RAM, start, end-start+1,period);
    }else{
        m_pReaderWriter->K2burstwrite(omni_section, R_TG_PER_RAM, start, end-start+1,period);
    }
    return status; 
}

STATUS DPIN96TimingGeneratorRT::tg_set_fail_mode(csc::UINT32 * vplist, csc::UINT32 mode)
{

  STATUS status=OK;
  int chans, i;

#ifndef RT_TG_DISABLE_ERR_CHECK
  if ( vplist == NULL ) {
    CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_fail_mode() - null vplist pointer.");
    e.setFormattedMessage(e.getFormat(), " null vplist pointer.");
    THROW_FORMAT(e);
    status = ERROR;
  }
  if (status != OK) return status;
#endif
  chans = *vplist; 
  vplist++;
  for ( i = 0; i < chans; i++, vplist++) {
    m_pVPRT->vp_set_vp(*vplist);
    m_pReaderWriter->K2write(ALL_OMNI, R_TG_FMT_FAIL_MOD, mode);
  }
  m_pVPRT->vp_set_vp(RT_VP_NULL);
  return status;
}


void
DPIN96TimingGeneratorRT::tg_enableComparator(csc::UINT32 grpID){
  csc::UINT32 muxValue = 0;
  m_pVPRT->vp_set_vp(grpID);
  //clear bit 24, 25
  m_pReaderWriter->K2write(ALL_OMNI, R_TG_DBG_SS_DATA_MX, muxValue);
  m_pVPRT->vp_set_vp(RT_VP_NULL);
}

void
DPIN96TimingGeneratorRT::tg_disableComparator(csc::UINT32 grpID){
  csc::UINT32 muxValue = 0x3000000;
  m_pVPRT->vp_set_vp(grpID);
  //set bit 24, 25
  m_pReaderWriter->K2write(ALL_OMNI, R_TG_DBG_SS_DATA_MX, muxValue);
  m_pVPRT->vp_set_vp(RT_VP_NULL);
}

bool
DPIN96TimingGeneratorRT::tg_comparatorDisabled(csc::UINT32 grpID){
  csc::UINT32 muxValue = 0;
  m_pVPRT->vp_set_vp(grpID);
  //check bit 24, 25, if set then comparator disabled
  muxValue = m_pReaderWriter->K2read(ALL_OMNI, R_TG_DBG_SS_DATA_MX);
  if(0 == muxValue){
    return false;
  }else{
    return true;
  }
  m_pVPRT->vp_set_vp(RT_VP_NULL);
}

#if 0
//##ModelId=418ACA3E0244
void
DPIN96TimingGeneratorRT::tg_mask_expect_fmts(csc::UINT32 grpID){
  //csc::UINT32 ram1;
  RtTgFmt fmt;
  //if(!m_bIsExpectFmtMasked){
  //modified for the new timing interpretation
  CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();
  vector<csc::UINT32> fmtList;
  vector<csc::UINT32>::iterator fmtIter;
  if(pRAM->empty()){
    //the FormatLogic RAM is empty, which means that we are using 
    //previous version of timing interpretation
    //The following three expect formats are the only ones we support
    //in the diamond may delievery
    //EM
    fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EM);
    tg_modify_ignf(grpID, fmt, H);
    
    //ELVN_MLO 
    fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELVN_MLO);
    tg_modify_ignf(grpID, fmt, H);
    
    //EV
    fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_EV);
    tg_modify_ignf(grpID, fmt, H);
  }else{
    //The format logic RAM is not empty, which means that we
    //are using the new version of timing interpretation
    //In this case, we have to go in and change the IGNF bit of
    //each expect format
    //find out the fmt index of each expect format
    pRAM->getExpectFormats(fmtList);
    for(fmtIter = fmtList.begin();
        fmtIter != fmtList.end();
        ++fmtIter){
        tg_modify_ignf(grpID, (RtTgFmt)(*fmtIter), H);
    }  
  }
  m_bIsExpectFmtMasked = true;
  //}
}

//##ModelId=418ACA3E024E
void
DPIN96TimingGeneratorRT::tg_unmask_expect_fmts(csc::UINT32 grpID){
  //csc::UINT32 ram0, ram1;
  RtTgFmt fmt;

  //if(m_bIsExpectFmtMasked){
  //modified for the new timing interpretation
  CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();
  vector<csc::UINT32> fmtList;
  vector<csc::UINT32>::iterator fmtIter;
  if(pRAM->empty()){
    //the FormatLogic RAM is empty, which means that we are using 
    //previous version of timing interpretation
    //The following three expect formats are the only ones we support
    //in the diamond may delievery
      
    //EM
    fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EM);
    tg_modify_ignf(grpID, fmt, L);
    
    //ELVN_MLO 
    fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELVN_MLO);
    tg_modify_ignf(grpID, fmt, LV_O);
    
    //EV
    fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_EV);
    tg_modify_ignf(grpID, fmt, L);  
  }else{
    //The format logic RAM is not empty, which means that we
    //are using the new version of timing interpretation
    //In this case, we have to go in and restore the IGNF bit of
    //each expect format to 
    //find out the fmt index of each expect format
    csc::UINT32 ram1;
    m_pVPRT->vp_set_vp(grpID);
    pRAM->getExpectFormats(fmtList);
    for(fmtIter = fmtList.begin();
        fmtIter != fmtList.end();
        ++fmtIter){
      //restore the IGNF bit and 
      //write back the original ram1 content
      ram1 = (pRAM->getFmtLogic(*fmtIter))->getRAM1(); 
      m_pReaderWriter->K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, (RtTgFmt)(*fmtIter), ram1 );
    }  
    m_pVPRT->vp_set_vp(RT_VP_NULL);
  }
  m_bIsExpectFmtMasked = false;
  //}
}

//##ModelId=418ACA3E0258
bool
DPIN96TimingGeneratorRT::tg_expect_fmts_is_masked(csc::UINT32 grpID){
  //csc::UINT32 modify_mask = 0xFFE0FFFF;
  csc::UINT32 modify_mask = 0x1F0000;
  csc::UINT32 ram1;
  RtTgFmt fmt;
  //modified for the new timing interpretation
  CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();
  vector<csc::UINT32> fmtList;
  vector<csc::UINT32>::iterator fmtIter;
  m_pVPRT->vp_set_vp(grpID);
  
  if(pRAM->empty()){
    //the FormatLogic RAM is empty, which means that we are using 
    //previous version of timing interpretation
    //just retrieve the ELVN_MLO format and check to see if it is
    //the same as the masked format
    //ram1 = (H<<CW_)|(H<<IGNF_)|(LV_N<<SCAL_);
    fmt  = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELVN_MLO);
    //read back the format in another variable
    ram1 = m_pReaderWriter->K2readOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt);
    ram1 = ram1 & modify_mask;
    
    if(ram1 == (H<<IGNF_)){
      //The retrieved format is the masked expect format
      return true;
    }else{
      return false;
    }
  }else{
    //The format logic RAM is not empty, which means that we
    //are using the new version of timing interpretation
    
    //check to see if all the expect formats has been masked
    pRAM->getExpectFormats(fmtList);
    for(fmtIter = fmtList.begin();
        fmtIter != fmtList.end();
        ++fmtIter){
      //read back the format in another variable
      ram1 = m_pReaderWriter->K2readOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, *fmtIter);
      ram1 = ram1 & modify_mask;
      if(ram1 != (H<<IGNF_)){
        //if any expect format is not masked, then the signal is masked 
        return false;
      }
    }
    //every expect format is masked, then the whole signal is masked
    return true;
  }
  //reset the vp register
  m_pVPRT->vp_set_vp(RT_VP_NULL);
}
#endif

// 32_to_64_porting
//##ModelId=418ACA3E0276
STATUS 
DPIN96TimingGeneratorRT::tg_get_fcnt_reg(csc::UINT32 *vplist, csc::UINT32 *FailCountList, RtAddress reg)
{
    int chans, i;
    STATUS status = OK;
#ifndef RT_TG_DISABLE_ERR_CHECK
    if ( vplist == NULL || FailCountList == NULL ){
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_get_fcnt_reg() - NULL vplist or fail count list.");
        e.setFormattedMessage(e.getFormat(), " NULL vplist or fail count list.");
        THROW_FORMAT(e);
    }
#endif
    chans = *vplist; 
    vplist++;
    for ( i = 0; i < chans; i++, vplist++, FailCountList++ ) {
        m_pVPRT->vp_set_vp(*vplist);
        *FailCountList = m_pReaderWriter->K2read(ALL_OMNI, reg );
    }
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    return status; 
}

//##ModelId=418ACA3E01A4
STATUS
DPIN96TimingGeneratorRT::tg_set_rng(csc::UINT32* vplist, csc::UINT32 fset_start_addr, csc::UINT32 fsets, csc::UINT32 *fmtlist)
{
    return tg_set_get_fset_rng( vplist,  fset_start_addr,  fsets, fmtlist, 0);
}

//##ModelId=418ACA3E0294
STATUS
DPIN96TimingGeneratorRT::tg_set_get_fset_rng(csc::UINT32* vplist, csc::UINT32 fset_start_addr,
    csc::UINT32 fsets, csc::UINT32 *fmtlist, int read)
{
  //STATUS status=OK;
    int chans, i;

#ifndef RT_TG_DISABLE_ERR_CHECK
    if ( vplist[0] > S_OM_VP_RAM0  ) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_fset_rng() - illegal number of channels.");
        e.setFormattedMessage(e.getFormat(), " illegal number of channels.");
        THROW_FORMAT(e);
    }
    if ( fset_start_addr >= RT_MAX_FSET ) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_fset_rng() - illegal start address.");
        e.setFormattedMessage(e.getFormat(), " illegal start address.");
        THROW_FORMAT(e);
    }
    if ( fset_start_addr+fsets-1 >= RT_MAX_FSET ) {
        CSCErrorInvalidParam e("DPIN96TimingGeneratorRT::tg_set_get_fset_rng() - illegal range start.");
        e.setFormattedMessage(e.getFormat(), " illegal range start.");
        THROW_FORMAT(e);
    }
#endif
    chans = *vplist;
    vplist++;
    //hcai 11/8/2004
    //This function is changed because for the diamond user program
    //the vp map is setup already before the calling of this function
    //What this function is then expected to do is simply use the vp map
    //to do its work

    for ( i = 0; i < chans; i++, vplist++) {
        m_pVPRT->vp_set_vp(*vplist);
        if ( read )
            m_pReaderWriter->K2burstread(ALL_OMNI, R_TG_FS_RAM, fset_start_addr, fsets, fmtlist );
        else
            m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_FS_RAM, fset_start_addr, fsets, fmtlist );
    }
    m_pVPRT->vp_set_vp(RT_VP_NULL);
    return OK;
}


//##ModelId=418ACA3D02E3
STATUS
DPIN96TimingGeneratorRT::tg_get_t1(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
    return tg_set_get_Tn(vplist, tset_addr, timVal, T1, 1);
}

//##ModelId=418ACA3D031F
STATUS
DPIN96TimingGeneratorRT::tg_get_t2(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
    return tg_set_get_Tn(vplist, tset_addr, timVal, T2, 1);
}

//##ModelId=418ACA3D0351
STATUS
DPIN96TimingGeneratorRT::tg_get_t3(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
    return tg_set_get_Tn(vplist, tset_addr, timVal, T3, 1);
}

//##ModelId=418ACA3D038D
STATUS
DPIN96TimingGeneratorRT::tg_get_t4(csc::UINT32 *vplist, csc::UINT32 tset_addr, csc::UINT32* timVal)
{
    return tg_set_get_Tn(vplist, tset_addr, timVal, T4, 1);
}


//##ModelId=41DDCAB0000F
STATUS
DPIN96TimingGeneratorRT::tg_get_rng(csc::UINT32* vplist, csc::UINT32 fset_start_addr, csc::UINT32 fsets, csc::UINT32 *fmtlist)
{
    return tg_set_get_fset_rng(vplist, fset_start_addr, fsets, fmtlist, 1);
}

#if 0
//##ModelId=41DDCAB002D6
void
DPIN96TimingGeneratorRT::init_cvrn_ram_VSSver111()
{
    REAL GATE_DLY, PICO_DLY;
    csc::UINT32 i, r, p, chans=48, cvrn[128];
    int nano_v[32], pico_v[5];
    /* calculate  average gate delay (for all ch, excluding utility ones) */
    for (GATE_DLY=0, i=0; i<chans; i++) GATE_DLY += (m_GateDelay[i]+1);
    GATE_DLY /= chans;
    GATE_DLY = 2500000 / GATE_DLY;	/* average 1 Gate Delay in [ps] */
    PICO_DLY = GATE_DLY / 12.5;
    printf("\n AVERAGE for %d channels: GATE_DLY=%g [ps] PICO_DLY=%g [ps]",
		chans, GATE_DLY/1000, PICO_DLY/1000);
    for (r=0; r<32; r++) {
        nano_v[r] = (int)(GATE_DLY + 0.5);
    }
    for (p=0; p<5; p++) {
        pico_v[p] = (int)((1<<p) * PICO_DLY + 0.5);
    }

    cout << "Nano gate delays:" << endl;
    for (r=0; r<32; r++) {
      cout <<  "nano_v[" << r << "] = " << nano_v[r] << endl;
    }
   
    cout << "Pico gate delays:" << endl;
    for (r=0; r<5; r++) {
      cout <<  "pico_v[" << r << "] = " << pico_v[r] << endl;
    }

    cout << "Vernier Cal Table generated by Emil's algorithm" << endl;
    BestFit3(nano_v, pico_v, cvrn);
    for (i=120; i<128; i++) {
      cout << " CVRN[" << i << "] = " << bitset<10>(cvrn[i]) << endl;
      //printf("\n CVRN[%3d] = %#04X", i, cvrn[i]);
    }
    cout << endl;

    cout << "Vernier Cal Table generated by Hanna's algorithm" << endl;
    BestFitHanna(nano_v, pico_v, cvrn);
    for (i=120; i<128; i++) {
      cout << " CVRN[" << i << "] = " << bitset<10>(cvrn[i]) << endl;
      //printf("\n CVRN[%3d] = %#04X", i, cvrn[i]);
    }
    cout << endl;

    m_pVPRT->vp_set_vp(RT_VP_SYS_CH);
    m_pReaderWriter->K2burstwrite(ALL_OMNI,R_TG_ALL_VRN_CAL_RAM, 0, S_TG_ALL_VRN_CAL_RAM, cvrn);
    return;
}
#endif


/*---------------------------------------------------------------------------

		BEST FIT ALGORITHM for K2 vernier - EG 04/03/02
	Simulated results: 
	inputs:	nano_tap = 90..110 ps, pico_tap[n] = (2^n)*(7..9) ps
	max absolute output	errors are less than 5 ps
	Parameters:
	inputs:	nano_v[]	- 32 nano tap delays [fs] (ex: {100000, 100000...})  
			pico_v[]	- 5  pico tap delays [fs] (ex: {8000, 16000, 32000...})
	ouput:	cvrn[]		- 128 values to be loaded in vernier RAM

-----------------------------------------------------------------------------*/
//##ModelId=41DDCAB002F4
#if 0
void 
DPIN96TimingGeneratorRT::BestFit3(int nano_v[], int pico_v[], csc::UINT32 cvrn[])
{
    int i, j, vv, dva, xx, nano, n, x, jj=0, exp, min_dva, pico; 
    static int pico_dly[32], nano_dly[32], v[1024];
    for (pico=0; pico<32; pico++) {
        pico_dly[pico] = 0;
        for (i=0; i < 5; i++) {
            if (pico & (1<<i))    pico_dly[pico] += pico_v[i];
        }
    }
    nano_dly[0] = 0;
    for (nano=1; nano<32; nano++) {
        nano_dly[nano] = nano_dly[nano-1] + nano_v[nano-1];
    }
    for (nano=0; nano<32; nano++) {
        for (pico=0; pico<32; pico++) {
/**/            int idx = ((nano<<5)& 0x3E0) | pico;    
            v[idx] = nano_dly[nano] + pico_dly[pico];
/**/            if (pico & (1<<4))               v[idx] = 0;
        }
    }
    cvrn[0] = 0;
    for (n=1, xx=1; n<128; n++) {
        exp = (int) (n*19531.25+0.5);
        x = xx;
        for (j=x+127, min_dva=1000000; j>=x; j--) {
            vv = v[j];
            dva = abs(exp - vv);
            if (min_dva > dva)
                { min_dva = dva; jj = j; }
            if (vv > exp)
                xx = j;
        }
        cvrn[n] = jj;
    }
}

#endif

//##ModelId=41DDCAB002C2
void 
DPIN96TimingGeneratorRT::cal_10_2p5()
{
    csc::UINT32  ch, N, dly, chan, chans, first_rise=0, second_rise=0, cal_delay=0, vplist[N_OMNI_CHNL+2+1];
    csc::UINT32 first_fall ;
	if ( (CSCTesterMode::getInstance())->getTesterMode() == csc::keOffline) return ;
    T_CLK10_CLK2P5 * clk10_clk2p5;
//      gls 10/2/03
//	if ( CfgGetSysInfo(CFG_OMNICOUNT) != 1 )	return;
    for (ch=0; ch<N_OMNI_CHNL; ch++)	{ m_cal10_delays[ch] = 0; vplist[ch+1]=ch; }
    vplist[N_OMNI_CHNL + 1] = RT_VP_UTIL_0; m_cal10_delays[N_OMNI_CHNL + 1] = 0;
    vplist[N_OMNI_CHNL + 2] = RT_VP_UTIL_1; m_cal10_delays[N_OMNI_CHNL + 2] = 0;
    vplist[0] = N_OMNI_CHNL + 2;
    m_pVPRT->vp_set_vp(RT_VP_SYS_CH);	
    set_dly(0);
    chans = vplist[0];
/*	if ( ! g_tester_mapped ) chans=1;*/
    for ( ch = 0 ; ch < chans ; ch++ ){
        chan = vplist[ch+1];
        m_pVPRT->vp_set_vp(chan);
        m_delay10 = 0;
		
        if (chan == RT_VP_UTIL_0 || chan == RT_VP_UTIL_1) {
            chan -= RT_VP_UTIL_0;
            clk10_clk2p5 = &F_CLK10_CLK2P5_Util[chan];
        } else {
            clk10_clk2p5 = &F_CLK10_CLK2P5_Chan[chan];
        }
        clk10_clk2p5->cal_value = F_CLK10_CLK2P5_Default->cal_value;
        clk10_clk2p5->num_gates_2p5ns = F_CLK10_CLK2P5_Default->num_gates_2p5ns;
        clk10_clk2p5->num_gates_posPW = F_CLK10_CLK2P5_Default->num_gates_posPW;
        clk10_clk2p5->valid = F_CLK10_CLK2P5_Default->valid;

        if (wait_lvl(0) != 0)	{ cal_10_2p5_disp_error(1, ch); continue; }
        if (wait_lvl(1) == 0)		first_rise = m_delay10;
        else					{ cal_10_2p5_disp_error(2, ch); continue; }
        if (wait_lvl(0) != 0)	{ cal_10_2p5_disp_error(3, ch); continue; }
        first_fall = m_delay10 ;
        if (wait_lvl(1) == 0)		second_rise = m_delay10;
        else					{ cal_10_2p5_disp_error(4, ch); continue; }
        cal_delay = first_rise + (( csc::UINT32 )((second_rise-first_rise)/2.5 + INC_DLY/2.0) / INC_DLY) * INC_DLY ;
        m_cal10_delays[ch] = cal_delay;
        set_dly(cal_delay);
        dly = (cal_delay < 32) ? ((cal_delay/INC_DLY)<<5) : (((cal_delay-31)/INC_DLY) << 15) | 0x3E0;
        m_GateDelay[ch] = N = second_rise-first_rise;

        clk10_clk2p5->cal_value = dly;
        clk10_clk2p5->num_gates_2p5ns = N;
        clk10_clk2p5->num_gates_posPW = first_fall-first_rise;
        clk10_clk2p5->valid = TRUE;

#ifdef TIMING_DEBUG
        printf("\n ch = %2d \"clk10_2p5 Vernier Value\" = %#4X (%d [Gates])", chan, dly, cal_delay);
        printf("\t\t1 Gate delay = (%3d..%3d) ps\n", 2500/(N+2), 2500/(N-0));
        printf("\nCH%d clk2p5 positive/negative pulse width [gates] = <%d/%d>\n", chan, first_fall-first_rise, second_rise-first_fall);		
#endif
	}
	if ( 0/* ! g_tester_mapped */ ) {	/* 0 -> do nothing; 1 -> distribute the ch0 value to all channnels */ 
/**/	chans = vplist[0];
/**/	for ( ch = 0 ; ch < chans ; ch++ ){
/**/		m_cal10_delays[ch] = cal_delay;
/**/		m_GateDelay[ch] = N;
/**/		if ( ch < (csc::UINT32 )n_chnl ) {
                    m_pVPRT->vp_set_vp(vplist[ch+1]);
		    set_dly(cal_delay);
		}
/**/	}
/**/	printf("\n For all %d channels was applied \"clk10_2p5 Vernier Value\" = %#4X (%d [Gates])",
/**/		(int)chans, (int)dly, (int)cal_delay);
	}
    m_pVPRT->vp_set_vp(RT_VP_NULL);
}

//##ModelId=41DDCAB00394
int
DPIN96TimingGeneratorRT::wait_lvl(csc::UINT32 lvl)
{
    unsigned int state;
    csc::UINT32 try_cnt = 0;
    while(1) {
        set_dly(m_delay10);
        state = read_FF();
        try_cnt++;
        if (state != lvl && try_cnt <= TRY_NUM) m_delay10 += INC_DLY;
        else break;
    }
    return ( state == lvl && try_cnt <= TRY_NUM) ? 0 : -1;
}

//##ModelId=41DDCAB003D0
void
DPIN96TimingGeneratorRT::cal_10_2p5_disp_error(csc::UINT32 stage, csc::UINT32 ch)
{
     m_GateDelay[ch] = 0;
     printf("\nRT_ERROR > rt_cal_10_2p5() func in file %s:"
         "clk10_dly cal FAIL for ch# %d in stage %d",__FILE__, (int)ch, (int)stage);
}

//##ModelId=41DDCAB10060
int
DPIN96TimingGeneratorRT::read_FF()
{
    csc::UINT32 state, prev_state, read_cnt=0, stable_cnt = 0;
    prev_state = _read_FF();
    read_cnt = 1;
    do {
        state = _read_FF();
        read_cnt++;
        if (state == prev_state)        stable_cnt++;
        else { prev_state = state; stable_cnt = 0; }
    } while (stable_cnt <  STABLE_NUM && read_cnt <= READ_NUM);
    return (stable_cnt < STABLE_NUM) ? -1 : (int) state;
}

//##ModelId=41DDCAB1006A
csc::UINT32
DPIN96TimingGeneratorRT::set_dly(csc::UINT32 dly)
{
     csc::UINT32 _dly = (dly < 32) ? ((dly/INC_DLY)<<5) : (((dly-31)/INC_DLY) << 15) | 0x3E0;
     m_pReaderWriter->K2write(OMNI0, R_TG_CLK10_2P5_CAL_VAL, _dly);
     return _dly;
}
