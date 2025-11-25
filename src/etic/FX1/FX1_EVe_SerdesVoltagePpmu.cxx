/**********************************************************************
     Created:   Ted Johns
     Module:    FX1_EVe_SerdesVoltagePpmu.cxx
     Description:
     History:
***********************************************************************/

//#include <tester_config.h>
#include <etic/EVe_SerdesVoltagePpmu.hxx>
#include <rtts_macros.h>
#include <param_limits.h>

#ifdef TPA
#include <reg_exceptions.h>
#include <evHsioIterators.hxx>
#endif

#if TPA

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

extern int ev_Serdes_PpmuMakeMeasurement(const EV_Pgid &pin_def, int iAverage, bool bParallel,
                                         float del_val, bool isVoltMeas );

extern float get_HSIO_irange( int32 iRangeRawBits );

extern void  ev_Serdes_RestoreFromVoltMeaterMode( const EV_Pgid &pin_def );

extern int32 ev_Serdes_GetBFaultRegStatus   ( const EV_Pgid &pin_def );

extern bool ev_HSIO_PPmuNotBusy   ( const EV_Pgid  &Pgid,   int32 busyMask );
extern bool ev_HSIO_PPmuNotBusy_ch( const evTestCh &evChan, int32 busyMask );

extern ev_hsio_vcom_mode ev_Serdes_get_vcom_mode( const EV_Pgid & pin_def );

extern void serdes_enter_dut_safe(const EV_Pgid& pin_def ) ;
extern void serdes_exit_dut_safe(const EV_Pgid& pin_def );

extern void serdes_set_inh(const EV_Pgid& pin_def, bool update );


extern boolean serdes_get_current_ppmu(const EV_Pgid& pin_def,  ev_multi_float& value, 
				       float&         v_Range,  float&          i_Range, 
				       float&        clamp_lo,  float&          clamp_hi, 
				       ev_RTLS_on_off& state,   float&          user_delay );


static boolean serdes_get_voltage_ppmu(const EV_Pgid &pin_def, ev_multi_float& multValue, 
				       float& v_range,  float& i_range,
				       float& clamp_lo, float& clamp_hi, ev_RTLS_on_off& state, float& delay);

void serdes_set_voltage_ppmu    ( const EV_Pgid& pin_def,  const ev_multi_float& value, 
				  float          v_range,  float           i_range,
				  float          clamp_lo, float           clamp_hi,  
				  ev_RTLS_on_off state,    float           delay    );

bool serdes_get_ppmu_rtls_mode( const EV_Pgid& pin_def, ev_RTLS_serdes_ppmu_mode &ppmu_mode,
				float        & meas_rng );

static void serdes_vcom_xfer_voltage_state(const EV_Pgid    &pin_def, ev_multi_float& value, 
					   float            v_range,          float i_range,
					   float           clamp_lo,          float clamp_hi,  
					   ev_RTLS_on_off     state,          float delay    );


static void serdes_setIRange( const EV_Pgid& pin_def, const ev_multi_float& multi_value, float i_range, float &sys_delayVal );
static void serdes_setForceV( const EV_Pgid& pin_def, const ev_multi_float& multi_value, float delay_value );

static float EVe_Get_HSIO_VForceDelay( int iRangeBit );

static void EV_HSIO_Set_Ppmu_Flag( const EV_Pgid &Pgid, bool ppmu_flag );


void ev_Serdes_enter_vcom_mode_ch(int32 tChan );


