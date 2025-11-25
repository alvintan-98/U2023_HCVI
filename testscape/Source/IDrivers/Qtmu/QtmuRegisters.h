//--------------------------------------------------------------------------------------------------------------------
//	QtmuRegisters.h
//	Copyright 2006, LTX Corporation, Westwood, MA
//  All Rights Reserved
//
//  Revision history:
//  2006-07-17       cheil      Created.
//--------------------------------------------------------------------------------------------------------------------

// Qtmu board register map.

#if !defined (QTMU_REGISTERS_H)
#define QTMU_REGISTERS_H

#define QTMU_BDID               0x0000
union reg_qtmu_bdid {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET | defined WIN32
    unsigned int PART_NUM  : 14;
    unsigned int LTX       : 1;
    unsigned int unused1   : 1;
#endif
  } field;
  reg_qtmu_bdid() { contents = 0; }
};

#define QTMU_BDEEPROM           0x0001

union reg_qtmu_bdeeprom {
  unsigned short contents; 
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int WD        : 1;
    unsigned int CLK       : 1;
    unsigned int WE        : 1;
    unsigned int unused1   : 4;
    unsigned int RD        : 1;
    unsigned int unused2   : 8;
#endif
  } field;
  reg_qtmu_bdeeprom() { contents = 0; }
};

#define QTMU_BDINTENB           0x0002
union reg_qtmu_bdintenb {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int unused1   : 1;
    unsigned int IE1       : 1;
    unsigned int IE2       : 1;
    unsigned int IE3       : 1;
    unsigned int IE4       : 1;
    unsigned int unused2  : 11;
#endif
 } field;
 reg_qtmu_bdintenb() { contents = 0; }
};
#define QTMU_BDINT              0x0003
union reg_qtmu_bdint {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int BIR       : 1;
    unsigned int IR1       : 1;
    unsigned int IR2       : 1;
    unsigned int IR3       : 1;
    unsigned int IR4       : 1; 
    unsigned int unused1   : 11;
#endif
  } field;
  reg_qtmu_bdint() { contents = 0; }
};

#define QTMU_TMREV              0x0008
union reg_qtmu_tmrev {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Minor_Revision : 8;
    unsigned int Major_Revision : 8;
#endif
  } field;
  reg_qtmu_tmrev() { contents = 0; }
};

#define QTMU_JTAGPROM           0x0009
#define QTMU_HIHALF             0x000A
union reg_qtmu_hihalf {
  unsigned short contents;
  reg_qtmu_hihalf() { contents = 0; }
};

#define QTMU_BDCTRL             0x000B
union reg_qtmu_bdctrl {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int WAIT_COUNT     : 4;
    unsigned int unused1        : 1;
    unsigned int BR             : 1;
    unsigned int TBR            : 1;
    unsigned int TAR            : 1;
    unsigned int unused2        : 1;
    unsigned int BD_PRESENT     : 2;
    unsigned int unused3        : 2;
    unsigned int BUS_ENABLE     : 2;
    unsigned int unused4        : 1;
#endif
  } field;
  reg_qtmu_bdctrl() { contents = 0; }
};
#define QTMU_TMUA_ENABLE        0x2
#define QTMU_TMUB_ENABLE        0x1

#define QTMU_SYNC_MODE          0x000C
union reg_qtmu_sync_mode {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int M1             : 1;
    unsigned int M2             : 1;
    unsigned int M3             : 1;
    unsigned int M4             : 1;
    unsigned int M5             : 1;
    unsigned int M6             : 1;
    unsigned int M7             : 1;
    unsigned int M8             : 1;
    unsigned int unused         : 1;
#endif
  } field;
  reg_qtmu_sync_mode() { contents = 0; }
};

#define QTMU_SYNC_BUS_EN        0x000D
union reg_qtmu_sync_bus_en {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int DE1            : 1;
    unsigned int DE2            : 1;
    unsigned int DE3            : 1;
    unsigned int DE4            : 1;
    unsigned int DE5            : 1;
    unsigned int DE6            : 1;
    unsigned int DE7            : 1;
    unsigned int DE8            : 1;
    unsigned int RE1            : 1;
    unsigned int RE2            : 1;
    unsigned int RE3            : 1;
    unsigned int RE4            : 1;
    unsigned int RE5            : 1;
    unsigned int RE6            : 1;
    unsigned int RE7            : 1;
    unsigned int RE8            : 1;
#endif
  } field;
  reg_qtmu_sync_bus_en() { contents = 0; }
};

