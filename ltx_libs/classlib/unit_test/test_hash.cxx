// test_hash.cxx - simple test for the hash table class 
/*
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  13-Aug-91   Ken     Added Void* and size args to hash methods
 *  11-Jul-91   Sherryl changed main to check argv, if -dump will dump
 *                      distribution
 */
 
#include <util/ltx_trans_path.h>
#include <stdio.h>  
#include <string.h>
#include <stdlib.h>

#include "include/ltx_std.h"
#include "include/hash.hxx"
#include "include/f_strm.hxx"
  
INT         errcnt = 0;
BOOL        stop_on_error = YES;

class TEST_HASH : public LL_ENTRY { 
public: 
    TEXT        name[40]; 
    LCOUNT      val; 
    CONSTRUCTOR TEST_HASH (TEXT *n) 
                    { strcpy (name, n); val = atoi (n); }
    CONSTRUCTOR TEST_HASH (LCOUNT v) 
                    { val = v; sprintf (name, "%d", (int)v); }
    INT     compare (TEXT *str) 
                { return (strcmp(str, name)); } 
    INT     compare (INT) 
                { return (-1); } 
    INT     compare (const LL_ENTRY *) 
                { return (-1); }
private:
    INT     compare (void* , unsigned short) 
                { return (-1); }
        
    };

DEFINE_HASH (TEST_HASH, THASH);
DEFINE_LL (TEST_HASH); 

// 
//  Numeric list based hash
//
class NUM_HASH : public LL_ENTRY
    { 
public: 
    WORD        values[40]; 
    WORD        num; 
    CONSTRUCTOR NUM_HASH (WORD lo, WORD hi); 
    INT     compare (TEXT *) 
                { return (-1); }
    INT     compare (INT) 
                { return (-1); } 
    INT     compare (const LL_ENTRY *) 
                { return (-1); }    
    INT     compare (VOID *vlu, WORD n);
    };

DEFINE_HASH (NUM_HASH, NHASH);
DEFINE_LL (NUM_HASH); 

// 
// Forward Declarations 
// 
VOID error (TEXT *fmt, ...);
VOID test_hash (THASH &hash);
VOID test_nhash (NHASH &nhash);

// global variable to control dumping of distribution
BOOL dump_distribution = NO;    

NUM_HASH::NUM_HASH (WORD lo, WORD hi)
    { 
    WORD        index;
    WORD        setting;

    index = 0;
    setting = lo;
    for ( ; ((index < 40) && (setting < hi)); index++, setting++)
        values[index] = setting;
    num = index * sizeof(WORD);   
    }   

INT NUM_HASH::compare (VOID *vlu, WORD n)
    {
    WORD        index;
    BYTE        *p, *v;
    for (p = (BYTE *)vlu, v = (BYTE *)values, index = n; index-- ;)
        {
        if (*p++ != *v++) 
            return (-1);
        }
    return (0);
    }    





/*-h-   VOID main ( INT argc, TEXT *argv[]) 
 * 
 *      tests the hash table class fairly thoroughly.  The dump_dist() method is
 *      controlled by an argument to the program of -dump.  If it is present and is
 *      the ONLY argument then
 *      distribution is dumped.  All other arguments are ignored.
 */  

int 
main( INT argc, TEXT *argv[]) 

{ 
    THASH    hash(64); 
    NHASH    nhash(64);

  // check for desire to dump
    if ( argc == 2)
        if ( !strcmp(argv[1],"-dump"))
            dump_distribution = YES;

  //perform initial tests
    test_hash (hash);           // Textual Hashing
    test_nhash (nhash);         // Numeric Hashing

  // in any case we don't need to dump again, so turn it off in case it was on
    dump_distribution = NO;

  //try the tests again (make sure emptying the table didn't hurt it) 
    test_hash (hash); 
    test_nhash (nhash);         // Numeric Hashing

    printf ("%d errors encountered in test_hash\n", errcnt);
}
 
/*-h-   VOID test_hash (hash) 
 * 
 *      THASH        &hash       - hash table to test 
 * 
 *      test_hash applies some simple tests to the hash table 
 */
 
