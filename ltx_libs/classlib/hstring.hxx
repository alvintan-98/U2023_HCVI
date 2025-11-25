////////////////////////////////////////////////////////////////////////////
//
//   Copyright 1998, LTX Corporation, Westwood, MA
//
//
//   hstring.hxx  --  Heap string class definition file.
//
//   Revision History:
//
//   200-03-27  alam  Fixed bugs in + and = operators.
//
////////////////////////////////////////////////////////////////////////////

#ifdef CLASS_DOC

NAME
    HString - Class to manage C-style strings stored on the heap.

BASE CLASS
    None

SYNOPSIS
    For public members, please see the class definition, below.

DATA TYPES
    None

DESCRIPTION
    HString is a class designed to simplify the use of strings in the
    C++ environment.  It stores the characters comprising the string
    on the heap and manages the memory as the size of the string
    changes over the object`s lifetime.

    HString objects are extremely useful in situations where the
    ultimate size of the string data being manipulated is not known.
    The example below demonstrates this.

    During construction, a user may specify the minimum size of the
    HString`s internal buffer.  By sizing an HString in this manner,
    reallocations of the internal buffer may be avoided.  The
    default minimum buffer size is currently 16 bytes.

    The size of the buffer (in bytes) allocated to hold the string is
    determined by doubling the buffer size (starting with the minimum
    buffer size) until the buffer is big enough to hold the string
    completely.  So typically, when an HString`s string grows longer
    than its buffer, the size of its buffer is doubled.  The extra
    room helps to control the frequency of resizing the buffer, which
    is a fairly time-consuming operation.  This is, of course, at the
    expense of storage space.

    The HString will free its character buffer when the object is
    destroyed.

    Working with HStrings can be faster or slower than regular C-style
    strings, depending on the operation.  If a buffer resize occurs
    during the operation, however, it will undoubtably be slower.

    HString attempts to intuitively override operators with the hope
    of making code using HStrings more readable than code using C
    string operators.  For example:

    strcmp(a, b) != 0    reads      a != b
    strcat(a, b);        reads      a += b;     (etc...)

    Constant instances of type "const HString" may be created and
    initialized, but not modified.  Passing a "const HString &" to a
    function is an excellent way to ensure that the HString instance
    you pass will not be modified.  When applicable, passing HStrings
    by reference is strongly encouraged so that a copy of the HString
    object will not have to be created.

    An HString can be passed as a function parameter instead of a
    regular C-style string if (and only if) the string is not modified
    by the function.  The compiler should prohibit using an HString in
    a situation where the string might be modified, but the programmer
    can override this protection by "casting away const".  Casting a
    const pointer to non-const pointer is generally a questionable
    idea, but it could be disastrous with HStrings.  It is up to the
    programmer to make sure HStrings are used properly.  Examples:

    HString a = "101", b;
    INT n;

    n = atoi(a);                // This is dandy.
    gets((TEXT *)b.data());    // This trick is a BAD idea. KABOOM.


    Variable-argument functions need help to use HStrings since the
    compiler won`t cast the HString to anything reasonable.  printf()
    is a common example of this.  To use an HString in a printf(),
    you can use either of the two methods:

    printf("Blah is %s\n", (const char *)hs);      * or *
    printf("Blah is %s\n", hs.data());

METHODS
    Please see the definition of each method for a description.

EXAMPLES
    The following code fragment creates an HString, appends all of the
    environment variables that start with 'p' or 'P', then prints the
    string to stdout.

    main(int argc, char **argv, char **environ)
        {
        TEXT **env_var = environ;
        HString env_str = "Environment variables that start with 'p':\n";

        while (*env_var)
            {
            if (**env_var == 'p' || **env_var == 'P')
                {
                env_str += *env_var;
                env_str += "\n";
                }

            env_var++;
            }

        env_str.print();
        }


    There is a test program, .../classlib/test_hstring.cxx, that tests
    the operation of HStrings.

SEE ALSO
    STRM           - stream
    STS            - status

#endif // CLASS_DOC

#ifndef _HSTRING_HXX
#define _HSTRING_HXX

#include "../include/f_strm.hxx"

// Default values.
// 32_to_64_porting.
static const LWORD AbsoluteMinBufferSize = 2,
                   DefaultMinBufferSize  = 16,
                   // This is really resolving to the highest positive
                   // number that can be held by an LCOUNT.
                   MaxBufferSize = (LWORD)(1UL << size_t(sizeof(LWORD) * 8 - 2));

