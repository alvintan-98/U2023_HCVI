/**********************************************************************
     Created:   Ted Johns
     Module:    FX1_EVe_SerdesPinMode.cxx
     Description:
     History:
***********************************************************************/

#include <etic/EVe_SerdesPinMode.hxx>
//#include <rtus_stubs.h>

#ifdef TPA
#include <tr_hsio_reg_bit_values.h>
#include <reg_exceptions.h>
#include <evHsioIterators.hxx>

#endif

#if TPA

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

extern void ev_Serdes_enter_vcom_mode_ch(int32 tChan );
extern void ev_Serdes_exit_vcom_mode_ch(int32 tChan );
extern bool ev_HSIO_PPmuNotBusy(   const EV_Pgid &Pgid,    int32 busyMask );

enum HSIO_CHAN_SELECT {
    HSIO_CHAN_TX,
    HSIO_CHAN_RX,
    HSIO_CHAN_ALL
};

void load_drv_cache(const EV_Pgid &pgid, ev_RTLS_serdes_drv_mode  drvMode );

ev_RTLS_serdes_drv_mode get_drv_cache(const EV_Pgid &pgid);


void Ev_HSIO_Fmt4_Write(reg_names reg_name, const EV_Pgid &Pgid, 
			int32 value,   HSIO_CHAN_SELECT tx_rx);

void Ev_HSIO_Fmt4_Read(reg_names reg_name, const EV_Pgid &Pgid, int32& value );
    
void Ev_HSIO_Fmt16_Write(reg_names reg_name, const EV_Pgid &Pgid, 
			 int32 value,   HSIO_CHAN_SELECT tx_rx);

void Ev_HSIO_Fmt16_Read(reg_names reg_name, const EV_Pgid &Pgid, int32& value);

void Ev_HSIO_Set_Vcom_Flag( EV_Pgid &Pgid, bool vcom_flag );

void EVe_SerdesPinMode::Execute(){

    if (Action == SET)
	SetPinMode();
    else
	GetPinMode();
}

