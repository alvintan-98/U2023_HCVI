
#include <ev_TM_dps.hxx>
#include <tpa_context.h>
#include <rtts_macros.h>
#include <include/tm_util.h>

#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

#define EV_MAX_DPS_SET 24
#define EV_ALL_DPS_SET 0x00000fff

ev_FunctionPacket *
ev_TM_DPS_FV(float Val)
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_FV, 1);
	ptr->Add(0, Val);
	return ptr;
}
ev_FunctionPacket *
ev_TM_DPS_FV_MX(float Val, float range)
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_FV_MX, 2);
	ptr->Add(0, Val);
	ptr->Add(1, range);
	return ptr;
}


ev_FunctionPacket *
ev_TM_DPS_SSET(unsigned short Val)
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_SSET, 1);
	ptr->Add(0, Val);
	return ptr;
}


ev_FunctionPacket *
ev_TM_DPS_MS_I_MX(float Val)
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_MS_I_MX, 1);
	ptr->Add(0, Val);
	return ptr;
}
ev_FunctionPacket *
ev_TM_DPS_CLAMPS(float VMax, float VMin, float IMax )
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_CLAMPS, 3);
	ptr->Add(0, VMax);
	ptr->Add(1, VMin);
	ptr->Add(2, IMax);
	return ptr;
}

ev_FunctionPacket *
ev_TM_DPS_GATE(unsigned short  Val)
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_GATE, 1);
	ptr->Add(0, Val);
	return ptr;
}
ev_FunctionPacket *
ev_TM_DPS_HD_CON(unsigned short  Val)
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_HD_CON, 1);
	ptr->Add(0, Val);
	return ptr;
}
ev_FunctionPacket *
ev_TM_DPS_DISCON(unsigned short  Val)
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_DISCON, 1);
	ptr->Add(0, Val);
	return ptr;
}

ev_FunctionPacket *
ev_TM_DPS_FI(float Val)
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_FI, 1);
	ptr->Add(0, Val);
	return ptr;
}


ev_FunctionPacket *
ev_TM_DPS_FI_MX(float Val, float IRange)
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_FI_MX, 2);
	ptr->Add(0, Val);
	ptr->Add(1, IRange);
	return ptr;
}


ev_FunctionPacket *
ev_TM_DPS_MS_V_MX(float Val)
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_MS_V_MX, 1);
	ptr->Add(0, Val);
	return ptr;
}

ev_FunctionPacket *
ev_TM_DPS_MS_I()
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_MS_I, 0);
	return ptr;
}


ev_FunctionPacket *
ev_TM_DPS_CAP(float Val)
{
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_CAP, 1);
	ptr->Add(0, Val);
	return ptr;
}

ev_FunctionPacket *
ev_TM_DPS_CSET(unsigned int Val)
{
        ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_CSET, 2);
        ptr->Add(0, (unsigned short) EV_MAX_DPS_SET);
        ptr->Add(1, Val);
        return ptr;
}

ev_FunctionPacket *
ev_TM_DPS_MM_VBL_SNG(unsigned short  Val) // Val is options
{
        ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_MM_VBL_SNG, 1);
        ptr->Add(0, Val);
        return ptr;
}
ev_FunctionPacket *
ev_TM_DPS_MM_VBL_AVG(unsigned short Val, unsigned short count) {
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_MM_VBL_AVG, 2);
	ptr->Add(0, Val);
	ptr->Add(1, count);
	return ptr;
}
ev_FunctionPacket *
ev_TM_DPS_RD_STATUS(unsigned short *Channels, unsigned short NumChan) {
	ev_FunctionPacket *ptr = new ev_FunctionPacket(DPS_RD_STATUS, NumChan + 1);
	ptr->Add(0, NumChan);
	for ( int ii=1; ii<=NumChan; ii++)
	{
		ptr->Add(ii, Channels[ii - 1]);
	}
	return ptr;
}

/* ***************************************************************************** */
/* ev_DpsState struct */
/* ***************************************************************************** */

#define EV_ForceVVal_ID     0x0001
#define EV_ForceIVal_ID     0x0002
#define EV_IRange_ID        0x0004
#define EV_IClampVal_ID     0x0010
#define EV_VClampVal_Max_ID 0x0020
#define EV_VClampVal_Min_ID 0x0040
#define EV_ForceType_ID     0x0080
#define EV_MeasType_ID      0x0100
#define EV_Connected_ID     0x0200
#define EV_AllFlags_ID      0xffff

void ev_DpsState::
SetForce (ev_DpsIV Type, float Val, float Range)
{
    ForceType  = Type;
    SetFlags (EV_ForceType_ID);
    switch (ForceType)
    {
	case CURRENT:
	    ForceIVal = Val;
	    SetFlags (EV_ForceIVal_ID);
	    if (F_SPECIFIED (Range))
	    {
		IRange = Range;
		SetFlags (EV_IRange_ID);
	    }
	    break;
	case VOLTAGE:
	    ForceVVal = Val;
	    SetFlags (EV_ForceVVal_ID);
	    break;
    }
}

void ev_DpsState::
SetMeas (ev_DpsIV Type, float Range) /* Call with Type = NEITHER to reset struct */
{
    MeasType = Type;
    SetFlags (EV_MeasType_ID);
    switch (MeasType)
    {
	case CURRENT:
	    if (F_SPECIFIED (Range))
	    {
		IRange = Range;
		SetFlags (EV_IRange_ID);
	    }
	    break;
	case VOLTAGE:
	    break;
	case NEITHER:
	    ForceVVal     = TR_NO_FLOAT;
	    ForceIVal     = TR_NO_FLOAT;
	    IRange        = TR_NO_FLOAT;
	    IClampVal     = TR_NO_FLOAT;
	    ForceType     = NEITHER;
	    Connected     = 0;
	    SetFlags (EV_AllFlags_ID);
	    break;
    }
}