VOID test_hash (THASH &hash)
{
    TEXT            buff[40];
    TEST_HASH       *t;
    TEST_HASH       *newt;
    LCOUNT          i;
    TEST_HASH_LL    t_ll;
    F_STRM          out_strm (stdout);
 
  //put some items in the table 
    for (i = 10000; i < 20000; i += 97) 
        { 
        t = new TEST_HASH (i);
        newt = hash.add (t->name, t); 
        if (newt != t) 
            error ("ERROR: Element %s already exists in hash table", t->name);
        } 
 
  //dump out the distribution 
    if ( dump_distribution )
        {
        hash.dump_dist (out_strm); 
        hash.dump_dist (out_strm, NO); 
        }

  //lookup each of the items
    for (i = 10000; i < 20000; i += 97) 
        { 
        sprintf (buff, "%d", (int)i); 
        t = hash.lookup (buff); 
        if (!t) 
            error ("ERROR: can't find element %s in hash table", buff); 
        else 
            { 
            if (t->val != i) 
                error ("ERROR: expected element %d, found %d\n", i, t->val);  
            }
        } 
 
  //remove every other item 
    for (i = 10000; i < 20000; i += (2*97)) 
        {
        sprintf (buff, "%d", (int)i); 
        t = hash.rm (buff); 
        if (!t) 
            error ("ERROR: Can't delete %s from hash table", buff); 
        else 
            if (t->val != i)                        
                error ("ERROR: tried to delete %d, found %d", i, t->val); 
        } 
 
  //make sure that the deleted items can no longer be found 
    for (i = 10000; i < 20000; i += (2*97)) 
        {
        sprintf (buff, "%d", (int)i); 
        t = hash.lookup (buff); 
        if (t)
            error ("ERROR: found deleted element in list: %s\n", buff); 
        } 
 
  //make sure that the undeleted elements can still be found
    for (i = 10097; i < 20000; i += (2*97)) 
        { 
        sprintf (buff, "%d", (int)i); 
        t = hash.lookup (buff); 
        if (!t)
            error ("ERROR: can't find element %s in hash table", buff); 
        else 
            { 
            if (t->val != i) 
                error ("ERROR: expected element %d, found %d\n", i, t->val);  
            }
        } 

  // 
  // Check iteration by iterating through each item in the hash table and making 
  // sure that it belongs and only shows up once. 
  //  
 
  //create a list of the items left in the hash table
    for (i = 10097; i < 20000; i += (2*97)) 
        t_ll.append (new TEST_HASH (i)); 
 
  //iterate through the hash table deleting each item from the list as it is found
    for (t = hash.iterate(); t; t = hash.next()) 
        { 
        newt = t_ll.del (t->name); 
        if (!newt) 
            error ("ERROR: iteration element %d not found in list\n", t->val); 
        } 
 
  //make sure that there are no items left in the list 
    if (!t_ll.empty()) 
        error ("ERROR: some items were not iterated through\n");            

  //delete all the remaining items in the hash table
    for (i = 10097; i < 20000; i += (2*97)) 
        { 
        sprintf (buff, "%d", (int)i); 
        t = hash.rm (buff); 
        if (!t) 
            error ("ERROR: couldn't find item %d to delete it\n", i); 
        } 
 
  //make sure iterate on empty hash works 
    if ((t = hash.iterate())) 
        error ("ERROR: iterate on empty list returns item %d\n", t->val);

} 
/*-h-   VOID test_nhash (nhash) 
 * 
 *      NHASH        &nhash       - Numeric hash table to test 
 * 
 *      test_hash applies some simple tests to the numeric hash table 
 */
 
