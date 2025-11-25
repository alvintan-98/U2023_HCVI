/**********************************************************************
     Created:   Ted Johns
     Module:    FX1_EVe_SerdesLevels.cxx
     Description:
     History:
***********************************************************************/

#include <etic/EVe_SerdesLevels.hxx>
#include <rtts_macros.h>
#include <param_limits.h>

#ifdef TPA
#include <reg_exceptions.h>
#include <ev_hsio_support.h>
#include <evHsioIterators.hxx>
#include <math.h>
#endif

#if TPA

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

extern bool ev_HSIO_PPmuNotBusy( const EV_Pgid &Pgid, int32 busyMask );
extern void serdes_set_inh(const EV_Pgid& pin_def, bool update );

static bool Channel_Cache[EV_NUM_HSIO_PINS];

const int32  EVr_HSIO_PPMU_EQUALIZER_WR       =  0x8 ;
const int32  EVr_HSIO_PPMU_EMPHASIS_MASK      =  0x1F;
const double EVr_HSIO_PRE_EMPH_MAX_PERCENTAGE =  40.0;

void  EV_Lodi_LevelPreSetup(const EV_Pgid &Pgid);
void  EV_Lodi_LevelPosSetup(const EV_Pgid &pgid);

static void Ev_HSIO_Set_Vcom_Val( const EV_Pgid &Pgid, float vcom_val );
static bool Ev_HSIO_Get_Vcom_Val( const EV_Pgid &Pgid, float &vcom_val );

static void   Ev_HSIO_Write(reg_names reg_name, const EV_Pgid &Pgid,  tr_float_t value);
static void   Ev_HSIO_Write(reg_names reg_name, const EV_Pgid &Pgid,  int32      value);
static void   Ev_HSIO_Read(reg_names reg_name, const EV_Pgid &Pgid, int32& value );
static void   Ev_HSIO_Read(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t &value, int32 evRange);

void EVe_SerdesLevels::
Execute()
{
    if (Action == SET)
	SetLevels();
    else
	return_val = GetLevels();
}

