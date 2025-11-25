/**************************************************************************
     Created:   Dinesh Kumar

     Module:    FX1_EVe_PWTSupport.cxx

     Description:

     History:
******************************************************************************/
#include <etic/EVe_PWTSupport.hxx>
#include <tpa.h>
#include <car.h>
#if defined(TPA)
#include <tpa_context.h>
#include <standard_cal.h>
#include <tpa.h>

/*#################################################################
  ##### Support declarations and "in-lines"..
  #################################################################*/
static//defined as static, to hide the method inside this translation unit
boolean eve_SyncToTC(volatile int &WPtr, volatile int &RPtr, volatile boolean &Abort)
{
    while ((WPtr - RPtr) >= (EVe_PWT_MAX_BUFF_SIZE - 1)) {
        if (ev_tpa_pause_flag || Abort) /* reset was hit */
            return TRUE;
    }
    return FALSE;
}

static//defined as static, to hide the method inside this translation unit
boolean eve_WaitForTC(volatile int &WPtr, volatile int &RPtr, volatile boolean &Abort)
{
    while (RPtr >= WPtr) {
        if (ev_tpa_pause_flag || Abort) /* Hard reset was hit */
            return TRUE;
    }
    return FALSE;
}

//#################################################################
//##### TPA Execute function.
//#################################################################

/* ***************************************************************************** */

/*
    .--------------------------------------------------------------------------------------------------.
    |CODE|CODE|CODE|  EVENT     |   DHI     |  DON     |               RESPONSE            |T1|T2|T3|T4|
    | 1* | 2* |3*  |            |   ACTION  |  ACTION  |               ACTION              |  |  |  |  |
    |----|----|-----------------+-----------+----------+-----------------------------------+--+--+--+--|
    |  0 |  0 |  0 |EV_NO_ACTION| -         | -        |  -                                | X| X| X| X|
    |  2 |  2 |  - |EV_LOW      | reset low | -        |  -                                | X| X| X| X|
    |  3 |  3 |  - |EV_HIGH     | set high  | -        |  -                                | X| X| X| X|
    |  4 |  4 |  - |EV_OFF      | -         | reset low|  -                                | X| X| X| X|
    |  5 |  5 |  - |EV_ON       | -         | set high |  -                                | X| X| X| X|
    |  6 |  6 |  - |EV_ON_LOW   | reset low | set high |  -                                | X| X| X| X|
    |  7 |  7 |  - |EV_ON_HIGH  | set high  | set high |  -                                | X| X| X| X|
    |----|----|----|------------|-----------|----------|-----------------------------------|--|--|--|--|
    | 17 |  - |  1 |EV_ES_FLOAT | -         | -        |  edge strobe float                | X| X| X| X|
    | 18 |  - |  2 |EV_ES_LOW   | -         | -        |  edge strobe low                  | X| X| X| X|
    | 19 |  - |  3 |EV_ES_HIGH  | -         | -        |  edge strobe high                 | X| X| X| X|
    | 20 |  - |  4 |EV_WIN_VALID| -         | -        |  open window valid level          | X|  | X|  |
    | 21 |  - |  5 |EV_WIN_FLOAT| -         | -        |  window float                     | X|  | X|  |
    | 22 |  - |  6 |EV_WIN_LOW  | -         | -        |  open window low                  | X|  | X|  |
    | 23 |  - |  7 |EV_WIN_HIGH | -         | -        |  open window high                 | X|  | X|  |
    | 24 |  - |  8 |EV_ES_VALID | -         | -        |  edge strobe valid                | X| X| X| X|
    | 28 |  - | 12 |EV_CW       | -         | -        |  close window                     |  | X|  | X|
    | 30 |  - | 14 |EV_ESHI     | -         | -        |  edge Strobe Hi comparator Invert | X| X| X| X|
    | 31 |  - | 15 |EV_ESLI     | -         | -        |  edge Strobe Low comparator Invert| X| X| X| X|
    `--------------------------------------------------------------------------------------------------'
                 
    1* Event code for FATG12EV & FATG34EV
    2* Event code for TGD12EV & TGD34EV
    3* Event code for TGR12EV & TGR34EV
*/

