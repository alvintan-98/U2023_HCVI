#pragma once

#include "IntVars.h"

// ****************************** Unison ***************************************
// UnsignedVars.h
// Structured variable definitions for Unsigned classes.
// ****************************** Unison ***************************************

/** @file
@brief Defines @ref Unsigned "Unsigned" structured variables */
/** @defgroup Unsigned Unsigned
@{
@ingroup StructuredVariables
*/

namespace UTL {

extern MagicVar UTL_VOID; // Predeclare UTL_VOID
// ***************************************************************************** 
// UnsignedS class

/** @defgroup UnsignedSM Unsigned Site-Less and Multisite
@{
@ingroup Unsigned
*/
/** @brief Class for UnsignedS */
class UnsignedS : public BasicVar
{
public:
    /** @defgroup Unsigned_CONSTRUCTORS Instantiation and Initialization
    @{
    @ingroup UnsignedSM
    */
    // Administration
    /** See @ref Type_Constructors */
    UnsignedS(unsigned uval = 0);                       // default and initialization constructor
    /** See @ref Type_Constructors */
    explicit UnsignedS(const MagicVar &);                        // initialize with UTL_VOID, etc.
    /** See @ref Type_Constructors */
    UnsignedS(const UnsignedS &);                       // copy constructor
    /** See @ref Type_Constructors */
    explicit UnsignedS(const StringS &);                // Expr constructor
    /** See @ref Type_Constructors */
    ~UnsignedS();                                       // destructor
    /** @} */

    // Unary operators
    /** @defgroup Unsigned_UNARY Unary Operators
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Operators */
    UnsignedS &operator ++ ();                          // pre increment
    /** See @ref Type_Operators */
    UnsignedS &operator -- ();                          // pre decrement
    /** See @ref Type_Operators */
    const UnsignedS operator ~ () const;                // binary compliment
    /** @} */

    // Arithmetic operators
    /** @defgroup Unsigned_ARITH Arithmetic Operators
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Math */
    const UnsignedS operator + (unsigned) const;        // addition
    /** See @ref Type_Math */
    const UnsignedS operator + (const UnsignedS &) const;    // addition
    /** See @ref Type_Math */
    const UnsignedS operator - (unsigned) const;        // subtraction
    /** See @ref Type_Math */
    const UnsignedS operator - (const UnsignedS &) const;    // subtraction
    /** See @ref Type_Math */
    const UnsignedS operator * (unsigned) const;        // multiplication
    /** See @ref Type_Math */
    const UnsignedS operator * (const UnsignedS &) const;    // multiplication
    /** See @ref Type_Math */
    const UnsignedS operator / (unsigned) const;        // division
    /** See @ref Type_Math */
    const UnsignedS operator / (const UnsignedS &) const;    // division
    /** See @ref Type_Math */
    const UnsignedS operator % (unsigned) const;        // modulo
    /** See @ref Type_Math */
    const UnsignedS operator % (const UnsignedS &) const;    // modulo
    /** @} */
    // Bitwise operators
    /** @defgroup Unsigned_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Bitwise */
    const UnsignedS operator << (unsigned) const;       // left shift
    /** See @ref Type_Bitwise */
    const UnsignedS operator << (const UnsignedS &) const;    // left shift
    /** See @ref Type_Bitwise */
    const UnsignedS operator >> (unsigned) const;       // right shift
    /** See @ref Type_Bitwise */
    const UnsignedS operator >> (const UnsignedS &) const;    // right shift
    /** See @ref Type_Bitwise */
    const UnsignedS operator & (unsigned) const;        // and
    /** See @ref Type_Bitwise */
    const UnsignedS operator & (const UnsignedS &) const;    // and
    /** See @ref Type_Bitwise */
    const UnsignedS operator | (unsigned) const;        // or
    /** See @ref Type_Bitwise */
    const UnsignedS operator | (const UnsignedS &) const;    // or
    /** See @ref Type_Bitwise */
    const UnsignedS operator ^ (unsigned) const;        // exclusive or
    /** See @ref Type_Bitwise */
    const UnsignedS operator ^ (const UnsignedS &) const;    // exclusive or
    /** @} */
    // Conditional operators
    /** @defgroup Unsigned_COND Conditional Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator == (unsigned) const;                  // logical equal
    /** See @ref Type_Cond */
    bool operator == (const UnsignedS &) const;         // logical equal
    /** See @ref Type_Cond */
    bool operator != (unsigned) const;                  // logical not equal
    /** See @ref Type_Cond */
    bool operator != (const UnsignedS &) const;         // logical not equal
    /** See @ref Type_Cond */
    bool operator < (unsigned) const;                   // logical less than
    /** See @ref Type_Cond */
    bool operator < (const UnsignedS &) const;          // logical less than
    /** See @ref Type_Cond */
    bool operator <= (unsigned) const;                  // logical less than or equal
    /** See @ref Type_Cond */
    bool operator <= (const UnsignedS &) const;         // logical less than or equal
    /** See @ref Type_Cond */
    bool operator > (unsigned) const;                   // logical greater than
    /** See @ref Type_Cond */
    bool operator > (const UnsignedS &) const;          // logical greater than
    /** See @ref Type_Cond */
    bool operator >= (unsigned) const;                  // logical greater than or equal
    /** See @ref Type_Cond */
    bool operator >= (const UnsignedS &) const;         // logical greater than or equal
    /** @} */
    // Assignment operators
    /** @defgroup Unsigned_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Assign */
    UnsignedS &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    /** See @ref Type_Assign */
    UnsignedS &operator = (unsigned);                   // equal
    /** See @ref Type_Assign */
    UnsignedS &operator = (const UnsignedS &);          // equal
    /** See @ref Type_Assign */
    UnsignedS &operator += (unsigned);                  // plus equal
    /** See @ref Type_Assign */
    UnsignedS &operator += (const UnsignedS &);         // plus equal
    /** See @ref Type_Assign */
    UnsignedS &operator -= (unsigned);                  // minus equal
    /** See @ref Type_Assign */
    UnsignedS &operator -= (const UnsignedS &);         // minus equal
    /** See @ref Type_Assign */
    UnsignedS &operator *= (unsigned);                  // times equal
    /** See @ref Type_Assign */
    UnsignedS &operator *= (const UnsignedS &);         // times equal
    /** See @ref Type_Assign */
    UnsignedS &operator /= (unsigned);                  // divide equal
    /** See @ref Type_Assign */
    UnsignedS &operator /= (const UnsignedS &);         // divide equal
    /** See @ref Type_Assign */
    UnsignedS &operator %= (unsigned);                  // modulo equal
    /** See @ref Type_Assign */
    UnsignedS &operator %= (const UnsignedS &);         // modulo equal
    /** See @ref Type_Assign */
    UnsignedS &operator <<= (unsigned);                 // left shift equal
    /** See @ref Type_Assign */
    UnsignedS &operator <<= (const UnsignedS &);        // left shift equal
    /** See @ref Type_Assign */
    UnsignedS &operator >>= (unsigned);                 // right shift equal
    /** See @ref Type_Assign */
    UnsignedS &operator >>= (const UnsignedS &);        // right shift equal
    /** See @ref Type_Assign */
    UnsignedS &operator &= (unsigned);                  // and equal
    /** See @ref Type_Assign */
    UnsignedS &operator &= (const UnsignedS &);         // and equal
    /** See @ref Type_Assign */
    UnsignedS &operator |= (unsigned);                  // or equal
    /** See @ref Type_Assign */
    UnsignedS &operator |= (const UnsignedS &);         // or equal
    /** See @ref Type_Assign */
    UnsignedS &operator ^= (unsigned);                  // exclusive or equal
    /** See @ref Type_Assign */
    UnsignedS &operator ^= (const UnsignedS &);         // exclusive or equal
    /** @} */
    // Casting operators
    /** @defgroup Unsigned_CAST Type Casting Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Cast_Oper */
    operator unsigned () const;                         // get an unsigned int back
    /** See @ref Type_Cast_Oper */
    operator const IntS () const;                       // get an IntS back
    /** See @ref Type_Cast_Oper */
    operator const FloatS () const;                     // get a FloatS back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    /** @} */
    /** @defgroup Unsigned_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    // rotate number of bits left through wordsize bits
    /** See @ref Type_bitwise_rotate "Bitwise Rotate" */
    const UnsignedS RotateLeft(int bits, unsigned wordsize) const;
    // rotate number of bits right through wordsize bits
    /** See @ref Type_bitwise_rotate "Bitwise Rotate" */
    const UnsignedS RotateRight(int bits, unsigned wordsize) const;
    /** @} */

    /** See @ref Type_Assign */
    UnsignedS & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((unsigned)v1);
    }

