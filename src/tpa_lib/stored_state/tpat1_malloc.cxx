

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine     :
 *		tpat1_malloc()	-- in simulation mode	ev_my_malloc()
 *		tpat1_free()		-- in simulation mode	ev_my_free()
 *		tpat1_realloc()	-- in simulation mode	ev_my_realloc()
 *		tpat1_ev_print_free()		-- used for debuging
 *		tpat1_ev_list_free_list()	-- used for debuging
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
 *		tpat1_malloc()	: 
 *			Allocate a block of memory and return its
 *			address.  If the memory is found in the current free
 *			list it updates the free list and allocate memory from there,
 *			otherwise, it will call sbrk() to get the require memory block.
 *			If no more memory can be allocated, then a NULL is returned.
 *			The memory is allocated in 16 byte blocks.
 *		tpat1_free()		: 
 *			Put a block of memory back into the free list and
 *			updates the free list.  If the memory block can be put back
 *			into the heap, then un_sbrk() is called return the memory to
 *			the heap.
 *		tpat1_realloc()	: 
 *			Reallocates the current memory block into a larger
 *			memory block and return its address.  If the requested size 
 *			is less then the current memory block, then just return 
 *			the current memory address, otherwise, malloc a new block
 *			and copy the content of the current block into the new block
 *			and return that address.
 *		tpat1_ev_print_free()	: 
 *			Display a list of what is on the free list in ASCII form.
 *		tpat1_ev_list_free()	: 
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
 
static void tpat1_mark_free( int type, int m_size, int r_flag);
static void tpat1_record_call( int type, int size, int r_flag);

#if defined(PHASE_TPA_HH)
#define SS_MEMORY_START 0xD3000000
#else
extern unsigned int ev_TPAT_Memory_Pointer;
#define SS_MEMORY_START ev_TPAT_Memory_Pointer
#endif

/* marking routines to record statistic data */
#define EV_MALLOC_MARK(size)    (tpat1_mark_free(EV_MALLOC_TYPE,(size),0))
#define EV_FREE_MARK            (tpat1_mark_free(EV_FREE_TYPE,0,0))
#define EV_REALLOC_MARK(size,f) (tpat1_mark_free(EV_REALLOC_TYPE,(size),(f)))
 
/* structure of a free list node for malloc/free */
/*** Make sure future additions are in double word increments so that the 	***/
/*** memory blocks will be double word aligned. 				***/
typedef struct tpat1_free_struct {
        size_t  length; 		/* size of the free block or the occupied block */
        struct tpat1_free_struct *next;       /* points to the next block */
} tpat1_free_t;

#define M_BLOCK_SHIFT	4	/* number of bits to shift to round up the block size */
#define M_BLOCK_SIZE	16	/* allocation block increments in bytes , 16 was choosen */
				/* because it is double word aligned, and because it is a */
				/* common block size. It must be greater than the size of */
				/* tpat1_free_t, in order to fit both it and the data */

char 		*tpat1_cur_malloc_ptr = (char *) SS_MEMORY_START;

ev_free_stat_t tpat1_free_stat_block; 	/* a piece of memory for storing stats */
ev_free_stat_t *tpat1_ev_free_stat = &(tpat1_free_stat_block);      /* and a ptr to it */

static tpat1_free_t 		*tpat1_head = NULL;	/* head of the free list */



#define LOCAL_DEBUG_PRINTF fprintf
#define FREE_MARK 	(tpat1_free_t *) 0x11223355
#define SS_MEMORY_SIZE 	0x00FFFFF0

static tpat1_free_t             *last_free = NULL;
static tpat1_free_t             *tpat1_end = NULL;

static void
tpat1_chop(tpat1_free_t *item, size_t size)
{
	//LOCAL_DEBUG_PRINTF(stderr,"chop: 0x%08X size = 0x%08X\n", item, size);
	tpat1_free_t *left_over = (tpat1_free_t *) ((unsigned int) item + size);
	left_over->next = FREE_MARK;
	left_over->length = (item->length - size);
	item->next = (tpat1_free_t *) ((unsigned int) item + size); 
	item->length = size;
	//LOCAL_DEBUG_PRINTF(stderr,"chop: next = 0x%08X next size = 0x%08X\n", item->next, item->next->length);
}
void
tpat1_free(void *pointer)
{
	//LOCAL_DEBUG_PRINTF(stderr,"free: 0x%08X\n", pointer);
	if (tpat1_cur_malloc_ptr == 0) return;
	if (tpat1_head == NULL || pointer == NULL) return;

	register tpat1_free_t *item = (tpat1_free_t *) ((unsigned int) pointer - sizeof(tpat1_free_t));
	last_free = item;
	if (item->next != NULL && item->next < tpat1_end && item->next != FREE_MARK) {
		if (item->next->next == FREE_MARK) {
			//LOCAL_DEBUG_PRINTF(stderr,"free: %d: merge next 0x%08X 0x%08X\n", __LINE__, item, item->next);
			item->length = item->length + item->next->length;
			item->next = FREE_MARK;
		}
	}

        register tpat1_free_t *ptr = tpat1_head;
        while(ptr < item) {
		if (ptr->next == FREE_MARK) {
			register tpat1_free_t *next = (tpat1_free_t *) ((unsigned int) ptr + ptr->length);
			if (next == item) {
				//LOCAL_DEBUG_PRINTF(stderr,"free: %d: merge up 0x%08X 0x%08X\n", __LINE__, ptr, next);
				ptr->length = ptr->length + item->length;
				last_free = ptr;
				return;
			}
			ptr = (tpat1_free_t *) ((unsigned int) ptr + ptr->length);
		} else {
			ptr = ptr->next;
		}
        }

	item->next = FREE_MARK;
}