static EV_PWTMarkerEvent HWDriveEvents[] = {
    EV_MKNoAction,	/* 0 */
    EV_MKNoAction,	/* 1 */
    EV_MKDriveLow,	/* 2 */
    EV_MKDriveHigh,	/* 3 */
    EV_MKDriveOff,	/* 4 */
    EV_MKDriveOn,	/* 5 */
    EV_MKDriveOnLow,	/* 6 */
    EV_MKDriveOnHigh	/* 7 */
};

static EV_PWTMarkerEvent GetDriveEvent (int code)
{
    return HWDriveEvents[code & 0x7];
}

static EV_PWTMarkerEvent HWCompareEvents[][2] = {
    { EV_MKNoAction,		EV_MKNoAction           },	/* 0 */
    { EV_MKCompEdgeFloat1,	EV_MKCompEdgeFloat2     },	/* 1 */
    { EV_MKCompEdgeLow1,	EV_MKCompEdgeLow2       },	/* 2 */
    { EV_MKCompEdgeHigh1,	EV_MKCompEdgeHigh2      },	/* 3 */
    { EV_MKCompOpenValid,	EV_MKNoAction           },	/* 4 */
    { EV_MKCompOpenFloat,	EV_MKNoAction           },	/* 5 */
    { EV_MKCompOpenLow,		EV_MKNoAction           },	/* 6 */
    { EV_MKCompOpenHigh,	EV_MKNoAction           },	/* 7 */
    { EV_MKNoAction,		EV_MKNoAction           },	/* 8 */
    { EV_MKNoAction,		EV_MKNoAction           },	/* 9 */
    { EV_MKNoAction,		EV_MKNoAction           },	/* 10 */
    { EV_MKNoAction,		EV_MKNoAction           },	/* 11 */
    { EV_MKNoAction,		EV_MKCompClose          },	/* 12 */
    { EV_MKNoAction,		EV_MKNoAction           },	/* 13 */
    { EV_MKCompEdgeHighInvert,	EV_MKCompEdgeHighInvert },	/* 14 */
    { EV_MKCompEdgeLowInvert,	EV_MKCompEdgeLowInvert  }	/* 15 */
};

static EV_PWTMarkerEvent GetResponseEvent (int code, int marker)
{
    return HWCompareEvents[code & 0x1F][marker & 1];
}

#define TGD12MASK	(0xF)
#define TGD34MASK	(TGD12MASK)
#define TGR12MASK	(TGD12MASK)
#define TGR34MASK	(TGD12MASK)
#define TGD24SHIFT	(16)
#define TGR24SHIFT	(TGD24SHIFT)

static reg_names MarkerRegs[] = {
    FATG1_DWC,
    FATG2_DWC,
    FATG3_DWC,
    FATG4_DWC,
    FATG1_RWC,
    FATG2_RWC,
    FATG3_RWC,
    FATG4_RWC
};

static tr_float_t GetMarkerVal (int t_pin, int mk)
{
    if ((t_pin >= 0) && (t_pin < EV_NUM_LOGIC_PINS))
	return tr_read_f (MarkerRegs[mk & 0x7], t_pin);
    else
	return (0.0);
}

