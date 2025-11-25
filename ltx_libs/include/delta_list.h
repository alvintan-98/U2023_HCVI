#ifndef DELTA_LIST_H
#define DELTA_LIST_H
/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1988, LTX Corporation
 */
/* 
 *  Delta_list.h -- defines for processing delta-T list
 */                                                    

   
                     
#define  TICK_SIZE       100.0                  /* number of milliseconds in each tick   */
#define  TICKS_PER_MSEC  0.010                  /* number of clock ticks per millisecond */
#define  TICKS_PER_SEC   (1000.0 / TICK_SIZE)   /* number of clock ticks per second      */        
                            
/* predefined waits in number of ticks */
#define  DL_HALF_SEC     5
#define  DL_ONE_SEC      10              
#define  DL_FIVE_SEC     50
#define  DL_TEN_SEC      100
                          



/* Note: the following is a pointer to node for a linked list 
   that is implemented in an array
 */
typedef WORD DL_PTR;

struct DELTA_T {                   
                DL_PTR next;             /* Pointer to next node in list                     */
                DL_PTR prev;             /* pointer to previous node in list                 */
                VOID   (*fun_ptr)();     /* pointer to function to be executed on count down */
                LWORD  ticks;            /* ticks remaining when this node is at head        */
               };



#define MAX_DELTA_LIST_LEN  10   

                       
/* node states. */
#define DL_AVAIL 0     /* if node is not even assigned         */
#define DL_WAIT  1     /* if node is in list waiting for event */
#define DL_IDLE  2     /* if node is not waiting, but assigned */

/* predefined node IDs */
#define DL_HEAD 0
#define DL_FREE 1

#define dl_valid_id(x) ((x > DL_FREE) && (x < MAX_DELTA_LIST_LEN))
#define dl_empty       (dl_list[DL_HEAD].next == 0)


#endif /* DELTA_LIST_H */