void ev_DpsState::
SetIClamp (float Clamp)
{
    IClampVal = Clamp;
    SetFlags (EV_IClampVal_ID);
}

void ev_DpsState::
SetConnected (int connected)
{
    Connected = connected;
    SetFlags (EV_Connected_ID);
}

void ev_DpsState::
Restore (ev_DpsState &state)
{
    TR_DEBUG2 (HWP_SOFTWARE, BIT_26, FALSE, "Restoring Channel: Current State = DPS%d Restore State = DPS%d", Channel, state.Channel);
    if (state.Channel == Channel) /* make sure we are talking about the same DPS */
    {
	if (state.Flags & EV_ForceVVal_ID)
	    SetForceVVal (state.ForceVVal);
	if (state.Flags & EV_ForceIVal_ID)
	    SetForceIVal (state.ForceIVal);
	if (state.Flags & EV_IClampVal_ID)
	    SetIClampVal (state.IClampVal);
	if (state.Flags & EV_IRange_ID)
	    SetIRange    (state.IRange);
	if (state.Flags & EV_ForceType_ID)
	    SetForceType (state.ForceType);
	if (state.Flags & EV_MeasType_ID)
	    SetMeasType  (state.MeasType);
	if (state.Flags & EV_Connected_ID)
	{
	    SetConnected (state.Connected);
	    ev_DPS_TM::SetConnected (Channel, state.Connected);;
	}
    }
    else
	TR_DEBUG2 (HWP_SOFTWARE, BIT_26, FALSE, "Wrong channel to restore: Current State = DPS%d Restore State = DPS%d", Channel, state.Channel);
}

void ev_DpsState::
Print ()
{
    fprintf (stderr, "Flags      = 0x%04X\nChannel   = DPS%d\nForceVVal = %2.3fV\nForceIVal = %1.9fA\nIClampVal = %1.9fA\nIRange    = %1.9fA\nForceType = %s\nMeasType  = %s\nConnected = %d\n\n", 
	Flags, Channel, 
	(F_SPECIFIED (ForceVVal) ? ForceVVal : -9999.9), 
	(F_SPECIFIED (ForceIVal) ? ForceIVal : -9999.9), 
	(F_SPECIFIED (IClampVal) ? IClampVal : -9999.9), 
	(F_SPECIFIED (IRange) ? IRange : -9999.9), 
	(ForceType ? (ForceType == CURRENT ? "CURRENT" : "VOLTAGE" ) : "NEITHER"), 
	(MeasType ? (MeasType == CURRENT ? "CURRENT" : "VOLTAGE") : "NEITHER"),
	Connected);
}

/* ***************************************************************************** */
/* ev_DPS_TM class */
/* ***************************************************************************** */

const int   ev_DPS_TM::FirstDps = DPS1;
const int   ev_DPS_TM::LastDps = DPS12;
const int   ev_DPS_TM::NumDps = DPS12 - DPS1 + 1;

ev_TM_Id    ev_DPS_TM::TMInfo[ev_DPS_TM::NumDps] = {0};        // Init the Crates static array
ev_TM_Id    ev_DPS_TM::AllTMInfo[EV_NUM_DPS_CRATES] = {0};
float       ev_DPS_TM::ClampValues[ev_DPS_TM::NumDps] = {0.0}; // Init Clamp Values
ev_DpsState ev_DPS_TM::CacheValues[ev_DPS_TM::NumDps] = {0}; // Init Cache Values
int         ev_DPS_TM::Connected[ev_DPS_TM::NumDps] = {0};     // Init Connected DPSs
int         ev_DPS_TM::NumCrates = 0;

static float Ratios[] = {              		// Multipliers for parallel DPS values
	1.0,                                    // 0
	1.0,                                    // Single DPS
	1.0/2.0,                                // 2 DPSs in parallel
	1.0/3.0,                                // 3 DPSs in parallel
	1.0/4.0,                                // 4 DPSs in parallel
	1.0/5.0,                                // etc.
	1.0/6.0,
	1.0/7.0,
	1.0/8.0,
	1.0/9.0,
	1.0/10.0,
	1.0/11.0,
	1.0/12.0
};

ev_DPS_TM::
ev_DPS_TM () : AP (), Storage (), Addresses (), NeedsUpdate (0), DpsChannel (), IRangeVal (),
		GateVal (), VRangeVal (), VClampVal_Min (), VClampVal_Max()
{
}

ev_DPS_TM::
ev_DPS_TM (const EV_Pgid &pgid) : AP (), Storage (), Addresses (), NeedsUpdate (0)
{
    if (pgid.Valid ()) {
    }
}

ev_DPS_TM::
~ev_DPS_TM ()
{
}


