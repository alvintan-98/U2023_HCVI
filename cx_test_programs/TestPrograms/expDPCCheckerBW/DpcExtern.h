//==============================================================================
// DPCEXTERN.H
//==============================================================================
//
#ifndef DPCEXTERN_H
#define DPCEXTERN_H


#include "DynamicDigital.h"

#define DEBUG

#define METER_BOX 22

#define DPCCHECKERREVISION	"1.00.04"

// Data
	extern int			slot_num;
	extern int			gMaxErrors;
	extern bool 		g_test_failed;
	extern double		MCLK_FREQ;


// Macro Definitions DpcSys * Dpc::GetDpcBoard(int slot)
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
	#define DPC_BOARD_ID				0x00C1
	#define DPC_SHARC_FPGA_REV			0x1
	#define DPC_SVM_FPGA_REV			0x1
	#define DPC_LVM_FPGA_REV			0x1
	#define DPC_HRAM_FPGA_REV			0x1
	#define DPC_TMU_SYNC_BUS_FPGA_REV	0x1
	#define DPC_ADS_FPGA_REV			0x1
	#define DPC_SEND_REC_FPGA_REV		0x1

	#define CAL_DC_FLAG 			false
	#define CAL_AC_FLAG 			false
	#define TEST_SKIPPED			3
	#define TEST_ABORTED			2
	#define TEST_SUCCESS			1
	#define TEST_FAILED 			0
	#define NUMBER_HRAM_LOCATIONS	40

	#define MCLCK_FREQ_MIN			75.0e6
	#define MCLCK_FREQ_MAX			100.0e6

// Mode Variables for skipping tests
	#define SKIP_ALL_TESTS				"SkipALLTests"
	#define SKIP_BOARD_ID_TEST			"Skip_Board_ID_Test"
	#define SKIP_REG_TEST				"Skip_Reg_Test"
	#define SKIP_THERMAL_TEST			"Skip_Thermal_Test"
	#define SKIP_MEMORY_TEST			"Skip_Memory_Test"
	#define SKIP_PMU_TEST				"Skip_Pmu_Test"
	#define SKIP_PIN_DRIVE_TEST 		"Skip_Pin_Drive_Test"
	#define SKIP_PIN_COMP_TEST			"Skip_Pin_Comp_Test"
	#define SKIP_PIN_LOAD_TEST			"Skip_Pin_Load_Test"
	#define SKIP_DLL_VOLT_TEST			"Skip_DLL_Volt_Test"
	#define SKIP_TMU_BUS_TEST			"Skip_Tmu_Bus_Test"
	#define SKIP_SYNC_BUS_TEST			"Skip_Sync_Bus_Test"
	#define SKIP_SVM_LVM_TEST			"Skip_Svm_Lvm_Test"
	#define SKIP_FORMAT_TEST			"Skip_Format_Test"
	#define SKIP_BURST_COMP_TEST		"Skip_Burst_Comp_Test"
	#define SKIP_TSET_TEST				"Skip_Tset_Test"
	#define SKIP_SEND_MEMORY_TEST		"Skip_Send_Memory_Test"
	#define SKIP_RECEIVE_MEMORY_TEST	"Skip_Receive_Memory_Test"
	#define SKIP_EDGE_PLACE_TEST		"Skip_Edge_Place_Test"
	#define SKIP_MULTIPLEX_TEST 		"Skip_Multiplex_Test"
	#define SKIP_AREC_TEST				"Skip_Arec_Test"
	#define SKIP_KEEP_ALIVE_TEST		"Skip_Keep_Alive_Test"
	#define SKIP_C0_TEST				"Skip_C0_Test"
	#define SKIP_EEPROM_TEST			"Skip_EEProm_Test"
	#define SKIP_MATCH_TEST 			"Skip_Match_Test"
	#define SKIP_ATSPEED_TEST 			"Skip_Atspeed_Test"
	#define SKIP_DRIVER_SHAPE_TEST 		"Skip_Driver_Shape_Test"
	#define SKIP_DUT_CONNECT_TEST 		"Skip_Dut_Connect_Test"
	#define SKIP_VERNIER_LINEARITY_TEST "Skip_Vernier_Linearity_Test"
	#define SKIP_EXTENSIVE_LVM_MEMORY_TEST	"Skip_Extensive_LVM_Memory_Test"
	#define SKIP_HRAM_FAIL_COUNT_PER_CHAN_TEST "Skip_Hram_Fail_Count_Per_channel_Test"


