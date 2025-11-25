#pragma once

#include "IntVars.h"

// ****************************** Unison ***************************************
// UnsignedVars.h
// Structured variable definitions for Unsigned classes.
// ****************************** Unison ***************************************




namespace UTL {

extern MagicVar UTL_VOID; // Predeclare UTL_VOID
// ***************************************************************************** 
// UnsignedS class


class UnsignedS : public BasicVar
{
public:

    // Administration
    UnsignedS(unsigned uval = 0);                       // default and initialization constructor
    explicit UnsignedS(const MagicVar &);                        // initialize with UTL_VOID, etc.
    UnsignedS(const UnsignedS &);                       // copy constructor
    explicit UnsignedS(const StringS &);                // Expr constructor
    ~UnsignedS();                                       // destructor

    // Unary operators

    UnsignedS &operator ++ ();                          // pre increment
    UnsignedS &operator -- ();                          // pre decrement
    const UnsignedS operator ~ () const;                // binary compliment

    // Arithmetic operators

    const UnsignedS operator + (unsigned) const;        // addition
    const UnsignedS operator + (const UnsignedS &) const;    // addition
    const UnsignedS operator - (unsigned) const;        // subtraction
    const UnsignedS operator - (const UnsignedS &) const;    // subtraction
    const UnsignedS operator * (unsigned) const;        // multiplication
    const UnsignedS operator * (const UnsignedS &) const;    // multiplication
    const UnsignedS operator / (unsigned) const;        // division
    const UnsignedS operator / (const UnsignedS &) const;    // division
    const UnsignedS operator % (unsigned) const;        // modulo
    const UnsignedS operator % (const UnsignedS &) const;    // modulo
    // Bitwise operators

    const UnsignedS operator << (unsigned) const;       // left shift
    const UnsignedS operator << (const UnsignedS &) const;    // left shift
    const UnsignedS operator >> (unsigned) const;       // right shift
    const UnsignedS operator >> (const UnsignedS &) const;    // right shift
    const UnsignedS operator & (unsigned) const;        // and
    const UnsignedS operator & (const UnsignedS &) const;    // and
    const UnsignedS operator | (unsigned) const;        // or
    const UnsignedS operator | (const UnsignedS &) const;    // or
    const UnsignedS operator ^ (unsigned) const;        // exclusive or
    const UnsignedS operator ^ (const UnsignedS &) const;    // exclusive or
    // Conditional operators

    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (unsigned) const;                  // logical equal
    bool operator == (const UnsignedS &) const;         // logical equal
    bool operator != (unsigned) const;                  // logical not equal
    bool operator != (const UnsignedS &) const;         // logical not equal
    bool operator < (unsigned) const;                   // logical less than
    bool operator < (const UnsignedS &) const;          // logical less than
    bool operator <= (unsigned) const;                  // logical less than or equal
    bool operator <= (const UnsignedS &) const;         // logical less than or equal
    bool operator > (unsigned) const;                   // logical greater than
    bool operator > (const UnsignedS &) const;          // logical greater than
    bool operator >= (unsigned) const;                  // logical greater than or equal
    bool operator >= (const UnsignedS &) const;         // logical greater than or equal
    // Assignment operators

    UnsignedS &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    UnsignedS &operator = (unsigned);                   // equal
    UnsignedS &operator = (const UnsignedS &);          // equal
    UnsignedS &operator += (unsigned);                  // plus equal
    UnsignedS &operator += (const UnsignedS &);         // plus equal
    UnsignedS &operator -= (unsigned);                  // minus equal
    UnsignedS &operator -= (const UnsignedS &);         // minus equal
    UnsignedS &operator *= (unsigned);                  // times equal
    UnsignedS &operator *= (const UnsignedS &);         // times equal
    UnsignedS &operator /= (unsigned);                  // divide equal
    UnsignedS &operator /= (const UnsignedS &);         // divide equal
    UnsignedS &operator %= (unsigned);                  // modulo equal
    UnsignedS &operator %= (const UnsignedS &);         // modulo equal
    UnsignedS &operator <<= (unsigned);                 // left shift equal
    UnsignedS &operator <<= (const UnsignedS &);        // left shift equal
    UnsignedS &operator >>= (unsigned);                 // right shift equal
    UnsignedS &operator >>= (const UnsignedS &);        // right shift equal
    UnsignedS &operator &= (unsigned);                  // and equal
    UnsignedS &operator &= (const UnsignedS &);         // and equal
    UnsignedS &operator |= (unsigned);                  // or equal
    UnsignedS &operator |= (const UnsignedS &);         // or equal
    UnsignedS &operator ^= (unsigned);                  // exclusive or equal
    UnsignedS &operator ^= (const UnsignedS &);         // exclusive or equal
    // Casting operators

    operator unsigned () const;                         // get an unsigned int back
    operator const IntS () const;                       // get an IntS back
    operator const FloatS () const;                     // get a FloatS back
    // Services
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S

    // rotate number of bits left through wordsize bits
    const UnsignedS RotateLeft(int bits, unsigned wordsize) const;
    // rotate number of bits right through wordsize bits
    const UnsignedS RotateRight(int bits, unsigned wordsize) const;

    UnsignedS & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((unsigned)v1);
    }


    // The following methods are provided because the compiler defines
    // constant values as an int which would normally require the user
    // to cast the const value. Example: (unsigned)10. These inline
    // methods do the cast for the user without any incurred performance.
    bool operator == (int v1) const
    {
        return operator == ((unsigned)v1);
    }
    bool operator != (int v1) const
    {
        return operator != ((unsigned)v1);
    }
    bool operator < (int v1) const
    {
        return operator < ((unsigned)v1);
    }
    bool operator <= (int v1) const
    {
        return operator <= ((unsigned)v1);
    }
    bool operator > (int v1) const
    {
        return operator > ((unsigned)v1);
    }
    bool operator >= (int v1) const
    {
        return operator >= ((unsigned)v1);
    }

    const UnsignedS operator << (int v1) const
    {
        return operator << ((unsigned)v1);
    }
    const UnsignedS operator >> (int v1) const
    {
        return operator >> ((unsigned)v1);
    }
    const UnsignedS operator & (int v1) const
    {
        return operator & ((unsigned)v1);
    }
    const UnsignedS operator | (int v1) const
    {
        return operator | ((unsigned)v1);
    }
    const UnsignedS operator ^ (int v1) const
    {
        return operator ^ ((unsigned)v1);
    }

    UnsignedS &operator = (int v1)
    {
        return operator = ((unsigned)v1);
    }
    UnsignedS &operator += (int v1)
    {
        return operator += ((unsigned)v1);
    }
    UnsignedS &operator -= (int v1)
    {
        return operator -= ((unsigned)v1);
    }
    UnsignedS &operator *= (int v1)
    {
        return operator *= ((unsigned)v1);
    }
    UnsignedS &operator /= (int v1)
    {
        return operator /= ((unsigned)v1);
    }
    UnsignedS &operator %= (int v1)
    {
        return operator %= ((unsigned)v1);
    }
    UnsignedS &operator <<= (int v1)
    {
        return operator <<= ((unsigned)v1);
    }
    UnsignedS &operator >>= (int v1)
    {
        return operator >>= ((unsigned)v1);
    }
    UnsignedS &operator &= (int v1)
    {
        return operator &= ((unsigned)v1);
    }
    UnsignedS &operator |= (int v1)
    {
       return operator |= ((unsigned)v1);
    }
    UnsignedS &operator ^= (int v1)
    {
        return operator ^= ((unsigned)v1);
    }