void ev_DPS_TM::
ActivateHead (int head)
{
#ifdef DO_NOT_NEED_IN_PMOS 
    ev_ActionPacket SetHead;
    SetHead.Add (ev_TM_SET_ACTIVE_HEAD ((unsigned short)  (head + 1) ));	/* 1 and 2 are valid heads mapping to testheads 0 and 1*/
    SetHead.Send (TMInfo[0]); // Activate all DPSs
    SetHead.Send (TMInfo[4]); // Activate all DPSs
#endif
    if (cxt -> ResMap.GetCentralPMU () == DPS1)
	ConnectCpmu ();

    for (int ii = 0; ii <= (DPS12 - DPS1); ii++)
    {
	CacheValues[ii].SetMeas (NEITHER);
	Connected[ii] = 1;
	CacheValues[ii].SetConnected (1);
    }
    head = head; //remove compiler warning
}


void ev_DPS_TM::
ConnectCpmu ()
{
    ev_ActionPacket Conn;
    Conn.Add (ev_TM_DPS_SSET ((unsigned short) 1));  /* DPS1 is the only dps that can be used as a CPMU */
    Conn.Add (ev_TM_DPS_HD_CON ((unsigned short) 0));
    Conn.Send (TMInfo[0]);
}

int ev_DPS_TM::
AddChannelToAP (ev_ActionPacket &NewAP, unsigned short BaseDps, unsigned short ThisDps, float IRange, int NumConnected)
{
    /* this works because the highest range we support is 1A and DPSs are allocated from
       the specified DPS to specified DPS + number of additional DPSs required 
    */

    if (IRange != TR_NO_FLOAT)
    {
	int NumRequired = int (IRange) + 1;
	int LargestRequired = int (IRange) + (int) BaseDps; /* Largest DPS channel that is needed for this range */

	if (ThisDps > LargestRequired) /* this works because DPSs are allocated ascending from the master */
	{
	    int needset = 1; /* needset signals if a SET function has been added for ThisDps, only one is needed */
	    needset = AddDisconnect (NewAP, ThisDps, needset);
	    if (Connected[ThisDps - 1])
	    {
		if (needset)
		{
		    NewAP.Add (ev_TM_DPS_SSET (ThisDps));
		    needset = 0;
		}
		NewAP.Add (ev_TM_DPS_FI_MX (0.0, IRange * Ratios[NumRequired])); /* force zero current in active range*/
		Connected[ThisDps - 1] = 0; /* ThisDps is effectively diconnected */
		CacheValues[ThisDps - 1].SetForce (CURRENT, 0.0);
		CacheValues[ThisDps - 1].SetConnected (0);
	    }
	    else
	    {
		if (needset)
		{
		    NewAP.Add (ev_TM_DPS_SSET (ThisDps));
		    needset = 0;
		}
		NewAP.Add (ev_TM_DPS_MS_I_MX (IRange * Ratios[NumRequired]));
		CacheValues[ThisDps - 1].SetMeas (CURRENT, IRange * Ratios[NumRequired]);
	    }
	    needset = AddConnect (NewAP, ThisDps, needset);
	}
	else
	{
	    AddCurrentApForChannel (NewAP, ThisDps, NumRequired); /* Add the functions from AP to NewAP for ThisDps */
	    Connected[ThisDps - 1] = 1;
	    CacheValues[ThisDps - 1].SetConnected (1);
	    if (NeedsUpdate & EV_DPS_CLAMP_UPDATE) /* may need to update the clamp */
	    {
		float newClamp = CacheValues[ThisDps - 1].IClampVal * NumConnected * Ratios[NumRequired];
		CacheValues[ThisDps - 1].SetIClamp (newClamp);
		if (newClamp > ClampValues[ThisDps - 1])
		    newClamp = ClampValues[ThisDps - 1];
		NewAP.Add (ev_TM_DPS_CLAMPS (cxt -> GetDpsMaxVClamp (ThisDps), 
		    cxt -> GetDpsMinVClamp (ThisDps), newClamp));
	    }
	    if (NeedsUpdate & EV_DPS_RANGE_UPDATE) /* may need to update the range */
	    {
		if (CacheValues[ThisDps - 1].ForceType == CURRENT)
		{
		    NewAP.Add (ev_TM_DPS_FI_MX (CacheValues[ThisDps - 1].ForceIVal * NumConnected * Ratios[NumRequired], 
			CacheValues[ThisDps - 1].IRange * NumConnected * Ratios[NumRequired]));
		    CacheValues[ThisDps - 1].SetForce (CURRENT, CacheValues[ThisDps - 1].ForceIVal * NumConnected * Ratios[NumRequired], 
			CacheValues[ThisDps - 1].IRange * NumConnected * Ratios[NumRequired]);
		}
		else if (CacheValues[ThisDps - 1].MeasType == CURRENT)
		{
		    NewAP.Add (ev_TM_DPS_MS_I_MX (CacheValues[ThisDps - 1].IRange * NumConnected * Ratios[NumRequired]));
		    CacheValues[ThisDps - 1].SetMeas (CURRENT, CacheValues[ThisDps - 1].IRange * NumConnected * Ratios[NumRequired]);
		}
	    }
		
	}
    }
    else
    {
	if (Connected[ThisDps - 1])
	{
	    AddCurrentApForChannel (NewAP, ThisDps, NumConnected);
	}
	else
	{
	    AddDisconnect (NewAP, ThisDps);
	    AddConnect (NewAP, ThisDps);
	}
    }
    return 1;
}

