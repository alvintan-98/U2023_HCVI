// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:   Alexei Goriainov
// Module:   EVe_BurstWait.hxx
// Created:
// Description:
//
// History:


#ifndef EVE_BURST_WAIT_HXX
#define EVE_BURST_WAIT_HXX

#include <etic/BaseEtic.hxx>

enum EV_BURST_WAIT_MODE {
	EV_BURST_WAIT_STOP = 0x01,
	EV_BURST_WAIT_KA   = 0x02,
	EV_BURST_WAIT_CONT = 0x04,
	EV_BURST_WAIT      = (EV_BURST_WAIT_STOP | EV_BURST_WAIT_KA | EV_BURST_WAIT_CONT)
};

class EVe_BurstWait
  : public EVe_BaseEtic
{
  public:
	//    enum Action_E {
	//	READ,
	//	READFMT0
    //};

    EVe_BurstWait(EV_BURST_WAIT_MODE mode, const EV_Pgid& pin_def, double timeout,
		const ev_MinorId& minor_id,	char *file, unsigned32 line);

    virtual boolean ParamCheck() const;
    
  private:	// arguments of EVe_IReadInt
    EV_BURST_WAIT_MODE Mode;
    EV_Pgid PinDef;
	double Timeout;
    ev_multi_boolean PatternStopped;
    ev_tpa_num TpaIds;        // all TPAs for pgid

    ETIC_DECLARATIONS(EVe_BurstWait);
};
#endif