void EVe_SerdesLevels::
SetLevels()
{
    
    Region_Timer rt( "SetLevels", __FILE__, __LINE__, this );
    TR_DEBUG8(TR_LEVELS,BIT_0,0,"EVe_SerdesLevels::SetLevels(%d, %f, %f, %f, %f, %f, %f, %f )",
                (int)PinDef, Vil, Vih, Vob, Vcom, Emphasis, Vref, Equalization );
    
    EV_Lodi_LevelPreSetup( PinDef );
    
    if (TR_DEBUG(TR_LEVELS, BIT_1, 0) ) {
	//evReg.Write( CBALL,    0x0,  0x3 );
	//evReg.Write( BPEINH,   0x0,  0x3 );
	//evReg.Write( CBALL,    0x0,  0x2 );
    } else {
	bool dut_safe;
	if( ev_conf.HSIO_State.GetHSIODutSafeActStateByPgid( PinDef, dut_safe)) {
	    if( dut_safe == false ) {
		ev_HSIO_PPmuNotBusy( PinDef, EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY );
		serdes_set_inh( PinDef, false );
		ev_HSIO_PPmuNotBusy( PinDef, EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY );
	    }
	}
    }
    

    if( F_SPECIFIED(Vil) && F_SPECIFIED(Vih)  ) {
	float lodi_vih  = Vih;
	float lodi_vis  = Vil  - Vih; // negative voltage ref
			
	Ev_HSIO_Write( BDRHREF, PinDef, lodi_vih );
	Ev_HSIO_Write( BDRSREF, PinDef, lodi_vis );		
    }
    
    if( F_SPECIFIED(Emphasis) ) {
	int32 reg_emphasis = (computePeakSettingFromPercentage(Emphasis)) & EVr_HSIO_PPMU_EMPHASIS_MASK; 
	Ev_HSIO_Write( LOTXPRPKSD, PinDef, reg_emphasis );
	Ev_HSIO_Write( LOTXPRPKSI, PinDef, reg_emphasis );
    }

    if(  F_SPECIFIED(Vob) && F_SPECIFIED(Vih) ) {
	float lodi_shift = Vob  - Vih; 
	Ev_HSIO_Write(BVSFTP,  PinDef, lodi_shift );	
	Ev_HSIO_Write(BVSFTN,  PinDef, lodi_shift );
	ev_conf.HSIO_State.SetHSIOVSFTValByPgid( PinDef, lodi_shift                                                                                     );
    }
    
    if( F_SPECIFIED(Equalization ) ) {
	int32 reg_equal = (compute_equalizer_bit(Equalization)) | EVr_HSIO_PPMU_EQUALIZER_WR;
	Ev_HSIO_Write( LORXEQHYS , PinDef, reg_equal );
    }

    if( F_SPECIFIED(Vod ) ) {
	Ev_HSIO_Write( BDCRHREF, PinDef, Vod ); 
    }

    if( F_SPECIFIED(Vref ) ) {
	Ev_HSIO_Write( BVCTRMREF, PinDef, Vref );
	ev_conf.HSIO_State.SetHSIOVTermValByPgid( PinDef, Vref ); 
    }

    if( F_SPECIFIED(Vcom ) ) {
	Ev_HSIO_Set_Vcom_Val( PinDef, Vcom );
    }

    if (TR_DEBUG(TR_LEVELS, BIT_1, 0) ) {
	//evReg.Write( CBALL,    0x0,  0x3 );
	//evReg.Write( BPEINH,   0x0,  0x3 );
	//evReg.Write( CBALL,    0x0,  0x2 );
    } else {
	bool dut_safe;
	if( ev_conf.HSIO_State.GetHSIODutSafeActStateByPgid( PinDef, dut_safe)) {
	    if( dut_safe == false ) {
		ev_HSIO_PPmuNotBusy( PinDef, EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY );
		serdes_set_inh( PinDef, true );
		ev_HSIO_PPmuNotBusy( PinDef, EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY );
	    }
	}
    }

    
    EV_Lodi_LevelPosSetup( PinDef );

    TR_DEBUG0(TR_LEVELS,BIT_0,0,"EVe_SerdesLevels::SetLevels complete");
}

tr_error_codes_t EVe_SerdesLevels::
GetLevels()
{
    Region_Timer rt( "GetLevels", __FILE__, __LINE__, this );
    int32 dummy_range = 0; 
    
    TR_DEBUG8(TR_GET_LEVELS,BIT_0,0,
	      "EVe_SerdesLevels::GetLevels(%d, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, )",
	      (int)PinDef, Vil, Vih, Vob, Vcom, Emphasis, Vref, Equalization );

    float lodi_vih     = 0.0; //Vih;
    float lodi_vis     = 0.0; //Vil  - Vih; // negative voltage ref
    float lodi_shift_p = 0.0; //Vob  - Vih; 
    float lodi_shift_n = 0.0; //Vob  - Vih;
    int32 reg_equal    = 0  ;
    int32 reg_iPeakSD  = 0  ;
    int32 reg_iPeakSI  = 0  ;

    ev_HSIO_PPmuNotBusy(    PinDef, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			            EVr_HSIO_DAC_BUSY           |
			            EVr_HSIO_ANY_BUSY             );
			    
    Ev_HSIO_Read(BDRHREF,   PinDef, lodi_vih,     dummy_range );
    Ev_HSIO_Read(BDRSREF,   PinDef, lodi_vis,     dummy_range );    
    Ev_HSIO_Read( BVSFTP,   PinDef, lodi_shift_p, dummy_range );  
    Ev_HSIO_Read( BVSFTN,   PinDef, lodi_shift_n, dummy_range );
    Ev_HSIO_Read(LORXEQHYS, PinDef, reg_equal );
    
    Ev_HSIO_Read(LOTXPRPKSD, PinDef, reg_iPeakSD );
    Ev_HSIO_Read(LOTXPRPKSI, PinDef, reg_iPeakSI );
    
    Ev_HSIO_Read( BDCRHREF,  PinDef, Vod,  dummy_range ); 
    Ev_HSIO_Read( BVCTRMREF, PinDef, Vref, dummy_range ); 
    Ev_HSIO_Get_Vcom_Val(  PinDef, Vcom );

    Equalization = compute_equalizer_percent( reg_equal );

    if( reg_iPeakSD != reg_iPeakSI ) 
	Emphasis = TR_MULTI_FLOAT;
    else
	Emphasis = computePercentageFromPeakSetting(reg_iPeakSD );



    Vih = lodi_vih;
    Vil = lodi_vih + lodi_vis;
    Vob = lodi_shift_p + Vih;
    

    TR_DEBUG0(TR_GET_LEVELS,BIT_0,0,"EVe_SerdesLevels::GetLevels complete");

    if (Vil == TR_MULTI_FLOAT || Vih == TR_MULTI_FLOAT || Vob == TR_MULTI_FLOAT
	|| Vcom == TR_MULTI_FLOAT || Emphasis == TR_MULTI_FLOAT || Vref == TR_MULTI_FLOAT
	|| Equalization == TR_MULTI_FLOAT )
        return (EVe_MULTI_VALUES);
    else
        return (EVe_NO_ERROR);
}