int ev_DPS_TM::
AddCurrentApForChannel (ev_ActionPacket &NewAP, unsigned short ThisDps, int NumRequired)
{
    ev_FunctionPacketList *FirstFP = AP.GetListPtr ();
    ev_FunctionPacketList *FP = FirstFP -> GetPrev ();
    
    while (FP != FirstFP) 
    {
      if (FP -> GetThis () != NULL)
	switch (FP -> GetThis () -> GetOpCode ())
	{
            case DPS_SSET:
		NewAP.Add (ev_TM_DPS_SSET (ThisDps));
		break;
            case DPS_CLAMPS:
		float CLAMPS0;
		float CLAMPS1;
		float CLAMPS2;
		FP -> GetThis () -> GetData ((evBASEWORD *) &CLAMPS0, 0);
		FP -> GetThis () -> GetData ((evBASEWORD *) &CLAMPS1, 1);
		FP -> GetThis () -> GetData ((evBASEWORD *) &CLAMPS2, 2);
		CLAMPS2 *= Ratios[NumRequired];
		CacheValues[ThisDps - 1].SetIClamp (CLAMPS2);
		if (CLAMPS2 > ClampValues[ThisDps - 1])
		    CLAMPS2 = ClampValues[ThisDps - 1];
		NewAP.Add (ev_TM_DPS_CLAMPS (CLAMPS0, CLAMPS1, CLAMPS2));
		NeedsUpdate &= ~EV_DPS_CLAMP_UPDATE;
		break;
            case DPS_CAP:
		float CAP0;
		FP -> GetThis () -> GetData ((evBASEWORD *) &CAP0, 0);
		NewAP.Add (ev_TM_DPS_CAP (CAP0));
		break;
            case DPS_HD_CON:
		unsigned short HD_CON0;
		FP -> GetThis () -> GetData ((evBASEWORD *) &HD_CON0, 0);
		NewAP.Add (ev_TM_DPS_HD_CON (HD_CON0));
		break;
            case DPS_DISCON:
		unsigned short DISCON0;
		FP -> GetThis () -> GetData ((evBASEWORD *) &DISCON0, 0);
		NewAP.Add (ev_TM_DPS_DISCON (DISCON0));
		break;
            case DPS_FV:
		float FV0;
		FP -> GetThis () -> GetData ((evBASEWORD *) &FV0, 0);
		NewAP.Add (ev_TM_DPS_FV (FV0));
		CacheValues[ThisDps - 1].SetForce (VOLTAGE, FV0);;
		break;
            case DPS_FV_MX:
		float FV_MX0;
		float FV_MX1;
		FP -> GetThis () -> GetData ((evBASEWORD *) &FV_MX0, 0);
		FP -> GetThis () -> GetData ((evBASEWORD *) &FV_MX1, 1);
		NewAP.Add (ev_TM_DPS_FV_MX (FV_MX0, FV_MX1));
		CacheValues[ThisDps - 1].SetForce (VOLTAGE, FV_MX0);
		break;
            case DPS_FI:
		float FI0;
		FP -> GetThis () -> GetData ((evBASEWORD *) &FI0, 0);
		FI0 *= Ratios[NumRequired];
		NewAP.Add (ev_TM_DPS_FI (FI0));
		CacheValues[ThisDps - 1].SetForce (CURRENT, FI0);
		break;
            case DPS_FI_MX:
		float FI_MX0;
		float FI_MX1;
		FP -> GetThis () -> GetData ((evBASEWORD *) &FI_MX0, 0);
		FP -> GetThis () -> GetData ((evBASEWORD *) &FI_MX1, 1);
		FI_MX0 *= Ratios[NumRequired];
		FI_MX1 *= Ratios[NumRequired];
		NewAP.Add (ev_TM_DPS_FI_MX (FI_MX0, FI_MX1));
		CacheValues[ThisDps - 1].SetForce (CURRENT, FI_MX0, FI_MX1);
		NeedsUpdate &= ~EV_DPS_RANGE_UPDATE;
		break;
            case DPS_MS_V_MX:
		float MS_V_MX0;
		FP -> GetThis () -> GetData ((evBASEWORD *) &MS_V_MX0, 0);
		NewAP.Add (ev_TM_DPS_MS_V_MX (MS_V_MX0));
		CacheValues[ThisDps - 1].SetMeas (VOLTAGE);;
		break;
            case DPS_MS_I:
		NewAP.Add (ev_TM_DPS_MS_I ());
		CacheValues[ThisDps - 1].SetMeas (CURRENT);
		break;
            case DPS_MS_I_MX:
		float MS_I_MX0;
		FP -> GetThis () -> GetData ((evBASEWORD *) &MS_I_MX0, 0);
		MS_I_MX0 *= Ratios[NumRequired];
		NewAP.Add (ev_TM_DPS_MS_I_MX (MS_I_MX0));
		CacheValues[ThisDps - 1].SetMeas (CURRENT, MS_I_MX0);
		NeedsUpdate &= ~EV_DPS_RANGE_UPDATE;
		break;
            case DPS_MM_VBL_SNG:
		unsigned short MM_VBL_SNG0;
		FP -> GetThis () -> GetData ((evBASEWORD *) &MM_VBL_SNG0, 0);
		NewAP.Add (ev_TM_DPS_MM_VBL_SNG (MM_VBL_SNG0));
		break;
            case DPS_MM_VBL_AVG:
		unsigned short MM_VBL_AVG0;
		unsigned short MM_VBL_AVG1;
		FP -> GetThis () -> GetData ((evBASEWORD *) &MM_VBL_AVG0, 0);
		FP -> GetThis () -> GetData ((evBASEWORD *) &MM_VBL_AVG1, 1);
		NewAP.Add (ev_TM_DPS_MM_VBL_AVG (MM_VBL_AVG0, MM_VBL_AVG1));
		break;
            case DPS_RD_STATUS:
		unsigned short Num;
		unsigned short Chans[DPS12 - DPS1 + 1];
		FP -> GetThis () -> GetData ((evBASEWORD *) &Num, 0);
		for (int ii = 0; ii < Num; ii++)
		    FP -> GetThis () -> GetData ((evBASEWORD *) &(Chans[ii]), ii + 1);
		NewAP.Add (ev_TM_DPS_RD_STATUS (Chans, Num));
		break;

	}
	FP = FP -> GetPrev ();
    }
    return 1;
}