VOID test_nhash (NHASH &nhash)
{
    WORD            buff[40];
    WORD            cnt, i2, val2;
    NUM_HASH        *t;
    NUM_HASH        *newt;
    WORD          i;
    NUM_HASH_LL     t_ll;
    F_STRM          out_strm (stdout);
 
    for (i = 0; i < 40; i++)
        buff[i] = 0;

  //put some items in the table 
    for (i = 10000; i < 20000; i += 97) 
        { 
        t = new NUM_HASH ((WORD)i, (WORD)(i+25));
        newt = nhash.add (t->values, t->num, t); 
        if (newt != t) 
            error ("ERROR: Element %d already exists in hash table", t->values[0]);
        } 
 
  //dump out the distribution 
    if ( dump_distribution )
        {
        nhash.dump_dist (out_strm); 
        nhash.dump_dist (out_strm, NO); 
        }

  //lookup each of the items
    for (i = 10000; i < 20000; i += 97) 
        { 
        for (i2 = 0, val2 = i; (i2 < 40) && (val2 < i+25); i2++, val2++)
            buff[i2] = val2;
        cnt = i2 * sizeof(WORD);   
        t = nhash.lookup (buff, cnt); 
        if (!t) 
            error ("ERROR: can't find element %d in hash table", buff[0]); 
        else 
            { 
            if (t->values[0] != i) 
                error ("ERROR: expected element %d, found %d\n", i, t->values[0]);  
            }
        } 
 
  //remove every other item 
    for (i = 10000; i < 20000; i += (2*97)) 
        {
        for (i2 = 0, val2 = i; (i2 < 40) && (val2 < i+25); i2++, val2++)
            buff[i2] = val2;
        cnt = i2 * sizeof(WORD);   
        t = nhash.rm (buff, cnt); 
        if (!t) 
            error ("ERROR: Can't delete %d from hash table", buff[0]); 
        else 
            if (t->values[0] != i)                        
                error ("ERROR: tried to delete %d, found %d", i, t->values[0]); 
        } 
 
  //make sure that the deleted items can no longer be found 
    for (i = 10000; i < 20000; i += (2*97)) 
        {
        for (i2 = 0, val2 = i; (i2 < 40) && (val2 < i+25); i2++, val2++)
            buff[i2] = val2;
        cnt = i2 * sizeof(WORD);   
        t = nhash.lookup (buff, cnt); 
        if (t)
            error ("ERROR: found deleted element in list: %d\n", buff[0]); 
        } 
 
  //make sure that the undeleted elements can still be found
    for (i = 10097; i < 20000; i += (2*97)) 
        { 
        for (i2 = 0, val2 = i; (i2 < 40) && (val2 < i+25); i2++, val2++)
            buff[i2] = val2;
        cnt = i2 * sizeof(WORD);   
        t = nhash.lookup (buff, cnt); 
        if (!t)
            error ("ERROR: can't find element %d in hash table", buff[0]); 
        else 
            { 
            if (t->values[0] != i) 
                error ("ERROR: expected element %d, found %d\n", i, t->values[0]);  
            }
        } 

  // 
  // Check iteration by iterating through each item in the hash table and making 
  // sure that it belongs and only shows up once. 
  //  
 
  //create a list of the items left in the hash table
    for (i = 10097; i < 20000; i += (2*97)) 
        t_ll.append (new NUM_HASH (i, i+25)); 
 
  //iterate through the hash table deleting each item from the list as it is found
    for (t = nhash.iterate(); t; t = nhash.next()) 
        { 
        newt = t_ll.del (t->values, (WORD)t->num); 
        if (!newt) 
            error ("ERROR: iteration element %d not found in list\n", t->values[0]); 
        } 
 
  //make sure that there are no items left in the list 
    if (!t_ll.empty()) 
        error ("ERROR: some items were not iterated through\n");            

  //delete all the remaining items in the hash table
    for (i = 10097; i < 20000; i += (2*97)) 
        { 
        for (i2 = 0, val2 = i; (i2 < 40) && (val2 < i+25); i2++, val2++)
            buff[i2] = val2;
        cnt = i2 * sizeof(WORD);   
        t = nhash.rm (buff, cnt); 
        if (!t) 
            error ("ERROR: couldn't find item %d to delete it\n", i); 
        } 
 
  //make sure iterate on empty hash works 
    if ((t = nhash.iterate())) 
        error ("ERROR: iterate on empty list returns item %d\n", t->values[0]);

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
 

