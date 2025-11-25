/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#ifndef RFNH_SYNTH_IO_H
#define RFNH_SYNTH_IO_H

#include <string>
#include "nh_io.h"
#include <UnisonDriverDiag.h>

/************************************************************
 * class SYN_IO
 *************************************************************/
class SYN_IO
{
private:
#define FPGA_CLK_WAIT 32768
#define SYSTEM_REFERENCE_FREQ 1073741824    
#define FPGA_RD_BIT 0x20
#define MAX_SYN_REGISTERS 0x20
#define MAX_SYN_UFM_SIZE 256    //Board info is in 1st 256 byte bank
  enum
    {
      CMD_WRITE       = 0x4,
      CMD_READ        = 0x5,
      CMD_WRITE_FINAL = 0x6,
      CMD_READ_FINAL  = 0x7,
      UPDATE_PIN_ON   = 0x30,
      UPDATE_PIN_OFF  = 0x20
    }DDS_CSR_VALUES;
public:
typedef enum 
  {
    REF_DDS, 
    SRC_DDS, 
    MSR_DDS, 
    DUT_REF_DDS
  }SYNTH_DDS;

typedef enum
  {
    SERIAL_CONFIG = 0x0,
    PD_HSTL_DDS   = 0x10,
    PD_FUND_DDS   = 0x13,
    FTW_LSB       = 0x1a6,
    FTW2          = 0x1a7,
    FTW3          = 0x1a8,
    FTW4          = 0x1a9,
    FTW5          = 0x1aa,
    FTW_MSB       = 0x1ab,
  }DDS_REGISTERS;

  static void Initialize(unsigned slot,bool pwrUp);
  static void SetDDSFreq(unsigned slot, SYNTH_DDS dds, double freq);
  static void EndOfTest(void);
  static unsigned GetAdc(unsigned slot, RFNHSynthAdcS sel, unsigned average=1);
  static void SetDutDsa(unsigned slot, unsigned value);
  static void DiagWrite(unsigned slot, unsigned reg, unsigned value);
  static unsigned DiagRead(unsigned slot, unsigned reg);
  static void EnableLog(bool);
  static void EnableDelay(bool);
  static void EnablePhaseNoiseWideOffset(unsigned brick, bool enable);
  static bool PhaseNoiseModeUpdateNeeded(unsigned brick){return phaseNoiseModeUpdated[brick];};
  static void PhaseNoiseModeUpdateComplete(unsigned brick){phaseNoiseModeUpdated[brick]=false;};

protected:
typedef enum
  {
    SYN_REV_RST          = 0x1,
    SYN_SW0              = 0x2,
    SYN_SW1              = 0x3,   //Src path select
    SYN_SW2              = 0x4,   //Msr path select
    SYN_ATTEN            = 0x5,   //DUT clk DSA
    SYN_AD8318_CSR       = 0x7,
    SYN_ADC_CFGA         = 0x9,
    SYN_ADC_DATA         = 0xA,

    REF_AD9912_csr       = 0x0C,
    REF_AD9912_dat       = 0X0D,

    SRC_AD9912_csr       = 0x0E,
    SRC_AD9912_dat       = 0X0F,

    MSR_AD9912_csr       = 0x10,
    MSR_AD9912_dat       = 0X11,

    DRC_AD9912_csr       = 0x12,
    DRC_AD9912_dat       = 0X13,

	SYN_UFM_SETUP        = 0X15,
	SYN_UFM_WDAT         = 0X16,
	SYN_UFM_RDAT         = 0X17,

    ADF4351_CSR          = 0x18,

    ADF4351_SRC_DATH     = 0x19,
    ADF4351_SRC_DATL     = 0x1a,

    ADF4351_MSR_DATH     = 0x1b,
    ADF4351_MSR_DATL     = 0x1c,

  }SYN_CPLD_REGISTER;

enum SRC_FILTER
  {
    FILT_THRU     = 0xAAAF, 
    FILT_LOW      = 0xAABA, 
    FILT_LOW_MID  = 0xAEFA, 
    FILT_MID_HI   = 0xAFEA, 
    FILT_HI       = 0xABAA
  };
enum SRC_PATH
  {
    PATH_THRU     = 0xF000,
    PATH_DOUBLE   = 0xA000
  };
enum MSR_PATH
  {
    MSR_PATH_THRU     = 0xF,
    MSR_PATH_DOUBLE   = 0xA
  };

