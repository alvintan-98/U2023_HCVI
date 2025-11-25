/**********************************************************************
     Created:   Ted Johns
     Module:    FX1_EVe_SerdesCurrentPpmu.cxx
     Description:
     History:
***********************************************************************/

#include <etic/EVe_SerdesCurrentPpmu.hxx>
#include "include/etic/EVe_Validate.hxx"
#include <rtts_macros.h>

#ifdef TPA
#include <reg_exceptions.h>
#endif

#ifdef TPA

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

extern int ev_Serdes_PpmuMakeMeasurement(const EV_Pgid &pin_def, int iAverage, bool bParallel,
					 float del_val, bool isVoltMeas );

extern float get_HSIO_irange( int32 iRangeRawBits );

extern void  ev_Serdes_RestoreFromVoltMeaterMode   (const EV_Pgid &pin_def );

extern int32 ev_Serdes_GetBFaultRegStatus   ( const EV_Pgid &pin_def );

extern bool ev_HSIO_PPmuNotBusy   ( const EV_Pgid &Pgid,    int32 busyMask );
extern bool ev_HSIO_PPmuNotBusy_ch( const evTestCh &evChan, int32 busyMask );

extern ev_hsio_vcom_mode ev_Serdes_get_vcom_mode( const EV_Pgid & pin_def );

extern void ev_Serdes_enter_vcom_mode_ch(int32 tChan );
extern void ev_Serdes_enter_vcom_mode( const EV_Pgid &pin_def );

extern void serdes_enter_dut_safe(const EV_Pgid& pin_def ) ;
extern void serdes_exit_dut_safe(const EV_Pgid& pin_def );

extern void serdes_set_inh(const EV_Pgid& pin_def, bool update );

       boolean serdes_get_current_ppmu(const EV_Pgid& pin_def,  ev_multi_float& value, 
				       float&         v_Range,  float&          i_Range, 
				       float&        clamp_lo,  float&          clamp_hi, 
				       ev_RTLS_on_off& state,   float&          user_delay );

void serdes_set_current_ppmu   ( const EV_Pgid&   pin_def,   const ev_multi_float& value,
				 float            v_range,   float           i_range,
				 float            clamp_lo,  float           clamp_hi,
				 ev_RTLS_on_off   state,     float           user_delay );


static void serdes_vcom_xfer_state(const EV_Pgid       &pin_def, ev_multi_float &value, 
	      			   float                v_range,          float i_range,
				   float               clamp_lo,          float clamp_hi,  
			           ev_RTLS_on_off         state,          float delay    );

static float EVe_Get_HSIO_IForceDelay( int iRangeBit , float iForce );
static void serdes_setIRange( const EV_Pgid& pin_def, const ev_multi_float& multi_value, 
                              float i_range, float &delay_value                    );

static void serdes_setForceI( const EV_Pgid& pin_def, const ev_multi_float& multi_value, float delay_value );

static void EV_HSIO_Set_Ppmu_Flag( const EV_Pgid &Pgid, bool ppmu_flag );

