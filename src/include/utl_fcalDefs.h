#if !defined(UTL_FCALDEFS_H)
#define UTL_FCALDEFS_H

#include "Pgid.hxx"

enum Time_Cal_Type
{
    EVf_FocusCal,
    EVf_FocusCal_DCV,
    EVf_DiagCal,
    EVf_SysReset,
    EVf_FixtureCal
};


enum  Time_Cal_Method
{
   EVf_TCALP_TMUX,  // Use STD Cal method for all prior DS machines (Pre-TPTCAL)
   EVf_TP_TMCD,    //  Use Builtin-TCAL Measure relay path, formerly to TMUX, now to TMCD (in-head Tepee)
   EVf_TP_LBTP    //   Use External LoadBoard Tepee through functional DCL path to testhead
};


struct fcalLsInfo
{
      bool muxMode;
      bool diffMode;
      int loadMode;
};

typedef std::vector <std::vector <double> > FcalFixtureVector;
typedef std::vector <std::vector <fcalLsInfo> > FcalModeVector;
typedef std::vector <std::vector <bool> > FcalStatusVector;

struct CalOptInfo
{

//This structure is used to pass option selection from the
//test method to ev_StdandardTiming and ev_FocusTiming.
      Time_Cal_Type tctype;           //The type of timing calibration to run, i.e. Standard or Focused.
      EVO_Calibration *calobj_info;
      boolean ctmu_cal;
      boolean ctmu_vrf;
      boolean tmu_dp_cal;    // TMU Direct Path calibration
      boolean tmu_dp_vrf;
      boolean pin_ps_capture;
      boolean fail_ps_capture;
      boolean span_adjust;
      boolean lb_cal;
      boolean length_cal;
      boolean comp_align;
      boolean drive_align;
      boolean group_offsets;
      boolean savecal;
      boolean use_calfile;
      boolean rf_cal;  //VX4/VX5 only
      boolean ss_cal;  //VX5 only
      char cache_suffix[256];
      boolean flush_driver_cache;
      boolean flush_length_cache;
      //These are used in HF testers only
      boolean ignoreprior;
      boolean scgen_ps_capture;
      boolean sync_ps_capture;
      boolean ext_ps_capture;
      boolean rtd_vern_cal;
      boolean wfcapt_cal;
      boolean hsdc_cal;
      boolean hvdp_cal;
      boolean drive_ver;
      boolean quickcheque;
      char 	calTaskName[256];
      boolean ctmu_vrf_mux;
};

struct FCalOptInfo
{
//This structure is used to pass option selection from the
//test method to utl_FixtureCal and utl_FocusCal
      int thnum;
      EV_Pgid calPins;
      int calID;
      Time_Cal_Type tctype;           //The type of timing calibration to run, i.e. Standard or Focused.
      boolean lb_cal;
      boolean drive_align;
      boolean savecal;
      boolean use_calfile;
      std::string cache_suffix;
      boolean flush_driver_cache;
      boolean flush_length_cache;
      std::string dcvFcalName;
};

extern "C" int utl_FixtureCal(FCalOptInfo options,
                              FcalFixtureVector &fixtureLengths,
                              FcalStatusVector &fcalResults);

extern "C" int utl_FocusCal(FCalOptInfo options,
                            FcalFixtureVector &fixtureLengths,
                            FcalModeVector &modesInfo,
                            FcalStatusVector &fcalResults);

int32 ev_FocusTiming(FCalOptInfo options,
                     FcalFixtureVector &fixtureLengths,
                     FcalModeVector &modesInfo,
                     FcalStatusVector &fcalResults);


int32 ev_StandardTiming(int thnum,
                        evc_Pgid *inpins,
                        evc_Pgid *composite_pins,
                        boolean firstcal,
                        CalOptInfo options);

#endif
