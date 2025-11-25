//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//*****************************************************************************

//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DsqTMU.cpp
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
#include "DsqSys.h"
#include <sys/timeb.h>

#include "../../StepBusIo.h"
#include "../../Dpc/DpcIDriver.h"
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

DSQTMU::DSQTMU ()
{
}

//**************************************************************************
//
// FUNCTION: DSQTMUReset   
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
// PURPOSE:	Toggle Reset Bit in Board Control Register
//              
//
//**************************************************************************

void DSQTMU::DSQTMUReset ( void )
{
	((DSQBase *)GetBaseBoard())->SetReg (DSQ_TMU_BRD_CNTL, DSQ_TMU_ID_SW_RST);
	WaituSec (1000);
	((DSQBase *)GetBaseBoard())->SetReg (DSQ_TMU_BRD_CNTL, 0);
	ShadowTMUError(((DSQBase *)GetBaseBoard())->GetSlotNum(), DDP_TMU_NO_RESULTS);
}

//**************************************************************************
//
// FUNCTION: DSQTMUTDCReset   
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
// PURPOSE:	Toggle Reset Bit in Board Control Register
//              
//
//**************************************************************************

void DSQTMU::DSQTMUTDCReset ( void )
{
	((DSQBase *)GetBaseBoard())->SetReg (DSQ_TMUGP1_INIT, DSQ_TMU_TDC_SW_RST);
}

//**************************************************************************
//
// FUNCTION: DSQTMUModeClear ( char mode )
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
// PURPOSE:	Toggle Reset Bit in Board Control Register
//              
//
//**************************************************************************

void DSQTMU::DSQTMUModeClear ( DDP_TMU_MODE mode )
{
	switch (mode) {
	case 0:                                                      // Generate a pulse that resets the frequency counter
		((DSQBase *)GetBaseBoard())->SetReg (DSQ_TMU_FREQ_CNTL, DSQ_TMU_FREQ_RST_PULSE);
		break;
	case 1:                                                      // Reset TMU but do not reset the control register.
		((DSQBase *)GetBaseBoard())->SetReg (DSQ_TMU_CNTL, DSQ_TMU_SW_RST);
		break;
	case 3:                                                      // Reset the Hold Off but do not reset the control register.
        ((DSQBase *)GetBaseBoard())->SetReg (DSQ_TMU_HOLD_OFF_CNTL,DSQ_TMU_HOLD_OFF_RST );
		break;
	default:
		break;
	}

	ShadowTMUMode(((DSQBase *)GetBaseBoard())->GetSlotNum(), DDP_TMU_FREQUENCY, DDP_TMU_DIV1);
}
//**************************************************************************
//
// FUNCTION: DSQTMUInit ( void )   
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

void DSQTMU::DSQTMUInit ( void )
{
	ShadowTMUError(((DSQBase *)GetBaseBoard())->GetSlotNum(), DDP_TMU_NO_RESULTS);
	TMUSetRange ( DDP_TMU_3P2US );
    DSQMUXSelect( 0x0001 );
}


//**************************************************************************
//
// FUNCTION: TMUSetMode ( char mode )   
//
// AUTHOR:      
// DATE:        
//
// PARAMETERS:	mode > 0 - Time measurement, 0 - Frequency
//              prescaler: 001 - DIV_1
//                         001 - DIV_2
//                         010 - DIV_4
//                         011 - DIV_8
//                         100 - DIV_16
//                         101 - DIV_32
//                         110 - (10 MHz reference)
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

BOOL DSQTMU::TMUSetMode ( DDP_TMU_MODE mode, DDP_TMU_PRESCALER prescaler )
{

 ShadowTMUMode(((DSQBase *)GetBaseBoard())->GetSlotNum(), mode, prescaler);

 unsigned short data = 0;

    switch (mode) {
    case 1:
    case 2:
    case 3:
    case 4:
       ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMU_FREQ_CNTL, DSQ_TMU_FREQ_CNT_DISABLE ); //Disable Freq Counter
       break;
    case 0:
       data = prescaler | DSQ_TMU_FREQ_CNT_EN;
       ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMU_FREQ_CNTL, data );
       break;
    }
    return true;
}

//**************************************************************************
//
// FUNCTION: TMUSetRange ( char range )   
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