void EVe_SerdesCurrentPpmu::
Execute()
{

    if (Action == GET_PPMU ) {
	
	Region_Timer rt( "EVe_CurrentPmu::Execute -- GET_PPMU", __FILE__, __LINE__, this );
        RTTS_TRACE8(EV_GET_CURRENT_PMU,"EVe_SerdesCurrentPpmu::Execute-GET(%d, 0x%08X, 0x%08X, 0x%08X, 0x%08X, 0x%08X, 0x%08X, 0x%08X)",
		    (int)PinDef, &Value, &I_Range, &V_Range, &Clamp_Lo, &Clamp_Hi, &State, &Delay);

	serdes_get_current_ppmu(PinDef, Value,  V_Range, I_Range, Clamp_Lo, Clamp_Hi, State, Delay);
	
	RTTS_TRACE0(EV_GET_CURRENT_PMU,"EVe_SerdesCurrentPpmu::Execute-GET complete");	

    } else if ( Action == SET_PPMU ) {
        Region_Timer rt( "EVe_SerdesCurrentPmu::Execute -- SET_PPMU", __FILE__, __LINE__, this );
	
	ev_hsio_vcom_mode vcom_mode = ev_Serdes_get_vcom_mode( PinDef );
	if( (vcom_mode == EV_DCL_E_VCOM_D_PPMU_D) || (vcom_mode == EV_DCL_E_VCOM_D_PPMU_E) ||
            (vcom_mode == EV_DCL_D_VCOM_D_PPMU_D) || (vcom_mode == EV_DCL_D_VCOM_D_PPMU_E)  ) {
	    bool ppmu_flg = true;
	    
	    if( State == APPLY ) {
		if( vcom_mode == EV_DCL_D_VCOM_D_PPMU_D )
		    serdes_exit_dut_safe( PinDef );
		ppmu_flg  = true;
	    }
		
	    serdes_set_current_ppmu( PinDef,    Value,     V_Range,   I_Range, 
				     Clamp_Lo,  Clamp_Hi,  State,     Delay     );

	   if ( State == REMOVE ) {
		if( vcom_mode == EV_DCL_D_VCOM_D_PPMU_E )
		    serdes_enter_dut_safe( PinDef );
		ppmu_flg  = false;
	    }

	    if( (State == APPLY ) || (State == REMOVE ) )
		EV_HSIO_Set_Ppmu_Flag(   PinDef,    ppmu_flg );	
	} 
	else {
	    serdes_vcom_xfer_state( PinDef,   Value,    V_Range, I_Range,
			            Clamp_Lo, Clamp_Hi, State,   Delay    );
	    
	    
	}

    } else if ( Action == MEASURE_PPMU ) {
	Region_Timer rt( "EVe_SerdesCurrentPmu::Execute -- MEASURE_PPMU", __FILE__, __LINE__, this );
	
	RTTS_TRACE4(EV_MEASURE_CURRENT_PPMU,"EVe_serdesCurrentPmu::Execute-MEASURE_PPMU(%d, %g, %d, %g)",
		    (int)PinDef, I_Range, Average, Delay);
	
	Measure_current_ppmu();
	RTTS_TRACE0(EV_MEASURE_CURRENT_PPMU,"EVe_SerdesCurrentPmu::Execute-MEASURE_PPMU complete");
    } else if ( Action == TEST_PPMU ) {
        Region_Timer rt( "EVe_SerdesCurrentPmu::Execute -- TEST_PPMU", __FILE__, __LINE__, this );
	
	RTTS_TRACE7(EV_TEST_CURRENT_PPMU,"EVe_SerdesCurrentPmu::Execute-TEST_PPMU(%d, %f, %f, %f, %d, %f, %d)",
		    (int)PinDef, (float)Lo_Lim, (float)Hi_Lim, I_Range, Average, Delay, State);
	Test_current_ppmu();
	RTTS_TRACE0(EV_TEST_CURRENT_PPMU,"EVe_SerdesCurrentPmu::Execute-TEST_PPMU complete");	
    }
}

void 
EVe_SerdesCurrentPpmu::Measure_current_ppmu() {

    int dummy_rng =0, currPin = 0;
    evTestCh TestChan;
    tr_float_t delay_sys =0.0, user_delay = 0.0;
    
    if(F_SPECIFIED(Delay))
	user_delay  = Delay;

    serdes_setIRange( PinDef, Value, I_Range, delay_sys );
    ev_HSIO_PPmuNotBusy( PinDef, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			         EVr_HSIO_ANY_BUSY           |
			         EVr_HSIO_DAC_BUSY             );    

    ev_delay(delay_sys + user_delay);

    if( MeasMethod == MM_NC ) {
	ev_Serdes_PpmuMakeMeasurement( PinDef, Average, true,   Delay, false );
	
    } else if ( MeasMethod == SERIAL ) {
	ev_Serdes_PpmuMakeMeasurement( PinDef, Average, false,  Delay, false );
	
    } else { // PARALLEL or GANGED 
	ev_Serdes_PpmuMakeMeasurement( PinDef, Average, true,   Delay, false );
	if( MeasMethod == GANGED )
	    GangedMeas = TRUE;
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

	    int tIdx = TestChan -  HSIOTX1P;
	    Measurement[siteIndex] += RetVal;
	    Result[siteIndex]       = TRUE;
	    MeasVal[tIdx]           = RetVal;       
	    ResultAttr[tIdx]        = TRUE;   
	}
    }
}

