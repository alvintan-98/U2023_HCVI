//--------------------------------------------------------------------------------------------------------------------
//	FXTmuRegisters.h
//	Copyright 2006, LTX Corporation, Westwood, MA
//  All Rights Reserved
//
//  Revision history:
//  2006-07-17       cheil      Created.
//--------------------------------------------------------------------------------------------------------------------


#if !defined FX_TMU_REGISTERS_H
#define FX_TMU_REGISTERS_H

union reg_tmu_tubdid
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int PART_NUM : 14;
    unsigned int LTX      : 1;
    unsigned int unused   : 17;
#endif
  } field;
  reg_tmu_tubdid() { contents = 0; } // constructor
};

union reg_tmu_turev
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int WW_Revision : 8;
    unsigned int SJ_Revision : 8;
    unsigned int unused      : 16;
#endif
  } field;
  reg_tmu_turev() { contents = 0; } // constructor
};

union reg_tmu_tutest
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int SUM      : 32;
#endif
  } field;
  reg_tmu_tutest() { contents = 0; } // constructor
};

union reg_tmu_tureset
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int R1      : 1;
    unsigned int SC      : 1;
    unsigned int PU      : 1;
    unsigned int unused  : 22;
    unsigned int R40     : 1;
    unsigned int RSVD    : 6;
#endif
  } field;
  reg_tmu_tureset() { contents = 0; } // constructor
};

union reg_tmu_tubdctl  
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int s40        : 1;
    unsigned int WP10       : 1;
    unsigned int MI         : 1;
    unsigned int WP9        : 1;
    unsigned int TDC        : 1;
    unsigned int WP8        : 1;
    unsigned int TI         : 1;
    unsigned int WP7        : 1;
    unsigned int PR         : 1;
    unsigned int WP6        : 1;
    unsigned int DT0        : 1;
    unsigned int WP5        : 1;
    unsigned int DT1        : 1;
    unsigned int WP4        : 1;
    unsigned int unused1    : 4;
    unsigned int MI0        : 1;
    unsigned int WP2        : 1;
    unsigned int MI1        : 1;
    unsigned int WP1        : 1;
    unsigned int unused     : 10;
#endif
  } field;
  reg_tmu_tubdctl() { contents = 0; } // constructor
};

union reg_tmu_tuchmeas 
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int type       : 4;
    unsigned int WP9        : 1;
    unsigned int auto_      : 1;
    unsigned int WP8        : 1;
    unsigned int win        : 1;
    unsigned int WP7        : 1;
    unsigned int evt        : 1;
    unsigned int WP6        : 1;
    unsigned int tim        : 1;
    unsigned int WP5        : 1;
    unsigned int f0d        : 1;
    unsigned int WP4        : 1;
    unsigned int f1d        : 1;
    unsigned int WP3        : 1;
    unsigned int CT         : 1;
    unsigned int WP2        : 1;
    unsigned int FM         : 1;
    unsigned int WP1        : 1;
    unsigned int unused     : 11;
#endif
  } field;
  reg_tmu_tuchmeas() { contents = 0; } // constructor
};

// Definitions for type field
#define TMU_MEAS_type_Pulse_width    0x0
#define TMU_MEAS_type_Rise           0x1
#define TMU_MEAS_type_Fall           0x2
#define TMU_MEAS_type_Delay          0x3
#define TMU_MEAS_type_Period         0x4
#define TMU_MEAS_type_Duty_Cycle     0x5
#define TMU_MEAS_type_Frequency      0x6
#define TMU_MEAS_type_SSSD           0x7
#define TMU_MEAS_type_MSSD           0x8
#define TMU_MEAS_type_Idle           0xF
 
union reg_tmu_tuchtiskp {
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Time_to_skip  : 28;
    unsigned int WP1           : 1;
    unsigned int unused        : 3;
#endif
  } field;
  reg_tmu_tuchtiskp() { contents = 0; } // constructor
};

union reg_tmu_tuchevskp {
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Evnts_to_skip : 16;
    unsigned int WP1           : 1;
    unsigned int unused        : 15;
#endif
  } field;
  reg_tmu_tuchevskp() { contents = 0; } // constructor
};

union reg_tmu_tuchstdly
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int ch_start_dly : 10;
    unsigned int WP1          : 1;
    unsigned int unused       : 21;
#endif
  } field;
  reg_tmu_tuchstdly() { contents = 0; } // constructor
};

