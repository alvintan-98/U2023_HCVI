
//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Andy Day
// Module: EVm_Levels.cpp
// Created: Aug 9, 2004
// Description:
//
// History:
//    08-09-2004  aday   Initial version
//

#include <string>

#include "EVm_WriteReg.h"
#include <EVm_Iterator.h>



#include <FXInstrumentShadow.h>

#define EVM_LEVELS_DEBUG 0
#define TEMP_MSD_LEVEL_CURRENT 0

static reg_names  LevelRegs[ MSD_MAX_LEVEL ] = 
		{ PEDVH,  PEDVL,  PECVH,  PECVL,  PEVREF, 
		  PEISNK, PEISRC, PEVTRM, PETCH,  PETCL, PEVREFH, PEVREFL};


EVm_MsdPinLevels::EVm_MsdPinLevels( void )
{
     Init();
}

void EVm_MsdPinLevels::Init( void )
{
	SetLoaded( false );

    for ( int level = 0; level < MSD_MAX_LEVEL; level++ )
    {
	  SetLevelValue( (MSD_LEVEL_TYPE)level, TR_NO_FLOAT );
    }
}
#if EVM_LEVELS_DEBUG
void EVm_MsdPinLevels::DebugDump( void )
{
    printf( "   LevelsLoaded %d\n", LevelsLoaded );

    printf( "   MSD_VIH  : %9.6f <%4s>\t", 
		( GetLevelValue( MSD_VIH  ) != TR_NO_FLOAT ) ? GetLevelValue( MSD_VIH  ) : -1,
		EV_NS( reg_limits[ LevelRegs[ MSD_VIH ]  ].name ) );
    printf( "   MSD_VIL  : %9.6f <%4s>\t", 
		( GetLevelValue( MSD_VIL  ) != TR_NO_FLOAT ) ? GetLevelValue( MSD_VIL  ) : -1,
		EV_NS( reg_limits[ LevelRegs[ MSD_VIL ] ].name ) );
    printf( "   MSD_VOH  : %9.6f <%4s>\t", 
		( GetLevelValue( MSD_VOH  ) != TR_NO_FLOAT ) ? GetLevelValue( MSD_VOH  ) : -1,
		EV_NS( reg_limits[ LevelRegs[ MSD_VOH ] ].name ) );
    printf( "   MSD_VOL  : %9.6f <%4s>\t", 
		( GetLevelValue( MSD_VOL  ) != TR_NO_FLOAT ) ? GetLevelValue( MSD_VOL  ) : -1,
		EV_NS( reg_limits[ LevelRegs[ MSD_VOL ] ].name ) );
    printf( "   MSD_VREF : %9.6f <%4s>\n", 
		( GetLevelValue( MSD_VREF ) != TR_NO_FLOAT ) ? GetLevelValue( MSD_VREF ) : -1,
		EV_NS( reg_limits[ LevelRegs[ MSD_VREF ] ].name ) );
    printf( "   MSD_IOH : %9.6f <%4s>\t", 
		( GetLevelValue( MSD_IOH ) != TR_NO_FLOAT ) ? GetLevelValue( MSD_IOH ) : -1,
		EV_NS( reg_limits[ LevelRegs[ MSD_IOH ] ].name ) );
    printf( "   MSD_IOL : %9.6f <%4s>\t", 
		( GetLevelValue( MSD_IOL ) != TR_NO_FLOAT ) ? GetLevelValue( MSD_IOL ) : -1,
		EV_NS( reg_limits[ LevelRegs[ MSD_IOL ] ].name ) );
    printf( "   MSD_VT  : %9.6f <%4s>\t", 
		( GetLevelValue( MSD_VT  ) != TR_NO_FLOAT ) ? GetLevelValue( MSD_VT  ) : -1,
		EV_NS( reg_limits[ LevelRegs[ MSD_VT ] ].name ) );
    printf( "   MSD_TCL  : %9.6f <%4s>\t", 
		( GetLevelValue( MSD_TCL  ) != TR_NO_FLOAT ) ? GetLevelValue( MSD_TCL  ) : -1,
		EV_NS( reg_limits[ LevelRegs[ MSD_TCL ] ].name ) );
    printf( "   MSD_TCH  : %9.6f <%4s>\n", 
		( GetLevelValue( MSD_TCH  ) != TR_NO_FLOAT ) ? GetLevelValue( MSD_TCH  ) : -1,
		EV_NS( reg_limits[ LevelRegs[ MSD_TCH ] ].name ) );
    printf( "\n" );
}
#endif

//  set each pin to the same levels for the given pin group
MSD_ETIC_API MSD_STATUS EVm_SetPinLevels( const EV_Pgid& pgid,  MSD_LEVEL_TYPE ltype, ev_multi_float levelVal )
{
    MSD_STATUS status = MSD_OK;

    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
    ev_SiteIterator sIter( sites );
	ev_multi_int32 levelDac;
    
	if ( !pgid.IsPin() )
		return MSD_BAD_PARAM;

    EVm_MsdPinLevels *pMsdPinLevels;	

#if EVM_LEVELS_DEBUG
    printf( "    =======================================================================\n" );
    printf( "    =========> Set Level Type %d\n", ltype );
#endif

	for (int site = sIter.Start (); !sIter.Done (); site = sIter.Next ())
	{
	    int tchan = pgid.GetTCNum( site );
        if (tchan == -1)
            continue;
#if EVM_LEVELS_DEBUG
	    printf( "    =========> Set site %d : channel : %4d  : value %9.6f\n", site, tchan, levelVal );
#endif

		pMsdPinLevels = &fx_inst_shadow().MsdPinLevels(tchan);
		pMsdPinLevels->SetLoaded( TRUE );
		pMsdPinLevels->SetLevelValue( ltype, levelVal.GetValue(site) );
#if TEMP_MSD_LEVEL_CURRENT
		if ((ltype == MSD_IOH) || (ltype == MSD_IOL))
		{
			unsigned32 bits;
			float fval = levelVal.GetValue(site);
			bits = (unsigned32)((fval*65535)/0.09 +14564) & 0xfffc;
			levelDac[site] = bits;
		}
#endif

#if EVM_LEVELS_DEBUG
	    pMsdPinLevels->DebugDump();
#endif

	}

#if TEMP_MSD_LEVEL_CURRENT
	if ((ltype == MSD_IOH) || (ltype == MSD_IOL))
		msd_write_int  ( LevelRegs[ ltype ], pgid, levelDac );		// update a Pin
	else
#endif
if (ltype == MSD_IOH)
	levelVal=-levelVal;

		msd_write_float( LevelRegs[ ltype ], pgid, levelVal );		// update a Pin

#if 0
    printf( "    =======================================================================\n\n\n" );
#endif

    return status;
}

//  set each pin to the same levels for the given pin group
MSD_ETIC_API MSD_STATUS EVm_SetLevels( const EV_Pgid& pgid,  MSD_LEVEL_TYPE ltype, float levelVal )
{
    MSD_STATUS status = MSD_OK;

    MsdPinIterator pinLoop( pgid );

	ev_multi_float mLevelVal = levelVal;

    for (pinLoop.Start(); !pinLoop.Done (); pinLoop.Next ())
    {
		EVm_SetPinLevels (pinLoop.Pin(), ltype, mLevelVal);
	}

    return status;
}