BOOL DSQTMU::TMUSetRange ( DDP_TMU_RANGES range )
{

 ShadowTMURange (((DSQBase *)GetBaseBoard())->GetSlotNum(), range);

 unsigned short t_short[8];
 char i=0;

    for (i=0;i<8;i++)
		t_short[i] = 0x0000;

	switch (range) {
	case 0:						// Measuring Time Range 1, using ACAM 3.2 us range.
      t_short[0] = DSQ_TMUGP1_CALIBRATE | DSQ_TMUGP1_EN_CAL_AUTO;  // DSQ_TMUGP1_CNTL_0 0x0048
      t_short[1] = DSQ_TMUGP1_HIGH_RES | DSQ_TMUGP1_HIGH_RES_3 | DSQ_TMUGP1_HIGH_RES_2 | DSQ_TMUGP1_HIGH_RES_0;  // DSQ_TMUGP1_CNTL_1=0x004D
      t_short[2] = DSQ_TMUGP1_HIT1_IN0;     // DSQ_TMUGP1_CNTL_2=0x0001
      t_short[3] = DSQ_TMUGP1_MSB_PLL;      // DSQ_TMUGP1_CNTL_3=0x0080
      t_short[4] = DSQ_TMUGP1_SEL_CLK_TDC_2;// DSQ_TMUGP1_CNTL_4=0x0080
      t_short[5] = DSQ_TMUGP1_RLC_NR_2;     // DSQ_TMUGP1_CNTL_5=0x0080
      t_short[6] = DSQ_TMUGP1_SPEED_1;      // DSQ_TMUGP1_CNTL_6=0x0002
      t_short[7] = DSQ_TMUGP1_EN_HIT1_0;    // DSQ_TMUGP1_CNTL_7=0x0001
      break;
	case 1:                 // Measuring Time Range 2, using ACAM 6.5 ms range.
      t_short[0] = DSQ_TMUGP1_CALIBRATE | DSQ_TMUGP1_MESSB2 | DSQ_TMUGP1_EN_CAL_AUTO;  // 0x0058
      t_short[1] = DSQ_TMUGP1_HIGH_RES | DSQ_TMUGP1_HIGH_RES_3 | DSQ_TMUGP1_HIGH_RES_2 | DSQ_TMUGP1_HIGH_RES_0;// 0x004D
      t_short[2] = DSQ_TMUGP1_HIT2_IN1 | DSQ_TMUGP1_HIT1_IN0;  // 0x0021
      t_short[3] = DSQ_TMUGP1_MSB_PLL;                         // 0x0080
      t_short[4] = DSQ_TMU_NULL;                               // 0x0000
      t_short[5] = DSQ_TMUGP1_RLC_NR_2;                        // 0x0080
      t_short[6] = DSQ_TMUGP1_SPEED_1;                         // 0x0002
      t_short[7] = DSQ_TMUGP1_EN_HIT1_1;                       // 0x0002
      break;
	case 2:                 // Measuring Time Range 3, using ACAM 100 ms range.
	  t_short[0] = DSQ_TMUGP1_CALIBRATE | DSQ_TMUGP1_MESSB2 | DSQ_TMUGP1_EN_CAL_AUTO;// 0x0058
      t_short[1] = DSQ_TMUGP1_HIGH_RES | DSQ_TMUGP1_HIGH_RES_3 | DSQ_TMUGP1_HIGH_RES_2 | DSQ_TMUGP1_HIGH_RES_0;//  0x004D
      t_short[2] = DSQ_TMUGP1_HIT2_IN1 | DSQ_TMUGP1_HIT1_IN0;    // 0x0021
      t_short[3] = DSQ_TMUGP1_MSB_PLL;                           // 0x0080
      t_short[4] = DSQ_TMUGP1_SEL_CLK_TDC_2;                     // 0x0080
      t_short[5] = DSQ_TMUGP1_RLC_NR_2;                          // 0x0080
      t_short[6] = DSQ_TMUGP1_SPEED_1;                           // 0x0002
      t_short[7] = DSQ_TMUGP1_EN_HIT1_1;                         // 0x0002
	  break;
  }
    if ((range == 0) ||(range == 1) || (range == 2)){
       ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMUGP1_CNTL_0, t_short[0] );   
       ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMUGP1_CNTL_1, t_short[1] );
       ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMUGP1_CNTL_2, t_short[2] );
       ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMUGP1_CNTL_3, t_short[3] );
       ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMUGP1_CNTL_4, t_short[4] );
       ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMUGP1_CNTL_5, t_short[5] );
       ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMUGP1_CNTL_6, t_short[6] );
       ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMUGP1_CNTL_7, t_short[7] );
    }
    else if (range == 3) {
       ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMU_CNTL, 0x0000 );  //Disable TMU
	   ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMU_CNTL, 0x0002 );  //Reset TMU
	   ((DSQBase *)GetBaseBoard())->SetReg ( DSQ_TMU_CNTL, 0x0001 );  //Enable TMU
    }
	return true;
}

//**************************************************************************
//
// FUNCTION: TMUSetPrescaler ( unsigned short prescaler_hi,low )
//
// AUTHOR:      
// DATE:        
//
// PARAMETERS:	           prescaler value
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

BOOL DSQTMU::TMUSetFreqCount ( const unsigned short count_hi, const unsigned short count_low )
{

    ((DSQBase *)GetBaseBoard())->SetReg( DSQ_TMU_FREQ_DIV_HI, count_hi );
    ((DSQBase *)GetBaseBoard())->SetReg( DSQ_TMU_FREQ_DIV_LO, count_low );

    return true;
}

//**************************************************************************
//
// FUNCTION: DSQMUXSelect ( unsigned short select )   
//
// AUTHOR:      
// DATE:        
//
// PARAMETERS:	select - Value to program the DSQ MUX Select register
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

BOOL DSQTMU::DSQMUXSelect ( unsigned short select )
{
 unsigned short    readback;

	((DSQBase *)GetBaseBoard())->SetReg( DSQ_TMU_MUX_SELECT,select );
	readback = ((DSQBase *)GetBaseBoard())->GetReg( DSQ_TMU_MUX_SELECT );
	ShadowTMUMUXSelect (((DSQBase *)GetBaseBoard())->GetSlotNum(), select);
	if ( readback != select)
		return false;
	return true;
}

//**************************************************************************
//
// FUNCTION: DSQGetMUXSelect ( unsigned short * select )
//
// AUTHOR:      
// DATE:        
//
// PARAMETERS:	select - return value of DSQ MUX Select Register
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

BOOL DSQTMU::DSQGetMUXSelect ( unsigned short *select )
{
 unsigned short    readback;

	readback = ((DSQBase *)GetBaseBoard())->GetReg( DSQ_TMU_MUX_SELECT );
	*select = readback;
	return true;
}

//**************************************************************************
//
// FUNCTION: DSQHOLDOFFSet ( unsigned short set_def,unsigned short set_lo,unsigned short set_hi )
//
// AUTHOR:      
// DATE:        
//
// PARAMETERS:	- Hold Off Value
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

