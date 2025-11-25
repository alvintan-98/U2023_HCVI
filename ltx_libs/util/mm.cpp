/* 
 *  MM.c contains memory management routines. These routines 
 *  provide a faster way of allocating memory than the standard
 *  calloc function. Also, it allows for a much larger total heap
 *  size. The calling sequence for qcalloc() and qfree() is
 *  identical to those for calloc() and free().
 *
 *  Currently, the qfree function does nothing; i.e. memory is not
 *  deallocated.
 *
 *  This file also contains two function pointers which define the
 *  calloc and free functions which are used by the rest of the modules
 *  in util. By default, they point to the standard calloc and free.
 *  They can be changed BEFORE any memory allocation calls to point
 *  to other functions.
 * 
 *  Another version of malloc, calloc, and free are offered for programs that 
 *  use a lot of small pieces of memory of similar sizes.  Elements smaller
 *  than 512 bytes are kept on free lists.  No more than 10% of the size of 
 *  the block is kept in overhead (for elements greater than 40 bytes).  Blocks 
 *  greater than 512 bytes are given to the standard calloc, malloc and free 
 *  so they can be garbage collected.  The smaller elements are allocated  
 *  using qcalloc so that they come from a different address space. 
 * 
 *  To use the new memory manager set the following variable and use the 
 *  normal mm_malloc, mm_calloc, and mm_free calls: 
 * 
 *      calloc_ptr = sm_calloc 
 *      malloc_ptr = sm_malloc 
 *      free_ptr   = sm_free
 */ 
   
/*
 *  Revision History:
 *
 *  97-08-19    sherryl SPR 10508: Changed free_ptr to ltx_free_ptr.
 *  03-17-94    Alski   Showed no green and made sm_free actually call free.
 *                      Recommented the code.
 *  01-03-94    Alski   Made the allocation routines use the standard C calls
 *                      instead of managing its own heap. The old code is
 *                      wrapped by #ifdef OLD_HEAP.
 *                      NOTE: mm_* calls use [mc]alloc() and free() but the
 *                            sm_* calls use [mc]alloc() but do not free any
 *                            memory! (See comment in code for sm_free())
 *  11-12-91    FLB     Changed calloc_ptr, malloc_ptr and free_ptr to use the
 *                          proper types rather than a hard coded type.
 *                          Made similar change to set_mem_funcs.
 *  10-31-91    FLB     Changed qcalloc to accept LWORDs instead of WORDs
 *  09-25-91    FLB     Changed a number of system calls to pass pointers, or not,
 *                          as required, when ANSI is defined.
 *  09-19-91    FLB     Changed from using (TEXT *) to (VOID *) as a generic pointer
 *                          type because this provides automatic type casting.
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *  04-12-90    JHP     - Added sm_ memory manager
 *  06-06-89    NDG     - comment out Undocumented system calls 
 *  09-06-88    Dick    - added mm_malloc ();
 *  07-26-88    Dick    - added "include/ltx_std.h"
 */

#include <stdio.h> 
#include <stdlib.h> 



#include "include/mm.h"


/* Undocumented MS calls for getting temporary space *
 *std_$call TEXT *ms_$crtemp();
 *std_$call TEXT *ms_$addmap(); 
 */

#define PAGE_SIZE (32*1024)     /* amount of heap to allocate at a time */

/* Pointers to memory allocation functions used by util.lib
 * initialized to the standard functions
 */
CALLOC_FCT_PTR calloc_ptr = (CALLOC_FCT_PTR) calloc;
MALLOC_FCT_PTR malloc_ptr = (MALLOC_FCT_PTR) malloc;
FREE_FCT_PTR   ltx_free_ptr   = free;

/* 
 * Heap info  
 */
#ifdef NOT_CONVERTED
static TEXT    *heap       = NULL;     /* first location in the heap */
static TEXT    *chp        = NULL;     /* current location in the heap */ 
static TEXT    *ehp        = NULL;     /* end of heap */
static LWORD   hp_offset   = 0;        /* current offset into the heap */
static LWORD   hp_size     = 0;        /* total amount of space allocated */
#endif /* NOT_CONVERTED */

