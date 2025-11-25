/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#ifdef __cplusplus
extern "C" {
#endif

__declspec(dllexport) unsigned long __stdcall DEBUG(unsigned long board,unsigned long *toDeviceBuffer,unsigned long toBufferSize,unsigned long *fromDeviceBuffer,unsigned long fromBufferSize);

__declspec(dllexport) unsigned long __stdcall STEP_BUS_RESET(short resetID);
__declspec(dllexport) unsigned long __stdcall STEP_INT_ENA(unsigned long mask);
__declspec(dllexport) unsigned long __stdcall STEP_INT_STAT_CLR(unsigned long mask);
__declspec(dllexport) unsigned long __stdcall STEP_INT_STATUS(unsigned long *status);
__declspec(dllexport) unsigned long __stdcall STEP_SEQ_PTR_WRITE(unsigned long offset);
__declspec(dllexport) unsigned long __stdcall STEP_SEQ_PTR_READ(unsigned long *offset);
__declspec(dllexport) unsigned long __stdcall STEP_SEQ_DATA_WRITE(unsigned long data, unsigned long cnt);
__declspec(dllexport) unsigned long __stdcall STEP_SEQ_DATA_READ(unsigned long *data, unsigned long cnt);
__declspec(dllexport) unsigned long __stdcall STEP_SEQ_CMD_WRITE(unsigned long command);
__declspec(dllexport) unsigned long __stdcall STEP_SEQ_STATUS_READ(unsigned long *status);
__declspec(dllexport) unsigned long __stdcall STEP_SEQ_START(unsigned long addr);
__declspec(dllexport) unsigned long __stdcall STEP_SEQ_ABORT(void);
__declspec(dllexport) unsigned long __stdcall STEP_TMR_WRITE(unsigned long value, short timerID);
__declspec(dllexport) unsigned long __stdcall STEP_TRIG_SET(unsigned long value);
__declspec(dllexport) unsigned long __stdcall STEP_TRIG_RESET(unsigned long value);
__declspec(dllexport) unsigned long __stdcall STEP_TRIG_READ(unsigned long *trigger);

__declspec(dllexport) unsigned long __stdcall PH_REG_WRITE(unsigned long *datawrite, short regID);
__declspec(dllexport) unsigned long __stdcall PH_INP_READ_REG(unsigned long *dataread, short regID);
__declspec(dllexport) unsigned long __stdcall PH_INTERRUPT_READ_REG(unsigned long *dataread);

__declspec(dllexport) unsigned long __stdcall REG_0_READ(unsigned long board,unsigned long offset,unsigned long count,unsigned long *dataread);
__declspec(dllexport) unsigned long __stdcall REG_0_WRITE(unsigned long board,unsigned long offset,unsigned long count,unsigned long *writedata);
__declspec(dllexport) unsigned long __stdcall REG_1_READ16(unsigned long board,unsigned long offset,unsigned long count,unsigned short *dataread);
__declspec(dllexport) unsigned long __stdcall REG_1_WRITE16(unsigned long board,unsigned long offset,unsigned long count,unsigned short *writedata);
__declspec(dllexport) unsigned long __stdcall REG_1_WRITE32(unsigned long board,unsigned long offset,unsigned long count,unsigned long *writedata);

__declspec(dllexport) unsigned long __stdcall boxRead(short box,short module,unsigned long addr, unsigned short *dataread);
__declspec(dllexport) unsigned long __stdcall boxRead_block(short box,short module,unsigned long addr, unsigned long count, unsigned short *dataread);
__declspec(dllexport) unsigned long __stdcall boxWrite_block(short box,short module,unsigned long addr, unsigned long count, unsigned short *datawrite);
__declspec(dllexport) unsigned long __stdcall boxWrite(short box,short module,unsigned long addr, short data);

__declspec(dllexport) unsigned long __stdcall flashReset( short box );

//
// Flash_Page_Read()  reads one page of data from a StepBus instrument.
// Inputs:  
//	box			: StepBus box identifier (0x0..0x0F)
//	page		: 128 16-bit word page in memory (0..1023) 
//  pageArray	: Pointer to array where 16-bit data is to be written.
//
// Note:  pageArray is 128 words in size, but the last word contains 
//        the page checksum value.
//
// Returns:
//  0 on success
//	1 on StepBus DLL initialization failure
//  2 on checksum verification failure
//  contents of flash page are copied to pageArray on success, including the checksum word
//
__declspec(dllexport) unsigned long __stdcall Flash_Page_Read(short box, unsigned short page, unsigned short *pageArray);

//
// Flash_Page_Write()  writes one page of data to a StepBus instrument.
// Inputs:  
//	box			: StepBus box identifier (0x0..0x0F)
//	page		: 128 16-bit word page in memory (0..1023) 
//  pageArray	: Pointer to array of 16-bit data to be written.
//
//  Note:  pageArray is 128 words in size, but the last word is replaced with 
//         the calculated checksum value
//
// Returns:
//  0 on success
//	1 on StepBus DLL initialization failure
//  2 on flash write timeout
//  contents of pageArray are copied to flash page
//
__declspec(dllexport) unsigned long __stdcall Flash_Page_Write(short box, unsigned short page, unsigned short *pageArray);
__declspec(dllexport) unsigned long __stdcall flashIDRead(short box, unsigned short * dataArray);

__declspec(dllexport) unsigned long __stdcall EEPromRead (unsigned short address, unsigned short *headerArray, int length);
__declspec(dllexport) unsigned long __stdcall EEPromWrite(unsigned short address, unsigned short *headerArray, int length);

__declspec(dllexport) unsigned long __stdcall GET_INTS(unsigned long *status);
__declspec(dllexport) unsigned long __stdcall SETUP_CALLBACK(unsigned long board,unsigned long Event);
__declspec(dllexport) unsigned long __stdcall SET_TIMEOUT(unsigned long board,unsigned long milliseconds);
__declspec(dllexport) unsigned long __stdcall GET_BADDR(unsigned long board,unsigned long *addresses);
__declspec(dllexport) unsigned long __stdcall INIT_BADDR(unsigned long board);
__declspec(dllexport) unsigned long __stdcall StiWait(unsigned long wait_time);
__declspec(dllexport) unsigned long __stdcall StiPioAWait( char edge, unsigned long time_out );
__declspec(dllexport) unsigned long __stdcall StiPioBWait( char edge, unsigned long time_out );
__declspec(dllexport) unsigned long __stdcall StiPioCWait( char edge, unsigned long time_out );
__declspec(dllexport) unsigned long __stdcall StiPioDWait( char edge, unsigned long time_out );
#ifdef __cplusplus
}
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