union reg_tmu_tuchspdly
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int ch_stop_dly  : 10;
    unsigned int WP1          : 1;
    unsigned int unused       : 21;
#endif
  } field;
  reg_tmu_tuchspdly() { contents = 0; } // constructor
};

union reg_tmu_tuchtrdly
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int ch_trig_dly : 10;
    unsigned int WP1         : 1;
    unsigned int unused      : 21;
#endif
  } field;
  reg_tmu_tuchtrdly() { contents = 0; } // constructor
};

union reg_tmu_tuchstat
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Tr            : 1;
    unsigned int St            : 1;
    unsigned int Sp            : 1;
    unsigned int Er            : 1;
    unsigned int CmpState      : 3;           
    unsigned int unused1       : 9;
    unsigned int SP0V          : 1;
    unsigned int ST0V          : 1;
    unsigned int SP1V          : 1;
    unsigned int ST1V          : 1;
    unsigned int unused2       : 11;
    unsigned int BSY           : 1;
#endif
  } field;
  reg_tmu_tuchstat() { contents = 0; } // constructor
};

union reg_tmu_tuchssavg
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
    unsigned int Num_measmnts : 32;
  } field;
  reg_tmu_tuchssavg() { contents = 0; } // constructor
};

union reg_tmu_tuchtdevt
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Num_evnts : 23;
    unsigned int WP1       : 1;
    unsigned int unused    : 8;
#endif
  } field;
  reg_tmu_tuchtdevt() { contents = 0; } // constructor
};

union reg_tmu_tuchctrl
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int SS01       : 1;
    unsigned int WP10       : 1;
    unsigned int STS        : 2;
    unsigned int WP9        : 1;
    unsigned int SPS        : 2;
    unsigned int WP8        : 1;
    unsigned int TGS        : 3;
    unsigned int WP7        : 1;
    unsigned int STSL       : 1;
    unsigned int WP6        : 1;
    unsigned int SPSL       : 1;
    unsigned int WP5        : 1;
    unsigned int TRSL       : 1;
    unsigned int WP4        : 1;
    unsigned int SSOS       : 1;
    unsigned int WP3        : 1;
    unsigned int TROS       : 1;
    unsigned int WP2        : 1;
    unsigned int DSL        : 1;
    unsigned int WP1        : 1;
    unsigned int unused1    : 8;
#endif
  } field;
  reg_tmu_tuchctrl() { contents = 0; } // constructor
};

typedef reg_tmu_tuchctrl reg_tmu_tuch0ctrl;
typedef reg_tmu_tuchctrl reg_tmu_tuch1ctrl;

// Definitions for the STS field
#define TMU_CHCTRL_STS_TMU       0x0
#define TMU_CHCTRL_STS_DUT_A     0x1
#define TMU_CHCTRL_STS_DUT_B     0x2

// Definitions for the SPS field
#define TMU_CHCTRL_SPS_TMU       0x0
#define TMU_CHCTRL_SPS_DUT_A     0x1
#define TMU_CHCTRL_SPS_DUT_B     0x2

// Definitions for the TGS field
#define TMU_CHCTRL_TGS_TMU       0x0
#define TMU_CHCTRL_TGS_DUT       0x1
#define TMU_CHCTRL_TGS_CPU       0x2
#define TMU_CHCTRL_TGS_START     0x3
#define TMU_CHCTRL_TGS_STOP      0x4

union reg_tmu_tuchevcnt
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
    unsigned int Cnt_evnts  : 32;
  } field;
  reg_tmu_tuchevcnt() { contents = 0; } // constructor
};


union reg_tmu_tuchstthd
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int ST_THD     : 12; 
    unsigned int WP1        : 1;
    unsigned int unused     : 19;
#endif
  } field;
  reg_tmu_tuchstthd() { contents = 0; } // constructor
};

union reg_tmu_tuchsthya
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int ST_HYS     : 12;
    unsigned int WP1        : 1;
    unsigned int unused     : 19;
#endif
  } field;
  reg_tmu_tuchsthya() { contents = 0; } // constructor
};

union reg_tmu_tuchspthd
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int SP_THD     : 12;
    unsigned int WP1        : 1;
    unsigned int unused     : 19;
#endif
  } field;
  reg_tmu_tuchspthd() { contents = 0; } // constructor
};
union reg_tmu_tuchsphya
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int SP_HYS     : 12;
    unsigned int WP1        : 1;
    unsigned int unused     : 19;
#endif
  } field;
  reg_tmu_tuchsphya() { contents = 0; } // constructor
};