// Mode Variables for test control
	#define FACTORY_TEST_MODE	"FactoryTestMode"
	#define MASTER_CLOCK_FREQ	"Master_Clock_Freq"
	#define VERBOSE_MODE		"VerboseMode"
	#define STOP_ON_ERROR		"StopOnError"
	#define MAX_ERRORS			"MaxErrors"
	#define	TMU_NUM_SAMPLES		"TMUNumSamples"

// Utility Constant Defines
	#define OEM_16_NULL 		0x0000
	#define OEM_16_ONE			0x0001

// Checker Constant Defines
	#define MAX_SVM_ADD 		0x7FFF
	#define MAX_LVM_ADD 		0x3FFFFF
	#define MAX_AREC_ADD		0x3FFFF
	#define MAX_HIST_ADD		0x7FFF
	#define MAX_REC_ADD 		0x3FFFF
	#define MAX_SND_ADD 		0x3FFFF
	#define MAX_ADS_ADD 		0x7FFF
	#define MAX_TSET_ADDRESS	0xF
	#define LVM_DATA_MASK		0x7777
	#define WAVE_SEND_PATTERN_NAME		"DPC_waveform_send_pattern_test.do"
	#define WAVE_RECEIVE_PATTERN_NAME	"DPC_waveform_receive_pattern_test.do"
	#define SVM_LVM_PATTERN_NAME		"DPC_svm_lvm_pattern_test.do"
	#define FORMAT_PATTERN_NAME 		"DPC_format_pattern_test.do"
	#define BURST_DRIVE_PATTERN_NAME	"DPC_burst_drive_pattern_test.do"
	#define BURST_COMPARE_PATTERN_NAME	"DPC_burst_compare_pattern_test.do"
	#define EDGE_PLACEMENT_PATTERN_NAME "DPC_edge_placement_pattern_test.do"
	#define DUT_PATTERN_NAME			"DPC_dut_pattern_test.do"
	#define C0_PATTERN_NAME 			"DPC_C0_pattern_test.do"
	#define TSET_PATTERN_NAME			"DPC_tset_pattern_test.do"
	#define EDGE_PLACEMENT_PATTERN_NAME "DPC_edge_placement_pattern_test.do"
	#define MUXED_PATTERN_NAME			"DPC_muxed_pattern_test.do"
	#define AREC_PATTERN_NAME			"DPC_AREC_pattern_test.do"
	#define MATCH_PATTERN_NAME			"DPC_match_pattern_test.do"
	#define ATSPEED_PATTERN_NAME		"DPC_atspeed_pattern_test.do"
	#define	DPC_WAVESHAPE_PATTERN_TEST_NAME		"DPC_waveshape_pattern_test.do"
	#define HRAM_FAIL_COUNTER_PATTERN_NAME "DPC_Hram_Channel_Fail_Counter_test.do" 

	#define PATTERN_BURST_TIME_OUT		 0.2  // 200ms seconds
	#define PATERN_BURST_TIME_OUT_LOCAL  PATTERN_BURST_TIME_OUT * 1000; 
	#define P_SEND_NAME1	 "send_wave_parallel1"	 // parallel waveform send 1st locations 
	#define P_SEND_NAME2	 "send_wave_parallel2"	 // parallel waveform send 2nd locations
	#define S12_SEND_L_NAME  "send_wave_lsb_s12"	 // lsb waveform send 12 bit
	#define S16_SEND_L_NAME  "send_wave_lsb_s16"	 // lsb waveform send 16 bit
	#define S20_SEND_L_NAME  "send_wave_lsb_s20"	 // lsb waveform send 20 bit
	#define S12_SEND_M_NAME  "send_wave_msb_s12"	 // msb waveform send 12 bit
	#define S16_SEND_M_NAME  "send_wave_msb_s16"	 // msb waveform send 16 bit
	#define S20_SEND_M_NAME  "send_wave_msb_s20"	 // msb waveform send 20 bit
	#define P_RECEIVE_NAME	 "receive_wave_parallel"
	#define S12_RECEIVE_L_NAME	"receive_wave_lsb_s12"	// lsb waveform receive 12 bit
	#define S16_RECEIVE_L_NAME	"receive_wave_lsb_s16"	// lsb waveform receive 16 bit
	#define S20_RECEIVE_L_NAME	"receive_wave_lsb_s20"	// lsb waveform receive 20 bit
	#define S12_RECEIVE_M_NAME	"receive_wave_msb_s12"	// msb waveform receive 12 bit
	#define S16_RECEIVE_M_NAME	"receive_wave_msb_s16"	// msb waveform receive 16 bit
	#define S20_RECEIVE_M_NAME	"receive_wave_msb_s20"	// msb waveform receive 20 bit

	#define ALLPINS 	 "Allpins"
	#define AFRPINS 	 "AFRpins"
	#define INPUTS		 "Inputs"
	#define OUTPUTS 	 "Outputs"
	#define ODD 		 "Odd"
	#define EVEN		 "Even"
	#define CHAN1		 "Chan1"
	#define SINPIN		 "Sinpin"
	#define TSET1		 "TSET1"
	#define TSET2		 "TSET2"
	#define TSET3		 "TSET3"
	#define TSET4		 "TSET4"
	#define TSET5		 "TSET5"
	#define TSET6		 "TSET6"
	#define TSET7		 "TSET7"
	#define TSET8		 "TSET8"
	#define TSET9		 "TSET9"
	#define TSET10		 "TSET10"
	#define TSET11		 "TSET11"
	#define TSET12		 "TSET12"
	#define TSET13		 "TSET13"
	#define TSET14		 "TSET14"
	#define TSET15		 "TSET15"
	#define TSET16		 "TSET16"

	#define LAST_TEST	22
	#define P_SR_SIZE	256
	#define S12_SR_SIZE 256
	#define S16_SR_SIZE 256
	#define S20_SR_SIZE 512
	#define P_N_BITS	16
	#define S12_N_BITS	12
	#define S20_N_BITS	20
	#define S16_N_BITS	16		// for serial tests of 16 bits

	#define P16_256K_SEND_SIZE 256
	#define P16_256K_RECEIVE_SIZE 262143 // 256K

	#define PATTERN_PASS_DEPTH	36
	#define PATTERN_FAIL_DEPTH	32
	#define PATTERN_MASK_DEPTH	8


