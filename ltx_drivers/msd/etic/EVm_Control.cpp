
//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Andy Day
// Module: EVm_Control.cpp
// Created: Aug 13, 2004
// Description:
//
// History:
//    08-13-2004  aday   Initial version
//

#ifdef WIN32
static int SETIMEASV_FLOAT =0;
static int SETIMEASI_FLOAT =0;
static int PPMUMEAS_FLOAT  =0;
#else
static int SETIMEASV_FLOAT =1;
static int SETIMEASI_FLOAT =1;
static int PPMUMEAS_FLOAT  =1;
#endif

#include <string>

#include <EVm_WriteReg.h>

#include "EVm_ReadReg.h"
#include <EVm_Iterator.h>

#include <evIterator.hxx>
#include <FXInstrumentShadow.h>

#include <EVm_Trace.h>
#include "FX1_reg_ranges.hxx"
#include <EVm_Context.hxx>
#include <IDrivers.h>
#include <Sba/SbaIDriver.h>

extern void ev_CreateInvalidHWError (const EV_Pgid pins); // defined in EVm_Clocks.cpp

static EV_Pgid SelectPinIndex(const EV_Pgid& pins, int index);

MSD_ETIC_API MSD_STATUS SetPPMUMeasureType (int p1, int p2, int p3)
{
	SETIMEASV_FLOAT =p1;
	SETIMEASI_FLOAT =p2;
	PPMUMEAS_FLOAT  =p3;

	return MSD_OK;

}



void EVm_MsdPinControl::Init( void )
{
    m_dataInd->CtrlMode  = MSD_PATTERN;
    m_dataInd->DrvrMode  = MSD_HIZ; 
    m_dataInd->SetVterm  = FALSE;
    m_dataInd->SetStatic = FALSE;
    m_dataInd->SetHold   = FALSE;
	m_dataCxt->SetILoad  = FALSE;

    for ( int mask = 0; mask < num_MSD_Relays; mask++ )
    {
	m_dataInd->RelayMask[ mask ] = 0;
    }

    m_dataInd->PPMUCntrlReg = 0;

}

//	NOTE: following arrays must follow order of enum MSD_PinRelayState

    
static struct MsdPinRelaySetting
{
    reg_names      ctrlReg;
    unsigned int  open;
    unsigned int  close;
    unsigned int  mask;
    char 	   relayName[ 10 ];

} msdPinRelaySetting[] =
{
    {   PERLY,  RLY_MEAS_OFF,       RLY_MEAS_ON,        RLY_MEAS_MASK,     "MEAS"     },           // PERLY register
    {   PERLY,  RLY_BUS_OFF,        RLY_BUS_ON,         RLY_BUS_MASK,      "BUS"      },
    {   PERLY,  RLY_PPMU_OFF,       RLY_PPMU_ON,        RLY_PPMU_MASK,     "PPMU"     },
    {   PERLY,  RLY_PE_OFF,         RLY_PE_ON,          RLY_PE_MASK,       "DCL"      },
    {   PERLY,  RLY_READ_ONLY,      RLY_READ_ONLY,      RLY_HV_PE_MASK,    "PE_HV"    },
    {   PERLY,  RLY_READ_ONLY,      RLY_READ_ONLY,      RLY_DUT_HV_MASK,   "DUT"    },
    {   PERLY,  RLY_READ_ONLY,      RLY_READ_ONLY,      RLY_ATTN_BP_MASK,  "ATTN_MSK" },
    {   PERLY,  RLY_READ_ONLY,      RLY_READ_ONLY,      RLY_ATTN_ON_MASK,  "ATTN"    },

    {   PECAL,  CAL_CALHI_OFF,      CAL_CALHI_ON,      CAL_CALHI_ON_MASK,  "CALBUSHI" },           // PECAL register
    {   PECAL,  CAL_CALLO_OFF,      CAL_CALLO_ON,      CAL_CALLO_OFF_MASK, "CALBUSLO" },
    {   PECAL,  CAL_ABUS1_OFF,      CAL_ABUS1_ON,      CAL_ABUS1_MASK,     "ABUS1"    },
    {   PECAL,  CAL_ABUS3_OFF,      CAL_ABUS3_ON,      CAL_ABUS3_MASK,     "ABUS3"    },
    {   PECAL,  CAL_C25MA_OFF,      CAL_C25MA_ON,      CAL_C25MA_MASK,     "R25MA"    },
    {   PECAL,  CAL_C2MA_OFF,       CAL_C2MA_ON,       CAL_C2MA_MASK,      "R2MA"     },
    {   PECAL,  CAL_C200UA_OFF,     CAL_C200UA_ON,     CAL_C200UA_MASK,    "R200UA"   },
    {   PECAL,  CAL_C20UA_OFF,      CAL_C20UA_ON,      CAL_C20UA_MASK,     "R20UA"    },
    {   PECAL,  CAL_C2UA_OFF,       CAL_C2UA_ON,       CAL_C2UA_MASK,      "R2UA"     }
};

