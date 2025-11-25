
#ifndef _SYNTH_SIMPLE_H_
#define _SYNTH_SIMPLE_H_

#include "Unison.h"
//#include "peekPoke.h"
//#include "ppCmds.h"
#include "AWG.h"

#include "InterfaceSwitcher.h"



#define    SYNTH_DSA_REG        0x05
#define    SYNTH_DSA_DRC_WE     0x100
#define    SYNTH_DSA2_WE        0x200
#define    SYNTH_DSA3_WE        0x400

#define     SYNTH_AD8318_CSR        0x07


#define   REF_AD9912_csr       0x0C
#define   REF_AD9912_dat       0X0D

#define    SRC_AD9912_csr       0x0E
#define    SRC_AD9912_dat       0X0F

#define    MSR_AD9912_csr       0x10
#define   MSR_AD9912_dat      0X11

#define    DRC_AD9912_csr       0x12
#define    DRC_AD9912_dat       0X13

#define    SRC_MSR_ADF4351_csr  0x18

#define    SRC_ADF4351_dat1     0X19
#define    SRC_ADF4351_dat2     0X1A

#define    MSR_ADF4351_dat1     0X1B
#define    MSR_ADF4351_dat2     0X1C

#define    SRC_LNA_POWER_REG        0x08
#define    SRC_LNA_ENABLE             1
#define    SRC_LNA_DISABLE            0
#define    SRC_LNA1_PWR_WE            0x2
#define    SRC_LNA1_PWR_BIT           0x1
#define    SRC_LNA2_PWR_WE            0x80
#define    SRC_LNA2_PWR_BIT         0x40


#define    SYNTH_LNA_AMP_REG       0x02
#define    SYNTH_LNA_ENABLE         1
#define    SYNTH_LNA_DISABLE        0
#define    SYNTH_LNA1_PWR_WE        0x2
#define   SYNTH_LNA1_PWR_BIT         0x1
#define    SYNTH_LNA2_X2_PWR_WE      0x8
#define   SYNTH_LNA2_X2_PWR_BIT      0x4

#define    SYNTH_LNA3_PWR_WE        0x20
#define    SYNTH_LNA3_PWR_BIT       0x10
#define    SYNTH_LNA4_PWR_WE         0x80
#define   SYNTH_LNA4_PWR_BIT        0x40
#define   SYNTH_LNA5_X2_PWR_WE      0x200
#define   SYNTH_LNA5_X2_PWR_BIT    0x100
#define   SYNTH_LNA6_PWR_WE         0x800
#define    SYNTH_LNA6_PWR_BIT       0x400


#define    SYNTH_LNA8_PWR_WE      0x8000
#define    SYNTH_LNA8_PWR_BIT     0x4000


////////////////
#ifdef USING_CPIN
#define SYN_CLK_WAIT_VAL_ADDR 0xB00
#define SYN_DIN_ADDR 0xB04
#define SYN_DOUT_ADDR 0xB08

#else

#define SYN_CLK_WAIT_VAL_ADDR 0x90
#define SYN_DIN_MSB_ADDR 0x91
#define SYN_DIN_LSB_ADDR 0x92
#define SYN_DOUT_ADDR 0x93

#endif

#define SYSTEM_REFERENCE_FREQ 1073741824    //1000000000   //1073741824

#define SYNTH_MIN_FREQ  2.2e9
#define SYNTH_MAX_CUTOFF_FREQ  (SYNTH_MIN_FREQ*2)

#define FREQ_MIN (SYNTH_MIN_FREQ/64)
#define FREQ_MAX (SYNTH_MIN_FREQ*4)

#define DEFAULT_RF_FREQ 2.408GHz


#define TARGET_PFD 16.384MHz


#define     SYNTH_DRC_FREQ_MIN      1.0e6
#define     SYNTH_DRC_FREQ_MAX      200.0e6
#define     SYNTH_DRC_MAXOUT         15.0
#define     SYNTH_DRC_MINOUT        -17.5
#define     SYNTH_DRC_PWR_OFFSET    9.25    //15.625


