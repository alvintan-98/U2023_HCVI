/* *****************************************************************************

    File: FX1_ev_tester_hsio_config.cxx

    Created: Rajshri

    Purpose: Routines to setup and initialize static and dynamic configurations.

    History:

   ***************************************************************************** */

#include <tpa_context.h>
#include <stdarg.h>
#include <byteswap.h>
#include <evHsioIterators.hxx>
#include <math.h>

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

/* *****************************************************************************/

HSIO_Event::HSIO_Event( const HSIO_Event &src )
{
    dut_op     = src.dut_op;
    dut_flg    = src.dut_flg;
    vcom_op    = src.vcom_op;
    vcom_flg   = src.vcom_flg;
    ppmu_op    = src.ppmu_op;
    ppmu_fv    = src.ppmu_fv;
    v_range    = src.v_range;
    i_range    = src.i_range;
    clamp_lo   = src.clamp_lo;
    clamp_hi   = src.clamp_hi;
    state      = src.state;
    user_delay = src.user_delay ;
    mvalue     = src.mvalue;

}



HSIO_Event::HSIO_Event( bool   idut_op,   bool   idut_flg,   
                        bool   ivcom_op,  bool   ivcom_flg, bool   ippmu_op,
			bool   ippmu_fv,  float  iv_range,  float  ii_range,
			float  iclamp_lo, float  iclamp_hi, int    istate,
			float  iuser_delay, ev_multi_float imvalue ):
    dut_op(idut_op), dut_flg(idut_flg),
    vcom_op(ivcom_op), vcom_flg(ivcom_flg), ppmu_op(ippmu_op), 
    ppmu_fv(ippmu_fv), v_range(iv_range), i_range(ii_range), 
    clamp_lo(iclamp_lo), clamp_hi(iclamp_hi), state(istate),
    user_delay(iuser_delay), mvalue(imvalue)
{
    
    
    
}

int HSIO_Event::GetEventNum() const
{ 
    int nreslt =0;

    nreslt = (dut_op << 0x2 ) | (vcom_op << 0x1 ) | ppmu_op;
    nreslt = nreslt & ( BIT_2 | BIT_1 | BIT_0 );
    return ( nreslt );
}

/* *************************************************************************** */
extern void ev_Serdes_enter_vcom_mode_ch (int32 tChan );
extern void ev_Serdes_exit_vcom_mode_ch  (int32 tChan );
extern void ev_Serdes_enter_vcom_mode(const EV_Pgid &pin_def );
extern void ev_Serdes_exit_vcom_mode(const EV_Pgid &pin_def );

extern void serdes_set_voltage_ppmu    ( const EV_Pgid& pin_def,  const ev_multi_float& value, 
					 float          v_range,  float           i_range,
					 float          clamp_lo, float           clamp_hi,  
					 ev_RTLS_on_off state,    float           delay    );

extern void serdes_set_current_ppmu   ( const EV_Pgid&   pin_def,   const ev_multi_float& value,
					float            v_range,   float           i_range,
					float            clamp_lo,  float           clamp_hi,
					ev_RTLS_on_off   state,     float           user_delay );

/*extern void serdes_connect_pins   (     const EV_Pgid& pin_def,    ev_RTLS_serdes_relays relay_cntl,
                                        tr_float_t       user_delay);
*/
/* extern void serdes_disconnect_pins(     const EV_Pgid&   pin_def,   ev_RTLS_serdes_relays relay_cntl,
				        tr_float_t       user_delay);
*/
extern void serdes_enter_dut_safe(const EV_Pgid& pin_def );
extern void serdes_exit_dut_safe (const EV_Pgid& pin_def );

////////////////////////////////////////////////////////////////////////////////////////////
int32 ev_HSIO_No_Op( int pgid,  const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_No_Op Pgid=%d", (int)pgid);
    int  e_num =  src.GetEventNum();
    int  istate=  ev_conf.HSIO_State.GetHSIOVComModeByPgid( pgid );
    bool invalidFlg = false;
    
    TR_DEBUG3(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_No_Op Pgid=%d state=%d event=%d", 
	      (int)pgid, (int)istate, e_num );
    if( (e_num != 1) || (e_num != 2 ) || (e_num != 4 ) )
	invalidFlg = true;

    tr_assert( invalidFlg == true );
    return EV_DCL_D_VCOM_D_PPMU_D;
}

int32 ev_HSIO_s_0_event_1( int pgid, const HSIO_Event &src )
{
    int32 rtn = 0;
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_0_event_1 Pgid=$d", (int)pgid);

    if( src.state == APPLY ) {
	rtn = EV_DCL_D_VCOM_D_PPMU_E;
	serdes_exit_dut_safe( pgid );
    }

    else if(  src.state == REMOVE )
	rtn = EV_DCL_D_VCOM_D_PPMU_D;

    if( src.ppmu_fv ) {
	serdes_set_voltage_ppmu( pgid,                src.mvalue, 
				 src.v_range,         src.i_range,
			         src.clamp_lo,        src.clamp_hi,  
				 (ev_RTLS_on_off)(src.state), src.user_delay    );

    } else {
	serdes_set_current_ppmu( pgid,                src.mvalue,
				 src.v_range,         src.i_range,
				 src.clamp_lo,        src.clamp_hi,
				 (ev_RTLS_on_off)src.state, src.user_delay );

    }

    return rtn;
}

int32 ev_HSIO_s_0_event_2( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_0_event_2 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.vcom_flg ) {
	TPAPinIterator pin_iter (pgid);    
	int           Pin;
	evPin         TempPin;
	while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    ev_SiteIterator site_iter (cxt ->ActiveSites );
	    for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
		int32 tChan    = TempPin.MapToTestCh(site);
		int32 tAdjChan = tChan ^ 0x3;	
		ev_conf.HSIO_State.SetHSIOVComFlag( tAdjChan, true );
		
	    }
	}
       
	rtn = EV_DCL_D_VCOM_E_PPMU_D;
    }
    else
	rtn = EV_DCL_D_VCOM_D_PPMU_D;

    return rtn;
}


int32 ev_HSIO_s_0_event_4( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_0_event_d Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.dut_flg ) {
	serdes_exit_dut_safe( pgid );
	//serdes_connect_pins( pgid, EV_SERDES_DCL, src.user_delay );
	rtn = EV_DCL_E_VCOM_D_PPMU_D;
    } else {
	rtn = EV_DCL_D_VCOM_D_PPMU_D;
    } 
    return rtn;
}


int32 ev_HSIO_s_1_event_1( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_1_event_1 Pgid=%d", (int)pgid);

    int32 rtn = 0;
    if( src.ppmu_fv ) {
	serdes_set_voltage_ppmu( pgid,                src.mvalue, 
				 src.v_range,         src.i_range,
			         src.clamp_lo,        src.clamp_hi,  
				 (ev_RTLS_on_off)(src.state), src.user_delay    );

    } else {
	serdes_set_current_ppmu( pgid,                src.mvalue,
				 src.v_range,         src.i_range,
				 src.clamp_lo,        src.clamp_hi,
				 (ev_RTLS_on_off)src.state, src.user_delay );
    }

    if( src.state == APPLY )
	rtn = EV_DCL_D_VCOM_D_PPMU_E;
    else if(  src.state == REMOVE ) {
	serdes_enter_dut_safe( pgid );
	rtn = EV_DCL_D_VCOM_D_PPMU_D;
    }

    return rtn;
}