static	int32  wrEnaBit[] = { 0x8, 0x20, 0x80, 0x2, 0x000, 0x000, 0x000, 0x000, 0x20, 0x80, 0x2, 0x8, 0x20000, 0x8000, 0x2000, 0x800, 0x200};
static	int32  relayBit[] = { 0x4, 0x10, 0x40, 0x1, 0x000, 0x000, 0x000, 0x000, 0x10, 0x40, 0x1, 0x4, 0x10000, 0x4000, 0x1000, 0x400, 0x100};

void EVm_MsdPinControl::SetPinRelayState( FX1_RELAY relay, boolean close )
{
    switch ( relay )
    {
	case FX1_MEAS :
	case FX1_BUS :
	case FX1_PPMU :
	case FX1_PE :
	case FX1_HV_PE :
        case FX1_DUT :
	case FX1_ATTN_MSK :
	case FX1_ATTN :
	    m_dataInd->RelayMask[ MSD_PERLY ] &= ~relayBit[ relay ];	// clear bits
	    if ( close )
		m_dataInd->RelayMask[ MSD_PERLY ] |= (wrEnaBit[ relay ] | relayBit[ relay ]);
	    else
		m_dataInd->RelayMask[ MSD_PERLY ] |= wrEnaBit[ relay ];
	    break;
	case FX1_CALBUSHI :
	case FX1_CALBUSLO :
	case FX1_ABUS1 :
	case FX1_ABUS3 :
	case FX1_R25MA :
	case FX1_R2MA :
	case FX1_R200UA :
	case FX1_R20UA :
	case FX1_R2UA :
	    m_dataInd->RelayMask[ MSD_PECAL ] &= ~relayBit[ relay ];	// clear bits
	    if ( close )
		m_dataInd->RelayMask[ MSD_PECAL ] |= (wrEnaBit[ relay ] | relayBit[ relay ]);
	    else
		m_dataInd->RelayMask[ MSD_PECAL ] |= wrEnaBit[ relay ];
	    break;
	default :
	    break;
    }
}

static struct MsdConnectPaths
{
    unsigned int  perlySetting;
    unsigned int  pecalSetting;
    char 	   pathName[ 10 ];

} msdConnectPaths[ MSD_MAX_CONN_STATE ][ MSD_MAX_CONN_PATH ] =
{
    {	//  connect
	{	SET_DUT_PATH,		DISABLE_ALL_CAL,	"DUT"      },
	{	SET_PPMU_PATH,		DISABLE_ALL_CAL,	"PPMU"     },
	{	SET_ENABLE_BUS,		SET_ABUS1_PATH,		"ABUS1"    },
	{	SET_ENABLE_BUS,		SET_ABUS3_PATH,		"ABUS3"    },
	{	SET_ENABLE_BUS,		SET_CALHI_PATH,		"CALHI"    },
	{	SET_ENABLE_BUS,		SET_CALLO_PATH,		"CALLO"    }
    },
    {	//  disconnect
	{	DISABLE_RELAYS,		DISABLE_ALL_CAL,	"DUT"      },
	{	DISABLE_RELAYS,		DISABLE_ALL_CAL,	"PPMU"     },
	{	DISABLE_RELAYS,		DISABLE_ALL_CAL,	"ABUS1"    },
	{	DISABLE_RELAYS,		DISABLE_ALL_CAL,	"ABUS3"    },
	{	DISABLE_RELAYS,		DISABLE_ALL_CAL,	"CALHI"    },
	{	DISABLE_RELAYS,		DISABLE_ALL_CAL,	"CALLO"    }
    }
};