#define     SYNTH_MIN_FREQ          2.2e9
#define     SYNTH_MAX_FILTER_FREQ   3.0e9
#define     SYNTH_MAX_CUTOFF_FREQ   (SYNTH_MIN_FREQ*2)

#define     SYNTH_FREQ_MIN          (SYNTH_MIN_FREQ/64)
#define     SYNTH_FREQ_MAX          (SYNTH_MIN_FREQ*4)

#define     SYNTH_SRC_Filter1       625.0e6
#define     SYNTH_SRC_Filter2       1000.0e6
#define     SYNTH_SRC_Filter3       1850.0e6
#define     SYNTH_SRC_Filter4       3000.0e6

#define     SYNTH_DSA_31p75_ATTEN   31.75
#define     SYNTH_DSA_31p75_BITS    7
#define     SYNTH_DSA_31p75_STEP    0.25


enum SynthDDS {REF_DDS, SRC_DDS, MSR_DDS, DRC_DDS};
enum SynthPLL {SRC_PLL, MSR_PLL};
enum SynthDSA {SYN_DRC_DSA, SYN_DSA2, SYN_DSA3};

enum SynthSrcFilter {FILT_THRU, FILT_LOW, FILT_LOW_MID, FILT_MID_HI, FILT_HI, AUTO_SEL};
enum SynthPath {PATH_THRU, PATH_DOUBLE};

//-4dBm   ,   -1dBm  ,    +2dBm ,   +5dBm
enum SynthPllPower {POW_LVL_0=0, POW_LVL_1, POW_LVL_2, POW_LVL_3};

//enum SynthInternalMux{DET_TEMP_SRC=0x0, DET_RF_VOUT_SRC, LCKDET_SOURCE, LCKDET_MEASURE, DET_TEMP_LJC, DET_RF_VOUT_LJC, MUX_GND, EXT_MUX};
enum SynthAdcMux    {DET_TEMP_SRC=0x0, DET_RF_VOUT_SRC, LCKDET_SOURCE, LCKDET_MEASURE, DET_TEMP_LJC, DET_RF_VOUT_LJC, MUX_GND, EXT_MUX, LNA1_MON, LNA2_MON, LNA3_MON, LNA4_MON, LNA5_MON, LNA6_MON, LNA8_MON, MUX_GND2, P5V_MSB_MON, P3V3_PLL_MON, P2V8_PLL_MON, P8V_MSB_MON, MUX_GND3, MUX_GND4, VTUNE_1074, MUX_GND5 };
enum SynthPowerSensor {SENSOR_SRC, SENSOR_DRC};

class NhSynth  //: public NhAwg
{
public:
    NhSynth();
    ~NhSynth();
 
    void Initialize();
    void ProgramSystemRef();
    void ProgramSrc( FloatS freq, SynthPllPower power_val , SynthSrcFilter filter ,  bool enable = true);
    void ProgramMsr( FloatS freq, SynthPllPower power_val);
    void ResetCPLD();
    void ProgramLogSensor ( bool enable , unsigned sen_num);

    double ReadTemperature();
    double ReadAdcVoltage(SynthAdcMux muxconnection, unsigned averages);
    void ProgramDrc         ( FloatS freq, FloatS power_lvl  , bool drc_enable = true );
    void ProgramDrcRaw( FloatS freq, double dsaAttenValue);
    void ProgramDrcCalibrated(FloatS freq, FloatS powerLevel, FloatS offsetCalfactor, FloatS gainCalfactor);
    unsigned long  ReadSynth(unsigned addr);
    void WriteSynth(unsigned addr, unsigned data);
private:
    void ProgramDDSByte(SynthDDS dds, unsigned reg, unsigned reg_val);
    void ProgramSynthReg(SynthPLL pll, unsigned reg, unsigned long reg_val);
    void ProgramDsaSynth    ( SynthDSA dsa_number , FloatS atten_val );
    void SetDDSFreq(SynthDDS dds, double freq);
    void ProgramSynth( SynthPLL pll  , unsigned rf_divide_value , unsigned n_val,double pdf_freq,  SynthPllPower synth_pwr, unsigned cp_current, bool enabled);

};
extern NhSynth NHSYNTH;


#endif
