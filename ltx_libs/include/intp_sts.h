/* Intp_sts.h - contains status codes and messages from the interpretor
 */
/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *  "include/status.h"
 */

/******************************************************************************* 
 *
 *  REVISION HISTORY (Most Recent First) :
 * 
 *  96-09-12    bobg    Added "INTP_UNMATCHED_STMT"
 *  Apr-10-91   AMM     Added "INTP_ABORT_IDLE"
 *  Aug-25-89   NDG     Added "INTP_BAD_SIZE".
 *  Aug-08-89   NDG     Added "INTP_BAD_ARR_DIM".
 *  May-24-89   ALEX    Added "INTP_BAD_ARR_SIZE".
 *                      
 *******************************************************************************
 */

                
/* If INTP_ABORT changes value, a change must be make in sim_abrt.pas */

#define INTP_ABORT              (INTP_STS + 0x0001)
#define INTP_ABORT_M            "abort (ltx/intp)"  
#define INTP_HALT               (INTP_STS  + 0x0002)
#define INTP_HALT_M             "halt (ltx/intp)"  

#define INTP_ILLEGAL_OP         (INTP_STS + 0x0003)
#define INTP_ILLEGAL_OP_M       "illegal opcode (intnl/intp)"    
#define INTP_UNIMPL_OP          (INTP_STS + 0x0004)
#define INTP_UNIMPL_OP_M        "unimplemented opcode (intnl/intp)"    

#define INTP_BAD_BIF            (INTP_STS + 0x0005)
#define INTP_BAD_BIF_M          "bad built-in function (intnl/intp)"    
#define INTP_UNIMPL_BIF         (INTP_STS + 0x0006)
#define INTP_UNIMPL_BIF_M       "unimplemented built-in function (intnl/intp)"    
                                             
#define INTP_BAD_PROC_NUM       (INTP_STS + 0x0007)
#define INTP_BAD_PROC_NUM_M     "bad procedure number (intnl/intp)"    

#define INTP_BAD_TM_ID          (INTP_STS + 0x0008)
#define INTP_BAD_TM_ID_M        "bad TM ID number (intnl/intp)"

#define INTP_BAD_APK_SIZE       (INTP_STS + 0x0009)
#define INTP_BAD_APK_SIZE_M     "action packet size mismatch (intnl/intp)"

#define INTP_BAD_RD_TYPE        (INTP_STS + 0x000A)
#define INTP_BAD_RD_TYPE_M      "illegal data readback type (intnl/intp)"
#define INTP_BAD_SAP_DATA       (INTP_STS + 0x000B)
#define INTP_BAD_SAP_DATA_M     "illegal variable data type (intnl/intp)"

#define INTP_BAD_INDEX          (INTP_STS + 0x000C)
#define INTP_BAD_INDEX_M        "array index out of bounds (ltx/intp)"

#define INTP_ILL_BLOCK_XFER     (INTP_STS + 0x000D)
#define INTP_ILL_BLOCK_XFER_M   "block transfer to TC-based TM illegal(intnl/intp)"

#define INTP_BAD_FOR_STEP       (INTP_STS + 0x000E)
#define INTP_BAD_FOR_STEP_M     "negative or zero FOR loop step (ltx/intp)"

#define INTP_BAD_ARR_SIZE       (INTP_STS + 0x000F)
#define INTP_BAD_ARR_SIZE_M     "Incorrect array size (ltx/intp)"

#define INTP_BAD_ARR_DIM        (INTP_STS + 0x0010)
#define INTP_BAD_ARR_DIM_M      "array dim out of bounds (ltx/intp)"

#define INTP_BAD_SIZE           (INTP_STS + 0x0011)
#define INTP_BAD_SIZE_M         "Actual size does not match declared size (ltx/intp)"

#define INTP_ABORT_IDLE         (INTP_STS + 0x0012)
#define INTP_ABORT_IDLE_M       "aborted between runs (ltx/intp)"  

#define INTP_UNCLOSED_STMT      (INTP_STS + 0x0013)
#define INTP_UNCLOSED_STMT_M    "unmatched multi-line statement (ltx/intp)" 