static struct Msd_PinCtrlSettings	// FAFMTMD register
{
    unsigned int  dclcrVal;		// to be written into DCLCR   reg
    unsigned int  fafmtmdVal;		// to be written into FAFMTDT reg

}   msdPinCtrlSetting[ 2 ][ MSD_MAX_PIN_STATE ] =
{
    {	// non-static
	// non-static, zero
	{  SET_LLEAK_OFF|SET_DRVR_HIZ|SET_SLEW_100|SET_LOAD_ENA|SET_LDCAL_DIS,	// DCLCR =0x54A
				FORCE_CLEAR|SET_IO_ON|SET_DRIVE_LO  },		
	// non-static, one				
	{  SET_LLEAK_OFF|SET_DRVR_HIZ|SET_SLEW_100|SET_LOAD_ENA|SET_LDCAL_DIS,	// DCLCR =0x54A
				FORCE_CLEAR|SET_IO_ON|SET_DRIVE_HI        },	// 
	// non-static, hiz
	{  SET_LLEAK_OFF|SET_DRVR_HIZ|SET_SLEW_100|SET_LOAD_ENA|SET_LDCAL_DIS,	// DCLCR =0x54A
				FORCE_CLEAR|SET_IO_OFF				     },	// FAFMTMD = 0x2A

	// non-static, hold
	{  0x0,							// DCLCR no change		
				FORCE_HOLD     },	// FAFMTMD = 0x30
	// non-static, vterm
	{  	SET_LLEAK_OFF|SET_DRVR_VTT|SET_SLEW_100|SET_LOAD_DIS|SET_LDCAL_DIS,	// DCLCR =0x
				FORCE_CLEAR|SET_IO_OFF		},	// FAFMTMD = 0x2A
	// non-static, iload
	{  	SET_LLEAK_OFF|SET_DRVR_HIZ|SET_SLEW_100|SET_LOAD_ENA|SET_LDCAL_DIS,	// DCLCR =0x54A
				FORCE_CLEAR|SET_IO_OFF      },	// FAFMTMD = 0x830

	},

    {	// static
	// static, zero
	{  SET_LLEAK_OFF|SET_DRVR_HIZ|SET_SLEW_100|SET_LOAD_ENA|SET_LDCAL_DIS,	// DCLCR =0x54A
				FORCE_CLEAR|FORCE_ON_LO  },		
	// static, one				// FAFMTMD = 0x2B
	{  SET_LLEAK_OFF|SET_DRVR_HIZ|SET_SLEW_100|SET_LOAD_ENA|SET_LDCAL_DIS,	// DCLCR =0x54A
				FORCE_CLEAR|FORCE_ON_HI        },	// FAFMTMD = 0x2F
	// static, hiz
	{  	SET_LLEAK_OFF|SET_DRVR_HIZ|SET_SLEW_100|SET_LOAD_DIS|SET_LDCAL_DIS,	// DCLCR =0x
				FORCE_CLEAR|FORCE_OFF_LO     },	// FAFMTMD = 0x2A

	// static, hold
	{  0x0,							// DCLCR no change		
				FORCE_HOLD     },	// FAFMTMD = 0x30
	// static, vterm
	{  	SET_LLEAK_OFF|SET_DRVR_VTT|SET_SLEW_100|SET_LOAD_DIS|SET_LDCAL_DIS,	// DCLCR =0x
				FORCE_CLEAR|FORCE_OFF_LO     },	// FAFMTMD = 0x2A
	// static, iload
	{  	SET_LLEAK_OFF|SET_DRVR_HIZ|SET_SLEW_100|SET_LOAD_ENA|SET_LDCAL_ENA,	// DCLCR =0x54A
				FORCE_CLEAR|FORCE_OFF_LO     },	// FAFMTMD = 0x2A


	}
};