void EVe_PWTSupport::
ExecuteRead ()
{
    int TPins[PINS_PER_TPA];
    int channel = 0;
    int cnt = 0;
    TPAChannelIterator Loop (Pgid, TRUE);
    while ((channel = Loop.Next()) != TR_NULL_PIN)
	TPins[cnt++] = channel;
    
    for (int pin = 0; pin < NumPins; pin++) {
	for (int ts = StartTS; ts <= EndTS; ts++) {
            evWriteDigital (FATSPTR, (evTestCh)TPins[pin], EVr_FATSPTR_WP | ts,(digital_select) (Digital_Pins));
	    if (eve_SyncToTC (Buff.WPtr, Buff.RPtr, Abort))
	        return;
	    volatile EV_PWTTimesetStruct *data = &(Buff.Data[Buff.WPtr & (EVe_PWT_MAX_BUFF_SIZE - 1)]);
	    int32 evd12 = evReadDigital (TGD12EV, (evTestCh)TPins[pin], evd12);
	    data -> Events[0] = GetDriveEvent (evd12 & TGD12MASK);
	    data -> Events[1] = GetDriveEvent ((evd12 >> TGD24SHIFT) & TGD12MASK);
	    int32 evd34 = evReadDigital (TGD34EV, (evTestCh)TPins[pin], evd34);
	    data -> Events[2] = GetDriveEvent (evd34 & TGD34MASK);
	    data -> Events[3] = GetDriveEvent ((evd34 >> TGD24SHIFT) & TGD34MASK);
	    int32 evr12 = evReadDigital (TGR12EV, (evTestCh)TPins[pin], evr12);
	    data -> Events[4] = GetResponseEvent (evr12 & TGR12MASK, 0);
	    data -> Events[5] = GetResponseEvent ((evr12 >> TGR24SHIFT) & TGR12MASK, 1);
	    int32 evr34 = evReadDigital (TGR34EV, (evTestCh)TPins[pin], evr34);
	    data -> Events[6] = GetResponseEvent (evr34 & TGR34MASK, 2);
	    data -> Events[7] = GetResponseEvent ((evr34 >> TGR24SHIFT) & TGR34MASK, 3);
	    for (int mk = 0; mk < EVc_MAX_TG_MARKERS; mk++) {
		if (data -> Events[mk] == EV_MKNoAction)
		    data -> Markers[mk] = TR_NO_FLOAT;
		else
		    data -> Markers[mk] = GetMarkerVal (TPins[pin], mk);
	    }
	    Buff.WPtr++;
	}
    }
}

