/**********************************************************************
     Created:   Ted Johns
     Module:    FX1_EVe_SerdesConnect.cxx
     Description:
     History:
***********************************************************************/

#include <etic/EVe_SerdesConnect.hxx>
//#include <rtus_stubs.h>

#ifdef TPA
#include <reg_exceptions.h>
#include <evHsioIterators.hxx>

#endif

#if TPA

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

enum EV_SERDES_OOB_MODE {
    EV_SERDES_OOB_ENA,
    EV_SERDES_OOB_DIS,
    EV_SERDES_OOB_NO = TR_NO_INT
};


extern bool ev_HSIO_PPmuNotBusy(   const EV_Pgid &Pgid,    int32 busyMask );
extern bool ev_HSIO_PPmuNotBusy_ch(const evTestCh &evChan, int32 busyMask );

  /* void serdes_connect_pins( const EV_Pgid& pin_def,
                                ev_RTLS_serdes_relays relay_cntl,
                                tr_float_t delay);
*/
/* void serdes_disconnect_pins( const EV_Pgid& pin_def,
                                   ev_RTLS_serdes_relays relay_cntl,
                                   tr_float_t delay);
*/
static void serdes_set_dut_rly_mode_ch(  int tChan, ev_RTLS_serdes_couple rly_mode );


static tr_error_codes_t serdes_get_connect(const EV_Pgid& pin_def, 
                                           ev_RTLS_serdes_relays& relay_cntl, 
                                           tr_float_t &delay);

static tr_error_codes_t serdes_get_conn_state(const EV_Pgid& pin_def, 
					      bool &Safe_State, 
					      bool &Ppmu_Act, 
					      bool &Vcom_Act,
					      ev_RTLS_serdes_couple &rly_couple );

void serdes_enter_dut_safe(const EV_Pgid& pin_def );
void serdes_set_inh(const EV_Pgid& pin_def, bool update );
    
const  int32 EVr_INH_PIN_PER_REG   = 16;
static int32 INH_CACHE[EV_NUM_HSIO_PINS / EVr_INH_PIN_PER_REG ];


const int32 EVr_HSIO_RELAY_MASK    = 0x1;
const int32 EVr_HSIO_DUT_RLY_DC    = 0x3;
const int32 EVr_HSIO_DUT_RLY_AC    = 0x2;
const int32 EVr_HSIO_ENA_OOB       = 0x3C000;
const int32 EVr_HSIO_DIS_OOB       = 0x28000;
const int32 EVr_HSIO_OOB_MASK      = 0x14000;
const int32 EVr_HSIO_COUPLING_MASK = 0x1;

const int32 EVr_HSIO_DIS_PPMU_FORCE = 0x800;
const int32 EVr_HSIO_DIS_PPMU_SENSE = 0x3000;

const int32 EVr_HSIO_PPMU_SENSE_TIGHT = 0x30;
const int32 EVr_HSIO_PPMU_SENSE_LOCAL = 0x30F0;
const int32 EVr_HSIO_PPMU_SENSE_REMOTE= 0x20F0;

const int32 EVr_HSIO_PPMU_SENSE_TIGHT_MASK = 0x10;
const int32 EVr_HSIO_PPMU_SENSE_LOCAL_MASK = 0x40;
const int32 EVr_HSIO_FSCOMP_DFLT           = 0x1454;

const int32 EVr_HSIO_Sel_CPU_HIZ           = 0x800;
const int32 EVr_HSIO_Sel_RT_HIZ            = 0xC00;
const float EV_HSIO_VTERM_DFLT             = 0.750;

