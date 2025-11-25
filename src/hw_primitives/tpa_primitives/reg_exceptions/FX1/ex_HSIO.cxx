//**************************************************************************************
//      Copyright (C) LTX-Credence 2010. All rights reserved.
//
//      Module:  ex_HSIO.cxx
//
//      Created: 
//
//      Purpose: Register read/write exception handling routines for the HSIO board.
//               Tester configuration specific register read/write routine setup. The
//               proper register read/write routines are determined according to the
//               tester hardware configuration and are stored in the global register
//               read/write routine address tables of evReg (class RegHandler).
//
//      Limitations & Side effects:
//
//      Coding and Maintenance Information:
//
//      History:
//         2010/01/06  -mpb-  Created stubs for BPMUIRANGE, BADCMUXHI, BPMUCFG, SEMSTRB0, and SEMSTRB1.
//         
//         
//**************************************************************************************

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <reg_exceptions.h>

// *****************************************************************************

void wr_BPMUIRANGE (reg_names reg, int32 inst, int32 value)
{
    ev_conf.SetCachedBPMUIRANGE (inst, value);
    tr_write_hsio (reg, inst, value);
}

void wr_BPMUIRANGE_SS (reg_names reg, int32 inst, int32 value)
{
   //Cache value being written
   tr_write_SS_hsio (reg, inst, value);
}

void config_BPMUIRANGE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    wset[EVr_NormalReg] = wr_BPMUIRANGE;
    wset[EVr_AllPinWriteReg] = wr_BPMUIRANGE;
    wset[EVr_StoredStateReg] = wr_BPMUIRANGE_SS;
    wset[EVr_AllPinWriteSSReg] = wr_BPMUIRANGE_SS;

//NOTE: The code block for HSIO read functions was copied from FX1_RegHandler.cxx
//NOTE: This is a hack, needed due to the inability of RDBU to provide the correct
//      default read function when hardware write exception is needed.
    evRegReadPtr ReadPtr = tr_read_hsio;
    evRegReadPtr AllpinReadPtr = tr_read_AllPinRead_hsio;
    if (reg_info[int (reg)].elements == 1)
    {
       // only globals registers would have 1 instance/elements
       // HSIO doesn't use FMT0 registers for now. If that changes we need rules
       // for HSIO added to GetReadPtrForGlobalRegister.
       // ReadPtr = AllpinReadPtr = GetReadPtrForGlobalRegister (reg);   
       tr_assert(0);
    }
    evRegReadSet rset;
    rset[EVr_NormalReadReg] = ReadPtr;
    rset[EVr_AllPinReadReg] = AllpinReadPtr;	

    evReg.Configure (reg, rset, wset);
}

// *****************************************************************************

void wr_BADCMUXHI (reg_names reg, int32 inst, int32 value)
{ 
   //Cache value being written
    ev_conf.SetCachedBADCMUXHI  (inst, value);
    tr_write_hsio (reg, inst, value);
}

void wr_BADCMUXHI_SS (reg_names reg, int32 inst, int32 value)
{
   //Cache value being written
   tr_write_SS_hsio (reg, inst, value);
}

void config_BADCMUXHI (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    wset[EVr_NormalReg] = wr_BADCMUXHI;
    wset[EVr_AllPinWriteReg] = wr_BADCMUXHI;
    wset[EVr_StoredStateReg] = wr_BADCMUXHI_SS;
    wset[EVr_AllPinWriteSSReg] = wr_BADCMUXHI_SS;

//NOTE: The code block for HSIO read functions was copied from FX1_RegHandler.cxx
//NOTE: This is a hack, needed due to the inability of RDBU to provide the correct
//      default read function when hardware write exception is needed.
    evRegReadPtr ReadPtr = tr_read_hsio;
    evRegReadPtr AllpinReadPtr = tr_read_AllPinRead_hsio;
    if (reg_info[int (reg)].elements == 1)
    {
       // only globals registers would have 1 instance/elements
       // HSIO doesn't use FMT0 registers for now. If that changes we need rules
       // for HSIO added to GetReadPtrForGlobalRegister.
       // ReadPtr = AllpinReadPtr = GetReadPtrForGlobalRegister (reg);   
       tr_assert(0);
    }
    evRegReadSet rset;
    rset[EVr_NormalReadReg] = ReadPtr;
    rset[EVr_AllPinReadReg] = AllpinReadPtr;	

    evReg.Configure (reg, rset, wset);
}