void Ev_HSIO_Write(reg_names reg_name, const EV_Pgid &Pgid,  tr_float_t value){
    
    TPAPinIterator pin_iter (Pgid);    
    int Pin;
    evPin TempPin;
    memset( Channel_Cache, 0, sizeof(Channel_Cache) );
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan = TempPin.MapToTestCh(site);
	    int   tIdx  = (tChan - HSIOTX1P) / 4;
	    if( (tIdx >= 0 ) && (tIdx <= (EV_NUM_HSIO_PINS/4)) && (Channel_Cache[tIdx] == false) ) {
		evTestCh evChan(tChan);
		evWrite( reg_name, evChan, value );
		Channel_Cache[tIdx] =  true;
	    }
	}
    }
}

void Ev_HSIO_Write(reg_names reg_name, const EV_Pgid &Pgid,  int32 value){
    
    TPAPinIterator pin_iter (Pgid);    
    int Pin;
    evPin TempPin;
    memset( Channel_Cache, 0, sizeof(Channel_Cache) );
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan = TempPin.MapToTestCh(site);
	    int   tIdx  = (tChan - HSIOTX1P) / 4;
	    if( (tIdx >= 0 ) && (tIdx <= (EV_NUM_HSIO_PINS/4)) && (Channel_Cache[tIdx] == false) ) {
		evTestCh evChan(tChan);
		evWrite( reg_name, evChan, value );
		Channel_Cache[tIdx] =  true;
	    }
	}
    }
}


void Ev_HSIO_Read(reg_names reg_name, const EV_Pgid &Pgid, int32& value ){
    
    TPAPinIterator pin_iter (Pgid);    
    int Pin, ii;
    evPin TempPin;
    int32 firstVal   = TR_NO_INT;
    memset( Channel_Cache, 0, sizeof(Channel_Cache) );
    ii = 0;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan = TempPin.MapToTestCh(site);
	    int   tIdx  = (tChan - HSIOTX1P) / 4;
	    if( (tIdx >= 0 ) && (tIdx <= (EV_NUM_HSIO_PINS/4)) && (Channel_Cache[tIdx] == false) ) {
		evTestCh evChan(tChan);
		evRead( reg_name, evChan, value );
		Channel_Cache[tIdx] =  true;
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

void Ev_HSIO_Read(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t &value, int32 evRange ){
    
    TPAPinIterator pin_iter (Pgid);    
    int Pin, ii;
    evPin TempPin;
    float firstVal   = TR_NO_FLOAT;
    float EpsilonVal = reg_info[reg_name].rd_default_cal.cal_data1 * 2;
    memset( Channel_Cache, 0, sizeof(Channel_Cache) );
    ii = 0;
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan = TempPin.MapToTestCh(site);
	    int   tIdx  = (tChan - HSIOTX1P) / 4;
	    if( (tIdx >= 0 ) && (tIdx <= (EV_NUM_HSIO_PINS/4)) && (Channel_Cache[tIdx] == false) ) {
		evTestCh evChan(tChan);
		evRead( reg_name, evChan, value, evRange );
		Channel_Cache[tIdx] =  true;
		if( ii == 0 )
		    firstVal = value;
		else {
		    float diffVal = fabs( value - firstVal );
		    if( diffVal >  EpsilonVal ) {
			value = TR_MULTI_FLOAT;
			return;
		    }
		}
		ii++;
	    }
	}
    }
}

