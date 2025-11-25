/*
 *  hash.cxx  --  generic hash table
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 *  96-03-25    shm     Fixed 95q4 compiler on solaris 2.4 warning.
 *                      search for "95q4 warning".
 *  13-Aug-91   Ken     Added Void* and size args to hash methods
 *  11-Jul-91   Sherryl changed dump_dist to take print_empty parameter
 *  08-Jul-91   Sherryl made upper limit MAX_HASH_BUCKETS and
 *                      lower limit MIN_HASH_BUCKETS in constructor
 *  11-Feb-91   JHP     Created
 */

#include "include/hash.hxx"

/*-h-    HASH::HASH (num_buckets)
 *
 *      INT     num_buckets     - number of buckets to put in table
 *
 *      HASH creates a hash table with the specified number of buckets.  If
 *      num_buckets is not a power of 2, it is raised to the next power of 2
 */

 HASH::HASH (INT num_buckets)
{
  //determine the size of the table
    if (num_buckets < MIN_HASH_BUCKETS)
        num_buckets = MIN_HASH_BUCKETS;
    else if (num_buckets > MAX_HASH_BUCKETS )
        num_buckets = MAX_HASH_BUCKETS;
    for (size = 16; num_buckets > size; size <<= 1)
        ;

  //allocate the table
    arr = new LL [size];

}

/*-h-   INT HASH::hash (name)
 *
 *      TEXT        *name
 *
 *      hash calculates a simple hash code based on name
 */

INT HASH::hash (TEXT *name)
{
 /* 95q4 warning: declare this here instead of inside the for statement */
    INT hash_val;

    for (hash_val = 0; *name; hash_val += *name++)
        ;

    return (hash_val & (size - 1));
}
/*-h-   INT HASH::hash (VOID *value, WORD num)
 *
 *      VOID        *value  List of bytes to hash on
 *      WORD        num     Number of elements in list
 *
 *      hash calculates a simple hash code based on list of bytes
 */

INT HASH::hash (VOID *value, WORD num)
{
    BYTE    *ptr;
    WORD    idx = num;
  //95q4 warning: declare hash_val here instead of inside the for statement
    INT hash_val;

    ptr = (BYTE *)value;
    for (hash_val = 0; idx--; )
        {
        hash_val <<= 1;
        hash_val += *ptr++;
        }

    return (hash_val & (size - 1));
}
/*-h-   LL_ENTRY *HASH::lookup (name)
 *
 *      TEXT         *name       - name to lookup in table
 *
 *      lookup looks for name in the hash table.  If it finds it, it returns
 *      its entry, otherwise it returns NULL
 */

LL_ENTRY *HASH::lookup (TEXT *name)
{
    return (arr[hash(name)].find (name));
}


/*-h-   LL_ENTRY *HASH::add (name, elem)
 *
 *      TEXT        *name       - name of element
 *      LL_ENTRY    *elem       - element to add
 *
 *      add() adds name to the hash table and returns a pointer to the new
 *      element.  If name already exists it returns a pointer to the current
 *      element.
 */

LL_ENTRY *HASH::add (TEXT *name, LL_ENTRY *elem)
{
    LL          *bucket;
    LL_ENTRY    *cur_entry;

  //determine what bucket list to look in
    bucket = arr + hash(name);

  //see if the name already exists
  //95q4 warning: added a pair of parentheses to enclose the assignment
    if ((cur_entry = bucket->find (name)))
        return (cur_entry);

  //add the element to the list
    bucket->insert (elem);
    return (elem);
}


/*-h-   LL_ENTRY *HASH::iterate()
 *
 *      Iterate initializes an iteration through all of the elements in the
 *      hash table.  It returns a pointer to the first element (NULL if table
 *      is empty)
 */

LL_ENTRY *HASH::iterate()
{
  //search for the first non-empty bucket list
    for (cbucket = arr; ((cbucket - arr) < size); cbucket++)
        if (!cbucket->empty())
            return (cbucket->iterate());

  //all buckets were empty
    return (NULL);
}

/*-h-   LL_ENTRY *HASH::next()
 *
 *      Returns the next element in the hash table.  Must have been previously
 *      initialized with iterate().  Returns NULL if no more items in table
 */

LL_ENTRY *HASH::next()
{
    LL_ENTRY    *entry;

  //if more items in current list, return the next item
  // 95q4 warning: added a pair of parentheses to enclose the assinment
    if ((entry = cbucket->next()))
        return (entry);

  //look for next bucket list with items
    for (cbucket++; ((cbucket - arr) < size); cbucket++)
        if (!cbucket->empty())
            return (cbucket->iterate());

  //no more bucket lists
    return (NULL);
}