void EVe_SerdesVoltagePpmu::
Execute()
{
    
    if(I_SPECIFIED(Averages))
        MAX_AVERAGE(Averages);
    TPADone = FALSE;
    if (Action == GET_PPMU) {

        RTTS_TRACE8(EV_GET_VOLTAGE_PMU,"EVe_SerdesVoltagePmu::Execute-GET($d, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x)",
		    (int)PinDef, &Value, &V_Range, &I_Range, &Clamp_Lo, &Clamp_Hi, &State, &Delay);

        if( serdes_get_voltage_ppmu( PinDef,   Value, 
				     V_Range,  I_Range, 
				     Clamp_Lo, Clamp_Hi, 
				     State,    Delay)  == FALSE )
	    Error = EVe_MULTI_VALUES;

        RTTS_TRACE0(EV_GET_VOLTAGE_PMU,"EVe_SerdesVoltagePmu::Execute-GET complete");

    }
    else if (Action == SET_PPMU) {
        Region_Timer rt( "EVe_SerdesVoltagePmu::Execute -- SET", __FILE__, __LINE__, this );

	ev_hsio_vcom_mode vcom_mode = ev_Serdes_get_vcom_mode( PinDef );
	if( (vcom_mode == EV_DCL_E_VCOM_D_PPMU_D) || (vcom_mode == EV_DCL_E_VCOM_D_PPMU_E) ||
	    (vcom_mode == EV_DCL_D_VCOM_D_PPMU_D) || (vcom_mode == EV_DCL_D_VCOM_D_PPMU_E) ) {
	    bool ppmu_flg = true;

	    if( State == APPLY ) {
		if( vcom_mode == EV_DCL_D_VCOM_D_PPMU_D )
		    serdes_exit_dut_safe( PinDef );
		ppmu_flg  = true;
	    }

	    serdes_set_voltage_ppmu( PinDef,    Value,      V_Range,   I_Range,
				     Clamp_Lo,  Clamp_Hi,   State,     Delay    );

	    if ( State == REMOVE ) {
		if( vcom_mode == EV_DCL_D_VCOM_D_PPMU_E )
		    serdes_enter_dut_safe( PinDef );
		ppmu_flg  = false;
	    }

	    if( (State == APPLY ) || (State == REMOVE ) )
		EV_HSIO_Set_Ppmu_Flag(   PinDef,    ppmu_flg );
	} 
	else {

	    serdes_vcom_xfer_voltage_state ( PinDef,   Value,    V_Range, I_Range,
					     Clamp_Lo, Clamp_Hi, State,   Delay    );
	    

	}

    }
    else if (Action == MEASURE_PPMU) {

        Region_Timer rt( "EVe_SerdesVoltagePmu::Execute -- MEASURE", __FILE__, __LINE__, this );
	RTTS_TRACE0(EV_MEASURE_VOLTAGE_PPMU,"EVe_SerdesVoltagePmu::Execute-MEASURE_PPMU" );

	Measure_voltage_ppmu();
	RTTS_TRACE5(EV_MEASURE_VOLTAGE_PPMU,"EVe_SerdesVoltagePmu::Execute-MEASURE(%d, %f, %d, %f, %d)",
		    (int)PinDef, V_Range, Averages, Delay, State);
    }
    else if (Action == TEST_PPMU) {
	
	Region_Timer rt( "EVe_SerdesVoltagePmu::Execute -- TEST", __FILE__, __LINE__, this );
	
	tr_float_t m_range = TR_NO_FLOAT, meas_val = TR_NO_FLOAT;
	Test_voltage_ppmu();		
	
	RTTS_TRACE7(EV_TEST_VOLTAGE_PMU,"EVe_SerdesVoltagePmu::Execute-TEST(%d, %f, %f, %f, %f, %d, %f, %d)",
		    (int)PinDef, (float)Clamp_Lo, (float)Clamp_Hi,  V_Range, Averages, Delay, State);
    }
    else if (Action == GET_PPMU_MODE ) {
	
	Region_Timer rt( "EVe_SerdesVoltagePmu::Execute -- GET_PPMU_MODE", __FILE__, __LINE__, this );
	
	if( serdes_get_ppmu_rtls_mode( PinDef, Ppmu_Mode, Meas_Range) == false )
	    Error = EVe_MULTI_VALUES;

	RTTS_TRACE3(EV_TEST_VOLTAGE_PMU,"EVe_SerdesVoltagePmu::Execute-GET_PPMU_MODE(%d, %d, %f )",
		    (int)PinDef, (int)Ppmu_Mode, (float)Meas_Range );
    }
    
}


boolean serdes_get_voltage_ppmu(const EV_Pgid &pin_def, ev_multi_float& multValue, 
				float& v_range, float& i_range,
				float& clamp_lo, float& clamp_hi, ev_RTLS_on_off& state, float& delay)

{
    
    RTTS_TRACE5(EV_GET_VOLTAGE_PPMU,"EVe_SerdesVoltagePmu::Execute-GET_PPMU((%d, 0x%08X, 0x%08X, 0x%08X, 0x%08X)",
		(int)pin_def, &multValue, &i_range, &state, &delay);

    boolean ret_val   = TRUE;
    int32   iRangeRaw = TR_NO_INT;
    // int32   reg_val;
    
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_ANY_BUSY );
    iRangeRaw = evRead( BPMUIRANGE, pin_def, iRangeRaw );
    if( iRangeRaw == TR_MULTI_INT )
	ret_val = FALSE;

    iRangeRaw = iRangeRaw & EVr_HSIO_PPMU_IRANGE_MASK;
    i_range   = get_HSIO_irange( iRangeRaw );

