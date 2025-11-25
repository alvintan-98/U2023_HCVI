/*   This source file is the property of LTX Corporation.
 *             Copyright 1985-1994, LTX Corporation
 *
 * 
 *   Event_seq_cd contains the function of the pacemaker which
 *   refer to generating and loading code for the event sequencer.
 *
 * Revision History:
 *
 *  12-04-02    son     Alignment project: removed TCOS-related codes
 *  04-11-02    phud    Fixed suspicious casts for the alignment project.
 *  06-27-94    bkd     Added (WORD) typecast to init_seq_code() in MAX_COUNT + 4
 *                          assignment to make the overflow/wraparound more apparent
 *                          and to avoid confusing GNU compiler.
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *                      Changed routines gen_con_loop, gen_con_end_hi and gen_con_end_lo
 *                          to static because they should not be used externally.
 *  09-27-91    FLB     Fixed code for non-debug version of macro Add_Und_Jump_Label
 *                          so that the macro performs it function without printout.
 *                          The entire macro definition was missing in this case.
 *  09-27-90    AMM     Added macro calls to conditionaly compile debug code for final 
 *                          configuration.  Added tc_dbg_macros.h to include list
 *  09-21-90    FLB     Changed access to data_space to handle changes made for
 *                          stored states.
 *  07-18-90    FLB     Added use of ES_CTR_MASK where its definition was previously
 *                          hard coded, and in routines add_jump_label_hi and 
 *                          add_jump_label_lo where it was omitted.
 *  07-17-90    FLB     Altered debug output for backatching labels to indicate the
 *                          address being used for the label.
 *                      Altered routines add_jump_label_hi and add_jump_label_lo
 *                          to use pm->r_es_ctr at the appropriate time rather than
 *                          using shadow_ptr->load_addr when calling macro
 *                          Add_Und_Jump_Label so that the correct address to be
 *                          patched will be saved.
 *                      Altered code which backpatches undefined jump addresses to
 *                          only write to pm->es_ram.data rather than assuming
 *                                  pm->es_ram.inst_29116   = NOOP;
 *                                  pm->es_ram.evi.event_inst = JUMP;
 *                          which is not true for conditional jump hi.
 *                      Altered sequence termination to setup the pm->es_ctr again
 *                          in case it has been altered to backpatch undefined jumps.
 *  07-03-90    FLB     Changed 'static UNDEF_LBL und_label[MAX_LOOP]' to
 *                          'static UNDEF_LBL *und_label_jmps' so that it would
 *                          be able to be allocated on the heap rather than at compile
 *                          time to help reduce the size of the TC executable.  It
 *                          original size of 4 is much too small.
 *                      Changed 'static COUNT m = 0' to 'static COUNT next_ujmp = 0'
 *                          to make it somewhat more mnemonic and to help find all
 *                          uses so that they can be changed to use the new pointer.
 *                      Added allocation of und_label_jmps data space to init_seq_code
 *                          so that the allocation would be made once during boot in
 *                          order to reduce the possibility of heap fragmentation which
 *                          may result from allocating it after a program has been 
 *                          loaded.
 *                      Added new definitions for MAX_UND_LBL_JMPS and 
 *                          Add_Und_Jump_Label(lbl, addr) to make future changes in
 *                          how jumps to undefined labels are stored easier.
 *                      Changed routines add_jump_label_hi and add_jump_label_lo to
 *                          use new macro Add_Und_Jump_Label.
 *                      Changed loop used to put addresses of labels undefined during
 *                          first pass into sequencer memory, to use new conditions
 *                          and pre-decrement such that it matches the new algorithm
 *                          used to place data in the array.  This loop is at the end
 *                          of routine pm_ld_seq.
 *                      Changed routine init_seq_code from returning VOID to returning
 *                          and LWORD status so that a memory allocation failure can
 *                          be indicated to the caller.
 *  04-02-90    FLB     Added initialization of es_begin_addr in routine init_seq_code
 *                          since this is where it is actually established.
 *  03-12-90    FLB     Changed routine init_code to init_seq_code and added arguments
 *                          since this is not an action packet routine, but a
 *                          routine called at powerup initialization time.
 *  02-26-90    FLB     Changed from including <ltx_std.h> to "include/ltx_std.h"
 *                          per latest standards.
 *                      Added include for head_util.h, pm_status_page.h and pm_data.h 
 *                          since they are now needed.
 *                      Deleted global objects start_addr, load_addr and id since they
 *                          are now available in the PM's data_space.
 *                      Changed objects loop_addr, loop_index, und_label and m 
 *                          to static since they are only used here.
 *                      Moved routines gen_clk_wait, gen_time_delay, gen_loop_start,
 *                          gen_end_loop, gen_con_loop_start, gen_con_end_lo,
 *                          gen_con_end_hi, add_jump_label_lo, add_jump_label_hi,
 *                          abs_jump_lo and abs_jump_hi from end of file to start and
 *                          changed them to static since they are only used here
 *                      Changed end_of_sequence from a BOOL in pm_ld_seq to a
 *                          static global so that it would be available to the various
 *                          code generation routines.
 *                      Added static globals shadow_ptr, seq_gen_status and labels
 *                          to help with the controlling of sequencer code generation.
 *                      Created the definition of macro If_OK_To_Inc_Load_Addr_By(n) 
 *                          so that all the code generators could check the load_addr
 *                          before continuing.  Previously the load_addr was just
 *                          incremented until the end_of_sequence was reached at which
 *                          time the load_addr was checked.  The problem is that this
 *                          will cause the on-board addressing logic to roll arround
 *                          to zero and clobber the subroutines which have been placed
 *                          there.  In the 'muxed' environment either this or the
 *                          clobbering of another heads timeline will result.
 *                      Changed all routines
 *                          to use the new globals cur_pm_ptr and cur_pm_data_ptr 
 *                          rather than the globals image_ptr, reg_ptr, gate_stat, 
 *                          pm_data, pm_listen, start_addr, load_addr and id
 *                          which were deleted in support of multiple heads.
 *                      Added use of new definitions ALL_BDS, EVENT_BD and COUNTER_BD
 *                          where appropriate to clarify the code.
 *                      Added definition of macro Is_Valid_Label since this is 
 *                          checked in many places.
 *                      Added definition of macro Seq_Gen_Error to help make
 *                          the code generator easier to abort.
 *                      Added definition of macro Is_Valid_Label since this is 
 *                          checked in many places.
 */

