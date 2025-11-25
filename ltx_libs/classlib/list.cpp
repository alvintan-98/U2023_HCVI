/*
 *  list.cxx - simple list class
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 *  00-01-12    vgm     changed the name of the functions append, append_uniq, find_elem
 *                      and del_elem to eliminae warnings.
 *  96-10-09    sherryl Changed all "delete (arr)" to "delete [] arr" to prevent memleak
 *  96-03-25    shm     Fixed 95q4 compiler on solaris 2.4 warning.
 *                      search for "95q4 warning".
 *  07-21-92    alb     added print_n ()
 *  01-Jul-91   JHP     added operator==
 *  30-May-91   JHP     added from_arr() and find_elem() methods
 *  03-May-91   JHP     Added bytep_elem (for BYTEP_LIST)
 *  25-Jan-91   JHP     Added word_elem for WORD_LIST class
 *  16-Jan_91   JHP     created
 */


#include "include/list.hxx"

//
// Globals used for standard lists
//
COUNT_ELEM  count_elem;
WORD_ELEM   word_elem;
LCOUNT_ELEM lcount_elem;
TEXTP_ELEM  textp_elem;
BYTEP_ELEM  bytep_elem;

/*-h-    GEN_LIST::GEN_LIST (byte_size, elem)
 *
 *      LCOUNT          byte_size   - size of list element in bytes
 *      LIST_ELEM       *elem       - provides element type specific routines
 *                                    for list.  These routines provide the
 *                                    capability to copy, delete, and print
 *                                    elements in the list.  If NULL, LIST will
 *                                    use byte copies to make new copies of
 *                                    elements and will not do anything to deleted
 *                                    elements.  Printing will be in hex.  See
 *                                    the definition of LIST_ELEM in list.hxx
 *                                    for a more complete description.
 *
 *      GEN_LIST() initializes the list.  Originally the list is empty, but the
 *      array is set up to hold 10 elements before it has to be increased in
 *      size
 *
 *      The elem parameter is only necessary if the element type requires
 *      a copy constructor and/or a destructor.  It is thus not necessary for
 *      the basic types (eg, int, float, double etc).  Pointers are also considered
 *      a simple type because they have no constructors or destructors.  Lists of
 *      pointers, however, should be handled with care.  The object pointed at
 *      is not copied when an element is copied into, between, or out of a list.
 *      The memory management of those objects is left entirely to the user of
 *      the list.
 *
 *      The elem parameter also provides the print ability for the list.  If not
 *      present the list will be printed in hex.
 */

GEN_LIST::GEN_LIST (INT byte_size, LIST_ELEM *elem)
{
    arr_size    = 10;
    arr         = new BYTE[arr_size * byte_size];
    clen        = 0;
    elem_size   = (WORD) byte_size;
    elem_rtn    = elem;
    if (elem)
        flags = elem->rtn_flags();
    else
        flags = 0;
}


/*-h-    GEN_LIST::GEN_LIST (list)
 *
 *      const GEN_LIST      &list       - list to use as initial value
 *
 *      Constructs an identical GEN_LIST to list
 */

GEN_LIST::GEN_LIST (const GEN_LIST &list)
{
    arr_size    = list.arr_size;
    clen        = list.clen;
    elem_size   = list.elem_size;
    elem_rtn    = list.elem_rtn;
    flags       = list.flags;

    arr = new BYTE [arr_size * elem_size];
    if (flags & LIST_ELEM_COPY)
        {
        BYTE *s = list.arr;
        BYTE *d = arr;
        for (LCOUNT i = clen; --i >= 0; s += elem_size, d += elem_size)
            elem_rtn->copy (s, d);
        }
    else /* byte copy is good enough */
        memcpy (arr, list.arr, (int) (clen * elem_size));

}

/*-h-   VOID GEN_LIST::base_append (elem)
 *
 *      const VOID        *elem       - element to append to list
 *
 *      base_append() adds elem to the end of the list.  It increases the size of
 *      the list as necessary
 */

