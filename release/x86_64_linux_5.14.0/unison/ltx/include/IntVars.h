#pragma once

#include "BasicVars.h"
#include "IterVars.h"


// ****************************** Unison ***************************************
// IntVars.h
// Structured variable definitions for Int classes.
// ****************************** Unison ***************************************

// ***************************************************************************** 
// IntS class






namespace UTL {


class IntS : public BasicVar
{
public:

    // Administration
    IntS(int ival = 0);                                 // default and initialization constructor
    explicit IntS(const MagicVar &);                             // initialize with UTL_VOID, etc.
    IntS(const IntS &);                                 // copy constructor
    explicit IntS(const StringS &);                     // Expr constructor
    ~IntS();                                            // destructor

    // Unary operators

    IntS &operator ++ ();                            // pre increment
    IntS &operator -- ();                               // pre decrement
    const IntS operator ~ () const;                     // binary compliment
    const IntS operator - () const;                     // unary negate
    const IntS operator + () const;                     // unary plus

    // Arithmetic operators

    const IntS operator + (int) const;                  // addition
    const IntS operator + (const IntS &) const;         // addition
    const IntS operator - (int) const;                  // subtraction
    const IntS operator - (const IntS &) const;         // subtraction
    const IntS operator * (int) const;                // multiplication
    const IntS operator * (const IntS &) const;         // multiplication
    const IntS operator / (int) const;                // division
    const IntS operator / (const IntS &) const;         // division
    const IntS operator % (int) const;                  // modulo
    const IntS operator % (const IntS &) const;         // modulo
    // Bitwise operators

    const IntS operator << (int) const;                 // left shift
    const IntS operator << (const IntS &) const;        // left shift
    const IntS operator >> (int) const;                 // right shift
    const IntS operator >> (const IntS &) const;        // right shift
    const IntS operator & (int) const;                  // and
    const IntS operator & (const IntS &) const;         // and
    const IntS operator | (int) const;            // or
    const IntS operator | (const IntS &) const;         // or
    const IntS operator ^ (int) const;            // exclusive or
    const IntS operator ^ (const IntS &) const;         // exclusive or
    // Conditional operators

    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (int) const;                       // logical equal
    bool operator == (const IntS &) const;              // logical equal
    bool operator != (int) const;                       // logical not equal
    bool operator != (const IntS &) const;              // logical not equal
    bool operator < (int) const;                        // logical less than
    bool operator < (const IntS &) const;               // logical less than
    bool operator <= (int) const;                       // logical less than or equal
    bool operator <= (const IntS &) const;              // logical less than or equal
    bool operator > (int) const;                        // logical greater than
    bool operator > (const IntS &) const;               // logical greater than
    bool operator >= (int) const;                       // logical greater than or equal
    bool operator >= (const IntS &) const;              // logical greater than or equal
    // Assignment operators

    IntS &operator = (const MagicVar &);                // assign to UTL_VOID, etc.
    IntS &operator = (int);                             // equal
    IntS &operator = (const IntS &);                    // equal
    IntS &operator = (const StringS &);
    IntS &operator += (int);                            // plus equal
    IntS &operator += (const IntS &);                   // plus equal
    IntS &operator -= (int);                            // minus equal
    IntS &operator -= (const IntS &);                   // minus equal
    IntS &operator *= (int);                            // times equal
    IntS &operator *= (const IntS &);                   // times equal
    IntS &operator /= (int);                            // divide equal
    IntS &operator /= (const IntS &);                   // divide equal
    IntS &operator %= (int);                            // modulo equal
    IntS &operator %= (const IntS &);                   // modulo equal
    IntS &operator <<= (int);                           // left shift equal
    IntS &operator <<= (const IntS &);                  // left shift equal
    IntS &operator >>= (int);                           // right shift equal
    IntS &operator >>= (const IntS &);                  // right shift equal
    IntS &operator &= (int);                            // and equal
    IntS &operator &= (const IntS &);                   // and equal
    IntS &operator |= (int);                            // or equal
    IntS &operator |= (const IntS &);                   // or equal
    IntS &operator ^= (int);                            // exclusive or equal
    IntS &operator ^= (const IntS &);                   // exclusive or equal
    // Casting operators

    operator int () const;                              // get an int back
    operator const UnsignedS () const;                  // get an Unsigned back
    operator const FloatS () const;                     // get a Float back
    // Services
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // Bitwise operators

    // rotate number of bits left through wordsize bits
    const IntS RotateLeft(int bits, unsigned wordsize) const;
    // rotate number of bits right through wordsize bits
    const IntS RotateRight(int bits, unsigned wordsize) const;
    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_SCALAR_S;
protected:
    explicit IntS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// IntM class

class IntM : public BasicVar
{
public:
    // Administration

    IntM();
    IntM(int ival);                                     // initialization constructor
    explicit IntM(const MagicVar &);                             // initialize with UTL_VOID, etc.
    IntM(const IntS &);                                 // initialization constructor
    IntM(const IntM &);                                 // copy constructor
    explicit IntM(const StringS &);                     // Expr constructor
    ~IntM();                                            // destructor


    // Special operators
    IntSRef operator [] (SITE);                         // access to data on specified site
    const IntS operator [] (SITE) const;                      // safe access version for reading
    // Unary operators
    IntM &operator ++ ();                               // pre increment
    IntM &operator -- ();                               // pre decrement
    const IntM operator ~ () const;                     // binary compliment
    const IntM operator - () const;                     // unary negate
    const IntM operator + () const;                     // unary plus
    // Arithmetic operators

    const IntM operator + (int) const;                  // addition
    const IntM operator + (const IntS &) const;         // addition
    const IntM operator + (const IntM &) const;         // addition
    const IntM operator - (int) const;                  // subtraction
    const IntM operator - (const IntS &) const;         // subtraction
    const IntM operator - (const IntM &) const;         // subtraction
    const IntM operator * (int) const;                  // multiplication
    const IntM operator * (const IntS &) const;         // multiplication
    const IntM operator * (const IntM &) const;         // multiplication
    const IntM operator / (int) const;                // division
    const IntM operator / (const IntS &) const;       // division
    const IntM operator / (const IntM &) const;       // division
    const IntM operator % (int) const;                // modulo
    const IntM operator % (const IntS &) const;       // modulo
    const IntM operator % (const IntM &) const;         // modulo
    // Bitwise operators

    const IntM operator << (int) const;                 // left shift
    const IntM operator << (const IntS &) const;        // left shift
    const IntM operator << (const IntM &) const;        // left shift
    const IntM operator >> (int) const;                 // right shift
    const IntM operator >> (const IntS &) const;        // right shift
    const IntM operator >> (const IntM &) const;        // right shift
    const IntM operator & (int) const;                  // and
    const IntM operator & (const IntS &) const;         // and
    const IntM operator & (const IntM &) const;         // and
    const IntM operator | (int) const;                  // or
    const IntM operator | (const IntS &) const;         // or
    const IntM operator | (const IntM &) const;         // or
    const IntM operator ^ (int) const;                  // exclusive or
    const IntM operator ^ (const IntS &) const;         // exclusive or
    const IntM operator ^ (const IntM &) const;         // exclusive or
    // Conditional operators

    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (int) const;                       // logical equal
    bool operator == (const IntS &) const;              // logical equal
    bool operator == (const IntM &) const;              // logical equal
    bool operator != (int) const;                       // logical not equal
    bool operator != (const IntS &) const;              // logical not equal
    bool operator != (const IntM &) const;              // logical not equal
    bool operator < (int) const;                        // logical less than
    bool operator < (const IntS &) const;               // logical less than
    bool operator < (const IntM &) const;               // logical less than
    bool operator <= (int) const;                       // logical less than or equal
    bool operator <= (const IntS &) const;              // logical less than or equal
    bool operator <= (const IntM &) const;              // logical less than or equal
    bool operator > (int) const;                        // logical greater than
    bool operator > (const IntS &) const;               // logical greater than
    bool operator > (const IntM &) const;               // logical greater than
    bool operator >= (int) const;                       // logical greater than or equal
    bool operator >= (const IntS &) const;              // logical greater than or equal
    bool operator >= (const IntM &) const;              // logical greater than or equal
    // Assignment operators

    IntM &operator = (const MagicVar &);                // assign to UTL_VOID, etc.
    IntM &operator = (int);                             // equal
    IntM &operator = (const IntS &);                    // equal
    IntM &operator = (const IntM &);                    // equal
    IntM &operator = (const StringS &);
    IntM &operator += (int);                            // plus equal
    IntM &operator += (const IntS &);                   // plus equal
    IntM &operator += (const IntM &);                   // plus equal
    IntM &operator -= (int);                            // minus equal
    IntM &operator -= (const IntS &);                   // minus equal
    IntM &operator -= (const IntM &);                   // minus equal
    IntM &operator *= (int);                            // times equal
    IntM &operator *= (const IntS &);                   // times equal
    IntM &operator *= (const IntM &);                   // times equal
    IntM &operator /= (int);                            // divide equal
    IntM &operator /= (const IntS &);                   // divide equal
    IntM &operator /= (const IntM &);                   // divide equal
    IntM &operator %= (int);                            // modulo equal
    IntM &operator %= (const IntS &);                   // modulo equal
    IntM &operator %= (const IntM &);                   // modulo equal
    IntM &operator <<= (int);                           // left shift equal
    IntM &operator <<= (const IntS &);                  // left shift equal
    IntM &operator <<= (const IntM &);                  // left shift equal
    IntM &operator >>= (int);                           // right shift equal
    IntM &operator >>= (const IntS &);                  // right shift equal
    IntM &operator >>= (const IntM &);                  // right shift equal
    IntM &operator &= (int);                            // and equal
    IntM &operator &= (const IntS &);                   // and equal
    IntM &operator &= (const IntM &);                   // and equal
    IntM &operator |= (int);                            // or equal
    IntM &operator |= (const IntS &);                   // or equal
    IntM &operator |= (const IntM &);                   // or equal
    IntM &operator ^= (int);                            // exclusive or equal
    IntM &operator ^= (const IntS &);                   // exclusive or equal
    IntM &operator ^= (const IntM &);                   // exclusive or equal
    // Casting operators

    operator const UnsignedM () const;                  // get an Unsigned back
    operator const FloatM () const;                     // get a Float back
    // Services
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S

    // rotate number of bits left through wordsize bits
    const IntM RotateLeft(int bits, unsigned wordsize) const;
    // rotate number of bits right through wordsize bits
    const IntM RotateRight(int bits, unsigned wordsize) const;
    // Conditional operators

