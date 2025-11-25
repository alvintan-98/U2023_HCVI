#ifdef CLASS_DOC

NAME
    HASH - generic hash table based on textual names

BASE CLASS
    none

SYNOPSIS
    HASH
            HASH (INT num_buckets = 32)
        LL_ENTRY        *lookup (TEXT *name)
        LL_ENTRY        *add (TEXT *name, LL_ENTRY *entry)
        LL_ENTRY        *iterate()
        LL_ENTRY        *next()
        VOID            dump_dist (STRM &strm, BOOL = YES)

DATA TYPES
    LL_ENTRY    - abstract base type used by LL.  The items in the hash
                  table must be derived from LL_ENTRY.  They must also
                  provide the compare() virtual functions.

    STRM        - generic output stream descriptor.  See include/strm.hxx,
                  include/f_strm.hxx and include/ipc_msg.hxx for more
                  information on various stream types.

TEMPLATE
    DEFINE_HASH (base_type, new_type) is a macro that creates a hash table
    specific to base_type.  The name of the new class is new_type.  By convention
    it is named <base_type>_HASH.

DESCRIPTION
    HASH provides a simple hash table. The key for the lookup is a textual
    name, or a list of bytes.  Elements in the hash table must be derived from
    LL_ENTRY and must provide the compare virtual function on strings (const char *).

    The DEFINE_HASH template creates a class that is specific to your base
    type.  Correct type checking is provided on both function results and
    parameters.

METHODS
    HASH (INT num_buckets = 32)

        Creates a hash table with the specified number of buckets.  The number
        of buckets must be a power of 2 and can vary from MIN_HASH_BUCKETS to
        MAX_HASH_BUCKETS, defined below.  Out of
        range sizes are adjusted to the nearest legal size without error.

    ~HASH ( )

        Deletes the buckets created by the constructor.

    LL_ENTRY *lookup (TEXT *name)

        Looks up the specified name (or value list) in the table and returns the
        corresponding element.  If the name or value is not in the table, it returns NULL.

    LL_ENTRY *add (TEXT *name, LL_ENTRY *entry)
    LL_ENTRY *add (VOID *value, WORD size)

        Adds the specified element to the table.  If the element already exists,
        it returns the current element.  To check for this compare the return
        value to the entry parameter.  They will be the same if entry was
        successfully added to the table.

    LL_ENTRY *iterate()

        Initializes iteration through the hash table.  Returns NULL if the table
        is empty.

    LL_ENTRY *next()

        Returns the next item in the iteration.  Must be initialized by
        iterate.

    VOID dump_dist (STRM &strm, BOOL = YES)

        Dumps the hash table distribution in the form of an ascii histogram to
        the specified stream.  Used to verify the spread of the hash table.
        If the last parameter is NO, buckets with 0 entries will NOT be dumped.

SEE ALSO
    lman    ll

KEYWORDS
    hash        - hash table container

REVISION HISTORY

    12-Jan-00   vgm     Added two methods to the class ntype to remove the warning
			" derived class function hides base class function".
    21-Mar-94   Sherryl Made destructor virtual to placate /usr/gnu/c++ on Solaris 2.2.
    02-Jul-92   Sherryl Added destructor.
    13-Aug-91   Ken     Added Void* and size args to hash methods
    11-Jul-91   Sherryl changed dump_dist to take print_empty parameter
    10-Jul-91   Sherryl made size protected so that inheritors can use it
    19-Feb-91   JHP     made hash a protected virtual so that inheritors can
                        change its implementation
    11-Feb-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef HASH_HXX
#define HASH_HXX

#include <string.h>

#include "include/ll.hxx"


// the minimum and maximum number of hash buckets, must be a power
// of 2 ( 16 = 2**4, 65536 = 2**16 )
#define MIN_HASH_BUCKETS 16
#define MAX_HASH_BUCKETS 65536

class HASH {
    LL              *arr;       // array of bucket lists
    LL              *cbucket;   // current bucket list in iterator

protected:
    INT             size;       // number of buckets
    virtual INT     hash (TEXT *name);
    virtual INT     hash (VOID *value, WORD num);
public:
        HASH (INT num_buckets = 32);
    virtual     ~HASH ( ) { if(arr) delete []arr; }
    LL_ENTRY        *lookup (TEXT *name);
    LL_ENTRY        *add (TEXT *name, LL_ENTRY *entry);
    LL_ENTRY        *iterate();
    LL_ENTRY        *next();
    };

//  DEFINE_HASH (base_type, new_type)
//
//      base_type   - element you wish to put in table (must be derived
//                    from LL_ENTRY)
//      new_type    - name you want for hash table, normally base_type_HASH
//
//  Creates a new class (new_type) that is typed correctly for the specified
//  base type.  The base type must define the compare() methods defined in
//  LL_ENTRY.  Only the string compare is used
//

#define DEFINE_HASH(type, ntype) \
\
class ntype : public HASH { \
public: \
    ntype (INT num_buckets = 32) : HASH (num_buckets) \
                    {} \
    type        *lookup (TEXT *name) \
                    { return ((type *)HASH::lookup (name)); } \
    type        *add (TEXT *name, type *entry) \
                    { return ((type *)HASH::add (name, entry)); } \
    type        *iterate() \
                    { return ((type *)HASH::iterate()); } \
    type        *next() \
                    { return ((type *)HASH::next()); } \
private: \
    LL_ENTRY    *add (TEXT *name, LL_ENTRY *entry) \
                    { return (HASH::add (name, entry)); } \
    }

#endif
