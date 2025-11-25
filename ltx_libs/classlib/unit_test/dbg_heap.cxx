/* 
 *  dbg_heap.cxx  --  debuggable heap.  Implements malloc, calloc, and free.  
 *                    should be linked in when experiencing heap problems.
 *                    Checks each alloc and free for consistency.  Also
 *                    provides a call (check_heap()) that checks the entire
 *                    heap for consistency.
 *
 *                    Currently allows only 1000000 calls to malloc/calloc
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *  02-03-21    phud    Added CAST_OK to pointer returned from sbrk()
 *  95-03-29    jfs     Changed signature on malloc, calloc and realloc from
 *                        char * to void * to match system.
 *                      Put local definition of abort in to remove need for
 *                          including stdlib.h, which defines malloc, etc on
 *                          Apollo, not on SUN.
 *  02-Jun-94   alski   Made portable.
 *  15-Jul-93   JHP     Created
 */
#include <util/ltx_trans_path.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

#include "include/ltx_std.h"
#include "include/util.h"
#include "include/sts.hxx"

extern "C" void abort ();

#define PAGE_SIZE (64*1024)     /* amount of heap to allocate at a time */

/* 
 * Heap  
 */
static TEXT    *heap       = NULL;     /* first location in the heap */
static TEXT    *chp        = NULL;     /* current location in the heap */ 
static TEXT    *ehp        = NULL;     /* end of heap */
static LWORD   hp_offset   = 0;        /* current offset into the heap */
static LWORD   hp_size     = 0;        /* total amount of space allocated */

#define BEGIN_MARK  0xA5B4C3D2
#define END_MARK    0x1F2E3D4C

typedef struct 
    {
    BYTE    *addr;      /* address of allocated element */
    size_t  size;       /* size of allocated element (bytes) */
    WORD    flags;      /* flags about element */
    } ALLOC_INFO;

#define FREE    0x0001  /* element has been freed */

#define MAX_ALLOC   1000000     /* maximum number of alloc calls supported */

static ALLOC_INFO  *info;
static LCOUNT      num_alloc = 0;
static LCOUNT      rtn_cnt = 1;
EXPORT  LCOUNT      check_heap_freq = 1000;
EXPORT  BOOL        check_heap_verbose = YES;
EXPORT  VOID        *debug_alloc_ptr = NULL;

static VOID check_marks (ALLOC_INFO *info);
EXPORT  VOID check_heap();

/*-h    void *malloc (size) 
 * 
 *      size_t      size    - number of bytes to malloc
 * 
 *      Returns a pointer to the specified number of bytes
 */

void *malloc (size_t size)
{ 

    LWORD           num_bytes;
    LWORD           len_mapped; 
    char            *ptr;

    num_bytes = lwalign(size + 2 * sizeof (LWORD));

  /*initialize heap (if necessary)*/
    if (!heap) 
        {
        errno = 0;
        info = (CAST_OK ALLOC_INFO *) sbrk ((MAX_ALLOC * sizeof (ALLOC_INFO)) + PAGE_SIZE);
        if (errno)
            sts_die.error (UNIX_STS, "dbg_heap::malloc: sbrk (%d)", 
                           (MAX_ALLOC * sizeof (ALLOC_INFO)) + PAGE_SIZE);
        heap = (TEXT *) (info + MAX_ALLOC);
        chp = heap;
        ehp = heap + PAGE_SIZE;
        hp_offset = (MAX_ALLOC * sizeof (ALLOC_INFO)) + PAGE_SIZE;
        }

  /*Get more heap (if necessary)*/ 
    if ((chp + num_bytes) >= ehp) 
        { 
        if (num_bytes > PAGE_SIZE) 
            {
            errno = 0;
            chp = (TEXT *) sbrk ( (INT) num_bytes);
            if (errno)
                sts_die.error (UNIX_STS, "dbg_heap::malloc: sbrk (%d)", num_bytes);
            len_mapped = num_bytes;
            }
        else   
            {
            errno = 0;
            chp = (TEXT *) sbrk (PAGE_SIZE);
            if (errno)
                sts_die.error (UNIX_STS, "dbg_heap::malloc: sbrk (%d)", PAGE_SIZE);
            len_mapped = PAGE_SIZE;
            }
        ehp = chp + len_mapped;
        hp_offset += len_mapped;
        }

  /*fill in the alloc info*/
    info[num_alloc].addr = ((BYTE *) chp) + sizeof (LWORD);
    info[num_alloc].size = lwalign(size);
    info[num_alloc].flags = 0;
    ptr = (char *) info[num_alloc].addr;

  /*put in the begin and end marks*/
    *(CAST_OK LWORD *)chp = BEGIN_MARK;
    chp += sizeof (LWORD) + lwalign(size);
    *(CAST_OK LWORD *)chp = END_MARK;
    chp += sizeof (LWORD);

    hp_size += num_bytes; 
    num_alloc++;

    if (check_heap_freq && ((rtn_cnt++ % check_heap_freq) == 0))
        check_heap();

    if (debug_alloc_ptr == info[num_alloc-1].addr)
        fprintf (stderr, "Found debug_alloc_ptr %08X\n", debug_alloc_ptr);
    return (ptr);
}        
 
