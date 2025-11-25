/*********************************************************************************	
 *
 *	This source file is the property of LTX Corporation.
 *
 *		 Copyright (c) 2002, LTX Corp.
 *
 **********************************************************************************	
 *	File : scratch.hxx
 *
 *      This header file declares the scratch buffer class and memory management  
 *      class used in TCStack class private functions
 *      
 *      Classes defined:
 *      class ScratchBuff       - Scratch buffer class (designed to be 
 *                                defined like a global object)
 *      class MemManage         - Class for managing memory allocation
 *                                outside of the Cadance stack 
 *
 *
 *	Revision History:       
 *
 *      10/01/02    son     Added force_alloc in Allocate() of MemManage class 
 *      04/01/02    osam    Created
 *
 ************************************************************************************/
 
#ifndef SCRATCH_H
#define SCRATCH_H

#include <stdlib.h>

//#define DEBUG_TCSTACK

//Scratch Buffer size 2M
#define BUFFER_SIZE 2048000
#define MAX_ALIGN 8
#define MIN_ALIGN 1
enum {ALLOC_IN_HEAP, ALLOC_IN_BUFF};


/****************************************************************************************
* Class Name: ScratchBuff
*
* Description:  Class ScratchBuffer represents a global object used as a scratch buffer
*               for storing different objects of Cadence data types outside of the 
*               stack. ScratchBuff is set to contain up to 2M memory space. 
*               . 
* 
* Public functions:
* 
* VOID Reset () - Resets the scratch buffer.
* 
*
* VOID *MemAlloc (LWORD elem_ct, LWORD align_size)
*                Allocates <elem_ct> elements of <align_size> bytes each 
*                in scratch buffer, returns pointer to allocated area.
*
*
*****************************************************************************************/


class ScratchBuff
{

    private:
    
    BYTE *buffer; //pointer to the memory buffer
    BYTE *tob;    //tob - top of buffer
    VOID *buffAlloc(LWORD elem_ct, LWORD elem_size);

    public:

    ScratchBuff() { buffer = (BYTE *)malloc(BUFFER_SIZE); tob = buffer; }

    ~ScratchBuff() { free(buffer); tob = NULL; }

    VOID Reset() { if(tob != buffer) tob = buffer; }

    VOID *MemAlloc(LWORD elem_ct, LWORD align_size, LWORD *where);

    
    /* DEBUG only print routine */
    #ifdef DEBUG_TCSTACK
        VOID PrintBuff(LWORD res);
    #endif /* debug_tcstack */
};


extern ScratchBuff tcBuff;
extern LWORD       obj_ct;

#endif /* scratch_h */

