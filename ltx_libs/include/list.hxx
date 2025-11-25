#ifdef CLASS_DOC

NAME
    GEN_LIST    - simple short lists for simple types

BASE CLASS
    None

SYNOPSIS
    <type>_LIST ()
    <TYPE>_LIST (<TYPE> elem)
    <TYPE>_LIST (<TYPE>_LIST &list)
    VOID        operator= (const <TYPE>_LIST &list)
    VOID        base_append (<TYPE> elem)
    VOID        base_append_uniq (<TYPE> elem)
    <TYPE>      del (LCOUNT index)
    BOOL        base_del_elem (<TYPE> elem)
    LCOUNT      base_find_elem (<TYPE> elem) const
    <TYPE>      &operator[] (LCOUNT index)
    LCOUNT      len() const
    VOID        print (STRM &strm = strm_stdout)
    VOID        print_n (STRM &strm = strm_stdout)
    <TYPE>_LIST operator+ (const <TYPE>_LIST &list) const
    VOID        operator+= (const <TYPE>_LIST &list)
    BOOL        operator== (const <TYPE>_LIST &list)
    VOID        to_arr (VOID *arr)
    VOID        from_arr (VOID *arr, LCOUNT num_elems)
    VOID        clear()

DATA TYPES
    LIST_ELEM       - base class that defines virtual routines for copying,
                      destroying, and printing elements of the list.  It must
                      be defined for any lists containing elements with
                      constructors or destructors or if it is desired to print
                      the lists.  See the comments in its definition (below) or
                      the examples for COUNT, LCOUNT, and TEXTP at the bottom
                      of this file.

TEMPLATE
    DEFINE_LIST (<base type>, <list type>, elem_rtns) will create a list of
    type <list type> with element type <base type>.  Elem_rtns should be an
    object derived from LIST_ELEM.  See description under DATA TYPES.

    DEFINE_LIST (<base type>, <list type>, elem_rtns, <x>) is the same as
    DEFINE_LIST except that it allows extra methods to be defined for the class.
    Any number of public methods may be defined as argument X (subject to the
    normal restrictions on macro arguments)

DESCRIPTION
    The GEN_LIST class is used to implement short lists for simple types.  The list
    elements are stored in an array.  When the array size is exceeded, a new array
    is allocated and the contents of the current one copied to the new one.  Each
    time this happens the size of the array is doubled.

    The result of the array implementation is that adding and deleting to the
    end of the list works efficiently, while operations in the middle of the
    array are more time consuming.  The LIST does, however, provide very good
    locality and array indexing operations are very efficient.  In general,
    however, this class is not designed for time critical operations.  Some of
    the methods could easily be optimized if necessary.  They are implemented
    for simplicity, not speed.

    Since the elements are stored directly in the array, the efficiency varies
    directly with the size of the elements.  This would not be a good technique
    for large elements.

    The GEN_LIST class completely handles all of its memory allocation.  It correctly
    implements assignment and copy.  A full copy of the list and its elements
    is made each time the list is assigned or copied.  The element must provide
    a copy constructor and a destructor for this to work correctly.  This is,
    of course, not necessary for simple types (such as integers, floats, pointers,
    etc). If the copy constructor and destructor are not provided, a simple
    memory copy is used and no delete is performed.

    Lists of pointers should be handled with care.  The object pointed at
    is not copied when an element is copied into, between, or out of a list.
    The memory management of those objects is left entirely to the user of
    the list.

    A macro (DEFINE_LIST) is provided to define type specific lists.  It is
    anticipated that LIST will not be used directly, but only through DEFINE_LIST.
    The methods described in the next section are those provided by
    DEFINE_LIST, not those provided by GEN_LIST (when they differ).

    Some basic lists: COUNT_LIST (list of shorts), WORD_LIST (list of unsigned
    shorts), LCOUNT_LIST (list of longs), and TEXTP_LIST (list of TEXT *) are
    provided herein.

    The name GEN_LIST is used because LIST conflicts with an existing type in
    the compiler.  The include file is, however, still named list.hxx and the
    types created by DEFINE_LIST are normally <type>_LIST not <type>_GEN_LIST.
    GEN_LIST stands for generic list.