BOOL DSQTMU::DSQHOLDOFFSet ( unsigned short set_def, const double holdOffTime)
{
  double			holdOffTime0=0,holdOffTime1=0;
  unsigned short    readback;

	ShadowTMUHOLDOFF (((DSQBase *)GetBaseBoard())->GetSlotNum(), set_def, holdOffTime);

	holdOffTime1 = floor (holdOffTime / (double) 0xFFFF);          // set_hi
	holdOffTime0 = holdOffTime - (holdOffTime1*(double)0xFFFF);    // set_lo

	((DSQBase *)GetBaseBoard())->SetReg( DSQ_TMU_HOLD_OFF_CNTL,set_def );    // Default=0->Disabled
	readback = ((DSQBase *)GetBaseBoard())->GetReg( DSQ_TMU_HOLD_OFF_CNTL );

	if ( readback != set_def)
		return false;
	((DSQBase *)GetBaseBoard())->SetReg( DSQ_TMU_STOP1_HOLD_OFF_TIME_LO, (unsigned short)holdOffTime0 );    //HoldOff Time Low Word
	readback = ((DSQBase *)GetBaseBoard())->GetReg( DSQ_TMU_STOP1_HOLD_OFF_TIME_LO );
	if ( readback != (unsigned short)holdOffTime0)
		return false;
	((DSQBase *)GetBaseBoard())->SetReg( DSQ_TMU_STOP1_HOLD_OFF_TIME_HI, (unsigned short)holdOffTime1 );    //HoldOff Time High Word
	readback = ((DSQBase *)GetBaseBoard())->GetReg( DSQ_TMU_STOP1_HOLD_OFF_TIME_HI );
	if ( readback != (unsigned short)holdOffTime1)
		return false;
	return true;
}


//**************************************************************************
//
// FUNCTION:    DSQTmuEnableArm ( void )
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

void DSQTMU::DSQTmuEnableArm ( DDP_TMU_ARM_SRC armSrc )
{
	((DSQBase *)GetBaseBoard())->SetReg( DSQ_TMUGP1_INIT, DPC_TMU_ACAM_START );	// Prepare GP1 chip
	if (armSrc == DDP_TMU_PROG_ARM)
		((DSQBase *)GetBaseBoard())->SetReg( DSQ_TMU_BRD_CNTL, DSQ_TRU_ARM_START_EN);		// ARM and Start Measurement
	else
		((DSQBase *)GetBaseBoard())->SetReg( DSQ_SBI_TMU_CTRL, DPC_TMU_ENABLE_ARM);		// Enable Hardware and Pattern ARM
}

//**************************************************************************
//
// FUNCTION:    DSQTMUSetArmChannel ( DDP_TMU_COMP comp, DDP_TMU_SLOPE slope, 
//                                    DpcSys * dpc, short chanNum )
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

BOOL DSQTMU::DSQTMUSetArmChannel ( DDP_TMU_COMP comp, 
                                DDP_TMU_SLOPE slope, 
                                DpcSys * dpc,
                                short chanNum,
								const BOOL busConnect
)
{

 unsigned short  ctrcode = 0;
 unsigned short  start = 0;

	if (busConnect) {
		DSQGetMUXSelect (&ctrcode);
		ctrcode &= DSQ_TMU_START_NONINVERT;
		DSQMUXSelect ( ctrcode );
		return TRUE;
	}
	// Program DPC
    DSQTMUReset();
    start = chanNum;          // Select the Channel to be used for ARM
    switch (comp) {
    case DDP_TMU_COMP_LOW:
        start = ((chanNum) * 2) + 1;
        break;
    case DDP_TMU_COMP_HIGH:
        start = ((chanNum) * 2);
        break;
    default:
        break;
    }
    dpc->PEControl()->SetTMUStartSelect (start);   // Set SELECT mux on DPC
    dpc->PEControl()->SetTMUStartEnable ( DPC_TMU_ENABLE_ARM );
	// Reset and Program DSQ MUX
    ctrcode = 0;
    switch (slope) {
    case DDP_TMU_RISING:
		if (comp == DDP_TMU_COMP_HIGH)		// Rising edge and High Cmp = NO INVERSION
			ctrcode = 0x0000;     // Digital Start, Digital Stop1 and Stop2, START, STOP1 and STOP2 signals Not Inverted
				                  // Inverting means that the TMU's will operate on the negative edges of the signals.
		else
			ctrcode |= 8;					// Rising Edge and Low Cmp = INVERSION
        break;
    case DDP_TMU_FALLING:
		if (comp == DDP_TMU_COMP_HIGH)		// Falling edge and High Cmp = INVERSION
			ctrcode |= 0x0008;    // Digital Start, Digital Stop1 and Stop2, invert the START signal, 
				                  // STOP1 and STOP2 signals Not Inverted
		else
			ctrcode = 0x0000;				// Falling edge and Low Cmp = NO INVERSION
        break;
    default:
        break;
    }
    DSQMUXSelect ( ctrcode );

    return true;
}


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

