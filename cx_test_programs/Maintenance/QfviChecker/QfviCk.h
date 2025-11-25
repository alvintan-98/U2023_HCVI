//----------------------------------------------------------
// QfviCk.h
//----------------------------------------------------------
//
// Revision history:
//
// 2011-07-07 vkurkchi   Spr 136087 ovi->g_pmu and meterMan->g_dcv_meter conversion
// 2011-04-19 armkhach   Spr 134812 Converted from DiagCriteria to tester->DLog()
// 2007-02-08 VGomes Created.
//----------------------------------------------------------

#ifndef    INCLUDED_QFVICK_H
#define    INCLUDED_QFVICK_H
#ifdef WIN32
	#include "StdAfx.h"
#endif //WIN32
#include "TestExecApi.h"                 // tester->
#include <InitTester.h>
#include "DcvMeter.h"

//----------------------------------------------------------
// PROTOTYPES
//----------------------------------------------------------


//----------------------------------------------------------
// DEFINES
//----------------------------------------------------------
#undef  EVt_CONNECTED_TO_TESTER
#define EVt_CONNECTED_TO_TESTER (!tester->IsEmulating())

#undef  RESET_PUSHED
#define RESET_PUSHED() false

#define RAIL_TIME                           30
#define RELAY_TIME                          20
#define GATE_OFF_TIME                       15


// Global parameters
//----------------------------------------------------------
const BOOL QFVI_AMP_METER_COMP_OFF                = FALSE;
const BOOL QFVI_AMP_METER_COMP_ON        	  = TRUE;
const BOOL QFVI_VOLTAGE_SUPPLY_MODE_OFF        	  = FALSE;
const BOOL QFVI_VOLTAGE_SUPPLY_MODE_ON        	  = TRUE;
// Array element [0] is not used (Using [1..128])
extern CCV_STATE	g_calState[OEM_TOTAL_SLOTS+2];


//----------------------------------------------------------
// Test parameters
//----------------------------------------------------------



//----------------------------------------------------------
// Limits
//----------------------------------------------------------


//
// Temperature limits
//
#define QFVI_CHECKER_MIN_TEMPERATURE (20.0)
#define QFVI_CHECKER_MAX_TEMPERATURE (80.0)

//
// Rail Voltage Accuracy
//

#define PERCENT_RAILVALUE  (0.075)         // gain, % of rail, is set to 7.5% uncal'ed spec is 0.1% cal'ed
#define PERCENT_RAILRANGE  (0.075)         // offset, % of Vrange, is set to 7.5% uncal'ed spec is 0.1% cal'ed
#define PERCENT_RAILRMS_NOISE  (0.0001)    // rms noise per range, % of rms noise, is set to 0.01%
#define RAILNOISE (300.0E-6)               // Noise is set to 300uV

//
// Voltage Force/Measure Accuracy
//

#define PERCENT_VVALUE  (0.03)          // gain, % of fv, is set to 3% uncal'ed spec is 0.1% cal'ed
#define PERCENT_VRANGE  (0.03)          // offset, % of Vrange, is set to 3% uncal'ed spec is 0.1% cal'ed
#define PERCENT_VRMS_NOISE  (0.0001)    // rms noise per range, % of rms noise, is set to 0.01%
#define VNOISE (300.0E-6)               // Noise is set to 300uV

//
// Current Force/Measure Accuracy
//

#define PERCENT_IVALUE_500UA_5UA  (0.024) // gain, % of fv, is set to 2.4% uncal'ed spec is 0.3% cal'ed
#define PERCENT_IVALUE_50MA_5MA  (0.024)  // gain, % of fv, is set to 2.4% uncal'ed spec is 0.1% cal'ed
#define PERCENT_IVALUE_5A_500MA  (0.024)  // gain, % of fv, is set to 2.4% uncal'ed spec is 0.15% cal'ed
#define PERCENT_IRANGE  (0.024)           // offset, % of Vrange, is set to 2.4% uncal'ed spec is 0.1% cal'ed
#define PERCENT_IRMS_NOISE  (0.0001)      // rms noise per range, % of rms noise, is set to 0.01%
#define INOISE (300.0E-12)                 // Noise is set to 300pA

//
// Voltage Clamp Accuracy
//

#define PERCENT_VCLAMP_VALUE  (0.03) // gain, % of fv, is set to 3%
#define VCLAMP_OFFSET_VALUE  (1.4) // offset, is set to 1.4V - compensation for diode drop?
#define VCLAMP_OFFSET_VALUE_QFVIx  (0.912) // offset, is set to 0.912V for QFVIx board