#if defined(PHASE_TPA)
 
    evRead( BPMUICH, pin_def, clamp_hi, iRangeRaw );
    evRead( BPMUICL, pin_def, clamp_lo, iRangeRaw );

#else
    clamp_hi = i_range * 1.25;
    clamp_lo = i_range * ( -1.25 );
#endif

    if( (clamp_hi == TR_NO_FLOAT)  || ( clamp_hi == TR_MULTI_FLOAT ) ||
	(clamp_lo == TR_NO_FLOAT ) || ( clamp_lo == TR_MULTI_FLOAT) ) {
	ret_val = FALSE;
    }

    evRead( BPMUVF, pin_def, multValue );

    // only single v range will be supported by HW
    v_range = EV_HSIO_PPMU_VR1_H;

	TPAPinIterator pin_iter (pin_def);
	ev_RTLS_on_off stateMode;
	int ii, Pin;
	evPin TempPin;
	while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    ev_SiteIterator site_iter (cxt ->ActiveSites );
	    ii = 0;
	    for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
		int32 tChan = TempPin.MapToTestCh(site);		
		stateMode = (ev_RTLS_on_off)ev_conf.HSIO_State.GetHSIOVFState(tChan);
		if( ii == 0 ) 
		    state = stateMode;
	        else {
		    if(  state != stateMode )
			ret_val = FALSE;
		}
	    }
	}

    RTTS_TRACE5(EV_GET_VOLTAGE_PPMU,"EVe_SerdesVoltagePmu::Execute-GET_PPMU complete(%d, 0x%08X, 0x%08X, 0x%08X, 0x%08X)",
		(int)pin_def, &multValue, &i_range, &state, &delay);
    return ret_val;
}

