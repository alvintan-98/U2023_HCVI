#pragma once
//*****************************************************************************
//  Copyright (C) LTX-Credence 2013
//               ALL RIGHTS RESERVED
//
//  Module:    MP_PVB.h
//
//  Created: Apr 8, 2013
//
//  Description:    Parallel Vector VLD_STREAM Set for MPT
//--------------------------------------------------------------

//MP1-HELP needs to be redone for MPT

// FPGA VLD_STREAM specific definition
namespace MP_VLD_STREAM
{
    enum VLD_STREAM_KEYWORD
     {
         PAR_STRM_KW         = 0x1,          // parallel vector stream
         DSPL_STRM_KW        = 0x2,          // serial LSB first stream
         DSPM_STRM_KW        = 0x3,          // serial MSB first stream
         DSPAR_STRM_KW       = 0x4,          // parallel data word for DSP
         SCAN_STRM_KW        = 0x5,          // serial scan stream
         OPC_STRM_KW         = 0x6,          // opcode stream
         IOS_STRM_KW         = 0x7,          // IO control set (for Tornado)
         MODI_STRM_KW        = 0x9,          // MODIfy packet
         END_STRM_KW         = 0xE,          // end of packet
     };

} // end of namespace


