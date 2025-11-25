/*
**      This source file is the property of LTX Corporation.
**              Copyright 1987-1994, LTX Corporation, Westwood, MA.
**
**  include/th_matrix.h
**
**      assumes:
**                  include/rrt.h
**                  include/thm_ops.h
**                  include/tc_tm_ss.h
**
** Revision History:
**  
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  11-05-90    FLB     Deleted incorrect macro definition Bytes_In_Set_Of_Size(sz)
**                          since it is now include in new file set_defs.h where a
**                          correct definition exists.
**  09-26-90    FLB     Added field ss_table_ptr to THM_DATA_SPACE so that the driver
**                          can support stored states.  This added the need for
**                          'include/tc_tm_ss.h'.
**  08-17-90    FLB     Added THM_STS_BUF_T and MTHM_data_Space_Size().
**                      Added THM_Data_Space_Size for consistancy in case a
**                          readback pointer is added, the bank template may
**                          have to be added as an increment as similar to
**                          MTHM_DATA_SPACE.
**                      Added fields card_count, last_bank, readback_ptr and status_buffer
**                          to MTHM_DATA_SPACE so that data can be read back for the
**                          status page.
**                      Changed field in THM_DATA_SPACE from 'status' to 'shadow'
**                          to eliminate confusion with status information needed by
**                          the status page.  It is actually used as a shadow
**                          register so it can does reflect the current status of the
**                          card.
**                      Added ALL_BANKS, Banks_Mask and Bytes_In_Set_Of_Size 
**                          to help with new operations.
**  05-09-89    FLB     Created the structure THM_DATA_SPACE to define the structure
**                          required for the TH Matrix's data space.
**                      Created the structure for MTHM_DATA_SPACE to define the
**                          structure for the Multiple THM's data space.  This is
**                          where the bank assignments are exposed to the driver.
**                      Removed the hardware address definitions since they must now
**                          be determined at run time rather than compile time.
**                      Deleted struct THM_SHADOW since is function is shared between
**                          THM_DATA_SPACE and the DEV_ENT from TC resources.
**                      Removed definitions of Cbits BANK masks since they will now
**                          be derived at run time.
**                      Added definition for macro Bank_Mask for converting bank
**                          numbers into the appropriate command mask.
*/

/* Constants and masks */
           
#define ALL_OPEN      0
#define ALL_BANKS   0xF

/* The 16-bit data to be written out to the TH Matrix card through
 * the TH bus has the following format:
 *
 *    +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *    | 1 | 0 | 0 | 0 |      bank     |           pin/line            |
 *    +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 * bit 15  14  13  12  11  10   9   8   7   6   5   4   3   2   1   0
 */

#define THM_CMD_MASK    0x8000
#define Bank_Mask(id)   ( THM_CMD_MASK | (1 << (id + 8)) )  /* id's are 0..3 */
#define Banks_Mask(set) ( THM_CMD_MASK | (((set) & ALL_BANKS) << 8) )

/*  Bank assignments:       +---+---+---+---+
 *                          | D | C | B | A |
 *                          +---+---+---+---+
 *                      bit  11  10   9   8
 */


/*  Pin/line assignments:         +---+---+---+---+---+---+---+---+
 *                          line  | 1 | 2 | 1 | 2 | 1 | 2 | 1 | 2 |
 *                                +---+---+---+---+---+---+---+---+
 *                           pin  | 4 | 4 | 3 | 3 | 2 | 2 | 1 | 1 |
 *                                +---+---+---+---+---+---+---+---+
 *                           bit    7   6   5   4   3   2   1   0
 */      

#define  THM_DATA        0x00ff
#define  L1_DATA         0x00aa
#define  L2_DATA         0x0055
#define  L2_P1           0x0001
#define  L1_P1           0x0002
#define  L2_P2           0x0004
#define  L1_P2           0x0008
#define  L2_P3           0x0010
#define  L1_P3           0x0020
#define  L2_P4           0x0040
#define  L1_P4           0x0080

/*  Command definitions:
 */
              
#define  SET             0
#define  OPEN            1
#define  CLOSE           2

#define  LINE            0
#define  BANK            1

typedef VOID ( *FPTR )() ;

/* THM_LINE_STS_BUF_T is the template which should be used to create a
 * buffer for returning status from the TH Matrix.  It must be placed last
 * in the DATA_SPACE so that enough 'line_sts' members can be allocated to
 * provide room for all possible banks plus a termination line.  This means
 * that the size must be increased by 
 *      (sizeof(THM_LINE_STS_T) * (card_count * BANKS_PER_THM_CARD * 2))
 * when it is allocated.  A macro is defined below to help isolate the
 * driver from any problems this may cause in the future.
 */


typedef struct
    {
    LWORD   size ALIGN_WORD;
    THM_LINE_STS_T  line_sts[1] ALIGN_WORD;
    } THM_STS_BUF_T ;





typedef struct
    {
    WORD        shadow[BANKS_PER_THM_CARD] ALIGN_WORD;  /* Current shadowed status */
    TC_TM_SS_T *ss_table_ptr ALIGN_WORD;
    } THM_DATA_SPACE ;



#define THM_WORDS_IN_BANK_SET   (1 + ((THM_MAX_BANKS - 1) / (8 * sizeof(WORD))))



typedef struct
    {
    WORD    size ALIGN_WORD;  /* size of the set */
    WORD    bank_set[THM_WORDS_IN_BANK_SET] ALIGN_WORD;
    } THM_ALLOT_FAIL_SET ;





typedef struct
    {
    LWORD               size ALIGN_WORD;   /* start of allot fail readback struct */
    THM_ALLOT_FAIL_SET  req ALIGN_WORD;
    THM_ALLOT_FAIL_SET  opt ALIGN_WORD;
    } THM_ALLOT_FAIL_DATA ;  





typedef struct
    {
    WORD                card_count ALIGN_WORD;            /* number of members */
    WORD                last_bank ALIGN_WORD;
    DEV_ENT            *card[MAX_THM_CARDS] ALIGN_WORD;   /* Mult TM Members */
    LWORD              *readback_ptr ALIGN_WORD;
    THM_ALLOT_FAIL_DATA allot_fail_buffer ALIGN_WORD;
    THM_STS_BUF_T       status_buffer ALIGN_WORD;     /* must be last */
    } MTHM_DATA_SPACE ;



#define MTHM_Data_Space_Size(card_count) (sizeof(MTHM_DATA_SPACE) \
                  + (sizeof(THM_LINE_STS_T) * (card_count * BANKS_PER_THM_CARD * 2)) \
                                         )
#define THM_Data_Space_Size     (sizeof(THM_DATA_SPACE))

