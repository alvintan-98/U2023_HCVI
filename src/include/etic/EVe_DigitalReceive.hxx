#ifndef EVE_DIGITALRECEIVE_HXX
#define EVE_DIGITALRECEIVE_HXX
//
// Copyright (C) Trillium A Division of LTX 1996-97
//               ALL RIGHTS RESERVED
//
// Author: Mark Deome 
// Module: EVe_DigitalReceive.hxx
// Created: July 5, 1996.
// Description:  ETIC prototypes to support Digital Receive operations from
//               either the ASPU-HR or the IGEN counters.
//
// History:
//      2-20-97  -JFA-  Added support for ADC testing using match mode technique.

#include <etic/BaseEtic.hxx>

class evc_ArrayId;

#if !TPA
#endif


class EVe_DigitalReceive : public EVe_BaseEtic {
public:
#if !TPA
    EVe_DigitalReceive( EV_Pgid pgid );
#endif

private:
    EV_Pgid	Pins;
    
#if !TPA   
#else
#endif

    ETIC_DECLARATIONS(EVe_DigitalReceive);
};

class EVe_DigitalReceiveSetDproMode : public EVe_BaseEtic {
public:
#if !TPA
    EVe_DigitalReceiveSetDproMode( int pSeqId, EV_Pgid pgid, int dproMode, int vsegid = 0 );
#endif

private:
    int		 PSeqId;
    EV_Pgid	 Pins;
    int		 DproMode;
    volatile int Vsegid;
    
#if !TPA   
#else
#endif

    ETIC_DECLARATIONS(EVe_DigitalReceiveSetDproMode);
};

class EVe_DigitalReceiveClrDproMode : public EVe_BaseEtic {
public:
#if !TPA
    EVe_DigitalReceiveClrDproMode( int pseqid, EV_Pgid pgid, int vsegid = 0  );
#endif

private:
    int          PSeqId;
    EV_Pgid	 Pins;
    volatile int Vsegid;
    
#if !TPA   
#else
#endif

    ETIC_DECLARATIONS(EVe_DigitalReceiveClrDproMode);
};

class EVe_DigitalReceiveSetDproMask : public EVe_BaseEtic {
public:
#if !TPA
    EVe_DigitalReceiveSetDproMask( EV_Pgid pgid,  unsigned int cpmLoc, int dproMask, int vsegid = 0 );
#endif

private:
    EV_Pgid	   Pins;
    unsigned int  CpmLoc;
    int		   DproMask;
    volatile int   Vsegid;
    
#if !TPA   
#else
#endif

    ETIC_DECLARATIONS(EVe_DigitalReceiveSetDproMask);
};

class EVe_DigitalReceiveSetDproDnld : public EVe_BaseEtic {
public:
    enum  DRStatus 
    {
	NoStatus      = 0x0,
	RPT_Conflict  = 0x1,
	RPTP_Conflict = 0x2
    };
#if !TPA
    EVe_DigitalReceiveSetDproDnld( EV_Pgid pgid,  unsigned int cpmLoc, int vsegid = 0, EVP_ExecutionMode execMode = EVP_ExecuteNormal );
#endif

private:
    DRStatus          Stat;
    EV_Pgid	      Pins;
    unsigned int     CpmLoc;
    volatile int      Vsegid;
    EVP_ExecutionMode ExecMode;


#if !TPA   
#else
#endif

    ETIC_DECLARATIONS(EVe_DigitalReceiveSetDproDnld);
};

class  EVe_DigitalReceiveClrDproCPM : public EVe_BaseEtic {
public:
#if !TPA
    EVe_DigitalReceiveClrDproCPM ( EV_Pgid pgid, EVP_ExecutionMode execMode, unsigned int startAddr, int range, int threadReloadId, int vsegid );
#endif

private:
    EV_Pgid  Pins;
    int	     DproMode;
    int	     CpmPid;
    unsigned int StartAddr;
    int      Range;
    EVP_ExecutionMode ExecMode;
    volatile int Vsegid;
    int      ThreadReloadId;

    
#if !TPA   
#else
#endif

    ETIC_DECLARATIONS(EVe_DigitalReceiveClrDproCPM);
};


#ifndef  TPA

#endif   // TPA

#endif		/* #ifndef EVE_DIGITALRECEIVE_HXX */

