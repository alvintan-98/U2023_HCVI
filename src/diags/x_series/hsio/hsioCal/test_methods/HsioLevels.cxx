//
// HsioLevels.cxx
// Kurt R. Bunce
// Sept. 22, 2009
// 
// Code for calibration, verification and functional checking of the 
// Levels system for the HSIO
// 

#include "HsioLevels.hxx"
// #include "HsioKrbLibrary.hxx"
#include "dcv_rt_search.hxx"
#include <sstream>
#include <functional>
#include <algorithm>
#include <etic/EVe_SerdesVoltagePpmu.hxx> 
#include <tm_globals.h>      // for EVt_CONNECTED_TO_TESTER

using namespace DCV;

void HsioLevelUtility::MvPpmu (EV_Pgid pg, tr_float_t *val)
{
    evPinIterator pinInfo(pg);
    EV_Pgid pin;
    // tr_float_t raw[1024], *rpt;

    for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next()) 
    {
        *val++ = measure_serdes_voltage_ppmu
            (
            pin,
            2.0,   //      v_range,
            1000,  //      averages,
            APPLY, //        ev_RTLS_on_off state,
            200e-6 //      delay
            );
//         rpt = raw;
//         tr_write_int(pin, BADCMIND, 0, 0);
//         for (int j = 0; j < 1024; ++j)
//             *rpt++ = tr_read_float(TPA_0, BADCMDATA, pin);
    }
}
void HsioLevelUtility::UtilitySetup(tr_float_t Vih)
{
      tr_float_t
        Vis     = -0.5,
        Vshift  = -0.5,
        Vterm   = 0,
        Voda    = 0;
    serdes_levels
        (	
        m_pgid.DlogGroup(), // pin_def,  
        Vih + Vis,          // vil,          
        Vih,                // vih,          
        Vih + Vshift,      // vob  ,        
        TR_NO_FLOAT,        // vcom,         
        TR_NO_FLOAT,        // emphasis,   
        Voda,               // vod,
        Vterm,              // vref,         
        TR_NO_FLOAT         // equalization,          
        );                                      
    for (int w = 0; w < 4; ++w)
    {
        EV_Pgid pg = m_pgid.ForceWire(w);

        // put the PPMU in voltmeter mode
        serdes_current_ppmu (pg, 0.0, 1e-3, 1.0, -1, 2.5, APPLY, 100e-6);
        serdes_connect_pins(pg, EV_SERDES_DCL, 700e-6);
    }
}
void HsioLevelsBase::CommonSetup (void)
{
    // These values are not available during the constructor
    // Members of derived classes are not constructed before the base class
    m_lo_lim = m_arr[0];
    m_hi_lim = m_arr[LIN_INTERP_PT_QTY - 1];
    UtilitySetup (cm_vih);
}
void HsioLevelsBase::SetLevel (LevelSelection sel, tr_float_t val, TxPinMode mode)
{
    tr_float_t vil, vih, vob, vod, vref;

    vil = vob = vod = vref = TR_NO_FLOAT;
    vih = cm_vih;

    switch (sel)
    {
    case SelVih:       
        vih = val;   
        vil = vih / 2 - 200e-3;
        break;
    case SelVis:       
        vil = cm_vih + val / 2;   
        vih = cm_vih - val / 2;
        break;
    case SelVshiftp: // Unable to separate these two.
    case SelVshisftn:   
        vob = cm_vih + val / 2;   
        vih = cm_vih - val / 2;
        vil = vih - 400e-3; 
        break;
    case SelVterm:      
        vref = val;  break;
    case SelVoda:       
        vod = val;  break;
    }
    serdes_levels
        (   
            m_pgid.DlogGroup(), vil, vih, vob,
            TR_NO_FLOAT, // vcom,
            TR_NO_FLOAT, // emphasis,
            vod, vref,
            TR_NO_FLOAT // equalization,
        );
    SetTxMode (mode);
}