void serdes_set_voltage_ppmu( const EV_Pgid    &pin_def,   const ev_multi_float& multi_value,
			      float            v_range,    float          i_range,
			      float            clamp_lo,   float          clamp_hi,
			      ev_RTLS_on_off   state,      float          user_delay    ) {
    
    //v_range; clamp_lo; clamp_hi;  // to avoid compilation warning/error message

    RTTS_TRACE5(EV_VOLTAGE_PPMU,"EVe_SerdesVoltagePmu::Execute-SET_PPMU(%d, %g, %g, %d, %g)",
		(int)pin_def, (float)multi_value, i_range, state, user_delay);
    float delay_value = 0.0;
    ev_multi_int32 dummy_multi_rng = 0;
    

    if( (state == POWER_UP) || (state == APPLY) || (state == CONN) || 
	(state == OO_NC)    || (state == REMOVE)                      ){

	ev_Serdes_RestoreFromVoltMeaterMode( pin_def );


	evWrite( BPMUCFG, pin_def, EVr_HSIO_PPMU_LOOP_ENA    | 
                                   EVr_HSIO_PPMU_VFORCE_MODE | 
		                   EVr_HSIO_PPMU_IMEAS_MODE    );
			
	if (TR_DEBUG(EV_VOLTAGE_PMU, BIT_1, 0) ) {
	    evReg.Write( CBALL,    0x0,  0x3 );
	    evReg.Write( BPEINH,   0x0,  0x3 );
	    evReg.Write( CBALL,    0x0,  0x2 );
	} else {
	    bool dut_safe;
	    if( ev_conf.HSIO_State.GetHSIODutSafeActStateByPgid( pin_def, dut_safe)) {
		if( dut_safe == false ) {
		    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY );
		    serdes_set_inh( pin_def, false );
		    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY );
		}
	    }
	}


	serdes_setForceV( pin_def, multi_value, delay_value );

	serdes_setIRange( pin_def, multi_value, i_range, delay_value);
	if (TR_DEBUG(EV_VOLTAGE_PMU, BIT_0, 0) ) {
	    int32 reg_val= ev_Serdes_GetBFaultRegStatus( pin_def );
	    fprintf( stderr, "serdes_voltage_ppmu irange BFAULT= 0x%x\n", reg_val );
	}

	/* static clamp value at init code
	if(F_SPECIFIED(clamp_lo) ||(F_SPECIFIED(clamp_hi) ) ) {
	    evWrite( BPMUCFG, pin_def, EVr_HSIO_PPMU_ICLAMP_ENA );
	}
	if(F_SPECIFIED(clamp_lo) ) {
	    evWrite( BPMUICL, pin_def, clamp_lo );
	}
	
	if(F_SPECIFIED(clamp_hi) ) {
	    evWrite( BPMUICH, pin_def, clamp_hi );
	}
	*/
	
	if (TR_DEBUG(EV_VOLTAGE_PMU, BIT_1, 0) ) {
	    evReg.Write( CBALL,    0x0,  0x3 );
	    evReg.Write( BPEINH,   0x0,  0x2 );
	    evReg.Write( CBALL,    0x0,  0x2 );
	} else {
	    bool dut_safe;
	    if( ev_conf.HSIO_State.GetHSIODutSafeActStateByPgid( pin_def, dut_safe)) {
		if( dut_safe == false ) {
		    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY );
		    serdes_set_inh( pin_def, true );
		    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY );
		}
	    }
	}

	if( state != OO_NC ) {

	    evWrite( BPMUDRVCFG, pin_def, EVr_HSIO_PPMUDRV_CONN );
	    //evWrite( BPMUDRVEN,  pin_def, 0x1 );

	    // remote sense mode
	    evWrite( BPMUCFG,    pin_def, EVr_HSIO_PPMUCFG_SENSE_REMOTE );
	    evWrite( BPMUCHDIAG, pin_def, EVr_HSIO_CHDIAG_SENSE_REMOTE  );
	    
	    if (TR_DEBUG(EV_VOLTAGE_PMU, BIT_0, 0) ) {
		int32 reg_val= ev_Serdes_GetBFaultRegStatus( pin_def );
		fprintf( stderr, "serdes_voltage_ppmu_dis_cfg BFAULT= 0x%x\n", reg_val );
	    }
	
	}
    } 

    
    if ( state == REMOVE ) {

	// open ppmu connection
	evWrite( BPMUDRVCFG, pin_def, EVr_HSIO_PPMUDRV_DIS_CONN );
	//evWrite( BPMUDRVEN,  pin_def, 0x0 );

	if (TR_DEBUG(EV_VOLTAGE_PMU, BIT_0, 0) ) {
	    int32 reg_val= ev_Serdes_GetBFaultRegStatus( pin_def );
	    fprintf( stderr, "serdes_voltage_ppmu connect BFAULT= 0x%x\n", reg_val );
	}

    }

 	
    ev_conf.HSIO_State.SetHSIOVFStateByPgid ( pin_def, (int) state );	    
    ev_conf.HSIO_State.SetHSIOHiZStateByPgid( pin_def, false );    

    if( F_SPECIFIED(user_delay)) {
	ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY | 
			              EVr_HSIO_DAC_BUSY           |
			              EVr_HSIO_ANY_BUSY                );
	ev_delay (user_delay);
    }

    RTTS_TRACE0(EV_VOLTAGE_PPMU,"EVe_SerdesVoltagePmu::Execute-SET_PPMU complete");

}

void 
EVe_SerdesVoltagePpmu::Measure_voltage_ppmu() 
{
    int dummy_rng =0, currPin = 0;
    evTestCh TestChan;
    
    tr_float_t delay_sys =0.0, user_delay = 0.0;
    
    if(F_SPECIFIED(Delay))
	user_delay  = Delay;

    delay_sys = EVe_Get_HSIO_VForceDelay( 0x08 );
    ev_HSIO_PPmuNotBusy( PinDef, EVr_HSIO_CPU_FIFO_NOT_EMPTY | 
			         EVr_HSIO_ANY_BUSY           |
			         EVr_HSIO_DAC_BUSY  );

    ev_delay(delay_sys + user_delay);

    
    ev_Serdes_PpmuMakeMeasurement( PinDef, Averages, true,  Delay, true );
    if (TR_DEBUG(EV_VOLTAGE_PMU, BIT_0, 0) ) {
	int32 reg_val= ev_Serdes_GetBFaultRegStatus( PinDef );
	fprintf( stderr, "serdes_voltage_ppmu measure BFAULT= 0x%x\n", reg_val );
    }
    
    TPAPinIterator PinLoop (PinDef);
    while ((currPin = PinLoop.Next()) != TR_NULL_PIN) {
	TPASinglePinIterator SLoop(currPin);
	while ((TestChan = SLoop.Next()) != TR_NULL_PIN){
	    int siteIndex = SLoop.GetSite();
#if defined(PHASE_TPA)
	    float RetVal = evRead (BPMUADC, TestChan, RetVal, dummy_rng);
#else
	    float RetVal = EVe_simulated_user_result;
#endif
	    int tIdx = TestChan - HSIOTX1P;
	    Measurement[siteIndex] = RetVal;
	    Result[siteIndex]      = TRUE;
	    MeasVal[tIdx]          = RetVal;       
	    ResultAttr[tIdx]       = TRUE;   
	}
    }
    
    RTTS_TRACE0(EV_MEASURE_VOLTAGE_PPMU,"EVe_SerdesVoltagePmu::Execute-MEASURE_PPMU complete");
}