void EVe_SerdesConnect::
Execute()
{
    if (Action == CONNECT ) {

        Region_Timer rt( "EVe_SerdesConnect::Execute -- CONNECT", __FILE__, __LINE__, this);
	RTTS_TRACE3(TR_CONNECT,"EVe_Connect::Execute-CONNECT(%d, 0x%x, %f)",
		    (int)PinDef, RelayCntl, Delay);

	HSIO_Event event;
	event.dut_op  = true;
	event.dut_flg = true;
	ev_conf.HSIO_State.UpdateStateMachine( PinDef, event );
        RTTS_TRACE0(TR_CONNECT,"EVe_SerdesConnect::Execute-CONNECT complete");

    } else if (Action == DISCONNECT ) {

        Region_Timer rt( "EVe_SerdesConnect::Execute -- DISCONNECT", __FILE__, __LINE__, this );
	RTTS_TRACE3(TR_DISCONNECT,"EVe_Connect::Execute-DISCONNECT(%d, 0x%x, %f)",
		    (int)PinDef, RelayCntl, Delay);
	HSIO_Event event;
	event.dut_op  = true;
	event.dut_flg = false;
	ev_conf.HSIO_State.UpdateStateMachine( PinDef, event );
        RTTS_TRACE0(TR_DISCONNECT,"EVe_SerdesConnect::Execute-DISCONNECT complete");

    } else if (Action == GETCONNECT ) {

        Region_Timer rt( "EVe_SerdesConnect::Execute -- GET CONNECT", __FILE__,  __LINE__, this );
        tr_error_codes_t Error = serdes_get_connect(PinDef, RelayCntl, Delay);  
	RTTS_TRACE3(TR_CONNECT,"EVe_Connect::Execute-GETCONNECT(%d, 0x%x, 0x%X)", 
		    (int)PinDef, &RelayCntl, &Delay);	
        RTTS_TRACE0(TR_CONNECT,"EVe_SerdesConnect::Execute-GETCONNECT complete");

    } else if (Action == GETSTATE ) {

        Region_Timer rt( "EVe_SerdesConnect::Execute -- GET STATE", __FILE__,  __LINE__, this );
	tr_error_codes_t Error = serdes_get_conn_state(PinDef, Safe_State, Ppmu_Act, Vcom_Act, Rly_Couple );
	RTTS_TRACE5(TR_CONNECT,"EVe_Connect::Execute-GETCONNECT(%d, %b, %b, %b, %d)", 
		    (int)PinDef, &Safe_State, &Ppmu_Act, &Vcom_Act, (int)Rly_Couple);	
        RTTS_TRACE0(TR_CONNECT,"EVe_SerdesConnect::Execute-GETSTATE complete");

    } 
}

  /* void serdes_connect_pins( const EV_Pgid& pin_def,
                          ev_RTLS_serdes_relays relay_cntl,
                          tr_float_t user_delay)
{
    Region_Timer rt( "serdes_connect_pin", __FILE__, __LINE__, 0 );
    RTTS_TRACE3(TR_CONNECT,"serdes_connect_pin(%d, %d, %f)", (int)pin_def, relay_cntl, user_delay);

    if( relay_cntl & EV_SERDES_DCL ) {

	evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
	int32 tChan= TR_NULL_PIN;
	while( (tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	    char coupling = ev_conf.GetHSIOCoupling( tChan );
	    if( coupling & EVr_HSIO_COUPLING_MASK ) { // DC coupling
		serdes_set_dut_rly_mode_ch( tChan, EV_SERDES_DC_COUPLE ); 
	    }	    
	}
	
        serdes_set_oob_mode( pin_def, EV_SERDES_OOB_DIS );
    }

    if( relay_cntl & EV_SERDES_PPMU_REMOTE ) {
        //serdes_set_sense_mode( pin_def, EV_PLUTO_SENSE_REMOTE );
	//evWrite( BPMUDRVCFG, pin_def, EVr_HSIO_PPMUDRV_CONN );
	//evWrite( BPMUDRVEN,  pin_def, 0x1 );
    }

    if( relay_cntl & EV_SERDES_PPMU_LOCAL ) {
        //serdes_set_sense_mode( pin_def, EV_PLUTO_SENSE_LOCAL );
	//evWrite( BPMUDRVCFG, pin_def, EVr_HSIO_PPMUDRV_CONN );
	//evWrite( BPMUDRVEN,  pin_def, 0x1 );
    }
    
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY | 
			          EVr_HSIO_DUT_RLY_BUSY       |
			          EVr_HSIO_ANY_BUSY             );

    ev_delay(EVr_DELAY_VALUE(user_delay, EVr_PIN_RELAY_DELAY)); // do the relay delay before changing vterm state

	// since we are connecting, the vterm state needs to be applied now
	// see EVe_SerdesPinMode::SetPinMode() for how the vterm state gets cached
	if ( relay_cntl & EV_SERDES_DCL ) {
	  evHsioIterator HsioChanIter2(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_4_rx);
	  bool vterm_off = false;
	  int32 load_mode = 0x0;
	  int32 hsio_tChan= TR_NULL_PIN;	  
	  while( ( hsio_tChan = HsioChanIter2.Next()) != TR_NULL_PIN ) {
		vterm_off = ev_conf.HSIO_State.GetHSIOVTermState(hsio_tChan);
		if (vterm_off) {
		  load_mode = EVh_LODI_TERM_DIS_WE | EVh_LODI_TERM_DIS_BIT; // vterm off
		}
		else {
		  load_mode = EVh_LODI_TERM_DIS_WE; // vterm on
		}		  
		evReg.Write(LORXCSR, hsio_tChan, load_mode);		    
	  }
	}
    RTTS_TRACE0(TR_CONNECT,"serdes_connect_pin complete");
}
*/
/* void serdes_disconnect_pins( const EV_Pgid& pin_def,
                             ev_RTLS_serdes_relays relay_cntl,
                             tr_float_t user_delay)
{
    Region_Timer rt( "serdes_disconnect", __FILE__, __LINE__, 0 );
    RTTS_TRACE3(TR_DISCONNECT,"serdes_disconnect(%d, %d, %f)", (int)pin_def, relay_cntl, user_delay);
    
    if( relay_cntl & EV_SERDES_DCL ) {
		
	evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
	int32 tChan= TR_NULL_PIN;
	while( (tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	    
	    int32 tOffset  = (tChan - HSIOTX1P) % EV_HSIO_CHANNELS_PER_LANE;
	    
	    if( (tOffset == EV_HSIO_TX_P_CHAN) || ( tOffset == EV_HSIO_TX_N_CHAN) ) {
		evReg.Write( STXDPCTL, tChan , EVr_HSIO_ENA_OOB );
		ev_conf.HSIO_State.SetHSIOSTXDPCTL( tChan, EVr_HSIO_ENA_OOB );
	    }
	    
	    char coupling  = ev_conf.GetHSIOCoupling( tChan);
	    if( coupling & EVr_HSIO_COUPLING_MASK ) { // DC coupling		    		    
		serdes_set_dut_rly_mode_ch( tChan, EV_SERDES_AC_COUPLE );		
	    }	    
	}	
    }
    
    if( (relay_cntl & EV_SERDES_PPMU_LOCAL  ) ||
	(relay_cntl & EV_SERDES_PPMU_REMOTE )    ){
	
        //serdes_disconnect_ppmu( pin_def );
    }
    
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			          EVr_HSIO_DUT_RLY_BUSY       |
			          EVr_HSIO_ANY_BUSY               );
    
    ev_delay(EVr_DELAY_VALUE(user_delay, EVr_PIN_RELAY_DELAY));
    RTTS_TRACE0(TR_DISCONNECT,"serdes_disconnect complete");
}
*/
  
