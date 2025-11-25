
//*******************************************************************
//
//	$Workfile: CSCDPIN96TdrEngine.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	Aug 6, 2008
// Author: Kurt R. Bunce
//
// Description: 
// Service Layer implementation of the time domain reflectometry engine            
//
// 08/05/08 KB: Created.
// 
#include "CSCDPIN96TdrEngine.h"
#include <algorithm>
#include <functional>
#include "DPIN96InterposerData.h"
#include "testerbus/manager/TesterBusIf.h"  //for TesterBusIf

namespace {
   //Create file global vars
   bool isPhxTester;
   DPIN96InterposerData interposerData;
};

CSCDPIN96TdrEngine::CSCDPIN96TdrEngine (CSCDPIN96CardImp *pDpin) :
    CSCRT_SearchBase(pDpin->getKalosRT(), false, RT_BINARY)
{
    m_first = true;
    m_pDpin = pDpin;
    csc::UINT32
        chn = pDpin->getVPM()->getIO_DiagMapOffset(),
        *chpt = m_vpAll;
    *chpt++ = NUM_CH_D96;
    for (csc::UINT32 j = 0; j < NUM_CH_D96; ++j)
        *chpt++ = chn++;

    //  Burst Paramaters
    m_nFails = 128;
    m_tFail_Value = 10e-6;
    //  Levels parameters.  
    m_fVoF_active = 0.25;
    m_fVoR_active = 0.75; 
    m_Vo_outway = 0.5;  
    //  Search limits
    m_tSrch_lo =- 100e-9; 
    m_tSrch_hi = 100e-9;
    // Save and Restore
    m_vpl = m_t1 = m_t2 = m_t3 = m_t4 = NULL;
    m_f1 = m_f2 = m_f3 = m_f4 = NULL;

    //Set bool isPhxTester
    LTXC::Core::TesterBusIf testerBusIf;
    std::string const &testerType(testerBusIf.getSystemConfiguratorName());
    isPhxTester = static_cast<bool>(!testerType.compare("PHX"));
}
CSCDPIN96TdrEngine::~CSCDPIN96TdrEngine (void)
{
    delete[] m_vpl;
    delete[] m_t1; 
    delete[] m_t2; 
    delete[] m_t3; 
    delete[] m_t4; 
    delete[] m_f1; 
    delete[] m_f2; 
    delete[] m_f3; 
    delete[] m_f4; 
}
// a function object for transform.  It preserves any search failures
class pair_check
{
    REAL m_fv;
public:
    pair_check (REAL fail_value);
    REAL operator()(REAL v1, REAL v2);
};
REAL pair_check::operator()(REAL v1, REAL v2)
{
    if (v1 == m_fv)
        return m_fv;
    if (v2 == m_fv)
        return m_fv;
    return (v1 + v2) / 2;
}
pair_check::pair_check (REAL fail_value)
{
    m_fv = fail_value;
}

bool CSCDPIN96TdrEngine::measure_both
    (csc::UINT32 *vplist, double *vallist, TdrEdgeLevel level, double vih, double vil)
{
    REAL res[NUM_CH_D96];

    if (!vplist)
        vplist = m_vpAll;
    bool ret = measure(vplist, vallist, TdrRisingEdge, level, vih, vil);
    if (!measure(vplist, res, TdrFallingEdge, level, vih, vil))
        ret = false;
    std::transform
        (vallist, vallist + *vplist, res, vallist, pair_check(fail_val));
    return ret;
}
// Uses levels already set to average of all 24 edge and direction combinations
// Saves and restores levels

#define PE_LEVEL_RANGE 8.0


