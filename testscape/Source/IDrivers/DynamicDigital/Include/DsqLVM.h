//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DSQ_LVM_H
#define DSQ_LVM_H


#include "CMemory.h"
#include "DdpCommon.h"

#define DSQ_LVM_WIDTH	2


typedef union {
		unsigned short Value;
		struct {
			unsigned Tset		:4;
			unsigned Mask		:1;
			unsigned Break		:1;
			unsigned Match		:1;
			unsigned TmuArm		:1;
			unsigned A0Sync		:1;
			unsigned A1Sync		:1;
			unsigned S1Sync		:1;
			unsigned S2Sync		:1;
			unsigned DigSync	:1;
			unsigned WGSync		:1;
			unsigned ScopeSync	:1;
			unsigned SeqSyncT0	:1;
		} LVMFlags;
	} LVMDataH;


class DDPDLL_API DSQLVM : public CMemory
{
// Flag Memory

typedef struct {
    	LVMDataH DataH;
	union {
        unsigned short RepeatCount;
		unsigned short Value;
	} DataL;
} SeqLVMWord;

public:
    DSQLVM ();

	const int Init(void);
	const int Reset(void);
	
	const register_t GetWidth () {return (DSQ_LVM_WIDTH); }; 

	// low level register access

    virtual void address ( address_t address ) {SetAddress (address); }
    virtual const address_t address ( void ) {return CMemory::address();}


//	const address_t address ( void );
    void SetWord (const unsigned int addr, 
        const unsigned short flagWord, const unsigned short repCount);

    void GetWord(const unsigned int addr,
        unsigned short *flagWord, unsigned short *repCount);

    void SetAddress (const address_t addr) ;

   	void ModTset ( const unsigned int addr, const int tsetNumber);
    void ModFlag ( const unsigned int addr, const DDP_CONTROL_FLAG flag,
                        const unsigned short val);

   	void ModWord (const unsigned int addr, 
        const unsigned short flagWord, const unsigned short repCount);

	const int Load   ( address_t addr, int count, register_t data[] );
	const int UnLoad ( address_t addr, int count, register_t data[] );
	const short GetWidth ( void ) const {return DSQ_LVM_WIDTH;};

//    SeqLVMWord mem[DDP_LVM_BUF_SIZE];
    unsigned short mem[DDP_LVM_BUF_SIZE * DSQ_LVM_WIDTH];
};

#endif //DSQ_LVM_H

