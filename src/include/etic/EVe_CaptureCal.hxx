#ifndef EVE_CAPTURECAL_HXX
#define EVE_CAPTURECAL_HXX
/*
   Copyright (C) Trillium A Division of LTX 1994
                 ALL RIGHTS RESERVED
  
   Author: Mark Deome
   Module: EVe_CaptureCal.hxx
   Created: Apr 5, 1996.
   Description:
*/

#include <etic/BaseEtic.hxx>


class EVe_CaptureCal : public EVe_BaseEtic {
public:
#if !TPA
    EVe_CaptureCal (int t_pin, int edge_num);
#endif
    boolean GetResult () const;
    float GetRiseValue () const;
    float GetFallValue () const;

private:
    int TPin;
    int EdgeNum;
    float Rise;
    float Fall;
    boolean Stat;
    float Rtd;

#if TPA
    void Backup ();
    void Setup ();
    float Search (int bit_num);
    int FindTransition (int mask);
    void Restore ();
    void Characterize ();
#endif

    ETIC_DECLARATIONS(EVe_CaptureCal);
};


#if !TPA
boolean ev_capture_cal (int t_pin, int edge_num, float &rise, float &fall);
#endif

#endif		/* #ifndef EVE_CAPTURECAL_HXX */
