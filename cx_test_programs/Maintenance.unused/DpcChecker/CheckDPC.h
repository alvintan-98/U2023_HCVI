#ifndef CHECKDPC_H
#define CHECKDPC_H
/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "GOemTester.h"

#define	DPCCHECKERREVISION	  "1.00.08"		// DL.B Restructured to use TestScape Sequencing
							// "1.00.06"	// BW Added HRam fail count register 
											//	and a module to test fail counters, 
											//	finished dut ohm test, 
											//	Added history test to catch "one off" when triggering HRAM from label
							//"1.00.05"		// DL.B changed register and memory test for Send_Rec_FPGA_Rev2

 
// Globals
	extern int				g_MaxErrors;
	extern double			MCLK_FREQ;
	extern UINT				g_firstBoardSlot;
	extern unsigned long	* abortFlag;
	extern UINT				g_oviSlot;
	extern UINT				g_sbaSlot;


// Macro Definitions DpcSys * Dpc::GetDpcBoard(int slot)
	#define GETREG(board,slot,address)                 (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address))
	#define CLREG(board,slot,address)                  (board)->GetDpcBoard(slot)->BaseBoard()->ClearReg((address))
	#define GETMEMREG(board,slot,address,preread)      (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address),(preread))
	#define GETDSQREG(board,slot,address)              (board)->GetDsqBoard(slot)->BaseBoard()->GetReg ((address))
	#define SETREG(board,slot,address,reg_data)        (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data))
	#define SETDPCREG(board,slot,address,reg_data)     (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data))
	#define SETDSQREG(board,slot,address,reg_data)     (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data))
	#define GETPINREG(board,slot,pin,address)          (board)->GetDpcBoard(slot)->BaseBoard()->GetPinReg ((pin),(address))
	#define SETPINREG(board,slot,pin,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetPinReg ((pin),(address),(reg_data))
	#define GETADDR(board,slot,address)                (board)->GetDpcBoard(slot)->BaseBoard()->GetRegAddr ((address))
	#define GETPINADDR(board,slot,address)             (board)->GetDpcBoard(slot)->BaseBoard()->GetPinRegAddr ((address))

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

// Mode Variables for test control
	#define FACTORY_TEST_MODE	"FactoryTestMode"
	#define MASTER_CLOCK_FREQ	"Master_Clock_Freq"
	#define VERBOSE_MODE		"VerboseMode"
	#define STOP_ON_ERROR		"StopOnError"
	#define MAX_ERRORS			"MaxErrors"
	#define	TMU_NUM_SAMPLES		"TMUNumSamples"
	#define	BENCH_MODE			"BenchMode"
	#define SKIP_EXTENSIVE_LVM_MEMORY_TEST	"Skip_Extensive_LVM_Memory_Test"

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
	#define PMUPIN		 "PMUpin"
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
			FALL_TIME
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

		struct statsForNsamples
		{	
			double	absoluteMinOfNReadings;
			double	absoluteMaxOfNReadings;
			double	meanOfNReadings;
			double	stanDardDeviationOfNreadings;
			double	jitterOfreadings; // only calculated by Wavecrest
			int		numSamples;
			double	bestfitline;
			double	diff;
			double	sd;
		};

		struct histoData
		{
			double min, max, range, mean, sd, binSpacing; 
		};

// Utilities
	extern void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID );
	extern void dd_init (void);
	extern char readAppsNVRAM(dpc_nvram *nv_arr);
	extern void fedex_init( int slot );
	extern void level_func_setup (void);
	extern void delay_func_setup (void);
	extern double periods_mclk (const int mclk_periods);
	extern void safe_burst( const char *label, double maxtime );
	extern char *int_to_asc_bin (const int data_to_format , const int masked_bits );
	extern void hram_init (int slot, int num_locations);
	extern UINT GetSlotNumber (void);
	extern void UilbSetupDpc (int InstSlot); 

	extern void Stats(float data[], int samples, statsForNsamples *statResults);
	extern void CalcBestFitLine (double dataInSet[][2], double bestFitLine[][2], 
							 double diffLine[][2], unsigned int numpoints, 
							 double * bout, double * mout);
	extern void HistogramConverter (double dataSetIn[], int numDataItems, int numbins, 
				int binDataout[], double binMarkers[], histoData *AuxDataOut);

