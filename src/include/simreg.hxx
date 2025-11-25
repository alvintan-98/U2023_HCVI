

#ifndef SIMREG_HXX
#define SIMREG_HXX
/***************************************************************************
 *  Copyright (C) Trillium A Division of LTX 1989.  All rights reserved.
 *
 *  File Name : simreg.hxx  (simulated tester register data buffer )
 *
 *  Author    : Ivy Chow
 *
 *  Functional Description :
 *              A declaration file for simreg.cxx.  Class simreg_class is defined
 *              as a class of simulated tester register buffer. 
 *
 *  Usage Method :
 *              In tpasim_main(), global variables registerbuf and smarker are
 *              defined, user should not define his/her own simulation class
 *              variables. In this case the destructor will work correctly.
 *              
 *              Example:
 *
 *              regsiterbuf.write(regtype,offset,data);
 *              data = regsiterbuf.read(regtype,offset); 
 *
 *  History:
 *
 *         I.C.  Created : July 17, 1989
 *	4-17-90 .MED.	Added init method to class for startup initialization.
 *	1-14-91 .MED.	Moved markers here and added pattern memory.
 *     06-01-93 .JNN.   Added D100 memory simulation declarations.
 *     06-07-93 .JNN.   Added above changes for D50 also.
 *     01-12-94  vas    Added more #ifdefs for Delta Series memories
 *     02-15-94 .JNN.   Added D50 3-bits per vector simulations.
 *     11-29-95 -jmd-   Added support for Serial Pattern Memory ( SPM )
 *     05-19-00  vas    Revised VX500 CPM pointer to incr X1 (SPR LTXun10606)
 *     06-06-00  vas    Revised to add scope sync for VX500 (SPR LTXun10606)
 *     02-08-01  jw     Added VX4 memory simulation declarations (SPR LTXun14290) 
 *
 *  Bugs fixed:
 *
 ****************************************************************************/
//include <stream.hxx>
#include <set>

#include "tester_config.h"

#define EV_SIM_MAX_VECTORS 32768		// only simulating  32768 vectors
#define EV_SIM_MAX_LOG_SIZE 1024

#define DNT_PINS_PER_CPM	16
#define DNT_PINS_PER_DPM	1
#define DNT_VECTS_PER_REG	4               // FADPM

#define DNT_PINS_PER_PEC         16              // Pins per PECVX card
#define DNT_PINS_PER_PATI        4               // Pins per pati chip
#define DNT_CPM_VECTS_PER_REG    4               // FACPM 4 vector per register 
#define DNT_CPM_VECTS_PTR_INCR   4               // CPMPTR increments by 4
#define DNT_DLOG_MODE_MASK       0x1F00          // PMDG LGMD mask
#define DNT_DLOG_PTR_MASK        0x3FFF          // LGPTR mask
#define DNT_DLOG_PTR_INCR        1               // LGPTR increments by 1

#define APG_VECTS_PER_REG     2                  // APGINS 2 vector per register
#define APG_VECTS_PTR_INCR    2                  // CPMPTR increments by 2

#define EV_DLOG_PER_LOGLOC       8               // FAILS8 
#define EV_DLOG4_PER_LOGLOC      4               // PLOG4
#define EV_DLOG16_PER_LOGLOC     16              // FAILS16,PLOG16

#define EV_SIM_CPM_MAX_VECTORS   4096            // only 4096 cpm vectors

#define NUM_PINS_SHARING_SYNC_PER  4             // No of pins sharing the sync clock period
#define NUM_SYNC_PER_INSTANCES   (512/NUM_PINS_SHARING_SYNC_PER)

#define EV_FX_BOARD_SLOTS	32
#define EV_FX_NUM_SEGS		16

#define EV_VECTS_PER_LOGLOC     8               // FALOGD
#define EV_VECTS_PER_DWFLOG	2		// DWBCLOG & DWBFLOG
#define EV_DWBF_PER_TPA		(PINS_PER_TPA/PINS_PER_DWBF)