int32 ev_HSIO_s_1_event_2( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_1_event_2 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.vcom_flg ) {
	TPAPinIterator pin_iter (pgid);    
	int           Pin;
	evPin         TempPin;
	while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    ev_SiteIterator site_iter (cxt ->ActiveSites );
	    for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
		int32 tChan    = TempPin.MapToTestCh(site);
		int32 tAdjChan = tChan ^ 0x3;
			
		ev_conf.HSIO_State.SetHSIOVComFlag( tAdjChan, true );
		
	    }
	}
	rtn = EV_DCL_D_VCOM_E_PPMU_E;
    }
    else
	rtn = EV_DCL_D_VCOM_D_PPMU_E;

    return rtn;
}

int32 ev_HSIO_s_1_event_4( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_1_event_d Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.dut_flg ) {

	  //serdes_connect_pins( pgid, EV_SERDES_DCL, src.user_delay );
	rtn = EV_DCL_E_VCOM_D_PPMU_E;

    } else {

	rtn = EV_DCL_D_VCOM_D_PPMU_E;  
    }
    return rtn;
}


int32 ev_HSIO_s_2_event_1( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_2_event_1 Pgid=%d", (int)pgid);
    int32 rtn = 0;

    if( src.state == APPLY ){

	serdes_exit_dut_safe( pgid );

	// exit vcom enter ppmu active CB
	evWrite( BPMUCFG,     pgid, EVr_HSIO_PPMUCFG_SENSE_REMOTE );
	evWrite( BPMUCHDIAG,  pgid, EVr_HSIO_CHDIAG_SENSE_REMOTE  );
	
	if( src.ppmu_fv ) {
	    serdes_set_voltage_ppmu( pgid,                src.mvalue, 
				     src.v_range,         src.i_range,
				     src.clamp_lo,        src.clamp_hi,  
				     (ev_RTLS_on_off)(src.state), src.user_delay    );
	    
	} else {
	    serdes_set_current_ppmu( pgid,                src.mvalue,
				     src.v_range,         src.i_range,
				     src.clamp_lo,        src.clamp_hi,
				     (ev_RTLS_on_off)src.state, src.user_delay );
	}
	rtn = EV_DCL_D_VCOM_E_PPMU_E;
    }
    else if( src.state == OO_NC ){
	
	rtn = EV_DCL_D_VCOM_E_PPMU_D;
    }
    else if( src.state == REMOVE ) {

	rtn = EV_DCL_D_VCOM_E_PPMU_D;
    }
    return rtn;
}

int32 ev_HSIO_s_2_event_2( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_2_event_2 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.vcom_flg ) {
	rtn = EV_DCL_D_VCOM_E_PPMU_D;
    } else {
	TPAPinIterator pin_iter (pgid);    
	int           Pin;
	evPin         TempPin;
	while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    ev_SiteIterator site_iter (cxt ->ActiveSites );
	    for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
		int32 tChan    = TempPin.MapToTestCh(site);
		int32 tAdjChan = tChan ^ 0x3;
			
		ev_conf.HSIO_State.SetHSIOVComFlag( tAdjChan, false );
		
	    }
	}
	rtn = EV_DCL_D_VCOM_D_PPMU_D;
    } 

    return rtn;
}

int32 ev_HSIO_s_2_event_4( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_2_event_d Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.dut_flg ) {
	serdes_exit_dut_safe( pgid );
	//serdes_connect_pins( pgid, EV_SERDES_DCL, src.user_delay );
	rtn = EV_DCL_E_VCOM_E_PPMU_D;
    } else {
	rtn = EV_DCL_D_VCOM_E_PPMU_D;
    }
    return rtn;
}


int32 ev_HSIO_s_3_event_1( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_3_event_1 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    
    if( src.ppmu_fv ) {
	serdes_set_voltage_ppmu( pgid,                src.mvalue, 
				 src.v_range,         src.i_range,
				 src.clamp_lo,        src.clamp_hi,  
				 (ev_RTLS_on_off)(src.state), src.user_delay    );
	
    } else {
	serdes_set_current_ppmu( pgid,                src.mvalue,
				 src.v_range,         src.i_range,
				 src.clamp_lo,        src.clamp_hi,
				 (ev_RTLS_on_off)src.state, src.user_delay );
    }

    if(( src.state == APPLY ) || ( src.state == OO_NC )) {
	
	rtn = EV_DCL_D_VCOM_E_PPMU_E;
    
    }
    else if ( src.state == REMOVE ) {

	// exit ppmu active and enter dut safe
	serdes_enter_dut_safe( pgid );
	rtn = EV_DCL_D_VCOM_E_PPMU_D;
    }

    return rtn;
}

int32 ev_HSIO_s_3_event_2( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_2_event_2 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.vcom_flg ) {
	rtn = EV_DCL_D_VCOM_E_PPMU_E;
    } else {
	TPAPinIterator pin_iter (pgid);    
	int           Pin;
	evPin         TempPin;
	while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    ev_SiteIterator site_iter (cxt ->ActiveSites );
	    for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
		int32 tChan    = TempPin.MapToTestCh(site);
		int32 tAdjChan = tChan ^ 0x3;
			
		ev_conf.HSIO_State.SetHSIOVComFlag( tAdjChan, false );
		
	    }
	}
	rtn = EV_DCL_D_VCOM_D_PPMU_E;
    }
    return rtn;
}


int32 ev_HSIO_s_3_event_4( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_3_event_d Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.dut_flg ) {
	  //serdes_connect_pins( pgid, EV_SERDES_DCL, src.user_delay );
	rtn = EV_DCL_E_VCOM_E_PPMU_E;
    } else {
	rtn = EV_DCL_D_VCOM_E_PPMU_E;
    }
    return rtn;
}

////////////////////////////////////////////////////////////

int32 ev_HSIO_s_4_event_1( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_4_event_1 Pgid=$d", (int)pgid);
    int32 rtn = 0;
    if( src.ppmu_fv ) {
	serdes_set_voltage_ppmu( pgid,                src.mvalue, 
				 src.v_range,         src.i_range,
			         src.clamp_lo,        src.clamp_hi,  
				 (ev_RTLS_on_off)(src.state), src.user_delay    );

    } else {
	serdes_set_current_ppmu( pgid,                src.mvalue,
				 src.v_range,         src.i_range,
				 src.clamp_lo,        src.clamp_hi,
				 (ev_RTLS_on_off)src.state, src.user_delay );

    }
    
    if( src.state == APPLY )
	rtn = EV_DCL_E_VCOM_D_PPMU_E;
    else if(  src.state == REMOVE )
	rtn = EV_DCL_E_VCOM_D_PPMU_D;

    return rtn;
}