int ev_DPS_TM::
AddConnect (ev_ActionPacket &NewAP, unsigned short ThisDps, int needset)
{
    ev_FunctionPacketList *FirstFP = AP.GetListPtr ();
    ev_FunctionPacketList *FP = FirstFP -> GetPrev ();
    
    while (FP != FirstFP) 
    {
      if (FP -> GetThis () != NULL)
	switch (FP -> GetThis () -> GetOpCode ())
	{
            case DPS_HD_CON:
		if (needset)
		{
		    NewAP.Add (ev_TM_DPS_SSET (ThisDps));
		    needset = 0;
		}
		unsigned short HD_CON0;
		FP -> GetThis () -> GetData ((evBASEWORD *) &HD_CON0, 0);
		NewAP.Add (ev_TM_DPS_HD_CON (HD_CON0));
		break;
	}
	FP = FP -> GetPrev ();
    }
    return (needset);
}

int ev_DPS_TM::
AddDisconnect (ev_ActionPacket &NewAP, unsigned short ThisDps, int needset)
{
    ev_FunctionPacketList *FirstFP = AP.GetListPtr ();
    ev_FunctionPacketList *FP = FirstFP -> GetPrev ();;
    
    while (FP != FirstFP) 
    {
      if (FP -> GetThis () != NULL)
	switch (FP -> GetThis () -> GetOpCode ())
	{
            case DPS_DISCON:
		if (needset)
		{
		    NewAP.Add (ev_TM_DPS_SSET (ThisDps));
		    needset = 0;
		}
		unsigned short DISCON0;
		FP -> GetThis () -> GetData ((evBASEWORD *) &DISCON0, 0);
		NewAP.Add (ev_TM_DPS_DISCON (DISCON0));
		break;
	}
	FP = FP -> GetPrev ();
    }
    return (needset);
}