// Driver_shape_test Constants, Test Limits
	#define NUM_SWINGS		3
	#define FACTORY_MODE_CORRECTION 0.05	// 5%
	#define UN_CAL_RISE_LO_LIMIT   20.0*1e-9
	#define UN_CAL_RISE_HI_LIMIT   30.0*1e-9
	#define UN_CAL_FALL_LO_LIMIT   20.0*1e-9
	#define UN_CAL_FALL_HI_LIMIT   30.0*1e-9
	#define UN_CAL_POS_WIDTH_LO_LIMIT   20.0*1e-9
	#define UN_CAL_POS_WIDTH_HI_LIMIT   30.0*1e-9
	#define UN_CAL_NEG_WIDTH_LO_LIMIT   20.0*1e-9
	#define UN_CAL_NEG_WIDTH_HI_LIMIT   30.0*1e-9

	#define NPW_ERROR_LIMIT			 2.0*1e-9

	#define RISE_LO_LIMIT_1			 1.6*1e-9
	#define RISE_HI_LIMIT_1			 3.7*1e-9
	#define FALL_LO_LIMIT_1			 1.6*1e-9
	#define FALL_HI_LIMIT_1			 3.7*1e-9

	#define RISE_LO_LIMIT_3			 0.6*1e-9
	#define RISE_HI_LIMIT_3			 2.3*1e-9
	#define FALL_LO_LIMIT_3			 0.6*1e-9
	#define FALL_HI_LIMIT_3			 2.3*1e-9

	#define RISE_LO_LIMIT_5			 1.0*1e-9
	#define RISE_HI_LIMIT_5			 2.8*1e-9
	#define FALL_LO_LIMIT_5			 1.0*1e-9
	#define FALL_HI_LIMIT_5			 2.8*1e-9

	#define PULSE_WIDTH_LIMIT_1		7.0*1e-9
	#define PULSE_WIDTH_LIMIT_3		8.0*1e-9
	#define PULSE_WIDTH_LIMIT_5		9.0*1e-9

	#define	PULSE_WIDTH_START		10.0*1e-9


