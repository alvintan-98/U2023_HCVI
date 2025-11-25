//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_Fifo.hxx
// Created: Nov 21, 1994
// Description:
//
//     1-10-95  vas  Minor parameter revisions

#ifndef EVE_FIFO_HXX
#define EVE_FIFO_HXX

#include <etic/BaseEtic.hxx>

#if !TPA

class EV_FifoSwitch {
private:
    const char *source_file;
    unsigned32 line_number;
    ev_MinorId ev_minor_id;
    boolean fifo_switched_by_me;

    EV_FifoSwitch ();

public: 
    EV_FifoSwitch (const char *src_file, unsigned32 line_num, const ev_MinorId& minor_id = ev_MinorId::NIL);
    ~EV_FifoSwitch ();
};

class EV_FifoSwitchReverse {
private:
    const char *source_file;
    unsigned32 line_number;
    ev_MinorId ev_minor_id;
    boolean fifo_switched_by_me;

    EV_FifoSwitchReverse ();

public: 
    EV_FifoSwitchReverse (const char *src_file, unsigned32 line_num, const ev_MinorId& minor_id = ev_MinorId::NIL);
    ~EV_FifoSwitchReverse ();
};


#endif

#endif