int32 ev_HSIO_s_4_event_2( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_4_event_2 Pgid=%d", (int)pgid);
    int rtn = 0;
    if( src.vcom_flg ) {
	TPAPinIterator pin_iter (pgid);    
	int           Pin;
	evPin         TempPin;
	while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    ev_SiteIterator site_iter (cxt ->ActiveSites );
	    for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
		int32 tChan    = TempPin.MapToTestCh(site);
		int32 tAdjChan = tChan ^ 0x3;
		
		ev_Serdes_enter_vcom_mode_ch( tChan );
		ev_Serdes_enter_vcom_mode_ch( tAdjChan );
		
		ev_conf.HSIO_State.SetHSIOVComState( tAdjChan, (char)EV_DCL_E_VCOM_E_PPMU_D );
		
	    }
	}
	rtn = EV_DCL_E_VCOM_E_PPMU_D;
    } else
	rtn = EV_DCL_E_VCOM_D_PPMU_D;

    return rtn;
}


int32 ev_HSIO_s_4_event_4( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_4_event_4 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.dut_flg ) {
	rtn = EV_DCL_E_VCOM_D_PPMU_D;
	
    } else {
	rtn = EV_DCL_D_VCOM_D_PPMU_D;
	serdes_enter_dut_safe( pgid );
	//serdes_disconnect_pins( pgid, EV_SERDES_DCL, src.user_delay );
    }

    return rtn;
}

int32 ev_HSIO_s_5_event_1( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_5_event_1 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    
    if( src.ppmu_fv ) {
	serdes_set_voltage_ppmu( pgid,                src.mvalue, 
				 src.v_range,         src.i_range,
				 src.clamp_lo,        src.clamp_hi,  
				 (ev_RTLS_on_off)(src.state), src.user_delay    );
	
    } else {
	serdes_set_current_ppmu( pgid,                src.mvalue,
				 src.v_range,         src.i_range,
				 src.clamp_lo,        src.clamp_hi,
				 (ev_RTLS_on_off)src.state, src.user_delay );
    }
    
    if( src.state == APPLY )
	rtn = EV_DCL_E_VCOM_D_PPMU_E;
    else if(  src.state == REMOVE )
	rtn = EV_DCL_E_VCOM_D_PPMU_D;

    return rtn;
}

int32 ev_HSIO_s_5_event_2( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_5_event_2 Pgid=%d", (int)pgid);
    int rtn = 0;
    if( src.vcom_flg ) {
	TPAPinIterator pin_iter (pgid);    
	int           Pin;
	evPin         TempPin;
	while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    ev_SiteIterator site_iter (cxt ->ActiveSites );
	    for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
		int32 tChan    = TempPin.MapToTestCh(site);
		int32 tAdjChan = tChan ^ 0x3;	
		ev_conf.HSIO_State.SetHSIOVComState( tAdjChan, (char)EV_DCL_E_VCOM_E_PPMU_E );
		
	    }
	}

	rtn = EV_DCL_E_VCOM_E_PPMU_E;
    } else
	rtn = EV_DCL_E_VCOM_D_PPMU_E;
    return rtn;
}

int32 ev_HSIO_s_5_event_4( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_5_event_4 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.dut_flg ) {
	rtn = EV_DCL_E_VCOM_D_PPMU_E;
    } else {
	  //serdes_disconnect_pins( pgid, EV_SERDES_DCL, src.user_delay );		
	rtn = EV_DCL_D_VCOM_D_PPMU_E;
    } 
    return rtn;
}

int32 ev_HSIO_s_6_event_1( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_6_event_1 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.state == APPLY ){
	// exit vcom enter ppmu active CB

	// change sense
	evWrite( BPMUCFG,     pgid, EVr_HSIO_PPMUCFG_SENSE_REMOTE );
	evWrite( BPMUCHDIAG,  pgid, EVr_HSIO_CHDIAG_SENSE_REMOTE  );
	
	if( src.ppmu_fv ) {
	    serdes_set_voltage_ppmu( pgid,                src.mvalue, 
				     src.v_range,         src.i_range,
				     src.clamp_lo,        src.clamp_hi,  
				     (ev_RTLS_on_off)(src.state), src.user_delay    );
	    
	} else {		
	    serdes_set_current_ppmu( pgid,                src.mvalue,
				     src.v_range,         src.i_range,
				     src.clamp_lo,        src.clamp_hi,
				     (ev_RTLS_on_off)src.state, src.user_delay );
	}
	rtn = EV_DCL_E_VCOM_E_PPMU_E;
    }
    else if( src.state == OO_NC ){
	
	rtn = EV_DCL_E_VCOM_E_PPMU_D;
    }
    else if( src.state == REMOVE ){
	// no op
	rtn = EV_DCL_E_VCOM_E_PPMU_D;
    }
    return rtn;
}

int32 ev_HSIO_s_6_event_2( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_6_event_2 Pgid=%d", (int)pgid);
    if( !src.vcom_flg ) {
	TPAPinIterator pin_iter (pgid);    
	int           Pin;
	evPin         TempPin;
	while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    ev_SiteIterator site_iter (cxt ->ActiveSites );
	    for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
		int32 tChan    = TempPin.MapToTestCh(site);
		int32 tAdjChan = tChan ^ 0x3;	  
		
		ev_Serdes_exit_vcom_mode_ch( tAdjChan );
		ev_conf.HSIO_State.SetHSIOVComState( tAdjChan, (char)EV_DCL_E_VCOM_D_PPMU_D );

		ev_Serdes_exit_vcom_mode_ch( tChan );  
	    }
	}
	return EV_DCL_E_VCOM_D_PPMU_D;
    }
    return EV_DCL_E_VCOM_E_PPMU_D;
}

int32 ev_HSIO_s_6_event_4( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_6_event_4 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.dut_flg ) {
	rtn = EV_DCL_E_VCOM_E_PPMU_D;
    } else {
	
	// disable vcom 
	ev_Serdes_exit_vcom_mode( pgid );
	serdes_enter_dut_safe( pgid );
	//serdes_disconnect_pins( pgid, EV_SERDES_DCL, src.user_delay );			     				    
	rtn = EV_DCL_D_VCOM_D_PPMU_D;
    } 
    return rtn;

}

int32 ev_HSIO_s_7_event_1( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_7_event_1 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    
    if( src.ppmu_fv ) {
	serdes_set_voltage_ppmu( pgid,                src.mvalue, 
				 src.v_range,         src.i_range,
				 src.clamp_lo,        src.clamp_hi,  
				 (ev_RTLS_on_off)(src.state), src.user_delay    );
	
    } else {
	serdes_set_current_ppmu( pgid,                src.mvalue,
				 src.v_range,         src.i_range,
				 src.clamp_lo,        src.clamp_hi,
				 (ev_RTLS_on_off)src.state, src.user_delay );
    }
    
    if(( src.state == APPLY ) || ( src.state == OO_NC )) {
	
	rtn = EV_DCL_E_VCOM_E_PPMU_E;
    
    }
    else if ( src.state == REMOVE ) {
	// exit ppmu active and enter vcom active
	ev_Serdes_enter_vcom_mode( pgid );
	rtn = EV_DCL_E_VCOM_E_PPMU_D;
    }

    return rtn;
}