#if 0
void EVm_MsdPinControl::DebugDump( int debug_what )
{
    if ( debug_what & 1 )
    {
	printf(   "  Relays\n" );
	for ( int idx = 0; idx < FX1_MAX_RELAY; idx++ )
	{
	    printf(   "\t%10s :%7s%s", 
		EV_NS( msdPinRelaySetting[ idx ].relayName ), 
		GetPinRelayState( (FX1_RELAY)idx ) ? "CLOSED" : "OPEN",
	        ( ( idx % 4 ) == 3 ) ? "\n" : "" );
	}
	printf( "\n" );
    }
    if ( debug_what & 2 )
    {
	printf( "\t===> Driver set to %s %s in '%s' mode.  Vterm is %s.\n",
	    GetPinStaticMode() ? "STATIC" : "",
	    GetPinDrvrMode() == MSD_ZERO ? "ZERO" : GetPinDrvrMode() == MSD_ONE ? "ONE" : "HIZ",
	    GetPinCtrlMode() == MSD_CONFIG ? "CONFIGURATION" : "PATTERN CONTROL",
	    GetPinVtermMode() == TRUE ? "TRUE" : "FALSE" );
    }
}
#endif
//  disconnect all relays in the tester for all PECs
MSD_ETIC_API MSD_STATUS EVm_DisconnectRelays( void )
{
    MSD_STATUS status = MSD_OK;

    msd_start_block_write( 4  ); 			// start acquiring register writes here

    msd_write_int( CBALL, 0, 0x3 );			// update all pins at once
    msd_write_int( PERLY, 0, DISABLE_RELAYS );
    msd_write_int( PECAL, 0, DISABLE_ALL_CAL );	
    msd_write_int( CBALL, 0, 0x2 );			// turn off all pins update

    msd_execute_block_write();				// execute the register writes here

    return status;
}

EV_Pgid SelectPinIndex(const EV_Pgid& pins, int index)
{
    if (index > -1) {
        MsdPinIterator pinLoop(pins);
        pinLoop.Start();
        while (!pinLoop.Done() && (pinLoop.PinIndex() + 1 != index)) {
            pinLoop.Next();
        }
        if (pinLoop.Done()) {
            return EV_Pgid::NIL;
        }
        else
            return pinLoop.Pin();
    }
    else
        return pins;
}

static void AnalogBusConnection (UINT channel, FX1_RELAY relay, boolean close)
{
    char text[64];
    int cage = channel / 128;
    AnalogBusConnectionState connection;
    connection.channel = channel;
    connection.slot    = 0;
    connection.channelType = TH_SLOT_PECFX;
    sprintf (text, "DP%d, relay", channel);
    connection.pinName[0] = '\0';
    if (channel > 0)
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
    SbaRemoveAnalogBusConnection (cage, ABUS_LINE_1, connection);
    SbaRemoveAnalogBusConnection (cage, ABUS_LINE_3, connection);
    if (close)
    {
        if (relay == FX1_ABUS1)
            SbaAddAnalogBusConnection (cage * 32 + 1, ABUS_LINE_1, connection);
        if (relay == FX1_ABUS3)
            SbaAddAnalogBusConnection (cage * 32 + 1, ABUS_LINE_3, connection);
    }
}