void
EVe_SerdesCurrentPpmu::Test_current_ppmu() {
    
    Measure_current_ppmu();

    int currPin = 0;
    evTestCh TestChan;
    // judgement of measurement result
    TPAPinIterator NewPinLoop (PinDef);

    if(MeasMethod == GANGED ) {
	GangedMeas = TRUE;
	ev_PackedSiteIterator iter (cxt -> ActiveSites);
	for (ev_SiteNumber siteindex = iter.Start (); !iter.Done (); siteindex = iter.Next ()) {
	    tr_float_t low_limit     = Lo_Lim.GetValue(siteindex);
	    tr_float_t high_limit    = Hi_Lim.GetValue(siteindex);
	    if (F_SPECIFIED(low_limit))
		if (Measurement[siteindex] < low_limit) {
		    Result[siteindex] = FALSE;
		}
	    if (F_SPECIFIED(high_limit))
		if (Measurement[siteindex] > high_limit) {
		    Result[siteindex] = FALSE;
		}
	}	       
    } 
    else {
			
	while ((currPin = NewPinLoop.Next()) != TR_NULL_PIN) {
	    TPASinglePinIterator SLoop(currPin);
	    while ((TestChan = SLoop.Next()) != TR_NULL_PIN){
		int siteIndex = SLoop.GetSite();
		tr_float_t low_limit  = Lo_Lim.GetValue(siteIndex);
		tr_float_t high_limit = Hi_Lim.GetValue(siteIndex);	    
		int tIdx = TestChan -  HSIOTX1P;
		
		if (F_SPECIFIED(low_limit)) {
		    if (MeasVal[tIdx] < low_limit) {
			ResultAttr[tIdx]   = FALSE;
			Result[siteIndex]  = FALSE;
		    }
		}
		if (F_SPECIFIED(high_limit)) {
		    if (MeasVal[tIdx] > high_limit) {
			ResultAttr[tIdx]  = FALSE;
			Result[siteIndex] = FALSE;
		    }
		}
	    }
	}
    }
}

boolean serdes_get_current_ppmu( const EV_Pgid& pin_def,  ev_multi_float& multi_value, 
				 float&         v_Range,  float&          i_Range, 
				 float&        clamp_lo,  float&          clamp_hi, 
				 ev_RTLS_on_off& state,   float&          user_delay     )
{
    
    RTTS_TRACE8(EV_GET_CURRENT_PMU,"EVe_SerdesCurrentPpmu::Execute-GET(%d, 0x%08X, 0x%08X, 0x%08X, 0x%08X, 0x%08X, 0x%08X, 0x%08X)",
		(int)pin_def, &multi_value, i_Range, &v_Range, &clamp_lo, &clamp_hi, &state, &user_delay);

    boolean        ret_val   = TRUE;
    ev_multi_int32 dummy_rng = 0;
    int32          iRangeRaw = TR_NO_INT;
    
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY );

    if( !ev_conf.HSIO_State.GetHSIOVClampLoValByPgid( pin_def, clamp_lo ) )
	clamp_lo = TR_NO_FLOAT;

    if( !ev_conf.HSIO_State.GetHSIOVClampHiValByPgid( pin_def, clamp_hi ) )
	clamp_hi = TR_NO_FLOAT;

    if( (clamp_hi == TR_NO_FLOAT)  || ( clamp_hi == TR_MULTI_FLOAT ) ||
	(clamp_lo == TR_NO_FLOAT ) || ( clamp_lo == TR_MULTI_FLOAT) ) {
	ret_val = FALSE;
    }

    iRangeRaw = evRead( BPMUIRANGE, pin_def, iRangeRaw );
    if( iRangeRaw == TR_MULTI_INT )
	ret_val = FALSE;

    iRangeRaw = iRangeRaw & EVr_HSIO_PPMU_IRANGE_MASK;  
    i_Range   = get_HSIO_irange( iRangeRaw );

    evRead( BPMUIF, pin_def, multi_value, dummy_rng );
    v_Range = EV_HSIO_PPMU_VR1_H;  // only single v range will be supported for this instrument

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
		stateMode = (ev_RTLS_on_off)ev_conf.HSIO_State.GetHSIOIFState(tChan);
		if( ii == 0 ) 
		    state = stateMode;
	        else {
		    if(  state != stateMode )
			ret_val = FALSE;
		}
	    }
	}

    RTTS_TRACE0(EV_GET_CURRENT_PMU,"EVe_SerdesCurrentPpmu::Execute-GET complete");
	
    return ret_val;
}