/* 
 * small memory manager variables 
 */ 
#define MAX_SM_SIZE 256     /* max size handled by sm_ in words */ 
 
typedef struct sm_block { 
    LWORD           wsize;
    struct sm_block *next; 
    } SM_BLOCK;    

/* 95-11-01 jfs Added to be in sync with the other parts of the code which
 *              reference this variable to remove g++ compiler warnings
 */
#ifdef OLD_HEAP
/* Free List */
static SM_BLOCK *sm_free_list[MAX_SM_SIZE + 1] = {NULL}; 
#endif

/* size array that groups similar block sizes together */
static WORD sm_sizes [MAX_SM_SIZE + 1] = { 0,
  2,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,  16,
 17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,  32, 
 34,  34,  36,  36,  38,  38,  40,  40,  42,  42,  44,  44,  46,  46,  48,  48, 
 52,  52,  52,  52,  56,  56,  56,  56,  60,  60,  60,  60,  64,  64,  64,  64, 
 68,  68,  68,  68,  72,  72,  72,  72,  76,  76,  76,  76,  80,  80,  80,  80, 
 86,  86,  86,  86,  86,  86,  92,  92,  92,  92,  92,  92,  98,  98,  98,  98, 
 98,  98, 106, 106, 106, 106, 106, 106, 106, 106, 114, 114, 114, 114, 114, 114, 
114, 114, 122, 122, 122, 122, 122, 122, 122, 122, 132, 132, 132, 132, 132, 132, 
132, 132, 132, 132, 142, 142, 142, 142, 142, 142, 142, 142, 142, 142, 154, 154, 
154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 168, 168, 168, 168, 168, 168, 
168, 168, 168, 168, 168, 168, 168, 168, 182, 182, 182, 182, 182, 182, 182, 182, 
182, 182, 182, 182, 182, 182, 198, 198, 198, 198, 198, 198, 198, 198, 198, 198, 
198, 198, 198, 198, 198, 198, 216, 216, 216, 216, 216, 216, 216, 216, 216, 216, 
216, 216, 216, 216, 216, 216, 216, 216, 234, 234, 234, 234, 234, 234, 234, 234, 
234, 234, 234, 234, 234, 234, 234, 234, 234, 234, 256, 256, 256, 256, 256, 256, 
256, 256, 256, 256, 256, 256, 256, 256, 256, 256, 256, 256, 256, 256, 256, 256};

/* small heap statistics */ 
#ifdef NOT_CONVERTED
static LWORD sm_alloc = 0;         /* small memory allocated to user */ 
static LWORD sm_free_size = 0;     /* total amount on sm free lists */
static LWORD sm_big_alloc = 0;     /* amount allocated from std manager */ 
static LWORD sm_big_free = 0;      /* amount returned to std manager */
#endif /* NOT_CONVERTED */


#ifdef NOT_CONVERTED
/*-h-   LCOUNT qheap_used ()
 *
 *      Returns the amount of heap used so far.
 */


LCOUNT qheap_used ( void )

    {
    return (hp_size);
    }

/*-h-   VOID *qcalloc (num, size) 
 * 
 *      LWORD   num     - number of items to allocate 
 *      LWORD   size    - size of each item (in bytes) 
 * 
 *      Qcalloc allocates the specified item(s) off of the heap 
 *      and returns a pointer to it.  Each byte is zero filled. 
 */



VOID *qcalloc 
    (
    LWORD num, 
    LWORD size 
    )
    { 
    TEXT    *ptr;
    LWORD   num_bytes;
    LWORD   len_mapped; 
    ASTAT   status;
    
    num_bytes = walign (num * size);

  /*initialize heap (if necessary)*/
    if (!heap) 
        {
        heap = (TEXT *)ms_$crtemp ("", (short) 0, (long) 0, (long) PAGE_SIZE, ms_$nr_xor_1w, &status);
        check (status, "creating temporary file for heap"); 
        chp = heap; 
        ehp = heap + PAGE_SIZE; 
        hp_offset = PAGE_SIZE;
        }

  /*Get more heap (if necessary)*/ 
    if ((chp + num_bytes) >= ehp) 
        { 
        if (num_bytes > PAGE_SIZE) 
            { 
            fprintf (stderr, "Heap request of %d bytes too large\n", num_bytes); 
            bomb(); 
            } 
        chp = (TEXT *)ms_$addmap (heap,  hp_offset, (long) PAGE_SIZE, &len_mapped, &status);
        check (status, "adding to heap"); 
        ehp = chp + len_mapped;
        hp_offset += len_mapped;
        }

  /*hand out the space*/ 
    ptr = chp; 
    chp += num_bytes; 
    hp_size += num_bytes;
 
    return ((VOID *)ptr); 
    }        
 
