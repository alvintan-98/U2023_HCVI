//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DSQ_SVM_H
#define DSQ_SVM_H

#include "CMemory.h"
#include "DdpCommon.h"

#define DSQ_SVM_WIDTH	4
	
// Mcode Memory


// opcode definition

#define MRAM_JMP		0x00
#define MRAM_CJMP		0x00
#define MRAM_JSR		0x20
#define MRAM_CJSR		0x20
#define MRAM_RTN		0x40
#define MRAM_CRTN		0x40
#define MRAM_NOP		0x60
#define MRAM_CWAIT		0x60
#define MRAM_LHRC		0xA0
#define MRAM_LHLMA		0xA1
#define MRAM_LLLMA		0xA2
#define MRAM_LLSMA		0xC1
#define MRAM_LHSMA		0xC2
#define MRAM_SRCL		0xE0
#define MRAM_SRCS		0xE1
#define MRAM_LCNT		0xE2
#define MRAM_ENDL		0xE3
#define MRAM_REP		0xE4
#define MRAM_LOPR		0xE5
#define MRAM_RCODE		0xE6
#define MRAM_KA			0xEF
#define MRAM_HALT		0xFF
#define MRAM_JMPI		0x81
#define MRAM_JSRI		0x80

#define MRAM_EXT        0x00  // just to have it defined


// define condition codes

#define MRAM_TRUE		0x00
#define MRAM_AF			0x01
#define MRAM_C1			0x02
#define MRAM_C2			0x03
#define MRAM_DM			0x04
#define MRAM_MS			0x05
#define MRAM_WG			0x06
#define MRAM_SM			0x07
#define MRAM_PF			0x08
#define MRAM_SDM		0x09

#define MRAM_COND_INVERT	0x80

typedef struct {
	union {
		unsigned short Value;
		unsigned short Operand;
	} DataL;
	union {
		unsigned short Value;
//		struct {
//			unsigned Cond		:5;
//			unsigned Opcode		:3;
//		}Instr;	
	} DataH;
} McodeWord;

// Flag Memory
/*
#define DDP_SVM_TSET		0x000F
#define DDP_SVM_MASK		0x0010
#define DDP_SVM_BREAK		0x0020
#define DDP_SVM_MATCH		0x0040
#define DDP_SVM_TMUARM		0x0080
#define DDP_SVM_A0SYNC		0x0100
#define DDP_SVM_A1SYNC		0x0200
#define DDP_SVM_S1SYNC		0x0400
#define DDP_SVM_S2SYNC		0x0800
#define DDP_SVM_DIGSYNC		0x1000
#define DDP_SVM_WGSYNC		0x2000
#define DDP_SVM_SCOPESYNC	0x4000
#define DDP_SVM_SEQSYNCT0	0x8000
*/

typedef	union {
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
		} Flags;
	} FWordDataL;

/*
#define DDP_SVM_SEQMSTR	0x0001
#define DDP_SVM_SBSYNC	0x0002
*/

typedef	union {
		unsigned short Value;
		struct {
			unsigned SeqMstr	:1;
			unsigned SBSync		:1;
		} Flags;
	} FWordDataH;

typedef struct {
    FWordDataL DataL;
    FWordDataH DataH;
 } FlagWord;


typedef struct {
    unsigned int addr;
    unsigned char opcode;
    unsigned short value;
} DsqPatchInstr;

typedef struct {
    McodeWord   mcode;
    FlagWord    flags;
} DSQSVMWord;


class DDPDLL_API DSQSVM : public CMemory
{

public:
	DSQSVM ();

	const int Init(void);
	const register_t GetWidth () {return (DSQ_SVM_WIDTH); }; 

    // low level register access
   
    void SetCR (const unsigned short address);

    virtual void address ( address_t address );
    virtual const address_t address ( void );

    void GetWord(const unsigned int addr, McodeWord *mcodeWord, FlagWord *flagWord);
    void SetFRAMLO (const unsigned short addr, const unsigned short val);
    const unsigned short GetFRAMLO (const unsigned short addr);
    void SetFRAMHI (const unsigned short addr, const unsigned short val);
    const unsigned short GetFRAMHI (const unsigned short addr);
   	void ModTset ( const unsigned short addr, const int tsetNumber);
    void ModFlag ( const unsigned short addr, const DDP_CONTROL_FLAG flag,
                        const unsigned short val);
	void ModMcodeWord (
		const unsigned int addr,
		const int opCode,
		const int condArg,
		const unsigned int offset);

    const int  Load   ( address_t addr, int count) 
        {return (Load(addr,count, (register_t *)&mem[addr*DSQ_SVM_WIDTH]));};
	const int Load   ( address_t addr, int count, register_t data[] );
	const int UnLoad ( address_t addr, int count, register_t data[] );
	const short GetWidth ( void ) const {return DSQ_SVM_WIDTH;};

//	McodeWord mcode[DDP_SVM_SIZE];
//	FlagWord  flags[DDP_SVM_SIZE];

//    DSQSVMWord      mem[DDP_SVM_SIZE];
    unsigned short  mem[DDP_SVM_SIZE*DSQ_SVM_WIDTH];

protected:


};

#endif // DSQ_SVM_H