static struct {
    int Code;
    reg_names Reg[EVc_MAX_TG_MARKERS];
} HWCodes[] = {
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKNoAction */
    { 0x2,	{ FATG1_L,	FATG2_L,	FATG3_L,	FATG4_L,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKDriveLow */
    { 0x3,	{ FATG1_H,	FATG2_H,	FATG3_H,	FATG4_H,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKDriveHigh */
    { 0x4,	{ FATG1_OFF,	FATG2_OFF,	FATG3_OFF,	FATG4_OFF,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKDriveOff */
    { 0x5,	{ FATG1_ON,	FATG2_ON,	FATG3_ON,	FATG4_ON,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKDriveOn */
    { 0x6,	{ FATG1_ON_L,	FATG2_ON_L,	FATG3_ON_L,	FATG4_ON_L,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKDriveOnLow */
    { 0x7,	{ FATG1_ON_H,	FATG2_ON_H,	FATG3_ON_H,	FATG4_ON_H,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKDriveOnHigh */
    { 0x1,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_ES1F,	FATG2_RNOA,	FATG3_ES1F,	FATG2_RNOA } },	/* EV_MKCompEdgeFloat1 */
    { 0x2,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_ES1L,	FATG2_RNOA,	FATG3_ES1L,	FATG4_RNOA } },	/* EV_MKCompEdgeLow1 */
    { 0x3,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_ES1H,	FATG2_RNOA,	FATG3_ES1H,	FATG4_RNOA } },	/* EV_MKCompEdgeHigh1 */
    { 0x1,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_ES2F,	FATG3_RNOA,	FATG4_ES2F } },	/* EV_MKCompEdgeFloat2 */
    { 0x2,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_ES2L,	FATG3_RNOA,	FATG4_ES2L } },	/* EV_MKCompEdgeLow2 */
    { 0x3,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_ES2H,	FATG3_RNOA,	FATG4_ES2H } },	/* EV_MKCompEdgeHigh2 */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKCompEdgeFloat3 */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKCompEdgeLow3 */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKCompEdgeHigh3 */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKCompOpen */
    { 0x5,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_OW_F,	FATG2_RNOA,	FATG3_OW_F,	FATG4_RNOA } },	/* EV_MKCompOpenFloat */
    { 0x6,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_OW_L,	FATG2_RNOA,	FATG3_OW_L,	FATG4_RNOA } },	/* EV_MKCompOpenLow */
    { 0x7,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_OW_H,	FATG2_RNOA,	FATG3_OW_H,	FATG4_RNOA } },	/* EV_MKCompOpenHigh */
    { 0x4,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_OW_V,	FATG2_RNOA,	FATG3_OW_V,	FATG4_RNOA } },	/* EV_MKCompOpenValid */
    { 0xC,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_CW,	FATG3_RNOA,	FATG4_CW   } },	/* EV_MKCompClose */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKCompCloseFloat */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKCompCloseLow */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKCompCloseHigh */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKCompCloseValid */
    { 0xE,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKCompEdgeHighInvert */
    { 0xF,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKCompEdgeLowInvert */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* EV_MKNumMarkerEvents */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* pad */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } },	/* pad */
    { 0x0,	{ FATG1_DNOA,	FATG2_DNOA,	FATG3_DNOA,	FATG4_DNOA,	FATG1_RNOA,	FATG2_RNOA,	FATG3_RNOA,	FATG4_RNOA } }	/* pad */
};
 
static reg_names GetReg (EV_PWTMarkerEvent event, int mk)
{
    return HWCodes[event & 0x1F].Reg[mk & 0x7];
}

void EVe_PWTSupport::
ExecuteWrite ()
{
    int TPins[PINS_PER_TPA];
    int channel = 0;
    int cnt = 0;
    TPAChannelIterator Loop (Pgid, TRUE);
    while ((channel = Loop.Next()) != TR_NULL_PIN)
	TPins[cnt++] = channel;
    
    for (int pin = 0; pin < NumPins; pin++) {
	for (int ts = StartTS; ts <= EndTS; ts++) {
            evWriteDigital (FATSPTR, (evTestCh)TPins[pin], EVr_FATSPTR_WP | ts,(digital_select) (Digital_Pins));
	    if (eve_WaitForTC (Buff.WPtr, Buff.RPtr, Abort))
	        return;
	    volatile EV_PWTTimesetStruct *data = &(Buff.Data[Buff.RPtr & (EVe_PWT_MAX_BUFF_SIZE - 1)]);
	    for (int mk = 0; mk < EVc_MAX_TG_MARKERS; mk++) {
		if (data -> Events[mk] != EV_MKNoAction) {
		    reg_names reg = GetReg (data -> Events[mk], mk);
		    int32 binary_value = reg_info[reg].write_cal (reg, TPins[pin], data -> Markers[mk], 0);
		    evWriteDigital ( reg, (evTestCh)TPins[pin], binary_value, (digital_select) (Digital_Pins));
		}
	    }
	    Buff.RPtr++;
	}
    }
}

//Main body of ETIC function
void EVe_PWTSupport::
Execute()
{
    if ((Stat & SetupError) == 0) {
	if (cxt -> ActiveSites.NumberOfSites () > 1) {		/* Force it to the first site */
	    ev_SiteInfo SaveSites = cxt -> ActiveSites;
	    int sindex = 0;
	    cxt -> ActiveSites.SetSite (SaveSites.NextSite (sindex));
	    if (DoRead)
	    	ExecuteRead ();
	    else
	    	ExecuteWrite ();
	    cxt -> ActiveSites = SaveSites;
	}
	else {
	    if (DoRead)
	    	ExecuteRead ();
	    else
	    	ExecuteWrite ();
	}
    }
    LastWrite = Buff.WPtr;
}

#endif  // TPA

// *****************************************************************************