void HsioLevelUtility::SetTxMode (TxPinMode mode)
{
    int
        oob = 0x9 << 3, // pshifton = mshifton = 0, shiftpol = 1 -> shift off during oob
        dp 
            = 0x3 << 16 // term signal selects oob
            | 0x3 << 14; // SW control of term signal
    switch (mode)
    {
    case txNormal  : return; // No need to change the transmit configuration
    case txOobDis  : 
        oob |= 0x4; // watch data. ignore term
        dp |= 0x2 << 18; // Set Data to a value
        break;
    case txBothHigh: 
        oob |= 0x7; // ignore both term and data
        break; 
    }
    tr_write_int(STXDPCTL, m_pgid.DlogGroup(), dp, TPA_0);
    tr_write_int(LOTXOOBCTL, m_pgid.DlogGroup(), oob, TPA_0);
}
HsioLevelsVswing::~HsioLevelsVswing (void)
{
}
HsioLevelsVihBase::~HsioLevelsVihBase (void)
{
}
HsioLevelsBase::~HsioLevelsBase (void)
{
}
HsioLevelsVshiftBase::~HsioLevelsVshiftBase (void)
{
}
HsioLevelsVterm::~HsioLevelsVterm (void)
{
}
HsioLevelsVoda::~HsioLevelsVoda (void)
{
}
DcvStatus HsioLevelsBase::Test(void)
{
    switch (dcvType) 
    {
    case DcvCalibrationType: 
        {
            m_bad_lanes.clear();
            tr_float_t 
                low [MAX_HSIO_SYS_LANE_QTY], 
                high [MAX_HSIO_SYS_LANE_QTY],
                buf[MAX_HSIO_SYS_LANE_QTY * LIN_INTERP_PT_QTY],
                *msmt[LIN_INTERP_PT_QTY];
            gn_off_pr lin[MAX_HSIO_SYS_LANE_QTY];
            DlogIdCounter id (10 * m_id_seg, 10);
            evPinIterator pinInfo(m_pgid.DlogGroup());
            EV_Pgid lane;

            // Set Default Cal Values
            HsioCalInhibit(m_pgid.DlogGroup(), true);
            for (lane = pinInfo.Next(); !pinInfo.Done(); lane = pinInfo.Next()) 
                m_adj.SetHardware(lane.GetTCResource());
            HsioCalInhibit(m_pgid.DlogGroup(), false);

            id.PushTitle("Coarse Measurements", m_id_seg);
            m_LimSpecCol = LimCoarseCal;
            CoarseMeasure(low, high, id);
            id.PopTitle();

            id.StepTitle("Preliminary Calibration");
            SetPrelimCal(lin, low, high, id);

            id.PushTitle("Fine Measurements", m_id_seg);
            m_LimSpecCol = LimFineCal;
            FineMeasure (msmt, buf, id, 0);
            id.PopTitle();

            id.StepTitle("Final Calibration");
            SetFinalCal(lin, msmt, id);
        }
        break;
    case DcvCheckType: 
        {
            tr_float_t 
                low [MAX_HSIO_SYS_LANE_QTY], 
                high [MAX_HSIO_SYS_LANE_QTY];
            DlogIdCounter id (m_id_seg, 10);

            m_LimSpecCol = LimCheck;
            CoarseMeasure(low, high, id);
        }
        break;
    case DcvVerifyType:
        {
            tr_float_t
                buf[MAX_HSIO_SYS_LANE_QTY * (2 + LIN_INTERP_PT_QTY)],
                *msmt[LIN_INTERP_PT_QTY + 2];
            DlogIdCounter id (m_id_seg, 10);

            m_LimSpecCol = LimVerify;
            FineMeasure(msmt, buf, id, -seg_sz()/2);
        }
        break;
    }
    return DcvResultConverter().result();
}
bool HsioLevelsBase::GoodLane(EV_Pgid lane)
{
    int firstHsioRes = UTL_GetFirstHsioResource();
    return m_bad_lanes.end() == m_bad_lanes.find((lane.GetTCResource()- firstHsioRes) >> 2);
}
void HsioLevelsBase::gn_off_pr::set_parabola_xs (tr_float_t x3, tr_float_t x2, tr_float_t x1)
{
    m_xm = (x1 + x2) / 2;
    m_exp = x3;
    x2 -= m_xm;
    x3 -= m_xm;
    m_par_div = (x3 * x3 - x2 * x2)/2;
}
HsioLevelsBase::gn_off_pr HsioLevelsBase::gn_off_pr::set_parabola_y (tr_float_t y)
{
    m_par_slope = (y - m_exp) / m_par_div;
    return *this;
}
double HsioLevelsBase::gn_off_pr::correct (double exp, double meas)
{
    meas -= exp;
    return exp * gain + offset - meas/(gain + m_par_slope *(exp - m_xm));
}
HsioLevelsBase::gn_off_pr::gn_off_pr(void)
{
    m_par_slope = 0;
}
double 
    HsioLevelsBase::gn_off_pr::m_par_div,
    HsioLevelsBase::gn_off_pr::m_xm,
    HsioLevelsBase::gn_off_pr::m_exp;

