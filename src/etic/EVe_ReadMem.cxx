// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
//     12-10-98  -RST-  Remove initialization of TriggerSet because it is not
//                      part of the ETIC_DEFINITIONS macro.

#include <etic/EVe_ReadMem.hxx>

#ifdef TPA
#include <stdio.h>
#endif

#if defined(TPA_SIM) || defined(TPA)
// HARD_RESET_TEST():
//   1 = No Reset
//   0 = Reset
#define HARD_RESET_TEST() ( !ev_tpa_pause_flag )
#else

// HARD_RESET_TEST():
//   1 = No Reset
//   0 = Reset
#define HARD_RESET_TEST() ( tr_sp->reset_flag == EVs_RUN_MODE )
#endif


ETIC_DEFINITIONS(EVe_ReadMemory);

EVe_ReadMemory::
EVe_ReadMemory(reg_names reg, int32 chcount, int32 * channels, int32 count, int32 *data,
              reg_names dreg, int32 address,
              const ev_MinorId& minor_id,
              char *file, unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Count(count), DataOffset(0), Sync(TRUE),
    Reg(reg), Address(address), DReg(dreg), ChCount(chcount),
    TPACount(count), TPAChannel(-1),
    TPAReady(FALSE), TCReady(FALSE),
    TCReceived(FALSE), SendReady(FALSE),
    dataptr(data)
{
    for (int i=0; i<chcount; i++) Channels[i] = channels[i];
    COPY_ETIC_DATA(EVe_ReadMemory);
    boolean IsSyncronous = TRUE;
    Sync = FALSE;
    DataOffset = sizeof(EVe_ReadMemory);
}

#if !TPA


void EVe_ReadMemory::
GetBlockReadResult(int32 * data, int32 count)
{
    int internal_size = Count*ChCount;
    if (internal_size>EV_MAX_MEMORY_READ_SIZE) internal_size=EV_MAX_MEMORY_READ_SIZE;

    if (data!=NULL) {
	for(int cnt = 0; cnt < ((count<internal_size)?count:internal_size); cnt++) {
	    data[cnt] = Data[cnt];
	    TR_DEBUG2(TR_WRITE_INT, BIT_16, 0, "ev_ReadMemory: data[%d] = %d", cnt, data[cnt]);
	}
    }
}

boolean 
ev_ReadMemory(reg_names reg, int32 chcount, int32 * channels, int32 count, int32 *data, reg_names dreg, int32 address, const ev_MinorId& minor_id, char *source_file, unsigned32 line_num)
{
    minor_id.Set();

    EVe_ReadMemory* block_rw = new EVe_ReadMemory(reg, chcount, channels, count, data, dreg, address, minor_id, source_file, line_num);

    block_rw->DoRPC(block_rw->Sync);

    return true;
}

void EVe_ReadMemory::
TriggerAfterHook() const
{
    int i = 0;
    int32 cnt = 0;
    int32 size, blockSize;

    blockSize = size = Count * ChCount;
    if (blockSize>EV_MAX_MEMORY_READ_SIZE) blockSize = EV_MAX_MEMORY_READ_SIZE;

    EVe_ReadMemory *Ptr = (EVe_ReadMemory *)this;

    // tc is ready to receive data
    Ptr -> TCReady = TRUE; Ptr -> TCReceived = FALSE;

    while ( !TPAReady && HARD_RESET_TEST() );  // sync to tpa

    // find the block number by sample size.
    int blockNum = ((Count * ChCount - 1) / EV_MAX_MEMORY_READ_SIZE) + 1;

    // read block data
    for ( i = 0 ; i < blockNum; i++ ) {
	while ( !SendReady && HARD_RESET_TEST() );   // wait tpa to send data
	// read data
	if ( (size - cnt) >= EV_MAX_MEMORY_READ_SIZE ) {   // full block data read (32k)
	    TR_DEBUG2(TR_WRITE_INT, BIT_16, 0, "ev_ReadMemory: size = %d Sync = %d", size, Ptr->Sync);
	    Ptr -> GetBlockReadResult(dataptr, blockSize);
	    Ptr -> dataptr += blockSize;
	    cnt += blockSize;
	}
	else {
            blockSize = size - cnt; // last block data (less than 32k)
	    TR_DEBUG2(TR_WRITE_INT, BIT_16, 0, "ev_ReadMemory: size = %d Sync = %d", size, Ptr->Sync);
	    Ptr -> GetBlockReadResult(dataptr, blockSize);
	    Ptr -> dataptr += blockSize;
	    cnt += blockSize;
	}

	// go to next block read
	Ptr -> SendReady = FALSE; Ptr -> TCReceived = TRUE;
    }
} 

void EVe_ReadMemory::
FormatBreakBefore(char *buf,int buflen) const
{
    char line[2048];
    sprintf(line, "\nReadBlock(count = %d)", Count);
    PackTraceBuffer(buf,line,"\n",buflen);
}


boolean EVe_ReadMemory::
ParamCheck() const
{
    return(TRUE);
}

#endif  // !TPA

#if TPA

void EVe_ReadMemory::
Execute()
{
    TPAReady = TRUE; SendReady = FALSE;
    while ( !TCReady && HARD_RESET_TEST() );   // sync to tc

    // find the block number by sample size.
    int blockNum = ((Count * ChCount - 1) / EV_MAX_MEMORY_READ_SIZE) + 1;

    for ( int i = 0; i < blockNum; i++ ) {
	//read data from hardware and send to tc
	if (TPACount == Count) {
	    TPACount = 0;
	    TPAChannel++;
	    if (TPAChannel != ChCount) 
		tr_write (DReg,Channels[TPAChannel],Address);
	}

	int remainder = (ChCount - TPAChannel - 1) * Count + (Count - TPACount);
	int cnt = 0;

	if (remainder >= EV_MAX_MEMORY_READ_SIZE) remainder = EV_MAX_MEMORY_READ_SIZE;

	while ( remainder && HARD_RESET_TEST() ) {
	    Data[cnt]=tr_read(Reg, Channels[TPAChannel]);
	    TR_DEBUG2(TR_WRITE_INT, BIT_16, 0, "ev_ReadMemory_tpa: data[%d] = %d", cnt, Data[cnt]);
	    cnt++;
	    remainder--;

	    TPACount++;
	    if (TPACount == Count) {
		TPACount = 0;
		TPAChannel++;
		if (TPAChannel != ChCount)
		    tr_write (DReg,Channels[TPAChannel],Address);
	    }
	}

	// go to next block read
	TCReceived = FALSE; SendReady = TRUE;
	while ( !TCReceived && HARD_RESET_TEST() );
    }
}

#endif  // ifdef TPA