int32 ev_HSIO_s_7_event_2( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_7_event_2 Pgid=%d", (int)pgid);
    if( !src.vcom_flg ) {
	TPAPinIterator pin_iter (pgid);    
	int           Pin;
	evPin         TempPin;
	while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    ev_SiteIterator site_iter (cxt ->ActiveSites );
	    for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
		int32 tChan    = TempPin.MapToTestCh(site);
		int32 tAdjChan = tChan ^ 0x3;	  
		
	
		ev_conf.HSIO_State.SetHSIOVComState( tAdjChan, (char)EV_DCL_E_VCOM_D_PPMU_E );
		
	
	    }
	}
	return EV_DCL_E_VCOM_D_PPMU_E;
    }
    
    return EV_DCL_E_VCOM_E_PPMU_E;
}

int32 ev_HSIO_s_7_event_4( int pgid, const HSIO_Event &src )
{
    TR_DEBUG1(EV_TEST_VOLTAGE_PMU, BIT_1,0, "ev_HSIO_s_7_event_4 Pgid=%d", (int)pgid);
    int32 rtn = 0;
    if( src.dut_flg ) {
	rtn = EV_DCL_E_VCOM_E_PPMU_E;
    } else {
	// disconnect from dcl
	//serdes_disconnect_pins( pgid, EV_SERDES_DCL, src.user_delay );			     				    
	rtn = EV_DCL_D_VCOM_E_PPMU_E;
    } 
    return rtn;
}

/* *************************************************************************** */
EV_TpaDConfig::ev_HSIO_State::
ev_HSIO_State()
{
    int    ii, jj;
    memset (HSIO_MA_State,    0, sizeof (HSIO_MA_State));
    memset (HSIO_VF_State,    0, sizeof (HSIO_VF_State));
    memset (HSIO_IF_State,    0, sizeof (HSIO_IF_State));
    memset (HSIO_DRV_MD,      0, sizeof (HSIO_DRV_MD));

    for( ii=0; ii < EV_HSIO_MAX_LANE_CHANNEL; ii++ ) {	
	HSIO_VTERM_Val[ii] = TR_NO_FLOAT;
	HSIO_VSFT_Val [ii] = TR_NO_FLOAT;
    }

    for( ii=0; ii < EV_NUM_HSIO_PINS; ii++ ) {	
	HSIO_VCOM_Val  [ii] = TR_NO_FLOAT;
	HSIO_BPMUVF_Val[ii] = TR_NO_FLOAT;
	HSIO_BPMUIF_Val[ii] = TR_NO_FLOAT;
	HSIO_VCL_HI_Val[ii] = TR_NO_FLOAT;
	HSIO_VCL_LO_Val[ii] = TR_NO_FLOAT;
	
	HSIO_VF_State  [ii] = (int)REMOVE;
	HSIO_IF_State  [ii] = (int)REMOVE;
	HSIO_DRV_MD    [ii] = EV_SERDES_DM_PATTERN;
    }    


    for( ii=0; ii < EV_VCOM_MODE_LAST; ii++ )
	for( jj=0; jj < 8; jj++ )
	    State_Tbl [ii][jj] = &ev_HSIO_No_Op;

    State_Tbl[EV_DCL_D_VCOM_D_PPMU_D][1] = &ev_HSIO_s_0_event_1;
    State_Tbl[EV_DCL_D_VCOM_D_PPMU_D][2] = &ev_HSIO_s_0_event_2;
    State_Tbl[EV_DCL_D_VCOM_D_PPMU_D][4] = &ev_HSIO_s_0_event_4;

    State_Tbl[EV_DCL_D_VCOM_D_PPMU_E][1] = &ev_HSIO_s_1_event_1;
    State_Tbl[EV_DCL_D_VCOM_D_PPMU_E][2] = &ev_HSIO_s_1_event_2;
    State_Tbl[EV_DCL_D_VCOM_D_PPMU_E][4] = &ev_HSIO_s_1_event_4;

    State_Tbl[EV_DCL_D_VCOM_E_PPMU_D][1] = &ev_HSIO_s_2_event_1;
    State_Tbl[EV_DCL_D_VCOM_E_PPMU_D][2] = &ev_HSIO_s_2_event_2;
    State_Tbl[EV_DCL_D_VCOM_E_PPMU_D][4] = &ev_HSIO_s_2_event_4;

    State_Tbl[EV_DCL_D_VCOM_E_PPMU_E][1] = &ev_HSIO_s_3_event_1;
    State_Tbl[EV_DCL_D_VCOM_E_PPMU_E][2] = &ev_HSIO_s_3_event_2;
    State_Tbl[EV_DCL_D_VCOM_E_PPMU_E][4] = &ev_HSIO_s_3_event_4;
    

    State_Tbl[EV_DCL_E_VCOM_D_PPMU_D][1] = &ev_HSIO_s_4_event_1;
    State_Tbl[EV_DCL_E_VCOM_D_PPMU_D][2] = &ev_HSIO_s_4_event_2;
    State_Tbl[EV_DCL_E_VCOM_D_PPMU_D][4] = &ev_HSIO_s_4_event_4;
    
    State_Tbl[EV_DCL_E_VCOM_D_PPMU_E][1] = &ev_HSIO_s_5_event_1;
    State_Tbl[EV_DCL_E_VCOM_D_PPMU_E][2] = &ev_HSIO_s_5_event_2;
    State_Tbl[EV_DCL_E_VCOM_D_PPMU_E][4] = &ev_HSIO_s_5_event_4;
    
    State_Tbl[EV_DCL_E_VCOM_E_PPMU_D][1] = &ev_HSIO_s_6_event_1;
    State_Tbl[EV_DCL_E_VCOM_E_PPMU_D][2] = &ev_HSIO_s_6_event_2;
    State_Tbl[EV_DCL_E_VCOM_E_PPMU_D][4] = &ev_HSIO_s_6_event_4;
    
    State_Tbl[EV_DCL_E_VCOM_E_PPMU_E][1] = &ev_HSIO_s_7_event_1;
    State_Tbl[EV_DCL_E_VCOM_E_PPMU_E][2] = &ev_HSIO_s_7_event_2; 
    State_Tbl[EV_DCL_E_VCOM_E_PPMU_E][4] = &ev_HSIO_s_7_event_4;    
}

EV_TpaDConfig::ev_HSIO_State::
~ev_HSIO_State()
{

}

// UHSIO
// void  EV_TpaDConfig::ev_HSIO_State::
// InitHSIOCoupling()
// {
//     for( int ii=0; ii < EV_NUM_HSIO_PINS; ii++ )
// 	HSIO_MA_State[ii] = HSIO_MA_State[ii] & 0xfffffff0;
// }

