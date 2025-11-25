//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//*****************************************************************************



//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DsqControl.cpp
//
// AUTHOR:      
// DATE:        
//
// USAGE:       
//
// CONTENTS:
//              
//
// PRECONDITIONS:       
//              
//
// POSTCONDITIONS:      
//              
//
// PURPOSE:
//              
//
//**************************************************************************
#include "DsqControl.h"
#include "DsqBase.h"
#include "../../StepBusIo.h"
#include "../../Sequencer.h"

#define DDP_CLOCK_FREQ_DEFAULT (100*1e6)			//was  80 MHz

//**************************************************************************
//
// FUNCTION:    
//
// AUTHOR:      
// DATE:        
//
// PARAMETERS:
//              
//
// RETURN VALUE:
//              
//
// PRECONDITIONS:
//             
//
// POSTCONDITIONS:
//              
//
// PURPOSE:
//              
//
//**************************************************************************

//**************************************************************************
//
// FUNCTION:    Init
//
// PARAMETERS:	None
//              
//
// RETURN VALUE:	0 - success
//					1 - failure
//                        
//
// PURPOSE:		Initialize sequencer LVM
//              
//
//**************************************************************************

const int DSQControl::Init( void )
{
	// init all clock divisor
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_DDSRST, 0x00000001);    // Reset DDS
    WaituSec (10000);
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_DDSRST, 0x00000000);    // Reset DDS
    WaituSec (10000);

	SetMasterClock (DDP_INTERNAL_CLOCK, DDP_CLOCK_FREQ_DEFAULT);

	int j;
	for (j = 0; j < MAX_TIMING_SETS; j++) {
		SetT0Divisor (j, (DDP_T0_DEFAULT));
		SetC0Divisor (j, (DDP_C0_DEFAULT));
	}
	SetA0Divisor (DDP_A0_DEFAULT);
	SetA1Divisor (DDP_A1_DEFAULT);

	return 0;
}

// Clock Control

// Master Clock Programming

