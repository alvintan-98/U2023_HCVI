//
// HsioLevels.hxx
// Kurt R. Bunce
// Sept 22, 2009
// 
// Code for calibration, verification and functional checking of the 
// Levels system for the HSIO
// 

#ifndef   DCV_HSIO_LEVELS_HXX
#define   DCV_HSIO_LEVELS_HXX

// #include "HsioKrbLibrary.hxx"
#include "HsioDcvLibrary.hxx"
#include "HsioBoardCalData.hxx"
// #include "Missing.hxx"

#define LIN_INTERP_SEG_QTY 16
#define LIN_INTERP_PT_QTY (1 + LIN_INTERP_SEG_QTY)

class HsioLevelUtility : public DcvTask
{
    void MvPpmu (EV_Pgid pg, tr_float_t *val);
protected:
    std::set<int> m_bad_lanes;
    enum {LimCheck, LimCoarseCal, LimFineCal, LimVerify} m_LimSpecCol;
    typedef enum
    {
        LimVih,
        LimVswing,  LimVswWrHi, LimVswWrLo, LimVswWrDelta,
        LimVshift,  LimVshWrHi, LimVshWrLo,
        LimVterm,
        LimVoda,
        LimFinalCal, LimCalGain, LimCalOff, 
        LimRowMax 
    } LimSpecRow;
    struct LimItem
    {
        STI_UNITS m_unit;
            struct
            {
                double offset, scale; 
            } m_spec [4];
    };
    static const struct LimItem m_limItems [LimRowMax];
    typedef enum 
        {wireTxp, wireTxn, wireRxp, wireRxn} LaneWire;
    void UtilitySetup(tr_float_t Vih);
    void DriveSetup (void);
    void common_cleanup (void);
    virtual void cleanup(void);	//reset HW to 'safe' mode. also restore agreed upon
    virtual void remove (EV_Pgid pg); // remove ppmu from force zero current
    void DlogPpmuVoltage 
        (const char *title, LaneWire wire, tr_float_t *val, DlogIdCounter &TestId, double nom, double setting, LimSpecRow spec);
    void DataLogPgrp 
        (const char *title, EV_Pgid grp, tr_float_t *vals, DlogIdCounter &TestId, double nom, double setting, LimSpecRow spec);
    void DlogPpmuVoltage 
        (const char *title, LaneWire wire, tr_float_t *val, DlogIdCounter &TestId, double nom, LimSpecRow spec)
        { DlogPpmuVoltage (title, wire, val, TestId, nom, nom, spec); };
    void DataLogPgrp 
        (const char *title, EV_Pgid grp, tr_float_t *vals,  DlogIdCounter &TestId, double nom, LimSpecRow spec)
        { DataLogPgrp(title, grp, vals, TestId, nom, nom, spec); }; 
    bool DataLogPin 
        (DlogIdCounter &TestId, const char *title, tr_float_t val, tr_float_t minVal, tr_float_t maxVal, STI_UNITS unt, 
         EV_Pgid lane, int & smry);
    typedef enum
        {txOobDis, txBothHigh, txNormal} TxPinMode;
    void SetTxMode (TxPinMode mode);
    HsioPinGroupFilter m_pgid;
public:
    HsioLevelUtility ( dcvTaskSetup &set, std::string title );
    virtual ~HsioLevelUtility (void);
};

class HsioLevelCalSaver
{
public:
    virtual void save (EV_Pgid pin, HsioBoardCalData::levelBase &adj){};
    virtual void get (EV_Pgid pin, HsioBoardCalData::levelBase &adj){};
    virtual ~HsioLevelCalSaver (void) {};
};