bool CSCDPIN96TdrEngine::measure 
    (csc::UINT32 *vplist, double *vallist,  TdrEdgeDir dir, 
        TdrEdgeLevel level, double vih, double vil)
{
    double voh, vol, fact;
    switch (m_currentLevel = level)
    {
    case TdrForwardEdge: fact = m_fVoF_active; break;
    case TdrReflectedEdge: fact = m_fVoR_active; break;
    };
    switch (dir)
    {
    case TdrRisingEdge:
        voh = vil + (vih - vil) * fact;
        vol = vil - m_Vo_outway;
        break;
    case TdrFallingEdge:
        vol = vih - (vih - vil) * fact;
        voh = vih + m_Vo_outway;
        break;
    }
    if (!vplist)
        vplist = m_vpAll;
    for (csc::UINT32 j = 1; j <= *vplist; ++j)
    {
        csc::UINT32 ch = vplist[j];
        const double range = 8.0;

        m_pDpin->setVOL(ch, range, vol);
        m_pDpin->setVOH(ch, range, voh);
        m_pDpin->setVIL(ch, range, vil);
        m_pDpin->setVIH(ch, range, vih);
    }
    return measure_your_level(vplist, vallist, dir);
}
bool CSCDPIN96TdrEngine::measure_your_level
    (csc::UINT32 *vplist, double *vallist, TdrEdgeDir dir)
{
    bool ret = true;
    double buf[NUM_CH_D96];
    if (!vplist)
        vplist = m_vpAll;
    std::fill_n(vallist, *vplist, 0);
    for (int drv = T1; drv <= T4; ++drv)
        for (int cmp = T1; cmp <= T4; ++cmp)
            if(drv != cmp)
            {
                if(!measure_edge
                   (vplist, buf, dir, 
                       static_cast<RtTgEdge> (drv), 
                       static_cast<RtTgEdge> (cmp)
                    ))
                    ret = false;
                double *bpt = buf, *vpt = vallist;
                for(csc::UINT32 j = 1; j <= *vplist; ++j)
                {
                    if(*bpt == fail_val)
                        *vpt = fail_val;
                    if (*vpt != fail_val)
                        *vpt += *bpt / 12;
                    ++vpt;
                    ++bpt;
                }
            }
    return ret;
}

#define MIN_TIME 200e-9
#define TIME_STEP 10e-9
#define ESET 0

bool CSCDPIN96TdrEngine::measure_edge 
    (csc::UINT32 *vplist, double *vallist, TdrEdgeDir dir, RtTgEdge drv, RtTgEdge cmp)
{
    rule = m_nFails;  
    lo_limit = m_tSrch_lo;
    hi_limit = m_tSrch_hi;
    lsb = RtActivePeriod::Instance()->getActivePeriodLSB();
    fail_val = m_tFail_Value; 
    if (!vplist)
        vplist = m_vpAll;

    RtTgFmt 
        psv_fmt,
        dis = static_cast<RtTgFmt> (RT_FMT_DIS_EDGE),
        ed_fmts[4] = {dis, dis, dis, dis};

    switch (dir)
    {
    case TdrRisingEdge:
        ed_fmts[drv] = RT_FMT_DH;
        ed_fmts[cmp] = RT_FMT_EH;
        psv_fmt = RT_FMT_DL;
        break;
    case TdrFallingEdge:
        ed_fmts[drv] = RT_FMT_DL;
        ed_fmts[cmp] = RT_FMT_EL;
        psv_fmt = RT_FMT_DH;
        break;
    }
    int psv;
    for (psv = T1; dis != ed_fmts[psv]; ++psv) // find an unused edge
        ;
    ed_fmts[psv] = psv_fmt;

    REAL ed_times[4] = {0, 0, 0, 0};
    ed_times[drv] = MIN_TIME;
    const REAL period = 2 * MIN_TIME + NUM_CH_D96 * TIME_STEP;
    csc::UINT32 j;

    for (j = 1; j <= *vplist; ++j)
    {
        csc::UINT32 
            ch = vplist[j],
            vpl[] = {1, ch};
        m_pRT->w_rt_ld_tset (vpl, ESET, period, 
            ed_times[T1], ed_times[T2], ed_times[T3], ed_times[T4]);
        m_pRT->w_rt_ld_fset (vpl, ESET,          
            ed_fmts[T1],  ed_fmts[T2],  ed_fmts[T3],  ed_fmts[T4]);
        ed_times[drv] += TIME_STEP;
        if (m_first)
            m_pDpin->enableComparator(ch);
    }
    m_first = false;
	m_pRT->w_rt_asm_init(TRUE);
    char buf[100];
    sprintf (buf, "loop: eset=%d fca_en goto loop if [!LC0]", ESET);
    m_pRT->w_rt_asm_uram (buf);
	m_pRT->w_rt_asm_uram (" stop");
	if (m_pRT->w_rt_asm_load(OMNI, 0)==ERROR)
        return false;
	m_pRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, rule * 2);
    m_cmp = cmp;

    bool ret = OK == Go(vallist, vplist);
    DataLog(vplist, vallist, dir, drv, cmp);
    for (j = 0; j < *vplist; ++j)
        if(*vallist++ == fail_val)
            ret = false;
    return ret;
}