BOOL DSQTMU::TMUSetFalling (
        DDP_TMU_ARM_SRC armSrc,             // TMU trigger
        short			chanNum,
        double          expectValue,    // expected measure result
        DpcSys          * dpc,
        const BOOL      calFlag
    )
{
 unsigned short  ctrcode = 0;
 DDP_TMU_RANGES  locrange = DDP_TMU_3P2US;
 unsigned short  start = 0, stop1 = 0, stop2 = 0;
 double          measureTime = 0.00;
 double          t_delay1,t_delay3,t_delay5;

    measureTime = expectValue/1e-6;
	start = 0;
    if (armSrc == DDP_TMU_CHANNEL_ARM) {
		if (dpc->PEControl()->GetTMUStartEnable()) {	// Is this board the source for ARM?
			start = dpc->BaseBoard()->GetReg(DPC_TMU_SELECT);
			start &= 0x001F;
		}
	}
    // Connect the desired pins to TMU
    stop1 = ((chanNum) * 2);                       // START - High Comp.
    stop2 = ((chanNum) * 2) + 1;                   // STOP  - Low Comp.
    stop1 = (stop1 << 5);
    stop2 = (stop2 << 10);
    ctrcode = (start | stop1 | stop2);
    dpc->PEControl()->SetTMUStartSelect ( ctrcode );   // Set SELECT mux on DPC
	ctrcode = 0;
	if (armSrc == DDP_TMU_CHANNEL_ARM) {
		if (dpc->PEControl()->GetTMUStartEnable())		// Is this board the source for ARM?
			ctrcode |= DPC_TMU_ENABLE_ARM;
	}
	ctrcode |= (DPC_TMU_ENABLE_START + DPC_TMU_ENABLE_STOP);
    dpc->PEControl()->SetTMUStartEnable ( ctrcode );
    // Reset and Program TMU
	ctrcode = 0;
    DSQTMUReset();
    DSQGetMUXSelect ( &start );
    start &= DSQ_TMU_ARM_INVERT;  // Check ARM Inversion
    switch (armSrc) {
    case DDP_TMU_PROG_ARM:            // CPU Start,digital signals,stop1 invert,stop2 No invert
         ctrcode = DSQ_TMU_PROG_ARM + DSQ_TMU_START_INVERT;
        break;
    case DDP_TMU_PATTERN_ARM:         // Dig. Start,digital signals,stop1 invert,stop2 No invert
    case DDP_TMU_CHANNEL_ARM:
        ctrcode = DSQ_TMU_START_INVERT;
       break;
    default:
        break;
    }
    ctrcode |= start;
    DSQMUXSelect ( ctrcode );    // CPU Write Arms TMU
    if ((measureTime > 0) && (measureTime <= DSQ_TMU_RANGE_MIN))
        locrange = DDP_TMU_3P2US;                //3.2us range using ACAM
    else if ((measureTime > DSQ_TMU_RANGE_MIN) && (measureTime <= DSQ_TMU_RANGE_6_5_MS))
        locrange = DDP_TMU_6P5MS;                //6.5ms range using ACAM
    else if ((measureTime > DSQ_TMU_RANGE_6_5_MS) && (measureTime <= DSQ_TMU_RANGE_100_MS))
        locrange = DDP_TMU_100MS;                //100ms range using ACAM
    else if ((measureTime > DSQ_TMU_RANGE_100_MS) && (measureTime <= DSQ_TMU_RANGE_429_S))
        locrange = DDP_TMU_429S;                 //429s range using FPGA
    else
        locrange = DDP_TMU_3P2US;
    TMUSetRange ( locrange );
	DSQHOLDOFFSet ( 0,0.0);
    // Mode
    TMUSetMode ( DDP_TMU_FALLING_SLOPE, DDP_TMU_DIV1 );
    if (calFlag) {
        UINT slot = dpc->BaseBoard ()->GetSlotNum();;
        // START
        t_delay3 = GetTmuDelayCal(slot, chanNum, DDP_HI_STOP_DELAY);
        // STOP
        t_delay5 = GetTmuDelayCal(slot, chanNum, DDP_LO_START_DELAY);
        t_delay1 = GetTmuBaseDelayCal(slot, DDP_HI_START_DELAY);//calData->CmpHIRiseStart;    // Always
		cal_fudge_factor[2] = t_delay3 + t_delay5 - t_delay1;
	}
    else
		cal_fudge_factor[2] = 20*1e-9;
	
	DSQTmuEnableArm (armSrc);

	return true;
}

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