void Ev_HSIO_Set_Vcom_Val( const EV_Pgid &Pgid, float vcom_val )
{
    TPAPinIterator pin_iter (Pgid);    
    int           Pin;
    // int32         tAdjChan;
    evPin         TempPin;
    memset( Channel_Cache, 0, sizeof(Channel_Cache) );
    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for( ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {

	    int32 tChan    = TempPin.MapToTestCh(site);
	    int32 tAdjChan = tChan    ^ 0x1;
	    int   tIdx     = tChan    - HSIOTX1P;
	    int   tAdjIdx  = tAdjChan - HSIOTX1P;

            if( Channel_Cache[tIdx] == false  ) {
		if( ev_conf.HSIO_State.HSIOVComActState( tChan) ) {
		    evTestCh evChan(tChan);
		    evWrite( BPMUVF, evChan, vcom_val );
		}		
		ev_conf.HSIO_State.SetHSIOVComVal( tChan, vcom_val );
		Channel_Cache[tIdx] = true;
	    }

	    if( Channel_Cache[tAdjIdx] == false ) {
		if( ev_conf.HSIO_State.HSIOVComActState( tAdjChan) ) {
		    evTestCh evAdjChan(tAdjChan);
		    evWrite( BPMUVF, evAdjChan, vcom_val );
		}
		ev_conf.HSIO_State.SetHSIOVComVal( tAdjChan, vcom_val );
		Channel_Cache[tAdjIdx] = true;
	    }
	}
    }
}


bool Ev_HSIO_Get_Vcom_Val( const EV_Pgid &Pgid, float &vcom_val )
{
    return ev_conf.HSIO_State.GetHSIOVComValByPgid( Pgid, vcom_val );
}

void EV_Lodi_LevelPreSetup(const EV_Pgid &pin_def)
{
    Ev_HSIO_Write(BVSFTP,  pin_def, (float)0.0 );	
    Ev_HSIO_Write(BVSFTN,  pin_def, (float)0.0 );

    // polling for DAC busy
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			          EVr_HSIO_DAC_BUSY           |
                                  EVr_HSIO_ANY_BUSY            );


    // dignostic mode for the term signal p/n H/L Shift off
    //evWrite(   STXDPCTL, pin_def,  (0x3 << 14) | ( 0x3 << 16) );
    Ev_HSIO_Write(STXDPCTL,  pin_def, (0x3 << 14) | ( 0x3 << 16));

    // set up the Lodi to generate Vih on both pins (p, n)
    // when term is low
    //evWrite( LOTXOOBCTL, pin_def,  0x7 | ( 0x8 << 3 ) );
    Ev_HSIO_Write(LOTXOOBCTL,  pin_def, 0x7 | ( 0x8 << 3 ));

}