VOID GEN_LIST::base_append (const VOID *elem)
{
    BYTE    *new_arr;
    LCOUNT  new_size;

  //if the array size needs to be increased
    if (clen >= arr_size)
        {
      //determine the new size of the array (in elements)
        new_size = arr_size * 2;

      //allocate the new array to the correct size
        new_arr = new BYTE[new_size * elem_size];

      //copy the old array to the new one
        memcpy (new_arr, arr, (int) (arr_size * elem_size));

      //free the old array and set up to use the new one
        delete [] arr;
        arr = new_arr;
        arr_size = new_size;
        }

  //add in the new element
    if (flags & LIST_ELEM_COPY)
        elem_rtn->copy (elem, arr + (clen * elem_size));
    else
        memcpy (arr + (clen * elem_size), elem, elem_size);
    clen++;
}

/*-h-   VOID GEN_LIST::base_append_uniq (elem)
 *
 *      const VOID      *elem       - element to append to list
 *
 *      if elem is not already present in the list, base_append_uniq() appends it
 *      to the end of the list.
 */

VOID GEN_LIST::base_append_uniq (const VOID *elem)
{
    if ((elem_size == 4) && !(flags & LIST_ELEM_CMP))
        {
        FAST LWORD val = *(CAST_OK LWORD *)elem;
        FAST LWORD *p = (CAST_OK LWORD *)arr;
        for (FAST LCOUNT i = clen; --i >= 0; )
            if (*p++ == val)
                return;
        }
    else /* do it the hard way */
        {
        BYTE *p = arr;
        for (LCOUNT i = 0; i < clen; i++, p += elem_size)
            {
            if (flags & LIST_ELEM_CMP)
                {
                if (elem_rtn->cmp (p, elem) == 0)
                    return;
                }
            else /* no compare routine */
                if (memcmp (p, elem, elem_size) == 0)
                    return;
            }
        }

    base_append (elem);
}

/*-h-   BOOL GEN_LIST::base_del_elem (elem)
 *
 *      const VOID      *elem       - element to remove from list
 *
 *      del_elem searches for elem in list.  If it finds it, it deletes
 *      it from the list.  It returns YES if it found it, NO otherwise
 */

BOOL GEN_LIST::base_del_elem (const VOID *elem)
{
    LCOUNT  i;

    i = base_find_elem (elem);

  /*if found, delete it*/
    if (i != -1)
        {
        del (i);
        return (YES);
        }
    else
        return (NO);
}

/*-h-   LCOUNT GEN_LIST::base_find_elem (elem)
 *
 *      const VOID      *elem       - element to find
 *
 *      find_elem searches for elem in the list.  If it finds it, it
 *      returns its index in the list, otherwise it returns -1
 */

LCOUNT GEN_LIST::base_find_elem (const VOID *elem) const
{
    BYTE *s = arr;

  /*look for the element*/
  //95q4 warning: declare i outside the for statement. i is used outside the
  //for loop also.
    LCOUNT i;
    for (i = 0; i < clen; i++, s += elem_size)
        {
        if (flags & LIST_ELEM_CMP)
            {
            if (elem_rtn->cmp (s, elem) == 0)
                break;
            }
        else /* no compare routine */
            if (memcmp (s, elem, elem_size) == 0)
                break;
        }

    if (i < clen)
        return (i);
    else
        return (-1);
}

/*-h-   VOID GEN_LIST::del (index)
 *
 *      LCOUNT      index       - element to delete from list
 *
 *      del() removes the element at index from the list.
 */

VOID GEN_LIST::del (LCOUNT index)
{
  //do nothing on invalid indices
    if ((index < 0) || (index >= clen))
        return;

  //destuct the element
    if (flags & LIST_ELEM_DESTRUCT)
        elem_rtn->destruct (arr + (index * elem_size));

  //optimize for last index
    if (index == (clen - 1))
        {
        clen--;
        return;
        }

  //move the list down over the deleted element
    BYTE *d = arr + (index * elem_size);    // addr of deleted element
    BYTE *s = d + elem_size;                // addr of next element
    LCOUNT size  = (clen - index - 1) * elem_size;  // number of bytes to move
    while (--size >= 0)
        *d++ = *s++;

    clen--;

}

/*-h-   VOID GEN_LIST::clear()
 *
 *      Clears the list of all of its elements.  If the elements have
 *      destructors, the destructor is called for each element
 */

