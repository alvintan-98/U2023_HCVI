// test_tbl.cxx  --  test table class 
 
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <time.h>

#include "include/ltx_std.h" 
#include "include/tbl.hxx" 
 
// Integer table
DEFINE_TBL (LCOUNT); 

// forward declarations
VOID error (TEXT *fmt, ...);
VOID check_table (LCOUNT max_size, LCOUNT init_size, LCOUNT grow_size, TBL_INDEX_TYP index_typ);
VOID check_bad_tbl (LCOUNT max_size, LCOUNT init_size, LCOUNT grow_size);
VOID check_bad_index (TBL &tbl, LCOUNT index);
VOID check_max_alloc (TBL &tbl, LCOUNT max_size, LCOUNT first_entry);

// 
// Globals 
// 
INT     errcnt = 0;     
BOOL    stop_on_error = YES; 
BOOL    debug = NO;
BOOL    timing = NO; 

/*-h-    VOID main() 
 * 
 *       Main for testing the table class 
 */
int main() 
{ 
  //STS     sts;

  //try various table sizes with index 0
    check_table (200, 100, 100, USE_INDEX_0); 
    check_table (500, 100, 150, USE_INDEX_0); 
    check_table (200, 10, 0, USE_INDEX_0);

  //try various table sizes without index 0
    check_table (200, 100, 100, SKIP_INDEX_0); 
    check_table (500, 100, 150, SKIP_INDEX_0); 
    check_table (200, 10, 0, SKIP_INDEX_0);
        
  //try bad table sizes
    check_bad_tbl (100, 200, 0); 
    check_bad_tbl (-1, 100, 100);
    check_bad_tbl (100, -1, 0);
    check_bad_tbl (100, -1, -1);

    printf ("%d errors encountered in test_tbl\n", errcnt);
} 
 
/*-h-   VOID check_bad_tbl (max_size, init_size, grow_size) 
 * 
 *      LCOUNT      max_size        - maximum size of table 
 *      LCOUNT      init_size       - initial size of table 
 *      LCOUNT      grow_size       - amount to grow by when size is exceeded 
 * 
 *      check_bad_tbl creates a table with the specified sizes.  The sizes 
 *      should be erroneous and cause an error message.  If they don't,  
 *      check_bad_tbl issues an error 
 */ 
 
VOID check_bad_tbl (LCOUNT max_size, LCOUNT init_size, LCOUNT grow_size) 
    { 
    TBL tbl (max_size, init_size, grow_size, SKIP_INDEX_0);
    if (tbl.good())
        error("ERROR: TBL (%d, %d, %d) worked without error\n", max_size, 
                init_size, grow_size);
    }
    
/*-h-   VOID check_table (max_size, init_size, grow_size, index_typ) 
 * 
 *      LCOUNT          max_size        - maximum size of table 
 *      LCOUNT          init_size       - initial size of table 
 *      LCOUNT          grow_size       - amount to grow by when size is exceeded 
 *      TBL_INDEX_TYP   index_typ       - use index 0? (USE_INDEX_0 or  
 *                                        SKIP_INDEX_0)
 *      check_table creates a table with the specified sizes and tests it 
 */ 
 