void  EV_Lodi_LevelPosSetup(const EV_Pgid &pin_def)
{

   ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			          EVr_HSIO_DAC_BUSY           |
			          EVr_HSIO_ANY_BUSY             );

   //Ev_HSIO_Write(BVSFTP,  pin_def, (float)0.0 );	
   //Ev_HSIO_Write(BVSFTN,  pin_def, (float)0.0 );

    // polling for DAC busy
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			          EVr_HSIO_DAC_BUSY           |
                                  EVr_HSIO_ANY_BUSY            );

    // 0x45
    Ev_HSIO_Write(LOTXOOBCTL,  pin_def, 0x5 | ( 0x8 << 3 ));

    // make sure LOTXOOBCTL has been executed, before execute STXDPCTL
    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			          EVr_HSIO_DAC_BUSY           |
			          EVr_HSIO_ANY_BUSY             );

    //evWrite( STXDPCTL,   pin_def, 0x2 << 14         );
    Ev_HSIO_Write( STXDPCTL,  pin_def, 0x2 << 14 );

    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			          EVr_HSIO_DAC_BUSY             );

    // restore of OOBCTL
    int oobctl;
    ev_conf.HSIO_State.GetHSIOOOBCTLByPgid( pin_def, oobctl );
    oobctl |= (BIT_0 << 2 | BIT_0 << 6) ;
    //evWrite( LOTXOOBCTL, pin_def, oobctl );
    Ev_HSIO_Write( LOTXOOBCTL,  pin_def, oobctl );

    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			          EVr_HSIO_DAC_BUSY             );
    // restore STXDPCTL
    int stxdpctl = 0;
    ev_conf.HSIO_State.GetHSIOSTXDPCTLByPgid( pin_def, stxdpctl );
    stxdpctl |=  (BIT_0 << 15 | BIT_0 << 17 );
    //evWrite( STXDPCTL, pin_def, stxdpctl );
    Ev_HSIO_Write( STXDPCTL,  pin_def, stxdpctl );

    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			          EVr_HSIO_DAC_BUSY             );

    evHsioIterator HsioChanIter(pin_def.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_4);
    int32 hsio_tChan= TR_NULL_PIN;    
    while( (hsio_tChan =HsioChanIter.Next()) != TR_NULL_PIN ) {	
	evTestCh evChan(hsio_tChan);
	float vsft =ev_conf.HSIO_State.GetHSIOVSFTVal(hsio_tChan);
	evWrite( BVSFTP, evChan, vsft );
	evWrite( BVSFTN, evChan, vsft );	
    }

    ev_HSIO_PPmuNotBusy( pin_def, EVr_HSIO_CPU_FIFO_NOT_EMPTY |
			          EVr_HSIO_DAC_BUSY             );
}
#endif

#if !defined(TPA)

extern boolean IsHSIOPinType(const EV_Pgid& Pgid, const char *funcName);
extern boolean IsHSIOACCouple(const EV_Pgid& Pgid );

static boolean BadParameterVOB( float vob, float vih, const EV_Pgid& pinDef );

