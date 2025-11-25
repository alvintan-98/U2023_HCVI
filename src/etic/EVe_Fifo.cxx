//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_Fifo.cxx
// Created: Nov 21, 1994
// Description:
//
//     1-10-95  vas  Minor parameter revisions
//    11-13-95  vas  Revised for D100 multiple TPAs
//    07-29-97  MWS  Removed M_TPA code.

#include <etic/EVe_Fifo.hxx>


class dummy;

#if !defined(TPA)

EV_FifoSwitch::
EV_FifoSwitch () 
{
}

EV_FifoSwitch::
EV_FifoSwitch (const char *src_file, unsigned32 line_num, const ev_MinorId& minor_id) :	
			source_file (src_file), line_number (line_num), 
			ev_minor_id (minor_id), fifo_switched_by_me (FALSE)
{
}

EV_FifoSwitch::
~EV_FifoSwitch () 
{ 
}

EV_FifoSwitchReverse::
EV_FifoSwitchReverse (const char *src_file, unsigned32 line_num, const ev_MinorId& minor_id) :
    source_file (src_file), line_number (line_num), 
    ev_minor_id (minor_id), fifo_switched_by_me (FALSE)
{
}

EV_FifoSwitchReverse::
~EV_FifoSwitchReverse () 
{ 
}

EV_FifoSwitchReverse::
EV_FifoSwitchReverse () 
{
}

#endif