void EVe_SerdesPinMode::SetPinMode()
{
    Region_Timer rt( "EVe_SerdesPinMode::SetPinMode", __FILE__, __LINE__, this );
    RTTS_TRACE5(EV_PIN_MODE,"EVe_SerdesPinMode::SetPinMode(%d, DriverMode = %d, CompareMode = %d, LoadMode = %d VComMOde = %b)"
		, (int)PinDef, DriverMode, CompareMode, LoadMode, VComMode); 

    if( DriverMode != EV_SERDES_NO_DM ) {
	load_drv_cache(PinDef, DriverMode);	
    }

    if( CompareMode != EV_SERDES_NO_CM ) {
	int32 mask_bit = 0x0;
	if( CompareMode== EV_SERDES_CM_MASK )
	    mask_bit = EVh_SD_CMPCHMSK_ALL | EVh_SD_CMPCHMSK_WE;
	else
	    mask_bit = 0x0 | EVh_SD_CMPCHMSK_WE;
	Ev_HSIO_Fmt16_Write( SCMPCHMSK, PinDef, mask_bit, HSIO_CHAN_RX );

    }
    
    if( LoadMode != EV_SERDES_NO_LM ) {
	  int32 load_mode = 0x0;
	  bool vterm_off = false; // false is on (the normal condition), true is off
	
	  switch( LoadMode ) {
	  case EV_SERDES_LM_OFF:
		load_mode = EVh_LODI_TERM_DIS_WE | EVh_LODI_TERM_DIS_BIT;
		vterm_off = true;
		break;
	  case EV_SERDES_LM_VTT:
		load_mode = EVh_LODI_TERM_DIS_WE;
		vterm_off = false;
		break;
	  default:
	    break;
	  }
	
	  // load mode must be delayed, if we are in dut safe mode, until after "connect"
	  // any pins which are not in DUT safe mode get vterm mode applied now
	  // if the pin is AC coupled, and use asks for vterm off, we will ignore his request since this will cause an error condition (yellow led)
	  evHsioIterator HsioChanIter(PinDef.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_4_rx);
	  int32 hsio_tChan= TR_NULL_PIN;
	  bool dc_coupled = false;
	  bool dut_safe = false;
	  while( (hsio_tChan = HsioChanIter.Next()) != TR_NULL_PIN ) {
		dut_safe = ev_conf.HSIO_State.HSIODutSafeActState(hsio_tChan);
		dc_coupled = (ev_conf.HSIO_State.GetHSIOCoupling(hsio_tChan) & 1);
		
		if (dc_coupled) { // if it is dc coupled, can set the user's desired state, but not necessarily apply it yet
		  ev_conf.HSIO_State.SetHSIOVTermState(hsio_tChan, vterm_off); // set the vterm enable cache value to what the user specified
		}
		else {
		  vterm_off = false; // override the user state if necessary
		  ev_conf.HSIO_State.SetHSIOVTermState(hsio_tChan, vterm_off); // set the cache value to vterm enable
		}
		if (!dc_coupled && vterm_off) { // error condition, may want to insert an error here
		  vterm_off = false;
		}
		
		if (!dut_safe) { // apply the value
		  if (vterm_off) {
			load_mode = EVh_LODI_TERM_DIS_WE | EVh_LODI_TERM_DIS_BIT; // vterm off
		  }
		  else {
			load_mode = EVh_LODI_TERM_DIS_WE; // vterm on
		  }
		  evReg.Write(LORXCSR, hsio_tChan, load_mode);
		}
	  }
	}
    if( VComMode != EV_SERDES_NO_VCOM ) {

	  if( VComMode == EV_SERDES_VCOM_ON ) {
	    Ev_HSIO_Set_Vcom_Flag( PinDef, true );

	  }

	  else if( VComMode == EV_SERDES_VCOM_OFF )
	    Ev_HSIO_Set_Vcom_Flag( PinDef, false );
    }

    if( JitterMode != EV_SERDES_NO_JM ) {
	int32 jtr_mode = EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL_WE | EVr_SJITTERCSR_SD_JITTER_EN_WE;
	if( JitterMode == EV_SERDES_JITTER_PATTERN ) {
	    jtr_mode |= EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL;
	    Ev_HSIO_Fmt16_Write( SJITTERCSR, PinDef, jtr_mode, HSIO_CHAN_TX );
	}
	else if( JitterMode == EV_SERDES_JITTER_OFF ) {
	    Ev_HSIO_Fmt16_Write( SCMPCHMSK, PinDef, jtr_mode, HSIO_CHAN_TX );
	}
    }

    RTTS_TRACE0(EV_PIN_MODE,"EVe_SerdesPinMode::SetPinMode complete");
} // end of SetPinMode


