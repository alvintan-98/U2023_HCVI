/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// Windows/Solaris compatibility support

#ifdef WIN32
#ifdef __cplusplus
#define STEPDLL_API extern "C" __declspec(dllexport)
#else
#define STEPDLL_API __declspec(dllexport)
#endif // __cplusplus
#define STEPDLL_WINAPI __declspec(dllexport)
#ifndef WINAPI
#define WINAPI __stdcall
#endif
#else
#ifdef __cplusplus
#define STEPDLL_API extern "C"
#else
#define STEPDLL_API extern
#endif
#define STEPDLL_WINAPI
#define WINAPI
#endif // WIN32

// End Windows/Solaris compatibility support


STEPDLL_API unsigned int WINAPI REG_0_READ(unsigned int board,unsigned int offset,unsigned int count,unsigned int *dataread);
STEPDLL_API unsigned int WINAPI REG_0_WRITE(unsigned int board,unsigned int offset,unsigned int count,unsigned int *writedata);
STEPDLL_API unsigned int WINAPI REG_1_READ16(unsigned int board,unsigned int offset,unsigned int count,unsigned short *dataread);
STEPDLL_API unsigned int WINAPI REG_1_WRITE16(unsigned int board,unsigned int offset,unsigned int count,unsigned short *writedata);

STEPDLL_API unsigned int WINAPI boxRead(short box,short module,unsigned int addr, unsigned short *dataread);
STEPDLL_API unsigned int WINAPI boxRead_block(short box,short module,unsigned int addr, unsigned int count, unsigned short *dataread);
STEPDLL_API unsigned int WINAPI boxWrite_block(short box,short module,
				unsigned int addr, unsigned int count, unsigned short *datawrite, unsigned int inc);
STEPDLL_API unsigned int WINAPI boxWrite(short box,short module,unsigned int addr, short data);

STEPDLL_API unsigned int WINAPI Flash_Page_Read(short box, unsigned short page, unsigned short *pageArray);
STEPDLL_API unsigned int WINAPI flashIDRead(short box, unsigned short * dataArray);

STEPDLL_API void          WINAPI StiWait    ( unsigned int  wait_time);
STEPDLL_API unsigned int WINAPI StiWaitForSequencer (int timeout);   // milli second timeout
STEPDLL_API unsigned int WINAPI INIT_BADDR(unsigned int board);

#ifdef WIN32
STEPDLL_API void          WINAPI WaitXTime  ( unsigned int  wait_time);
STEPDLL_API unsigned int WINAPI WaitHTime  ( unsigned int wait_time);
STEPDLL_API unsigned int WINAPI StiPioAWait( unsigned int time_out );
STEPDLL_API unsigned int WINAPI StiPioBWait( unsigned int time_out );
STEPDLL_API unsigned int WINAPI StiPioCWait( unsigned int time_out );
STEPDLL_API unsigned int WINAPI StiPioDWait( unsigned int time_out );

STEPDLL_API unsigned int WINAPI STI_DEBUG(unsigned int *status);

STEPDLL_API unsigned int WINAPI STEP_INT_ENA(unsigned int mask);
STEPDLL_API unsigned int WINAPI STEP_INT_STAT_CLR(unsigned int mask);
STEPDLL_API unsigned int WINAPI STEP_INT_STATUS(unsigned int *status);

STEPDLL_API unsigned int WINAPI STEP_TMR_WRITE(unsigned int value, short timerID);

STEPDLL_API unsigned int WINAPI PH_REG_WRITE(unsigned int *datawrite, short regID, short PHGrpID);
STEPDLL_API unsigned int WINAPI PH_INP_READ_REG(unsigned int *dataread, short regID);
STEPDLL_API unsigned int WINAPI PH_INTERRUPT_READ_REG(unsigned int *dataread);

STEPDLL_API unsigned int WINAPI GET_INTS(unsigned int *status);
STEPDLL_API unsigned int WINAPI SETUP_CALLBACK(unsigned int CallBackID);
STEPDLL_API unsigned int WINAPI SET_TIMEOUT(unsigned int board,unsigned int milliseconds);

STEPDLL_API unsigned int WINAPI GET_BADDR(unsigned int board,unsigned int *addresses);
#else
STEPDLL_API int 		WINAPI	SbiOpen( void );
STEPDLL_API int 		WINAPI	SbiClose( void );
STEPDLL_API int 		WINAPI	SbiStartEmulation( void );
#endif

//definition for parameters of PH_REG_WRITE function
#define PH_SETUP_TIMER_REGISTER			0
#define PH_WIDTH_TIMER_REGISTER			1
#define PH_HOLD_TIMER_REGISTER			2
#define PH_OUTPUT_DRIVE_ENABLE_REGISTER 3
#define PH_OUTPUT_DRIVE_REGISTER		4
#define PH_OUTPUT_POLARITY_REGISTER		5
#define PH_PORT_CONTROL_REGISTER		6
#define PH_INTERRUPT_CONNECT_REGISTER	7
#define PH_GROUP_CONTROL_REGISTER		8