void serdes_set_current_ppmu( const EV_Pgid&   pin_def,  const ev_multi_float &multi_value,
			      float          /* v_range */,  float          i_range,
			      float            clamp_lo, float          clamp_hi,
			      ev_RTLS_on_off   state,    float          user_delay) {

    RTTS_TRACE7(TR_CURRENT_PPMU,"EVe_SerdesCurrentPmu::Execute-SET_PPMU(%d, %g, %g, %g, %g, %d, %g)",
		(int)pin_def, (float)multi_value, i_range, clamp_lo, clamp_hi, state, user_delay);    
    
    float iForceMin    = 0.0;
    int32 dummy_rng    = 0;
    ev_multi_int32 dummy_multi_rng = 0;

    float delay_value = 0.0;
    if( (state == POWER_UP) || (state == APPLY) || (state == CONN ) || 
	(state == OO_NC   ) || (state == REMOVE) ){
	
	bool dut_safe;
	if( ev_conf.HSIO_State.GetHSIODutSafeActStateByPgid( pin_def, dut_safe)) {
	    if( dut_safe == false ) 
		serdes_set_inh( pin_def, false );
	}

	if( (multi_value == ev_multi_float(0.0)) && (state != REMOVE) && (state != OO_NC) ){ 
	    // HiZ Mode
	    
	    // lowest Current range
	    evWrite( BPMUIRANGE, pin_def, EVr_HSIO_IRANGE_WE | EVr_HSIO_8MA_IRANGE );
	    evWrite( BPMUCFG, pin_def, 0x80 | EVr_HSIO_PPMU_VFORCE_MODE | EVr_HSIO_PPMU_VMEAS_MODE );	    
	    
	    // gate off PPMU
	    evWrite( BPMUDRVCFG, pin_def, EVr_HSIO_PPMUDRV_DIS_CONN );

	    if (TR_DEBUG(EV_CURRENT_PMU, BIT_0, 1) ) {
		int32 reg_val= ev_Serdes_GetBFaultRegStatus( pin_def );
		fprintf( stderr, "serdes_set_volt_meater BFAULT= 0x%x\n", reg_val );
	    }

	    ev_conf.HSIO_State.SetHSIOHiZStateByPgid( pin_def, true );
	    
	} else {
	    
	    // restore back from volmeter mode
	    ev_Serdes_RestoreFromVoltMeaterMode( pin_def );

	    if(F_SPECIFIED(clamp_lo) ) {
		evWrite( BPMUVCL, pin_def, clamp_lo );
		ev_conf.HSIO_State.SetHSIOVClampLoValByPgid( pin_def, clamp_lo );
		
	    }
	    if(F_SPECIFIED(clamp_hi) ) {
		evWrite( BPMUVCH, pin_def, clamp_hi );
		ev_conf.HSIO_State.SetHSIOVClampHiValByPgid( pin_def, clamp_hi );
	    } 

	    evWrite (BPMUIF, pin_def, iForceMin );

	    if(F_SPECIFIED(clamp_lo) ||(F_SPECIFIED(clamp_hi) ) ) {
		evWrite( BPMUCFG, pin_def, EVr_HSIO_PPMU_VCLAMP_ENA );
	    }

	    // set FI Mode
	    evWrite( BPMUCFG, pin_def, EVr_HSIO_PPMU_IFORCE_MODE );

	    if( state != OO_NC ) {
		evWrite( BPMUDRVCFG, pin_def, EVr_HSIO_PPMUDRV_CONN );
		//evWrite( BPMUDRVEN,  pin_def, 0x1 );
		
	    }

	    serdes_setIRange( pin_def, multi_value, i_range, delay_value );
	    serdes_setForceI( pin_def, multi_value, delay_value );
	    
	    // remote sense mode
	    evWrite( BPMUCFG,    pin_def, EVr_HSIO_PPMUCFG_SENSE_REMOTE );
	    evWrite( BPMUCHDIAG, pin_def, 0x1000 );

	}

	if( ev_conf.HSIO_State.GetHSIODutSafeActStateByPgid( pin_def, dut_safe)) {
	    if( dut_safe == false ) 
		serdes_set_inh( pin_def, true );
	}

	if (TR_DEBUG(EV_CURRENT_PMU, BIT_0, 0) ) {
	    int32 reg_val= ev_Serdes_GetBFaultRegStatus( pin_def );
	    fprintf( stderr, "serdes_set_current_ppmu BFAULT= 0x%x\n", reg_val );
	}

    } 
    
    if(state == REMOVE) {

	evWrite (BPMUIF, pin_def, iForceMin );
	if((state == REMOVE) || (state == DISCONN) || (state == POWER_DOWN)){
	    evWrite (BPMUIF, pin_def, iForceMin );	    
	    evWrite (BPMUIRANGE, pin_def, EVr_HSIO_IRANGE_WE | EVr_HSIO_8MA_IRANGE );

	}	
	evWrite( BPMUDRVCFG, pin_def, EVr_HSIO_PPMUDRV_DIS_CONN );
	if (TR_DEBUG(EV_CURRENT_PMU, BIT_0, 1) ) {
	    int32 reg_val= ev_Serdes_GetBFaultRegStatus( pin_def );
	    fprintf( stderr, "serdes_disconnect_current_ppmu BFAULT= 0x%x\n", reg_val );
	}
	
	ev_conf.HSIO_State.SetHSIOHiZStateByPgid( pin_def, false );    

    }    	
    ev_conf.HSIO_State.SetHSIOIFStateByPgid( pin_def, (int) state );	
    
    
    if (F_SPECIFIED (user_delay)) {
	ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |			             
			              EVr_HSIO_DAC_BUSY           |
			              EVr_HSIO_ANY_BUSY             );
	ev_delay (user_delay);  
    }
    RTTS_TRACE0(TR_CURRENT_PPMU,"EVe_SerdesCurrentPmu::Execute-SET_PPMU complete");	    
}