BOOL DSQTMU::TMUSetFrequency (
        DpcSys      * dpc,
        short       chanNum,
        DDP_TMU_ARM_SRC armSrc,         // TMU arm source
        DDP_TMU_SLOPE  slope,          // START edge
        double      gateTime,       // Seconds
        DDP_TMU_COMP   comp,           // comparator
        double      expectFreq,     // expected freq, Hz
        const BOOL  calFlag,
		const BOOL busConnect
    )
{
 char            locprescaler=0;
 unsigned short  ctrcode=0;
 DDP_TMU_RANGES locrange = DDP_TMU_3P2US;
 unsigned short  start=0, stop1=0, stop2=0, count_hi_word=0,count_lo_word=0;
 double          locGateTime = gateTime*1e6;     // Convert seconds to uSeconds
 double          locExpFreq = expectFreq*1e-6;   // Convert Hz to MHz
 double          cycles=0;

	// Set SELECT mux on DPC or use Positive Edge from the TMU Bus
	start = 0;
	if (busConnect == FALSE) {
		if (armSrc == DDP_TMU_CHANNEL_ARM) {
			if (dpc->PEControl()->GetTMUStartEnable()) {	// Is this board the source for ARM?
				start = dpc->BaseBoard()->GetReg(DPC_TMU_SELECT);
				start &= 0x001F;
			}
		}
		// Connect the desired pin to TMU
		if (comp == DDP_TMU_COMP_HIGH) {
			stop1 = ((chanNum) * 2);
			stop2 = ((chanNum) * 2);
		}
		else {
			stop1 = ((chanNum) * 2) + 1;
			stop2 = ((chanNum) * 2) + 1;
		}
		stop1 = (stop1 << 5);
		stop2 = (stop2 << 10);
		ctrcode = (start | stop1 | stop2);
		dpc->PEControl()->SetTMUStartSelect ( ctrcode );   // Set SELECT mux on DPC
		// Set ENABLE register on DPC
		ctrcode = 0;
		if (armSrc == DDP_TMU_CHANNEL_ARM) {
			if (dpc->PEControl()->GetTMUStartEnable())		// Is this board the source for ARM?
				ctrcode |= DPC_TMU_ENABLE_ARM;
		}
		ctrcode |= (DPC_TMU_ENABLE_START + DPC_TMU_ENABLE_STOP);
		dpc->PEControl()->SetTMUStartEnable ( ctrcode );
	}	// End of DPC Configuration
    DSQGetMUXSelect ( &start );
	if (busConnect)
		start = 0;										// Use Positive Edge from TMU bus
	else
		start &= DSQ_TMU_ARM_INVERT;                           // Check ARM Inversion
    // Reset and Program TMU
	ctrcode = 0;
    DSQTMUReset();
    DSQHOLDOFFSet ( 0,0.0 );
    switch (armSrc) {
    case DDP_TMU_PROG_ARM:
         ctrcode = DSQ_TMU_FREQ_SOFT_ARM;    // Do not invert any of the 3 signals when measuring frequency.
         break;
    case DDP_TMU_PATTERN_ARM:
    case DDP_TMU_CHANNEL_ARM:
         ctrcode = DSQ_TMU_FREQ_CHAN_ARM;    // Do not invert any of the 3 signals when measuring frequency.
        break;
    default:
        return false;
        break;
    }
    ctrcode |= start;
    DSQMUXSelect ( ctrcode );
    // Set Range based on gateTime and expectFreq
    ctrcode = 0;
    if (locExpFreq <= 20)
        locprescaler = 1;
    if ((locExpFreq > 20) && (locExpFreq <= 40))
        locprescaler = 2;  
    if ((locExpFreq > 40) && (locExpFreq <= 80))
        locprescaler = 4;  
    if ((locExpFreq > 80) && (locExpFreq <= 160))
        locprescaler = 8;  
    if ((locExpFreq > 160) && (locExpFreq <= 320))
       locprescaler = 16;  
    if (locExpFreq > 320)
       locprescaler = 16;
    // Range
    if ((locGateTime > 0) && (locGateTime <= DSQ_TMU_RANGE_MIN/2.0))
        locrange = DDP_TMU_3P2US;                //3.2us range using ACAM
    else if ((locGateTime > DSQ_TMU_RANGE_MIN/2.0) && (locGateTime <= DSQ_TMU_RANGE_6_5_MS/2.0))
        locrange = DDP_TMU_6P5MS;                //6.5ms range using ACAM
    else if ((locGateTime > DSQ_TMU_RANGE_6_5_MS/2.0) && (locGateTime <= DSQ_TMU_RANGE_100_MS/2.0))
        locrange = DDP_TMU_100MS;                //100ms range using ACAM
    else if ((locGateTime > DSQ_TMU_RANGE_100_MS/2.0) && (locGateTime <= DSQ_TMU_RANGE_429_S))
        locrange = DDP_TMU_429S;                //429s range using FPGA
    else
        locrange = DDP_TMU_429S;
    cycles = ( (locExpFreq * locGateTime) / locprescaler );    //Computing Cycles
    count_hi_word = (unsigned short) (cycles / 65536);
    count_lo_word = (unsigned short) (cycles - (count_hi_word * 65536));
    TMUSetFreqCount ( count_hi_word, count_lo_word );
	ShadowTMUFreqCount (((DSQBase *)GetBaseBoard())->GetSlotNum(), cycles);
    TMUSetRange ( locrange );
    // Mode
	switch (locprescaler) {
	case 1:
		TMUSetMode ( DDP_TMU_FREQUENCY, DDP_TMU_DIV1 );
		break;
	case 2:
		TMUSetMode ( DDP_TMU_FREQUENCY, DDP_TMU_DIV2 );
		break;
	case 4:
		TMUSetMode ( DDP_TMU_FREQUENCY, DDP_TMU_DIV4 );
		break;
	case 8:
		TMUSetMode ( DDP_TMU_FREQUENCY, DDP_TMU_DIV8 );
		break;
	case 16:
		TMUSetMode ( DDP_TMU_FREQUENCY, DDP_TMU_DIV16 );
		break;
	case 32:
		TMUSetMode ( DDP_TMU_FREQUENCY, DDP_TMU_DIV32 );
		break;
	default:
		TMUSetMode ( DDP_TMU_FREQUENCY, DDP_TMU_DIV1 );
		break;
	}
    cal_fudge_factor[0] = 0.00;
	((DSQBase *)GetBaseBoard())->SetReg( DSQ_TMUGP1_INIT, 0x0003 );	// Prepare GP1 chip

	DSQTmuEnableArm (armSrc);

    return true;
}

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

