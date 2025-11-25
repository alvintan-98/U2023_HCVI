/*
   Copyright (C) Trillium A Division of LTX 1994
                 ALL RIGHTS RESERVED
  
   Author: Mark Deome
   Module: EVe_CaptureCal.cxx
   Created: Apr 5, 1997
   Description:
   History:
     06-17-97   vas   Revised for improved register R/W handling (SPR LTXtr11584)
     

*/
  
#include <etic/EVe_CaptureCal.hxx>

/* *********************************  D50 || DNT  ****************************** */

ETIC_DEFINITIONS(EVe_CaptureCal);

/* ***************************************************************************** */
#if !defined(TPA)

EVe_CaptureCal::
EVe_CaptureCal (int t_pin, int edge_num) :
    	EVe_BaseEtic (TPA_EticId, LocalEticName, __FILE__, __LINE__, ev_MinorId::NIL), Stat (TRUE), 
	TPin (t_pin), EdgeNum (edge_num), Rise (TR_NO_FLOAT), Fall (TR_NO_FLOAT), Rtd (0.0)
{
    SetStatusBits (EVe_BaseEtic::InternalEtic);			/* Makes it work like an RTUS */
}

#endif /* !TPA */

/* ***************************************************************************** */
boolean EVe_CaptureCal::
GetResult () const
{
    return Stat;
}

float EVe_CaptureCal::
GetRiseValue () const
{
    return Rise;
}

float EVe_CaptureCal::
GetFallValue () const
{
    return Fall;
}




/* ***************************************************************************** */
#if !defined(TPA)

boolean ev_capture_cal (int t_pin, int edge_num, float &rise, float &fall)
{
    TR_DEBUG0 (WF_CAPTURE, BIT_4, 0, "Enter EVe_CaptureCal");
    EVe_CaptureCal *cc = new EVe_CaptureCal (t_pin, edge_num);
    cc -> DoRPC (TRUE);
    rise = cc -> GetRiseValue ();
    fall = cc -> GetFallValue ();
    TR_DEBUG0 (WF_CAPTURE, BIT_4, 0, "Exit EVe_CaptureCal");
    return cc -> GetResult ();
}

#endif   /* !TPA */
