

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine     :
 *		tpat_malloc()	-- in simulation mode	ev_my_malloc()
 *		tpat_free()		-- in simulation mode	ev_my_free()
 *		tpat_realloc()	-- in simulation mode	ev_my_realloc()
 *		tpat_ev_print_free()		-- used for debuging
 *		tpat_ev_list_free_list()	-- used for debuging
 *		
 *
 *  Created     : Mei-Mei Su
 *  Date        : May 1, 1990
 *
 *  Purpose	:
 *		These group of memory management routines allocates and deallocates
 *		memory blocks from the heap, and maintain a link list of free blocks
 *		in address order from which memory can be malloced and freed.
 *		The interface with the heap memory comes from two routines,
 *		sbrk(), and un_sbrk(). They are located in IndepOS.c.
 *		The allocated memory blocks are double word aligned.
 *
 *		These routines uses FIRST FIT method of finding memory.
 *
 *		The major concern was: speed, effective use of memory,
 *		and simplicity.  
 *		It is more important to merge small pieces of memory into bigger ones
 *		than to find it as fast as possible, because the stack will
 *		have to have the space, plus the link list will be short.
 *		Limit fragmentation and overflow.
 *
 *		tpat_malloc()	: 
 *			Allocate a block of memory and return its
 *			address.  If the memory is found in the current free
 *			list it updates the free list and allocate memory from there,
 *			otherwise, it will call sbrk() to get the require memory block.
 *			If no more memory can be allocated, then a NULL is returned.
 *			The memory is allocated in 16 byte blocks.
 *		tpat_free()		: 
 *			Put a block of memory back into the free list and
 *			updates the free list.  If the memory block can be put back
 *			into the heap, then un_sbrk() is called return the memory to
 *			the heap.
 *		tpat_realloc()	: 
 *			Reallocates the current memory block into a larger
 *			memory block and return its address.  If the requested size 
 *			is less then the current memory block, then just return 
 *			the current memory address, otherwise, malloc a new block
 *			and copy the content of the current block into the new block
 *			and return that address.
 *		tpat_ev_print_free()	: 
 *			Display a list of what is on the free list in ASCII form.
 *		tpat_ev_list_free()	: 
 *			Store what is on the free list into an array
 *			of unsigned int's and return the number of array space left
 *			in terms of entries, not long's.  The entries are put into 
 *			the array in series of (node address, length, next). 
 *		
 *******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <ccmalloc.h>
#include <tpat1_malloc.hxx>

/* defines for support of the debuging routines */
#define EV_MALLOC_TYPE  1
#define EV_FREE_TYPE    0
#define EV_REALLOC_TYPE 2

/* marking routines to record statistic data */
#define EV_MALLOC_MARK(size)    (tpat_mark_free(EV_MALLOC_TYPE,(size),0, tpat))
#define EV_FREE_MARK            (tpat_mark_free(EV_FREE_TYPE,0,0, tpat))
#define EV_REALLOC_MARK(size,f) (tpat_mark_free(EV_REALLOC_TYPE,(size),(f), tpat))
 
/* structure of a free list node for malloc/free */
/*** Make sure future additions are in double word increments so that the 	***/
/*** memory blocks will be double word aligned. 				***/
typedef struct tpat_free_struct {
        size_t  length; 		/* size of the free block or the occupied block */
        struct tpat_free_struct *next;       /* points to the next block */
} tpat_free_t;

#define M_BLOCK_SHIFT	4	/* number of bits to shift to round up the block size */
#define M_BLOCK_SIZE	16	/* allocation block increments in bytes , 16 was choosen */
				/* because it is double word aligned, and because it is a */
				/* common block size. It must be greater than the size of */
				/* tpat_free_t, in order to fit both it and the data */


extern unsigned int ev_TPAT_Memory_Pointer;

char 		*tpat_max_addr[2] = {
		(char *) (ev_TPAT_Memory_Pointer + 0x1000000 + 0xFFFFFF),	/* first TPAT */
		(char *) 0x00000004	/* no second TPAT in HF*/
};

char 		*tpat_min_addr[2] = {
		(char *) ev_TPAT_Memory_Pointer,	/* first TPAT */
		(char *) 0x00000000	/* no second TPAT */
};


char 		*tpat_cur_malloc_ptr[2] = {
		(char *) ev_TPAT_Memory_Pointer,	/* first TPAT */
		(char *) 0x00000000	/* no second TPAT */

};

ev_free_stat_t tpat_free_stat_block; 	/* a piece of memory for storing stats */
ev_free_stat_t *tpat_ev_free_stat = &(tpat_free_stat_block);      /* and a ptr to it */

static tpat_free_t 		*tpat_head[2] = {
		NULL,	/* head of the free list for first TPAT */
		NULL 	/* head of the free list for second TPAT*/
};
