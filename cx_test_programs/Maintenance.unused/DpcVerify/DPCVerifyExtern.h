/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#define METER_BOX					22

#define VERBOSE_MODE				"VerboseMode"
#define FACTORY_TEST_MODE			"FactoryTestMode"

#define	DDP_CH_1					"1"

#define HP_3458A_ADDRESS			24
//#define BUS_RELAYS_OFF				0xFFFF
//#define DMM_MEASURE_V				0xFFE6
//#define DMM_MEASURE_I				0xFFE5

#define ALLPINS						"Allpins"
#define OUTPUTS						"Outputs"
#define INPUTS						"Inputs"
#define SVM_LVM_PATTERN_NAME        "DPC_init_pattern.do"
#define TSET1						"TSET1"
#define TSET2						"TSET2"

#define MCLK_FREQ					100e6
#define	NUM_AVERAGE					10
#define	NUM_AVERAGE_10UA			100
#define PMUV_INC_IN_UV_180_MV         180000 /* 0.180V in uV */
#define PMU_V_GAIN					0.0025

#define LOADCURDDP_INC_IN_UA_FACTORY    1000 /*    1e-3 in uA */
#define LOADCURDDP_INC_IN_UA            1250 /* 1.25e-3 in uA */
#define MAX_TEMPERATURE_DIFF		5.0

#define PMUI_INC_IN_UA_1_UA                1 /*   1e-6 in uA */
#define PMUI_INC_IN_UA_4_UA                4 /*   4e-6 in uA */
#define PMUI_INC_IN_UA_8_UA                8 /*   8e-6 in uA */
#define PMUI_INC_IN_UA_10_UA              10 /*  10e-6 in uA */
#define PMUI_INC_IN_UA_40_UA              40 /*  40e-6 in uA */
#define PMUI_INC_IN_UA_100_UA            100 /* 100e-6 in uA */
#define PMUI_INC_IN_UA_200_UA            200 /* 200e-6 in uA */
#define PMUI_INC_IN_UA_400_UA            400 /* 400e-6 in uA */
#define PMUI_INC_IN_UA_2_MA             2000 /*   2e-3 in uA */
#define PMUI_INC_IN_UA_4_MA             4000 /*   4e-3 in uA */

#define PMUFVPERCNT					PMU_V_GAIN
#define PMUFVOFFSET					10e-3

#define PMUFIPERC					0.004
#define PMUMIPERC					0.007

#define PMUFIOFFSET_40MA			680e-6
#define PMUFIOFFSET_1MA				17e-6
#define PMUFIOFFSET_100UA			1.7e-6
#define PMUFIOFFSET_10UA			170e-9

#define PMU_MIOFFSET_40MA			70e-6
#define PMU_MIOFFSET_1MA			2e-6
#define PMU_MIOFFSET_100UA			200e-9
#define PMU_MIOFFSET_10UA			20e-9

#define PMU_MI_CM_LIMIT_10UA		50e-9
#define PMU_MI_CM_LIMIT_100UA		500e-9
#define PMU_MI_CM_LIMIT_1MA			50e-6
#define PMU_MI_CM_LIMIT_40MA		200e-6

#define PIN_FORCE_VOLT_INC_IN_UV       85000 /* 0.085 in uV */
#define PIN_V_OFFSET				50e-3
#define PIN_DRIVE_I_MAX_P			-25e-3
#define PIN_DRIVE_I_MAX_N			200e-6

#define COMP_VOLT_INC				100e-3
#define COMP_DELTA_V				50e-3

#define ALCDDP_INC_IN_UV_FACTORY       85000 /* 0.085 in uV */
#define ALCDDP_INC_IN_UV              225000 /* 0.225 in uV */

#define MAXLEAKDDP					1e-6

#define FACTORY_MODE_CORRECTION		0.95

#define DPCSLOT						"DPCSlot"

#define DPCVERIFYVERSION	        "R11.3.2 -01"


// Globals

extern	bool		Test_Aborted;
extern	int			g_meterInitialized;
extern	UINT		g_sbaSlot;
extern	UINT		g_firstBoardSlot;
extern	UINT		g_firstOviBoard;

// Functions
extern BOOL PMU_Force_Volt_Test ( int slot );
extern BOOL PMU_Force_Current_Test ( int slot );
extern BOOL PMU_Measure_V_Test ( int slot );
extern BOOL PMU_Measure_I_Test ( int slot );
extern BOOL PMU_Measure_I_CM_Test ( int slot );
extern BOOL Pin_CMP_Test ( int slot );
extern BOOL Pin_Force_V_Test ( int slot );
extern BOOL Pin_Force_I_Test ( int slot );
extern BOOL Pin_ALComm_Test ( int slot );
extern BOOL Pin_Leakage_Test ( int slot );

extern "C" TESTAPP_API CCV_STATE PMU_Force_Volt_Test();
extern "C" TESTAPP_API CCV_STATE PMU_Force_Current_Test();
extern "C" TESTAPP_API CCV_STATE PMU_Measure_V_Test();
extern "C" TESTAPP_API CCV_STATE PMU_Measure_I_Test();
extern "C" TESTAPP_API CCV_STATE PMU_Measure_I_CM_Test();
extern "C" TESTAPP_API CCV_STATE Pin_CMP_Test();
extern "C" TESTAPP_API CCV_STATE Pin_Force_V_Test();
extern "C" TESTAPP_API CCV_STATE Pin_Force_I_Test();
extern "C" TESTAPP_API CCV_STATE Pin_ALComm_Test();
extern "C" TESTAPP_API CCV_STATE Pin_Leakage_Test();
extern "C" TESTAPP_API CCV_STATE FinishDPCVerify();

extern	void		dd_init (void);
extern	void		VerifyDPC(int slot);