union reg_tmu_tuchtrthd
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int TR_THD     : 12;
    unsigned int WP1        : 1;
    unsigned int unused     : 19;
#endif
  } field;
  reg_tmu_tuchtrthd() { contents = 0; } // constructor
};

union reg_tmu_tuchtrhys
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int TR_HYS     : 12;
    unsigned int WP1        : 1;
    unsigned int unused     : 19;
#endif
  } field;
  reg_tmu_tuchtrhys() { contents = 0; } // constructor
};

union reg_tmu_tumemaddr
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int unused1     : 2;
    unsigned int addr        : 22;
    unsigned int WP3         : 1;
    unsigned int unused2     : 3;
    unsigned int cmd         : 1;
    unsigned int WP1         : 1;
    unsigned int unused3     : 2;
#endif
  } field;
  reg_tmu_tumemaddr() { contents = 0; } // constructor
};

// Definitions for the cmd field
#define TMU_MEMADDR_WRITE        0x0
#define TMU_MEMADDR_READ         0x1

union reg_tmu_tumemdat
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
    unsigned int dat      : 32;
  } field;
  reg_tmu_tumemdat() { contents = 0; } // constructor
};


union reg_tmu_tutdcst 
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int TDC_ST  : 28;
    unsigned int unused  : 3;
    unsigned int VLD     : 1;
#endif
  } field;
  reg_tmu_tutdcst() { contents = 0; } // constructor
};

union reg_tmu_tutdcsp 
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int TDC_SP  : 28;
    unsigned int unused  : 3;
    unsigned int VLD     : 1;
#endif
  } field;
  reg_tmu_tutdcsp() { contents = 0; } // constructor
};

union reg_tmu_tutdcst0 
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int RC      : 23;
    unsigned int unused  : 9;
#endif
  } field;
  reg_tmu_tutdcst0() { contents = 0; } // constructor
};
typedef reg_tmu_tutdcst0 reg_tmu_tutdcst1;

union reg_tmu_tutdctd0 
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int TID     : 17;
    unsigned int unused  : 15;
#endif
  } field;
  reg_tmu_tutdctd0() { contents = 0; } // constructor
};
typedef reg_tmu_tutdctd0 reg_tmu_tutdctd1;

union reg_tmu_tutdctd
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int TDC_TD  : 17;
    unsigned int unused  : 15;
#endif
  } field;
  reg_tmu_tutdctd() { contents = 0; } // constructor
};

union reg_tmu_tutdccnt
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int TDC_CNT : 25;
    unsigned int NEG     : 1;
    unsigned int unused  : 5;
    unsigned int VLD     : 1;
#endif
  } field;
  reg_tmu_tutdccnt() { contents = 0; } // constructor
};


union reg_tmu_tutdcad0
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int R0         : 1;
    unsigned int RE0        : 1;
    unsigned int FE0        : 1;
    unsigned int RE1        : 1;
    unsigned int FE1        : 1;
    unsigned int RE2        : 1;
    unsigned int FE2        : 1;
    unsigned int HQS        : 3;
    unsigned int TRE        : 9;
    unsigned int TFE        : 9;
    unsigned int unsused    : 4;
#endif
  } field;
  reg_tmu_tutdcad0() { contents = 0; } // constructor
};

union reg_tmu_tutdcad1
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Adj0       : 4;
    unsigned int Adj1       : 4;
    unsigned int Adj2       : 4;
    unsigned int Adj3       : 4;
    unsigned int Adj4       : 4;
    unsigned int Adj5       : 4;
    unsigned int Adj6       : 4;
    unsigned int unsused    : 4;
#endif
  } field;
  reg_tmu_tutdcad1() { contents = 0; } // constructor
};

union reg_tmu_tutdcad2
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int unused1    : 1;
    unsigned int IM_        : 1;
    unsigned int RM         : 1;
    unsigned int Dis        : 9;
    unsigned int Adj7       : 4;
    unsigned int Adj8       : 4;
    unsigned int DR1        : 2;
    unsigned int DF1        : 2;
    unsigned int DR2        : 2;
    unsigned int DF2        : 2;
    unsigned int unused2    : 4;
#endif
  } field;
  reg_tmu_tutdcad2() { contents = 0; } // constructor
};

