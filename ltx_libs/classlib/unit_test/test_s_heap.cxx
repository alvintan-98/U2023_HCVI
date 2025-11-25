/* 
 *  test_s_heap.cxx  --  test the single sized heap manager 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  1-Mar-91    JHP     Created 
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
#include "include/s_heap.hxx" 
#include "include/list.hxx"
#include "include/indent_strm.hxx"
#include "include/test.hxx"
 
// single size heap 
S_HEAP outer_heap;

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
                    { return (outer_heap.malloc (sz)); } 
    VOID        *operator new (size_t sz, S_HEAP &heap)
                    { return (heap.malloc (sz)); } 
    VOID        operator delete (VOID *p) 
                    { STS sts; outer_heap.free (p, sts); }
    };

 
DEFINE_LIST (THEAP *, THEAP_PLIST, NULL);

BOOL    verbose = NO;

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

  //run the whole test with debugging on (doesn't affect actual operation)
    outer_heap.debug_state (YES); 
 
  //allocate an element from the normal heap
    t1 = new THEAP_1 (-75);     

  //allocate 400 elements 
    for (i = 1; i <= 400; i++) 
        list.append (new THEAP (i));                  
    if (verbose) 
        { 
        indent_stdout.printf ("Heap after allocate 400 items:\n"); 
        indent_stdout.push_indent();        
        outer_heap.dump (indent_stdout); 
        indent_stdout.pop_indent(); 
        } 
                 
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
    if (verbose) 
        { 
        indent_stdout.printf ("Heap after deallocate 200 items:\n"); 
        indent_stdout.push_indent();        
        outer_heap.dump (indent_stdout); 
        indent_stdout.pop_indent(); 
        } 
 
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
    if (verbose) 
        { 
        indent_stdout.printf ("Heap after reallocate and add 200 items:\n"); 
        indent_stdout.push_indent();        
        outer_heap.dump (indent_stdout); 
        indent_stdout.pop_indent(); 
        } 
 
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
          
  //test debug_state() 
    THEAP stack_t (24);
    outer_heap.free (&stack_t, sts);
    sprintf (err, "block %08X not allocated from this heap\n", (int)&stack_t); 
    check_sts (sts, STS_ERROR, err);
    sts.clear();
    THEAP *testt = new THEAP (1);  
    outer_heap.free (testt, sts); 
    outer_heap.free (testt, sts); 
    sprintf (err, "block %08X already freed in S_HEAP::debug_free\n", (int)testt);
    check_sts (sts, STS_ERROR, err);

  //delete everything from the heap 
    for (i = 0; i < list.len(); i++) 
        delete (list[i]);
    if (verbose) 
        { 
        indent_stdout.printf ("Heap after all entries deallocated:\n"); 
        indent_stdout.push_indent();        
        outer_heap.dump (indent_stdout); 
        indent_stdout.pop_indent(); 
        } 

    printf ("%d errors encountered in test_s_heap\n", errcnt);
    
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