void 
EVe_SerdesVoltagePpmu::Test_voltage_ppmu() {
    
    Measure_voltage_ppmu();

    int currPin = 0;
    evTestCh TestChan;
    TPAPinIterator NewPinLoop (PinDef);
    while ((currPin = NewPinLoop.Next()) != TR_NULL_PIN) {
	TPASinglePinIterator SLoop(currPin);
	while ((TestChan = SLoop.Next()) != TR_NULL_PIN){
	    int siteIndex = SLoop.GetSite();
	    tr_float_t low_limit  = Lo_Lim.GetValue(siteIndex);
	    tr_float_t high_limit = Hi_Lim.GetValue(siteIndex);
	    int tIdx = TestChan - HSIOTX1P;
	    
	    if (F_SPECIFIED(low_limit)) {
		if (MeasVal[tIdx] < low_limit) {
		    ResultAttr[tIdx]   = FALSE;
		    Result[siteIndex]  = FALSE;
		}
	    }
	    if (F_SPECIFIED(high_limit)) {
		if (MeasVal[tIdx] > high_limit) {
		    ResultAttr[tIdx]   = FALSE;
		    Result[siteIndex]  = FALSE;
		}
	    }
	}	
    }
    RTTS_TRACE6(EV_TEST_VOLTAGE_PMU,"EVe_VoltagePmu::Execute-TEST_PPMU(%d, %f, %f, %f, %d, %f)",
		(int)PinDef, (float)Lo_Lim, (float)Hi_Lim, V_Range, Averages, Delay);
}
 


void serdes_setIRange( const EV_Pgid& pin_def, const ev_multi_float& /* multi_value */, float i_range, float &delay_value)
{
        
    if( i_range == TR_AUTO_RANGE ) {
	evWrite( BPMUIRANGE, pin_def,  EVr_HSIO_IRANGE_WE | EVr_HSIO_32MA_IRANGE );     // Highest range
	delay_value = EVe_Get_HSIO_VForceDelay( EVr_HSIO_PPMU_IR7_RANGE ); 
    }

    else if (F_SPECIFIED (i_range)) {  
	float curr_range = FLOAT_ABSOLUTE (i_range);
	
	int rangeIdx = 0;
	for ( rangeIdx = 0; rangeIdx < ev_HSIO_MaxIRangeIndex; rangeIdx++) {
	    if (curr_range <= ev_HSIO_IRangeVals[rangeIdx])  
		break;
	}	
	// write i range
	evWrite( BPMUIRANGE, pin_def, EVr_HSIO_IRANGE_WE | ev_HSIO_IRangeBits[rangeIdx] );
	delay_value = EVe_Get_HSIO_VForceDelay( ev_HSIO_IRangeBits[rangeIdx] );	
    }
    else {
	// if user has not specified current force range
	// delay value base comes from IR7 range
	delay_value = EVe_Get_HSIO_VForceDelay( EVr_HSIO_PPMU_IR7_RANGE ); 
    }	    	
}

void serdes_setForceV( const EV_Pgid& pin_def, const ev_multi_float& multi_value, float delay_value )
{
    ev_multi_int32 dummy_multi_rng = 0;    
    ev_multi_float temp_multi_value = multi_value;    
    if (temp_multi_value != ev_multi_float(TR_NO_FLOAT)){
	if (temp_multi_value.GetState () != ev_multi_float::GT_NO_CHANGE)  {
	    evWrite (BPMUVF, pin_def,  temp_multi_value, dummy_multi_rng);
	}
	ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY );
	ev_delay(delay_value); 
    }
}

float EVe_Get_HSIO_VForceDelay( int /* iRangeBit */ )
{
    // FVMI settling is control by the termination impedance
    // AC coupling cap -> tc is about 10E-6 sec
    // The cap spec error is 5mV. Therefore, settling time is 
    // about 10 time constants or 100 usec
    float ret_val = 100E-6;
    return ret_val;
}