//
// Current Clamp Accuracy
//

#define PERCENT_ICLAMP_VALUE  (0.044) // gain, % of fv, is set to 4.4%
#define ICLAMP_OFFSET_VALUE_5A  (180.0e-3) // offset, is set to 180mA
#define ICLAMP_OFFSET_VALUE_500MA  (18.0e-3) // offset, is set to 18mA
#define ICLAMP_OFFSET_VALUE_50MA  (1.8e-3) // offset, is set to 1.8mA
#define ICLAMP_OFFSET_VALUE_5MA  (180.0e-6) // offset, is set to 180uA
#define ICLAMP_OFFSET_VALUE_500UA  (18.0e-6) // offset, is set to 18uA
#define ICLAMP_OFFSET_VALUE_50UA  (1.8e-6) // offset, is set to 1.8uA
#define ICLAMP_OFFSET_VALUE_5UA  (180.0e-9) // offset, is set to 180nA

//
// DUT I/O tolerances moved to QfviDutIOTest.cpp
//

//
// DUT I/O Chicklet EEPROM test
//

#define QFVI_CHICKLET_PART_NUMBER_STRING      "956-1105"

#define QFVI_CHICKLET_BOARD_MIN_VERSION       0
#define QFVI_CHICKLET_BOARD_MAX_VERSION       99
#define PERCENT_IRMS_NOISE  (0.0001)      // rms noise per range, % of rms noise, is set to 0.01%
#define INOISE (300.0E-12)                 // Noise is set to 300pA


//----------------------------------------------------------
// QFVI board register map
//----------------------------------------------------------
#define QFVI_BDID			    0x0000
#define QFVI_BDEEPROM			0x0001
#define QFVI_BRD_CRS 			0x0009
#define QFVI_BRD_CRS_A 			0x0109
#define QFVI_CH_CRS			    0x000A
#define QFVI_CH_CRS_H			0x010A
#define QFVI_GATE_ON			0x000B
#define QFVI_GATE_ON_A			0x010B
#define QFVI_SYNC_DRV			0x000C
#define QFVI_SYNC_RCV			0x000D
#define QFVI_SYNC_TEST			0x000E
#define QFVI_SYNC_READ			0x000F

#define QFVI_RAIL_MISC_1		0x0050
#define QFVI_RAIL_MISC_2		0x0051
#define QFVI_RAIL_MISC_3		0x0052
#define QFVI_RAIL_MISC_4		0x0053
#define QFVI_RDAC_DATA_1		0x0054
#define QFVI_RDAC_DATA_2		0x0055
#define QFVI_RDAC_DATA_3		0x0056
#define QFVI_RDAC_DATA_4		0x0057

#define QFVI_RLY_1			    0x005A
#define QFVI_RLY_2			    0x005B
#define QFVI_RLY_3			    0x005C
#define QFVI_RLY_4			    0x005D
#define QFVI_RLY_5			    0x015A
#define QFVI_RLY_6			    0x015B
#define QFVI_RLY_7			    0x015C
#define QFVI_RLY_8			    0x015D
#define QFVI_RLY_CAL_I			0x005E
#define QFVI_RLY_CAL_I_H		0x015E

#define QFVI_MSMPL_SHADOW_1		0x0060
#define QFVI_MSMPL_SHADOW_2		0x0061
#define QFVI_MSMPL_SHADOW_3		0x0062
#define QFVI_MSMPL_SHADOW_4		0x0063
#define QFVI_MSMPL_SHADOW_5		0x0160
#define QFVI_MSMPL_SHADOW_6		0x0161
#define QFVI_MSMPL_SHADOW_7		0x0162
#define QFVI_MSMPL_SHADOW_8		0x0163
#define QFVI_FIFO_SMPL_CNT_1	0x0064
#define QFVI_FIFO_SMPL_CNT_2	0x0065
#define QFVI_FIFO_SMPL_CNT_3	0x0066
#define QFVI_FIFO_SMPL_CNT_4	0x0067
#define QFVI_FIFO_SMPL_CNT_5	0x0164
#define QFVI_FIFO_SMPL_CNT_6	0x0165
#define QFVI_FIFO_SMPL_CNT_7	0x0166
#define QFVI_FIFO_SMPL_CNT_8	0x0167
#define QFVI_FIFO_1			    0x0068
#define QFVI_FIFO_2			    0x0069
#define QFVI_FIFO_3			    0x006A
#define QFVI_FIFO_4			    0x006B
#define QFVI_FIFO_5			    0x0168
#define QFVI_FIFO_6			    0x0169
#define QFVI_FIFO_7			    0x016A
#define QFVI_FIFO_8			    0x016B
#define QFVI_BST_CNT_1			0x006C
#define QFVI_BST_CNT_2			0x006D
#define QFVI_BST_CNT_3			0x006E
#define QFVI_BST_CNT_4			0x006F
#define QFVI_BST_CNT_5			0x016C
#define QFVI_BST_CNT_6			0x016D
#define QFVI_BST_CNT_7			0x016E
#define QFVI_BST_CNT_8			0x016F