#include  <stdio.h>
#include "include/ltx_std.h"
#include "include/tc_dbg_macros.h"
#include "include/head_util.h"
#include "include/tc_gbl.h"
#include "include/tc_tm_ss.h"
#include "include/pm_defs.h"
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/event_seq.h" 
#include "include/status.h"
#include "include/pm_sts.h"
#include "include/pm_macros.h"
#include "include/tc_sts.h"

#include "include/pm_global_data.ph"
#include "include/tc_setdbg.ph"
#include "include/tc_mm.h" 
#include "include/event_seq_lib.ph"
#include "include/event_seq_cd.ph"
#include "include/tc_pr.h"
#include "include/align.hxx"

/* #if defined( SUN_TCOS ) */
#include "include/tc_delay.ph"
/* #endif */
extern BOOL using_sim;

/* The cadence programmer is allowed to start from label 2.
 * Label 1 is reserved for the beginning of the timeline.
 */
#define Is_Valid_Label(ln)  (((ln) > 1) && ((ln) <= MAX_LABEL))

/*  Seq_Gen_Error(e) is used to flag all errors which may occur while loading the
 *  timeline into the event sequencer.  It merely sets the two globals for use by
 *  the pm_ld_seq routine.  It is expected that pm_ld_seq will call gen_fault, etc
 *  as required by the situation.
 */
#define Seq_Gen_Error(e)    seq_gen_status  = e; \
                            end_of_sequence = YES

/*  If_OK_Inc_Load_Addr_By(n) is used by all the code generators to ensure that
 *  the load_addr will not overflow its set boundary before they load code into the
 *  event sequencer's memory.  Previously the load_addr was just incremented until 
 *  the end_of_sequence was reached at which time the load_addr was checked.  The 
 *  problem is that this will cause the on-board addressing logic to roll arround
 *  to zero and clobber the subroutines which have been placed there.  
 *  In the 'muxed' environment either this or the clobbering of another heads timeline 
 *  will result.
 *  This macro is only to be used by the code generators since it is legal for the
 *  sequence loader to load the last_addr with the end-of-timeline.
 *  NOTE that the macro ends with an open 'else' clause to be used to embody the
 *  logic of the code gerenation routine using it.
 */
#define If_OK_To_Inc_Load_Addr_By(n) \
                            shadow_ptr->load_addr += (n); \
                            if (shadow_ptr->load_addr >= shadow_ptr->last_addr) \
                                { \
                                Seq_Gen_Error(PM_SEQ_OUT_OF_MEM); \
                                } \
                            else
/* Space is allocated such that every location in event sequencer ram may
 * contain such a jump thereby guaranteeing enough space to hold all that are
 * possible.  This is just 2k so that only 8k bytes are being allocated.
 * If this becomes a problem, then half that will probably still be plenty.
 */
#define MAX_UND_LBL_JMPS    ES_RAM_SIZE
                                
/* Add_Und_Jump_Label(lbl, addr) is used to add an entry into the set of jumps
 * to undefined labels such that the array bounds are checked and all routines
 * which do this will use the correct sequence of index increment and bounds checking.
 */

#ifdef  DEBUG

#define Add_Und_Jump_Label(lbl, addr) \
        if (next_ujmp >= MAX_UND_LBL_JMPS) \
            { \
            Seq_Gen_Error(PM_EXCESS_UND_JMPS); \
        }else{ \
            if (DBG_PM_TIMELINES) \
                { \
                pr (P_LOG,"                      (undef %2d, jmp_addr 0x%04x)\n", \
                            next_ujmp, addr); \
                } \
            und_label_jmps[next_ujmp].label_no = (WORD)lbl; \
            und_label_jmps[next_ujmp].jmp_addr = addr; \
            next_ujmp++; \
            }
#else

#define Add_Und_Jump_Label(lbl, addr) \
        if (next_ujmp >= MAX_UND_LBL_JMPS) \
            { \
            Seq_Gen_Error(PM_EXCESS_UND_JMPS); \
        }else{ \
            und_label_jmps[next_ujmp].label_no = (WORD)lbl; \
            und_label_jmps[next_ujmp].jmp_addr = addr; \
            next_ujmp++; \
            }
#endif


typedef struct
    {
    WORD jmp_addr;
    WORD label_no;
    } UNDEF_LBL;

/* The following 7 globals are valid only while a timeline is being loaded.
 */
static COUNT       loop_index          = {0};  
static WORD        loop_addr[MAX_LOOP] = {0};
static UNDEF_LBL  *und_label_jmps      = NULL; /* This array is filled by add_jump_label
                                                    if label is undefined-yur*/ 
static COUNT       next_ujmp           = 0;    /* This is the index to und_label_jmps */

static LWORD           seq_gen_status  = STS_OK;
static BOOL            end_of_sequence = NO;
static PM_SHADOW_TYPE *shadow_ptr      = NULL;
static LWORD          *labels          = NULL;

/* The following array is a read-only constant used to index the 29116 registers more
 * easily.
 */
static WORD ram_no[] = {0xF800,0x7800,0xB800,0x3800};