// Test Functions called by wrappers
	extern CCV_STATE DPCIDtest(int slot, int dlogNumber);
	extern CCV_STATE DPCRegistertest (int slot, int dlogNumber);
	extern CCV_STATE DPCThermtest (int slot, int dlogNumber);
	extern CCV_STATE DPCMemorytest (int slot, int dlogNumber);
	extern CCV_STATE DPCPMUtest (int slot, int dlogNumber);
	extern CCV_STATE DPCPinDrivetest (int slot, int dlogNumber);
	extern CCV_STATE DPCPinComptest (int slot, int dlogNumber);
	extern CCV_STATE DPCPinLoadtest (int slot, int dlogNumber);
	extern CCV_STATE DPCDLLVolttest (int slot, int dlogNumber);
	extern CCV_STATE DPCTMUtest (int slot, int dlogNumber);
	extern CCV_STATE DPCSynctest (int slot, int dlogNumber);
	extern CCV_STATE DPCSvmlvmtest (int slot, int dlogNumber);
	extern CCV_STATE DPCFormattest (int slot, int dlogNumber);
	extern CCV_STATE DPCBurstcomptest (int slot, int dlogNumber);
	extern CCV_STATE DPCTsettest (int slot, int dlogNumber);
	extern CCV_STATE DPCSendtest (int slot, int dlogNumber);
	extern CCV_STATE DPCReceivetest (int slot, int dlogNumber);
	extern CCV_STATE DPCEdgeplacetest (int slot, int dlogNumber);
	extern CCV_STATE DPCMultiplextest (int slot, int dlogNumber);
	extern CCV_STATE DPCARECtest (int slot, int dlogNumber);
	extern CCV_STATE DPCKeepalivetest (int slot, int dlogNumber);
	extern CCV_STATE DPCC0test (int slot, int dlogNumber);
	extern CCV_STATE DPCIdeepromtest (int slot, int dlogNumber);
	extern CCV_STATE DPCMatchtest (int slot, int dlogNumber);
	extern CCV_STATE DPCAtspeedtest (int slot, int dlogNumber);
	extern CCV_STATE DPCHramChannelFailCounterTest (int slot, int dlogNumber);
	extern CCV_STATE DPCVernierlinearitytest (int slot, int dlogNumber);
	extern CCV_STATE DPCDrivershapetest (int slot, int dlogNumber);
	extern CCV_STATE DPCDutconnecttest (int slot, int dlogNumber);
	extern CCV_STATE DPCRelaytest (int slot, int dlogNumber);
	extern CCV_STATE DPCHVDPconnectortest (int slot, int dlogNumber);
	extern CCV_STATE DPCFinishChecker(int slot, int dlogNumber);

	extern BOOL object_init(unsigned short board_no);
	extern BOOL test_reg (int slot, int address, unsigned short mask, char* test_name, int testid_offset);
	extern BOOL test_arec_data_reg ( int slot, int testid_offset );
	extern BOOL test_svm_reg (int slot, int address, short mask, int testid_offset);
	extern BOOL test_lvm_reg (int slot, short mask, int testid_offset);
	extern BOOL test_lvm_register_cache (int slot, unsigned short mem_expect0, unsigned short mem_expect1, 
												   unsigned short mem_expect2, unsigned short mem_expect3,
												   unsigned short mem_write0,  unsigned short mem_write1,
												   unsigned short mem_write2,  unsigned short mem_write3,
                                                   int testid_offset);
	extern BOOL test_receive_counters (int slot, int testid_offset);
	extern BOOL test_send_counters (int slot, int testid_offset);
	extern BOOL test_arec_counters (int slot, int testid_offset);
	extern BOOL test_receive_status_reg (int slot, int address, unsigned short mask, int testid_offset);
	extern BOOL test_channel_reg (int slot, int channel, int address, unsigned short mask, int testid_offset);


// Wrappers for Test Functions called by TestScape 
	extern "C" TESTAPP_API CCV_STATE Test_InitializeChecker(void);
	extern "C" TESTAPP_API CCV_STATE Test_DPCIDtest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCRegistertest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCThermtest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCMemorytest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCPMUtest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCPinDrivetest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCPinComptest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCPinLoadtest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCDLLVolttest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCTMUtest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCSynctest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCSvmlvmtest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCFormattest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCBurstcomptest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCTsettest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCSendtest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCReceivetest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCEdgeplacetest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCMultiplextest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCARECtest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCKeepalivetest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCC0test(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCIdeepromtest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCMatchtest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCAtspeedtest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCHramChannelFailCounterTest(void);
	extern "C" TESTAPP_API CCV_STATE Test_DPCVernierlinearitytest(void);
	extern "C" TESTAPP_API CCV_STATE Test_DPCDrivershapetest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCDutconnecttest(void); 
	extern "C" TESTAPP_API CCV_STATE Test_DPCRelaytest(void);
	extern "C" TESTAPP_API CCV_STATE Test_DPCHVDPconnectortest(void);
	extern "C" TESTAPP_API CCV_STATE Test_FinishChecker(void);

#endif /* CHECKDPC_H */