#define QTMU_SYNC_READ          0x000E
#define QTMU_SYNC_TEST          0x000F
#define QTMU_SYNC_TRG_SEL       0x0010
union reg_qtmu_sync_trg_sel {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Sync_Trg_Sel_0     : 3;
    unsigned int W0                 : 1;
    unsigned int Sync_Trg_Sel_1     : 3;
    unsigned int W1                 : 1;
    unsigned int Sync_Trg_Sel_2     : 3;
    unsigned int W2                 : 1;
    unsigned int Sync_Trg_Sel_3     : 3;
    unsigned int W3                 : 1;
#endif
  } field;
  reg_qtmu_sync_trg_sel() { contents = 0; }
};
#define QTMU_SYNC_TRG_SEL_1  0x0
#define QTMU_SYNC_TRG_SEL_2  0x1
#define QTMU_SYNC_TRG_SEL_3  0x2
#define QTMU_SYNC_TRG_SEL_4  0x3
#define QTMU_SYNC_TRG_SEL_5  0x4
#define QTMU_SYNC_TRG_SEL_6  0x5
#define QTMU_SYNC_TRG_SEL_7  0x6
#define QTMU_SYNC_TRG_SEL_8  0x7

#define QTMU_BUS_TRG_SEL        0x0011
union reg_qtmu_bus_trg_sel {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Sel_0          : 1;
    unsigned int W0             : 1;
    unsigned int Sel_1          : 1;
    unsigned int W1             : 1;
    unsigned int Sel_2          : 1;
    unsigned int W2             : 1;
    unsigned int Sel_3          : 1;
    unsigned int W3             : 1;
#endif 
  } field;
  reg_qtmu_bus_trg_sel() { contents = 0; }
};

#define QTMU_MISC_RLYS          0x0012
union reg_qtmu_misc_rlys {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Calbus         : 2;
    unsigned int W0             : 1;
    unsigned int unused1        : 1;
    unsigned int DT             : 1;
    unsigned int W1             : 1;
    unsigned int ST2            : 1;
    unsigned int W2             : 1;
    unsigned int ST             : 2;
    unsigned int W3             : 1;
    unsigned int unused2        : 1;
    unsigned int DG             : 1;
    unsigned int W4             : 1;
    unsigned int RS             : 1;
    unsigned int W5             : 1;
#endif
  } field;
  reg_qtmu_misc_rlys() { contents = 0; }
};
// RS field definitions
#define QTMU_RS_INTERNAL_10MHZ  0x0
#define QTMU_RS_EXTERNAL_10MHZ  0x1

// DG field definitions
#define QTMU_DG_ENABLE_DZ       0x0
#define QTMU_DG_DISABLE_DZ      0x1

// ST field definitions
#define QTMU_ST_OPEN            0x0
#define QTMU_ST_TEST_CON        0x2
#define QTMU_ST_TEST_HV         0x3

// DT field definitions
#define QTMU_DT_DUT_TEST_RELAY_OPEN   0x0
#define QTMU_DT_DUT_TEST_RELAY_CLOSED 0x1

// Calbus field definitions
#define QTMU_CAL_HI 0x2
#define QTMU_CAL_LO 0x1

#define QTMU_TEST               0x0013
union reg_qtmu_test {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Test_data      : 16;
#endif
  } field;
  reg_qtmu_test() { contents = 0; }
};

#define QTMU_STRT_0             0x0014
union reg_qtmu_strt {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Filter_setting : 2;
    unsigned int W0             : 1;
    unsigned int unused1        : 1;
    unsigned int Range_setting  : 3;
    unsigned int W1             : 1;
    unsigned int Input_sel      : 2;
    unsigned int W2             : 1;
    unsigned int unused2        : 5;
#endif
  } field;
  reg_qtmu_strt() { contents = 0; }
};

// Definitions for Input_sel
#define QTMU_INPUT_OPEN           0x0
#define QTMU_INPUT_FROM_DUT       0x2
#define QTMU_INPUT_FROM_CALBUS    0x3