METHODS
    <type>_LIST ()

        creates an empty list

    <TYPE>_LIST (<TYPE> elem)

        creates a list with the single element elem.  This provides a conversion
        operator between the element type and the list.  Assigning an element
        to a list will result in a list with one element.  Multiple elements
        can also be concatenated together with operator+() to easily form a
        list with multiple members.  In this case the first operand must be
        explicitly cast to <TYPE>_LIST but the remainder will be cast automatically

    <TYPE>_LIST (<TYPE>_LIST &list)

        copy constructor for the list.  Allows lists to be assigned to one
        another, passed into functions, and returned from functions.

    VOID operator= (const <TYPE>_LIST &list)

        assignment operator for lists.  Deletes anything currently in the
        destination list and copies the contents of the source list into the
        destination.

    VOID base_append (<TYPE> elem)

        Appends the specified elem to the end of the list.  Noticably more
        efficient than using operator+ or operator+=

    VOID base_append_uniq (<TYPE> elem)

        Appends the specified elem to the end of the list if it is not already
        in the list.

    <TYPE> del (LCOUNT index)

        Deletes the element at index from the list and returns the value that
        was there.

    BOOL base_del_elem (<TYPE> elem)

        Deletes the first element in the list that has the same value as elem.
        Returns YES if elem was present in the list, NO otherwise.

    LCOUNT base_find_elem (<TYPE> elem) const

        Searches for the first element in the list that has the same value as
        elem.  Returns the index of the element if it is found, -1 if it is not.

    <TYPE> &operator[] (LCOUNT index)

        Returns a reference to the element that is at index in the list.  Can
        be used on either side of an equals sign.

    LCOUNT len() const

        Returns the length of the list in elements.

    VOID print (STRM &strm = strm_stdout)

        Prints the list to the specified stream.  The list is printed with
        each index and its element on a separate line.

    VOID print_n (STRM &strm = strm_stdout)

        Prints the list to the specified stream.  Like print, but
        does not print the indices of the elements.

    <TYPE>_LIST operator+ (const <TYPE>_LIST &list) const

        Creates a new list that consists of the first operand concatenated with
        the second operand.  Does not modify either operands.  Not the most
        efficient of routines,  If possible, use += or append.

        Because of the constructor from <TYPE> to <TYPE>_LIST, operator+() can
        be used to build a list from elements very neatly.  The statement

            LCOUNT_LIST list = LCOUNT_LIST(1) + 2 + 3 + 4 + 5 + 6

        will initialize list to contain the elements 1..6.

    VOID operator+= (const <TYPE>_LIST &list)

        Appends the specified list to the end of the current list.

    BOOL operator== (const <TYPE>_LIST &list)

        Returns YES if the two lists have the same number of elements and each
        of the elements is the same.  The compare routine is used if provided.

    VOID to_arr (VOID *arr)

        Copies the values in the list into the specified array.  The copy
        constructor is NOT used in making this copy

    VOID from_arr (VOID *arr, LCOUNT num_elems)

        Copies num_elems elements from the arr to the list.  The copy constructor
        is NOT used in making this copy.

    VOID clear()

        Removes every element from the list.  If a destructor is specified,
        it will be executed for every element

EXAMPLES
    The following code fragment creates a TEXT * list with the elements
    "hi", "there", "Mr.", and "Blitz" in two different ways

      //create the list
        TEXTP_LIST  list;

      //easy (but slow) way to create list
        list = TEXTP_LIST ("hi") + "there" + "Mr." + "Blitz";

      //empty out list (by deleting first element until no more left)
        while (list.len())
            list.del(0);

      //faster (but less elegant) way to create list
        list.append ("hi");
        list.append ("there");
        list.append ("Mr.");
        list.append ("Blitz");

SEE ALSO
    lman ll

KEYWORDS
    LIST        - list text count lcount

REVISION HISTORY

    00-Jan-12   vgm     Changed the name of the functions append, append_uniq, find_elem
                        and del_elem to remove warning derived class function hides the
                        base class function. Also added one more method
                        BOOL operator== (const GEN_LIST &list)
                        to class list_type.
    96-10-15    sherryl Made LISTs destructor virtual so it will be called by LISTs
                        created with the DEFINE_LIST macro.
    24-Feb-94   alski   Changed the element pointer for the generic lists from
                        the globals used to NULL since that do not appear to be
                        used and are causing problems on the Sun. An example is
                        DEFINE_LIST (COUNT, COUNT_LIST, &count_elem) to
                        DEFINE_LIST (COUNT, COUNT_LIST, NULL).
    08-Feb-94   judd    Backing off on last fix.  We created a parameterless
                              CTOR for the class that was the basis for
                              the list instead.
    04-Feb-94   judd    Split "type val = operator[]..." into
                              "type val; val = operator[]..." to get around
                              g++ compiler complaint.  Initialization is
                              different than assignment but I am not sure
                              why the compiler was complaining.
    17-Jan-94   judd    Added 'const' keyword to 'copy' and 'cmp' parameters.
    12-11-92    Ken     Added extensible list class macro DEFINE_LIST_X
    21-Jul-92   alb     added print_n ()
    01-Jul-91   JHP     Added operator==
    30-May-91   JHP     added from_arr() and find_elem() methods
    15-May-91   JHP     Added append_uniq method and changed del_elem() method
                        to returns whether or not the element was found in the list
    10-May-91   JHP     Added to_arr() method
    08-May-91   JHP     Added del_elem() method
    03-May-91   JHP     Added BYTE pointer lists (BYTEP_LIST)
    25-Jan-91   JHP     added word lists (WORD_LIST)
    16-Jan-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef LIST_HXX
