#pragma once

#include "BasicVars.h"
#include "IterVars.h"


// ****************************** Unison ***************************************
// BoolVars.h
// Structured variable definitions for Bool classes.
// ****************************** Unison ***************************************

// ***************************************************************************** 
// BoolS class





namespace UTL {

class BoolS : public BasicVar
{
public:

    // Administration
    BoolS(bool val = false);                            // default and initialization constructor
    explicit BoolS(const MagicVar &);                            // initialize with UTL_VOID, etc.
    BoolS(const BoolS &);                               // copy constructor
    explicit BoolS(const StringS &);                    // Expr constructor
    explicit BoolS(const char *);                       // Expr constructor
    ~BoolS();                                           // destructor

    // Unary operators


    const BoolS operator ! () const;                    // not operation
    // Logical operators

    const BoolS operator & (bool) const;                // and
    const BoolS operator & (const BoolS &) const;       // and

    const BoolS operator | (bool) const;                // or
    const BoolS operator | (const BoolS &) const;       // or

    const BoolS operator ^ (bool) const;                // exclusive or
    const BoolS operator ^ (const BoolS &) const;       // exclusive or
    // Conditional operators

    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (bool) const;                      // logical equal
    bool operator == (const BoolS &) const;             // logical equal
    bool operator != (bool) const;                      // logical not equal
    bool operator != (const BoolS &) const;             // logical not equal
    // Assignment operators


    BoolS &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
    BoolS &operator = (bool);                           // equal
    BoolS &operator = (const BoolS &);                  // equal
    BoolS &operator = (const StringS &);
    BoolS &operator = (const char *);

    BoolS &operator &= (bool);                          // and equal
    BoolS &operator &= (const BoolS &);                 // and equal

    BoolS &operator |= (bool);                          // or equal
    BoolS &operator |= (const BoolS &);                 // or equal

    BoolS &operator ^= (bool);                          // exclusive or equal
    BoolS &operator ^= (const BoolS &);                 // exclusive or equal
    // Casting operators

    operator bool () const;                             // get an bool back
    // Services
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S

    typedef bool type;
    static const SV_TYPE  TYPE = SV_BOOL;
    static const SV_CONFIG CFG = SV_SCALAR_S;
protected:
    explicit BoolS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// BoolM class

class BoolM : public BasicVar
{
public:

    // Administration
    BoolM();
    BoolM(bool val);                                    // initialization constructor
    BoolM(const BoolS &);                               // initialization constructor
    explicit BoolM(const MagicVar &);                            // initialize with UTL_VOID, etc.
    BoolM(const BoolM &);                               // copy constructor
    explicit BoolM(const StringS &);                    // Expr constructor
    explicit BoolM(const char *);                       // Expr constructor
    ~BoolM();                                           // destructor

    // Special operators
    BoolSRef operator [] (SITE);                          // access to data on specified site
    const BoolS operator [] (SITE) const;               // safe access version for reading
    // Unary operators

    const BoolM operator ! () const;                    // not operation
    // Logical operators
    const BoolM operator & (bool) const;                // and
    const BoolM operator & (const BoolS &) const;       // and
    const BoolM operator & (const BoolM &) const;       // and
    const BoolM operator | (bool) const;                // or
    const BoolM operator | (const BoolS &) const;       // or
    const BoolM operator | (const BoolM &) const;       // or
    const BoolM operator ^ (bool) const;                // exclusive or
    const BoolM operator ^ (const BoolS &) const;       // exclusive or
    const BoolM operator ^ (const BoolM &) const;       // exclusive or
    // Conditional operators

    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (bool) const;                      // logical equal
    bool operator == (const BoolS &) const;             // logical equal
    bool operator == (const BoolM &) const;             // logical equal
    bool operator != (bool) const;                      // logical not equal
    bool operator != (const BoolS &) const;             // logical not equal
    bool operator != (const BoolM &) const;             // logical not equal
    // Assignment operators
    BoolM &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
    BoolM &operator = (bool);                           // equal
    BoolM &operator = (const BoolS &);                  // equal
    BoolM &operator = (const BoolM &);                  // equal
    BoolM &operator = (const StringS &);
    BoolM &operator = (const char *);
    BoolM &operator &= (bool);                          // and equal
    BoolM &operator &= (const BoolS &);                 // and equal
    BoolM &operator &= (const BoolM &);                 // and equal
    BoolM &operator |= (bool);                          // or equal
    BoolM &operator |= (const BoolS &);                 // or equal
    BoolM &operator |= (const BoolM &);                 // or equal
    BoolM &operator ^= (bool);                          // exclusive or equal
    BoolM &operator ^= (const BoolS &);                 // exclusive or equal
    BoolM &operator ^= (const BoolM &);                 // exclusive or equal
    // Casting operators

    operator IntM () const;                             // multisite integer
    // Services
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S