/*************************************************************************************/
static LCOUNT gen_nested_loop (LCOUNT delay);
static LCOUNT gen_code (WORD delay);
static VOID gen_noop (WORD event);
static VOID gen_clk_wait (WORD line_no);
static VOID add_jump_label_hi (LWORD label, WORD clock);
static VOID add_jump_label_lo (LWORD label, WORD clock);
static VOID abs_jump_hi (LWORD addr, WORD clock);
static VOID abs_jump_lo (LWORD addr, WORD clock);
static VOID gen_time_delay (LWORD time_delay);
static VOID gen_loop_start (WORD loop_count);
static VOID gen_end_loop (VOID);
static VOID gen_con_loop (VOID);
static VOID gen_con_end_hi (WORD clock);
static VOID gen_con_end_lo (WORD clock);
/*************************************************************************************/
                              

/*-h- static LCOUNT gen_nested_loop (delay)
 *       LCOUNT delay; - time to delay before generating next event
 *                                                         
 *  This routine generates the code for delays greater than 65535.
 *  It makes use of a second ram location in the 29116 to keep track
 *  of outer loop count. It returns the remaining time delay which 
 *  is the remainder of modulus 65535.
 */
static LCOUNT gen_nested_loop (LCOUNT delay)
    {
    FAST PM_STRING         *pm         = cur_pm_ptr;

#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    GEN_NESTED_LOOP : delay %ld\n", delay);
#endif

    If_OK_To_Inc_Load_Addr_By(2)
        {
/* compute loop counter and remaining time delay
 */  
        pm->es_ram.data           = ~(WORD)(delay / MAX_COUNT);
        pm->es_ram.inst_29116     = LOAD_RAM | RAM1;
        pm->es_ram.evi.event_inst = CONTINUE;   

        pm->es_ram.data           = DELAY_SUB_ADDR;
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = JSB;

        return (delay % MAX_COUNT);
        }
    return (0); /* if not ok to inc then fall to here and cause exit */
    }


/*-h- static LCOUNT gen_code (delay)
 *       LCOUNT delay; - time to delay before generating next event
 *
 *  This routine is called when it is necessary to delay (jump 
 *  to a delay loop) before generating another event
 */                                                          
static LCOUNT gen_code (WORD delay)
    {
    FAST PM_STRING         *pm         = cur_pm_ptr;

#ifdef  DEBUG
    if (DBG_PM_TIMELINES) 
        pr (P_LOG,"    GEN_CODE        : delay %d\n", delay);
#endif

    If_OK_To_Inc_Load_Addr_By(2)
        {
        pm->es_ram.data           = ~delay;  /* complement number */
        pm->es_ram.inst_29116     = LOAD_RAM; 
        pm->es_ram.evi.event_inst = CONTINUE;

        pm->es_ram.data           = ((delay - 1) % 2) ? ODD_ADDR : EVEN_ADDR;         
        pm->es_ram.inst_29116     = INC_RAM;
        pm->es_ram.evi.event_inst = JSB;   
        }
    return (0);
    }


/*-h- static VOID gen_noop (event)
 *       WORD event; - event number to be placed on bus
 *
 * This routine is called when both the 29116 and the 2910 don't
 * have anything special to do.  It also is used for putting events
 * onto the bus.
 */
static VOID gen_noop (WORD event)
    {
    FAST PM_STRING         *pm         = cur_pm_ptr;

#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    GEN_NOOP        : event %d\n", event);
#endif

    If_OK_To_Inc_Load_Addr_By(1)
        {
        pm->es_ram.data            = 0;
        pm->es_ram.inst_29116      = NOOP;
        pm->es_ram.evi.event_inst  = (event << 8) | CONTINUE;
        }
    }


/*-h- static VOID gen_clk_wait (line_no)
 *       WORD line_no; - which line number to wait for
 *
 *   This will generate the correct code for a 'wait for pm line'
 *   (to be high?).
 */        
static VOID gen_clk_wait (WORD line_no)
    {
    FAST    WORD        addr_counter;
    FAST    PM_STRING     *pm          = cur_pm_ptr;
    static WORD        condition[] = {0, CLK_1, CLK_2, CLK_3, CLK_4};     

#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    GEN_CLK_WAIT    : line_no %d\n", line_no);
#endif

    If_OK_To_Inc_Load_Addr_By(2)
        {
        addr_counter = (pm->r_es_ctr & ES_CTR_MASK);

        pm->es_ram.data           = addr_counter + 2;
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = CJUMP | condition[line_no];    

        pm->es_ram.data           = addr_counter;
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = JUMP;
        }
    }         


/*-h- static VOID add_jump_label_hi (label, clock)
 *       LWORD label; 
 *       WORD  clock;
 *
 *  This routine generates code for the jump to the specified label, if the specified
 *  clock is high.  If clock number is 0; unconditional jump to the label.  
 *  The address of this label is stored in the labels array during the LABEL_ADD 
 *  procedure.  If this routine is called before the label was defined by LABEL_ADD, 
 *  the address of the jump and label number are memorized in the array und_label_jmps.
 */ 
static VOID add_jump_label_hi (LWORD label, WORD clock)
    { 
    FAST    PM_STRING     *pm          = cur_pm_ptr;
    static WORD        condition[] = {CC_PASS, CLK_1, CLK_2, CLK_3, CLK_4};     

#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    JUMP_LABEL_HI   : label-1 %2ld, clock %1d\n", label, clock);
#endif
    
    If_OK_To_Inc_Load_Addr_By(2)
        {
        if (! labels[label] )  
            {               /* label is not yet defined */
            Add_Und_Jump_Label(label, (pm->r_es_ctr & ES_CTR_MASK));
            } 
        pm->es_ram.data           = (WORD)(labels[label]);
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = CJUMP | condition[clock];     

/* Empty instruction - just for consistency with add_jump_label_lo
 */
        pm->es_ram.data           = 0;
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = CONTINUE;
        }
    } 