#define LIST_HXX

#include "include/f_strm.hxx"

//
// Class that provides element specific routines to the LIST class
//
class LIST_ELEM
    { public:
    virtual ~LIST_ELEM() {}

    virtual VOID copy (const VOID * /*src*/, const VOID */*dst*/)   // creates copy of src in dst
        { }
    virtual VOID destruct (VOID */*elem*/)              // deletes any memory used by elem
        { }
    virtual VOID print (VOID *, STRM &)             // prints the element
        { }
    virtual INT cmp (const VOID *, const VOID *)                // compares the two args
        { return (-1); }
    virtual WORD rtn_flags()            // returns flags indicating what routines
                                        // are present (see definition below)
        { return (0); }
    };

const WORD LIST_ELEM_COPY       = 0x0001;   // copy routine is present
const WORD LIST_ELEM_DESTRUCT   = 0x0002;   // destruct routine is present
const WORD LIST_ELEM_PRINT      = 0x0004;   // print routine is present
const WORD LIST_ELEM_CMP        = 0x0008;   // compare routine is present

class GEN_LIST
    {
    BYTE        *arr;           // list storage
    LCOUNT      arr_size;       // current size of the array (in elements)
    LCOUNT      clen;           // current length of list (in elements)
    WORD        elem_size;      // size of each element (bytes)
    WORD        flags;          // routine flags for elem_rtn
    LIST_ELEM   *elem_rtn;      // object that contains element specific routines
public:
    /**/ GEN_LIST (INT byte_size, LIST_ELEM *elem = NULL);
    /**/ GEN_LIST (const GEN_LIST &);
    /**/  virtual ~GEN_LIST ();
    VOID            operator= (const GEN_LIST &);
    VOID            base_append (const VOID *elem);
    VOID            base_append_uniq (const VOID *elem);
    VOID            *operator[] (LCOUNT index) const
                        {
                        if ((index >= 0) && (index < clen))
                            return (arr + (elem_size * index));
                        else
                            return (NULL);
                        }
    BOOL            operator== (const GEN_LIST &list);
    LCOUNT          len() const
                        { return (clen); }
    VOID            del (LCOUNT index);
    BOOL            base_del_elem (const VOID *elem);
    LCOUNT          base_find_elem (const VOID *elem) const;
    VOID            clear();
    };

//  DEFINE_LIST (type, list_type, elem)
//
//      type        - type of list elements
//      list_type   - name to use for resulting list class (normally <type>_LIST
//      elem        - implementation of LIST_ELEM for this element type, NULL
//                    if not necessary
//
#define DEFINE_LIST(type, list_type, elem) \
\
class list_type : public GEN_LIST \
    { public: \
    /**/ list_type () : GEN_LIST (sizeof (type), elem) \
                        {} \
    /**/ list_type (type element) : GEN_LIST (sizeof (type), elem) \
                        { GEN_LIST::base_append (&element); } \
    /**/ list_type (const list_type &lt) : GEN_LIST (lt) \
                        {} \
    VOID            operator= (const list_type &lt) \
                        { GEN_LIST::operator= (lt); } \
    VOID            append (const type element) \
                        { GEN_LIST::base_append (&element); } \
    VOID            append_uniq (const type element) \
                        { GEN_LIST::base_append_uniq (&element); } \
    type            &operator[] (LCOUNT index) const \
                        { return (*(type *)GEN_LIST::operator[](index)); } \
    BOOL            operator== (const list_type &list) \
                        { return (GEN_LIST::operator== (list)); } \
    type            del (LCOUNT index) \
                        { type val = operator[] (index); GEN_LIST::del(index); return (val); } \
    BOOL            del_elem (const type element) \
                        { return (GEN_LIST::base_del_elem (&element)); } \
    LCOUNT          find_elem (const type element) const \
                        { return (GEN_LIST::base_find_elem (&element)); } \
    VOID            operator+= (const list_type &lt) \
                        { for (LCOUNT i = 0; i < lt.len(); i++) \
                            append (lt[i]); } \
private: \
    BOOL            operator== (const GEN_LIST &list) \
                        { return (GEN_LIST::operator== (list)); } \
    }


