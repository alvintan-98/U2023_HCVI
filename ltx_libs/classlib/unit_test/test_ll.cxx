/* 
 *
 * test_ll.cxx - simple test for the list class 
 *
 *          Copyright 1990, 1991, LTX Corporation, Westwood MA
 *                      All rights reserved.
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 *  20-Aug-91   sherryl added more tests for replace
 *  17-Jun-91   sherryl added tests for replace
 *  17-May-91   sherryl added tests for append_list
 *  earlier     ???     created
 */
 
#include <util/ltx_trans_path.h>
#include <stdio.h>  
#include <string.h>
#include <stdlib.h>

#include "include/ltx_std.h"
#include "include/genutil.hxx"
#include "include/f_strm.hxx"
#include "include/ll.hxx"
#include "include/sts.hxx"
#include "include/status.h"

INT         errcnt = 0;
BOOL        stop_on_error = YES;

// 
// Globals used to check the print routine 
//
F_STRM      print_strm; 
STS         print_sts; 
INT         print_val; 
INT         print_val_max;

// 
// items to put in list 
// 
class TEST_VAL : public LL_ENTRY 
    {
public:
    INT     val; 
    TEXT    strval[50]; 
            TEST_VAL() 
                { init(); }
            TEST_VAL (INT i) 
                { val = i; sprintf (strval, "%d", i); }
    INT     compare (const LL_ENTRY *entry)
            
        {
            if (!entry)
            {
                fprintf(stderr, "Warning: in TEST_VAL::compare(), entry is null\n");
                return val;
            }
                
            // For Sun WS compiler: dynmaic_cast only works on a non-const obj
            const TEST_VAL *temp = dynamic_cast<TEST_VAL *>(const_cast<LL_ENTRY *>(entry));
            if ( temp )
                return (temp->val - val);
            else
            {
                fprintf (stderr,"ERROR: in TEST_VAL::compare(), dynamic_cast failed\n");
                return val;
            }
        } 
    INT     compare (INT eval) 
                { return (eval - val); } 
    INT     compare (TEXT *str) 
                { return (strcmp(str, strval)); } 
    VOID    print (STRM &strm, STS &sts);
    VOID    init() 
                {val = 0; strval[0] = '\0'; }
private:
	INT     compare (void*, unsigned short) 
                { return (-1); } 
    };
 
// 
// TEST_VAL list 
// 
DEFINE_LL (TEST_VAL);

// 
// Forward Declarations 
// 
VOID error (TEXT *fmt, ...);
VOID empty_append (TEST_VAL_LL &list, INT cnt);
VOID test_sort (TEST_VAL_LL &list, INT cnt);
VOID test_replace (TEST_VAL_LL &list, INT cnt);
VOID test_find_entry (TEST_VAL_LL &list);
VOID fill_list (TEST_VAL_LL &list, INT start_val, INT incr_val, INT stop_val);
VOID test_delete (TEST_VAL_LL &list);
VOID check_list (TEST_VAL_LL &list, INT start_val, INT incr_val, INT stop_val);
VOID test_array (TEST_VAL_LL &list);
VOID test_append_list (INT cnt1, INT cnt2);

/*-h-   VOID main () 
 * 
 *      tests the linked list class fairly thoroughly
 */  

