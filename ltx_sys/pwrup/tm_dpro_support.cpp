//////////////////////////////////////////////////////////////////////
//             Copyright 2001, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// tcif_dpro_support.cxx  --  
//
// This file implement the function that takes care of sending down dpro(dsp
// receive) driver code from the work station to the dpro PowerPC board. It is
// singled out because it works in a completely different way than other Cadence
// TMs.
//////////////////////////////////////////////////////////////////////


//One potential problem here:
// Because nicmond spawns tpa and tcif, there's no guarantee that when tcif
// proceeds here that all dpro boards will already be spawned and be waiting in
// the server loop. But we really need this, one way we can achieve this is:
// 1. after reboot, the dpro boards detected new system and enter server waiting
//    loop, at the same time, it write some special stuff in the FLSPARE
//    register
// 2. After reboot the dpro boards, TPA will not immediately return, instead, it
//    will wait in a loop to read the FLSPARE register until it has the special
//    stuff in
// 3. TPA then create a file called /tmp/InstalledDproBoards, then finish
// 4. When tcif proceeds here, it will wait in a loop to read the file; it reads
//    the file to figure out hardware info and then remove the file

// Revision History
//
//  02-04-25       yux      Change the way this work in the new process model, no we'll
//                          not rely on TPA because EvTC has direct access to digital
//                          registers
//  01-xx-xx       yux      Initial coding - DPRO 3GL+ project
//

#include "include/ltx_std.h"

//this function reboot the dpro tms and write the 'new<id>' number to the FLSPARE
//register on the board
void reboot_dpro_tm()
    {
    }

//load dpro driver, although we accept a head info here, we don't really use it,
//because we want to simply download to all dpro
//Note: this does not work with VX4 dpro
BOOL load_dpro_tm(TEXT *fname, LWORD *status, VOID** err_queue)
    {
        return TRUE; //Unison is VX6 only.
    }


//
// Local Variables:
// c-file-style: "ltx"
// End:
//

