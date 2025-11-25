#ifdef CLASS_DOC 
 
NAME 
    LL  - list class for homogenous types
 
BASE CLASS 
    none 
 
SYNOPSIS 
    LL  LL(); 
        INT         size();
        BOOL        empty();
        VOID        append (LL_ENTRY *entry);
        VOID        insert (LL_ENTRY *entry);
        VOID        print (STRM &strm, STS &sts);
        LL_ENTRY    *find (const char *val); 
        LL_ENTRY    *find (VOID *value, WORD num); 
        LL_ENTRY    *del (TEXT *val);
        LL_ENTRY    *del (VOID *value, WORD num); 
        LL_ENTRY    *top()  
        LL_ENTRY    *head();
        LL_ENTRY    *tail();
        LL_ENTRY    *operator[](INT index);
        LL_ENTRY    *del_head(); 
        LL_ENTRY    *iterate() 
        LL_ENTRY    *next() 
        
DATA TYPES 
    LL_ENTRY    - base class that must be used for any element of the list.  It 
                  uses up 4 bytes and declares a number of virtual routines that 
                  are used by LL to implement some of the higher level list  
                  functions (like find()).  All of the functions do not have to 
                  be defined, only the ones that are required for your use.  The 
                  following lists the dependencies:
                     
                      LL Method                   Required LL_ENTRY method 
                    -----------------             ------------------------
                                                 
                    print()                         print() 
                    find (const char *)             compare (const char *) 
                    find (VOID *value, WORD num)    compare (VOID *value, WORD num) 
                    del (TEXT *)                    compare (const char *) 
                    del (VOID *value, WORD num)     compare (VOID *value, WORD num) 
                     
TEMPLATE 
    DEFINE_LL (type) is a macro that creates an LL specific to type.  All of the 
    same functions and capabilities are provided on the new type. 
 
DESCRIPTION 
    LL is a list class for homogenous objects.  Each of the objects must be 
    inherited from the base class LL_ENTRY.  There is no heap overhead required 
    for entries in LL.  All of the information necessary to maintain the list 
    is kept in the LL_ENTRY base class.  This allows users complete control over 
    heap allocation. In fact, new() and delete() are not called anywhere within
    the class.  It is up to the caller to deallocate any memory used by elements
    of the list before the list goes out of scope.  This is a reasonable assumption
    as it was the caller that was responsible for allocation of the memory.
    The delete can be easily accomplished by:

            while (!list.empty())
                delete list.del_head();
 
METHODS 
 
    LL() 
 
        The constructor allocates an empty list 
 
    INT size() 
 
        Returns the number of elements in the list. 
 
    BOOL empty() 
         
        Returns YES if the list is empty, NO otherwise.

    VOID append (LL_ENTRY *entry) 
 
        Appends the specified entry to the end of the list 

    VOID insert (LL_ENTRY *entry) 
 
        Inserts the specified entry at the beginning of the list 
 
    VOID print (STRM &strm, STS &sts) 
 
        Prints the list to the specified strm.  Uses the print() function defined 
        for the list elements 
 
    LL_ENTRY *find (const char *val) 
    LL_ENTRY *find (VOID *value, WORD num)
 
        Searches for the specified value in the list using the compare() function
        defined for the list elements.  Returns a pointer to the first element 
        that matches, NULL if none match 
 
    LL_ENTRY *del (TEXT *val) 
    LL_ENTRY *del (VOID *value, WORD num)
 
        Searches the list (in the same manner as find()) for the specified val. 
        The first match is deleted from the list.  Returns a pointer to the 
        deleted element, NULL if none match. 
 
    LL_ENTRY *head() 
 
        Returns the first element in the list.  Supercedes top() for naming 
        consistency 
 
    LL_ENTRY *tail() 
 
        Returns the last element in the list.

    LL_ENTRY *top() 
 
        Returns the first element in the list.  Obsolete, should use head()
 
    LL_ENTRY *operator[] (INT index) 
 
        Returns the address of the index-th item in the list (starting at 0) 
 
    LL_ENTRY *del_head()
 
        Deletes the first element in the list and returns a pointer to it 
 
    LL_ENTRY *iterate() 
 
        Sets up the list for iteration.  It returns the first element in the 
        list (NULL if the list is empty). 
 
    LL_ENTRY *next() 
 
        Returns the next item in the list.  Returns NULL after the last item 
        has been returned.  Must be initialized by calling iterate().        
        
KEYWORDS
    LL          - linked list container sort find 

REVISION HISTORY 

    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
    03-Feb-94   judd    Fixed unterminated strings for gcc.
    03-Jun-93   JHP     changed del_head() to be an inline
    21-Feb-93   judd    Using "include/generic.hxx" instead of <generic.hxx>
                        in order to compile on HP.
    13-Aug-91   Ken     Added Void* and size args to ll methods
    20-Jun-91   sherryl Added replace() method.
    06-May-91   JHP     Changed LL_ENTRY.next to LL_ENTRY.nxt so that a next 
                        method could be added to LL_ENTRY
    17-May-91   sherryl Added append_list  Deleted destructor.
    28-Jan-91   JHP     changed name of class variables head and tail to 
                        ll_head and ll_tail so that we could have methods 
                        named head() and tail().  Added del_tail() method 
    01-Nov-90   JHP     Created 

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif

#ifndef LLHXX
#define LLHXX
 
#include "include/generic.hxx"
#include "include/strm.hxx" 

class LL_ENTRY
    {
public:   
    LL_ENTRY        *nxt;

        LL_ENTRY()   
                        { nxt = (LL_ENTRY *)NULL; }
    virtual ~LL_ENTRY() {}

    virtual INT     compare (const LL_ENTRY *);
    virtual INT     compare (INT); 
    virtual INT     compare (const char *);
    virtual INT     compare (VOID *value, WORD num);
    virtual VOID    print(STRM &, STS &);
    virtual VOID    init();
    LL_ENTRY        *next() 
                        { return (nxt); }
    };
 
// set_iter and get_iter added to fix the problem in case of multiple loops
// in LL class, where iter is not protected.
// The fix works for two levels of loop only.  But it is sufficient since that is what is used.
// If more levels of loop is used, then more complicated approach may be needed. - duan

class LL 
    { 
    INT         sz;         // number of elements in the list 
    LL_ENTRY    *ll_head;   // beginning of list 
    LL_ENTRY    *ll_tail;   // end of list 
    LL_ENTRY    *iter;      // iterator variable 
    LL_ENTRY    *iter_backup;

    VOID        del_entry (LL_ENTRY *p, LL_ENTRY *last);
public: 
                LL(); 
    INT         size() const
                    { return (sz); }
    BOOL        empty() const
                    { return (sz ? NO : YES); }
    VOID        append (LL_ENTRY *);
    VOID        insert (LL_ENTRY *);
    LL_ENTRY    *find (const char *); 
    LL_ENTRY    *find (VOID *value, WORD num); 
    LL_ENTRY    *del (TEXT *);
    LL_ENTRY    *del (VOID *value, WORD num); 
    LL_ENTRY    *top() const
                    { return (ll_head); }
    LL_ENTRY    *head() const
                    { return (ll_head); } 
    LL_ENTRY    *tail() const
                    { return (ll_tail); }
    LL_ENTRY    *operator[](int) const;

    LL_ENTRY    *del_head()
                    {
                    LL_ENTRY    *hd;

                    if (!sz) 
                        return (NULL); 
                    else 
                        { 
                        hd = ll_head; 
                        ll_head = ll_head->nxt; 
                        if (ll_tail == hd) 
                            ll_tail = (LL_ENTRY *)NULL; 
                        sz--;  
                        return (hd);
                        }         
                    } 

    LL_ENTRY    *iterate()
                    { return (iter = ll_head); } 
    LL_ENTRY    *next()
                    { return (iter ? (iter = iter->nxt) : iter); }
    VOID set_iter_backup()           { iter_backup = iter; }
    VOID get_iter_backup()            { iter = iter_backup; }
    };     

// define a macro to create type consistent lists
#define DEFINE_LL(type) \
\
class name2 (type, _LL) : public LL \
    { public : \
      VOID  append (type *entry)        { LL::append (entry); } \
      VOID  insert (type *entry)        { LL::insert (entry); } \
      type  *find (const char* t)       { return ((type *) LL::find (t)); } \
      type  *find (VOID *v,WORD n)      { return ((type *) LL::find (v, n)); } \
      type  *del (TEXT *t)              { return ((type *) LL::del (t)); } \
      type  *del (VOID *v,WORD n)       { return ((type *) LL::del (v, n)); } \
      type  *top() const                { return ((type *) LL::top()); } \
      type  *head() const               { return ((type *) LL::head()); } \
      type  *tail() const               { return ((type *) LL::tail()); } \
      type  *operator[] (INT i) const   { return ((type *) LL::operator[] (i)); } \
      type  *del_head()                 { return ((type *) LL::del_head()); } \
      type  *iterate()                  { return ((type *) LL::iterate()); } \
      type  *next()                     { return ((type *) LL::next()); } \
    }

// Iterator class -- 06-13-02 ming -- ALIGNMENT project
// type has to be a class/truct derievd from LL_ENTRY.

// Class LL's iterate/next, when used recursively, will break the list.
// Although I think class ..._IT is the way to go, it's only used to fix the above
// mentioned problem with MOD_BUFF struct now. We might want to have a second look at
// LL's iterate/next pair latrer on Integration/Test phase.
#define DEFINE_IT(type) \
\
class name2 (type, _IT) \
    { \
    type *head; \
    type *it; \
    public : \
      name2 (type, _IT) (type *it_head) { head = it_head; } \
      type  *begin()                    { return (it = head); } \
      type  *next()                     { return (it ? (it = (type *)it->nxt) : it); } \
    }

#endif 