int 
main() 
{ 
    STS         sts;
    TEST_VAL_LL list;
    TEST_VAL    *ti;

  //test some bad values 
    list.append (NULL); 
    if (list.size() != 0) 
        error ("ERROR, size = %d after appending a NULL pointer\n"); 
    list.insert (NULL);
    if (list.size() != 0) 
        error ("ERROR, size = %d after inserting a NULL pointer\n"); 
    list.insert_sorted (NULL) ;
    if (list.size() != 0) 
        error ("ERROR, size = %d after inserting a NULL pointer\n");  
    list.append (new TEST_VAL(1));
    ti = list.find (NULL);
    if (ti) 
        error ("ERROR, find returned %08X when asked to find a NULL pointer\n", 
                ti);
    ti = list.del (NULL);
    if (ti) 
        error ("ERROR, del returned %08X when asked to del a NULL pointer\n", 
                ti);
    list.del_head();        

    sts.clear();
    list.replace (NULL, NULL, sts) ;
    if ( sts.ok() )
        error ("ERROR, no error returned when replacing null entities.\n");  

    test_sort (list, 100);
    test_replace (list, 6);

    TEST_VAL *lhead = list.head();
    TEST_VAL *ltail = list.tail();
    sts.clear();
    list.replace (lhead, ltail, sts) ;
    if ( sts.ok() )
        error ("ERROR, no error returned when replacing entry with entry already on list.\n");  

    empty_append (list, 100);
    empty_append (list, 0); 
    empty_append (list, 999); 
    
  //test print routine 
    print_val = 1; 
    print_val_max = 100; 
    empty_append (list, 100); 
    list.print (print_strm, print_sts); 
    if ((print_val - 1) != print_val_max) 
        error ("ERROR: expected %d print values, found %d\n", print_val_max, 
                print_val);  
 
  //test finding items in the list  
    test_find_entry (list);

  //test deleting items in the list 
    test_delete (list);

  //test the array operator 
    test_array (list);

  //test append_list
    test_append_list(50,50);

    printf ("%d errors encountered in test_ll\n", errcnt);
}
 
/*-h-   VOID test_array (list) 
 * 
 *      TEST_VAL_LL     &list       - list to use for test 
 * 
 *      test_array empties the list, fills it with some values and makes sure 
 *      that the array operator returns them in the correct order 
 */ 
 
VOID test_array (TEST_VAL_LL &list) 
{ 
  //delete everything from the list 
    while (list.del (list.top()))
        ; 
 
  //fill the list from 1 to 100 
    fill_list (list, 1, 1, 100);
        
  //check each item 
    for (INT i = 1; i <= 100; i++) 
        { 
        if (list[i-1]->val != i) 
            error ("Error accessing list[%d]: expected %d, found %d\n", i-1, i,  
                    list[i-1]->val); 
        } 
 
  //make sure any other items return NULL 
    if (list[-1]) 
        error ("ERROR: list[-1] returned %08X\n", list[-1]); 
    if (list[100]) 
        error ("ERROR: list[max+1] returned %08X\n", list[100]);
 
}

/*-h-   VOID test_delete (list) 
 * 
 *      TEST_VAL_LL     &list       - list to use for test 
 * 
 *      test_delete empties the list, fills it with some values and deletes 
 *      them all.  It deletes the values using LL_ENTRY *, LL_ENTRY &, INT,  
 *      and TEXT * versions of delete() 
 */ 
 