void EV_HSIO_Set_Ppmu_Flag( const EV_Pgid &Pgid, bool ppmu_flg )
{
    TPAPinIterator pin_iter (Pgid);    
    int           Pin;
    evPin         TempPin;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan   = TempPin.MapToTestCh(site);
	    ev_conf.HSIO_State.SetHSIOPpmuFlag( tChan, ppmu_flg );
	}
    }
}

bool serdes_get_ppmu_rtls_mode( const EV_Pgid  &pin_def, 
				ev_RTLS_serdes_ppmu_mode &ppmu_mode,
				float          &meas_rng )
{
    
    bool  rtn_val = true;
    ev_RTLS_serdes_ppmu_mode tmp_ppmu_mode, first_ppmu_mode;
    
    
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    int32 cVal      = 0x0;

    int ii =0;
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {

	if( ev_conf.HSIO_State.GetHSIOHiZState ( hsio_tChan ) ) 
	    tmp_ppmu_mode = EV_SERDES_FNMV;
	else {
	    
	    ev_conf.GetCachedBPMUCFG( hsio_tChan, cVal);
	    cVal       =  cVal & 0x5;
	    switch( cVal ) {
	    case 0:
		tmp_ppmu_mode = EV_SERDES_FVMV;
		break;
	    case 1:
		tmp_ppmu_mode = EV_SERDES_FIMV;
		break;
	    case 4:
		tmp_ppmu_mode = EV_SERDES_FVMI;
		break;
	    case 5:
		tmp_ppmu_mode = EV_SERDES_FIMI;
		break;
	    default:
		tmp_ppmu_mode = EV_SERDES_NO_PPMU_MODE;
		break;
	    }

	}
	if( ii == 0 ){
	    ppmu_mode       = tmp_ppmu_mode;
	    first_ppmu_mode = tmp_ppmu_mode;
	}
	else {
	    if( first_ppmu_mode != tmp_ppmu_mode ) {
		ppmu_mode = EV_SERDES_NO_PPMU_MODE;
		rtn_val   = false;
	    }
	}
	ii++;
    }
    
    float             v_range,    i_range;
    float             clamp_lo,   clamp_hi;
    float             user_delay(0.0);
    ev_RTLS_on_off    iState;	
    ev_multi_float    v_value, i_value;

    if( ppmu_mode != EV_SERDES_NO_PPMU_MODE ) {


	if( (ppmu_mode == EV_SERDES_FIMI ) ||
	    (ppmu_mode == EV_SERDES_FIMV ) ||
	    (ppmu_mode == EV_SERDES_FNMV )    ) {

	    if(  serdes_get_current_ppmu( pin_def,    i_value, 
				          v_range,    i_range, 
				          clamp_lo,   clamp_hi, 
					  iState,    user_delay ) == FALSE )
		rtn_val = false;
	    

	} else if ( (ppmu_mode == EV_SERDES_FVMI ) ||
		    (ppmu_mode == EV_SERDES_FVMV )    ) {

	    if( serdes_get_voltage_ppmu( pin_def,    v_value,
		    		         v_range,    i_range,   
				         clamp_lo,   clamp_hi, 
				         iState,     user_delay) == FALSE )
		rtn_val = false;
	}


	// measure range
	if( (ppmu_mode == EV_SERDES_FIMI) ||
	    (ppmu_mode == EV_SERDES_FVMI) ) {
	    meas_rng = i_range;
	} else if (( ppmu_mode == EV_SERDES_FIMV) ||
		   ( ppmu_mode == EV_SERDES_FVMV) ||
		   ( ppmu_mode == EV_SERDES_FNMV) ) {
	    meas_rng= v_range;
	}



    } 
 

    return rtn_val;
	
}


void serdes_vcom_xfer_voltage_state (const EV_Pgid       &pin_def, ev_multi_float &value, 
				     float          v_range,          float i_range,
				     float          clamp_lo,         float clamp_hi,  
				     ev_RTLS_on_off state,            float delay    )
{
    TPAPinIterator pin_iter (pin_def);    
    int           Pin;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {

	HSIO_Event event;
    
	event.ppmu_op   = true;
	event.ppmu_fv   = true;
	event.v_range   = v_range;
	event.i_range   = i_range;
	event.clamp_lo  = clamp_lo;
	event.clamp_hi  = clamp_hi;
	event.state     = state;
	event.user_delay= delay;
	event.mvalue    = value;

	ev_conf.HSIO_State.UpdateStateMachine( Pin, event );
    }
}