void ev_DPS_TM::
CheckRange (unsigned short BaseDps, float IRange, int NumConnected)
{
/* This function reconnects DPSs when a higher range than what is currently available
   is requested.  It restores the force and measure mode of the disconnected DPS and
   reprograms the range and clamp values of the connected DPSs.  The new current range
   value is used so only one (or zero) range change is done.  Using the range that is
   currently programmed on the currently connected DPSs will almost always cause
   an unnecessary range change and a few transients (spikes).  Range changes can be
   very ugly because resistor values on the output of the DPS are being changed while the
   output voltage (before the resistors) is being changed.  If the output voltage
   is also being changed, transients are amplified or a current limit situation
   can occur.
*/
    int NumRequired = int (IRange) + 1;

    if (NumConnected < NumRequired)
    {
	ev_ActionPacket NewAP[EV_NUM_DPS_CRATES];
	int CratesToSend = 0;
	float IMultiplier = Ratios[NumRequired];
	for (int ii = NumRequired - 1; ii >= 0; ii--)
	{
	    unsigned short ThisDps = BaseDps + (unsigned short) ii;
	    unsigned short ThisDpsIndex = ThisDps - 1;
	    int APIndex = GetCrateIndex (ThisDps);
	    CratesToSend |= GetCrateOffset (ThisDps);
	    CacheValues[ThisDpsIndex].ClearFlags ();

	    if (Connected[(BaseDps - 1) + ii])
	    {
		NewAP[APIndex].Add (ev_TM_DPS_SSET (ThisDps));
		if (CacheValues[ThisDpsIndex].MeasType == CURRENT)
		{
		    NewAP[APIndex].Add (ev_TM_DPS_MS_I_MX (IRange * IMultiplier));
		    CacheValues[ThisDpsIndex].SetMeas (CURRENT, IRange * IMultiplier);
		}
		else if (CacheValues[ThisDpsIndex].ForceType == CURRENT)
		{
		    NewAP[APIndex].Add (ev_TM_DPS_FI_MX (CacheValues[ThisDpsIndex].ForceIVal * NumConnected * IMultiplier, IRange * IMultiplier));
		    CacheValues[ThisDpsIndex].SetForce (CURRENT, CacheValues[ThisDpsIndex].ForceIVal * NumConnected * IMultiplier, IRange * IMultiplier);
		}
		float newclamp = CacheValues[ThisDpsIndex].IClampVal  * NumConnected * IMultiplier;
		CacheValues[ThisDpsIndex].SetIClamp (newclamp);
		if (newclamp > ClampValues[ThisDps])
                    newclamp = ClampValues[ThisDps];
		NewAP[APIndex].Add (ev_TM_DPS_CLAMPS (cxt -> GetDpsMaxVClamp (ThisDps),
		    cxt -> GetDpsMinVClamp (ThisDps), newclamp));
	    }
	    else 
	    {
		NewAP[APIndex].Add (ev_TM_DPS_SSET (ThisDps));
		if (CacheValues[BaseDps- 1].ForceType == VOLTAGE)
		{
		    NewAP[APIndex].Add (ev_TM_DPS_FV_MX (CacheValues[BaseDps - 1].ForceVVal, cxt -> GetDpsVRange (BaseDps)));
		    CacheValues[ThisDpsIndex].SetForce (VOLTAGE, CacheValues[BaseDps - 1].ForceVVal);
		    NewAP[APIndex].Add (ev_TM_DPS_MS_I_MX (IRange * IMultiplier));
		    CacheValues[ThisDpsIndex].SetMeas (CURRENT, IRange * IMultiplier);
		}
		else if (CacheValues[BaseDps- 1].ForceType == CURRENT)
		{
		    NewAP[APIndex].Add (ev_TM_DPS_FI_MX (CacheValues[BaseDps - 1].ForceIVal * NumConnected * IMultiplier, IRange * Ratios[NumRequired]));
		    CacheValues[ThisDpsIndex].SetForce (CURRENT, CacheValues[BaseDps - 1].ForceIVal * NumConnected * IMultiplier, IRange * Ratios[NumRequired]);
		}
		float newclamp = CacheValues[BaseDps- 1].IClampVal  * NumConnected * IMultiplier;
		CacheValues[ThisDpsIndex].SetIClamp (newclamp);
		if (newclamp > ClampValues[BaseDps - 1])
                    newclamp = ClampValues[BaseDps - 1];
		NewAP[APIndex].Add (ev_TM_DPS_CLAMPS (cxt -> GetDpsMaxVClamp (ThisDps),
		    cxt -> GetDpsMinVClamp (ThisDps), newclamp));
		Connected[ThisDpsIndex] = 1;
		CacheValues[ThisDpsIndex].SetConnected (1);
	    }
	}

/* This section initiates communication with the DPS */
	boolean status = TRUE;
	if ((CratesToSend & (EV_FIRST_CRATE_OFFSET | EV_SECOND_CRATE_OFFSET)) == (EV_FIRST_CRATE_OFFSET | EV_SECOND_CRATE_OFFSET))
	    status &= NewAP[EV_FIRST_CRATE_INDEX].SendPrep (AllTMInfo, NumCrates);
	else if (CratesToSend & EV_FIRST_CRATE_OFFSET)
	    status &= NewAP[EV_FIRST_CRATE_INDEX].SendPrep (&TMInfo[0], 1);
	else if (CratesToSend & EV_SECOND_CRATE_OFFSET)
	    status &= NewAP[EV_SECOND_CRATE_INDEX].SendPrep (&TMInfo[4], 1);

/* This section sends the packets to their respective crate controllers */
	if ((CratesToSend & EV_FIRST_CRATE_OFFSET) && status)
	    status &= NewAP[EV_FIRST_CRATE_INDEX].SendPacket (TMInfo[0]);
	if ((CratesToSend & EV_SECOND_CRATE_OFFSET) && status)
	    status &= NewAP[EV_SECOND_CRATE_INDEX].SendPacket (TMInfo[4]);

/* This section terminates communication and initiates execution of the packets */
	if ((CratesToSend & (EV_FIRST_CRATE_OFFSET | EV_SECOND_CRATE_OFFSET)) && status)
	    NewAP[EV_FIRST_CRATE_INDEX].SendFinished ((unsigned short *) &CacheValues[BaseDps - 1],
				(sizeof (ev_DpsState) / sizeof (unsigned short)) * NumRequired);

	ev_delay (400e-6); /* Delay is to allow range to change on DPS */
    }
}

