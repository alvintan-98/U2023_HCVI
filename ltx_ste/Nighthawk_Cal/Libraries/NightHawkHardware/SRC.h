
#ifndef _SRC_SIMPLE_H_
#define _SRC_SIMPLE_H_

#include "Unison.h"
//#include "peekPoke.h"
//#include "ppCmds.h"
#include "AWG.h"
#include "InterfaceSwitcher.h"

#ifdef USING_CPIN
#define SRC_CLK_WAIT_VAL_ADDR 0x900
#define SRC_DIN_ADDR 0x904
#define SRC_DOUT_ADDR 0x908

#else

#define SRC_CLK_WAIT_VAL_ADDR 0x70
#define SRC_DIN_MSB_ADDR 0x71
#define SRC_DIN_LSB_ADDR 0x72
#define SRC_DOUT_ADDR 0x73

#endif


//-- NIGHTHAWK Source Register Map

#define    SRC_SYNTH_PATH_REG       0x10
#define    SRC_SYNTH_LOW_FREQ       1
#define    SRC_SYNTH_CW_WE          0x080
#define    SRC_SYNTH_IQ_WE          0x080
#define    SRC_SYNTH_CW_BIT         0x040
#define    SRC_SYNTH_IQ_BIT         0x10

#define   SRC_BB_REG_FNL            0x11
#define    SRC_BB_I_FLTR_WE_FNL     0x2
#define    SRC_BB_I_FLTR_BIT_FNL    0x1
#define    SRC_BB_FLTR_50           1
#define    SRC_BB_FLTR_NONE         0
#define    SRC_BB_Q_FLTR_WE_FNL     0x200
#define    SRC_BB_Q_FLTR_BIT_FNL    0x100

#define     SRC_LNA_PATH_REG          0x12
#define     SRC_LNA_PATH_REG_FNL      0x12
#define     SRC_LNA_BYPASS            1
#define     SRC_LNA_ON              0
#define     SRC_LNA_ISOLATION       2
#define     SRC_PA_ON              3
#define     SRC_LNA1_WE            0xFFFF8000
#define     SRC_LNA1_WE_FNL        0xA
#define     SRC_LNA1_BIT1          0x1000
#define     SRC_LNA1_BIT2          0x2000
#define     SRC_LNA1_BIT1_FNL       0x1
#define     SRC_LNA1_BIT2_FNL       0x4
#define     SRC_LNA2_WE            0x800
#define     SRC_LNA2_WE_FNL       0xAA0
#define     SRC_LNA2_BIT1          0x100
#define     SRC_LNA2_BIT2          0x200
#define     SRC_LNA2_BIT1_FNL       0x10
#define     SRC_LNA2_BIT2_FNL      0x40
#define     SRC_LNA2_BIT3_FNL       0x100
#define     SRC_LNA2_BIT4_FNL      0x400
#define     SRC_PA_VMODE_WE_FNL     0x2000
#define     SRC_PA_VMODE_BIT_FNL    0x1000
#define     SRC_PA_VMODE_HIGH_GAIN   0
#define     SRC_PA_VMODE_LOW_GAIN    1

#define     SRC_ENABLE_REG          0x10            //
#define     SRC_LNA1_PWR_WE_FNL     0x200
#define     SRC_LNA1_PWR_BIT_FNL   0x100
#define     SRC_LNA2_PWR_WE_FNL    0x80
#define     SRC_LNA2_PWR_BIT_FNL    0x40
#define     SRC_PA2_PWR_WE_FNL     0x20
#define     SRC_PA2_PWR_BIT_FNL    0x10
#define     SRC_IQ_PWR_WE_FNL       0x800
#define     SRC_IQ_PWR_BIT_FNL      0x400
#define     SRC_LGDET_PWR_WE_FNL   0x8
#define     SRC_LGDET_PWR_BIT_FNL   0x4

#define     SRC_LNA_POWER_REG       0x08
#define     SRC_LNA_ENABLE          1
#define    SRC_LNA_DISABLE       0
#define     SRC_LNA1_PWR_WE        0x2
#define     SRC_LNA1_PWR_BIT        0x1
#define     SRC_LNA2_PWR_WE         0x80
#define     SRC_LNA2_PWR_BIT        0x40

#define     DSA_31p75_ATTEN         31.75dB
#define     DSA_31p75_BITS         7
#define     DSA_31p75_STEP          0.25dB

#define     SRC_DSA_REG           0x05
#define     SRC_DSA_CW_WE         0x100
#define     SRC_DSA_IQ_WE          0x400
#define     SRC_DSA_DSA2_WE        0x200

#define     SRC_DSA_REG_DATA_FNL   0x05  //
#define     SRC_DSA_REG_FNL         0x06            //
#define     SRC_DSA_IQ_WE_FNL       0x1
#define     SRC_DSA_DSA2_WE_FNL     0x2

#define     SRC_DSA_CW              0
#define     SRC_DSA_IQ             1
#define     SRC_DSA_2              2

#define     SRC_DSA_IQ_FNL         0
#define     SRC_DSA_2_FNL          1




#ifdef USING_OLD_SRC_MODULE
enum SrcPathStage1 {SRC_P1_AMP=0xA, SRC_P1_THRU=0xF, SRC_P1_ISOLATION=0xE};
enum SrcPathStage2 {SRC_P2_AMP_LF=0xAA0, SRC_P2_AMP_HF=0xFF0, SRC_P2_THRU=0xFA0, SRC_P2_ISOLATION=0xEA0};
#else
enum SrcPathStage1 {SRC_P1_AMP=0xB, SRC_P1_THRU=0xE, SRC_P1_ISOLATION=0xA};
enum SrcPathStage2 {SRC_P2_AMP_LF=0xEA0, SRC_P2_AMP_HF=0xBA0, SRC_P2_THRU=0xBF0, SRC_P2_ISOLATION=0xAA0};
#endif



// PA2_HIGH=High Gain, PA2_LOW= Low Gain
enum SrcPathPa2Mode {SRC_PA2_HIGH=0x2000, SRC_PA2_LOW=0x3000};
enum SrcDSA {SRC_DSA1=1, SRC_DSA2};
enum SrcMux {IQ_LOG_DET=0x0, P8V_LNA1_MONITOR, P8V_LNA2_MONITOR, LOG_DET_TEMP, IQ_CM_MONITOR, P3P3V, P5V_IQ_DIVIDE2, P5V_PA2_MONITOR};

enum SrcFilterPath{SRC_FILT_ISOLATE=0xA8A8, SRC_FILT_6GHZ=0xB8B8, SRC_FILT_400MHZ=0xA8EC, SRC_FILT_900MHZ=0xECEC, SRC_FILT_2P5GHZ=0xFCAC, SRC_FILT_105MHZ=0xB8AC};


class NhSrc  //: public NhAwg
{
public:
    NhSrc();
    ~NhSrc();


    void Initialize();

    void PathSelect ( SrcPathStage1 path1 , SrcPathStage2 path2, SrcPathPa2Mode pamode);
    void FilterSelect(SrcFilterPath filt);
    
    
    void EnableControl(bool iq_mod, bool lna1, bool lna2, bool pa2, bool log_detector);
    void SetDSA(SrcDSA which_dsa, double db_atten);
    void SetBBFilter(bool enable);

    double ReadAdcVoltage(SrcMux muxconnection, unsigned averages);
    double ReadTemperature();


    // void ResetCPLD();
    unsigned long ReadSrc(unsigned addr );
    void WriteSrc(unsigned addr, unsigned data);



};
extern NhSrc NHSRC;


#endif