void *
tpat1_realloc(void *pointer, size_t size)
{
	if (tpat1_cur_malloc_ptr == 0) return NULL;
	if (tpat1_head == NULL) return(NULL);
	size += sizeof(tpat1_free_t);
	size = ((size >> M_BLOCK_SHIFT) << M_BLOCK_SHIFT) + M_BLOCK_SIZE;  /* round up the size */
	//LOCAL_DEBUG_PRINTF(stderr,"realloc: pointer = 0x%08X size = 0x%08X\n", pointer, size);

	register tpat1_free_t *item = (tpat1_free_t *) ((unsigned int) pointer - sizeof(tpat1_free_t));
	if (size < item->length) {
		tpat1_chop(item, size);
		tpat1_free_t *left_over = (tpat1_free_t *) ((unsigned int) item + size);
		left_over->next = (tpat1_free_t *) ((unsigned int) left_over + left_over->length); 
		tpat1_free((void *) ((unsigned int) item + size + sizeof(tpat1_free_t)));
		//LOCAL_DEBUG_PRINTF(stderr,"realloc: %d: return 0x%08X [0x%08X 0x%08X] size = %d\n", __LINE__, pointer, item, item->next, size);
		return(pointer);
	}
	if (item->next != NULL && item->next < tpat1_end && item->next != FREE_MARK) {
		if (item->next->next == FREE_MARK) {
			int total = item->length + item->next->length;
			if (total == size) {
				item->length = total;
				item->next = (tpat1_free_t *) ((unsigned int) item + size); 
				//LOCAL_DEBUG_PRINTF(stderr,"realloc: %d: return 0x%08X [0x%08X] size = %d\n", __LINE__, pointer, item->next, size);
				return (pointer);
			} else if (total > size) {
				item->length = total;
				tpat1_chop(item, size);
				last_free = (tpat1_free_t *) ((unsigned int) item + size);
				//LOCAL_DEBUG_PRINTF(stderr,"realloc: %d: return 0x%08X [0x%08X] size = %d\n", __LINE__, pointer, item->next, size);
				return(pointer);
			}
		}
	}
	
        register tpat1_free_t *ptr = tpat1_head;
        while(ptr < tpat1_end && ptr >= tpat1_head) {
		//LOCAL_DEBUG_PRINTF(stderr,"realloc: %d: 0x%08X \n", __LINE__, ptr);
		if (ptr->next == FREE_MARK) {
			if (ptr->length >= size) {
				if (ptr->length > size) {
					tpat1_chop(ptr, size);
					//LOCAL_DEBUG_PRINTF(stderr,"realloc: %d: 0x%08X \n", __LINE__, ptr);
				}
				ptr->length = size;
				ptr->next = (tpat1_free_t *) ((unsigned int) ptr + ptr->length);
				unsigned int *ptr1 = (unsigned int*) pointer;
				unsigned int *ptr2 = (unsigned int*) ((unsigned int) ptr + sizeof(tpat1_free_t));
				for(int cnt = 0; cnt < ((size-sizeof(tpat1_free_t)) / sizeof(unsigned int)); cnt++) {
					*ptr2++ = *ptr1++;
				}
				//LOCAL_DEBUG_PRINTF(stderr,"realloc: %d: return 0x%08X [0x%08X] size = %d\n", __LINE__, ((unsigned int) ptr + sizeof(tpat1_free_t)), ptr->next, size);
				tpat1_free(pointer);
				return((void *) ((unsigned int) ptr + sizeof(tpat1_free_t)));
			}
			//LOCAL_DEBUG_PRINTF(stderr,"realloc: %d: 0x%08X \n", __LINE__, ptr);
			ptr = (tpat1_free_t *) ((unsigned int) ptr + ptr->length);
		} else {
			//LOCAL_DEBUG_PRINTF(stderr,"realloc: %d: 0x%08X ptr-next = 0x%08X \n", __LINE__, ptr, ptr->next);
			ptr = ptr->next;
		}
	}
	fprintf(stderr,"TPAT: Stored state Memory Over Flow in realloc size = %d\n", size);
	return (NULL);
}
