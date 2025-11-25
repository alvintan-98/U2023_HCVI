/* 
 *  test_small_heap.cxx  --  test the small object heap manager 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  5-Mar-91    JHP     Created 
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
#include "include/small_heap.hxx" 
#include "include/list.hxx"
#include "include/indent_strm.hxx"
#include "include/test.hxx"
#include "include/ll.hxx"
 
// single size heap 
SMALL_HEAP  heap1;
SMALL_HEAP  heap2;

// test object for heap -- normal allocation 
class THEAP_1 { 
public: 
    INT         arr[100];  

    CONSTRUCTOR THEAP_1 (INT val); 
    VOID        compare (INT val);
    };


// test object for heap 
class THEAP : public THEAP_1 { 
public: 
    CONSTRUCTOR THEAP (INT val): THEAP_1 (val) {}
    VOID        *operator new (size_t sz) 
                    { return (heap1.malloc (sz)); } 
    VOID        *operator new (size_t sz, SMALL_HEAP &heap)
                    { return (heap.malloc (sz)); } 
    VOID        operator delete (VOID *p) 
                    { STS sts; heap1.free (p, sts); }
    };

 
DEFINE_LIST (THEAP *, THEAP_PLIST, NULL);

class BENTRY : public LL_ENTRY {  
public: 
    BYTE    *p;     // pointer to bytes allocated from heap 
    BYTE    val;    // value that should be in each element of p 
    INT     len;    // length of p (bytes) 
 
    CONSTRUCTOR BENTRY (BYTE *p_val, INT value, INT length) 
                    { 
                    p = p_val; 
                    val = value & 0xFF; 
                    len = length; 
                    }
    };    

BOOL    verbose = YES;

DEFINE_LL (BENTRY);

// 
// forward declarations 
//
VOID test_varying_sizes (SMALL_HEAP &heap);
VOID dump_heap (TEXT *str);
VOID check_alloc (BENTRY_LL &ll); 
 
/*-h-   VOID main() 
 * 
 *      main for test single size heap 
 */ 
 
int main() 
{ 
    THEAP_1     *t1;
    THEAP_1     *t2;
    THEAP_PLIST list;    
    INT         i;
    STS         sts;
    TEXT        err[100];
    THEAP       *t;

#ifdef top
    heap.debug_state (YES);
    t = new THEAP (1); 
    heap.free (t, sts); 
    heap.free (t, sts); 
    sprintf (err, "block %08X already freed in SMALL_HEAP::free\n", ((BYTE *)t) - 4);
    check_sts (sts, STS_ERROR, err);
#endif 

    if (!verbose) 
        printf ("Warning: This test takes a fairly long time\n");

  //allocate an element from the normal heap
    t1 = new THEAP_1 (-75);     

  //allocate 400 elements 
    for (i = 1; i <= 400; i++) 
        list.append (new THEAP (i));                  
    dump_heap ("heap after allocate 400 items:");
                 
  //allocate another element from the normal heap 
    t2 = new THEAP_1 (3456);

  //make sure all of the elements have the correct values 
    t1->compare (-75); 
    t2->compare (3456); 
    for (i = 0; i < list.len(); i++) 
        list[i]->compare (i+1); 
 
  //free up half of the elements 
    for (i = 0; i < list.len(); i += 2) 
        { 
        delete (list[i]); 
        list[i] = NULL; 
        } 
    dump_heap ("Heap after deallocate 200 items:"); 
 
  //make sure all of the elements left have their correct values 
    t1->compare (-75); 
    t2->compare (3456); 
    for (i = 0; i < list.len(); i++) 
        if (list[i])
            list[i]->compare (i+1); 
 
  //reallocate all of the deleted elements with new values 
    for (i = 0; i < list.len(); i++) 
        if (!list[i]) 
            list[i] = new THEAP((i+1)*2);
 
  //add 200 more elements on the end 
    for (i = (INT) list.len(); i < 600; i++) 
        list.append (new THEAP (i)); 
    dump_heap ("Heap after reallocate and add 200 items:"); 
 
  //make sure all of the elements have their correct values 
    t1->compare (-75); 
    t2->compare (3456); 
    for (i = 0; i < list.len(); i++) 
        {
        if (i < 400) 
            { 
            if (i & 0x01) 
                list[i]->compare (i + 1);
            else 
                list[i]->compare (2*(i+1));
            } 
        else  
            list[i]->compare (i);
        } 
          
  //delete everything from the heap 
    for (i = 0; i < list.len(); i++) 
        delete (list[i]);
    dump_heap ("Heap after everything is freed:");

  //test various sizes in heaps 
    test_varying_sizes (heap1);

  //test debug_state() 
    heap1.debug_state (YES); 
    t = new (heap2) THEAP (1);
    heap1.free (t, sts);
    sprintf (err, "block %08X not allocated from this heap\n", (int)((BYTE *)t) - 4);
    check_sts (sts, STS_ERROR, err);
    sts.clear();
    t = new THEAP (1); 
    heap1.free (t, sts); 
    heap1.free (t, sts); 
    sprintf (err, "block %08X already freed in SMALL_HEAP::free\n", (int)((BYTE *)t) - 4);
    check_sts (sts, STS_ERROR, err);

    printf ("%d errors encountered in test_small_heap\n", errcnt);
    
}

