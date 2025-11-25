#pragma once

#include "BasicVars.h"
#include "IterVars.h"


// ****************************** Unison ***************************************
// StringVars.h
// Structured variable definitions for String classes.
// ****************************** Unison ***************************************

namespace UTL {

const int StringEnd = -1;

// ***************************************************************************** 

// StringS class


class StringS : public BasicVar
{

public:
    // Administration


    StringS(const char *st = NULL, int reserve_size = 0);    // default and initialization constructor
    explicit StringS(const MagicVar &);                          // initialize with UTL_VOID, etc.
    StringS(const StringS &);                           // copy constructor
    ~StringS();                                         // destructor

    // index operator


    char & operator [] (int position);
    char operator [] (int position) const;
    // Concatenation


    StringS operator + (const char *) const;            // addition
    StringS operator + (const StringS &) const;         // addition
    StringS operator + ( const BasicVar & ) const;      // addition
    // Conditional operators


    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const char *) const;              // logical equal
    bool operator == (const StringS &) const;           // logical equal
    bool operator != (const char *) const;              // logical not equal
    bool operator != (const StringS &) const;           // logical not equal
    bool operator < (const char *) const;               // logical less than
    bool operator < (const StringS &) const;            // logical less than
    bool operator <= (const char *) const;              // logical less than or equal
    bool operator <= (const StringS &) const;           // logical less than or equal
    bool operator > (const char *) const;               // logical greater than
    bool operator > (const StringS &) const;            // logical greater than
    bool operator >= (const char *) const;              // logical greater than or equal
    bool operator >= (const StringS &) const;           // logical greater than or equal
    // Assignment operators


    StringS &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    StringS &operator = (const char *);                 // equal
    StringS &operator = (const StringS &);              // equal
    StringS &operator += (const char *);                // plus equal
    StringS &operator += (const StringS &);             // plus equal
    // Casting operators


    operator const char * () const;                     // get an const char * back
    // Services

    // return the length of the string

    const IntS Length() const;
    // insert a string at specified position

    StringS &Insert(const IntS &position, const StringS &str);
    // erase string from specified position for
    // specified number of characters.

    StringS &Erase(const IntS &position, const IntS &length);
    // erase the complete string.

    StringS &Erase();
    // replaces specified range of string with
    // specified string.

    StringS &Replace(const IntS &position, const IntS& length, const StringS &str);
    // Search forward to find a specified string 
    // starting at specified position.

    const IntS Find(const StringS &str, int position = 0) const;
    // Search backward to find a specified string 
    // starting at specified position.

    const IntS RFind(const StringS &str, int position = StringEnd) const;
    // Return a sub portion of the string based
    // on specified position and length. Passing
    // StringEnd for length will return to the
    // end of the string.

    const StringS Substring(const IntS &position, const IntS &length) const;

    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_SCALAR_S;
protected:
    explicit StringS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// StringM class

class StringM : public BasicVar
{

public:
    // Administration


    StringM();
    StringM(const char *st, int reserve_size = 0);      // initialization constructor
    StringM(const StringS &);                           // initialization constructor
    explicit StringM(const MagicVar &);                          // initialize with UTL_VOID, etc.
    StringM(const StringM &);                           // copy constructor
    ~StringM();                                         // destructor

    // Special operators


    StringSRef operator [] (SITE);                        // access to data on specified site
    const StringS operator [] (SITE) const;             // safe access version for reading
    // Concatenation


    const StringM operator + (const char *) const;      // addition
    const StringM operator + (const StringS &) const;   // addition
    const StringM operator + (const StringM &) const;   // addition
    // Conditional operators


    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const char *) const;              // logical equal
    bool operator == (const StringS &) const;           // logical equal
    bool operator == (const StringM &) const;           // logical equal
    bool operator != (const char *) const;              // logical not equal
    bool operator != (const StringS &) const;           // logical not equal
    bool operator != (const StringM &) const;           // logical not equal
    bool operator < (const char *) const;               // logical less than
    bool operator < (const StringS &) const;            // logical less than
    bool operator < (const StringM &) const;            // logical less than
    bool operator <= (const char *) const;              // logical less than or equal
    bool operator <= (const StringS &) const;           // logical less than or equal
    bool operator <= (const StringM &) const;           // logical less than or equal
    bool operator > (const char *) const;               // logical greater than
    bool operator > (const StringS &) const;            // logical greater than
    bool operator > (const StringM &) const;            // logical greater than
    bool operator >= (const char *) const;              // logical greater than or equal
    bool operator >= (const StringS &) const;           // logical greater than or equal
    bool operator >= (const StringM &) const;           // logical greater than or equal
    // Assignment operators


    StringM &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    StringM &operator = (const char *);                 // equal
    StringM &operator = (const StringS &);              // equal
    StringM &operator = (const StringM &);              // equal
    StringM &operator += (const char *);                // plus equal
    StringM &operator += (const StringS &);             // plus equal
    StringM &operator += (const StringM &);             // plus equal
    // Services

    // return the length of the string

    const IntM Length() const;
    // insert a string at specified position

    StringM &Insert(const IntM &position, const StringM &str);
    // erase string from specified position for
    // specified number of characters.

    StringM &Erase(const IntM &position, const IntM &length);
    // erase the complete string.
    StringM &Erase();
    // replaces specified range of string with
    // specified string.

    StringM &Replace(const IntM &position, const IntM& length, const StringM &str);
    // Search forward to find a specified string 
    // starting at specified position.

    const IntM Find(const StringM &str) const;
    const IntM Find(const StringM &str, const IntM &position) const;
    // Search backward to find a specified string 
    // starting at specified position.

    const IntM RFind(const StringM &str) const;
    const IntM RFind(const StringM &str, const IntM &position) const;
    // Return a sub portion of the string based
    // on specified position and length. Passing
    // StringEnd for length will return to the
    // end of the string.

    const StringM Substring(const IntM &position, const IntM &length) const;
    // returns true if value in any site is equal to same
    // site on the specified variable.



