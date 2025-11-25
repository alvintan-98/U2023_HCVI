//==============================================================================
// DPCEXTERN.H
//==============================================================================
//
#include "DynamicDigital/Include/DynamicDigital.h"

#define DEBUG

#define METER_BOX 22

#define GETREG(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address));
#define GETMEMREG(board,slot,address,preread) (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address),(preread));
#define GETDSQREG(board,slot,address) (board)->GetDsqBoard(slot)->BaseBoard()->GetReg ((address));
#define SETREG(board,slot,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
#define SETDSQREG(board,address,reg_data) (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
#define GETPINREG(board,slot,pin,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetPinReg ((pin),(address));
#define SETPINREG(board,slot,pin,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetPinReg ((pin),(address),(reg_data));
#define GETADDR(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetRegAddr ((address));
#define GETPINADDR(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetPinRegAddr ((address));
// Definitions
#define MCLK_FREQ					100.0e6
#define DPC_BOARD_ID				0x00C1
//#define BUS_RELAYS_OFF				0xFFFF
//#define DMM_MEASURE_V				0xFFE6
//#define DMM_MEASURE_I				0xFFE5
#define ALLRELAYS					-1
#define ABS_TEMPERATURE_LO			15.0
#define ABS_TEMPERATURE_HI			75.0

#define NUMCURRENTRANGES		4
#define NUMBERCHANNELS			16

#define SBA_SLOT_1				1

#define PMU_I_HIGH_10UA 	15.0e-6
#define PMU_I_LOW_10UA		5.0e-6
#define PMU_I_HIGH_100UA	110.0e-6
#define PMU_I_LOW_100UA 	90.0e-6
#define PMU_I_HIGH_1MA		1.1e-3
#define PMU_I_LOW_1MA		0.9e-3
#define PMU_I_HIGH_40MA 	44.0e-3
#define PMU_I_LOW_40MA		36.0e-3

#define PMU_I_OFFSET_CMLOW_10UA		-10.0e-6
#define PMU_I_OFFSET_CMHIGH_10UA 	10.0e-6
#define PMU_I_OFFSET_CMLOW_100UA 	-100.0e-6
#define PMU_I_OFFSET_CMHIGH_100UA	100.0e-6
#define PMU_I_OFFSET_CMLOW_1MA		-1.1e-3
#define PMU_I_OFFSET_CMHIGH_1MA		1.1e-3
#define PMU_I_OFFSET_CMLOW_40MA		-40.0e-3
#define PMU_I_OFFSET_CMHIGH_40MA 	40.0e-3

#define PMU_I_GAIN_CMLOW_10UA		-50.0e-6
#define PMU_I_GAIN_CMHIGH_10UA 		50.0e-6
#define PMU_I_GAIN_CMLOW_100UA 		-500.0e-6
#define PMU_I_GAIN_CMHIGH_100UA		500.0e-6
#define PMU_I_GAIN_CMLOW_1MA		-5.1e-3
#define PMU_I_GAIN_CMHIGH_1MA		5.1e-3
#define PMU_I_GAIN_CMLOW_40MA		-200.0e-3
#define PMU_I_GAIN_CMHIGH_40MA 		200.0e-3
// TestScape Mode Variables
#define FACTORY_TEST_MODE	"FactoryTestMode"
#define VERBOSE_MODE		"VerboseMode"
#define SKIP_THERMO_TEST	"SkipThTest"
#define LOOP_MODE_ON		"LoopModeON"
#define ON_ERROR_HANDLER	"OnErrorHandler"
#define STOP_ON_ERROR		"StopOnError"

// Value provided by TESTSCAPE
#define GetDPCTestCount 	"GetDPCTestCount"
#define GetDSQTestCount 	"GetDSQTestCount"

// Utility Constant Defines
#define OEM_16_NULL 		0x0000
#define OEM_16_ONE			0x0001
#define DVI_CURR_10UA		10.0e-6f
#define DVI_CURR_100UA		100.0e-6f
#define DVI_CURR_1MA		1.0e-3f
#define DVI_CURR_40MA		40.0e-3f

