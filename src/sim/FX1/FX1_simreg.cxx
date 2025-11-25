
/***************************************************************************
 *  Copyright (C) Trillium A Division of LTX 1989.  All rights reserved.
 *
 *  File Name : simreg.cxx  (simulated tester register data buffer )
 *
 *  Created:   Rajshri
 *
 *  Functional Description :
 *              This file provides all the methods of the class simreg_class.
 *              Please see simreg.hxx file about the class description
 *              and its usage method.  
 *              
 *
 *  Usage Method : The comsumers of this class are read/write routines defined
 *              in the regsim.h file and sur_main(). All the software try
 *              to read/write data to the simulated register buffer are comsumers.
 *
 *  History:
 *
 ****************************************************************************/

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <reg_arrays.h>
#include <FX1_regsim.h>
#include <simreg.hxx>

extern int32 reset_sim_pin_flags();

#define BUFF_LENGTH 128

/* Static member initialization  Neela */
int simreg_class::prog_count = 0;
int32 simreg_class::regbufsize = 0;
ev_sim_mem_t *simreg_class::tester_mem = NULL;
unsigned32  *simreg_class::regaddr = NULL;
boolean simreg_class::user_simulation = ev_False;
int32 simreg_class::tpa_mask = 0;
unsigned32 *simreg_class::regaddrcache = NULL;
ev_sim_mem_t *simreg_class::testermemcache = NULL;
int32 simreg_class::lastcacheval = 0;

/****************************************************************************
 *
 *  simreg_class.simreg_class() - a initializer for class simreg, it will call
 *                         malloc to allocate register data buffer. 
 *
 ****************************************************************************/ 

simreg_class::simreg_class()
{
}

void simreg_class::simreg_init()
{
  if (tr_sp -> hwp_to_reg_sim) {
 //  TR_DEBUG0(REG_SIM,BIT_0,0,"  SIMULATOR: Entering siminit");
/*
   printf("**********Enter simreg_class******************\n");
*/
   prog_count++;
   if (regaddr == NULL)  {
       regbufsize = simreg[LAST_REG].index;
       regaddr = new unsigned32[regbufsize+1]();
       if (regaddr == NULL) { 
/*
           exit(1);
*/
	   EV_ASSERT1(FALSE, "simreg %s encountered a malloc error", __FILE__);
       }
   } 
   
   user_simulation = TRUE;
   if (tester_mem == NULL) {
      tester_mem = new struct ev_sim_mem_t();
      if (tester_mem == NULL) {
/*
        exit(1);
*/
	   EV_ASSERT1(FALSE, "simreg %s encountered a malloc error", __FILE__);
      }
   }
/* These are the default reg_sim_master.init files */
//    registerbuf.init("reg_sim_master.init");  Commented out since its not used for X-Series tester
   reset_sim_pin_flags();
  // TR_DEBUG0(REG_SIM,BIT_0,0,"  SIMULATOR: End simreg_class");
/*
   printf("********End of simreg_class, regaddr %d\n",regaddr);
*/
  }
  else {
    // no need on hardware 
  }
}

/*****************************************************************************
 *
 *  simreg_class.write(int regtype, int offset, int data) -
 *          write routine for simreg_class. regtype is the enumeration of register
 *          type, if this register type has many registers, offset will 
 *          indicate which one; data is the content of the register.
 *
 ****************************************************************************/
int32 simreg_class::write(int32 regtype, int32 offset, int32 data)
{
     int32 i;

     if ((regtype <= FIRST_REG) || (regtype >= LAST_REG)) {
         EV_WARNING1 (FALSE,"Register %d is not part of the simulated digital registers.", regtype);
	 return (0);
     }

     TR_DEBUG3(REG_SIM,BIT_0,0,"  SIMULATOR write: reg_name = %s, instance = %d, data = 0x%08X",reg_info[regtype].name,offset,data);

     offset = (offset & simreg[regtype].addr_mask) >> simreg[regtype].addr_shift;
     if ((evC_VX5_TESTER)&& ( offset >= ev_FIRST_EXT_SS_CLOCK) && ( offset <= ev_LAST_EXT_SS_CLOCK))
       return (0);
     
     if ((offset < 0) || (offset > simreg[regtype].max_items)) {
         EV_WARNING2 (FALSE,"Instance %d for register %s is outside the range of the valid instances.",
		      offset, reg_info[regtype].name);
	 return (0);
     }

     i = simreg[regtype].index + offset;
     TR_DEBUG1(REG_SIM,BIT_0,0,"  SIMULATOR: index into regsim array = %d \n",i);
/*
     printf("****regaddr = %d\n",regaddr);
*/
     //tr_assert(regaddr != NULL);
     if (regaddr == NULL) {
       regbufsize = simreg[LAST_REG].index;
       regaddr = new unsigned32[regbufsize]();
/*
       printf("****regaddr = %d\n",regaddr);
*/
     }
     tr_assert(regaddr != NULL);
     tr_assert(i >= 0);
     tr_assert(i < regbufsize);
     regaddr[i] = data & ((simreg[regtype].write_mask) | (~simreg[regtype].write_mask & simreg[regtype].read_mask));
     // regaddr[i] = (data & simreg[regtype].write_mask);
     TR_DEBUG1(REG_SIM,BIT_0,0,"  SIMULATOR: End write: contents = 0x%X",regaddr[i]);
   return 0;
} 

