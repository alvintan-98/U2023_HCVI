/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// MACROs
#define GETDPCREG(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address));
#define SETDPCREG(board,slot,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
#define SETDSQREG(board,slot,address,reg_data) (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));

#define	DPINMULTIPLEXTESTREV	"1.0.0"
#define	MUXED_PATTERN_NAME		"DPC_muxed_pattern_test.do"
#define	UNMUXED_PATTERN_NAME	"DPC_UNmuxed_pattern_test.do"
#define	TSET1					"TSET1"
#define	TSET2					"TSET2"
#define ODD 					"Odd"
#define EVEN					"Even"
#define OUTPUTS 				"Outputs"
#define MCLK_FREQ				100e6
#define ALLPINS 				"Allpins"
#define INPUTS					"Inputs"
#define OUTPUTS 				"Outputs"
#define OEM_16_NULL 			0x0000
#define PATTERN_BURST_TIME_OUT	5000  // 5 seconds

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