  static void WriteSynthCpld(unsigned slot,  SYN_CPLD_REGISTER reg, unsigned Dout);
  static unsigned ReadSynthCpld(unsigned slot, SYN_CPLD_REGISTER reg,unsigned simData);
  static void WriteSYNDevice(unsigned slot, SYN_CPLD_REGISTER csrReg, 
			     unsigned csrData,unsigned csrLastByte,
			     SYN_CPLD_REGISTER dataReg, unsigned int data);
  static void WriteDDSRegister(unsigned slot,   SYNTH_DDS whichDDS, DDS_REGISTERS reg, unsigned short value);
  static void SetMsrPath(unsigned slot, MSR_PATH);

  static unsigned regCache[MAX_SYN_REGISTERS]; //Used for simulation

  static bool debugLog;
  static bool enableDelay;

  static bool phaseNoiseWideOffset[2];
  static bool phaseNoiseModeUpdated[2];

};
/*********************************************************
 * class SYN_FREQ
 *    controls ADF4351 for both SRC & MSR Frequencies
 *********************************************************/
class SYN_FREQ : public SYN_IO
{
public:

struct RFNH_LO_DATA
{
  double if_frequency;
  double offset;
  double lo_frequency;
  double level;
};
enum SYNTH_SEL
  {
    SRC    = 0x0,
    MSR    = 0x4,  
    //Don't change these values, they are used for shifting
    //CSR bits
  };
enum PLL_OUTPUT_POWER
  {
    M_4DBM = 0x0,
    M_1DBM = 0x1,
    P_2DBM = 0x2,
    P_5DBM = 0x3,
  };
enum CSR_BITS
  {
    ADF4351_MSR_BUSY  =0x8000,
    ADF4351_SRC_BUSY  = 0x4000,
    //Values shown below are for SRC device
    //They are shifted left 4 bits by the SYNTH_SEL value for
    //MSR device
    ADF4351_WE        = 0x8,  //WE bit for following 3 bits
    ADF4351_CE        = 0x4,  //Value to write to CE pin on device
    ADF4351_PDWN      = 0x2,  //Value to write to PDWN pin on device
    ADF4351_WRITE     = 0x1,  //request write of 32-bits
  };
  static void Initialize(unsigned slot, bool pwrUp);
  static NH_IO_STATUS SetSrcFrequencyDiag(unsigned slot, unsigned pwr, double freq, unsigned cp_curr = 7);
  static void SetSrcFrequency(unsigned slot, double freq, PLL_OUTPUT_POWER pwr,SRC_FILTER  filter, bool PDPolarity, unsigned cp_curr=7);
  static void SetSrcFrequency(unsigned slot, double freq, PLL_OUTPUT_POWER pwr, bool PDPolarity);
  static void SetSrcFrequency(unsigned slot, double freq, double level);
  static RFNH_LO_DATA  SetMsrFrequency(unsigned slot, double level, double freq);
  static void SetMsrFrequency(unsigned slot, double freq);
  static NH_IO_STATUS SetMsrFrequencyDiag(unsigned slot, unsigned pwr,double freq, unsigned cp_curr=7);
  static void SetMsrFrequency(unsigned slot, double freq, PLL_OUTPUT_POWER pwr, unsigned cp_curr=7);
  static void DisableOutput(unsigned slot);
  static void DisableLjcOutput(unsigned slot);
  static void EnableLjcOutput(unsigned slot);
  static void SetSrcFilterAndPath(unsigned slot, unsigned path);
private:
#define SYNTH_MIN_FREQ  2.2e9
#define SYNTH_MAX_FILTER_FREQ   3.0e9
#define SYNTH_MAX_CUTOFF_FREQ  (SYNTH_MIN_FREQ*2)

#define FREQ_MIN (SYNTH_MIN_FREQ/64)
#define FREQ_MAX (SYNTH_MIN_FREQ*4)

#define     SYNTH_SRC_Filter1       625.0e6
#define     SYNTH_SRC_Filter2       1000.0e6
#define     SYNTH_SRC_Filter3       1850.0e6
#define     SYNTH_SRC_Filter4       3000.0e6
  //  static void ProgramSynth(unsigned slot, SYNTH_SEL whichOne,
  static void ProgramADF4351( unsigned slot, SYNTH_SEL whichOne  ,
			      unsigned rf_divide_value , unsigned n_val, 
			      double pfd_freq, PLL_OUTPUT_POWER synth_pwr, 
			      unsigned cp_current, bool PDPolarity, bool Prescaler);
  static void WriteADF4351Register(unsigned slot, SYNTH_SEL pll,
				    unsigned int reg_val, bool firstReg, bool lastReg);
  static bool CalculateADF4351Parameters(unsigned slot, double freq, double& divider_ratio,
					 double& n_used, double& pfd_freq, bool& use_doubler);
  static void SetSrcFilterAndPath(unsigned slot,double freq);
  static double GetLOLevel(const double frequency);
};

#endif
