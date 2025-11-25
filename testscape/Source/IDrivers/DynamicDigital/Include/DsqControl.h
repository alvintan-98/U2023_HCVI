//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DSQ_CONTROL_H
#define DSQ_CONTROL_H


#include "CBoard.h"
#include "DdpCommon.h"

#undef Status

class DDPDLL_API DSQControl: public BaseReference
{
public:

	typedef union {
		unsigned short Value;
		struct {
			unsigned RunMode		:1;
			unsigned KAMode			:1;
			unsigned IdleMode		:1; 			
			unsigned KAEn			:1; 			
			unsigned BrkEn			:1;
			unsigned BrkRes			:1;			
			unsigned StoFail		:1;	
			unsigned SingleStep		:1;			
			unsigned HTrig			:2;
			unsigned HStore			:1;
			unsigned HData			:1;
			unsigned HType			:1;
			unsigned A0Sync			:1;
			unsigned A1Sync			:1;
			unsigned SeqMstr		:1;
		} Mode;
	} ControlReg1;

	typedef union {
		unsigned short Value;
		struct {
            		unsigned SeqIndep		:1;
			unsigned SeqMS			:1;
			unsigned CPUSyncT0		:1; 			
			unsigned DupPipeSel		:4; 			
		} Mode;
	} ControlReg2;

	typedef union {
		unsigned short Value;
		struct {
            		unsigned Run			:1;
			unsigned KA			:1;
			unsigned Idle			:1; 			
			unsigned AnyFail		:1; 			
			unsigned HCntRo			:1; 			
			unsigned BrkDet			:1; 			
			unsigned PSPOVL			:1; 			
			unsigned PSPUNF			:1; 			
			unsigned LSPOVF			:1; 			
			unsigned PSPNE			:1; 			
			unsigned LSPNE			:1; 			
			unsigned S1Flag			:1; 			
			unsigned S2Flag			:1; 			
			unsigned C1CNDX			:1; 			
			unsigned C2CNDX			:1; 			
		} Mode;
	} StatusReg;

	const int Init(void);

// Sequencer Control

	void Control1( const unsigned short val);
	void Control1( const unsigned short val, const unsigned short mask);
	const unsigned short Control1( void );

	void Control2( const unsigned short val);
	void Control2( const unsigned short val, const unsigned short mask);
	const unsigned short Control2( void );

	//void Status( const unsigned short val, const unsigned short mask);
	const unsigned short Status( void );

// Control Register 1 bit specific access


    const DDP_HRAM_STORAGE_MODE GetStorageMode (void);    

    const DDP_HRAM_DATA_MODE GetDataMode(void);    

    const DDP_HRAM_STORE_TYPE  GetStoreType (void);    
    const int GetHRAMLocation (const int counter, const int offset);

// clocks section



// Control Register 2 bit specific access




	




	BOOL IsBurstRunning(void);

// Status register access



// Execution Control Registers


    const unsigned int  GetFailCount  (void);



// Clock control

    void SetMasterClock (const DDP_MASTER_CLOCK_SRC src, const double frequency );
	void GetShadowedMasterClock (DDP_MASTER_CLOCK_SRC& src, double& frequency );
	

    void SetT0Divisor (const int tsetNumber, const unsigned short div);
	unsigned short GetShadowT0Divisor (int tsetNumber);

    void SetC0Divisor (const int tsetNumber, const unsigned short div);
	unsigned short GetShadowC0Divisor (int tsetNumber);

    void SetA0Divisor (const unsigned short div);
	unsigned short GetShadowA0Divisor (void);

    void SetA1Divisor (const unsigned short div);
	unsigned short GetShadowA1Divisor (void);
};

#endif //DSQ_CONTROL_H