VOID test_delete (TEST_VAL_LL &list) 
{ 
    TEST_VAL    *ti1; 
    TEST_VAL    *ti2;
    INT         i; 
    TEXT        msg[20];

  //delete everything from the list 
    while (list.del_head()) 
        ;

  //fill up the list 
    fill_list (list, 1, 1, 100); 
 
  //delete the first and last items by integer and check the list 
    ti1 = list.del (1); 
    ti2 = list.del (100); 
    check_list (list, 2, 1, 99); 
 
  //put the items back and check the list again 
    list.insert (ti1); 
    list.append (ti2); 
    check_list (list, 1, 1, 100); 
 
  //delete everything in the list by integer 
    for (i = 1; i <= 100; i++) 
        list.del(i); 
    check_list (list, 0, 1, -1);    

  //refill the list 
    fill_list (list, 1, 1, 100);

  //delete the first and last items by string and check the list 
    ti1 = list.del ("1"); 
    ti2 = list.del ("100"); 
    check_list (list, 2, 1, 99); 
 
  //put the items back and check the list again 
    list.insert (ti1); 
    list.append (ti2); 
    check_list (list, 1, 1, 100); 
 
  //delete everything in the list by string
    for (i = 1; i <= 100; i++) 
        { 
        sprintf (msg, "%d", i);
        list.del (msg);  
        }
    check_list (list, 0, 1, -1);    

  //refill the list 
    fill_list (list, 1, 1, 100);

  //delete the first and last items by entry and check the list 
    ti1 = list.del (TEST_VAL(1)); 
    ti2 = list.del (TEST_VAL(100)); 
    check_list (list, 2, 1, 99); 
 
  //put the items back and check the list again 
    list.insert (ti1); 
    list.append (ti2); 
    check_list (list, 1, 1, 100); 
 
  //delete everything in the list by entry
    for (i = 1; i <= 100; i++) 
        { 
        list.del (TEST_VAL(i));  
        }
    check_list (list, 0, 1, -1);    

  //refill the list 
    fill_list (list, 1, 1, 100);

  //delete the first and last items by pointer and check the list 
    ti1 = list.del (list.find (1)); 
    ti2 = list.del (list.find(100)); 
    check_list (list, 2, 1, 99); 
 
  //put the items back and check the list again 
    list.insert (ti1); 
    list.append (ti2); 
    check_list (list, 1, 1, 100); 
 
  //delete everything in the list by pointer
    for (i = 1; i <= 100; i++) 
        { 
        list.del (list.find (i));  
        }
    check_list (list, 0, 1, -1);    

  //refill the list 
    fill_list (list, 1, 1, 100);

  //delete the first and last items with del_head() and del_tail() and check the list
    ti1 = list.del_head(); 
    ti2 = list.del_tail(); 
    check_list (list, 2, 1, 99); 
 
  //put the items back and check the list again 
    list.insert (ti1); 
    list.append (ti2); 
    check_list (list, 1, 1, 100); 
 
  //delete everything in the list with del_tail() 
    while (list.del_tail()) 
        ;
    check_list (list, 0, 1, -1);    

}

/*-h-   VOID test_find_entry (list) 
 * 
 *      TEST_VAL_LL     &list       - list to use for test 
 * 
 *      test_find_entry empties the list, and adds some values to it and makes 
 *      sure that they can be found again 
 */ 
 
VOID test_find_entry (TEST_VAL_LL &list)
{
    TEST_VAL    *ti; 
    TEST_VAL    *val_arr[101]; 
    INT         i; 
    TEXT        msg[20];
 
  //delete everything from the list 
    while (list.del_head()) 
        ;

  //fill up the list and keep track of each value
    for (i = 1; i <= 100; i++) 
        { 
        ti = new TEST_VAL; 
        ti->val = i; 
        sprintf (ti->strval, "%d", i);
        list.append (ti); 
        val_arr[i] = ti; 
        }

  //search for each one and make sure it matches
    for (i = 1; i <= 100; i++) 
        { 
      //look it up as an integer
        ti = list.find (i); 
        if (ti != val_arr[i]) 
            error ("ERROR: looking up %d, expected %08X, found %08X\n", i, 
                   ti, val_arr[i]); 
 
      //look it up as a string
        sprintf (msg, "%d", i);
        ti = list.find (msg); 
        if (ti != val_arr[i]) 
            error ("ERROR: looking up %d, expected %08X, found %08X\n", i, 
                   ti, val_arr[i]); 

 
      //look it up as an entry 
        ti = list.find (TEST_VAL (i)); 
        if (ti != val_arr[i]) 
            error ("ERROR: looking up %d, expected %08X, found %08X\n", i, 
                   ti, val_arr[i]); 
        }

}

/*-h-   VOID test_sort (list, cnt) 
 * 
 *      TEST_VAL_LL     *list       - list to sort into 
 *      INT             cnt         - number of items to add to list 
 * 
 *      test_sort uses insert_sorted() to insert cnt items in to the list. 
 *      It then iterates through the list to insure that the items are in the 
 *      correct order.  It empties the list before using it 
 */ 
 
