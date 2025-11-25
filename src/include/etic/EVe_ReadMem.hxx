// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//

#ifndef EVE_READMEM_HXX
#define EVE_READMEM_HXX

//
//	Services provided for EVe_ReadMemory ETIC should be accessed through the 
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

#define EV_MAX_MEMORY_READ_SIZE 32768 
#define EV_MAX_MEMORY_READ_PECS 32


class EVe_ReadMemory
  : public EVe_BaseEtic
{
  public:
    EVe_ReadMemory( reg_names reg, int32 chcount, int32 * channels, int32 count, int32 *data,
                    reg_names dreg, int32 address,
                    const ev_MinorId& minor_id,
                    char *source_file, unsigned32 line);
    const char *ActionStr() const;
	void GetBlockReadResult(int32 * data, int32 count);
    virtual void FormatBreakBefore(char *, int) const;
    virtual boolean ParamCheck() const;
    virtual void TriggerAfterHook() const;
    unsigned int DataOffset;
    boolean Sync;
  private:
    int32 Count;
    int32 ChCount;
    int32 Channels[EV_MAX_MEMORY_READ_PECS];
    int32 Data[EV_MAX_MEMORY_READ_SIZE];

    int32 TPACount;
    int32 TPAChannel;

    volatile boolean TPAReady;
    volatile boolean TCReady;
    volatile boolean TCReceived;
    volatile boolean SendReady;

    int32 *dataptr;

    reg_names Reg;
    int32 Address;
    reg_names DReg;
    ETIC_DECLARATIONS(EVe_ReadMemory);
};

#if !TPA

boolean
ev_ReadMemory(reg_names reg, int32 chcount, int32 * channels, int32 count, int32 *data,
              reg_names dreg, int32 address,
	          const ev_MinorId& minor_id = ev_MinorId::NIL,
	          char *source_file = NULL,
	          unsigned32 line_num = 0); 

#endif
#endif
