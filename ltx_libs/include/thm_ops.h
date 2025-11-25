/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation, Westwood, MA.
 */

/*
 *  include/thm_ops.h
 *
 *          needs include/global_opcodes.h
 *
 *  Revision History:
 * 
 *  03-30-94    alski   Added ALIGN_WORD to structs.
 *  09-26-90    FLB     Added definition of THM_MAX_STATES to support stored states.
 *  08-17-90    FLB     Added opcode THM_STATUS & THM_ALLOT_BANKS to allow use.
 *                      Added typedef for THM_LINE_STS_T.
 *                      Changed THM_MAX_BANK to THM_MAX_BANK_ID and added 
 *                          THM_MAX_BANKS since they are now needed for array
 *                          sizing definitions.
 *  11-13-89    FLB     Added macros THM_Card_ID, Is_Legal_THM_Bank_ID, 
 *                          Is_Single_THM_Card_Bank, and Single_THM_Card_Bank_ID 
 *                          to centralize the knowledge of
 *                          converting a bank id into a card id since they depend
 *                          upon the definitions chosen for the bank letters (THM_A
 *                          through THM_H).
 *                      Redefined banks THM_A through THM_H from 0..7 to 1..8 to
 *                          allow cadence compatibility with numeric bank access
 *                          for HMS since 64 banks are now possible.
 *                      Added macro Is_Legal_Card_ID
 *  11-10-89    FLB     Changed MAX_THM_CARDS from 2 to 16 so that up to 16 cards
 *                          may be installed in the HMS heads.
 *  05-09-89    FLB     Added definition for BANKS_PER_THM_CARD and MAX_THM_CARDS.
 *                      Changed definition for THM_MAX_BANK to be derrived from
 *                          the new constants rather than being a hard coded 7.
 */

/* Opcodes */

#define  THM_SET_LINE         (TM_MAX_GLOBAL_OP + 1)
#define  THM_OPEN_LINE        (TM_MAX_GLOBAL_OP + 2)
#define  THM_CLOSE_LINE       (TM_MAX_GLOBAL_OP + 3)
#define  THM_SET              (TM_MAX_GLOBAL_OP + 4)
#define  THM_OPEN             (TM_MAX_GLOBAL_OP + 5)
#define  THM_CLOSE            (TM_MAX_GLOBAL_OP + 6)
#define  THM_MAX_OPCODE       (TM_MAX_GLOBAL_OP + 6)

/* The following are defined as global opcodes so that the dispatcher can be
 * prevented from removing a bank number from the action packet since this
 * may remove data needed to process the opcode.
 */
#define  THM_STATUS           TM_RPT_STS_HUGE
#define  THM_ALLOT_BANKS      TM_ALLOT_PINS
    
/* Constants */

#define  BANKS_PER_THM_CARD   4
#define  MAX_THM_CARDS        16
#define  THM_MAX_STATES      200

#define  THM_A                1     
#define  THM_B                2     
#define  THM_C                3     
#define  THM_D                4     
#define  THM_E                5     
#define  THM_F                6     
#define  THM_G                7     
#define  THM_H                8
     
#define  THM_MAX_BANKS        ((MAX_THM_CARDS * BANKS_PER_THM_CARD))
#define  THM_MAX_BANK_ID      ((MAX_THM_CARDS * BANKS_PER_THM_CARD) - 1)

#define  THM_SINGLE_SET       0
#define  THM_MULT_SET         1

/* Driver assumes that the cards are identified by 0..(MAX_THM_CARDS-1)
 * and banks are identified by 0..(BANKS_PER_THM_CARD-1).
 * The following macros allow changing how the CADENCE world numbers these
 * without changing the driver as long as these macros export the correct conversions
 * to support these assumptions.
 */
#define THM_Card_ID(bid)             ( ((bid) - 1) / BANKS_PER_THM_CARD )
#define Is_Legal_THM_Bank_ID(bid)    ( ((bid) >= 1) && ((bid) <= ((MAX_THM_CARDS * BANKS_PER_THM_CARD) - 1)) )
#define Is_Single_THM_Card_Bank(bid) ( ((bid) >= 1) && ((bid) <= BANKS_PER_THM_CARD) )
#define Single_THM_Card_Bank(bid)    ( ((bid) - 1) % BANKS_PER_THM_CARD )

/* The following structure definitions help with driver interfacing.
 */

typedef struct
    {
        WORD    bank  ;
        WORD    line  ;
        WORD    pin[4]  ;
    } THM_LINE_STS_T ;


