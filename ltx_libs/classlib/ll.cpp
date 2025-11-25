/* 
 *  ll.cxx - linked lists 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  03-Jun-93   JHP     Changed del_head() to be an inline
 *  24-Feb-92   sherryl fixed comments in replace()
 *  20-Aug-91   sherryl fixed bug in replace() when replacing head or tail.
 *  13-Aug-91   Ken     Added Void* and size args to hash methods
 *  20-Jun-91   sherryl Added replace() method.
 *  06-Jun-91   JHP     changed LL_ENTRY.next to LL_ENTRY.nxt so that a method 
 *                      could be added to LL_ENTRY named next()
 *  17-May-91   sherryl Added append_list.  Deleted destructor.
 *  28-Jan-91   JHP     changed name of class variables head and tail to 
 *                      ll_head and ll_tail so that we could have methods 
 *                      named head() and tail().  Added del_tail() method 
 *  01-Nov-90   JHP     Created 
 */ 
 
#include <stdio.h> 

#include "include/ll.hxx" 
 
/*-h-   LL_ENTRY::
 * 
 *      Default implementations for the LL_ENTRY virtual functions.  Should 
 *      never be called. 
 */ 

INT LL_ENTRY::compare (const LL_ENTRY *) 
    { 
    crash (STS_ERROR, (TEXT *) "Shouldn't be in (LL_ENTRY *) compare in base class LL_ENTRY\n"); 
    return (0);
    } 
 
INT LL_ENTRY::compare (INT) 
    { 
    crash (STS_ERROR, (TEXT *) "Shouldn't be in INT compare in base class LL_ENTRY\n"); 
    return (0);
    } 
 
INT LL_ENTRY::compare (const char *) 
    { 
    crash (STS_ERROR, (TEXT *) "Shouldn't be in (TEXT *) compare in base class LL_ENTRY\n"); 
    return (0);
    } 

INT LL_ENTRY::compare (VOID *, WORD ) 
    { 
    crash (STS_ERROR, (TEXT *) "Shouldn't be in (VOID *value, WORD num) compare in base class LL_ENTRY\n"); 
    return (0);
    } 

VOID LL_ENTRY::print (STRM &strm, STS &) 
    { 
    strm.printf ((TEXT *) "next = %08X\n", nxt); 
    }

VOID LL_ENTRY::init() 
    { 
    nxt = NULL; 
    }

/*-h-    LL() 
 * 
 *      Initializes the list to be empty 
 */

LL::LL() 
    { 
    sz = 0; 
    ll_head = ll_tail = iter = NULL; 
    } 
 
/*-h-   VOID LL::append (entry) 
 * 
 *      LL_ENTRY        *entry      - entry to append to list
 * 
 *      Appends entry to the end of the list 
 */

void LL::append (LL_ENTRY *entry) 
    { 
    if (!entry) 
        return;
    if (sz) 
        { 
        sz++; 
        ll_tail->nxt = entry; 
        ll_tail = entry; 
        entry->nxt = NULL; 
        } 
    else /* first entry of list */ 
        { 
        sz = 1; 
        ll_head = ll_tail = entry; 
        entry->nxt = NULL; 
        } 
    }       
 
 
/*-h-   VOID LL::insert (entry) 
 * 
 *      LL_ENTRY    *entry      - entry to insert 
 * 
 *      insert() places entry at the beginning of the list 
 */ 
 
VOID LL::insert (LL_ENTRY *entry)
{ 
    if (!entry) 
        return; 

    sz++; 
    entry->nxt = ll_head; 
    ll_head = entry;
    if (!ll_tail) 
        ll_tail = entry;
}


/*-h-   LL_ENTRY *LL::find (str) 
 * 
 *      TEXT    *str        - string value to search for 
 * 
 *      Find returns the entry that matches the string 'str'.  The virtual 
 *      compare function of LL_ENTRY is used to look for str.   
 */ 
 
LL_ENTRY *LL::find (const char *str) 
{ 
    LL_ENTRY    *p; 
 
    for (p = ll_head; p; p = p->nxt) 
        { 
        if (p->compare (str) == 0) 
            return (p); 
        } 
 
    return (NULL); 
}     
        
/*-h-   LL_ENTRY *LL::operator[] (x) const
 * 
 *      INT     x       - array index 
 * 
 *      returns a pointer to the x'th element of the list 
 */

LL_ENTRY *LL::operator[](INT x) const
    { 
    LL_ENTRY    *p; 

  //make sure index is in bounds*/ 
    if ((x < 0) || (x >= sz))
        return (NULL); 

  //move x elements into the list
    for (p = ll_head; --x >= 0; ) 
        p = p->nxt; 
 
    return (p); 
    } 

 