void HsioLevelsBase::SetFinalCal (gn_off_pr *lin, tr_float_t **msmt, DlogIdCounter &idc)
{
    tr_float_t 
        *ptr[LIN_INTERP_PT_QTY], expect[LIN_INTERP_PT_QTY],
        x = m_lo_lim;
    int j;
    EV_Pgid pg = m_pgid.DlogGroup();

    for (j = 0; j < LIN_INTERP_PT_QTY; ++j)
    {
        expect[j] = x;
        x += seg_sz();
    }
    std::copy(msmt, &msmt[LIN_INTERP_PT_QTY], ptr);
    if (m_dlogCVs)
    {
        tr_float_t buf[MAX_HSIO_SYS_LANE_QTY];
        gn_off_pr *p_end = &lin[pg.NumPins()];

        for (j = 0; j < LIN_INTERP_PT_QTY; ++j)
        {
            std::ostringstream os;

            gn_off_pr::m_exp  = expect[j];
            os << "Cal Point #" << j;
            std::transform(lin, p_end, msmt[j], buf, std::mem_fun_ref(&gn_off_pr::correct));
            DataLogPgrp(os.str().c_str(), pg, buf, idc.Inc(), gn_off_pr::m_exp, LimFinalCal);
        }
    }

    evPinIterator pinInfo(pg);
    EV_Pgid lane;
    int smry = 0;

    HsioCalInhibit(m_pgid.DlogGroup(), true);
    for (lane = pinInfo.Next(); !pinInfo.Done(); lane = pinInfo.Next()) 
    {
        if (GoodLane(lane))
        {
            std::transform(expect, &expect[LIN_INTERP_PT_QTY], ptr, m_arr, *lin);
            Finish_2d();
            m_saver.save(lane, m_adj);
        }
        else
            m_saver.get(lane, m_adj);
        m_adj.SetHardware(lane.GetTCResource());
        ++lin;
        for (j = 0; j < LIN_INTERP_PT_QTY; ++j)
            ++(ptr[j]);
    }
    HsioCalInhibit(m_pgid.DlogGroup(), false);
}
void HsioLevelsBase::SetPrelimCal 
    (gn_off_pr *lin, tr_float_t *low, tr_float_t *high, DlogIdCounter &idc)
{
    evPinIterator pinInfo(m_pgid.DlogGroup());
    EV_Pgid lane;
    int smry = 0;
    gn_off_pr *beg = lin;

    HsioCalInhibit(m_pgid.DlogGroup(), true);
    for (lane = pinInfo.Next(); !pinInfo.Done(); lane = pinInfo.Next()) 
    {
        if (GoodLane(lane))
            lin->gain =  (m_hi_ruf - m_lo_ruf) / (*high - *low);
        else
            lin->gain = 1;
        lin->offset = m_hi_ruf - lin->gain *  *high;
        SetHwGnOff (lane, *lin);
        ++lin;
        ++low;
        ++high;
    }
    HsioCalInhibit(m_pgid.DlogGroup(), false);
    if (m_dlogCVs)
    {
        tr_float_t buf[MAX_HSIO_SYS_LANE_QTY];
        std::transform(beg, lin, buf, std::mem_fun_ref(&gn_off_pr::get_gain));
        DataLogPgrp ("Gain", m_pgid.DlogGroup(), buf, idc.Inc(), 1.0, LimCalGain);
        std::transform(beg, lin, buf, std::mem_fun_ref(&gn_off_pr::get_off));
        DataLogPgrp ("OffSet", m_pgid.DlogGroup(), buf, idc.Inc(), 0, LimCalOff);

    }
    if (!m_dlogCVs) // Use one Test ID to make sure the next title is consistent
        idc.Tid();
}
#ifdef HSIO_POSITIVE_VSHIFT
void HsioLevelsVshiftBase::SetFinalCal   
    (gn_off_pr *lin, tr_float_t **msmt, DlogIdCounter &idc)
{
    int 
        sz = m_pgid.DlogGroup().NumPins(),
        zix = LIN_INTERP_PT_QTY-2; // Index for the zero volt settings
    tr_float_t
        *yVolt = msmt[zix -10],                  // -1 Volt
        *ymv = msmt[zix -1],  // -100 mVolt
        *yz = msmt[zix],   // 0 Volt
        *ypv = msmt[zix+1];  //  +100 mVolt

    std::transform
        (yVolt, &yVolt[sz], ymv, ypv, 
         extrapolate(-10 * seg_sz(), -seg_sz(), seg_sz()));
    std::transform
        (ymv, &ymv[sz], yz, yz, 
         extrapolate(-seg_sz(), -seg_sz()/4, 0));

    HsioLevelsBase::SetFinalCal (lin, msmt, idc);

}
#endif
void HsioLevelsSaturate::SetFinalCal
    (gn_off_pr *lin, tr_float_t **msmt, DlogIdCounter &idc)
{
    tr_float_t 
        *y1 = msmt[LIN_INTERP_PT_QTY - 2],
        *y2 = msmt[LIN_INTERP_PT_QTY - 1];
    int qty =m_pgid.DlogGroup().NumPins() ;

    std::transform 
        (y1, &y1[qty], y2, y2, extrapolate(-seg_sz(), m_max_setting, 0));
    gn_off_pr::set_parabola_xs(m_lo_lim, m_lo_ruf, m_hi_ruf);
    std::transform(lin, &lin[qty], *msmt, lin, std::mem_fun_ref(&gn_off_pr::set_parabola_y));
    HsioLevelsBase::SetFinalCal (lin, msmt, idc);
}
HsioLevelsSaturate::extrapolate::extrapolate (double x1, double x2, double x3)
{
    m_x1 = x1;
    m_x2 = x2;
    m_x3 = x3;
}
double HsioLevelsSaturate::extrapolate::operator() (double y1, double y2)
{
    return ((m_x1 - m_x3)*y2 - (m_x2 - m_x3)*y1)/(m_x1 - m_x2);
}
void HsioLevelsBase::SetHwGnOff (EV_Pgid lane, gn_off_pr &lin)
{
    double
        x, *pt = m_arr;

    for (double x = m_lo_lim; x < m_hi_lim + 30e-3; x += seg_sz())
        *pt++ = x * lin.gain + lin.offset;
    Finish_2d ();
    m_adj.SetHardware(lane.GetTCResource());
}
// void HsioLevelsVih::SetHwGnOff (EV_Pgid lane, gn_off_pr &lin) // 2D interpolation
// {
//     for (int j = 0; j < LIN_INTERP_PT_QTY; ++j)
//     {
//         tr_write_int(BPESWINGIX, lane, j, 0);
//         HsioLevelsBase::SetHwGnOff (lane,lin);
//     }
// }
double HsioLevelsBase::seg_sz(void)
{
    return (m_hi_lim - m_lo_lim) / LIN_INTERP_SEG_QTY;
}
HsioLevelsOneDim::HsioLevelsOneDim 
        (TaskSet &set, std::string title, double lo_ruf, double hi_ruf,
     HsioBoardCalData::levelOneDim &lvl_adj, int id_seg, LimSpecRow lim_row) 