//  DEFINE_LIST_X (type, list_type, elem, x)
//
//      type        - type of list elements
//      list_type   - name to use for resulting list class (normally <type>_LIST
//      elem        - implementation of LIST_ELEM for this element type, NULL
//                    if not necessary
//      x           - instance specific methods
//
#define DEFINE_LIST_X(type, list_type, elem, x) \
\
class list_type : public GEN_LIST \
    { public: \
    /**/ list_type () : GEN_LIST (sizeof (type), elem) \
                        {} \
    /**/ list_type (type element) : GEN_LIST (sizeof (type), elem) \
                        { GEN_LIST::base_append (&element); } \
    /**/ list_type (const list_type &lt) : GEN_LIST (lt) \
                        {} \
    VOID            operator= (const list_type &lt) \
                        { GEN_LIST::operator= (lt); } \
    VOID            append (const type element) \
                        { GEN_LIST::base_append (&element); } \
    VOID            append_uniq (const type element) \
                        { GEN_LIST::base_append_uniq (&element); } \
    type            &operator[] (LCOUNT index) const \
                        { return (*(type *)GEN_LIST::operator[](index)); } \
    BOOL            operator== (const list_type &list) \
                        { return (GEN_LIST::operator== (list)); } \
    type            del (LCOUNT index) \
                        { type val = operator[] (index); GEN_LIST::del(index); return (val); } \
    BOOL            del_elem (const type element) \
                        { return (GEN_LIST::base_del_elem (&element)); } \
    LCOUNT          find_elem (const type element) const \
                        { return (GEN_LIST::base_find_elem (&element)); } \
    list_type       operator+ (const list_type &lt) const \
                        {  \
                        list_type dest; \
                        GEN_LIST::concat (lt, dest); \
                        return (dest); \
                        } \
    VOID            operator+= (const list_type &lt) \
                        { for (LCOUNT i = 0; i < lt.len(); i++) \
                            append (lt[i]); } \
    x \
    }

//
// COUNT_LIST (list of shorts)
//
class COUNT_ELEM : public LIST_ELEM
    { public:
    VOID    print (VOID *elem, STRM &strm)
                { strm.printf ("%d", *(COUNT *)elem); }
    WORD    rtn_flags()
                { return (LIST_ELEM_PRINT); }
    };

extern COUNT_ELEM count_elem;
//DEFINE_LIST (COUNT, COUNT_LIST, &count_elem);
DEFINE_LIST (COUNT, COUNT_LIST, NULL);

//
// WORD_LIST (list of unsigned shorts)
//
class WORD_ELEM : public LIST_ELEM
    { public:
    VOID    print (VOID *elem, STRM &strm)
                { strm.printf ("%d", *(WORD *)elem); }
    WORD    rtn_flags()
                { return (LIST_ELEM_PRINT); }
    };

extern WORD_ELEM word_elem;
//DEFINE_LIST (WORD, WORD_LIST, &word_elem);
DEFINE_LIST (WORD, WORD_LIST, NULL);

//
// LCOUNT_LIST (list of longs)
//
class LCOUNT_ELEM : public LIST_ELEM
    { public:
    VOID    print (VOID *elem, STRM &strm)
                { strm.printf ("%d", *(LCOUNT *)elem); }
    WORD    rtn_flags()
                { return (LIST_ELEM_PRINT); }
    };

extern LCOUNT_ELEM lcount_elem;
//DEFINE_LIST (LCOUNT, LCOUNT_LIST, &lcount_elem);
DEFINE_LIST (LCOUNT, LCOUNT_LIST, NULL);

//
// TEXTP_LIST (list of TEXT *)
//
class TEXTP_ELEM : public LIST_ELEM
    { public :
    VOID    print (VOID *elem, STRM &strm)
                { strm.printf ("%s", *(TEXT **)elem); }
    WORD    rtn_flags()
                { return (LIST_ELEM_PRINT); }
    };

extern TEXTP_ELEM textp_elem;
//DEFINE_LIST (TEXT *, TEXTP_LIST, &textp_elem);
DEFINE_LIST (TEXT *, TEXTP_LIST, NULL);

//
// BYTEP_LIST (list of BYTE *)
//
class BYTEP_ELEM : public LIST_ELEM
    { public :
    VOID    print (VOID *elem, STRM &strm)
                { strm.printf ("%08X", *(BYTE **)elem); }
    WORD    rtn_flags()
                { return (LIST_ELEM_PRINT); }
    };

extern BYTEP_ELEM bytep_elem;
//DEFINE_LIST (BYTE *, BYTEP_LIST, &bytep_elem);
DEFINE_LIST (BYTE *, BYTEP_LIST, NULL);

#endif // LIST