BOOL DSQTMU::TMUSetPulse (
        DpcSys      * dpc,
        short       chanNum,
        DDP_TMU_ARM_SRC armSrc,         // TMU trigger
        DDP_TMU_SLOPE  slopeStart,     // edge start event
        DDP_TMU_SLOPE  slopeStop,      // edge stop event
        DDP_TMU_COMP   compStart,      // comparator to start measure
        DDP_TMU_COMP   compStop,       // comparator to stop measure
        double      holdOffTime,    // hold off time value
        double      expectTime,     // expected time, seconds
        const BOOL  calFlag
    )
{
 unsigned short  start=0, stop1=0,stop2=0,mux_val=0;
 unsigned short  ctrcode=0;
 DDP_TMU_RANGES locrange = DDP_TMU_3P2US;
 double          measureTime = 0.0;
 double          t_delay1,t_delay3,t_delay5;

    measureTime = expectTime/1e-6;
	// Set SELECT mux on DPC
	start = 0;
	if (armSrc == DDP_TMU_CHANNEL_ARM) {
		if (dpc->PEControl()->GetTMUStartEnable()) {	// Is this board the source for ARM?
			start = dpc->BaseBoard()->GetReg(DPC_TMU_SELECT);
			start &= 0x001F;
		}
	}
	// Set the ARM, START and STOP register
	// START
	switch (compStart) {
	case DDP_TMU_COMP_LOW:
		stop1 = ((chanNum) * 2) +  1;
		break;
	case DDP_TMU_COMP_HIGH:
		stop1 = ((chanNum) * 2);
		break;
	default:
		break;
	}
	// STOP
	switch (compStop) {
	case DDP_TMU_COMP_LOW:
		stop2 = ((chanNum) * 2) + 1;
		break;
	case DDP_TMU_COMP_HIGH:
		stop2 = ((chanNum) * 2);
		break;
	default:
		break;
	}
	stop1 = (stop1 << 5);
	stop2 = (stop2 << 10);
	mux_val = (start | stop1 | stop2);
	dpc->PEControl()->SetTMUStartSelect ( mux_val );   // Set SELECT mux on DPC
	// Set ENABLE register on DPC
	ctrcode = 0;
	if (armSrc == DDP_TMU_CHANNEL_ARM) {
		if (dpc->PEControl()->GetTMUStartEnable())		// Is this board the source for ARM?
			ctrcode |= DPC_TMU_ENABLE_ARM;
	}
	ctrcode |= (DPC_TMU_ENABLE_START + DPC_TMU_ENABLE_STOP);
	dpc->PEControl()->SetTMUStartEnable ( ctrcode );
	// End of DPC configuration
    // Program DSQ TMU
    DSQGetMUXSelect ( &ctrcode );
	ctrcode &= DSQ_TMU_ARM_INVERT;                         // Check ARM Inversion
    DSQTMUReset();    //TMU_reset();
    // TMU Set Up
    switch (armSrc) {
    case DDP_TMU_PROG_ARM:
         ctrcode |= DSQ_TMU_PROG_ARM;
         break;
    case DDP_TMU_PATTERN_ARM:
    case DDP_TMU_CHANNEL_ARM:
         ctrcode |= DSQ_TMU_CHAN_ARM;
		 ctrcode &= 0xFFFE;
        break;
    default:
        break;
    }
    switch (slopeStart) {     // START DUT (Input) Signal
    case DDP_TMU_RISING:
        if (compStart == DDP_TMU_COMP_LOW)
            ctrcode |= DSQ_TMU_START_INVERT;
        else
            ctrcode &= DSQ_TMU_START_NONINVERT;    // Do NOT invert the STOP1 signal
        break;
    case DDP_TMU_FALLING:
        if (compStart == DDP_TMU_COMP_LOW)
            ctrcode &= DSQ_TMU_START_NONINVERT;    // Do NOT Invert the STOP1 signal
        else
            ctrcode |= DSQ_TMU_START_INVERT;    // Invert the STOP1 signal
        break;
    default:
        break;
    }
    switch (slopeStop) {     // STOP DUT (Input) Signal
    case DDP_TMU_RISING:
        if (compStop == DDP_TMU_COMP_LOW)
            ctrcode |= DSQ_TMU_STOP_INVERT;    // Invert the STOP2 signal
        else
            ctrcode &= DSQ_TMU_STOP_NONINVERT;    // Do NOT Invert the STOP2 signal
        break;
    case DDP_TMU_FALLING:
        if (compStop == DDP_TMU_COMP_LOW)
            ctrcode &= DSQ_TMU_STOP_NONINVERT;    // Do NOT Invert the STOP2 signal
        else
            ctrcode |= DSQ_TMU_STOP_INVERT;    // Invert the STOP2 signal
        break;
    default:
        break;
    }
    DSQMUXSelect ( ctrcode );
    holdOffTime /= 1e-7;
    if (holdOffTime > 3)    // Minimum Hold Off supported
        DSQHOLDOFFSet ( 1,holdOffTime );
    else
        DSQHOLDOFFSet ( 0,0.0 );
    if ((measureTime > 0) && (measureTime <= DSQ_TMU_RANGE_MIN))
        locrange = DDP_TMU_3P2US;                //3.2us range using ACAM
    else if ((measureTime > DSQ_TMU_RANGE_MIN) && (measureTime <= DSQ_TMU_RANGE_6_5_MS))
        locrange = DDP_TMU_6P5MS;                //6.5ms range using ACAM
    else if ((measureTime > DSQ_TMU_RANGE_6_5_MS) && (measureTime <= DSQ_TMU_RANGE_100_MS))
        locrange = DDP_TMU_100MS;                //100ms range using ACAM
    else if ((measureTime > DSQ_TMU_RANGE_100_MS) && (measureTime <= DSQ_TMU_RANGE_429_S))
        locrange = DDP_TMU_429S;                //429s range using FPGA
    else
        locrange = DDP_TMU_3P2US;
    TMUSetRange ( locrange );
    // Mode
    TMUSetMode ( DDP_TMU_PULSE, DDP_TMU_DIV1 );
    if (calFlag) {
		UINT slot = dpc->BaseBoard ()->GetSlotNum();
		switch (compStart) {
		case DDP_TMU_COMP_LOW:
			t_delay3 = GetTmuDelayCal(slot, chanNum, DDP_LO_STOP_DELAY);
			break;
		case DDP_TMU_COMP_HIGH:
			t_delay3 = GetTmuDelayCal(slot, chanNum, DDP_HI_STOP_DELAY);
			break;
		default:
			break;
		}
		// STOP
		switch (compStop) {
		case DDP_TMU_COMP_LOW:
			t_delay5 = GetTmuDelayCal(slot, chanNum, DDP_LO_START_DELAY);
			break;
		case DDP_TMU_COMP_HIGH:
			t_delay5 = GetTmuDelayCal(slot, chanNum, DDP_HI_START_DELAY);
			break;
		default:
			break;
		}
		t_delay1 = GetTmuBaseDelayCal(slot, DDP_HI_START_DELAY);//0.0;
		cal_fudge_factor[3] = t_delay3 + t_delay5 - t_delay1;
    }
    else
		cal_fudge_factor[3] = 20*1e-9;

	DSQTmuEnableArm (armSrc);

    return true;
}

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