// UHSIO
// void  EV_TpaDConfig::ev_HSIO_State::
// SetHSIOCouplingArray (char (&coupling_array)[EV_NUM_HSIO_PINS] )
// {
//     for( int iidx=0; iidx < EV_NUM_HSIO_PINS; iidx++ )
// 	HSIO_MA_State[iidx] = (HSIO_MA_State[iidx] & 0xfffffff0) | (coupling_array[iidx] & 0xF);
// }

char EV_TpaDConfig::ev_HSIO_State::
GetHSIOCoupling (int res_chan) const
{
// UHSIO, Deprecated, always returns 0
//     int chan = res_chan - HSIOTX1P;
    char rtn_val(1);
//     // cache 0 base
//     if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
// 	rtn_val= HSIO_MA_State[chan] & 0xF;
//     }
    return rtn_val;
}

// UHSIO
// bool  EV_TpaDConfig::ev_HSIO_State::
// GetHSIOCouplingByPgid( int pgid, char &coup_mode ) const
// {
//     EV_Pgid pin_def(pgid);
//     evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
//     int32 hsio_tChan= TR_NULL_PIN;
  
//     bool  rtn_val = true;
//     char  firstTmp, tmp;    
    
//     int ii = 0;  
//     while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
// 	tmp = GetHSIOCoupling ( hsio_tChan);

// 	if( ii == 0 )
// 	    firstTmp = tmp;
// 	else {
// 	    if( firstTmp != tmp ) {
// 		coup_mode = 0x0;
// 		rtn_val   = false;
// 	    }
// 	}
// 	ii++;
//     }

//     coup_mode = tmp;
//     return rtn_val;
// }
void  EV_TpaDConfig::ev_HSIO_State::
SetHSIOVFState ( int res_chan, int fv_state )
{
    int chan = res_chan - HSIOTX1P;
    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	if( (fv_state == APPLY) || (fv_state == REMOVE))
	    HSIO_VF_State[chan] = fv_state;
    }
}

int   EV_TpaDConfig::ev_HSIO_State::
GetHSIOVFState ( int res_chan ) const
{
    int fv_state = 0; 
    int chan = res_chan - HSIOTX1P;
    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	fv_state = HSIO_VF_State[chan];
    }
    return fv_state;
}

void EV_TpaDConfig::ev_HSIO_State:: 
SetHSIOVFStateByPgid ( int Pgid, int fv_state ) 
{
    EV_Pgid pin_def(Pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	SetHSIOVFState (  hsio_tChan, fv_state );
    }
}
void  EV_TpaDConfig::ev_HSIO_State::
SetHSIOIFState ( int res_chan, int fi_state )
{
    int chan = res_chan - HSIOTX1P;
    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	if( (fi_state == APPLY) || (fi_state == REMOVE ))
	    HSIO_IF_State[chan] = fi_state;
    }
}

int   EV_TpaDConfig::ev_HSIO_State::
GetHSIOIFState ( int res_chan ) const
{
    int fi_state = 0; 
    int chan = res_chan - HSIOTX1P;
    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	fi_state = HSIO_IF_State[chan];
    }
    return fi_state;
}

void EV_TpaDConfig::ev_HSIO_State:: 
SetHSIOIFStateByPgid ( int Pgid, int fi_state ) 
{
    EV_Pgid pin_def(Pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	SetHSIOIFState (  hsio_tChan, fi_state );
    }
}
void EV_TpaDConfig::ev_HSIO_State::
SetHSIODrvModeByPgid( int Pgid, int drvMode )
{
    EV_Pgid pin_def(Pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	int    chan = hsio_tChan - HSIOTX1P;	
	if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	    HSIO_DRV_MD[chan] =  drvMode;
	}
    }
}

bool EV_TpaDConfig::ev_HSIO_State::
GetHSIODrvModeByPgid( int Pgid, int &drvMode ) const
{
    EV_Pgid pin_def(Pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    int firstTmp, tmp;

    int ii = 0;
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	int    chan = hsio_tChan - HSIOTX1P;	
	if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	    tmp = HSIO_DRV_MD[chan];
	    if( ii == 0 )
		firstTmp = tmp;
	    else {
		if( firstTmp != tmp ) {
		    drvMode = EV_SERDES_NO_DM;
		    return false;
		}
	    }
	}
    }
    drvMode = firstTmp;
    return true;
}
void   EV_TpaDConfig::ev_HSIO_State::
SetHSIOVComVal(int res_chan, float vcom_val )
{
    int   chan = res_chan - HSIOTX1P;
    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	HSIO_VCOM_Val[chan] = vcom_val;
    }
}

float EV_TpaDConfig::ev_HSIO_State::
GetHSIOVComVal( int res_chan ) const
{
    float  vcom_val = 0.0;
    int    chan = res_chan - HSIOTX1P;

    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	vcom_val = HSIO_VCOM_Val[chan];
    }
    return vcom_val;
}

bool EV_TpaDConfig::ev_HSIO_State::
GetHSIOVComValByPgid( int pgid, float &vcom_val ) const
{
    float   epsilonVal = reg_info[BPMUVF].rd_default_cal.cal_data1 * 2;
    EV_Pgid pin_def(pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    float  firstTmp, tmp;    
    
    int ii = 0;
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	tmp = GetHSIOVComVal( hsio_tChan );
	if( ii == 0 ) 
	    firstTmp = tmp;
	else {	    
	    float diffVal = fabs( tmp - firstTmp );
	    if( diffVal >  epsilonVal ) {
		vcom_val = TR_NO_FLOAT;
		return false;
	    }	    
	}
    }
    vcom_val = tmp;
    return true;
}