/*-h- static VOID add_jump_label_lo (label, clock)
 *       LWORD label; 
 *       WORD  clock;
 *
 *  This routine generates code for the jump to the specified label, if the specified
 *  clock is low.If clock number is 0; unconditional jump to the label.  The address of 
 *  this label was memorized in the array during the LABEL_ADD procedure.  If this
 *  routine is called before the label was defined by LABEL_ADD, the address of the 
 *  jump and label number are memorized in the array und_label_jmps.
 */ 
static VOID add_jump_label_lo (LWORD label, WORD clock)
    { 
    FAST    PM_STRING     *pm          = cur_pm_ptr;
    static WORD        condition[] = {CC_FAIL, CLK_1, CLK_2, CLK_3, CLK_4};     

#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    JUMP_LABEL_LO   : label-1 %2ld, clock %1d\n", label, clock);
#endif
    
    If_OK_To_Inc_Load_Addr_By(2)
        {
                /* If clock line is high jump over  */ 

        pm->es_ram.data           = shadow_ptr->load_addr;
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = CJUMP | condition[clock];    
  
                /* Else perform jump */

        if (! labels[label] )  
            {               /* label is not yet defined */
            Add_Und_Jump_Label(label, (pm->r_es_ctr & ES_CTR_MASK));
            } 
        pm->es_ram.data           = (WORD)(labels[label]);
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = JUMP ;
        }
    } 


/*-h- static VOID abs_jump_hi (addr, clock)
 *       LWORD  addr; 
 *       WORD   clock;
 *
 *  This routine generates code for the jump to the specified location of the
 *  sequencer RAM(if the srecified clock is high) usually this location is 
 *  an address in another timeline.  
 *  If clock number is zero, jump becomes unconditional.
 */ 
static VOID abs_jump_hi (LWORD addr, WORD clock)
    { 
    FAST    PM_STRING     *pm          = cur_pm_ptr;
    static WORD        condition[] = {CC_PASS, CLK_1, CLK_2, CLK_3, CLK_4};     

#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    ABS_JUMP_HI     : addr 0x%04lx, clock %1d\n", addr, clock);
#endif
    
    If_OK_To_Inc_Load_Addr_By(2)
        {
        pm->es_ram.data           = (WORD)addr;
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = CJUMP | condition[clock];     

/* Empty instruction - just for consistency with add_jump_label_lo
 */
        pm->es_ram.data           = 0;
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = CONTINUE;
        }
    } 


/*-h- static VOID abs_jump_lo (addr, clock)
 *       LWORD addr; 
 *       WORD  clock;
 *
 *  This routine generates code for the jump to the specified location of the
 *  sequencer RAM (if the specified clock is low) usually this location is 
 *  an address in another timeline.
 *  If clock number is zero, jump becomes unconditional.
 */ 
static VOID abs_jump_lo (LWORD addr, WORD clock)
    { 
    FAST    PM_STRING     *pm          = cur_pm_ptr;
    static WORD        condition[] = {CC_FAIL, CLK_1, CLK_2, CLK_3, CLK_4};     
     
#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    ABS_JUMP_LO     : addr 0x%04lx, clock %1d\n", addr, clock);
#endif
    
    If_OK_To_Inc_Load_Addr_By(2)
        {
                /* If clock line is high jump over  */ 

        pm->es_ram.data           = shadow_ptr->load_addr;
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = CJUMP | condition[clock];    
  
                /* Else perform jump */

        pm->es_ram.data           = (WORD)addr;
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = JUMP ;
        }
    } 


/*-h- static VOID gen_time_delay (time_delay)
 *       LWORD time_delay; 
 *
 *  This module generates the code for the necessary  delay
 *  between event generation.
 */
static VOID gen_time_delay (LWORD time_delay)
    {
#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    ...GEN_TIME_DELAY  : time_delay %ld\n", time_delay);
#endif

    while (time_delay)
        {   
        if (time_delay > 1)
            { 
            if (time_delay > MAX_COUNT)
                time_delay = gen_nested_loop (time_delay);
            else  
                time_delay = gen_code ((WORD)time_delay);
            }
        else                
            {
            gen_noop (0);
            time_delay -= 1;
            }
        } 

#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    ...end GEN_TIME_DELAY\n");
#endif
    }


/*-h- static VOID gen_loop_start (loop_count)
 *       LCOUNT loop_count; - number of timer to loop
 *
 *  This routine is called when it a loop is introduced into 
 *  a timeline block
 */                                                          
static VOID gen_loop_start (WORD loop_count)
    {
    FAST    PM_STRING     *pm          = cur_pm_ptr;

#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    GEN_LOOP_START  : %d loop_count %d\n", loop_index+1, loop_count);
#endif
 
    If_OK_To_Inc_Load_Addr_By(1)
        {
        loop_index++;

/* generate code to load loop count into ram
 * Start at top of ram (location 31) and work backwards
 */
        pm->es_ram.data           = ~loop_count;
        pm->es_ram.inst_29116     = LOAD_RAM | ram_no[loop_index]; 
        pm->es_ram.evi.event_inst = CONTINUE;

/* Store addr of loop beginning and increment nested loop counter
 */
        loop_addr[loop_index] = shadow_ptr->load_addr;  
        }
    }


/*-h- static VOID gen_end_loop ()
 *
 * This routine is called to terminate a loop inside a timeline.
 * It is a traditional decrement and branch.
 */
static VOID gen_end_loop (VOID)
    {
    FAST    PM_STRING     *pm          = cur_pm_ptr;

#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    GEN_END_LOOP    : %d\n", loop_index);
#endif
                                         
    If_OK_To_Inc_Load_Addr_By(2)
        {
/* If loop count zero jump over return to top of loop
 */
        pm->es_ram.data           = shadow_ptr->load_addr;
        pm->es_ram.inst_29116     = INC_RAM | ram_no[loop_index];
        pm->es_ram.evi.event_inst = CJUMP | ZERO_29116;

/* Else perform loop one more time
 */
        pm->es_ram.data           = loop_addr[loop_index];
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = JUMP ;

        loop_index--;
        }
    }