tr_error_codes_t serdes_get_connect( const EV_Pgid& pin_def,
                                     ev_RTLS_serdes_relays &relay_cntl,
                                     tr_float_t &delay)
{
    Region_Timer rt( "serdes_get_connect", __FILE__, __LINE__, 0 );
    int32 reg_val = 0x0;
    tr_error_codes_t err_code = EVe_NO_ERROR;

    
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY );
 
	relay_cntl = (ev_RTLS_serdes_relays) 0; 
	ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			     EVr_HSIO_ANY_BUSY               );

	evRead( BDUTRLYCTL, pin_def, reg_val );
	if( reg_val ==  TR_MULTI_INT ) {
	    relay_cntl = EV_SERDES_NO_RELAY;
	    err_code   = EVe_LIMIT_ERROR;
	} else {

	    reg_val = reg_val & 0x1;
	    if( reg_val == 1 ) 
		relay_cntl = EV_SERDES_DCL;
	    else 
		relay_cntl = EV_SERDES_NO_RELAY;
		
	}

    delay = 0.0;

    RTTS_TRACE3(TR_CONNECT,"serdes_get_connect(%d, %d, %f)", (int)pin_def, relay_cntl, delay);
    RTTS_TRACE0(TR_CONNECT,"serdes_get_connect complete");    
    return err_code;
}