void  EV_TpaDConfig::ev_HSIO_State::
SetHSIOVTermVal( int res_chan, float vterm_val )
{
    int lane = (res_chan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_LANE;
    if( (lane < EV_HSIO_MAX_LANE_CHANNEL)  && (lane >= 0 ) ) {
	HSIO_VTERM_Val[lane] = vterm_val;
    }    
}

void    EV_TpaDConfig::ev_HSIO_State::
SetHSIOVTermValByPgid( int Pgid, float vterm_val )
{
    EV_Pgid pin_def(Pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {	
	SetHSIOVTermVal( hsio_tChan,  vterm_val );
    }

}

float EV_TpaDConfig::ev_HSIO_State::
GetHSIOVTermVal( int res_chan ) const
{
    float  vterm_val = 0.0;
    int lane = (res_chan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_LANE;
    if( (lane < EV_HSIO_MAX_LANE_CHANNEL)  && (lane >= 0 ) ) {
	vterm_val = HSIO_VTERM_Val[lane];
    }    

    return vterm_val;
}
void  EV_TpaDConfig::ev_HSIO_State::
SetHSIOVSFTVal( int res_chan, float vsft_val )
{
    int lane = (res_chan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_LANE;
    if( (lane < EV_HSIO_MAX_LANE_CHANNEL)  && (lane >= 0 ) ) {
	HSIO_VSFT_Val[lane] = vsft_val;
    }        
}

void  EV_TpaDConfig::ev_HSIO_State::
SetHSIOVSFTValByPgid( int Pgid, float vsft_val )
{
    EV_Pgid pin_def(Pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_4);
    int32 hsio_tChan= TR_NULL_PIN;
    
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {	
	int lane = (hsio_tChan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_LANE;
	if( (lane < EV_HSIO_MAX_LANE_CHANNEL)  && (lane >= 0 ) ) {
	    HSIO_VSFT_Val[lane] = vsft_val;
	}    
    }
}

float EV_TpaDConfig::ev_HSIO_State::
GetHSIOVSFTVal( int res_chan ) const
{
    float tmp = TR_NO_FLOAT;
    int lane = (res_chan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_LANE;
    if( (lane < EV_HSIO_MAX_LANE_CHANNEL)  && (lane >= 0 ) ) {
	tmp = HSIO_VSFT_Val[lane];
    }
    return tmp;
}

void EV_TpaDConfig::ev_HSIO_State:: 
SetHSIOOOBCTL( int res_chan, int oobctl )
{	
    int lane = (res_chan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_LANE;
    if( (lane < EV_HSIO_MAX_LANE_CHANNEL)  && (lane >= 0 ) ) {

	if( oobctl & ( BIT_0 << 2 ) ) {
	    // update bit 0 and 1  OOBC
	    HSIO_OOBCTL[lane] &=  (~(0x3));
	    HSIO_OOBCTL[lane] |=  (oobctl& 0x3 ); 

	}
	if( oobctl & ( BIT_0 << 6 ) ) {
	    // update bit 3, 4 and 5 LVLCTL
	    unsigned tmp = 0x7 << 3;
	    HSIO_OOBCTL[lane] &=  ~(tmp);
	    HSIO_OOBCTL[lane] |=  (oobctl& tmp ); 
	}

	HSIO_OOBCTL[lane] = oobctl;	    
    }
}

void EV_TpaDConfig::ev_HSIO_State::
SetHSIOOOBCTLByPgid( int Pgid, int oobctl )
{
    EV_Pgid pin_def(Pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {		
	SetHSIOOOBCTL( hsio_tChan, oobctl );
    }
}

bool EV_TpaDConfig::ev_HSIO_State::
GetHSIOOOBCTLByPgid( int Pgid, int &oobctl ) const
{
    EV_Pgid pin_def(Pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    int   tmp, firstTmp;

    int ii = 0;
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	
	int lane = (hsio_tChan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_LANE;
	if( (lane < EV_HSIO_MAX_LANE_CHANNEL)  && (lane >= 0 ) ) {
	    tmp = HSIO_OOBCTL[lane];
	    if( ii == 0 )
		firstTmp = tmp;
	    else {
		if( tmp != firstTmp ) {
		    oobctl = TR_NO_INT;
		    return false;
		}
	    }	    	    
	}
    }
    oobctl = firstTmp;
    return true;
}
void  EV_TpaDConfig::ev_HSIO_State::
SetHSIOSTXDPCTL( int res_chan, int stxdpctl )
{
    int lane = (res_chan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_LANE;
    if( (lane < EV_HSIO_MAX_LANE_CHANNEL)  && (lane >= 0 ) ) {
	
	if( stxdpctl & ( BIT_0 << 17 ) ) {
	    // update bit 16 DO
	    HSIO_STXDPCTL[lane] &=  (~(BIT_0 << 16));
	    HSIO_STXDPCTL[lane] |=  (stxdpctl& (BIT_0 << 16) ); 

	}
	if( stxdpctl & ( BIT_0 << 15 ) ) {
	    // update bit 14 OE
	    HSIO_STXDPCTL[lane] &=  (~(BIT_0 << 14));
	    HSIO_STXDPCTL[lane] |=  (stxdpctl& (BIT_0 << 14) ); 
	}
    }    
}

void EV_TpaDConfig::ev_HSIO_State::
SetHSIOSTXDPCTLByPgid( int Pgid, int stxdpctl  )
{
    EV_Pgid pin_def(Pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {		
	SetHSIOSTXDPCTL( hsio_tChan, stxdpctl );
    }
}

bool EV_TpaDConfig::ev_HSIO_State::
GetHSIOSTXDPCTLByPgid( int Pgid, int &stxdpctl ) const
{
    EV_Pgid pin_def(Pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    int   firstTmp, tmp;

    int ii =0;
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	
	int lane = (hsio_tChan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_LANE;
	if( (lane < EV_HSIO_MAX_LANE_CHANNEL)  && (lane >= 0 ) ) {
	    tmp = HSIO_STXDPCTL[lane];
	    if( ii == 0 ) 
		firstTmp = tmp;
	    else {
		if( firstTmp != tmp ) {
		    stxdpctl = TR_NO_INT;
		    return false;
		}
	    }	    
	}
    }
    stxdpctl = firstTmp;
    return true;
}
void  EV_TpaDConfig::ev_HSIO_State::
SetHSIOVClampHiValByPgid( int pgid, float vclamp_hi )
{
    EV_Pgid pin_def(pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;    
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	int   chan = hsio_tChan - HSIOTX1P;
	if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) )
	    HSIO_VCL_HI_Val[chan] = vclamp_hi;
    }
}

bool  EV_TpaDConfig::ev_HSIO_State::
GetHSIOVClampHiValByPgid( int pgid, float &vclamp_hi ) const
{
    float   epsilonVal = reg_info[BPMUVCH].rd_default_cal.cal_data1 * 2;
    EV_Pgid pin_def(pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    float  firstTmp, tmp;    
    
    int ii = 0;
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	int   chan = hsio_tChan - HSIOTX1P;
	tmp        = TR_NO_FLOAT;
	if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	    tmp = HSIO_VCL_HI_Val[chan]; 
	    if( ii == 0 ) 
	    firstTmp = tmp;
	    else {	    
		float diffVal = fabs( tmp - firstTmp );
		if( diffVal >  epsilonVal ) {
		    vclamp_hi = TR_NO_FLOAT;
		    return false;
		}	    	    
	    }
	}
    }
    vclamp_hi = tmp;
    return true;    
}
void  EV_TpaDConfig::ev_HSIO_State::
SetHSIOVClampLoValByPgid( int pgid, float vclamp_lo )
{
    EV_Pgid pin_def(pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;    
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	int   chan = hsio_tChan - HSIOTX1P;
	if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) )
	    HSIO_VCL_LO_Val[chan] = vclamp_lo;
    }
}

bool  EV_TpaDConfig::ev_HSIO_State::
GetHSIOVClampLoValByPgid( int pgid, float &vclamp_lo ) const
{
    float   epsilonVal = reg_info[BPMUVCH].rd_default_cal.cal_data1 * 2;
    EV_Pgid pin_def(pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    float  firstTmp, tmp;    
    
    int ii = 0;
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	int   chan = hsio_tChan - HSIOTX1P;
	tmp        = TR_NO_FLOAT;
	if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	    tmp = HSIO_VCL_LO_Val[chan]; 
	    if( ii == 0 ) 
	    firstTmp = tmp;
	    else {	    
		float diffVal = fabs( tmp - firstTmp );
		if( diffVal >  epsilonVal ) {
		    vclamp_lo = TR_NO_FLOAT;
		    return false;
		}	    	    
	    }
	}
    }
    vclamp_lo = tmp;
    return true;    

}
void EV_TpaDConfig::ev_HSIO_State::
SetHSIOVComState( int res_chan, char VComMode )
{
    int           chan = res_chan - HSIOTX1P;
    unsigned int tmp  = (VComMode & 0xf) << 0x4;
    
    // cache 0 base
    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	HSIO_MA_State[chan] = (HSIO_MA_State[chan] & 0xffffff0f) | tmp;
	HSIOVComRealize( res_chan );
    }
}

void EV_TpaDConfig::ev_HSIO_State::
SetHSIOVComFlag ( int res_chan, bool vcom_stat )
{
    int            chan = res_chan - HSIOTX1P;
    unsigned int  tmp  = (vcom_stat& 0x1) << hsio_state_vcom_bit;
    
    // cache 0 base
    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	HSIO_MA_State[chan] = (HSIO_MA_State[chan] & 0xffffffDf) | tmp;
	HSIOVComRealize( res_chan );
    }
}

void EV_TpaDConfig::ev_HSIO_State::
SetHSIOPpmuFlag ( int res_chan, bool ppmu_stat )
{
    int           chan = res_chan - HSIOTX1P;
    unsigned int tmp  = (ppmu_stat& 0x1) << hsio_state_ppmu_bit;
    
    // cache 0 base
    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	HSIO_MA_State[chan] = (HSIO_MA_State[chan] & 0xffffffEf) | tmp;
	HSIOVComRealize( res_chan );
    }
}

void EV_TpaDConfig::ev_HSIO_State::
HSIOVComRealize ( int res_chan )
{
    int           chan = res_chan - HSIOTX1P;
    unsigned int mask = BIT_0 | BIT_1;

    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	bool  dut_flg = false;
	unsigned int rtn     = 0x0;
	unsigned int tmp     = (HSIO_MA_State[chan] >> hsio_state_ppmu_bit ) & mask;

	unsigned int  tmp2    = ((HSIO_MA_State[chan] >> hsio_state_ppmu_bit ) & BIT_0)  |
	                         ((HSIO_MA_State[chan] >> (hsio_state_dcl_bit -1 ) & BIT_1) );
	    
	if( tmp2 == 0 )
	    dut_flg = true;
	else
	    dut_flg = false;
	
	if( tmp == 0x3 ) 
	    rtn = 0x1;
	else
	    rtn = tmp;

	if( dut_flg ) 
	    rtn = 0x4;	

	rtn = (rtn << hsio_state_act_ppmu_bit ) & 0x700;
	HSIO_MA_State[chan] = (HSIO_MA_State[chan] & 0xfffff8ff) | rtn;
    }
}

bool EV_TpaDConfig::ev_HSIO_State::
HSIOVComActState( int res_chan )
{
    bool rtnFlag(false);
    int   chan = res_chan - HSIOTX1P;

    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	unsigned int tmp  = (HSIO_MA_State[chan] >> hsio_state_act_vcom_bit ) & 0x1;
	if( tmp )
	    rtnFlag = true;
	else
	    rtnFlag = false;
    }
    return rtnFlag;
}

bool EV_TpaDConfig::ev_HSIO_State::
HSIOPPmuActState( int res_chan )
{
    bool rtnFlag(false);
    int   chan = res_chan - HSIOTX1P;

    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	unsigned int tmp = (HSIO_MA_State[chan] >> hsio_state_act_ppmu_bit ) & 0x1;
	if( tmp )
	    rtnFlag = true;
	else
	    rtnFlag = false;
    }
    return rtnFlag;
}

