/***************************************************************************
 *  Copyright (C) Trillium A Division of LTX 1989.  All rights reserved.
 *
 *  File Name : FX1_siminterface.cxx  (simulation interface routines between c and c++)
 *
 *  Created:   Rajshri    : 
 *
 *  Functional Description : This is an interface file designed for c programs to
 *             call simulation modules. All the object oriented structures are
 *             hiding inside the interface routines. This will give user a clean
 *             c program simulation interface. 
 *
 *  Usage Method :
 *             When simulation mode first turns on, sur_main should call siminit() 
 *             to initialize register data memory and timing marker memory.
 *             When RTLS tries to use the simulator, it sets the current tpa first 
 *             by calling setsimtpa(), then it calls write_sim_reg() or 
 *             read_sim_reg() to do the register memory access, write_sim_marker()
 *             or read_sim_marker() to do the timing memory access. 
 *
 *  History:
 *
 ****************************************************************************/
#include <stdio.h>
#include "simreg.hxx"
#include "FX1_extreg.h"
extern simreg_class registerbuf;

/**************************************************************************
 *
 *    write_sim_reg() - write to simulation data register object.
 *
 *************************************************************************/
int write_sim_reg(int32 reg_name,int32 reg_offset,int32 data)
{
    simreg[reg_name].write_f(reg_name,reg_offset,data);
    return 0; /* Added for C++3.0 compatability   Neela */
}

/**************************************************************************
 *
 *    read_sim_reg() - read simulation data register contents back.
 *
 *************************************************************************/
int32 read_sim_reg(int32 reg_name,int32 reg_offset)
{
   return  simreg[reg_name].read_f(reg_name,reg_offset);
}