VOID check_table (LCOUNT max_size, LCOUNT init_size, LCOUNT grow_size,  
                  TBL_INDEX_TYP index_typ) 
{
    LCOUNT_TBL  tbl(max_size, init_size, grow_size, index_typ); 
    LCOUNT      index;
    STS         sts;
    LCOUNT      i;
    LWORD       time;
    LWORD       num_entries;
    INT         first_entry;
 
  //remember what time we started 
    time = clock();

  //make sure there are 0 allocated when we start 
    if (tbl.num_alloc() != 0) 
        error ("Initial number of allocations = %d (expected 0)\n", tbl.num_alloc());

  //determine the number of entries in the table
    num_entries = max_size; 
    first_entry = 0;
    if (index_typ == SKIP_INDEX_0) 
        {
        num_entries--;
        first_entry = 1; 
        }

  //make sure the max_alloc() method returns the right value
    check_max_alloc (tbl, max_size, first_entry);

  //fill up the table
    for (i = 1; i <= (signed)num_entries; i++) 
        { 
        index = tbl.alloc(sts);
        sts.clear();
        tbl.set(index, new (LCOUNT), sts);
        sts.clear();
        if (debug) 
            printf ("element %3d, index %3d, address %08X\n", (int)i, (int)index, (int)tbl[index]);
        *tbl[index] = index;
        check_max_alloc (tbl, max_size, first_entry);
        } 
    if (tbl.num_alloc() != (signed)num_entries) 
        error ("Full table num_alloc() = %d, expected %d\n", tbl.num_alloc(), num_entries); 
 
  //make sure that if we allocate indices by number that they are not available 
    for (i = -5; i < (max_size/5 + 10); i++) 
        {
        tbl.alloc (i, sts); 
        if (sts.ok()) 
            error ("Table allowed allocation of %d when table is full\n", i);
        sts.clear();
        }

    //make sure there is no more room in the table
    sts.clear();
    index = tbl.alloc (sts);
    if (sts.ok()) 
        error ("Table returned index %d when it should be full\n", index); 
 
  //make sure each value is at the correct index
    for (i = first_entry; i < max_size; i++) 
        if (*tbl[i] != i) 
            error ("While checking values, Expected %d, found %d\n", i, *tbl[i]);

  //free some indices 
    for (i = 5; i < max_size/5; i++)
        {
        sts.clear();
        tbl.free (i*5, sts);
        }
    if (tbl.num_alloc() != (signed)(num_entries - (i - 5)))
        error ("Table allocation = %d, expected %d\n", tbl.num_alloc(), 
               (num_entries - (i - 5))); 
 
  //make sure the max_alloc() method returns the right value
    check_max_alloc (tbl, max_size, first_entry);

  //order the freed indices and make sure that they are allocated in order 
    tbl.order_free_list();
    for (i = 5; i < max_size/5; i++) 
        {
        sts.clear();
        index = tbl.alloc(sts); 
        if (index != (i * 5))
            error ("Checking order free list, expected %d, found %d\n", i*5, index);
        } 

  //make sure the max_alloc() method returns the right value
    check_max_alloc (tbl, max_size, first_entry);

  //free some indices 
    for (i = 5; i < max_size/5; i++)
        {
        sts.clear();
        tbl.free (i*5, sts);
        }

  //make sure the max_alloc() method returns the right value
    check_max_alloc (tbl, max_size, first_entry);

  //make sure that out of bound values and unallocated indices are caught 
    check_bad_index (tbl, -1);
    check_bad_index (tbl, max_size);
    for (i = 5; i < max_size/5; i++) 
        check_bad_index (tbl, i*5);
    if (index_typ == SKIP_INDEX_0) 
        check_bad_index (tbl, 0);

  //reallocate each of the free indices
    for (i = 5; i < max_size/5; i++) 
        {
        sts.clear();
        tbl.set (index = tbl.alloc(sts), new (LCOUNT), sts); 
        *tbl[index] = index; 
        }

  //make sure the max_alloc() method returns the right value
    check_max_alloc (tbl, max_size, first_entry);

    //make sure there is no more room in the table
    sts.clear();
    index = tbl.alloc (sts);
    if (sts.ok()) 
        error ("Table returned index %d when it should be full\n", index); 
 
  //make sure each value is at the correct index
    for (i = first_entry; i < max_size; i++) 
        if (*tbl[i] != i) 
            error ("While checking values, Expected %d, found %d\n", i, *tbl[i]);

  //free some indices and then reallocate them by index
    for (i = 5; i < max_size/5; i++) 
        {
        sts.clear();
        tbl.free (i*5, sts);
        sts.clear();
        tbl.alloc (i*5, sts);
        sts.clear();
        tbl.set (i*5, new (LCOUNT), sts);        
        *tbl[i*5] = i * 5; 
        }         

    //make sure there is no more room in the table
    sts.clear();
    index = tbl.alloc (sts);
    if (sts.ok()) 
        error ("Table returned index %d when it should be full\n", index); 
 
  //make sure each value is at the correct index
    for (i = first_entry; i < max_size; i++) 
        if (*tbl[i] != i) 
            error ("While checking values, Expected %d, found %d\n", i, *tbl[i]);

  //empty out the entire table 
    for (i = first_entry; i < max_size; i++)
        {
        sts.clear();
        tbl.free (i, sts);
        }
    if (tbl.num_alloc() != 0) 
        error ("Empty table num_alloc() = %d (expected 0)\n", tbl.num_alloc());
 
  //make sure the max_alloc() method returns the right value
    check_max_alloc (tbl, max_size, first_entry);

  //fill up the table, allocating specific indices 
    LCOUNT_TBL tbl2(max_size, init_size, grow_size, index_typ); 
    for (index = first_entry; index < max_size; index++)
        {
        sts.clear();
        tbl2.alloc (index, sts);
        sts.clear();
        tbl2.set(index, new (LCOUNT), sts);        
        if (debug) 
            printf ("element %3d, index %3d, address %08X\n", (int)i, (int)index, (int)tbl2[index]);
        *tbl2[index] = index;
        if (tbl2.num_alloc() != (index - first_entry + 1)) 
            error ("num_alloc() = %d, expected %d\n", tbl2.num_alloc(), (index - first_entry + 1));
        } 
 
    //make sure there is no more room in the table
    sts.clear();
    index = tbl2.alloc (sts);
    if (sts.ok()) 
        error ("Table returned index %d when it should be full\n", index); 
 
  //make sure each value is at the correct index
    for (i = first_entry; i < max_size; i++) 
        if (*tbl2[i] != i) 
            error ("While checking values, Expected %d, found %d\n", i, *tbl2[i]);

  //how much time did we take 
    if (timing) 
        printf ("LCOUNT_TBL (%3d, %3d, %3d) test time = %d usecs\n",  
                 (int)max_size, (int)init_size, (int)grow_size, (int)clock() - (int)time);

} 