#define QTMU_PATH_RELAY_MASK    0x0018

// Definitions for Filter_setting
#define QTMU_FILTER_OPEN          0x0
#define QTMU_FILTER_100KHZ        0x1
#define QTMU_FILTER_1MHZ          0x2
#define QTMU_FILTER_10MHZ         0x3

// Definitions for Range_setting
#define QTMU_PATH_ALL_OPEN        0x0
#define QTMU_PATH_DIRECT_2_8V     0x4
#define QTMU_PATH_BUFFERED_100V   0x5
#define QTMU_PATH_BUFFERED_25V    0x6
#define QTMU_PATH_INDIRECT_2_8V   0x7

#define QTMU_STOP_0             0x0015
#define QTMU_TRIG_0             0x0016

#define QTMU_STRT_1             0x0017
#define QTMU_STOP_1             0x0018
#define QTMU_TRIG_1             0x0019

#define QTMU_STRT_2             0x001A
#define QTMU_STOP_2             0x001B
#define QTMU_TRIG_2             0x001C

#define QTMU_STRT_3             0x001D
#define QTMU_STOP_3             0x001E
#define QTMU_TRIG_3             0x001F

#define QTMU_RLY_STRT01         0x0020
#define QTMU_RLY_STOP01         0x0021
#define QTMU_RLY_TRIG01         0x0022
#define QTMU_RLY_INP01          0x0023
#define QTMU_RLY_STRT23         0x0024
#define QTMU_RLY_STOP23         0x0025
#define QTMU_RLY_TRIG23         0x0026
#define QTMU_RLY_INP23          0x0027
#define QTMU_RLY_C              0x0028

#define QTMU_POT_CHAN           0x0030
union reg_qtmu_pot_chan {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Line           : 2;
    unsigned int Chan           : 2;
    unsigned int unused         : 12;
#endif
  } field;
  reg_qtmu_pot_chan() { contents = 0; }
};
// Definitions for Line
#define QTMU_POT_LINE_START     0x1
#define QTMU_POT_LINE_STOP      0x2
#define QTMU_POT_LINE_TRIGGER   0x3

// Definitions for Chan
#define QTMU_POT_CHAN_CHANNEL0  0x0
#define QTMU_POT_CHAN_CHANNEL1  0x1
#define QTMU_POT_CHAN_CHANNEL2  0x2
#define QTMU_POT_CHAN_CHANNEL3  0x3

#define QTMU_POT_DATA           0x0031
union reg_qtmu_pot_data {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int data      : 8;
    unsigned int A0        : 1;
    unsigned int unused    : 7;
#endif
  } field;
  reg_qtmu_pot_data() { contents = 0; }
};

// Definitions for A0
#define QTMU_POT_WIPERA 0x0
#define QTMU_POT_WIPERB 0x1

#define QTMU_WAV_PER           0x0040
union reg_qtmu_wav_per {
  unsigned short contents;
  struct {
    unsigned int Period        : 16;
  } field;
  reg_qtmu_wav_per() { contents = 0; }
};

#define QTMU_WAV_PWD           0x0041
union reg_qtmu_wav_pwd {
  unsigned short contents;
  struct {
    unsigned int PulseWidth   : 16;
  } field;
  reg_qtmu_wav_pwd() { contents = 0; }
};

#define QTMU_WAV_MOD           0x0042
union reg_qtmu_wav_mod {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int En0           : 1;
    unsigned int En1           : 1;
    unsigned int unused        : 14;
#endif 
  } field;
  reg_qtmu_wav_mod() { contents = 0; }
};

#define QTMU_WAV_MOD_LIMITED  0x0
#define QTMU_WAV_MOD_FREE     0x1

#define QTMU_PUL_NUM           0x0043
union reg_qtmu_pul_num {
  unsigned short contents;
  struct {
    unsigned int NumberOfPulses : 16;
  } field;
  reg_qtmu_pul_num() { contents = 0; }
};