: HsioLevelsBase(set,title,lo_ruf,hi_ruf,lvl_adj,lvl_adj.m_val,id_seg, lim_row),
    m_1d_adj (lvl_adj)
{
}
HsioLevelsVihBase::HsioLevelsVihBase
        (TaskSet &set, std::string title, HsioBoardCalData::levelBase &adj,
     HsioBoardCalData::levelBase::LvlArray &arr, HsioBoardCalData::levelVih &vih_adj, double gain, int id_seg) : m_vih_adj(vih_adj), gainRangeCorrection(gain)
, HsioLevelsBase (set, title, 0.23, 1.02, adj, arr, id_seg, LimVih)
{
}
HsioLevelsVih::HsioLevelsVih(TaskSet &set)
: HsioLevelsVihBase (set, "Vih 1.8V", m_vihA_adj, m_vihA_adj.m_val[0], m_vihA_adj, 1.0, 5)
{
}
HsioLevelsVih1V5::HsioLevelsVih1V5(TaskSet &set)
: HsioLevelsVihBase (set, "Vih", m_vihB_adj, m_vihB_adj.m_val[0], m_vihB_adj, 1.2, 5)
{
}
HsioLevelsVswing::HsioLevelsVswing(TaskSet &set)
: HsioLevelsSaturate (set, "Vswing", -1.0, -0.25, m_adj, 25, LimVswing)
{
    if (DcvVerifyType == set.type) 
    {
        m_max_setting = - 100e-3;
        --m_fine_ms_ct;
    }
}
HsioLevelsVterm::HsioLevelsVterm(TaskSet &set)
: HsioLevelsOneDim (set, "Vterm", 0.23, 1.02, m_adj, 5, LimVterm)
{
}
HsioLevelsVshiftPos::HsioLevelsVshiftPos (TaskSet &set)
: HsioLevelsVshiftBase (set, "Vshift Positive", m_adj, SelVshiftp,  wireTxp) 
{
}
HsioLevelsVshiftNeg::HsioLevelsVshiftNeg (TaskSet &set)
: HsioLevelsVshiftBase (set, "Vshift Negative", m_adj, SelVshisftn, wireTxn)
{
}
HsioLevelsVoda::HsioLevelsVoda (TaskSet &set)
: HsioLevelsOneDim (set, "Voda", -0.890, 0.890, m_adj, 5, LimVoda)
{
    m_rxp = m_pgid.ForceWire(wireRxp);
    m_rxn = m_pgid.ForceWire(wireRxn);
}
HsioLevelsSaturate::HsioLevelsSaturate 
    (TaskSet &set, std::string title, double lo_ruf, double hi_ruf,
     HsioBoardCalData::levelOneDim &lvl_adj, int id_seg, LimSpecRow lim_row)
: HsioLevelsOneDim (set, title, lo_ruf, hi_ruf, lvl_adj, id_seg, lim_row)
{
    // Set up for saturation
    if (DcvCalibrationType == set.type) 
        m_max_setting = - 30e-3;
}
HsioLevelsVshiftBase::HsioLevelsVshiftBase 
    (TaskSet &set, std::string title, HsioBoardCalData::levelOneDim &lvl_adj, 
     LevelSelection level, LaneWire wire)
: HsioLevelsSaturate (set, title, -1,	-0.15, lvl_adj, 5, LimVshift)
{
    m_level = level;
    m_wire  = wire;
}

HsioLevelsBase::HsioLevelsBase 
    (TaskSet &set, std::string title, double lo_ruf, double hi_ruf,
     HsioBoardCalData::levelBase &adj,
     HsioBoardCalData::levelBase::LvlArray &arr, int id_seg, LimSpecRow lim_row)