void serdes_setIRange(const EV_Pgid& pin_def, const ev_multi_float& multi_value, float i_range, float &delay_value)
{
    
    if (i_range == TR_AUTO_RANGE){
	evWrite ( BPMUIRANGE,  pin_def,  EVr_HSIO_IRANGE_WE | EVr_HSIO_32MA_IRANGE); 
	delay_value = EVe_Get_HSIO_IForceDelay( EVr_HSIO_PPMU_IR7_RANGE, TR_NO_FLOAT );
    }
    else if (F_SPECIFIED (i_range)){
	float curr_range = FLOAT_ABSOLUTE (i_range);
	int rangeIndex = 0;
	for ( rangeIndex = 0; rangeIndex < ev_HSIO_MaxIRangeIndex; rangeIndex++)
	    if (curr_range <= ev_HSIO_IRangeVals[rangeIndex])
		break; 
	evWrite (BPMUIRANGE, pin_def,  EVr_HSIO_IRANGE_WE | ev_HSIO_IRangeBits[rangeIndex]);
	delay_value = EVe_Get_HSIO_IForceDelay(ev_HSIO_IRangeBits[rangeIndex], TR_NO_FLOAT ); 
    }
    else { 
	// if user has not specified current force range
	// get the current range based on the force value
	float value = TR_NO_FLOAT;
	ev_multi_float::GT_State value_state = multi_value.GetState();		
	ev_SiteIterator SiteIter(cxt -> ActiveSites);
	ev_SiteNumber FirstSite = SiteIter.Start();
	if (value_state != ev_multi_float::GT_NO_CHANGE) 
	    value = multi_value.GetValue(FirstSite);
	
	float local_i_range = FLOAT_ABSOLUTE (value); 
	int rangeIndex = 0;
	for ( rangeIndex = 0; rangeIndex < ev_HSIO_MaxIRangeIndex; rangeIndex++)
	    if (local_i_range <= ev_HSIO_IRangeVals[rangeIndex])  
		break;
	evWrite (BPMUIRANGE, pin_def,  EVr_HSIO_IRANGE_WE | ev_HSIO_IRangeBits[rangeIndex]);
	delay_value = EVe_Get_HSIO_IForceDelay(ev_HSIO_IRangeBits[rangeIndex], value ); 
    }	    	    
}