    /** @defgroup Unsigned_COND Conditional Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    // The following methods are provided because the compiler defines
    // constant values as an int which would normally require the user
    // to cast the const value. Example: (unsigned)10. These inline
    // methods do the cast for the user without any incurred performance.
    /** See @ref Type_Cond */
    bool operator == (int v1) const
    {
        return operator == ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator != (int v1) const
    {
        return operator != ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator < (int v1) const
    {
        return operator < ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator <= (int v1) const
    {
        return operator <= ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator > (int v1) const
    {
        return operator > ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator >= (int v1) const
    {
        return operator >= ((unsigned)v1);
    }
    /** @} */
    /** @defgroup Unsigned_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Bitwise */
    const UnsignedS operator << (int v1) const
    {
        return operator << ((unsigned)v1);
    }
    /** See @ref Type_Bitwise */
    const UnsignedS operator >> (int v1) const
    {
        return operator >> ((unsigned)v1);
    }
    /** See @ref Type_Bitwise */
    const UnsignedS operator & (int v1) const
    {
        return operator & ((unsigned)v1);
    }
    /** See @ref Type_Bitwise */
    const UnsignedS operator | (int v1) const
    {
        return operator | ((unsigned)v1);
    }
    /** See @ref Type_Bitwise */
    const UnsignedS operator ^ (int v1) const
    {
        return operator ^ ((unsigned)v1);
    }
    /** @} */
    /** @defgroup Unsigned_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Assign */
    UnsignedS &operator = (int v1)
    {
        return operator = ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator += (int v1)
    {
        return operator += ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator -= (int v1)
    {
        return operator -= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator *= (int v1)
    {
        return operator *= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator /= (int v1)
    {
        return operator /= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator %= (int v1)
    {
        return operator %= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator <<= (int v1)
    {
        return operator <<= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator >>= (int v1)
    {
        return operator >>= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator &= (int v1)
    {
        return operator &= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator |= (int v1)
    {
       return operator |= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator ^= (int v1)
    {
        return operator ^= ((unsigned)v1);
    }

    /** See @ref Type_Assign */
    UnsignedS &operator = (const IntS & v1)
    {
        if(v1.Valid())
            return operator = ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator = (const StringS &);
    /** See @ref Type_Assign */
    UnsignedS &operator += (const IntS & v1)
    {
        if(v1.Valid())
            return operator += ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator -= (const IntS & v1)
    {
        if(v1.Valid())
            return operator -= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator *= (const IntS & v1)
    {
        if(v1.Valid())
            return operator *= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator /= (const IntS & v1)
    {
        if(v1.Valid())
            return operator /= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator %= (const IntS & v1)
    {
        if(v1.Valid())
            return operator %= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator <<= (const IntS & v1)
    {
        if(v1.Valid())
            return operator <<= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator >>= (const IntS & v1)
    {
        if(v1.Valid())
            return operator >>= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator &= (const IntS & v1)
    {
        if(v1.Valid())
            return operator &= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator |= (const IntS & v1)
    {
        if(v1.Valid())
            return operator |= ((unsigned)(int)v1);
        return operator = (UTL_VOID);
    }
    /** See @ref Type_Assign */
    UnsignedS &operator ^= (const IntS & v1)
    {
        if(v1.Valid())
            return operator ^= ((unsigned)(int)v1);
        return operator = (UTL_VOID);   
    }
    /** @} */
    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_SCALAR_S;
protected:
    explicit UnsignedS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// UnsignedM class

/** @brief Class for UnsignedM  */
class UnsignedM : public BasicVar
{
public:
    // Administration
    /** @defgroup Unsigned_CONSTRUCTORS Instantiation and Initialization
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Constructors */
    UnsignedM();
    /** See @ref Type_Constructors */
    UnsignedM(unsigned ival);                           // initialization constructor
    /** See @ref Type_Constructors */
    UnsignedM(const UnsignedS &);                       // initialization constructor
    /** See @ref Type_Constructors */
    explicit UnsignedM(const MagicVar &);                        // initialize with UTL_VOID, etc.
    /** See @ref Type_Constructors */
    UnsignedM(const UnsignedM &);                       // copy constructor
    /** See @ref Type_Constructors */
    explicit UnsignedM(const StringS &);                // Expr constructor
    /** See @ref Type_Constructors */
    ~UnsignedM();                                       // destructor
    /** @} */

    /** @defgroup Unsigned_UNARY Unary Operators
    @{
    @ingroup UnsignedSM
    */
    // Special operators
    /** See @ref Site_Operators */
    UnsignedSRef operator [] (SITE);                    // access to data on specified site
    /** See @ref Site_Operators */
    const UnsignedS operator [] (SITE) const;                 // safe access version for reading
    // Unary operators
    /** See @ref Type_Operators */
    UnsignedM &operator ++ ();                          // pre increment
    /** See @ref Type_Operators */
    UnsignedM &operator -- ();                          // pre decrement
    /** See @ref Type_Operators */
    const UnsignedM operator ~ () const;                // binary compliment
    /** @} */
    // Arithmetic operators
    /** @defgroup Unsigned_ARITH Arithmetic Operators
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Math */
    const UnsignedM operator + (unsigned) const;        // addition
    /** See @ref Type_Math */
    const UnsignedM operator + (const UnsignedS &) const;    // addition
    /** See @ref Type_Math */
    const UnsignedM operator + (const UnsignedM &) const;    // addition
    /** See @ref Type_Math */
    const UnsignedM operator - (unsigned) const;        // subtraction
    /** See @ref Type_Math */
    const UnsignedM operator - (const UnsignedS &) const;    // subtraction
    /** See @ref Type_Math */
    const UnsignedM operator - (const UnsignedM &) const;    // subtraction
    /** See @ref Type_Math */
    const UnsignedM operator * (unsigned) const;        // multiplication
    /** See @ref Type_Math */
    const UnsignedM operator * (const UnsignedS &) const;    // multiplication
    /** See @ref Type_Math */
    const UnsignedM operator * (const UnsignedM &) const;    // multiplication
    /** See @ref Type_Math */
    const UnsignedM operator / (unsigned) const;        // division
    /** See @ref Type_Math */
    const UnsignedM operator / (const UnsignedS &) const;    // division
    /** See @ref Type_Math */
    const UnsignedM operator / (const UnsignedM &) const;    // division
    /** See @ref Type_Math */
    const UnsignedM operator % (unsigned) const;        // modulo
    /** See @ref Type_Math */
    const UnsignedM operator % (const UnsignedS &) const;    // modulo
    /** See @ref Type_Math */
    const UnsignedM operator % (const UnsignedM &) const;    // modulo
    /** @} */
    // Bitwise operators
    /** See @ref Type_Math */
    /** @defgroup Unsigned_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Bitwise */
    const UnsignedM operator << (unsigned) const;       // left shift
    /** See @ref Type_Bitwise */
    const UnsignedM operator << (const UnsignedS &) const;    // left shift
    /** See @ref Type_Bitwise */
    const UnsignedM operator << (const UnsignedM &) const;    // left shift
    /** See @ref Type_Bitwise */
    const UnsignedM operator >> (unsigned) const;       // right shift
    /** See @ref Type_Bitwise */
    const UnsignedM operator >> (const UnsignedS &) const;    // right shift
    /** See @ref Type_Bitwise */
    const UnsignedM operator >> (const UnsignedM &) const;    // right shift
    /** See @ref Type_Bitwise */
    const UnsignedM operator & (unsigned) const;        // and
    /** See @ref Type_Bitwise */
    const UnsignedM operator & (const UnsignedS &) const;    // and
    /** See @ref Type_Bitwise */
    const UnsignedM operator & (const UnsignedM &) const;    // and
    /** See @ref Type_Bitwise */
    const UnsignedM operator | (unsigned) const;        // or
    /** See @ref Type_Bitwise */
    const UnsignedM operator | (const UnsignedS &) const;    // or
    /** See @ref Type_Bitwise */
    const UnsignedM operator | (const UnsignedM &) const;    // or
    /** See @ref Type_Bitwise */
    const UnsignedM operator ^ (unsigned) const;        // exclusive or
    /** See @ref Type_Bitwise */
    const UnsignedM operator ^ (const UnsignedS &) const;    // exclusive or
    /** See @ref Type_Bitwise */
    const UnsignedM operator ^ (const UnsignedM &) const;    // exclusive or
    /** @} */
    // Conditional operators
    /** @defgroup Unsigned_COND Conditional Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator == (unsigned) const;                  // logical equal
    /** See @ref Type_Cond */
    bool operator == (const UnsignedS &) const;         // logical equal
    /** See @ref Type_Cond */
    bool operator == (const UnsignedM &) const;         // logical equal
    /** See @ref Type_Cond */
    bool operator != (unsigned) const;                  // logical not equal
    /** See @ref Type_Cond */
    bool operator != (const UnsignedS &) const;         // logical not equal
    /** See @ref Type_Cond */
    bool operator != (const UnsignedM &) const;         // logical not equal
    /** See @ref Type_Cond */
    bool operator < (unsigned) const;                   // logical less than
    /** See @ref Type_Cond */
    bool operator < (const UnsignedS &) const;          // logical less than
    /** See @ref Type_Cond */
    bool operator < (const UnsignedM &) const;          // logical less than
    /** See @ref Type_Cond */
    bool operator <= (unsigned) const;                  // logical less than or equal
    /** See @ref Type_Cond */
    bool operator <= (const UnsignedS &) const;         // logical less than or equal
    /** See @ref Type_Cond */
    bool operator <= (const UnsignedM &) const;         // logical less than or equal
    /** See @ref Type_Cond */
    bool operator > (unsigned) const;                   // logical greater than
    /** See @ref Type_Cond */
    bool operator > (const UnsignedS &) const;          // logical greater than
    /** See @ref Type_Cond */
    bool operator > (const UnsignedM &) const;          // logical greater than
    /** See @ref Type_Cond */
    bool operator >= (unsigned) const;                  // logical greater than or equal
    /** See @ref Type_Cond */
    bool operator >= (const UnsignedS &) const;         // logical greater than or equal
    /** See @ref Type_Cond */
    bool operator >= (const UnsignedM &) const;         // logical greater than or equal
    /** @} */
    // Assignment operators
    /** @defgroup Unsigned_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Assign */
    UnsignedM &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    /** See @ref Type_Assign */
    UnsignedM &operator = (unsigned);                   // equal
    /** See @ref Type_Assign */
    UnsignedM &operator = (const UnsignedS &);          // equal
    /** See @ref Type_Assign */
    UnsignedM &operator = (const UnsignedM &);          // equal
    /** See @ref Type_Assign */
    UnsignedM &operator += (unsigned);                  // plus equal
    /** See @ref Type_Assign */
    UnsignedM &operator += (const UnsignedS &);         // plus equal
    /** See @ref Type_Assign */
    UnsignedM &operator += (const UnsignedM &);         // plus equal
    /** See @ref Type_Assign */
    UnsignedM &operator -= (unsigned);                  // minus equal
    /** See @ref Type_Assign */
    UnsignedM &operator -= (const UnsignedS &);         // minus equal
    /** See @ref Type_Assign */
    UnsignedM &operator -= (const UnsignedM &);         // minus equal
    /** See @ref Type_Assign */
    UnsignedM &operator *= (unsigned);                  // times equal
    /** See @ref Type_Assign */
    UnsignedM &operator *= (const UnsignedS &);         // times equal
    /** See @ref Type_Assign */
    UnsignedM &operator *= (const UnsignedM &);         // times equal
    /** See @ref Type_Assign */
    UnsignedM &operator /= (unsigned);                  // divide equal
    /** See @ref Type_Assign */
    UnsignedM &operator /= (const UnsignedS &);         // divide equal
    /** See @ref Type_Assign */
    UnsignedM &operator /= (const UnsignedM &);         // divide equal
    /** See @ref Type_Assign */
    UnsignedM &operator %= (unsigned);                  // modulo equal
    /** See @ref Type_Assign */
    UnsignedM &operator %= (const UnsignedS &);         // modulo equal
    /** See @ref Type_Assign */
    UnsignedM &operator %= (const UnsignedM &);         // modulo equal
    /** See @ref Type_Assign */
    UnsignedM &operator <<= (unsigned);                 // left shift equal
    /** See @ref Type_Assign */
    UnsignedM &operator <<= (const UnsignedS &);        // left shift equal
    /** See @ref Type_Assign */
    UnsignedM &operator <<= (const UnsignedM &);        // left shift equal
    /** See @ref Type_Assign */
    UnsignedM &operator >>= (unsigned);                 // right shift equal
    /** See @ref Type_Assign */
    UnsignedM &operator >>= (const UnsignedS &);        // right shift equal
    /** See @ref Type_Assign */
    UnsignedM &operator >>= (const UnsignedM &);        // right shift equal
    /** See @ref Type_Assign */
    UnsignedM &operator &= (unsigned);                  // and equal
    /** See @ref Type_Assign */
    UnsignedM &operator &= (const UnsignedS &);         // and equal
    /** See @ref Type_Assign */
    UnsignedM &operator &= (const UnsignedM &);         // and equal
    /** See @ref Type_Assign */
    UnsignedM &operator |= (unsigned);                  // or equal
    /** See @ref Type_Assign */
    UnsignedM &operator |= (const UnsignedS &);         // or equal
    /** See @ref Type_Assign */
    UnsignedM &operator |= (const UnsignedM &);         // or equal
    /** See @ref Type_Assign */
    UnsignedM &operator ^= (unsigned);                  // exclusive or equal
    /** See @ref Type_Assign */
    UnsignedM &operator ^= (const UnsignedS &);         // exclusive or equal
    /** See @ref Type_Assign */
    UnsignedM &operator ^= (const UnsignedM &);         // exclusive or equal
    /** @} */
    // Casting operators
    /** @defgroup Unsigned_CAST Type Casting Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Cast_Oper */
    operator const IntM () const;                       // get an Int back
    /** See @ref Type_Cast_Oper */
    operator const FloatM () const;                     // get a Float back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    /** @} */
    /** @defgroup Unsigned_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    // rotate number of bits left through wordsize bits
    /** See @ref Type_bitwise_rotate "Bitwise Rotate" */
    const UnsignedM RotateLeft(int bits, unsigned wordsize) const;
    // rotate number of bits right through wordsize bits
    /** See @ref Type_bitwise_rotate "Bitwise Rotate" */
    const UnsignedM RotateRight(int bits, unsigned wordsize) const;
    /** @} */
    // Conditional operators
    /** @defgroup Unsigned_COND Conditional Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    // returns true if value in any site is equal to same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedM &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedM &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedM &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedM &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedM &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedM &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Equal(const UnsignedM &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM NotEqual(const UnsignedM &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Less(const UnsignedM &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM LessOrEqual(const UnsignedM &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Greater(const UnsignedM &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM GreaterOrEqual(const UnsignedM &) const;
    /** @} */

    /** @defgroup Unsigned_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const UnsignedM &);
    /** @} */


    /** See @ref Type_Assign */
    UnsignedM & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((unsigned)v1);
    }

    // The following methods are provided because the compiler defines
    // constant values as an int which would normally require the user
    // to cast the const value. Example: (unsigned)10. These inline
    // methods do the cast for the user without any incurred performance.
    /** @defgroup Unsigned_COND Conditional Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Cond */
    bool operator == (int v1) const
    {
        return operator == ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator != (int v1) const
    {
        return operator != ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator < (int v1) const
    {
        return operator < ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator <= (int v1) const
    {
        return operator <= ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator > (int v1) const
    {
        return operator > ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator >= (int v1) const
    {
        return operator >= ((unsigned)v1);
    }
    /** @} */
    /** @defgroup Unsigned_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Bitwise */
    const UnsignedM operator << (int v1) const
    {
        return operator << ((unsigned)v1);
    }
    /** See @ref Type_Bitwise */
    const UnsignedM operator >> (int v1) const
    {
        return operator >> ((unsigned)v1);
    }
    /** See @ref Type_Bitwise */
    const UnsignedM operator & (int v1) const
    {
        return operator & ((unsigned)v1);
    }
    /** See @ref Type_Bitwise */
    const UnsignedM operator | (int v1) const
    {
        return operator | ((unsigned)v1);
    }
    /** See @ref Type_Bitwise */
    const UnsignedM operator ^ (int v1) const
    {
        return operator ^ ((unsigned)v1);
    }
    /** @} */
    /** @defgroup Unsigned_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup UnsignedSM
    */
    /** See @ref Type_Assign */
    UnsignedM &operator = (int v1)
    {
        return operator = ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedM &operator = (const StringS &);
    /** See @ref Type_Assign */
    UnsignedM &operator += (int v1)
    {
        return operator += ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedM &operator -= (int v1)
    {
        return operator -= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedM &operator *= (int v1)
    {
        return operator *= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedM &operator /= (int v1)
    {
        return operator /= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedM &operator %= (int v1)
    {
        return operator %= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedM &operator <<= (int v1)
    {
        return operator <<= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedM &operator >>= (int v1)
    {
        return operator >>= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedM &operator &= (int v1)
    {
        return operator &= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedM &operator |= (int v1)
    {
        return operator |= ((unsigned)v1);
    }
    /** See @ref Type_Assign */
    UnsignedM &operator ^= (int v1)
    {
        return operator ^= ((unsigned)v1);
    }
    /** @} end Unsigned_ASSIGN */
    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_SCALAR_M;
protected:
    explicit UnsignedM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} end UnsignedSM */

/** @defgroup Unsigned_Arrays Unsigned Arrays and Lists
@{
@ingroup Unsigned
*/
// ***************************************************************************** 
// RWUnsignedS1DIter class - Read / Write data iterator class for UnsignedS1D class.

class UnsignedS1D;                                      // forward reference

/** @defgroup UnsignedS1D Site-Less (single-valued) 1-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for UnsignedS1D */
class RWUnsignedS1DIter : public RWIterBase<unsigned>
{
public:
    /** See @ref Type_Iter_Const */
    RWUnsignedS1DIter() : RWIterBase<unsigned>() {}
    /** See @ref Type_Iter_Const */
    RWUnsignedS1DIter(const RWUnsignedS1DIter & ot) : RWIterBase<unsigned>(ot) {}
    // Assignment operators
    /** @cond OMIT */
    SV_ITER_INHERIT_ASSIGN(RWUnsignedS1DIter, RWIterBase<unsigned>);
    /** @endcond */
    /** See @ref Type_Iter_Const */
    RWUnsignedS1DIter &operator = (UnsignedS1D &);      // iterator for read / write
};

// ***************************************************************************** 
// RUnsignedS1DIter class - Read only data iterator class for UnsignedS1D class.

/** @brief Read-only iterator for UnsignedS1D */
class RUnsignedS1DIter : public RIterBase<unsigned>
{
public:
    /** See @ref Type_Iter_Const */
    RUnsignedS1DIter() : RIterBase<unsigned>() {}
    /** See @ref Type_Iter_Const */
    RUnsignedS1DIter(const RUnsignedS1DIter & ot) : RIterBase<unsigned>(ot) {}
    /** See @ref Type_Iter_Const */
    RUnsignedS1DIter(const RWUnsignedS1DIter & ot) : RIterBase<unsigned>(ot) {}
    // Assignment operators
    /** @cond OMIT */
    SV_ITER_INHERIT_ASSIGN(RUnsignedS1DIter, RIterBase<unsigned>);
    /** @endcond */
    /** See @ref Type_Iter_Const */
    RUnsignedS1DIter &operator = (const UnsignedS1D &); // iterator for read
};

// ***************************************************************************** 
// UnsignedS1D class

/** @brief Class for UnsignedS 1D array */
class UnsignedS1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit UnsignedS1D(int size = 0);                 // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit UnsignedS1D(int size, unsigned ival);      // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit UnsignedS1D(const StringS &);              // Expr constructor
    /** See @ref Type_Array_Const */
    explicit UnsignedS1D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    UnsignedS1D(const UnsignedS1D &);                   // copy constructor
    template<size_t DIM>
    /** See @ref Type_Array_Const */
    UnsignedS1D(const unsigned (&arr)[DIM]);            // Static C array constructor
    /** See @ref Type_Array_Const */
    ~UnsignedS1D();                                     // destructor

    // Special operators
    /** See @ref Type_Array_Oper */
    unsigned &operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    unsigned operator [] (int) const;             // read a location
    // Unary operators
    /** See @ref Type_Array_Unary */
    UnsignedS1D &operator ++ ();                        // pre increment
    /** See @ref Type_Array_Unary */
    UnsignedS1D &operator -- ();                        // pre decrement
    /** See @ref Type_Array_Unary */
    const UnsignedS1D operator ~ () const;              // binary compliment
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator + (unsigned) const;      // addition
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator + (const UnsignedS1D &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator - (unsigned) const;      // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator - (const UnsignedS1D &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator * (unsigned) const;      // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator * (const UnsignedS1D &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator / (unsigned) const;      // division
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator / (const UnsignedS1D &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator % (unsigned) const;      // modulo
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator % (const UnsignedS1D &) const;    // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator << (unsigned) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator << (const UnsignedS1D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator >> (unsigned) const;     // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator >> (const UnsignedS1D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator & (unsigned) const;      // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator & (const UnsignedS1D &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator | (unsigned) const;      // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator | (const UnsignedS1D &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator ^ (unsigned) const;      // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator ^ (const UnsignedS1D &) const;    // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (unsigned) const;                  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedS1D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (unsigned) const;                  // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedS1D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (unsigned) const;                   // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedS1D &) const;        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (unsigned) const;                  // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedS1D &) const;       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (unsigned) const;                   // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedS1D &) const;        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (unsigned) const;                  // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedS1D &) const;       // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator = (unsigned);                 // equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator = (const UnsignedS1D &);      // equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator = (const StringS &);
    template<size_t DIM>
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator = (const unsigned (&arr)[DIM]); // Static C array constructor
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator += (unsigned);                // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator += (const UnsignedS1D &);     // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator -= (unsigned);                // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator -= (const UnsignedS1D &);     // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator *= (unsigned);                // times equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator *= (const UnsignedS1D &);     // times equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator /= (unsigned);                // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator /= (const UnsignedS1D &);     // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator %= (unsigned);                // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator %= (const UnsignedS1D &);     // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator <<= (unsigned);               // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator <<= (const UnsignedS1D &);    // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator >>= (unsigned);               // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator >>= (const UnsignedS1D &);    // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator &= (unsigned);                // and equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator &= (const UnsignedS1D &);     // and equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator |= (unsigned);                // or equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator |= (const UnsignedS1D &);     // or equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator ^= (unsigned);                // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator ^= (const UnsignedS1D &);     // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntS1D () const;                     // get an Int array back
    /** See @ref Type_Array_Cast */
    operator const FloatS1D () const;                   // get a Float array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // rotate number of bits left through wordsize bits
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D RotateLeft(int bits, unsigned wordsize) const;
    // rotate number of bits right through wordsize bits
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D RotateRight(int bits, unsigned wordsize) const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    UnsignedS1D Slice(int start, int end) const;        // readable version
    /** See @ref Type_Array_Slice */
    UnsignedS1DRef Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWUnsignedS1DIter Begin();                    // read / write version
    /** See @ref Type_Iter_Traversal */
    const RUnsignedS1DIter Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWUnsignedS1DIter RBegin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const RUnsignedS1DIter RBegin() const;              // read only version
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedS1D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedS1D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedS1D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedS1D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Equal(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Equal(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D NotEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D NotEqual(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Less(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Less(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D LessOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D LessOrEqual(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Greater(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Greater(const UnsignedS1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D GreaterOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D GreaterOrEqual(const UnsignedS1D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    /** See @ref Type_Array_GetPointers */
    void GetPointers(unsigned *& start, unsigned *& end);
    /** See @ref Type_Array_GetPointers */
    void GetPointers(const unsigned *& start, const unsigned *& end) const;

    /** See @ref Type_Assign */
    UnsignedS1D & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((unsigned)v1);
    }

    // The following methods are provided because the compiler defines
    // constant values as an int which would normally require the user
    // to cast the const value. Example: (unsigned)10. These inline
    // methods do the cast for the user without any incurred performance.
    /** See @ref Type_Cond */
    bool operator == (int v1) const
    {
        return operator == ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator != (int v1) const
    {
        return operator != ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator < (int v1) const
    {
        return operator < ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator <= (int v1) const
    {
        return operator <= ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator > (int v1) const
    {
        return operator > ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator >= (int v1) const
    {
        return operator >= ((unsigned)v1);
    }
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator + (int v1) const
    {
        return operator + ((unsigned)v1);
    }
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator - (int v1) const
    {
        return operator - ((unsigned)v1);
    }
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator * (int v1) const
    {
        return operator * ((unsigned)v1);
    }
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator / (int v1) const
    {
        return operator / ((unsigned)v1);
    }
    /** See @ref Type_Array_Math */
    const UnsignedS1D operator % (int v1) const
    {
        return operator % ((unsigned)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator << (int v1) const
    {
        return operator << ((unsigned)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator >> (int v1) const
    {
        return operator >> ((unsigned)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator & (int v1) const
    {
        return operator & ((unsigned)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator | (int v1) const
    {
        return operator | ((unsigned)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const UnsignedS1D operator ^ (int v1) const
    {
        return operator ^ ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator = (int v1)
    {
        return operator = ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator += (int v1)
    {
        return operator += ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator -= (int v1)
    {
        return operator -= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator *= (int v1)
    {
        return operator *= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator /= (int v1)
    {
        return operator /= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator %= (int v1)
    {
        return operator %= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator <<= (int v1)
    {
        return operator <<= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator >>= (int v1)
    {
        return operator >>= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator &= (int v1)
    {
        return operator &= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedS1D &operator |= (int v1)
    {
        return operator |= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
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
/** @} */

// ***************************************************************************** 
// UnsignedM1D class

/** @defgroup UnsignedM1D Multisite 1-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Class for UnsignedM 1D array */
class UnsignedM1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit UnsignedM1D(int size = 0);                 // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit UnsignedM1D(int size, unsigned val);       // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit UnsignedM1D(int size, const UnsignedM &);  // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit UnsignedM1D(const StringS &);              // Expr constructor
    /** See @ref Type_Array_Const */
    UnsignedM1D(const UnsignedS1D &);                   // initialization constructor from S1D
    /** See @ref Type_Array_Const */
    explicit UnsignedM1D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    UnsignedM1D(const UnsignedM1D &);                   // copy constructor
    template<size_t DIM>
    /** See @ref Type_Array_Const */
    UnsignedM1D(const unsigned (&arr)[DIM]);            // Static C array constructor
    /** See @ref Type_Array_Const */
    ~UnsignedM1D();                                     // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    const UnsignedM operator [] (int) const;                  // read a location
    /** See @ref Type_Array_Oper */
    UnsignedS1DRef operator [] (SITE);                  // access to data on specified site
    /** See @ref Type_Array_Oper */
    const UnsignedS1D operator [] (SITE) const;               // safe access version for reading
    // Unary operators
    /** See @ref Type_Array_Unary */
    UnsignedM1D &operator ++ ();                        // pre increment
    /** See @ref Type_Array_Unary */
    UnsignedM1D &operator -- ();                        // pre decrement
    /** See @ref Type_Array_Unary */
    const UnsignedM1D operator ~ () const;              // binary compliment
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator + (unsigned) const;      // addition
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator + (const UnsignedM &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator + (const UnsignedS1D &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator + (const UnsignedM1D &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator - (unsigned) const;      // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator - (const UnsignedM &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator - (const UnsignedS1D &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator - (const UnsignedM1D &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator * (unsigned) const;      // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator * (const UnsignedM &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator * (const UnsignedS1D &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator * (const UnsignedM1D &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator / (unsigned) const;      // division
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator / (const UnsignedM &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator / (const UnsignedS1D &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator / (const UnsignedM1D &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator % (unsigned) const;      // modulo
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator % (const UnsignedM &) const;    // modulo
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator % (const UnsignedS1D &) const;    // modulo
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator % (const UnsignedM1D &) const;    // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator << (unsigned) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator << (const UnsignedM &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator << (const UnsignedS1D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator << (const UnsignedM1D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator >> (unsigned) const;     // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator >> (const UnsignedM &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator >> (const UnsignedS1D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator >> (const UnsignedM1D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator & (unsigned) const;      // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator & (const UnsignedM &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator & (const UnsignedS1D &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator & (const UnsignedM1D &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator | (unsigned) const;      // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator | (const UnsignedM &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator | (const UnsignedS1D &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator | (const UnsignedM1D &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator ^ (unsigned) const;      // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator ^ (const UnsignedM &) const;    // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator ^ (const UnsignedS1D &) const;    // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator ^ (const UnsignedM1D &) const;    // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (unsigned) const;                  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedM &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedS1D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedM1D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (unsigned) const;                  // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedM &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedS1D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedM1D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (unsigned) const;                   // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedM &) const;          // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedS1D &) const;        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedM1D &) const;        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (unsigned) const;                  // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedM &) const;         // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedS1D &) const;       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedM1D &) const;       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (unsigned) const;                   // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedM &) const;          // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedS1D &) const;        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedM1D &) const;        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (unsigned) const;                  // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedM &) const;         // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedS1D &) const;       // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedM1D &) const;       // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator = (unsigned);                 // equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator = (const UnsignedM &);        // equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator = (const UnsignedS1D &);      // equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator = (const UnsignedM1D &);      // equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator = (const StringS &);
    template<size_t DIM>
    UnsignedM1D &operator = (const unsigned (&arr)[DIM]); // Static C array constructor
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator += (unsigned);                // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator += (const UnsignedM &);       // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator += (const UnsignedS1D &);     // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator += (const UnsignedM1D &);     // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator -= (unsigned);                // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator -= (const UnsignedM &);       // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator -= (const UnsignedS1D &);     // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator -= (const UnsignedM1D &);     // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator *= (unsigned);                // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator *= (const UnsignedM &);       // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator *= (const UnsignedS1D &);     // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator *= (const UnsignedM1D &);     // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator /= (unsigned);                // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator /= (const UnsignedM &);       // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator /= (const UnsignedS1D &);     // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator /= (const UnsignedM1D &);     // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator %= (unsigned);                // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator %= (const UnsignedM &);       // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator %= (const UnsignedS1D &);     // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator %= (const UnsignedM1D &);     // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator <<= (unsigned);               // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator <<= (const UnsignedM &);      // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator <<= (const UnsignedS1D &);    // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator <<= (const UnsignedM1D &);    // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator >>= (unsigned);               // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator >>= (const UnsignedM &);      // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator >>= (const UnsignedS1D &);    // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator >>= (const UnsignedM1D &);    // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator &= (unsigned);                // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator &= (const UnsignedM &);       // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator &= (const UnsignedS1D &);     // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator &= (const UnsignedM1D &);     // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator |= (unsigned);                // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator |= (const UnsignedM &);       // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator |= (const UnsignedS1D &);     // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator |= (const UnsignedM1D &);     // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator ^= (unsigned);                // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator ^= (const UnsignedM &);       // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator ^= (const UnsignedS1D &);     // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator ^= (const UnsignedM1D &);     // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntM1D () const;                     // get an Int array back
    /** See @ref Type_Array_Cast */
    operator const FloatM1D () const;                   // get a Float array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    UnsignedM1D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    UnsignedM1D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    UnsignedM1DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    UnsignedM1DRef Slice(const IntM & start, const IntM & end);
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resize or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, unsigned val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index, const UnsignedM &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedM1D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedM1D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedM1D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedM1D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedM1D &) const;

    // returns array of bool representing the test 
    // for equal
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(const UnsignedS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(const UnsignedM1D &) const;
    // returns array of bool representing the test 
    // for not equal
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(const UnsignedS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(const UnsignedM1D &) const;
    // returns array of bool representing the test 
    // for less than
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(const UnsignedS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(const UnsignedM1D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(const UnsignedS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(const UnsignedM1D &) const;
    // returns array of bool representing the test 
    // for greater than
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(const UnsignedS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(const UnsignedM1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(const UnsignedS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(const UnsignedM1D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const UnsignedM1D &);



    /** See @ref Type_Assign */
    UnsignedM1D & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((unsigned)v1);
    }

    // The following methods are provided because the compiler defines
    // constant values as an int which would normally require the user
    // to cast the const value. Example: (unsigned)10. These inline
    // methods do the cast for the user without any incurred performance.
    /** See @ref Type_Cond */
    bool operator == (int v1) const
    {
        return operator == ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator != (int v1) const
    {
        return operator != ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator < (int v1) const
    {
        return operator < ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator <= (int v1) const
    {
        return operator <= ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator > (int v1) const
    {
        return operator > ((unsigned)v1);
    }
    /** See @ref Type_Cond */
    bool operator >= (int v1) const
    {
        return operator >= ((unsigned)v1);
    }
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator + (int v1) const
    {
        return operator + ((unsigned)v1);
    }
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator - (int v1) const
    {
        return operator - ((unsigned)v1);
    }
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator * (int v1) const
    {
        return operator * ((unsigned)v1);
    }
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator / (int v1) const
    {
        return operator / ((unsigned)v1);
    }
    /** See @ref Type_Array_Math */
    const UnsignedM1D operator % (int v1) const
    {
        return operator % ((unsigned)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator << (int v1) const
    {
        return operator << ((unsigned)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator >> (int v1) const
    {
        return operator >> ((unsigned)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator & (int v1) const
    {
        return operator & ((unsigned)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator | (int v1) const
    {
        return operator | ((unsigned)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const UnsignedM1D operator ^ (int v1) const
    {
        return operator ^ ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator = (int v1)
    {
        return operator = ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator += (int v1)
    {
        return operator += ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator -= (int v1)
    {
        return operator -= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator *= (int v1)
    {
        return operator *= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator /= (int v1)
    {
        return operator /= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator %= (int v1)
    {
        return operator %= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator <<= (int v1)
    {
        return operator <<= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator >>= (int v1)
    {
        return operator >>= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator &= (int v1)
    {
        return operator &= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
    UnsignedM1D &operator |= (int v1)
    {
        return operator |= ((unsigned)v1);
    }
    /** See @ref Type_Array_Assign */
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
/** @} */

// ***************************************************************************** 
// UnsignedSLIter class - iterator class for UnsignedSL class

class UnsignedSL;                                       // forward reference

/** @defgroup UnsignedSL Site-Less (single-valued) List
@{
@ingroup Unsigned_Arrays
*/
/** @brief Iterator for UnsignedS List */
class UnsignedSLIter
{
public:
    /** See @ref Type_Iter_Const */
    UnsignedSLIter();
    /** See @ref Type_Iter_Const */
    UnsignedSLIter(const UnsignedSLIter &);
    /** See @ref Type_Iter_Const */
    ~UnsignedSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    UnsignedSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    UnsignedSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    UnsignedSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    UnsignedSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const UnsignedSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const UnsignedSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    UnsignedSLIter &operator = (const UnsignedSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    UnsignedSLIter &operator = (UnsignedSL &);          // iterator for read / write
    /** See @ref Type_Iter_Const */
    UnsignedSLIter &operator = (const UnsignedSL &);    // iterator for read only
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    unsigned &operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
    unsigned operator * () const;                       // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

private:
    hdr_handle HD;
};
/** @} */

// ***************************************************************************** 
// RWUnsignedS2DIter class - Read / Write data iterator class for UnsignedS2D class.

class UnsignedS2D;                                      // forward reference

/** @defgroup UnsignedS2D Site-Less (single-valued) 2-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for UnsignedS2D */
class RWUnsignedS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWUnsignedS2DIter();
    /** See @ref Type_Iter_Const */
    RWUnsignedS2DIter(const RWUnsignedS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWUnsignedS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWUnsignedS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWUnsignedS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWUnsignedS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWUnsignedS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWUnsignedS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWUnsignedS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWUnsignedS2DIter &operator = (const RWUnsignedS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWUnsignedS2DIter &operator = (UnsignedS2D &);      // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    UnsignedS1DRef operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedS1D &operator * () const;             // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RUnsignedS2DIter class - Read only data iterator class for UnsignedS2D class.

/** @brief Read-only iterator for UnsignedS2D */
class RUnsignedS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RUnsignedS2DIter();
    /** See @ref Type_Iter_Const */
    RUnsignedS2DIter(const RUnsignedS2DIter &);
    /** See @ref Type_Iter_Const */
    RUnsignedS2DIter(const RWUnsignedS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RUnsignedS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RUnsignedS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RUnsignedS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RUnsignedS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RUnsignedS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RUnsignedS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RUnsignedS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RUnsignedS2DIter &operator = (const RUnsignedS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RUnsignedS2DIter &operator = (const RWUnsignedS2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RUnsignedS2DIter &operator = (const UnsignedS2D &); // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedS1D &operator * () const;             // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// UnsignedS2D class

/** @brief Class for UnsignedS 2D array */
class UnsignedS2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit UnsignedS2D(int dim2 = 0, int dim1 = 0);   // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit UnsignedS2D(int dim2, int dim1, unsigned val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit UnsignedS2D(const StringS &);              // Expr constructor
    /** See @ref Type_Array_Const */
    explicit UnsignedS2D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    UnsignedS2D(const UnsignedS2D &);                   // copy constructor
    template<size_t DIM1,size_t DIM2>
    UnsignedS2D(const unsigned (&arr)[DIM1][DIM2]);     // Static C array constructor
    /** See @ref Type_Array_Const */
    ~UnsignedS2D();                                     // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedS1DRef operator [] (int);                   // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedS1D operator [] (int) const;                // read a location
    // Unary operators
    /** See @ref Type_Array_Unary */
    UnsignedS2D &operator ++ ();                        // pre increment
    /** See @ref Type_Array_Unary */
    UnsignedS2D &operator -- ();                        // pre decrement
    /** See @ref Type_Array_Unary */
    const UnsignedS2D operator ~ () const;              // binary compliment
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const UnsignedS2D operator + (unsigned) const;      // addition
    /** See @ref Type_Array_Math */
    const UnsignedS2D operator + (const UnsignedS2D &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedS2D operator - (unsigned) const;      // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedS2D operator - (const UnsignedS2D &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedS2D operator * (unsigned) const;      // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedS2D operator * (const UnsignedS2D &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedS2D operator / (unsigned) const;      // division
    /** See @ref Type_Array_Math */
    const UnsignedS2D operator / (const UnsignedS2D &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedS2D operator % (unsigned) const;      // modulo
    /** See @ref Type_Array_Math */
    const UnsignedS2D operator % (const UnsignedS2D &) const;    // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const UnsignedS2D operator << (unsigned) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS2D operator << (const UnsignedS2D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS2D operator >> (unsigned) const;     // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS2D operator >> (const UnsignedS2D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS2D operator & (unsigned) const;      // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedS2D operator & (const UnsignedS2D &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedS2D operator | (unsigned) const;      // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedS2D operator | (const UnsignedS2D &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedS2D operator ^ (unsigned) const;      // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedS2D operator ^ (const UnsignedS2D &) const;    // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (unsigned) const;                  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedS2D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (unsigned) const;                  // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedS2D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (unsigned) const;                   // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedS2D &) const;        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (unsigned) const;                  // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedS2D &) const;       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (unsigned) const;                   // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedS2D &) const;        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (unsigned) const;                  // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedS2D &) const;       // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator = (unsigned);                 // equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator = (const UnsignedS2D &);      // equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    UnsignedS2D &operator = (const unsigned (&arr)[DIM1][DIM2]); // Static C array constructor
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator += (unsigned);                // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator += (const UnsignedS2D &);     // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator -= (unsigned);                // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator -= (const UnsignedS2D &);     // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator *= (unsigned);                // times equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator *= (const UnsignedS2D &);     // times equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator /= (unsigned);                // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator /= (const UnsignedS2D &);     // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator %= (unsigned);                // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator %= (const UnsignedS2D &);     // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator <<= (unsigned);               // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator <<= (const UnsignedS2D &);    // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator >>= (unsigned);               // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator >>= (const UnsignedS2D &);    // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator &= (unsigned);                // and equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator &= (const UnsignedS2D &);     // and equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator |= (unsigned);                // or equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator |= (const UnsignedS2D &);     // or equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator ^= (unsigned);                // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedS2D &operator ^= (const UnsignedS2D &);     // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntS2D () const;                     // get an Int array back
    /** See @ref Type_Array_Cast */
    operator const FloatS2D () const;                   // get a Float array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    UnsignedS2D Slice(int start, int end) const;        // readable version
    /** See @ref Type_Array_Slice */
    UnsignedS2DRef Slice(int start, int end);           // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWUnsignedS2DIter Begin();                    // read / write version
    /** See @ref Type_Iter_Traversal */
    const RUnsignedS2DIter Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWUnsignedS2DIter RBegin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const RUnsignedS2DIter RBegin() const;              // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedS2D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedS2D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedS2D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedS2D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedS2D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Equal(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Equal(const UnsignedS2D &) const;
    // returns array of unsigned representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D NotEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D NotEqual(const UnsignedS2D &) const;
    // returns array of unsigned representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Less(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Less(const UnsignedS2D &) const;
    // returns array of unsigned representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D LessOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D LessOrEqual(const UnsignedS2D &) const;
    // returns array of unsigned representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Greater(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Greater(const UnsignedS2D &) const;
    // returns array of unsigned representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D GreaterOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D GreaterOrEqual(const UnsignedS2D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    /** See @ref Type_Array_GetPointers */
    void GetPointers(unsigned *& start, unsigned *& end);
    /** See @ref Type_Array_GetPointers */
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
/** @} */

// ***************************************************************************** 
// UnsignedM2D class

/** @defgroup UnsignedM2D Multisite 2-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Class for UnsignedM 2D array */
class UnsignedM2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit UnsignedM2D(int dim2 = 0, int dim1 = 0);   // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit UnsignedM2D(int dim2, int dim1, unsigned val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit UnsignedM2D(int dim2, int dim1, const UnsignedM &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit UnsignedM2D(const StringS &);              // Expr constructor
    /** See @ref Type_Array_Const */
    UnsignedM2D(const UnsignedS2D &);                   // initialization constructor from S2D
    /** See @ref Type_Array_Const */
    explicit UnsignedM2D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    UnsignedM2D(const UnsignedM2D &);                   // copy constructor
    /** See @ref Type_Array_Const */
    UnsignedM2D(const UnsignedM1D &);                   // construct from M1D
    template<size_t DIM1,size_t DIM2>
    UnsignedM2D(const unsigned (&arr)[DIM1][DIM2]);     // Static C array constructor
    /** See @ref Type_Array_Const */
    ~UnsignedM2D();                                     // destructor

    // Special operators
//    UnsignedM1D &operator [] (int);                     // read/write a location
    /** See @ref Type_Array_Oper */
    const UnsignedM1D operator [] (int) const;                // read a location
    /** See @ref Type_Array_Oper */
    UnsignedS2DRef operator [] (SITE);                  // access to data on specified site
    /** See @ref Type_Array_Oper */
    const UnsignedS2D operator [] (SITE) const;               // safe access version for reading

    // Unary operators
    /** See @ref Type_Array_Unary */
    UnsignedM2D &operator ++ ();                        // pre increment
    /** See @ref Type_Array_Unary */
    UnsignedM2D &operator -- ();                        // pre decrement
    /** See @ref Type_Array_Unary */
    const UnsignedM2D operator ~ () const;              // binary compliment
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator + (unsigned) const;      // addition
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator + (const UnsignedM &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator + (const UnsignedS2D &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator + (const UnsignedM2D &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator - (unsigned) const;      // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator - (const UnsignedM &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator - (const UnsignedS2D &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator - (const UnsignedM2D &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator * (unsigned) const;      // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator * (const UnsignedM &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator * (const UnsignedS2D &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator * (const UnsignedM2D &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator / (unsigned) const;      // division
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator / (const UnsignedM &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator / (const UnsignedS2D &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator / (const UnsignedM2D &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator % (unsigned) const;      // modulo
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator % (const UnsignedM &) const;    // modulo
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator % (const UnsignedS2D &) const;    // modulo
    /** See @ref Type_Array_Math */
    const UnsignedM2D operator % (const UnsignedM2D &) const;    // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator << (unsigned) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator << (const UnsignedM &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator << (const UnsignedS2D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator << (const UnsignedM2D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator >> (unsigned) const;     // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator >> (const UnsignedM &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator >> (const UnsignedS2D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator >> (const UnsignedM2D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator & (unsigned) const;      // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator & (const UnsignedM &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator & (const UnsignedS2D &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator & (const UnsignedM2D &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator | (unsigned) const;      // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator | (const UnsignedM &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator | (const UnsignedS2D &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator | (const UnsignedM2D &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator ^ (unsigned) const;      // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator ^ (const UnsignedM &) const;    // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator ^ (const UnsignedS2D &) const;    // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM2D operator ^ (const UnsignedM2D &) const;    // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (unsigned) const;                  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedM &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedS2D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedM2D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (unsigned) const;                  // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedM &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedS2D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedM2D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (unsigned) const;                   // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedM &) const;          // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedS2D &) const;        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedM2D &) const;        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (unsigned) const;                  // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedM &) const;         // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedS2D &) const;       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedM2D &) const;       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (unsigned) const;                   // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedM &) const;          // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedS2D &) const;        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedM2D &) const;        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (unsigned) const;                  // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedM &) const;         // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedS2D &) const;       // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedM2D &) const;       // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator = (unsigned);                 // equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator = (const UnsignedM &);        // equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator = (const UnsignedS2D &);      // equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator = (const UnsignedM2D &);      // equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator = (const UnsignedM1D &);      // equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    UnsignedM2D &operator = (const unsigned (&arr)[DIM1][DIM2]); // Static C array constructor
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator += (unsigned);                // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator += (const UnsignedM &);       // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator += (const UnsignedS2D &);     // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator += (const UnsignedM2D &);     // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator -= (unsigned);                // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator -= (const UnsignedM &);       // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator -= (const UnsignedS2D &);     // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator -= (const UnsignedM2D &);     // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator *= (unsigned);                // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator *= (const UnsignedM &);       // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator *= (const UnsignedS2D &);     // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator *= (const UnsignedM2D &);     // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator /= (unsigned);                // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator /= (const UnsignedM &);       // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator /= (const UnsignedS2D &);     // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator /= (const UnsignedM2D &);     // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator %= (unsigned);                // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator %= (const UnsignedM &);       // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator %= (const UnsignedS2D &);     // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator %= (const UnsignedM2D &);     // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator <<= (unsigned);               // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator <<= (const UnsignedM &);      // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator <<= (const UnsignedS2D &);    // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator <<= (const UnsignedM2D &);    // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator >>= (unsigned);               // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator >>= (const UnsignedM &);      // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator >>= (const UnsignedS2D &);    // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator >>= (const UnsignedM2D &);    // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator &= (unsigned);                // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator &= (const UnsignedM &);       // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator &= (const UnsignedS2D &);     // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator &= (const UnsignedM2D &);     // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator |= (unsigned);                // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator |= (const UnsignedM &);       // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator |= (const UnsignedS2D &);     // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator |= (const UnsignedM2D &);     // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator ^= (unsigned);                // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator ^= (const UnsignedM &);       // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator ^= (const UnsignedS2D &);     // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedM2D &operator ^= (const UnsignedM2D &);     // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntM2D () const;                     // get an Int back
    /** See @ref Type_Array_Cast */
    operator const FloatM2D () const;                   // get a Float back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    UnsignedM2D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    UnsignedM2D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    UnsignedM2DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    UnsignedM2DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, unsigned val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const UnsignedM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, const UnsignedM1D &val);
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, int index1, const UnsignedM &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedM2D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedM2D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedM2D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedM2D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedM2D &) const;

    // returns array of unsigned representing the test 
    // for equal
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(const UnsignedS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(const UnsignedM2D &) const;
    // returns array of unsigned representing the test 
    // for not equal
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(const UnsignedS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(const UnsignedM2D &) const;
    // returns array of unsigned representing the test 
    // for less than
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(const UnsignedS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(const UnsignedM2D &) const;
    // returns array of unsigned representing the test 
    // for less than or equal
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(const UnsignedS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(const UnsignedM2D &) const;
    // returns array of unsigned representing the test 
    // for greater than
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(const UnsignedS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(const UnsignedM2D &) const;
    // returns array of unsigned representing the test 
    // for greater than or equal
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(const UnsignedS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(const UnsignedM2D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const UnsignedM2D &);
    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
protected:
    explicit UnsignedM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, const unsigned *);
};
/** @} */

// ***************************************************************************** 
// RWUnsignedS3DIter class - Read / Write data iterator class for UnsignedS3D class.

class UnsignedS3D;                                      // forward reference

/** @defgroup UnsignedS3D Site-Less (single-valued) 3-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for UnsignedS3D */
class RWUnsignedS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWUnsignedS3DIter();
    /** See @ref Type_Iter_Const */
    RWUnsignedS3DIter(const RWUnsignedS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWUnsignedS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWUnsignedS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWUnsignedS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWUnsignedS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWUnsignedS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWUnsignedS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWUnsignedS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWUnsignedS3DIter &operator = (const RWUnsignedS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWUnsignedS3DIter &operator = (UnsignedS3D &);      // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    UnsignedS2DRef operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedS2D &operator * () const;             // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RUnsignedS3DIter class - Read only data iterator class for UnsignedS3D class.

/** @brief Read-only iterator for UnsignedS3D */
class RUnsignedS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RUnsignedS3DIter();
    /** See @ref Type_Iter_Const */
    RUnsignedS3DIter(const RUnsignedS3DIter &);
    /** See @ref Type_Iter_Const */
    RUnsignedS3DIter(const RWUnsignedS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RUnsignedS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RUnsignedS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RUnsignedS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RUnsignedS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RUnsignedS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RUnsignedS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RUnsignedS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RUnsignedS3DIter &operator = (const RUnsignedS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RUnsignedS3DIter &operator = (const RWUnsignedS3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RUnsignedS3DIter &operator = (const UnsignedS3D &); // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedS2D &operator * () const;             // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// UnsignedS3D class

/** @brief Class for UnsignedS 3-dimensional array */
class UnsignedS3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit UnsignedS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);   // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit UnsignedS3D(int dim3, int dim2, int dim1, unsigned val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit UnsignedS3D(const StringS &);              // Expr constructor
    /** See @ref Type_Array_Const */
    explicit UnsignedS3D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    UnsignedS3D(const UnsignedS3D &);                   // copy constructor
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    UnsignedS3D(const unsigned (&arr)[DIM1][DIM2][DIM3]);     // Static C array constructor
    /** See @ref Type_Array_Const */
    ~UnsignedS3D();                                     // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedS2DRef operator [] (int);                   // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedS2D operator [] (int) const;                // read a location
    // Unary operators
    /** See @ref Type_Array_Unary */
    UnsignedS3D &operator ++ ();                        // pre increment
    /** See @ref Type_Array_Unary */
    UnsignedS3D &operator -- ();                        // pre decrement
    /** See @ref Type_Array_Unary */
    const UnsignedS3D operator ~ () const;              // binary compliment
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const UnsignedS3D operator + (unsigned) const;      // addition
    /** See @ref Type_Array_Math */
    const UnsignedS3D operator + (const UnsignedS3D &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedS3D operator - (unsigned) const;      // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedS3D operator - (const UnsignedS3D &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedS3D operator * (unsigned) const;      // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedS3D operator * (const UnsignedS3D &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedS3D operator / (unsigned) const;      // division
    /** See @ref Type_Array_Math */
    const UnsignedS3D operator / (const UnsignedS3D &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedS3D operator % (unsigned) const;      // modulo
    /** See @ref Type_Array_Math */
    const UnsignedS3D operator % (const UnsignedS3D &) const;    // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const UnsignedS3D operator << (unsigned) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS3D operator << (const UnsignedS3D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS3D operator >> (unsigned) const;     // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS3D operator >> (const UnsignedS3D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedS3D operator & (unsigned) const;      // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedS3D operator & (const UnsignedS3D &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedS3D operator | (unsigned) const;      // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedS3D operator | (const UnsignedS3D &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedS3D operator ^ (unsigned) const;      // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedS3D operator ^ (const UnsignedS3D &) const;    // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (unsigned) const;                  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedS3D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (unsigned) const;                  // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedS3D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (unsigned) const;                   // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedS3D &) const;        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (unsigned) const;                  // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedS3D &) const;       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (unsigned) const;                   // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedS3D &) const;        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (unsigned) const;                  // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedS3D &) const;       // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator = (unsigned);                 // equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator = (const UnsignedS3D &);      // equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    UnsignedS3D &operator = (const unsigned (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator += (unsigned);                // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator += (const UnsignedS3D &);     // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator -= (unsigned);                // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator -= (const UnsignedS3D &);     // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator *= (unsigned);                // times equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator *= (const UnsignedS3D &);     // times equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator /= (unsigned);                // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator /= (const UnsignedS3D &);     // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator %= (unsigned);                // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator %= (const UnsignedS3D &);     // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator <<= (unsigned);               // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator <<= (const UnsignedS3D &);    // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator >>= (unsigned);               // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator >>= (const UnsignedS3D &);    // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator &= (unsigned);                // and equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator &= (const UnsignedS3D &);     // and equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator |= (unsigned);                // or equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator |= (const UnsignedS3D &);     // or equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator ^= (unsigned);                // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedS3D &operator ^= (const UnsignedS3D &);     // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntS3D () const;                     // get an Int array back
    /** See @ref Type_Array_Cast */
    operator const FloatS3D () const;                   // get a Float array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    UnsignedS3D Slice(int start, int end) const;        // readable version
    /** See @ref Type_Array_Slice */
    UnsignedS3DRef Slice(int start, int end);           // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWUnsignedS3DIter Begin();                    // read / write version
    /** See @ref Type_Iter_Traversal */
    const RUnsignedS3DIter Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWUnsignedS3DIter RBegin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const RUnsignedS3DIter RBegin() const;              // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedS3D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedS3D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedS3D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedS3D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedS3D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Equal(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Equal(const UnsignedS3D &) const;
    // returns array of unsigned representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D NotEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D NotEqual(const UnsignedS3D &) const;
    // returns array of unsigned representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Less(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Less(const UnsignedS3D &) const;
    // returns array of unsigned representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D LessOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D LessOrEqual(const UnsignedS3D &) const;
    // returns array of unsigned representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Greater(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Greater(const UnsignedS3D &) const;
    // returns array of unsigned representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D GreaterOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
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
/** @} */

// ***************************************************************************** 
// UnsignedM3D class

/** @defgroup UnsignedM3D Multisite 3-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Class for UnsignedM 3-dimensional array */
class UnsignedM3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit UnsignedM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);   // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit UnsignedM3D(int dim3, int dim2, int dim1, unsigned val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit UnsignedM3D(int dim3, int dim2, int dim1, const UnsignedM &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit UnsignedM3D(const StringS &);              // Expr constructor
    /** See @ref Type_Array_Const */
    UnsignedM3D(const UnsignedS3D &);                   // initialization constructor from S3D
    /** See @ref Type_Array_Const */
    explicit UnsignedM3D(const MagicVar &);                      // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    UnsignedM3D(const UnsignedM3D &);                   // copy constructor
    /** See @ref Type_Array_Const */
    UnsignedM3D(const UnsignedM2D &);                   // construct from M2D
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    UnsignedM3D(const unsigned (&arr)[DIM1][DIM2][DIM3]);     // Static C array constructor
    /** See @ref Type_Array_Const */
    ~UnsignedM3D();                                     // destructor

    // Special operators
//    UnsignedM2D &operator [] (int);                     // read/write a location
    /** See @ref Type_Array_Oper */
    const UnsignedM2D operator [] (int) const;                // read a location
    /** See @ref Type_Array_Oper */
    UnsignedS3DRef operator [] (SITE);                  // access to data on specified site
    /** See @ref Type_Array_Oper */
    const UnsignedS3D operator [] (SITE) const;               // safe access version for reading

    // Unary operators
    /** See @ref Type_Array_Unary */
    UnsignedM3D &operator ++ ();                        // pre increment
    /** See @ref Type_Array_Unary */
    UnsignedM3D &operator -- ();                        // pre decrement
    /** See @ref Type_Array_Unary */
    const UnsignedM3D operator ~ () const;              // binary compliment
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator + (unsigned) const;      // addition
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator + (const UnsignedM &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator + (const UnsignedS3D &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator + (const UnsignedM3D &) const;    // addition
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator - (unsigned) const;      // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator - (const UnsignedM &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator - (const UnsignedS3D &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator - (const UnsignedM3D &) const;    // subtraction
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator * (unsigned) const;      // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator * (const UnsignedM &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator * (const UnsignedS3D &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator * (const UnsignedM3D &) const;    // multiplication
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator / (unsigned) const;      // division
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator / (const UnsignedM &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator / (const UnsignedS3D &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator / (const UnsignedM3D &) const;    // division
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator % (unsigned) const;      // modulo
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator % (const UnsignedM &) const;    // modulo
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator % (const UnsignedS3D &) const;    // modulo
    /** See @ref Type_Array_Math */
    const UnsignedM3D operator % (const UnsignedM3D &) const;    // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator << (unsigned) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator << (const UnsignedM &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator << (const UnsignedS3D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator << (const UnsignedM3D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator >> (unsigned) const;     // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator >> (const UnsignedM &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator >> (const UnsignedS3D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator >> (const UnsignedM3D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator & (unsigned) const;      // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator & (const UnsignedM &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator & (const UnsignedS3D &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator & (const UnsignedM3D &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator | (unsigned) const;      // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator | (const UnsignedM &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator | (const UnsignedS3D &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator | (const UnsignedM3D &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator ^ (unsigned) const;      // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator ^ (const UnsignedM &) const;    // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator ^ (const UnsignedS3D &) const;    // exclusive or
    /** See @ref Type_Array_Bitwise */
    const UnsignedM3D operator ^ (const UnsignedM3D &) const;    // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (unsigned) const;                  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedM &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedS3D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedM3D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (unsigned) const;                  // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedM &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedS3D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedM3D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (unsigned) const;                   // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedM &) const;          // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedS3D &) const;        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const UnsignedM3D &) const;        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (unsigned) const;                  // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedM &) const;         // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedS3D &) const;       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const UnsignedM3D &) const;       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (unsigned) const;                   // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedM &) const;          // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedS3D &) const;        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const UnsignedM3D &) const;        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (unsigned) const;                  // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedM &) const;         // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedS3D &) const;       // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const UnsignedM3D &) const;       // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator = (unsigned);                 // equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator = (const UnsignedM &);        // equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator = (const UnsignedS3D &);      // equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator = (const UnsignedM3D &);      // equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator = (const UnsignedM2D &);      // equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    UnsignedM3D &operator = (const unsigned (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator += (unsigned);                // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator += (const UnsignedM &);       // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator += (const UnsignedS3D &);     // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator += (const UnsignedM3D &);     // plus equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator -= (unsigned);                // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator -= (const UnsignedM &);       // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator -= (const UnsignedS3D &);     // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator -= (const UnsignedM3D &);     // minus equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator *= (unsigned);                // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator *= (const UnsignedM &);       // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator *= (const UnsignedS3D &);     // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator *= (const UnsignedM3D &);     // times equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator /= (unsigned);                // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator /= (const UnsignedM &);       // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator /= (const UnsignedS3D &);     // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator /= (const UnsignedM3D &);     // divide equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator %= (unsigned);                // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator %= (const UnsignedM &);       // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator %= (const UnsignedS3D &);     // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator %= (const UnsignedM3D &);     // modulo equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator <<= (unsigned);               // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator <<= (const UnsignedM &);      // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator <<= (const UnsignedS3D &);    // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator <<= (const UnsignedM3D &);    // left shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator >>= (unsigned);               // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator >>= (const UnsignedM &);      // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator >>= (const UnsignedS3D &);    // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator >>= (const UnsignedM3D &);    // right shift equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator &= (unsigned);                // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator &= (const UnsignedM &);       // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator &= (const UnsignedS3D &);     // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator &= (const UnsignedM3D &);     // and equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator |= (unsigned);                // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator |= (const UnsignedM &);       // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator |= (const UnsignedS3D &);     // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator |= (const UnsignedM3D &);     // or equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator ^= (unsigned);                // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator ^= (const UnsignedM &);       // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator ^= (const UnsignedS3D &);     // exclusive or equal
    /** See @ref Type_Array_Assign */
    UnsignedM3D &operator ^= (const UnsignedM3D &);     // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntM3D () const;                     // get an Int back
    /** See @ref Type_Array_Cast */
    operator const FloatM3D () const;                   // get a Float back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    UnsignedM3D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    UnsignedM3D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    UnsignedM3DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    UnsignedM3DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, unsigned val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const UnsignedM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, const UnsignedM2D &val);
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, const UnsignedM1D &val);
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, int index1, const UnsignedM &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedM3D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedM3D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedM3D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedM3D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedM3D &) const;

    // returns array of unsigned representing the test 
    // for equal
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(const UnsignedS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(const UnsignedM3D &) const;
    // returns array of unsigned representing the test 
    // for not equal
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(const UnsignedS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(const UnsignedM3D &) const;
    // returns array of unsigned representing the test 
    // for less than
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(const UnsignedS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(const UnsignedM3D &) const;
    // returns array of unsigned representing the test 
    // for less than or equal
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(const UnsignedS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(const UnsignedM3D &) const;
    // returns array of unsigned representing the test 
    // for greater than
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(const UnsignedS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(const UnsignedM3D &) const;
    // returns array of unsigned representing the test 
    // for greater than or equal
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(unsigned) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(const UnsignedM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(const UnsignedS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(const UnsignedM3D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const UnsignedM3D &);

    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
protected:
    explicit UnsignedM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, size_t, const unsigned *);
};
/** @} */

// ***************************************************************************** 
// UnsignedSL class

/** @defgroup UnsignedSL Site-Less (single-valued) List
@{
@ingroup Unsigned_Arrays
*/
/** @brief Class for UnsignedS List */
class UnsignedSL : public BasicVar
{
public:
    // Administration
    /** See @ref Type_List_Constr */
    explicit UnsignedSL(int size = 0);                  // default and initialization constructor, size only
    /** See @ref Type_List_Constr */
    explicit UnsignedSL(int size, unsigned val);        // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    explicit UnsignedSL(const MagicVar &);                       // initialize with UTL_VOID, etc.
    /** See @ref Type_List_Constr */
    UnsignedSL(const UnsignedSL &);                     // copy constructor
    /** See @ref Type_List_Constr */
    UnsignedSL(const StringS &);                        // Expr constructor
    /** See @ref Type_List_Constr */
    ~UnsignedSL();                                      // destructor
    // Special operators
    /** See @ref Type_List_Index */
    unsigned &operator [] (int index);                  // read write access
    /** See @ref Type_List_Index */
    unsigned operator [] (int index) const;             // read only
    // List operators
    /** See @ref Type_List_QOper */
    const UnsignedSL operator + (unsigned) const;       // add number to end of copied list
    /** See @ref Type_List_QOper */
    const UnsignedSL operator + (const UnsignedSL &) const;    // add specified list to end copied of list
    /** See @ref Type_List_QOper */
    const UnsignedSL operator - (unsigned) const;       // remove number from list
    /** See @ref Type_List_QOper */
    const UnsignedSL operator - (const UnsignedSL &) const;    // remove specified list from list
    // Conditional operators
    /** See @ref Type_List_Compare */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator == (unsigned) const;                  // equal, all values equal
    /** See @ref Type_List_Compare */
    bool operator == (const UnsignedSL &) const;        // equal
    /** See @ref Type_List_Compare */
    bool operator != (unsigned) const;                  // not equal, all values not equal
    /** See @ref Type_List_Compare */
    bool operator != (const UnsignedSL &) const;        // not equal
    /** See @ref Type_List_Compare */
    bool operator < (unsigned) const;                   // less than, all values less
    /** See @ref Type_List_Compare */
    bool operator < (const UnsignedSL &) const;         // less than
    /** See @ref Type_List_Compare */
    bool operator <= (unsigned) const;                  // less than or equal, all value less or equal
    /** See @ref Type_List_Compare */
    bool operator <= (const UnsignedSL &) const;        // less than or equal
    /** See @ref Type_List_Compare */
    bool operator > (unsigned) const;                   // greater than, all values greater than
    /** See @ref Type_List_Compare */
    bool operator > (const UnsignedSL &) const;         // greater than
    /** See @ref Type_List_Compare */
    bool operator >= (unsigned) const;                  // greater than or equal, all values greater or equal
    /** See @ref Type_List_Compare */
    bool operator >= (const UnsignedSL &) const;        // logical greater than or equal
    // Assignment operators
    /** See @ref Type_List_Assign */
    UnsignedSL &operator = (const MagicVar &);          // assign to UTL_VOID, etc.
    /** See @ref Type_List_Assign */
    UnsignedSL &operator = (unsigned);                  // all elements equal
    /** See @ref Type_List_Assign */
    UnsignedSL &operator = (const UnsignedSL &);        // equal
    /** See @ref Type_List_Assign */
    UnsignedSL &operator = (const StringS &);           // Expr equal
    /** See @ref Type_List_Assign */
    UnsignedSL &operator += (unsigned);                 // add number to end of list
    /** See @ref Type_List_Assign */
    UnsignedSL &operator += (const UnsignedSL &);       // add specified list to end of list
    /** See @ref Type_List_Assign */
    UnsignedSL &operator -= (unsigned);                 // remove number from list
    /** See @ref Type_List_Assign */
    UnsignedSL &operator -= (const UnsignedSL &);       // remove specified list from list
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntSL () const;                      // get an Unsigned list back
    /** See @ref Type_Array_Cast */
    operator const FloatSL () const;                    // get a Float list back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // returns true if list is empty
    /** See @ref Type_List_Empty */
    bool Empty() const;
    // get the number of elements in list
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    /** See @ref Type_List_Find */
    const IntS Find(const UnsignedS &val, int position = 0) const;
    // reverse find, search from end toward beginning.
    /** See @ref Type_List_Find */
    const IntS RFind(const UnsignedS &val, int position = -1) const;
    // count the number of instances found
    /** See @ref Type_List_Count */
    const IntS Count(const UnsignedS &val) const;
    // push a number or list to the front of the list
    /** See @ref Type_List_PushFront */
    void PushFront(unsigned);
    /** See @ref Type_List_PushFront */
    void PushFront(const UnsignedSL &);
    // pop a number from the front of the list
    /** See @ref Type_List_PopFront */
    const UnsignedS PopFront();
    // access the first element in list
    /** See @ref Type_List_Front */
    const UnsignedS Front() const;
    // push a number or list to the end of the list
    /** See @ref Type_List_PushBack */
    void PushBack(unsigned);
    /** See @ref Type_List_PushBack */
    void PushBack(const UnsignedSL &);
    // pop a number from the end of the list
    /** See @ref Type_List_PopBack */
    const UnsignedS PopBack();
    // access the last element in list
    /** See @ref Type_List_Back */
    const UnsignedS Back() const;
    // sort the list in ascending or decending order 
    // and optionally remove redundant elements
    /** See @ref Type_List_AscendingS */
    void AscendingSort(bool remove_redundants = false);
    /** See @ref Type_List_DescendingS */
    void DescendingSort(bool remove_redundants = false);
    // erase all the elements in the list
    /** See @ref Type_List_Erase */
    void Erase();
    // resize the list, optionally initialize new elements
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
    /** See @ref Type_Array_Resize */
    void Resize(int size, unsigned val, SV_CONTENT content = SV_CONTENT_LOSE);
    // Get an instance of an iterator for this array
    /** See @ref Type_Iter_Traversal */
    const UnsignedSLIter Begin();                       // read / write version
    /** See @ref Type_Iter_Traversal */
    const UnsignedSLIter Begin() const;                 // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const UnsignedSLIter RBegin();                      // read / write version
    /** See @ref Type_Iter_Traversal */
    const UnsignedSLIter RBegin() const;                // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedSL &) const;
    // returns true if value is not contained within the elements.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedSL &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedSL &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedSL &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedSL &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(unsigned) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedSL &) const;

    friend class UnsignedSLIter;
    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_LIST_S;
protected:
    explicit UnsignedSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// UnsignedML class

/** @defgroup UnsignedML Multisite List
@{
@ingroup Unsigned_Arrays
*/
/** @brief Class for UnsignedM List */
class UnsignedML : public BasicVar
{
public:
    // Administration
    /** See @ref Type_List_Constr */
    explicit UnsignedML(int size = 0);                  // default and initialization constructor, size only
    /** See @ref Type_List_Constr */
    explicit UnsignedML(int size, unsigned val);        // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    explicit UnsignedML(int size, const UnsignedM &);   // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    UnsignedML(const UnsignedSL &);                     // initialization constructor
    /** See @ref Type_List_Constr */
    explicit UnsignedML(const MagicVar &);                       // initialize with UTL_VOID, etc.
    /** See @ref Type_List_Constr */
    UnsignedML(const UnsignedML &);                     // copy constructor
    /** See @ref Type_List_Constr */
    UnsignedML(const StringS &);                        // Expr constructor
    /** See @ref Type_List_Constr */
    ~UnsignedML();                                      // destructor

    // Special operators
    /** See @ref Type_List_Index */
    UnsignedSLRef operator [] (SITE);                   // access to data on specified site
    /** See @ref Type_List_Index */
    const UnsignedSL operator [] (SITE) const;                // safe access version for reading
    /** See @ref Type_List_Index */
    const UnsignedM operator [] (int) const;                  // multisite data read, can't be used to write
    // List operators
    /** See @ref Type_List_QOper */
    const UnsignedML operator + (unsigned) const;       // add number to end of list on each site
    /** See @ref Type_List_QOper */
    const UnsignedML operator + (const UnsignedM &) const;    // add number to end of list on each site
    /** See @ref Type_List_QOper */
    const UnsignedML operator + (const UnsignedSL &) const;    // add specified list to end of list on each site
    /** See @ref Type_List_QOper */
    const UnsignedML operator + (const UnsignedML &) const;    // add per site lists to end
    /** See @ref Type_List_QOper */
    const UnsignedML operator - (unsigned) const;       // remove number from list on each site
    /** See @ref Type_List_QOper */
    const UnsignedML operator - (const UnsignedM &) const;    // remove number from list on each site
    /** See @ref Type_List_QOper */
    const UnsignedML operator - (const UnsignedSL &) const;    // remove specified list from list on each site
    /** See @ref Type_List_QOper */
    const UnsignedML operator - (const UnsignedML &) const;    // remove per site lists from list
    // Conditional operators
    /** See @ref Type_List_Compare */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator == (unsigned) const;                  // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator == (const UnsignedSL &) const;        // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator == (const UnsignedML &) const;        // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator != (unsigned) const;                  // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator != (const UnsignedSL &) const;        // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator != (const UnsignedML &) const;        // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator < (unsigned) const;                   // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator < (const UnsignedSL &) const;         // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator < (const UnsignedML &) const;         // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator <= (unsigned) const;                  // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator <= (const UnsignedSL &) const;        // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator <= (const UnsignedML &) const;        // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator > (unsigned) const;                   // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator > (const UnsignedSL &) const;         // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator > (const UnsignedML &) const;         // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator >= (unsigned) const;                  // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator >= (const UnsignedSL &) const;        // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator >= (const UnsignedML &) const;        // each site equal to specified list
    // Assignment operators
    /** See @ref Type_List_Assign */
    UnsignedML &operator = (const MagicVar &);          // assign to UTL_VOID, etc.
    /** See @ref Type_List_Assign */
    UnsignedML &operator = (unsigned);                  // equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator = (const UnsignedM &);         // equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator = (const UnsignedSL &);        // equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator = (const UnsignedML &);        // equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator = (const StringS &);           // Expr equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator += (unsigned);                 // plus equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator += (const UnsignedM &);        // plus equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator += (const UnsignedSL &);       // plus equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator += (const UnsignedML &);       // plus equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator -= (unsigned);                 // minus equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator -= (const UnsignedM &);        // minus equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator -= (const UnsignedSL &);       // minus equal
    /** See @ref Type_List_Assign */
    UnsignedML &operator -= (const UnsignedML &);       // minus equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntML () const;                      // get a Int list back
    /** See @ref Type_Array_Cast */
    operator const FloatML () const;                    // get an Float list back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    unsigned GetScalarValue() const;                    // return single value if configured as a SV_SCALAR_S
    // returns true if list is empty
    /** See @ref Type_List_Empty */
    const BoolM Empty() const;
    // get the number of elements in list
    /** See @ref Type_Array_GetSize */
    const IntM GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    /** See @ref Type_List_Find */
    const IntM Find(const UnsignedM &val) const;
    /** See @ref Type_List_Find */
    const IntM Find(const UnsignedM &val, const IntM &position) const;
    // reverse find, search from end toward beginning.
    /** See @ref Type_List_Find */
    const IntM RFind(const UnsignedM &val) const;
    /** See @ref Type_List_Find */
    const IntM RFind(const UnsignedM &val, const IntM &position) const;
    // count the number of instances found
    /** See @ref Type_List_Count */
    const IntM Count(const UnsignedM &val) const;

    // push a number or list to the front of the list
    /** See @ref Type_List_PushFront */
    void PushFront(unsigned);
    /** See @ref Type_List_PushFront */
    void PushFront(const UnsignedM &);
    /** See @ref Type_List_PushFront */
    void PushFront(const UnsignedSL &);
    /** See @ref Type_List_PushFront */
    void PushFront(const UnsignedML &);
    // pop a number from the front of the list
    /** See @ref Type_List_PopFront */
    const UnsignedM PopFront();
    // access the first element in list
    /** See @ref Type_List_Front */
    const UnsignedM Front() const;
    // push a number or list to the end of the list
    /** See @ref Type_List_PushBack */
    void PushBack(unsigned);
    /** See @ref Type_List_PushBack */
    void PushBack(const UnsignedM &);
    /** See @ref Type_List_PushBack */
    void PushBack(const UnsignedSL &);
    /** See @ref Type_List_PushBack */
    void PushBack(const UnsignedML &);
    // pop a number from the end of the list
    /** See @ref Type_List_PopBack */
    const UnsignedM PopBack();
    // access the last element in list
    /** See @ref Type_List_Back */
    const UnsignedM Back() const;
    // sort the list in ascending or decending order 
    // and optionally remove redundant elements
    /** See @ref Type_List_AscendingS */
    void AscendingSort(bool remove_redundants = false);
    /** See @ref Type_List_DescendingS */
    void DescendingSort(bool remove_redundants = false);
    // erase all the elements in the list
    /** See @ref Type_List_Erase */
    void Erase();
    // resize the list, optionally initialize new elements
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
    /** See @ref Type_Array_Resize */
    void Resize(int size, unsigned val, SV_CONTENT content = SV_CONTENT_LOSE);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedM &val, SV_CONTENT content = SV_CONTENT_LOSE);


    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(unsigned) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(unsigned) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(unsigned) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(unsigned) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(unsigned) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(unsigned) const;

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedSL &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedSL &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedSL &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedSL &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedSL &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedSL &) const;
    // returns true if value in any site is equal to same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedML &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedML &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const UnsignedML &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const UnsignedML &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const UnsignedML &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const UnsignedML &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM Equal(const UnsignedSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM Equal(const UnsignedML &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM NotEqual(const UnsignedSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM NotEqual(const UnsignedML &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    /** See @ref Type_Array_Compare */
    const BoolM Less(const UnsignedSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM Less(const UnsignedML &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM LessOrEqual(const UnsignedSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM LessOrEqual(const UnsignedML &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    /** See @ref Type_Array_Compare */
    const BoolM Greater(const UnsignedSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM Greater(const UnsignedML &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM GreaterOrEqual(const UnsignedSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM GreaterOrEqual(const UnsignedML &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const UnsignedML &);

    typedef unsigned type;
    static const SV_TYPE  TYPE = SV_UINT;
    static const SV_CONFIG CFG = SV_LIST_M;
protected:
    explicit UnsignedML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfUnsignedSIter class - Read / Write data iterator class for ArrayOfUnsignedS class.

class ArrayOfUnsignedS;                                 // forward reference

/** @defgroup UnsignedArrayOfS ArrayOf Site-Less (single-valued)
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for ArrayOf UnsignedS */
class RWArrayOfUnsignedSIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedSIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedSIter(const RWArrayOfUnsignedSIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfUnsignedSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfUnsignedSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfUnsignedSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedSIter &operator = (const RWArrayOfUnsignedSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedSIter &operator = (ArrayOfUnsignedS &);    // iterator for read / write
    // Dref operator
    UnsignedS &operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedS operator * () const;                // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedSIter class - Read only data iterator class for ArrayOfUnsignedS class.

/** @brief Read-only iterator for ArrayOf UnsignedS */
class RArrayOfUnsignedSIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSIter();
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSIter(const RArrayOfUnsignedSIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSIter(const RWArrayOfUnsignedSIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfUnsignedSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfUnsignedSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfUnsignedSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSIter &operator = (const RArrayOfUnsignedSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSIter &operator = (const RWArrayOfUnsignedSIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSIter &operator = (const ArrayOfUnsignedS &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedS operator * () const;                // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedS class

/** @brief Class for ArrayOf UnsignedS */
class ArrayOfUnsignedS : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS(int size = 0);            // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS(int size, const UnsignedS &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS(const MagicVar &);                 // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS(ArrayOfUnsignedS &);      // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS(const ArrayOfUnsignedS &);         // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfUnsignedS();                                // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedS &operator [] (int);                       // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedS operator [] (int) const;            // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedS &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfUnsignedS &) const;  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedS &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfUnsignedS &) const;  // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS &operator = (const MagicVar &);    // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS &operator = (const UnsignedS &);   // equal
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS &operator = (const ArrayOfUnsignedS &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfUnsignedS Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfUnsignedS Slice(int start, int end);         // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedSIter Begin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedSIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedSIter RBegin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedSIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfUnsignedS &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedS &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfUnsignedS &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const UnsignedS &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfUnsignedS &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const UnsignedS &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfUnsignedS &) const;

    friend class RWArrayOfUnsignedSIter;
    friend class RArrayOfUnsignedSIter;
protected:
    explicit ArrayOfUnsignedS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfUnsignedMIter class - Read / Write data iterator class for ArrayOfUnsignedM class.

class ArrayOfUnsignedM;                                 // forward reference

/** @defgroup UnsignedMArrayOf ArrayOf Multisite
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for ArrayOf UnsignedM */
class RWArrayOfUnsignedMIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedMIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedMIter(const RWArrayOfUnsignedMIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfUnsignedMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfUnsignedMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfUnsignedMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedMIter &operator = (const RWArrayOfUnsignedMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedMIter &operator = (ArrayOfUnsignedM &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    UnsignedM &operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedM operator * () const;                // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedMIter class - Read only data iterator class for ArrayOfUnsignedM class.

/** @brief Read-only iterator for ArrayOf UnsignedM */
class RArrayOfUnsignedMIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMIter();
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMIter(const RArrayOfUnsignedMIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMIter(const RWArrayOfUnsignedMIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfUnsignedMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfUnsignedMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfUnsignedMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMIter &operator = (const RArrayOfUnsignedMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMIter &operator = (const RWArrayOfUnsignedMIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMIter &operator = (const ArrayOfUnsignedM &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedM operator * () const;                // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedM class

/** @brief Class for ArrayOf UnsignedM */
class ArrayOfUnsignedM : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM(int size = 0);            // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM(int size, const UnsignedM &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM(const MagicVar &);                 // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM(ArrayOfUnsignedM &);      // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM(const ArrayOfUnsignedM &);         // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfUnsignedM();                                // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedM &operator [] (int);                       // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedM operator [] (int) const;            // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedM &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfUnsignedM &) const;  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedM &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfUnsignedM &) const;  // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    ArrayOfUnsignedM &operator = (const MagicVar &);    // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    ArrayOfUnsignedM &operator = (const UnsignedM &);   // equal
    /** See @ref Type_Array_Assign */
    ArrayOfUnsignedM &operator = (const ArrayOfUnsignedM &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfUnsignedM Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfUnsignedM Slice(int start, int end);         // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedMIter Begin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedMIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedMIter RBegin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedMIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfUnsignedM &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfUnsignedM &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const UnsignedM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfUnsignedM &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const UnsignedM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfUnsignedM &) const;

    friend class RWArrayOfUnsignedMIter;
    friend class RArrayOfUnsignedMIter;
protected:
    explicit ArrayOfUnsignedM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfUnsignedS1DIter class - Read / Write data iterator class for ArrayOfUnsignedS1D class.

class ArrayOfUnsignedS1D;                               // forward reference

/** @defgroup UnsignedArrayOfS1D ArrayOf Site-Less (single-valued) 1-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for ArrayOf UnsignedS1D */
class RWArrayOfUnsignedS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS1DIter(const RWArrayOfUnsignedS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfUnsignedS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfUnsignedS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfUnsignedS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS1DIter &operator = (const RWArrayOfUnsignedS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS1DIter &operator = (ArrayOfUnsignedS1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    UnsignedS1D &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedS1D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedS1DIter class - Read only data iterator class for ArrayOfUnsignedS1D class.

/** @brief Read-only iterator for ArrayOf UnsignedS1D */
class RArrayOfUnsignedS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS1DIter(const RArrayOfUnsignedS1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS1DIter(const RWArrayOfUnsignedS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfUnsignedS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfUnsignedS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfUnsignedS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS1DIter &operator = (const RArrayOfUnsignedS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS1DIter &operator = (const RWArrayOfUnsignedS1DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS1DIter &operator = (const ArrayOfUnsignedS1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedS1D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedS1D class

/** @brief Class for ArrayOf UnsignedS1D */
class ArrayOfUnsignedS1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS1D(int size = 0);          // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS1D(int size, const UnsignedS1D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS1D(const MagicVar &);               // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS1D(ArrayOfUnsignedS1D &);  // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS1D(const ArrayOfUnsignedS1D &);     // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfUnsignedS1D();                              // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedS1D &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedS1D operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedS1D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfUnsignedS1D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedS1D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfUnsignedS1D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS1D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS1D &operator = (const UnsignedS1D &);    // equal
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS1D &operator = (const ArrayOfUnsignedS1D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfUnsignedS1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfUnsignedS1D Slice(int start, int end);       // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedS1DIter Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedS1DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedS1DIter RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedS1DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfUnsignedS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfUnsignedS1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const UnsignedS1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfUnsignedS1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const UnsignedS1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfUnsignedS1D &) const;

    friend class RWArrayOfUnsignedS1DIter;
    friend class RArrayOfUnsignedS1DIter;
protected:
    explicit ArrayOfUnsignedS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfUnsignedM1DIter class - Read / Write data iterator class for ArrayOfUnsignedM1D class.

class ArrayOfUnsignedM1D;                               // forward reference

/** @defgroup UnsignedArrayOfM1D ArrayOf Multisite 1-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for ArrayOf UnsignedM1D */
class RWArrayOfUnsignedM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM1DIter(const RWArrayOfUnsignedM1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfUnsignedM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfUnsignedM1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfUnsignedM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM1DIter &operator = (const RWArrayOfUnsignedM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM1DIter &operator = (ArrayOfUnsignedM1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    UnsignedM1D &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedM1D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedM1DIter class - Read only data iterator class for ArrayOfUnsignedM1D class.

/** @brief Read-only iterator for ArrayOf UnsignedM1D */
class RArrayOfUnsignedM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM1DIter(const RArrayOfUnsignedM1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM1DIter(const RWArrayOfUnsignedM1DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfUnsignedM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfUnsignedM1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfUnsignedM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM1DIter &operator = (const RArrayOfUnsignedM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM1DIter &operator = (const RWArrayOfUnsignedM1DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM1DIter &operator = (const ArrayOfUnsignedM1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedM1D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedM1D class

/** @brief Class for ArrayOf UnsignedM1D */
class ArrayOfUnsignedM1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM1D(int size = 0);          // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM1D(int size, const UnsignedM1D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM1D(const MagicVar &);               // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM1D(ArrayOfUnsignedM1D &);  // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM1D(const ArrayOfUnsignedM1D &);     // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfUnsignedM1D();                              // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedM1D &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedM1D operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedM1D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfUnsignedM1D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedM1D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfUnsignedM1D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM1D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM1D &operator = (const UnsignedM1D &);    // equal
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM1D &operator = (const ArrayOfUnsignedM1D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfUnsignedM1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfUnsignedM1D Slice(int start, int end);       // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedM1DIter Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedM1DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedM1DIter RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedM1DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedM1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfUnsignedM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedM1D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfUnsignedM1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const UnsignedM1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfUnsignedM1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const UnsignedM1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfUnsignedM1D &) const;

    friend class RWArrayOfUnsignedM1DIter;
    friend class RArrayOfUnsignedM1DIter;
protected:
    explicit ArrayOfUnsignedM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfUnsignedSLIter class - Read / Write data iterator class for ArrayOfUnsignedSL class.

class ArrayOfUnsignedSL;                                // forward reference

/** @defgroup UnsignedArrayOfSL ArrayOf Site-Less (single-valued) List
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for ArrayOf UnsignedS List */
class RWArrayOfUnsignedSLIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedSLIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedSLIter(const RWArrayOfUnsignedSLIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfUnsignedSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfUnsignedSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfUnsignedSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedSLIter &operator = (const RWArrayOfUnsignedSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedSLIter &operator = (ArrayOfUnsignedSL &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    UnsignedSL &operator * ();                          // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedSL operator * () const;               // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedSLIter class - Read only data iterator class for ArrayOfUnsignedSL class.

/** @brief Read-only iterator for ArrayOf UnsignedS List */
class RArrayOfUnsignedSLIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSLIter();
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSLIter(const RArrayOfUnsignedSLIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSLIter(const RWArrayOfUnsignedSLIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfUnsignedSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfUnsignedSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfUnsignedSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSLIter &operator = (const RArrayOfUnsignedSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSLIter &operator = (const RWArrayOfUnsignedSLIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedSLIter &operator = (const ArrayOfUnsignedSL &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedSL operator * () const;               // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedSL class

/** @brief Class for ArrayOf UnsignedS List */
class ArrayOfUnsignedSL : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedSL(int size = 0);           // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedSL(int size, const UnsignedSL &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedSL(const MagicVar &);                // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedSL(ArrayOfUnsignedSL &);    // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedSL(const ArrayOfUnsignedSL &);       // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfUnsignedSL();                               // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedSL &operator [] (int);                      // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedSL operator [] (int) const;           // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedSL &) const;        // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfUnsignedSL &) const; // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedSL &) const;        // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfUnsignedSL &) const; // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedSL &operator = (const MagicVar &);   // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedSL &operator = (const UnsignedSL &); // equal
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedSL &operator = (const ArrayOfUnsignedSL &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfUnsignedSL Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfUnsignedSL Slice(int start, int end);        // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedSL &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedSLIter Begin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedSLIter Begin() const;         // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedSLIter RBegin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedSLIter RBegin() const;        // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedSL &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfUnsignedSL &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedSL &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfUnsignedSL &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const UnsignedSL &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfUnsignedSL &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const UnsignedSL &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfUnsignedSL &) const;

    friend class RWArrayOfUnsignedSLIter;
    friend class RArrayOfUnsignedSLIter;
protected:
    explicit ArrayOfUnsignedSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfUnsignedMLIter class - Read / Write data iterator class for ArrayOfUnsignedML class.

class ArrayOfUnsignedML;                                // forward reference

/** @defgroup UnsignedArrayOfML ArrayOf Multisite List
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for ArrayOf UnsignedM List */
class RWArrayOfUnsignedMLIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedMLIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedMLIter(const RWArrayOfUnsignedMLIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfUnsignedMLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedMLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfUnsignedMLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfUnsignedMLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedMLIter &operator = (const RWArrayOfUnsignedMLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedMLIter &operator = (ArrayOfUnsignedML &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    UnsignedML &operator * ();                          // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedML operator * () const;               // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedMLIter class - Read only data iterator class for ArrayOfUnsignedML class.

/** @brief Read-only iterator for ArrayOf UnsignedM List */
class RArrayOfUnsignedMLIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMLIter();
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMLIter(const RArrayOfUnsignedMLIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMLIter(const RWArrayOfUnsignedMLIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfUnsignedMLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedMLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfUnsignedMLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfUnsignedMLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMLIter &operator = (const RArrayOfUnsignedMLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMLIter &operator = (const RWArrayOfUnsignedMLIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedMLIter &operator = (const ArrayOfUnsignedML &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedML operator * () const;               // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedML class

/** @brief Class for ArrayOf UnsignedM List */
class ArrayOfUnsignedML : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedML(int size = 0);           // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedML(int size, const UnsignedML &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedML(const MagicVar &);                // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedML(ArrayOfUnsignedML &);    // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedML(const ArrayOfUnsignedML &);       // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfUnsignedML();                               // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedML &operator [] (int);                      // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedML operator [] (int) const;           // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedML &) const;        // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfUnsignedML &) const; // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedML &) const;        // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfUnsignedML &) const; // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedML &operator = (const MagicVar &);   // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedML &operator = (const UnsignedML &); // equal
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedML &operator = (const ArrayOfUnsignedML &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfUnsignedML Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfUnsignedML Slice(int start, int end);        // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedML &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedMLIter Begin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedMLIter Begin() const;         // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedMLIter RBegin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedMLIter RBegin() const;        // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedML &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfUnsignedML &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedML &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfUnsignedML &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const UnsignedML &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfUnsignedML &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const UnsignedML &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfUnsignedML &) const;

    friend class RWArrayOfUnsignedMLIter;
    friend class RArrayOfUnsignedMLIter;
protected:
    explicit ArrayOfUnsignedML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfUnsignedS2DIter class - Read / Write data iterator class for ArrayOfUnsignedS2D class.

class ArrayOfUnsignedS2D;                               // forward reference

/** @defgroup UnsignedArrayOfS2D ArrayOf Site-Less (single-valued) 2-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for ArrayOf UnsignedS2D */
class RWArrayOfUnsignedS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS2DIter(const RWArrayOfUnsignedS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfUnsignedS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfUnsignedS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfUnsignedS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS2DIter &operator = (const RWArrayOfUnsignedS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS2DIter &operator = (ArrayOfUnsignedS2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    UnsignedS2D &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedS2D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedS2DIter class - Read only data iterator class for ArrayOfUnsignedS2D class.

/** @brief Read-only iterator for ArrayOf UnsignedS2D */
class RArrayOfUnsignedS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS2DIter(const RArrayOfUnsignedS2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS2DIter(const RWArrayOfUnsignedS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfUnsignedS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfUnsignedS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfUnsignedS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS2DIter &operator = (const RArrayOfUnsignedS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS2DIter &operator = (const RWArrayOfUnsignedS2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS2DIter &operator = (const ArrayOfUnsignedS2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedS2D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedS2D class

/** @brief Class for ArrayOf UnsignedS2D */
class ArrayOfUnsignedS2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS2D(int size = 0);          // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS2D(int size, const UnsignedS2D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS2D(const MagicVar &);               // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS2D(ArrayOfUnsignedS2D &);  // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS2D(const ArrayOfUnsignedS2D &);     // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfUnsignedS2D();                              // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedS2D &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedS2D operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedS2D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfUnsignedS2D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedS2D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfUnsignedS2D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS2D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS2D &operator = (const UnsignedS2D &);    // equal
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS2D &operator = (const ArrayOfUnsignedS2D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfUnsignedS2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfUnsignedS2D Slice(int start, int end);       // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedS2DIter Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedS2DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedS2DIter RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedS2DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfUnsignedS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfUnsignedS2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const UnsignedS2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfUnsignedS2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const UnsignedS2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfUnsignedS2D &) const;

    friend class RWArrayOfUnsignedS2DIter;
    friend class RArrayOfUnsignedS2DIter;
protected:
    explicit ArrayOfUnsignedS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfUnsignedM2DIter class - Read / Write data iterator class for ArrayOfUnsignedM2D class.

class ArrayOfUnsignedM2D;                               // forward reference

/** @defgroup UnsignedArrayOfM2D ArrayOf Multisite 2-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for ArrayOf UnsignedM2D */
class RWArrayOfUnsignedM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM2DIter(const RWArrayOfUnsignedM2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfUnsignedM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfUnsignedM2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfUnsignedM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM2DIter &operator = (const RWArrayOfUnsignedM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM2DIter &operator = (ArrayOfUnsignedM2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    UnsignedM2D &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedM2D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedM2DIter class - Read only data iterator class for ArrayOfUnsignedM2D class.

/** @brief Read-only iterator for ArrayOf UnsignedM2D */
class RArrayOfUnsignedM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM2DIter(const RArrayOfUnsignedM2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM2DIter(const RWArrayOfUnsignedM2DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfUnsignedM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfUnsignedM2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfUnsignedM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM2DIter &operator = (const RArrayOfUnsignedM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM2DIter &operator = (const RWArrayOfUnsignedM2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM2DIter &operator = (const ArrayOfUnsignedM2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedM2D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedM2D class

/** @brief Class for ArrayOf UnsignedM2D */
class ArrayOfUnsignedM2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM2D(int size = 0);          // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM2D(int size, const UnsignedM2D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM2D(const MagicVar &);               // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM2D(ArrayOfUnsignedM2D &);  // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM2D(const ArrayOfUnsignedM2D &);     // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfUnsignedM2D();                              // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedM2D &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedM2D operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedM2D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfUnsignedM2D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedM2D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfUnsignedM2D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM2D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM2D &operator = (const UnsignedM2D &);    // equal
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM2D &operator = (const ArrayOfUnsignedM2D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfUnsignedM2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfUnsignedM2D Slice(int start, int end);       // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedM2DIter Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedM2DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedM2DIter RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedM2DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedM2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfUnsignedM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedM2D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfUnsignedM2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const UnsignedM2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfUnsignedM2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const UnsignedM2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfUnsignedM2D &) const;

    friend class RWArrayOfUnsignedM2DIter;
    friend class RArrayOfUnsignedM2DIter;
protected:
    explicit ArrayOfUnsignedM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} end UnsignedArrayOfM2D */

// *****************************************************************************
// RWArrayOfUnsignedS3DIter class - Read / Write data iterator class for ArrayOfUnsignedS3D class.

class ArrayOfUnsignedS3D;                               // forward reference

/** @defgroup UnsignedArrayOfS3D ArrayOf Site-Less (single-valued) 3-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for ArrayOf UnsignedS3D */
class RWArrayOfUnsignedS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS3DIter(const RWArrayOfUnsignedS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfUnsignedS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfUnsignedS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfUnsignedS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS3DIter &operator = (const RWArrayOfUnsignedS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedS3DIter &operator = (ArrayOfUnsignedS3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    UnsignedS3D &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedS3D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedS3DIter class - Read only data iterator class for ArrayOfUnsignedS3D class.

/** @brief Read-only iterator for ArrayOf UnsignedS3D */
class RArrayOfUnsignedS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS3DIter(const RArrayOfUnsignedS3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS3DIter(const RWArrayOfUnsignedS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfUnsignedS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfUnsignedS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfUnsignedS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS3DIter &operator = (const RArrayOfUnsignedS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS3DIter &operator = (const RWArrayOfUnsignedS3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedS3DIter &operator = (const ArrayOfUnsignedS3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedS3D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedS3D class

/** @brief Class for ArrayOf UnsignedS3D */
class ArrayOfUnsignedS3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS3D(int size = 0);          // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS3D(int size, const UnsignedS3D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS3D(const MagicVar &);               // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedS3D(ArrayOfUnsignedS3D &);  // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS3D(const ArrayOfUnsignedS3D &);     // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfUnsignedS3D();                              // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedS3D &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedS3D operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedS3D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfUnsignedS3D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedS3D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfUnsignedS3D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS3D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS3D &operator = (const UnsignedS3D &);    // equal
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedS3D &operator = (const ArrayOfUnsignedS3D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfUnsignedS3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfUnsignedS3D Slice(int start, int end);       // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedS3DIter Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedS3DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedS3DIter RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedS3DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfUnsignedS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfUnsignedS3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const UnsignedS3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfUnsignedS3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const UnsignedS3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfUnsignedS3D &) const;

    friend class RWArrayOfUnsignedS3DIter;
    friend class RArrayOfUnsignedS3DIter;
protected:
    explicit ArrayOfUnsignedS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfUnsignedM3DIter class - Read / Write data iterator class for ArrayOfUnsignedM3D class.

class ArrayOfUnsignedM3D;                               // forward reference

/** @defgroup UnsignedArrayOfM3D ArrayOf Multisite 3-dimensional array
@{
@ingroup Unsigned_Arrays
*/
/** @brief Read-write iterator for ArrayOf UnsignedM3D */
class RWArrayOfUnsignedM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM3DIter(const RWArrayOfUnsignedM3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfUnsignedM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfUnsignedM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfUnsignedM3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfUnsignedM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM3DIter &operator = (const RWArrayOfUnsignedM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfUnsignedM3DIter &operator = (ArrayOfUnsignedM3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    UnsignedM3D &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const UnsignedM3D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfUnsignedM3DIter class - Read only data iterator class for ArrayOfUnsignedM3D class.

/** @brief Read-only iterator for ArrayOf UnsignedM3D */
class RArrayOfUnsignedM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM3DIter(const RArrayOfUnsignedM3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM3DIter(const RWArrayOfUnsignedM3DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfUnsignedM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfUnsignedM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfUnsignedM3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfUnsignedM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM3DIter &operator = (const RArrayOfUnsignedM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM3DIter &operator = (const RWArrayOfUnsignedM3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfUnsignedM3DIter &operator = (const ArrayOfUnsignedM3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const UnsignedM3D operator * () const;              // access for read only
    // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                                       // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                                      // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                                   // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfUnsignedM3D class

/** @brief Class for ArrayOf UnsignedM3D */
class ArrayOfUnsignedM3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM3D(int size = 0);          // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM3D(int size, const UnsignedM3D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM3D(const MagicVar &);               // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfUnsignedM3D(ArrayOfUnsignedM3D &);  // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM3D(const ArrayOfUnsignedM3D &);     // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfUnsignedM3D();                              // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    UnsignedM3D &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const UnsignedM3D operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const UnsignedM3D &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfUnsignedM3D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const UnsignedM3D &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfUnsignedM3D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM3D &operator = (const MagicVar &);  // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM3D &operator = (const UnsignedM3D &);    // equal
    /** See @ref Type_Array_Const */
    ArrayOfUnsignedM3D &operator = (const ArrayOfUnsignedM3D &);    // equal
    // Services
    // fix the type supported by this array. By default the type is
    // set to SV_TYPE_NONE indicating that any typecan be used on any
    // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
    void SetFixedType(SV_TYPE type);
    // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
    SV_TYPE GetArrayType () const;
    // fix the config supported by this array. By default the config
    // is set to SV_CONFIG_NONE indicating that any config can be
    // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
    void SetFixedConfig(SV_CONFIG config);
    // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfUnsignedM3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfUnsignedM3D Slice(int start, int end);       // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const UnsignedM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedM3DIter Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedM3DIter Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfUnsignedM3DIter RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfUnsignedM3DIter RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const UnsignedM3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfUnsignedM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const UnsignedM3D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfUnsignedM3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const UnsignedM3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfUnsignedM3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const UnsignedM3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfUnsignedM3D &) const;

    friend class RWArrayOfUnsignedM3DIter;
    friend class RArrayOfUnsignedM3DIter;
protected:
    explicit ArrayOfUnsignedM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} end UnsignedArrayOfM3D */

/** @} end Unsigned_Arrays */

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

/** @} end Unsigned */