: HsioLevelUtility(set, title + " Levels"),
    m_arr(arr), m_saver(set.m_saver), m_adj(adj)
{
    // m_lo_lim = lo_lim;
    m_lo_ruf = lo_ruf;
    m_hi_ruf = hi_ruf;
    m_max_setting =  100.0 ; // Out of the way 
    m_id_seg = id_seg; 
    m_dlogCVs = set.m_dlogCVs;
    m_lim_row = lim_row; 
    switch (set.type)
    {
        case DcvCalibrationType : m_fine_ms_ct = LIN_INTERP_PT_QTY; break;
        case DcvVerifyType      : m_fine_ms_ct = 2 + LIN_INTERP_SEG_QTY; break;
    }
}
HsioLevelUtility::HsioLevelUtility ( dcvTaskSetup &set, std::string title )
: DcvTask (set.finish(title)), m_pgid(set.m_pg, 2)
{
    m_LimSpecCol = LimVerify;
}
HsioLevelUtility::~HsioLevelUtility (void)
{
}
HsioLevelsBase::TaskSet::~TaskSet (void)
{
}
HsioLevelsBase::TaskSet::TaskSet 
    (DiagRegistry reg[], evc_Pgid cpg, DcvRoutineTypes routine, 
     bool dlogCVs, HsioLevelCalSaver &saver)
: dcvTaskSetup (reg, cpg, routine),
    m_saver (saver)
{
    m_dlogCVs = dlogCVs;
}
void HsioLevelsBase::CoarseMeasure 
    (tr_float_t *low, tr_float_t *high, DlogIdCounter &id)
{
    EV_Pgid pg = m_pgid.DlogGroup();

    id.StepTitle ("Lower Setting");
    Measure(m_lo_ruf, low, id);
    DataLogPgrp 
        ("Calculated Results", pg, low, id.Inc(), m_lo_ruf, m_lim_row);
    id.StepTitle("Upper Setting");
    Measure(m_hi_ruf, high, id);
    DataLogPgrp 
        ("Calculated Results", pg, high, id.Inc(), m_hi_ruf, m_lim_row);
}
void HsioLevelsBase::FineMeasure   
    (tr_float_t **msmt, tr_float_t *buf, DlogIdCounter &id, tr_float_t setting)
{
    buf += MAX_HSIO_SYS_LANE_QTY * m_fine_ms_ct;
    tr_float_t **ptr = msmt;
    int j;
    EV_Pgid grp = m_pgid.DlogGroup();

    // Allocate the buffer to the measurements
    for (j = 0; j < m_fine_ms_ct; ++j) 
        *ptr++ = buf -= MAX_HSIO_SYS_LANE_QTY;

    ptr = msmt;
    setting += m_lo_lim;
    for (j = 0; j < m_fine_ms_ct; ++j) 
    {
        std::ostringstream os;
        tr_float_t s = std::min<tr_float_t>(setting, m_max_setting); 

        s = std::min<tr_float_t>(s, m_hi_lim); 
        s = std::max<tr_float_t>(s, m_lo_lim);
        os << "Segment Point # " << 1 + j;
        id.StepTitle(os.str().c_str());
        Measure(s, *ptr, id);
        DataLogPgrp ("Calculated Results", grp, *ptr, id.Inc(), s, m_lim_row); 
        ptr++;
        setting += seg_sz();
    }
}
void HsioLevelsBase::setup (void)
{
    CommonSetup ();
    // Set up the Lodi to generate Vih on both pins when Term is low
    tr_write_int(LOTXOOBCTL, m_pgid.DlogGroup(), 
                 0x7                // dinh_on = 1
                 | (0x9 << 3), 0);  // pshifton, mshifton =0, shiftpol = 1
    tr_write_int(STXDPCTL, m_pgid.DlogGroup(),
                 (0x3 << 14)    // dignostic mode for the term signal
                 | (0x3 << 16), 0); // term_p/n H/L Shift off
}
tr_float_t avg_pair (tr_float_t a, tr_float_t b)
{
    return (a + b) / 2;
}

void HsioLevelsVihBase::Measure (double setting, tr_float_t *msmt, DlogIdCounter &idc)
{
    double set = setting * gainRangeCorrection;  //correction for 1.5V range cal values
    SetLevel(SelVih, set, txBothHigh);

    tr_float_t txp[MAX_HSIO_SYS_LANE_QTY], txn[MAX_HSIO_SYS_LANE_QTY];

    DlogPpmuVoltage("Tx Positive", wireTxp, txp, idc.Inc(), setting, LimVih);
    DlogPpmuVoltage("Tx Negative", wireTxn, txn, idc.Inc(), setting, LimVih);
    std::transform(txp, &txp[m_pgid.DlogGroup().NumPins()], txn, msmt, avg_pair); 
}
const tr_float_t HsioLevelsBase::cm_vih = 750e-3;