    // returns true if value in any site is equal to same
    // site on the specified variable.
    bool AnyEqual(const IntM &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    bool AllNotEqual(const IntM &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    bool AnyLess(const IntM &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    bool AnyLessOrEqual(const IntM &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    bool AnyGreater(const IntM &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    bool AnyGreaterOrEqual(const IntM &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    const BoolM Equal(const IntM &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    const BoolM NotEqual(const IntM &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    const BoolM Less(const IntM &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    const BoolM LessOrEqual(const IntM &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    const BoolM Greater(const IntM &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    const BoolM GreaterOrEqual(const IntM &) const;


    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const IntM &);
    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_SCALAR_M;
protected:
    explicit IntM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};



// ***************************************************************************** 
// RWIntS1DIter class - Read / Write data iterator class for IntS1D class.

class IntS1D;                                           // forward reference


class RWIntS1DIter : public RWIterBase<int>
{
public:
    RWIntS1DIter() : RWIterBase<int>() {}
    RWIntS1DIter(const RWIntS1DIter & ot) : RWIterBase<int>(ot) {}
    // Assignment operators
    SV_ITER_INHERIT_ASSIGN(RWIntS1DIter, RWIterBase<int>);
    RWIntS1DIter &operator = (IntS1D &);                // iterator for read / write
};

// ***************************************************************************** 
// RIntS1DIter class - Read only data iterator class for IntS1D class.

class RIntS1DIter : public RIterBase<int>
{
public:
    RIntS1DIter() : RIterBase<int>() {}
    RIntS1DIter(const RIntS1DIter & ot) : RIterBase<int>(ot) {}
    RIntS1DIter(const RWIntS1DIter & ot) : RIterBase<int>(ot) {}
    // Assignment operators
    SV_ITER_INHERIT_ASSIGN(RIntS1DIter, RIterBase<int>);
    RIntS1DIter &operator = (const IntS1D &);           // iterator for read
};

// ***************************************************************************** 
// IntS1D class

class IntS1D : public BasicVar
{
public:
    // Administration
    explicit IntS1D(int size = 0);                      // default and initialization constructor, size only
    explicit IntS1D(int size, int ival);                // initialization constructor, size and default
    explicit IntS1D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    IntS1D(const IntS1D &);                             // copy constructor
    explicit IntS1D(const StringS &);                   // Expr constructor
    template<size_t DIM>
    IntS1D(const int (&arr)[DIM]);                      // Static C array constructor
    ~IntS1D();                                          // destructor
    // Special operators
    int &operator [] (int);                             // read or write a location
    int operator [] (int) const;                  // read a location
    // Unary operators
    IntS1D &operator ++ ();                             // pre increment
    IntS1D &operator -- ();                             // pre decrement
    const IntS1D operator ~ () const;                   // binary compliment
    const IntS1D operator - () const;                   // unary negate
    const IntS1D operator + () const;                   // unary plus
    // Arithmetic operators
    const IntS1D operator + (int) const;                // addition
    const IntS1D operator + (const IntS1D &) const;     // addition
    const IntS1D operator - (int) const;                // subtraction
    const IntS1D operator - (const IntS1D &) const;     // subtraction
    const IntS1D operator * (int) const;                // multiplication
    const IntS1D operator * (const IntS1D &) const;     // multiplication
    const IntS1D operator / (int) const;                // division
    const IntS1D operator / (const IntS1D &) const;     // division
    const IntS1D operator % (int) const;                // modulo
    const IntS1D operator % (const IntS1D &) const;     // modulo
    // Bitwise operators
    const IntS1D operator << (int) const;               // left shift
    const IntS1D operator << (const IntS1D &) const;    // left shift
    const IntS1D operator >> (int) const;               // right shift
    const IntS1D operator >> (const IntS1D &) const;    // right shift
    const IntS1D operator & (int) const;                // and
    const IntS1D operator & (const IntS1D &) const;     // and
    const IntS1D operator | (int) const;                // or
    const IntS1D operator | (const IntS1D &) const;     // or
    const IntS1D operator ^ (int) const;                // exclusive or
    const IntS1D operator ^ (const IntS1D &) const;     // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (int) const;                       // logical equal
    bool operator == (const IntS1D &) const;            // logical equal
    bool operator != (int) const;                       // logical not equal
    bool operator != (const IntS1D &) const;            // logical not equal
    bool operator < (int) const;                        // logical less than
    bool operator < (const IntS1D &) const;             // logical less than
    bool operator <= (int) const;                       // logical less than or equal
    bool operator <= (const IntS1D &) const;            // logical less than or equal
    bool operator > (int) const;                        // logical greater than
    bool operator > (const IntS1D &) const;             // logical greater than
    bool operator >= (int) const;                       // logical greater than or equal
    bool operator >= (const IntS1D &) const;            // logical greater than or equal
    // Assignment operators
    IntS1D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    IntS1D &operator = (int);                           // equal
    IntS1D &operator = (const IntS1D &);                // equal
    IntS1D &operator = (const StringS &);
    template<size_t DIM>
    IntS1D &operator = (const int (&arr)[DIM]);         // Static C array constructor
    IntS1D &operator += (int);                          // plus equal
    IntS1D &operator += (const IntS1D &);               // plus equal
    IntS1D &operator -= (int);                          // minus equal
    IntS1D &operator -= (const IntS1D &);               // minus equal
    IntS1D &operator *= (int);                          // times equal
    IntS1D &operator *= (const IntS1D &);               // times equal
    IntS1D &operator /= (int);                          // divide equal
    IntS1D &operator /= (const IntS1D &);               // divide equal
    IntS1D &operator %= (int);                          // modulo equal
    IntS1D &operator %= (const IntS1D &);               // modulo equal
    IntS1D &operator <<= (int);                         // left shift equal
    IntS1D &operator <<= (const IntS1D &);              // left shift equal
    IntS1D &operator >>= (int);                         // right shift equal
    IntS1D &operator >>= (const IntS1D &);              // right shift equal
    IntS1D &operator &= (int);                          // and equal
    IntS1D &operator &= (const IntS1D &);               // and equal
    IntS1D &operator |= (int);                          // or equal
    IntS1D &operator |= (const IntS1D &);               // or equal
    IntS1D &operator ^= (int);                          // exclusive or equal
    IntS1D &operator ^= (const IntS1D &);               // exclusive or equal
    // Casting operators
    operator const UnsignedS1D () const;                // get an Unsigned array back
    operator const FloatS1D () const;                   // get a Float array back
    // Services
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    IntS1D Slice(int start, int end) const;             // readable version
    IntS1DRef Slice(int start, int end);                // read - write version
    // get the size of the array
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWIntS1DIter Begin();                         // read / write version
    const RIntS1DIter Begin() const;                    // read only version
    // Get an instance of a reverse iterator for this array
    const RWIntS1DIter RBegin();                        // read / write version
    const RIntS1DIter RBegin() const;                   // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(int) const;
    bool AnyEqual(const IntS1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(int) const;
    bool AllNotEqual(const IntS1D &) const;
    // returns true if value is less in any element.
    bool AnyLess(int) const;
    bool AnyLess(const IntS1D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(int) const;
    bool AnyLessOrEqual(const IntS1D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(int) const;
    bool AnyGreater(const IntS1D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(int) const;
    bool AnyGreaterOrEqual(const IntS1D &) const;
    // returns array of bool representing the test 
    // for equal per index
    const BoolS1D Equal(int) const;
    const BoolS1D Equal(const IntS1D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    const BoolS1D NotEqual(int) const;
    const BoolS1D NotEqual(const IntS1D &) const;
    // returns array of bool representing the test 
    // for less than per index
    const BoolS1D Less(int) const;
    const BoolS1D Less(const IntS1D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    const BoolS1D LessOrEqual(int) const;
    const BoolS1D LessOrEqual(const IntS1D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    const BoolS1D Greater(int) const;
    const BoolS1D Greater(const IntS1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    const BoolS1D GreaterOrEqual(int) const;
    const BoolS1D GreaterOrEqual(const IntS1D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    void GetPointers(int *& start, int *& end);
    void GetPointers(const int *& start, const int *& end) const;

    friend class RWIntS1DIter;
    friend class RIntS1DIter;
    friend class IntM1D;
    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_ARRAY_S1D;
protected:
    void CResize(size_t, const int *);
    explicit IntS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// IntM1D class


class IntM1D : public BasicVar
{
public:
    // Administration
    explicit IntM1D(int size = 0);                      // default and initialization constructor, size only
    explicit IntM1D(int size, int ival);                // initialization constructor, size and default
    explicit IntM1D(int size, const IntM &);            // initialization constructor, size and default
    IntM1D(const IntS1D &);                             // initialization constructor from S1D
    explicit IntM1D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    IntM1D(const IntM1D &);                             // copy constructor
    template<size_t DIM>
    IntM1D(const int (&arr)[DIM]);                      // Static C array constructor
    ~IntM1D();                                          // destructor
    explicit IntM1D(const StringS &);                   // Expr constructor

    // Special operators
    const IntM operator [] (int) const;                       // read a location
    IntS1DRef operator [] (SITE);                      // access to data on specified site
    const IntS1D operator [] (SITE) const;                    // safe access version for reading

    // Unary operators
    IntM1D &operator ++ ();                             // pre increment
    IntM1D &operator -- ();                             // pre decrement
    const IntM1D operator ~ () const;                   // binary compliment
    const IntM1D operator - () const;                   // unary negate
    const IntM1D operator + () const;                   // unary plus
    // Arithmitic operators
    const IntM1D operator + (int) const;                // addition
    const IntM1D operator + (const IntM &) const;       // addition
    const IntM1D operator + (const IntS1D &) const;     // addition
    const IntM1D operator + (const IntM1D &) const;     // addition
    const IntM1D operator - (int) const;                // subtraction
    const IntM1D operator - (const IntM &) const;       // subtraction
    const IntM1D operator - (const IntS1D &) const;     // subtraction
    const IntM1D operator - (const IntM1D &) const;     // subtraction
    const IntM1D operator * (int) const;                // multiplication
    const IntM1D operator * (const IntM &) const;       // multiplication
    const IntM1D operator * (const IntS1D &) const;     // multiplication
    const IntM1D operator * (const IntM1D &) const;     // multiplication
    const IntM1D operator / (int) const;                // division
    const IntM1D operator / (const IntM &) const;       // division
    const IntM1D operator / (const IntS1D &) const;     // division
    const IntM1D operator / (const IntM1D &) const;     // division
    const IntM1D operator % (int) const;                // modulo
    const IntM1D operator % (const IntM &) const;       // modulo
    const IntM1D operator % (const IntS1D &) const;     // modulo
    const IntM1D operator % (const IntM1D &) const;     // modulo
    // Bitwise operators
    const IntM1D operator << (int) const;               // left shift
    const IntM1D operator << (const IntM &) const;      // left shift
    const IntM1D operator << (const IntS1D &) const;    // left shift
    const IntM1D operator << (const IntM1D &) const;    // left shift
    const IntM1D operator >> (int) const;               // right shift
    const IntM1D operator >> (const IntM &) const;      // right shift
    const IntM1D operator >> (const IntS1D &) const;    // right shift
    const IntM1D operator >> (const IntM1D &) const;    // right shift
    const IntM1D operator & (int) const;                // and
    const IntM1D operator & (const IntM &) const;       // and
    const IntM1D operator & (const IntS1D &) const;     // and
    const IntM1D operator & (const IntM1D &) const;     // and
    const IntM1D operator | (int) const;                // or
    const IntM1D operator | (const IntM &) const;       // or
    const IntM1D operator | (const IntS1D &) const;     // or
    const IntM1D operator | (const IntM1D &) const;     // or
    const IntM1D operator ^ (int) const;                // exclusive or
    const IntM1D operator ^ (const IntM &) const;       // exclusive or
    const IntM1D operator ^ (const IntS1D &) const;     // exclusive or
    const IntM1D operator ^ (const IntM1D &) const;     // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (int) const;                       // logical equal
    bool operator == (const IntM &) const;              // logical equal
    bool operator == (const IntS1D &) const;            // logical equal
    bool operator == (const IntM1D &) const;            // logical equal
    bool operator != (int) const;                       // logical not equal
    bool operator != (const IntM &) const;              // logical not equal
    bool operator != (const IntS1D &) const;            // logical not equal
    bool operator != (const IntM1D &) const;            // logical not equal
    bool operator < (int) const;                        // logical less than
    bool operator < (const IntM &) const;               // logical less than
    bool operator < (const IntS1D &) const;             // logical less than
    bool operator < (const IntM1D &) const;             // logical less than
    bool operator <= (int) const;                       // logical less than or equal
    bool operator <= (const IntM &) const;              // logical less than or equal
    bool operator <= (const IntS1D &) const;            // logical less than or equal
    bool operator <= (const IntM1D &) const;            // logical less than or equal
    bool operator > (int) const;                        // logical greater than
    bool operator > (const IntM &) const;               // logical greater than
    bool operator > (const IntS1D &) const;             // logical greater than
    bool operator > (const IntM1D &) const;             // logical greater than
    bool operator >= (int) const;                       // logical greater than or equal
    bool operator >= (const IntM &) const;              // logical greater than or equal
    bool operator >= (const IntS1D &) const;            // logical greater than or equal
    bool operator >= (const IntM1D &) const;            // logical greater than or equal
    // Assignment operators
    IntM1D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    IntM1D &operator = (int);                           // equal
    IntM1D &operator = (const IntM &);                  // equal
    IntM1D &operator = (const IntS1D &);                // equal
    IntM1D &operator = (const IntM1D &);                // equal
    IntM1D &operator = (const StringS &);
    template<size_t DIM>
    IntM1D &operator = (const int (&arr)[DIM]);         // Static C array constructor
    IntM1D &operator += (int);                          // plus equal
    IntM1D &operator += (const IntM &);                 // plus equal
    IntM1D &operator += (const IntS1D &);               // plus equal
    IntM1D &operator += (const IntM1D &);               // plus equal
    IntM1D &operator -= (int);                          // minus equal
    IntM1D &operator -= (const IntM &);                 // minus equal
    IntM1D &operator -= (const IntS1D &);               // minus equal
    IntM1D &operator -= (const IntM1D &);               // minus equal
    IntM1D &operator *= (int);                          // times equal
    IntM1D &operator *= (const IntM &);                 // times equal
    IntM1D &operator *= (const IntS1D &);               // times equal
    IntM1D &operator *= (const IntM1D &);               // times equal
    IntM1D &operator /= (int);                          // divide equal
    IntM1D &operator /= (const IntM &);                 // divide equal
    IntM1D &operator /= (const IntS1D &);               // divide equal
    IntM1D &operator /= (const IntM1D &);               // divide equal
    IntM1D &operator %= (int);                          // modulo equal
    IntM1D &operator %= (const IntM &);                 // modulo equal
    IntM1D &operator %= (const IntS1D &);               // modulo equal
    IntM1D &operator %= (const IntM1D &);               // modulo equal
    IntM1D &operator <<= (int);                         // left shift equal
    IntM1D &operator <<= (const IntM &);                // left shift equal
    IntM1D &operator <<= (const IntS1D &);              // left shift equal
    IntM1D &operator <<= (const IntM1D &);              // left shift equal
    IntM1D &operator >>= (int);                         // right shift equal
    IntM1D &operator >>= (const IntM &);                // right shift equal
    IntM1D &operator >>= (const IntS1D &);              // right shift equal
    IntM1D &operator >>= (const IntM1D &);              // right shift equal
    IntM1D &operator &= (int);                          // and equal
    IntM1D &operator &= (const IntM &);                 // and equal
    IntM1D &operator &= (const IntS1D &);               // and equal
    IntM1D &operator &= (const IntM1D &);               // and equal
    IntM1D &operator |= (int);                          // or equal
    IntM1D &operator |= (const IntM &);                 // or equal
    IntM1D &operator |= (const IntS1D &);               // or equal
    IntM1D &operator |= (const IntM1D &);               // or equal
    IntM1D &operator ^= (int);                          // exclusive or equal
    IntM1D &operator ^= (const IntM &);                 // exclusive or equal
    IntM1D &operator ^= (const IntS1D &);               // exclusive or equal
    IntM1D &operator ^= (const IntM1D &);               // exclusive or equal
    // Casting operators
    operator const UnsignedM1D () const;                // get an Unsigned back
    operator const FloatM1D () const;                   // get a Float back
    // Services
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    IntM1D Slice(int start, int end) const;
    IntM1D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    IntM1DRef Slice(int start, int end);
    IntM1DRef Slice(const IntM & start, const IntM & end);
    // get the size of the array
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const int val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, const IntM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index, const IntM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(int) const;
    bool AnyEqual(const IntM &) const;
    bool AnyEqual(const IntS1D &) const;
    bool AnyEqual(const IntM1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(int) const;
    bool AllNotEqual(const IntM &) const;
    bool AllNotEqual(const IntS1D &) const;
    bool AllNotEqual(const IntM1D &) const;
    // returns true if value is less in any element.
    bool AnyLess(int) const;
    bool AnyLess(const IntM &) const;
    bool AnyLess(const IntS1D &) const;
    bool AnyLess(const IntM1D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(int) const;
    bool AnyLessOrEqual(const IntM &) const;
    bool AnyLessOrEqual(const IntS1D &) const;
    bool AnyLessOrEqual(const IntM1D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(int) const;
    bool AnyGreater(const IntM &) const;
    bool AnyGreater(const IntS1D &) const;
    bool AnyGreater(const IntM1D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(int) const;
    bool AnyGreaterOrEqual(const IntM &) const;
    bool AnyGreaterOrEqual(const IntS1D &) const;
    bool AnyGreaterOrEqual(const IntM1D &) const;

    // returns array of bool representing the test 
    // for equal
    const BoolM1D Equal(int) const;
    const BoolM1D Equal(const IntM &) const;
    const BoolM1D Equal(const IntS1D &) const;
    const BoolM1D Equal(const IntM1D &) const;
    // returns array of bool representing the test 
    // for not equal
    const BoolM1D NotEqual(int) const;
    const BoolM1D NotEqual(const IntM &) const;
    const BoolM1D NotEqual(const IntS1D &) const;
    const BoolM1D NotEqual(const IntM1D &) const;
    // returns array of bool representing the test 
    // for less than
    const BoolM1D Less(int) const;
    const BoolM1D Less(const IntM &) const;
    const BoolM1D Less(const IntS1D &) const;
    const BoolM1D Less(const IntM1D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    const BoolM1D LessOrEqual(int) const;
    const BoolM1D LessOrEqual(const IntM &) const;
    const BoolM1D LessOrEqual(const IntS1D &) const;
    const BoolM1D LessOrEqual(const IntM1D &) const;
    // returns array of bool representing the test 
    // for greater than
    const BoolM1D Greater(int) const;
    const BoolM1D Greater(const IntM &) const;
    const BoolM1D Greater(const IntS1D &) const;
    const BoolM1D Greater(const IntM1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    const BoolM1D GreaterOrEqual(int) const;
    const BoolM1D GreaterOrEqual(const IntM &) const;
    const BoolM1D GreaterOrEqual(const IntS1D &) const;
    const BoolM1D GreaterOrEqual(const IntM1D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const IntM1D &);

    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_ARRAY_M1D;
protected:
    void CResize(size_t, const int *);
    explicit IntM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// RWIntS2DIter class - Read / Write data iterator class for IntS2D class.

class IntS2D;                                           // forward reference


class RWIntS2DIter
{
public:
    RWIntS2DIter();
    RWIntS2DIter(const RWIntS2DIter &);
    ~RWIntS2DIter();
    // Traversal operators
    RWIntS2DIter &operator ++ ();
    RWIntS2DIter &operator += (int);
    RWIntS2DIter &operator -- ();
    RWIntS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWIntS2DIter &) const;
    bool operator != (const RWIntS2DIter &) const;
    // Assignment operators
    RWIntS2DIter &operator = (const RWIntS2DIter &);    // copy another iterator
    RWIntS2DIter &operator = (IntS2D &);                // iterator for read / write
    // Dref operator
    IntS1DRef operator * ();                              // access for read / write
    const IntS1D &operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RIntS2DIter class - Read only data iterator class for IntS2D class.

class RIntS2DIter
{
public:
    RIntS2DIter();
    RIntS2DIter(const RIntS2DIter &);
    RIntS2DIter(const RWIntS2DIter &);
    ~RIntS2DIter();
    // Traversal operators
    RIntS2DIter &operator ++ ();
    RIntS2DIter &operator += (int);
    RIntS2DIter &operator -- ();
    RIntS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RIntS2DIter &) const;
    bool operator != (const RIntS2DIter &) const;
    // Assignment operators
    RIntS2DIter &operator = (const RIntS2DIter &);      // copy another iterator
    RIntS2DIter &operator = (const RWIntS2DIter &);     // copy RW iterator
    RIntS2DIter &operator = (const IntS2D &);           // iterator for read / write
    // Dref operator
    const IntS1D &operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// IntS2D class

class IntS2D : public BasicVar
{
public:
    // Administration
    explicit IntS2D(int dim2 = 0, int dim1 = 0);        // default and initialization constructor, size only
    explicit IntS2D(int dim2, int dim1, int val);       // initialization constructor, size and default
    explicit IntS2D(const StringS &);                   // Expr constructor
    explicit IntS2D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    IntS2D(const IntS2D &);                             // copy constructor
    template<size_t DIM1,size_t DIM2>
    IntS2D(const int (&arr)[DIM1][DIM2]);               // Static C array constructor
    ~IntS2D();                                          // destructor
    // Special operators
    IntS1DRef operator [] (int);                        // read or write a location
    const IntS1D operator [] (int) const;                     // read a location
    // Unary operators
    IntS2D &operator ++ ();                             // pre increment
    IntS2D &operator -- ();                             // pre decrement
    const IntS2D operator ~ () const;                   // binary compliment
    const IntS2D operator - () const;                   // unary negate
    const IntS2D operator + () const;                   // unary plus
    // Arithmetic operators
    const IntS2D operator + (int) const;                // addition
    const IntS2D operator + (const IntS2D &) const;     // addition
    const IntS2D operator - (int) const;                // subtraction
    const IntS2D operator - (const IntS2D &) const;     // subtraction
    const IntS2D operator * (int) const;                // multiplication
    const IntS2D operator * (const IntS2D &) const;     // multiplication
    const IntS2D operator / (int) const;                // division
    const IntS2D operator / (const IntS2D &) const;     // division
    const IntS2D operator % (int) const;                // modulo
    const IntS2D operator % (const IntS2D &) const;     // modulo
    // Bitwise operators
    const IntS2D operator << (int) const;               // left shift
    const IntS2D operator << (const IntS2D &) const;    // left shift
    const IntS2D operator >> (int) const;               // right shift
    const IntS2D operator >> (const IntS2D &) const;    // right shift
    const IntS2D operator & (int) const;                // and
    const IntS2D operator & (const IntS2D &) const;     // and
    const IntS2D operator | (int) const;                // or
    const IntS2D operator | (const IntS2D &) const;     // or
    const IntS2D operator ^ (int) const;                // exclusive or
    const IntS2D operator ^ (const IntS2D &) const;     // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (int) const;                       // logical equal
    bool operator == (const IntS2D &) const;            // logical equal
    bool operator != (int) const;                       // logical not equal
    bool operator != (const IntS2D &) const;            // logical not equal
    bool operator < (int) const;                        // logical less than
    bool operator < (const IntS2D &) const;             // logical less than
    bool operator <= (int) const;                       // logical less than or equal
    bool operator <= (const IntS2D &) const;            // logical less than or equal
    bool operator > (int) const;                        // logical greater than
    bool operator > (const IntS2D &) const;             // logical greater than
    bool operator >= (int) const;                       // logical greater than or equal
    bool operator >= (const IntS2D &) const;            // logical greater than or equal
    // Assignment operators
    IntS2D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    IntS2D &operator = (int);                           // equal
    IntS2D &operator = (const IntS2D &);                // equal
    IntS2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    IntS2D &operator = (const int (&arr)[DIM1][DIM2]);  // Static C array constructor
    IntS2D &operator += (int);                          // plus equal
    IntS2D &operator += (const IntS2D &);               // plus equal
    IntS2D &operator -= (int);                          // minus equal
    IntS2D &operator -= (const IntS2D &);               // minus equal
    IntS2D &operator *= (int);                          // times equal
    IntS2D &operator *= (const IntS2D &);               // times equal
    IntS2D &operator /= (int);                          // divide equal
    IntS2D &operator /= (const IntS2D &);               // divide equal
    IntS2D &operator %= (int);                          // modulo equal
    IntS2D &operator %= (const IntS2D &);               // modulo equal
    IntS2D &operator <<= (int);                         // left shift equal
    IntS2D &operator <<= (const IntS2D &);              // left shift equal
    IntS2D &operator >>= (int);                         // right shift equal
    IntS2D &operator >>= (const IntS2D &);              // right shift equal
    IntS2D &operator &= (int);                          // and equal
    IntS2D &operator &= (const IntS2D &);               // and equal
    IntS2D &operator |= (int);                          // or equal
    IntS2D &operator |= (const IntS2D &);               // or equal
    IntS2D &operator ^= (int);                          // exclusive or equal
    IntS2D &operator ^= (const IntS2D &);               // exclusive or equal
    // Casting operators
    operator const UnsignedS2D() const;                 // get an Unsigned array back
    operator const FloatS2D() const;                    // get a Float array back
    // Services
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    IntS2D Slice(int start, int end) const;             // readable version
    IntS2DRef Slice(int start, int end);                // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWIntS2DIter Begin();                         // read / write version
    const RIntS2DIter Begin() const;                    // read only version
    // Get an instance of a reverse iterator for this array
    const RWIntS2DIter RBegin();                        // read / write version
    const RIntS2DIter RBegin() const;                   // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(int) const;
    bool AnyEqual(const IntS2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(int) const;
    bool AllNotEqual(const IntS2D &) const;
    // returns true if value is less in any element.
    bool AnyLess(int) const;
    bool AnyLess(const IntS2D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(int) const;
    bool AnyLessOrEqual(const IntS2D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(int) const;
    bool AnyGreater(const IntS2D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(int) const;
    bool AnyGreaterOrEqual(const IntS2D &) const;
    // returns array of bool representing the test 
    // for equal per index
    const BoolS2D Equal(int) const;
    const BoolS2D Equal(const IntS2D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    const BoolS2D NotEqual(int) const;
    const BoolS2D NotEqual(const IntS2D &) const;
    // returns array of bool representing the test 
    // for less than per index
    const BoolS2D Less(int) const;
    const BoolS2D Less(const IntS2D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    const BoolS2D LessOrEqual(int) const;
    const BoolS2D LessOrEqual(const IntS2D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    const BoolS2D Greater(int) const;
    const BoolS2D Greater(const IntS2D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    const BoolS2D GreaterOrEqual(int) const;
    const BoolS2D GreaterOrEqual(const IntS2D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    void GetPointers(int *& start, int *& end);
    void GetPointers(const int *& start, const int *& end) const;

    friend class RWIntS2DIter;
    friend class RIntS2DIter;
    friend class IntM2D;
    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_ARRAY_S2D;
protected:
    void CResize(size_t, size_t, const int *);
    explicit IntS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// IntM2D class


class IntM2D : public BasicVar
{
public:
    // Administration
    explicit IntM2D(int dim2 = 0, int dim1 = 0);        // default and initialization constructor, size only
    explicit IntM2D(int dim2, int dim1, int ival);      // initialization constructor, size and default
    explicit IntM2D(int dim2, int dim1, const IntM &);  // initialization constructor, size and default
    explicit IntM2D(const StringS &);                   // Expr constructor
    IntM2D(const IntS2D &);                             // initialization constructor from S2D
    explicit IntM2D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    IntM2D(const IntM2D &);                             // copy constructor
    IntM2D(const IntM1D &);                             // construct from M1D
    template<size_t DIM1,size_t DIM2>
    IntM2D(const int (&arr)[DIM1][DIM2]);               // Static C array constructor
    ~IntM2D();                                          // destructor

    // Special operators
//    IntM1D &operator [] (int);            // read/write a location
    const IntM1D operator [] (int) const;                     // read a location
    IntS2DRef operator [] (SITE);                       // access to data on specified site
    const IntS2D operator [] (SITE) const;                    // safe access version for reading

    // Unary operators
    IntM2D &operator ++ ();                             // pre increment
    IntM2D &operator -- ();                             // pre decrement
    const IntM2D operator ~ () const;                   // binary compliment
    const IntM2D operator - () const;                   // unary negate
    const IntM2D operator + () const;                   // unary plus
    // Arithmetic operators
    const IntM2D operator + (int) const;                // addition
    const IntM2D operator + (const IntM &) const;       // addition
    const IntM2D operator + (const IntS2D &) const;     // addition
    const IntM2D operator + (const IntM2D &) const;     // addition
    const IntM2D operator - (int) const;                // subtraction
    const IntM2D operator - (const IntM &) const;       // subtraction
    const IntM2D operator - (const IntS2D &) const;     // subtraction
    const IntM2D operator - (const IntM2D &) const;     // subtraction
    const IntM2D operator * (int) const;                // multiplication
    const IntM2D operator * (const IntM &) const;       // multiplication
    const IntM2D operator * (const IntS2D &) const;     // multiplication
    const IntM2D operator * (const IntM2D &) const;     // multiplication
    const IntM2D operator / (int) const;                // division
    const IntM2D operator / (const IntM &) const;       // division
    const IntM2D operator / (const IntS2D &) const;     // division
    const IntM2D operator / (const IntM2D &) const;     // division
    const IntM2D operator % (int) const;                // modulo
    const IntM2D operator % (const IntM &) const;       // modulo
    const IntM2D operator % (const IntS2D &) const;     // modulo
    const IntM2D operator % (const IntM2D &) const;     // modulo
    // Bitwise operators
    const IntM2D operator << (int) const;               // left shift
    const IntM2D operator << (const IntM &) const;      // left shift
    const IntM2D operator << (const IntS2D &) const;    // left shift
    const IntM2D operator << (const IntM2D &) const;    // left shift
    const IntM2D operator >> (int) const;               // right shift
    const IntM2D operator >> (const IntM &) const;      // right shift
    const IntM2D operator >> (const IntS2D &) const;    // right shift
    const IntM2D operator >> (const IntM2D &) const;    // right shift
    const IntM2D operator & (int) const;                // and
    const IntM2D operator & (const IntM &) const;       // and
    const IntM2D operator & (const IntS2D &) const;     // and
    const IntM2D operator & (const IntM2D &) const;     // and
    const IntM2D operator | (int) const;                // or
    const IntM2D operator | (const IntM &) const;       // or
    const IntM2D operator | (const IntS2D &) const;     // or
    const IntM2D operator | (const IntM2D &) const;     // or
    const IntM2D operator ^ (int) const;                // exclusive or
    const IntM2D operator ^ (const IntM &) const;       // exclusive or
    const IntM2D operator ^ (const IntS2D &) const;     // exclusive or
    const IntM2D operator ^ (const IntM2D &) const;     // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (int) const;                       // logical equal
    bool operator == (const IntM &) const;              // logical equal
    bool operator == (const IntS2D &) const;            // logical equal
    bool operator == (const IntM2D &) const;            // logical equal
    bool operator != (int) const;                       // logical not equal
    bool operator != (const IntM &) const;              // logical not equal
    bool operator != (const IntS2D &) const;            // logical not equal
    bool operator != (const IntM2D &) const;            // logical not equal
    bool operator < (int) const;                        // logical less than
    bool operator < (const IntM &) const;               // logical less than
    bool operator < (const IntS2D &) const;             // logical less than
    bool operator < (const IntM2D &) const;             // logical less than
    bool operator <= (int) const;                       // logical less than or equal
    bool operator <= (const IntM &) const;              // logical less than or equal
    bool operator <= (const IntS2D &) const;            // logical less than or equal
    bool operator <= (const IntM2D &) const;            // logical less than or equal
    bool operator > (int) const;                        // logical greater than
    bool operator > (const IntM &) const;               // logical greater than
    bool operator > (const IntS2D &) const;             // logical greater than
    bool operator > (const IntM2D &) const;             // logical greater than
    bool operator >= (int) const;                       // logical greater than or equal
    bool operator >= (const IntM &) const;              // logical greater than or equal
    bool operator >= (const IntS2D &) const;            // logical greater than or equal
    bool operator >= (const IntM2D &) const;            // logical greater than or equal
    // Assignment operators
    IntM2D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    IntM2D &operator = (int);                           // equal
    IntM2D &operator = (const IntM &);                  // equal
    IntM2D &operator = (const IntS2D &);                // equal
    IntM2D &operator = (const IntM2D &);                // equal
    IntM2D &operator = (const IntM1D &);                // equal
    IntM2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    IntM2D &operator = (const int (&arr)[DIM1][DIM2]);  // Static C array constructor
    IntM2D &operator += (int);                          // plus equal
    IntM2D &operator += (const IntM &);                 // equal
    IntM2D &operator += (const IntS2D &);               // plus equal
    IntM2D &operator += (const IntM2D &);               // plus equal
    IntM2D &operator -= (int);                          // minus equal
    IntM2D &operator -= (const IntM &);                 // equal
    IntM2D &operator -= (const IntS2D &);               // minus equal
    IntM2D &operator -= (const IntM2D &);               // minus equal
    IntM2D &operator *= (int);                          // times equal
    IntM2D &operator *= (const IntM &);                 // equal
    IntM2D &operator *= (const IntS2D &);               // times equal
    IntM2D &operator *= (const IntM2D &);               // times equal
    IntM2D &operator /= (int);                          // divide equal
    IntM2D &operator /= (const IntM &);                 // equal
    IntM2D &operator /= (const IntS2D &);               // divide equal
    IntM2D &operator /= (const IntM2D &);               // divide equal
    IntM2D &operator %= (int);                          // modulo equal
    IntM2D &operator %= (const IntM &);                 // equal
    IntM2D &operator %= (const IntS2D &);               // modulo equal
    IntM2D &operator %= (const IntM2D &);               // modulo equal
    IntM2D &operator <<= (int);                         // left shift equal
    IntM2D &operator <<= (const IntM &);                // equal
    IntM2D &operator <<= (const IntS2D &);              // left shift equal
    IntM2D &operator <<= (const IntM2D &);              // left shift equal
    IntM2D &operator >>= (int);                         // right shift equal
    IntM2D &operator >>= (const IntM &);                // equal
    IntM2D &operator >>= (const IntS2D &);              // right shift equal
    IntM2D &operator >>= (const IntM2D &);              // right shift equal
    IntM2D &operator &= (int);                          // and equal
    IntM2D &operator &= (const IntM &);                 // equal
    IntM2D &operator &= (const IntS2D &);               // and equal
    IntM2D &operator &= (const IntM2D &);               // and equal
    IntM2D &operator |= (int);                          // or equal
    IntM2D &operator |= (const IntM &);                 // equal
    IntM2D &operator |= (const IntS2D &);               // or equal
    IntM2D &operator |= (const IntM2D &);               // or equal
    IntM2D &operator ^= (int);                          // exclusive or equal
    IntM2D &operator ^= (const IntM &);                 // equal
    IntM2D &operator ^= (const IntS2D &);               // exclusive or equal
    IntM2D &operator ^= (const IntM2D &);               // exclusive or equal
    // Casting operators
    operator const UnsignedM2D () const;                // get an Unsigned back
    operator const FloatM2D () const;                   // get a Float back
    // Services
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    IntM2D Slice(int start, int end) const;
    IntM2D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    IntM2DRef Slice(int start, int end);
    IntM2DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, int val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const IntM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index2, const IntM1D &val);
    void SetValue(int index2, int index1, const IntM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(int) const;
    bool AnyEqual(const IntM &) const;
    bool AnyEqual(const IntS2D &) const;
    bool AnyEqual(const IntM2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(int) const;
    bool AllNotEqual(const IntM &) const;
    bool AllNotEqual(const IntS2D &) const;
    bool AllNotEqual(const IntM2D &) const;
    // returns true if value is less in any element.
    bool AnyLess(int) const;
    bool AnyLess(const IntM &) const;
    bool AnyLess(const IntS2D &) const;
    bool AnyLess(const IntM2D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(int) const;
    bool AnyLessOrEqual(const IntM &) const;
    bool AnyLessOrEqual(const IntS2D &) const;
    bool AnyLessOrEqual(const IntM2D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(int) const;
    bool AnyGreater(const IntM &) const;
    bool AnyGreater(const IntS2D &) const;
    bool AnyGreater(const IntM2D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(int) const;
    bool AnyGreaterOrEqual(const IntM &) const;
    bool AnyGreaterOrEqual(const IntS2D &) const;
    bool AnyGreaterOrEqual(const IntM2D &) const;

    // returns array of bool representing the test 
    // for equal
    const BoolM2D Equal(int) const;
    const BoolM2D Equal(const IntM &) const;
    const BoolM2D Equal(const IntS2D &) const;
    const BoolM2D Equal(const IntM2D &) const;
    // returns array of bool representing the test 
    // for not equal
    const BoolM2D NotEqual(int) const;
    const BoolM2D NotEqual(const IntM &) const;
    const BoolM2D NotEqual(const IntS2D &) const;
    const BoolM2D NotEqual(const IntM2D &) const;
    // returns array of bool representing the test 
    // for less than
    const BoolM2D Less(int) const;
    const BoolM2D Less(const IntM &) const;
    const BoolM2D Less(const IntS2D &) const;
    const BoolM2D Less(const IntM2D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    const BoolM2D LessOrEqual(int) const;
    const BoolM2D LessOrEqual(const IntM &) const;
    const BoolM2D LessOrEqual(const IntS2D &) const;
    const BoolM2D LessOrEqual(const IntM2D &) const;
    // returns array of bool representing the test 
    // for greater than
    const BoolM2D Greater(int) const;
    const BoolM2D Greater(const IntM &) const;
    const BoolM2D Greater(const IntS2D &) const;
    const BoolM2D Greater(const IntM2D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    const BoolM2D GreaterOrEqual(int) const;
    const BoolM2D GreaterOrEqual(const IntM &) const;
    const BoolM2D GreaterOrEqual(const IntS2D &) const;
    const BoolM2D GreaterOrEqual(const IntM2D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const IntM2D &);

    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
protected:
    void CResize(size_t, size_t, const int *);
    explicit IntM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// RWIntS3DIter class - Read / Write data iterator class for IntS3D class.

class IntS3D;                                           // forward reference


class RWIntS3DIter
{
public:
    RWIntS3DIter();
    RWIntS3DIter(const RWIntS3DIter &);
    ~RWIntS3DIter();
    // Traversal operators
    RWIntS3DIter &operator ++ ();
    RWIntS3DIter &operator += (int);
    RWIntS3DIter &operator -- ();
    RWIntS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWIntS3DIter &) const;
    bool operator != (const RWIntS3DIter &) const;
    // Assignment operators
    RWIntS3DIter &operator = (const RWIntS3DIter &);    // copy another iterator
    RWIntS3DIter &operator = (IntS3D &);                // iterator for read / write
    // Dref operator
    IntS2DRef operator * ();                              // access for read / write
    const IntS2D &operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RIntS3DIter class - Read only data iterator class for IntS3D class.

class RIntS3DIter
{
public:
    RIntS3DIter();
    RIntS3DIter(const RIntS3DIter &);
    RIntS3DIter(const RWIntS3DIter &);
    ~RIntS3DIter();
    // Traversal operators
    RIntS3DIter &operator ++ ();
    RIntS3DIter &operator += (int);
    RIntS3DIter &operator -- ();
    RIntS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RIntS3DIter &) const;
    bool operator != (const RIntS3DIter &) const;
    // Assignment operators
    RIntS3DIter &operator = (const RIntS3DIter &);      // copy another iterator
    RIntS3DIter &operator = (const RWIntS3DIter &);     // copy RW iterator
    RIntS3DIter &operator = (const IntS3D &);           // iterator for read / write
    // Dref operator
    const IntS2D &operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// IntS3D class

class IntS3D : public BasicVar
{
public:
    // Administration
    explicit IntS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);        // default and initialization constructor, size only
    explicit IntS3D(int dim3, int dim2, int dim1, int val);       // initialization constructor, size and default
    explicit IntS3D(const StringS &);                   // Expr constructor
    explicit IntS3D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    IntS3D(const IntS3D &);                             // copy constructor
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    IntS3D(const int (&arr)[DIM1][DIM2][DIM3]);               // Static C array constructor
    ~IntS3D();                                          // destructor
    // Special operators
    IntS2DRef operator [] (int);                        // read or write a location
    const IntS2D operator [] (int) const;                     // read a location
    // Unary operators
    IntS3D &operator ++ ();                             // pre increment
    IntS3D &operator -- ();                             // pre decrement
    const IntS3D operator ~ () const;                   // binary compliment
    const IntS3D operator - () const;                   // unary negate
    const IntS3D operator + () const;                   // unary plus
    // Arithmetic operators
    const IntS3D operator + (int) const;                // addition
    const IntS3D operator + (const IntS3D &) const;     // addition
    const IntS3D operator - (int) const;                // subtraction
    const IntS3D operator - (const IntS3D &) const;     // subtraction
    const IntS3D operator * (int) const;                // multiplication
    const IntS3D operator * (const IntS3D &) const;     // multiplication
    const IntS3D operator / (int) const;                // division
    const IntS3D operator / (const IntS3D &) const;     // division
    const IntS3D operator % (int) const;                // modulo
    const IntS3D operator % (const IntS3D &) const;     // modulo
    // Bitwise operators
    const IntS3D operator << (int) const;               // left shift
    const IntS3D operator << (const IntS3D &) const;    // left shift
    const IntS3D operator >> (int) const;               // right shift
    const IntS3D operator >> (const IntS3D &) const;    // right shift
    const IntS3D operator & (int) const;                // and
    const IntS3D operator & (const IntS3D &) const;     // and
    const IntS3D operator | (int) const;                // or
    const IntS3D operator | (const IntS3D &) const;     // or
    const IntS3D operator ^ (int) const;                // exclusive or
    const IntS3D operator ^ (const IntS3D &) const;     // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (int) const;                       // logical equal
    bool operator == (const IntS3D &) const;            // logical equal
    bool operator != (int) const;                       // logical not equal
    bool operator != (const IntS3D &) const;            // logical not equal
    bool operator < (int) const;                        // logical less than
    bool operator < (const IntS3D &) const;             // logical less than
    bool operator <= (int) const;                       // logical less than or equal
    bool operator <= (const IntS3D &) const;            // logical less than or equal
    bool operator > (int) const;                        // logical greater than
    bool operator > (const IntS3D &) const;             // logical greater than
    bool operator >= (int) const;                       // logical greater than or equal
    bool operator >= (const IntS3D &) const;            // logical greater than or equal
    // Assignment operators
    IntS3D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    IntS3D &operator = (int);                           // equal
    IntS3D &operator = (const IntS3D &);                // equal
    IntS3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    IntS3D &operator = (const int (&arr)[DIM1][DIM2][DIM3]);  // Static C array constructor
    IntS3D &operator += (int);                          // plus equal
    IntS3D &operator += (const IntS3D &);               // plus equal
    IntS3D &operator -= (int);                          // minus equal
    IntS3D &operator -= (const IntS3D &);               // minus equal
    IntS3D &operator *= (int);                          // times equal
    IntS3D &operator *= (const IntS3D &);               // times equal
    IntS3D &operator /= (int);                          // divide equal
    IntS3D &operator /= (const IntS3D &);               // divide equal
    IntS3D &operator %= (int);                          // modulo equal
    IntS3D &operator %= (const IntS3D &);               // modulo equal
    IntS3D &operator <<= (int);                         // left shift equal
    IntS3D &operator <<= (const IntS3D &);              // left shift equal
    IntS3D &operator >>= (int);                         // right shift equal
    IntS3D &operator >>= (const IntS3D &);              // right shift equal
    IntS3D &operator &= (int);                          // and equal
    IntS3D &operator &= (const IntS3D &);               // and equal
    IntS3D &operator |= (int);                          // or equal
    IntS3D &operator |= (const IntS3D &);               // or equal
    IntS3D &operator ^= (int);                          // exclusive or equal
    IntS3D &operator ^= (const IntS3D &);               // exclusive or equal
    // Casting operators
    operator const UnsignedS3D() const;                 // get an Unsigned array back
    operator const FloatS3D() const;                    // get a Float array back
    // Services
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    IntS3D Slice(int start, int end) const;             // readable version
    IntS3DRef Slice(int start, int end);                // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWIntS3DIter Begin();                         // read / write version
    const RIntS3DIter Begin() const;                    // read only version
    // Get an instance of a reverse iterator for this array
    const RWIntS3DIter RBegin();                        // read / write version
    const RIntS3DIter RBegin() const;                   // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(int) const;
    bool AnyEqual(const IntS3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(int) const;
    bool AllNotEqual(const IntS3D &) const;
    // returns true if value is less in any element.
    bool AnyLess(int) const;
    bool AnyLess(const IntS3D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(int) const;
    bool AnyLessOrEqual(const IntS3D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(int) const;
    bool AnyGreater(const IntS3D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(int) const;
    bool AnyGreaterOrEqual(const IntS3D &) const;
    // returns array of bool representing the test 
    // for equal per index
    const BoolS3D Equal(int) const;
    const BoolS3D Equal(const IntS3D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    const BoolS3D NotEqual(int) const;
    const BoolS3D NotEqual(const IntS3D &) const;
    // returns array of bool representing the test 
    // for less than per index
    const BoolS3D Less(int) const;
    const BoolS3D Less(const IntS3D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    const BoolS3D LessOrEqual(int) const;
    const BoolS3D LessOrEqual(const IntS3D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    const BoolS3D Greater(int) const;
    const BoolS3D Greater(const IntS3D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    const BoolS3D GreaterOrEqual(int) const;
    const BoolS3D GreaterOrEqual(const IntS3D &) const;

    friend class RWIntS3DIter;
    friend class RIntS3DIter;
    friend class IntM3D;

    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_ARRAY_S3D;
protected:
    void CResize(size_t, size_t, size_t, const int *);
    explicit IntS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// IntM3D class


class IntM3D : public BasicVar
{
public:
    // Administration
    explicit IntM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);        // default and initialization constructor, size only
    explicit IntM3D(int dim3, int dim2, int dim1, int ival);      // initialization constructor, size and default
    explicit IntM3D(int dim3, int dim2, int dim1, const IntM &);  // initialization constructor, size and default
    explicit IntM3D(const StringS &);                   // Expr constructor
    IntM3D(const IntS3D &);                             // initialization constructor from S3D
    explicit IntM3D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    IntM3D(const IntM3D &);                             // copy constructor
    IntM3D(const IntM2D &);                             // construct from M2D
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    IntM3D(const int (&arr)[DIM1][DIM2][DIM3]);               // Static C array constructor
    ~IntM3D();                                          // destructor

    // Special operators
//    IntM2D &operator [] (int);            // read/write a location
    const IntM2D operator [] (int) const;                     // read a location
    IntS3DRef operator [] (SITE);                       // access to data on specified site
    const IntS3D operator [] (SITE) const;                    // safe access version for reading

    // Unary operators
    IntM3D &operator ++ ();                             // pre increment
    IntM3D &operator -- ();                             // pre decrement
    const IntM3D operator ~ () const;                   // binary compliment
    const IntM3D operator - () const;                   // unary negate
    const IntM3D operator + () const;                   // unary plus
    // Arithmetic operators
    const IntM3D operator + (int) const;                // addition
    const IntM3D operator + (const IntM &) const;       // addition
    const IntM3D operator + (const IntS3D &) const;     // addition
    const IntM3D operator + (const IntM3D &) const;     // addition
    const IntM3D operator - (int) const;                // subtraction
    const IntM3D operator - (const IntM &) const;       // subtraction
    const IntM3D operator - (const IntS3D &) const;     // subtraction
    const IntM3D operator - (const IntM3D &) const;     // subtraction
    const IntM3D operator * (int) const;                // multiplication
    const IntM3D operator * (const IntM &) const;       // multiplication
    const IntM3D operator * (const IntS3D &) const;     // multiplication
    const IntM3D operator * (const IntM3D &) const;     // multiplication
    const IntM3D operator / (int) const;                // division
    const IntM3D operator / (const IntM &) const;       // division
    const IntM3D operator / (const IntS3D &) const;     // division
    const IntM3D operator / (const IntM3D &) const;     // division
    const IntM3D operator % (int) const;                // modulo
    const IntM3D operator % (const IntM &) const;       // modulo
    const IntM3D operator % (const IntS3D &) const;     // modulo
    const IntM3D operator % (const IntM3D &) const;     // modulo
    // Bitwise operators
    const IntM3D operator << (int) const;               // left shift
    const IntM3D operator << (const IntM &) const;      // left shift
    const IntM3D operator << (const IntS3D &) const;    // left shift
    const IntM3D operator << (const IntM3D &) const;    // left shift
    const IntM3D operator >> (int) const;               // right shift
    const IntM3D operator >> (const IntM &) const;      // right shift
    const IntM3D operator >> (const IntS3D &) const;    // right shift
    const IntM3D operator >> (const IntM3D &) const;    // right shift
    const IntM3D operator & (int) const;                // and
    const IntM3D operator & (const IntM &) const;       // and
    const IntM3D operator & (const IntS3D &) const;     // and
    const IntM3D operator & (const IntM3D &) const;     // and
    const IntM3D operator | (int) const;                // or
    const IntM3D operator | (const IntM &) const;       // or
    const IntM3D operator | (const IntS3D &) const;     // or
    const IntM3D operator | (const IntM3D &) const;     // or
    const IntM3D operator ^ (int) const;                // exclusive or
    const IntM3D operator ^ (const IntM &) const;       // exclusive or
    const IntM3D operator ^ (const IntS3D &) const;     // exclusive or
    const IntM3D operator ^ (const IntM3D &) const;     // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (int) const;                       // logical equal
    bool operator == (const IntM &) const;              // logical equal
    bool operator == (const IntS3D &) const;            // logical equal
    bool operator == (const IntM3D &) const;            // logical equal
    bool operator != (int) const;                       // logical not equal
    bool operator != (const IntM &) const;              // logical not equal
    bool operator != (const IntS3D &) const;            // logical not equal
    bool operator != (const IntM3D &) const;            // logical not equal
    bool operator < (int) const;                        // logical less than
    bool operator < (const IntM &) const;               // logical less than
    bool operator < (const IntS3D &) const;             // logical less than
    bool operator < (const IntM3D &) const;             // logical less than
    bool operator <= (int) const;                       // logical less than or equal
    bool operator <= (const IntM &) const;              // logical less than or equal
    bool operator <= (const IntS3D &) const;            // logical less than or equal
    bool operator <= (const IntM3D &) const;            // logical less than or equal
    bool operator > (int) const;                        // logical greater than
    bool operator > (const IntM &) const;               // logical greater than
    bool operator > (const IntS3D &) const;             // logical greater than
    bool operator > (const IntM3D &) const;             // logical greater than
    bool operator >= (int) const;                       // logical greater than or equal
    bool operator >= (const IntM &) const;              // logical greater than or equal
    bool operator >= (const IntS3D &) const;            // logical greater than or equal
    bool operator >= (const IntM3D &) const;            // logical greater than or equal
    // Assignment operators
    IntM3D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    IntM3D &operator = (int);                           // equal
    IntM3D &operator = (const IntM &);                  // equal
    IntM3D &operator = (const IntS3D &);                // equal
    IntM3D &operator = (const IntM3D &);                // equal
    IntM3D &operator = (const IntM2D &);                // equal
    IntM3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    IntM3D &operator = (const int (&arr)[DIM1][DIM2][DIM3]);  // Static C array constructor
    IntM3D &operator += (int);                          // plus equal
    IntM3D &operator += (const IntM &);                 // equal
    IntM3D &operator += (const IntS3D &);               // plus equal
    IntM3D &operator += (const IntM3D &);               // plus equal
    IntM3D &operator -= (int);                          // minus equal
    IntM3D &operator -= (const IntM &);                 // equal
    IntM3D &operator -= (const IntS3D &);               // minus equal
    IntM3D &operator -= (const IntM3D &);               // minus equal
    IntM3D &operator *= (int);                          // times equal
    IntM3D &operator *= (const IntM &);                 // equal
    IntM3D &operator *= (const IntS3D &);               // times equal
    IntM3D &operator *= (const IntM3D &);               // times equal
    IntM3D &operator /= (int);                          // divide equal
    IntM3D &operator /= (const IntM &);                 // equal
    IntM3D &operator /= (const IntS3D &);               // divide equal
    IntM3D &operator /= (const IntM3D &);               // divide equal
    IntM3D &operator %= (int);                          // modulo equal
    IntM3D &operator %= (const IntM &);                 // equal
    IntM3D &operator %= (const IntS3D &);               // modulo equal
    IntM3D &operator %= (const IntM3D &);               // modulo equal
    IntM3D &operator <<= (int);                         // left shift equal
    IntM3D &operator <<= (const IntM &);                // equal
    IntM3D &operator <<= (const IntS3D &);              // left shift equal
    IntM3D &operator <<= (const IntM3D &);              // left shift equal
    IntM3D &operator >>= (int);                         // right shift equal
    IntM3D &operator >>= (const IntM &);                // equal
    IntM3D &operator >>= (const IntS3D &);              // right shift equal
    IntM3D &operator >>= (const IntM3D &);              // right shift equal
    IntM3D &operator &= (int);                          // and equal
    IntM3D &operator &= (const IntM &);                 // equal
    IntM3D &operator &= (const IntS3D &);               // and equal
    IntM3D &operator &= (const IntM3D &);               // and equal
    IntM3D &operator |= (int);                          // or equal
    IntM3D &operator |= (const IntM &);                 // equal
    IntM3D &operator |= (const IntS3D &);               // or equal
    IntM3D &operator |= (const IntM3D &);               // or equal
    IntM3D &operator ^= (int);                          // exclusive or equal
    IntM3D &operator ^= (const IntM &);                 // equal
    IntM3D &operator ^= (const IntS3D &);               // exclusive or equal
    IntM3D &operator ^= (const IntM3D &);               // exclusive or equal
    // Casting operators
    operator const UnsignedM3D () const;                // get an Unsigned back
    operator const FloatM3D () const;                   // get a Float back
    // Services
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    IntM3D Slice(int start, int end) const;
    IntM3D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    IntM3DRef Slice(int start, int end);
    IntM3DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, int val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const IntM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index3, const IntM2D &val);
    void SetValue(int index3, int index2, const IntM1D &val);
    void SetValue(int index3, int index2, int index1, const IntM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(int) const;
    bool AnyEqual(const IntM &) const;
    bool AnyEqual(const IntS3D &) const;
    bool AnyEqual(const IntM3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(int) const;
    bool AllNotEqual(const IntM &) const;
    bool AllNotEqual(const IntS3D &) const;
    bool AllNotEqual(const IntM3D &) const;
    // returns true if value is less in any element.
    bool AnyLess(int) const;
    bool AnyLess(const IntM &) const;
    bool AnyLess(const IntS3D &) const;
    bool AnyLess(const IntM3D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(int) const;
    bool AnyLessOrEqual(const IntM &) const;
    bool AnyLessOrEqual(const IntS3D &) const;
    bool AnyLessOrEqual(const IntM3D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(int) const;
    bool AnyGreater(const IntM &) const;
    bool AnyGreater(const IntS3D &) const;
    bool AnyGreater(const IntM3D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(int) const;
    bool AnyGreaterOrEqual(const IntM &) const;
    bool AnyGreaterOrEqual(const IntS3D &) const;
    bool AnyGreaterOrEqual(const IntM3D &) const;

    // returns array of bool representing the test 
    // for equal
    const BoolM3D Equal(int) const;
    const BoolM3D Equal(const IntM &) const;
    const BoolM3D Equal(const IntS3D &) const;
    const BoolM3D Equal(const IntM3D &) const;
    // returns array of bool representing the test 
    // for not equal
    const BoolM3D NotEqual(int) const;
    const BoolM3D NotEqual(const IntM &) const;
    const BoolM3D NotEqual(const IntS3D &) const;
    const BoolM3D NotEqual(const IntM3D &) const;
    // returns array of bool representing the test 
    // for less than
    const BoolM3D Less(int) const;
    const BoolM3D Less(const IntM &) const;
    const BoolM3D Less(const IntS3D &) const;
    const BoolM3D Less(const IntM3D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    const BoolM3D LessOrEqual(int) const;
    const BoolM3D LessOrEqual(const IntM &) const;
    const BoolM3D LessOrEqual(const IntS3D &) const;
    const BoolM3D LessOrEqual(const IntM3D &) const;
    // returns array of bool representing the test 
    // for greater than
    const BoolM3D Greater(int) const;
    const BoolM3D Greater(const IntM &) const;
    const BoolM3D Greater(const IntS3D &) const;
    const BoolM3D Greater(const IntM3D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    const BoolM3D GreaterOrEqual(int) const;
    const BoolM3D GreaterOrEqual(const IntM &) const;
    const BoolM3D GreaterOrEqual(const IntS3D &) const;
    const BoolM3D GreaterOrEqual(const IntM3D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const IntM3D &);

    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
protected:
    void CResize(size_t, size_t, size_t, const int *);
    explicit IntM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// IntSLIter class - iterator class for IntSL class

class IntSL;                                            // forward reference


class IntSLIter
{
public:
    IntSLIter();
    IntSLIter(const IntSLIter &);
    ~IntSLIter();
    // Traversal operators
    IntSLIter &operator ++ ();
    IntSLIter &operator += (int);
    IntSLIter &operator -- ();
    IntSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const IntSLIter &) const;
    bool operator != (const IntSLIter &) const;
    // Assignment operators
    IntSLIter &operator = (const IntSLIter &);          // copy another iterator
    IntSLIter &operator = (IntSL &);                    // iterator for read / write
    IntSLIter &operator = (const IntSL &);              // iterator for read only
    // Dref operator
    int &operator * ();                                 // access for read / write
    int operator * () const;                            // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// IntSL class

class IntSL : public BasicVar
{
public:
    // Administration
    explicit IntSL(int size = 0);                       // default and initialization constructor, size only
    explicit IntSL(int size, int val);                  // initialization constructor, size and default
    explicit IntSL(const MagicVar &);                            // initialize with UTL_VOID, etc.
    IntSL(const IntSL &);                               // copy constructor
    IntSL(const StringS &);                             // Expr constructor
    ~IntSL();                                           // destructor
    // Special operators
    int &operator [] (int index);                       // read write access
    int operator [] (int index) const;                  // read only
    // List operators
    const IntSL operator +( int) const;                 // add number to end of copied list
    const IntSL operator + (const IntSL &) const;       // add specified list to end copied of list
    const IntSL operator - (int) const;                 // remove number from list
    const IntSL operator - (const IntSL &) const;       // remove specified list from list
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (int) const;                       // logical equal, all values equal
    bool operator == (const IntSL &) const;             // logical equal
    bool operator != (int) const;                       // logical not equal, all values not equal
    bool operator != (const IntSL &) const;             // logical not equal
    bool operator < (int) const;                        // logical less than, all values less
    bool operator < (const IntSL &) const;              // logical less than
    bool operator <= (int) const;                       // logical less than or equal, all value less or equal
    bool operator <= (const IntSL &) const;             // logical less than or equal
    bool operator > (int) const;                        // logical greater than, all values greater than
    bool operator > (const IntSL &) const;              // logical greater than
    bool operator >= (int) const;                       // logical greater than or equal, all values greater or equal
    bool operator >= (const IntSL &) const;             // logical greater than or equal
    // Assignment operators
    IntSL &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
    IntSL &operator = (int);                            // all elements equal
    IntSL &operator = (const IntSL &);                  // equal
    IntSL &operator = (const StringS &);                // Expr equal
    IntSL &operator += (int);                           // add number to end of list
    IntSL &operator += (const IntSL &);                 // add specified list to end of list
    IntSL &operator -= (int);                           // remove number from list
    IntSL &operator -= (const IntSL &);                 // remove specified list from list
    // Casting operators
    operator const UnsignedSL () const;                 // get an Unsigned list back
    operator const FloatSL () const;                    // get a Float list back
    // Services
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // returns true if list is empty
    bool Empty() const;
    // get the number of elements in list
    int GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    const IntS Find(const IntS &val, int position = 0) const;
    // reverse find, search from end toward beginning.
    const IntS RFind(const IntS &val, int position = -1) const;
    // count the number of instances found
    const IntS Count(const IntS &val) const;
    // push a number or list to the front of the list
    void PushFront(int);
    void PushFront(const IntSL &);
    // pop a number from the front of the list
    const IntS PopFront();
    // access the first element in list
    const IntS Front() const;
    // push a number or list to the end of the list
    void PushBack(int);
    void PushBack(const IntSL &);
    // pop a number from the end of the list
    const IntS PopBack();
    // access the last element in list
    const IntS Back() const;
    // sort the list in ascending or decending order 
    // and optionally remove redundant elements
    void AscendingSort(bool remove_redundants = false);
    void DescendingSort(bool remove_redundants = false);
    // erase all the elements in the list
    void Erase();
    // resize the list, optionally initialize new elements
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, int val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of an iterator for this array
    const IntSLIter Begin();                            // read / write version
    const IntSLIter Begin() const;                      // read only version
    // Get an instance of a reverse iterator for this array
    const IntSLIter RBegin();                           // read / write version
    const IntSLIter RBegin() const;                     // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(int) const;
    bool AnyEqual(const IntSL &) const;
    // returns true if value is not contained within the elements.
    bool AllNotEqual(int) const;
    bool AllNotEqual(const IntSL &) const;
    // returns true if value is less in any element.
    bool AnyLess(int) const;
    bool AnyLess(const IntSL &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(int) const;
    bool AnyLessOrEqual(const IntSL &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(int) const;
    bool AnyGreater(const IntSL &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(int) const;
    bool AnyGreaterOrEqual(const IntSL &) const;

    friend class IntSLIter;
    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_LIST_S;
protected:
    explicit IntSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// IntML class


class IntML : public BasicVar
{
public:
    // Administration
    explicit IntML(int size = 0);                       // default and initialization constructor, size only
    explicit IntML(int size, int val);                  // initialization constructor, size and default
    explicit IntML(int size, const IntM &val);          // initialization constructor, size and default
    IntML(const IntSL &);                               // initialization constructor
    explicit IntML(const MagicVar &);                            // initialize with UTL_VOID, etc.
    IntML(const IntML &);                               // copy constructor
    IntML(const StringS &);                             // Expr constructor
    ~IntML();                                           // destructor

    // Special operators
    IntSLRef operator [] (SITE);                        // access to data on specified site
    const IntSL operator [] (SITE) const;                     // safe access version for reading
    const IntM operator [] (int) const;                       // multisite data read, can't be used to write
    // List operators
    const IntML operator + (int) const;                 // add number to end of list on each site
    const IntML operator + (const IntM &) const;        // add number to end of list on each site
    const IntML operator + (const IntSL &) const;       // add specified list to end of list on each site
    const IntML operator + (const IntML &) const;       // add per site lists to end
    const IntML operator - (int) const;                 // remove number from list on each site
    const IntML operator - (const IntM &) const;        // remove number from list on each site
    const IntML operator - (const IntSL &) const;       // remove specified list from list on each site
    const IntML operator - (const IntML &) const;       // remove per site lists from list
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (int) const;                       // all sites equal to specified value
    bool operator == (const IntSL &) const;             // all sites equal to specified list
    bool operator == (const IntML &) const;             // each site equal to specified list
    bool operator != (int) const;                       // all sites equal to specified value
    bool operator != (const IntSL &) const;             // all sites equal to specified list
    bool operator != (const IntML &) const;             // each site equal to specified list
    bool operator < (int) const;                        // all sites equal to specified value
    bool operator < (const IntSL &) const;              // all sites equal to specified list
    bool operator < (const IntML &) const;              // each site equal to specified list
    bool operator <= (int) const;                       // all sites equal to specified value
    bool operator <= (const IntSL &) const;             // all sites equal to specified list
    bool operator <= (const IntML &) const;             // each site equal to specified list
    bool operator > (int) const;                        // all sites equal to specified value
    bool operator > (const IntSL &) const;              // all sites equal to specified list
    bool operator > (const IntML &) const;              // each site equal to specified list
    bool operator >= (int) const;                       // all sites equal to specified value
    bool operator >= (const IntSL &) const;             // all sites equal to specified list
    bool operator >= (const IntML &) const;             // each site equal to specified list
    // Assignment operators
    IntML &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
    IntML &operator = (int);                            // equal
    IntML &operator = (const IntM &);                   // equal
    IntML &operator = (const IntSL &);                  // equal
    IntML &operator = (const IntML &);                  // equal
    IntML &operator = (const StringS &);                // Expr equal
    IntML &operator += (int);                           // plus equal
    IntML &operator += (const IntM &);                  // plus equal
    IntML &operator += (const IntSL &);                 // plus equal
    IntML &operator += (const IntML &);                 // plus equal
    IntML &operator -= (int);                           // minus equal
    IntML &operator -= (const IntM &);                  // minus equal
    IntML &operator -= (const IntSL &);                 // minus equal
    IntML &operator -= (const IntML &);                 // minus equal
    // Casting operators
    operator const UnsignedML () const;                 // get an Unsigned list back
    operator const FloatML () const;                    // get a Float list back
    // Services
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // returns true if list is empty
    const BoolM Empty() const;
    // get the number of elements in list
    const IntM GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    const IntM Find(const IntM &val) const;
    const IntM Find(const IntM &val, const IntM &position) const;
    // reverse find, search from end toward beginning.
    const IntM RFind(const IntM &val) const;
    const IntM RFind(const IntM &val, const IntM &position) const;
    // count the number of instances found
    const IntM Count(const IntM &val) const;

    // push a number or list to the front of the list
    void PushFront(int);
    void PushFront(const IntM &);
    void PushFront(const IntSL &);
    void PushFront(const IntML &);
    // pop a number from the front of the list
    const IntM PopFront();
    // access the first element in list
    const IntM Front() const;
    // push a number or list to the end of the list
    void PushBack(int);
    void PushBack(const IntM &);
    void PushBack(const IntSL &);
    void PushBack(const IntML &);
    // pop a number from the end of the list
    const IntM PopBack();
    // access the last element in list
    const IntM Back() const;
    // sort the list in ascending or decending order 
    // and optionally remove redundant elements
    void AscendingSort(bool remove_redundants = false);
    void DescendingSort(bool remove_redundants = false);
    // erase all the elements in the list
    void Erase();
    // resize the list, optionally initialize new elements
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, int val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, const IntM &val, SV_CONTENT content = SV_CONTENT_KEEP);

    // returns true if value is equal in any element.
    bool AnyEqual(int) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(int) const;
    // returns true if value is less in any element.
    bool AnyLess(int) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(int) const;
    // returns true if value is greater in any element.
    bool AnyGreater(int) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(int) const;

    // returns true if value is equal in any element.
    bool AnyEqual(const IntSL &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const IntSL &) const;
    // returns true if value is less in any element.
    bool AnyLess(const IntSL &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const IntSL &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const IntSL &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const IntSL &) const;
    // returns true if value in any site is equal to same
    // site on the specified variable.
    bool AnyEqual(const IntML &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    bool AllNotEqual(const IntML &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    bool AnyLess(const IntML &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    bool AnyLessOrEqual(const IntML &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    bool AnyGreater(const IntML &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    bool AnyGreaterOrEqual(const IntML &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    const BoolM Equal(const IntSL &) const;
    const BoolM Equal(const IntML &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    const BoolM NotEqual(const IntSL &) const;
    const BoolM NotEqual(const IntML &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    const BoolM Less(const IntSL &) const;
    const BoolM Less(const IntML &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    const BoolM LessOrEqual(const IntSL &) const;
    const BoolM LessOrEqual(const IntML &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    const BoolM Greater(const IntSL &) const;
    const BoolM Greater(const IntML &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    const BoolM GreaterOrEqual(const IntSL &) const;
    const BoolM GreaterOrEqual(const IntML &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const IntML &);

    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_LIST_M;
protected:
    explicit IntML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfIntSIter class - Read / Write data iterator class for ArrayOfIntS class.

class ArrayOfIntS;                                      // forward reference


class RWArrayOfIntSIter
{
public:
    RWArrayOfIntSIter();
    RWArrayOfIntSIter(const RWArrayOfIntSIter &);
    ~RWArrayOfIntSIter();
    // Traversal operators
    RWArrayOfIntSIter &operator ++ ();
    RWArrayOfIntSIter &operator += (int);
    RWArrayOfIntSIter &operator -- ();
    RWArrayOfIntSIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfIntSIter &) const;
    bool operator != (const RWArrayOfIntSIter &) const;
    // Assignment operators
    RWArrayOfIntSIter &operator = (const RWArrayOfIntSIter &);    // copy another iterator
    RWArrayOfIntSIter &operator = (ArrayOfIntS &);      // iterator for read / write
    // Dref operator
    IntS &operator * ();                                // access for read / write
    const IntS operator * () const;                     // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfIntSIter class - Read only data iterator class for ArrayOfIntS class.

class RArrayOfIntSIter
{
public:
    RArrayOfIntSIter();
    RArrayOfIntSIter(const RArrayOfIntSIter &);
    RArrayOfIntSIter(const RWArrayOfIntSIter &);
    ~RArrayOfIntSIter();
    // Traversal operators
    RArrayOfIntSIter &operator ++ ();
    RArrayOfIntSIter &operator += (int);
    RArrayOfIntSIter &operator -- ();
    RArrayOfIntSIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfIntSIter &) const;
    bool operator != (const RArrayOfIntSIter &) const;
    // Assignment operators
    RArrayOfIntSIter &operator = (const RArrayOfIntSIter &);    // copy another iterator
    RArrayOfIntSIter &operator = (const RWArrayOfIntSIter &);    // copy RW iterator
    RArrayOfIntSIter &operator = (const ArrayOfIntS &); // iterator for read / write
    // Dref operator
    const IntS operator * () const;                     // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfIntS class

class ArrayOfIntS : public BasicVar
{
public:
    // Administration
    explicit ArrayOfIntS(int size = 0);                 // default and initialization constructor, size only
    explicit ArrayOfIntS(int size, const IntS &val);    // initialization constructor, size and default
    explicit ArrayOfIntS(const MagicVar &);                      // initialize with UTL_VOID, etc.
    explicit ArrayOfIntS(ArrayOfIntS &);                // non const copy constructor
    ArrayOfIntS(const ArrayOfIntS &);                   // copy constructor
    ~ArrayOfIntS();                                     // destructor
    // Special operators
    IntS &operator [] (int);                            // read or write a location
    const IntS operator [] (int) const;                 // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const IntS &) const;              // logical equal
    bool operator == (const ArrayOfIntS &) const;       // logical equal
    bool operator != (const IntS &) const;              // logical not equal
    bool operator != (const ArrayOfIntS &) const;       // logical not equal
    // Assignment operators
    ArrayOfIntS &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    ArrayOfIntS &operator = (const IntS &);             // equal
    ArrayOfIntS &operator = (const ArrayOfIntS &);      // equal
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
    const ArrayOfIntS Slice(int start, int end) const;  // readable version
    ArrayOfIntS Slice(int start, int end);              // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfIntSIter Begin();                    // read / write version
    const RArrayOfIntSIter Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfIntSIter RBegin();                   // read / write version
    const RArrayOfIntSIter RBegin() const;              // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const IntS &) const;
    bool AnyEqual(const ArrayOfIntS &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const IntS &) const;
    bool AllNotEqual(const ArrayOfIntS &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const IntS &) const;
    const BoolS1D Equal(const ArrayOfIntS &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const IntS &) const;
    const BoolS1D NotEqual(const ArrayOfIntS &) const;

    friend class RWArrayOfIntSIter;
    friend class RArrayOfIntSIter;
protected:
    explicit ArrayOfIntS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfIntMIter class - Read / Write data iterator class for ArrayOfIntM class.

class ArrayOfIntM;                                      // forward reference


class RWArrayOfIntMIter
{
public:
    RWArrayOfIntMIter();
    RWArrayOfIntMIter(const RWArrayOfIntMIter &);
    ~RWArrayOfIntMIter();
    // Traversal operators
    RWArrayOfIntMIter &operator ++ ();
    RWArrayOfIntMIter &operator += (int);
    RWArrayOfIntMIter &operator -- ();
    RWArrayOfIntMIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfIntMIter &) const;
    bool operator != (const RWArrayOfIntMIter &) const;
    // Assignment operators
    RWArrayOfIntMIter &operator = (const RWArrayOfIntMIter &);    // copy another iterator
    RWArrayOfIntMIter &operator = (ArrayOfIntM &);      // iterator for read / write
    // Dref operator
    IntM &operator * ();                                // access for read / write
    const IntM operator * () const;                     // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfIntMIter class - Read only data iterator class for ArrayOfIntM class.

class RArrayOfIntMIter
{
public:
    RArrayOfIntMIter();
    RArrayOfIntMIter(const RArrayOfIntMIter &);
    RArrayOfIntMIter(const RWArrayOfIntMIter &);
    ~RArrayOfIntMIter();
    // Traversal operators
    RArrayOfIntMIter &operator ++ ();
    RArrayOfIntMIter &operator += (int);
    RArrayOfIntMIter &operator -- ();
    RArrayOfIntMIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfIntMIter &) const;
    bool operator != (const RArrayOfIntMIter &) const;
    // Assignment operators
    RArrayOfIntMIter &operator = (const RArrayOfIntMIter &);    // copy another iterator
    RArrayOfIntMIter &operator = (const RWArrayOfIntMIter &);    // copy RW iterator
    RArrayOfIntMIter &operator = (const ArrayOfIntM &); // iterator for read / write
    // Dref operator
    const IntM operator * () const;                     // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfIntM class

class ArrayOfIntM : public BasicVar
{
public:
    // Administration
    explicit ArrayOfIntM(int size = 0);                 // default and initialization constructor, size only
    explicit ArrayOfIntM(int size, const IntM &val);    // initialization constructor, size and default
    explicit ArrayOfIntM(const MagicVar &);                      // initialize with UTL_VOID, etc.
    explicit ArrayOfIntM(ArrayOfIntM &);                // non const copy constructor
    ArrayOfIntM(const ArrayOfIntM &);                   // copy constructor
    ~ArrayOfIntM();                                     // destructor
    // Special operators
    IntM &operator [] (int);                            // read or write a location
    const IntM operator [] (int) const;                 // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const IntM &) const;              // logical equal
    bool operator == (const ArrayOfIntM &) const;       // logical equal
    bool operator != (const IntM &) const;              // logical not equal
    bool operator != (const ArrayOfIntM &) const;       // logical not equal
    // Assignment operators
    ArrayOfIntM &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    ArrayOfIntM &operator = (const IntM &);             // equal
    ArrayOfIntM &operator = (const ArrayOfIntM &);      // equal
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
    const ArrayOfIntM Slice(int start, int end) const;  // readable version
    ArrayOfIntM Slice(int start, int end);              // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const IntM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfIntMIter Begin();                    // read / write version
    const RArrayOfIntMIter Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfIntMIter RBegin();                   // read / write version
    const RArrayOfIntMIter RBegin() const;              // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const IntM &) const;
    bool AnyEqual(const ArrayOfIntM &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const IntM &) const;
    bool AllNotEqual(const ArrayOfIntM &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const IntM &) const;
    const BoolS1D Equal(const ArrayOfIntM &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const IntM &) const;
    const BoolS1D NotEqual(const ArrayOfIntM &) const;

    friend class RWArrayOfIntMIter;
    friend class RArrayOfIntMIter;
protected:
    explicit ArrayOfIntM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfIntS1DIter class - Read / Write data iterator class for ArrayOfIntS1D class.

class ArrayOfIntS1D;                                    // forward reference


class RWArrayOfIntS1DIter
{
public:
    RWArrayOfIntS1DIter();
    RWArrayOfIntS1DIter(const RWArrayOfIntS1DIter &);
    ~RWArrayOfIntS1DIter();
    // Traversal operators
    RWArrayOfIntS1DIter &operator ++ ();
    RWArrayOfIntS1DIter &operator += (int);
    RWArrayOfIntS1DIter &operator -- ();
    RWArrayOfIntS1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfIntS1DIter &) const;
    bool operator != (const RWArrayOfIntS1DIter &) const;
    // Assignment operators
    RWArrayOfIntS1DIter &operator = (const RWArrayOfIntS1DIter &);    // copy another iterator
    RWArrayOfIntS1DIter &operator = (ArrayOfIntS1D &);  // iterator for read / write
    // Dref operator
    IntS1D &operator * ();                              // access for read / write
    const IntS1D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfIntS1DIter class - Read only data iterator class for ArrayOfIntS1D class.

class RArrayOfIntS1DIter
{
public:
    RArrayOfIntS1DIter();
    RArrayOfIntS1DIter(const RArrayOfIntS1DIter &);
    RArrayOfIntS1DIter(const RWArrayOfIntS1DIter &);
    ~RArrayOfIntS1DIter();
    // Traversal operators
    RArrayOfIntS1DIter &operator ++ ();
    RArrayOfIntS1DIter &operator += (int);
    RArrayOfIntS1DIter &operator -- ();
    RArrayOfIntS1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfIntS1DIter &) const;
    bool operator != (const RArrayOfIntS1DIter &) const;
    // Assignment operators
    RArrayOfIntS1DIter &operator = (const RArrayOfIntS1DIter &);    // copy another iterator
    RArrayOfIntS1DIter &operator = (const RWArrayOfIntS1DIter &);    // copy RW iterator
    RArrayOfIntS1DIter &operator = (const ArrayOfIntS1D &);    // iterator for read / write
    // Dref operator
    const IntS1D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfIntS1D class

class ArrayOfIntS1D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfIntS1D(int size = 0);               // default and initialization constructor, size only
    explicit ArrayOfIntS1D(int size, const IntS1D &val);    // initialization constructor, size and default
    explicit ArrayOfIntS1D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    explicit ArrayOfIntS1D(ArrayOfIntS1D &);            // non const copy constructor
    ArrayOfIntS1D(const ArrayOfIntS1D &);               // copy constructor
    ~ArrayOfIntS1D();                                   // destructor
    // Special operators
    IntS1D &operator [] (int);                          // read or write a location
    const IntS1D operator [] (int) const;               // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const IntS1D &) const;            // logical equal
    bool operator == (const ArrayOfIntS1D &) const;     // logical equal
    bool operator != (const IntS1D &) const;            // logical not equal
    bool operator != (const ArrayOfIntS1D &) const;     // logical not equal
    // Assignment operators
    ArrayOfIntS1D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    ArrayOfIntS1D &operator = (const IntS1D &);         // equal
    ArrayOfIntS1D &operator = (const ArrayOfIntS1D &);  // equal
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
    const ArrayOfIntS1D Slice(int start, int end) const;    // readable version
    ArrayOfIntS1D Slice(int start, int end);            // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const IntS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfIntS1DIter Begin();                  // read / write version
    const RArrayOfIntS1DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfIntS1DIter RBegin();                 // read / write version
    const RArrayOfIntS1DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const IntS1D &) const;
    bool AnyEqual(const ArrayOfIntS1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const IntS1D &) const;
    bool AllNotEqual(const ArrayOfIntS1D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const IntS1D &) const;
    const BoolS1D Equal(const ArrayOfIntS1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const IntS1D &) const;
    const BoolS1D NotEqual(const ArrayOfIntS1D &) const;

    friend class RWArrayOfIntS1DIter;
    friend class RArrayOfIntS1DIter;
protected:
    explicit ArrayOfIntS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfIntM1DIter class - Read / Write data iterator class for ArrayOfIntM1D class.

class ArrayOfIntM1D;                                    // forward reference


class RWArrayOfIntM1DIter
{
public:
    RWArrayOfIntM1DIter();
    RWArrayOfIntM1DIter(const RWArrayOfIntM1DIter &);
    ~RWArrayOfIntM1DIter();
    // Traversal operators
    RWArrayOfIntM1DIter &operator ++ ();
    RWArrayOfIntM1DIter &operator += (int);
    RWArrayOfIntM1DIter &operator -- ();
    RWArrayOfIntM1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfIntM1DIter &) const;
    bool operator != (const RWArrayOfIntM1DIter &) const;
    // Assignment operators
    RWArrayOfIntM1DIter &operator = (const RWArrayOfIntM1DIter &);    // copy another iterator
    RWArrayOfIntM1DIter &operator = (ArrayOfIntM1D &);  // iterator for read / write
    // Dref operator
    IntM1D &operator * ();                              // access for read / write
    const IntM1D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfIntM1DIter class - Read only data iterator class for ArrayOfIntM1D class.

class RArrayOfIntM1DIter
{
public:
    RArrayOfIntM1DIter();
    RArrayOfIntM1DIter(const RArrayOfIntM1DIter &);
    RArrayOfIntM1DIter(const RWArrayOfIntM1DIter &);
    ~RArrayOfIntM1DIter();
    // Traversal operators
    RArrayOfIntM1DIter &operator ++ ();
    RArrayOfIntM1DIter &operator += (int);
    RArrayOfIntM1DIter &operator -- ();
    RArrayOfIntM1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfIntM1DIter &) const;
    bool operator != (const RArrayOfIntM1DIter &) const;
    // Assignment operators
    RArrayOfIntM1DIter &operator = (const RArrayOfIntM1DIter &);    // copy another iterator
    RArrayOfIntM1DIter &operator = (const RWArrayOfIntM1DIter &);    // copy RW iterator
    RArrayOfIntM1DIter &operator = (const ArrayOfIntM1D &);    // iterator for read / write
    // Dref operator
    const IntM1D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfIntM1D class

class ArrayOfIntM1D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfIntM1D(int size = 0);               // default and initialization constructor, size only
    explicit ArrayOfIntM1D(int size, const IntM1D &val);    // initialization constructor, size and default
    explicit ArrayOfIntM1D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    explicit ArrayOfIntM1D(ArrayOfIntM1D &);            // non const copy constructor
    ArrayOfIntM1D(const ArrayOfIntM1D &);               // copy constructor
    ~ArrayOfIntM1D();                                   // destructor
    // Special operators
    IntM1D &operator [] (int);                          // read or write a location
    const IntM1D operator [] (int) const;               // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const IntM1D &) const;            // logical equal
    bool operator == (const ArrayOfIntM1D &) const;     // logical equal
    bool operator != (const IntM1D &) const;            // logical not equal
    bool operator != (const ArrayOfIntM1D &) const;     // logical not equal
    // Assignment operators
    ArrayOfIntM1D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    ArrayOfIntM1D &operator = (const IntM1D &);         // equal
    ArrayOfIntM1D &operator = (const ArrayOfIntM1D &);  // equal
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
    const ArrayOfIntM1D Slice(int start, int end) const;    // readable version
    ArrayOfIntM1D Slice(int start, int end);            // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const IntM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfIntM1DIter Begin();                  // read / write version
    const RArrayOfIntM1DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfIntM1DIter RBegin();                 // read / write version
    const RArrayOfIntM1DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const IntM1D &) const;
    bool AnyEqual(const ArrayOfIntM1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const IntM1D &) const;
    bool AllNotEqual(const ArrayOfIntM1D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const IntM1D &) const;
    const BoolS1D Equal(const ArrayOfIntM1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const IntM1D &) const;
    const BoolS1D NotEqual(const ArrayOfIntM1D &) const;

    friend class RWArrayOfIntM1DIter;
    friend class RArrayOfIntM1DIter;
protected:
    explicit ArrayOfIntM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfIntSLIter class - Read / Write data iterator class for ArrayOfIntSL class.

class ArrayOfIntSL;                                     // forward reference


class RWArrayOfIntSLIter
{
public:
    RWArrayOfIntSLIter();
    RWArrayOfIntSLIter(const RWArrayOfIntSLIter &);
    ~RWArrayOfIntSLIter();
    // Traversal operators
    RWArrayOfIntSLIter &operator ++ ();
    RWArrayOfIntSLIter &operator += (int);
    RWArrayOfIntSLIter &operator -- ();
    RWArrayOfIntSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfIntSLIter &) const;
    bool operator != (const RWArrayOfIntSLIter &) const;
    // Assignment operators
    RWArrayOfIntSLIter &operator = (const RWArrayOfIntSLIter &);    // copy another iterator
    RWArrayOfIntSLIter &operator = (ArrayOfIntSL &);    // iterator for read / write
    // Dref operator
    IntSL &operator * ();                               // access for read / write
    const IntSL operator * () const;                    // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfIntSLIter class - Read only data iterator class for ArrayOfIntSL class.

class RArrayOfIntSLIter
{
public:
    RArrayOfIntSLIter();
    RArrayOfIntSLIter(const RArrayOfIntSLIter &);
    RArrayOfIntSLIter(const RWArrayOfIntSLIter &);
    ~RArrayOfIntSLIter();
    // Traversal operators
    RArrayOfIntSLIter &operator ++ ();
    RArrayOfIntSLIter &operator += (int);
    RArrayOfIntSLIter &operator -- ();
    RArrayOfIntSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfIntSLIter &) const;
    bool operator != (const RArrayOfIntSLIter &) const;
    // Assignment operators
    RArrayOfIntSLIter &operator = (const RArrayOfIntSLIter &);    // copy another iterator
    RArrayOfIntSLIter &operator = (const RWArrayOfIntSLIter &);    // copy RW iterator
    RArrayOfIntSLIter &operator = (const ArrayOfIntSL &);    // iterator for read / write
    // Dref operator
    const IntSL operator * () const;                    // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfIntSL class

class ArrayOfIntSL : public BasicVar
{
public:
    // Administration
    explicit ArrayOfIntSL(int size = 0);                // default and initialization constructor, size only
    explicit ArrayOfIntSL(int size, const IntSL &val);  // initialization constructor, size and default
    explicit ArrayOfIntSL(const MagicVar &);                     // initialize with UTL_VOID, etc.
    explicit ArrayOfIntSL(ArrayOfIntSL &);              // non const copy constructor
    ArrayOfIntSL(const ArrayOfIntSL &);                 // copy constructor
    ~ArrayOfIntSL();                                    // destructor
    // Special operators
    IntSL &operator [] (int);                           // read or write a location
    const IntSL operator [] (int) const;                // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const IntSL &) const;             // logical equal
    bool operator == (const ArrayOfIntSL &) const;      // logical equal
    bool operator != (const IntSL &) const;             // logical not equal
    bool operator != (const ArrayOfIntSL &) const;      // logical not equal
    // Assignment operators
    ArrayOfIntSL &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    ArrayOfIntSL &operator = (const IntSL &);           // equal
    ArrayOfIntSL &operator = (const ArrayOfIntSL &);    // equal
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
    const ArrayOfIntSL Slice(int start, int end) const; // readable version
    ArrayOfIntSL Slice(int start, int end);             // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const IntSL &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfIntSLIter Begin();                   // read / write version
    const RArrayOfIntSLIter Begin() const;              // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfIntSLIter RBegin();                  // read / write version
    const RArrayOfIntSLIter RBegin() const;             // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const IntSL &) const;
    bool AnyEqual(const ArrayOfIntSL &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const IntSL &) const;
    bool AllNotEqual(const ArrayOfIntSL &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const IntSL &) const;
    const BoolS1D Equal(const ArrayOfIntSL &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const IntSL &) const;
    const BoolS1D NotEqual(const ArrayOfIntSL &) const;

    friend class RWArrayOfIntSLIter;
    friend class RArrayOfIntSLIter;
protected:
    explicit ArrayOfIntSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfIntMLIter class - Read / Write data iterator class for ArrayOfIntML class.

class ArrayOfIntML;                                     // forward reference


class RWArrayOfIntMLIter
{
public:
    RWArrayOfIntMLIter();
    RWArrayOfIntMLIter(const RWArrayOfIntMLIter &);
    ~RWArrayOfIntMLIter();
    // Traversal operators
    RWArrayOfIntMLIter &operator ++ ();
    RWArrayOfIntMLIter &operator += (int);
    RWArrayOfIntMLIter &operator -- ();
    RWArrayOfIntMLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfIntMLIter &) const;
    bool operator != (const RWArrayOfIntMLIter &) const;
    // Assignment operators
    RWArrayOfIntMLIter &operator = (const RWArrayOfIntMLIter &);    // copy another iterator
    RWArrayOfIntMLIter &operator = (ArrayOfIntML &);    // iterator for read / write
    // Dref operator
    IntML &operator * ();                               // access for read / write
    const IntML operator * () const;                    // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfIntMLIter class - Read only data iterator class for ArrayOfIntML class.

class RArrayOfIntMLIter
{
public:
    RArrayOfIntMLIter();
    RArrayOfIntMLIter(const RArrayOfIntMLIter &);
    RArrayOfIntMLIter(const RWArrayOfIntMLIter &);
    ~RArrayOfIntMLIter();
    // Traversal operators
    RArrayOfIntMLIter &operator ++ ();
    RArrayOfIntMLIter &operator += (int);
    RArrayOfIntMLIter &operator -- ();
    RArrayOfIntMLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfIntMLIter &) const;
    bool operator != (const RArrayOfIntMLIter &) const;
    // Assignment operators
    RArrayOfIntMLIter &operator = (const RArrayOfIntMLIter &);    // copy another iterator
    RArrayOfIntMLIter &operator = (const RWArrayOfIntMLIter &);    // copy RW iterator
    RArrayOfIntMLIter &operator = (const ArrayOfIntML &);    // iterator for read / write
    // Dref operator
    const IntML operator * () const;                    // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfIntML class

class ArrayOfIntML : public BasicVar
{
public:
    // Administration
    explicit ArrayOfIntML(int size = 0);                // default and initialization constructor, size only
    explicit ArrayOfIntML(int size, const IntML &val);  // initialization constructor, size and default
    explicit ArrayOfIntML(const MagicVar &);                     // initialize with UTL_VOID, etc.
    explicit ArrayOfIntML(ArrayOfIntML &);              // non const copy constructor
    ArrayOfIntML(const ArrayOfIntML &);                 // copy constructor
    ~ArrayOfIntML();                                    // destructor
    // Special operators
    IntML &operator [] (int);                           // read or write a location
    const IntML operator [] (int) const;                // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const IntML &) const;             // logical equal
    bool operator == (const ArrayOfIntML &) const;      // logical equal
    bool operator != (const IntML &) const;             // logical not equal
    bool operator != (const ArrayOfIntML &) const;      // logical not equal
    // Assignment operators
    ArrayOfIntML &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    ArrayOfIntML &operator = (const IntML &);           // equal
    ArrayOfIntML &operator = (const ArrayOfIntML &);    // equal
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
    const ArrayOfIntML Slice(int start, int end) const; // readable version
    ArrayOfIntML Slice(int start, int end);             // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const IntML &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfIntMLIter Begin();                   // read / write version
    const RArrayOfIntMLIter Begin() const;              // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfIntMLIter RBegin();                  // read / write version
    const RArrayOfIntMLIter RBegin() const;             // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const IntML &) const;
    bool AnyEqual(const ArrayOfIntML &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const IntML &) const;
    bool AllNotEqual(const ArrayOfIntML &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const IntML &) const;
    const BoolS1D Equal(const ArrayOfIntML &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const IntML &) const;
    const BoolS1D NotEqual(const ArrayOfIntML &) const;

    friend class RWArrayOfIntMLIter;
    friend class RArrayOfIntMLIter;
protected:
    explicit ArrayOfIntML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfIntS2DIter class - Read / Write data iterator class for ArrayOfIntS2D class.

class ArrayOfIntS2D;                                    // forward reference


class RWArrayOfIntS2DIter
{
public:
    RWArrayOfIntS2DIter();
    RWArrayOfIntS2DIter(const RWArrayOfIntS2DIter &);
    ~RWArrayOfIntS2DIter();
    // Traversal operators
    RWArrayOfIntS2DIter &operator ++ ();
    RWArrayOfIntS2DIter &operator += (int);
    RWArrayOfIntS2DIter &operator -- ();
    RWArrayOfIntS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfIntS2DIter &) const;
    bool operator != (const RWArrayOfIntS2DIter &) const;
    // Assignment operators
    RWArrayOfIntS2DIter &operator = (const RWArrayOfIntS2DIter &);    // copy another iterator
    RWArrayOfIntS2DIter &operator = (ArrayOfIntS2D &);  // iterator for read / write
    // Dref operator
    IntS2D &operator * ();                              // access for read / write
    const IntS2D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfIntS2DIter class - Read only data iterator class for ArrayOfIntS2D class.

class RArrayOfIntS2DIter
{
public:
    RArrayOfIntS2DIter();
    RArrayOfIntS2DIter(const RArrayOfIntS2DIter &);
    RArrayOfIntS2DIter(const RWArrayOfIntS2DIter &);
    ~RArrayOfIntS2DIter();
    // Traversal operators
    RArrayOfIntS2DIter &operator ++ ();
    RArrayOfIntS2DIter &operator += (int);
    RArrayOfIntS2DIter &operator -- ();
    RArrayOfIntS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfIntS2DIter &) const;
    bool operator != (const RArrayOfIntS2DIter &) const;
    // Assignment operators
    RArrayOfIntS2DIter &operator = (const RArrayOfIntS2DIter &);    // copy another iterator
    RArrayOfIntS2DIter &operator = (const RWArrayOfIntS2DIter &);    // copy RW iterator
    RArrayOfIntS2DIter &operator = (const ArrayOfIntS2D &);    // iterator for read / write
    // Dref operator
    const IntS2D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfIntS2D class

class ArrayOfIntS2D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfIntS2D(int size = 0);               // default and initialization constructor, size only
    explicit ArrayOfIntS2D(int size, const IntS2D &val);    // initialization constructor, size and default
    explicit ArrayOfIntS2D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    explicit ArrayOfIntS2D(ArrayOfIntS2D &);            // non const copy constructor
    ArrayOfIntS2D(const ArrayOfIntS2D &);               // copy constructor
    ~ArrayOfIntS2D();                                   // destructor
    // Special operators
    IntS2D &operator [] (int);                          // read or write a location
    const IntS2D operator [] (int) const;               // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const IntS2D &) const;            // logical equal
    bool operator == (const ArrayOfIntS2D &) const;     // logical equal
    bool operator != (const IntS2D &) const;            // logical not equal
    bool operator != (const ArrayOfIntS2D &) const;     // logical not equal
    // Assignment operators
    ArrayOfIntS2D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    ArrayOfIntS2D &operator = (const IntS2D &);         // equal
    ArrayOfIntS2D &operator = (const ArrayOfIntS2D &);  // equal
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
    const ArrayOfIntS2D Slice(int start, int end) const;    // readable version
    ArrayOfIntS2D Slice(int start, int end);            // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const IntS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfIntS2DIter Begin();                  // read / write version
    const RArrayOfIntS2DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfIntS2DIter RBegin();                 // read / write version
    const RArrayOfIntS2DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const IntS2D &) const;
    bool AnyEqual(const ArrayOfIntS2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const IntS2D &) const;
    bool AllNotEqual(const ArrayOfIntS2D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const IntS2D &) const;
    const BoolS1D Equal(const ArrayOfIntS2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const IntS2D &) const;
    const BoolS1D NotEqual(const ArrayOfIntS2D &) const;

    friend class RWArrayOfIntS2DIter;
    friend class RArrayOfIntS2DIter;
protected:
    explicit ArrayOfIntS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfIntM2DIter class - Read / Write data iterator class for ArrayOfIntM2D class.

class ArrayOfIntM2D;                                    // forward reference


class RWArrayOfIntM2DIter
{
public:
    RWArrayOfIntM2DIter();
    RWArrayOfIntM2DIter(const RWArrayOfIntM2DIter &);
    ~RWArrayOfIntM2DIter();
    // Traversal operators
    RWArrayOfIntM2DIter &operator ++ ();
    RWArrayOfIntM2DIter &operator += (int);
    RWArrayOfIntM2DIter &operator -- ();
    RWArrayOfIntM2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfIntM2DIter &) const;
    bool operator != (const RWArrayOfIntM2DIter &) const;
    // Assignment operators
    RWArrayOfIntM2DIter &operator = (const RWArrayOfIntM2DIter &);    // copy another iterator
    RWArrayOfIntM2DIter &operator = (ArrayOfIntM2D &);  // iterator for read / write
    // Dref operator
    IntM2D &operator * ();                              // access for read / write
    const IntM2D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfIntM2DIter class - Read only data iterator class for ArrayOfIntM2D class.

class RArrayOfIntM2DIter
{
public:
    RArrayOfIntM2DIter();
    RArrayOfIntM2DIter(const RArrayOfIntM2DIter &);
    RArrayOfIntM2DIter(const RWArrayOfIntM2DIter &);
    ~RArrayOfIntM2DIter();
    // Traversal operators
    RArrayOfIntM2DIter &operator ++ ();
    RArrayOfIntM2DIter &operator += (int);
    RArrayOfIntM2DIter &operator -- ();
    RArrayOfIntM2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfIntM2DIter &) const;
    bool operator != (const RArrayOfIntM2DIter &) const;
    // Assignment operators
    RArrayOfIntM2DIter &operator = (const RArrayOfIntM2DIter &);    // copy another iterator
    RArrayOfIntM2DIter &operator = (const RWArrayOfIntM2DIter &);    // copy RW iterator
    RArrayOfIntM2DIter &operator = (const ArrayOfIntM2D &);    // iterator for read / write
    // Dref operator
    const IntM2D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfIntM2D class

class ArrayOfIntM2D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfIntM2D(int size = 0);               // default and initialization constructor, size only
    explicit ArrayOfIntM2D(int size, const IntM2D &val);    // initialization constructor, size and default
    explicit ArrayOfIntM2D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    explicit ArrayOfIntM2D(ArrayOfIntM2D &);            // non const copy constructor
    ArrayOfIntM2D(const ArrayOfIntM2D &);               // copy constructor
    ~ArrayOfIntM2D();                                   // destructor
    // Special operators
    IntM2D &operator [] (int);                          // read or write a location
    const IntM2D operator [] (int) const;               // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const IntM2D &) const;            // logical equal
    bool operator == (const ArrayOfIntM2D &) const;     // logical equal
    bool operator != (const IntM2D &) const;            // logical not equal
    bool operator != (const ArrayOfIntM2D &) const;     // logical not equal
    // Assignment operators
    ArrayOfIntM2D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    ArrayOfIntM2D &operator = (const IntM2D &);         // equal
    ArrayOfIntM2D &operator = (const ArrayOfIntM2D &);  // equal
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
    const ArrayOfIntM2D Slice(int start, int end) const;    // readable version
    ArrayOfIntM2D Slice(int start, int end);            // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const IntM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfIntM2DIter Begin();                  // read / write version
    const RArrayOfIntM2DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfIntM2DIter RBegin();                 // read / write version
    const RArrayOfIntM2DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const IntM2D &) const;
    bool AnyEqual(const ArrayOfIntM2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const IntM2D &) const;
    bool AllNotEqual(const ArrayOfIntM2D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const IntM2D &) const;
    const BoolS1D Equal(const ArrayOfIntM2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const IntM2D &) const;
    const BoolS1D NotEqual(const ArrayOfIntM2D &) const;

    friend class RWArrayOfIntM2DIter;
    friend class RArrayOfIntM2DIter;
protected:
    explicit ArrayOfIntM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfIntS3DIter class - Read / Write data iterator class for ArrayOfIntS3D class.

class ArrayOfIntS3D;                                    // forward reference


class RWArrayOfIntS3DIter
{
public:
    RWArrayOfIntS3DIter();
    RWArrayOfIntS3DIter(const RWArrayOfIntS3DIter &);
    ~RWArrayOfIntS3DIter();
    // Traversal operators
    RWArrayOfIntS3DIter &operator ++ ();
    RWArrayOfIntS3DIter &operator += (int);
    RWArrayOfIntS3DIter &operator -- ();
    RWArrayOfIntS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfIntS3DIter &) const;
    bool operator != (const RWArrayOfIntS3DIter &) const;
    // Assignment operators
    RWArrayOfIntS3DIter &operator = (const RWArrayOfIntS3DIter &);    // copy another iterator
    RWArrayOfIntS3DIter &operator = (ArrayOfIntS3D &);  // iterator for read / write
    // Dref operator
    IntS3D &operator * ();                              // access for read / write
    const IntS3D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfIntS3DIter class - Read only data iterator class for ArrayOfIntS3D class.

class RArrayOfIntS3DIter
{
public:
    RArrayOfIntS3DIter();
    RArrayOfIntS3DIter(const RArrayOfIntS3DIter &);
    RArrayOfIntS3DIter(const RWArrayOfIntS3DIter &);
    ~RArrayOfIntS3DIter();
    // Traversal operators
    RArrayOfIntS3DIter &operator ++ ();
    RArrayOfIntS3DIter &operator += (int);
    RArrayOfIntS3DIter &operator -- ();
    RArrayOfIntS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfIntS3DIter &) const;
    bool operator != (const RArrayOfIntS3DIter &) const;
    // Assignment operators
    RArrayOfIntS3DIter &operator = (const RArrayOfIntS3DIter &);    // copy another iterator
    RArrayOfIntS3DIter &operator = (const RWArrayOfIntS3DIter &);    // copy RW iterator
    RArrayOfIntS3DIter &operator = (const ArrayOfIntS3D &);    // iterator for read / write
    // Dref operator
    const IntS3D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfIntS3D class

class ArrayOfIntS3D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfIntS3D(int size = 0);               // default and initialization constructor, size only
    explicit ArrayOfIntS3D(int size, const IntS3D &val);    // initialization constructor, size and default
    explicit ArrayOfIntS3D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    explicit ArrayOfIntS3D(ArrayOfIntS3D &);            // non const copy constructor
    ArrayOfIntS3D(const ArrayOfIntS3D &);               // copy constructor
    ~ArrayOfIntS3D();                                   // destructor
    // Special operators
    IntS3D &operator [] (int);                          // read or write a location
    const IntS3D operator [] (int) const;               // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const IntS3D &) const;            // logical equal
    bool operator == (const ArrayOfIntS3D &) const;     // logical equal
    bool operator != (const IntS3D &) const;            // logical not equal
    bool operator != (const ArrayOfIntS3D &) const;     // logical not equal
    // Assignment operators
    ArrayOfIntS3D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    ArrayOfIntS3D &operator = (const IntS3D &);         // equal
    ArrayOfIntS3D &operator = (const ArrayOfIntS3D &);  // equal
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
    const ArrayOfIntS3D Slice(int start, int end) const;    // readable version
    ArrayOfIntS3D Slice(int start, int end);            // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const IntS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfIntS3DIter Begin();                  // read / write version
    const RArrayOfIntS3DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfIntS3DIter RBegin();                 // read / write version
    const RArrayOfIntS3DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const IntS3D &) const;
    bool AnyEqual(const ArrayOfIntS3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const IntS3D &) const;
    bool AllNotEqual(const ArrayOfIntS3D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const IntS3D &) const;
    const BoolS1D Equal(const ArrayOfIntS3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const IntS3D &) const;
    const BoolS1D NotEqual(const ArrayOfIntS3D &) const;

    friend class RWArrayOfIntS3DIter;
    friend class RArrayOfIntS3DIter;
protected:
    explicit ArrayOfIntS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfIntM3DIter class - Read / Write data iterator class for ArrayOfIntM3D class.

class ArrayOfIntM3D;                                    // forward reference


class RWArrayOfIntM3DIter
{
public:
    RWArrayOfIntM3DIter();
    RWArrayOfIntM3DIter(const RWArrayOfIntM3DIter &);
    ~RWArrayOfIntM3DIter();
    // Traversal operators
    RWArrayOfIntM3DIter &operator ++ ();
    RWArrayOfIntM3DIter &operator += (int);
    RWArrayOfIntM3DIter &operator -- ();
    RWArrayOfIntM3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfIntM3DIter &) const;
    bool operator != (const RWArrayOfIntM3DIter &) const;
    // Assignment operators
    RWArrayOfIntM3DIter &operator = (const RWArrayOfIntM3DIter &);    // copy another iterator
    RWArrayOfIntM3DIter &operator = (ArrayOfIntM3D &);  // iterator for read / write
    // Dref operator
    IntM3D &operator * ();                              // access for read / write
    const IntM3D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfIntM3DIter class - Read only data iterator class for ArrayOfIntM3D class.

class RArrayOfIntM3DIter
{
public:
    RArrayOfIntM3DIter();
    RArrayOfIntM3DIter(const RArrayOfIntM3DIter &);
    RArrayOfIntM3DIter(const RWArrayOfIntM3DIter &);
    ~RArrayOfIntM3DIter();
    // Traversal operators
    RArrayOfIntM3DIter &operator ++ ();
    RArrayOfIntM3DIter &operator += (int);
    RArrayOfIntM3DIter &operator -- ();
    RArrayOfIntM3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfIntM3DIter &) const;
    bool operator != (const RArrayOfIntM3DIter &) const;
    // Assignment operators
    RArrayOfIntM3DIter &operator = (const RArrayOfIntM3DIter &);    // copy another iterator
    RArrayOfIntM3DIter &operator = (const RWArrayOfIntM3DIter &);    // copy RW iterator
    RArrayOfIntM3DIter &operator = (const ArrayOfIntM3D &);    // iterator for read / write
    // Dref operator
    const IntM3D operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfIntM3D class

class ArrayOfIntM3D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfIntM3D(int size = 0);               // default and initialization constructor, size only
    explicit ArrayOfIntM3D(int size, const IntM3D &val);    // initialization constructor, size and default
    explicit ArrayOfIntM3D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    explicit ArrayOfIntM3D(ArrayOfIntM3D &);            // non const copy constructor
    ArrayOfIntM3D(const ArrayOfIntM3D &);               // copy constructor
    ~ArrayOfIntM3D();                                   // destructor
    // Special operators
    IntM3D &operator [] (int);                          // read or write a location
    const IntM3D operator [] (int) const;               // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const IntM3D &) const;            // logical equal
    bool operator == (const ArrayOfIntM3D &) const;     // logical equal
    bool operator != (const IntM3D &) const;            // logical not equal
    bool operator != (const ArrayOfIntM3D &) const;     // logical not equal
    // Assignment operators
    ArrayOfIntM3D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    ArrayOfIntM3D &operator = (const IntM3D &);         // equal
    ArrayOfIntM3D &operator = (const ArrayOfIntM3D &);  // equal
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
    const ArrayOfIntM3D Slice(int start, int end) const;    // readable version
    ArrayOfIntM3D Slice(int start, int end);            // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const IntM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfIntM3DIter Begin();                  // read / write version
    const RArrayOfIntM3DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfIntM3DIter RBegin();                 // read / write version
    const RArrayOfIntM3DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const IntM3D &) const;
    bool AnyEqual(const ArrayOfIntM3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const IntM3D &) const;
    bool AllNotEqual(const ArrayOfIntM3D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const IntM3D &) const;
    const BoolS1D Equal(const ArrayOfIntM3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const IntM3D &) const;
    const BoolS1D NotEqual(const ArrayOfIntM3D &) const;

    friend class RWArrayOfIntM3DIter;
    friend class RArrayOfIntM3DIter;
protected:
    explicit ArrayOfIntM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// Operators
IntS operator + (int, const IntS &);
IntS operator - (int, const IntS &);
IntS operator * (int, const IntS &);
IntS operator / (int, const IntS &);
IntS operator % (int, const IntS &);

IntS operator + (unsigned, const IntS &);
IntS operator - (unsigned, const IntS &);
IntS operator * (unsigned, const IntS &);
IntS operator / (unsigned, const IntS &);
IntS operator % (unsigned, const IntS &);

IntS operator + (int, const UnsignedS &);
IntS operator - (int, const UnsignedS &);
IntS operator * (int, const UnsignedS &);
IntS operator / (int, const UnsignedS &);
IntS operator % (int, const UnsignedS &);

IntS operator + (const UnsignedS &, int);
IntS operator - (const UnsignedS &, int);
IntS operator * (const UnsignedS &, int);
IntS operator / (const UnsignedS &, int);
IntS operator % (const UnsignedS &, int);

IntM operator + (int, const IntM &);
IntM operator - (int, const IntM &);
IntM operator * (int, const IntM &);
IntM operator / (int, const IntM &);
IntM operator % (int, const IntM &);

IntM operator + (unsigned, const IntM &);
IntM operator - (unsigned, const IntM &);
IntM operator * (unsigned, const IntM &);
IntM operator / (unsigned, const IntM &);
IntM operator % (unsigned, const IntM &);

IntM operator + (int, const UnsignedM &);
IntM operator - (int, const UnsignedM &);
IntM operator * (int, const UnsignedM &);
IntM operator / (int, const UnsignedM &);
IntM operator % (int, const UnsignedM &);

IntM operator + (const UnsignedM &, int);
IntM operator - (const UnsignedM &, int);
IntM operator * (const UnsignedM &, int);
IntM operator / (const UnsignedM &, int);
IntM operator % (const UnsignedM &, int);

IntM operator + (const IntS &, const IntM &);
IntM operator - (const IntS &, const IntM &);
IntM operator * (const IntS &, const IntM &);
IntM operator / (const IntS &, const IntM &);
IntM operator % (const IntS &, const IntM &);

// Cross-type operators
IntS operator + (const UnsignedS &, const IntS &);
IntS operator - (const UnsignedS &, const IntS &);
IntS operator * (const UnsignedS &, const IntS &);
IntS operator / (const UnsignedS &, const IntS &);
IntS operator % (const UnsignedS &, const IntS &);

IntS operator + (const IntS &, const UnsignedS &);
IntS operator - (const IntS &, const UnsignedS &);
IntS operator * (const IntS &, const UnsignedS &);
IntS operator / (const IntS &, const UnsignedS &);
IntS operator % (const IntS &, const UnsignedS &);

IntS operator + (const IntS &, unsigned);
IntS operator - (const IntS &, unsigned);
IntS operator * (const IntS &, unsigned);
IntS operator / (const IntS &, unsigned);
IntS operator % (const IntS &, unsigned);

IntM operator + (const UnsignedS &, const IntM &);
IntM operator - (const UnsignedS &, const IntM &);
IntM operator * (const UnsignedS &, const IntM &);
IntM operator / (const UnsignedS &, const IntM &);
IntM operator % (const UnsignedS &, const IntM &);

IntM operator + (const IntM &, const UnsignedS &);
IntM operator - (const IntM &, const UnsignedS &);
IntM operator * (const IntM &, const UnsignedS &);
IntM operator / (const IntM &, const UnsignedS &);
IntM operator % (const IntM &, const UnsignedS &);

IntM operator + (const UnsignedM &, const IntM &);
IntM operator - (const UnsignedM &, const IntM &);
IntM operator * (const UnsignedM &, const IntM &);
IntM operator / (const UnsignedM &, const IntM &);
IntM operator % (const UnsignedM &, const IntM &);

IntM operator + (const IntM &, const UnsignedM &);
IntM operator - (const IntM &, const UnsignedM &);
IntM operator * (const IntM &, const UnsignedM &);
IntM operator / (const IntM &, const UnsignedM &);
IntM operator % (const IntM &, const UnsignedM &);



// Array template constructors
template<size_t DIM>
IntS1D::IntS1D(const int (&arr)[DIM]) : BasicVar(SV_INT, SV_ARRAY_S1D)
{
    CResize(DIM,arr);
}

template<size_t DIM>
IntM1D::IntM1D(const int (&arr)[DIM]) : BasicVar(SV_INT, SV_ARRAY_M1D)
{
    CResize(DIM,arr);
}

template<size_t DIM1, size_t DIM2>
IntS2D::IntS2D(const int (&arr)[DIM1][DIM2]) : BasicVar(SV_INT, SV_ARRAY_S2D)
{
    CResize(DIM1,DIM2,reinterpret_cast<const int*>(arr));
}

template<size_t DIM1, size_t DIM2>
IntM2D::IntM2D(const int (&arr)[DIM1][DIM2]) : BasicVar(SV_INT, SV_ARRAY_M2D)
{
    CResize(DIM1,DIM2,reinterpret_cast<const int*>(arr));
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
IntS3D::IntS3D(const int (&arr)[DIM1][DIM2][DIM3]) : BasicVar(SV_INT, SV_ARRAY_S3D)
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const int*>(arr));
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
IntM3D::IntM3D(const int (&arr)[DIM1][DIM2][DIM3]) : BasicVar(SV_INT, SV_ARRAY_M3D)
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const int*>(arr));
}

// Array template operators
template<size_t DIM>
IntS1D &IntS1D::operator = (const int (&arr)[DIM])
{
    CResize(DIM,arr);
    return *this;
}

template<size_t DIM>
IntM1D & IntM1D::operator =(const int (&arr)[DIM])
{
    CResize(DIM,arr);
    return *this;
}

template<size_t DIM1, size_t DIM2>
IntS2D & IntS2D::operator =(const int (&arr)[DIM1][DIM2])
{
    CResize(DIM1,DIM2,reinterpret_cast<const int*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2>
IntM2D & IntM2D::operator =(const int (&arr)[DIM1][DIM2])
{
    CResize(DIM1,DIM2,reinterpret_cast<const int*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
IntS3D & IntS3D::operator =(const int (&arr)[DIM1][DIM2][DIM3])
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const int*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
IntM3D & IntM3D::operator =(const int (&arr)[DIM1][DIM2][DIM3])
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const int*>(arr));
    return *this;
}
} // namespace UTL