BOOL DSQTMU::TMUSetDelay ( DpcSys      * dpc_1,
                        DpcSys      * dpc_2,
                        short       chanNum_1,
                        short       chanNum_2,
                        DDP_TMU_ARM_SRC armSrc,		// TMU trigger
                        DDP_TMU_SLOPE  slope1,		// START Edge
                        DDP_TMU_SLOPE  slope2,		// STOP Edge
                        DDP_TMU_COMP   compStart,	// START comparator
                        DDP_TMU_COMP   compStop,	// STOP comparator
                        double      holdOffTime,	// hold off time value
                        double      expectTime,     // expected time, seconds
                        const BOOL  calFlag,
						const BOOL	busStart,
						const BOOL	busStop
                    )
{
 
 unsigned short  start,stop1,stop2,mux_val;
 unsigned short  ctrcode;
 DDP_TMU_RANGES  locrange = DDP_TMU_3P2US;
 double          measureTime = 0.00;
 double          t_delay1,t_delay3,t_delay5;

    measureTime = expectTime/1e-6;
	// Set SELECT mux on DPC
	ctrcode = 0;
    start = 0;										// In case of CHANNEL_ARM the ARM select and enable
													//  be already set
	if (busStart == FALSE) {
		if (armSrc == DDP_TMU_CHANNEL_ARM) {
			if (dpc_1->PEControl()->GetTMUStartEnable())          // ARM Enabled on dpc_first
				start = dpc_1->BaseBoard()->GetReg(DPC_TMU_SELECT);
			else if (dpc_1->PEControl()->GetTMUStartEnable())
				start = dpc_2->BaseBoard()->GetReg(DPC_TMU_SELECT);
			
			start &= 0x001F;
		}
		// START first
		stop1 = 0;
		stop2 = 0;
		switch (compStart) {
		case DDP_TMU_COMP_LOW:
			stop1 = ((chanNum_1) * 2) + 1;
			break;
		case DDP_TMU_COMP_HIGH:
			stop1 = ((chanNum_1) * 2);
			break;
		default:
			return false;     // Should NOT be here
			break;
		}
		stop1 = (stop1 << 5);
	}
	if (busStop == FALSE) {
		// STOP
		switch (compStop) {
		case DDP_TMU_COMP_LOW:
			stop2 = ((chanNum_2) * 2) + 1;
			break;
		case DDP_TMU_COMP_HIGH:
			stop2 = ((chanNum_2) * 2);
			break;
		default:
			return false;     // Should NOT be here
			break;
		}
		stop2 = (stop2 << 10);
	}
	if (dpc_1 == dpc_2) {
		if (dpc_1->PEControl()->GetTMUStartEnable())
			mux_val = start;
		else
			mux_val = 0;
		if (busStart == FALSE)
			mux_val |= stop1;
		if (busStop == FALSE)
			 mux_val |= stop2;
		dpc_1->PEControl()->SetTMUStartSelect ( mux_val );   // Set SELECT mux on both DPC's
	}
	else {
		if (busStart == FALSE) {
			if (dpc_1->PEControl()->GetTMUStartEnable())
				mux_val = start;
			else
				mux_val = 0;
			mux_val |= stop1;
			dpc_1->PEControl()->SetTMUStartSelect ( mux_val );   // Set SELECT mux on DPC 1
		}
		if (busStop == FALSE) {
			if (dpc_2->PEControl()->GetTMUStartEnable())
				mux_val = start;
			else
				mux_val = 0;
			mux_val |= stop2;
			dpc_2->PEControl()->SetTMUStartSelect ( mux_val );   // Set SELECT mux on DPC 2
		}
	}
	// Enable the TMU START (ARM) and the TMU Stop1 and the TMU Stop2 multiplexer output
	// Set ENABLE register on DPC
	ctrcode = 0;
	if (dpc_1 == dpc_2) {
		if (armSrc == DDP_TMU_CHANNEL_ARM) {
			if (dpc_1->PEControl()->GetTMUStartEnable())		// Is this board the source for ARM?
				ctrcode = DPC_TMU_ENABLE_ARM;
		}
		if (busStart == FALSE)
			ctrcode |= DPC_TMU_ENABLE_START;
		if (busStop == FALSE)
			ctrcode |= DPC_TMU_ENABLE_STOP;
		dpc_1->PEControl()->SetTMUStartEnable ( ctrcode );
	}
	else {
		if (armSrc == DDP_TMU_CHANNEL_ARM) {
			if (dpc_1->PEControl()->GetTMUStartEnable())
				ctrcode = DPC_TMU_ENABLE_ARM;
		}
		if (busStart == FALSE) {
			ctrcode |= DPC_TMU_ENABLE_START;
		}
		dpc_1->PEControl()->SetTMUStartEnable ( ctrcode );	// START enable
		ctrcode = 0;									// Mask out all but ARM
		if (armSrc == DDP_TMU_CHANNEL_ARM) {
			if (dpc_2->PEControl()->GetTMUStartEnable())
				ctrcode = DPC_TMU_ENABLE_ARM;
		}
		if (busStop == FALSE) {
			ctrcode |= DPC_TMU_ENABLE_STOP;
		}
		dpc_2->PEControl()->SetTMUStartEnable ( ctrcode );	// STOP enable
	}		// End of DPC configuration
	// Program DSQ TMU
    DSQGetMUXSelect ( &start );
	if (ctrcode)
		start = 0;
	else
		start &= 0x0008;                                   // Check ARM Inversion
    // Reset and Program TMU
    DSQTMUReset();
    holdOffTime /= 1e-7;
//    holdOffTime1 = floor (holdOffTime / (double) 0xFFFF);          // High
//    holdOffTime0 = holdOffTime - (holdOffTime1*(double)0xFFFF);    // Low
    if (holdOffTime > 3)    // Minimum Hold Off supported
        DSQHOLDOFFSet ( 1,holdOffTime );
    else
        DSQHOLDOFFSet ( 0,0.0 );

    switch (armSrc) {
    case DDP_TMU_PROG_ARM:
         ctrcode = DSQ_TMU_PROG_ARM;
         break;
    case DDP_TMU_PATTERN_ARM:
    case DDP_TMU_CHANNEL_ARM:
		ctrcode = DSQ_TMU_CHAN_ARM;
        break;
    default:
        break;
    }
    ctrcode |= start;
    switch (slope1) {
    case DDP_TMU_RISING:             // DUT (Input) Signal
        if (compStart == DDP_TMU_COMP_LOW)
            ctrcode |= DSQ_TMU_START_INVERT;    // Invert the STOP1 Signal
        else
		    ctrcode &= DSQ_TMU_START_NONINVERT;    // Do NOT Invert STOP1 Signal
        break;
    case DDP_TMU_FALLING:
        if (compStart == DDP_TMU_COMP_LOW)
            ctrcode &= DSQ_TMU_START_NONINVERT;    // Do NOT Invert STOP1 Signal
        else
            ctrcode |= DSQ_TMU_START_INVERT;
        break;
    default:
        return false;             // Should NOT be here
        break;
    }
    switch (slope2) {             // DUT (Input) Signal
    case DDP_TMU_RISING:
        if (compStop == DDP_TMU_COMP_LOW)
            ctrcode |= DSQ_TMU_STOP_INVERT;    // Invert STOP2 Signal
        else
	        ctrcode &= DSQ_TMU_STOP_NONINVERT;
        break;
    case DDP_TMU_FALLING:
        if (compStop == DDP_TMU_COMP_LOW)
            ctrcode &= DSQ_TMU_STOP_NONINVERT;
        else
		    ctrcode |= DSQ_TMU_STOP_INVERT;
        break;
    default:
        return false;             // Should NOT be here
        break;
    }
    DSQMUXSelect ( ctrcode );
    if ((measureTime > 0) && (measureTime <= DSQ_TMU_RANGE_MIN))
        locrange = DDP_TMU_3P2US;                //3.2us range using ACAM
    else if ((measureTime > DSQ_TMU_RANGE_MIN) && (measureTime <= DSQ_TMU_RANGE_6_5_MS))
        locrange = DDP_TMU_6P5MS;                //6.5ms range using ACAM
    else if ((measureTime > DSQ_TMU_RANGE_6_5_MS) && (measureTime <= DSQ_TMU_RANGE_100_MS))
        locrange = DDP_TMU_100MS;                //100ms range using ACAM
    else if ((measureTime > DSQ_TMU_RANGE_100_MS) && (measureTime <= DSQ_TMU_RANGE_429_S))
        locrange = DDP_TMU_429S;                //429s range using FPGA
    else
        locrange = DDP_TMU_3P2US;
    TMUSetRange ( locrange );
    TMUSetMode ( DDP_TMU_DELAY, DDP_TMU_DIV1 );
    if (calFlag) {
		if ((busStart == FALSE) && (busStop == FALSE)) {
			UINT slot1 = dpc_1->BaseBoard ()->GetSlotNum();
			UINT slot2 = dpc_2->BaseBoard ()->GetSlotNum();
			// START - Table 2,4
			switch (compStart) {
			case DDP_TMU_COMP_LOW:
				t_delay3 = GetTmuDelayCal(slot1, chanNum_1, DDP_LO_STOP_DELAY);
				break;
			case DDP_TMU_COMP_HIGH:
				t_delay3 = GetTmuDelayCal(slot1, chanNum_1, DDP_HI_STOP_DELAY);
				break;
			default:
				return false;         // Should NOT be here
				break;
			}
			// STOP - Table 1, 3
			switch (compStop) {
			case DDP_TMU_COMP_LOW:
				t_delay5 = GetTmuDelayCal(slot2, chanNum_2, DDP_LO_START_DELAY);
				break;
			case DDP_TMU_COMP_HIGH:
				t_delay5 = GetTmuDelayCal(slot2, chanNum_2, DDP_HI_START_DELAY);
				break;
			default:
				return false;         // Should NOT be here
				break;
			}
			t_delay1 = GetTmuBaseDelayCal(slot1, DDP_HI_START_DELAY);//0.0;
			cal_fudge_factor[4] = t_delay3 + t_delay5 - t_delay1;
		}
    }
    else
		cal_fudge_factor[4] = 20*1e-9;

	DSQTmuEnableArm (armSrc);

    return true;
}


//**************************************************************************
//
// FUNCTION:    ShadowTMUStatus (armSrc, pinNumStart, pinNumStop, slopeStart,
//								 slopeStop, DDP_TMU_COMP compStart, compStop,
//								 holdOffTime, expectTime, expectFreq, busConnect)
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