boolean EVe_SerdesLevels::
ParamCheck() const
{
    char error_msg[512];
    
    if(ETIC_NEED_PARAM_CHECK() && Action== GET ) {
		
	if( !IsHSIOPinType(PinDef, "EVe_SerdesLevels::ParamCheck"  ))
	    return (FALSE);

        if (BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef))
            return(FALSE);        
    }

    if( ETIC_NEED_PARAM_CHECK() && Action== SET ) {
	
	if( !IsHSIOPinType(PinDef, "EVe_SerdesLevels::ParamCheck"  ))
	    return  FALSE;

        if (BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef))
            return(FALSE); 

	
	if( F_SPECIFIED(Vil) && !F_SPECIFIED(Vih) ) {
	    sprintf(error_msg, "Vih is not specified when Vil is specified\n");
	    StoreTextError(error_msg, "EVe_SerdesConnect::ParamCheck");
	    return FALSE;
	}
	
	if( F_SPECIFIED(Vob) && !F_SPECIFIED(Vih) ) {
	    sprintf(error_msg, "Vih is not specified when Vob is specified\n");
	    StoreTextError(error_msg, "EVe_SerdesConnect::ParamCheck");
	    return FALSE;
	}	
	
	
	if( F_SPECIFIED(Vil) && F_SPECIFIED(Vih) ) {
	  
	    tr_float_t vswing     = Vil  - Vih;
	    tr_float_t vswing_min = reg_limits[(reg_names)BDRSREF].min_limit + Vih;
	    tr_float_t vswing_max = reg_limits[(reg_names)BDRSREF].max_limit + Vih;
	    
	    char buff[128];
	    bool statErr = true;

	    if (!evFloatGTEQ(vswing_min, Vil))
		statErr = false;
	    
	    if (!evFloatLTEQ(vswing_max, Vil))
		statErr = false;
	    
	    if( !statErr ) {
		sprintf(buff, "Vil %s Min = %f Value= %f Max=%f \n",  EV_NS(evR_get_pin_name (PinDef)),
			vswing_min, Vil, vswing_max );
		StoreTextError( buff, "EVe_SerdesLevels::ParamCheck");	    
		return FALSE;
	    }		    
	    
	    float sepration_dvh = 0.100; // 100 mV
	    if( BadParameter((reg_names)EVp_VIH_HSIO,Vih,(reg_names)EVp_VIL_HSIO,Vil,
			     evFloatFloor(sepration_dvh),PinDef,EVp_GREATER_THAN) ) {
		return FALSE;
	    }
	}

	if( F_SPECIFIED(Vref) ) {
	    if( BadParameter((reg_names) EVp_VREF_HSIO, Vref,  PinDef ) )
		return FALSE;
	}
	
	if( F_SPECIFIED(Vcom) ) {
	    
	    if( !IsHSIOACCouple( PinDef )) {
		sprintf(error_msg, "VCOM Pin %s is not AC Couple Pin Type", EV_NS(evR_get_pin_name (PinDef)) );
		tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, error_msg);
		return FALSE;
	    }

	    // check all the pin is AC_COUPLE
	    if( BadParameter((reg_names) EVp_VOB,       Vob,   PinDef )) 
		return FALSE;
	}
	
	float sepration_dvh = 0.25;	    
	if( BadParameter((reg_names) EVp_VIH_HSIO,  Vih,   PinDef   )  ||
	    BadParameter((reg_names) EVp_VREF_HSIO, Vref,  PinDef   )  || 
	    BadParameter((reg_names) EVp_VCOM,      Vcom,  PinDef   )  ||
	    BadParameter((reg_names) EVp_VOD,       Vod,   PinDef   )  || 
	    BadParameter((reg_names) EVp_VIL_HSIO,  Vil,   PinDef   )  ||
	    BadParameter((reg_names) EVp_EMPHASIS,  Emphasis, PinDef)  ||
	    BadParameter((reg_names) EVp_EQUALIZATION, Equalization, 
			 PinDef                                     )  ||
	    BadParameterVOB(         Vob,           Vih,   PinDef )){
	    return FALSE;
	}	

	/*
	//float sepration_dvh = GetHSIOMinDVHDVLseparation (pin_def);
	if( BadParameter((reg_names)EVp_VIH_HSIO,Vih,(reg_names)EVp_VIL_HSIO,Vil,
			 evFloatFloor(sepration_dvh),PinDef,EVp_GREATER_THAN) ) {
	    return FALSE;
	}
	*/
    }
    return TRUE;
}

boolean BadParameterVOB( float vob, float vih, const EV_Pgid& pinDef ) {
    
    if( F_SPECIFIED(vob) && F_SPECIFIED(vih) ) {
	char buff[128];
	bool statErr = true;	
	tr_float_t vob_min = reg_limits[(reg_names)BVSFTP].min_limit + vih;
	tr_float_t vob_max = reg_limits[(reg_names)BVSFTP].max_limit + vih;
	
	if (!evFloatGTEQ(vob_min, vob))
	    statErr = false;
	
	if (!evFloatLTEQ(vob_max, vob))
	    statErr = false;
	
	if( !statErr ) {
	    sprintf(buff, "Vob %s Min = %f Value= %f Max=%f \n",  EV_NS(evR_get_pin_name (pinDef)),
		    vob_min, vob, vob_max );
	    StoreTextError( buff, "EVe_SerdesLevels::ParamCheck");	    
	    return TRUE;
	}		    		    
    }
    return FALSE;
}
#endif		// #if !defined(TPA)
    