    UnsignedS &operator = (const IntS & v1)
    {
        if(v1.Valid())
            return operator = ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    UnsignedS &operator = (const StringS &);
    UnsignedS &operator += (const IntS & v1)
    {
        if(v1.Valid())
            return operator += ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    UnsignedS &operator -= (const IntS & v1)
    {
        if(v1.Valid())
            return operator -= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    UnsignedS &operator *= (const IntS & v1)
    {
        if(v1.Valid())
            return operator *= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    UnsignedS &operator /= (const IntS & v1)
    {
        if(v1.Valid())
            return operator /= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    UnsignedS &operator %= (const IntS & v1)
    {
        if(v1.Valid())
            return operator %= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    UnsignedS &operator <<= (const IntS & v1)
    {
        if(v1.Valid())
            return operator <<= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    UnsignedS &operator >>= (const IntS & v1)
    {
        if(v1.Valid())
            return operator >>= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    UnsignedS &operator &= (const IntS & v1)
    {
        if(v1.Valid())
            return operator &= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    UnsignedS &operator |= (const IntS & v1)
    {
        if(v1.Valid())
            return operator |= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    UnsignedS &operator ^= (const IntS & v1)
    {
        if(v1.Valid())
            return operator ^= ((unsigned)(int)v1);
        return operator = (UTL_VOID);   
    }
    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_SCALAR_S;
protected:
    explicit UnsignedS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// UnsignedM class

class UnsignedM : public BasicVar
{
public:
    // Administration

    UnsignedM();
    UnsignedM(unsigned ival);                           // initialization constructor
    UnsignedM(const UnsignedS &);                       // initialization constructor
    explicit UnsignedM(const MagicVar &);                        // initialize with UTL_VOID, etc.
    UnsignedM(const UnsignedM &);                       // copy constructor
    explicit UnsignedM(const StringS &);                // Expr constructor
    ~UnsignedM();                                       // destructor


    // Special operators
    UnsignedSRef operator [] (SITE);                    // access to data on specified site
    const UnsignedS operator [] (SITE) const;                 // safe access version for reading
    // Unary operators
    UnsignedM &operator ++ ();                          // pre increment
    UnsignedM &operator -- ();                          // pre decrement
    const UnsignedM operator ~ () const;                // binary compliment
    // Arithmetic operators

    const UnsignedM operator + (unsigned) const;        // addition
    const UnsignedM operator + (const UnsignedS &) const;    // addition
    const UnsignedM operator + (const UnsignedM &) const;    // addition
    const UnsignedM operator - (unsigned) const;        // subtraction
    const UnsignedM operator - (const UnsignedS &) const;    // subtraction
    const UnsignedM operator - (const UnsignedM &) const;    // subtraction
    const UnsignedM operator * (unsigned) const;        // multiplication
    const UnsignedM operator * (const UnsignedS &) const;    // multiplication
    const UnsignedM operator * (const UnsignedM &) const;    // multiplication
    const UnsignedM operator / (unsigned) const;        // division
    const UnsignedM operator / (const UnsignedS &) const;    // division
    const UnsignedM operator / (const UnsignedM &) const;    // division
    const UnsignedM operator % (unsigned) const;        // modulo
    const UnsignedM operator % (const UnsignedS &) const;    // modulo
    const UnsignedM operator % (const UnsignedM &) const;    // modulo
    // Bitwise operators

    const UnsignedM operator << (unsigned) const;       // left shift
    const UnsignedM operator << (const UnsignedS &) const;    // left shift
    const UnsignedM operator << (const UnsignedM &) const;    // left shift
    const UnsignedM operator >> (unsigned) const;       // right shift
    const UnsignedM operator >> (const UnsignedS &) const;    // right shift
    const UnsignedM operator >> (const UnsignedM &) const;    // right shift
    const UnsignedM operator & (unsigned) const;        // and
    const UnsignedM operator & (const UnsignedS &) const;    // and
    const UnsignedM operator & (const UnsignedM &) const;    // and
    const UnsignedM operator | (unsigned) const;        // or
    const UnsignedM operator | (const UnsignedS &) const;    // or
    const UnsignedM operator | (const UnsignedM &) const;    // or
    const UnsignedM operator ^ (unsigned) const;        // exclusive or
    const UnsignedM operator ^ (const UnsignedS &) const;    // exclusive or
    const UnsignedM operator ^ (const UnsignedM &) const;    // exclusive or
    // Conditional operators

    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (unsigned) const;                  // logical equal
    bool operator == (const UnsignedS &) const;         // logical equal
    bool operator == (const UnsignedM &) const;         // logical equal
    bool operator != (unsigned) const;                  // logical not equal
    bool operator != (const UnsignedS &) const;         // logical not equal
    bool operator != (const UnsignedM &) const;         // logical not equal
    bool operator < (unsigned) const;                   // logical less than
    bool operator < (const UnsignedS &) const;          // logical less than
    bool operator < (const UnsignedM &) const;          // logical less than
    bool operator <= (unsigned) const;                  // logical less than or equal
    bool operator <= (const UnsignedS &) const;         // logical less than or equal
    bool operator <= (const UnsignedM &) const;         // logical less than or equal
    bool operator > (unsigned) const;                   // logical greater than
    bool operator > (const UnsignedS &) const;          // logical greater than
    bool operator > (const UnsignedM &) const;          // logical greater than
    bool operator >= (unsigned) const;                  // logical greater than or equal
    bool operator >= (const UnsignedS &) const;         // logical greater than or equal
    bool operator >= (const UnsignedM &) const;         // logical greater than or equal
    // Assignment operators

    UnsignedM &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    UnsignedM &operator = (unsigned);                   // equal
    UnsignedM &operator = (const UnsignedS &);          // equal
    UnsignedM &operator = (const UnsignedM &);          // equal
    UnsignedM &operator += (unsigned);                  // plus equal
    UnsignedM &operator += (const UnsignedS &);         // plus equal
    UnsignedM &operator += (const UnsignedM &);         // plus equal
    UnsignedM &operator -= (unsigned);                  // minus equal
    UnsignedM &operator -= (const UnsignedS &);         // minus equal
    UnsignedM &operator -= (const UnsignedM &);         // minus equal
    UnsignedM &operator *= (unsigned);                  // times equal
    UnsignedM &operator *= (const UnsignedS &);         // times equal
    UnsignedM &operator *= (const UnsignedM &);         // times equal
    UnsignedM &operator /= (unsigned);                  // divide equal
    UnsignedM &operator /= (const UnsignedS &);         // divide equal
    UnsignedM &operator /= (const UnsignedM &);         // divide equal
    UnsignedM &operator %= (unsigned);                  // modulo equal
    UnsignedM &operator %= (const UnsignedS &);         // modulo equal
    UnsignedM &operator %= (const UnsignedM &);         // modulo equal
    UnsignedM &operator <<= (unsigned);                 // left shift equal
    UnsignedM &operator <<= (const UnsignedS &);        // left shift equal
    UnsignedM &operator <<= (const UnsignedM &);        // left shift equal
    UnsignedM &operator >>= (unsigned);                 // right shift equal
    UnsignedM &operator >>= (const UnsignedS &);        // right shift equal
    UnsignedM &operator >>= (const UnsignedM &);        // right shift equal
    UnsignedM &operator &= (unsigned);                  // and equal
    UnsignedM &operator &= (const UnsignedS &);         // and equal
    UnsignedM &operator &= (const UnsignedM &);         // and equal
    UnsignedM &operator |= (unsigned);                  // or equal
    UnsignedM &operator |= (const UnsignedS &);         // or equal
    UnsignedM &operator |= (const UnsignedM &);         // or equal
    UnsignedM &operator ^= (unsigned);                  // exclusive or equal
    UnsignedM &operator ^= (const UnsignedS &);         // exclusive or equal
    UnsignedM &operator ^= (const UnsignedM &);         // exclusive or equal
    // Casting operators

    operator const IntM () const;                       // get an Int back
    operator const FloatM () const;                     // get a Float back
    // Services
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S

    // rotate number of bits left through wordsize bits
    const UnsignedM RotateLeft(int bits, unsigned wordsize) const;
    // rotate number of bits right through wordsize bits
    const UnsignedM RotateRight(int bits, unsigned wordsize) const;
    // Conditional operators

    // returns true if value in any site is equal to same
    // site on the specified variable.
    bool AnyEqual(const UnsignedM &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    bool AllNotEqual(const UnsignedM &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    bool AnyLess(const UnsignedM &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    bool AnyLessOrEqual(const UnsignedM &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    bool AnyGreater(const UnsignedM &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    bool AnyGreaterOrEqual(const UnsignedM &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    const BoolM Equal(const UnsignedM &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    const BoolM NotEqual(const UnsignedM &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    const BoolM Less(const UnsignedM &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    const BoolM LessOrEqual(const UnsignedM &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    const BoolM Greater(const UnsignedM &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    const BoolM GreaterOrEqual(const UnsignedM &) const;


    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const UnsignedM &);


    UnsignedM & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((unsigned)v1);
    }

    // The following methods are provided because the compiler defines
    // constant values as an int which would normally require the user
    // to cast the const value. Example: (unsigned)10. These inline
    // methods do the cast for the user without any incurred performance.

    bool operator == (int v1) const
    {
        return operator == ((unsigned)v1);
    }
    bool operator != (int v1) const
    {
        return operator != ((unsigned)v1);
    }
    bool operator < (int v1) const
    {
        return operator < ((unsigned)v1);
    }
    bool operator <= (int v1) const
    {
        return operator <= ((unsigned)v1);
    }
    bool operator > (int v1) const
    {
        return operator > ((unsigned)v1);
    }
    bool operator >= (int v1) const
    {
        return operator >= ((unsigned)v1);
    }

    const UnsignedM operator << (int v1) const
    {
        return operator << ((unsigned)v1);
    }
    const UnsignedM operator >> (int v1) const
    {
        return operator >> ((unsigned)v1);
    }
    const UnsignedM operator & (int v1) const
    {
        return operator & ((unsigned)v1);
    }
    const UnsignedM operator | (int v1) const
    {
        return operator | ((unsigned)v1);
    }
    const UnsignedM operator ^ (int v1) const
    {
        return operator ^ ((unsigned)v1);
    }

    UnsignedM &operator = (int v1)
    {
        return operator = ((unsigned)v1);
    }
    UnsignedM &operator = (const StringS &);
    UnsignedM &operator += (int v1)
    {
        return operator += ((unsigned)v1);
    }
    UnsignedM &operator -= (int v1)
    {
        return operator -= ((unsigned)v1);
    }
    UnsignedM &operator *= (int v1)
    {
        return operator *= ((unsigned)v1);
    }
    UnsignedM &operator /= (int v1)
    {
        return operator /= ((unsigned)v1);
    }
    UnsignedM &operator %= (int v1)
    {
        return operator %= ((unsigned)v1);
    }
    UnsignedM &operator <<= (int v1)
    {
        return operator <<= ((unsigned)v1);
    }
    UnsignedM &operator >>= (int v1)
    {
        return operator >>= ((unsigned)v1);
    }
    UnsignedM &operator &= (int v1)
    {
        return operator &= ((unsigned)v1);
    }
    UnsignedM &operator |= (int v1)
    {
        return operator |= ((unsigned)v1);
    }
    UnsignedM &operator ^= (int v1)
    {
        return operator ^= ((unsigned)v1);
    }
    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_SCALAR_M;
protected:
    explicit UnsignedM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// ***************************************************************************** 
// RWUnsignedS1DIter class - Read / Write data iterator class for UnsignedS1D class.

class UnsignedS1D;                                      // forward reference


class RWUnsignedS1DIter : public RWIterBase<unsigned>
{
public:
    RWUnsignedS1DIter() : RWIterBase<unsigned>() {}
    RWUnsignedS1DIter(const RWUnsignedS1DIter & ot) : RWIterBase<unsigned>(ot) {}
    // Assignment operators
    SV_ITER_INHERIT_ASSIGN(RWUnsignedS1DIter, RWIterBase<unsigned>);
    RWUnsignedS1DIter &operator = (UnsignedS1D &);      // iterator for read / write
};

// ***************************************************************************** 
// RUnsignedS1DIter class - Read only data iterator class for UnsignedS1D class.

class RUnsignedS1DIter : public RIterBase<unsigned>
{
public:
    RUnsignedS1DIter() : RIterBase<unsigned>() {}
    RUnsignedS1DIter(const RUnsignedS1DIter & ot) : RIterBase<unsigned>(ot) {}
    RUnsignedS1DIter(const RWUnsignedS1DIter & ot) : RIterBase<unsigned>(ot) {}
    // Assignment operators
    SV_ITER_INHERIT_ASSIGN(RUnsignedS1DIter, RIterBase<unsigned>);
    RUnsignedS1DIter &operator = (const UnsignedS1D &); // iterator for read
};

// ***************************************************************************** 
// UnsignedS1D class

class UnsignedS1D : public BasicVar
{
public:
    // Administration
    explicit UnsignedS1D(int size = 0);                 // default and initialization constructor, size only
    explicit UnsignedS1D(int size, unsigned ival);      // initialization constructor, size and default
    explicit UnsignedS1D(const StringS &);              // Expr constructor
    explicit UnsignedS1D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    UnsignedS1D(const UnsignedS1D &);                   // copy constructor
    template<size_t DIM>
    UnsignedS1D(const unsigned (&arr)[DIM]);            // Static C array constructor
    ~UnsignedS1D();                                     // destructor

    // Special operators
    unsigned &operator [] (int);                        // read or write a location
    unsigned operator [] (int) const;             // read a location
    // Unary operators
    UnsignedS1D &operator ++ ();                        // pre increment
    UnsignedS1D &operator -- ();                        // pre decrement
    const UnsignedS1D operator ~ () const;              // binary compliment
    // Arithmetic operators
    const UnsignedS1D operator + (unsigned) const;      // addition
    const UnsignedS1D operator + (const UnsignedS1D &) const;    // addition
    const UnsignedS1D operator - (unsigned) const;      // subtraction
    const UnsignedS1D operator - (const UnsignedS1D &) const;    // subtraction
    const UnsignedS1D operator * (unsigned) const;      // multiplication
    const UnsignedS1D operator * (const UnsignedS1D &) const;    // multiplication
    const UnsignedS1D operator / (unsigned) const;      // division
    const UnsignedS1D operator / (const UnsignedS1D &) const;    // division
    const UnsignedS1D operator % (unsigned) const;      // modulo
    const UnsignedS1D operator % (const UnsignedS1D &) const;    // modulo
    // Bitwise operators
    const UnsignedS1D operator << (unsigned) const;     // left shift
    const UnsignedS1D operator << (const UnsignedS1D &) const;    // left shift
    const UnsignedS1D operator >> (unsigned) const;     // right shift
    const UnsignedS1D operator >> (const UnsignedS1D &) const;    // right shift
    const UnsignedS1D operator & (unsigned) const;      // and
    const UnsignedS1D operator & (const UnsignedS1D &) const;    // and
    const UnsignedS1D operator | (unsigned) const;      // or
    const UnsignedS1D operator | (const UnsignedS1D &) const;    // or
    const UnsignedS1D operator ^ (unsigned) const;      // exclusive or
    const UnsignedS1D operator ^ (const UnsignedS1D &) const;    // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (unsigned) const;                  // logical equal
    bool operator == (const UnsignedS1D &) const;       // logical equal
    bool operator != (unsigned) const;                  // logical not equal
    bool operator != (const UnsignedS1D &) const;       // logical not equal
    bool operator < (unsigned) const;                   // logical less than
    bool operator < (const UnsignedS1D &) const;        // logical less than
    bool operator <= (unsigned) const;                  // logical less than or equal
    bool operator <= (const UnsignedS1D &) const;       // logical less than or equal
    bool operator > (unsigned) const;                   // logical greater than
    bool operator > (const UnsignedS1D &) const;        // logical greater than
    bool operator >= (unsigned) const;                  // logical greater than or equal
    bool operator >= (const UnsignedS1D &) const;       // logical greater than or equal
    // Assignment operators
    UnsignedS1D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    UnsignedS1D &operator = (unsigned);                 // equal
    UnsignedS1D &operator = (const UnsignedS1D &);      // equal
    UnsignedS1D &operator = (const StringS &);
    template<size_t DIM>
    UnsignedS1D &operator = (const unsigned (&arr)[DIM]); // Static C array constructor
    UnsignedS1D &operator += (unsigned);                // plus equal
    UnsignedS1D &operator += (const UnsignedS1D &);     // plus equal
    UnsignedS1D &operator -= (unsigned);                // minus equal
    UnsignedS1D &operator -= (const UnsignedS1D &);     // minus equal
    UnsignedS1D &operator *= (unsigned);                // times equal
    UnsignedS1D &operator *= (const UnsignedS1D &);     // times equal
    UnsignedS1D &operator /= (unsigned);                // divide equal
    UnsignedS1D &operator /= (const UnsignedS1D &);     // divide equal
    UnsignedS1D &operator %= (unsigned);                // modulo equal
    UnsignedS1D &operator %= (const UnsignedS1D &);     // modulo equal
    UnsignedS1D &operator <<= (unsigned);               // left shift equal
    UnsignedS1D &operator <<= (const UnsignedS1D &);    // left shift equal
    UnsignedS1D &operator >>= (unsigned);               // right shift equal
    UnsignedS1D &operator >>= (const UnsignedS1D &);    // right shift equal
    UnsignedS1D &operator &= (unsigned);                // and equal
    UnsignedS1D &operator &= (const UnsignedS1D &);     // and equal
    UnsignedS1D &operator |= (unsigned);                // or equal
    UnsignedS1D &operator |= (const UnsignedS1D &);     // or equal
    UnsignedS1D &operator ^= (unsigned);                // exclusive or equal
    UnsignedS1D &operator ^= (const UnsignedS1D &);     // exclusive or equal
    // Casting operators
    operator const IntS1D () const;                     // get an Int array back
    operator const FloatS1D () const;                   // get a Float array back
    // Services
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // rotate number of bits left through wordsize bits
    const UnsignedS1D RotateLeft(int bits, unsigned wordsize) const;
    // rotate number of bits right through wordsize bits
    const UnsignedS1D RotateRight(int bits, unsigned wordsize) const;
    // get a slice of the major dimension
    UnsignedS1D Slice(int start, int end) const;        // readable version
    UnsignedS1DRef Slice(int start, int end);           // read - write version
    // get the size of the array
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWUnsignedS1DIter Begin();                    // read / write version
    const RUnsignedS1DIter Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    const RWUnsignedS1DIter RBegin();                   // read / write version
    const RUnsignedS1DIter RBegin() const;              // read only version
    // returns true if value is equal in any element.
    bool AnyEqual(unsigned) const;
    bool AnyEqual(const UnsignedS1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(unsigned) const;
    bool AllNotEqual(const UnsignedS1D &) const;
    // returns true if value is less in any element.
    bool AnyLess(unsigned) const;
    bool AnyLess(const UnsignedS1D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(unsigned) const;
    bool AnyLessOrEqual(const UnsignedS1D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(unsigned) const;
    bool AnyGreater(const UnsignedS1D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(unsigned) const;
    bool AnyGreaterOrEqual(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for equal per index
    const BoolS1D Equal(unsigned) const;
    const BoolS1D Equal(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    const BoolS1D NotEqual(unsigned) const;
    const BoolS1D NotEqual(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for less than per index
    const BoolS1D Less(unsigned) const;
    const BoolS1D Less(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    const BoolS1D LessOrEqual(unsigned) const;
    const BoolS1D LessOrEqual(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    const BoolS1D Greater(unsigned) const;
    const BoolS1D Greater(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    const BoolS1D GreaterOrEqual(unsigned) const;
    const BoolS1D GreaterOrEqual(const UnsignedS1D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    void GetPointers(unsigned *& start, unsigned *& end);
    void GetPointers(const unsigned *& start, const unsigned *& end) const;

    UnsignedS1D & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((unsigned)v1);
    }

    // The following methods are provided because the compiler defines
    // constant values as an int which would normally require the user
    // to cast the const value. Example: (unsigned)10. These inline
    // methods do the cast for the user without any incurred performance.
    bool operator == (int v1) const
    {
        return operator == ((unsigned)v1);
    }
    bool operator != (int v1) const
    {
        return operator != ((unsigned)v1);
    }
    bool operator < (int v1) const
    {
        return operator < ((unsigned)v1);
    }
    bool operator <= (int v1) const
    {
        return operator <= ((unsigned)v1);
    }
    bool operator > (int v1) const
    {
        return operator > ((unsigned)v1);
    }
    bool operator >= (int v1) const
    {
        return operator >= ((unsigned)v1);
    }
    const UnsignedS1D operator + (int v1) const
    {
        return operator + ((unsigned)v1);
    }
    const UnsignedS1D operator - (int v1) const
    {
        return operator - ((unsigned)v1);
    }
    const UnsignedS1D operator * (int v1) const
    {
        return operator * ((unsigned)v1);
    }
    const UnsignedS1D operator / (int v1) const
    {
        return operator / ((unsigned)v1);
    }
    const UnsignedS1D operator % (int v1) const
    {
        return operator % ((unsigned)v1);
    }
    const UnsignedS1D operator << (int v1) const
    {
        return operator << ((unsigned)v1);
    }
    const UnsignedS1D operator >> (int v1) const
    {
        return operator >> ((unsigned)v1);
    }
    const UnsignedS1D operator & (int v1) const
    {
        return operator & ((unsigned)v1);
    }
    const UnsignedS1D operator | (int v1) const
    {
        return operator | ((unsigned)v1);
    }
    const UnsignedS1D operator ^ (int v1) const
    {
        return operator ^ ((unsigned)v1);
    }
    UnsignedS1D &operator = (int v1)
    {
        return operator = ((unsigned)v1);
    }
    UnsignedS1D &operator += (int v1)
    {
        return operator += ((unsigned)v1);
    }
    UnsignedS1D &operator -= (int v1)
    {
        return operator -= ((unsigned)v1);
    }
    UnsignedS1D &operator *= (int v1)
    {
        return operator *= ((unsigned)v1);
    }
    UnsignedS1D &operator /= (int v1)
    {
        return operator /= ((unsigned)v1);
    }
    UnsignedS1D &operator %= (int v1)
    {
        return operator %= ((unsigned)v1);
    }
    UnsignedS1D &operator <<= (int v1)
    {
        return operator <<= ((unsigned)v1);
    }
    UnsignedS1D &operator >>= (int v1)
    {
        return operator >>= ((unsigned)v1);
    }
    UnsignedS1D &operator &= (int v1)
    {
        return operator &= ((unsigned)v1);
    }
    UnsignedS1D &operator |= (int v1)
    {
        return operator |= ((unsigned)v1);
    }
    UnsignedS1D &operator ^= (int v1)
    {
        return operator ^= ((unsigned)v1);
    }

    friend class RWUnsignedS1DIter;
    friend class RUnsignedS1DIter;
    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_ARRAY_S1D;
protected:
    explicit UnsignedS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, const unsigned *);
};

// ***************************************************************************** 
// UnsignedM1D class


class UnsignedM1D : public BasicVar
{
public:
    // Administration
    explicit UnsignedM1D(int size = 0);                 // default and initialization constructor, size only
    explicit UnsignedM1D(int size, unsigned val);       // initialization constructor, size and default
    explicit UnsignedM1D(int size, const UnsignedM &);  // initialization constructor, size and default
    explicit UnsignedM1D(const StringS &);              // Expr constructor
    UnsignedM1D(const UnsignedS1D &);                   // initialization constructor from S1D
    explicit UnsignedM1D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    UnsignedM1D(const UnsignedM1D &);                   // copy constructor
    template<size_t DIM>
    UnsignedM1D(const unsigned (&arr)[DIM]);            // Static C array constructor
    ~UnsignedM1D();                                     // destructor
    // Special operators
    const UnsignedM operator [] (int) const;                  // read a location
    UnsignedS1DRef operator [] (SITE);                  // access to data on specified site
    const UnsignedS1D operator [] (SITE) const;               // safe access version for reading
    // Unary operators
    UnsignedM1D &operator ++ ();                        // pre increment
    UnsignedM1D &operator -- ();                        // pre decrement
    const UnsignedM1D operator ~ () const;              // binary compliment
    // Arithmetic operators
    const UnsignedM1D operator + (unsigned) const;      // addition
    const UnsignedM1D operator + (const UnsignedM &) const;    // addition
    const UnsignedM1D operator + (const UnsignedS1D &) const;    // addition
    const UnsignedM1D operator + (const UnsignedM1D &) const;    // addition
    const UnsignedM1D operator - (unsigned) const;      // subtraction
    const UnsignedM1D operator - (const UnsignedM &) const;    // subtraction
    const UnsignedM1D operator - (const UnsignedS1D &) const;    // subtraction
    const UnsignedM1D operator - (const UnsignedM1D &) const;    // subtraction
    const UnsignedM1D operator * (unsigned) const;      // multiplication
    const UnsignedM1D operator * (const UnsignedM &) const;    // multiplication
    const UnsignedM1D operator * (const UnsignedS1D &) const;    // multiplication
    const UnsignedM1D operator * (const UnsignedM1D &) const;    // multiplication
    const UnsignedM1D operator / (unsigned) const;      // division
    const UnsignedM1D operator / (const UnsignedM &) const;    // division
    const UnsignedM1D operator / (const UnsignedS1D &) const;    // division
    const UnsignedM1D operator / (const UnsignedM1D &) const;    // division
    const UnsignedM1D operator % (unsigned) const;      // modulo
    const UnsignedM1D operator % (const UnsignedM &) const;    // modulo
    const UnsignedM1D operator % (const UnsignedS1D &) const;    // modulo
    const UnsignedM1D operator % (const UnsignedM1D &) const;    // modulo
    // Bitwise operators
    const UnsignedM1D operator << (unsigned) const;     // left shift
    const UnsignedM1D operator << (const UnsignedM &) const;    // left shift
    const UnsignedM1D operator << (const UnsignedS1D &) const;    // left shift
    const UnsignedM1D operator << (const UnsignedM1D &) const;    // left shift
    const UnsignedM1D operator >> (unsigned) const;     // right shift
    const UnsignedM1D operator >> (const UnsignedM &) const;    // right shift
    const UnsignedM1D operator >> (const UnsignedS1D &) const;    // right shift
    const UnsignedM1D operator >> (const UnsignedM1D &) const;    // right shift
    const UnsignedM1D operator & (unsigned) const;      // and
    const UnsignedM1D operator & (const UnsignedM &) const;    // and
    const UnsignedM1D operator & (const UnsignedS1D &) const;    // and
    const UnsignedM1D operator & (const UnsignedM1D &) const;    // and
    const UnsignedM1D operator | (unsigned) const;      // or
    const UnsignedM1D operator | (const UnsignedM &) const;    // or
    const UnsignedM1D operator | (const UnsignedS1D &) const;    // or
    const UnsignedM1D operator | (const UnsignedM1D &) const;    // or
    const UnsignedM1D operator ^ (unsigned) const;      // exclusive or
    const UnsignedM1D operator ^ (const UnsignedM &) const;    // exclusive or
    const UnsignedM1D operator ^ (const UnsignedS1D &) const;    // exclusive or
    const UnsignedM1D operator ^ (const UnsignedM1D &) const;    // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (unsigned) const;                  // logical equal
    bool operator == (const UnsignedM &) const;         // logical equal
    bool operator == (const UnsignedS1D &) const;       // logical equal
    bool operator == (const UnsignedM1D &) const;       // logical equal
    bool operator != (unsigned) const;                  // logical not equal
    bool operator != (const UnsignedM &) const;         // logical not equal
    bool operator != (const UnsignedS1D &) const;       // logical not equal
    bool operator != (const UnsignedM1D &) const;       // logical not equal
    bool operator < (unsigned) const;                   // logical less than
    bool operator < (const UnsignedM &) const;          // logical less than
    bool operator < (const UnsignedS1D &) const;        // logical less than
    bool operator < (const UnsignedM1D &) const;        // logical less than
    bool operator <= (unsigned) const;                  // logical less than or equal
    bool operator <= (const UnsignedM &) const;         // logical less than or equal
    bool operator <= (const UnsignedS1D &) const;       // logical less than or equal
    bool operator <= (const UnsignedM1D &) const;       // logical less than or equal
    bool operator > (unsigned) const;                   // logical greater than
    bool operator > (const UnsignedM &) const;          // logical greater than
    bool operator > (const UnsignedS1D &) const;        // logical greater than
    bool operator > (const UnsignedM1D &) const;        // logical greater than
    bool operator >= (unsigned) const;                  // logical greater than or equal
    bool operator >= (const UnsignedM &) const;         // logical greater than or equal
    bool operator >= (const UnsignedS1D &) const;       // logical greater than or equal
    bool operator >= (const UnsignedM1D &) const;       // logical greater than or equal
    // Assignment operators
    UnsignedM1D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    UnsignedM1D &operator = (unsigned);                 // equal
    UnsignedM1D &operator = (const UnsignedM &);        // equal
    UnsignedM1D &operator = (const UnsignedS1D &);      // equal
    UnsignedM1D &operator = (const UnsignedM1D &);      // equal
    UnsignedM1D &operator = (const StringS &);
    template<size_t DIM>
    UnsignedM1D &operator = (const unsigned (&arr)[DIM]); // Static C array constructor
    UnsignedM1D &operator += (unsigned);                // plus equal
    UnsignedM1D &operator += (const UnsignedM &);       // plus equal
    UnsignedM1D &operator += (const UnsignedS1D &);     // plus equal
    UnsignedM1D &operator += (const UnsignedM1D &);     // plus equal
    UnsignedM1D &operator -= (unsigned);                // minus equal
    UnsignedM1D &operator -= (const UnsignedM &);       // minus equal
    UnsignedM1D &operator -= (const UnsignedS1D &);     // minus equal
    UnsignedM1D &operator -= (const UnsignedM1D &);     // minus equal
    UnsignedM1D &operator *= (unsigned);                // times equal
    UnsignedM1D &operator *= (const UnsignedM &);       // times equal
    UnsignedM1D &operator *= (const UnsignedS1D &);     // times equal
    UnsignedM1D &operator *= (const UnsignedM1D &);     // times equal
    UnsignedM1D &operator /= (unsigned);                // divide equal
    UnsignedM1D &operator /= (const UnsignedM &);       // divide equal
    UnsignedM1D &operator /= (const UnsignedS1D &);     // divide equal
    UnsignedM1D &operator /= (const UnsignedM1D &);     // divide equal
    UnsignedM1D &operator %= (unsigned);                // modulo equal
    UnsignedM1D &operator %= (const UnsignedM &);       // modulo equal
    UnsignedM1D &operator %= (const UnsignedS1D &);     // modulo equal
    UnsignedM1D &operator %= (const UnsignedM1D &);     // modulo equal
    UnsignedM1D &operator <<= (unsigned);               // left shift equal
    UnsignedM1D &operator <<= (const UnsignedM &);      // left shift equal
    UnsignedM1D &operator <<= (const UnsignedS1D &);    // left shift equal
    UnsignedM1D &operator <<= (const UnsignedM1D &);    // left shift equal
    UnsignedM1D &operator >>= (unsigned);               // right shift equal
    UnsignedM1D &operator >>= (const UnsignedM &);      // right shift equal
    UnsignedM1D &operator >>= (const UnsignedS1D &);    // right shift equal
    UnsignedM1D &operator >>= (const UnsignedM1D &);    // right shift equal
    UnsignedM1D &operator &= (unsigned);                // and equal
    UnsignedM1D &operator &= (const UnsignedM &);       // and equal
    UnsignedM1D &operator &= (const UnsignedS1D &);     // and equal
    UnsignedM1D &operator &= (const UnsignedM1D &);     // and equal
    UnsignedM1D &operator |= (unsigned);                // or equal
    UnsignedM1D &operator |= (const UnsignedM &);       // or equal
    UnsignedM1D &operator |= (const UnsignedS1D &);     // or equal
    UnsignedM1D &operator |= (const UnsignedM1D &);     // or equal
    UnsignedM1D &operator ^= (unsigned);                // exclusive or equal
    UnsignedM1D &operator ^= (const UnsignedM &);       // exclusive or equal
    UnsignedM1D &operator ^= (const UnsignedS1D &);     // exclusive or equal
    UnsignedM1D &operator ^= (const UnsignedM1D &);     // exclusive or equal
    // Casting operators
    operator const IntM1D () const;                     // get an Int array back
    operator const FloatM1D () const;                   // get a Float array back
    // Services
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    UnsignedM1D Slice(int start, int end) const;
    UnsignedM1D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    UnsignedM1DRef Slice(int start, int end);
    UnsignedM1DRef Slice(const IntM & start, const IntM & end);
    // get the size of the array
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resize or
    // initialize new cells with val on realloc.
    void Resize(int size, unsigned val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, const UnsignedM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index, const UnsignedM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(unsigned) const;
    bool AnyEqual(const UnsignedM &) const;
    bool AnyEqual(const UnsignedS1D &) const;
    bool AnyEqual(const UnsignedM1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(unsigned) const;
    bool AllNotEqual(const UnsignedM &) const;
    bool AllNotEqual(const UnsignedS1D &) const;
    bool AllNotEqual(const UnsignedM1D &) const;
    // returns true if value is less in any element.
    bool AnyLess(unsigned) const;
    bool AnyLess(const UnsignedM &) const;
    bool AnyLess(const UnsignedS1D &) const;
    bool AnyLess(const UnsignedM1D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(unsigned) const;
    bool AnyLessOrEqual(const UnsignedM &) const;
    bool AnyLessOrEqual(const UnsignedS1D &) const;
    bool AnyLessOrEqual(const UnsignedM1D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(unsigned) const;
    bool AnyGreater(const UnsignedM &) const;
    bool AnyGreater(const UnsignedS1D &) const;
    bool AnyGreater(const UnsignedM1D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(unsigned) const;
    bool AnyGreaterOrEqual(const UnsignedM &) const;
    bool AnyGreaterOrEqual(const UnsignedS1D &) const;
    bool AnyGreaterOrEqual(const UnsignedM1D &) const;

    // returns array of bool representing the test 
    // for equal
    const BoolM1D Equal(unsigned) const;
    const BoolM1D Equal(const UnsignedM &) const;
    const BoolM1D Equal(const UnsignedS1D &) const;
    const BoolM1D Equal(const UnsignedM1D &) const;
    // returns array of bool representing the test 
    // for not equal
    const BoolM1D NotEqual(unsigned) const;
    const BoolM1D NotEqual(const UnsignedM &) const;
    const BoolM1D NotEqual(const UnsignedS1D &) const;
    const BoolM1D NotEqual(const UnsignedM1D &) const;
    // returns array of bool representing the test 
    // for less than
    const BoolM1D Less(unsigned) const;
    const BoolM1D Less(const UnsignedM &) const;
    const BoolM1D Less(const UnsignedS1D &) const;
    const BoolM1D Less(const UnsignedM1D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    const BoolM1D LessOrEqual(unsigned) const;
    const BoolM1D LessOrEqual(const UnsignedM &) const;
    const BoolM1D LessOrEqual(const UnsignedS1D &) const;
    const BoolM1D LessOrEqual(const UnsignedM1D &) const;
    // returns array of bool representing the test 
    // for greater than
    const BoolM1D Greater(unsigned) const;
    const BoolM1D Greater(const UnsignedM &) const;
    const BoolM1D Greater(const UnsignedS1D &) const;
    const BoolM1D Greater(const UnsignedM1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    const BoolM1D GreaterOrEqual(unsigned) const;
    const BoolM1D GreaterOrEqual(const UnsignedM &) const;
    const BoolM1D GreaterOrEqual(const UnsignedS1D &) const;
    const BoolM1D GreaterOrEqual(const UnsignedM1D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const UnsignedM1D &);



    UnsignedM1D & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((unsigned)v1);
    }

    // The following methods are provided because the compiler defines
    // constant values as an int which would normally require the user
    // to cast the const value. Example: (unsigned)10. These inline
    // methods do the cast for the user without any incurred performance.
    bool operator == (int v1) const
    {
        return operator == ((unsigned)v1);
    }
    bool operator != (int v1) const
    {
        return operator != ((unsigned)v1);
    }
    bool operator < (int v1) const
    {
        return operator < ((unsigned)v1);
    }
    bool operator <= (int v1) const
    {
        return operator <= ((unsigned)v1);
    }
    bool operator > (int v1) const
    {
        return operator > ((unsigned)v1);
    }
    bool operator >= (int v1) const
    {
        return operator >= ((unsigned)v1);
    }
    const UnsignedM1D operator + (int v1) const
    {
        return operator + ((unsigned)v1);
    }
    const UnsignedM1D operator - (int v1) const
    {
        return operator - ((unsigned)v1);
    }
    const UnsignedM1D operator * (int v1) const
    {
        return operator * ((unsigned)v1);
    }
    const UnsignedM1D operator / (int v1) const
    {
        return operator / ((unsigned)v1);
    }
    const UnsignedM1D operator % (int v1) const
    {
        return operator % ((unsigned)v1);
    }
    const UnsignedM1D operator << (int v1) const
    {
        return operator << ((unsigned)v1);
    }
    const UnsignedM1D operator >> (int v1) const
    {
        return operator >> ((unsigned)v1);
    }
    const UnsignedM1D operator & (int v1) const
    {
        return operator & ((unsigned)v1);
    }
    const UnsignedM1D operator | (int v1) const
    {
        return operator | ((unsigned)v1);
    }
    const UnsignedM1D operator ^ (int v1) const
    {
        return operator ^ ((unsigned)v1);
    }
    UnsignedM1D &operator = (int v1)
    {
        return operator = ((unsigned)v1);
    }
    UnsignedM1D &operator += (int v1)
    {
        return operator += ((unsigned)v1);
    }
    UnsignedM1D &operator -= (int v1)
    {
        return operator -= ((unsigned)v1);
    }
    UnsignedM1D &operator *= (int v1)
    {
        return operator *= ((unsigned)v1);
    }
    UnsignedM1D &operator /= (int v1)
    {
        return operator /= ((unsigned)v1);
    }
    UnsignedM1D &operator %= (int v1)
    {
        return operator %= ((unsigned)v1);
    }
    UnsignedM1D &operator <<= (int v1)
    {
        return operator <<= ((unsigned)v1);
    }
    UnsignedM1D &operator >>= (int v1)
    {
        return operator >>= ((unsigned)v1);
    }
    UnsignedM1D &operator &= (int v1)
    {
        return operator &= ((unsigned)v1);
    }
    UnsignedM1D &operator |= (int v1)
    {
        return operator |= ((unsigned)v1);
    }
    UnsignedM1D &operator ^= (int v1)
    {
        return operator ^= ((unsigned)v1);
    }
    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_ARRAY_M1D;
protected:
    explicit UnsignedM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, const unsigned *);
};

// ***************************************************************************** 
// UnsignedSLIter class - iterator class for UnsignedSL class

class UnsignedSL;                                       // forward reference


class UnsignedSLIter
{
public:
    UnsignedSLIter();
    UnsignedSLIter(const UnsignedSLIter &);
    ~UnsignedSLIter();
    // Traversal operators
    UnsignedSLIter &operator ++ ();
    UnsignedSLIter &operator += (int);
    UnsignedSLIter &operator -- ();
    UnsignedSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const UnsignedSLIter &) const;
    bool operator != (const UnsignedSLIter &) const;
    // Assignment operators
    UnsignedSLIter &operator = (const UnsignedSLIter &);    // copy another iterator
    UnsignedSLIter &operator = (UnsignedSL &);          // iterator for read / write
    UnsignedSLIter &operator = (const UnsignedSL &);    // iterator for read only
    // Dref operator
    unsigned &operator * ();                            // access for read / write
    unsigned operator * () const;                       // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

private:
    hdr_handle HD;
};

// ***************************************************************************** 
// RWUnsignedS2DIter class - Read / Write data iterator class for UnsignedS2D class.

class UnsignedS2D;                                      // forward reference


class RWUnsignedS2DIter
{
public:
    RWUnsignedS2DIter();
    RWUnsignedS2DIter(const RWUnsignedS2DIter &);
    ~RWUnsignedS2DIter();
    // Traversal operators
    RWUnsignedS2DIter &operator ++ ();
    RWUnsignedS2DIter &operator += (int);
    RWUnsignedS2DIter &operator -- ();
    RWUnsignedS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWUnsignedS2DIter &) const;
    bool operator != (const RWUnsignedS2DIter &) const;
    // Assignment operators
    RWUnsignedS2DIter &operator = (const RWUnsignedS2DIter &);    // copy another iterator
    RWUnsignedS2DIter &operator = (UnsignedS2D &);      // iterator for read / write
    // Dref operator
    UnsignedS1DRef operator * ();                         // access for read / write
    const UnsignedS1D &operator * () const;             // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RUnsignedS2DIter class - Read only data iterator class for UnsignedS2D class.

class RUnsignedS2DIter
{
public:
    RUnsignedS2DIter();
    RUnsignedS2DIter(const RUnsignedS2DIter &);
    RUnsignedS2DIter(const RWUnsignedS2DIter &);
    ~RUnsignedS2DIter();
    // Traversal operators
    RUnsignedS2DIter &operator ++ ();
    RUnsignedS2DIter &operator += (int);
    RUnsignedS2DIter &operator -- ();
    RUnsignedS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RUnsignedS2DIter &) const;
    bool operator != (const RUnsignedS2DIter &) const;
    // Assignment operators
    RUnsignedS2DIter &operator = (const RUnsignedS2DIter &);    // copy another iterator
    RUnsignedS2DIter &operator = (const RWUnsignedS2DIter &);    // copy RW iterator
    RUnsignedS2DIter &operator = (const UnsignedS2D &); // iterator for read / write
    // Dref operator
    const UnsignedS1D &operator * () const;             // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// UnsignedS2D class

class UnsignedS2D : public BasicVar
{
public:
    // Administration
    explicit UnsignedS2D(int dim2 = 0, int dim1 = 0);   // default and initialization constructor, size only
    explicit UnsignedS2D(int dim2, int dim1, unsigned val);    // initialization constructor, size and default
    explicit UnsignedS2D(const StringS &);              // Expr constructor
    explicit UnsignedS2D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    UnsignedS2D(const UnsignedS2D &);                   // copy constructor
    template<size_t DIM1,size_t DIM2>
    UnsignedS2D(const unsigned (&arr)[DIM1][DIM2]);     // Static C array constructor
    ~UnsignedS2D();                                     // destructor
    // Special operators
    UnsignedS1DRef operator [] (int);                   // read or write a location
    const UnsignedS1D operator [] (int) const;                // read a location
    // Unary operators
    UnsignedS2D &operator ++ ();                        // pre increment
    UnsignedS2D &operator -- ();                        // pre decrement
    const UnsignedS2D operator ~ () const;              // binary compliment
    // Arithmetic operators
    const UnsignedS2D operator + (unsigned) const;      // addition
    const UnsignedS2D operator + (const UnsignedS2D &) const;    // addition
    const UnsignedS2D operator - (unsigned) const;      // subtraction
    const UnsignedS2D operator - (const UnsignedS2D &) const;    // subtraction
    const UnsignedS2D operator * (unsigned) const;      // multiplication
    const UnsignedS2D operator * (const UnsignedS2D &) const;    // multiplication
    const UnsignedS2D operator / (unsigned) const;      // division
    const UnsignedS2D operator / (const UnsignedS2D &) const;    // division
    const UnsignedS2D operator % (unsigned) const;      // modulo
    const UnsignedS2D operator % (const UnsignedS2D &) const;    // modulo
    // Bitwise operators
    const UnsignedS2D operator << (unsigned) const;     // left shift
    const UnsignedS2D operator << (const UnsignedS2D &) const;    // left shift
    const UnsignedS2D operator >> (unsigned) const;     // right shift
    const UnsignedS2D operator >> (const UnsignedS2D &) const;    // right shift
    const UnsignedS2D operator & (unsigned) const;      // and
    const UnsignedS2D operator & (const UnsignedS2D &) const;    // and
    const UnsignedS2D operator | (unsigned) const;      // or
    const UnsignedS2D operator | (const UnsignedS2D &) const;    // or
    const UnsignedS2D operator ^ (unsigned) const;      // exclusive or
    const UnsignedS2D operator ^ (const UnsignedS2D &) const;    // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (unsigned) const;                  // logical equal
    bool operator == (const UnsignedS2D &) const;       // logical equal
    bool operator != (unsigned) const;                  // logical not equal
    bool operator != (const UnsignedS2D &) const;       // logical not equal
    bool operator < (unsigned) const;                   // logical less than
    bool operator < (const UnsignedS2D &) const;        // logical less than
    bool operator <= (unsigned) const;                  // logical less than or equal
    bool operator <= (const UnsignedS2D &) const;       // logical less than or equal
    bool operator > (unsigned) const;                   // logical greater than
    bool operator > (const UnsignedS2D &) const;        // logical greater than
    bool operator >= (unsigned) const;                  // logical greater than or equal
    bool operator >= (const UnsignedS2D &) const;       // logical greater than or equal
    // Assignment operators
    UnsignedS2D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    UnsignedS2D &operator = (unsigned);                 // equal
    UnsignedS2D &operator = (const UnsignedS2D &);      // equal
    UnsignedS2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    UnsignedS2D &operator = (const unsigned (&arr)[DIM1][DIM2]); // Static C array constructor
    UnsignedS2D &operator += (unsigned);                // plus equal
    UnsignedS2D &operator += (const UnsignedS2D &);     // plus equal
    UnsignedS2D &operator -= (unsigned);                // minus equal
    UnsignedS2D &operator -= (const UnsignedS2D &);     // minus equal
    UnsignedS2D &operator *= (unsigned);                // times equal
    UnsignedS2D &operator *= (const UnsignedS2D &);     // times equal
    UnsignedS2D &operator /= (unsigned);                // divide equal
    UnsignedS2D &operator /= (const UnsignedS2D &);     // divide equal
    UnsignedS2D &operator %= (unsigned);                // modulo equal
    UnsignedS2D &operator %= (const UnsignedS2D &);     // modulo equal
    UnsignedS2D &operator <<= (unsigned);               // left shift equal
    UnsignedS2D &operator <<= (const UnsignedS2D &);    // left shift equal
    UnsignedS2D &operator >>= (unsigned);               // right shift equal
    UnsignedS2D &operator >>= (const UnsignedS2D &);    // right shift equal
    UnsignedS2D &operator &= (unsigned);                // and equal
    UnsignedS2D &operator &= (const UnsignedS2D &);     // and equal
    UnsignedS2D &operator |= (unsigned);                // or equal
    UnsignedS2D &operator |= (const UnsignedS2D &);     // or equal
    UnsignedS2D &operator ^= (unsigned);                // exclusive or equal
    UnsignedS2D &operator ^= (const UnsignedS2D &);     // exclusive or equal
    // Casting operators
    operator const IntS2D () const;                     // get an Int array back
    operator const FloatS2D () const;                   // get a Float array back
    // Services
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    UnsignedS2D Slice(int start, int end) const;        // readable version
    UnsignedS2DRef Slice(int start, int end);           // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWUnsignedS2DIter Begin();                    // read / write version
    const RUnsignedS2DIter Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    const RWUnsignedS2DIter RBegin();                   // read / write version
    const RUnsignedS2DIter RBegin() const;              // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(unsigned) const;
    bool AnyEqual(const UnsignedS2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(unsigned) const;
    bool AllNotEqual(const UnsignedS2D &) const;
    // returns true if value is less in any element.
    bool AnyLess(unsigned) const;
    bool AnyLess(const UnsignedS2D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(unsigned) const;
    bool AnyLessOrEqual(const UnsignedS2D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(unsigned) const;
    bool AnyGreater(const UnsignedS2D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(unsigned) const;
    bool AnyGreaterOrEqual(const UnsignedS2D &) const;
    // returns array of bool representing the test 
    // for equal per index
    const BoolS2D Equal(unsigned) const;
    const BoolS2D Equal(const UnsignedS2D &) const;
    // returns array of unsigned representing the test 
    // for not equal per index
    const BoolS2D NotEqual(unsigned) const;
    const BoolS2D NotEqual(const UnsignedS2D &) const;
    // returns array of unsigned representing the test 
    // for less than per index
    const BoolS2D Less(unsigned) const;
    const BoolS2D Less(const UnsignedS2D &) const;
    // returns array of unsigned representing the test 
    // for less than or equal per index
    const BoolS2D LessOrEqual(unsigned) const;
    const BoolS2D LessOrEqual(const UnsignedS2D &) const;
    // returns array of unsigned representing the test 
    // for greater than per index
    const BoolS2D Greater(unsigned) const;
    const BoolS2D Greater(const UnsignedS2D &) const;
    // returns array of unsigned representing the test 
    // for greater than or equal per index
    const BoolS2D GreaterOrEqual(unsigned) const;
    const BoolS2D GreaterOrEqual(const UnsignedS2D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    void GetPointers(unsigned *& start, unsigned *& end);
    void GetPointers(const unsigned *& start, const unsigned *& end) const;

    friend class RWUnsignedS2DIter;
    friend class RUnsignedS2DIter;
    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_ARRAY_S2D;
protected:
    explicit UnsignedS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, const unsigned *);
};

// ***************************************************************************** 
// UnsignedM2D class


class UnsignedM2D : public BasicVar
{
public:
    // Administration
    explicit UnsignedM2D(int dim2 = 0, int dim1 = 0);   // default and initialization constructor, size only
    explicit UnsignedM2D(int dim2, int dim1, unsigned val);    // initialization constructor, size and default
    explicit UnsignedM2D(int dim2, int dim1, const UnsignedM &);    // initialization constructor, size and default
    explicit UnsignedM2D(const StringS &);              // Expr constructor
    UnsignedM2D(const UnsignedS2D &);                   // initialization constructor from S2D
    explicit UnsignedM2D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    UnsignedM2D(const UnsignedM2D &);                   // copy constructor
    UnsignedM2D(const UnsignedM1D &);                   // construct from M1D
    template<size_t DIM1,size_t DIM2>
    UnsignedM2D(const unsigned (&arr)[DIM1][DIM2]);     // Static C array constructor
    ~UnsignedM2D();                                     // destructor

    // Special operators
//    UnsignedM1D &operator [] (int);                     // read/write a location
    const UnsignedM1D operator [] (int) const;                // read a location
    UnsignedS2DRef operator [] (SITE);                  // access to data on specified site
    const UnsignedS2D operator [] (SITE) const;               // safe access version for reading

    // Unary operators
    UnsignedM2D &operator ++ ();                        // pre increment
    UnsignedM2D &operator -- ();                        // pre decrement
    const UnsignedM2D operator ~ () const;              // binary compliment
    // Arithmetic operators
    const UnsignedM2D operator + (unsigned) const;      // addition
    const UnsignedM2D operator + (const UnsignedM &) const;    // addition
    const UnsignedM2D operator + (const UnsignedS2D &) const;    // addition
    const UnsignedM2D operator + (const UnsignedM2D &) const;    // addition
    const UnsignedM2D operator - (unsigned) const;      // subtraction
    const UnsignedM2D operator - (const UnsignedM &) const;    // subtraction
    const UnsignedM2D operator - (const UnsignedS2D &) const;    // subtraction
    const UnsignedM2D operator - (const UnsignedM2D &) const;    // subtraction
    const UnsignedM2D operator * (unsigned) const;      // multiplication
    const UnsignedM2D operator * (const UnsignedM &) const;    // multiplication
    const UnsignedM2D operator * (const UnsignedS2D &) const;    // multiplication
    const UnsignedM2D operator * (const UnsignedM2D &) const;    // multiplication
    const UnsignedM2D operator / (unsigned) const;      // division
    const UnsignedM2D operator / (const UnsignedM &) const;    // division
    const UnsignedM2D operator / (const UnsignedS2D &) const;    // division
    const UnsignedM2D operator / (const UnsignedM2D &) const;    // division
    const UnsignedM2D operator % (unsigned) const;      // modulo
    const UnsignedM2D operator % (const UnsignedM &) const;    // modulo
    const UnsignedM2D operator % (const UnsignedS2D &) const;    // modulo
    const UnsignedM2D operator % (const UnsignedM2D &) const;    // modulo
    // Bitwise operators
    const UnsignedM2D operator << (unsigned) const;     // left shift
    const UnsignedM2D operator << (const UnsignedM &) const;    // left shift
    const UnsignedM2D operator << (const UnsignedS2D &) const;    // left shift
    const UnsignedM2D operator << (const UnsignedM2D &) const;    // left shift
    const UnsignedM2D operator >> (unsigned) const;     // right shift
    const UnsignedM2D operator >> (const UnsignedM &) const;    // right shift
    const UnsignedM2D operator >> (const UnsignedS2D &) const;    // right shift
    const UnsignedM2D operator >> (const UnsignedM2D &) const;    // right shift
    const UnsignedM2D operator & (unsigned) const;      // and
    const UnsignedM2D operator & (const UnsignedM &) const;    // and
    const UnsignedM2D operator & (const UnsignedS2D &) const;    // and
    const UnsignedM2D operator & (const UnsignedM2D &) const;    // and
    const UnsignedM2D operator | (unsigned) const;      // or
    const UnsignedM2D operator | (const UnsignedM &) const;    // or
    const UnsignedM2D operator | (const UnsignedS2D &) const;    // or
    const UnsignedM2D operator | (const UnsignedM2D &) const;    // or
    const UnsignedM2D operator ^ (unsigned) const;      // exclusive or
    const UnsignedM2D operator ^ (const UnsignedM &) const;    // exclusive or
    const UnsignedM2D operator ^ (const UnsignedS2D &) const;    // exclusive or
    const UnsignedM2D operator ^ (const UnsignedM2D &) const;    // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (unsigned) const;                  // logical equal
    bool operator == (const UnsignedM &) const;         // logical equal
    bool operator == (const UnsignedS2D &) const;       // logical equal
    bool operator == (const UnsignedM2D &) const;       // logical equal
    bool operator != (unsigned) const;                  // logical not equal
    bool operator != (const UnsignedM &) const;         // logical not equal
    bool operator != (const UnsignedS2D &) const;       // logical not equal
    bool operator != (const UnsignedM2D &) const;       // logical not equal
    bool operator < (unsigned) const;                   // logical less than
    bool operator < (const UnsignedM &) const;          // logical less than
    bool operator < (const UnsignedS2D &) const;        // logical less than
    bool operator < (const UnsignedM2D &) const;        // logical less than
    bool operator <= (unsigned) const;                  // logical less than or equal
    bool operator <= (const UnsignedM &) const;         // logical less than or equal
    bool operator <= (const UnsignedS2D &) const;       // logical less than or equal
    bool operator <= (const UnsignedM2D &) const;       // logical less than or equal
    bool operator > (unsigned) const;                   // logical greater than
    bool operator > (const UnsignedM &) const;          // logical greater than
    bool operator > (const UnsignedS2D &) const;        // logical greater than
    bool operator > (const UnsignedM2D &) const;        // logical greater than
    bool operator >= (unsigned) const;                  // logical greater than or equal
    bool operator >= (const UnsignedM &) const;         // logical greater than or equal
    bool operator >= (const UnsignedS2D &) const;       // logical greater than or equal
    bool operator >= (const UnsignedM2D &) const;       // logical greater than or equal
    // Assignment operators
    UnsignedM2D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    UnsignedM2D &operator = (unsigned);                 // equal
    UnsignedM2D &operator = (const UnsignedM &);        // equal
    UnsignedM2D &operator = (const UnsignedS2D &);      // equal
    UnsignedM2D &operator = (const UnsignedM2D &);      // equal
    UnsignedM2D &operator = (const UnsignedM1D &);      // equal
    UnsignedM2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    UnsignedM2D &operator = (const unsigned (&arr)[DIM1][DIM2]); // Static C array constructor
    UnsignedM2D &operator += (unsigned);                // plus equal
    UnsignedM2D &operator += (const UnsignedM &);       // plus equal
    UnsignedM2D &operator += (const UnsignedS2D &);     // plus equal
    UnsignedM2D &operator += (const UnsignedM2D &);     // plus equal
    UnsignedM2D &operator -= (unsigned);                // minus equal
    UnsignedM2D &operator -= (const UnsignedM &);       // minus equal
    UnsignedM2D &operator -= (const UnsignedS2D &);     // minus equal
    UnsignedM2D &operator -= (const UnsignedM2D &);     // minus equal
    UnsignedM2D &operator *= (unsigned);                // times equal
    UnsignedM2D &operator *= (const UnsignedM &);       // times equal
    UnsignedM2D &operator *= (const UnsignedS2D &);     // times equal
    UnsignedM2D &operator *= (const UnsignedM2D &);     // times equal
    UnsignedM2D &operator /= (unsigned);                // divide equal
    UnsignedM2D &operator /= (const UnsignedM &);       // divide equal
    UnsignedM2D &operator /= (const UnsignedS2D &);     // divide equal
    UnsignedM2D &operator /= (const UnsignedM2D &);     // divide equal
    UnsignedM2D &operator %= (unsigned);                // modulo equal
    UnsignedM2D &operator %= (const UnsignedM &);       // modulo equal
    UnsignedM2D &operator %= (const UnsignedS2D &);     // modulo equal
    UnsignedM2D &operator %= (const UnsignedM2D &);     // modulo equal
    UnsignedM2D &operator <<= (unsigned);               // left shift equal
    UnsignedM2D &operator <<= (const UnsignedM &);      // left shift equal
    UnsignedM2D &operator <<= (const UnsignedS2D &);    // left shift equal
    UnsignedM2D &operator <<= (const UnsignedM2D &);    // left shift equal
    UnsignedM2D &operator >>= (unsigned);               // right shift equal
    UnsignedM2D &operator >>= (const UnsignedM &);      // right shift equal
    UnsignedM2D &operator >>= (const UnsignedS2D &);    // right shift equal
    UnsignedM2D &operator >>= (const UnsignedM2D &);    // right shift equal
    UnsignedM2D &operator &= (unsigned);                // and equal
    UnsignedM2D &operator &= (const UnsignedM &);       // and equal
    UnsignedM2D &operator &= (const UnsignedS2D &);     // and equal
    UnsignedM2D &operator &= (const UnsignedM2D &);     // and equal
    UnsignedM2D &operator |= (unsigned);                // or equal
    UnsignedM2D &operator |= (const UnsignedM &);       // or equal
    UnsignedM2D &operator |= (const UnsignedS2D &);     // or equal
    UnsignedM2D &operator |= (const UnsignedM2D &);     // or equal
    UnsignedM2D &operator ^= (unsigned);                // exclusive or equal
    UnsignedM2D &operator ^= (const UnsignedM &);       // exclusive or equal
    UnsignedM2D &operator ^= (const UnsignedS2D &);     // exclusive or equal
    UnsignedM2D &operator ^= (const UnsignedM2D &);     // exclusive or equal
    // Casting operators
    operator const IntM2D () const;                     // get an Int back
    operator const FloatM2D () const;                   // get a Float back
    // Services
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    UnsignedM2D Slice(int start, int end) const;
    UnsignedM2D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    UnsignedM2DRef Slice(int start, int end);
    UnsignedM2DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, unsigned val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const UnsignedM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index2, const UnsignedM1D &val);
    void SetValue(int index2, int index1, const UnsignedM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(unsigned) const;
    bool AnyEqual(const UnsignedM &) const;
    bool AnyEqual(const UnsignedS2D &) const;
    bool AnyEqual(const UnsignedM2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(unsigned) const;
    bool AllNotEqual(const UnsignedM &) const;
    bool AllNotEqual(const UnsignedS2D &) const;
    bool AllNotEqual(const UnsignedM2D &) const;
    // returns true if value is less in any element.
    bool AnyLess(unsigned) const;
    bool AnyLess(const UnsignedM &) const;
    bool AnyLess(const UnsignedS2D &) const;
    bool AnyLess(const UnsignedM2D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(unsigned) const;
    bool AnyLessOrEqual(const UnsignedM &) const;
    bool AnyLessOrEqual(const UnsignedS2D &) const;
    bool AnyLessOrEqual(const UnsignedM2D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(unsigned) const;
    bool AnyGreater(const UnsignedM &) const;
    bool AnyGreater(const UnsignedS2D &) const;
    bool AnyGreater(const UnsignedM2D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(unsigned) const;
    bool AnyGreaterOrEqual(const UnsignedM &) const;
    bool AnyGreaterOrEqual(const UnsignedS2D &) const;
    bool AnyGreaterOrEqual(const UnsignedM2D &) const;

    // returns array of unsigned representing the test 
    // for equal
    const BoolM2D Equal(unsigned) const;
    const BoolM2D Equal(const UnsignedM &) const;
    const BoolM2D Equal(const UnsignedS2D &) const;
    const BoolM2D Equal(const UnsignedM2D &) const;
    // returns array of unsigned representing the test 
    // for not equal
    const BoolM2D NotEqual(unsigned) const;
    const BoolM2D NotEqual(const UnsignedM &) const;
    const BoolM2D NotEqual(const UnsignedS2D &) const;
    const BoolM2D NotEqual(const UnsignedM2D &) const;
    // returns array of unsigned representing the test 
    // for less than
    const BoolM2D Less(unsigned) const;
    const BoolM2D Less(const UnsignedM &) const;
    const BoolM2D Less(const UnsignedS2D &) const;
    const BoolM2D Less(const UnsignedM2D &) const;
    // returns array of unsigned representing the test 
    // for less than or equal
    const BoolM2D LessOrEqual(unsigned) const;
    const BoolM2D LessOrEqual(const UnsignedM &) const;
    const BoolM2D LessOrEqual(const UnsignedS2D &) const;
    const BoolM2D LessOrEqual(const UnsignedM2D &) const;
    // returns array of unsigned representing the test 
    // for greater than
    const BoolM2D Greater(unsigned) const;
    const BoolM2D Greater(const UnsignedM &) const;
    const BoolM2D Greater(const UnsignedS2D &) const;
    const BoolM2D Greater(const UnsignedM2D &) const;
    // returns array of unsigned representing the test 
    // for greater than or equal
    const BoolM2D GreaterOrEqual(unsigned) const;
    const BoolM2D GreaterOrEqual(const UnsignedM &) const;
    const BoolM2D GreaterOrEqual(const UnsignedS2D &) const;
    const BoolM2D GreaterOrEqual(const UnsignedM2D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const UnsignedM2D &);
    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
protected:
    explicit UnsignedM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, const unsigned *);
};

// ***************************************************************************** 
// RWUnsignedS3DIter class - Read / Write data iterator class for UnsignedS3D class.

class UnsignedS3D;                                      // forward reference


class RWUnsignedS3DIter
{
public:
    RWUnsignedS3DIter();
    RWUnsignedS3DIter(const RWUnsignedS3DIter &);
    ~RWUnsignedS3DIter();
    // Traversal operators
    RWUnsignedS3DIter &operator ++ ();
    RWUnsignedS3DIter &operator += (int);
    RWUnsignedS3DIter &operator -- ();
    RWUnsignedS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWUnsignedS3DIter &) const;
    bool operator != (const RWUnsignedS3DIter &) const;
    // Assignment operators
    RWUnsignedS3DIter &operator = (const RWUnsignedS3DIter &);    // copy another iterator
    RWUnsignedS3DIter &operator = (UnsignedS3D &);      // iterator for read / write
    // Dref operator
    UnsignedS2DRef operator * ();                         // access for read / write
    const UnsignedS2D &operator * () const;             // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RUnsignedS3DIter class - Read only data iterator class for UnsignedS3D class.

class RUnsignedS3DIter
{
public:
    RUnsignedS3DIter();
    RUnsignedS3DIter(const RUnsignedS3DIter &);
    RUnsignedS3DIter(const RWUnsignedS3DIter &);
    ~RUnsignedS3DIter();
    // Traversal operators
    RUnsignedS3DIter &operator ++ ();
    RUnsignedS3DIter &operator += (int);
    RUnsignedS3DIter &operator -- ();
    RUnsignedS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RUnsignedS3DIter &) const;
    bool operator != (const RUnsignedS3DIter &) const;
    // Assignment operators
    RUnsignedS3DIter &operator = (const RUnsignedS3DIter &);    // copy another iterator
    RUnsignedS3DIter &operator = (const RWUnsignedS3DIter &);    // copy RW iterator
    RUnsignedS3DIter &operator = (const UnsignedS3D &); // iterator for read / write
    // Dref operator
    const UnsignedS2D &operator * () const;             // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// UnsignedS3D class

class UnsignedS3D : public BasicVar
{
public:
    // Administration
    explicit UnsignedS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);   // default and initialization constructor, size only
    explicit UnsignedS3D(int dim3, int dim2, int dim1, unsigned val);    // initialization constructor, size and default
    explicit UnsignedS3D(const StringS &);              // Expr constructor
    explicit UnsignedS3D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    UnsignedS3D(const UnsignedS3D &);                   // copy constructor
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    UnsignedS3D(const unsigned (&arr)[DIM1][DIM2][DIM3]);     // Static C array constructor
    ~UnsignedS3D();                                     // destructor
    // Special operators
    UnsignedS2DRef operator [] (int);                   // read or write a location
    const UnsignedS2D operator [] (int) const;                // read a location
    // Unary operators
    UnsignedS3D &operator ++ ();                        // pre increment
    UnsignedS3D &operator -- ();                        // pre decrement
    const UnsignedS3D operator ~ () const;              // binary compliment
    // Arithmetic operators
    const UnsignedS3D operator + (unsigned) const;      // addition
    const UnsignedS3D operator + (const UnsignedS3D &) const;    // addition
    const UnsignedS3D operator - (unsigned) const;      // subtraction
    const UnsignedS3D operator - (const UnsignedS3D &) const;    // subtraction
    const UnsignedS3D operator * (unsigned) const;      // multiplication
    const UnsignedS3D operator * (const UnsignedS3D &) const;    // multiplication
    const UnsignedS3D operator / (unsigned) const;      // division
    const UnsignedS3D operator / (const UnsignedS3D &) const;    // division
    const UnsignedS3D operator % (unsigned) const;      // modulo
    const UnsignedS3D operator % (const UnsignedS3D &) const;    // modulo
    // Bitwise operators
    const UnsignedS3D operator << (unsigned) const;     // left shift
    const UnsignedS3D operator << (const UnsignedS3D &) const;    // left shift
    const UnsignedS3D operator >> (unsigned) const;     // right shift
    const UnsignedS3D operator >> (const UnsignedS3D &) const;    // right shift
    const UnsignedS3D operator & (unsigned) const;      // and
    const UnsignedS3D operator & (const UnsignedS3D &) const;    // and
    const UnsignedS3D operator | (unsigned) const;      // or
    const UnsignedS3D operator | (const UnsignedS3D &) const;    // or
    const UnsignedS3D operator ^ (unsigned) const;      // exclusive or
    const UnsignedS3D operator ^ (const UnsignedS3D &) const;    // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (unsigned) const;                  // logical equal
    bool operator == (const UnsignedS3D &) const;       // logical equal
    bool operator != (unsigned) const;                  // logical not equal
    bool operator != (const UnsignedS3D &) const;       // logical not equal
    bool operator < (unsigned) const;                   // logical less than
    bool operator < (const UnsignedS3D &) const;        // logical less than
    bool operator <= (unsigned) const;                  // logical less than or equal
    bool operator <= (const UnsignedS3D &) const;       // logical less than or equal
    bool operator > (unsigned) const;                   // logical greater than
    bool operator > (const UnsignedS3D &) const;        // logical greater than
    bool operator >= (unsigned) const;                  // logical greater than or equal
    bool operator >= (const UnsignedS3D &) const;       // logical greater than or equal
    // Assignment operators
    UnsignedS3D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    UnsignedS3D &operator = (unsigned);                 // equal
    UnsignedS3D &operator = (const UnsignedS3D &);      // equal
    UnsignedS3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    UnsignedS3D &operator = (const unsigned (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    UnsignedS3D &operator += (unsigned);                // plus equal
    UnsignedS3D &operator += (const UnsignedS3D &);     // plus equal
    UnsignedS3D &operator -= (unsigned);                // minus equal
    UnsignedS3D &operator -= (const UnsignedS3D &);     // minus equal
    UnsignedS3D &operator *= (unsigned);                // times equal
    UnsignedS3D &operator *= (const UnsignedS3D &);     // times equal
    UnsignedS3D &operator /= (unsigned);                // divide equal
    UnsignedS3D &operator /= (const UnsignedS3D &);     // divide equal
    UnsignedS3D &operator %= (unsigned);                // modulo equal
    UnsignedS3D &operator %= (const UnsignedS3D &);     // modulo equal
    UnsignedS3D &operator <<= (unsigned);               // left shift equal
    UnsignedS3D &operator <<= (const UnsignedS3D &);    // left shift equal
    UnsignedS3D &operator >>= (unsigned);               // right shift equal
    UnsignedS3D &operator >>= (const UnsignedS3D &);    // right shift equal
    UnsignedS3D &operator &= (unsigned);                // and equal
    UnsignedS3D &operator &= (const UnsignedS3D &);     // and equal
    UnsignedS3D &operator |= (unsigned);                // or equal
    UnsignedS3D &operator |= (const UnsignedS3D &);     // or equal
    UnsignedS3D &operator ^= (unsigned);                // exclusive or equal
    UnsignedS3D &operator ^= (const UnsignedS3D &);     // exclusive or equal
    // Casting operators
    operator const IntS3D () const;                     // get an Int array back
    operator const FloatS3D () const;                   // get a Float array back
    // Services
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    UnsignedS3D Slice(int start, int end) const;        // readable version
    UnsignedS3DRef Slice(int start, int end);           // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWUnsignedS3DIter Begin();                    // read / write version
    const RUnsignedS3DIter Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    const RWUnsignedS3DIter RBegin();                   // read / write version
    const RUnsignedS3DIter RBegin() const;              // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(unsigned) const;
    bool AnyEqual(const UnsignedS3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(unsigned) const;
    bool AllNotEqual(const UnsignedS3D &) const;
    // returns true if value is less in any element.
    bool AnyLess(unsigned) const;
    bool AnyLess(const UnsignedS3D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(unsigned) const;
    bool AnyLessOrEqual(const UnsignedS3D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(unsigned) const;
    bool AnyGreater(const UnsignedS3D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(unsigned) const;
    bool AnyGreaterOrEqual(const UnsignedS3D &) const;
    // returns array of bool representing the test 
    // for equal per index
    const BoolS3D Equal(unsigned) const;
    const BoolS3D Equal(const UnsignedS3D &) const;
    // returns array of unsigned representing the test 
    // for not equal per index
    const BoolS3D NotEqual(unsigned) const;
    const BoolS3D NotEqual(const UnsignedS3D &) const;
    // returns array of unsigned representing the test 
    // for less than per index
    const BoolS3D Less(unsigned) const;
    const BoolS3D Less(const UnsignedS3D &) const;
    // returns array of unsigned representing the test 
    // for less than or equal per index
    const BoolS3D LessOrEqual(unsigned) const;
    const BoolS3D LessOrEqual(const UnsignedS3D &) const;
    // returns array of unsigned representing the test 
    // for greater than per index
    const BoolS3D Greater(unsigned) const;
    const BoolS3D Greater(const UnsignedS3D &) const;
    // returns array of unsigned representing the test 
    // for greater than or equal per index
    const BoolS3D GreaterOrEqual(unsigned) const;
    const BoolS3D GreaterOrEqual(const UnsignedS3D &) const;

    friend class RWUnsignedS3DIter;
    friend class RUnsignedS3DIter;

    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_ARRAY_S3D;
protected:
    explicit UnsignedS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, size_t, const unsigned *);
};

// ***************************************************************************** 
// UnsignedM3D class


class UnsignedM3D : public BasicVar
{
public:
    // Administration
    explicit UnsignedM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);   // default and initialization constructor, size only
    explicit UnsignedM3D(int dim3, int dim2, int dim1, unsigned val);    // initialization constructor, size and default
    explicit UnsignedM3D(int dim3, int dim2, int dim1, const UnsignedM &);    // initialization constructor, size and default
    explicit UnsignedM3D(const StringS &);              // Expr constructor
    UnsignedM3D(const UnsignedS3D &);                   // initialization constructor from S3D
    explicit UnsignedM3D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    UnsignedM3D(const UnsignedM3D &);                   // copy constructor
    UnsignedM3D(const UnsignedM2D &);                   // construct from M2D
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    UnsignedM3D(const unsigned (&arr)[DIM1][DIM2][DIM3]);     // Static C array constructor
    ~UnsignedM3D();                                     // destructor

    // Special operators
//    UnsignedM2D &operator [] (int);                     // read/write a location
    const UnsignedM2D operator [] (int) const;                // read a location
    UnsignedS3DRef operator [] (SITE);                  // access to data on specified site
    const UnsignedS3D operator [] (SITE) const;               // safe access version for reading

    // Unary operators
    UnsignedM3D &operator ++ ();                        // pre increment
    UnsignedM3D &operator -- ();                        // pre decrement
    const UnsignedM3D operator ~ () const;              // binary compliment
    // Arithmetic operators
    const UnsignedM3D operator + (unsigned) const;      // addition
    const UnsignedM3D operator + (const UnsignedM &) const;    // addition
    const UnsignedM3D operator + (const UnsignedS3D &) const;    // addition
    const UnsignedM3D operator + (const UnsignedM3D &) const;    // addition
    const UnsignedM3D operator - (unsigned) const;      // subtraction
    const UnsignedM3D operator - (const UnsignedM &) const;    // subtraction
    const UnsignedM3D operator - (const UnsignedS3D &) const;    // subtraction
    const UnsignedM3D operator - (const UnsignedM3D &) const;    // subtraction
    const UnsignedM3D operator * (unsigned) const;      // multiplication
    const UnsignedM3D operator * (const UnsignedM &) const;    // multiplication
    const UnsignedM3D operator * (const UnsignedS3D &) const;    // multiplication
    const UnsignedM3D operator * (const UnsignedM3D &) const;    // multiplication
    const UnsignedM3D operator / (unsigned) const;      // division
    const UnsignedM3D operator / (const UnsignedM &) const;    // division
    const UnsignedM3D operator / (const UnsignedS3D &) const;    // division
    const UnsignedM3D operator / (const UnsignedM3D &) const;    // division
    const UnsignedM3D operator % (unsigned) const;      // modulo
    const UnsignedM3D operator % (const UnsignedM &) const;    // modulo
    const UnsignedM3D operator % (const UnsignedS3D &) const;    // modulo
    const UnsignedM3D operator % (const UnsignedM3D &) const;    // modulo
    // Bitwise operators
    const UnsignedM3D operator << (unsigned) const;     // left shift
    const UnsignedM3D operator << (const UnsignedM &) const;    // left shift
    const UnsignedM3D operator << (const UnsignedS3D &) const;    // left shift
    const UnsignedM3D operator << (const UnsignedM3D &) const;    // left shift
    const UnsignedM3D operator >> (unsigned) const;     // right shift
    const UnsignedM3D operator >> (const UnsignedM &) const;    // right shift
    const UnsignedM3D operator >> (const UnsignedS3D &) const;    // right shift
    const UnsignedM3D operator >> (const UnsignedM3D &) const;    // right shift
    const UnsignedM3D operator & (unsigned) const;      // and
    const UnsignedM3D operator & (const UnsignedM &) const;    // and
    const UnsignedM3D operator & (const UnsignedS3D &) const;    // and
    const UnsignedM3D operator & (const UnsignedM3D &) const;    // and
    const UnsignedM3D operator | (unsigned) const;      // or
    const UnsignedM3D operator | (const UnsignedM &) const;    // or
    const UnsignedM3D operator | (const UnsignedS3D &) const;    // or
    const UnsignedM3D operator | (const UnsignedM3D &) const;    // or
    const UnsignedM3D operator ^ (unsigned) const;      // exclusive or
    const UnsignedM3D operator ^ (const UnsignedM &) const;    // exclusive or
    const UnsignedM3D operator ^ (const UnsignedS3D &) const;    // exclusive or
    const UnsignedM3D operator ^ (const UnsignedM3D &) const;    // exclusive or
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (unsigned) const;                  // logical equal
    bool operator == (const UnsignedM &) const;         // logical equal
    bool operator == (const UnsignedS3D &) const;       // logical equal
    bool operator == (const UnsignedM3D &) const;       // logical equal
    bool operator != (unsigned) const;                  // logical not equal
    bool operator != (const UnsignedM &) const;         // logical not equal
    bool operator != (const UnsignedS3D &) const;       // logical not equal
    bool operator != (const UnsignedM3D &) const;       // logical not equal
    bool operator < (unsigned) const;                   // logical less than
    bool operator < (const UnsignedM &) const;          // logical less than
    bool operator < (const UnsignedS3D &) const;        // logical less than
    bool operator < (const UnsignedM3D &) const;        // logical less than
    bool operator <= (unsigned) const;                  // logical less than or equal
    bool operator <= (const UnsignedM &) const;         // logical less than or equal
    bool operator <= (const UnsignedS3D &) const;       // logical less than or equal
    bool operator <= (const UnsignedM3D &) const;       // logical less than or equal
    bool operator > (unsigned) const;                   // logical greater than
    bool operator > (const UnsignedM &) const;          // logical greater than
    bool operator > (const UnsignedS3D &) const;        // logical greater than
    bool operator > (const UnsignedM3D &) const;        // logical greater than
    bool operator >= (unsigned) const;                  // logical greater than or equal
    bool operator >= (const UnsignedM &) const;         // logical greater than or equal
    bool operator >= (const UnsignedS3D &) const;       // logical greater than or equal
    bool operator >= (const UnsignedM3D &) const;       // logical greater than or equal
    // Assignment operators
    UnsignedM3D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    UnsignedM3D &operator = (unsigned);                 // equal
    UnsignedM3D &operator = (const UnsignedM &);        // equal
    UnsignedM3D &operator = (const UnsignedS3D &);      // equal
    UnsignedM3D &operator = (const UnsignedM3D &);      // equal
    UnsignedM3D &operator = (const UnsignedM2D &);      // equal
    UnsignedM3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    UnsignedM3D &operator = (const unsigned (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    UnsignedM3D &operator += (unsigned);                // plus equal
    UnsignedM3D &operator += (const UnsignedM &);       // plus equal
    UnsignedM3D &operator += (const UnsignedS3D &);     // plus equal
    UnsignedM3D &operator += (const UnsignedM3D &);     // plus equal
    UnsignedM3D &operator -= (unsigned);                // minus equal
    UnsignedM3D &operator -= (const UnsignedM &);       // minus equal
    UnsignedM3D &operator -= (const UnsignedS3D &);     // minus equal
    UnsignedM3D &operator -= (const UnsignedM3D &);     // minus equal
    UnsignedM3D &operator *= (unsigned);                // times equal
    UnsignedM3D &operator *= (const UnsignedM &);       // times equal
    UnsignedM3D &operator *= (const UnsignedS3D &);     // times equal
    UnsignedM3D &operator *= (const UnsignedM3D &);     // times equal
    UnsignedM3D &operator /= (unsigned);                // divide equal
    UnsignedM3D &operator /= (const UnsignedM &);       // divide equal
    UnsignedM3D &operator /= (const UnsignedS3D &);     // divide equal
    UnsignedM3D &operator /= (const UnsignedM3D &);     // divide equal
    UnsignedM3D &operator %= (unsigned);                // modulo equal
    UnsignedM3D &operator %= (const UnsignedM &);       // modulo equal
    UnsignedM3D &operator %= (const UnsignedS3D &);     // modulo equal
    UnsignedM3D &operator %= (const UnsignedM3D &);     // modulo equal
    UnsignedM3D &operator <<= (unsigned);               // left shift equal
    UnsignedM3D &operator <<= (const UnsignedM &);      // left shift equal
    UnsignedM3D &operator <<= (const UnsignedS3D &);    // left shift equal
    UnsignedM3D &operator <<= (const UnsignedM3D &);    // left shift equal
    UnsignedM3D &operator >>= (unsigned);               // right shift equal
    UnsignedM3D &operator >>= (const UnsignedM &);      // right shift equal
    UnsignedM3D &operator >>= (const UnsignedS3D &);    // right shift equal
    UnsignedM3D &operator >>= (const UnsignedM3D &);    // right shift equal
    UnsignedM3D &operator &= (unsigned);                // and equal
    UnsignedM3D &operator &= (const UnsignedM &);       // and equal
    UnsignedM3D &operator &= (const UnsignedS3D &);     // and equal
    UnsignedM3D &operator &= (const UnsignedM3D &);     // and equal
    UnsignedM3D &operator |= (unsigned);                // or equal
    UnsignedM3D &operator |= (const UnsignedM &);       // or equal
    UnsignedM3D &operator |= (const UnsignedS3D &);     // or equal
    UnsignedM3D &operator |= (const UnsignedM3D &);     // or equal
    UnsignedM3D &operator ^= (unsigned);                // exclusive or equal
    UnsignedM3D &operator ^= (const UnsignedM &);       // exclusive or equal
    UnsignedM3D &operator ^= (const UnsignedS3D &);     // exclusive or equal
    UnsignedM3D &operator ^= (const UnsignedM3D &);     // exclusive or equal
    // Casting operators
    operator const IntM3D () const;                     // get an Int back
    operator const FloatM3D () const;                   // get a Float back
    // Services
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    UnsignedM3D Slice(int start, int end) const;
    UnsignedM3D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    UnsignedM3DRef Slice(int start, int end);
    UnsignedM3DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, unsigned val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const UnsignedM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index3, const UnsignedM2D &val);
    void SetValue(int index3, int index2, const UnsignedM1D &val);
    void SetValue(int index3, int index2, int index1, const UnsignedM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(unsigned) const;
    bool AnyEqual(const UnsignedM &) const;
    bool AnyEqual(const UnsignedS3D &) const;
    bool AnyEqual(const UnsignedM3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(unsigned) const;
    bool AllNotEqual(const UnsignedM &) const;
    bool AllNotEqual(const UnsignedS3D &) const;
    bool AllNotEqual(const UnsignedM3D &) const;
    // returns true if value is less in any element.
    bool AnyLess(unsigned) const;
    bool AnyLess(const UnsignedM &) const;
    bool AnyLess(const UnsignedS3D &) const;
    bool AnyLess(const UnsignedM3D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(unsigned) const;
    bool AnyLessOrEqual(const UnsignedM &) const;
    bool AnyLessOrEqual(const UnsignedS3D &) const;
    bool AnyLessOrEqual(const UnsignedM3D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(unsigned) const;
    bool AnyGreater(const UnsignedM &) const;
    bool AnyGreater(const UnsignedS3D &) const;
    bool AnyGreater(const UnsignedM3D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(unsigned) const;
    bool AnyGreaterOrEqual(const UnsignedM &) const;
    bool AnyGreaterOrEqual(const UnsignedS3D &) const;
    bool AnyGreaterOrEqual(const UnsignedM3D &) const;

    // returns array of unsigned representing the test 
    // for equal
    const BoolM3D Equal(unsigned) const;
    const BoolM3D Equal(const UnsignedM &) const;
    const BoolM3D Equal(const UnsignedS3D &) const;
    const BoolM3D Equal(const UnsignedM3D &) const;
    // returns array of unsigned representing the test 
    // for not equal
    const BoolM3D NotEqual(unsigned) const;
    const BoolM3D NotEqual(const UnsignedM &) const;
    const BoolM3D NotEqual(const UnsignedS3D &) const;
    const BoolM3D NotEqual(const UnsignedM3D &) const;
    // returns array of unsigned representing the test 
    // for less than
    const BoolM3D Less(unsigned) const;
    const BoolM3D Less(const UnsignedM &) const;
    const BoolM3D Less(const UnsignedS3D &) const;
    const BoolM3D Less(const UnsignedM3D &) const;
    // returns array of unsigned representing the test 
    // for less than or equal
    const BoolM3D LessOrEqual(unsigned) const;
    const BoolM3D LessOrEqual(const UnsignedM &) const;
    const BoolM3D LessOrEqual(const UnsignedS3D &) const;
    const BoolM3D LessOrEqual(const UnsignedM3D &) const;
    // returns array of unsigned representing the test 
    // for greater than
    const BoolM3D Greater(unsigned) const;
    const BoolM3D Greater(const UnsignedM &) const;
    const BoolM3D Greater(const UnsignedS3D &) const;
    const BoolM3D Greater(const UnsignedM3D &) const;
    // returns array of unsigned representing the test 
    // for greater than or equal
    const BoolM3D GreaterOrEqual(unsigned) const;
    const BoolM3D GreaterOrEqual(const UnsignedM &) const;
    const BoolM3D GreaterOrEqual(const UnsignedS3D &) const;
    const BoolM3D GreaterOrEqual(const UnsignedM3D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const UnsignedM3D &);

    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
protected:
    explicit UnsignedM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, size_t, const unsigned *);
};

// ***************************************************************************** 
// UnsignedSL class


class UnsignedSL : public BasicVar
{
public:
    // Administration
    explicit UnsignedSL(int size = 0);                  // default and initialization constructor, size only
    explicit UnsignedSL(int size, unsigned val);        // initialization constructor, size and default
    explicit UnsignedSL(const MagicVar &);                       // initialize with UTL_VOID, etc.
    UnsignedSL(const UnsignedSL &);                     // copy constructor
    UnsignedSL(const StringS &);                        // Expr constructor
    ~UnsignedSL();                                      // destructor
    // Special operators
    unsigned &operator [] (int index);                  // read write access
    unsigned operator [] (int index) const;             // read only
    // List operators
    const UnsignedSL operator + (unsigned) const;       // add number to end of copied list
    const UnsignedSL operator + (const UnsignedSL &) const;    // add specified list to end copied of list
    const UnsignedSL operator - (unsigned) const;       // remove number from list
    const UnsignedSL operator - (const UnsignedSL &) const;    // remove specified list from list
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (unsigned) const;                  // equal, all values equal
    bool operator == (const UnsignedSL &) const;        // equal
    bool operator != (unsigned) const;                  // not equal, all values not equal
    bool operator != (const UnsignedSL &) const;        // not equal
    bool operator < (unsigned) const;                   // less than, all values less
    bool operator < (const UnsignedSL &) const;         // less than
    bool operator <= (unsigned) const;                  // less than or equal, all value less or equal
    bool operator <= (const UnsignedSL &) const;        // less than or equal
    bool operator > (unsigned) const;                   // greater than, all values greater than
    bool operator > (const UnsignedSL &) const;         // greater than
    bool operator >= (unsigned) const;                  // greater than or equal, all values greater or equal
    bool operator >= (const UnsignedSL &) const;        // logical greater than or equal
    // Assignment operators
    UnsignedSL &operator = (const MagicVar &);          // assign to UTL_VOID, etc.
    UnsignedSL &operator = (unsigned);                  // all elements equal
    UnsignedSL &operator = (const UnsignedSL &);        // equal
    UnsignedSL &operator = (const StringS &);           // Expr equal
    UnsignedSL &operator += (unsigned);                 // add number to end of list
    UnsignedSL &operator += (const UnsignedSL &);       // add specified list to end of list
    UnsignedSL &operator -= (unsigned);                 // remove number from list
    UnsignedSL &operator -= (const UnsignedSL &);       // remove specified list from list
    // Casting operators
    operator const IntSL () const;                      // get an Unsigned list back
    operator const FloatSL () const;                    // get a Float list back
    // Services
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // returns true if list is empty
    bool Empty() const;
    // get the number of elements in list
    int GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    const IntS Find(const UnsignedS &val, int position = 0) const;
    // reverse find, search from end toward beginning.
    const IntS RFind(const UnsignedS &val, int position = -1) const;
    // count the number of instances found
    const IntS Count(const UnsignedS &val) const;
    // push a number or list to the front of the list
    void PushFront(unsigned);
    void PushFront(const UnsignedSL &);
    // pop a number from the front of the list
    const UnsignedS PopFront();
    // access the first element in list
    const UnsignedS Front() const;
    // push a number or list to the end of the list
    void PushBack(unsigned);
    void PushBack(const UnsignedSL &);
    // pop a number from the end of the list
    const UnsignedS PopBack();
    // access the last element in list
    const UnsignedS Back() const;
    // sort the list in ascending or decending order 
    // and optionally remove redundant elements
    void AscendingSort(bool remove_redundants = false);
    void DescendingSort(bool remove_redundants = false);
    // erase all the elements in the list
    void Erase();
    // resize the list, optionally initialize new elements
    void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
    void Resize(int size, unsigned val, SV_CONTENT content = SV_CONTENT_LOSE);
    // Get an instance of an iterator for this array
    const UnsignedSLIter Begin();                       // read / write version
    const UnsignedSLIter Begin() const;                 // read only version
    // Get an instance of a reverse iterator for this array
    const UnsignedSLIter RBegin();                      // read / write version
    const UnsignedSLIter RBegin() const;                // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(unsigned) const;
    bool AnyEqual(const UnsignedSL &) const;
    // returns true if value is not contained within the elements.
    bool AllNotEqual(unsigned) const;
    bool AllNotEqual(const UnsignedSL &) const;
    // returns true if value is less in any element.
    bool AnyLess(unsigned) const;
    bool AnyLess(const UnsignedSL &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(unsigned) const;
    bool AnyLessOrEqual(const UnsignedSL &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(unsigned) const;
    bool AnyGreater(const UnsignedSL &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(unsigned) const;
    bool AnyGreaterOrEqual(const UnsignedSL &) const;

    friend class UnsignedSLIter;
    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_LIST_S;
protected:
    explicit UnsignedSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// UnsignedML class


class UnsignedML : public BasicVar
{
public:
    // Administration
    explicit UnsignedML(int size = 0);                  // default and initialization constructor, size only
    explicit UnsignedML(int size, unsigned val);        // initialization constructor, size and default
    explicit UnsignedML(int size, const UnsignedM &);   // initialization constructor, size and default
    UnsignedML(const UnsignedSL &);                     // initialization constructor
    explicit UnsignedML(const MagicVar &);                       // initialize with UTL_VOID, etc.
    UnsignedML(const UnsignedML &);                     // copy constructor
    UnsignedML(const StringS &);                        // Expr constructor
    ~UnsignedML();                                      // destructor

    // Special operators
    UnsignedSLRef operator [] (SITE);                   // access to data on specified site
    const UnsignedSL operator [] (SITE) const;                // safe access version for reading
    const UnsignedM operator [] (int) const;                  // multisite data read, can't be used to write
    // List operators
    const UnsignedML operator + (unsigned) const;       // add number to end of list on each site
    const UnsignedML operator + (const UnsignedM &) const;    // add number to end of list on each site
    const UnsignedML operator + (const UnsignedSL &) const;    // add specified list to end of list on each site
    const UnsignedML operator + (const UnsignedML &) const;    // add per site lists to end
    const UnsignedML operator - (unsigned) const;       // remove number from list on each site
    const UnsignedML operator - (const UnsignedM &) const;    // remove number from list on each site
    const UnsignedML operator - (const UnsignedSL &) const;    // remove specified list from list on each site
    const UnsignedML operator - (const UnsignedML &) const;    // remove per site lists from list
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (unsigned) const;                  // all sites equal to specified value
    bool operator == (const UnsignedSL &) const;        // all sites equal to specified list
    bool operator == (const UnsignedML &) const;        // each site equal to specified list
    bool operator != (unsigned) const;                  // all sites equal to specified value
    bool operator != (const UnsignedSL &) const;        // all sites equal to specified list
    bool operator != (const UnsignedML &) const;        // each site equal to specified list
    bool operator < (unsigned) const;                   // all sites equal to specified value
    bool operator < (const UnsignedSL &) const;         // all sites equal to specified list
    bool operator < (const UnsignedML &) const;         // each site equal to specified list
    bool operator <= (unsigned) const;                  // all sites equal to specified value
    bool operator <= (const UnsignedSL &) const;        // all sites equal to specified list
    bool operator <= (const UnsignedML &) const;        // each site equal to specified list
    bool operator > (unsigned) const;                   // all sites equal to specified value
    bool operator > (const UnsignedSL &) const;         // all sites equal to specified list
    bool operator > (const UnsignedML &) const;         // each site equal to specified list
    bool operator >= (unsigned) const;                  // all sites equal to specified value
    bool operator >= (const UnsignedSL &) const;        // all sites equal to specified list
    bool operator >= (const UnsignedML &) const;        // each site equal to specified list
    // Assignment operators
    UnsignedML &operator = (const MagicVar &);          // assign to UTL_VOID, etc.
    UnsignedML &operator = (unsigned);                  // equal
    UnsignedML &operator = (const UnsignedM &);         // equal
    UnsignedML &operator = (const UnsignedSL &);        // equal
    UnsignedML &operator = (const UnsignedML &);        // equal
    UnsignedML &operator = (const StringS &);           // Expr equal
    UnsignedML &operator += (unsigned);                 // plus equal
    UnsignedML &operator += (const UnsignedM &);        // plus equal
    UnsignedML &operator += (const UnsignedSL &);       // plus equal
    UnsignedML &operator += (const UnsignedML &);       // plus equal
    UnsignedML &operator -= (unsigned);                 // minus equal
    UnsignedML &operator -= (const UnsignedM &);        // minus equal
    UnsignedML &operator -= (const UnsignedSL &);       // minus equal
    UnsignedML &operator -= (const UnsignedML &);       // minus equal
    // Casting operators
    operator const IntML () const;                      // get a Int list back
    operator const FloatML () const;                    // get an Float list back
    // Services
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // returns true if list is empty
    const BoolM Empty() const;
    // get the number of elements in list
    const IntM GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    const IntM Find(const UnsignedM &val) const;
    const IntM Find(const UnsignedM &val, const IntM &position) const;
    // reverse find, search from end toward beginning.
    const IntM RFind(const UnsignedM &val) const;
    const IntM RFind(const UnsignedM &val, const IntM &position) const;
    // count the number of instances found
    const IntM Count(const UnsignedM &val) const;

    // push a number or list to the front of the list
    void PushFront(unsigned);
    void PushFront(const UnsignedM &);
    void PushFront(const UnsignedSL &);
    void PushFront(const UnsignedML &);
    // pop a number from the front of the list
    const UnsignedM PopFront();
    // access the first element in list
    const UnsignedM Front() const;
    // push a number or list to the end of the list
    void PushBack(unsigned);
    void PushBack(const UnsignedM &);
    void PushBack(const UnsignedSL &);
    void PushBack(const UnsignedML &);
    // pop a number from the end of the list
    const UnsignedM PopBack();
    // access the last element in list
    const UnsignedM Back() const;
    // sort the list in ascending or decending order 
    // and optionally remove redundant elements
    void AscendingSort(bool remove_redundants = false);
    void DescendingSort(bool remove_redundants = false);
    // erase all the elements in the list
    void Erase();
    // resize the list, optionally initialize new elements
    void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
    void Resize(int size, unsigned val, SV_CONTENT content = SV_CONTENT_LOSE);
    void Resize(int size, const UnsignedM &val, SV_CONTENT content = SV_CONTENT_LOSE);


    // returns true if value is equal in any element.
    bool AnyEqual(unsigned) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(unsigned) const;
    // returns true if value is less in any element.
    bool AnyLess(unsigned) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(unsigned) const;
    // returns true if value is greater in any element.
    bool AnyGreater(unsigned) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(unsigned) const;

    // returns true if value is equal in any element.
    bool AnyEqual(const UnsignedSL &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const UnsignedSL &) const;
    // returns true if value is less in any element.
    bool AnyLess(const UnsignedSL &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const UnsignedSL &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const UnsignedSL &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const UnsignedSL &) const;
    // returns true if value in any site is equal to same
    // site on the specified variable.
    bool AnyEqual(const UnsignedML &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    bool AllNotEqual(const UnsignedML &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    bool AnyLess(const UnsignedML &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    bool AnyLessOrEqual(const UnsignedML &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    bool AnyGreater(const UnsignedML &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    bool AnyGreaterOrEqual(const UnsignedML &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    const BoolM Equal(const UnsignedSL &) const;
    const BoolM Equal(const UnsignedML &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    const BoolM NotEqual(const UnsignedSL &) const;
    const BoolM NotEqual(const UnsignedML &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    const BoolM Less(const UnsignedSL &) const;
    const BoolM Less(const UnsignedML &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    const BoolM LessOrEqual(const UnsignedSL &) const;
    const BoolM LessOrEqual(const UnsignedML &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    const BoolM Greater(const UnsignedSL &) const;
    const BoolM Greater(const UnsignedML &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    const BoolM GreaterOrEqual(const UnsignedSL &) const;
    const BoolM GreaterOrEqual(const UnsignedML &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const UnsignedML &);

    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_LIST_M;
protected:
    explicit UnsignedML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfUnsignedSIter class - Read / Write data iterator class for ArrayOfUnsignedS class.

class ArrayOfUnsignedS;                                 // forward reference


class RWArrayOfUnsignedSIter
{
public:
    RWArrayOfUnsignedSIter();
    RWArrayOfUnsignedSIter(const RWArrayOfUnsignedSIter &);
    ~RWArrayOfUnsignedSIter();
    // Traversal operators
    RWArrayOfUnsignedSIter &operator ++ ();
    RWArrayOfUnsignedSIter &operator += (int);
    RWArrayOfUnsignedSIter &operator -- ();
    RWArrayOfUnsignedSIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfUnsignedSIter &) const;
    bool operator != (const RWArrayOfUnsignedSIter &) const;
    // Assignment operators
    RWArrayOfUnsignedSIter &operator = (const RWArrayOfUnsignedSIter &);    // copy another iterator
    RWArrayOfUnsignedSIter &operator = (ArrayOfUnsignedS &);    // iterator for read / write
    // Dref operator
    UnsignedS &operator * ();                           // access for read / write
    const UnsignedS operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedSIter class - Read only data iterator class for ArrayOfUnsignedS class.

class RArrayOfUnsignedSIter
{
public:
    RArrayOfUnsignedSIter();
    RArrayOfUnsignedSIter(const RArrayOfUnsignedSIter &);
    RArrayOfUnsignedSIter(const RWArrayOfUnsignedSIter &);
    ~RArrayOfUnsignedSIter();
    // Traversal operators
    RArrayOfUnsignedSIter &operator ++ ();
    RArrayOfUnsignedSIter &operator += (int);
    RArrayOfUnsignedSIter &operator -- ();
    RArrayOfUnsignedSIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfUnsignedSIter &) const;
    bool operator != (const RArrayOfUnsignedSIter &) const;
    // Assignment operators
    RArrayOfUnsignedSIter &operator = (const RArrayOfUnsignedSIter &);    // copy another iterator
    RArrayOfUnsignedSIter &operator = (const RWArrayOfUnsignedSIter &);    // copy RW iterator
    RArrayOfUnsignedSIter &operator = (const ArrayOfUnsignedS &);    // iterator for read / write
    // Dref operator
    const UnsignedS operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedS class

class ArrayOfUnsignedS : public BasicVar
{
public:
    // Administration
    explicit ArrayOfUnsignedS(int size = 0);            // default and initialization constructor, size only
    explicit ArrayOfUnsignedS(int size, const UnsignedS &val);    // initialization constructor, size and default
    explicit ArrayOfUnsignedS(const MagicVar &);                 // initialize with UTL_VOID, etc.
    explicit ArrayOfUnsignedS(ArrayOfUnsignedS &);      // non const copy constructor
    ArrayOfUnsignedS(const ArrayOfUnsignedS &);         // copy constructor
    ~ArrayOfUnsignedS();                                // destructor
    // Special operators
    UnsignedS &operator [] (int);                       // read or write a location
    const UnsignedS operator [] (int) const;            // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const UnsignedS &) const;         // logical equal
    bool operator == (const ArrayOfUnsignedS &) const;  // logical equal
    bool operator != (const UnsignedS &) const;         // logical not equal
    bool operator != (const ArrayOfUnsignedS &) const;  // logical not equal
    // Assignment operators
    ArrayOfUnsignedS &operator = (const MagicVar &);    // assign to UTL_VOID, etc.
    ArrayOfUnsignedS &operator = (const UnsignedS &);   // equal
    ArrayOfUnsignedS &operator = (const ArrayOfUnsignedS &);    // equal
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
    const ArrayOfUnsignedS Slice(int start, int end) const;    // readable version
    ArrayOfUnsignedS Slice(int start, int end);         // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfUnsignedSIter Begin();               // read / write version
    const RArrayOfUnsignedSIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfUnsignedSIter RBegin();              // read / write version
    const RArrayOfUnsignedSIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const UnsignedS &) const;
    bool AnyEqual(const ArrayOfUnsignedS &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const UnsignedS &) const;
    bool AllNotEqual(const ArrayOfUnsignedS &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const UnsignedS &) const;
    const BoolS1D Equal(const ArrayOfUnsignedS &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const UnsignedS &) const;
    const BoolS1D NotEqual(const ArrayOfUnsignedS &) const;

    friend class RWArrayOfUnsignedSIter;
    friend class RArrayOfUnsignedSIter;
protected:
    explicit ArrayOfUnsignedS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfUnsignedMIter class - Read / Write data iterator class for ArrayOfUnsignedM class.

class ArrayOfUnsignedM;                                 // forward reference


class RWArrayOfUnsignedMIter
{
public:
    RWArrayOfUnsignedMIter();
    RWArrayOfUnsignedMIter(const RWArrayOfUnsignedMIter &);
    ~RWArrayOfUnsignedMIter();
    // Traversal operators
    RWArrayOfUnsignedMIter &operator ++ ();
    RWArrayOfUnsignedMIter &operator += (int);
    RWArrayOfUnsignedMIter &operator -- ();
    RWArrayOfUnsignedMIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfUnsignedMIter &) const;
    bool operator != (const RWArrayOfUnsignedMIter &) const;
    // Assignment operators
    RWArrayOfUnsignedMIter &operator = (const RWArrayOfUnsignedMIter &);    // copy another iterator
    RWArrayOfUnsignedMIter &operator = (ArrayOfUnsignedM &);    // iterator for read / write
    // Dref operator
    UnsignedM &operator * ();                           // access for read / write
    const UnsignedM operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedMIter class - Read only data iterator class for ArrayOfUnsignedM class.

class RArrayOfUnsignedMIter
{
public:
    RArrayOfUnsignedMIter();
    RArrayOfUnsignedMIter(const RArrayOfUnsignedMIter &);
    RArrayOfUnsignedMIter(const RWArrayOfUnsignedMIter &);
    ~RArrayOfUnsignedMIter();
    // Traversal operators
    RArrayOfUnsignedMIter &operator ++ ();
    RArrayOfUnsignedMIter &operator += (int);
    RArrayOfUnsignedMIter &operator -- ();
    RArrayOfUnsignedMIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfUnsignedMIter &) const;
    bool operator != (const RArrayOfUnsignedMIter &) const;
    // Assignment operators
    RArrayOfUnsignedMIter &operator = (const RArrayOfUnsignedMIter &);    // copy another iterator
    RArrayOfUnsignedMIter &operator = (const RWArrayOfUnsignedMIter &);    // copy RW iterator
    RArrayOfUnsignedMIter &operator = (const ArrayOfUnsignedM &);    // iterator for read / write
    // Dref operator
    const UnsignedM operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedM class

class ArrayOfUnsignedM : public BasicVar
{
public:
    // Administration
    explicit ArrayOfUnsignedM(int size = 0);            // default and initialization constructor, size only
    explicit ArrayOfUnsignedM(int size, const UnsignedM &val);    // initialization constructor, size and default
    explicit ArrayOfUnsignedM(const MagicVar &);                 // initialize with UTL_VOID, etc.
    explicit ArrayOfUnsignedM(ArrayOfUnsignedM &);      // non const copy constructor
    ArrayOfUnsignedM(const ArrayOfUnsignedM &);         // copy constructor
    ~ArrayOfUnsignedM();                                // destructor
    // Special operators
    UnsignedM &operator [] (int);                       // read or write a location
    const UnsignedM operator [] (int) const;            // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const UnsignedM &) const;         // logical equal
    bool operator == (const ArrayOfUnsignedM &) const;  // logical equal
    bool operator != (const UnsignedM &) const;         // logical not equal
    bool operator != (const ArrayOfUnsignedM &) const;  // logical not equal
    // Assignment operators
    ArrayOfUnsignedM &operator = (const MagicVar &);    // assign to UTL_VOID, etc.
    ArrayOfUnsignedM &operator = (const UnsignedM &);   // equal
    ArrayOfUnsignedM &operator = (const ArrayOfUnsignedM &);    // equal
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
    const ArrayOfUnsignedM Slice(int start, int end) const;    // readable version
    ArrayOfUnsignedM Slice(int start, int end);         // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const UnsignedM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfUnsignedMIter Begin();               // read / write version
    const RArrayOfUnsignedMIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfUnsignedMIter RBegin();              // read / write version
    const RArrayOfUnsignedMIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const UnsignedM &) const;
    bool AnyEqual(const ArrayOfUnsignedM &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const UnsignedM &) const;
    bool AllNotEqual(const ArrayOfUnsignedM &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const UnsignedM &) const;
    const BoolS1D Equal(const ArrayOfUnsignedM &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const UnsignedM &) const;
    const BoolS1D NotEqual(const ArrayOfUnsignedM &) const;

    friend class RWArrayOfUnsignedMIter;
    friend class RArrayOfUnsignedMIter;
protected:
    explicit ArrayOfUnsignedM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfUnsignedS1DIter class - Read / Write data iterator class for ArrayOfUnsignedS1D class.

class ArrayOfUnsignedS1D;                               // forward reference


class RWArrayOfUnsignedS1DIter
{
public:
    RWArrayOfUnsignedS1DIter();
    RWArrayOfUnsignedS1DIter(const RWArrayOfUnsignedS1DIter &);
    ~RWArrayOfUnsignedS1DIter();
    // Traversal operators
    RWArrayOfUnsignedS1DIter &operator ++ ();
    RWArrayOfUnsignedS1DIter &operator += (int);
    RWArrayOfUnsignedS1DIter &operator -- ();
    RWArrayOfUnsignedS1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfUnsignedS1DIter &) const;
    bool operator != (const RWArrayOfUnsignedS1DIter &) const;
    // Assignment operators
    RWArrayOfUnsignedS1DIter &operator = (const RWArrayOfUnsignedS1DIter &);    // copy another iterator
    RWArrayOfUnsignedS1DIter &operator = (ArrayOfUnsignedS1D &);    // iterator for read / write
    // Dref operator
    UnsignedS1D &operator * ();                         // access for read / write
    const UnsignedS1D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedS1DIter class - Read only data iterator class for ArrayOfUnsignedS1D class.

class RArrayOfUnsignedS1DIter
{
public:
    RArrayOfUnsignedS1DIter();
    RArrayOfUnsignedS1DIter(const RArrayOfUnsignedS1DIter &);
    RArrayOfUnsignedS1DIter(const RWArrayOfUnsignedS1DIter &);
    ~RArrayOfUnsignedS1DIter();
    // Traversal operators
    RArrayOfUnsignedS1DIter &operator ++ ();
    RArrayOfUnsignedS1DIter &operator += (int);
    RArrayOfUnsignedS1DIter &operator -- ();
    RArrayOfUnsignedS1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfUnsignedS1DIter &) const;
    bool operator != (const RArrayOfUnsignedS1DIter &) const;
    // Assignment operators
    RArrayOfUnsignedS1DIter &operator = (const RArrayOfUnsignedS1DIter &);    // copy another iterator
    RArrayOfUnsignedS1DIter &operator = (const RWArrayOfUnsignedS1DIter &);    // copy RW iterator
    RArrayOfUnsignedS1DIter &operator = (const ArrayOfUnsignedS1D &);    // iterator for read / write
    // Dref operator
    const UnsignedS1D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedS1D class

class ArrayOfUnsignedS1D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfUnsignedS1D(int size = 0);          // default and initialization constructor, size only
    explicit ArrayOfUnsignedS1D(int size, const UnsignedS1D &val);    // initialization constructor, size and default
    explicit ArrayOfUnsignedS1D(const MagicVar &);               // initialize with UTL_VOID, etc.
    explicit ArrayOfUnsignedS1D(ArrayOfUnsignedS1D &);  // non const copy constructor
    ArrayOfUnsignedS1D(const ArrayOfUnsignedS1D &);     // copy constructor
    ~ArrayOfUnsignedS1D();                              // destructor
    // Special operators
    UnsignedS1D &operator [] (int);                     // read or write a location
    const UnsignedS1D operator [] (int) const;          // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const UnsignedS1D &) const;       // logical equal
    bool operator == (const ArrayOfUnsignedS1D &) const;    // logical equal
    bool operator != (const UnsignedS1D &) const;       // logical not equal
    bool operator != (const ArrayOfUnsignedS1D &) const;    // logical not equal
    // Assignment operators
    ArrayOfUnsignedS1D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    ArrayOfUnsignedS1D &operator = (const UnsignedS1D &);    // equal
    ArrayOfUnsignedS1D &operator = (const ArrayOfUnsignedS1D &);    // equal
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
    const ArrayOfUnsignedS1D Slice(int start, int end) const;    // readable version
    ArrayOfUnsignedS1D Slice(int start, int end);       // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const UnsignedS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfUnsignedS1DIter Begin();             // read / write version
    const RArrayOfUnsignedS1DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfUnsignedS1DIter RBegin();            // read / write version
    const RArrayOfUnsignedS1DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const UnsignedS1D &) const;
    bool AnyEqual(const ArrayOfUnsignedS1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const UnsignedS1D &) const;
    bool AllNotEqual(const ArrayOfUnsignedS1D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const UnsignedS1D &) const;
    const BoolS1D Equal(const ArrayOfUnsignedS1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const UnsignedS1D &) const;
    const BoolS1D NotEqual(const ArrayOfUnsignedS1D &) const;

    friend class RWArrayOfUnsignedS1DIter;
    friend class RArrayOfUnsignedS1DIter;
protected:
    explicit ArrayOfUnsignedS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfUnsignedM1DIter class - Read / Write data iterator class for ArrayOfUnsignedM1D class.

class ArrayOfUnsignedM1D;                               // forward reference


class RWArrayOfUnsignedM1DIter
{
public:
    RWArrayOfUnsignedM1DIter();
    RWArrayOfUnsignedM1DIter(const RWArrayOfUnsignedM1DIter &);
    ~RWArrayOfUnsignedM1DIter();
    // Traversal operators
    RWArrayOfUnsignedM1DIter &operator ++ ();
    RWArrayOfUnsignedM1DIter &operator += (int);
    RWArrayOfUnsignedM1DIter &operator -- ();
    RWArrayOfUnsignedM1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfUnsignedM1DIter &) const;
    bool operator != (const RWArrayOfUnsignedM1DIter &) const;
    // Assignment operators
    RWArrayOfUnsignedM1DIter &operator = (const RWArrayOfUnsignedM1DIter &);    // copy another iterator
    RWArrayOfUnsignedM1DIter &operator = (ArrayOfUnsignedM1D &);    // iterator for read / write
    // Dref operator
    UnsignedM1D &operator * ();                         // access for read / write
    const UnsignedM1D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedM1DIter class - Read only data iterator class for ArrayOfUnsignedM1D class.

class RArrayOfUnsignedM1DIter
{
public:
    RArrayOfUnsignedM1DIter();
    RArrayOfUnsignedM1DIter(const RArrayOfUnsignedM1DIter &);
    RArrayOfUnsignedM1DIter(const RWArrayOfUnsignedM1DIter &);
    ~RArrayOfUnsignedM1DIter();
    // Traversal operators
    RArrayOfUnsignedM1DIter &operator ++ ();
    RArrayOfUnsignedM1DIter &operator += (int);
    RArrayOfUnsignedM1DIter &operator -- ();
    RArrayOfUnsignedM1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfUnsignedM1DIter &) const;
    bool operator != (const RArrayOfUnsignedM1DIter &) const;
    // Assignment operators
    RArrayOfUnsignedM1DIter &operator = (const RArrayOfUnsignedM1DIter &);    // copy another iterator
    RArrayOfUnsignedM1DIter &operator = (const RWArrayOfUnsignedM1DIter &);    // copy RW iterator
    RArrayOfUnsignedM1DIter &operator = (const ArrayOfUnsignedM1D &);    // iterator for read / write
    // Dref operator
    const UnsignedM1D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedM1D class

class ArrayOfUnsignedM1D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfUnsignedM1D(int size = 0);          // default and initialization constructor, size only
    explicit ArrayOfUnsignedM1D(int size, const UnsignedM1D &val);    // initialization constructor, size and default
    explicit ArrayOfUnsignedM1D(const MagicVar &);               // initialize with UTL_VOID, etc.
    explicit ArrayOfUnsignedM1D(ArrayOfUnsignedM1D &);  // non const copy constructor
    ArrayOfUnsignedM1D(const ArrayOfUnsignedM1D &);     // copy constructor
    ~ArrayOfUnsignedM1D();                              // destructor
    // Special operators
    UnsignedM1D &operator [] (int);                     // read or write a location
    const UnsignedM1D operator [] (int) const;          // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const UnsignedM1D &) const;       // logical equal
    bool operator == (const ArrayOfUnsignedM1D &) const;    // logical equal
    bool operator != (const UnsignedM1D &) const;       // logical not equal
    bool operator != (const ArrayOfUnsignedM1D &) const;    // logical not equal
    // Assignment operators
    ArrayOfUnsignedM1D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    ArrayOfUnsignedM1D &operator = (const UnsignedM1D &);    // equal
    ArrayOfUnsignedM1D &operator = (const ArrayOfUnsignedM1D &);    // equal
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
    const ArrayOfUnsignedM1D Slice(int start, int end) const;    // readable version
    ArrayOfUnsignedM1D Slice(int start, int end);       // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const UnsignedM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfUnsignedM1DIter Begin();             // read / write version
    const RArrayOfUnsignedM1DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfUnsignedM1DIter RBegin();            // read / write version
    const RArrayOfUnsignedM1DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const UnsignedM1D &) const;
    bool AnyEqual(const ArrayOfUnsignedM1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const UnsignedM1D &) const;
    bool AllNotEqual(const ArrayOfUnsignedM1D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const UnsignedM1D &) const;
    const BoolS1D Equal(const ArrayOfUnsignedM1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const UnsignedM1D &) const;
    const BoolS1D NotEqual(const ArrayOfUnsignedM1D &) const;

    friend class RWArrayOfUnsignedM1DIter;
    friend class RArrayOfUnsignedM1DIter;
protected:
    explicit ArrayOfUnsignedM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfUnsignedSLIter class - Read / Write data iterator class for ArrayOfUnsignedSL class.

class ArrayOfUnsignedSL;                                // forward reference


class RWArrayOfUnsignedSLIter
{
public:
    RWArrayOfUnsignedSLIter();
    RWArrayOfUnsignedSLIter(const RWArrayOfUnsignedSLIter &);
    ~RWArrayOfUnsignedSLIter();
    // Traversal operators
    RWArrayOfUnsignedSLIter &operator ++ ();
    RWArrayOfUnsignedSLIter &operator += (int);
    RWArrayOfUnsignedSLIter &operator -- ();
    RWArrayOfUnsignedSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfUnsignedSLIter &) const;
    bool operator != (const RWArrayOfUnsignedSLIter &) const;
    // Assignment operators
    RWArrayOfUnsignedSLIter &operator = (const RWArrayOfUnsignedSLIter &);    // copy another iterator
    RWArrayOfUnsignedSLIter &operator = (ArrayOfUnsignedSL &);    // iterator for read / write
    // Dref operator
    UnsignedSL &operator * ();                          // access for read / write
    const UnsignedSL operator * () const;               // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedSLIter class - Read only data iterator class for ArrayOfUnsignedSL class.

class RArrayOfUnsignedSLIter
{
public:
    RArrayOfUnsignedSLIter();
    RArrayOfUnsignedSLIter(const RArrayOfUnsignedSLIter &);
    RArrayOfUnsignedSLIter(const RWArrayOfUnsignedSLIter &);
    ~RArrayOfUnsignedSLIter();
    // Traversal operators
    RArrayOfUnsignedSLIter &operator ++ ();
    RArrayOfUnsignedSLIter &operator += (int);
    RArrayOfUnsignedSLIter &operator -- ();
    RArrayOfUnsignedSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfUnsignedSLIter &) const;
    bool operator != (const RArrayOfUnsignedSLIter &) const;
    // Assignment operators
    RArrayOfUnsignedSLIter &operator = (const RArrayOfUnsignedSLIter &);    // copy another iterator
    RArrayOfUnsignedSLIter &operator = (const RWArrayOfUnsignedSLIter &);    // copy RW iterator
    RArrayOfUnsignedSLIter &operator = (const ArrayOfUnsignedSL &);    // iterator for read / write
    // Dref operator
    const UnsignedSL operator * () const;               // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedSL class

class ArrayOfUnsignedSL : public BasicVar
{
public:
    // Administration
    explicit ArrayOfUnsignedSL(int size = 0);           // default and initialization constructor, size only
    explicit ArrayOfUnsignedSL(int size, const UnsignedSL &val);    // initialization constructor, size and default
    explicit ArrayOfUnsignedSL(const MagicVar &);                // initialize with UTL_VOID, etc.
    explicit ArrayOfUnsignedSL(ArrayOfUnsignedSL &);    // non const copy constructor
    ArrayOfUnsignedSL(const ArrayOfUnsignedSL &);       // copy constructor
    ~ArrayOfUnsignedSL();                               // destructor
    // Special operators
    UnsignedSL &operator [] (int);                      // read or write a location
    const UnsignedSL operator [] (int) const;           // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const UnsignedSL &) const;        // logical equal
    bool operator == (const ArrayOfUnsignedSL &) const; // logical equal
    bool operator != (const UnsignedSL &) const;        // logical not equal
    bool operator != (const ArrayOfUnsignedSL &) const; // logical not equal
    // Assignment operators
    ArrayOfUnsignedSL &operator = (const MagicVar &);   // assign to UTL_VOID, etc.
    ArrayOfUnsignedSL &operator = (const UnsignedSL &); // equal
    ArrayOfUnsignedSL &operator = (const ArrayOfUnsignedSL &);    // equal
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
    const ArrayOfUnsignedSL Slice(int start, int end) const;    // readable version
    ArrayOfUnsignedSL Slice(int start, int end);        // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const UnsignedSL &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfUnsignedSLIter Begin();              // read / write version
    const RArrayOfUnsignedSLIter Begin() const;         // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfUnsignedSLIter RBegin();             // read / write version
    const RArrayOfUnsignedSLIter RBegin() const;        // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const UnsignedSL &) const;
    bool AnyEqual(const ArrayOfUnsignedSL &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const UnsignedSL &) const;
    bool AllNotEqual(const ArrayOfUnsignedSL &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const UnsignedSL &) const;
    const BoolS1D Equal(const ArrayOfUnsignedSL &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const UnsignedSL &) const;
    const BoolS1D NotEqual(const ArrayOfUnsignedSL &) const;

    friend class RWArrayOfUnsignedSLIter;
    friend class RArrayOfUnsignedSLIter;
protected:
    explicit ArrayOfUnsignedSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfUnsignedMLIter class - Read / Write data iterator class for ArrayOfUnsignedML class.

class ArrayOfUnsignedML;                                // forward reference


class RWArrayOfUnsignedMLIter
{
public:
    RWArrayOfUnsignedMLIter();
    RWArrayOfUnsignedMLIter(const RWArrayOfUnsignedMLIter &);
    ~RWArrayOfUnsignedMLIter();
    // Traversal operators
    RWArrayOfUnsignedMLIter &operator ++ ();
    RWArrayOfUnsignedMLIter &operator += (int);
    RWArrayOfUnsignedMLIter &operator -- ();
    RWArrayOfUnsignedMLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfUnsignedMLIter &) const;
    bool operator != (const RWArrayOfUnsignedMLIter &) const;
    // Assignment operators
    RWArrayOfUnsignedMLIter &operator = (const RWArrayOfUnsignedMLIter &);    // copy another iterator
    RWArrayOfUnsignedMLIter &operator = (ArrayOfUnsignedML &);    // iterator for read / write
    // Dref operator
    UnsignedML &operator * ();                          // access for read / write
    const UnsignedML operator * () const;               // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedMLIter class - Read only data iterator class for ArrayOfUnsignedML class.

class RArrayOfUnsignedMLIter
{
public:
    RArrayOfUnsignedMLIter();
    RArrayOfUnsignedMLIter(const RArrayOfUnsignedMLIter &);
    RArrayOfUnsignedMLIter(const RWArrayOfUnsignedMLIter &);
    ~RArrayOfUnsignedMLIter();
    // Traversal operators
    RArrayOfUnsignedMLIter &operator ++ ();
    RArrayOfUnsignedMLIter &operator += (int);
    RArrayOfUnsignedMLIter &operator -- ();
    RArrayOfUnsignedMLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfUnsignedMLIter &) const;
    bool operator != (const RArrayOfUnsignedMLIter &) const;
    // Assignment operators
    RArrayOfUnsignedMLIter &operator = (const RArrayOfUnsignedMLIter &);    // copy another iterator
    RArrayOfUnsignedMLIter &operator = (const RWArrayOfUnsignedMLIter &);    // copy RW iterator
    RArrayOfUnsignedMLIter &operator = (const ArrayOfUnsignedML &);    // iterator for read / write
    // Dref operator
    const UnsignedML operator * () const;               // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedML class

class ArrayOfUnsignedML : public BasicVar
{
public:
    // Administration
    explicit ArrayOfUnsignedML(int size = 0);           // default and initialization constructor, size only
    explicit ArrayOfUnsignedML(int size, const UnsignedML &val);    // initialization constructor, size and default
    explicit ArrayOfUnsignedML(const MagicVar &);                // initialize with UTL_VOID, etc.
    explicit ArrayOfUnsignedML(ArrayOfUnsignedML &);    // non const copy constructor
    ArrayOfUnsignedML(const ArrayOfUnsignedML &);       // copy constructor
    ~ArrayOfUnsignedML();                               // destructor
    // Special operators
    UnsignedML &operator [] (int);                      // read or write a location
    const UnsignedML operator [] (int) const;           // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const UnsignedML &) const;        // logical equal
    bool operator == (const ArrayOfUnsignedML &) const; // logical equal
    bool operator != (const UnsignedML &) const;        // logical not equal
    bool operator != (const ArrayOfUnsignedML &) const; // logical not equal
    // Assignment operators
    ArrayOfUnsignedML &operator = (const MagicVar &);   // assign to UTL_VOID, etc.
    ArrayOfUnsignedML &operator = (const UnsignedML &); // equal
    ArrayOfUnsignedML &operator = (const ArrayOfUnsignedML &);    // equal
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
    const ArrayOfUnsignedML Slice(int start, int end) const;    // readable version
    ArrayOfUnsignedML Slice(int start, int end);        // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const UnsignedML &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfUnsignedMLIter Begin();              // read / write version
    const RArrayOfUnsignedMLIter Begin() const;         // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfUnsignedMLIter RBegin();             // read / write version
    const RArrayOfUnsignedMLIter RBegin() const;        // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const UnsignedML &) const;
    bool AnyEqual(const ArrayOfUnsignedML &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const UnsignedML &) const;
    bool AllNotEqual(const ArrayOfUnsignedML &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const UnsignedML &) const;
    const BoolS1D Equal(const ArrayOfUnsignedML &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const UnsignedML &) const;
    const BoolS1D NotEqual(const ArrayOfUnsignedML &) const;

    friend class RWArrayOfUnsignedMLIter;
    friend class RArrayOfUnsignedMLIter;
protected:
    explicit ArrayOfUnsignedML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfUnsignedS2DIter class - Read / Write data iterator class for ArrayOfUnsignedS2D class.

class ArrayOfUnsignedS2D;                               // forward reference


class RWArrayOfUnsignedS2DIter
{
public:
    RWArrayOfUnsignedS2DIter();
    RWArrayOfUnsignedS2DIter(const RWArrayOfUnsignedS2DIter &);
    ~RWArrayOfUnsignedS2DIter();
    // Traversal operators
    RWArrayOfUnsignedS2DIter &operator ++ ();
    RWArrayOfUnsignedS2DIter &operator += (int);
    RWArrayOfUnsignedS2DIter &operator -- ();
    RWArrayOfUnsignedS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfUnsignedS2DIter &) const;
    bool operator != (const RWArrayOfUnsignedS2DIter &) const;
    // Assignment operators
    RWArrayOfUnsignedS2DIter &operator = (const RWArrayOfUnsignedS2DIter &);    // copy another iterator
    RWArrayOfUnsignedS2DIter &operator = (ArrayOfUnsignedS2D &);    // iterator for read / write
    // Dref operator
    UnsignedS2D &operator * ();                         // access for read / write
    const UnsignedS2D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedS2DIter class - Read only data iterator class for ArrayOfUnsignedS2D class.

class RArrayOfUnsignedS2DIter
{
public:
    RArrayOfUnsignedS2DIter();
    RArrayOfUnsignedS2DIter(const RArrayOfUnsignedS2DIter &);
    RArrayOfUnsignedS2DIter(const RWArrayOfUnsignedS2DIter &);
    ~RArrayOfUnsignedS2DIter();
    // Traversal operators
    RArrayOfUnsignedS2DIter &operator ++ ();
    RArrayOfUnsignedS2DIter &operator += (int);
    RArrayOfUnsignedS2DIter &operator -- ();
    RArrayOfUnsignedS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfUnsignedS2DIter &) const;
    bool operator != (const RArrayOfUnsignedS2DIter &) const;
    // Assignment operators
    RArrayOfUnsignedS2DIter &operator = (const RArrayOfUnsignedS2DIter &);    // copy another iterator
    RArrayOfUnsignedS2DIter &operator = (const RWArrayOfUnsignedS2DIter &);    // copy RW iterator
    RArrayOfUnsignedS2DIter &operator = (const ArrayOfUnsignedS2D &);    // iterator for read / write
    // Dref operator
    const UnsignedS2D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedS2D class

class ArrayOfUnsignedS2D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfUnsignedS2D(int size = 0);          // default and initialization constructor, size only
    explicit ArrayOfUnsignedS2D(int size, const UnsignedS2D &val);    // initialization constructor, size and default
    explicit ArrayOfUnsignedS2D(const MagicVar &);               // initialize with UTL_VOID, etc.
    explicit ArrayOfUnsignedS2D(ArrayOfUnsignedS2D &);  // non const copy constructor
    ArrayOfUnsignedS2D(const ArrayOfUnsignedS2D &);     // copy constructor
    ~ArrayOfUnsignedS2D();                              // destructor
    // Special operators
    UnsignedS2D &operator [] (int);                     // read or write a location
    const UnsignedS2D operator [] (int) const;          // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const UnsignedS2D &) const;       // logical equal
    bool operator == (const ArrayOfUnsignedS2D &) const;    // logical equal
    bool operator != (const UnsignedS2D &) const;       // logical not equal
    bool operator != (const ArrayOfUnsignedS2D &) const;    // logical not equal
    // Assignment operators
    ArrayOfUnsignedS2D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    ArrayOfUnsignedS2D &operator = (const UnsignedS2D &);    // equal
    ArrayOfUnsignedS2D &operator = (const ArrayOfUnsignedS2D &);    // equal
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
    const ArrayOfUnsignedS2D Slice(int start, int end) const;    // readable version
    ArrayOfUnsignedS2D Slice(int start, int end);       // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const UnsignedS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfUnsignedS2DIter Begin();             // read / write version
    const RArrayOfUnsignedS2DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfUnsignedS2DIter RBegin();            // read / write version
    const RArrayOfUnsignedS2DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const UnsignedS2D &) const;
    bool AnyEqual(const ArrayOfUnsignedS2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const UnsignedS2D &) const;
    bool AllNotEqual(const ArrayOfUnsignedS2D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const UnsignedS2D &) const;
    const BoolS1D Equal(const ArrayOfUnsignedS2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const UnsignedS2D &) const;
    const BoolS1D NotEqual(const ArrayOfUnsignedS2D &) const;

    friend class RWArrayOfUnsignedS2DIter;
    friend class RArrayOfUnsignedS2DIter;
protected:
    explicit ArrayOfUnsignedS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfUnsignedM2DIter class - Read / Write data iterator class for ArrayOfUnsignedM2D class.

class ArrayOfUnsignedM2D;                               // forward reference


class RWArrayOfUnsignedM2DIter
{
public:
    RWArrayOfUnsignedM2DIter();
    RWArrayOfUnsignedM2DIter(const RWArrayOfUnsignedM2DIter &);
    ~RWArrayOfUnsignedM2DIter();
    // Traversal operators
    RWArrayOfUnsignedM2DIter &operator ++ ();
    RWArrayOfUnsignedM2DIter &operator += (int);
    RWArrayOfUnsignedM2DIter &operator -- ();
    RWArrayOfUnsignedM2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfUnsignedM2DIter &) const;
    bool operator != (const RWArrayOfUnsignedM2DIter &) const;
    // Assignment operators
    RWArrayOfUnsignedM2DIter &operator = (const RWArrayOfUnsignedM2DIter &);    // copy another iterator
    RWArrayOfUnsignedM2DIter &operator = (ArrayOfUnsignedM2D &);    // iterator for read / write
    // Dref operator
    UnsignedM2D &operator * ();                         // access for read / write
    const UnsignedM2D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedM2DIter class - Read only data iterator class for ArrayOfUnsignedM2D class.

class RArrayOfUnsignedM2DIter
{
public:
    RArrayOfUnsignedM2DIter();
    RArrayOfUnsignedM2DIter(const RArrayOfUnsignedM2DIter &);
    RArrayOfUnsignedM2DIter(const RWArrayOfUnsignedM2DIter &);
    ~RArrayOfUnsignedM2DIter();
    // Traversal operators
    RArrayOfUnsignedM2DIter &operator ++ ();
    RArrayOfUnsignedM2DIter &operator += (int);
    RArrayOfUnsignedM2DIter &operator -- ();
    RArrayOfUnsignedM2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfUnsignedM2DIter &) const;
    bool operator != (const RArrayOfUnsignedM2DIter &) const;
    // Assignment operators
    RArrayOfUnsignedM2DIter &operator = (const RArrayOfUnsignedM2DIter &);    // copy another iterator
    RArrayOfUnsignedM2DIter &operator = (const RWArrayOfUnsignedM2DIter &);    // copy RW iterator
    RArrayOfUnsignedM2DIter &operator = (const ArrayOfUnsignedM2D &);    // iterator for read / write
    // Dref operator
    const UnsignedM2D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedM2D class

class ArrayOfUnsignedM2D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfUnsignedM2D(int size = 0);          // default and initialization constructor, size only
    explicit ArrayOfUnsignedM2D(int size, const UnsignedM2D &val);    // initialization constructor, size and default
    explicit ArrayOfUnsignedM2D(const MagicVar &);               // initialize with UTL_VOID, etc.
    explicit ArrayOfUnsignedM2D(ArrayOfUnsignedM2D &);  // non const copy constructor
    ArrayOfUnsignedM2D(const ArrayOfUnsignedM2D &);     // copy constructor
    ~ArrayOfUnsignedM2D();                              // destructor
    // Special operators
    UnsignedM2D &operator [] (int);                     // read or write a location
    const UnsignedM2D operator [] (int) const;          // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const UnsignedM2D &) const;       // logical equal
    bool operator == (const ArrayOfUnsignedM2D &) const;    // logical equal
    bool operator != (const UnsignedM2D &) const;       // logical not equal
    bool operator != (const ArrayOfUnsignedM2D &) const;    // logical not equal
    // Assignment operators
    ArrayOfUnsignedM2D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    ArrayOfUnsignedM2D &operator = (const UnsignedM2D &);    // equal
    ArrayOfUnsignedM2D &operator = (const ArrayOfUnsignedM2D &);    // equal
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
    const ArrayOfUnsignedM2D Slice(int start, int end) const;    // readable version
    ArrayOfUnsignedM2D Slice(int start, int end);       // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const UnsignedM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfUnsignedM2DIter Begin();             // read / write version
    const RArrayOfUnsignedM2DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfUnsignedM2DIter RBegin();            // read / write version
    const RArrayOfUnsignedM2DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const UnsignedM2D &) const;
    bool AnyEqual(const ArrayOfUnsignedM2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const UnsignedM2D &) const;
    bool AllNotEqual(const ArrayOfUnsignedM2D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const UnsignedM2D &) const;
    const BoolS1D Equal(const ArrayOfUnsignedM2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const UnsignedM2D &) const;
    const BoolS1D NotEqual(const ArrayOfUnsignedM2D &) const;

    friend class RWArrayOfUnsignedM2DIter;
    friend class RArrayOfUnsignedM2DIter;
protected:
    explicit ArrayOfUnsignedM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfUnsignedS3DIter class - Read / Write data iterator class for ArrayOfUnsignedS3D class.

class ArrayOfUnsignedS3D;                               // forward reference


class RWArrayOfUnsignedS3DIter
{
public:
    RWArrayOfUnsignedS3DIter();
    RWArrayOfUnsignedS3DIter(const RWArrayOfUnsignedS3DIter &);
    ~RWArrayOfUnsignedS3DIter();
    // Traversal operators
    RWArrayOfUnsignedS3DIter &operator ++ ();
    RWArrayOfUnsignedS3DIter &operator += (int);
    RWArrayOfUnsignedS3DIter &operator -- ();
    RWArrayOfUnsignedS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfUnsignedS3DIter &) const;
    bool operator != (const RWArrayOfUnsignedS3DIter &) const;
    // Assignment operators
    RWArrayOfUnsignedS3DIter &operator = (const RWArrayOfUnsignedS3DIter &);    // copy another iterator
    RWArrayOfUnsignedS3DIter &operator = (ArrayOfUnsignedS3D &);    // iterator for read / write
    // Dref operator
    UnsignedS3D &operator * ();                         // access for read / write
    const UnsignedS3D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedS3DIter class - Read only data iterator class for ArrayOfUnsignedS3D class.

class RArrayOfUnsignedS3DIter
{
public:
    RArrayOfUnsignedS3DIter();
    RArrayOfUnsignedS3DIter(const RArrayOfUnsignedS3DIter &);
    RArrayOfUnsignedS3DIter(const RWArrayOfUnsignedS3DIter &);
    ~RArrayOfUnsignedS3DIter();
    // Traversal operators
    RArrayOfUnsignedS3DIter &operator ++ ();
    RArrayOfUnsignedS3DIter &operator += (int);
    RArrayOfUnsignedS3DIter &operator -- ();
    RArrayOfUnsignedS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfUnsignedS3DIter &) const;
    bool operator != (const RArrayOfUnsignedS3DIter &) const;
    // Assignment operators
    RArrayOfUnsignedS3DIter &operator = (const RArrayOfUnsignedS3DIter &);    // copy another iterator
    RArrayOfUnsignedS3DIter &operator = (const RWArrayOfUnsignedS3DIter &);    // copy RW iterator
    RArrayOfUnsignedS3DIter &operator = (const ArrayOfUnsignedS3D &);    // iterator for read / write
    // Dref operator
    const UnsignedS3D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedS3D class

class ArrayOfUnsignedS3D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfUnsignedS3D(int size = 0);          // default and initialization constructor, size only
    explicit ArrayOfUnsignedS3D(int size, const UnsignedS3D &val);    // initialization constructor, size and default
    explicit ArrayOfUnsignedS3D(const MagicVar &);               // initialize with UTL_VOID, etc.
    explicit ArrayOfUnsignedS3D(ArrayOfUnsignedS3D &);  // non const copy constructor
    ArrayOfUnsignedS3D(const ArrayOfUnsignedS3D &);     // copy constructor
    ~ArrayOfUnsignedS3D();                              // destructor
    // Special operators
    UnsignedS3D &operator [] (int);                     // read or write a location
    const UnsignedS3D operator [] (int) const;          // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const UnsignedS3D &) const;       // logical equal
    bool operator == (const ArrayOfUnsignedS3D &) const;    // logical equal
    bool operator != (const UnsignedS3D &) const;       // logical not equal
    bool operator != (const ArrayOfUnsignedS3D &) const;    // logical not equal
    // Assignment operators
    ArrayOfUnsignedS3D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    ArrayOfUnsignedS3D &operator = (const UnsignedS3D &);    // equal
    ArrayOfUnsignedS3D &operator = (const ArrayOfUnsignedS3D &);    // equal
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
    const ArrayOfUnsignedS3D Slice(int start, int end) const;    // readable version
    ArrayOfUnsignedS3D Slice(int start, int end);       // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const UnsignedS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfUnsignedS3DIter Begin();             // read / write version
    const RArrayOfUnsignedS3DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfUnsignedS3DIter RBegin();            // read / write version
    const RArrayOfUnsignedS3DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const UnsignedS3D &) const;
    bool AnyEqual(const ArrayOfUnsignedS3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const UnsignedS3D &) const;
    bool AllNotEqual(const ArrayOfUnsignedS3D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const UnsignedS3D &) const;
    const BoolS1D Equal(const ArrayOfUnsignedS3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const UnsignedS3D &) const;
    const BoolS1D NotEqual(const ArrayOfUnsignedS3D &) const;

    friend class RWArrayOfUnsignedS3DIter;
    friend class RArrayOfUnsignedS3DIter;
protected:
    explicit ArrayOfUnsignedS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfUnsignedM3DIter class - Read / Write data iterator class for ArrayOfUnsignedM3D class.

class ArrayOfUnsignedM3D;                               // forward reference


class RWArrayOfUnsignedM3DIter
{
public:
    RWArrayOfUnsignedM3DIter();
    RWArrayOfUnsignedM3DIter(const RWArrayOfUnsignedM3DIter &);
    ~RWArrayOfUnsignedM3DIter();
    // Traversal operators
    RWArrayOfUnsignedM3DIter &operator ++ ();
    RWArrayOfUnsignedM3DIter &operator += (int);
    RWArrayOfUnsignedM3DIter &operator -- ();
    RWArrayOfUnsignedM3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfUnsignedM3DIter &) const;
    bool operator != (const RWArrayOfUnsignedM3DIter &) const;
    // Assignment operators
    RWArrayOfUnsignedM3DIter &operator = (const RWArrayOfUnsignedM3DIter &);    // copy another iterator
    RWArrayOfUnsignedM3DIter &operator = (ArrayOfUnsignedM3D &);    // iterator for read / write
    // Dref operator
    UnsignedM3D &operator * ();                         // access for read / write
    const UnsignedM3D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedM3DIter class - Read only data iterator class for ArrayOfUnsignedM3D class.

class RArrayOfUnsignedM3DIter
{
public:
    RArrayOfUnsignedM3DIter();
    RArrayOfUnsignedM3DIter(const RArrayOfUnsignedM3DIter &);
    RArrayOfUnsignedM3DIter(const RWArrayOfUnsignedM3DIter &);
    ~RArrayOfUnsignedM3DIter();
    // Traversal operators
    RArrayOfUnsignedM3DIter &operator ++ ();
    RArrayOfUnsignedM3DIter &operator += (int);
    RArrayOfUnsignedM3DIter &operator -- ();
    RArrayOfUnsignedM3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfUnsignedM3DIter &) const;
    bool operator != (const RArrayOfUnsignedM3DIter &) const;
    // Assignment operators
    RArrayOfUnsignedM3DIter &operator = (const RArrayOfUnsignedM3DIter &);    // copy another iterator
    RArrayOfUnsignedM3DIter &operator = (const RWArrayOfUnsignedM3DIter &);    // copy RW iterator
    RArrayOfUnsignedM3DIter &operator = (const ArrayOfUnsignedM3D &);    // iterator for read / write
    // Dref operator
    const UnsignedM3D operator * () const;              // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedM3D class

class ArrayOfUnsignedM3D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfUnsignedM3D(int size = 0);          // default and initialization constructor, size only
    explicit ArrayOfUnsignedM3D(int size, const UnsignedM3D &val);    // initialization constructor, size and default
    explicit ArrayOfUnsignedM3D(const MagicVar &);               // initialize with UTL_VOID, etc.
    explicit ArrayOfUnsignedM3D(ArrayOfUnsignedM3D &);  // non const copy constructor
    ArrayOfUnsignedM3D(const ArrayOfUnsignedM3D &);     // copy constructor
    ~ArrayOfUnsignedM3D();                              // destructor
    // Special operators
    UnsignedM3D &operator [] (int);                     // read or write a location
    const UnsignedM3D operator [] (int) const;          // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const UnsignedM3D &) const;       // logical equal
    bool operator == (const ArrayOfUnsignedM3D &) const;    // logical equal
    bool operator != (const UnsignedM3D &) const;       // logical not equal
    bool operator != (const ArrayOfUnsignedM3D &) const;    // logical not equal
    // Assignment operators
    ArrayOfUnsignedM3D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    ArrayOfUnsignedM3D &operator = (const UnsignedM3D &);    // equal
    ArrayOfUnsignedM3D &operator = (const ArrayOfUnsignedM3D &);    // equal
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
    const ArrayOfUnsignedM3D Slice(int start, int end) const;    // readable version
    ArrayOfUnsignedM3D Slice(int start, int end);       // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const UnsignedM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfUnsignedM3DIter Begin();             // read / write version
    const RArrayOfUnsignedM3DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfUnsignedM3DIter RBegin();            // read / write version
    const RArrayOfUnsignedM3DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const UnsignedM3D &) const;
    bool AnyEqual(const ArrayOfUnsignedM3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const UnsignedM3D &) const;
    bool AllNotEqual(const ArrayOfUnsignedM3D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const UnsignedM3D &) const;
    const BoolS1D Equal(const ArrayOfUnsignedM3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const UnsignedM3D &) const;
    const BoolS1D NotEqual(const ArrayOfUnsignedM3D &) const;

    friend class RWArrayOfUnsignedM3DIter;
    friend class RArrayOfUnsignedM3DIter;
protected:
    explicit ArrayOfUnsignedM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// Operators
UnsignedS operator + (unsigned, const UnsignedS &);
UnsignedS operator - (unsigned, const UnsignedS &);
UnsignedS operator * (unsigned, const UnsignedS &);
UnsignedS operator / (unsigned, const UnsignedS &);
UnsignedS operator % (unsigned, const UnsignedS &);

UnsignedM operator + (unsigned, const UnsignedM &);
UnsignedM operator - (unsigned, const UnsignedM &);
UnsignedM operator * (unsigned, const UnsignedM &);
UnsignedM operator / (unsigned, const UnsignedM &);
UnsignedM operator % (unsigned, const UnsignedM &);

// Array template constructors
template<size_t DIM>
UnsignedS1D::UnsignedS1D(const unsigned (&arr)[DIM]) : BasicVar(SV_UINT, SV_ARRAY_S1D)
{
    CResize(DIM,arr);
}

template<size_t DIM>
UnsignedM1D::UnsignedM1D(const unsigned (&arr)[DIM]) : BasicVar(SV_UINT, SV_ARRAY_M1D)
{
    CResize(DIM,arr);
}

template<size_t DIM1, size_t DIM2>
UnsignedS2D::UnsignedS2D(const unsigned (&arr)[DIM1][DIM2]) : BasicVar(SV_UINT, SV_ARRAY_S2D)
{
    CResize(DIM1,DIM2,reinterpret_cast<const unsigned*>(arr));
}

template<size_t DIM1, size_t DIM2>
UnsignedM2D::UnsignedM2D(const unsigned (&arr)[DIM1][DIM2]) : BasicVar(SV_UINT, SV_ARRAY_M2D)
{
    CResize(DIM1,DIM2,reinterpret_cast<const unsigned*>(arr));
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
UnsignedS3D::UnsignedS3D(const unsigned (&arr)[DIM1][DIM2][DIM3]) : BasicVar(SV_UINT, SV_ARRAY_S3D)
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const unsigned*>(arr));
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
UnsignedM3D::UnsignedM3D(const unsigned (&arr)[DIM1][DIM2][DIM3]) : BasicVar(SV_UINT, SV_ARRAY_M3D)
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const unsigned*>(arr));
}

// Array template operators
template<size_t DIM>
UnsignedS1D &UnsignedS1D::operator = (const unsigned (&arr)[DIM])
{
    CResize(DIM,arr);
    return *this;
}

template<size_t DIM>
UnsignedM1D & UnsignedM1D::operator =(const unsigned (&arr)[DIM])
{
    CResize(DIM,arr);
    return *this;
}

template<size_t DIM1, size_t DIM2>
UnsignedS2D & UnsignedS2D::operator =(const unsigned (&arr)[DIM1][DIM2])
{
    CResize(DIM1,DIM2,reinterpret_cast<const unsigned*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2>
UnsignedM2D & UnsignedM2D::operator =(const unsigned (&arr)[DIM1][DIM2])
{
    CResize(DIM1,DIM2,reinterpret_cast<const unsigned*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
UnsignedS3D & UnsignedS3D::operator =(const unsigned (&arr)[DIM1][DIM2][DIM3])
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const unsigned*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
UnsignedM3D & UnsignedM3D::operator =(const unsigned (&arr)[DIM1][DIM2][DIM3])
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const unsigned*>(arr));
    return *this;
}

} // namespace UTL


