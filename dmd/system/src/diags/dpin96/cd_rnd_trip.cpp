#include <stdio.h>
#include <stdlib.h>
#include "cd_pg.h"


/***********************************************  */


/********************************************************/
//#define PERIOD	((cd_debug_flags.float1==0.0)?250e-9:cd_debug_flags.float1)
//##ModelId=40BE6586021A
#define PERIOD	        250e-9
#define LOOP_COUNT	64
#define TOP_TSET	(RT_MAX_TSET-1)

typedef enum {
	T1_T2, T1_T3, T1_T4,
	T2_T1, T2_T3, T2_T4,
	T3_T1, T3_T2, T3_T4,
	T4_T1, T4_T2, T4_T3
} D_Ecombo ;

static SEARCH _sPack ;
static D_Ecombo Combo ;


#if 0  //lisa 5/14/2004
static void
_set_pe(UINT* vp)
{
	RtLvlSetup _lvlPack;
	RtSwCtrl ctrl ;
    RtSwMode mode ;
	UINT lvp[] = {1, RT_VP_CD1 } ;

    if ( rt_vp_set_vp_map(RT_VP_CD1, vp) == ERROR ) return ;
	ctrl = RT_SW_DB_CTRL;
    mode = RT_SW_OFF;
    rt_sw_set_ctrl_mode(0, lvp, &ctrl, &mode);
    rt_pe_set_ssetp(0);

	_lvlPack.vil  = 0;
	_lvlPack.vih  = VOLT(2.0);
	_lvlPack.voh  = VOLT(0.5);
	_lvlPack.vol  = VOLT(0.5);
	_lvlPack.ioh  = MICROAMP(100.0);
	_lvlPack.iol  = MICROAMP(100.0);
	_lvlPack.vt   = 0;
	_lvlPack.vihh = 0;
	rt_lvl_set_all(0, lvp, &_lvlPack);
}
#endif // lisa 5/14/2004