void simreg_class::mask_for_writing( 
    int32 regtype, 
    int32& data //IN OUT data
)const
{
    data = data & ((simreg[regtype].write_mask) | (~simreg[regtype].write_mask & simreg[regtype].read_mask));
}

void simreg_class::mask_for_reading( 
    int32 regtype, 
    int32& data //IN OUT data
)const
{
    data &= simreg[regtype].read_mask;
}
/*****************************************************************************
 *
 *  simreg_class.setup_write(int regtype, int offset, int data) -
 *          Same as write but used to setup registers for simulation
 ****************************************************************************/
int32 simreg_class::setup_write(int32 regtype, int32 offset, int32 data)
{
     int32 i;

     if ((regtype <= FIRST_REG) || (regtype >= LAST_REG)) {
         EV_WARNING1 (FALSE,"Register %d is not part of the simulated digital registers.", regtype);
	 return (0);
     }

     TR_DEBUG3(REG_SIM,BIT_0,0,"  SIMULATOR setup_write: reg_name = %s, instance = %d, data = 0x%08X",reg_info[regtype].name,offset,data);

     offset = (offset & simreg[regtype].addr_mask) >> simreg[regtype].addr_shift;
     if ((offset < 0) || (offset > simreg[regtype].max_items)) {
         EV_WARNING2 (FALSE,"Instance %d for register %s is outside the range of the valid instances.",
		      offset, reg_info[regtype].name);
	 return (0);
     }

     i = simreg[regtype].index + offset;
     TR_DEBUG1(REG_SIM,BIT_0,0,"  SIMULATOR: index into regsim array = %d \n",i);
     if (regaddr == NULL) {
       regbufsize = simreg[LAST_REG].index;
       regaddr = new unsigned32[regbufsize]();
     }
     tr_assert(regaddr != NULL);
     tr_assert(i >= 0);
     tr_assert(i < regbufsize);
     regaddr[i] = data;
     TR_DEBUG1(REG_SIM,BIT_0,0,"  SIMULATOR: End setup_write: contents = 0x%X",regaddr[i]);
   return 0;
} 


/****************************************************************************
 *
 *  simreg_class.read(int regtype, int offset)
 *           read method for simreg_class.  Regtype is the enumeration of register
 *           type, if this register type has many registers, offset will
 *           indicate which one. Data is the content of the register.
 *
 ****************************************************************************/
int32 
simreg_class::read(int32 regtype, int32 offset)
{
     int32 i;

     if ((regtype <= FIRST_REG) || (regtype >= LAST_REG)) {
         EV_WARNING1 (FALSE,"Register %d is not part of the simulated digital registers.", regtype);
	 return (0);
     }

     TR_DEBUG2(REG_SIM,BIT_0,0,"  SIMULATOR read: reg_name = %s, instance = %d",reg_info[regtype].name,offset);

     offset = (offset & simreg[regtype].addr_mask) >> simreg[regtype].addr_shift;
     if ((evC_VX5_TESTER)&& ( offset >= ev_FIRST_EXT_SS_CLOCK) && ( offset <= ev_LAST_EXT_SS_CLOCK))
       return (0);
     if ((offset < 0) || (offset > simreg[regtype].max_items)) {
         EV_WARNING2 (FALSE,"Instance %d for register %s is outside the range of the valid instances.",
		      offset, reg_info[regtype].name);
	 return (0);
     }

     i = simreg[regtype].index + offset;
     tr_assert(i >= 0);
     tr_assert(i < regbufsize);
     TR_DEBUG1(REG_SIM,BIT_0,0,"  SIMULATOR: index into regsim array = %d \n",i);
     tr_assert(regaddr != NULL);
     // return register value with read mask
     TR_DEBUG1(REG_SIM,BIT_0,0,"  SIMULATOR: End read: contents = 0x%X\n",regaddr[i]);
     return( regaddr[i] & simreg[regtype].read_mask);
    
}

int simreg_class::proper_cleanup()
{
  if (regaddr != NULL)
    {
       delete[] regaddr;
      regaddr = NULL;
    }

//   if (tester_mem != NULL) {
//     delete tester_mem;
//     tester_mem = NULL;
//   }

  if (tr_sp != NULL)
    tr_sp->hwp_to_reg_sim = (boolean)(tr_sp->hwp_to_reg_sim & ~tpa_mask);	/* remove simulator from shared memory */ 
  tpa_mask = 0;
  return 0; /* Added for C++3.0 compatability   Neela */
}

/************************************************************************
 *    ~simreg_class() - release all allocated spaces.
 ***********************************************************************/
simreg_class::~simreg_class()
{
/*
    printf("Enter destructor\n");
*/
    if (--prog_count == 0)
      proper_cleanup();
} 