VOID test_sort (TEST_VAL_LL &list, INT cnt)
{ 
    TEST_VAL    *ti; 
    INT         i;

  //delete every item currently in the list
    while (list.del_head()) 
        ;

  //put half the items into the list in forward order 
    for (i = 2; i <= cnt; i += 2) 
        { 
        ti = new TEST_VAL; 
        ti->val = i;
        list.insert_sorted (ti); 
        }

  //make sure there are cnt items in the list 
    if (list.size() != cnt/2) 
        error ("Error in creating sorted list: expected %d items, found %d\n", cnt/2, list.size()); 
 
  //walk through the list and make sure the entries are sorted*/ 
    for (i = 2, ti = list.iterate(); ti; ti = list.next(), i += 2) 
        { 
        if (ti->val != i) 
            error ("Error in iterating sorted list: expected %d, found %d\n", i, ti->val); 
        } 
    i = (i - 2) / 2;
    if (i != cnt/2) 
        error ("Error in iterating sorted list: expected %d items, found %d\n", cnt/2, i); 
    
  //add the other half of the items 
    for (i = 1; i <= cnt; i += 2)
        { 
        ti = new TEST_VAL; 
        ti->val = i;
        list.insert_sorted (ti); 
        }

  //make sure there are cnt items in the list 
    if (list.size() != cnt) 
        error ("Error in creating sorted list: expected %d items, found %d\n", cnt, list.size()); 
 
  //walk through the list and make sure the entries are sorted*/ 
    for (i = 1, ti = list.iterate(); ti; ti = list.next(), i++) 
        { 
        if (ti->val != i) 
            error ("Error in iterating sorted list: expected %d, found %d\n", i, ti->val); 
        } 
    i--;
    if (i != cnt) 
        error ("Error in iterating sorted list: expected %d items, found %d\n", cnt, i); 
 
}
    
/*-h-   VOID print_list (list, cnt) 
 * 
 *      TEST_VAL_LL     *list       - list to sort into 
 *      INT             cnt         - number of items to add to list 
 *
 *      Prints the values in the list. 
 */ 
 
VOID print_list (TEST_VAL_LL &list)
{ 
    TEST_VAL    *ti; 

    printf ("The current values are:\n");
    for ( ti = list.iterate(); ti; ti = list.next() )
        printf ("\t%d\n",ti->val);
}
    
/*-h-   VOID test_replace (list, cnt) 
 * 
 *      TEST_VAL_LL     *list       - list to sort into 
 *      INT             cnt         - number of items to add to list 
 * 
 *      test_replace uses insert_sorted() to insert cnt items in to the list. 
 *      It then replaces the middle entry and checks to see that the list is still intact.
 *      Replacing the head, tail and iter members are also tested.
 *      It empties the list before using it 
 */ 
 
VOID test_replace (TEST_VAL_LL &list, INT cnt)
{ 
    TEST_VAL    *ti; 
    TEST_VAL    *replace_ti; 
    TEST_VAL    *replace_ti1; 
    TEST_VAL    *replace_ti2; 
    TEST_VAL    *replace_ti3; 
    INT         i;
    STS         sts;

  //delete every item currently in the list
    while (list.del_head()) 
        ;

  //put items into the list in forward order 
    for (i = 1; i <= cnt; i++ ) 
        { 
        ti = new TEST_VAL; 
        ti->val = i;
        list.insert_sorted (ti); 
        }

  //make sure there are cnt items in the list 
    if (list.size() != cnt) 
        error ("Error in creating sorted list: expected %d items, found %d\n", cnt, list.size()); 
 
  //find the middle entry and replace it with a value twice the cnt
    for (i = 1, ti = list.iterate(); i < cnt/2 ; ti = list.next(), i++) 
        ;

#ifdef DEBUG
    printf ("The original list.  ");
    print_list ( list );
#endif

    replace_ti = new TEST_VAL; 
    replace_ti->val = cnt*2;
    list.replace (ti, replace_ti, sts); 
    if ( !sts.ok () )
        error ("Error replacing middle item\n");
#ifdef DEBUG
    printf ("Replaced middle entry.  ");
    print_list ( list );
#endif

  // now check that all entries are in order except the middle
    for (i = 1, ti = list.iterate(); i < cnt ; ti = list.next(), i++) 
        {
        if ( i == cnt/2 )
            {
            if (ti->val != cnt*2) 
                error ("Error in replacing entry: expected %d, found %d\n", cnt*2, ti->val); 
            }
        else
            if (ti->val != i) 
                error ("Error in iterating sorted list: expected %d, found %d\n", i, ti->val); 
        } 

  // check replacing the head of the list
    replace_ti1 = new TEST_VAL; 
    replace_ti1->val = 777;
    ti = list.head();
    list.replace (ti, replace_ti1, sts); 
    if ( !sts.ok () )
        error ("Error replacing head\n");
#ifdef DEBUG
    printf ("Replaced head.  ");
    print_list ( list );
#endif

  // check replacing the tail of the list
    replace_ti2 = new TEST_VAL; 
    replace_ti2->val = 888;
    ti = list.tail();
    list.replace (ti, replace_ti2, sts); 
    if ( !sts.ok () )
        error ("Error replacing tail\n");
#ifdef DEBUG
    printf ("Replaced tail.  ");
    print_list ( list );
#endif

  // check replacing the current iteration, in this case the second item
    replace_ti3 = new TEST_VAL; 
    replace_ti3->val = 999;
    ti = list.iterate();
    ti = list.next();
    list.replace (ti, replace_ti3, sts); 
    if ( !sts.ok () )
        error ("Error replacing iter\n");
#ifdef DEBUG
    printf ("Replaced iter.  ");
    print_list ( list );
#endif

}
    