VOID GEN_LIST::clear()
{
    BYTE    *elem;
    LCOUNT  index;

  //execute the destructor for each element
    if (flags & LIST_ELEM_DESTRUCT)
        {
        for (elem = arr, index = clen; --index >= 0; elem += elem_size)
            elem_rtn->destruct (elem);
        }

  //empty the list
    clen = 0;
}

/*-h-    GEN_LIST::~GEN_LIST()
 *
 *      Deletes the list and its elements
 */

GEN_LIST::~GEN_LIST()
{
    BYTE    *l;
    LCOUNT  i;

  //delete each element (if necessary)
    if (flags & LIST_ELEM_DESTRUCT)
        {
        for (l = arr, i = clen; --i >= 0; l += elem_size)
            elem_rtn->destruct (l);
        }

  //delete the list itself
    delete [] arr;
}

/*-h-   VOID operator= (list)
 *
 *      const GEN_LIST      &list       - source list
 *
 *      operator= copies list to this.  It deletes any current contents of
 *      the existing list
 */

VOID GEN_LIST::operator= (const GEN_LIST &list)
{
  //do nothing if these are already the same list (list = list)
    if (this == &list)
        return;

  //delete each element (if necessary)
    if (flags & LIST_ELEM_DESTRUCT)
        {
        BYTE *l = arr;
        for (LCOUNT i = clen; --i >= 0; l += elem_size)
            elem_rtn->destruct (l);
        }

  //delete the list itself
    delete [] arr;

  //copy the new list into the old one
    arr_size    = list.arr_size;
    clen        = list.clen;
    elem_size   = list.elem_size;
    elem_rtn    = list.elem_rtn;
    flags       = list.flags;

    arr = new BYTE [arr_size * elem_size];
    if (flags & LIST_ELEM_COPY)
        {
        BYTE *s = list.arr;
        BYTE *d = arr;
        for (LCOUNT i = clen; --i >= 0; s += elem_size, d += elem_size)
            elem_rtn->copy (s, d);
        }
    else /* byte copy is good enough */
        memcpy (arr, list.arr, (int) (clen * elem_size));

}

/*-h-   BOOL GEN_LIST::operator== (const GEN_LIST &list)
 *
 *      const GEN_LIST      &list       - list to compare to
 *
 *      compares each element of this to the specified list.  Returns YES if
 *      there are the same number of elements and each element matches.  The
 *      compare routine is used if provided, otherwise a byte-wise compare
 *      is performed.  The routine is optimized for LWORD and WORD sizes
 */

BOOL GEN_LIST::operator== (const GEN_LIST &list)
{
  //check for different list types or different lengths
    if ((elem_size != list.elem_size) || (clen != list.clen))
        return (NO);

  //if there is a compare routine
    if (flags & LIST_ELEM_CMP)
        {
        FAST BYTE *b1 = arr;
        FAST BYTE *b2 = list.arr;
        for (FAST LCOUNT i = clen; --i >= 0; b1 += elem_size, b2 += elem_size)
            if (elem_rtn->cmp (b1, b2) != 0)
                return (NO);
        return (YES);
        }
    else if (elem_size == 4)
        {
        FAST LWORD  *l1 = (CAST_OK LWORD *)arr;
        FAST LWORD  *l2 = (CAST_OK LWORD *)list.arr;
        for (FAST LCOUNT i = clen; --i >= 0; )
            if (*l1++ != *l2++)
                return (NO);
        return (YES);
        }
    else if (elem_size == 2)
        {
        FAST WORD  *l1 = (WORD *)arr;
        FAST WORD  *l2 = (WORD *)list.arr;
        for (FAST LCOUNT i = clen; --i >= 0; )
            if (*l1++ != *l2++)
                return (NO);
        return (YES);
        }
    else /* not a standard size */
        {
        FAST BYTE *b1 = arr;
        FAST BYTE *b2 = list.arr;
        for (FAST LCOUNT i = clen; --i >= 0; b1 += elem_size, b2 += elem_size)
            if (memcmp (b1, b2, elem_size) != 0)
                return (NO);
        return (YES);
        }

}