struct ev_sim_mem_t {
  unsigned32 dpm_vec[PINS_PER_TPA][EV_SIM_MAX_VECTORS/DNT_VECTS_PER_REG];       // FADPM, each register provides r/w of 4 vectors on 1 pin
  unsigned32 dpm_vec_ptr[PINS_PER_TPA];                                         // FADPST, Low speed DPM pointer, FMT001
  unsigned32 dpm_rpts0[EV_SIM_MAX_VECTORS];				        // DPAIM0
  unsigned32 dpm_rpts1[EV_SIM_MAX_VECTORS];				        // DPAIM1
  unsigned32 cpm_vec[PINS_PER_TPA][EV_SIM_CPM_MAX_VECTORS/DNT_CPM_VECTS_PER_REG]; // FACPM, each register provides r/w of 1 - 4 vectors on 1 pin
  unsigned32 dpm_inst[PINS_PER_TPA/DNT_PINS_PER_PEC + 1][EV_SIM_CPM_MAX_VECTORS]; // DPACM
  unsigned32 cpm_inst[PINS_PER_TPA/DNT_PINS_PER_PEC + 1][EV_SIM_CPM_MAX_VECTORS]; // IGINS - per PECVX + 1 for action bus
  unsigned32 cpm_data[PINS_PER_TPA/DNT_PINS_PER_PEC + 1][EV_SIM_CPM_MAX_VECTORS]; // IGDAT
  unsigned32 cpm_vec_ptr[PINS_PER_TPA/DNT_PINS_PER_CPM];                        // FACPMA, Low speed CPM pointer, FMT016