union reg_tmu_tutdcad3
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int unused1    : 5;
    unsigned int DL1        : 2;
    unsigned int DL2        : 2;
    unsigned int DL3        : 2;
    unsigned int DL4        : 2;
    unsigned int DL5        : 2;
    unsigned int DL6        : 2;
    unsigned int DL7        : 2;
    unsigned int DL8        : 2;
    unsigned int RS0        : 2;
    unsigned int RS1        : 2;
    unsigned int RS2        : 2;
    unsigned int GT         : 1;
    unsigned int unused2    : 4;
#endif
  } field;
  reg_tmu_tutdcad3() { contents = 0; } // constructor
};
union reg_tmu_tutdcad4
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int STT        : 8;
    unsigned int QUI        : 1;
    unsigned int unsused1   : 1;
    unsigned int RS3        : 2;
    unsigned int RS4        : 2;
    unsigned int RS5        : 2;
    unsigned int RS6        : 2;
    unsigned int RS7        : 2;
    unsigned int RS8        : 2;
    unsigned int MR         : 1;
    unsigned int PR         : 1;
    unsigned int ATS        : 1;
    unsigned int EF         : 1;
    unsigned int MST        : 1;
    unsigned int MSP        : 1;
    unsigned int unused2    : 4;
#endif
  } field;
  reg_tmu_tutdcad4() { contents = 0; } // constructor
};

union reg_tmu_tutdcad5
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int StartOff_1 : 18;
    unsigned int unused1    : 3;
    unsigned int SPD        : 1;
    unsigned int SDS        : 1;
    unsigned int MAT        : 1;
    unsigned int PAT        : 1;
    unsigned int MOT        : 1;
    unsigned int POT        : 1;
    unsigned int SRT        : 1;
    unsigned int unused2    : 4;
#endif
  } field;
  reg_tmu_tutdcad5() { contents = 0; } // constructor
};

union reg_tmu_tutdcad6
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int FIL        : 8;
    unsigned int unused1    : 18;
    unsigned int ISE        : 1;
    unsigned int POE        : 1;
    unsigned int unused2    : 4;
#endif
  } field;
  reg_tmu_tutdcad6() { contents = 0; } // constructor
};

union reg_tmu_tutdcad7
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int HSD        : 8;
    unsigned int RCD        : 3;
    unsigned int RA         : 1;
    unsigned int NP_        : 1;
    unsigned int TK         : 1;
    unsigned int SV         : 1;
    unsigned int MT         : 13;
    unsigned int unused2    : 4;
#endif
  } field;
  reg_tmu_tutdcad7() { contents = 0; } // constructor
};

union reg_tmu_tutdcad8r
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined  Linux  | defined WIN32
    unsigned int IFIFO_1    : 23;
    unsigned int unused     : 9;
#endif
  } field;
  reg_tmu_tutdcad8r() { contents = 0; } // constructor
};

union reg_tmu_tutdcad8i
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int IF0        : 17;
    unsigned int SL1        : 1;
    unsigned int ST1        : 8;
    unsigned int CC1        : 2;
    unsigned int unused     : 4;
#endif
  } field;
  reg_tmu_tutdcad8i() { contents = 0; } // constructor
};

union reg_tmu_tutdcad9r
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int IFIFO_2    : 23;
    unsigned int unused     : 9;
#endif
  } field;
  reg_tmu_tutdcad9r() { contents = 0; } // constructor
};

union reg_tmu_tutdcad9i
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int IF2        : 17;
    unsigned int SL2        : 1;
    unsigned int ST2        : 8;
    unsigned int CC2        : 2;
    unsigned int unused     : 4;
#endif
  } field;
  reg_tmu_tutdcad9i() { contents = 0; } // constructor
};

union reg_tmu_tutdcad10
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Start_01   : 17;
    unsigned int unused     : 15;
#endif
  } field;
  reg_tmu_tutdcad10() { contents = 0; } // constructor
};

union reg_tmu_tutdcad11
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int SC2        : 8;
    unsigned int SC1        : 8;
    unsigned int HFE        : 8;
    unsigned int IEU        : 2;
    unsigned int NLE        : 1;
    unsigned int unused     : 5;
#endif
  } field;
  reg_tmu_tutdcad11() { contents = 0; } // constructor
};

union reg_tmu_tutdcad12
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int HFF        : 8;
    unsigned int IFF        : 2;
    unsigned int _NL        : 1;
    unsigned int HF         : 1;
    unsigned int TF         : 1;
    unsigned int HFL        : 8;
    unsigned int IFL        : 2;
    unsigned int NLL        : 1;
    unsigned int HFE        : 1;
    unsigned int TFU        : 1;
    unsigned int SU         : 1;
    unsigned int S          : 1;
    unsigned int unused     : 4;