tr_error_codes_t serdes_get_conn_state(const EV_Pgid& pin_def, 
					     bool &safe_state, 
					     bool &ppmu_act, 
				             bool &vcom_act,
				             ev_RTLS_serdes_couple &rly_couple)
{
    tr_error_codes_t err_code = EVe_NO_ERROR;
    int32            reg_val  = 0x0;
 
    if( !ev_conf.HSIO_State.GetHSIODutSafeActStateByPgid( pin_def, safe_state ))
	err_code = EVe_LIMIT_ERROR;

    if( !ev_conf.HSIO_State.GetHSIOPPmuActStateByPgid( pin_def, ppmu_act ))
	err_code = EVe_LIMIT_ERROR;
    
    if( !ev_conf.HSIO_State.GetHSIOVComActStateByPgid( pin_def, vcom_act ))
	err_code = EVe_LIMIT_ERROR;
    
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			          EVr_HSIO_ANY_BUSY               );

    evRead( BDUTRLYCTL, pin_def, reg_val );
    if( reg_val ==  TR_MULTI_INT ) {
	rly_couple = EV_SERDES_INVALID_COUPLE;
	err_code   = EVe_LIMIT_ERROR;
    } else {
	reg_val = reg_val & 0x1;
	if( reg_val == 1 )
	    rly_couple = EV_SERDES_DC_COUPLE;
	else
	    rly_couple = EV_SERDES_AC_COUPLE;
    }

    return err_code;
}

void serdes_set_dut_rly_mode_ch( int tChan, ev_RTLS_serdes_couple rly_mode ) 
{

    float vtermVal= 0.0;
    
    int32 tOffset  = (tChan - HSIOTX1P) % EV_HSIO_CHANNELS_PER_LANE;
    if( rly_mode ==  EV_SERDES_DC_COUPLE ) {

	// Make sure the FIFO is empty and LODI DAC has realized
	ev_HSIO_PPmuNotBusy_ch( tChan, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
				       EVr_HSIO_ANY_BUSY            );
				
	evReg.Write( BDUTRLYCTL, tChan, EVr_HSIO_DUT_RLY_DC );
    }
    else if( rly_mode ==  EV_SERDES_AC_COUPLE ) {
	
	if( (tOffset == EV_HSIO_RX_P_CHAN) || ( tOffset == EV_HSIO_RX_N_CHAN) ) {
	    
	    vtermVal = ev_conf.HSIO_State.GetHSIOVTermVal(tChan);
	    if( !F_SPECIFIED(vtermVal) )
		vtermVal = EV_HSIO_VTERM_DFLT;
	    
	    evTestCh evChan(tChan);
	    evWrite(   BVCTRMREF, evChan, vtermVal ); 
	    evReg.Write( LORXCSR, tChan , EVh_LODI_TERM_DIS_WE );	
	}

	// Make sure the FIFO is empty and LODI DAC has realized
	ev_HSIO_PPmuNotBusy_ch(  tChan, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
				        EVr_HSIO_ANY_BUSY            );
	evReg.Write( BDUTRLYCTL, tChan, EVr_HSIO_DUT_RLY_AC );
    }

}