/*-h-   void free (void *)
 *
 *      void        *ptr        - pointer to free
 *
 *      frees the specified pointer.  Checks to insure that the marks are correct and
 *      that this pointer was previously allocated and not freed       
 */

void free (void *ptr)
{
    LCOUNT  i;
    WORD    *wptr;
    LCOUNT  j;

  /*search for ptr in allocated list*/
    for (i = 0; i < num_alloc; i++)
        if (ptr == info[i].addr)
            break;
    if (i >= num_alloc)
        {
        fprintf (stderr, "free: ptr %08X not allocated\n", ptr);
        abort();
        }

  /*check the marks*/
    check_marks (&info[i]);

  /*make sure that the ptr hasn't already been freed*/
    if (info[i].flags & FREE)
        {
        fprintf (stderr, "free: ptr %08X already freed\n", ptr);
        abort();
        }

  /*mark the space as freed*/
    info[i].flags |= FREE;
    for (j = info[i].size/2, wptr = (WORD *)ptr; --j >= 0; wptr++)
        *wptr = 0x5555;

    if (check_heap_freq && ((rtn_cnt++ % check_heap_freq) == 0))
        check_heap();
}

/*-h-   VOID check_marks (ALLOC_INFO *info)
 *
 *      ALLOC_INFO      *info       - space to check
 *
 *      checks the space for correct marks.  If there is an error, prints it and aborts
 */

VOID check_marks (ALLOC_INFO *info)
{
    LWORD   *p;

  /*check the beginning and ending marks*/
    p = (CAST_OK LWORD *) info->addr;
    if (p[-1] != BEGIN_MARK)
        {
        fprintf (stderr, "check_marks: BEGIN_MARK gone on ptr %08X (size %d)\n",
                 info->addr, info->size);
        abort();
        }
    p = (CAST_OK LWORD *) (info->addr + info->size);
    if (*p != END_MARK)
        {
        fprintf (stderr, "check_marks: END_MARK gone on ptr %08X (size %d)\n", 
                 info->addr, info->size);
        abort();
        }

  /*if the block is freed, make sure we haven't written to it*/
    if (info->flags & FREE)
        {
        LCOUNT  j;
        WORD    *wptr;

        for (j = info->size/2, wptr = (WORD *)info->addr; --j >= 0; wptr++)
            if (*wptr != 0x5555)
                {
                fprintf (stderr, "check_marks: freed pointer (%08X, size %d) has been written to\n",
                         info->addr, info->size);
                fprintf (stderr, "             value %04X at word offset %d\n",
                         *wptr, wptr - (WORD *) info->addr);
                abort();
                }
        }

}
        
/*-h-   void *calloc (unsigned nelem, size_t elem_size)
 *
 *      unsigned        nelem       - number of elements to allocate
 *      size_t          elem_size   - size of each element (bytes)
 *
 *      allocates the specified bytes using malloc and then clears them
 */

void *calloc (unsigned nelem, size_t elem_size)
{
    void *ptr;

    ptr = malloc (nelem * elem_size);
    memset (ptr, 0, nelem * elem_size);

    return (ptr);
}

/*-h-   void *realloc (void *ptr, size_t size)
 *
 *      void        *ptr        - pointer to realloc to new size
 *      size_t      size        - new size desired
 *
 *      changes the size of the block pointed to by ptr to size
 *      bytes and returns a pointer to the new block.  copies
 *      the contents of ptr to the new block
 */

void *realloc (void *ptr, size_t size)
{
    void    *nptr;
    LCOUNT  i;
    size_t  cpy_size;

  /*search for ptr in allocated list*/
    for (i = 0; i < num_alloc; i++)
        if (ptr == info[i].addr)
            break;
    if (i >= num_alloc)
        {
        fprintf (stderr, "free: ptr %08X not allocated\n", ptr);
        abort();
        }

  /*malloc the new one*/
    nptr = malloc (size);

  /*copy the old stuff to the new ptr*/
    cpy_size = info[i].size;
    if (size < cpy_size)
        cpy_size = size;
    memcpy (nptr, ptr, cpy_size);

  /*free the old one*/
    free (ptr);

    return (nptr);
}

/*-h-   VOID check_heap ()
 *
 *      checks all allocated and freed items in the heap for consistency
 */

VOID check_heap()
{
    LCOUNT  i;
    LCOUNT  free_cnt = 0, free_size = 0;
    LCOUNT  alloc_cnt = 0, alloc_size = 0;

    for (i = 0; i < num_alloc; i++)
        {
        if (info[i].flags & FREE)
            {
            free_cnt++;
            free_size += info[i].size;
            }
        else
            {
            alloc_cnt++;
            alloc_size += info[i].size;
            }
        check_marks (&info[i]);
        }

    if (check_heap_verbose)
        {
        printf ("check_heap: free items:    %5ld %7ld\n", free_cnt, free_size);
        printf ("            alloc items:   %5ld %7ld\n", alloc_cnt, alloc_size);
        }
}

