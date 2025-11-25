#if !defined(TDR_FUNC_HXX)
#define TDR_FUNC_HXX

//#include <GPMath.hxx>
#include <FX1/timecal_Defs.hxx>
#include <etic/EVe_TimeSearch.hxx>
//#include <pwtLoadTiming.hxx>
#include <breakOnFail.hxx>
#include <breakInTest.hxx>

struct TM_Opt
{
      boolean haltOnTest;
      boolean runShmoo;
};

// Function definitions

void ReloadTDR_Timing(EV_Pgid Test_Pins, double T_IO, double T_25, double T_50, double T_75);

void setRTD(EV_Pgid inPins, int32 inVal);

void setRelays(int32 tChan, int32 setVal, boolean allPins = FALSE);

int32 CMR(double d_val);

void LoadTiming( EV_Pgid pin_group, int32 ts_num,
                 double dt1_in, int32 dt1_event,
                 double dt2_in, int32 dt2_event,
                 double dt3_in, int32 dt3_event,
                 double dt4_in, int32 dt4_event,
                 double ct1_in, int32 ct1_event,
                 double ct2_in, int32 ct2_event,
                 double ct3_in, int32 ct3_event,
                 double ct4_in, int32 ct4_event);

//void LoadPeriod(double perval, double peroff = 19.53125e-12, int32 ts_num = -1);
void LoadPeriod(double perval, double peroff = 5.0e-9, int32 ts_num = -1);

void LoadPat();

void StartPat();

void StopPat();

void SetMask(int32 maskpin, int maskval);

void RunShmooPlot
(int32 channel,
// reg_names search_mkr,
 int32 voltsteps,       //Default to 25
 tr_float_t voltstart,  //Default to -100mV
 tr_float_t voltstop,   //Default to +3.5V
 int32 timesteps,       //Default to 50
 tr_float_t timestart,  //Default to 120nS
 tr_float_t timestop,   //Default to 160nS
 int32 shmootype,       //Default to EVc_LBTP_TDR
 int32 voltsel,
 boolean plot_trans = FALSE,
 boolean plot_grid = FALSE,
 boolean dump_pf = FALSE);


void ProcessRepeatInfo(double *values, int32 num_vals,
                       double *min_srch, double *max_srch,
                       double *slope_val, double *stddev_val,
                       double *ave_val);

#endif