void ev_Serdes_enter_vcom_mode(const EV_Pgid &pin_def )
{
    TPAPinIterator pin_iter(pin_def);
    int Pin;
    evPin TempPin;

    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    
	    int32 tChan    = TempPin.MapToTestCh(site);
	    int32 tAdjChan = tChan    ^ 0x3;
	    
	    ev_Serdes_enter_vcom_mode_ch( tChan    );
	    ev_Serdes_enter_vcom_mode_ch( tAdjChan );
	}
    }
}

void ev_Serdes_enter_vcom_mode_ch(int32 tChan )
{
    evTestCh evChan(tChan);	

    evReg.Write( BPMUIRANGE, tChan, EVr_HSIO_IRANGE_WE | EVr_HSIO_PPMU_IR7_RANGE );

    // Internal Vsense
    evReg.Write( BPMUCFG,     tChan,  EVr_HSIO_PPMUCFG_SENSE_LOCAL );
    evReg.Write( BPMUCHDIAG,  tChan,  EVr_HSIO_CHDIAG_SENSE_LOCAL  );

    // set FV Mode
    evReg.Write( BPMUCFG,     tChan, EVr_HSIO_PPMU_LOOP_ENA    | 
	                             EVr_HSIO_PPMU_VFORCE_MODE   );
    
    evWrite( BPMUVF,  evChan, ev_conf.HSIO_State.GetHSIOVComVal(tChan) );

    // Con PPMU
    evReg.Write( BPMUDRVCFG,  tChan, EVr_HSIO_PPMUDRV_CONN );

    // Set Vih/Vref

}


void ev_Serdes_exit_vcom_mode_ch(int32 tChan )
{
    evTestCh evChan(tChan);

    // External Vsense
    evReg.Write( BPMUCFG,     tChan,  EVr_HSIO_PPMUCFG_SENSE_REMOTE );
    evReg.Write( BPMUCHDIAG,  tChan,  EVr_HSIO_CHDIAG_SENSE_REMOTE  );

    evWrite( BPMUIF,    evChan,  (tr_float_t) 0.0 );

    evReg.Write(BPMUIRANGE,  tChan, EVr_HSIO_IRANGE_WE | 
                                    EVr_HSIO_8MA_IRANGE );

    evWrite( BPMUVF,    evChan,  (tr_float_t) 0.0 );

    // disconnect ppmu
    evReg.Write( BPMUDRVCFG, tChan, EVr_HSIO_PPMUDRV_DIS_CONN );
    

    evReg.Write( BPMUCFG,    tChan, EVr_HSIO_PPMU_LOOP_ENA    | 
	                            EVr_HSIO_PPMU_VFORCE_MODE | 
	                            EVr_HSIO_PPMU_IMEAS_MODE    );    
}

void ev_Serdes_exit_vcom_mode(const EV_Pgid &pin_def )
{
    // External Vsense
    evWrite( BPMUCFG,     pin_def,  EVr_HSIO_PPMUCFG_SENSE_REMOTE );
    evWrite( BPMUCHDIAG,  pin_def,  EVr_HSIO_CHDIAG_SENSE_REMOTE  );

    evWrite( BPMUIF,      pin_def, (tr_float_t) 0.0 );

    evWrite( BPMUIRANGE,  pin_def, EVr_HSIO_IRANGE_WE | EVr_HSIO_8MA_IRANGE );

    evWrite( BPMUVF,      pin_def,  (tr_float_t) 0.0 );

    // disconnect ppmu
    evWrite( BPMUDRVCFG, pin_def, EVr_HSIO_PPMUDRV_DIS_CONN );
    

    evWrite( BPMUCFG, pin_def, EVr_HSIO_PPMU_LOOP_ENA    | 
	                       EVr_HSIO_PPMU_VFORCE_MODE | 
	                       EVr_HSIO_PPMU_IMEAS_MODE    );

}


#endif


#if !defined(TPA)

extern boolean IsHSIOPinType(const EV_Pgid& Pgid, const char *fucName );
extern boolean IsHSIOACCouple( const EV_Pgid& PinDef ); 

static boolean BadParameterForceV(const EV_Pgid &pinDef,  const ev_multi_float& forceValue);
static boolean BadParameterBPMUADC(int burstSample );

