// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
//     12-10-98  -RST-  Remove initialization of TriggerSet because it is not
//                      part of the ETIC_DEFINITIONS macro.

#include <etic/EVe_BlockRW.hxx>
#include "include/utility_macros.h"
#include <stdexcept>
#ifdef TPA
#include <stdio.h>
#include <rtts_stubs.h>
#endif

ETIC_DEFINITIONS(EVe_BlockRW);
#if !TPA
EVe_BlockRW::
EVe_BlockRW( int32 count, evBlockRWData *data,
	       const ev_MinorId& minor_id,
	       char *file,
	       unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Count(count), DataOffset(0), Sync(FALSE),
    Data(NULL)
{
    COPY_ETIC_DATA(EVe_BlockRW);
    Data = (evBlockRWData *) ((uintptr_t) this + sizeof(EVe_BlockRW)); // Data should be at the end of the block
    boolean IsSyncronous = TRUE; // To avoid FX1 related issues all writes should be syncronous
    for(int cnt = 0; cnt < count && Data != NULL; cnt++) {
	TR_DEBUG6(TR_WRITE_INT, BIT_17, 0, "EVe_BlockRW: Count = %d [%d] Type = %d pin = %d reg = %d val = %x",
		count, cnt, data[cnt].Type, data[cnt].Pin, data[cnt].Reg, data[cnt].Value);
	Data[cnt].DownLoad(data[cnt]);
	if ((Data[cnt].Type == evBlockRWData::READ_INT) || (Data[cnt].Type == evBlockRWData::READ_FLOAT)) {
		IsSyncronous = TRUE;
	}
    }
    SetStatusBits(EVe_BaseEtic::InternalEtic);  /* Makes it work like an RTUS */
    Sync = IsSyncronous;
    DataOffset = sizeof(EVe_BlockRW);
}
#endif
   
evBlockRWData::
evBlockRWData(): Type(WRITE_INT), Reg((reg_names) 0), Pin(0)
{
	Value[0]=TR_NO_INT;
	Range[0]=TR_NO_INT;
}

evBlockRWData::
evBlockRWData(RW_type type, reg_names reg, unsigned int pin, unsigned int value) :
	Type(type), Reg(reg), Pin(pin)
{
	Value[0]=value;
	Range[0]=0;
}

evBlockRWData::
evBlockRWData(const evBlockRWData &from) : 
	Type(from.Type), Reg(from.Reg), Pin(from.Pin)
{
	for (int i=0;i<ev_MaxSite+1;i++)
	{
		Value[i]=from.Value[i];
		Range[i]=from.Range[i];
	}
}


evBlockRWData::
~evBlockRWData() 
{
}


void evBlockRWData::
DownLoad(const evBlockRWData &from) 
{ 
	Reg = from.Reg;
	if ((evBlockRWData::RW_type) ((unsigned int) from.Type & 0x0F00) == evBlockRWData::VARY_PIN) {
		Pin = *((int *) from.Pin);
	} else Pin = from.Pin;

	if ((evBlockRWData::RW_type) ((unsigned int) from.Type & 0xF000) == evBlockRWData::VARY_VAL) {
		Value[0] = *((uintptr_t *) (from.Value[0]));
	} else 
	if ((evBlockRWData::RW_type) ((unsigned int) from.Type & 0xFF) == WRITE_MULTI_FLOAT)
	{
		for (int i=0;i<ev_MaxSite+1;i++)
		{
			Value[i]=from.Value[i];
			Range[i]=from.Range[i];
		}
	} else
	if ((evBlockRWData::RW_type) ((unsigned int) from.Type & 0xFF) == WRITE_MULTI_INT)
	{	
		for (int i=0;i<ev_MaxSite+1;i++)
		{
			Value[i]=from.Value[i];
		}
	} else
	{
		Value[0] = from.Value[0];
		Range[0] = from.Range[0];
	}
	Type = (evBlockRWData::RW_type) ((unsigned int) from.Type & 0xFF); // Take out the indirections
}

void evBlockRWData::
SetVal(evBlockRWData::RW_type type, reg_names reg, unsigned int pin, unsigned int value)
{
	Type = type;
	Reg = reg;
	Pin = pin;
	Value[0] = value;
	Range[0] = 0;
}


void evBlockRWData::
SetVal(evBlockRWData::RW_type type, reg_names reg, unsigned int pin, ev_multi_float &multi_val)
{
	Type = type;
	Reg = reg;
	Pin = pin;
	for (int i=1;i<ev_MaxSite+1;i++)
	{
		Value[i]= (unsigned int) *((unsigned int *) &(multi_val.GetValue(i)));
		Range[i] = 0;    
	}
}


#if !TPA


void
ev_BlockRW( int32 count, evBlockRWData *data, const ev_MinorId& minor_id, char *source_file, unsigned32 line_num)
{
    minor_id.Set();
 
    EVe_BlockRW* block_rw =
        new (count) EVe_BlockRW(count, data, minor_id, source_file, line_num);
 
    block_rw->CallBackFunc();
    block_rw->DoRPC(block_rw->Sync);
 
    TR_DEBUG3(TR_WRITE_INT, BIT_16, 0, "ev_BlockRW: count = %d Sync = %d data = %08X\n", count, block_rw->Sync, data);
 
    for(int cnt = 0; cnt < count && block_rw->Sync; cnt++) {
	TR_DEBUG1(TR_WRITE_INT, BIT_17, 0, "ev_BlockRW: Looking at %08X", data[cnt].Value);
        if (block_rw->Data[cnt].Type == evBlockRWData::READ_INT) {
                TR_DEBUG3(TR_WRITE_INT, BIT_17, 0, "ev_BlockRW: Setting %3d (%08X) to %d", cnt, data[cnt].Value, block_rw->Data[cnt].Value);
                *((int *)data[cnt].Value) = (intptr_t) block_rw->Data[cnt].Value;//32_to_64_porting
        } else if (block_rw->Data[cnt].Type == evBlockRWData::READ_FLOAT) {
                TR_DEBUG3(TR_WRITE_INT, BIT_17, 0, "ev_BlockRW: Setting %3d (%08X) to %f", cnt,data[cnt].Value,*((float *) &(block_rw->Data[cnt].Value)));
                *((float *)data[cnt].Value) = (float) *((float *) &(block_rw->Data[cnt].Value));
        }
    }
}
 



void EVe_BlockRW::
FormatBreakBefore(char *buf,int buflen) const
{

    char line[2048];
    sprintf(line, "\nBlockRW(count = %d data = %p)", Count, Data);

    PackTraceBuffer(buf,line,"\n",buflen);
}


boolean EVe_BlockRW::
ParamCheck() const
{
    return(TRUE);
}

void EVe_BlockRW::
CallBackFunc() const
{
   ev_param_union_t i_value;
 
   // create multisite versions of callback
   
    for(int cnt = 0; cnt < Count && Data != NULL; cnt++) {
	TR_DEBUG6(TR_WRITE_INT, BIT_17, 0, "EVe_BlockRW::CallBackFunc Count = %d [%d] Type = %d pin = 0x%08X reg = 0x%08X val = 0x%08X",
		Count, cnt, Data[cnt].Type, Data[cnt].Pin, Data[cnt].Reg, Data[cnt].Value[0]);
	if (reg_limits[Data[cnt].Reg].sp_func != NULL) {  // invoke any special function
	    i_value.iv =  Data[cnt].Value[0];
	    reg_limits[Data[cnt].Reg].sp_func(Data[cnt].Reg, (int32)Data[cnt].Pin, i_value);
	}
    }
}


// Need a special new because  we want room for the buffer
void *EVe_BlockRW::
operator new (size_t size)
{
   void *return_ptr = EVe_BaseEtic::operator new(size);
   return return_ptr;
}

// Need a special new because  we want room for the buffer
void *EVe_BlockRW::
operator new (size_t size, int count)
{
   int TotalSize = size + (count * sizeof(evBlockRWData));
   void *return_ptr = EVe_BaseEtic::operator new(TotalSize);
   return return_ptr;
}


//======================================================================================================================
//================================================evReadWriteBuffer=====================================================

evReadWriteBuffer::
evReadWriteBuffer(int blocksize) : BlockSize(0), Count(0), Blk(NULL)
{
	Blk = new evBlockRWData[blocksize];
	if (Blk != NULL) {
		BlockSize = blocksize;
	} else {
		fprintf(stderr,"ERROR: cannot allocate more memory in evReadWriteBuffer\n");
	}
}

evReadWriteBuffer::
~evReadWriteBuffer()
{
	if (Blk != NULL) {
		delete [] Blk;
		Blk = NULL;
		Count = 0;
		BlockSize = 0;
	}
}

void evReadWriteBuffer::
Execute()
{
	if (Blk != NULL && Count != 0) {
		int MaxBlkCnt = 256;
		int count = Count;
		for(int CurrentCnt = 0; CurrentCnt < Count; CurrentCnt += MaxBlkCnt) {
			ev_BlockRW((count < MaxBlkCnt ? count : MaxBlkCnt), &(Blk[CurrentCnt]));
			count -= MaxBlkCnt;
		}
	}
}

void evReadWriteBuffer::
Clear()
{
	Count = 0;
}

//================================================== READ INT ==================================================

//================================================== WRITE FLOAT ==================================================
//================================================evReadWriteBuffer=====================================================
//======================================================================================================================


//======================================================================================================================
//================================================evAutoReadWriteBuffer=====================================================

evAutoReadWriteBuffer::
evAutoReadWriteBuffer() : evReadWriteBuffer(256)
{

}

evAutoReadWriteBuffer::
~evAutoReadWriteBuffer()
{

}

int evAutoReadWriteBuffer::MAX_BLOCK_SIZE = 64 * 1024;

void evAutoReadWriteBuffer::
GrowBuffer()
{
	if (BlockSize*2 < MAX_BLOCK_SIZE) {
		evBlockRWData* tmp = new evBlockRWData[BlockSize * 2];
		memcpy(reinterpret_cast<void*>(tmp), Blk, sizeof(evBlockRWData) * BlockSize);
		delete [] Blk;
		Blk = tmp;
		BlockSize *= 2;
	}
	else {
		Execute();
		Clear();
	}
}

//================================================== AUTO WRITE FLOAT ==================================================

void evAutoReadWriteBuffer::
Write(reg_names reg, int pin, float Val)
{
	if (Count >= BlockSize) {
		GrowBuffer();
	}

	float val = Val;
	if (Count < BlockSize) {
		Blk[Count].SetVal(evBlockRWData::WRITE_FLOAT, reg, (unsigned int) pin, (unsigned int) *((unsigned int *) &(val)));
		Count++;
	}
}


void evAutoReadWriteBuffer::
Write(reg_names reg, int pin, ev_multi_float &value)
{
	if (Count >= BlockSize) {
		GrowBuffer();
	}

	if (Count < BlockSize) {
		Blk[Count].SetVal((evBlockRWData::RW_type) (evBlockRWData::WRITE_MULTI_FLOAT), 
				reg, (unsigned int) pin, value);
		Count++;
	}
}

//================================================== AUTO WRITE INT ==================================================

void evAutoReadWriteBuffer::
Write(reg_names reg, int pin, int Val)
{
	if (Count >= BlockSize) {
		GrowBuffer();
	}

	if (Count < BlockSize) {
		Blk[Count].SetVal(evBlockRWData::WRITE_INT, reg, (unsigned int) pin, (unsigned int) Val);
		Count++;
	}
}

//======================================================================================================================
//================================================evFillBuffer=========================================================

evFillBuffer::
evFillBuffer(int blocksize) : Count(0)
{
        Blk = new evBlockRWData[blocksize];
        if (Blk != NULL) {
                BlockSize = blocksize;
        } else {
                fprintf(stderr,"ERROR: cannot allocate more memory in evFillBuffer\n");
        }
}
 
evFillBuffer::
~evFillBuffer()
{
        Flush();
        if (Blk != NULL) {
                delete [] Blk;
                Blk = NULL;
                Count = 0;
                BlockSize = 0;
        }

}

void evFillBuffer::
Flush()
{
        if (Blk != NULL && Count != 0) {
                int MaxBlkCnt = 256;
                int count = Count;
                for(int CurrentCnt = 0; CurrentCnt < Count; CurrentCnt += MaxBlkCnt) {
                        ev_BlockRW((count < MaxBlkCnt ? count : MaxBlkCnt), &(Blk[CurrentCnt]));
                        count -= MaxBlkCnt;
                }
        }
	Count = 0;
}



//================================================evFillBuffer=========================================================
//======================================================================================================================

#endif  // !TPA

#if TPA

void EVe_BlockRW::
Execute()
{
	char line[2048];
	evBlockRWData *ptr = (evBlockRWData *) ((uintptr_t) this + DataOffset);
	sprintf(line, "EVe_BlockRW(Count = %d Data = %p)\n", Count, ptr);
	TR_DEBUG0(TR_WRITE_INT, BIT_16, 0,line);

	if (Data != NULL) {
		int32 Dummy;
		float dummy;
		//int32 bvalue = 0;
		for(int cnt = 0; cnt < Count && !ev_tpa_pause_flag; cnt++) {
			switch (ptr[cnt].Type) {
				case evBlockRWData::READ_INT:
					ptr[cnt].Value[0] = tr_read_int((ev_tpa_num) 0, ptr[cnt].Reg, (int) ptr[cnt].Pin, &Dummy);
					break;
				case evBlockRWData::READ_FLOAT:
					dummy = tr_read_float((ev_tpa_num) 0, ptr[cnt].Reg, (int) ptr[cnt].Pin);
					ptr[cnt].Value[0] = *((unsigned int *) &dummy);
					break;
				case evBlockRWData::WRITE_INT:
					tr_write_int(ptr[cnt].Reg, (int) ptr[cnt].Pin, (int) ptr[cnt].Value[0], TR_SECURITY_CODE);
					break;
				case evBlockRWData::WRITE_FLOAT:
				  
				        if ((ptr[cnt].Pin >= 0) && (ptr[cnt].Pin < EV_MAX_POSSIBLE_PINS))
					evWrite(ptr[cnt].Reg, (int) ptr[cnt].Pin, *((tr_float_t *) &(ptr[cnt].Value[0])), ptr[cnt].Range[0]);
					else{
					  int32 t_pin = (ptr[cnt].Pin < 0) ? ~((int32)ptr[cnt].Pin) : (ptr[cnt].Pin - EV_MAX_POSSIBLE_PINS);
					  if ((t_pin >= 0) && (t_pin < EV_MAX_POSSIBLE_PINS)) {
					    evTestCh tch = t_pin;
					    evWrite(ptr[cnt].Reg, tch, *((tr_float_t *) &(ptr[cnt].Value[0])), ptr[cnt].Range[0]);
					  }
					}
					break;
				case evBlockRWData::WRITE_MULTI_INT:
					{
					    TPAChannelIterator Loop((int)ptr[cnt].Pin, reg_info[ptr[cnt].Reg].mapped);
						int32 channel = 0;
					    while ((channel = Loop.Next()) != TR_NULL_PIN) 
							evReg.Write(ptr[cnt].Reg, channel, ptr[cnt].Value[Loop.Site()]);
					}
					break;

				case evBlockRWData::WRITE_MULTI_FLOAT:
					{
					    TPAChannelIterator Loop((int)ptr[cnt].Pin, reg_info[ptr[cnt].Reg].mapped);
						int32 channel = 0;
					    while ((channel = Loop.Next()) != TR_NULL_PIN) {
							/*bvalue =*/ reg_info[ptr[cnt].Reg].write_cal(ptr[cnt].Reg, channel, *((tr_float_t *) &(ptr[cnt].Value[Loop.Site()])), ptr[cnt].Range[Loop.Site()]);
							evReg.Write(ptr[cnt].Reg, channel, ptr[cnt].Value[Loop.Site()]);
						}
					}
					break;

				default:
					EV_WARNING2(FALSE, "EVe_BlockRW received a invalid type: %d [%d]", ptr[cnt].Type, cnt);
					break;
			}
		}
	}
}

#endif  // ifdef TPA