// Structure definitions

	struct CHKFUNCTION {
		char		   *f_name;						// Function name
		int 			dlogNumber; 				// DataLog test number
		int (*func)(int slot, int data_log_number); // Function (pointer) to invoke
	};


	// NVRAM Data
		struct dpc_nvram	// Contents of NVRAM on DPC Board
		{
			char			HFormat[2];
			char			manufacturer[8];
			char			zero1[2];
			char			part_no[8];
			char			zero2[2];
			char			version_no[2];
			char			zero3[2];
			char			revision[2];
			char			zero4[2];
			char			ser_number[8];
			char			zero5[2];
			char			write_date[10];
			char			zero6[2];
			char			spare_2[202];
			char			checksum[2];
		};

	struct edge_delays 
	{
	double	dst, // drive start time
			det, // drive end time
			cst, // compare start time
			cet, // compare end time
			zst, // hi z start time
			zet; // hi z end time
	};

	struct pin_clock
	{
		DDP_CLOCK_SET T0_C0;
	};

	struct individual_tsets {
	double	dst, // drive start time
			det, // drive end time
			cst, // compare start time
			cet, // compare end time
			zst, // hi z start time
			zet; // hi z end time
	int 	C0_div,  // C0 for this Tset	
			T0_div;  // T0 for this Tset
	};

	// DPC_Driver_shape_test
		typedef enum {
			POS_PULSE_WIDTH, 
			NEG_PULSE_WIDTH,
			RISE_TIME,
			FALL_TIME,
		} dpc_measurements;

		typedef enum {
			one_volt, 
			three_volt,
			five_volt
		} voltage_swing;

		typedef struct
		{
			double	PosNarrowPulseWidth[NUM_SWINGS];
			double	NegNarrowPulseWidth[NUM_SWINGS];
			double	RiseTime[NUM_SWINGS];
			double	FallTime[NUM_SWINGS];
			double	Overshoot[NUM_SWINGS];
			double	Undershoot[NUM_SWINGS];
		} all_waveshapes;           // one set for each channel


// Utilities
	extern void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID );
	extern void Dlog_OFF (BOOL On);
	extern void dd_init (void);
	extern char readAppsNVRAM(dpc_nvram *nv_arr);
	extern void fedex_init( int slot );
	extern void level_func_setup (void);
	extern void delay_func_setup (void);
	extern double periods_mclk (const int mclk_periods);
	extern void safe_burst( char *label, double maxtime );
	extern char *int_to_asc_bin (const int data_to_format , const int masked_bits );
	extern void hram_init (int slot, int num_locations);

// Test Functions
	extern int DPCIDtest(int slot, int dlogNumber);
	extern int DPCRegistertest (int slot, int dlogNumber);
	extern int DPCThermtest (int slot, int dlogNumber);
	extern int DPCMemorytest (int slot, int dlogNumber);
	extern int DPCPMUtest (int slot, int dlogNumber);
	extern int DPCPinDrivetest (int slot, int dlogNumber);
	extern int DPCPinComptest (int slot, int dlogNumber);
	extern int DPCPinLoadtest (int slot, int dlogNumber);
	extern int DPCDLLVolttest (int slot, int dlogNumber);
	extern int DPCTMUtest (int slot, int dlogNumber);
	extern int DPCSynctest (int slot, int dlogNumber);
	extern int DPCSvmlvmtest (int slot, int dlogNumber);
	extern int DPCFormattest (int slot, int dlogNumber);
	extern int DPCBurstcomptest (int slot, int dlogNumber);
	extern int DPCTsettest (int slot, int dlogNumber);
	extern int DPCSendtest (int slot, int dlogNumber);
	extern int DPCReceivetest (int slot, int dlogNumber);
	extern int DPCEdgeplacetest (int slot, int dlogNumber);
	extern int DPCMultiplextest (int slot, int dlogNumber);
	extern int DPCARECtest (int slot, int dlogNumber);
	extern int DPCKeepalivetest (int slot, int dlogNumber);
	extern int DPCC0test (int slot, int dlogNumber);
	extern int DPCIdeepromtest (int slot, int dlogNumber);
	extern int DPCMatchtest (int slot, int dlogNumber);
	extern int DPCAtspeedtest (int slot, int dlogNumber);
	extern int DPCDrivershapetest (int slot, int dlogNumber);
	extern int DPCDutconnecttest (int slot, int dlogNumber);
	extern int DPCVernierlinearitytest (int slot, int dlogNumber);
	extern int DPCHramChannelFailCounterTest (int slot, int dlogNumber);

	extern BOOL object_init(unsigned short board_no);
	extern bool test_reg (int slot, int address, unsigned short mask);
	extern bool test_arec_data_reg ( int slot );
	extern bool test_svm_reg (int slot, int address, short mask);
	extern bool test_lvm_reg (int slot, short mask);
	extern bool test_lvm_register_cache (int slot, unsigned short mem_expect0, unsigned short mem_expect1, 
												   unsigned short mem_expect2, unsigned short mem_expect3,
												   unsigned short mem_write0,  unsigned short mem_write1,
												   unsigned short mem_write2,  unsigned short mem_write3);
	extern bool test_receive_counters (int slot);
	extern bool test_send_counters (int slot);
	extern bool test_arec_counters (int slot);
	extern bool test_receive_status_reg (int slot, int address, unsigned short mask);
	extern bool test_channel_reg (int slot, int channel, int address, unsigned short mask);

#endif // DPCEXTERN_H