  unsigned32 tg1[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                              // FATG1/TGD1
  unsigned32 tg2[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                              // FATG2/TGD2
  unsigned32 tg3[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                              // FATG3/TGD3
  unsigned32 tg4[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                              // FATG4/TGD4
  unsigned32 tg12ev[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                           // FATG12EV/TGD12EV
  unsigned32 tg34ev[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                           // FATG34EV/TGD34EV
//  unsigned32 ts_ptr[PINS_PER_TPA];                                              // FATSPTR, TSPER

  unsigned32 segen;
  unsigned32 segboards[EV_FX_NUM_SEGS];
  unsigned32 fascper[NUM_SYNC_PER_INSTANCES][TOTAL_GLOBAL_PERIODS];      	// FASCPER
  unsigned32 tsper[EV_FX_BOARD_SLOTS][TOTAL_GLOBAL_PERIODS];                    // TSPER
  unsigned32 tsper_ptr[EV_FX_BOARD_SLOTS];                                         // TSPLTSA
  unsigned32 cpm_tsper[PINS_PER_TPA/DNT_PINS_PER_PEC + 1][EV_SIM_CPM_MAX_VECTORS/DNT_CPM_VECTS_PER_REG];     		// TSCLTSA
  unsigned32 dpm_tsper[EV_SIM_MAX_VECTORS/DNT_CPM_VECTS_PER_REG];     		// TSDLTSA
//  unsigned32 sync_per[TOTAL_GLOBAL_PERIODS];                                    // TSSCPER
//  unsigned32 sync_per_ptr;                                                      // TSSCLTS
  unsigned32 cpm_sync[EV_SIM_CPM_MAX_VECTORS/DNT_CPM_VECTS_PER_REG];     	// TSCSCSN, CPSYNC
  unsigned32 dpm_sync[EV_SIM_MAX_VECTORS/DNT_CPM_VECTS_PER_REG];     		// TSDSCSN, DPSYNC

//  unsigned32 sync_tg1[TOTAL_TIMING_SETS];                                       // TSTG1
//  unsigned32 sync_tg2[TOTAL_TIMING_SETS];                                       // TSTG2
//  unsigned32 sync_tg3[TOTAL_TIMING_SETS];                                       // TSTG3
//  unsigned32 sync_tg4[TOTAL_TIMING_SETS];                                       // TSTG4
//  unsigned32 sync_tg12ev[TOTAL_TIMING_SETS];                                    // TSTG12EV
//  unsigned32 sync_tg34ev[TOTAL_TIMING_SETS];                                    // TSTG34EV
//  unsigned32 sync_tg_ptr;                                                       // TSTSPTR

//  unsigned32 falogd[PINS_PER_TPA][EV_VECTS_PER_LOGLOC/EV_VECTS_PER_LOGLOC];     // FALOGD - log data
//  unsigned32 falogp[PINS_PER_TPA];                                              // FALOGP - pointer to falogd
//  unsigned32 dwbclog[EV_DWBF_PER_TPA][EV_SIM_MAX_LOG_SIZE];			// DWBCLOG - log data
//  unsigned32 dwbflog[EV_DWBF_PER_TPA][EV_SIM_MAX_LOG_SIZE];			// DWBFLOG - log data
//  unsigned32 dwblogp[EV_DWBF_PER_TPA];                                          // DWBLOGP - pointer to DWBF logs

  unsigned32 cpm_apg_rec[PINS_PER_TPA/DNT_PINS_PER_PEC][EV_SIM_CPM_MAX_VECTORS/DNT_CPM_VECTS_PER_REG];         // CTCCON
  unsigned32 dpm_rec[EV_SIM_MAX_VECTORS/DNT_VECTS_PER_REG];                     // DPREC

  unsigned32 cpm_apg_ins[PINS_PER_TPA/DNT_PINS_PER_PEC][EV_SIM_CPM_MAX_VECTORS/APG_VECTS_PER_REG];          // APGINS

  unsigned32 dlog_ptr;                                                          // LGPTR

//  unsigned32 pf_dlog[PINS_PER_TPA/EV_DLOG_PER_LOGLOC][EV_SIM_MAX_LOG_SIZE];     // FAILPAT8,FAILPATD8
  unsigned32 f_dlog[PINS_PER_TPA/EV_DLOG_PER_LOGLOC][EV_SIM_MAX_LOG_SIZE];      // FAILS8,FAILSD8
  unsigned32 f16_dlog[PINS_PER_TPA/EV_DLOG16_PER_LOGLOC][EV_SIM_MAX_LOG_SIZE];  // FAILS16,FAILSD16
  unsigned32 p4_dlog[PINS_PER_TPA/EV_DLOG4_PER_LOGLOC][EV_SIM_MAX_LOG_SIZE];    // PLOG4,PLOGD4
  unsigned32 p16_dlog[PINS_PER_TPA/EV_DLOG16_PER_LOGLOC][EV_SIM_MAX_LOG_SIZE];  // PLOG16,PLOGD16

  unsigned32 sqcn_data[EV_SIM_MAX_VECTORS];                                     // SQCN - sequence table
  unsigned32 sqsa_data[EV_SIM_MAX_VECTORS];                                     // SQSA - sequence table
  unsigned32 sqso_data[EV_SIM_MAX_VECTORS];                                     // SQSO - sequence table

  unsigned32 sqcn_control[PINS_PER_TPA/DNT_PINS_PER_PEC][EV_SIM_MAX_VECTORS/DNT_VECTS_PER_REG];                // SQCN - control PATI
  unsigned32 sqsa_control[PINS_PER_TPA/DNT_PINS_PER_PEC][EV_SIM_MAX_VECTORS/DNT_VECTS_PER_REG];
  unsigned32 sqso_control[PINS_PER_TPA/DNT_PINS_PER_PEC][EV_SIM_MAX_VECTORS/DNT_VECTS_PER_REG];

  unsigned32 bibb_holding4[PINS_PER_TPA/DNT_PINS_PER_PATI];                     // BIBB holding registers
  unsigned32 bibb_holding16[PINS_PER_TPA/DNT_PINS_PER_PEC];                     // BIBB holding register - control
  unsigned32 tgr1[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                           // TGR1
  unsigned32 tgr2[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                           // TGR2
  unsigned32 tgr3[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                           // TGR3
  unsigned32 tgr4[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                           // TGR4
  unsigned32 tgr12ev[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                        // TGR12EV
  unsigned32 tgr34ev[PINS_PER_TPA][TOTAL_WAVEFORM_SETS];                        // TGR34EV
};


class simreg_class {
 
      private:
          static int prog_count;           			// a counter for destructor
          static unsigned32  *regaddr;				// register buffer pointer 
          static int32 regbufsize;				// the size of regaddr buffer
          static int32 tpa_mask;				// the tpa bit mask for this process 
          
          static boolean user_simulation;			// is this ART or a valid user
          static struct ev_sim_mem_t *tester_mem;		// tester memory entry point
	  static unsigned32  *regaddrcache;			// cache of regaddr array for SQA testing
	  static ev_sim_mem_t *testermemcache;			// cache of tester_mem array for SQA testing
	  static int32 lastcacheval;				// for feedback to user

      public:
          simreg_class();                            // initialize regaddr.
                                                     // malloc the spaces the size
                                                     // of regsim  
           
          void simreg_init();
          int32 write(int32 regtype, int32 offset, int32 data);
                                               // write data to the simulated
                                               // register buffer of the 
                                               // current tpa.
                                                           
            void mask_for_writing( 
                int32 regtype, 
                int32& data //IN OUT data
            )const;
            
            void mask_for_reading( 
                int32 regtype, 
                int32& data //IN OUT data
            )const; 

                                               
	  int32 setup_write(int32 regtype, int32 offset, int32 data);
					       // setup simulator registers for test
          int32 read(int32 regtype, int32 offset);   // read current tpa register
                                               // data.	 
          int proper_cleanup();			// proper cleanup method.
          struct ev_sim_mem_t *get_tester_mem() { return tester_mem; }

          ~simreg_class();                     // free all allocated spaces
};

extern simreg_class registerbuf;


#endif 
