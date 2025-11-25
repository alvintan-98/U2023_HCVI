// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//

#ifndef EVE_BLOCKRW_HXX
#define EVE_BLOCKRW_HXX

//
//	Services provided for EVe_BlockRW ETIC should be accessed through the 
//	wrapper object provided, evReadWriteBuffer and evFillBuffer.
//
// 	evReadWriteBuffer is a generic object to create a block of read/write
//		that can be executed as an object over and over again.
//
//	evFillBuffer is a block write type of function where the writes are queued 
//		up and send to the tester.
//


#include <etic/BaseEtic.hxx>


class evBlockRWData {
    public:
	enum RW_type {
		READ_INT 	= 0x0001,
		READ_FLOAT 	= 0x0002,
		WRITE_INT	= 0x0003,
		WRITE_FLOAT	= 0x0004,
		WRITE_MULTI_INT	= 0x0005,
		WRITE_MULTI_FLOAT	= 0x0006,
		VARY_PIN	= 0x0100,		// Pin argument is a pointer
		VARY_VAL	= 0x1000,		// Value argument is a pointer, by default read routines have pointers for value
		ILLEGALVAL	= 0x0000
	};

	RW_type	Type;
	reg_names Reg;
	uintptr_t 	Pin;
	uintptr_t  	Value[ev_MaxSite+1];
	int32  	Range[ev_MaxSite+1];

	evBlockRWData();
	evBlockRWData(RW_type type, reg_names reg, unsigned int pin, unsigned int value);
	~evBlockRWData();
	evBlockRWData(const evBlockRWData &from);
	void SetVal(RW_type type, reg_names reg, unsigned int pin, unsigned int value);
	void SetVal(RW_type type, reg_names reg, unsigned int pin, ev_multi_float &value);
	void DownLoad(const evBlockRWData &from);		// Load the record with translation of RW_type

};

class EVe_BlockRW
  : public EVe_BaseEtic
{
  public:
    EVe_BlockRW( int32 count, evBlockRWData *data,
	const ev_MinorId& minor_id,
	char *source_file, unsigned32 line);
    const char *ActionStr() const;
#if !TPA
    static void *operator new (size_t size, int count);
    static void *operator new (size_t size);
#endif
    virtual void FormatBreakBefore(char *, int) const;
    virtual boolean ParamCheck() const;
    virtual void CallBackFunc() const;
	evBlockRWData *Data;
	unsigned int DataOffset;
	boolean Sync;
  private:
	int32 Count;
	ETIC_DECLARATIONS(EVe_BlockRW);
#if !TPA
    //To remove warning EVe_BlockRW::operator new hides the function static EVe_BaseEtic::operator new(unsigned, void*)
    static void* operator new(size_t, void *);
  //To remove warning EVe_BlockRW::operator new hides the function static EVe_BaseEtic::operator new(unsigned, unsigned, void*).
    static void* operator new(size_t, size_t, void*);
#endif
};

#if !TPA
void ev_BlockRW( int32 count, evBlockRWData *data, const ev_MinorId& minor_id = ev_MinorId::NIL, char *source_file = NULL, unsigned32 line_num = 0);

// ======================== C++ class to help user fill out and use this class ==========================
// ===== To use the above etic, just new an evReadWriteBuffer and call the Read/Write methods ===========

class evReadWriteBuffer
{
	protected:
		evBlockRWData *Blk;
		int Count;
		int BlockSize;
		
	public:
		evReadWriteBuffer(int blocksize = 1024);
		~evReadWriteBuffer();
		void Clear(); 		// Reset the pointer to 0
		void Execute();		// Execute the buffer
};

class evAutoReadWriteBuffer : public evReadWriteBuffer
{
	public:
		evAutoReadWriteBuffer ();
		~evAutoReadWriteBuffer();

		void Write(reg_names reg, int pin, int value);

		void Write(reg_names reg, int pin, float value);
		void Write(reg_names reg, int pin, ev_multi_float &value);

	private:
		static int MAX_BLOCK_SIZE;
		void GrowBuffer();
};

class evFillBuffer
{
    private:
        evBlockRWData *Blk;
        int Count;
        int BlockSize;
    public:
        evFillBuffer(int blocksize = 1000);
        ~evFillBuffer();
        void Flush();
};


#endif	// !TPA
#endif