    // returns true if value in any site is equal to same
    // site on the specified variable.
    bool AnyEqual(const BoolM &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    bool AllNotEqual(const BoolM &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    const BoolM Equal(const BoolM &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    const BoolM NotEqual(const BoolM &) const;

    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const BoolM &);

    typedef bool type;
    static const SV_TYPE  TYPE = SV_BOOL;
    static const SV_CONFIG CFG = SV_SCALAR_M;
protected:
    explicit BoolM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// ***************************************************************************** 
// RWBoolS1DIter class - Read / Write data iterator class for BoolS1D class.

class BoolS1D;                                          // forward reference


class RWBoolS1DIter : public RWIterBase<bool>
{
public:
    RWBoolS1DIter() : RWIterBase<bool>() {}
    RWBoolS1DIter(const RWBoolS1DIter & ot) : RWIterBase<bool>(ot) {}
    // Assignment operators
    SV_ITER_INHERIT_ASSIGN(RWBoolS1DIter, RWIterBase<bool>);
    RWBoolS1DIter &operator = (BoolS1D &);              // iterator for read / write
};

// ***************************************************************************** 
// RBoolS1DIter class - Read only data iterator class for BoolS1D class.

class RBoolS1DIter : public RIterBase<bool>
{
public:
    RBoolS1DIter() : RIterBase<bool>() {}
    RBoolS1DIter(const RBoolS1DIter & ot) : RIterBase<bool>(ot) {}
    RBoolS1DIter(const RWBoolS1DIter & ot) : RIterBase<bool>(ot) {}
    // Assignment operators
    SV_ITER_INHERIT_ASSIGN(RBoolS1DIter, RIterBase<bool>);
    RBoolS1DIter &operator = (const BoolS1D &);         // iterator for read
};

// ***************************************************************************** 
// BoolS1D class

class BoolS1D : public BasicVar
{
public:
    // Administration
    explicit BoolS1D(int size = 0);                     // default and initialization constructor, size only
    explicit BoolS1D(int size, bool val);               // initialization constructor, size and default
    explicit BoolS1D(const StringS &);                  // Expr constructor
    explicit BoolS1D(const char *);                     // Expr constructor
    explicit BoolS1D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    BoolS1D(const BoolS1D &);                           // copy constructor
    template<size_t DIM>
    BoolS1D(const bool (&arr)[DIM]);                    // Static C array constructor
    ~BoolS1D();                                         // destructor
    // Special operators
    bool &operator [] (int);                            // read or write a location
    bool operator [] (int) const;                 // read a location
    // Unary operators
    const BoolS1D operator ! () const;                  // not operation
    // Logical operators
    const BoolS1D operator & (bool) const;              // and with every element in array
    const BoolS1D operator & (const BoolS1D &) const;   // and each element in array
    const BoolS1D operator | (bool) const;              // or with every element in array
    const BoolS1D operator | (const BoolS1D &) const;   // or each element in array
    const BoolS1D operator ^ (bool) const;              // exclusive or with every element in array
    const BoolS1D operator ^ (const BoolS1D &) const;   // exclusive or each element in array
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (bool) const;                      // logical equal
    bool operator == (const BoolS1D &) const;           // logical equal
    bool operator != (bool) const;                      // logical not equal
    bool operator != (const BoolS1D &) const;           // logical not equal
    // Assignment operators
    BoolS1D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    BoolS1D &operator = (bool);                         // assign each element in array
    BoolS1D &operator = (const BoolS1D &);              // equal
    BoolS1D &operator = (const StringS &);
    BoolS1D &operator = (const char *);
    template<size_t DIM>
    BoolS1D &operator = (const bool (&arr)[DIM]);       // Static C array constructor
    BoolS1D &operator &= (bool);                        // and equal each element in array
    BoolS1D &operator &= (const BoolS1D &);             // and equal
    BoolS1D &operator |= (bool);                        // or equal each element in array
    BoolS1D &operator |= (const BoolS1D &);             // or equal
    BoolS1D &operator ^= (bool);                        // exclusive or equal each element in array
    BoolS1D &operator ^= (const BoolS1D &);             // exclusive or equal
    // Services
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    BoolS1D Slice(int start, int end) const;      // readable version
    BoolS1DRef Slice(int start, int end);                  // read - write version
    // get the size of the array
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resize or
    // initialize new cells with val on realloc.
    void Resize(int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWBoolS1DIter Begin();                        // read / write version
    const RBoolS1DIter Begin() const;                   // read only version
    // Get an instance of a reverse iterator for this array
    const RWBoolS1DIter RBegin();                       // read / write version
    const RBoolS1DIter RBegin() const;                  // read only version
    // returns true if value is equal in any element.
    bool AnyEqual(bool) const;
    bool AnyEqual(const BoolS1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(bool) const;
    bool AllNotEqual(const BoolS1D &) const;
    // returns true if value is less in any element.

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    void GetPointers(bool *& start, bool *& end);
    void GetPointers(const bool *& start, const bool *& end) const;

    friend class RWBoolS1DIter;
    friend class RBoolS1DIter;
    typedef bool type;
    static const SV_TYPE  TYPE = SV_BOOL;
    static const SV_CONFIG CFG = SV_ARRAY_S1D;
protected:
    explicit BoolS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, const bool *);
};

// ***************************************************************************** 
// BoolM1D class


class BoolM1D : public BasicVar
{
public:
    // Administration
    explicit BoolM1D(int size = 0);                     // default and initialization constructor, size only
    explicit BoolM1D(int size, bool val);               // initialization constructor, size and default
    explicit BoolM1D(int size, const BoolM &);          // initialization constructor, size and default
    explicit BoolM1D(const StringS &);                  // Expr constructor
    explicit BoolM1D(const char *);                     // Expr constructor
    BoolM1D(const BoolS1D &);                           // initialization constructor from S1D
    explicit BoolM1D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    BoolM1D(const BoolM1D &);                           // copy constructor
    template<size_t DIM>
    BoolM1D(const bool (&arr)[DIM]);                    // Static C array constructor
    ~BoolM1D();                                         // destructor
    // Special operators
    const BoolM operator [] (int) const;                // read a location
    BoolS1DRef operator [] (SITE);                        // access to data on specified site
    const BoolS1D operator [] (SITE) const;             // safe access version for reading
    // Unary operators
    const BoolM1D operator ! () const;                  // not operation on every element
    // Logical operators
    const BoolM1D operator & (bool) const;              // and each element
    const BoolM1D operator & (const BoolM &) const;     // and each element
    const BoolM1D operator & (const BoolS1D &) const;   // and each site
    const BoolM1D operator & (const BoolM1D &) const;   // and
    const BoolM1D operator | (bool) const;              // or each element
    const BoolM1D operator | (const BoolM &) const;     // or each element
    const BoolM1D operator | (const BoolS1D &) const;   // or each site
    const BoolM1D operator | (const BoolM1D &) const;   // or
    const BoolM1D operator ^ (bool) const;              // exclusive or each element
    const BoolM1D operator ^ (const BoolM &) const;     // exclusive or each element
    const BoolM1D operator ^ (const BoolS1D &) const;   // exclusive or each site
    const BoolM1D operator ^ (const BoolM1D &) const;   // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (bool) const;                      // logical equal
    bool operator == (const BoolM &) const;             // logical equal
    bool operator == (const BoolS1D &) const;           // logical equal
    bool operator == (const BoolM1D &) const;           // logical equal
    bool operator != (bool) const;                      // logical not equal
    bool operator != (const BoolM &) const;             // logical not equal
    bool operator != (const BoolS1D &) const;           // logical not equal
    bool operator != (const BoolM1D &) const;           // logical not equal
    // Assignment operators
    BoolM1D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    BoolM1D &operator = (bool);                         // assign each element
    BoolM1D &operator = (const BoolM &);                // assign each element
    BoolM1D &operator = (const BoolS1D &);              // equal
    BoolM1D &operator = (const BoolM1D &);              // equal
    BoolM1D &operator = (const StringS &);
    BoolM1D &operator = (const char *);
    template<size_t DIM>
    BoolM1D &operator = (const bool (&arr)[DIM]);       // Static C array constructor
    BoolM1D &operator &= (bool);                        // and equal each element
    BoolM1D &operator &= (const BoolM &);               // and equal each element
    BoolM1D &operator &= (const BoolS1D &);             // and equal
    BoolM1D &operator &= (const BoolM1D &);             // and equal
    BoolM1D &operator |= (bool);                        // or equal each element
    BoolM1D &operator |= (const BoolM &);               // or equal each element
    BoolM1D &operator |= (const BoolS1D &);             // or equal
    BoolM1D &operator |= (const BoolM1D &);             // or equal
    BoolM1D &operator ^= (const BoolM &);               // exclusive or equal each element
    BoolM1D &operator ^= (bool);                        // exclusive or equal each element
    BoolM1D &operator ^= (const BoolS1D &);             // exclusive or equal
    BoolM1D &operator ^= (const BoolM1D &);             // exclusive or equal
    // Services
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    BoolM1D Slice(int start, int end) const;
    BoolM1D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    BoolM1DRef Slice(int start, int end);
    BoolM1DRef Slice(const IntM & start, const IntM & end);
    // get the size of the array
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, bool val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, const BoolM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index, const BoolM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(bool) const;
    bool AnyEqual(const BoolM &) const;
    bool AnyEqual(const BoolS1D &) const;
    bool AnyEqual(const BoolM1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(bool) const;
    bool AllNotEqual(const BoolM &) const;
    bool AllNotEqual(const BoolS1D &) const;
    bool AllNotEqual(const BoolM1D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const BoolM1D &);
    typedef bool type;
    static const SV_TYPE  TYPE = SV_BOOL;
    static const SV_CONFIG CFG = SV_ARRAY_M1D;
protected:
    explicit BoolM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, const bool *);
};

// ***************************************************************************** 
// RWBoolS2DIter class - Read / Write data iterator class for BoolS2D class.

class BoolS2D;                                          // forward reference


class RWBoolS2DIter
{
public:
    RWBoolS2DIter();
    RWBoolS2DIter(const RWBoolS2DIter &);
    ~RWBoolS2DIter();
    // Traversal operators
    RWBoolS2DIter &operator ++ ();
    RWBoolS2DIter &operator += (int);
    RWBoolS2DIter &operator -- ();
    RWBoolS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWBoolS2DIter &) const;
    bool operator != (const RWBoolS2DIter &) const;
    // Assignment operators
    RWBoolS2DIter &operator = (const RWBoolS2DIter &);  // copy another iterator
    RWBoolS2DIter &operator = (BoolS2D &);              // iterator for read / write
    // Dref operator
    BoolS1DRef operator * ();                             // access for read / write
    const BoolS1D &operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RBoolS2DIter class - Read only data iterator class for BoolS2D class.

class RBoolS2DIter
{
public:
    RBoolS2DIter();
    RBoolS2DIter(const RBoolS2DIter &);
    RBoolS2DIter(const RWBoolS2DIter &);
    ~RBoolS2DIter();
    // Traversal operators
    RBoolS2DIter &operator ++ ();
    RBoolS2DIter &operator += (int);
    RBoolS2DIter &operator -- ();
    RBoolS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RBoolS2DIter &) const;
    bool operator != (const RBoolS2DIter &) const;
    // Assignment operators
    RBoolS2DIter &operator = (const RBoolS2DIter &);    // copy another iterator
    RBoolS2DIter &operator = (const RWBoolS2DIter &);   // copy RW iterator
    RBoolS2DIter &operator = (const BoolS2D &);         // iterator for read / write
    // Dref operator
    const BoolS1D &operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// BoolS2D class

class BoolS2D : public BasicVar
{
public:
    // Administration
    explicit BoolS2D(int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    explicit BoolS2D(int dim2, int dim1, bool val);     // initialization constructor, size and default
    explicit BoolS2D(const StringS &);                  // Expr constructor
    explicit BoolS2D(const char *);                     // Expr constructor
    explicit BoolS2D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    BoolS2D(const BoolS2D &);                           // copy constructor
    template<size_t DIM1,size_t DIM2>
    BoolS2D(const bool (&arr)[DIM1][DIM2]);             // Static C array constructor
    ~BoolS2D();                                         // destructor
    // Special operators
    BoolS1DRef operator [] (int);                          // read or write a location
    const BoolS1D operator [] (int) const;              // read a location
    // Unary operators
    const BoolS2D operator ! () const;                  // not operation
    // Arithmitic operators
    const BoolS2D operator & (bool) const;              // and with every element in array
    const BoolS2D operator & (const BoolS2D &) const;   // and each element in array
    const BoolS2D operator | (bool) const;              // or with every element in array
    const BoolS2D operator | (const BoolS2D &) const;   // or each element in array
    const BoolS2D operator ^ (bool) const;              // exclusive or with every element in array
    const BoolS2D operator ^ (const BoolS2D &) const;   // exclusive or each element in array
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (bool) const;                      // logical equal
    bool operator == (const BoolS2D &) const;           // logical equal
    bool operator != (bool) const;                      // logical not equal
    bool operator != (const BoolS2D &) const;           // logical not equal
    // Assignment operators
    BoolS2D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    BoolS2D &operator = (bool);                         // equal
    BoolS2D &operator = (const BoolS2D &);              // equal
    BoolS2D &operator = (const StringS &);
    BoolS2D &operator = (const char *);
    template<size_t DIM1,size_t DIM2>
        BoolS2D &operator = (const bool (&arr)[DIM1][DIM2]);           // Static C array constructor
    BoolS2D &operator &= (bool);                        // and equal
    BoolS2D &operator &= (const BoolS2D &);             // and equal
    BoolS2D &operator |= (bool);                        // or equal
    BoolS2D &operator |= (const BoolS2D &);             // or equal
    BoolS2D &operator ^= (bool);                        // exclusive or equal
    BoolS2D &operator ^= (const BoolS2D &);             // exclusive or equal
    // Services
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    BoolS2D Slice(int start, int end) const;      // readable version
    BoolS2DRef Slice(int start, int end);                  // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWBoolS2DIter Begin();                        // read / write version
    const RBoolS2DIter Begin() const;                   // read only version
    // Get an instance of a reverse iterator for this array
    const RWBoolS2DIter RBegin();                       // read / write version
    const RBoolS2DIter RBegin() const;                  // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(bool) const;
    bool AnyEqual(const BoolS2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(bool) const;
    bool AllNotEqual(const BoolS2D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    void GetPointers(bool *& start, bool *& end);
    void GetPointers(const bool *& start, const bool *& end) const;

    friend class RWBoolS2DIter;
    friend class RBoolS2DIter;
    typedef bool type;
    static const SV_TYPE  TYPE = SV_BOOL;
    static const SV_CONFIG CFG = SV_ARRAY_S2D;
protected:
    explicit BoolS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, const bool *);
};

// ***************************************************************************** 
// BoolM2D class


class BoolM2D : public BasicVar
{
public:
    // Administration
    explicit BoolM2D(int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    explicit BoolM2D(int dim2, int dim1, bool val);     // initialization constructor, size and default
    explicit BoolM2D(int dim2, int dim1, const BoolM &);    // initialization constructor, size and default
    explicit BoolM2D(const StringS &);                  // Expr constructor
    explicit BoolM2D(const char *);                     // Expr constructor
    BoolM2D(const BoolS2D &);                           // initialization constructor from S2D
    explicit BoolM2D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    BoolM2D(const BoolM2D &);                           // copy constructor
    BoolM2D(const BoolM1D &);                           // construct from M1D
    template<size_t DIM1,size_t DIM2>
    BoolM2D(const bool (&arr)[DIM1][DIM2]);             // Static C array constructor
    ~BoolM2D();                                         // destructor

    // Special operators
//    BoolM1D &operator [] (int);            // read/write a location
    const BoolM1D operator [] (int) const;              // read a location
    BoolS2DRef operator [] (SITE);                        // access to data on specified site
    const BoolS2D operator [] (SITE) const;             // safe access version for reading

    // Unary operators
    const BoolM2D operator ! () const;                  // not operation
    // Logical operators
    const BoolM2D operator & (bool) const;              // and each element
    const BoolM2D operator & (const BoolM &) const;     // and each element
    const BoolM2D operator & (const BoolS2D &) const;   // and each site
    const BoolM2D operator & (const BoolM2D &) const;   // and
    const BoolM2D operator | (bool) const;              // or each element
    const BoolM2D operator | (const BoolM &) const;     // or each element
    const BoolM2D operator | (const BoolS2D &) const;   // or each site
    const BoolM2D operator | (const BoolM2D &) const;   // or
    const BoolM2D operator ^ (bool) const;              // exclusive or each element
    const BoolM2D operator ^ (const BoolM &) const;     // exclusive or each element
    const BoolM2D operator ^ (const BoolS2D &) const;   // exclusive or each site
    const BoolM2D operator ^ (const BoolM2D &) const;   // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (bool) const;                      // logical equal
    bool operator == (const BoolM &) const;             // logical equal
    bool operator == (const BoolS2D &) const;           // logical equal
    bool operator == (const BoolM2D &) const;           // logical equal
    bool operator != (bool) const;                      // logical not equal
    bool operator != (const BoolM &) const;             // logical not equal
    bool operator != (const BoolS2D &) const;           // logical not equal
    bool operator != (const BoolM2D &) const;           // logical not equal
    // Assignment operators
    BoolM2D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    BoolM2D &operator = (bool);                         // equal
    BoolM2D &operator = (const BoolM &);                // equal
    BoolM2D &operator = (const BoolS2D &);              // equal
    BoolM2D &operator = (const BoolM2D &);              // equal
    BoolM2D &operator = (const BoolM1D &);              // equal
    BoolM2D &operator = (const StringS &);
    BoolM2D &operator = (const char *);
    template<size_t DIM1,size_t DIM2>
        BoolM2D &operator = (const bool (&arr)[DIM1][DIM2]);           // Static C array constructor
    BoolM2D &operator &= (bool);                        // and equal
    BoolM2D &operator &= (const BoolM &);               // and equal
    BoolM2D &operator &= (const BoolS2D &);             // and equal
    BoolM2D &operator &= (const BoolM2D &);             // and equal
    BoolM2D &operator |= (bool);                        // or equal
    BoolM2D &operator |= (const BoolM &);               // or equal
    BoolM2D &operator |= (const BoolS2D &);             // or equal
    BoolM2D &operator |= (const BoolM2D &);             // or equal
    BoolM2D &operator ^= (bool);                        // exclusive or equal
    BoolM2D &operator ^= (const BoolM &);               // exclusive or equal
    BoolM2D &operator ^= (const BoolS2D &);             // exclusive or equal
    BoolM2D &operator ^= (const BoolM2D &);             // exclusive or equal
    // Services
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    BoolM2D Slice(int start, int end) const;
    BoolM2D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    BoolM2DRef Slice(int start, int end);
    BoolM2DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, bool val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const BoolM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index2, const BoolM1D &val);
    // write all sites at specified index
    void SetValue(int index2, int index1, const BoolM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(bool) const;
    bool AnyEqual(const BoolM &) const;
    bool AnyEqual(const BoolS2D &) const;
    bool AnyEqual(const BoolM2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(bool) const;
    bool AllNotEqual(const BoolM &) const;
    bool AllNotEqual(const BoolS2D &) const;
    bool AllNotEqual(const BoolM2D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const BoolM2D &);
    typedef bool type;
    static const SV_TYPE  TYPE = SV_BOOL;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
protected:
    explicit BoolM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, const bool *);
};

// ***************************************************************************** 
// RWBoolS3DIter class - Read / Write data iterator class for BoolS3D class.

class BoolS3D;                                          // forward reference


class RWBoolS3DIter
{
public:
    RWBoolS3DIter();
    RWBoolS3DIter(const RWBoolS3DIter &);
    ~RWBoolS3DIter();
    // Traversal operators
    RWBoolS3DIter &operator ++ ();
    RWBoolS3DIter &operator += (int);
    RWBoolS3DIter &operator -- ();
    RWBoolS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWBoolS3DIter &) const;
    bool operator != (const RWBoolS3DIter &) const;
    // Assignment operators
    RWBoolS3DIter &operator = (const RWBoolS3DIter &);  // copy another iterator
    RWBoolS3DIter &operator = (BoolS3D &);              // iterator for read / write
    // Dref operator
    BoolS2DRef operator * ();                             // access for read / write
    const BoolS2D &operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RBoolS3DIter class - Read only data iterator class for BoolS3D class.

class RBoolS3DIter
{
public:
    RBoolS3DIter();
    RBoolS3DIter(const RBoolS3DIter &);
    RBoolS3DIter(const RWBoolS3DIter &);
    ~RBoolS3DIter();
    // Traversal operators
    RBoolS3DIter &operator ++ ();
    RBoolS3DIter &operator += (int);
    RBoolS3DIter &operator -- ();
    RBoolS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RBoolS3DIter &) const;
    bool operator != (const RBoolS3DIter &) const;
    // Assignment operators
    RBoolS3DIter &operator = (const RBoolS3DIter &);    // copy another iterator
    RBoolS3DIter &operator = (const RWBoolS3DIter &);   // copy RW iterator
    RBoolS3DIter &operator = (const BoolS3D &);         // iterator for read / write
    // Dref operator
    const BoolS2D &operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// BoolS3D class

class BoolS3D : public BasicVar
{
public:
    // Administration
    explicit BoolS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    explicit BoolS3D(int dim3, int dim2, int dim1, bool val);     // initialization constructor, size and default
    explicit BoolS3D(const StringS &);                  // Expr constructor
    explicit BoolS3D(const char *);                     // Expr constructor
    explicit BoolS3D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    BoolS3D(const BoolS3D &);                           // copy constructor
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    BoolS3D(const bool (&arr)[DIM1][DIM2][DIM3]);             // Static C array constructor
    ~BoolS3D();                                         // destructor
    // Special operators
    BoolS2DRef operator [] (int);                          // read or write a location
    const BoolS2D operator [] (int) const;              // read a location
    // Unary operators
    const BoolS3D operator ! () const;                  // not operation
    // Arithmitic operators
    const BoolS3D operator & (bool) const;              // and with every element in array
    const BoolS3D operator & (const BoolS3D &) const;   // and each element in array
    const BoolS3D operator | (bool) const;              // or with every element in array
    const BoolS3D operator | (const BoolS3D &) const;   // or each element in array
    const BoolS3D operator ^ (bool) const;              // exclusive or with every element in array
    const BoolS3D operator ^ (const BoolS3D &) const;   // exclusive or each element in array
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (bool) const;                      // logical equal
    bool operator == (const BoolS3D &) const;           // logical equal
    bool operator != (bool) const;                      // logical not equal
    bool operator != (const BoolS3D &) const;           // logical not equal
    // Assignment operators
    BoolS3D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    BoolS3D &operator = (bool);                         // equal
    BoolS3D &operator = (const BoolS3D &);              // equal
    BoolS3D &operator = (const StringS &);
    BoolS3D &operator = (const char *);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
        BoolS3D &operator = (const bool (&arr)[DIM1][DIM2][DIM3]);           // Static C array constructor
    BoolS3D &operator &= (bool);                        // and equal
    BoolS3D &operator &= (const BoolS3D &);             // and equal
    BoolS3D &operator |= (bool);                        // or equal
    BoolS3D &operator |= (const BoolS3D &);             // or equal
    BoolS3D &operator ^= (bool);                        // exclusive or equal
    BoolS3D &operator ^= (const BoolS3D &);             // exclusive or equal
    // Services
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    BoolS3D Slice(int start, int end) const;      // readable version
    BoolS3DRef Slice(int start, int end);                  // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWBoolS3DIter Begin();                        // read / write version
    const RBoolS3DIter Begin() const;                   // read only version
    // Get an instance of a reverse iterator for this array
    const RWBoolS3DIter RBegin();                       // read / write version
    const RBoolS3DIter RBegin() const;                  // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(bool) const;
    bool AnyEqual(const BoolS3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(bool) const;
    bool AllNotEqual(const BoolS3D &) const;

    friend class RWBoolS3DIter;
    friend class RBoolS3DIter;

    typedef bool type;
    static const SV_TYPE  TYPE = SV_BOOL;
    static const SV_CONFIG CFG = SV_ARRAY_S3D;
protected:
    explicit BoolS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, size_t, const bool *);
};

// ***************************************************************************** 
// BoolM3D class


class BoolM3D : public BasicVar
{
public:
    // Administration
    explicit BoolM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    explicit BoolM3D(int dim3, int dim2, int dim1, bool val);     // initialization constructor, size and default
    explicit BoolM3D(int dim3, int dim2, int dim1, const BoolM &);    // initialization constructor, size and default
    explicit BoolM3D(const StringS &);                  // Expr constructor
    explicit BoolM3D(const char *);                     // Expr constructor
    BoolM3D(const BoolS3D &);                           // initialization constructor from S3D
    explicit BoolM3D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    BoolM3D(const BoolM3D &);                           // copy constructor
    BoolM3D(const BoolM2D &);                           // construct from M2D
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    BoolM3D(const bool (&arr)[DIM1][DIM2][DIM3]);             // Static C array constructor
    ~BoolM3D();                                         // destructor

    // Special operators
//    BoolM2D &operator [] (int);            // read/write a location
    const BoolM2D operator [] (int) const;              // read a location
    BoolS3DRef operator [] (SITE);                        // access to data on specified site
    const BoolS3D operator [] (SITE) const;             // safe access version for reading

    // Unary operators
    const BoolM3D operator ! () const;                  // not operation
    // Logical operators
    const BoolM3D operator & (bool) const;              // and each element
    const BoolM3D operator & (const BoolM &) const;     // and each element
    const BoolM3D operator & (const BoolS3D &) const;   // and each site
    const BoolM3D operator & (const BoolM3D &) const;   // and
    const BoolM3D operator | (bool) const;              // or each element
    const BoolM3D operator | (const BoolM &) const;     // or each element
    const BoolM3D operator | (const BoolS3D &) const;   // or each site
    const BoolM3D operator | (const BoolM3D &) const;   // or
    const BoolM3D operator ^ (bool) const;              // exclusive or each element
    const BoolM3D operator ^ (const BoolM &) const;     // exclusive or each element
    const BoolM3D operator ^ (const BoolS3D &) const;   // exclusive or each site
    const BoolM3D operator ^ (const BoolM3D &) const;   // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (bool) const;                      // logical equal
    bool operator == (const BoolM &) const;             // logical equal
    bool operator == (const BoolS3D &) const;           // logical equal
    bool operator == (const BoolM3D &) const;           // logical equal
    bool operator != (bool) const;                      // logical not equal
    bool operator != (const BoolM &) const;             // logical not equal
    bool operator != (const BoolS3D &) const;           // logical not equal
    bool operator != (const BoolM3D &) const;           // logical not equal
    // Assignment operators
    BoolM3D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    BoolM3D &operator = (bool);                         // equal
    BoolM3D &operator = (const BoolM &);                // equal
    BoolM3D &operator = (const BoolS3D &);              // equal
    BoolM3D &operator = (const BoolM3D &);              // equal
    BoolM3D &operator = (const BoolM2D &);              // equal
    BoolM3D &operator = (const StringS &);
    BoolM3D &operator = (const char *);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
        BoolM3D &operator = (const bool (&arr)[DIM1][DIM2][DIM3]);           // Static C array constructor
    BoolM3D &operator &= (bool);                        // and equal
    BoolM3D &operator &= (const BoolM &);               // and equal
    BoolM3D &operator &= (const BoolS3D &);             // and equal
    BoolM3D &operator &= (const BoolM3D &);             // and equal
    BoolM3D &operator |= (bool);                        // or equal
    BoolM3D &operator |= (const BoolM &);               // or equal
    BoolM3D &operator |= (const BoolS3D &);             // or equal
    BoolM3D &operator |= (const BoolM3D &);             // or equal
    BoolM3D &operator ^= (bool);                        // exclusive or equal
    BoolM3D &operator ^= (const BoolM &);               // exclusive or equal
    BoolM3D &operator ^= (const BoolS3D &);             // exclusive or equal
    BoolM3D &operator ^= (const BoolM3D &);             // exclusive or equal
    // Services
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    BoolM3D Slice(int start, int end) const;
    BoolM3D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    BoolM3DRef Slice(int start, int end);
    BoolM3DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, bool val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const BoolM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index3, const BoolM2D &val);
    // write all sites at specified index
    void SetValue(int index3, int index2, const BoolM1D &val);
    // write all sites at specified index
    void SetValue(int index3, int index2, int index1, const BoolM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(bool) const;
    bool AnyEqual(const BoolM &) const;
    bool AnyEqual(const BoolS3D &) const;
    bool AnyEqual(const BoolM3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(bool) const;
    bool AllNotEqual(const BoolM &) const;
    bool AllNotEqual(const BoolS3D &) const;
    bool AllNotEqual(const BoolM3D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const BoolM3D &);

    typedef bool type;
    static const SV_TYPE  TYPE = SV_BOOL;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
protected:
    explicit BoolM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, size_t, const bool *);
};

// *****************************************************************************
// RWArrayOfBoolSIter class - Read / Write data iterator class for ArrayOfBoolS class.

class ArrayOfBoolS;                                     // forward reference


class RWArrayOfBoolSIter
{
public:
    RWArrayOfBoolSIter();
    RWArrayOfBoolSIter(const RWArrayOfBoolSIter &);
    ~RWArrayOfBoolSIter();
    // Traversal operators
    RWArrayOfBoolSIter &operator ++ ();
    RWArrayOfBoolSIter &operator += (int);
    RWArrayOfBoolSIter &operator -- ();
    RWArrayOfBoolSIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfBoolSIter &) const;
    bool operator != (const RWArrayOfBoolSIter &) const;
    // Assignment operators
    RWArrayOfBoolSIter &operator = (const RWArrayOfBoolSIter &);    // copy another iterator
    RWArrayOfBoolSIter &operator = (ArrayOfBoolS &);    // iterator for read / write
    // Dref operator
    BoolS &operator * ();                               // access for read / write
    const BoolS operator * () const;                    // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfBoolSIter class - Read only data iterator class for ArrayOfBoolS class.

class RArrayOfBoolSIter
{
public:
    RArrayOfBoolSIter();
    RArrayOfBoolSIter(const RArrayOfBoolSIter &);
    RArrayOfBoolSIter(const RWArrayOfBoolSIter &);
    ~RArrayOfBoolSIter();
    // Traversal operators
    RArrayOfBoolSIter &operator ++ ();
    RArrayOfBoolSIter &operator += (int);
    RArrayOfBoolSIter &operator -- ();
    RArrayOfBoolSIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfBoolSIter &) const;
    bool operator != (const RArrayOfBoolSIter &) const;
    // Assignment operators
    RArrayOfBoolSIter &operator = (const RArrayOfBoolSIter &);    // copy another iterator
    RArrayOfBoolSIter &operator = (const RWArrayOfBoolSIter &);    // copy RW iterator
    RArrayOfBoolSIter &operator = (const ArrayOfBoolS &);    // iterator for read / write
    // Dref operator
    const BoolS operator * () const;                    // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfBoolS class

class ArrayOfBoolS : public BasicVar
{
public:
    // Administration
    explicit ArrayOfBoolS(int size = 0);                // default and initialization constructor, size only
    explicit ArrayOfBoolS(int size, const BoolS &val);  // initialization constructor, size and default
    explicit ArrayOfBoolS(const MagicVar &);                     // initialize with UTL_VOID, etc.
    explicit ArrayOfBoolS(ArrayOfBoolS &);              // non const copy constructor
    ArrayOfBoolS(const ArrayOfBoolS &);                 // copy constructor
    ~ArrayOfBoolS();                                    // destructor
    // Special operators
    BoolS &operator [] (int);                           // read or write a location
    const BoolS operator [] (int) const;                // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const BoolS &) const;             // logical equal
    bool operator == (const ArrayOfBoolS &) const;      // logical equal
    bool operator != (const BoolS &) const;             // logical not equal
    bool operator != (const ArrayOfBoolS &) const;      // logical not equal
    // Assignment operators
    ArrayOfBoolS &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    ArrayOfBoolS &operator = (const BoolS &);           // equal
    ArrayOfBoolS &operator = (const ArrayOfBoolS &);    // equal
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
    const ArrayOfBoolS Slice(int start, int end) const; // readable version
    ArrayOfBoolS Slice(int start, int end);             // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfBoolSIter Begin();                   // read / write version
    const RArrayOfBoolSIter Begin() const;              // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfBoolSIter RBegin();                  // read / write version
    const RArrayOfBoolSIter RBegin() const;             // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const BoolS &) const;
    bool AnyEqual(const ArrayOfBoolS &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const BoolS &) const;
    bool AllNotEqual(const ArrayOfBoolS &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const BoolS &) const;
    const BoolS1D Equal(const ArrayOfBoolS &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const BoolS &) const;
    const BoolS1D NotEqual(const ArrayOfBoolS &) const;

    friend class RWArrayOfBoolSIter;
    friend class RArrayOfBoolSIter;
protected:
    explicit ArrayOfBoolS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfBoolMIter class - Read / Write data iterator class for ArrayOfBoolM class.

class ArrayOfBoolM;                                     // forward reference


class RWArrayOfBoolMIter
{
public:
    RWArrayOfBoolMIter();
    RWArrayOfBoolMIter(const RWArrayOfBoolMIter &);
    ~RWArrayOfBoolMIter();
    // Traversal operators
    RWArrayOfBoolMIter &operator ++ ();
    RWArrayOfBoolMIter &operator += (int);
    RWArrayOfBoolMIter &operator -- ();
    RWArrayOfBoolMIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfBoolMIter &) const;
    bool operator != (const RWArrayOfBoolMIter &) const;
    // Assignment operators
    RWArrayOfBoolMIter &operator = (const RWArrayOfBoolMIter &);    // copy another iterator
    RWArrayOfBoolMIter &operator = (ArrayOfBoolM &);    // iterator for read / write
    // Dref operator
    BoolM &operator * ();                               // access for read / write
    const BoolM operator * () const;                    // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfBoolMIter class - Read only data iterator class for ArrayOfBoolM class.

class RArrayOfBoolMIter
{
public:
    RArrayOfBoolMIter();
    RArrayOfBoolMIter(const RArrayOfBoolMIter &);
    RArrayOfBoolMIter(const RWArrayOfBoolMIter &);
    ~RArrayOfBoolMIter();
    // Traversal operators
    RArrayOfBoolMIter &operator ++ ();
    RArrayOfBoolMIter &operator += (int);
    RArrayOfBoolMIter &operator -- ();
    RArrayOfBoolMIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfBoolMIter &) const;
    bool operator != (const RArrayOfBoolMIter &) const;
    // Assignment operators
    RArrayOfBoolMIter &operator = (const RArrayOfBoolMIter &);    // copy another iterator
    RArrayOfBoolMIter &operator = (const RWArrayOfBoolMIter &);    // copy RW iterator
    RArrayOfBoolMIter &operator = (const ArrayOfBoolM &);    // iterator for read / write
    // Dref operator
    const BoolM operator * () const;                    // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfBoolM class

class ArrayOfBoolM : public BasicVar
{
public:
    // Administration
    explicit ArrayOfBoolM(int size = 0);                // default and initialization constructor, size only
    explicit ArrayOfBoolM(int size, const BoolM &val);  // initialization constructor, size and default
    explicit ArrayOfBoolM(const MagicVar &);                     // initialize with UTL_VOID, etc.
    explicit ArrayOfBoolM(ArrayOfBoolM &);              // non const copy constructor
    ArrayOfBoolM(const ArrayOfBoolM &);                 // copy constructor
    ~ArrayOfBoolM();                                    // destructor
    // Special operators
    BoolM &operator [] (int);                           // read or write a location
    const BoolM operator [] (int) const;                // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const BoolM &) const;             // logical equal
    bool operator == (const ArrayOfBoolM &) const;      // logical equal
    bool operator != (const BoolM &) const;             // logical not equal
    bool operator != (const ArrayOfBoolM &) const;      // logical not equal
    // Assignment operators
    ArrayOfBoolM &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    ArrayOfBoolM &operator = (const BoolM &);           // equal
    ArrayOfBoolM &operator = (const ArrayOfBoolM &);    // equal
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
    const ArrayOfBoolM Slice(int start, int end) const; // readable version
    ArrayOfBoolM Slice(int start, int end);             // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const BoolM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfBoolMIter Begin();                   // read / write version
    const RArrayOfBoolMIter Begin() const;              // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfBoolMIter RBegin();                  // read / write version
    const RArrayOfBoolMIter RBegin() const;             // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const BoolM &) const;
    bool AnyEqual(const ArrayOfBoolM &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const BoolM &) const;
    bool AllNotEqual(const ArrayOfBoolM &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const BoolM &) const;
    const BoolS1D Equal(const ArrayOfBoolM &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const BoolM &) const;
    const BoolS1D NotEqual(const ArrayOfBoolM &) const;

    friend class RWArrayOfBoolMIter;
    friend class RArrayOfBoolMIter;
protected:
    explicit ArrayOfBoolM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfBoolS1DIter class - Read / Write data iterator class for ArrayOfBoolS1D class.

class ArrayOfBoolS1D;                                   // forward reference


class RWArrayOfBoolS1DIter
{
public:
    RWArrayOfBoolS1DIter();
    RWArrayOfBoolS1DIter(const RWArrayOfBoolS1DIter &);
    ~RWArrayOfBoolS1DIter();
    // Traversal operators
    RWArrayOfBoolS1DIter &operator ++ ();
    RWArrayOfBoolS1DIter &operator += (int);
    RWArrayOfBoolS1DIter &operator -- ();
    RWArrayOfBoolS1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfBoolS1DIter &) const;
    bool operator != (const RWArrayOfBoolS1DIter &) const;
    // Assignment operators
    RWArrayOfBoolS1DIter &operator = (const RWArrayOfBoolS1DIter &);    // copy another iterator
    RWArrayOfBoolS1DIter &operator = (ArrayOfBoolS1D &);    // iterator for read / write
    // Dref operator
    BoolS1D &operator * ();                             // access for read / write
    const BoolS1D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfBoolS1DIter class - Read only data iterator class for ArrayOfBoolS1D class.

class RArrayOfBoolS1DIter
{
public:
    RArrayOfBoolS1DIter();
    RArrayOfBoolS1DIter(const RArrayOfBoolS1DIter &);
    RArrayOfBoolS1DIter(const RWArrayOfBoolS1DIter &);
    ~RArrayOfBoolS1DIter();
    // Traversal operators
    RArrayOfBoolS1DIter &operator ++ ();
    RArrayOfBoolS1DIter &operator += (int);
    RArrayOfBoolS1DIter &operator -- ();
    RArrayOfBoolS1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfBoolS1DIter &) const;
    bool operator != (const RArrayOfBoolS1DIter &) const;
    // Assignment operators
    RArrayOfBoolS1DIter &operator = (const RArrayOfBoolS1DIter &);    // copy another iterator
    RArrayOfBoolS1DIter &operator = (const RWArrayOfBoolS1DIter &);    // copy RW iterator
    RArrayOfBoolS1DIter &operator = (const ArrayOfBoolS1D &);    // iterator for read / write
    // Dref operator
    const BoolS1D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfBoolS1D class

class ArrayOfBoolS1D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfBoolS1D(int size = 0);              // default and initialization constructor, size only
    explicit ArrayOfBoolS1D(int size, const BoolS1D &val);    // initialization constructor, size and default
    explicit ArrayOfBoolS1D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    explicit ArrayOfBoolS1D(ArrayOfBoolS1D &);          // non const copy constructor
    ArrayOfBoolS1D(const ArrayOfBoolS1D &);             // copy constructor
    ~ArrayOfBoolS1D();                                  // destructor
    // Special operators
    BoolS1D &operator [] (int);                         // read or write a location
    const BoolS1D operator [] (int) const;              // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const BoolS1D &) const;           // logical equal
    bool operator == (const ArrayOfBoolS1D &) const;    // logical equal
    bool operator != (const BoolS1D &) const;           // logical not equal
    bool operator != (const ArrayOfBoolS1D &) const;    // logical not equal
    // Assignment operators
    ArrayOfBoolS1D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    ArrayOfBoolS1D &operator = (const BoolS1D &);       // equal
    ArrayOfBoolS1D &operator = (const ArrayOfBoolS1D &);    // equal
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
    const ArrayOfBoolS1D Slice(int start, int end) const;    // readable version
    ArrayOfBoolS1D Slice(int start, int end);           // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const BoolS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfBoolS1DIter Begin();                 // read / write version
    const RArrayOfBoolS1DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfBoolS1DIter RBegin();                // read / write version
    const RArrayOfBoolS1DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const BoolS1D &) const;
    bool AnyEqual(const ArrayOfBoolS1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const BoolS1D &) const;
    bool AllNotEqual(const ArrayOfBoolS1D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const BoolS1D &) const;
    const BoolS1D Equal(const ArrayOfBoolS1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const BoolS1D &) const;
    const BoolS1D NotEqual(const ArrayOfBoolS1D &) const;

    friend class RWArrayOfBoolS1DIter;
    friend class RArrayOfBoolS1DIter;
protected:
    explicit ArrayOfBoolS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfBoolM1DIter class - Read / Write data iterator class for ArrayOfBoolM1D class.

class ArrayOfBoolM1D;                                   // forward reference


class RWArrayOfBoolM1DIter
{
public:
    RWArrayOfBoolM1DIter();
    RWArrayOfBoolM1DIter(const RWArrayOfBoolM1DIter &);
    ~RWArrayOfBoolM1DIter();
    // Traversal operators
    RWArrayOfBoolM1DIter &operator ++ ();
    RWArrayOfBoolM1DIter &operator += (int);
    RWArrayOfBoolM1DIter &operator -- ();
    RWArrayOfBoolM1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfBoolM1DIter &) const;
    bool operator != (const RWArrayOfBoolM1DIter &) const;
    // Assignment operators
    RWArrayOfBoolM1DIter &operator = (const RWArrayOfBoolM1DIter &);    // copy another iterator
    RWArrayOfBoolM1DIter &operator = (ArrayOfBoolM1D &);    // iterator for read / write
    // Dref operator
    BoolM1D &operator * ();                             // access for read / write
    const BoolM1D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfBoolM1DIter class - Read only data iterator class for ArrayOfBoolM1D class.

class RArrayOfBoolM1DIter
{
public:
    RArrayOfBoolM1DIter();
    RArrayOfBoolM1DIter(const RArrayOfBoolM1DIter &);
    RArrayOfBoolM1DIter(const RWArrayOfBoolM1DIter &);
    ~RArrayOfBoolM1DIter();
    // Traversal operators
    RArrayOfBoolM1DIter &operator ++ ();
    RArrayOfBoolM1DIter &operator += (int);
    RArrayOfBoolM1DIter &operator -- ();
    RArrayOfBoolM1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfBoolM1DIter &) const;
    bool operator != (const RArrayOfBoolM1DIter &) const;
    // Assignment operators
    RArrayOfBoolM1DIter &operator = (const RArrayOfBoolM1DIter &);    // copy another iterator
    RArrayOfBoolM1DIter &operator = (const RWArrayOfBoolM1DIter &);    // copy RW iterator
    RArrayOfBoolM1DIter &operator = (const ArrayOfBoolM1D &);    // iterator for read / write
    // Dref operator
    const BoolM1D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfBoolM1D class

class ArrayOfBoolM1D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfBoolM1D(int size = 0);              // default and initialization constructor, size only
    explicit ArrayOfBoolM1D(int size, const BoolM1D &val);    // initialization constructor, size and default
    explicit ArrayOfBoolM1D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    explicit ArrayOfBoolM1D(ArrayOfBoolM1D &);          // non const copy constructor
    ArrayOfBoolM1D(const ArrayOfBoolM1D &);             // copy constructor
    ~ArrayOfBoolM1D();                                  // destructor
    // Special operators
    BoolM1D &operator [] (int);                         // read or write a location
    const BoolM1D operator [] (int) const;              // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const BoolM1D &) const;           // logical equal
    bool operator == (const ArrayOfBoolM1D &) const;    // logical equal
    bool operator != (const BoolM1D &) const;           // logical not equal
    bool operator != (const ArrayOfBoolM1D &) const;    // logical not equal
    // Assignment operators
    ArrayOfBoolM1D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    ArrayOfBoolM1D &operator = (const BoolM1D &);       // equal
    ArrayOfBoolM1D &operator = (const ArrayOfBoolM1D &);    // equal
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
    const ArrayOfBoolM1D Slice(int start, int end) const;    // readable version
    ArrayOfBoolM1D Slice(int start, int end);           // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const BoolM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfBoolM1DIter Begin();                 // read / write version
    const RArrayOfBoolM1DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfBoolM1DIter RBegin();                // read / write version
    const RArrayOfBoolM1DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const BoolM1D &) const;
    bool AnyEqual(const ArrayOfBoolM1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const BoolM1D &) const;
    bool AllNotEqual(const ArrayOfBoolM1D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const BoolM1D &) const;
    const BoolS1D Equal(const ArrayOfBoolM1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const BoolM1D &) const;
    const BoolS1D NotEqual(const ArrayOfBoolM1D &) const;

    friend class RWArrayOfBoolM1DIter;
    friend class RArrayOfBoolM1DIter;
protected:
    explicit ArrayOfBoolM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfBoolS2DIter class - Read / Write data iterator class for ArrayOfBoolS2D class.

class ArrayOfBoolS2D;                                   // forward reference


class RWArrayOfBoolS2DIter
{
public:
    RWArrayOfBoolS2DIter();
    RWArrayOfBoolS2DIter(const RWArrayOfBoolS2DIter &);
    ~RWArrayOfBoolS2DIter();
    // Traversal operators
    RWArrayOfBoolS2DIter &operator ++ ();
    RWArrayOfBoolS2DIter &operator += (int);
    RWArrayOfBoolS2DIter &operator -- ();
    RWArrayOfBoolS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfBoolS2DIter &) const;
    bool operator != (const RWArrayOfBoolS2DIter &) const;
    // Assignment operators
    RWArrayOfBoolS2DIter &operator = (const RWArrayOfBoolS2DIter &);    // copy another iterator
    RWArrayOfBoolS2DIter &operator = (ArrayOfBoolS2D &);    // iterator for read / write
    // Dref operator
    BoolS2D &operator * ();                             // access for read / write
    const BoolS2D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfBoolS2DIter class - Read only data iterator class for ArrayOfBoolS2D class.

class RArrayOfBoolS2DIter
{
public:
    RArrayOfBoolS2DIter();
    RArrayOfBoolS2DIter(const RArrayOfBoolS2DIter &);
    RArrayOfBoolS2DIter(const RWArrayOfBoolS2DIter &);
    ~RArrayOfBoolS2DIter();
    // Traversal operators
    RArrayOfBoolS2DIter &operator ++ ();
    RArrayOfBoolS2DIter &operator += (int);
    RArrayOfBoolS2DIter &operator -- ();
    RArrayOfBoolS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfBoolS2DIter &) const;
    bool operator != (const RArrayOfBoolS2DIter &) const;
    // Assignment operators
    RArrayOfBoolS2DIter &operator = (const RArrayOfBoolS2DIter &);    // copy another iterator
    RArrayOfBoolS2DIter &operator = (const RWArrayOfBoolS2DIter &);    // copy RW iterator
    RArrayOfBoolS2DIter &operator = (const ArrayOfBoolS2D &);    // iterator for read / write
    // Dref operator
    const BoolS2D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfBoolS2D class

class ArrayOfBoolS2D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfBoolS2D(int size = 0);              // default and initialization constructor, size only
    explicit ArrayOfBoolS2D(int size, const BoolS2D &val);    // initialization constructor, size and default
    explicit ArrayOfBoolS2D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    explicit ArrayOfBoolS2D(ArrayOfBoolS2D &);          // non const copy constructor
    ArrayOfBoolS2D(const ArrayOfBoolS2D &);             // copy constructor
    ~ArrayOfBoolS2D();                                  // destructor
    // Special operators
    BoolS2D &operator [] (int);                         // read or write a location
    const BoolS2D operator [] (int) const;              // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const BoolS2D &) const;           // logical equal
    bool operator == (const ArrayOfBoolS2D &) const;    // logical equal
    bool operator != (const BoolS2D &) const;           // logical not equal
    bool operator != (const ArrayOfBoolS2D &) const;    // logical not equal
    // Assignment operators
    ArrayOfBoolS2D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    ArrayOfBoolS2D &operator = (const BoolS2D &);       // equal
    ArrayOfBoolS2D &operator = (const ArrayOfBoolS2D &);    // equal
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
    const ArrayOfBoolS2D Slice(int start, int end) const;    // readable version
    ArrayOfBoolS2D Slice(int start, int end);           // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const BoolS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfBoolS2DIter Begin();                 // read / write version
    const RArrayOfBoolS2DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfBoolS2DIter RBegin();                // read / write version
    const RArrayOfBoolS2DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const BoolS2D &) const;
    bool AnyEqual(const ArrayOfBoolS2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const BoolS2D &) const;
    bool AllNotEqual(const ArrayOfBoolS2D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const BoolS2D &) const;
    const BoolS1D Equal(const ArrayOfBoolS2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const BoolS2D &) const;
    const BoolS1D NotEqual(const ArrayOfBoolS2D &) const;

    friend class RWArrayOfBoolS2DIter;
    friend class RArrayOfBoolS2DIter;
protected:
    explicit ArrayOfBoolS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfBoolM2DIter class - Read / Write data iterator class for ArrayOfBoolM2D class.

class ArrayOfBoolM2D;                                   // forward reference


class RWArrayOfBoolM2DIter
{
public:
    RWArrayOfBoolM2DIter();
    RWArrayOfBoolM2DIter(const RWArrayOfBoolM2DIter &);
    ~RWArrayOfBoolM2DIter();
    // Traversal operators
    RWArrayOfBoolM2DIter &operator ++ ();
    RWArrayOfBoolM2DIter &operator += (int);
    RWArrayOfBoolM2DIter &operator -- ();
    RWArrayOfBoolM2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfBoolM2DIter &) const;
    bool operator != (const RWArrayOfBoolM2DIter &) const;
    // Assignment operators
    RWArrayOfBoolM2DIter &operator = (const RWArrayOfBoolM2DIter &);    // copy another iterator
    RWArrayOfBoolM2DIter &operator = (ArrayOfBoolM2D &);    // iterator for read / write
    // Dref operator
    BoolM2D &operator * ();                             // access for read / write
    const BoolM2D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfBoolM2DIter class - Read only data iterator class for ArrayOfBoolM2D class.

class RArrayOfBoolM2DIter
{
public:
    RArrayOfBoolM2DIter();
    RArrayOfBoolM2DIter(const RArrayOfBoolM2DIter &);
    RArrayOfBoolM2DIter(const RWArrayOfBoolM2DIter &);
    ~RArrayOfBoolM2DIter();
    // Traversal operators
    RArrayOfBoolM2DIter &operator ++ ();
    RArrayOfBoolM2DIter &operator += (int);
    RArrayOfBoolM2DIter &operator -- ();
    RArrayOfBoolM2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfBoolM2DIter &) const;
    bool operator != (const RArrayOfBoolM2DIter &) const;
    // Assignment operators
    RArrayOfBoolM2DIter &operator = (const RArrayOfBoolM2DIter &);    // copy another iterator
    RArrayOfBoolM2DIter &operator = (const RWArrayOfBoolM2DIter &);    // copy RW iterator
    RArrayOfBoolM2DIter &operator = (const ArrayOfBoolM2D &);    // iterator for read / write
    // Dref operator
    const BoolM2D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfBoolM2D class

class ArrayOfBoolM2D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfBoolM2D(int size = 0);              // default and initialization constructor, size only
    explicit ArrayOfBoolM2D(int size, const BoolM2D &val);    // initialization constructor, size and default
    explicit ArrayOfBoolM2D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    explicit ArrayOfBoolM2D(ArrayOfBoolM2D &);          // non const copy constructor
    ArrayOfBoolM2D(const ArrayOfBoolM2D &);             // copy constructor
    ~ArrayOfBoolM2D();                                  // destructor
    // Special operators
    BoolM2D &operator [] (int);                         // read or write a location
    const BoolM2D operator [] (int) const;              // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const BoolM2D &) const;           // logical equal
    bool operator == (const ArrayOfBoolM2D &) const;    // logical equal
    bool operator != (const BoolM2D &) const;           // logical not equal
    bool operator != (const ArrayOfBoolM2D &) const;    // logical not equal
    // Assignment operators
    ArrayOfBoolM2D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    ArrayOfBoolM2D &operator = (const BoolM2D &);       // equal
    ArrayOfBoolM2D &operator = (const ArrayOfBoolM2D &);    // equal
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
    const ArrayOfBoolM2D Slice(int start, int end) const;    // readable version
    ArrayOfBoolM2D Slice(int start, int end);           // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const BoolM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfBoolM2DIter Begin();                 // read / write version
    const RArrayOfBoolM2DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfBoolM2DIter RBegin();                // read / write version
    const RArrayOfBoolM2DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const BoolM2D &) const;
    bool AnyEqual(const ArrayOfBoolM2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const BoolM2D &) const;
    bool AllNotEqual(const ArrayOfBoolM2D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const BoolM2D &) const;
    const BoolS1D Equal(const ArrayOfBoolM2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const BoolM2D &) const;
    const BoolS1D NotEqual(const ArrayOfBoolM2D &) const;

    friend class RWArrayOfBoolM2DIter;
    friend class RArrayOfBoolM2DIter;
protected:
    explicit ArrayOfBoolM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfBoolS3DIter class - Read / Write data iterator class for ArrayOfBoolS3D class.

class ArrayOfBoolS3D;                                   // forward reference


class RWArrayOfBoolS3DIter
{
public:
    RWArrayOfBoolS3DIter();
    RWArrayOfBoolS3DIter(const RWArrayOfBoolS3DIter &);
    ~RWArrayOfBoolS3DIter();
    // Traversal operators
    RWArrayOfBoolS3DIter &operator ++ ();
    RWArrayOfBoolS3DIter &operator += (int);
    RWArrayOfBoolS3DIter &operator -- ();
    RWArrayOfBoolS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfBoolS3DIter &) const;
    bool operator != (const RWArrayOfBoolS3DIter &) const;
    // Assignment operators
    RWArrayOfBoolS3DIter &operator = (const RWArrayOfBoolS3DIter &);    // copy another iterator
    RWArrayOfBoolS3DIter &operator = (ArrayOfBoolS3D &);    // iterator for read / write
    // Dref operator
    BoolS3D &operator * ();                             // access for read / write
    const BoolS3D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfBoolS3DIter class - Read only data iterator class for ArrayOfBoolS3D class.

class RArrayOfBoolS3DIter
{
public:
    RArrayOfBoolS3DIter();
    RArrayOfBoolS3DIter(const RArrayOfBoolS3DIter &);
    RArrayOfBoolS3DIter(const RWArrayOfBoolS3DIter &);
    ~RArrayOfBoolS3DIter();
    // Traversal operators
    RArrayOfBoolS3DIter &operator ++ ();
    RArrayOfBoolS3DIter &operator += (int);
    RArrayOfBoolS3DIter &operator -- ();
    RArrayOfBoolS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfBoolS3DIter &) const;
    bool operator != (const RArrayOfBoolS3DIter &) const;
    // Assignment operators
    RArrayOfBoolS3DIter &operator = (const RArrayOfBoolS3DIter &);    // copy another iterator
    RArrayOfBoolS3DIter &operator = (const RWArrayOfBoolS3DIter &);    // copy RW iterator
    RArrayOfBoolS3DIter &operator = (const ArrayOfBoolS3D &);    // iterator for read / write
    // Dref operator
    const BoolS3D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfBoolS3D class

class ArrayOfBoolS3D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfBoolS3D(int size = 0);              // default and initialization constructor, size only
    explicit ArrayOfBoolS3D(int size, const BoolS3D &val);    // initialization constructor, size and default
    explicit ArrayOfBoolS3D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    explicit ArrayOfBoolS3D(ArrayOfBoolS3D &);          // non const copy constructor
    ArrayOfBoolS3D(const ArrayOfBoolS3D &);             // copy constructor
    ~ArrayOfBoolS3D();                                  // destructor
    // Special operators
    BoolS3D &operator [] (int);                         // read or write a location
    const BoolS3D operator [] (int) const;              // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const BoolS3D &) const;           // logical equal
    bool operator == (const ArrayOfBoolS3D &) const;    // logical equal
    bool operator != (const BoolS3D &) const;           // logical not equal
    bool operator != (const ArrayOfBoolS3D &) const;    // logical not equal
    // Assignment operators
    ArrayOfBoolS3D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    ArrayOfBoolS3D &operator = (const BoolS3D &);       // equal
    ArrayOfBoolS3D &operator = (const ArrayOfBoolS3D &);    // equal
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
    const ArrayOfBoolS3D Slice(int start, int end) const;    // readable version
    ArrayOfBoolS3D Slice(int start, int end);           // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const BoolS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfBoolS3DIter Begin();                 // read / write version
    const RArrayOfBoolS3DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfBoolS3DIter RBegin();                // read / write version
    const RArrayOfBoolS3DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const BoolS3D &) const;
    bool AnyEqual(const ArrayOfBoolS3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const BoolS3D &) const;
    bool AllNotEqual(const ArrayOfBoolS3D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const BoolS3D &) const;
    const BoolS1D Equal(const ArrayOfBoolS3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const BoolS3D &) const;
    const BoolS1D NotEqual(const ArrayOfBoolS3D &) const;

    friend class RWArrayOfBoolS3DIter;
    friend class RArrayOfBoolS3DIter;
protected:
    explicit ArrayOfBoolS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfBoolM3DIter class - Read / Write data iterator class for ArrayOfBoolM3D class.

class ArrayOfBoolM3D;                                   // forward reference


class RWArrayOfBoolM3DIter
{
public:
    RWArrayOfBoolM3DIter();
    RWArrayOfBoolM3DIter(const RWArrayOfBoolM3DIter &);
    ~RWArrayOfBoolM3DIter();
    // Traversal operators
    RWArrayOfBoolM3DIter &operator ++ ();
    RWArrayOfBoolM3DIter &operator += (int);
    RWArrayOfBoolM3DIter &operator -- ();
    RWArrayOfBoolM3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfBoolM3DIter &) const;
    bool operator != (const RWArrayOfBoolM3DIter &) const;
    // Assignment operators
    RWArrayOfBoolM3DIter &operator = (const RWArrayOfBoolM3DIter &);    // copy another iterator
    RWArrayOfBoolM3DIter &operator = (ArrayOfBoolM3D &);    // iterator for read / write
    // Dref operator
    BoolM3D &operator * ();                             // access for read / write
    const BoolM3D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfBoolM3DIter class - Read only data iterator class for ArrayOfBoolM3D class.

class RArrayOfBoolM3DIter
{
public:
    RArrayOfBoolM3DIter();
    RArrayOfBoolM3DIter(const RArrayOfBoolM3DIter &);
    RArrayOfBoolM3DIter(const RWArrayOfBoolM3DIter &);
    ~RArrayOfBoolM3DIter();
    // Traversal operators
    RArrayOfBoolM3DIter &operator ++ ();
    RArrayOfBoolM3DIter &operator += (int);
    RArrayOfBoolM3DIter &operator -- ();
    RArrayOfBoolM3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfBoolM3DIter &) const;
    bool operator != (const RArrayOfBoolM3DIter &) const;
    // Assignment operators
    RArrayOfBoolM3DIter &operator = (const RArrayOfBoolM3DIter &);    // copy another iterator
    RArrayOfBoolM3DIter &operator = (const RWArrayOfBoolM3DIter &);    // copy RW iterator
    RArrayOfBoolM3DIter &operator = (const ArrayOfBoolM3D &);    // iterator for read / write
    // Dref operator
    const BoolM3D operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfBoolM3D class

class ArrayOfBoolM3D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfBoolM3D(int size = 0);              // default and initialization constructor, size only
    explicit ArrayOfBoolM3D(int size, const BoolM3D &val);    // initialization constructor, size and default
    explicit ArrayOfBoolM3D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    explicit ArrayOfBoolM3D(ArrayOfBoolM3D &);          // non const copy constructor
    ArrayOfBoolM3D(const ArrayOfBoolM3D &);             // copy constructor
    ~ArrayOfBoolM3D();                                  // destructor
    // Special operators
    BoolM3D &operator [] (int);                         // read or write a location
    const BoolM3D operator [] (int) const;              // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const BoolM3D &) const;           // logical equal
    bool operator == (const ArrayOfBoolM3D &) const;    // logical equal
    bool operator != (const BoolM3D &) const;           // logical not equal
    bool operator != (const ArrayOfBoolM3D &) const;    // logical not equal
    // Assignment operators
    ArrayOfBoolM3D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    ArrayOfBoolM3D &operator = (const BoolM3D &);       // equal
    ArrayOfBoolM3D &operator = (const ArrayOfBoolM3D &);    // equal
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
    const ArrayOfBoolM3D Slice(int start, int end) const;    // readable version
    ArrayOfBoolM3D Slice(int start, int end);           // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const BoolM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfBoolM3DIter Begin();                 // read / write version
    const RArrayOfBoolM3DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfBoolM3DIter RBegin();                // read / write version
    const RArrayOfBoolM3DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const BoolM3D &) const;
    bool AnyEqual(const ArrayOfBoolM3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const BoolM3D &) const;
    bool AllNotEqual(const ArrayOfBoolM3D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const BoolM3D &) const;
    const BoolS1D Equal(const ArrayOfBoolM3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const BoolM3D &) const;
    const BoolS1D NotEqual(const ArrayOfBoolM3D &) const;

    friend class RWArrayOfBoolM3DIter;
    friend class RArrayOfBoolM3DIter;
protected:
    explicit ArrayOfBoolM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// Array template constructors
template<size_t DIM>
BoolS1D::BoolS1D(const bool (&arr)[DIM]) : BasicVar(SV_BOOL, SV_ARRAY_S1D)
{
    CResize(DIM,arr);
}

template<size_t DIM>
BoolM1D::BoolM1D(const bool (&arr)[DIM]) : BasicVar(SV_BOOL, SV_ARRAY_M1D)
{
    CResize(DIM,arr);
}

template<size_t DIM1, size_t DIM2>
BoolS2D::BoolS2D(const bool (&arr)[DIM1][DIM2]) : BasicVar(SV_BOOL, SV_ARRAY_S2D)
{
    CResize(DIM1,DIM2,reinterpret_cast<const bool*>(arr));
}

template<size_t DIM1, size_t DIM2>
BoolM2D::BoolM2D(const bool (&arr)[DIM1][DIM2]) : BasicVar(SV_BOOL, SV_ARRAY_M2D)
{
    CResize(DIM1,DIM2,reinterpret_cast<const bool*>(arr));
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
BoolS3D::BoolS3D(const bool (&arr)[DIM1][DIM2][DIM3]) : BasicVar(SV_BOOL, SV_ARRAY_S3D)
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const bool*>(arr));
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
BoolM3D::BoolM3D(const bool (&arr)[DIM1][DIM2][DIM3]) : BasicVar(SV_BOOL, SV_ARRAY_M3D)
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const bool*>(arr));
}

// Array template operators
template<size_t DIM>
BoolS1D &BoolS1D::operator = (const bool (&arr)[DIM])
{
    CResize(DIM,arr);
    return *this;
}

template<size_t DIM>
BoolM1D & BoolM1D::operator =(const bool (&arr)[DIM])
{
    CResize(DIM,arr);
    return *this;
}

template<size_t DIM1, size_t DIM2>
BoolS2D & BoolS2D::operator =(const bool (&arr)[DIM1][DIM2])
{
    CResize(DIM1,DIM2,reinterpret_cast<const bool*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2>
BoolM2D & BoolM2D::operator =(const bool (&arr)[DIM1][DIM2])
{
    CResize(DIM1,DIM2,reinterpret_cast<const bool*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
BoolS3D & BoolS3D::operator =(const bool (&arr)[DIM1][DIM2][DIM3])
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const bool*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
BoolM3D & BoolM3D::operator =(const bool (&arr)[DIM1][DIM2][DIM3])
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const bool*>(arr));
    return *this;
}

} // namespace UTL