/*-h-   VOID empty_append (list, cnt) 
 * 
 *      TEST_VAL_LL     &list       - list to empty and append 
 *      INT             cnt         - number of entries to place in list 
 * 
 *      empty_append deletes any entries currently in the list and then 
 *      appends cnt entries to the list.  It then iterates the list and makes 
 *      sure that the entries are there
 */      
 
VOID empty_append (TEST_VAL_LL &list, INT cnt) 
{ 
    TEST_VAL    *ti;
    INT         i; 

  //delete every item currently in the list 
    while (list.del_head()) 
        ;

  //add integer values 1 to cnt to list
    for (i = 1; i <= cnt; i++) 
        { 
        ti = new TEST_VAL; 
        ti->val = i; 
        list.append (ti); 
        }        
 
  //make sure there are cnt items in the list 
    if (list.size() != cnt) 
        error ("Error in creating list: expected %d items, found %d\n", cnt, list.size()); 
    
  //run through the list and make sure each value is correct
    for (i = 1, ti = list.iterate(); ti; ti = list.next(), i++) 
        { 
        if (ti->val != i) 
            error ("Error in iterating list: expected %d, found %d\n", i, ti->val); 
        } 
    i--;
    if (i != cnt) 
        error ("Error in iterating list: expected %d items, found %d\n", cnt, i); 
} 
/*-h-   VOID test_append_list ( cnt1, cnt2) 
 * 
 *      INT             cnt1         - number of entries to place in list 1
 *      INT             cnt2         - number of entries to place in list 2
 * 
 *      test_append_list creates two lists of the specified length and then
 *      appends the second to the first.  It makes sure that the second list
 *      is really empty and that the first list has cnt1+cnt2 entries.
 */      
 