bool  EV_TpaDConfig::ev_HSIO_State::
HSIODutSafeActState( int res_chan )
{
    bool rtnFlag(false);
    int  chan = res_chan - HSIOTX1P;

    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	unsigned int tmp = (HSIO_MA_State[chan] >> hsio_state_act_dsafe_bit ) & 0x1;
	if( tmp )
	    rtnFlag = true;
	else
	    rtnFlag = false;
    }
    return rtnFlag;
}

bool  EV_TpaDConfig::ev_HSIO_State::
GetHSIOVComActStateByPgid( int Pgid, bool &vcom_act )
{
    EV_Pgid pin_def(Pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    bool  firstTmp, tmp;    

    int   ii = 0;
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	tmp = HSIOVComActState( hsio_tChan );
	if( ii == 0 )
	    firstTmp = tmp;
	else {
	    if( firstTmp != tmp ) {
		return false;
	    }
	}
	ii++;
    }
    vcom_act = tmp;
    return true;

}

bool  EV_TpaDConfig::ev_HSIO_State::
GetHSIOPPmuActStateByPgid( int Pgid, bool &pmu_act )
{
    EV_Pgid pin_def( Pgid );
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    bool  firstTmp, tmp;    

    int   ii = 0;
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	tmp = HSIOPPmuActState( hsio_tChan );
	if( ii == 0 )
	    firstTmp = tmp;
	else {
	    if( firstTmp != tmp )
		return false;
	}
	ii++;
    }
    pmu_act = tmp;
    return true;
}

bool  EV_TpaDConfig::ev_HSIO_State::
GetHSIODutSafeActStateByPgid( int Pgid, bool & dut_safe )
{
    EV_Pgid pin_def( Pgid );
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    bool  firstTmp, tmp;    

    int   ii = 0;
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	tmp =  HSIODutSafeActState( hsio_tChan );
	if( ii == 0 )
	    firstTmp = tmp;
	else {
	    if( firstTmp != tmp )
		return false;
	}
	ii++;
    }
    dut_safe = tmp;
    return true;
}


void  EV_TpaDConfig::ev_HSIO_State::
SetHSIOVTermState( int res_chan, bool vterm_stat )
{
  int           chan = res_chan - HSIOTX1P;
  unsigned int tmp  = (vterm_stat& 0x1) << hsio_state_vterm_bit;
  unsigned int mask = ~(BIT_0 <<  hsio_state_vterm_bit);
  // cache 0 base
  if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	chan -= chan % 4; // only store on boundaries of 4
	HSIO_MA_State[chan] = (HSIO_MA_State[chan] & mask) | tmp;
  }
}

//void  EV_TpaDConfig::ev_HSIO_State::
//SetHSIOVTermStateByPgid( int Pgid, bool vterm_stat )
//{
//  EV_Pgid pin_def( Pgid );
//  evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
//  int32 hsio_tChan= TR_NULL_PIN;
  
//  while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
//	SetHSIOVTermState( hsio_tChan, vterm_stat );  
//  }
//}

void  EV_TpaDConfig::ev_HSIO_State::
SetHSIOHiZState ( int res_chan, bool hiz_stat )
{
    int           chan = res_chan - HSIOTX1P;
    unsigned int tmp  = (hiz_stat& 0x1) << hsio_state_hiz_bit;
    unsigned int mask = ~(BIT_0 <<  hsio_state_hiz_bit);
   
    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	HSIO_MA_State[chan] = (HSIO_MA_State[chan] & mask) | tmp;
    }
}