class HString
{
  private:

    // Working minimum buffer size.
    LWORD   m_minBufferSize;

    // Length of string (not including null character).
    LWORD   m_length;

    // Location of actual string storage on the heap.
    TEXT   *m_buffer;

    // Size of the heap buffer.
    LWORD   m_bufSize;

    //
    // Private methods.
    //
    inline VOID init(LWORD minBufferSize);
    VOID resetBuffer(LWORD size);
    inline LWORD calcBufferSize(LWORD length);
    inline TEXT *allocateBuffer(LWORD size);
    VOID set(const TEXT *source, LCOUNT sourceLength);
    VOID cat(const TEXT *source, LCOUNT sourceLength);
    BOOL valid() const
        {
        return (m_buffer != NULL && m_bufSize != 0);
        }

  public:

    //////// Construction / Destruction:

     HString(LWORD minBufferSize = DefaultMinBufferSize);
     HString(const HString &source, LWORD minBufferSize = DefaultMinBufferSize);
     HString(const TEXT *source, LWORD minBufferSize = DefaultMinBufferSize);
      ~HString();


    //////// Assignment

    VOID set(const HString &source)
        {
        // Watch out for "str = str".  Do nothing in that case.
        if (this != &source)
            set(source, source.m_length);
        }
    VOID set(const TEXT *source)
        {
        // Watch out for "str.set(str.data())".  Do nothing in that case.
        if (source != m_buffer || source == NULL)
            set(source, -1); // Pass -1 for length since we don't know it.
        }
    HString &operator = (const HString &source)
        {
	set(source);
        return *this;
        }
    HString &operator = (const TEXT *source)
        {
	set(source);
        return *this;
        }

    // Reset the HString to an empty string.
    VOID clear()     { resetBuffer(m_minBufferSize); }


    //////// Concatenation:

    VOID cat(const HString &source)
        {
        // Bail out if nothing to concatenate.
        if (source.valid() && !source.empty())
            {
            // Do the real work.
            cat(source, source.m_length);
            }
        }
    VOID cat(const TEXT *source)
        { cat(source, -1); } // Pass -1 for length since we don't know it.
    VOID cat(TEXT source)
        { cat(&source, 1); }

    VOID operator += (const HString &source)
        { cat(source); }

    VOID operator += (const TEXT *source)
        { cat(source); }

    VOID operator += (TEXT source)
        { cat(source); }


    //////// Accessors:

    // Get length of string (not including NULL char).
    LWORD length(VOID) const           { return (m_length); }

    // Returns TRUE if string is empty.
    BOOL empty(VOID) const             { return (m_length == 0); }

    // Get a pointer to the internal buffer.  THESE ARE READ ONLY, DO
    // NOT CAST AWAY THE CONST!!!!!
    const TEXT *data(VOID) const       { return (const TEXT *) m_buffer; }
    operator const TEXT*(VOID) const   { return (const TEXT *) m_buffer; }

    // Returns a count of the number of character 'ImportantChar'
    // present in the string.
    LWORD getCountOf(TEXT ImportantChar) const;

    // Print the contents of the string to the specified stream.
    VOID print(STRM &strm = strm_stdout) const
        { strm.printf((TEXT*)"%s",  m_buffer ? m_buffer : "" ); }



    //////// Comparison:

    friend BOOL operator == (const HString &s1, const HString &s2)
        { return (s1.m_length == s2.m_length &&
                  strcmp(s1.m_buffer, s2.m_buffer) == 0); }

    friend BOOL operator == (const HString &s1, const TEXT *s2)
        { return strcmp(s1.m_buffer, s2) == 0; }

    friend BOOL operator == (const TEXT *s1, const HString &s2)
        { return strcmp(s1, s2.m_buffer) == 0; }

    friend BOOL operator != (const HString &s1, const HString &s2)
        { return (s1.m_length != s2.m_length ||
                  strcmp(s1.m_buffer, s2.m_buffer) != 0); }

    friend BOOL operator != (const HString &s1, const TEXT *s2)
        { return strcmp(s1.m_buffer, s2) != 0; }

    friend BOOL operator != (const TEXT *s1, const HString &s2)
        { return strcmp(s1, s2.m_buffer) != 0; }


    //////// Debug:

    // Dump contents of the class members.
    VOID dump(STRM &strm = strm_stdout) const;

    // Get size of internal buffer.
    LWORD debugBufferSize(VOID) const   { return (m_bufSize); }
};

#endif // _HSTRING_HXX