/*-h-   VOID check_max_alloc (TBL &tbl, LCOUNT max_size, LCOUNT first_entry) 
 * 
 *      TBL     &tbl        - table to check 
 *      LCOUNT  max_size    - maximum table size 
 *      LCOUNT  first_entry - minimum entry in table
 *
 *      checks the max_alloc() method by walking through the table, finding 
 *      the maximum allocated index and comparing it with that returned 
 *      by max_alloc().   
 */ 
 
VOID check_max_alloc (TBL &tbl, LCOUNT max_size, LCOUNT first_entry) 
{ 
    INT     i; 
    LCOUNT  mx = first_entry;
 
    for (i = 0; i < max_size; i++) 
        if (tbl[i]) 
            mx = i; 
 
    if (mx != tbl.max_alloc()) 
        error ("check_max_alloc: max_alloc() = %d, actual = %d\n",  
               tbl.max_alloc(), mx); 
}

/*-h-   VOID check_bad_index (tbl, index) 
 * 
 *      TBL     &tbl        - table to check 
 *      LCOUNT  index       - index that should be bad 
 * 
 *      check_bad_index looks up, tries to set, and frees index in tbl.  An error is 
 *      generated if any are allowed by tbl 
 */ 
 
VOID check_bad_index (TBL &tbl, LCOUNT index) 
{ 
    STS             sts; 
    static LCOUNT  val;

  //check setting a value 
    tbl.set (index, &val, sts);
    if (sts.ok()) 
        error ("Bad index (%d) to tbl.set() accepted in check_bad_index\n", index);

  //check accessing the value
    if (tbl[index])
        error ("Bad index (%d) to tbl[] accepted in check_bad_index\n", index);

  //check freeing the value 
    sts.clear();
    tbl.free (index, sts);
    if (sts.ok()) 
        error ("Bad index (%d) to tbl.free() accepted in check_bad_index\n", index);
 
}

/*-h-   VOID error (fmt, fmt_args...) 
 * 
 *      TEXT            *fmt        - printf style format string 
 *      <any_type>      fmt_args    - arguments to format string 
 *
 *      error() prints out the error message to standard error.  It keeps track 
 *      of the number of errors found. 
 */ 

VOID error (TEXT *fmt, ...) 
{
    TEXT        **arg = &fmt;
//     status_$t   sts;

    fprintf (stderr, fmt, arg[1], arg[2], arg[3], arg[4]); 
    errcnt++;
    if (stop_on_error) 
        { 
//         sts.all = STS_ERROR;
//         pfm_$error_trap (sts);  // save a traceback
        } 
     
}