/*-h-   VOID qfree (ptr) 
 *
 *      VOID    *ptr    - pointer to item to be returned 
 * 
 *      Does nothing -- will return the item to the heap 
 */ 
 


VOID qfree 
    (
    VOID *ptr 
    )
    { 
    }

#endif /*NOT_CONVERTED*/
/*-h- VOID *mm_calloc (num, size) 
 * 
 *      WORD   num     - number of items to allocate 
 *      WORD   size    - size of each item (in bytes) 
 * 
 *      Mm_calloc calls the calloc routine pointed to by calloc_ptr.  It
 *      then checks to make sure that the returned pointer is not NULL.  If
 *      it is, it prints an error to stderr, then bombs.  Otherwise return
 *      the pointer.
 */



VOID *mm_calloc 
    (
    LWORD   num,
    LWORD   size 
    )
    {
#ifdef OLD_HEAP
    VOID    *p;

    p = (*calloc_ptr) (num, size);

    if (!p)
        {
        fprintf (stderr, "calloc failed (mm_calloc)\n");
        bomb_tb ();
        }
    else
        return (p);
#else
	return (calloc ((size_t) num, (size_t) size));
#endif /* OLD_HEAP */
    }


/*-h- VOID mm_free (ptr);
 *  
 *      VOID    *ptr    - pointer to item to be freed
 *
 *      Mm_free calls the free routine pointed to by ltx_free_ptr.  
 *      It is here for consistancy.  Does no other functions.
 */
 


VOID mm_free 
    (
    VOID    *ptr
    )
    {
#ifdef OLD_HEAP
    (*ltx_free_ptr) (ptr);
#else
	free (ptr);
#endif /* OLD_HEAP */
    } 

#ifdef NOT_CONVERTED
/*-h-   VOID dump_sm_size_arr (fp) 
 * 
 *      FILE        *fp     - file to dump to 
 * 
 *      dump_sm_size_arr dumps out the array used to convert sizes for the 
 *      sm_ memory manager.  It indicates the overhead used for each block 
 *      size from 2 to 512 bytes 
 */ 
 


VOID dump_sm_size_arr 
    (
    FILE *fp 
    )
    { 
    INT     i; 
    LWORD   wsize;
    LWORD   nsize;
 
    for (i = 2; i <= 512; i += 2) 
        { 
        wsize = i / 2; 
        nsize = sm_sizes[wsize];
        fprintf (fp, "%3d: %3d (%2d%%)\n", i, 2*nsize,  
                  (int)((((nsize - wsize + 2)/(double)wsize) * 100) + 0.5)); 
        } 
    } 
 
/*-h-   VOID dump_sm_stats (fp) 
 * 
 *      FILE    *fp     - file to dump statistics to 
 * 
 *      dump_sm_stats dumps out small heap statistics to the specified file 
 */ 
 


VOID dump_sm_stats 
    (
    FILE *fp 
    )
    { 
    fprintf (fp, "\nSmall Memory Manager Statistics (bytes)\n");
    fprintf (fp, "Small memory allocated to user    : %d\n", sm_alloc * 2); 
    fprintf (fp, "Small memory on free lists        : %d\n", sm_free_size * 2); 
    fprintf (fp, "Total allocated from Unix manager : %d\n", sm_big_alloc * 2); 
    fprintf (fp, "Total returned to Unix manager    : %d\n", sm_big_free * 2); 
    }

#endif /*NOT_CONVERTED */