//  set pin relays to either open or close state
MSD_ETIC_API MSD_STATUS EVm_SetPinRelay ( const EV_Pgid& pgid, FX1_RELAY rtype, boolean close, int index )
{
    EV_Pgid filtered = SelectPinIndex(pgid,index);
    if (filtered == EV_Pgid::NIL) {
	sprintf(traceBuf, "Invalid pin index %d.", index);
	TraceError(traceBuf);
	return MSD_ERROR;
    }
    
    MsdChannelIterator i(filtered);
    for (i.Start(); !i.Done(); i.Next())
	{
	    EVm_MsdPinControl pinControl = fx_inst_shadow().MsdPinControl(i.Channel());
	    pinControl.SetPinRelayState( rtype, close );
	    AnalogBusConnection (i.Channel(), rtype, close);
	}
    
    reg_names  ctrlReg =  msdPinRelaySetting[ rtype ].ctrlReg;
    unsigned int  ctrlVal = close ? msdPinRelaySetting[ rtype ].close : msdPinRelaySetting[ rtype ].open;
    
    msd_write_int( ctrlReg, filtered, ctrlVal );
    
    return MSD_OK;
}

//  set pin drivers
MSD_ETIC_API MSD_STATUS EVm_SetPinState( const EV_Pgid& pgid,  MSD_PIN_STATE state, boolean static_mode )
{
    MSD_STATUS status = MSD_OK;

    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
    ev_SiteIterator sIter( sites );
    evPinIterator PinLoop( pgid );
    EVm_MsdPinControl *pMsdPinControl;	
    
    MsdChannelIterator i(pgid);
    for (i.Start(); !i.Done (); i.Next ())
	{
	    int tchan = i.Channel();

	    pMsdPinControl = &fx_inst_shadow().MsdPinControl(tchan);

	    switch( state )
	    {
		case MSD_ZERO :
		case MSD_ONE :
		case MSD_HIZ :
		    pMsdPinControl->SetPinHoldMode( FALSE );
		    pMsdPinControl->SetPinStaticMode( static_mode );
		    if ( static_mode )
			pMsdPinControl->SetPinCtrlMode( MSD_CONFIG );
		    else
			pMsdPinControl->SetPinCtrlMode( MSD_PATTERN );
		    pMsdPinControl->SetPinDrvrMode( state );
		    break;
		case MSD_HOLD :
		    pMsdPinControl->SetPinHoldMode( TRUE );
		    pMsdPinControl->SetPinStaticMode( TRUE );
		    pMsdPinControl->SetPinCtrlMode( MSD_CONFIG );
		    break;
		case MSD_VTERM:
		    pMsdPinControl->SetPinVtermMode( TRUE );
		    break;
		default :
		    break;
	    }
	}

	Msd_PinCtrlSettings *pPCS = &msdPinCtrlSetting[ static_mode ? 1 : 0 ][ state ];	// FAFMTMD register
	
    msd_start_block_write( 3 ); 	// start acquiring register writes here
        msd_write_int( DCLCR,   pgid, pPCS->dclcrVal );
        msd_write_int( FAFMTMD, pgid, pPCS->fafmtmdVal );
// if we switch from static to pattern control, two reg writes to FAFMTMD register is required
	if (!static_mode)
            msd_write_int( FAFMTMD, pgid, pPCS->fafmtmdVal );
    msd_execute_block_write();		// execute the register writes here

    // Report a low-speed mode change to the current MSD context:
    evm_GetContext()->LowSpeedModeUsage(pgid);

    return status;
}