int ev_DPS_TM::
ReadyData (int num_dps, ev_ActionPacket *NewAP)
{
/* 	The reason for this madness is to support composite DPSs where we are providing
	the service of combining multiple DPSs to achieve a higher current. The (AllocVar)
	functions above request a pointer to report into the ActionPacket array and we cache the
	original information, either value or pointer, so we can manipulate the values
	later. The pin may need to be manipulated also in order to talk to the slave DPSs.

	The way this function is called determines its function.  If a parallel DPS situation
	exists, an ActionPacket* must be passed to be filled.  The caller is responsible for
	sending the ActionPacket.  I don't send it because with all the stuff I had to do to 
	get the DPS to behave properly, I'm sure there will be an exception at some point.
	
	There is a lot of data that is set based on the assumption that NewAP will be sent.
*/

    if (DpsChannel.IsPointer == 1)
	DpsChannel.SetActual (*DpsChannel.Data.ShortPtr);
    else if (DpsChannel.IsPointer == 0)
        DpsChannel.SetActual (DpsChannel.Data.Short);
    else
	return 0;

    if (IRangeVal.IsPointer == 1)
	IRangeVal.SetActual (*IRangeVal.Data.FloatPtr);
    else if (IRangeVal.IsPointer == 0)
	IRangeVal.SetActual (IRangeVal.Data.Float);
    else
	IRangeVal.SetActual ((float) TR_NO_FLOAT);

    if (GateVal.IsPointer == 1)
	GateVal.SetActual (*GateVal.Data.ShortPtr);
    else if (GateVal.IsPointer == 0)
	GateVal.SetActual (GateVal.Data.Short);

    if ((VRangeVal.IsPointer == 1) || (VRangeVal.IsPointer == 0))
    {
	if (!F_SPECIFIED (VRangeVal.Data.Float) && (VRangeVal.IsPointer == 0))
	    VRangeVal.SetActual (cxt -> GetDpsVRange (DpsChannel.Actual.Short));
	else
	{
	    float thisrange;
	    if (VRangeVal.IsPointer == 1)
		thisrange = *VRangeVal.Data.FloatPtr;
	    else
		thisrange = VRangeVal.Data.Float;

	//    cxt -> SetDpsVRange (DpsChannel.Actual.Short, thisrange, num_dps);
	    VRangeVal.SetActual (thisrange);
	}
    }

    if ((VClampVal_Min.IsPointer == 1) || (VClampVal_Min.IsPointer == 0))
    {
	if (!F_SPECIFIED (VClampVal_Min.Data.Float) && (VClampVal_Min.IsPointer == 0))
	    VClampVal_Min.SetActual (cxt -> GetDpsMinVClamp (DpsChannel.Actual.Short));
	else
	{
	    float thisclamp;
	    if (VClampVal_Min.IsPointer == 1)
		thisclamp = *VClampVal_Min.Data.FloatPtr;
	    else
		thisclamp = VClampVal_Min.Data.Float;

	    cxt -> SetDpsMinVClamp (DpsChannel.Actual.Short, thisclamp, num_dps);
	    VClampVal_Min.SetActual (thisclamp);
	}
    }

    if ((VClampVal_Max.IsPointer == 1) || (VClampVal_Max.IsPointer == 0))
    {
	if (!F_SPECIFIED (VClampVal_Max.Data.Float) && (VClampVal_Max.IsPointer == 0))
	    VClampVal_Max.SetActual (cxt -> GetDpsMaxVClamp (DpsChannel.Actual.Short));
	else
	{
	    float thisclamp;
	    if (VClampVal_Max.IsPointer == 1)
		thisclamp = *VClampVal_Max.Data.FloatPtr;
	    else
		thisclamp = VClampVal_Max.Data.Float;

	    cxt -> SetDpsMaxVClamp (DpsChannel.Actual.Short, thisclamp, num_dps);
	    VClampVal_Max.SetActual (thisclamp);
	}
    }

    if (NewAP != NULL)
    {
	int NumConnected = 0;
	for ( NumConnected = 0; (NumConnected < num_dps) && (Connected[(DpsChannel.Actual.Short - 1) + NumConnected]); NumConnected++);
	if (F_SPECIFIED (IRangeVal.Actual.Float))
	{
	    CheckRange (DpsChannel.Actual.Short, IRangeVal.Actual.Float, NumConnected);
	    if ((int(IRangeVal.Actual.Float) + 1) < NumConnected)
		NeedsUpdate = (EV_DPS_CLAMP_UPDATE | EV_DPS_RANGE_UPDATE);
	}
	for (NumConnected = 0; (NumConnected < num_dps) && (Connected[(DpsChannel.Actual.Short - 1) + NumConnected]); NumConnected++);

	int ret = 0;
	for (int ii = 0; ii < num_dps; ii++)
	{
	    unsigned short ThisDps = DpsChannel.Actual.Short + (unsigned short) ii;
	    AddChannelToAP (NewAP[GetCrateIndex (ThisDps)], DpsChannel.Actual.Short, 
		ThisDps, IRangeVal.Actual.Float, NumConnected);
	    ret |= GetCrateOffset (ThisDps);
	}
	return ret;
    }
    return 0; /* If we get here the return value does not matter */
}

unsigned short ev_DPS_TM::
GetCurrentPs () const
{
    switch (DpsChannel.IsPointer)
    {
	case 1:   return *DpsChannel.Data.ShortPtr;
	case 0:	  return DpsChannel.Data.Short;
	default:  return 0;
    }
}

boolean ev_DPS_TM::
Send (int force_to_dps)
{
    int dps = (force_to_dps > 0) ? force_to_dps : GetCurrentPs ();
 
    if ((dps >= 1) && (dps <= 12)) /* is it DPS1 - DPS12 */
    {
        int num_dps = cxt->GetNumDps(dps);
 
        if (num_dps > 1) /* Is this a parallel situation */
        {
            if (GateVal.IsPointer != -1)
                return SendGate (dps, num_dps); /* read comments at SendGate () */
            else
            {
		for (int ii = 0; ii < num_dps; ii++)
		    CacheValues[(dps - 1) + ii].ClearFlags ();

                ev_ActionPacket ParallelAP[EV_NUM_DPS_CRATES];
                int CratesToSend = ReadyData (num_dps, ParallelAP);
 
                boolean ret = TRUE;
/* This section initiates communication with the DPS */
		if ((CratesToSend & (EV_FIRST_CRATE_OFFSET | EV_SECOND_CRATE_OFFSET)) == (EV_FIRST_CRATE_OFFSET | EV_SECOND_CRATE_OFFSET))
		    ret &= ParallelAP[EV_FIRST_CRATE_INDEX].SendPrep (AllTMInfo, NumCrates);
		else if (CratesToSend & EV_FIRST_CRATE_OFFSET)
		    ret &= ParallelAP[EV_FIRST_CRATE_INDEX].SendPrep (&TMInfo[0], 1);
		else if (CratesToSend & EV_SECOND_CRATE_OFFSET)
		    ret &= ParallelAP[EV_SECOND_CRATE_INDEX].SendPrep (&TMInfo[4], 1);

/* This section sends the packets to their respective crate controllers */
                if ((CratesToSend & EV_FIRST_CRATE_OFFSET) && ret)
                    ret &= ParallelAP[EV_FIRST_CRATE_INDEX].SendPacket (TMInfo[0]);
                if ((CratesToSend & EV_SECOND_CRATE_OFFSET) && ret)
                    ret &= ParallelAP[EV_SECOND_CRATE_INDEX].SendPacket (TMInfo[4]);

/* This section terminates communication and initiates execution of the packets */
		if ((CratesToSend & (EV_FIRST_CRATE_OFFSET | EV_SECOND_CRATE_OFFSET)) && ret)
		    ret &= ParallelAP[EV_FIRST_CRATE_INDEX].SendFinished ((unsigned short *) &CacheValues[dps - 1], 
				(sizeof (ev_DpsState) / sizeof (unsigned short)) * num_dps);

                return ret;
            }
        }
        else /* Must be a single DPS, just send AP the way it is */
        {
            ReadyData (num_dps);
            return AP.Send (TMInfo[dps - 1]);
        }
    }
    else if (dps == 0)
        return AP.Send (AllTMInfo, NumCrates);
    else /* trying to send to a DPS that does not exist */
        tr_assert (0);
 
    return (FALSE);
}