    bool AnyEqual(const StringM &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.

    bool AllNotEqual(const StringM &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.

    bool AnyLess(const StringM &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.

    bool AnyLessOrEqual(const StringM &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.

    bool AnyGreater(const StringM &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.

    bool AnyGreaterOrEqual(const StringM &) const;

    // returns multisite bool representing the test
    // for equal on each site.

    const BoolM Equal(const StringM &) const;
    // returns multisite bool representing the test
    // for not equal on each site.

    const BoolM NotEqual(const StringM &) const;
    // returns multisite bool representing the test
    // for less than on each site.

    const BoolM Less(const StringM &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.

    const BoolM LessOrEqual(const StringM &) const;
    // returns multisite bool representing the test
    // for greater than on each site.

    const BoolM Greater(const StringM &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.

    const BoolM GreaterOrEqual(const StringM &) const;

    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.



    void LoadedSitesAssign(const StringM &);


    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_SCALAR_M;
protected:
    explicit StringM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};



// ***************************************************************************** 
// RWStringS1DIter class - Read / Write data iterator class for StringS1D class.

class StringS1D;                                        // forward reference


class RWStringS1DIter : public RWIterBase<StringS>
{
public:
    RWStringS1DIter() : RWIterBase<StringS>() {}
    RWStringS1DIter(const RWStringS1DIter & ot) : RWIterBase<StringS>(ot) {}
    // Assignment operators
    SV_ITER_INHERIT_ASSIGN(RWStringS1DIter, RWIterBase<StringS>);
    RWStringS1DIter &operator = (StringS1D &);          // iterator for read / write
};

// ***************************************************************************** 
// RStringS1DIter class - Read only data iterator class for StringS1D class.

class RStringS1DIter : public RIterBase<StringS>
{
public:
    RStringS1DIter() : RIterBase<StringS>() {}
    RStringS1DIter(const RStringS1DIter & ot) : RIterBase<StringS>(ot) {}
    RStringS1DIter(const RWStringS1DIter & ot) : RIterBase<StringS>(ot) {}
    // Assignment operators
    SV_ITER_INHERIT_ASSIGN(RStringS1DIter, RIterBase<StringS>);
    RStringS1DIter &operator = (const StringS1D &);           // iterator for read
};

// ***************************************************************************** 
// StringS1D class

class StringS1D : public BasicVar
{
public:
    // Administration
    explicit StringS1D(int size = 0);                   // default and initialization constructor, size only
    explicit StringS1D(int size, const char *);         // initialization constructor, size and default
    explicit StringS1D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    StringS1D(const StringS1D &);                       // copy constructor
    template<size_t DIM>
    StringS1D(const char * const (&arr)[DIM]);                // Static C array constructor
    ~StringS1D();                                       // destructor
    // Special operators
    StringS &operator [] (int);                         // read or write a location
    const StringS operator [] (int) const;              // read a location
    // Concatenation
    const StringS1D operator + (const char *) const;    // cat to every string in array
    const StringS1D operator + (const StringS &) const; // cat to every string in array
    const StringS1D operator + (const StringS1D &) const;    // cat to every string in array
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringS &) const;           // logical equal
    bool operator == (const StringS1D &) const;         // logical equal
    bool operator != (const StringS &) const;           // logical not equal
    bool operator != (const StringS1D &) const;         // logical not equal
    bool operator < (const StringS &) const;            // logical less than
    bool operator < (const StringS1D &) const;          // logical less than
    bool operator <= (const StringS &) const;           // logical less than or equal
    bool operator <= (const StringS1D &) const;         // logical less than or equal
    bool operator > (const StringS &) const;            // logical greater than
    bool operator > (const StringS1D &) const;          // logical greater than
    bool operator >= (const StringS &) const;           // logical greater than or equal
    bool operator >= (const StringS1D &) const;         // logical greater than or equal
    // Assignment operators
    StringS1D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    StringS1D &operator = (const char *);               // assigns all elements
    StringS1D &operator = (const StringS &);            // assigns all elements
    StringS1D &operator = (const StringS1D &);          // assigns all elements
    template<size_t DIM>
    StringS1D &operator = (const char * const (&arr)[DIM]);   // Static C array constructor
    StringS1D &operator += (const char *);              // cat to every string in array
    StringS1D &operator += (const StringS &);           // cat to every string in array
    StringS1D &operator += (const StringS1D &);         // cat to every string in array
    // Services
    // return the length of the string

    const IntS1D Length() const;
    // insert a string at specified position in each
    // string in the array

    StringS1D &Insert(const IntS &position, const StringS &str);
    // erase all the strings in the array.

    StringS1D &Erase();
    // replaces specified range of each string with
    // specified string.

    StringS1D &Replace(const IntS &position, const IntS& length, const StringS &str);
    // get a slice of the major dimension

    StringS1D Slice(int start, int end) const;    // readable version
    StringS1DRef Slice(int start, int end);                // read - write version
    // get the size of the array
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWStringS1DIter Begin();                      // read / write version
    const RStringS1DIter Begin() const;                 // read only version
    // Get an instance of a reverse iterator for this array
    const RWStringS1DIter RBegin();                     // read / write version
    const RStringS1DIter RBegin() const;                // read only version
    // returns true if value is equal in any element.
    bool AnyEqual(const char *) const;
    bool AnyEqual(const StringS1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const char *) const;
    bool AllNotEqual(const StringS1D &) const;
    // returns true if value is less in any element.
    bool AnyLess(const char *) const;
    bool AnyLess(const StringS1D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const char *) const;
    bool AnyLessOrEqual(const StringS1D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const char *) const;
    bool AnyGreater(const StringS1D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const char *) const;
    bool AnyGreaterOrEqual(const StringS1D &) const;
    // returns array of bool representing the test 
    // for equal per index
    const BoolS1D Equal(const char *) const;
    const BoolS1D Equal(const StringS1D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    const BoolS1D NotEqual(const char *) const;
    const BoolS1D NotEqual(const StringS1D &) const;
    // returns array of bool representing the test 
    // for less than per index

    const BoolS1D Less(const char *) const;
    const BoolS1D Less(const StringS1D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index

    const BoolS1D LessOrEqual(const char *) const;
    const BoolS1D LessOrEqual(const StringS1D &) const;
    // returns array of bool representing the test 
    // for greater than per index

    const BoolS1D Greater(const char *) const;
    const BoolS1D Greater(const StringS1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index

    const BoolS1D GreaterOrEqual(const char *) const;
    const BoolS1D GreaterOrEqual(const StringS1D &) const;

    friend class RWStringS1DIter;
    friend class RStringS1DIter;
    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_ARRAY_S1D;
protected:
    explicit StringS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, const char * const *);
};

// ***************************************************************************** 
// StringM1D class


class StringM1D : public BasicVar
{
public:
    // Administration
    explicit StringM1D(int size = 0);                   // default and initialization constructor, size only
    explicit StringM1D(int size, const char *);         // initialization constructor, size and default
    explicit StringM1D(int size, const StringS &);      // initialization constructor, size and default
    explicit StringM1D(int size, const StringM &);      // initialization constructor, size and default
    StringM1D(const StringS1D &);                       // initialization constructor from S1D
    explicit StringM1D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    StringM1D(const StringM1D &);                       // copy constructor
    template<size_t DIM>
    StringM1D(const char * const (&arr)[DIM]);                // Static C array constructor
    ~StringM1D();                                       // destructor
    // Special operators
    const StringM operator [] (int) const;              // read a location
    StringS1DRef operator [] (SITE);                      // access to data on specified site
    const StringS1D operator [] (SITE) const;           // safe access version for reading
    // Concatenation
    const StringM1D operator + (const char *) const;    // cat to every string in array
    const StringM1D operator + (const StringM &) const; // cat to every string in array
    const StringM1D operator + (const StringS1D &) const;    // cat to each string in array
    const StringM1D operator + (const StringM1D &) const;    // cat to each string in array
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const char *) const;              // logical equal
    bool operator == (const StringS &) const;           // logical equal
    bool operator == (const StringM &) const;           // logical equal
    bool operator == (const StringS1D &) const;         // logical equal
    bool operator == (const StringM1D &) const;         // logical equal
    bool operator != (const char *) const;              // logical not equal
    bool operator != (const StringS &) const;           // logical not equal
    bool operator != (const StringM &) const;           // logical not equal
    bool operator != (const StringS1D &) const;         // logical not equal
    bool operator != (const StringM1D &) const;         // logical not equal
    bool operator < (const char *) const;               // logical less than
    bool operator < (const StringS &) const;            // logical less than
    bool operator < (const StringM &) const;            // logical less than
    bool operator < (const StringS1D &) const;          // logical less than
    bool operator < (const StringM1D &) const;          // logical less than
    bool operator <= (const char *) const;              // logical less than or equal
    bool operator <= (const StringS &) const;           // logical less than or equal
    bool operator <= (const StringM &) const;           // logical less than or equal
    bool operator <= (const StringS1D &) const;         // logical less than or equal
    bool operator <= (const StringM1D &) const;         // logical less than or equal
    bool operator > (const char *) const;               // logical greater than
    bool operator > (const StringS &) const;            // logical greater than
    bool operator > (const StringM &) const;            // logical greater than
    bool operator > (const StringS1D &) const;          // logical greater than
    bool operator > (const StringM1D &) const;          // logical greater than
    bool operator >= (const char *) const;              // logical greater than or equal
    bool operator >= (const StringS &) const;           // logical greater than or equal
    bool operator >= (const StringM &) const;           // logical greater than or equal
    bool operator >= (const StringS1D &) const;         // logical greater than or equal
    bool operator >= (const StringM1D &) const;         // logical greater than or equal
    // Assignment operators
    StringM1D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    StringM1D &operator = (const char *);               // assign to every string in array
    StringM1D &operator = (const StringS &);            // assign to every string in array
    StringM1D &operator = (const StringM &);            // assign to every string in array
    StringM1D &operator = (const StringS1D &);          // assign to every site
    StringM1D &operator = (const StringM1D &);          // assign
    template<size_t DIM>
    StringM1D &operator = (const char * const (&arr)[DIM]);   // Static C array constructor
    StringM1D &operator += (const char *);              // cat to every string in array
    StringM1D &operator += (const StringS &);           // cat to every string in array
    StringM1D &operator += (const StringM &);           // cat to every string in array
    StringM1D &operator += (const StringS1D &);         // cat to each string in array
    StringM1D &operator += (const StringM1D &);         // cat to each string in array
    // Services
    // return the length of the string
    const IntM1D Length() const;
    // insert a string at specified position
    StringM1D &Insert(const IntS &position, const StringM &str);
    // erase all strings
    StringM1D &Erase();
    // replaces specified range of string with
    // specified string.
    StringM1D &Replace(const IntM &position, const IntM& length, const StringM &str);
    // get a slice of the major dimension
    // readable version
    StringM1D Slice(int start, int end) const;
    StringM1D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    StringM1DRef Slice(int start, int end);
    StringM1DRef Slice(const IntM & start, const IntM & end);
    // get the size of the array
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const char *, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, const StringM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index, const StringM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(const char *) const;
    bool AnyEqual(const StringS &) const;
    bool AnyEqual(const StringM &) const;
    bool AnyEqual(const StringS1D &) const;
    bool AnyEqual(const StringM1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const char *) const;
    bool AllNotEqual(const StringS &) const;
    bool AllNotEqual(const StringM &) const;
    bool AllNotEqual(const StringS1D &) const;
    bool AllNotEqual(const StringM1D &) const;
    // returns true if value is less in any element.
    bool AnyLess(const char *) const;
    bool AnyLess(const StringS &) const;
    bool AnyLess(const StringM &) const;
    bool AnyLess(const StringS1D &) const;
    bool AnyLess(const StringM1D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const char *) const;
    bool AnyLessOrEqual(const StringS &) const;
    bool AnyLessOrEqual(const StringM &) const;
    bool AnyLessOrEqual(const StringS1D &) const;
    bool AnyLessOrEqual(const StringM1D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const char *) const;
    bool AnyGreater(const StringS &) const;
    bool AnyGreater(const StringM &) const;
    bool AnyGreater(const StringS1D &) const;
    bool AnyGreater(const StringM1D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const char *) const;
    bool AnyGreaterOrEqual(const StringS &) const;
    bool AnyGreaterOrEqual(const StringM &) const;
    bool AnyGreaterOrEqual(const StringS1D &) const;
    bool AnyGreaterOrEqual(const StringM1D &) const;

    // returns array of bool representing the test 
    // for equal
    const BoolM1D Equal(const char *) const;
    const BoolM1D Equal(const StringS &) const;
    const BoolM1D Equal(const StringM &) const;
    const BoolM1D Equal(const StringS1D &) const;
    const BoolM1D Equal(const StringM1D &) const;
    // returns array of bool representing the test 
    // for not equal
    const BoolM1D NotEqual(const char *) const;
    const BoolM1D NotEqual(const StringS &) const;
    const BoolM1D NotEqual(const StringM &) const;
    const BoolM1D NotEqual(const StringS1D &) const;
    const BoolM1D NotEqual(const StringM1D &) const;
    // returns array of bool representing the test 
    // for less than
    const BoolM1D Less(const char *) const;
    const BoolM1D Less(const StringS &) const;
    const BoolM1D Less(const StringM &) const;
    const BoolM1D Less(const StringS1D &) const;
    const BoolM1D Less(const StringM1D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    const BoolM1D LessOrEqual(const char *) const;
    const BoolM1D LessOrEqual(const StringS &) const;
    const BoolM1D LessOrEqual(const StringM &) const;
    const BoolM1D LessOrEqual(const StringS1D &) const;
    const BoolM1D LessOrEqual(const StringM1D &) const;
    // returns array of bool representing the test 
    // for greater than
    const BoolM1D Greater(const char *) const;
    const BoolM1D Greater(const StringS &) const;
    const BoolM1D Greater(const StringM &) const;
    const BoolM1D Greater(const StringS1D &) const;
    const BoolM1D Greater(const StringM1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    const BoolM1D GreaterOrEqual(const char *) const;
    const BoolM1D GreaterOrEqual(const StringS &) const;
    const BoolM1D GreaterOrEqual(const StringM &) const;
    const BoolM1D GreaterOrEqual(const StringS1D &) const;
    const BoolM1D GreaterOrEqual(const StringM1D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const StringM1D &);
    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_ARRAY_M1D;
protected:
    explicit StringM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, const char * const *);
};

// ***************************************************************************** 
// RWStringS2DIter class - Read / Write data iterator class for StringS2D class.

class StringS2D;                                        // forward reference


class RWStringS2DIter
{
public:
    RWStringS2DIter();
    RWStringS2DIter(const RWStringS2DIter &);
    ~RWStringS2DIter();
    // Traversal operators
    RWStringS2DIter &operator ++ ();
    RWStringS2DIter &operator += (int);
    RWStringS2DIter &operator -- ();
    RWStringS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWStringS2DIter &) const;
    bool operator != (const RWStringS2DIter &) const;
    // Assignment operators
    RWStringS2DIter &operator = (const RWStringS2DIter &);    // copy another iterator
    RWStringS2DIter &operator = (StringS2D &);          // iterator for read / write
    // Dref operator
    StringS1DRef operator * ();                           // access for read / write
    const StringS1D &operator * () const;               // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RStringS2DIter class - Read only data iterator class for StringS2D class.

class RStringS2DIter
{
public:
    RStringS2DIter();
    RStringS2DIter(const RStringS2DIter &);
    RStringS2DIter(const RWStringS2DIter &);
    ~RStringS2DIter();
    // Traversal operators
    RStringS2DIter &operator ++ ();
    RStringS2DIter &operator += (int);
    RStringS2DIter &operator -- ();
    RStringS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RStringS2DIter &) const;
    bool operator != (const RStringS2DIter &) const;
    // Assignment operators
    RStringS2DIter &operator = (const RStringS2DIter &);    // copy another iterator
    RStringS2DIter &operator = (const RWStringS2DIter &);    // copy RW iterator
    RStringS2DIter &operator = (const StringS2D &);     // iterator for read / write
    // Dref operator
    const StringS1D &operator * () const;               // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// StringS2D class

class StringS2D : public BasicVar
{
public:
    // Administration
    explicit StringS2D(int dim2 = 0, int dim1 = 0);     // default and initialization constructor, size only
    explicit StringS2D(int dim2, int dim1, const char * val);    // initialization constructor, size and default
    explicit StringS2D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    StringS2D(const StringS2D &);                       // copy constructor
    template<size_t DIM1,size_t DIM2>
    StringS2D(const char * const (&arr)[DIM1][DIM2]);         // Static C array constructor
    ~StringS2D();                                       // destructor
    // Special operators
    StringS1DRef operator [] (int);                        // read or write a location
    const StringS1D operator [] (int) const;            // read a location
    // Unary operators
    // Concatenation
    const StringS2D operator + (const char *) const;    // addition
    const StringS2D operator + (const StringS &) const; // addition
    const StringS2D operator + (const StringS2D &) const;    // addition
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const char *) const;              // logical equal
    bool operator == (const StringS &) const;           // logical equal
    bool operator == (const StringS2D &) const;         // logical equal
    bool operator != (const char *) const;              // logical not equal
    bool operator != (const StringS &) const;           // logical not equal
    bool operator != (const StringS2D &) const;         // logical not equal
    bool operator < (const char *) const;               // logical less than
    bool operator < (const StringS &) const;            // logical less than
    bool operator < (const StringS2D &) const;          // logical less than
    bool operator <= (const char *) const;              // logical less than or equal
    bool operator <= (const StringS &) const;           // logical less than or equal
    bool operator <= (const StringS2D &) const;         // logical less than or equal
    bool operator > (const char *) const;               // logical greater than
    bool operator > (const StringS &) const;            // logical greater than
    bool operator > (const StringS2D &) const;          // logical greater than
    bool operator >= (const char *) const;              // logical greater than or equal
    bool operator >= (const StringS &) const;           // logical greater than or equal
    bool operator >= (const StringS2D &) const;         // logical greater than or equal
    // Assignment operators
    StringS2D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    StringS2D &operator = (const char *);               // equal
    StringS2D &operator = (const StringS &);            // equal
    StringS2D &operator = (const StringS2D &);          // equal
    template<size_t DIM1,size_t DIM2>
    StringS2D &operator = (const char * const (&arr)[DIM1][DIM2]); // Static C array constructor
    StringS2D &operator += (const char *);              // plus equal
    StringS2D &operator += (const StringS &);           // plus equal
    StringS2D &operator += (const StringS2D &);         // plus equal
    // Services
    const IntS2D Length() const;
    // insert a string at specified position in each
    // string in the array
    StringS2D &Insert(const IntS &position, const StringS &str);
    // erase all the strings in the array.
    StringS2D &Erase();
    // replaces specified range of each string with
    // specified string.
    StringS2D &Replace(const IntS &position, const IntS& length, const StringS &str);
    // get a slice of the major dimension
    StringS2D Slice(int start, int end) const;    // readable version
    StringS2DRef Slice(int start, int end);                // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWStringS2DIter Begin();                      // read / write version
    const RStringS2DIter Begin() const;                 // read only version
    // Get an instance of a reverse iterator for this array
    const RWStringS2DIter RBegin();                     // read / write version
    const RStringS2DIter RBegin() const;                // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const char *) const;
    bool AnyEqual(const StringS &) const;
    bool AnyEqual(const StringS2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const char *) const;
    bool AllNotEqual(const StringS &) const;
    bool AllNotEqual(const StringS2D &) const;
    // returns true if value is less in any element.
    bool AnyLess(const char *) const;
    bool AnyLess(const StringS &) const;
    bool AnyLess(const StringS2D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const char *) const;
    bool AnyLessOrEqual(const StringS &) const;
    bool AnyLessOrEqual(const StringS2D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const char *) const;
    bool AnyGreater(const StringS &) const;
    bool AnyGreater(const StringS2D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const char *) const;
    bool AnyGreaterOrEqual(const StringS &) const;
    bool AnyGreaterOrEqual(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for equal per index
    const BoolS2D Equal(const char *) const;
    const BoolS2D Equal(const StringS &) const;
    const BoolS2D Equal(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for not equal per index
    const BoolS2D NotEqual(const char *) const;
    const BoolS2D NotEqual(const StringS &) const;
    const BoolS2D NotEqual(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for less than per index
    const BoolS2D Less(const char *) const;
    const BoolS2D Less(const StringS &) const;
    const BoolS2D Less(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for less than or equal per index
    const BoolS2D LessOrEqual(const char *) const;
    const BoolS2D LessOrEqual(const StringS &) const;
    const BoolS2D LessOrEqual(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for greater than per index
    const BoolS2D Greater(const char *) const;
    const BoolS2D Greater(const StringS &) const;
    const BoolS2D Greater(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for greater than or equal per index
    const BoolS2D GreaterOrEqual(const char *) const;
    const BoolS2D GreaterOrEqual(const StringS &) const;
    const BoolS2D GreaterOrEqual(const StringS2D &) const;

    friend class RWStringS2DIter;
    friend class RStringS2DIter;
    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_ARRAY_S2D;
protected:
    explicit StringS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, const char * const *);
};

// ***************************************************************************** 
// StringM2D class


class StringM2D : public BasicVar
{
public:
    // Administration
    explicit StringM2D(int dim2 = 0, int dim1 = 0);     // default and initialization constructor, size only
    explicit StringM2D(int dim2, int dim1, const char * val);    // initialization constructor, size and default
    explicit StringM2D(int dim2, int dim1, const StringS &);    // initialization constructor, size and default
    explicit StringM2D(int dim2, int dim1, const StringM &);    // initialization constructor, size and default
    StringM2D(const StringS2D &);                       // initialization constructor from S2D
    explicit StringM2D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    StringM2D(const StringM2D &);                       // copy constructor
    StringM2D(const StringM1D &);                       // construct from M1D
    template<size_t DIM1,size_t DIM2>
    StringM2D(const char * const (&arr)[DIM1][DIM2]);         // Static C array constructor
    ~StringM2D();                                       // destructor

    // Special operators
//	StringM1D &operator [] (int);				// read/write a location
    const StringM1D operator [] (int) const;            // read a location
    StringS2DRef operator [] (SITE);                      // access to data on specified site
    const StringS2D operator [] (SITE) const;           // safe access version for reading

    // Concatenation
    const StringM2D operator + (const char *) const;    // cat to every string in array
    const StringM2D operator + (const StringS &) const; // cat to every string in array
    const StringM2D operator + (const StringM &) const; // cat to every string in array
    const StringM2D operator + (const StringS2D &) const;    // cat to each string in array
    const StringM2D operator + (const StringM2D &) const;    // cat to each string in array
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const char *) const;              // logical equal
    bool operator == (const StringS &) const;           // logical equal
    bool operator == (const StringM &) const;           // logical equal
    bool operator == (const StringS2D &) const;         // logical equal
    bool operator == (const StringM2D &) const;         // logical equal
    bool operator != (const char *) const;              // logical not equal
    bool operator != (const StringS &) const;           // logical not equal
    bool operator != (const StringM &) const;           // logical not equal
    bool operator != (const StringS2D &) const;         // logical not equal
    bool operator != (const StringM2D &) const;         // logical not equal
    bool operator < (const char *) const;               // logical less than
    bool operator < (const StringS &) const;            // logical less than
    bool operator < (const StringM &) const;            // logical less than
    bool operator < (const StringS2D &) const;          // logical less than
    bool operator < (const StringM2D &) const;          // logical less than
    bool operator <= (const char *) const;              // logical less than or equal
    bool operator <= (const StringS &) const;           // logical less than or equal
    bool operator <= (const StringM &) const;           // logical less than or equal
    bool operator <= (const StringS2D &) const;         // logical less than or equal
    bool operator <= (const StringM2D &) const;         // logical less than or equal
    bool operator > (const char *) const;               // logical greater than
    bool operator > (const StringS &) const;            // logical greater than
    bool operator > (const StringM &) const;            // logical greater than
    bool operator > (const StringS2D &) const;          // logical greater than
    bool operator > (const StringM2D &) const;          // logical greater than
    bool operator >= (const char *) const;              // logical greater than or equal
    bool operator >= (const StringS &) const;           // logical greater than or equal
    bool operator >= (const StringM &) const;           // logical greater than or equal
    bool operator >= (const StringS2D &) const;         // logical greater than or equal
    bool operator >= (const StringM2D &) const;         // logical greater than or equal
    // Assignment operators
    StringM2D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    StringM2D &operator = (const char *);               // assign to every string in array
    StringM2D &operator = (const StringS &);            // assign to every string in array
    StringM2D &operator = (const StringM &);            // assign to every string in array
    StringM2D &operator = (const StringS2D &);          // assign to every site
    StringM2D &operator = (const StringM2D &);          // equal
    StringM2D &operator = (const StringM1D &);          // equal
    template<size_t DIM1,size_t DIM2>
    StringM2D &operator = (const char * const (&arr)[DIM1][DIM2]); // Static C array constructor
    StringM2D &operator += (const char *);              // cat to every string in array
    StringM2D &operator += (const StringS &);           // cat to every string in array
    StringM2D &operator += (const StringM &);           // cat to every string in array
    StringM2D &operator += (const StringS2D &);         // cat to each string in array
    StringM2D &operator += (const StringM2D &);         // cat to each string in array
    // Services
    const IntM2D Length() const;
    // insert a string at specified position
    StringM2D &Insert(const IntM &position, const StringM &str);
    // erase all strings
    StringM2D &Erase();
    // replaces specified range of string with
    // specified string.
    StringM2D &Replace(const IntM &position, const IntM& length, const StringM &str);
    // get a slice of the major dimension
    // readable version
    StringM2D Slice(int start, int end) const;
    StringM2D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    StringM2DRef Slice(int start, int end);
    StringM2DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, const char *val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const StringM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index2, const StringM1D &val);
    // write all sites at specified index
    void SetValue(int index2, int index1, const StringM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(const char *) const;
    bool AnyEqual(const StringS &) const;
    bool AnyEqual(const StringM &) const;
    bool AnyEqual(const StringS2D &) const;
    bool AnyEqual(const StringM2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const char *) const;
    bool AllNotEqual(const StringS &) const;
    bool AllNotEqual(const StringM &) const;
    bool AllNotEqual(const StringS2D &) const;
    bool AllNotEqual(const StringM2D &) const;
    // returns true if value is less in any element.
    bool AnyLess(const char *) const;
    bool AnyLess(const StringS &) const;
    bool AnyLess(const StringM &) const;
    bool AnyLess(const StringS2D &) const;
    bool AnyLess(const StringM2D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const char *) const;
    bool AnyLessOrEqual(const StringS &) const;
    bool AnyLessOrEqual(const StringM &) const;
    bool AnyLessOrEqual(const StringS2D &) const;
    bool AnyLessOrEqual(const StringM2D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const char *) const;
    bool AnyGreater(const StringS &) const;
    bool AnyGreater(const StringM &) const;
    bool AnyGreater(const StringS2D &) const;
    bool AnyGreater(const StringM2D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const char *) const;
    bool AnyGreaterOrEqual(const StringS &) const;
    bool AnyGreaterOrEqual(const StringM &) const;
    bool AnyGreaterOrEqual(const StringS2D &) const;
    bool AnyGreaterOrEqual(const StringM2D &) const;

    // returns array of const char * representing the test 
    // for equal
    const BoolM2D Equal(const char *) const;
    const BoolM2D Equal(const StringS &) const;
    const BoolM2D Equal(const StringM &) const;
    const BoolM2D Equal(const StringS2D &) const;
    const BoolM2D Equal(const StringM2D &) const;
    // returns array of const char * representing the test 
    // for not equal
    const BoolM2D NotEqual(const char *) const;
    const BoolM2D NotEqual(const StringS &) const;
    const BoolM2D NotEqual(const StringM &) const;
    const BoolM2D NotEqual(const StringS2D &) const;
    const BoolM2D NotEqual(const StringM2D &) const;
    // returns array of const char * representing the test 
    // for less than
    const BoolM2D Less(const char *) const;
    const BoolM2D Less(const StringS &) const;
    const BoolM2D Less(const StringM &) const;
    const BoolM2D Less(const StringS2D &) const;
    const BoolM2D Less(const StringM2D &) const;
    // returns array of const char * representing the test 
    // for less than or equal
    const BoolM2D LessOrEqual(const char *) const;
    const BoolM2D LessOrEqual(const StringS &) const;
    const BoolM2D LessOrEqual(const StringM &) const;
    const BoolM2D LessOrEqual(const StringS2D &) const;
    const BoolM2D LessOrEqual(const StringM2D &) const;
    // returns array of const char * representing the test 
    // for greater than
    const BoolM2D Greater(const char *) const;
    const BoolM2D Greater(const StringS &) const;
    const BoolM2D Greater(const StringM &) const;
    const BoolM2D Greater(const StringS2D &) const;
    const BoolM2D Greater(const StringM2D &) const;
    // returns array of const char * representing the test 
    // for greater than or equal
    const BoolM2D GreaterOrEqual(const char *) const;
    const BoolM2D GreaterOrEqual(const StringS &) const;
    const BoolM2D GreaterOrEqual(const StringM &) const;
    const BoolM2D GreaterOrEqual(const StringS2D &) const;
    const BoolM2D GreaterOrEqual(const StringM2D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const StringM2D &);
    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
protected:
    explicit StringM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, const char * const *);
};

// ***************************************************************************** 
// RWStringS3DIter class - Read / Write data iterator class for StringS3D class.

class StringS3D;                                        // forward reference


class RWStringS3DIter
{
public:
    RWStringS3DIter();
    RWStringS3DIter(const RWStringS3DIter &);
    ~RWStringS3DIter();
    // Traversal operators
    RWStringS3DIter &operator ++ ();
    RWStringS3DIter &operator += (int);
    RWStringS3DIter &operator -- ();
    RWStringS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWStringS3DIter &) const;
    bool operator != (const RWStringS3DIter &) const;
    // Assignment operators
    RWStringS3DIter &operator = (const RWStringS3DIter &);    // copy another iterator
    RWStringS3DIter &operator = (StringS3D &);          // iterator for read / write
    // Dref operator
    StringS2DRef operator * ();                           // access for read / write
    const StringS2D &operator * () const;               // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RStringS3DIter class - Read only data iterator class for StringS3D class.

class RStringS3DIter
{
public:
    RStringS3DIter();
    RStringS3DIter(const RStringS3DIter &);
    RStringS3DIter(const RWStringS3DIter &);
    ~RStringS3DIter();
    // Traversal operators
    RStringS3DIter &operator ++ ();
    RStringS3DIter &operator += (int);
    RStringS3DIter &operator -- ();
    RStringS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RStringS3DIter &) const;
    bool operator != (const RStringS3DIter &) const;
    // Assignment operators
    RStringS3DIter &operator = (const RStringS3DIter &);    // copy another iterator
    RStringS3DIter &operator = (const RWStringS3DIter &);    // copy RW iterator
    RStringS3DIter &operator = (const StringS3D &);     // iterator for read / write
    // Dref operator
    const StringS2D &operator * () const;               // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// StringS3D class

class StringS3D : public BasicVar
{
public:
    // Administration
    explicit StringS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);     // default and initialization constructor, size only
    explicit StringS3D(int dim3, int dim2, int dim1, const char * val);    // initialization constructor, size and default
    explicit StringS3D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    StringS3D(const StringS3D &);                       // copy constructor
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    StringS3D(const char * const (&arr)[DIM1][DIM2][DIM3]);         // Static C array constructor
    ~StringS3D();                                       // destructor
    // Special operators
    StringS2DRef operator [] (int);                        // read or write a location
    const StringS2D operator [] (int) const;            // read a location
    // Unary operators
    // Concatenation
    const StringS3D operator + (const char *) const;    // addition
    const StringS3D operator + (const StringS &) const; // addition
    const StringS3D operator + (const StringS3D &) const;    // addition
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const char *) const;              // logical equal
    bool operator == (const StringS &) const;           // logical equal
    bool operator == (const StringS3D &) const;         // logical equal
    bool operator != (const char *) const;              // logical not equal
    bool operator != (const StringS &) const;           // logical not equal
    bool operator != (const StringS3D &) const;         // logical not equal
    bool operator < (const char *) const;               // logical less than
    bool operator < (const StringS &) const;            // logical less than
    bool operator < (const StringS3D &) const;          // logical less than
    bool operator <= (const char *) const;              // logical less than or equal
    bool operator <= (const StringS &) const;           // logical less than or equal
    bool operator <= (const StringS3D &) const;         // logical less than or equal
    bool operator > (const char *) const;               // logical greater than
    bool operator > (const StringS &) const;            // logical greater than
    bool operator > (const StringS3D &) const;          // logical greater than
    bool operator >= (const char *) const;              // logical greater than or equal
    bool operator >= (const StringS &) const;           // logical greater than or equal
    bool operator >= (const StringS3D &) const;         // logical greater than or equal
    // Assignment operators
    StringS3D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    StringS3D &operator = (const char *);               // equal
    StringS3D &operator = (const StringS &);            // equal
    StringS3D &operator = (const StringS3D &);          // equal
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    StringS3D &operator = (const char * const (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    StringS3D &operator += (const char *);              // plus equal
    StringS3D &operator += (const StringS &);           // plus equal
    StringS3D &operator += (const StringS3D &);         // plus equal
    // Services
    const IntS3D Length() const;
    // insert a string at specified position in each
    // string in the array
    StringS3D &Insert(const IntS &position, const StringS &str);
    // erase all the strings in the array.
    StringS3D &Erase();
    // replaces specified range of each string with
    // specified string.
    StringS3D &Replace(const IntS &position, const IntS& length, const StringS &str);
    // get a slice of the major dimension
    StringS3D Slice(int start, int end) const;    // readable version
    StringS3DRef Slice(int start, int end);                // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWStringS3DIter Begin();                      // read / write version
    const RStringS3DIter Begin() const;                 // read only version
    // Get an instance of a reverse iterator for this array
    const RWStringS3DIter RBegin();                     // read / write version
    const RStringS3DIter RBegin() const;                // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const char *) const;
    bool AnyEqual(const StringS &) const;
    bool AnyEqual(const StringS3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const char *) const;
    bool AllNotEqual(const StringS &) const;
    bool AllNotEqual(const StringS3D &) const;
    // returns true if value is less in any element.
    bool AnyLess(const char *) const;
    bool AnyLess(const StringS &) const;
    bool AnyLess(const StringS3D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const char *) const;
    bool AnyLessOrEqual(const StringS &) const;
    bool AnyLessOrEqual(const StringS3D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const char *) const;
    bool AnyGreater(const StringS &) const;
    bool AnyGreater(const StringS3D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const char *) const;
    bool AnyGreaterOrEqual(const StringS &) const;
    bool AnyGreaterOrEqual(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for equal per index
    const BoolS3D Equal(const char *) const;
    const BoolS3D Equal(const StringS &) const;
    const BoolS3D Equal(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for not equal per index
    const BoolS3D NotEqual(const char *) const;
    const BoolS3D NotEqual(const StringS &) const;
    const BoolS3D NotEqual(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for less than per index
    const BoolS3D Less(const char *) const;
    const BoolS3D Less(const StringS &) const;
    const BoolS3D Less(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for less than or equal per index
    const BoolS3D LessOrEqual(const char *) const;
    const BoolS3D LessOrEqual(const StringS &) const;
    const BoolS3D LessOrEqual(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for greater than per index
    const BoolS3D Greater(const char *) const;
    const BoolS3D Greater(const StringS &) const;
    const BoolS3D Greater(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for greater than or equal per index
    const BoolS3D GreaterOrEqual(const char *) const;
    const BoolS3D GreaterOrEqual(const StringS &) const;
    const BoolS3D GreaterOrEqual(const StringS3D &) const;

    friend class RWStringS3DIter;
    friend class RStringS3DIter;

    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_ARRAY_S3D;
protected:
    explicit StringS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, size_t, const char * const *);
};

// ***************************************************************************** 
// StringM3D class


class StringM3D : public BasicVar
{
public:
    // Administration
    explicit StringM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);     // default and initialization constructor, size only
    explicit StringM3D(int dim3, int dim2, int dim1, const char * val);    // initialization constructor, size and default
    explicit StringM3D(int dim3, int dim2, int dim1, const StringS &);    // initialization constructor, size and default
    explicit StringM3D(int dim3, int dim2, int dim1, const StringM &);    // initialization constructor, size and default
    StringM3D(const StringS3D &);                       // initialization constructor from S3D
    explicit StringM3D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    StringM3D(const StringM3D &);                       // copy constructor
    StringM3D(const StringM2D &);                       // construct from M2D
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    StringM3D(const char * const (&arr)[DIM1][DIM2][DIM3]);         // Static C array constructor
    ~StringM3D();                                       // destructor

    // Special operators
//	StringM2D &operator [] (int);				// read/write a location
    const StringM2D operator [] (int) const;            // read a location
    StringS3DRef operator [] (SITE);                      // access to data on specified site
    const StringS3D operator [] (SITE) const;           // safe access version for reading

    // Concatenation
    const StringM3D operator + (const char *) const;    // cat to every string in array
    const StringM3D operator + (const StringS &) const; // cat to every string in array
    const StringM3D operator + (const StringM &) const; // cat to every string in array
    const StringM3D operator + (const StringS3D &) const;    // cat to each string in array
    const StringM3D operator + (const StringM3D &) const;    // cat to each string in array
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const char *) const;              // logical equal
    bool operator == (const StringS &) const;           // logical equal
    bool operator == (const StringM &) const;           // logical equal
    bool operator == (const StringS3D &) const;         // logical equal
    bool operator == (const StringM3D &) const;         // logical equal
    bool operator != (const char *) const;              // logical not equal
    bool operator != (const StringS &) const;           // logical not equal
    bool operator != (const StringM &) const;           // logical not equal
    bool operator != (const StringS3D &) const;         // logical not equal
    bool operator != (const StringM3D &) const;         // logical not equal
    bool operator < (const char *) const;               // logical less than
    bool operator < (const StringS &) const;            // logical less than
    bool operator < (const StringM &) const;            // logical less than
    bool operator < (const StringS3D &) const;          // logical less than
    bool operator < (const StringM3D &) const;          // logical less than
    bool operator <= (const char *) const;              // logical less than or equal
    bool operator <= (const StringS &) const;           // logical less than or equal
    bool operator <= (const StringM &) const;           // logical less than or equal
    bool operator <= (const StringS3D &) const;         // logical less than or equal
    bool operator <= (const StringM3D &) const;         // logical less than or equal
    bool operator > (const char *) const;               // logical greater than
    bool operator > (const StringS &) const;            // logical greater than
    bool operator > (const StringM &) const;            // logical greater than
    bool operator > (const StringS3D &) const;          // logical greater than
    bool operator > (const StringM3D &) const;          // logical greater than
    bool operator >= (const char *) const;              // logical greater than or equal
    bool operator >= (const StringS &) const;           // logical greater than or equal
    bool operator >= (const StringM &) const;           // logical greater than or equal
    bool operator >= (const StringS3D &) const;         // logical greater than or equal
    bool operator >= (const StringM3D &) const;         // logical greater than or equal
    // Assignment operators
    StringM3D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    StringM3D &operator = (const char *);               // assign to every string in array
    StringM3D &operator = (const StringS &);            // assign to every string in array
    StringM3D &operator = (const StringM &);            // assign to every string in array
    StringM3D &operator = (const StringS3D &);          // assign to every site
    StringM3D &operator = (const StringM3D &);          // equal
    StringM3D &operator = (const StringM2D &);          // equal
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    StringM3D &operator = (const char * const (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    StringM3D &operator += (const char *);              // cat to every string in array
    StringM3D &operator += (const StringS &);           // cat to every string in array
    StringM3D &operator += (const StringM &);           // cat to every string in array
    StringM3D &operator += (const StringS3D &);         // cat to each string in array
    StringM3D &operator += (const StringM3D &);         // cat to each string in array
    // Services
    const IntM3D Length() const;
    // insert a string at specified position
    StringM3D &Insert(const IntM &position, const StringM &str);
    // erase all strings
    StringM3D &Erase();
    // replaces specified range of string with
    // specified string.
    StringM3D &Replace(const IntM &position, const IntM& length, const StringM &str);
    // get a slice of the major dimension
    // readable version
    StringM3D Slice(int start, int end) const;
    StringM3D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    StringM3DRef Slice(int start, int end);
    StringM3DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, const char *val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const StringM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index3, const StringM2D &val);
    // write all sites at specified index
    void SetValue(int index3, int index2, const StringM1D &val);
    // write all sites at specified index
    void SetValue(int index3, int index2, int index1, const StringM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(const char *) const;
    bool AnyEqual(const StringS &) const;
    bool AnyEqual(const StringM &) const;
    bool AnyEqual(const StringS3D &) const;
    bool AnyEqual(const StringM3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const char *) const;
    bool AllNotEqual(const StringS &) const;
    bool AllNotEqual(const StringM &) const;
    bool AllNotEqual(const StringS3D &) const;
    bool AllNotEqual(const StringM3D &) const;
    // returns true if value is less in any element.
    bool AnyLess(const char *) const;
    bool AnyLess(const StringS &) const;
    bool AnyLess(const StringM &) const;
    bool AnyLess(const StringS3D &) const;
    bool AnyLess(const StringM3D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const char *) const;
    bool AnyLessOrEqual(const StringS &) const;
    bool AnyLessOrEqual(const StringM &) const;
    bool AnyLessOrEqual(const StringS3D &) const;
    bool AnyLessOrEqual(const StringM3D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const char *) const;
    bool AnyGreater(const StringS &) const;
    bool AnyGreater(const StringM &) const;
    bool AnyGreater(const StringS3D &) const;
    bool AnyGreater(const StringM3D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const char *) const;
    bool AnyGreaterOrEqual(const StringS &) const;
    bool AnyGreaterOrEqual(const StringM &) const;
    bool AnyGreaterOrEqual(const StringS3D &) const;
    bool AnyGreaterOrEqual(const StringM3D &) const;

    // returns array of const char * representing the test 
    // for equal
    const BoolM3D Equal(const char *) const;
    const BoolM3D Equal(const StringS &) const;
    const BoolM3D Equal(const StringM &) const;
    const BoolM3D Equal(const StringS3D &) const;
    const BoolM3D Equal(const StringM3D &) const;
    // returns array of const char * representing the test 
    // for not equal
    const BoolM3D NotEqual(const char *) const;
    const BoolM3D NotEqual(const StringS &) const;
    const BoolM3D NotEqual(const StringM &) const;
    const BoolM3D NotEqual(const StringS3D &) const;
    const BoolM3D NotEqual(const StringM3D &) const;
    // returns array of const char * representing the test 
    // for less than
    const BoolM3D Less(const char *) const;
    const BoolM3D Less(const StringS &) const;
    const BoolM3D Less(const StringM &) const;
    const BoolM3D Less(const StringS3D &) const;
    const BoolM3D Less(const StringM3D &) const;
    // returns array of const char * representing the test 
    // for less than or equal
    const BoolM3D LessOrEqual(const char *) const;
    const BoolM3D LessOrEqual(const StringS &) const;
    const BoolM3D LessOrEqual(const StringM &) const;
    const BoolM3D LessOrEqual(const StringS3D &) const;
    const BoolM3D LessOrEqual(const StringM3D &) const;
    // returns array of const char * representing the test 
    // for greater than
    const BoolM3D Greater(const char *) const;
    const BoolM3D Greater(const StringS &) const;
    const BoolM3D Greater(const StringM &) const;
    const BoolM3D Greater(const StringS3D &) const;
    const BoolM3D Greater(const StringM3D &) const;
    // returns array of const char * representing the test 
    // for greater than or equal
    const BoolM3D GreaterOrEqual(const char *) const;
    const BoolM3D GreaterOrEqual(const StringS &) const;
    const BoolM3D GreaterOrEqual(const StringM &) const;
    const BoolM3D GreaterOrEqual(const StringS3D &) const;
    const BoolM3D GreaterOrEqual(const StringM3D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const StringM3D &);

    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
protected:
    explicit StringM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, size_t, const char * const *);
};

// ***************************************************************************** 
// StringSLIter class - iterator class for StringSL class

class StringSL;                                         // forward reference


class StringSLIter
{
public:
    StringSLIter();
    StringSLIter(const StringSLIter &);
    ~StringSLIter();
    // Traversal operators
    StringSLIter &operator ++ ();
    StringSLIter &operator += (int);
    StringSLIter &operator -- ();
    StringSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const StringSLIter &) const;
    bool operator != (const StringSLIter &) const;
    // Assignment operators
    StringSLIter &operator = (const StringSLIter &);    // copy another iterator
    StringSLIter &operator = (StringSL &);              // iterator for read / write
    StringSLIter &operator = (const StringSL &);        // iterator for read only
    // Dref operator
    const StringS &operator * ();                       // access for read / write
    const StringS operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// StringSL class

class StringSL : public BasicVar
{
public:
    // Administration
    explicit StringSL(int size = 0);                    // default and initialization constructor, size only
    explicit StringSL(int size, const StringS &);       // initialization constructor, size and default
    explicit StringSL(const MagicVar &);                         // initialize with UTL_VOID, etc.
    StringSL(const StringSL &);                         // copy constructor
    ~StringSL();                                        // destructor
    // Special operators
    StringS &operator [] (int index);                   // read write access
    const StringS operator [] (int index) const;        // read only
    // List operators
    const StringSL operator + (const StringS &) const;  // add number to end of copied list
    const StringSL operator + (const StringSL &) const; // add specified list to end copied of list
    const StringSL operator - (const StringS &) const;  // remove number from list
    const StringSL operator - (const StringSL &) const; // remove specified list from list
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const char *) const;              // logical equal
    bool operator == (const StringSL &) const;          // logical equal
    bool operator != (const char *) const;              // logical not equal
    bool operator != (const StringSL &) const;          // logical not equal
    bool operator < (const char *) const;               // logical less than
    bool operator < (const StringSL &) const;           // logical less than
    bool operator <= (const char *) const;              // logical less than or equal
    bool operator <= (const StringSL &) const;          // logical less than or equal
    bool operator > (const char *) const;               // logical greater than
    bool operator > (const StringSL &) const;           // logical greater than
    bool operator >= (const char *) const;              // logical greater than or equal
    bool operator >= (const StringSL &) const;          // logical greater than or equal
    // Assignment operators
    StringSL &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    StringSL &operator = (const StringS &);             // all elements equal
    StringSL &operator = (const StringSL &);            // equal
    StringSL &operator += (const StringS &);            // add number to end of list
    StringSL &operator += (const StringSL &);           // add specified list to end of list
    StringSL &operator -= (const StringS &);            // remove number from list
    StringSL &operator -= (const StringSL &);           // remove specified list from list
    // Services
    // returns true if list is empty
    bool Empty() const;
    // get the number of elements in list
    int GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    const IntS Find(const StringS &val, int position = 0) const;
    // reverse find, search from end toward beginning.
    const IntS RFind(const StringS &val, int position = -1) const;
    // count the number of instances found
    const IntS Count(const StringS &val) const;
    // push a number or list to the front of the list
    void PushFront(const StringS &);
    void PushFront(const StringSL &);
    // pop a number from the front of the list
    const StringS PopFront();
    // access the first element in list
    const StringS Front() const;
    // push a number or list to the end of the list
    void PushBack(const StringS &);
    void PushBack(const StringSL &);
    // pop a number from the end of the list
    const StringS PopBack();
    // access the last element in list
    const StringS Back() const;
    // sort the list in ascending or decending order 
    // and optionally remove redundant elements
    void AscendingSort(bool remove_redundants = false);
    void DescendingSort(bool remove_redundants = false);
    // erase all the elements in the list
    void Erase();
    // resize the list, optionally initialize new elements
    void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
    void Resize(int size, const StringS & val, SV_CONTENT content = SV_CONTENT_LOSE);
    // Get an instance of an iterator for this array
    const StringSLIter Begin();                         // read / write version
    const StringSLIter Begin() const;                   // read only version
    // Get an instance of a reverse iterator for this array
    const StringSLIter RBegin();                        // read / write version
    const StringSLIter RBegin() const;                  // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const StringS &) const;
    bool AnyEqual(const StringSL &) const;
    // returns true if value is not contained within the elements.
    bool AllNotEqual(const StringS &) const;
    bool AllNotEqual(const StringSL &) const;
    // returns true if value is less in any element.
    bool AnyLess(const StringS &) const;
    bool AnyLess(const StringSL &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const StringS &) const;
    bool AnyLessOrEqual(const StringSL &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const StringS &) const;
    bool AnyGreater(const StringSL &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const StringS &) const;
    bool AnyGreaterOrEqual(const StringSL &) const;

    friend class StringSLIter;
    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_LIST_S;
protected:
    explicit StringSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// StringML class


class StringML : public BasicVar
{
public:
    // Administration
    explicit StringML(int size = 0);                    // default and initialization constructor, size only
    explicit StringML(int size, const char *);          // initialization constructor, size and default
    explicit StringML(int size, const StringS &val);    // initialization constructor, size and default
    explicit StringML(int size, const StringM &val);    // initialization constructor, size and default
    StringML(const StringSL &);                         // initialization constructor
    explicit StringML(const MagicVar &);                         // initialize with UTL_VOID, etc.
    StringML(const StringML &);                         // copy constructor
    ~StringML();                                        // destructor

    // Special operators
    StringSLRef operator [] (SITE);                       // access to data on specified site
    const StringSL operator [] (SITE) const;            // safe access version for reading
    const StringM operator [] (int) const;              // multisite data read, can't be used to write
    // List operators
    const StringML operator + (const StringS &) const;  // add number to end of list on each site
    const StringML operator + (const StringM &) const;  // add number to end of list on each site
    const StringML operator + (const StringSL &) const; // add specified list to end of list on each site
    const StringML operator + (const StringML &) const; // add per site lists to end
    const StringML operator - (const StringS &) const;  // remove number from list on each site
    const StringML operator - (const StringM &) const;  // remove number from list on each site
    const StringML operator - (const StringSL &) const; // remove specified list from list on each site
    const StringML operator - (const StringML &) const; // remove per site lists from list
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringS &) const;           // all sites equal to specified value
    bool operator == (const StringSL &) const;          // all sites equal to specified list
    bool operator == (const StringML &) const;          // each site equal to specified list
    bool operator != (const StringS &) const;           // all sites equal to specified value
    bool operator != (const StringSL &) const;          // all sites equal to specified list
    bool operator != (const StringML &) const;          // each site equal to specified list
    bool operator < (const StringS &) const;            // all sites equal to specified value
    bool operator < (const StringSL &) const;           // all sites equal to specified list
    bool operator < (const StringML &) const;           // each site equal to specified list
    bool operator <= (const StringS &) const;           // all sites equal to specified value
    bool operator <= (const StringSL &) const;          // all sites equal to specified list
    bool operator <= (const StringML &) const;          // each site equal to specified list
    bool operator > (const StringS &) const;            // all sites equal to specified value
    bool operator > (const StringSL &) const;           // all sites equal to specified list
    bool operator > (const StringML &) const;           // each site equal to specified list
    bool operator >= (const StringS &) const;           // all sites equal to specified value
    bool operator >= (const StringSL &) const;          // all sites equal to specified list
    bool operator >= (const StringML &) const;          // each site equal to specified list
    // Assignment operators
    StringML &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    StringML &operator = (const StringS &);             // equal
    StringML &operator = (const StringM &);             // equal
    StringML &operator = (const StringSL &);            // equal
    StringML &operator = (const StringML &);            // equal
    StringML &operator += (const StringS &);            // plus equal
    StringML &operator += (const StringM &);            // plus equal
    StringML &operator += (const StringSL &);           // plus equal
    StringML &operator += (const StringML &);           // plus equal
    StringML &operator -= (const StringS &);            // minus equal
    StringML &operator -= (const StringM &);            // minus equal
    StringML &operator -= (const StringSL &);           // minus equal
    StringML &operator -= (const StringML &);           // minus equal
    // Services
    // returns true if list is empty
    const BoolM Empty() const;
    // get the number of elements in list
    const IntM GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    const IntM Find(const StringM &val) const;
    const IntM Find(const StringM &val, const IntM &position) const;
    // reverse find, search from end toward beginning.
    const IntM RFind(const StringM &val) const;
    const IntM RFind(const StringM &val, const IntM &position) const;
    // count the number of instances found
    const IntM Count(const StringM &val) const;

    // push a number or list to the front of the list
    void PushFront(const StringS &);
    void PushFront(const StringM &);
    void PushFront(const StringSL &);
    void PushFront(const StringML &);
    // pop a number from the front of the list
    const StringM PopFront();
    // access the first element in list
    const StringM Front() const;
    // push a number or list to the end of the list
    void PushBack(const StringS &);
    void PushBack(const StringM &);
    void PushBack(const StringSL &);
    void PushBack(const StringML &);
    // pop a number from the end of the list
    const StringM PopBack();
    // access the last element in list
    const StringM Back() const;
    // sort the list in ascending or decending order 
    // and optionally remove redundant elements
    void AscendingSort(bool remove_redundants = false);
    void DescendingSort(bool remove_redundants = false);
    // erase all the elements in the list
    void Erase();
    // resize the list, optionally initialize new elements
    void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
    void Resize(int size, const StringS &val, SV_CONTENT content = SV_CONTENT_LOSE);
    void Resize(int size, const StringM &val, SV_CONTENT content = SV_CONTENT_LOSE);


    // returns true if value is equal in any element.
    bool AnyEqual(const StringS &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringS &) const;
    // returns true if value is less in any element.
    bool AnyLess(const StringS &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const StringS &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const StringS &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const StringS &) const;

    // returns true if value is equal in any element.
    bool AnyEqual(const StringSL &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringSL &) const;
    // returns true if value is less in any element.
    bool AnyLess(const StringSL &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const StringSL &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const StringSL &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const StringSL &) const;
    // returns true if value in any site is equal to same
    // site on the specified variable.
    bool AnyEqual(const StringML &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    bool AllNotEqual(const StringML &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    bool AnyLess(const StringML &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    bool AnyLessOrEqual(const StringML &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    bool AnyGreater(const StringML &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    bool AnyGreaterOrEqual(const StringML &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    const BoolM Equal(const StringSL &) const;
    const BoolM Equal(const StringML &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    const BoolM NotEqual(const StringSL &) const;
    const BoolM NotEqual(const StringML &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    const BoolM Less(const StringSL &) const;
    const BoolM Less(const StringML &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    const BoolM LessOrEqual(const StringSL &) const;
    const BoolM LessOrEqual(const StringML &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    const BoolM Greater(const StringSL &) const;
    const BoolM Greater(const StringML &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    const BoolM GreaterOrEqual(const StringSL &) const;
    const BoolM GreaterOrEqual(const StringML &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const StringML &);

    // The following deal with compiler precedence levels on the methods that support
    // both StringS and StringM as a parameter.
    StringML &operator = (const char *str)
    {
        return operator = (StringS(str));
    }
    StringML &operator += (const char *str)
    {
        return operator += (StringS(str));
    }
    StringML &operator -= (const char *str)
    {
        return operator -= (StringS(str));
    }
    void PushFront(const char *str)
    {
        PushFront(StringS(str));
    }
    void PushBack(const char *str)
    {
        PushBack(StringS(str));
    }
    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_LIST_M;
protected:
    explicit StringML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfStringSIter class - Read / Write data iterator class for ArrayOfStringS class.

class ArrayOfStringS;                                   // forward reference


class RWArrayOfStringSIter
{
public:
    RWArrayOfStringSIter();
    RWArrayOfStringSIter(const RWArrayOfStringSIter &);
    ~RWArrayOfStringSIter();
    // Traversal operators
    RWArrayOfStringSIter &operator ++ ();
    RWArrayOfStringSIter &operator += (int);
    RWArrayOfStringSIter &operator -- ();
    RWArrayOfStringSIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfStringSIter &) const;
    bool operator != (const RWArrayOfStringSIter &) const;
    // Assignment operators
    RWArrayOfStringSIter &operator = (const RWArrayOfStringSIter &);    // copy another iterator
    RWArrayOfStringSIter &operator = (ArrayOfStringS &);    // iterator for read / write
    // Dref operator
    StringS &operator * ();                             // access for read / write
    const StringS operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfStringSIter class - Read only data iterator class for ArrayOfStringS class.

class RArrayOfStringSIter
{
public:
    RArrayOfStringSIter();
    RArrayOfStringSIter(const RArrayOfStringSIter &);
    RArrayOfStringSIter(const RWArrayOfStringSIter &);
    ~RArrayOfStringSIter();
    // Traversal operators
    RArrayOfStringSIter &operator ++ ();
    RArrayOfStringSIter &operator += (int);
    RArrayOfStringSIter &operator -- ();
    RArrayOfStringSIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfStringSIter &) const;
    bool operator != (const RArrayOfStringSIter &) const;
    // Assignment operators
    RArrayOfStringSIter &operator = (const RArrayOfStringSIter &);    // copy another iterator
    RArrayOfStringSIter &operator = (const RWArrayOfStringSIter &);    // copy RW iterator
    RArrayOfStringSIter &operator = (const ArrayOfStringS &);    // iterator for read / write
    // Dref operator
    const StringS operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfStringS class

class ArrayOfStringS : public BasicVar
{
public:
    // Administration
    explicit ArrayOfStringS(int size = 0);              // default and initialization constructor, size only
    explicit ArrayOfStringS(int size, const StringS &val);    // initialization constructor, size and default
    explicit ArrayOfStringS(const MagicVar &);                   // initialize with UTL_VOID, etc.
    explicit ArrayOfStringS(ArrayOfStringS &);          // non const copy constructor
    ArrayOfStringS(const ArrayOfStringS &);             // copy constructor
    ~ArrayOfStringS();                                  // destructor
    // Special operators
    StringS &operator [] (int);                         // read or write a location
    const StringS operator [] (int) const;              // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringS &) const;           // logical equal
    bool operator == (const ArrayOfStringS &) const;    // logical equal
    bool operator != (const StringS &) const;           // logical not equal
    bool operator != (const ArrayOfStringS &) const;    // logical not equal
    // Assignment operators
    ArrayOfStringS &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    ArrayOfStringS &operator = (const StringS &);       // equal
    ArrayOfStringS &operator = (const ArrayOfStringS &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    const ArrayOfStringS Slice(int start, int end) const;    // readable version
    ArrayOfStringS Slice(int start, int end);           // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfStringSIter Begin();                 // read / write version
    const RArrayOfStringSIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfStringSIter RBegin();                // read / write version
    const RArrayOfStringSIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const StringS &) const;
    bool AnyEqual(const ArrayOfStringS &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringS &) const;
    bool AllNotEqual(const ArrayOfStringS &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const StringS &) const;
    const BoolS1D Equal(const ArrayOfStringS &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const StringS &) const;
    const BoolS1D NotEqual(const ArrayOfStringS &) const;

    friend class RWArrayOfStringSIter;
    friend class RArrayOfStringSIter;
protected:
    explicit ArrayOfStringS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfStringMIter class - Read / Write data iterator class for ArrayOfStringM class.

class ArrayOfStringM;                                   // forward reference


class RWArrayOfStringMIter
{
public:
    RWArrayOfStringMIter();
    RWArrayOfStringMIter(const RWArrayOfStringMIter &);
    ~RWArrayOfStringMIter();
    // Traversal operators
    RWArrayOfStringMIter &operator ++ ();
    RWArrayOfStringMIter &operator += (int);
    RWArrayOfStringMIter &operator -- ();
    RWArrayOfStringMIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfStringMIter &) const;
    bool operator != (const RWArrayOfStringMIter &) const;
    // Assignment operators
    RWArrayOfStringMIter &operator = (const RWArrayOfStringMIter &);    // copy another iterator
    RWArrayOfStringMIter &operator = (ArrayOfStringM &);    // iterator for read / write
    // Dref operator
    StringM &operator * ();                             // access for read / write
    const StringM operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfStringMIter class - Read only data iterator class for ArrayOfStringM class.

class RArrayOfStringMIter
{
public:
    RArrayOfStringMIter();
    RArrayOfStringMIter(const RArrayOfStringMIter &);
    RArrayOfStringMIter(const RWArrayOfStringMIter &);
    ~RArrayOfStringMIter();
    // Traversal operators
    RArrayOfStringMIter &operator ++ ();
    RArrayOfStringMIter &operator += (int);
    RArrayOfStringMIter &operator -- ();
    RArrayOfStringMIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfStringMIter &) const;
    bool operator != (const RArrayOfStringMIter &) const;
    // Assignment operators
    RArrayOfStringMIter &operator = (const RArrayOfStringMIter &);    // copy another iterator
    RArrayOfStringMIter &operator = (const RWArrayOfStringMIter &);    // copy RW iterator
    RArrayOfStringMIter &operator = (const ArrayOfStringM &);    // iterator for read / write
    // Dref operator
    const StringM operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfStringM class

class ArrayOfStringM : public BasicVar
{
public:
    // Administration
    explicit ArrayOfStringM(int size = 0);              // default and initialization constructor, size only
    explicit ArrayOfStringM(int size, const StringM &val);    // initialization constructor, size and default
    explicit ArrayOfStringM(const MagicVar &);                   // initialize with UTL_VOID, etc.
    explicit ArrayOfStringM(ArrayOfStringM &);          // non const copy constructor
    ArrayOfStringM(const ArrayOfStringM &);             // copy constructor
    ~ArrayOfStringM();                                  // destructor
    // Special operators
    StringM &operator [] (int);                         // read or write a location
    const StringM operator [] (int) const;              // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringM &) const;           // logical equal
    bool operator == (const ArrayOfStringM &) const;    // logical equal
    bool operator != (const StringM &) const;           // logical not equal
    bool operator != (const ArrayOfStringM &) const;    // logical not equal
    // Assignment operators
    ArrayOfStringM &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    ArrayOfStringM &operator = (const StringM &);       // equal
    ArrayOfStringM &operator = (const ArrayOfStringM &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    const ArrayOfStringM Slice(int start, int end) const;    // readable version
    ArrayOfStringM Slice(int start, int end);           // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const StringM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfStringMIter Begin();                 // read / write version
    const RArrayOfStringMIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfStringMIter RBegin();                // read / write version
    const RArrayOfStringMIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const StringM &) const;
    bool AnyEqual(const ArrayOfStringM &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringM &) const;
    bool AllNotEqual(const ArrayOfStringM &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const StringM &) const;
    const BoolS1D Equal(const ArrayOfStringM &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const StringM &) const;
    const BoolS1D NotEqual(const ArrayOfStringM &) const;

    friend class RWArrayOfStringMIter;
    friend class RArrayOfStringMIter;
protected:
    explicit ArrayOfStringM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfStringS1DIter class - Read / Write data iterator class for ArrayOfStringS1D class.

class ArrayOfStringS1D;                                 // forward reference


class RWArrayOfStringS1DIter
{
public:
    RWArrayOfStringS1DIter();
    RWArrayOfStringS1DIter(const RWArrayOfStringS1DIter &);
    ~RWArrayOfStringS1DIter();
    // Traversal operators
    RWArrayOfStringS1DIter &operator ++ ();
    RWArrayOfStringS1DIter &operator += (int);
    RWArrayOfStringS1DIter &operator -- ();
    RWArrayOfStringS1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfStringS1DIter &) const;
    bool operator != (const RWArrayOfStringS1DIter &) const;
    // Assignment operators
    RWArrayOfStringS1DIter &operator = (const RWArrayOfStringS1DIter &);    // copy another iterator
    RWArrayOfStringS1DIter &operator = (ArrayOfStringS1D &);    // iterator for read / write
    // Dref operator
    StringS1D &operator * ();                           // access for read / write
    const StringS1D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfStringS1DIter class - Read only data iterator class for ArrayOfStringS1D class.

class RArrayOfStringS1DIter
{
public:
    RArrayOfStringS1DIter();
    RArrayOfStringS1DIter(const RArrayOfStringS1DIter &);
    RArrayOfStringS1DIter(const RWArrayOfStringS1DIter &);
    ~RArrayOfStringS1DIter();
    // Traversal operators
    RArrayOfStringS1DIter &operator ++ ();
    RArrayOfStringS1DIter &operator += (int);
    RArrayOfStringS1DIter &operator -- ();
    RArrayOfStringS1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfStringS1DIter &) const;
    bool operator != (const RArrayOfStringS1DIter &) const;
    // Assignment operators
    RArrayOfStringS1DIter &operator = (const RArrayOfStringS1DIter &);    // copy another iterator
    RArrayOfStringS1DIter &operator = (const RWArrayOfStringS1DIter &);    // copy RW iterator
    RArrayOfStringS1DIter &operator = (const ArrayOfStringS1D &);    // iterator for read / write
    // Dref operator
    const StringS1D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfStringS1D class

class ArrayOfStringS1D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfStringS1D(int size = 0);            // default and initialization constructor, size only
    explicit ArrayOfStringS1D(int size, const StringS1D &val);    // initialization constructor, size and default
    explicit ArrayOfStringS1D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    explicit ArrayOfStringS1D(ArrayOfStringS1D &);      // non const copy constructor
    ArrayOfStringS1D(const ArrayOfStringS1D &);         // copy constructor
    ~ArrayOfStringS1D();                                // destructor
    // Special operators
    StringS1D &operator [] (int);                       // read or write a location
    const StringS1D operator [] (int) const;            // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringS1D &) const;         // logical equal
    bool operator == (const ArrayOfStringS1D &) const;  // logical equal
    bool operator != (const StringS1D &) const;         // logical not equal
    bool operator != (const ArrayOfStringS1D &) const;  // logical not equal
    // Assignment operators
    ArrayOfStringS1D &operator = (const MagicVar &);    // assign to UTL_VOID, etc.
    ArrayOfStringS1D &operator = (const StringS1D &);   // equal
    ArrayOfStringS1D &operator = (const ArrayOfStringS1D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    const ArrayOfStringS1D Slice(int start, int end) const;    // readable version
    ArrayOfStringS1D Slice(int start, int end);         // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const StringS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfStringS1DIter Begin();               // read / write version
    const RArrayOfStringS1DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfStringS1DIter RBegin();              // read / write version
    const RArrayOfStringS1DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const StringS1D &) const;
    bool AnyEqual(const ArrayOfStringS1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringS1D &) const;
    bool AllNotEqual(const ArrayOfStringS1D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const StringS1D &) const;
    const BoolS1D Equal(const ArrayOfStringS1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const StringS1D &) const;
    const BoolS1D NotEqual(const ArrayOfStringS1D &) const;

    friend class RWArrayOfStringS1DIter;
    friend class RArrayOfStringS1DIter;
protected:
    explicit ArrayOfStringS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfStringM1DIter class - Read / Write data iterator class for ArrayOfStringM1D class.

class ArrayOfStringM1D;                                 // forward reference


class RWArrayOfStringM1DIter
{
public:
    RWArrayOfStringM1DIter();
    RWArrayOfStringM1DIter(const RWArrayOfStringM1DIter &);
    ~RWArrayOfStringM1DIter();
    // Traversal operators
    RWArrayOfStringM1DIter &operator ++ ();
    RWArrayOfStringM1DIter &operator += (int);
    RWArrayOfStringM1DIter &operator -- ();
    RWArrayOfStringM1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfStringM1DIter &) const;
    bool operator != (const RWArrayOfStringM1DIter &) const;
    // Assignment operators
    RWArrayOfStringM1DIter &operator = (const RWArrayOfStringM1DIter &);    // copy another iterator
    RWArrayOfStringM1DIter &operator = (ArrayOfStringM1D &);    // iterator for read / write
    // Dref operator
    StringM1D &operator * ();                           // access for read / write
    const StringM1D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfStringM1DIter class - Read only data iterator class for ArrayOfStringM1D class.

class RArrayOfStringM1DIter
{
public:
    RArrayOfStringM1DIter();
    RArrayOfStringM1DIter(const RArrayOfStringM1DIter &);
    RArrayOfStringM1DIter(const RWArrayOfStringM1DIter &);
    ~RArrayOfStringM1DIter();
    // Traversal operators
    RArrayOfStringM1DIter &operator ++ ();
    RArrayOfStringM1DIter &operator += (int);
    RArrayOfStringM1DIter &operator -- ();
    RArrayOfStringM1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfStringM1DIter &) const;
    bool operator != (const RArrayOfStringM1DIter &) const;
    // Assignment operators
    RArrayOfStringM1DIter &operator = (const RArrayOfStringM1DIter &);    // copy another iterator
    RArrayOfStringM1DIter &operator = (const RWArrayOfStringM1DIter &);    // copy RW iterator
    RArrayOfStringM1DIter &operator = (const ArrayOfStringM1D &);    // iterator for read / write
    // Dref operator
    const StringM1D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfStringM1D class

class ArrayOfStringM1D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfStringM1D(int size = 0);            // default and initialization constructor, size only
    explicit ArrayOfStringM1D(int size, const StringM1D &val);    // initialization constructor, size and default
    explicit ArrayOfStringM1D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    explicit ArrayOfStringM1D(ArrayOfStringM1D &);      // non const copy constructor
    ArrayOfStringM1D(const ArrayOfStringM1D &);         // copy constructor
    ~ArrayOfStringM1D();                                // destructor
    // Special operators
    StringM1D &operator [] (int);                       // read or write a location
    const StringM1D operator [] (int) const;            // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringM1D &) const;         // logical equal
    bool operator == (const ArrayOfStringM1D &) const;  // logical equal
    bool operator != (const StringM1D &) const;         // logical not equal
    bool operator != (const ArrayOfStringM1D &) const;  // logical not equal
    // Assignment operators
    ArrayOfStringM1D &operator = (const MagicVar &);    // assign to UTL_VOID, etc.
    ArrayOfStringM1D &operator = (const StringM1D &);   // equal
    ArrayOfStringM1D &operator = (const ArrayOfStringM1D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    const ArrayOfStringM1D Slice(int start, int end) const;    // readable version
    ArrayOfStringM1D Slice(int start, int end);         // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const StringM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfStringM1DIter Begin();               // read / write version
    const RArrayOfStringM1DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfStringM1DIter RBegin();              // read / write version
    const RArrayOfStringM1DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const StringM1D &) const;
    bool AnyEqual(const ArrayOfStringM1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringM1D &) const;
    bool AllNotEqual(const ArrayOfStringM1D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const StringM1D &) const;
    const BoolS1D Equal(const ArrayOfStringM1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const StringM1D &) const;
    const BoolS1D NotEqual(const ArrayOfStringM1D &) const;

    friend class RWArrayOfStringM1DIter;
    friend class RArrayOfStringM1DIter;
protected:
    explicit ArrayOfStringM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfStringSLIter class - Read / Write data iterator class for ArrayOfStringSL class.

class ArrayOfStringSL;                                  // forward reference


class RWArrayOfStringSLIter
{
public:
    RWArrayOfStringSLIter();
    RWArrayOfStringSLIter(const RWArrayOfStringSLIter &);
    ~RWArrayOfStringSLIter();
    // Traversal operators
    RWArrayOfStringSLIter &operator ++ ();
    RWArrayOfStringSLIter &operator += (int);
    RWArrayOfStringSLIter &operator -- ();
    RWArrayOfStringSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfStringSLIter &) const;
    bool operator != (const RWArrayOfStringSLIter &) const;
    // Assignment operators
    RWArrayOfStringSLIter &operator = (const RWArrayOfStringSLIter &);    // copy another iterator
    RWArrayOfStringSLIter &operator = (ArrayOfStringSL &);    // iterator for read / write
    // Dref operator
    StringSL &operator * ();                            // access for read / write
    const StringSL operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfStringSLIter class - Read only data iterator class for ArrayOfStringSL class.

class RArrayOfStringSLIter
{
public:
    RArrayOfStringSLIter();
    RArrayOfStringSLIter(const RArrayOfStringSLIter &);
    RArrayOfStringSLIter(const RWArrayOfStringSLIter &);
    ~RArrayOfStringSLIter();
    // Traversal operators
    RArrayOfStringSLIter &operator ++ ();
    RArrayOfStringSLIter &operator += (int);
    RArrayOfStringSLIter &operator -- ();
    RArrayOfStringSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfStringSLIter &) const;
    bool operator != (const RArrayOfStringSLIter &) const;
    // Assignment operators
    RArrayOfStringSLIter &operator = (const RArrayOfStringSLIter &);    // copy another iterator
    RArrayOfStringSLIter &operator = (const RWArrayOfStringSLIter &);    // copy RW iterator
    RArrayOfStringSLIter &operator = (const ArrayOfStringSL &);    // iterator for read / write
    // Dref operator
    const StringSL operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfStringSL class

class ArrayOfStringSL : public BasicVar
{
public:
    // Administration
    explicit ArrayOfStringSL(int size = 0);             // default and initialization constructor, size only
    explicit ArrayOfStringSL(int size, const StringSL &val);    // initialization constructor, size and default
    explicit ArrayOfStringSL(const MagicVar &);                  // initialize with UTL_VOID, etc.
    explicit ArrayOfStringSL(ArrayOfStringSL &);        // non const copy constructor
    ArrayOfStringSL(const ArrayOfStringSL &);           // copy constructor
    ~ArrayOfStringSL();                                 // destructor
    // Special operators
    StringSL &operator [] (int);                        // read or write a location
    const StringSL operator [] (int) const;             // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringSL &) const;          // logical equal
    bool operator == (const ArrayOfStringSL &) const;   // logical equal
    bool operator != (const StringSL &) const;          // logical not equal
    bool operator != (const ArrayOfStringSL &) const;   // logical not equal
    // Assignment operators
    ArrayOfStringSL &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    ArrayOfStringSL &operator = (const StringSL &);     // equal
    ArrayOfStringSL &operator = (const ArrayOfStringSL &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    const ArrayOfStringSL Slice(int start, int end) const;    // readable version
    ArrayOfStringSL Slice(int start, int end);          // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const StringSL &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfStringSLIter Begin();                // read / write version
    const RArrayOfStringSLIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfStringSLIter RBegin();               // read / write version
    const RArrayOfStringSLIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const StringSL &) const;
    bool AnyEqual(const ArrayOfStringSL &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringSL &) const;
    bool AllNotEqual(const ArrayOfStringSL &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const StringSL &) const;
    const BoolS1D Equal(const ArrayOfStringSL &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const StringSL &) const;
    const BoolS1D NotEqual(const ArrayOfStringSL &) const;

    friend class RWArrayOfStringSLIter;
    friend class RArrayOfStringSLIter;
protected:
    explicit ArrayOfStringSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfStringMLIter class - Read / Write data iterator class for ArrayOfStringML class.

class ArrayOfStringML;                                  // forward reference


class RWArrayOfStringMLIter
{
public:
    RWArrayOfStringMLIter();
    RWArrayOfStringMLIter(const RWArrayOfStringMLIter &);
    ~RWArrayOfStringMLIter();
    // Traversal operators
    RWArrayOfStringMLIter &operator ++ ();
    RWArrayOfStringMLIter &operator += (int);
    RWArrayOfStringMLIter &operator -- ();
    RWArrayOfStringMLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfStringMLIter &) const;
    bool operator != (const RWArrayOfStringMLIter &) const;
    // Assignment operators
    RWArrayOfStringMLIter &operator = (const RWArrayOfStringMLIter &);    // copy another iterator
    RWArrayOfStringMLIter &operator = (ArrayOfStringML &);    // iterator for read / write
    // Dref operator
    StringML &operator * ();                            // access for read / write
    const StringML operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfStringMLIter class - Read only data iterator class for ArrayOfStringML class.

class RArrayOfStringMLIter
{
public:
    RArrayOfStringMLIter();
    RArrayOfStringMLIter(const RArrayOfStringMLIter &);
    RArrayOfStringMLIter(const RWArrayOfStringMLIter &);
    ~RArrayOfStringMLIter();
    // Traversal operators
    RArrayOfStringMLIter &operator ++ ();
    RArrayOfStringMLIter &operator += (int);
    RArrayOfStringMLIter &operator -- ();
    RArrayOfStringMLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfStringMLIter &) const;
    bool operator != (const RArrayOfStringMLIter &) const;
    // Assignment operators
    RArrayOfStringMLIter &operator = (const RArrayOfStringMLIter &);    // copy another iterator
    RArrayOfStringMLIter &operator = (const RWArrayOfStringMLIter &);    // copy RW iterator
    RArrayOfStringMLIter &operator = (const ArrayOfStringML &);    // iterator for read / write
    // Dref operator
    const StringML operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfStringML class

class ArrayOfStringML : public BasicVar
{
public:
    // Administration
    explicit ArrayOfStringML(int size = 0);             // default and initialization constructor, size only
    explicit ArrayOfStringML(int size, const StringML &val);    // initialization constructor, size and default
    explicit ArrayOfStringML(const MagicVar &);                  // initialize with UTL_VOID, etc.
    explicit ArrayOfStringML(ArrayOfStringML &);        // non const copy constructor
    ArrayOfStringML(const ArrayOfStringML &);           // copy constructor
    ~ArrayOfStringML();                                 // destructor
    // Special operators
    StringML &operator [] (int);                        // read or write a location
    const StringML operator [] (int) const;             // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringML &) const;          // logical equal
    bool operator == (const ArrayOfStringML &) const;   // logical equal
    bool operator != (const StringML &) const;          // logical not equal
    bool operator != (const ArrayOfStringML &) const;   // logical not equal
    // Assignment operators
    ArrayOfStringML &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    ArrayOfStringML &operator = (const StringML &);     // equal
    ArrayOfStringML &operator = (const ArrayOfStringML &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    const ArrayOfStringML Slice(int start, int end) const;    // readable version
    ArrayOfStringML Slice(int start, int end);          // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const StringML &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfStringMLIter Begin();                // read / write version
    const RArrayOfStringMLIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfStringMLIter RBegin();               // read / write version
    const RArrayOfStringMLIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const StringML &) const;
    bool AnyEqual(const ArrayOfStringML &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringML &) const;
    bool AllNotEqual(const ArrayOfStringML &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const StringML &) const;
    const BoolS1D Equal(const ArrayOfStringML &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const StringML &) const;
    const BoolS1D NotEqual(const ArrayOfStringML &) const;

    friend class RWArrayOfStringMLIter;
    friend class RArrayOfStringMLIter;
protected:
    explicit ArrayOfStringML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfStringS2DIter class - Read / Write data iterator class for ArrayOfStringS2D class.

class ArrayOfStringS2D;                                 // forward reference


class RWArrayOfStringS2DIter
{
public:
    RWArrayOfStringS2DIter();
    RWArrayOfStringS2DIter(const RWArrayOfStringS2DIter &);
    ~RWArrayOfStringS2DIter();
    // Traversal operators
    RWArrayOfStringS2DIter &operator ++ ();
    RWArrayOfStringS2DIter &operator += (int);
    RWArrayOfStringS2DIter &operator -- ();
    RWArrayOfStringS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfStringS2DIter &) const;
    bool operator != (const RWArrayOfStringS2DIter &) const;
    // Assignment operators
    RWArrayOfStringS2DIter &operator = (const RWArrayOfStringS2DIter &);    // copy another iterator
    RWArrayOfStringS2DIter &operator = (ArrayOfStringS2D &);    // iterator for read / write
    // Dref operator
    StringS2D &operator * ();                           // access for read / write
    const StringS2D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfStringS2DIter class - Read only data iterator class for ArrayOfStringS2D class.

class RArrayOfStringS2DIter
{
public:
    RArrayOfStringS2DIter();
    RArrayOfStringS2DIter(const RArrayOfStringS2DIter &);
    RArrayOfStringS2DIter(const RWArrayOfStringS2DIter &);
    ~RArrayOfStringS2DIter();
    // Traversal operators
    RArrayOfStringS2DIter &operator ++ ();
    RArrayOfStringS2DIter &operator += (int);
    RArrayOfStringS2DIter &operator -- ();
    RArrayOfStringS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfStringS2DIter &) const;
    bool operator != (const RArrayOfStringS2DIter &) const;
    // Assignment operators
    RArrayOfStringS2DIter &operator = (const RArrayOfStringS2DIter &);    // copy another iterator
    RArrayOfStringS2DIter &operator = (const RWArrayOfStringS2DIter &);    // copy RW iterator
    RArrayOfStringS2DIter &operator = (const ArrayOfStringS2D &);    // iterator for read / write
    // Dref operator
    const StringS2D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfStringS2D class

class ArrayOfStringS2D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfStringS2D(int size = 0);            // default and initialization constructor, size only
    explicit ArrayOfStringS2D(int size, const StringS2D &val);    // initialization constructor, size and default
    explicit ArrayOfStringS2D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    explicit ArrayOfStringS2D(ArrayOfStringS2D &);      // non const copy constructor
    ArrayOfStringS2D(const ArrayOfStringS2D &);         // copy constructor
    ~ArrayOfStringS2D();                                // destructor
    // Special operators
    StringS2D &operator [] (int);                       // read or write a location
    const StringS2D operator [] (int) const;            // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringS2D &) const;         // logical equal
    bool operator == (const ArrayOfStringS2D &) const;  // logical equal
    bool operator != (const StringS2D &) const;         // logical not equal
    bool operator != (const ArrayOfStringS2D &) const;  // logical not equal
    // Assignment operators
    ArrayOfStringS2D &operator = (const MagicVar &);    // assign to UTL_VOID, etc.
    ArrayOfStringS2D &operator = (const StringS2D &);   // equal
    ArrayOfStringS2D &operator = (const ArrayOfStringS2D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    const ArrayOfStringS2D Slice(int start, int end) const;    // readable version
    ArrayOfStringS2D Slice(int start, int end);         // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const StringS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfStringS2DIter Begin();               // read / write version
    const RArrayOfStringS2DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfStringS2DIter RBegin();              // read / write version
    const RArrayOfStringS2DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const StringS2D &) const;
    bool AnyEqual(const ArrayOfStringS2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringS2D &) const;
    bool AllNotEqual(const ArrayOfStringS2D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const StringS2D &) const;
    const BoolS1D Equal(const ArrayOfStringS2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const StringS2D &) const;
    const BoolS1D NotEqual(const ArrayOfStringS2D &) const;

    friend class RWArrayOfStringS2DIter;
    friend class RArrayOfStringS2DIter;
protected:
    explicit ArrayOfStringS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfStringM2DIter class - Read / Write data iterator class for ArrayOfStringM2D class.

class ArrayOfStringM2D;                                 // forward reference


class RWArrayOfStringM2DIter
{
public:
    RWArrayOfStringM2DIter();
    RWArrayOfStringM2DIter(const RWArrayOfStringM2DIter &);
    ~RWArrayOfStringM2DIter();
    // Traversal operators
    RWArrayOfStringM2DIter &operator ++ ();
    RWArrayOfStringM2DIter &operator += (int);
    RWArrayOfStringM2DIter &operator -- ();
    RWArrayOfStringM2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfStringM2DIter &) const;
    bool operator != (const RWArrayOfStringM2DIter &) const;
    // Assignment operators
    RWArrayOfStringM2DIter &operator = (const RWArrayOfStringM2DIter &);    // copy another iterator
    RWArrayOfStringM2DIter &operator = (ArrayOfStringM2D &);    // iterator for read / write
    // Dref operator
    StringM2D &operator * ();                           // access for read / write
    const StringM2D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfStringM2DIter class - Read only data iterator class for ArrayOfStringM2D class.

class RArrayOfStringM2DIter
{
public:
    RArrayOfStringM2DIter();
    RArrayOfStringM2DIter(const RArrayOfStringM2DIter &);
    RArrayOfStringM2DIter(const RWArrayOfStringM2DIter &);
    ~RArrayOfStringM2DIter();
    // Traversal operators
    RArrayOfStringM2DIter &operator ++ ();
    RArrayOfStringM2DIter &operator += (int);
    RArrayOfStringM2DIter &operator -- ();
    RArrayOfStringM2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfStringM2DIter &) const;
    bool operator != (const RArrayOfStringM2DIter &) const;
    // Assignment operators
    RArrayOfStringM2DIter &operator = (const RArrayOfStringM2DIter &);    // copy another iterator
    RArrayOfStringM2DIter &operator = (const RWArrayOfStringM2DIter &);    // copy RW iterator
    RArrayOfStringM2DIter &operator = (const ArrayOfStringM2D &);    // iterator for read / write
    // Dref operator
    const StringM2D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfStringM2D class

class ArrayOfStringM2D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfStringM2D(int size = 0);            // default and initialization constructor, size only
    explicit ArrayOfStringM2D(int size, const StringM2D &val);    // initialization constructor, size and default
    explicit ArrayOfStringM2D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    explicit ArrayOfStringM2D(ArrayOfStringM2D &);      // non const copy constructor
    ArrayOfStringM2D(const ArrayOfStringM2D &);         // copy constructor
    ~ArrayOfStringM2D();                                // destructor
    // Special operators
    StringM2D &operator [] (int);                       // read or write a location
    const StringM2D operator [] (int) const;            // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringM2D &) const;         // logical equal
    bool operator == (const ArrayOfStringM2D &) const;  // logical equal
    bool operator != (const StringM2D &) const;         // logical not equal
    bool operator != (const ArrayOfStringM2D &) const;  // logical not equal
    // Assignment operators
    ArrayOfStringM2D &operator = (const MagicVar &);    // assign to UTL_VOID, etc.
    ArrayOfStringM2D &operator = (const StringM2D &);   // equal
    ArrayOfStringM2D &operator = (const ArrayOfStringM2D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    const ArrayOfStringM2D Slice(int start, int end) const;    // readable version
    ArrayOfStringM2D Slice(int start, int end);         // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const StringM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfStringM2DIter Begin();               // read / write version
    const RArrayOfStringM2DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfStringM2DIter RBegin();              // read / write version
    const RArrayOfStringM2DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const StringM2D &) const;
    bool AnyEqual(const ArrayOfStringM2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringM2D &) const;
    bool AllNotEqual(const ArrayOfStringM2D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const StringM2D &) const;
    const BoolS1D Equal(const ArrayOfStringM2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const StringM2D &) const;
    const BoolS1D NotEqual(const ArrayOfStringM2D &) const;

    friend class RWArrayOfStringM2DIter;
    friend class RArrayOfStringM2DIter;
protected:
    explicit ArrayOfStringM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfStringS3DIter class - Read / Write data iterator class for ArrayOfStringS3D class.

class ArrayOfStringS3D;                                 // forward reference


class RWArrayOfStringS3DIter
{
public:
    RWArrayOfStringS3DIter();
    RWArrayOfStringS3DIter(const RWArrayOfStringS3DIter &);
    ~RWArrayOfStringS3DIter();
    // Traversal operators
    RWArrayOfStringS3DIter &operator ++ ();
    RWArrayOfStringS3DIter &operator += (int);
    RWArrayOfStringS3DIter &operator -- ();
    RWArrayOfStringS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfStringS3DIter &) const;
    bool operator != (const RWArrayOfStringS3DIter &) const;
    // Assignment operators
    RWArrayOfStringS3DIter &operator = (const RWArrayOfStringS3DIter &);    // copy another iterator
    RWArrayOfStringS3DIter &operator = (ArrayOfStringS3D &);    // iterator for read / write
    // Dref operator
    StringS3D &operator * ();                           // access for read / write
    const StringS3D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfStringS3DIter class - Read only data iterator class for ArrayOfStringS3D class.

class RArrayOfStringS3DIter
{
public:
    RArrayOfStringS3DIter();
    RArrayOfStringS3DIter(const RArrayOfStringS3DIter &);
    RArrayOfStringS3DIter(const RWArrayOfStringS3DIter &);
    ~RArrayOfStringS3DIter();
    // Traversal operators
    RArrayOfStringS3DIter &operator ++ ();
    RArrayOfStringS3DIter &operator += (int);
    RArrayOfStringS3DIter &operator -- ();
    RArrayOfStringS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfStringS3DIter &) const;
    bool operator != (const RArrayOfStringS3DIter &) const;
    // Assignment operators
    RArrayOfStringS3DIter &operator = (const RArrayOfStringS3DIter &);    // copy another iterator
    RArrayOfStringS3DIter &operator = (const RWArrayOfStringS3DIter &);    // copy RW iterator
    RArrayOfStringS3DIter &operator = (const ArrayOfStringS3D &);    // iterator for read / write
    // Dref operator
    const StringS3D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfStringS3D class

class ArrayOfStringS3D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfStringS3D(int size = 0);            // default and initialization constructor, size only
    explicit ArrayOfStringS3D(int size, const StringS3D &val);    // initialization constructor, size and default
    explicit ArrayOfStringS3D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    explicit ArrayOfStringS3D(ArrayOfStringS3D &);      // non const copy constructor
    ArrayOfStringS3D(const ArrayOfStringS3D &);         // copy constructor
    ~ArrayOfStringS3D();                                // destructor
    // Special operators
    StringS3D &operator [] (int);                       // read or write a location
    const StringS3D operator [] (int) const;            // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringS3D &) const;         // logical equal
    bool operator == (const ArrayOfStringS3D &) const;  // logical equal
    bool operator != (const StringS3D &) const;         // logical not equal
    bool operator != (const ArrayOfStringS3D &) const;  // logical not equal
    // Assignment operators
    ArrayOfStringS3D &operator = (const MagicVar &);    // assign to UTL_VOID, etc.
    ArrayOfStringS3D &operator = (const StringS3D &);   // equal
    ArrayOfStringS3D &operator = (const ArrayOfStringS3D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    const ArrayOfStringS3D Slice(int start, int end) const;    // readable version
    ArrayOfStringS3D Slice(int start, int end);         // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const StringS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfStringS3DIter Begin();               // read / write version
    const RArrayOfStringS3DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfStringS3DIter RBegin();              // read / write version
    const RArrayOfStringS3DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const StringS3D &) const;
    bool AnyEqual(const ArrayOfStringS3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringS3D &) const;
    bool AllNotEqual(const ArrayOfStringS3D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const StringS3D &) const;
    const BoolS1D Equal(const ArrayOfStringS3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const StringS3D &) const;
    const BoolS1D NotEqual(const ArrayOfStringS3D &) const;

    friend class RWArrayOfStringS3DIter;
    friend class RArrayOfStringS3DIter;
protected:
    explicit ArrayOfStringS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfStringM3DIter class - Read / Write data iterator class for ArrayOfStringM3D class.

class ArrayOfStringM3D;                                 // forward reference


class RWArrayOfStringM3DIter
{
public:
    RWArrayOfStringM3DIter();
    RWArrayOfStringM3DIter(const RWArrayOfStringM3DIter &);
    ~RWArrayOfStringM3DIter();
    // Traversal operators
    RWArrayOfStringM3DIter &operator ++ ();
    RWArrayOfStringM3DIter &operator += (int);
    RWArrayOfStringM3DIter &operator -- ();
    RWArrayOfStringM3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfStringM3DIter &) const;
    bool operator != (const RWArrayOfStringM3DIter &) const;
    // Assignment operators
    RWArrayOfStringM3DIter &operator = (const RWArrayOfStringM3DIter &);    // copy another iterator
    RWArrayOfStringM3DIter &operator = (ArrayOfStringM3D &);    // iterator for read / write
    // Dref operator
    StringM3D &operator * ();                           // access for read / write
    const StringM3D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfStringM3DIter class - Read only data iterator class for ArrayOfStringM3D class.

class RArrayOfStringM3DIter
{
public:
    RArrayOfStringM3DIter();
    RArrayOfStringM3DIter(const RArrayOfStringM3DIter &);
    RArrayOfStringM3DIter(const RWArrayOfStringM3DIter &);
    ~RArrayOfStringM3DIter();
    // Traversal operators
    RArrayOfStringM3DIter &operator ++ ();
    RArrayOfStringM3DIter &operator += (int);
    RArrayOfStringM3DIter &operator -- ();
    RArrayOfStringM3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfStringM3DIter &) const;
    bool operator != (const RArrayOfStringM3DIter &) const;
    // Assignment operators
    RArrayOfStringM3DIter &operator = (const RArrayOfStringM3DIter &);    // copy another iterator
    RArrayOfStringM3DIter &operator = (const RWArrayOfStringM3DIter &);    // copy RW iterator
    RArrayOfStringM3DIter &operator = (const ArrayOfStringM3D &);    // iterator for read / write
    // Dref operator
    const StringM3D operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfStringM3D class

class ArrayOfStringM3D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfStringM3D(int size = 0);            // default and initialization constructor, size only
    explicit ArrayOfStringM3D(int size, const StringM3D &val);    // initialization constructor, size and default
    explicit ArrayOfStringM3D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    explicit ArrayOfStringM3D(ArrayOfStringM3D &);      // non const copy constructor
    ArrayOfStringM3D(const ArrayOfStringM3D &);         // copy constructor
    ~ArrayOfStringM3D();                                // destructor
    // Special operators
    StringM3D &operator [] (int);                       // read or write a location
    const StringM3D operator [] (int) const;            // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const StringM3D &) const;         // logical equal
    bool operator == (const ArrayOfStringM3D &) const;  // logical equal
    bool operator != (const StringM3D &) const;         // logical not equal
    bool operator != (const ArrayOfStringM3D &) const;  // logical not equal
    // Assignment operators
    ArrayOfStringM3D &operator = (const MagicVar &);    // assign to UTL_VOID, etc.
    ArrayOfStringM3D &operator = (const StringM3D &);   // equal
    ArrayOfStringM3D &operator = (const ArrayOfStringM3D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    const ArrayOfStringM3D Slice(int start, int end) const;    // readable version
    ArrayOfStringM3D Slice(int start, int end);         // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const StringM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfStringM3DIter Begin();               // read / write version
    const RArrayOfStringM3DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfStringM3DIter RBegin();              // read / write version
    const RArrayOfStringM3DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const StringM3D &) const;
    bool AnyEqual(const ArrayOfStringM3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const StringM3D &) const;
    bool AllNotEqual(const ArrayOfStringM3D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const StringM3D &) const;
    const BoolS1D Equal(const ArrayOfStringM3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const StringM3D &) const;
    const BoolS1D NotEqual(const ArrayOfStringM3D &) const;

    friend class RWArrayOfStringM3DIter;
    friend class RArrayOfStringM3DIter;
protected:
    explicit ArrayOfStringM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


StringS operator + ( const char * lh, const BasicVar & rh);
StringS operator + ( const BasicVar & lh, const StringS & rh);
StringS operator + ( const BasicVar & lh, const char * rh);

// Array template constructors
template<size_t DIM>
StringS1D::StringS1D(const char * const (&arr)[DIM]) : BasicVar(SV_UINT, SV_ARRAY_S1D)
{
    CResize(DIM,arr);
}

template<size_t DIM>
StringM1D::StringM1D(const char * const (&arr)[DIM]) : BasicVar(SV_UINT, SV_ARRAY_M1D)
{
    CResize(DIM,arr);
}

template<size_t DIM1, size_t DIM2>
StringS2D::StringS2D(const char * const (&arr)[DIM1][DIM2]) : BasicVar(SV_UINT, SV_ARRAY_S2D)
{
    CResize(DIM1,DIM2,reinterpret_cast<const char * const *>(arr));
}

template<size_t DIM1, size_t DIM2>
StringM2D::StringM2D(const char * const (&arr)[DIM1][DIM2]) : BasicVar(SV_UINT, SV_ARRAY_M2D)
{
    CResize(DIM1,DIM2,reinterpret_cast<const char * const *>(arr));
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
StringS3D::StringS3D(const char * const (&arr)[DIM1][DIM2][DIM3]) : BasicVar(SV_UINT, SV_ARRAY_S3D)
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const char * const *>(arr));
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
StringM3D::StringM3D(const char * const (&arr)[DIM1][DIM2][DIM3]) : BasicVar(SV_UINT, SV_ARRAY_M3D)
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const char * const *>(arr));
}

// Array template operators
template<size_t DIM>
StringS1D &StringS1D::operator = (const char * const (&arr)[DIM])
{
    CResize(DIM,arr);
    return *this;
}

template<size_t DIM>
StringM1D & StringM1D::operator =(const char * const (&arr)[DIM])
{
    CResize(DIM,arr);
    return *this;
}

template<size_t DIM1, size_t DIM2>
StringS2D & StringS2D::operator =(const char * const (&arr)[DIM1][DIM2])
{
    CResize(DIM1,DIM2,reinterpret_cast<const char * const *>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2>
StringM2D & StringM2D::operator =(const char * const (&arr)[DIM1][DIM2])
{
    CResize(DIM1,DIM2,reinterpret_cast<const char * const *>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
StringS3D & StringS3D::operator =(const char * const (&arr)[DIM1][DIM2][DIM3])
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const char * const *>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
StringM3D & StringM3D::operator =(const char * const (&arr)[DIM1][DIM2][DIM3])
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const char * const *>(arr));
    return *this;
}

} // namespace UTL