// *****************************************************************************

void wr_BPMUMD (reg_names reg, int32 inst, int32 value)
{
   //Cache value being written
   ev_conf.SetCachedBPMUMD (inst, value); 
   //NOTE: ev_conf cache nees to be updated for HSIO 

    tr_write_hsio (reg, inst, value);
}
void wr_BPMUMD_SS (reg_names reg, int32 inst, int32 value)
{
   //Cache value being written
   tr_write_SS_hsio (reg, inst, value);
}

void config_BPMUMD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    wset[EVr_NormalReg] = wr_BPMUMD;
    wset[EVr_AllPinWriteReg] = wr_BPMUMD;
    wset[EVr_StoredStateReg] = wr_BPMUMD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_BPMUMD_SS;

//NOTE: The code block for HSIO read functions was copied from FX1_RegHandler.cxx
//NOTE: This is a hack, needed due to the inability of RDBU to provide the correct
//      default read function when hardware write exception is needed.
    evRegReadPtr ReadPtr = tr_read_hsio;
    evRegReadPtr AllpinReadPtr = tr_read_AllPinRead_hsio;
    if (reg_info[int (reg)].elements == 1)
    {
       // only globals registers would have 1 instance/elements
       // HSIO doesn't use FMT0 registers for now. If that changes we need rules
       // for HSIO added to GetReadPtrForGlobalRegister.
       // ReadPtr = AllpinReadPtr = GetReadPtrForGlobalRegister (reg);   
       tr_assert(0);
    }
    evRegReadSet rset;
    rset[EVr_NormalReadReg] = ReadPtr;
    rset[EVr_AllPinReadReg] = AllpinReadPtr;	

    evReg.Configure (reg, rset, wset);
}
// *****************************************************************************

void wr_BPMUCFG (reg_names reg, int32 inst, int32 value)
{
   ev_conf.SetCachedBPMUCFG (inst, value );
    tr_write_hsio (reg, inst, value);
}


// *****************************************************************************

void wr_BPMUCFG_SS (reg_names reg, int32 inst, int32 value)
{
   //Cache value being written
   tr_write_SS_hsio (reg, inst, value);
}

void config_BPMUCFG (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    wset[EVr_NormalReg] = wr_BPMUCFG;
    wset[EVr_AllPinWriteReg] = wr_BPMUCFG;
    wset[EVr_StoredStateReg] = wr_BPMUCFG_SS;
    wset[EVr_AllPinWriteSSReg] = wr_BPMUCFG_SS;

//NOTE: The code block for HSIO read functions was copied from FX1_RegHandler.cxx
//NOTE: This is a hack, needed due to the inability of RDBU to provide the correct
//      default read function when hardware write exception is needed.
    evRegReadPtr ReadPtr = tr_read_hsio;
    evRegReadPtr AllpinReadPtr = tr_read_AllPinRead_hsio;
    if (reg_info[int (reg)].elements == 1)
    {
       // only globals registers would have 1 instance/elements
       // HSIO doesn't use FMT0 registers for now. If that changes we need rules
       // for HSIO added to GetReadPtrForGlobalRegister.
       // ReadPtr = AllpinReadPtr = GetReadPtrForGlobalRegister (reg);   
       tr_assert(0);
    }
    evRegReadSet rset;
    rset[EVr_NormalReadReg] = ReadPtr;
    rset[EVr_AllPinReadReg] = AllpinReadPtr;	

    evReg.Configure (reg, rset, wset);
}

// *****************************************************************************