bool  EV_TpaDConfig::ev_HSIO_State::
GetHSIOHiZState ( int res_chan ) const
{
    bool rtnFlag(false);
    int  chan = res_chan - HSIOTX1P;

    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	unsigned int tmp = (HSIO_MA_State[chan] >> hsio_state_hiz_bit ) & 0x1;
	if( tmp )
	    rtnFlag = true;
	else
	    rtnFlag = false;
    }
    return rtnFlag;

}

void  EV_TpaDConfig::ev_HSIO_State::
SetHSIOHiZStateByPgid( int pgid, bool hiZ_stat )
{
    EV_Pgid pin_def(pgid);
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 hsio_tChan= TR_NULL_PIN;
    
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	SetHSIOHiZState ( hsio_tChan, hiZ_stat );
    }
}

ev_hsio_vcom_mode EV_TpaDConfig::ev_HSIO_State::
GetHSIOVComMode( int res_chan) const
{
    int      chan = res_chan - HSIOTX1P;
    unsigned int  tmp_val(0);

    ev_hsio_vcom_mode  rtn_val(EV_DCL_D_VCOM_D_PPMU_D);

    if( (chan < EV_NUM_HSIO_PINS)  && (chan >= 0 ) ) {
	tmp_val = HSIO_MA_State[chan] & 0xF0;
	tmp_val = tmp_val >> 0x4;
    }
    rtn_val = (ev_hsio_vcom_mode)(tmp_val & 0xf);
    return rtn_val;
}

void EV_TpaDConfig::ev_HSIO_State::
SetHSIOVComStateByPgid( int Pgid, char VComMode )
{
    TPAPinIterator pin_iter (Pgid);
    int Pin;
    evPin TempPin;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);	
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan = TempPin.MapToTestCh(site);
	    SetHSIOVComState( tChan, VComMode );
	}
    }

}

ev_hsio_vcom_mode EV_TpaDConfig::ev_HSIO_State::
GetHSIOVComModeByPgid (int Pgid ) const
{
    evPin    TempPin;
    TempPin.Set(Pgid);
    ev_SiteIterator site_iter (cxt ->ActiveSites );
    ev_SiteNumber site = site_iter.Start();
    int32 tChan        = TempPin.MapToTestCh(site);
    return( GetHSIOVComMode( tChan ) );
}


void EV_TpaDConfig::ev_HSIO_State::
UpdateStateMachine( int  pgid,   const HSIO_Event &event )
{
    int current_state = 0; 
    int new_state     = 0;
    int	event_num     = event.GetEventNum();

    TPAPinIterator pin_iter (pgid);    
    int           Pin;
    evPin         TempPin;
    // bool          ppmu_flg;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {

	current_state = (int) GetHSIOVComModeByPgid( Pin );
	new_state = (*State_Tbl[current_state][event_num])( Pin, event );
	
	SetHSIOVComStateByPgid( Pin, (char)new_state );
    }
}

/* *************************************************************************** */

EV_TpaDConfig::ev_HSIO_Jitter_State::
ev_HSIO_Jitter_State()
{
    // HELP, Niraj: Why are we resetting the entier system, without checking whether
    //              the HSIO is installed or not.
//     // set jitter enable to "pattern". Three possible jitter enable states are : on, pattern, and off
//     for(int chan = 0; chan < EV_HSIO_MAX_CHANNEL; chan += EV_HSIO_CHANNELS_PER_LANE)
//     {
// 	// SJITTERCSR uses tr_write_hsio(), which accepts 0-based HSIO channels and adds the offset
// 	evReg.Write( SJITTERCSR, chan,
// 		     EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL_WE | EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL);
//     }
    memset (_type, 0, sizeof (_type));
    memset (_amplitude, 0, sizeof (_amplitude));
    memset (_frequency, 0, sizeof (_frequency));

    memset (_UI, 0, sizeof (_UI));
    memset (_subRate, 0, sizeof (_subRate));

    for ( int i = 0; i < EV_HSIO_MAX_SD_NUM; i++)
    {
	_loaded[i] = false;
    }
}

EV_TpaDConfig::ev_HSIO_Jitter_State::
~ev_HSIO_Jitter_State()
{
    // intentionally left empty
}

ev_RTLS_serdes_jitter_type EV_TpaDConfig::ev_HSIO_Jitter_State::GetHSIOJitterType ( int32 sd_idx ) const
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	return _type[sd_idx];
    }
    return EV_SERDES_JITTER_SINE;
}

void  EV_TpaDConfig::ev_HSIO_Jitter_State::SetHSIOJitterType ( int32 sd_idx, ev_RTLS_serdes_jitter_type jt )
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	_type[sd_idx] = jt;
    }
}

int32 EV_TpaDConfig::ev_HSIO_Jitter_State::GetHSIOJitterAmplitude ( int32 sd_idx ) const
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	return _amplitude[sd_idx];
    }
    return 0;
}

void EV_TpaDConfig::ev_HSIO_Jitter_State::SetHSIOJitterAmplitude ( int32 sd_idx, int32 amp )
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	_amplitude[sd_idx] = amp;
    }
}	    

float EV_TpaDConfig::ev_HSIO_Jitter_State::GetHSIOJitterFrequency ( int32 sd_idx ) const
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	return _frequency[sd_idx];
    }
    return 0.0;
}

void  EV_TpaDConfig::ev_HSIO_Jitter_State::SetHSIOJitterFrequency ( int32 sd_idx, float freq )
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	_frequency[sd_idx] = freq;
    }
}

void  EV_TpaDConfig::ev_HSIO_Jitter_State::SetHSIOJitterUI ( int32 sd_idx, float ui )
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	_UI[sd_idx] = ui;
    }
}

float EV_TpaDConfig::ev_HSIO_Jitter_State::GetHSIOJitterUI ( int32 sd_idx ) const
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	return _UI[sd_idx];
    }
    return 0.0;
}

void  EV_TpaDConfig::ev_HSIO_Jitter_State::SetHSIOJitterSubRate ( int32 sd_idx, int32 sr )
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	_subRate[sd_idx] = sr;
    }
}

int32 EV_TpaDConfig::ev_HSIO_Jitter_State::GetHSIOJitterSubRate ( int32 sd_idx ) const
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	return _subRate[sd_idx];
    }
    return 1;
}

void  EV_TpaDConfig::ev_HSIO_Jitter_State::SetHSIOJitterLoaded ( int32 sd_idx, bool loaded )
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	_loaded[sd_idx] = loaded;
    }
}

bool  EV_TpaDConfig::ev_HSIO_Jitter_State::GetHSIOJitterLoaded ( int32 sd_idx ) const
{
    if((sd_idx >= 0) && (sd_idx < EV_HSIO_MAX_SD_NUM))
    {
	return _loaded[sd_idx];
    }
    return false;
}

/* *************************************************************************** */