void EVe_SerdesPinMode::GetPinMode()
{
    Region_Timer rt( "EVe_SerdesPinMode::GetPinMode", __FILE__, __LINE__, this );
    int32 reg_value(0);
    if( &DriverMode != NULL ) {
	DriverMode = get_drv_cache(PinDef);	
    }
    
    if( &CompareMode != NULL ) {
	CompareMode =EV_SERDES_NO_CM;
	reg_value = 0;
	Ev_HSIO_Fmt16_Read( SCMPCHMSK, PinDef, reg_value);
	if( reg_value == TR_MULTI_INT ) 
	    CompareMode = EV_SERDES_NO_CM;
	else {
	    reg_value = reg_value & EVh_SD_CMPCHMSK_MASK;
	    if( reg_value == EVh_SD_CMPCHMSK_ALL )
		CompareMode = EV_SERDES_CM_MASK;
	    else if( reg_value == 0x0 )
		CompareMode = EV_SERDES_CM_PATTERN;
	}
	
    }
    
    if( &LoadMode != NULL ) {
	LoadMode   = EV_SERDES_NO_LM;
	reg_value  = 0;
	Ev_HSIO_Fmt4_Read( LORXCSR, PinDef, reg_value );
	if( reg_value == TR_MULTI_INT )
	    LoadMode = EV_SERDES_NO_LM;
	else {
	    reg_value = reg_value & EVh_LODI_TERM_DIS_MASK;
	    if( reg_value )
		LoadMode = EV_SERDES_LM_OFF;
	    else
		LoadMode = EV_SERDES_LM_VTT;

	}
    }
    
    if( &VComMode != NULL ) {
	bool          firstVal, vcomActState;
	TPAPinIterator pin_iter (PinDef);    
	int           Pin;
	evPin         TempPin;

	int           ii = 0;
	while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    ev_SiteIterator site_iter (cxt ->ActiveSites );
	    for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
		int32 tChan    = TempPin.MapToTestCh(site);
		vcomActState = ev_conf.HSIO_State.HSIOVComActState( tChan );
		if( ii == 0 )
		    firstVal = vcomActState;
		else {
		    if( firstVal != vcomActState ) {
			VComMode = EV_SERDES_NO_VCOM;
			break;
		    }
		}

		if( vcomActState )
		    VComMode = EV_SERDES_VCOM_ON;
		else
		    VComMode = EV_SERDES_VCOM_OFF;		
		ii++;
	    }
	}
    }

    if( &JitterMode != NULL ) {
	JitterMode   = EV_SERDES_NO_JM;
	reg_value  = 0;
	Ev_HSIO_Fmt16_Read( SJITTERCSR, PinDef, reg_value );
	if( reg_value == TR_MULTI_INT )
	    JitterMode = EV_SERDES_NO_JM;
	else {
	    reg_value = reg_value & EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL;
	    if( reg_value )
		JitterMode = EV_SERDES_JITTER_PATTERN;
	    else
		JitterMode = EV_SERDES_JITTER_OFF;

	}
    }

    RTTS_TRACE5(EV_GET_PIN_MODE,"EVe_SerdesPinMode::GetPinMode(%d, Drive=0x%08x, Compare=0x%08x, Load=0x%08x, VCom=0x%08x )",     
		(int)PinDef, &DriverMode, &CompareMode, &LoadMode, &VComMode);
} // end of GetPinmode