void serdes_setForceI( const EV_Pgid& pin_def, const ev_multi_float& multi_value, float delay_value )
{
    ev_multi_int32 dummy_multi_rng = 0;    
    ev_multi_float temp_multi_value = multi_value;
    if (temp_multi_value != ev_multi_float(TR_NO_FLOAT)){
	if (temp_multi_value.GetState () != ev_multi_float::GT_NO_CHANGE)   // Program the force value
	    evWrite (BPMUIF, pin_def, temp_multi_value, dummy_multi_rng);
	ev_delay(delay_value); // Set the delay based on the force range
    }
}

float EVe_Get_HSIO_IForceDelay( int iRangeBit, float iForce )
{
    const float FIMV_Volt = 1.0;
    float ret_val = 0.0;

    if( iForce != TR_NO_FLOAT ) {

	ret_val = (FIMV_Volt / iForce * 1.0E-7) +  100.0E-6;

    } else {
	switch( iRangeBit) {
	case EVr_HSIO_PPMU_IR6_RANGE:
	    // 8 mA range
	    ret_val = (FIMV_Volt / 8.0E-3  * 1.0E-7) + 100.0E-6;
	    break;
	case EVr_HSIO_PPMU_IR7_RANGE:
	    // 32 mA range
	    ret_val = (FIMV_Volt / 32.0E-3 * 1.0E-7) + 100.0E-6;
	    break;
	default:
	    break;
	}
    }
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

void serdes_vcom_xfer_state(const EV_Pgid       &pin_def, ev_multi_float &value, 
				  float          v_range,          float i_range,
				  float          clamp_lo,         float clamp_hi,  
			          ev_RTLS_on_off state,            float delay    )
{
    TPAPinIterator pin_iter (pin_def);    
    int           Pin;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {

	HSIO_Event event;
    
	event.ppmu_op   = true;
	event.ppmu_fv   = false;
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

#endif

#if !defined(TPA)

extern boolean IsHSIOPinType(const EV_Pgid& Pgid, const char *funcName);

static boolean BadParameterBPMUADC(int burstSample );

boolean EVe_SerdesCurrentPpmu::
ParamCheck() const
{
    boolean ret_val = TRUE;
    
    
    if(ETIC_NEED_PARAM_CHECK()) {

	if( !IsHSIOPinType(PinDef, "EVe_SerdesCurrentPpmu::ParamCheck" )) 
	    ret_val = FALSE;
	
	if( BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) )
	    ret_val = FALSE;	 	

    }

    if(ETIC_NEED_PARAM_CHECK() && Action== SET_PPMU ){
	if( BadParameter((reg_names)EVp_UNIT_C,(int)State,PinDef) ||
	    BadParameter((reg_names)BPMUIF, Value, PinDef )       ||
	    BadParameter((reg_names)EVp_DLY,Delay,PinDef))
	    ret_val = FALSE;

    }

    if(ETIC_NEED_PARAM_CHECK() && Action== TEST_PPMU ){
	if(  BadParameter((reg_names)EVp_UNIT_C,(int)State,PinDef) ||
	     BadParameterBPMUADC( Average )                        ||
	     BadParameter((reg_names)BPMUIRANGE, I_Range, PinDef)  ||
	     BadParameter((reg_names)EVp_FLT_VAL,Lo_Lim,PinDef)    ||
	     BadParameter((reg_names)EVp_FLT_VAL,Hi_Lim,PinDef)    ||
	     BadParameter((reg_names)EVp_DLY,Delay,PinDef))
	    ret_val = FALSE;
    }

    if(ETIC_NEED_PARAM_CHECK() && Action== MEASURE_PPMU){
	if( BadParameter((reg_names)EVp_UNIT_C,(int)State,PinDef) ||
	    BadParameter((reg_names)BPMUADC,Average,PinDef)       ||
	    BadParameter((reg_names)BPMUIRANGE, I_Range, PinDef)  ||
	    BadParameter((reg_names)EVp_DLY,Delay,PinDef))
	    ret_val = FALSE;
    }
    return ret_val;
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



#endif   	// #if !defined(TPA)