#define QFVI_FIFO_STAT			0x0070
#define QFVI_FIFO_STAT_85		0x0170

#define QFVI_MEAS_GATE_1		0x0074
#define QFVI_MEAS_GATE_2		0x0075
#define QFVI_MEAS_GATE_3		0x0076
#define QFVI_MEAS_GATE_4		0x0077
#define QFVI_MEAS_GATE_5		0x0174
#define QFVI_MEAS_GATE_6		0x0175
#define QFVI_MEAS_GATE_7		0x0176
#define QFVI_MEAS_GATE_8		0x0177
#define QFVI_GATE_TIME_LO_1		0x0078
#define QFVI_GATE_TIME_LO_2		0x0079
#define QFVI_GATE_TIME_LO_3		0x007A
#define QFVI_GATE_TIME_LO_4		0x007B
#define QFVI_GATE_TIME_LO_5		0x0178
#define QFVI_GATE_TIME_LO_6		0x0179
#define QFVI_GATE_TIME_LO_7		0x017A
#define QFVI_GATE_TIME_LO_8		0x017B
#define QFVI_GATE_TIME_HI_1		0x007C
#define QFVI_GATE_TIME_HI_2		0x007D
#define QFVI_GATE_TIME_HI_3		0x007E
#define QFVI_GATE_TIME_HI_4		0x007F
#define QFVI_GATE_TIME_HI_5		0x017C
#define QFVI_GATE_TIME_HI_6		0x017D
#define QFVI_GATE_TIME_HI_7		0x017E
#define QFVI_GATE_TIME_HI_8		0x017F

#define QFVI_TEST_REG			0x008E
#define QFVI_ANY_REG			0x008F

#define QFVI_DEBUG_REG_0		0x0090
#define QFVI_DEBUG_REG_1		0x0091
#define QFVI_DEBUG_REG_2		0x0092
#define QFVI_DEBUG_REG_3		0x0093
#define QFVI_DEBUG_REG_4		0x0094
#define QFVI_DEBUG_REG_5		0x0095
#define QFVI_DEBUG_REG_6		0x0096
#define QFVI_DEBUG_REG_7		0x0097
#define QFVI_DEBUG_REG_8		0x0098
#define QFVI_DEBUG_REG_9		0x0099
#define QFVI_DEBUG_REG_A		0x009A
#define QFVI_DEBUG_REG_B		0x009B
#define QFVI_DEBUG_REG_C		0x009C
#define QFVI_DEBUG_REG_D		0x009D
#define QFVI_DEBUG_REG_E		0x009E
#define QFVI_DEBUG_REG_F		0x009F
#define QFVI_DEBUG_REG_40		0x0190
#define QFVI_DEBUG_REG_41		0x0191
#define QFVI_DEBUG_REG_42		0x0192
#define QFVI_DEBUG_REG_43		0x0193
#define QFVI_DEBUG_REG_50		0x0194
#define QFVI_DEBUG_REG_51		0x0195
#define QFVI_DEBUG_REG_52		0x0196
#define QFVI_DEBUG_REG_53		0x0197
#define QFVI_DEBUG_REG_60		0x0198
#define QFVI_DEBUG_REG_61		0x0199
#define QFVI_DEBUG_REG_62		0x019A
#define QFVI_DEBUG_REG_63		0x019B
#define QFVI_DEBUG_REG_70		0x019C
#define QFVI_DEBUG_REG_71		0x019D
#define QFVI_DEBUG_REG_72		0x019E
#define QFVI_DEBUG_REG_73		0x019F

