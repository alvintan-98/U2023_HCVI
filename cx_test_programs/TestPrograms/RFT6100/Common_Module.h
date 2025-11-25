

//////////////////////////////////////////////////////////////////////////////////////////-
//                                  Flow control                                         //
//////////////////////////////////////////////////////////////////////////////////////////-

static BOOL setup;                 // true to setup AP states
static BOOL fast_bin_temp;         // stores value of Fast_bin during setup
static BOOL first_run;
static BOOL load_awg;
static BOOL loop_run;


#define MAX_POUT_TARGETS  4
#define NOM_AWG_GAIN  2.054
#define MSM_GAIN  1ma/236ua

#define     MAX_TESTS  500
#define     MAX_RUNS  100

extern float rated_pout_vcntrl[5][MAX_POUT_TARGETS];  // actual control voltages for the rate pout searches

    
extern int device_number,test_index;
extern float vctrl_current[1];  // need this to measure the bias current error of vctrl voltage
extern float vctrl_rin;
extern float timer;
extern float run_time,my_timer;
extern float qcw_store[4096], icw_store[4096], qcdma_store[4096], icdma_store[4096];
extern float wcdma_pout_targets[MAX_POUT_TARGETS],wcdma_vctrl[MAX_POUT_TARGETS];
extern float pcsa_pout_targets[MAX_POUT_TARGETS],pcsa_vctrl_hi[MAX_POUT_TARGETS],pcsa_vctrl_lo[MAX_POUT_TARGETS];
extern float pcsb_pout_targets[MAX_POUT_TARGETS],pcsb_vctrl_hi[MAX_POUT_TARGETS],pcsb_vctrl_lo[MAX_POUT_TARGETS]; 
extern float pcs_pout_targets[MAX_POUT_TARGETS],pcs_vctrl[MAX_POUT_TARGETS][2]; // remember control voltages for each target PCSA and PCSB
extern float cell_pout_targets[MAX_POUT_TARGETS],cell_vctrl_hi[MAX_POUT_TARGETS],cell_vctrl_lo[MAX_POUT_TARGETS]; 
extern float fm_pout_targets[MAX_POUT_TARGETS],fm_vctrl_hi[MAX_POUT_TARGETS],fm_vctrl_lo[MAX_POUT_TARGETS]; 
extern BOOL  log_amp_cal_flag_cell[MAX_POUT_TARGETS],log_amp_cal_flag_pcs_a[MAX_POUT_TARGETS],log_amp_cal_flag_pcs_b[MAX_POUT_TARGETS],log_amp_cal_flag_wcdma[MAX_POUT_TARGETS];
extern float cell_pout[21];
extern float pcsa_pout[21];
extern float pcsb_pout[21];
extern float fm_pout_target_tolerance [MAX_POUT_TARGETS];
extern float cell_pout_target_tolerance [MAX_POUT_TARGETS];
extern float pcs_pout_target_tolerance  [MAX_POUT_TARGETS];
extern float imt_pout_target_tolerance  [MAX_POUT_TARGETS];
extern float total_time;  


void Set_registers(char * pattern_start_label);
void Write_register(short reg, short data);
double Measure_Leakage_Current(float vdd, char * pin_under_test);
double Measure_RF_Freq(double freq_to_meas, char *digitizer_chan, QBOX_PORT rf_port);
void Read_register_2(short reg , float * acout,float * ctout);
void Setup_DUT_Digital(double vdd); 
void Calculate_Logamp_Transfer_Function(QBOX_PORT dutSitePort,int target_index);