boolean EVe_SerdesVoltagePpmu::
ParamCheck() const
{
    boolean ret_val = TRUE;
    if(ETIC_NEED_PARAM_CHECK()) {

	if( !IsHSIOPinType(PinDef, "EVe_SerdesVoltagePpmu::ParamCheck" )) 
	    ret_val = FALSE;
	
	if( BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) )
	    ret_val = FALSE;	 	
	
    }
    if(ETIC_NEED_PARAM_CHECK() && Action== SET_PPMU ){
	if( BadParameter((reg_names)EVp_UNIT_C,(int)State,PinDef) ||
	    BadParameter((reg_names)EVp_DLY,Delay,PinDef) )
	    ret_val = FALSE;
	
	if( BadParameterForceV( PinDef, Value ) )
	    return FALSE;

    }

    if(ETIC_NEED_PARAM_CHECK() && Action== TEST_PPMU ){
	if(  BadParameter((reg_names)EVp_UNIT_C,(int)State,PinDef)||
	     BadParameter((reg_names)EVp_DLY,Delay,PinDef) ) {
	    ret_val = FALSE;
	}

	if( BadParameterForceV( PinDef, Value) ) {
	    ret_val = FALSE;
	}

	if( BadParameterBPMUADC( Averages) ) {
	    ret_val = FALSE;
	}
	if( BadParameter((reg_names)BPMUVRANGE, V_Range, PinDef)) {
	    ret_val = FALSE;
	}
	 
	if( BadParameter((reg_names)EVp_FLT_VAL,Lo_Lim,PinDef) ) {
	    ret_val = FALSE;
	}

	if( BadParameter((reg_names)EVp_FLT_VAL,Hi_Lim,PinDef)) {
	    ret_val = FALSE;
	}	
    }

    if(ETIC_NEED_PARAM_CHECK() && Action== MEASURE_PPMU){
	if( BadParameter((reg_names)EVp_UNIT_C,(int)State,PinDef) ||
	    BadParameter((reg_names)EVp_DLY,Delay,PinDef)         ||
	    BadParameterBPMUADC ( Averages )                      ||
	    BadParameter((reg_names)BPMUVRANGE, V_Range, PinDef ))
	    ret_val = FALSE;
    }

    return ret_val;
}

boolean BadParameterForceV(const EV_Pgid &pinDef, const ev_multi_float &forceValue)
{
    // this value need to build in RDBU
    const float fv_ac_h = 4.0;
    const float fv_ac_l = -1.25;
    const float fv_dc_h = 1.75;
    const float fv_dc_l = -0.25;

    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());		
    for (ev_SiteNumber site=Iter.Start(); !Iter.Done(); site=Iter.Next()) {
	float tmp_value = forceValue.GetValue(site);
	
	if( F_SPECIFIED( tmp_value) ){
	    char buff[1024];
	    bool fvError = true;		
	    if( IsHSIOACCouple( pinDef ) ) {
		
		if (!evFloatGTEQ(fv_ac_l, tmp_value))
		    fvError = false;
		
		if (!evFloatLTEQ(fv_ac_h, tmp_value))
		    fvError = false;
		
		if( !fvError ) {
		    sprintf(buff, "ForceV AC Couple Min = %f Value= %f Max=%f", fv_ac_l, tmp_value, fv_ac_h );
		    StoreTextError( buff, "EVe_SerdesVoltagePpmu::ParamCheck");
		    return TRUE;
		}		    
	    } else {		    
		if (!evFloatGTEQ(fv_dc_l, tmp_value))
		    fvError = false;
		
		if (!evFloatLTEQ(fv_dc_h, tmp_value))
		    fvError = false;
		
		if( !fvError ) {
		    sprintf(buff, "ForceV DC Couple Min = %f Value= %f Max=%f", fv_dc_l, tmp_value, fv_dc_h );
		    StoreTextError( buff, "EVe_SerdesVoltagePpmu::ParamCheck");	    
		    return TRUE;
		}		    		    
	    }
	}
    } // site iterator
    return FALSE;
}

boolean BadParameterBPMUADC(int burstSample )
{
    char buff[1024];
    const int MAX_ADC_SAMPLE = 1024;

    if( F_SPECIFIED( burstSample ) ) {
	if((burstSample < 0) || (burstSample >= MAX_ADC_SAMPLE) ) {
	    sprintf(buff, "ADC Sample Min = 0 Value= %d Max= %d", burstSample, MAX_ADC_SAMPLE );
	    StoreTextError( buff, "EVe_SerdesVoltagePpmu::ParamCheck");	    
	    return TRUE;
	}
    }
    return FALSE;
}

#endif                  // #if !defined(TPA)