void DSQControl::SetMasterClock (const DDP_MASTER_CLOCK_SRC src, const double freq )
{
 unsigned short bits;
 unsigned short  w0;
 unsigned short  w1;
 unsigned short  w2;
 unsigned short  w3;
 unsigned short  w4;
 unsigned int   ddsTuningWord;
 double ddsFreq;
 double fres = 125e6;       // 125 MHx
 double twop32 = (65536.0 * 65536.0);

    // set-up the selected reference TBD 
    SeqStartRecording(NULL);
  
	if (src == DDP_EXTERNAL_CLOCK) {
		((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_MCLOCK_FILTSEL, DSQ_MCLOCK_DISABLE, DSQ_MCLOCK_ENABLE_MASK);
        ((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_CONTROL_2, DSQ_CONTROL_2_SLAVE_CLK_EXT, DSQ_CONTROL_2_SLAVE_CLK_MASK);
		((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_MCLOCK_FILTSEL, DSQ_MCLOCK_ENABLE, DSQ_MCLOCK_ENABLE_MASK);
    }
    else if (src == DDP_MASTER_SEQUENCER) {
		((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_MCLOCK_FILTSEL, DSQ_MCLOCK_DISABLE, DSQ_MCLOCK_ENABLE_MASK);
        ((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_CONTROL_2, DSQ_CONTROL_2_SLAVE_CLK_SEQ, DSQ_CONTROL_2_SLAVE_CLK_MASK);
		((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_MCLOCK_FILTSEL, DSQ_MCLOCK_ENABLE, DSQ_MCLOCK_ENABLE_MASK);
    }
	else if (src == DDP_DISABLE_CLOCK){
		((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_MCLOCK_FILTSEL, DSQ_MCLOCK_DISABLE, DSQ_MCLOCK_ENABLE_MASK);
	}
	else{

		((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_MCLOCK_FILTSEL, DSQ_MCLOCK_DISABLE, DSQ_MCLOCK_ENABLE_MASK);
		// set-up dividers
			
	    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_REFDIV, 2);
	    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_CLKDIV, 25);
	
	    // set-up the filter
	
	    if (freq < DSQ_MCLOCK_FREQ_F1)
			bits = DSQ_MCLOCK_FILTSEL_15MHZ;
		else if (freq < DSQ_MCLOCK_FREQ_F2)
			bits = DSQ_MCLOCK_FILTSEL_25MHZ;
		else
			bits = DSQ_MCLOCK_FILTSEL_40MHZ;
	
		((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_FILTSEL, bits);
	
	    // and lastly, set-up DDS
	    // set-up phase to 0
	    w0 = 0;
	 
	    // caluated the frequency: the frequency need to be stored onto 4 bites
	    //  words according with the following conversion formula:
	    // ddsTuningWord = (freq/125MHz) * (2**32)
	    ddsFreq = freq - 62.5e6;
	
	    ddsTuningWord = (unsigned int) ((ddsFreq / fres) *twop32);
	 
	    // get 4 bytes into 8 msb's 
	    w4 = (unsigned short) ((ddsTuningWord & 0x000000ff) );
	    w3 = (unsigned short) ((ddsTuningWord & 0x0000ff00) >> 8);
	    w2 = (unsigned short) ((ddsTuningWord & 0x00ff0000) >> 16);
	    w1 = (unsigned short) ((ddsTuningWord & 0xff000000) >> 24);

		((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_DDSUPDT, 0);    // Frequency Update
		((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_DDSWR, w0);     // Phase   Word 1
		((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_DDSWR, w1);     // Control Word 2
		((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_DDSWR, w2);     // Control Word 3
		((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_DDSWR, w3);     // Control Word 4
		((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_DDSWR, w4);     // Control Word 5

		((DSQBase *)GetBaseBoard())->SetReg (DSQ_MCLOCK_DDSUPDT, 0);    // Frequency Update
		WaituSec(200);
		
		((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_MCLOCK_FILTSEL, DSQ_MCLOCK_ENABLE, DSQ_MCLOCK_ENABLE_MASK);

        ShadowMasterClock(((DSQBase *)GetBaseBoard())->GetSlotNum(), src, freq);
	}
	
        SeqStartHandle(SeqEndRecording());	
        SeqFastWaitFor(0.04);	
}


void DSQControl::SetT0Divisor (int tsetNumber, unsigned short div)
{
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_KA_TSET, tsetNumber);
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_T0_DIVIDER, div);
	ShadowT0(((DSQBase*) GetBaseBoard())->GetSlotNum(), tsetNumber, div + 1);
}

unsigned short DSQControl::GetShadowT0Divisor (int tsetNumber)
{
    UINT div;
	GetShadowT0(((DSQBase*) GetBaseBoard())->GetSlotNum(), tsetNumber, &div);
    div--;
    return div;
} 
    
void DSQControl::SetC0Divisor (int tsetNumber, unsigned short div)
{
    if (div == 0) 
        return;
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_KA_TSET, tsetNumber);
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_C0_DIVIDER, div);
	ShadowC0(((DSQBase*) GetBaseBoard())->GetSlotNum(), tsetNumber, div + 1);
}


unsigned short DSQControl::GetShadowC0Divisor (int tsetNumber)
{
    UINT div;
	GetShadowC0(((DSQBase*) GetBaseBoard())->GetSlotNum(), tsetNumber, &div);
    div--;
    return div;
} 

void DSQControl::SetA0Divisor (unsigned short div)
{
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_A0_DIVIDER, div);
    ShadowA0Clock(((DSQBase *)GetBaseBoard())->GetSlotNum(), div + 1);
}


void DSQControl::SetA1Divisor (unsigned short div)
{
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_A1_DIVIDER, div);
    ShadowA1Clock(((DSQBase *)GetBaseBoard())->GetSlotNum(), div + 1);
}


// Sequencer Control Registers


void DSQControl::Control1 ( const unsigned short value )
{
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_CONTROL_1, value);
}

void DSQControl::Control1 ( const unsigned short value, const unsigned short mask )
{
	((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_CONTROL_1, value, mask);

}

const unsigned short DSQControl::Control1 ( void)
{
    return(((DSQBase *)GetBaseBoard())->GetReg (DSQ_CONTROL_1));

}

void DSQControl::Control2 ( const unsigned short value )
{
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_CONTROL_2, value);
}

void DSQControl::Control2 ( const unsigned short value, const unsigned short mask )
{
    ((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_CONTROL_2, value, mask);
}

const unsigned short DSQControl::Control2 ( void)
{
    return(((DSQBase *)GetBaseBoard())->GetReg (DSQ_CONTROL_2));

}


const unsigned short DSQControl::Status ( void)
{
    return(((DSQBase *)GetBaseBoard())->GetReg (DSQ_STATUS));
}


// Control Register 1 bit specific access


const DDP_HRAM_STORAGE_MODE DSQControl::GetStorageMode (void)
{
    unsigned short cmd;
    unsigned short mask = DSQ_CONTROL_1_HSTORE;
    DDP_HRAM_STORAGE_MODE ret;

    cmd =((DSQBase *)GetBaseBoard())->GetReg (DSQ_CONTROL_1) & mask;

    switch (cmd) {
    case 0:
        ret = DDP_HRAM_FIRST;
        break;
    case DSQ_CONTROL_1_HSTORE:
        ret = DDP_HRAM_LAST;
        break;
    }
    return ret;
}

    
const DDP_HRAM_DATA_MODE DSQControl::GetDataMode(void)
{
    unsigned short cmd;
    unsigned short mask = DSQ_CONTROL_1_HDATA;
    DDP_HRAM_DATA_MODE ret;

    cmd =((DSQBase *)GetBaseBoard())->GetReg (DSQ_CONTROL_1) & mask;

    switch (cmd) {
    case 0:
        ret = DDP_HRAM_STORE_VECTORS;
        break;
    case DSQ_CONTROL_1_HDATA:
        ret = DDP_HRAM_STORE_CYCLES;
        break;
    }
    return ret;
}


const DDP_HRAM_STORE_TYPE DSQControl::GetStoreType (void)
{
    unsigned short cmd;
    unsigned short mask = DSQ_CONTROL_1_HTYPE;
    DDP_HRAM_STORE_TYPE ret;

    cmd =((DSQBase *)GetBaseBoard())->GetReg (DSQ_CONTROL_1) & mask;

    switch (cmd) {
    case 0:
        ret = DDP_HRAM_STORE_ALL;
        break;
    case DSQ_CONTROL_1_HTYPE:
        ret = DDP_HRAM_STORE_FAIL;
        break;
    }
    return ret;
}

// 
// GetPhysicalAddress
//
// Input:
//      counter         current HRAM counter pointer
//      offset          offset from:
//          First   >0  beginning of HRAM
//          First   <0  end of recorded data
//          Last    >0  start of the last 32k
//          Last    <0  end of the last 32k
//

const int DSQControl::GetHRAMLocation (const int counter, const int offset)
{
    unsigned short control, status;
    int addr;

    control = Control1();
    status  = Status();

    if ((control & DSQ_CONTROL_1_HSTORE_LAST) && (status & DSQ_STATUS_HCNTRO)) {
        // stored last 32k and rollover detected
		addr = counter + offset;
    }
    else {
        // stored first 32k or no rollover
        if (offset >=0)
            addr = offset;
        else
            addr = counter + offset;
    }

    if (addr < 0) 
	    addr = DDP_HRAM_SIZE + addr;
	else if (addr > DDP_HRAM_SIZE)
		addr = addr - DDP_HRAM_SIZE;

    return addr;
}



///////////////////////////////////////////////////////////////////////////////////////////
// Clock control
///////////////////////////////////////////////////////////////////////////////////////////





// Control Register 2 bit specific access
//#0

//#1

//#6



//#7



//#11



//#15



//





BOOL DSQControl::IsBurstRunning(void)
{
	if (((DSQBase *)GetBaseBoard())->GetReg (DSQ_CONTROL_2) & 
        DSQ_CONTROL_2_DELAYED_ACTIVE)
		return true;
	else
		return false;
}

// Status register access




const unsigned int  DSQControl::GetFailCount  (void)
{ 
    unsigned short lo = ((DSQBase *)GetBaseBoard())->GetReg (DSQ_FAIL_COUNT_LO);
    unsigned short hi = ((DSQBase *)GetBaseBoard())->GetReg (DSQ_FAIL_COUNT_HI);

    unsigned int total = ((unsigned int)hi << 16) | (unsigned int)lo;

    return (total);
}