#define QFVI_REV_1			    0x0010
#define QFVI_REV_2			    0x0020
#define QFVI_REV_3			    0x0030
#define QFVI_REV_4			    0x0040
#define QFVI_REV_5			    0x0110
#define QFVI_REV_6			    0x0120
#define QFVI_REV_7			    0x0130
#define QFVI_REV_8			    0x0140
#define QFVI_CSR1_1			    0x0011
#define QFVI_CSR1_2			    0x0021
#define QFVI_CSR1_3			    0x0031
#define QFVI_CSR1_4			    0x0041
#define QFVI_CSR1_5			    0x0111
#define QFVI_CSR1_6			    0x0121
#define QFVI_CSR1_7			    0x0131
#define QFVI_CSR1_8			    0x0141
#define QFVI_CSR2_1			    0x0012
#define QFVI_CSR2_2			    0x0022
#define QFVI_CSR2_3			    0x0032
#define QFVI_CSR2_4			    0x0042
#define QFVI_CSR2_5			    0x0112
#define QFVI_CSR2_6			    0x0122
#define QFVI_CSR2_7			    0x0132
#define QFVI_CSR2_8			    0x0142
#define QFVI_FMODE_1			0x0013
#define QFVI_FMODE_2			0x0023
#define QFVI_FMODE_3			0x0033
#define QFVI_FMODE_4			0x0043
#define QFVI_FMODE_5			0x0113
#define QFVI_FMODE_6			0x0123
#define QFVI_FMODE_7			0x0133
#define QFVI_FMODE_8			0x0143
#define QFVI_FDAC_1			    0x0014
#define QFVI_FDAC_2			    0x0024
#define QFVI_FDAC_3			    0x0034
#define QFVI_FDAC_4			    0x0044
#define QFVI_FDAC_5			    0x0114
#define QFVI_FDAC_6			    0x0124
#define QFVI_FDAC_7			    0x0134
#define QFVI_FDAC_8			    0x0144
#define QFVI_GDAC_1			    0x0015
#define QFVI_GDAC_2			    0x0025
#define QFVI_GDAC_3			    0x0035
#define QFVI_GDAC_4			    0x0045
#define QFVI_GDAC_5			    0x0115
#define QFVI_GDAC_6			    0x0125
#define QFVI_GDAC_7			    0x0135
#define QFVI_GDAC_8			    0x0145
#define QFVI_CDAC_1			    0x0016
#define QFVI_CDAC_2			    0x0026
#define QFVI_CDAC_3		    	0x0036
#define QFVI_CDAC_4		    	0x0046
#define QFVI_CDAC_5			    0x0116
#define QFVI_CDAC_6			    0x0126
#define QFVI_CDAC_7		    	0x0136
#define QFVI_CDAC_8		    	0x0146
#define QFVI_MMODE_1			0x0017
#define QFVI_MMODE_2			0x0027
#define QFVI_MMODE_3			0x0037
#define QFVI_MMODE_4			0x0047
#define QFVI_MMODE_5			0x0117
#define QFVI_MMODE_6			0x0127
#define QFVI_MMODE_7			0x0137
#define QFVI_MMODE_8			0x0147
#define QFVI_MSMPL_1			0x0018
#define QFVI_MSMPL_2			0x0028
#define QFVI_MSMPL_3			0x0038
#define QFVI_MSMPL_4			0x0048
#define QFVI_MSMPL_5			0x0118
#define QFVI_MSMPL_6			0x0128
#define QFVI_MSMPL_7			0x0138
#define QFVI_MSMPL_8			0x0148
#define QFVI_MDLY_1			    0x0019
#define QFVI_MDLY_2			    0x0029
#define QFVI_MDLY_3			    0x0039
#define QFVI_MDLY_4		    	0x0049
#define QFVI_MDLY_5			    0x0119
#define QFVI_MDLY_6			    0x0129
#define QFVI_MDLY_7			    0x0139
#define QFVI_MDLY_8		    	0x0149
#define QFVI_MSMPL_CNT_1		0x001A
#define QFVI_MSMPL_CNT_2		0x002A
#define QFVI_MSMPL_CNT_3		0x003A
#define QFVI_MSMPL_CNT_4		0x004A
#define QFVI_MSMPL_CNT_5		0x011A
#define QFVI_MSMPL_CNT_6		0x012A
#define QFVI_MSMPL_CNT_7		0x013A
#define QFVI_MSMPL_CNT_8		0x014A
#define QFVI_GATE_OFF_1			0x001B
#define QFVI_GATE_OFF_2			0x002B
#define QFVI_GATE_OFF_3			0x003B
#define QFVI_GATE_OFF_4			0x004B
#define QFVI_GATE_OFF_5			0x011B
#define QFVI_GATE_OFF_6			0x012B
#define QFVI_GATE_OFF_7			0x013B
#define QFVI_GATE_OFF_8			0x014B
#define QFVI_FIFO_CH_1			0x001C
#define QFVI_FIFO_CH_2			0x002C
#define QFVI_FIFO_CH_3			0x003C
#define QFVI_FIFO_CH_4			0x004C
#define QFVI_FIFO_CH_5			0x011C
#define QFVI_FIFO_CH_6			0x012C
#define QFVI_FIFO_CH_7			0x013C
#define QFVI_FIFO_CH_8			0x014C
#define QFVI_MONITOR_1			0x001D
#define QFVI_MONITOR_2			0x002D
#define QFVI_MONITOR_3			0x003D
#define QFVI_MONITOR_4			0x004D
#define QFVI_MONITOR_5			0x011D
#define QFVI_MONITOR_6			0x012D
#define QFVI_MONITOR_7			0x013D
#define QFVI_MONITOR_8			0x014D
#define QFVI_TEST_REG_1			0x001F
#define QFVI_TEST_REG_2			0x002F
#define QFVI_TEST_REG_3			0x003F
#define QFVI_TEST_REG_4			0x004F
#define QFVI_TEST_REG_5			0x011F
#define QFVI_TEST_REG_6			0x012F
#define QFVI_TEST_REG_7			0x013F
#define QFVI_TEST_REG_8			0x014F

