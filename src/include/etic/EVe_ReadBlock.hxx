// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//

#ifndef EVE_READBLOCK_HXX
#define EVE_READBLOCK_HXX

//
//	Services provided for EVe_ReadBlock ETIC should be accessed through the 
//	wrapper object provided, evReadWriteBuffer and evFillBuffer.
//
// 	evReadWriteBuffer is a generic object to create a block of read/write
//		that can be executed as an object over and over again.
//
//	evFillBuffer is a block write type of function where the writes are queued 
//		up and send to the tester.
//


#include <etic/BaseEtic.hxx>


// max block size is 32k (half of fifo size)

#define EV_MAX_BLOCK_READ_SIZE 32768 


class EVe_ReadBlock
  : public EVe_BaseEtic
{
  public:
    EVe_ReadBlock( reg_names reg,int32 channel,int32 count,
	const ev_MinorId& minor_id,
	const char *source_file, unsigned32 line);
    const char *ActionStr() const;
	void GetBlockReadResult(int32 * data, int32 count);
    virtual void FormatBreakBefore(char *, int) const;
    virtual boolean ParamCheck() const;
    virtual void CallBackFunc() const;
	unsigned int DataOffset;
	boolean Sync;
  private:
	int32 Count;
	int32 Channel;
	int32 Data[EV_MAX_BLOCK_READ_SIZE];
	reg_names Reg;
	ETIC_DECLARATIONS(EVe_ReadBlock);
};

#if !TPA

boolean
ev_ReadBlock(reg_names reg, int32 channel, int32 count, int32 *data, 
	            const ev_MinorId& minor_id = ev_MinorId::NIL,
	            const char *source_file = NULL,
	            unsigned32 line_num = 0); 

#endif
#endif
