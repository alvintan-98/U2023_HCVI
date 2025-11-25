// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
//     12-10-98  -RST-  Remove initialization of TriggerSet because it is not
//                      part of the ETIC_DEFINITIONS macro.

#include <etic/EVe_ReadBlock.hxx>

#ifdef TPA
#include <stdio.h>
#endif

ETIC_DEFINITIONS(EVe_ReadBlock);

#if !TPA
EVe_ReadBlock::
EVe_ReadBlock(reg_names reg, int32 channel, int32 count,
	       const ev_MinorId& minor_id,
	       const char *file,
	       unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Count(count), DataOffset(0), Sync(TRUE), Channel(channel),
    Reg(reg)
{
    COPY_ETIC_DATA(EVe_ReadBlock);
	if (Count>EV_MAX_BLOCK_READ_SIZE)
		Count=EV_MAX_BLOCK_READ_SIZE;
    boolean IsSyncronous = TRUE; // To avoid FX1 related issues all writes should be syncronous
    Sync = TRUE;
    DataOffset = sizeof(EVe_ReadBlock);
}
#endif



#if !TPA


void EVe_ReadBlock::GetBlockReadResult(int32 * data, int32 count)
{
	if (data!=NULL)
	{
		for(int cnt = 0; cnt < ((count<Count)?count:Count); cnt++) 
			data[cnt]=Data[cnt];	
	}
}

boolean
ev_ReadBlock(reg_names reg, int32 channel, int32 count, int32 *data, const ev_MinorId& minor_id, const char *source_file, unsigned32 line_num)
{
    minor_id.Set();

	int32 cnt = 0;
	int32* dataptr = data;
	int32 size;

	size = count - cnt;

	if (size>EV_MAX_BLOCK_READ_SIZE)
		size = EV_MAX_BLOCK_READ_SIZE;

	EVe_ReadBlock* block_rw =
        new EVe_ReadBlock(reg, channel, size, minor_id, source_file, line_num);

	while (cnt < count)
	{
		//if (count>=EV_MAX_BLOCK_READ_SIZE)
		//	return false;
		if ((count - cnt)>=EV_MAX_BLOCK_READ_SIZE || (count - cnt) == size)
		{
			size = EV_MAX_BLOCK_READ_SIZE;
		    block_rw->CallBackFunc();
		    block_rw->DoRPC(block_rw->Sync);
		    TR_DEBUG2(TR_WRITE_INT, BIT_16, 0, "ev_ReadBlock: count = %d Sync = %d \n", size, block_rw->Sync);
		
			block_rw->GetBlockReadResult(dataptr, size);

			dataptr+=size;
			cnt+=size;
		}
		else
		{
			// should be the last read
			EVe_ReadBlock* block_rw2 =
				new EVe_ReadBlock(reg, channel, (count - cnt), minor_id, source_file, line_num);
 
			block_rw2->CallBackFunc();
			block_rw2->DoRPC(block_rw->Sync);
 
		    TR_DEBUG2(TR_WRITE_INT, BIT_16, 0, "ev_ReadBlock: count = %d Sync = %d \n", count-cnt, block_rw->Sync);
		
			block_rw2->GetBlockReadResult(dataptr, count-cnt);
			dataptr+=size;
			cnt+=size;
		}
	}
	return true;
}
 
void EVe_ReadBlock::
FormatBreakBefore(char *buf,int buflen) const
{

    char line[2048];
    sprintf(line, "\nReadBlock(count = %d)", Count);
    PackTraceBuffer(buf,line,"\n",buflen);
}


boolean EVe_ReadBlock::
ParamCheck() const
{
    return(TRUE);
}

void EVe_ReadBlock::
CallBackFunc() const
{
	// We shouldn't read registers that have callback - it defies the whole purpose of block read (no acceleration).
/*  
	ev_param_union_t i_value;
 
   // create multisite versions of callback
   
    for(int cnt = 0; cnt < Count && Data != NULL; cnt++) {
	TR_DEBUG6(TR_WRITE_INT, BIT_17, 0, "EVe_ReadBlock::CallBackFunc Count = %d [%d] Type = %d pin = %d reg = %d val = %x",
		Count, cnt, Data[cnt].Type, Data[cnt].Pin, Data[cnt].Reg, Data[cnt].Value);
	if (reg_limits[Data[cnt].Reg].sp_func != NULL) {  // invoke any special function
	    i_value.iv =  Data[cnt].Value[0];
	    reg_limits[Data[cnt].Reg].sp_func(Data[cnt].Reg, (int32)Data[cnt].Pin, i_value);
	}
    }
	*/
}

#endif  // !TPA

#if TPA

void EVe_ReadBlock::
Execute()
{
	char line[2048];
	sprintf(line, "EVe_ReadBlock(Count = %d)\n", Count);
	TR_DEBUG0(TR_WRITE_INT, BIT_16, 0,line);

	for(int cnt = 0; cnt < Count  && !ev_tpa_pause_flag; cnt++) 
		Data[cnt]=tr_read(Reg, Channel);

}

#endif  // ifdef TPA