void load_drv_cache(const EV_Pgid &pgid, ev_RTLS_serdes_drv_mode drvMode)
{
    int32 tChan= TR_NULL_PIN;
    if( drvMode == EV_SERDES_DM_PATTERN ) {	
	evHsioIterator HsioChanIter(pgid.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
	while( (tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {	    		
	    int   tOffset = ( tChan - HSIOTX1P) %  EV_HSIO_CHANNELS_PER_LANE;	    
	    if(( tOffset == EV_HSIO_TX_P_CHAN) ||
	       ( tOffset == EV_HSIO_TX_N_CHAN)    ){
		int oob = 0x5 | ( 0x8 << 3 );
		evReg.Write( LOTXOOBCTL, tChan, oob  );
		ev_conf.HSIO_State.SetHSIOOOBCTL( tChan, oob );	
		int dp  = 0x2 << 14;
		evReg.Write(   STXDPCTL, tChan, dp   );
		ev_conf.HSIO_State.SetHSIOSTXDPCTL( tChan, dp );			
		evReg.Write(    LOTXCSR, tChan, 0x5  );    // switch to Lapis			
	    }
	}
    } 	// if drvMode == EV_SERDES_DM_PATTERN
    else {
	
	bool pFlag = false;
	bool nFlag = false;
	evHsioIterator HsioChanIter(pgid.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_1);
	while( (tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {	    
	    int   tOffset = ( tChan - HSIOTX1P) %  EV_HSIO_CHANNELS_PER_LANE;	    
	    if( tOffset == EV_HSIO_TX_P_CHAN ) 
		pFlag = true;
	    else if( tOffset == EV_HSIO_TX_N_CHAN ) 
		nFlag = true;
	}	
	
	int   dp      = 0x3 << 16     // term signal select oob
	                | 0x3 << 14;  // SW control of term signal
	int   oob     = 0x9 << 3      // pshifton = mshifton =0, shiftpol = 1
	                | 0x4;

	if( drvMode == EV_SERDES_DM_HIGH ) {
	    
	    if( (nFlag == true) && ( pFlag == false) ) {
		dp |= 0x2 << 18;         // p low				
	    } else if ( pFlag == true ) {
		dp |= 0x3 << 18;        // p high 
	    }	  
	
	} else if (  drvMode == EV_SERDES_DM_LOW ) {
	    if( (nFlag == true) && ( pFlag == false) ) {
		dp |= 0x3 << 18;        // n low			
	    } else if ( pFlag == true ) {
		dp |= 0x2 << 18;        // b high
	    }
	}
	Ev_HSIO_Fmt4_Write( STXDPCTL,   pgid,   dp, HSIO_CHAN_TX);
	ev_conf.HSIO_State.SetHSIOSTXDPCTLByPgid( pgid, dp );	
	Ev_HSIO_Fmt4_Write( LOTXOOBCTL, pgid,  oob, HSIO_CHAN_TX );
	ev_conf.HSIO_State.SetHSIOOOBCTLByPgid( pgid, oob );
        Ev_HSIO_Fmt4_Write( LOTXCSR,    pgid,  0x4, HSIO_CHAN_TX); // signal from SD FPGA
    }
    ev_conf.HSIO_State.SetHSIODrvModeByPgid( pgid, (int)drvMode );
}

ev_RTLS_serdes_drv_mode get_drv_cache(const EV_Pgid &pgid)
{
    int32 firstVal, txdsrc_data = 0xf;
    bool first_flag = true;
    ev_RTLS_serdes_drv_mode ret_drv_mode(EV_SERDES_NO_DM);
    
    ev_HSIO_PPmuNotBusy( pgid, EVr_HSIO_CPU_FIFO_NOT_EMPTY |			    
			       EVr_HSIO_ANY_BUSY             );
    
    int drv_mode = 0;
    if(ev_conf.HSIO_State.GetHSIODrvModeByPgid( pgid, drv_mode ) )
	ret_drv_mode = (ev_RTLS_serdes_drv_mode)drv_mode;
    
    return ret_drv_mode;
}


static bool Channel_Fmt4_Cache[EV_NUM_HSIO_PINS/ EV_HSIO_CHANNELS_PER_LANE];
void Ev_HSIO_Fmt4_Write(reg_names reg_name, const EV_Pgid &Pgid, int32 value,HSIO_CHAN_SELECT tx_rx){
    
    
    TPAPinIterator pin_iter (Pgid);    
    bool          tExecute(false);
    int           Pin;
    evPin         TempPin;
    memset( Channel_Fmt4_Cache, 0, sizeof(Channel_Fmt4_Cache) );
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan   = TempPin.MapToTestCh(site);
	    int   tIdx    = (tChan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_LANE;
	    int   tOffset = (tChan - HSIOTX1P) % EV_HSIO_CHANNELS_PER_LANE;
	    if( (tIdx >= 0 ) && (tIdx <= (EV_NUM_HSIO_PINS/ EV_HSIO_CHANNELS_PER_LANE)) && 
                (Channel_Fmt4_Cache[tIdx] == false) ) {
		evTestCh evChan(tChan);
		if( (tx_rx == HSIO_CHAN_TX) && 
		    ((tOffset == EV_HSIO_TX_P_CHAN) || (tOffset == EV_HSIO_TX_N_CHAN) ) )
		    tExecute = true;
		else if((tx_rx == HSIO_CHAN_RX) && 
			((tOffset == EV_HSIO_RX_P_CHAN) || (tOffset == EV_HSIO_RX_N_CHAN)) )
		    tExecute = true;
		else if( tx_rx == HSIO_CHAN_ALL)
		    tExecute = true;
		if( tExecute ) {
		    evReg.Write( reg_name, tChan, value );
		    Channel_Fmt4_Cache[tIdx] =  true;
		    tExecute                 =  false;
		}
	    }
	}
    }
}

void Ev_HSIO_Fmt4_Read(reg_names reg_name, const EV_Pgid &Pgid, int32& value ){
    
    TPAPinIterator pin_iter (Pgid);    
    int Pin, ii;
    evPin TempPin;
    int32 firstVal   = TR_NO_INT;
    memset( Channel_Fmt4_Cache, 0, sizeof(Channel_Fmt4_Cache) );
    ii = 0;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan = TempPin.MapToTestCh(site);
	    int   tIdx  = (tChan - HSIOTX1P) /  EV_HSIO_CHANNELS_PER_LANE;
	    if( (tIdx >= 0 ) && (tIdx <= (EV_NUM_HSIO_PINS/ EV_HSIO_CHANNELS_PER_LANE)) && 
		(Channel_Fmt4_Cache[tIdx] == false) ) {
		value = evReg.Read( reg_name, tChan );
		Channel_Fmt4_Cache[tIdx] =  true;
		if( ii == 0 )
		    firstVal = value;
		else {
		    if( firstVal != value ) {
			value = TR_MULTI_INT;
			return;
		    }
		}
		ii++;
	    }
	}
    }
}


static bool Channel_Fmt16_Cache[EV_NUM_HSIO_PINS/EV_HSIO_CHANNELS_PER_SD];
void Ev_HSIO_Fmt16_Write(reg_names reg_name, const EV_Pgid &Pgid,int32 value,HSIO_CHAN_SELECT tx_rx){
    
    
    TPAPinIterator pin_iter (Pgid);    
    bool          tExecute(false);
    int           Pin;
    evPin         TempPin;
    memset( Channel_Fmt16_Cache, 0, sizeof(Channel_Fmt16_Cache) );
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan   = TempPin.MapToTestCh(site);
	    int   tIdx    = (tChan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_SD;
	    int   tOffset = (tChan - HSIOTX1P) % EV_HSIO_CHANNELS_PER_SD;
	    if( (tIdx >= 0 ) && (tIdx <= (EV_NUM_HSIO_PINS/EV_HSIO_CHANNELS_PER_SD)) && 
		(Channel_Fmt16_Cache[tIdx] == false) ) {
		if((tx_rx == HSIO_CHAN_TX) && 
		   ((tOffset == EV_HSIO_TX_P_CHAN) ||(tOffset == EV_HSIO_TX_N_CHAN)))
		    tExecute = true;
		else if((tx_rx == HSIO_CHAN_RX) && 
			((tOffset == EV_HSIO_RX_P_CHAN) || (tOffset == EV_HSIO_RX_N_CHAN)))
		    tExecute = true;
		else if( tx_rx == HSIO_CHAN_ALL )
		    tExecute = true;
		if( tExecute ) {
		    evReg.Write( reg_name, tChan, value );
		    Channel_Fmt16_Cache[tIdx]=  true;
		    tExecute                 =  false;
		}
	    }
	}
    }
}

void Ev_HSIO_Fmt16_Read(reg_names reg_name, const EV_Pgid &Pgid, int32& value){
    
    TPAPinIterator pin_iter (Pgid);    
    int Pin, ii;
    evPin TempPin;
    int32 firstVal   = TR_NO_INT;
    memset( Channel_Fmt16_Cache, 0, sizeof(Channel_Fmt16_Cache) );
    ii = 0;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan = TempPin.MapToTestCh(site);
	    int   tIdx  = (tChan - HSIOTX1P) / EV_HSIO_CHANNELS_PER_SD;
	    if( (tIdx >= 0 ) && (tIdx <= (EV_NUM_HSIO_PINS/EV_HSIO_CHANNELS_PER_SD)) && 
		(Channel_Fmt16_Cache[tIdx] == false) ) {
		value = evReg.Read( reg_name, tChan );
		Channel_Fmt16_Cache[tIdx] =  true;
		if( ii == 0 )
		    firstVal = value;
		else {
		    if( firstVal != value ) {
			value = TR_MULTI_INT;
			return;
		    }
		}
		ii++;
	    }
	}
    }
}

void Ev_HSIO_Set_Vcom_Flag( EV_Pgid &Pgid, bool vcom_ena )
{
    TPAPinIterator pin_iter (Pgid);    
    int           Pin;
    evPin         TempPin;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {

	HSIO_Event event;
 
	event.vcom_op  = true;
	event.vcom_flg = vcom_ena;
	ev_conf.HSIO_State.UpdateStateMachine( Pin, event );
    }
}


#endif          // #if define(TPA)