boolean ev_DPS_TM::
SendGate (int dps, int num_dps)
{
/* The Gate FP is an exception for parallel DPSs 
   When there are parallel DPSs the DPS_GATE 
   function must be sent by itself, like this:

Size
DPS_CSET
24
bits 31 - 16
bits 15 -  0
DPS_GATE
0 = Off/1 = On
DPS_EOP

When used in a driver it should be done like this:

ev_DPS_TM Gate;
Gate.PS_SSET (dps);
Gate.PS_GATE (on_off);
Gate.Send();

Yes, I see that it is SSET in the driver and CSET
in the ActionPacket, thats the point, to use CSET.
No other Functions can be done in the same packet.
*/
    unsigned int cset = 0;
    for (int ii = 0; ii < num_dps; ii++)
	cset |= (1 << ((dps - 1) + ii));

    unsigned short gate;
    if (GateVal.IsPointer)
	gate = *GateVal.Data.ShortPtr;
    else
	gate = GateVal.Data.Short;

    ev_ActionPacket GateAP;
    GateAP.Add (ev_TM_DPS_CSET (cset));
    GateAP.Add (ev_TM_DPS_GATE (gate));
    return GateAP.Send (AllTMInfo, NumCrates);
}

boolean ev_DPS_TM::
SyncToTM ()
{
    return AP.Done ();
}
void ev_DPS_TM::
RestoreCache (unsigned short *states, int sizeofstates)
{
    int num_states = (sizeofstates * sizeof (unsigned short)) / sizeof (ev_DpsState);
    ev_DpsState *States = (ev_DpsState *) states;
    TR_DEBUG2 (HWP_SOFTWARE, BIT_26, FALSE, "RestoreCache: Number of States = %d 0x%08X", num_states, States);
    for (int ii = 0; ii < num_states; ii++)
	if (States[ii].Flags)
	{
	    CacheValues[States[ii].Channel - 1].Restore (States[ii]);   
	    if (TR_DEBUG (HWP_SOFTWARE, BIT_26, FALSE))
	    {
		fprintf (stderr, "RestoreCache: Restoring Channel DPS%d", States[ii].Channel - 1);
		CacheValues[States[ii].Channel - 1].Print ();
	    }
	}
	else
	{
	    if (TR_DEBUG (HWP_SOFTWARE, BIT_26, FALSE))
	    {
		fprintf (stderr, "RestoreCache: Not Restoring Channel DPS%d No Flags", States[ii].Channel - 1);
		CacheValues[States[ii].Channel - 1].Print ();
	    }
	}
}

void ev_DPS_TM::
SetConnected (int Dps, int Val)
{
    if ((Dps >= 1) && (Dps <= 12)) /* is it within DPS1 - DPS12 */
	Connected[Dps - 1] = Val;
}

void ev_DPS_TM::
InitDpsLocations(ev_TM_Id *tm_info)
{
    for (int aa = 0; aa < EV_NUM_DPS_CRATES; aa++)
	if (tm_info[aa].Valid ()) {
	    tm_info[aa].BaseAddr = (tm_info[aa].BaseAddr - TM_VME_ADDR) + TM_ADDR;
	    tm_info[aa].CrateAddr = (unsigned int) (CR_ADDR + (unsigned int)(0x2000 * tm_info[aa].Crate));
	}

    int ii = 0;
    if (tm_info[0].Valid ()) {
	AllTMInfo[0] = tm_info[0];
	for (; ii < (DPS4 - DPS1 + 1); ii++)
	    TMInfo[ii] = tm_info[0];
    }

    if (tm_info[1].Valid ()) {
	AllTMInfo[1] = tm_info[1];
	for (; ii < (DPS12 - DPS1 + 1); ii++)
	    TMInfo[ii] = tm_info[1];
    }

    NumCrates = EV_NUM_DPS_CRATES;

    for (ii = 1; ii <= (DPS12 - DPS1 + 1); ii++)
	CacheValues[ii - 1].InitChannel ((unsigned short) ii);

    ActivateHead (cxt -> test_head);
}

void ev_DPS_TM::
SetClampValues (int Dps, float Clamp) /* Set max i clamp value for a DPS */
{
TR_DEBUG2 (EV_LOAD_PIN_TYPES, BIT_1, 0, "    ev_DPS_TM::SetClampValues (%d, %f)", Dps, Clamp);
    if ((Dps >= 1) && (Dps <= (DPS12 - DPS1 + 1)))
	ClampValues[Dps - 1] = Clamp;
}