void HsioLevelUtility::DriveSetup(void)
{
    tr_write_int(LOTXOOBCTL, m_pgid.DlogGroup(), 
                 0x4                // dinh_on, dinh_en = 0
                 | (0x9 << 3), 0);  // pshifton, mshifton =0, shiftpol = 1
    tr_write_int(STXDPCTL, m_pgid.DlogGroup(),
                 (0x3 << 14)    // dignostic mode for the term signal
                 | (0x3 << 16) // term_p/n H/L Shift off
                 | (0x2 << 18), 0); // Drv2_p/n L/H 
    tr_write_int(LOTXCSR, m_pgid.DlogGroup(), 0x4, 0); // Data from SD
}
void HsioLevelsVswing::setup (void)
{
    CommonSetup ();
    DriveSetup ();
}
void HsioLevelsVswing::Measure (double setting, tr_float_t *msmt, DlogIdCounter &idc)
{
    SetLevel (SelVis, setting, txOobDis);

    tr_float_t 
        txp[MAX_HSIO_SYS_LANE_QTY],  txn[MAX_HSIO_SYS_LANE_QTY],
        high[MAX_HSIO_SYS_LANE_QTY], low[MAX_HSIO_SYS_LANE_QTY];
    int sz = m_pgid.DlogGroup().NumPins();
    std::minus<tr_float_t> diff;

    idc.PushTitle("Tx Positive", 5);
    tr_write_int(STXDPCTL, m_pgid.DlogGroup(), 0x3 << 18, 0);
    DlogPpmuVoltage("Txp high voltage", wireTxp, high, idc.Inc(), cm_vih - setting/2, LimVswWrHi);
    tr_write_int(STXDPCTL, m_pgid.DlogGroup(), 0x2 << 18, 0);
    DlogPpmuVoltage("Txp low voltage",  wireTxp, low,  idc.Inc(), cm_vih + setting/2, setting, LimVswWrLo);
    std::transform(low, &low[sz], high, txp, diff);
    DataLogPgrp("Txp Swing", m_pgid.DlogGroup(), txp, idc.Inc(), setting, LimVswWrDelta);

    idc.StepTitle("Tx Negative High");
    DlogPpmuVoltage("Txn high voltage", wireTxn, high, idc.Inc(), cm_vih - setting/2, LimVswWrHi);
    tr_write_int(STXDPCTL, m_pgid.DlogGroup(), 0x3 << 18, 0);
    DlogPpmuVoltage("Txn low voltage", wireTxn, low, idc.Inc(), cm_vih + setting/2, setting, LimVswWrLo);
    std::transform(low, &low[sz], high, txn, diff);
    DataLogPgrp("Txn Swing", m_pgid.DlogGroup(), txn, idc.Inc(), setting, LimVswWrDelta);

    idc.StepTitle("Calculated Result");
    idc.PopTitle();
    std::transform(txp, &txp[sz], txn, msmt, avg_pair);
}
void HsioLevelsVshiftBase::Measure (double setting, tr_float_t *msmt, DlogIdCounter &idc)
{
    SetLevel (m_level, setting, txBothHigh);

    tr_float_t 
        pos[MAX_HSIO_SYS_LANE_QTY], neg[MAX_HSIO_SYS_LANE_QTY],
        *neg_end = &neg[m_pgid.DlogGroup().NumPins()];

    tr_write_int(STXDPCTL, m_pgid.DlogGroup(), (0x3 << 16), 0); // term_p/n H/L No Shift
    DlogPpmuVoltage("Shift Off", m_wire, pos, idc.Inc(), cm_vih - setting/2, LimVshWrHi);

    tr_write_int(STXDPCTL, m_pgid.DlogGroup(), 0x2 << 16, 0); // term_p/n L/H Shift on
    DlogPpmuVoltage("Shift On", m_wire, neg, idc.Inc(), cm_vih + setting/2, LimVshWrLo);

    std::transform(neg, neg_end, pos, msmt, std::minus<tr_float_t>());
}
void HsioLevelsVterm::setup(void)
{
    CommonSetup ();
    tr_write_int (LORXCSR, m_pgid.DlogGroup(), 0x2 << 2, 0); // Drive the term resistors
}
void HsioLevelsVterm::Measure (double setting, tr_float_t *msmt, DlogIdCounter &idc)
{
    SetLevel(SelVterm, setting, txNormal);

    tr_float_t rxp[MAX_HSIO_SYS_LANE_QTY], rxn[MAX_HSIO_SYS_LANE_QTY];

    DlogPpmuVoltage("Rx Positive", wireRxp, rxp, idc.Inc(), setting, LimVterm);
    DlogPpmuVoltage("Rx Negative", wireRxn, rxn, idc.Inc(), setting, LimVterm);
    std::transform(rxp, &rxp[m_pgid.DlogGroup().NumPins()], rxn, msmt, avg_pair);
}
void HsioLevelUtility::cleanup (void) 
{
    tr_write_int(LOTXOOBCTL, m_pgid.DlogGroup(), 
                 0x5            // dinh_on = 0 dinh_en = 1 TERM enables vswing
                 | (0x9 << 3),   // vshift on when TERM disables vswing
                 0); 
    tr_write_int(STXDPCTL, m_pgid.DlogGroup(), (0x2 << 14), 0);    // normal path for the term signal
    tr_write_int(LOTXCSR, m_pgid.DlogGroup(), 0x5, 0); // Data from Lapis
    tr_write_int (LORXOUTCTL, m_pgid.DlogGroup(), 0x6, 0); // enable QH  disable QL & DATA pins
    tr_write_int (LORXCSR, m_pgid.DlogGroup(), 0x2 << 2, 0); // Connect the term resistors
    for (int w = 0; w < 4; ++w)
    {
        EV_Pgid pg = m_pgid.ForceWire(w);

        serdes_disconnect_pins(pg, EV_SERDES_DCL);
        remove (pg);
    }
}
void HsioLevelUtility::remove(EV_Pgid pg)
{
    serdes_current_ppmu
        (
        pg,          // &pin_def,
        TR_NO_FLOAT, // &value,
        TR_NO_FLOAT, // i_range,
        TR_NO_FLOAT, // v_range,
        TR_NO_FLOAT, // v_lim_lo,
        TR_NO_FLOAT, // v_lim_hi,
        REMOVE,      // state,
        TR_NO_FLOAT  // delay,
        );
}
void HsioLevelUtility::DataLogPgrp 
    (const char *title, EV_Pgid grp, tr_float_t *vals, DlogIdCounter &TestId, double nom, double setting, LimSpecRow spec)
{
    const LimItem &lim = m_limItems[spec];
    double
        tol = fabs(setting) * lim.m_spec[m_LimSpecCol].scale + lim.m_spec[m_LimSpecCol].offset,
        minVal = nom - tol,
        maxVal = nom + tol;
    bool bpoint = false;

    DiagCriteria::bp_disableBreakPts ();

    evPinIterator pinInfo(m_pgid.DlogGroup());
    EV_Pgid lane;
    int slot, bad = 0, smry = -1;

    for (lane = pinInfo.Next(); !pinInfo.Done(); lane = pinInfo.Next()) 
        if (!DataLogPin (TestId, title, *vals++, minVal,  maxVal, lim.m_unit, lane, slot)) 
        {
            smry = slot;
            ++bad;
        }
    if (smry < 0)
        smry = slot;
    DiagCriteria::bp_enableBreakPts ();
    if 
        (
         !tester->DLog (-1, "Bad Lanes", bad, 0, 0, U_INT, "", smry, 1)
         || TestId.LogPass()
         )
	tester->DLogTestMessage (-1, "-");
}
bool HsioLevelUtility::DataLogPin 
    (DlogIdCounter &TestId, const char *title, tr_float_t val, tr_float_t minVal, tr_float_t maxVal, STI_UNITS unt,
     EV_Pgid lane, int & slot)
{
    int 
        tcn = lane.GetTCResource(),
        pin;
    UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();
    int firstHsioRes = UTL_GetFirstHsioResource();

    if (!EVt_CONNECTED_TO_TESTER)
        val = (minVal + maxVal) / 2;
    utl->GetSlotAndChannel(tcn, slot, pin);
    pin++; // the pins should be 1 based

    TestId.Headings(val, minVal, maxVal);
    if (tester->DLog 
            (TestId.Current(), title, val, minVal,  maxVal, unt, "", slot, pin))
        return true;
    m_bad_lanes.insert((tcn - firstHsioRes) >> 2);
    return false;
}
const struct HsioLevelUtility::LimItem HsioLevelUtility::m_limItems [LimRowMax] =
{
    //       LimCheck ,     LimCoarseCal ,     LimFineCal ,     LimVerify
    {U_V,    {{300e-3, 0.0}, {300e-3,     0.0}, {50e-3,    0.0}, {15e-3,   0.0}}},  // LimVih,
    {U_V,    {{300e-3, 0.0}, {300e-3,     0.0}, {50e-3,    0.0}, {2e-3,    1e-2}}}, // LimVswing, 
    {U_V,    {{300e-3, 0.0}, {15e-3,      0.0}, {15e-3,    0.0}, {15e-3,   0.0}}},  // LimVswWrHi,
    {U_V,    {{300e-3, 0.0}, {300e-3,     0.0}, {100e-3,   0.0}, {15e-3,   1e-2}}}, // LimVswWrLo,
    {U_V,    {{300e-3, 0.0}, {300e-3,     0.0}, {100e-3,   0.0}, {2e-3,    1e-2}}}, // LimVswWrDelta,
    {U_V,    {{300e-3, 0.0}, {300e-3,     0.0}, {50e-3,    0.0}, {15e-3,   0.0}}},  // LimVshift,
    {U_V,    {{300e-3, 0.0}, {15e-3,      0.0}, {15e-3,    0.0}, {15e-3,   0.0}}},  // LimVshWrHi,
    {U_V,    {{300e-3, 0.0}, {300e-3,     0.0}, {50e-3,    0.0}, {15e-3,   0.0}}},  // LimVshWrLo,
    {U_V,    {{300e-3, 0.0}, {300e-3,     0.0}, {50e-3,    0.0}, {10e-3,   0.0}}},  // LimVterm,
    {U_V,    {{300e-3, 0.0}, {300e-3,     0.0}, {50e-3,    0.0}, {10e-3,   0.0}}},  // LimVoda,
    {U_V,    {{0.0,    0.0}, {0.0,        0.0}, {300e-3,   0.0}, {0.0,     0.0}}},  // LimFinalCal,
    {U_NULL, {{0.0,    0.0}, {300e-3,     0.0}, {150e-3,   0.0}, {0.0,     0.0}}},  // LimCalGain,
    {U_V,    {{0.0,    0.0}, {300e-3,     0.0}, {200e-3,   0.0}, {0.0,     0.0}}},  // LimCalOff,
};
void HsioLevelUtility::DlogPpmuVoltage 
    (const char *title, LaneWire wire, tr_float_t *val, DlogIdCounter &TestId, double nom, double setting, LimSpecRow spec)
{
    EV_Pgid grp = m_pgid.ForceWire(wire);
    MvPpmu(grp, val );
    DataLogPgrp(title, grp, val, TestId, nom, setting, spec);
}
void HsioLevelsVihBase::Finish_2d(void)
{
    for (int j = 1; j < LIN_INTERP_PT_QTY; ++j)
        std::copy (m_arr, &m_arr[LIN_INTERP_PT_QTY], m_vih_adj.m_val[j]);
}
HsioLevelsOneDim::~HsioLevelsOneDim(void)
{
}
void  HsioLevelsVoda::setup(void)
{
    const tr_float_t vsame = 750e-3;

    CommonSetup ();
    SetLevel(SelVterm, vsame, txNormal);
    Drive(m_rxn, vsame);
    Drive(m_rxp, vsame);
    HsioDcvPoll(BPEST, m_rxn,
                  ( 1 << 11) // FIFO Empty
                | ( 1 << 9 ) // PMU busy
                | ( 1 << 7 ) // D/A's ??
                | ( 1 << 5 ) // Lodi
                | ( 1 << 2 ) //  D/A
                | ( 1 << 0 ), // DUT Relay
                0, 20e-3, "Lodi Receiver Setup");
    tr_write_int (LORXCSR, m_pgid.DlogGroup(), 
                  0x2             // Differential Compare Mode
                  | 0x3 << 2, 0); // Float the term resistors
    tr_write_int (LORXMD, m_pgid.DlogGroup(),
                  0 // QH Differential compare
                  | (0xd << 4), 0); // QL XNOR
    tr_write_int (LORXOUTCTL, m_pgid.DlogGroup(), 0x4, 0); // enable QH & QL, disable DATA pins
}
void HsioLevelsVoda::remove(EV_Pgid pg)
{
    serdes_voltage_ppmu
        (
        pg,          // &pin_def,
        TR_NO_FLOAT, // &value,
        TR_NO_FLOAT, // v_range,
        TR_NO_FLOAT, // i_range,
        TR_NO_FLOAT, // clamp_lo,
        TR_NO_FLOAT, // clamp_hi,
        REMOVE,      // state,
        TR_NO_FLOAT // delay,
        );
}
class voda_search : public dcv_rt_search
{
protected:
    virtual void call_back(UINT *fail_count); 
    virtual UINT pin_call_back(EV_Pgid pin, tr_float_t result); 
public:
    voda_search (void);
};
void HsioLevelsVoda::Drive (EV_Pgid pg, tr_float_t v)
{
    serdes_voltage_ppmu
        (pg,     // int32          pin_def,
        v,       // &value,
        500e-3,  // v_range, 
        20e-3,   // i_range, 
        30e-3,   // clamp_lo,
        30e-3,   // clamp_hi,
        APPLY,   // state,   
        2e-3);   // delay);  
}
void  HsioLevelsVoda::Measure (double setting, tr_float_t *msmt, DlogIdCounter &idc)
{
    double v_n = 0.75 - setting * (0.8 / 1.5);
    voda_search srch;

    SetLevel(SelVoda, setting, txNormal);
    Drive (m_rxn, v_n);
    srch.Run (m_rxp, msmt);
    std::transform(msmt, &msmt[m_rxp.NumPins()], msmt, std::bind2nd(std::minus<tr_float_t>(), v_n));
}

voda_search::voda_search (void)
: dcv_rt_search (low_pass_binary, 50e-6, 100, -50e-3, 1.55)
{
}

void voda_search::call_back(UINT *fail_count)
{
    dcv_rt_search::call_back(fail_count);  // sets the PPMU, zeroes the fail count

    for (int j = 0; j < m_max_fail; ++j) 
    {
        UINT *fptr = fail_count;
        evPinIterator pinInfo(m_pg);
        EV_Pgid lane;
        int32 err;

        for (lane = pinInfo.Next(); !pinInfo.Done(); lane = pinInfo.Next()) 
        {
            if ((1<<17) & tr_read_int(TPA_0, SRXDPCTL, lane, &err)) 
                ++*fptr;
            ++fptr;
        }
    }
}
UINT voda_search::pin_call_back(EV_Pgid pin, tr_float_t result)
{
    HsioLevelsVoda::Drive(pin, result);
    return 0;                                    
}
 
 
 
 
 
 
 
 