//----------------------------------------------------------
// QFVI Range Definitions
//----------------------------------------------------------

#define QFVI_VRNGE_1V              0
#define QFVI_VRNGE_2P5V            1
#define QFVI_VRNGE_5V              2
#define QFVI_VRNGE_10V             3
#define QFVI_VRNGE_25V             4
#define QFVI_VRNGE_60V             5

const double VrngeMax[6] = {1.0, 2.5, 5.0, 10.0, 25.0, 60.0};

#define QFVI_IRNGE_5UA             0
#define QFVI_IRNGE_50UA            1
#define QFVI_IRNGE_500UA           2
#define QFVI_IRNGE_5MA             3
#define QFVI_IRNGE_50MA            4
#define QFVI_IRNGE_500MA           5
#define QFVI_IRNGE_5A              6

const double IrngeMax[7] = {5.0e-6, 50.0e-6, 500.0e-6, 5.0e-3, 50.0e-3, 500.0e-3, 5.0};

//----------------------------------------------------------
// QFVI Utilities (in QfviCheckerUtils.cxx)
//----------------------------------------------------------

extern bool    FactoryTestMode;
extern bool    FactoryGuardBand;
extern bool    FactoryBenchTest;
extern bool    FactoryCalNominal;

 // Functions in QfviCheckerUtil.cxx:
 double Get_GuardBandValue(double GuardBandChecker, double GuardBandCheckerCal);
 void GetGuardBand (bool FactoryGuardBand, int GuardBand, double* pGuardBandMin, double* pGuardBandMax, double* pGuardBandOffset);
 int InitializeDcvMeter (void);
 void Set_Meter_Config(DcvMeter::Measure_Type type, double range);
 double MeterMeasureVoltage ();
 double MeterMeasureCurrent ();
 bool Get_FactoryTestMode(void);
 bool Get_FactoryBenchTestMode(void);
 bool Get_FactoryGuardBand(void);
 bool Get_FactoryCalNominal(void);
 void Get_OptoolModVars(void);
 double Get_FvmvTolerance(double forceV, double vrange, double GuardBand);
 double Get_FimiTolerance(double forceI, double irange, double GuardBand);
 double Get_RailTolerance(double forceV, double vrange, double GuardBand);
 double Get_DutTolerance(double forceV, double vrange, double GuardBand);
 double Get_VclampTolerance(double forceV, double GuardBand, bool isQFVIx = FALSE);
 double Get_IclampTolerance(double forceI, double irange, double GuardBand);
 double Get_IclampToleranceLower(double irange);
 double Get_IclampToleranceUpper(double forceI, double irange);

#undef AUTONUM
#define AUTONUM (-1000)

//----------------------------------------------------------
// Global functions in DiagnosticRegisterTest.cxx:
//----------------------------------------------------------
 bool   CpldReadRegTest(int slot, int channel, const char* reg_name, WORD addr, WORD expected, int testID = AUTONUM);
 bool   CpldReadReg    (int slot, int channel, const char* reg_name, WORD addr);

#endif /* !INCLUDED_QFVICK_H */