void CSCDPIN96TdrEngine::DataLog 
    (csc::UINT32 *vplist, double *vallist, TdrEdgeDir dir, RtTgEdge drv, RtTgEdge cmp)
{
    // the SMC version overides this as does something
}
void CSCDPIN96TdrEngine::Callback (csc::UINT32 *fails)
{

	double 
        *data_ptr = search_val,
        time = MIN_TIME - TIME_STEP;
	csc::UINT32  kalos_vals[NUM_CH_D96];

	
	for( csc::UINT32 i = 0; i < *vplist; i++)
			kalos_vals[i] = SEC(*data_ptr++ + (time += TIME_STEP)); 
	switch ( m_cmp ) 
    {
	case T1:
		m_pRT->w_rt_tg_set_t1(vplist, ESET, kalos_vals);
		break;
	case T2:
		m_pRT->w_rt_tg_set_t2(vplist, ESET, kalos_vals);
		break;
	case T3:
		m_pRT->w_rt_tg_set_t3(vplist, ESET, kalos_vals);
		break;
	case T4:
		m_pRT->w_rt_tg_set_t4(vplist, ESET, kalos_vals);
		break;
	}

	m_pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
	m_pRT->w_rt_tg_get_a_fcnt(vplist, fails);
}
void CSCDPIN96TdrEngine::save (csc::UINT32 *vplist)
{
    if (!vplist)
        vplist = m_vpAll;
    m_svChan.clear();

    CSCSDPIN96Nvm &nvm =  *m_pDpin->getNvm();
    for (csc::UINT32 j = 1; j <= *vplist; ++j)
        m_svChan.push_back(chnl_state(m_pDpin, vplist[j], nvm));
    SvRestoreUram(true);

    delete[] m_vpl; m_vpl = new csc::UINT32[1 + *vplist];
    std::copy (vplist, vplist + 1 + *vplist, m_vpl);

    delete[] m_t1; m_t1 = new csc::UINT32[*vplist];
    delete[] m_t2; m_t2 = new csc::UINT32[*vplist];
    delete[] m_t3; m_t3 = new csc::UINT32[*vplist];
    delete[] m_t4; m_t4 = new csc::UINT32[*vplist];
    delete[] m_f1; m_f1 = new RtTgFmt[*vplist];
    delete[] m_f2; m_f2 = new RtTgFmt[*vplist];
    delete[] m_f3; m_f3 = new RtTgFmt[*vplist];
    delete[] m_f4; m_f4 = new RtTgFmt[*vplist];

    m_pRT->w_rt_tg_get_t1(m_vpl, ESET, m_t1);
    m_pRT->w_rt_tg_get_t2(m_vpl, ESET, m_t2);
    m_pRT->w_rt_tg_get_t3(m_vpl, ESET, m_t3);
    m_pRT->w_rt_tg_get_t4(m_vpl, ESET, m_t4);
    m_pRT->w_rt_tg_get_f1(m_vpl, ESET, m_f1);
    m_pRT->w_rt_tg_get_f2(m_vpl, ESET, m_f2);
    m_pRT->w_rt_tg_get_f3(m_vpl, ESET, m_f3);
    m_pRT->w_rt_tg_get_f4(m_vpl, ESET, m_f4);

    m_pRT->w_rt_tg_get_period(OMNI0, ESET, &m_per0);
    m_pRT->w_rt_tg_get_period(OMNI1, ESET, &m_per1);
}
void CSCDPIN96TdrEngine::restore (void)
{
    std::for_each
        (m_svChan.begin(), m_svChan.end(), std::mem_fun_ref(&chnl_state::restore));
    SvRestoreUram(false);

    m_pRT->w_rt_tg_set_t1(m_vpl, ESET, m_t1);
    m_pRT->w_rt_tg_set_t2(m_vpl, ESET, m_t2);
    m_pRT->w_rt_tg_set_t3(m_vpl, ESET, m_t3);
    m_pRT->w_rt_tg_set_t4(m_vpl, ESET, m_t4);
    m_pRT->w_rt_tg_set_f1(m_vpl, ESET, m_f1);
    m_pRT->w_rt_tg_set_f2(m_vpl, ESET, m_f2);
    m_pRT->w_rt_tg_set_f3(m_vpl, ESET, m_f3);
    m_pRT->w_rt_tg_set_f4(m_vpl, ESET, m_f4);

    m_pRT->w_rt_tg_set_period(OMNI0, ESET, m_per0);
    m_pRT->w_rt_tg_set_period(OMNI1, ESET, m_per1);
}
void CSCDPIN96TdrEngine::SvRestoreUram (bool store)
{
    void
        *addr[14] = 
        {
            R_PG_URAM0, R_PG_URAM1, R_PG_URAM2, R_PG_URAM3, R_PG_URAM4, 
            R_PG_URAM5, R_PG_URAM6, R_PG_URAM7, R_PG_URAM8, R_PG_URAM9, 
            R_PG_URAM10, R_PG_URAM11, R_PG_URAM12, R_PG_URAM13
        },
        **aptr = addr;
    csc::UINT32 *svptr = m_svUram;
        for(int j = 0; j < 14; ++j)
        {
            if(store)
            {
                *svptr++ = m_pRT->w_K2readOffset(OMNI0, *aptr, 0);
                *svptr++ = m_pRT->w_K2readOffset(OMNI0, *aptr, 1);
                *svptr++ = m_pRT->w_K2readOffset(OMNI1, *aptr, 0);
                *svptr++ = m_pRT->w_K2readOffset(OMNI1, *aptr, 1);
            }
            else
            {
                m_pRT->w_K2writeOffset(OMNI0, *aptr, 0, *svptr++);
                m_pRT->w_K2writeOffset(OMNI0, *aptr, 1, *svptr++);
                m_pRT->w_K2writeOffset(OMNI1, *aptr, 0, *svptr++);
                m_pRT->w_K2writeOffset(OMNI1, *aptr, 1, *svptr++);
            }
            ++aptr;
        }
}
CSCDPIN96TdrEngine::chnl_state::chnl_state 
    (CSCDPIN96CardImp *pDpin, csc::UINT32 ch, CSCSDPIN96Nvm &nvm)
{
    m_ch = ch;
    m_pDpin = pDpin;
    m_pDpin->getVOH(m_ch, m_voh);
    m_pDpin->getVOL(m_ch, m_vol);
    m_pDpin->getVIH(m_ch, m_vih);
    m_pDpin->getVIL(m_ch, m_vil);
    m_cmp = m_pDpin->getComparatorStatus(m_ch);

    CSCKalosRT *pRT = pDpin->getKalosRT();
    CSCSDPIN96Nvm *pNvm = pDpin->getNvm();

    pRT->w_rt_vp_set_vp (m_ch);
    save_flog(pRT, RT_FMT_EL, m_el, (PREV<< DD_)|(PREV<<HZ_)|(PREV<<MSC_), 
        (H<<CW_), pNvm->AcCal_CL); 
    save_flog(pRT, RT_FMT_EH, m_eh, (H<<LC_)|(H<<HC_)|((PREV<< DD_)|(PREV<<HZ_)|(PREV<<MSC_)), 
        H<<CW_|H<<SCAL_, pNvm->AcCal_CH);
    save_flog(pRT, RT_FMT_DL, m_dl, L<<DD_ , (H<<DE_)|(H<<IGNF_), pNvm->AcCal_DL) ;
    save_flog(pRT, RT_FMT_DH, m_dh, H<<DD_ , (H<<DE_)|(H<<IGNF_)|(H<<SCAL_), pNvm->AcCal_DH) ;

    pRT->w_rt_vp_set_vp (RT_VP_NULL);
}
bool CSCDPIN96TdrEngine::chnl_state::restore (void)
{
    m_pDpin->setVOH(m_ch, PE_LEVEL_RANGE, m_voh);
    m_pDpin->setVOL(m_ch, PE_LEVEL_RANGE, m_vol);
    m_pDpin->setVIH(m_ch, PE_LEVEL_RANGE, m_vih);
    m_pDpin->setVIL(m_ch, PE_LEVEL_RANGE, m_vil);
    switch (m_cmp)
    {
    case CSC::DMD::CMP_DISABLE: m_pDpin->disableComparator(m_ch); break;
    case CSC::DMD::CMP_ENABLE:  m_pDpin->enableComparator(m_ch); break;
    }

    CSCKalosRT *pRT = m_pDpin->getKalosRT();
    pRT->w_rt_vp_set_vp (m_ch);
    restore_flog(pRT, RT_FMT_EL, m_el);
    restore_flog(pRT, RT_FMT_EH, m_eh);
    restore_flog(pRT, RT_FMT_DL, m_dl);
    restore_flog(pRT, RT_FMT_DH, m_dh);
    pRT->w_rt_vp_set_vp (RT_VP_NULL);

    return true;  // mem_fun_ref doesn't like void return values
}
void CSCDPIN96TdrEngine::chnl_state::save_flog 
    (CSCKalosRT *pRT, RtTgFmt fmt, save &loc, csc::UINT32 fv_lo, csc::UINT32 fv_hi,
        OneTimingEdgeTypeAcCalValuesWithName &cval)
{
	csc_rt::UINT 
        ix = fmt & RT_TG_FMT_LGC_MASK,
        hix = ix + 64;

	loc.fmlog0 = pRT->w_K2readOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, ix);
	loc.fmlog1 = pRT->w_K2readOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, ix);
	pRT->w_K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, ix, fv_lo );
	pRT->w_K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, ix , fv_hi );

    unsigned int *pt = cval.calValues[m_ch % NUM_CH_D96];
    RtAddress addr[4] = {R_TG_CAL_RAM0, R_TG_CAL_RAM1, R_TG_CAL_RAM2, R_TG_CAL_RAM3};

   for (int j = 0; j < 4; ++j, ++pt)
   {
       loc.cal_lo[j] = pRT->w_K2readOffset(ALL_OMNI, addr[j], ix);
       loc.cal_hi[j] = pRT->w_K2readOffset(ALL_OMNI, addr[j], hix);

       csc::UINT32 data;

       if (::isPhxTester)
       {
          //SPR 144390 - Factor in interposer lengths before running TDR

          //This is the cal factor expressed in DPIN96 TG LSBs (19.53125pS).
          csc::UINT32 initVal = static_cast<csc::UINT32> (*pt * 0.0512);

          //Get interposer value
          double poserReal = ::interposerData.getDpin96IntrpsrLen(m_ch % NUM_CH_D96);

          //Cast to int
          csc::UINT32 poserInt = static_cast<csc::UINT32>  (poserReal / 19.53125e-12);

          data = initVal;

          //Apply innerposer to cal values
          switch (fmt)
          {
             case RT_FMT_DL:
             case RT_FMT_DH:
                data -= poserInt;  //subtract interposer from drive
                break;
             default:
                data += poserInt;  //add interposer to compare
          }
       }
       else
          data = static_cast<csc::UINT32> (*pt * 0.0512);

       pRT->w_K2writeOffset(ALL_OMNI, addr[j],  ix, data);
       pRT->w_K2writeOffset(ALL_OMNI, addr[j], hix, data);
   }

}
void CSCDPIN96TdrEngine::chnl_state::restore_flog 
    (CSCKalosRT *pRT, RtTgFmt fmt, save &loc)
{
	csc_rt::UINT ix = fmt & RT_TG_FMT_LGC_MASK ;
	pRT->w_K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, ix, loc.fmlog0 );
	pRT->w_K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, ix, loc.fmlog1 );

    pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM0, ix, loc.cal_lo[T1] );
	pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM1, ix, loc.cal_lo[T2] );
	pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM2, ix, loc.cal_lo[T3] );
	pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM3, ix, loc.cal_lo[T4] );
    ix += 64;
    pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM0, ix, loc.cal_hi[T1] );
	pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM1, ix, loc.cal_hi[T2] );
	pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM2, ix, loc.cal_hi[T3] );
	pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM3, ix, loc.cal_hi[T4] );
}