#endif
  } field;
  reg_tmu_tutdcad12() { contents = 0; } // constructor
};

union reg_tmu_tutdcad14
{
  unsigned int contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned short lsw;
    unsigned short msw;
#endif
  } words;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Ser        : 4;
    unsigned int BM         : 1;
    unsigned int Service    : 23;
    unsigned int unused     : 4;
#endif
  } field;
  reg_tmu_tutdcad14() { contents = 0; } // constructor
};

// TMU-FX Rider Card register offset

#define TMU_TUBDID                 0x0000
#define TMU_TUBDEEPRM              0x0001
#define TMU_TUTEST                 0x0002
#define TMU_TUTSTBRST              0x0003
#define TMU_TUTSTCNT               0x0004
#define TMU_TUIRQENB               0x0005
#define TMU_TUIRQ                  0x0006
#define TMU_TUREV                  0x0007
#define TMU_TUJTAG                 0x0008
#define TMU_TULED                  0x0009
#define TMU_TUVADDR                0x000A
#define TMU_RESET                  0x000B
#define TMU__TURESET               0x000C
#define TMU_TUBDCTL                0x000D
#define TMU_TUCH0MEAS              0x000E
#define TMU_TUCH0TISKP             0x000F
#define TMU_TUCH0EVSKP             0x0010
#define TMU_TUCH0STDLY             0x0011
#define TMU_TUCH0SPDLY             0x0012
#define TMU_TUCH0TRDLY             0x0013
#define TMU_TUCH0STAT              0x0014
#define TMU_TUCH0TDEVT             0x0015
#define TMU_TUCH0EVCNT             0x0016
#define TMU_TUCH0CTRL              0x0017
#define TMU_TUCH0STTHD             0x0018
#define TMU_TUCH0STHYA             0x0019
#define TMU_TUCH0STHYB             0x001A
#define TMU_TUCH0SPTHD             0x001B
#define TMU_TUCH0SPHYA             0x001C
#define TMU_TUCH0SPHYB             0x001D
#define TMU_TUCH0TRTHD             0x001E
#define TMU_TUCH0TRHYS             0x001F
#define TMU_TUCH0TDCTL             0x0020
#define TMU_TUCH1MEAS              0x0021
#define TMU_TUCH1TISKP             0x0022
#define TMU_TUCH1EVSKP             0x0023
#define TMU_TUCH1STDLY             0x0024
#define TMU_TUCH1SPDLY             0x0025
#define TMU_TUCH1TRDLY             0x0026
#define TMU_TUCH1STAT              0x0027
#define TMU_TUCH1TDEVT             0x0028
#define TMU_TUCH1EVCNT             0x0029
#define TMU_TUCH1CTRL              0x002A
#define TMU_TUCH1STTHD             0x002B
#define TMU_TUCH1STHYA             0x002C
#define TMU_TUCH1STHYB             0x002D
#define TMU_TUCH1SPTHD             0x002E
#define TMU_TUCH1SPHYA             0x002F
#define TMU_TUCH1SPHYB             0x0030
#define TMU_TUCH1TRTHD             0x0031
#define TMU_TUCH1TRHYS             0x0032
#define TMU_TUTDC0ST               0x0033
#define TMU_TUTDC0SP               0x0034
#define TMU_TUTDC1ST               0x0035
#define TMU_TUTDC1SP               0x0036
#define TMU_TUTDC01CNT             0x0037
#define TMU_TUTDC2ST               0x0038
#define TMU_TUTDC2SP               0x0039
#define TMU_TUTDC3ST               0x003A
#define TMU_TUTDC3SP               0x003B
#define TMU_TUTDC23CNT             0x003C
#define TMU_TUTDC1TD0              0x003D
#define TMU_TUTDC1ST0              0x003E
#define TMU_TUTDC1TD1              0x003F
#define TMU_TUTDC1ST1              0x0040
#define TMU_TUTDC3TD0              0x0041
#define TMU_TUTDC3ST0              0x0042
#define TMU_TUTDC3TD1              0x0043
#define TMU_TUTDC3ST1              0x0044
#define TMU_TUTDC0AD0              0x0045
#define TMU_TUTDC0AD1              0x0046
#define TMU_TUTDC0AD2              0x0047
#define TMU_TUTDC0AD3              0x0048
#define TMU_TUTDC0AD4              0x0049
#define TMU_TUTDC0AD5              0x004A
#define TMU_TUTDC0AD6              0x004B
#define TMU_TUTDC0AD7              0x004C
#define TMU_TUTDC0AD8R             0x004D
#define TMU_TUTDC0AD8I             0x004E
#define TMU_TUTDC0AD9R             0x004F
#define TMU_TUTDC0AD9I             0x0050
#define TMU_TUTDC0AD10             0x0051
#define TMU_TUTDC0AD11             0x0052
#define TMU_TUTDC0AD12             0x0053
#define TMU_TUTDC0AD14             0x0054
#define TMU_TUTDC1AD0              0x0055
#define TMU_TUTDC1AD1              0x0056
#define TMU_TUTDC1AD2              0x0057
#define TMU_TUTDC1AD3              0x0058
#define TMU_TUTDC1AD4              0x0059
#define TMU_TUTDC1AD5              0x005A
#define TMU_TUTDC1AD6              0x005B
#define TMU_TUTDC1AD7              0x005C
#define TMU_TUTDC1AD8R             0x005D
#define TMU_TUTDC1AD8I             0x005E
#define TMU_TUTDC1AD9R             0x005F
#define TMU_TUTDC1AD9I             0x0060
#define TMU_TUTDC1AD10             0x0061
#define TMU_TUTDC1AD11             0x0062
#define TMU_TUTDC1AD12             0x0063
#define TMU_TUTDC1AD14             0x0064
#define TMU_TUTDC2AD0              0x0065
#define TMU_TUTDC2AD1              0x0066
#define TMU_TUTDC2AD2              0x0067
#define TMU_TUTDC2AD3              0x0068
#define TMU_TUTDC2AD4              0x0069
#define TMU_TUTDC2AD5              0x006A
#define TMU_TUTDC2AD6              0x006B
#define TMU_TUTDC2AD7              0x006C
#define TMU_TUTDC2AD8R             0x006D
#define TMU_TUTDC2AD8I             0x006E
#define TMU_TUTDC2AD9R             0x006F
#define TMU_TUTDC2AD9I             0x0070
#define TMU_TUTDC2AD10             0x0071
#define TMU_TUTDC2AD11             0x0072
#define TMU_TUTDC2AD12             0x0073
#define TMU_TUTDC2AD14             0x0074
#define TMU_TUTDC3AD0              0x0075
#define TMU_TUTDC3AD1              0x0076
#define TMU_TUTDC3AD2              0x0077
#define TMU_TUTDC3AD3              0x0078
#define TMU_TUTDC3AD4              0x0079
#define TMU_TUTDC3AD5              0x007A
#define TMU_TUTDC3AD6              0x007B
#define TMU_TUTDC3AD7              0x007C
#define TMU_TUTDC3AD8R             0x007D
#define TMU_TUTDC3AD8I             0x007E
#define TMU_TUTDC3AD9R             0x007F
#define TMU_TUTDC3AD9I             0x0080
#define TMU_TUTDC3AD10             0x0081
#define TMU_TUTDC3AD11             0x0082
#define TMU_TUTDC3AD12             0x0083
#define TMU_TUTDC3AD14             0x0084



#define TMUA_TUCH0SSAVG            0x00E2
#define TMUA_TUCH1SSAVG            0x00E3
#define TMUB_TUCH0SSAVG            0x01E2
#define TMUB_TUCH1SSAVG            0x01E3

// TMU Channel register offsets
#define TMU_TUCHMEAS             0x0000
#define TMU_TUCHTISKP            0x0001
#define TMU_TUCHEVSKP            0x0002
#define TMU_TUCHSTDLY            0x0003
#define TMU_TUCHSPDLY            0x0004
#define TMU_TUCHTRDLY            0x0005
#define TMU_TUCHSTAT             0x0006
#define TMU_TUCHTDEVT            0x0007
#define TMU_TUCHEVCNT            0x0008
#define TMU_TUCHCTRL             0x0009
#define TMU_TUCHSTTHD            0x000A
#define TMU_TUCHSTHYA            0x000B
#define TMU_TUCHSTHYB            0x000C
#define TMU_TUCHSPTHD            0x000D
#define TMU_TUCHSPHYA            0x000E
#define TMU_TUCHSPHYB            0x000F
#define TMU_TUCHTRTHD            0x0010
#define TMU_TUCHTRHYS            0x0011
#define TMU_TUCHTDCTL            0x0012

#endif