//  read pin high or low comparators
MSD_ETIC_API MSD_STATUS EVm_ReadPinComparators( const EV_Pgid& pgid,  boolean highComp, ev_multi_int32 *bool_results )
{
    MSD_STATUS status = MSD_OK;
    int  compareBit   = highComp ? CMPHI_BIT : CMPLO_BIT;

    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
    ev_SiteIterator sIter( sites );
    evPinIterator PinLoop( pgid );
//    EVm_MsdPinControl *pMsdPinControl;	

    int pinNumber = 0;
    ev_multi_int32  compResults;
    for (EV_Pgid Pin = PinLoop.Next (); !PinLoop.Done (); Pin = PinLoop.Next (), pinNumber++ ) 	
    {
	compResults = msd_read_int( FAFMTMD, Pin );
	for (int site = sIter.Start (); !sIter.Done (); site = sIter.Next () )
	{
	    compResults[ site ] &= compareBit;		// process the appropriate bit
	}
	bool_results[ pinNumber ] = compResults;
    }

    return status;
}


///////////////////////////////////////////////////////
// PPMU Support
///////////////////////////////////////////////////////

static float      currRanges[]   = { (float)2.0e-6, (float)20.0e-6, (float)200.0e-6, (float)2.0e-3, (float)25.0e-3 };
static unsigned32 rangeSetting[] = { SET_CURR_2UA, SET_CURR_20UA, SET_CURR_200UA, SET_CURR_2MA, SET_CURR_25MA };
static int        numPpmuRanges = sizeof( currRanges ) / sizeof ( currRanges[0] );

static float REF_1V  = (float)0.95;
static float ADC_REF = (float)4.018;
static float ppmu_range_res[5] = {(float)1.0E6, (float)100.0E3, (float)10.0E3, (float)1.0E3, (float)80.6};
static evR_PEPPMUFI_enum evR_PEPPMUFI_tbl[] = {EV_PE_RANGE_E, EV_PE_RANGE_D, EV_PE_RANGE_C, EV_PE_RANGE_B, EV_PE_RANGE_A};



MSD_ETIC_API MSD_STATUS EVm_PPMUSetVMeasureI (const EV_Pgid& pgid,
												  const FX1_PPMU_I_RANGE range, 
												  const float voltage)
{
	MSD_STATUS status = MSD_OK;

    unsigned32 rlyCntr = 0;
	unsigned32 ppmuCtrl = 
	    SET_LEVEL_IN1 | SET_FORCE_VOLT | SET_MEAS_CURR |
		DIS_VCLAMPS | SET_DRVR_ENA | SET_MEAS_ENA | SET_GONOGO;

    EVm_MsdPinControl *pMsdPinControl;	

	switch (range) {
		case FX1_PPMU_I_RANGE_2UA:
			rlyCntr = SET_CURR_2UA;
			break;
		case FX1_PPMU_I_RANGE_20UA:
			rlyCntr = SET_CURR_20UA;
			break;
		case FX1_PPMU_I_RANGE_200UA:
			rlyCntr = SET_CURR_200UA;
			break;
		case FX1_PPMU_I_RANGE_2MA:
			rlyCntr = SET_CURR_2MA;
			break;
		case FX1_PPMU_I_RANGE_25MA:
			rlyCntr = SET_CURR_25MA;
			break;
		case FX1_PPMU_I_RANGE_UNDEF:
			break;
	}
		
	ppmuCtrl |= rlyCntr;

    MsdChannelIterator i(pgid);
    for (i.Start(); !i.Done(); i.Next())
    {
        int tchan = i.Channel();
        pMsdPinControl = &fx_inst_shadow().MsdPinControl(tchan);
        pMsdPinControl->SetPPMUFv (voltage);
        pMsdPinControl->SetPPMUForceMode (MSD_PPMU_FORCE_V);
        pMsdPinControl->SetPPMUMeasureMode (MSD_PPMU_MEASURE_I);
        pMsdPinControl->SetPPMUFv (voltage);
        pMsdPinControl->SetPPMUIRange ( range );

    }	

    msd_start_block_write(2); 	// start acquiring register writes here
		msd_write_int  ( PPMUCR,    pgid, ppmuCtrl );
		msd_write_float( PEPPMUFV, pgid, voltage );
    msd_execute_block_write();		// execute the register writes here

	return status;

}





//////////////////////////////////////////////////////
// PPMU get-backs
//////////////////////////////////////////////////////