#define QTMU_SYNC_RS_SEL       0x0044
#define QTMU_SELF_SEL          0x0045
union reg_qtmu_self_sel {
  unsigned short contents;
  struct {
#if defined Linux | defined LINUX_TARGET  | defined WIN32
    unsigned int Self_test_sel : 2;
    unsigned int unused        : 14;
#endif 
  } field;
  reg_qtmu_self_sel() { contents = 0; }
};

#define QTMU_BIG_STATES         0x004C
#define QTMU_HUG_STATES         0x004D
#define QTMU_HUGADDR_LO         0x004E
#define QTMU_HUGADDR_HI         0x004F


// TMU-FX Rider Card base addresses

// TMU-A and TMU-B rider card registers are defined in Huge Address
// space but may be accessed in Big Address Space from the QTMU board
// using specific direct maapped address listed below.

#define TMUA_BASE_ADDRESS      0x0050
#define TMUB_BASE_ADDRESS      0x0150

#define TMU_CH0_BASE_ADDRESS       0x000E
#define TMU_CH1_BASE_ADDRESS       0x0021

#define TMUA_TUBDID                0x0050
#define TMUA_TUBDEEPRM             0x0051
#define TMUA_TUTEST                0x0052
#define TMUA_TUTSTBRST             0x0053
#define TMUA_TUTSTCNT              0x0054
#define TMUA_TUIRQENB              0x0055
#define TMUA_TUIRQ                 0x0056
#define TMUA_TUREV                 0x0057
#define TMUA_TUJTAG                0x0058
#define TMUA_TULED                 0x0059
#define TMUA_TUVADDR               0x005A
#define TMUA_RESET                 0x005B
#define TMUA__TURESET              0x005C
#define TMUA_TUBDCTL               0x005D
#define TMUA_TUCH0MEAS             0x005E
#define TMUA_TUCH0TISKP            0x005F
#define TMUA_TUCH0EVSKP            0x0060
#define TMUA_TUCH0STDLY            0x0061
#define TMUA_TUCH0SPDLY            0x0062
#define TMUA_TUCH0TRDLY            0x0063
#define TMUA_TUCH0STAT             0x0064
#define TMUA_TUCH0TDEVT            0x0065
#define TMUA_TUCH0EVCNT            0x0066
#define TMUA_TUCH0CTRL             0x0067
#define TMUA_TUCH0STTHD            0x0068
#define TMUA_TUCH0STHYA            0x0069
#define TMUA_TUCH0STHYB            0x006A
#define TMUA_TUCH0SPTHD            0x006B
#define TMUA_TUCH0SPHYA            0x006C
#define TMUA_TUCH0SPHYB            0x006D
#define TMUA_TUCH0TRTHD            0x006E
#define TMUA_TUCH0TRHYS            0x006F
#define TMUA_TUCH0TDCTL            0x0070
#define TMUA_TUCH1MEAS             0x0071
#define TMUA_TUCH1TISKP            0x0072
#define TMUA_TUCH1EVSKP            0x0073
#define TMUA_TUCH1STDLY            0x0074
#define TMUA_TUCH1SPDLY            0x0075
#define TMUA_TUCH1TRDLY            0x0076
#define TMUA_TUCH1STAT             0x0077
#define TMUA_TUCH1TDEVT            0x0078
#define TMUA_TUCH1EVCNT            0x0079
#define TMUA_TUCH1CTRL             0x007A
#define TMUA_TUCH1STTHD            0x007B
#define TMUA_TUCH1STHYA            0x007C
#define TMUA_TUCH1STHYB            0x007D
#define TMUA_TUCH1SPTHD            0x007E
#define TMUA_TUCH1SPHYA            0x007F
#define TMUA_TUCH1SPHYB            0x0080
#define TMUA_TUCH1TRTHD            0x0081
#define TMUA_TUCH1TRHYS            0x0082
#define TMUA_TUTDC0ST              0x0083
#define TMUA_TUTDC0SP              0x0084
#define TMUA_TUTDC1ST              0x0085
#define TMUA_TUTDC1SP              0x0086
#define TMUA_TUTDC01CNT            0x0087
#define TMUA_TUTDC2ST              0x0088
#define TMUA_TUTDC2SP              0x0089
#define TMUA_TUTDC3ST              0x008A
#define TMUA_TUTDC3SP              0x008B
#define TMUA_TUTDC23CNT            0x008C
#define TMUA_TUTDC1TD0             0x008D
#define TMUA_TUTDC1ST0             0x008E
#define TMUA_TUTDC1TD1             0x008F
#define TMUA_TUTDC1ST1             0x0090
#define TMUA_TUTDC3TD0             0x0091
#define TMUA_TUTDC3ST0             0x0092
#define TMUA_TUTDC3TD1             0x0093
#define TMUA_TUTDC3ST1             0x0094
#define TMUA_TUTDC0AD0             0x0095
#define TMUA_TUTDC0AD1             0x0096
#define TMUA_TUTDC0AD2             0x0097
#define TMUA_TUTDC0AD3             0x0098
#define TMUA_TUTDC0AD4             0x0099
#define TMUA_TUTDC0AD5             0x009A
#define TMUA_TUTDC0AD6             0x009B
#define TMUA_TUTDC0AD7             0x009C
#define TMUA_TUTDC0AD8R            0x009D
#define TMUA_TUTDC0AD8I            0x009E
#define TMUA_TUTDC0AD9R            0x009F
#define TMUA_TUTDC0AD9I            0x00A0
#define TMUA_TUTDC0AD10            0x00A1
#define TMUA_TUTDC0AD11            0x00A2
#define TMUA_TUTDC0AD12            0x00A3
#define TMUA_TUTDC0AD14            0x00A4
#define TMUA_TUTDC1AD0             0x00A5
#define TMUA_TUTDC1AD1             0x00A6
#define TMUA_TUTDC1AD2             0x00A7
#define TMUA_TUTDC1AD3             0x00A8
#define TMUA_TUTDC1AD4             0x00A9
#define TMUA_TUTDC1AD5             0x00AA
#define TMUA_TUTDC1AD6             0x00AB
#define TMUA_TUTDC1AD7             0x00AC
#define TMUA_TUTDC1AD8R            0x00AD
#define TMUA_TUTDC1AD8I            0x00AE
#define TMUA_TUTDC1AD9R            0x00AF
#define TMUA_TUTDC1AD9I            0x00B0
#define TMUA_TUTDC1AD10            0x00B1
#define TMUA_TUTDC1AD11            0x00B2
#define TMUA_TUTDC1AD12            0x00B3
#define TMUA_TUTDC1AD14            0x00B4
#define TMUA_TUTDC2AD0             0x00B5
#define TMUA_TUTDC2AD1             0x00B6
#define TMUA_TUTDC2AD2             0x00B7
#define TMUA_TUTDC2AD3             0x00B8
#define TMUA_TUTDC2AD4             0x00B9
#define TMUA_TUTDC2AD5             0x00BA
#define TMUA_TUTDC2AD6             0x00BB
#define TMUA_TUTDC2AD7             0x00BC
#define TMUA_TUTDC2AD8R            0x00BD
#define TMUA_TUTDC2AD8I            0x00BE
#define TMUA_TUTDC2AD9R            0x00BF
#define TMUA_TUTDC2AD9I            0x00C0
#define TMUA_TUTDC2AD10            0x00C1
#define TMUA_TUTDC2AD11            0x00C2
#define TMUA_TUTDC2AD12            0x00C3
#define TMUA_TUTDC2AD14            0x00C4
#define TMUA_TUTDC3AD0             0x00C5
#define TMUA_TUTDC3AD1             0x00C6
#define TMUA_TUTDC3AD2             0x00C7
#define TMUA_TUTDC3AD3             0x00C8
#define TMUA_TUTDC3AD4             0x00C9
#define TMUA_TUTDC3AD5             0x00CA
#define TMUA_TUTDC3AD6             0x00CB
#define TMUA_TUTDC3AD7             0x00CC
#define TMUA_TUTDC3AD8R            0x00CD
#define TMUA_TUTDC3AD8I            0x00CE
#define TMUA_TUTDC3AD9R            0x00CF
#define TMUA_TUTDC3AD9I            0x00D0
#define TMUA_TUTDC3AD10            0x00D1
#define TMUA_TUTDC3AD11            0x00D2
#define TMUA_TUTDC3AD12            0x00D3
#define TMUA_TUTDC3AD14            0x00D4
#define TMUA_TUCH0DAT              0x00D5
#define TMUA_TUCH0RST              0x00D6
#define TMUA_TUCH1DAT              0x00D7
#define TMUA_TUCH1RST              0x00D8
#define TMUA_TUMEMADDR             0x00D9
#define TMUA_TUMEMDAT0             0x00DA
#define TMUA_TUMEMDAT1             0x00DB
#define TMUA_TUMEMDAT2             0x00DC
#define TMUA_TUMEMDAT3             0x00DD
#define TMUB_TUBDID                0x0150
#define TMUB_TUBDEEPRM             0x0151
#define TMUB_TUTEST                0x0152
#define TMUB_TUTSTBRST             0x0153
#define TMUB_TUTSTCNT              0x0154
#define TMUB_TUIRQENB              0x0155
#define TMUB_TUIRQ                 0x0156
#define TMUB_TUREV                 0x0157
#define TMUB_TUJTAG                0x0158
#define TMUB_TULED                 0x0159
#define TMUB_TUVADDR               0x015A
#define TMUB_RESET                 0x015B
#define TMUB__TURESET              0x015C
#define TMUB_TUBDCTL               0x015D
#define TMUB_TUCH0MEAS             0x015E
#define TMUB_TUCH0TISKP            0x015F
#define TMUB_TUCH0EVSKP            0x0160
#define TMUB_TUCH0STDLY            0x0161
#define TMUB_TUCH0SPDLY            0x0162
#define TMUB_TUCH0TRDLY            0x0163
#define TMUB_TUCH0STAT             0x0164
#define TMUB_TUCH0TDEVT            0x0165
#define TMUB_TUCH0EVCNT            0x0166
#define TMUB_TUCH0CTRL             0x0167
#define TMUB_TUCH0STTHD            0x0168
#define TMUB_TUCH0STHYA            0x0169
#define TMUB_TUCH0STHYB            0x016A
#define TMUB_TUCH0SPTHD            0x016B
#define TMUB_TUCH0SPHYA            0x016C
#define TMUB_TUCH0SPHYB            0x016D
#define TMUB_TUCH0TRTHD            0x016E
#define TMUB_TUCH0TRHYS            0x016F
#define TMUB_TUCH0TDCTL            0x0170
#define TMUB_TUCH1MEAS             0x0171
#define TMUB_TUCH1TISKP            0x0172
#define TMUB_TUCH1EVSKP            0x0173
#define TMUB_TUCH1STDLY            0x0174
#define TMUB_TUCH1SPDLY            0x0175
#define TMUB_TUCH1TRDLY            0x0176
#define TMUB_TUCH1STAT             0x0177
#define TMUB_TUCH1TDEVT            0x0178
#define TMUB_TUCH1EVCNT            0x0179
#define TMUB_TUCH1CTRL             0x017A
#define TMUB_TUCH1STTHD            0x017B
#define TMUB_TUCH1STHYA            0x017C
#define TMUB_TUCH1STHYB            0x017D
#define TMUB_TUCH1SPTHD            0x017E
#define TMUB_TUCH1SPHYA            0x017F
#define TMUB_TUCH1SPHYB            0x0180
#define TMUB_TUCH1TRTHD            0x0181
#define TMUB_TUCH1TRHYS            0x0182
#define TMUB_TUTDC0ST              0x0183
#define TMUB_TUTDC0SP              0x0184
#define TMUB_TUTDC1ST              0x0185
#define TMUB_TUTDC1SP              0x0186
#define TMUB_TUTDC01CNT            0x0187
#define TMUB_TUTDC2ST              0x0188
#define TMUB_TUTDC2SP              0x0189
#define TMUB_TUTDC3ST              0x018A
#define TMUB_TUTDC3SP              0x018B
#define TMUB_TUTDC23CNT            0x018C
#define TMUB_TUTDC1TD0             0x018D
#define TMUB_TUTDC1ST0             0x018E
#define TMUB_TUTDC1TD1             0x018F
#define TMUB_TUTDC1ST1             0x0190
#define TMUB_TUTDC3TD0             0x0191
#define TMUB_TUTDC3ST0             0x0192
#define TMUB_TUTDC3TD1             0x0193
#define TMUB_TUTDC3ST1             0x0194
#define TMUB_TUTDC0AD0             0x0195
#define TMUB_TUTDC0AD1             0x0196
#define TMUB_TUTDC0AD2             0x0197
#define TMUB_TUTDC0AD3             0x0198
#define TMUB_TUTDC0AD4             0x0199
#define TMUB_TUTDC0AD5             0x019A
#define TMUB_TUTDC0AD6             0x019B
#define TMUB_TUTDC0AD7             0x019C
#define TMUB_TUTDC0AD8R            0x019D
#define TMUB_TUTDC0AD8I            0x019E
#define TMUB_TUTDC0AD9R            0x019F
#define TMUB_TUTDC0AD9I            0x01A0
#define TMUB_TUTDC0AD10            0x01A1
#define TMUB_TUTDC0AD11            0x01A2
#define TMUB_TUTDC0AD12            0x01A3
#define TMUB_TUTDC0AD14            0x01A4
#define TMUB_TUTDC1AD0             0x01A5
#define TMUB_TUTDC1AD1             0x01A6
#define TMUB_TUTDC1AD2             0x01A7
#define TMUB_TUTDC1AD3             0x01A8
#define TMUB_TUTDC1AD4             0x01A9
#define TMUB_TUTDC1AD5             0x01AA
#define TMUB_TUTDC1AD6             0x01AB
#define TMUB_TUTDC1AD7             0x01AC
#define TMUB_TUTDC1AD8R            0x01AD
#define TMUB_TUTDC1AD8I            0x01AE
#define TMUB_TUTDC1AD9R            0x01AF
#define TMUB_TUTDC1AD9I            0x01B0
#define TMUB_TUTDC1AD10            0x01B1
#define TMUB_TUTDC1AD11            0x01B2
#define TMUB_TUTDC1AD12            0x01B3
#define TMUB_TUTDC1AD14            0x01B4
#define TMUB_TUTDC2AD0             0x01B5
#define TMUB_TUTDC2AD1             0x01B6
#define TMUB_TUTDC2AD2             0x01B7
#define TMUB_TUTDC2AD3             0x01B8
#define TMUB_TUTDC2AD4             0x01B9
#define TMUB_TUTDC2AD5             0x01BA
#define TMUB_TUTDC2AD6             0x01BB
#define TMUB_TUTDC2AD7             0x01BC
#define TMUB_TUTDC2AD8R            0x01BD
#define TMUB_TUTDC2AD8I            0x01BE
#define TMUB_TUTDC2AD9R            0x01BF
#define TMUB_TUTDC2AD9I            0x01C0
#define TMUB_TUTDC2AD10            0x01C1
#define TMUB_TUTDC2AD11            0x01C2
#define TMUB_TUTDC2AD12            0x01C3
#define TMUB_TUTDC2AD14            0x01C4
#define TMUB_TUTDC3AD0             0x01C5
#define TMUB_TUTDC3AD1             0x01C6
#define TMUB_TUTDC3AD2             0x01C7
#define TMUB_TUTDC3AD3             0x01C8
#define TMUB_TUTDC3AD4             0x01C9
#define TMUB_TUTDC3AD5             0x01CA
#define TMUB_TUTDC3AD6             0x01CB
#define TMUB_TUTDC3AD7             0x01CC
#define TMUB_TUTDC3AD8R            0x01CD
#define TMUB_TUTDC3AD8I            0x01CE
#define TMUB_TUTDC3AD9R            0x01CF
#define TMUB_TUTDC3AD9I            0x01D0
#define TMUB_TUTDC3AD10            0x01D1
#define TMUB_TUTDC3AD11            0x01D2
#define TMUB_TUTDC3AD12            0x01D3
#define TMUB_TUTDC3AD14            0x01D4
#define TMUB_TUCH0DAT              0x01D5
#define TMUB_TUCH0RST              0x01D6
#define TMUB_TUCH1DAT              0x01D7
#define TMUB_TUCH1RST              0x01D8
#define TMUB_TUMEMADDR             0x01D9
#define TMUB_TUMEMDAT0             0x01DA
#define TMUB_TUMEMDAT1             0x01DB
#define TMUB_TUMEMDAT2             0x01DC
#define TMUB_TUMEMDAT3             0x01DD

#endif