// Error Handling Constants (Error Codes)
#define STI_SUCCESFULL                  1L
#define STI_NOT_PRESENT                 0x00000000
#define STI_WAIT_BUSY                   0xffffffff
#define STI_IO_WRITE_ERROR              0xfffffffe
#define STI_INT_EVENT_ERROR             0xfffffffd
#define STI_SET_CALLBACK_ERROR          0xfffffffc
#define STI_TMR_WRITE_ERROR             0xfffffffb
#define STI_INT_ENA_ERROR               0xfffffffa
#define STI_WRONG_INTRPT_ERROR          0xfffffff9
#define STI_INT_NOT_SET_ERROR           0xfffffff8
#define STI_SEQ_TIMEOUT					0xfffffff7
#define STI_SEQ_ACCESS_VIOLATION		0xfffffff6
#define STI_SEQ_TRIGGER_TIMEOUT         0xfffffff5

// Definitions

#define BOARD0                  0l
#define MUX_BOARD_NUM           1
#define TARGET_RESOLUTION       1         // 1-millisecond target resolution

// Base Address 0 Register Offsets
// Sequence Command Group Registers:

#define RESET_REG_EN            0x00000000      // Reset Register
#define INT_ENABLE_REG          0x00000004      // Interrupt Enable Register
#define INT_REG                 0x00000008      // Interrupt Register
#define SEQ_CMD_REG             0x0000000C/4    // Sequence Command Register
#define ABORT_SEQUENCE_REG      0x00000010/4    // Abort Sequence Register
#define SEQ_STAT_REG            0x00000014/4    // Sequence_Status_Register
#define PH_PROGRAM_REG          0x00000018/4    // PH_Programming_Register
#define CLEAR_ACCESS_ERR        0x0000001C/4    // clear_access_err

// Sequence Control Group Registers:

#define SEQ_ADDRESS_REG         0x00000200/4    // Sequence_Address_Register
#define SPARE_1_REG             0x00000204/4    // Reserved
#define TIMER_1_REG             0x00000208/4    // Timer 1
#define TIMER_2_REG             0x0000020C/4    // Timer 2
#define SET_TRIGGER_REG         0x00000210/4    // Set_Trigger_register
#define RESET_TRIGGER_REG       0x00000214/4    // Reset_Trigger_register
#define READ_TRIGGER_REG        0x00000218/4    // Read Trigger Register
#define SET_BMID_REG            0x0000021C/4    // Set Box/Module ID

// SRAM Group Registers

#define SEQ_DATA_PORT_REG       0x00000400/4    // Sequence Dataport Register

// Prober Handler Registers

#define PH_SETUP_TIMER_REG      0x00000800    // PH Setup Timer Register
#define PH_WIDTH_TIMER_REG      0x00000800    // PH Width Timer Register
#define PH_HOLD_TIMER_REG       0x00000800    // PH Hold Timer Register
#define PH_OUT_DRIVER_EN_REG    0x00000800    // Output Drive Enable Register
#define PH_OUT_DRIVER_REG       0x00000800    // PH Output Drive Register
#define PH_OUTPUT_POL_REG       0x00000800    // PH Output Polarity Register
#define PH_PORT_CNTRL_REG       0x00000800    // PH Port Control Register
#define PH_PORT_A_CNTRL_REG     0x00000818    // PH Port Control Register
#define PH_PORT_B_CNTRL_REG     0x00000838    // PH Port Control Register
#define PH_PORT_C_CNTRL_REG     0x00000858    // PH Port Control Register
#define PH_PORT_D_CNTRL_REG     0x00000878    // PH Port Control Register
#define PH_INTR_CONNECT_REG     0x00000800    // PH Interrupt Connect Register
#define PH_INTR_A_CONNECT_REG   0x0000081C    // PH Interrupt Connect Register
#define PH_INTR_B_CONNECT_REG   0x0000083C    // PH Interrupt Connect Register
#define PH_INTR_C_CONNECT_REG   0x0000085C    // PH Interrupt Connect Register
#define PH_INTR_D_CONNECT_REG   0x0000087C    // PH Interrupt Connect Register

#define PH_GRP_CONTROL_REG      0x00000880    // PH Group Control Register
#define PH_INPUT_READ_REG       0x00000900    // PH Input Read Register
#define PH_INTR_READ_REG        0x00000940    // PH Interrupt Read Register

#define PH_INP_GROUP_A          0x00000000
#define PH_INP_GROUP_B          0x00000004
#define PH_INP_GROUP_C          0x00000008
#define PH_INP_GROUP_D          0x0000000C

// Command Constatnts
#define FULL_PCI_RESET          0x00000007
#define STEP_PCI_RESET          0x00000001
#define STEP_SEQUNCER_RESET     0x00000002
#define STEP_PROBER_RESET       0x00000004
#define SEQ_START_BIT           0x00000001
#define SEQ_INTR_ACCESS         0x00000002
#define SEQ_INTR_END            0x00000004
#define SEQ_INTR_TIMEOUT        0x00000008
#define SEQ_INTR_ENABLE         0x0000000E
#define TRIGGER_OUT_SET         0x00000100
#define INT_ENABLE_T1           0x00000100
#define INT_ENABLE_T2           0x00000200
#define INT_ENABLE_PIOA         0x00010000
#define INT_ENABLE_PIOB         0x00020000
#define INT_ENABLE_PIOC         0x00040000
#define INT_ENABLE_PIOD         0x00080000
#define INT_ENABLED_PIOA        0x00008000
#define INT_ENABLED_PIOB        0x00010000
#define INT_ENABLED_PIOC        0x00020000
#define INT_ENABLED_PIOD        0x00040000
// Flash memory constants
#define FLASH_MODULE 0x000F
#define PAGESIZE 128

#define STEP_DEVICE  	      "/dev/stb0"