#define INTP_BAD_MEM_ADR        (INTP_STS + 0x0014)
#define INTP_BAD_MEM_ADR_M      "address must be long word aligned (ltx/intp)"

#define INTP_BAD_MEM_ADDR       (INTP_STS + 0x0015)
#define INTP_BAD_MEM_ADDR_M     "bad memory address (ltx/intp)"

#define INTP_MAP_FAILED         (INTP_STS + 0x0016)
#define INTP_MAP_FAILED_M       "Map failed (ltx/intp)"

#define INTP_UNMAP_FAILED       (INTP_STS + 0x0017)
#define INTP_UNMAP_FAILED_M     "Unmap failed (ltx/intp)"

#define INTP_SUN_TC_ONLY        (INTP_STS + 0x0018)
#define INTP_SUN_TC_ONLY_M      "built-in function not supported on the hardware TC (ltx/intp)"

#define INTP_INLINE_BIF         (INTP_STS + 0x00019)
#define INTP_INLINE_BIF_M       "inline function (intnl/intp)"    

/* Debugging purpose */
#define INTP_STACK_UNALIGNED    (INTP_STS + 0x0001A)
#define INTP_STACK_UNALIGNED_M  "Command causes TC stack unaligned (intnl/intp)"    

#define INTP_BAD_LIST_INDEX     (INTP_STS + 0x001B)
#define INTP_BAD_LIST_INDEX_M   "list index out of bounds (ltx/intp)"

#define INTP_BAD_STRING_INDEX   (INTP_STS + 0x001C)
#define INTP_BAD_STRING_INDEX_M "string index out of bounds (ltx/intp)"

#define INTP_BAD_TM_TYPE        (INTP_STS + 0x001D)
#define INTP_BAD_TM_TYPE_M      "Internal error: Bad TM_TYPE (ltx/intp)"


#define INTP_OBSOLETE_INSTM     (INTP_STS + 0x001E)
#define INTP_OBSOLETE_INSTM_M   "This instrument is no longer supported(ltx/intp)"

#define INTP_BAD_INPUT_ARG      (INTP_STS + 0x001F)
#define INTP_BAD_INPUT_ARG_M    "bad input argument (ltx/intp)"

#define INTP_ILL_PROG_CNTR      (INTP_STS + 0x0020)
#define INTP_ILL_PROG_CNTR_M    "illegal program counter value (intnl/intp)"

          
#define INTP_SA_POWER_TOGGLED   (INTP_STS + 0x0021)
#define INTP_SA_POWER_TOGGLED_M "PPS controller has detected SA Power cycle (intnl/intp)"

// The difference between the two traps below is that the stack_exceeded one is
// used if the stack is already corrupted.  The intp_stack_too_small is used if
// the stack would have been corrupted, but the code was not executed.  The
// first stops the program and is not resumable, the second is resumable.

#define INTP_STACK_EXCEEDED     (INTP_STS + 0x00022)
#define INTP_STACK_EXCEEDED_M   "Declarations caused overflow of TC stack (intnl/intp)"    

#define INTP_STACK_TOO_SMALL     (INTP_STS + 0x00023)
#define INTP_STACK_TOO_SMALL_M   "Declarations would cause overflow of TC stack (intnl/intp)"    


         

/* Back Compatibility */
                       
#define TRAP_ABORT              INTP_ABORT
#define TRAP_OCS_HALT           INTP_HALT

#define TRAP_ILLEGAL_OP         INTP_ILLEGAL_OP
#define TRAP_OP_UNIMPL          INTP_UNIMPL_OP
#define TRAP_BAD_BIF            INTP_BAD_BIF
#define TRAP_UNIMPL_BIF         INTP_UNIMPL_BIF   

#define TRAP_BAD_PROC_NUM       INTP_BAD_PROC_NUM 

#define TRAP_BAD_TM_ID          INTP_BAD_ID
#define TRAP_BAD_APK_SIZE       INTP_BAD_APK_SIZE
#define TRAP_BAD_RD_TYPE        INTP_BAD_RD_TYPE
#define TRAP_BAD_SAP_DATA       INTP_BAD_SAP_DATA