// Calibrate Constant Defines
#define APFS				7.0 	// Volts
#define ANFS			   -2.0 	// Volts
#define CAPFS				6.75	// Volts
#define CANFS			   -1.75	// Volts
#define APFSI_10			10E-6	// Amps
#define ANFSI_10		   -10E-6	// Amps
#define APFSI_100			100E-6	// Amps
#define ANFSI_100		   -100E-6	// Amps
#define APFSI_1000			 1E-3	// Amps
#define ANFSI_1000			-1E-3	// Amps
#define APFSI_40000 		 40E-3	// Amps
#define ANFSI_40000 		-40E-3	// Amps
#define PIN_VOLT_APFS		7.0
#define PIN_VOLT_ANFS_LOW  -1.0
#define PIN_VOLT_ANFS_HI	PIN_VOLT_ANFS_LOW
#define COMP_VOLT_APFS		PIN_VOLT_APFS
#define COMP_VOLT_ANFS		-1.5
#define COMP_VOLT_ANFS_LOW	-1.5
#define PIN_VCOMM_ANFS_LOW  -1.5

// Voltage Source Standard Limits
#define APFS_HIGH			7.014	// Volt
#define APFS_LOW			6.986
#define ANFS_HIGH			-1.996
#define ANFS_LOW			-2.004
#define APFSI_10_HIGH		11e-6
#define APFSI_10_LOW		9e-6
#define ANFSI_10_HIGH		-9E-6	// Amp
#define ANFSI_10_LOW		-11E-6
#define APFSI_100_HIGH		101E-6
#define APFSI_100_LOW		99E-6
#define ANFSI_100_HIGH		-99E-6
#define ANFSI_100_LOW		-101E-6
#define APFSI_1000_HIGH 	1.01E-3
#define APFSI_1000_LOW		0.99E-3
#define ANFSI_1000_HIGH 	-.99E-3
#define ANFSI_1000_LOW		-1.01E-3
#define APFSI_40000_HIGH	40.01E-3
#define APFSI_40000_LOW 	39.9E-3
#define ANFSI_40000_HIGH	-39.9E-3
#define ANFSI_40000_LOW 	-40.01E-3

// Verify Constant Defines
#define PIN_VOLT_POS_VER_HI			7.25
#define PIN_VOLT_POS_VER_LOW		6.75
#define PMU_VOLT_POS_VER_HI			7.25
#define PMU_VOLT_POS_VER_LOW		6.75
#define COMP_VOLT_POS_VER_HI		7.25
#define COMP_VOLT_POS_VER_LOW		6.75
#define COMM_VOLT_POS_VER_HI		7.25
#define COMM_VOLT_POS_VER_LOW		6.75

#define PIN_HI_VOLT_NEG_VER_LOW		-0.75
#define PIN_HI_VOLT_NEG_VER_HI		-1.25
#define PIN_LO_VOLT_NEG_VER_LOW		-0.75
#define PIN_LO_VOLT_NEG_VER_HI		-1.25
#define COMM_VOLT_NEG_VER_LOW		-1.25
#define COMM_VOLT_NEG_VER_HI		-1.75
#define COMP_VOLT_NEG_VER_LOW		-1.25
#define COMP_VOLT_NEG_VER_HI		-1.75

// Checker Constant Defines
// Pattern Files
#define SVM_LVM_PATTERN_NAME		"DpcCalibrationPat.do"
// Pattern Labels and Data
#define ALLPINS 	 "Allpins"
#define INPUTS		 "Inputs"
#define OUTPUTS 	 "Outputs"
#define ODD 		 "Odd"
#define EVEN		 "Even"
#define CHAN1		 "Chan1"
#define TSET1		 "TSet1"

// Data
extern int			slot_num;
extern UINT 		g_firstBoardSlot;
extern UINT 		g_firstOviBoard;
extern UINT			g_sbaSlot;

// Utilities and Test Functions
extern CCV_STATE DPCDCCalibrate (int slot, VERIFY_TYPE type);

// Functions
void dd_DC_init (void);
void fedex_DC_init( int slot );
void level_func_DC_setup (void);
void delay_func_DC_setup (void);