VOID test_append_list ( INT cnt1, INT cnt2) 
{ 
    TEST_VAL_LL list1;
    TEST_VAL_LL list2;
    TEST_VAL    *ti;
    INT         i; 
    INT         total = cnt1+cnt2;

  //add integer values 1 to cnt1 to list1
    for (i = 1; i <= cnt1; i++) 
        { 
        ti = new TEST_VAL; 
        ti->val = i; 
        list1.append (ti); 
        }        
 
  //add integer values cnt+1 to cnt2 to list2
    for (i = cnt1+1; i <= total; i++) 
        { 
        ti = new TEST_VAL; 
        ti->val = i; 
        list2.append (ti); 
        }        
 
  //append the second list to first
    list1.append_list( &list2);

  //make sure there are total items in the list1
    if (list1.size() != total) 
        error ("Error in appending list: expected %d items, found %d\n", total, list1.size()); 
    
  //make sure that list2 is empty
    if (list2.size() != 0) 
        error ("Error in deleting appended list: expected 0 items, found %d\n", list2.size()); 

  //check the list
    check_list( list1, 1, 1, total);

  //delete all the elements before going out of scope
    while (!list1.empty())
        delete list1.del_head();

  //make sure that list1 is empty
    if (list1.size() != 0) 
        error ("Error in deleting list: expected 0 items, found %d\n", list1.size()); 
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
 
/*-h-   VOID TEST_VAL::print (strm, sts) 
 * 
 *      STRM        &strm       - stream to print to 
 *      STS         &sts        - returned status 
 * 
 *      print checks strm and sts against the globals print_strm and print_sts 
 *      and makes sure that they are the same.  It checks the order of items to 
 *      be printed by checking val.  Val should increment from print_val to  
 *      print_val_max.  If there is an error it calls error() 
 */ 
 
VOID TEST_VAL::print (STRM &strm, STS &sts) 
{ 
    if (&strm != &print_strm) 
        error ("ERROR: STRM does not match in TEST_VAL::print\n"); 
 
    if (&sts != &print_sts) 
        error ("ERROR: STS does not match in TEST_VAL::Print\n"); 
 
    if (val != print_val) 
        error ("ERROR: expected val %d, found %d in TEST_VAL::print\n", print_val, 
               val); 
 
    if (print_val > print_val_max) 
        error ("ERROR: print called too many times\n"); 

    print_val++; 
 
} 
 
/*-h-   VOID fill_list (list, start_val, incr_val, stop_val) 
 * 
 *      TEST_VAL_LL     &list       - list to fill up 
 *      INT             start_val   - starting value to use 
 *      INT             incr_val    - value to increment by 
 *      INT             stop_val    - fill_list stops when this value is exceeded
 * 
 *      fill_list() appends TEST_VAL items to the list.  The val and strval  
 *      fields are set to the current value. 
 */ 
 
VOID fill_list (TEST_VAL_LL &list, INT start_val, INT incr_val, INT stop_val) 
{ 
    INT i; 
 
    for (i = start_val; i <= stop_val; i += incr_val) 
        {
        list.append (new TEST_VAL(i)); 
        }
 
}         
 
/*-h-   VOID check_list (list, start_val, incr_val, stop_val) 
 * 
 *      TEST_VAL_LL     &list       - list to check 
 *      INT             start_val   - starting value to check 
 *      INT             incr_val    - value to increment by 
 *      INT             stop_val    - check stops when this value is exceeded 
 * 
 *      check_list iterates throught the list and makes sure that its entries 
 *      start at start_val, and continue through stop_val at increments of 
 *      incr_val.  It calls error() if any are encountered 
 */ 
 
VOID check_list (TEST_VAL_LL &list, INT start_val, INT incr_val, INT stop_val)
{ 
    INT         i; 
    TEST_VAL    *ti;
    INT         num_entries;

  //determine how many items should be in the list 
    num_entries = ((stop_val - start_val) / incr_val) + 1; 
 
  //make sure the size is correct 
    if (num_entries != list.size()) 
        error ("Error in list size: expected %d, found %d\n", num_entries,  
               list.size());    

  //make sure that top matches the first item in the list 
    if (list.top() != list.iterate()) 
        error ("ERROR: top does not equal first from iterate\n"); 

  //make sure that head matches the first item in the list 
    if (list.head() != list.iterate()) 
        error ("ERROR: head() does not equal first from iterate\n"); 

  //run through the list and make sure each value is correct
    for (i = start_val, ti = list.iterate(); ti; ti = list.next(), i+= incr_val) 
        { 
        if (ti->val != i) 
            error ("Error in iterating list: expected %d, found %d\n", i, ti->val); 
        } 
    i -= incr_val;;
 
  //calculate the correct stop val 
    stop_val = start_val + incr_val * (num_entries - 1); 
    if (i != stop_val)
        error ("Error in iterating list: expected last item %d, found %d\n",  
                i, stop_val); 
 
  //make sure that tail() returns the last item in the list 
    if (!list.empty())
        if (list.tail()->val != stop_val)
            error ("ERROR: tail does not equal last from iterate, found %d, expected %d\n", 
                    list.tail()->val, stop_val); 

}
