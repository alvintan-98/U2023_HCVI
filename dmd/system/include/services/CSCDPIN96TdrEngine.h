//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDPIN96TdrEngine.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author: 
//
// Description: 
//             
//
// 08/05/08 KB: Created.

#ifndef _CSCDPIN96TDRENGINE_H__
#define _CSCDPIN96TDRENGINE_H__

#include "CSCRT_SearchBase.h"
#include "DPIN96CardImp.h"

class CSCDPIN96TdrEngine : private CSCRT_SearchBase
{
public:
    CSCDPIN96TdrEngine (CSCDPIN96CardImp *pDpin);
    virtual ~CSCDPIN96TdrEngine(void);
    enum TdrEdgeDir
    { TdrRisingEdge, TdrFallingEdge };
    enum TdrEdgeLevel
    { TdrForwardEdge, TdrReflectedEdge };
//  Sets up a burst and searches for the transition.
//  Pin electronics Levels must be set up before calling.
//  The return value is false if the search fails on any channel.
//  csc::UINT32 *vplist, The first element is the number of channels.
//      It is followed by the number of each channel
//  double *vallist, One element for each channel in the vplist.  The value is in
//      seconds.  Zero is the ideal time for a reflected edge.  Late edges are positive.
//  TdrEdgeDir dir, Rising or Falling Edge
//  RtTgEdge drv, RtTgEdge cmp One of T1, T2, T3, T4.  drv and cmp must be different.
    bool measure_edge 
        (csc::UINT32 *vplist, double *vallist, TdrEdgeDir dir, RtTgEdge drv, RtTgEdge cmp);
//  Searches with twelve different bursts, one with each possible combination of edges.
//  the average for each channel is returned in vallist.
//  Pin electronics Levels must be set up before calling.
//  The return value is false if the search ever fails.
    bool measure_your_level
        (csc::UINT32 *vplist, double *vallist, TdrEdgeDir dir);
//  Sets PE levels and averages twelve different bursts.
//  TdrEdgeLevel level selects the forward or reflected edge.
//  double vih, double vil pin electronics level in volts
    bool measure 
        (csc::UINT32 *vplist, double *vallist,  TdrEdgeDir dir, 
            TdrEdgeLevel level, double vih, double vil = 0.0);
//  Averages over 24 different bursts, 12 with a rising edge, 12 with a falling edge.
    bool measure_both
        (csc::UINT32 *vplist, double *vallist, 
            TdrEdgeLevel level, double vih, double vil = 0.0);
// Uses levels already set to average of all 24 edge and direction combinations
// Saves and restores levels


// Save and Restore
    void save (csc::UINT32 *vplist = NULL);
    void restore (void);
//  These member variables will be set to reasonable values by the constructor.
//  They are public just in cae there is some strange reason to adjust them.
//  Burst Paramaters
    int m_nFails;     // 128 fail count threshold
    double m_tFail_Value; // 10e-6 Value returned for failing channels
//  Levels parameters.  The level of the active comparator is a fraction
//  of the swing between vih and vil
    double m_fVoF_active; // 0.25 active vo level for the forward edge
    double m_fVoR_active; // 0.75 same for reflected edge
    double m_Vo_outway;   // 0.5 out of the way voltage.  Added to vih, subtraced from vil
//  Search limits starting points for the search relative to the time of the active edge
    double m_tSrch_lo; // -20e-9 must be before the received edge of interest
    double m_tSrch_hi;  // 20e-9 after the recieved edge of interest
	//
	TdrEdgeLevel m_currentLevel; // 
protected:
    virtual void DataLog
        (csc::UINT32 *vplist, double *vallist, TdrEdgeDir dir, RtTgEdge drv, RtTgEdge cmp);
private:
    bool m_first;
    CSCDPIN96CardImp *m_pDpin;
    csc::UINT32 m_vpAll[1 + NUM_CH_D96];
    virtual void Callback (csc::UINT32 *fails);
    RtTgEdge m_cmp;
    // Save and Restore data
    class chnl_state
    {
        CSCDPIN96CardImp *m_pDpin; 
        csc::UINT32 m_ch;
        struct save
        {
            csc::UINT32 fmlog0, fmlog1, cal_lo[4], cal_hi[4];
        } m_el,m_eh, m_dl, m_dh;
        REAL
            m_vih, m_vil, m_voh, m_vol;
        CSC::DMD::CSCCmpStatus m_cmp;
        void save_flog (CSCKalosRT *pRT, RtTgFmt fmt, save &loc, 
                csc::UINT32 fv_lo, csc::UINT32 fv_hi, 
                OneTimingEdgeTypeAcCalValuesWithName &cval);
        void restore_flog (CSCKalosRT *pRT, RtTgFmt fmt, save &loc);
    public:
        typedef OneTimingEdgeTypeAcCalValues calVal;
        chnl_state (CSCDPIN96CardImp *pDpin, csc::UINT32 ch, CSCSDPIN96Nvm &nvm);
        bool restore (void);
    };
    std::vector<chnl_state> m_svChan;
    csc::UINT32 
        m_svUram[2 * 2 * 14], *m_t1, *m_t2, *m_t3, *m_t4, 
        *m_vpl, m_per0, m_per1;
    RtTgFmt *m_f1, *m_f2, *m_f3, *m_f4;
    void SvRestoreUram (bool store);
};

#endif // _CSCDPIN96TDRENGINE_H__