void serdes_enter_dut_safe(const EV_Pgid& pin_def ) {
    
    
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 tChan= TR_NULL_PIN;
    while( (tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	int32 tOffset  = (tChan - HSIOTX1P) % EV_HSIO_CHANNELS_PER_LANE;
	
	if( (tOffset == EV_HSIO_TX_P_CHAN) || ( tOffset == EV_HSIO_TX_N_CHAN) ) {
	    evReg.Write( STXDPCTL, tChan , EVr_HSIO_ENA_OOB );
	    ev_conf.HSIO_State.SetHSIOSTXDPCTL( tChan, EVr_HSIO_ENA_OOB  );
	}
	
	serdes_set_dut_rly_mode_ch( tChan, EV_SERDES_AC_COUPLE );
	
	// Close Soft Hiz Rly, Drive VTT channels 0 volt 
	evReg.Write( BPMUVRANGE, tChan, EVr_HSIO_Sel_RT_HIZ );	  	   	    
	evReg.Write( BPMUIRANGE, tChan, EVr_HSIO_IRANGE_WE | EVr_HSIO_8MA_IRANGE );
	
	// disconnect ppmu
	evReg.Write( BPMUDRVCFG, tChan, EVr_HSIO_PPMUDRV_DIS_CONN );
	
    }
    
    evWrite( SLVLCTRL,  pin_def,  0x03    );
    serdes_set_inh(pin_def, false );
    
    
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
                                  EVr_HSIO_ANY_BUSY           |
                                  EVr_HSIO_DUT_RLY_BUSY       |
			          EVr_HSIO_DAC_BUSY             );
    
}

void serdes_exit_dut_safe(const EV_Pgid& pin_def ) {
    

    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 tChan= TR_NULL_PIN;
    while( (tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	
	int32 tOffset  = (tChan - HSIOTX1P) % EV_HSIO_CHANNELS_PER_LANE;
	
	if( (tOffset == EV_HSIO_TX_P_CHAN) || ( tOffset == EV_HSIO_TX_N_CHAN) ) {
	    evReg.Write( STXDPCTL, tChan , EVr_HSIO_DIS_OOB ); // disable OOB
	    ev_conf.HSIO_State.SetHSIOSTXDPCTL( tChan, EVr_HSIO_DIS_OOB  );
	}
	
	// open HiZ Rly
	evReg.Write( BPMUVRANGE, tChan, EVr_HSIO_Sel_CPU_HIZ );   	    
	//evReg.Write( BPMUDRVCFG, tChan, EVr_HSIO_PPMUDRV_CONN );
	
    }
    
    evWrite( SLVLCTRL,  pin_def,  0x02    ); 
    serdes_set_inh( pin_def, true );

    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
                                  EVr_HSIO_ANY_BUSY           |
                                  EVr_HSIO_DUT_RLY_BUSY       |
			          EVr_HSIO_DAC_BUSY             );
    
}

void serdes_set_inh(const EV_Pgid& pin_def, bool update ) {


    memset( INH_CACHE, 0, sizeof(INH_CACHE ));
    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
    int32 tChan= TR_NULL_PIN;
    while( (tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {
	int   tInhIdx      = (tChan - HSIOTX1P) / EVr_INH_PIN_PER_REG;
	int   tInhOffset   = (tChan - HSIOTX1P) % EVr_INH_PIN_PER_REG;
	int32 tPos         = tInhOffset << 1;
	if( update )
	    INH_CACHE[tInhIdx] = INH_CACHE[tInhIdx] | (BIT0 << (tPos + 1));
	else {
	    // assert inhibit for cache	   
	    INH_CACHE[tInhIdx] = INH_CACHE[tInhIdx] | (BIT0 << tPos ) | (BIT0 << (tPos + 1));
	}
    }
    
    for( int ii=0; ii < (EV_NUM_HSIO_PINS/ EV_NUM_HSIO_PINS_PER_BRD); ii++ ) {
	
	tChan = HSIOTX1P + (ii * EV_NUM_HSIO_PINS_PER_BRD );
	if( (INH_CACHE[ii*2]!= 0 ) || (INH_CACHE[ii*2 + 1]!= 0 ) ) {
	    evReg.Write( BLVLINHL, tChan, INH_CACHE[ii*2]     );
	    evReg.Write( BLVLINHH, tChan, INH_CACHE[ii*2 +1 ] );
	}
    }    
    
}
#endif          // #if define(TPA)

#if !defined(TPA)

#endif          // #if !defined(TPA)