/*-h- static VOID gen_con_loop ()
 *
 *  This routine is called when it a clock line conditional
 *  loop is introduced into a timeline block. It generates
 *  an UNNECESSAY noop to keep all loop starts at 1 micro-
 *  second long.
 */                                                          
static VOID gen_con_loop (VOID)
    {
    FAST    PM_STRING     *pm          = cur_pm_ptr;

#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    GEN_CON_LOOP    : %d\n", loop_index+1);
#endif
 
    If_OK_To_Inc_Load_Addr_By(1)
        {
/* Store addr of loop beginning and increment nested loop counter
 */
        loop_index++;
        loop_addr[loop_index] = shadow_ptr->load_addr;  

        pm->es_ram.data            = 0;
        pm->es_ram.inst_29116      = NOOP;
        pm->es_ram.evi.event_inst  = CONTINUE;                     
        }
    }


/*-h- static VOID gen_con_end_hi (clock)
 *       WORD clock; - on which clock line to stop looping
 *
 * This routine is called to terminate a loop inside a timeline, when specified
 * clock becomes high.
 * It is a traditional conditional test and branch.  If clock number
 * is zero, branch becomes unconditional.
 */
static VOID gen_con_end_hi (WORD clock)
    {
    FAST    PM_STRING     *pm          = cur_pm_ptr;
    static WORD        condition[] = {CC_FAIL, CLK_1, CLK_2, CLK_3, CLK_4};     
      
#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    GEN_CON_END_HI  : %d, clock %d\n", loop_index, clock);
#endif
    
    If_OK_To_Inc_Load_Addr_By(2)
        {
/* If clock line high jump over  */ 

        pm->es_ram.data           = shadow_ptr->load_addr;
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = CJUMP | condition[clock];    
  
/* Else perform loop one more time
 */
        pm->es_ram.data           = loop_addr[loop_index];
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = JUMP ;

        loop_index--;
        }
    }


/*-h- static VOID gen_con_end_lo (clock)
 *       WORD clock; - on which clock line to stop looping
 *
 * This routine is called to terminate a loop inside a timeline,when specified clock
 * becomes low.
 * It is a traditional conditional test and branch.If clock number
 * is zero,branch becomes unconditional.
 */
static VOID gen_con_end_lo (WORD clock)
    {
    FAST    PM_STRING     *pm          = cur_pm_ptr;
    static WORD        condition[] = {CC_PASS, CLK_1, CLK_2, CLK_3, CLK_4};     

#ifdef  DEBUG
    if (DBG_PM_TIMELINES)
        pr (P_LOG,"    GEN_CON_END_LO  : %d, clock %d\n", loop_index, clock);
#endif

    If_OK_To_Inc_Load_Addr_By(2)
        {
/* If clock line high ,return to the top of loop else terminate loop 
 */
        pm->es_ram.data           = loop_addr[loop_index];
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = CJUMP | condition[clock];    
  
/* Empty instruction - just for consistency with gen_con_end_hi
 */
        pm->es_ram.data           = 0;
        pm->es_ram.inst_29116     = NOOP;
        pm->es_ram.evi.event_inst = CONTINUE;

        loop_index--;  
        }
    }


/*************************************************************************************/


/*-h- LWORD init_seq_code(pm, data_ptr)
 *
 *      FAST PM_STRING             *pm;
 *      FAST PM_DATA_SPACE_TYPE *data_ptr;
 *
 * This routine initializes the event sequence ram with the delay 
 * loop (odd or even) and the stop code at zero.
 */
LWORD init_seq_code (PM_STRING *pm, PM_DATA_SPACE_TYPE *data_ptr)
    {                              
    FAST WORD               zero    = {0};
         LWORD              status  = STS_OK;
                         
#ifdef  DEBUG_ON
    if (debug_pm)
        pr (P_LOG,"  PM: init_code...\n");  
#endif

/* allocate scratch space for timeline jumps to undefined labels.
 */
    if (und_label_jmps == NULL)
        {
        und_label_jmps = (UNDEF_LBL *)tcalloc(sizeof(UNDEF_LBL), MAX_UND_LBL_JMPS);
        if (und_label_jmps == NULL)
            {
            status = TC_OUT_OF_MEMORY ;
            }
        }

/* set up rams and event sequencer for loading process
 *       1) stop event generator
 *       2) set run to off                              
 *       3) enable counter and have it increment only
 *          after memory 3 is addressed
 */                                            
    pm->event_status[ALL_BDS] = DISABLE_ALU; 

/* set counter to zero and then load memory 
 */
    pm->es_ctr  = zero;
                         
    pm->es_ram.data            = zero;
    pm->es_ram.inst_29116      = NOOP;
    pm->es_ram.evi.event_inst  = JUMP_ZERO;


/*    time delay loop
*/
    pm->es_ram.data           = zero;
    pm->es_ram.inst_29116     = INC_RAM;
    pm->es_ram.evi.event_inst = RETURN | ZERO_29116;    

    pm->es_ram.data           = ODD_ADDR;
    pm->es_ram.inst_29116     = INC_RAM;
    pm->es_ram.evi.event_inst = JUMP;

/* code for nested loop (used when delay exceeds 65535)
 */        
    /*
    ** Since MAX_COUNT = 0xFFFF and this is a WORD assignment, MAX_COUNT + 4 will
    ** overflow and wrap around to equal 3.  This apparently seems to be what
    ** is intended.
    */
    pm->es_ram.data           = (WORD)(MAX_COUNT + 4);
    pm->es_ram.inst_29116     = LOAD_RAM; 
    pm->es_ram.evi.event_inst = CONTINUE;

    pm->es_ram.data           = ODD_ADDR;         
    pm->es_ram.inst_29116     = INC_RAM;
    pm->es_ram.evi.event_inst = JSB;   
    
    pm->es_ram.data           = 0;
    pm->es_ram.inst_29116     = INC_RAM | RAM1;
    pm->es_ram.evi.event_inst = RETURN | ZERO_29116;    

    pm->es_ram.data           = DELAY_SUB_ADDR;
    pm->es_ram.inst_29116     = NOOP;
    pm->es_ram.evi.event_inst = JUMP;

/*????????????????????????????????????????????????????????????????????????????*/

/*  generate initial jump instructions (s/w fix for h/w)
 *  Set up counter to start location.
 */                                        
    es_begin_addr = data_ptr->timeline_mem_start = (pm->r_es_ctr & ES_CTR_MASK);

    pm->es_ram.data            = data_ptr->timeline_mem_start + 1;
    pm->es_ram.inst_29116      = NOOP;
    pm->es_ram.evi.event_inst  = JUMP;                   

/* The below data word is loaded each time a sequence is
 * run in seq_start with the start address of the sequence
 * to be run.  This accommodates multiple sequence runs. It is
 * initialized to the first free address -- the first load address.
 */

    pm->es_ram.data            = data_ptr->timeline_mem_start + 2;
    pm->es_ram.inst_29116      = NOOP;
    pm->es_ram.evi.event_inst  = JUMP;


    data_ptr->timeline_mem_start += 2;
    data_ptr->timeline_mem_end    = ES_RAM_SIZE;

#ifdef  DEBUG_ON
    if (debug_pm)
        pr (P_LOG, "  PM: ... exiting init_code, mem_start = 0x%08x, mem_end = 0x%08x, sts = 0x%08lx\n", 
                        data_ptr->timeline_mem_start, data_ptr->timeline_mem_end, status);
#endif

    return (status);
    }