class HsioLevelsBase : public HsioLevelUtility
{
    LimSpecRow m_lim_row;
protected:
    class gn_off_pr
    {
        static double m_xm, m_par_div;
        double m_par_slope;
    public:
        gn_off_pr (void);
        double gain, offset;
        static double m_exp;
        double get_gain(void) { return gain; };
        double get_off(void) { return offset; };
        double correct (double exp, double meas);
        double correct (double meas) {return correct(m_exp, meas); };
        double operator() (double exp, tr_float_t *meas) {return correct(exp,*meas); };
        static void set_parabola_xs (tr_float_t x3, tr_float_t x2, tr_float_t x1);
        gn_off_pr set_parabola_y (tr_float_t y);
    };
    // EV_Pgid HsSlot (EV_Pgid lane);
    tr_float_t m_max_setting;
    int m_fine_ms_ct;
    bool m_dlogCVs;
    HsioLevelCalSaver &m_saver;
    HsioBoardCalData::levelBase::LvlArray &m_arr;
//     typedef enum
//         {LimSane, LimSpec} DlogLimitSpec;
    virtual void setup(void);		//set HW and SW state for caldiag to follow
private:
    HsioBoardCalData::levelBase &m_adj;
    // typedef tr_float_t cal_value[LIN_INTERP_PT_QTY];
    int m_id_seg;  // TestID space for each segment
    // reg_names m_cal_reg;
    bool GoodLane (EV_Pgid lane);
    // cal_value &pin_cal(EV_Pgid lane);
    void CoarseMeasure (tr_float_t *low, tr_float_t *high, DlogIdCounter &id);
    void SetPrelimCal  (gn_off_pr *lin, tr_float_t *low, tr_float_t *high, DlogIdCounter &idc);
    void FineMeasure   
        (tr_float_t **msmt, tr_float_t *buf, DlogIdCounter &id, tr_float_t setting);
    DcvStatus result (void);
protected:
    double m_lo_lim, m_lo_ruf, m_hi_ruf, m_hi_lim;
    void CommonSetup (void);
    virtual void SetFinalCal   (gn_off_pr *lin, tr_float_t **msmt, DlogIdCounter &idc);
    double seg_sz(void);
    static const tr_float_t cm_vih;
    typedef enum 
        { SelVih, SelVis, SelVshiftp, SelVshisftn, SelVterm, SelVoda} LevelSelection;
    void SetLevel (LevelSelection sel, tr_float_t val, TxPinMode mode);
    void SetHwGnOff (EV_Pgid lane, gn_off_pr &lin);
    virtual void Finish_2d (void) = 0;
    virtual void Measure (double setting, tr_float_t *msmt, DlogIdCounter &idc) = 0;
    virtual DcvStatus Test(void);	//may implement its own iteration type
public:
    class TaskSet: public dcvTaskSetup
    {
    public:
        bool m_dlogCVs;
        HsioLevelCalSaver &m_saver;
        TaskSet 
            (DiagRegistry reg[], evc_Pgid cpg, DcvRoutineTypes routine, 
             bool dlogCVs, HsioLevelCalSaver &saver);
        virtual ~TaskSet (void);
    };
    HsioLevelsBase 
        (TaskSet &set, std::string title, double lo_ruf, double hi_ruf,
         HsioBoardCalData::levelBase &adj,
         HsioBoardCalData::levelBase::LvlArray &arr, int id_seg, LimSpecRow lim_row);
    virtual ~HsioLevelsBase (void);
};
class HsioLevelsVihBase : public HsioLevelsBase
{
    HsioBoardCalData::levelVih &m_vih_adj;
    double gainRangeCorrection;
    virtual void Measure (double setting, tr_float_t *msmt, DlogIdCounter &idc);
public:
    HsioLevelsVihBase 
        (TaskSet &set, std::string title, HsioBoardCalData::levelBase &adj,
         HsioBoardCalData::levelBase::LvlArray &arr, HsioBoardCalData::levelVih &vih_adj, double gain, int id_seg);
    // virtual void SetHwGnOff (EV_Pgid lane, gn_off_pr &lin); // 2D interpolation
    virtual void Finish_2d (void);
    virtual ~HsioLevelsVihBase (void);
};
class HsioLevelsVih : public HsioLevelsVihBase
{
    HsioBoardCalData::levelVihA m_vihA_adj;
public:
    HsioLevelsVih (TaskSet &set);
};
class HsioLevelsVih1V5 : public HsioLevelsVihBase
{
    HsioBoardCalData::levelVihB m_vihB_adj;
public:
    HsioLevelsVih1V5 (TaskSet &set);
};
class HsioLevelsOneDim : public HsioLevelsBase
{
    HsioBoardCalData::levelOneDim &m_1d_adj;
protected:
    virtual void Finish_2d(void) { };
    HsioLevelsOneDim 
        (TaskSet &set, std::string title, double lo_ruf, double hi_ruf,
         HsioBoardCalData::levelOneDim &lvl_adj, int id_seg, LimSpecRow lim_row); 
    virtual ~HsioLevelsOneDim (void);
};
class HsioLevelsSaturate : public HsioLevelsOneDim
{
    virtual void SetFinalCal(gn_off_pr *lin, tr_float_t * *msmt, DlogIdCounter &idc);
    class extrapolate
    {
        double m_x1, m_x2, m_x3;
    public:
        extrapolate (double x1, double x2, double x3);
        double operator() (double y1, double y2);
    }; 
protected:
    HsioLevelsSaturate 
        (TaskSet &set, std::string title, double lo_ruf, double hi_ruf,
         HsioBoardCalData::levelOneDim &lvl_adj, int id_seg, LimSpecRow lim_row);
    virtual ~HsioLevelsSaturate (void) {};
};
class HsioLevelsVswing :public HsioLevelsSaturate
{
    HsioBoardCalData::levelVswing m_adj;
    virtual void Measure (double setting, tr_float_t *msmt, DlogIdCounter &idc); 
    virtual void setup();
public:
    HsioLevelsVswing (TaskSet &set);
    virtual ~HsioLevelsVswing (void);
};
class HsioLevelsVshiftBase :public HsioLevelsSaturate
{
    virtual void Measure (double setting, tr_float_t *msmt, DlogIdCounter &idc); 
    LevelSelection m_level;
    LaneWire m_wire;
    // virtual void SetFinalCal   (gn_off_pr *lin, tr_float_t **msmt, DlogIdCounter &idc);
public:
    HsioLevelsVshiftBase 
        (TaskSet &set, std::string title, HsioBoardCalData::levelOneDim &lvl_adj, 
         LevelSelection level, LaneWire wire);
    virtual ~HsioLevelsVshiftBase (void);
};
class HsioLevelsVshiftPos : public HsioLevelsVshiftBase
{
    HsioBoardCalData::levelVshiftp m_adj;
public:
    HsioLevelsVshiftPos (TaskSet &set);
};
class HsioLevelsVshiftNeg : public HsioLevelsVshiftBase
{
    HsioBoardCalData::levelVshiftn m_adj;
public:
    HsioLevelsVshiftNeg (TaskSet &set);
};
class HsioLevelsVterm : public HsioLevelsOneDim
{
    HsioBoardCalData::levelVcTerm m_adj;
    virtual void setup(void);		//set HW and SW state for caldiag to follow
    virtual void Measure (double setting, tr_float_t *msmt, DlogIdCounter &idc);
public:
    HsioLevelsVterm (TaskSet &set);
    virtual ~HsioLevelsVterm (void);
};
class HsioLevelsVoda : public HsioLevelsOneDim
{
    HsioBoardCalData::levelVoda m_adj;
    EV_Pgid m_rxp, m_rxn;
    virtual void setup(void);		//set HW and SW state for caldiag to follow
    virtual void Measure (double setting, tr_float_t *msmt, DlogIdCounter &idc);
    virtual void remove(EV_Pgid pg);	// remove the ppmu force voltage setting
public:
    HsioLevelsVoda (TaskSet &set);
    virtual ~HsioLevelsVoda (void);
    static void Drive (EV_Pgid pg, tr_float_t v);
};
#endif // DCV_HSIO_LEVELS_HXX