/*-h-   VOID test_varying_sizes (heap) 
 * 
 *      SMALL_HEAP      &heap       - heap to allocate from 
 * 
 *      test_varying_size() allocates elements of every size from the heap 
 *      makes sure that they are allocated and freed correctly 
 */ 
 
VOID test_varying_sizes (SMALL_HEAP &heap)
{ 
    INT         i; 
    INT         j; 
    INT         k;
    BYTE        *p; 
    BENTRY_LL   ll;
    BENTRY      *b;
    STS         sts;
    const INT   NUM_ELEM = 50;
    const INT   MAX_SIZE = 600;     // greater than 512 to check normal new()

  //allocate 50 elements of every size from 1 to 600 
    for (i = 1; i <= NUM_ELEM; i++) 
        {
        for (j = 1; j <= MAX_SIZE; j++) 
            { 
            p = (BYTE *) heap.malloc (j); 
            for (k = 0; k < j; k++) 
                p[k] = j; 
            ll.append (new BENTRY (p, j, j));
            }            
        if (verbose)
            printf ("Completed %d allocations\n", i); 
        }
    dump_heap ("\nAllocated 50 elements of each size from 1 to 1024:"); 
    check_alloc (ll);

  //deallocate half of each size 
    for (i = 1; i <= NUM_ELEM/2; i++)
        {
        for (j = 1; j <= MAX_SIZE; j++) 
            { 
            b = ll.del_head(); 
            heap.free (b->p, sts);
            delete (b); 
            } 
        if (verbose)
            printf ("Completed %d deallocations\n", i); 
        }
    dump_heap ("\nDeallocated half the elements of each size:");
    check_alloc (ll); 
 
  //reallocate the freed half
    for (i = 1; i <= NUM_ELEM/2; i++) 
        {
        for (j = 1; j <= MAX_SIZE; j++) 
            { 
            p = (BYTE *) heap.malloc (j); 
            for (k = 0; k < j; k++) 
                p[k] = j + 1; 
            ll.append (new BENTRY (p, j+1, j));
            }            
        if (verbose)
            printf ("Completed %d allocations\n", i); 
        }
    dump_heap ("\nReallocated each deallocated object:"); 
    check_alloc (ll);

} 

/*-h-   VOID check_alloc (ll) 
 * 
 *      BENTRY_LL       &ll         - list of allocated entries 
 * 
 *      check_alloc checks the list to insure that all the entries are 
 *      correct 
 */ 
 
VOID check_alloc (BENTRY_LL &ll) 
{ 
    BENTRY  *b; 
    INT     i;
    BYTE    *p; 
    BYTE    val;
    INT     j;
 
    for (j = 0, b = ll.iterate(); b; b = ll.next()) 
        { 
        for (p = b->p, val = b->val, i = b->len; --i >= 0; p++) 
            if (*p != val)
                error ("expected %d, found %d at offset %d\n", b->val, *p, 
                       (p - b->p)); 
        if ((b->len == 1) && verbose) 
            printf ("Finished %d sets in check_alloc\n", j++); 
        } 
 
}

/*-h-   VOID dump_heap (str) 
 * 
 *      TEXT        *str        - description string for current state of heap
 * 
 *      dumps current heap to standard out
 */ 
 
VOID dump_heap (TEXT *str) 
{ 
    if (verbose) 
        { 
        indent_stdout.printf ("%s\n", str); 
        indent_stdout.push_indent();        
        heap1.dump (indent_stdout); 
        indent_stdout.pop_indent(); 
        } 
} 

/*-h-   CONSTRUCTOR THEAP_1::THEAP_1 (val) 
 * 
 *      INT     val     - value to place into arr
 * 
 *      Creates a THEAP element.  Every entry in the array is set to 
 *      val 
 */ 
 
CONSTRUCTOR THEAP_1::THEAP_1 (INT val) 
{ 
    for (LCOUNT i = 0; i < 100; i++) 
        arr[i] = val; 
}  
 
/*-h-   VOID THEAP_1::compare (val) 
 * 
 *      INT     val     - value to compare to internal arr 
 * 
 *      compare compares each element in the internal arr and makes sure 
 *      that each element matches 
 */ 
 
VOID THEAP_1::compare (INT val) 
{ 
    for (LCOUNT i = 0; i < 100; i++) 
        if (arr[i] != val) 
            error ("THEAP: expected %d, found %d at offset %d\n", val, arr[i], i); 
} 