/*-h- LWORD pm_ld_seq ()
**    
** Pm_ld_seq translates the sequence array passed to it into executable
** code and then downloads this code into the event sequencer RAM.  It returns
** id in the form of array of RAM addresses.  This array includes the beginning
** of the timeline address(element 1) and addresses of all labels.  Each label's address
** is always located in array element with number which corresponds to label's number,
** i.e. address of label 4 is always located in array[4].  Label 1 is reserved for
** the beginning of the timeline.  Timeline can then be started from any
** of these addresses. 
**   The instructions which are created by timeline bifs look in the TC timeline
**   array as follows.
**   11,01 and 00 combinations of the bits 31,30 are described in the manual.
**   10 combination of these bits is described in the table.
**
**   B I T S                            29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 10 9 8 7 6 5 4 3 2 1 0
**    
**   B I F S   
**              
**   add_clock_wait                     0  1  0  0  0  0  0  0  0  0  ...... clock to wait for .....................
**
**   add_loop                           1  0  0  0  0  0  0  0  0  0  .......loop count.............................
**
**   add_end_loop                       1  1  0  0  0  0  0  0  0  0  0  0  0  0  0  0  0  0  0  0 0 0 0 0 0 0 0 0 0
**                                                                                                                   
**   add_label(tl,label_no)             0  0  1  0  0  0  0  0  0  0  .........label number.........................
**
**   add_jump_label_lo(tl,label#,clk#)  0  1  1  0  0  0  c l k #  0  .........label number.........................
**
**   add_jump_label_hi(tl,label#,clk#)  0  1  1  0  0  0  c l k #  1  .........label number.........................
**
**   add_jump_id_lo(tl,abs addr,clk#)   0  1  1  1  0  0  c l k #  0  ........abs address...........................
**
**   add_jump_id_hi(tl,abs addr,clk#)   0  1  1  1  0  0  c l k #  1  ........abs address...........................
**
**   add_clock_loop(tl)                 1  0  1  0  0  0  0  0  0  0  0  0  0  0  0  0  0  0  0  0 0 0 0 0 0 0 0 0 0
**
**   add_end_loop_clock_lo(tl,clk#)     1  1  1  0  0  0  0  0  0  0  ...............clk #..........................
**
**   add_end_loop_clock_hi(tl,clk#)     1  1  1  0  0  0  0  0  0  1  ...............clk #..........................
**
*/
LWORD pm_ld_seq (VOID)
    {                      
    FAST PM_STRING         *pm         = cur_pm_ptr;
    FAST LWORD          *data_addr;
    FAST LWORD           entry_type;
    FAST LWORD           entry;
         WORD            clk_entry;
         BOOL            return_id; 
         BOOL            ans_type;
         LWORD           other_type; 
         COUNT           i;     

    Announce_PM_OP("pm_ld_seq");

/* Initialize all globals before starting sequencer loading
 */
    shadow_ptr      = cur_pm_data_ptr->shadow_ptr;
    seq_gen_status  = STS_OK;
    end_of_sequence = NO;    
    labels          = &(cur_pm_data_ptr->readback_ptr->data.label_id[0]);

/* Initialize index to und_label_jmps array 
 */
    next_ujmp = 0;

/* Initialize loop variables
 */
    loop_index = -1;
    /* #ifdef SUN_TCOS */
    if( !using_sim )
        {
    data_addr = (CAST_OK LWORD *)alignGetPtr( pm_apk_ptr ); /* pop off addr of timeline*/
    pm_apk_ptr += sizeof(LWORD *);
    return_id = alignGetLong( pm_apk_ptr );  /* return id is needed ? */
    pm_apk_ptr += sizeof(LWORD);
    ans_type  = alignGetLong( pm_apk_ptr );  /* ans_type is "true" if return id is an array 
                                                       and "false" if return id is an integer */
        }
    /* #else */
    else
        {
    data_addr = (LWORD *)(*((void* *)pm_apk_ptr)); /* pop off addr of timeline*/
    pm_apk_ptr += sizeof(LWORD *);
    return_id = *((BOOL *)pm_apk_ptr);  /* return id is needed ? */
    pm_apk_ptr += sizeof(LWORD);
    ans_type  = *((BOOL *)pm_apk_ptr);  /* ans_type is "true" if return id is an array 
                                           and "false" if return id is an integer */
        }
    /* #endif */
    pm_apk_ptr += sizeof(LWORD);

#ifdef  DEBUG_ON
    if (DBG_PM_TIMELINES)
        {
        pr (P_LOG," --> Loading timeline!\n");
        pr (P_LOG,"    timeline addr   : 0x%08lx\n", (LWORD)data_addr);
        pr (P_LOG,"    return_id       : 0x%04x\n", return_id);
        pr (P_LOG,"    ans_type        : 0x%04x\n", ans_type);
        }
#endif
                                   
/* Check to see if sequencer is already running
 */
    if (pm->r_status & RUNNING)
       return (PM_RUNNING);
 
/* set up rams and event sequencer for loading process
 *       1) stop event generator
 *       2) set run to off                              
 *       3) enable counter and set it to increment only
 *          after memory 3 is addressed
 */                                        
    pm->event_status[ALL_BDS]  
            = shadow_ptr->cur_state.pm_image.event_status[ALL_BDS]
                       = DISABLE_ALU;

/* If return id requested then load is an add on
 * to the present contents of the sequencer (multiple sequences).
 * If not, then load at top (start_addr) overwriting
 * present contents possibly invalidating other sequences.
 * Because of this any loaded sequence becomes illegal to run. 
 */ 
    if (!return_id)
        shadow_ptr->load_addr = shadow_ptr->start_addr;                      

    pm->es_ctr = shadow_ptr->load_addr; 

#ifdef  DEBUG_ON
    if (DBG_PM_TIMELINES)
        {
        pr (P_LOG,"    start_addr      : 0x%04x\n", shadow_ptr->start_addr);
        pr (P_LOG,"    pm->es_ctr      : 0x%04x\n", shadow_ptr->load_addr) ;
        pr (P_LOG,"    last_addr       : 0x%04x\n", shadow_ptr->last_addr) ;
        }
#endif

/* clear label array 
 */
    for (i = 0; i < MAX_LABEL; i++)
        alignAssignLong( &labels[i], 0 );

/* setup size of readback data for returning the labels 
 */
    cur_pm_data_ptr->readback_ptr->size = sizeof (LWORD) * MAX_LABEL;

/* setup first label as the timeline's starting point.
 */
    alignAssignLong( &labels[0], (LWORD)(shadow_ptr->load_addr) );


#ifdef  DEBUG_ON
    if (DBG_PM_TIMELINES)
        {
        pr (P_LOG,"    readback size   : %6ld\n", cur_pm_data_ptr->readback_ptr->size);
        pr (P_LOG,"    labels[0]       : 0x%04lx\n", alignGetLong( &labels[0]) );

        pr (P_LOG,"    --- start of sequence switch-case statement ---\n") ;
        }
#endif

/*  generate code until end of record encountered 
 */                
    while (!end_of_sequence)
        {           
        entry_type   =  alignGetLong( data_addr )   & ~TIME_DATA;
        entry        =  alignGetLong( data_addr++ ) & TIME_DATA;
        switch (entry_type)
            {
            case OTHER:             
                other_type = entry & ~(DATA | CLK_NO); /*yur*/ 
                clk_entry  = (WORD)((entry & CLK_NO) >> 21);
                entry     &= DATA;

                switch (other_type)
                    {  
                    case LABEL_ADD : 
#ifdef  DEBUG_ON
                        if (debug_pm)
                            {
                            pr (P_LOG,"    LABEL_ADD       : labels[%ld] = 0x%04x\n", 
                                                    entry-1, shadow_ptr->load_addr);
                            }
#endif
                        if (Is_Valid_Label(entry))
                            {
                            alignAssignLong( &labels[entry-1], shadow_ptr->load_addr );
                            } 
                        else
                            {
                            Seq_Gen_Error(PM_BAD_LABEL_NO);
                            }
                        break;

                    case CLOCK_WAIT:
                        if ((entry != 0) && (entry <= PMLINE_4))
                            gen_clk_wait ((WORD)entry);
                        else
                            {
                            Seq_Gen_Error(PM_SEQ_ILL_CLK);  
                            }
                        break; 

                    case (LABEL_JUMP | CLK_LO):                        /*yur*/
                        if (Is_Valid_Label(entry))
                            { 
                            if (clk_entry <= PMLINE_4)
                                add_jump_label_lo(entry-1, clk_entry); 
                            else
                                {
                                Seq_Gen_Error(PM_ILL_CLK_JMP);
                                }
                            }
                        else 
                            {
                            Seq_Gen_Error(PM_BAD_LABEL_NO);
                            }
                        break;     

                    case (LABEL_JUMP | CLK_HI):                        /*yur*/
                        if (Is_Valid_Label(entry))
                            {  
                            if (clk_entry <= PMLINE_4)
                                add_jump_label_hi(entry-1, clk_entry); 
                            else
                                {
                                Seq_Gen_Error(PM_ILL_CLK_JMP);
                                }
                            }
                        else 
                            {
                            Seq_Gen_Error(PM_BAD_LABEL_NO);
                            }
                        break; 


                    case (ABS_JUMP | CLK_LO):                          /*yur*/
                        if (entry < ES_RAM_SIZE)
                            {
                            if (clk_entry <= PMLINE_4)
                                abs_jump_lo (entry,clk_entry);
                            else
                                {
                                Seq_Gen_Error(PM_ILL_CLK_JMP);  
                                }
                            }
                        else
                            {
                            Seq_Gen_Error(PM_BAD_ABS_JMP); 
                            }
                        break;
   
                    case (ABS_JUMP | CLK_HI):                          /*yur*/
                        if (entry < ES_RAM_SIZE) 
                            {
                            if (clk_entry <= PMLINE_4)
                                abs_jump_hi (entry,clk_entry); 
                            else
                                {
                                Seq_Gen_Error(PM_ILL_CLK_JMP);
                                }
                            }
                        else
                            {
                            Seq_Gen_Error(PM_BAD_ABS_JMP);
                            }
                        break;
                    
                    case LOOP_START:
                        if (loop_index < MAX_LOOP) 
                            {
                            if ((entry != 0) && (entry  <= MAX_COUNT))
                                gen_loop_start ((WORD)entry);  
                            else
                                {
                                Seq_Gen_Error(PM_ILL_LOOP_CNT);
                                }
                            }
                        else
                            {
                            Seq_Gen_Error(PM_ILL_NESTING_CNT);
                            }
                        break;

                     case LOOP_END:
                        if (loop_index >= 0)
                             gen_end_loop ();
                        else
                            {
                            Seq_Gen_Error(PM_ILL_LOOP_END);
                            }
                        break;

                    case CON_LOOP_START:
                        if (loop_index < MAX_LOOP) 
                            gen_con_loop ();  
                        else
                            {
                            Seq_Gen_Error(PM_ILL_NESTING_CNT);
                            }
                        break;
                      
                    case (CON_LOOP_END | CLK_LO):
                        if (loop_index >= 0)
                            {                
                            if (entry <= PMLINE_4)
                                gen_con_end_lo ((WORD)entry);  
                            else
                                {
                                Seq_Gen_Error(PM_ILL_CON_LOOP);
                                }
                            }
                        else
                            {
                            Seq_Gen_Error(PM_ILL_CON_LOOP_END);
                            }
                        break;

                    case (CON_LOOP_END | CLK_HI):
                        if (loop_index >= 0)
                            {                
                            if (entry <= PMLINE_4)
                                gen_con_end_hi ((WORD)entry);  
                            else
                                {
                                Seq_Gen_Error(PM_ILL_CON_LOOP);
                                }
                            }
                        else
                            {
                            Seq_Gen_Error(PM_ILL_CON_LOOP_END);
                            }
                        break;
                    }
                break;

            case EOR: 

#ifdef  DEBUG_ON
                if (debug_pm)
                    pr (P_LOG,"    EOR            :   %ld\n", entry); 
#endif
                if (entry)
                    {
                    Seq_Gen_Error(PM_SEQ_BAD_ARG);
                    }
                else 
                    {
                    end_of_sequence = YES;
                    }
                break;

            case EVENT:             
                if ((entry) && (entry <= MAX_EVENT)) 
                    { 
                    gen_noop ((WORD)entry); 
                    }
                else
                    {
                    Seq_Gen_Error(PM_SEQ_BAD_EV_NUM);
                    }
                break;

            case TIME_WAIT:
                {
                gen_time_delay (entry); 
                }
                break;
             }   
        } 
    end_of_sequence = (seq_gen_status != STS_OK); /* still have to resolve undefined labels */

#ifdef  DEBUG_ON
    if (DBG_PM_TIMELINES)
        {
        pr (P_LOG,"    --- end of sequence switch-case statement ---\n") ;
        pr (P_LOG,"    start_addr      : 0x%04x\n", shadow_ptr->start_addr);
        pr (P_LOG,"    load_addr       : 0x%04x\n", shadow_ptr->load_addr) ;
        pr (P_LOG,"    last_addr       : 0x%04x\n", shadow_ptr->last_addr) ;
        }
#endif

/* Put addresses of the labels which were undefined during the first pass -yur
 */
    while ((!end_of_sequence) && (next_ujmp > 0)) 
        { 
        next_ujmp--;

#ifdef  DEBUG_ON
        if (DBG_PM_TIMELINES)
            {
            pr (P_LOG,"    resolving undlbl:   %2d; label = %2d; jmp_addr = 0x%04x as 0x%04lx\n",
                    next_ujmp, und_label_jmps[next_ujmp].label_no, 
                    und_label_jmps[next_ujmp].jmp_addr,

                    alignGetLong( &labels[und_label_jmps[next_ujmp].label_no] )

                    );
            }
#endif

        if ( alignGetLong( &labels[und_label_jmps[next_ujmp].label_no] ) == 0) 

            {                                   /* label was not finally defined */
            Seq_Gen_Error(PM_BAD_LBL_JMP);
            }
        else
            {
            pm->es_ctr      = und_label_jmps[next_ujmp].jmp_addr;
            pm->es_ram.data = (WORD)alignGetLong( &labels[und_label_jmps[next_ujmp].label_no] );

            }
        }  
    if (seq_gen_status == STS_OK)
        {
        if (shadow_ptr->load_addr > shadow_ptr->last_addr)
            {
            seq_gen_status = PM_SEQ_OUT_OF_MEM;
            }
        else
            {
/* terminate sequence with stop embedded in 'jump to zero'
 * and increment load_addr for next timeline load.
 */ 
            pm->es_ctr                 = shadow_ptr->load_addr++;
            pm->es_ram.data            = 0;
            pm->es_ram.inst_29116      = NOOP;
            pm->es_ram.evi.event_inst  = JUMP_ZERO;	 

            /* #ifdef SUN_TCOS */ /* Allow time for pm_ld_seq for suntc SPR LTXun23387 */
            if( !using_sim )
                tc_us_delay(25); 
            /* #endif */
            }
        }
    if (seq_gen_status != STS_OK)
        {                       /* load failed so delete existance of timeline */
                                /* casting to WORD is ok since this value was load_addr at start */
        shadow_ptr->load_addr = (WORD)alignGetLong( &labels[0] );
        }

#ifdef  DEBUG_ON
    if (DBG_PM_TIMELINES)
        pr (P_LOG," --> pm_ld_seq done : 0x%08lx\n\n", seq_gen_status);
#endif

    return (seq_gen_status); 
    }


