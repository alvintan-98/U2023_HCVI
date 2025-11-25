#pragma once

#include "BasicVars.h"
#include "IterVars.h"


// ****************************** Unison ***************************************
// IntVars.h
// Structured variable definitions for Int classes.
// ****************************** Unison ***************************************

// ***************************************************************************** 
// IntS class

/** @file
@brief Defines @ref Int "Int" structured variables */
/** @defgroup Int Integer
@{
@ingroup StructuredVariables
*/

/** @defgroup IntSM Integer Site-Less and Multisite
@{
@ingroup Int
*/

namespace UTL {


/** @brief Class for IntS */
class IntS : public BasicVar
{
public:
    /** @defgroup Int_CONSTRUCTORS Instantiation and Initialization
    @{
    @ingroup IntSM
    */
    // Administration
    /** See @ref Int_CONSTRUCTORS "Constructors" */
    IntS(int ival = 0);                                 // default and initialization constructor
    /** See @ref Int_CONSTRUCTORS "Constructors" */
    explicit IntS(const MagicVar &);                             // initialize with UTL_VOID, etc.
    /** See @ref Int_CONSTRUCTORS "Constructors" */
    IntS(const IntS &);                                 // copy constructor
    /** See @ref Int_CONSTRUCTORS "Constructors" */
    explicit IntS(const StringS &);                     // Expr constructor
    /** See @ref Int_CONSTRUCTORS "Constructors" */
    ~IntS();                                            // destructor
    /** @} */

    // Unary operators
    /** @defgroup Int_UNARY Unary Operators
    @{
    @ingroup IntSM
    */
    /** See @ref Type_Operators "Unary Operators" */
    IntS &operator ++ ();                            // pre increment
    /** See @ref Type_Operators "Unary Operators" */
    IntS &operator -- ();                               // pre decrement
    /** See @ref Type_Operators "Unary Operators" */
    const IntS operator ~ () const;                     // binary compliment
    /** See @ref Type_Operators "Unary Operators" */
    const IntS operator - () const;                     // unary negate
    /** See @ref Type_Operators */
    const IntS operator + () const;                     // unary plus
    /** @} */

    // Arithmetic operators
    /** @defgroup Int_ARITH Arithmetic Operators
    @{
    @ingroup IntSM
    */
    /** See @ref math_oper_plus "Math Operators +" */
    const IntS operator + (int) const;                  // addition
    /** See @ref math_oper_plus "Math Operators +" */
    const IntS operator + (const IntS &) const;         // addition
    /** See @ref math_oper_minus "Math Operators -" */
    const IntS operator - (int) const;                  // subtraction
    /** See @ref math_oper_minus "Math Operators -" */
    const IntS operator - (const IntS &) const;         // subtraction
    /** See @ref math_oper_times "Math Operators * */
    const IntS operator * (int) const;                // multiplication
    /** See @ref math_oper_times "Math Operators *" */
    const IntS operator * (const IntS &) const;         // multiplication
    /** See @ref math_oper_divide "Math Operators /" */
    const IntS operator / (int) const;                // division
    /** See @ref math_oper_divide "Math Operators /" */
    const IntS operator / (const IntS &) const;         // division
    /** See @ref Type_Math */
    const IntS operator % (int) const;                  // modulo
    /** See @ref math_oper_modulo "Math Operators %" */
    const IntS operator % (const IntS &) const;         // modulo
    /** @} */
    // Bitwise operators
    /** @defgroup Int_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup IntSM
    */
    /** See @ref bit_oper_ltlt "Bitwise Shift Left" */
    const IntS operator << (int) const;                 // left shift
    /** See @ref bit_oper_ltlt "Bitwise Shift Left" */
    const IntS operator << (const IntS &) const;        // left shift
    /** See @ref bit_oper_gtgt "Bitwise Shift Right" */
    const IntS operator >> (int) const;                 // right shift
    /** See @ref bit_oper_gtgt "Bitwise Shift Right" */
    const IntS operator >> (const IntS &) const;        // right shift
    /** See @ref Type_Bitwise */
    const IntS operator & (int) const;                  // and
    /** See @ref bit_oper_amp "Bitwise AND" */
    const IntS operator & (const IntS &) const;         // and
    /** See @ref bit_oper_pipe "Bitwise OR" */
    const IntS operator | (int) const;            // or
    /** See @ref bit_oper_pipe "Bitwise OR" */
    const IntS operator | (const IntS &) const;         // or
    /** See @ref bit_oper_caret "Bitwise XOR" */
    const IntS operator ^ (int) const;            // exclusive or
    /** See @ref bit_oper_caret "Bitwise XOR" */
    const IntS operator ^ (const IntS &) const;         // exclusive or
    /** @} */
    // Conditional operators
    /** @defgroup Int_COND Conditional Operators & BIFs
    @{
    @ingroup IntSM
    */
    /** See @ref cond_oper_iseq "Conditional Operator ==" */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref cond_oper_noteq "Conditional Operator !=" */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref cond_oper_iseq "Conditional Operator ==" */
    bool operator == (int) const;                       // logical equal
    /** See @ref cond_oper_iseq "Conditional Operator ==" */
    bool operator == (const IntS &) const;              // logical equal
    /** See @ref cond_oper_noteq "Conditional Operator !=" */
    bool operator != (int) const;                       // logical not equal
    /** See @ref cond_oper_noteq "Conditional Operator !=" */
    bool operator != (const IntS &) const;              // logical not equal
    /** See @ref cond_oper_lt "Conditional Operator <" */
    bool operator < (int) const;                        // logical less than
    /** See @ref cond_oper_lt "Conditional Operator <" */
    bool operator < (const IntS &) const;               // logical less than
    /** See @ref cond_oper_lteq "Conditional Operator <=" */
    bool operator <= (int) const;                       // logical less than or equal
    /** See @ref cond_oper_lteq "Conditional Operator <=" */
    bool operator <= (const IntS &) const;              // logical less than or equal
    /** See @ref cond_oper_gt "Conditional Operator >" */
    bool operator > (int) const;                        // logical greater than
    /** See @ref cond_oper_gt "Conditional Operator >" */
    bool operator > (const IntS &) const;               // logical greater than
    /** See @ref cond_oper_gteq "Conditional Operator >=" */
    bool operator >= (int) const;                       // logical greater than or equal
    /** See @ref cond_oper_gteq "Conditional Operator >=" */
    bool operator >= (const IntS &) const;              // logical greater than or equal
    /** @} */
    // Assignment operators
    /** @defgroup Int_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup IntSM
    */
    /** See @ref Type_Assign */
    IntS &operator = (const MagicVar &);                // assign to UTL_VOID, etc.
    /** See @ref Type_Assign */
    IntS &operator = (int);                             // equal
    /** See @ref Type_Assign */
    IntS &operator = (const IntS &);                    // equal
    /** See @ref Type_Assign */
    IntS &operator = (const StringS &);
    /** See @ref Type_Assign */
    IntS &operator += (int);                            // plus equal
    /** See @ref Type_Assign */
    IntS &operator += (const IntS &);                   // plus equal
    /** See @ref Type_Assign */
    IntS &operator -= (int);                            // minus equal
    /** See @ref Type_Assign */
    IntS &operator -= (const IntS &);                   // minus equal
    /** See @ref Type_Assign */
    IntS &operator *= (int);                            // times equal
    /** See @ref Type_Assign */
    IntS &operator *= (const IntS &);                   // times equal
    /** See @ref Type_Assign */
    IntS &operator /= (int);                            // divide equal
    /** See @ref Type_Assign */
    IntS &operator /= (const IntS &);                   // divide equal
    /** See @ref Type_Assign */
    IntS &operator %= (int);                            // modulo equal
    /** See @ref Type_Assign */
    IntS &operator %= (const IntS &);                   // modulo equal
    /** See @ref Type_Assign */
    IntS &operator <<= (int);                           // left shift equal
    /** See @ref Type_Assign */
    IntS &operator <<= (const IntS &);                  // left shift equal
    /** See @ref Type_Assign */
    IntS &operator >>= (int);                           // right shift equal
    /** See @ref Type_Assign */
    IntS &operator >>= (const IntS &);                  // right shift equal
    /** See @ref Type_Assign */
    IntS &operator &= (int);                            // and equal
    /** See @ref Type_Assign */
    IntS &operator &= (const IntS &);                   // and equal
    /** See @ref Type_Assign */
    IntS &operator |= (int);                            // or equal
    /** See @ref Type_Assign */
    IntS &operator |= (const IntS &);                   // or equal
    /** See @ref Type_Assign */
    IntS &operator ^= (int);                            // exclusive or equal
    /** See @ref Type_Assign */
    IntS &operator ^= (const IntS &);                   // exclusive or equal
    /** @} */
    // Casting operators
    /** @defgroup Int_CAST Type Casting Operators & BIFs
    @{
    @ingroup IntSM
    */
    /** See @ref Type_Cast_Oper */
    operator int () const;                              // get an int back
    /** See @ref Type_Cast_Oper */
    operator const UnsignedS () const;                  // get an Unsigned back
    /** See @ref Type_Cast_Oper */
    operator const FloatS () const;                     // get a Float back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    /** @} */
    // Bitwise operators
    /** @defgroup Int_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup IntSM
    */
    // rotate number of bits left through wordsize bits
    /** See @ref Type_bitwise_rotate "Bitwise Rotate" */
    const IntS RotateLeft(int bits, unsigned wordsize) const;
    // rotate number of bits right through wordsize bits
    /** See @ref Type_bitwise_rotate "Bitwise Rotate" */
    const IntS RotateRight(int bits, unsigned wordsize) const;
    /** @} */
    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_SCALAR_S;
protected:
    explicit IntS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// IntM class

/** @brief Class for IntM */
class IntM : public BasicVar
{
public:
    // Administration
    /** @defgroup Int_CONSTRUCTORS Instantiation and Initialization
    @{
    @ingroup IntSM
    */
    /** See @ref Type_Constructors */
    IntM();
    /** See @ref Int_CONSTRUCTORS "Constructors" */
    IntM(int ival);                                     // initialization constructor
    /** See @ref Int_CONSTRUCTORS "Constructors" */
    explicit IntM(const MagicVar &);                             // initialize with UTL_VOID, etc.
    /** See @ref Int_CONSTRUCTORS "Constructors" */
    IntM(const IntS &);                                 // initialization constructor
    /** See @ref Int_CONSTRUCTORS "Constructors" */
    IntM(const IntM &);                                 // copy constructor
    /** See @ref Int_CONSTRUCTORS "Constructors" */
    explicit IntM(const StringS &);                     // Expr constructor
    /** See @ref Int_CONSTRUCTORS "Constructors" */
    ~IntM();                                            // destructor
    /** @} */

    /** @defgroup Int_UNARY Unary Operators
    @{
    @ingroup IntSM
    */
    // Special operators
    /** See @ref Site_Operators */
    IntSRef operator [] (SITE);                         // access to data on specified site
    /** See @ref Site_Operators */
    const IntS operator [] (SITE) const;                      // safe access version for reading
    // Unary operators
    /** See @ref Type_Operators "Unary Operators" */
    IntM &operator ++ ();                               // pre increment
    /** See @ref Type_Operators "Unary Operators" */
    IntM &operator -- ();                               // pre decrement
    /** See @ref Type_Operators "Unary Operators" */
    const IntM operator ~ () const;                     // binary compliment
    /** See @ref Type_Operators "Unary Operators" */
    const IntM operator - () const;                     // unary negate
    /** See @ref Type_Operators "Unary Operators" */
    const IntM operator + () const;                     // unary plus
    /** @} */
    // Arithmetic operators
    /** @defgroup Int_ARITH Arithmetic Operators
    @{
    @ingroup IntSM
    */
    /** See @ref math_oper_plus "Math Operators +" */
    const IntM operator + (int) const;                  // addition
    /** See @ref math_oper_plus "Math Operators +" */
    const IntM operator + (const IntS &) const;         // addition
    /** See @ref math_oper_plus "Math Operators +" */
    const IntM operator + (const IntM &) const;         // addition
    /** See @ref math_oper_minus "Math Operators -" */
    const IntM operator - (int) const;                  // subtraction
    /** See @ref math_oper_minus "Math Operators -" */
    const IntM operator - (const IntS &) const;         // subtraction
    /** See @ref math_oper_minus "Math Operators -" */
    const IntM operator - (const IntM &) const;         // subtraction
    /** See @ref math_oper_times "Math Operators *" */
    const IntM operator * (int) const;                  // multiplication
    /** See @ref math_oper_times "Math Operators *" */
    const IntM operator * (const IntS &) const;         // multiplication
    /** See @ref math_oper_times "Math Operators *" */
    const IntM operator * (const IntM &) const;         // multiplication
    /** See @ref math_oper_divide "Math Operators /" */
    const IntM operator / (int) const;                // division
    /** See @ref math_oper_divide "Math Operators /" */
    const IntM operator / (const IntS &) const;       // division
    /** See @ref math_oper_divide "Math Operators /" */
    const IntM operator / (const IntM &) const;       // division
    /** See @ref math_oper_modulo "Math Operators %" */
    const IntM operator % (int) const;                // modulo
    /** See @ref math_oper_modulo "Math Operators %" */
    const IntM operator % (const IntS &) const;       // modulo
    /** See @ref math_oper_modulo "Math Operators %" */
    const IntM operator % (const IntM &) const;         // modulo
    /** @} */
    // Bitwise operators
    /** @defgroup Int_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup IntSM
    */
    /** See @ref bit_oper_ltlt "Bitwise Shift Left" */
    const IntM operator << (int) const;                 // left shift
    /** See @ref bit_oper_ltlt "Bitwise Shift Left" */
    const IntM operator << (const IntS &) const;        // left shift
    /** See @ref bit_oper_ltlt "Bitwise Shift Left" */
    const IntM operator << (const IntM &) const;        // left shift
    /** See @ref bit_oper_gtgt "Bitwise Shift Right" */
    const IntM operator >> (int) const;                 // right shift
    /** See @ref bit_oper_gtgt "Bitwise Shift Right" */
    const IntM operator >> (const IntS &) const;        // right shift
    /** See @ref bit_oper_gtgt "Bitwise Shift Right" */
    const IntM operator >> (const IntM &) const;        // right shift
    /** See @ref bit_oper_amp "Bitwise AND" */
    const IntM operator & (int) const;                  // and
    /** See @ref bit_oper_amp "Bitwise AND" */
    const IntM operator & (const IntS &) const;         // and
    /** See @ref bit_oper_amp "Bitwise AND" */
    const IntM operator & (const IntM &) const;         // and
    /** See @ref bit_oper_pipe "Bitwise OR" */
    const IntM operator | (int) const;                  // or
    /** See @ref bit_oper_pipe "Bitwise OR" */
    const IntM operator | (const IntS &) const;         // or
    /** See @ref bit_oper_pipe "Bitwise OR" */
    const IntM operator | (const IntM &) const;         // or
    /** See @ref bit_oper_caret "Bitwise XOR" */
    const IntM operator ^ (int) const;                  // exclusive or
    /** See @ref bit_oper_caret "Bitwise XOR" */
    const IntM operator ^ (const IntS &) const;         // exclusive or
    /** See @ref bit_oper_caret "Bitwise XOR" */
    const IntM operator ^ (const IntM &) const;         // exclusive or
    /** @} */
    // Conditional operators
    /** @defgroup Int_COND Conditional Operators & BIFs
    @{
    @ingroup IntSM
    */
    /** See @ref cond_oper_iseq "Conditional Operator ==" */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref cond_oper_noteq "Conditional Operator !=" */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref cond_oper_iseq "Conditional Operator ==" */
    bool operator == (int) const;                       // logical equal
    /** See @ref cond_oper_iseq "Conditional Operator ==" */
    bool operator == (const IntS &) const;              // logical equal
    /** See @ref cond_oper_iseq "Conditional Operator ==" */
    bool operator == (const IntM &) const;              // logical equal
    /** See @ref cond_oper_noteq "Conditional Operator !=" */
    bool operator != (int) const;                       // logical not equal
    /** See @ref cond_oper_noteq "Conditional Operator !=" */
    bool operator != (const IntS &) const;              // logical not equal
    /** See @ref Type_Cond */
    bool operator != (const IntM &) const;              // logical not equal
    /** See @ref cond_oper_lt "Conditional Operator <" */
    bool operator < (int) const;                        // logical less than
    /** See @ref cond_oper_lt "Conditional Operator <" */
    bool operator < (const IntS &) const;               // logical less than
    /** See @ref cond_oper_lt "Conditional Operator <" */
    bool operator < (const IntM &) const;               // logical less than
    /** See @ref cond_oper_lteq "Conditional Operator <=" */
    bool operator <= (int) const;                       // logical less than or equal
    /** See @ref cond_oper_lteq "Conditional Operator <=" */
    bool operator <= (const IntS &) const;              // logical less than or equal
    /** See @ref cond_oper_lteq "Conditional Operator <=" */
    bool operator <= (const IntM &) const;              // logical less than or equal
    /** See @ref cond_oper_gt "Conditional Operator >" */
    bool operator > (int) const;                        // logical greater than
    /** See @ref cond_oper_gt "Conditional Operator >" */
    bool operator > (const IntS &) const;               // logical greater than
    /** See @ref cond_oper_gt "Conditional Operator >" */
    bool operator > (const IntM &) const;               // logical greater than
    /** See @ref cond_oper_gteq "Conditional Operator >=" */
    bool operator >= (int) const;                       // logical greater than or equal
    /** See @ref cond_oper_gteq "Conditional Operator >=" */
    bool operator >= (const IntS &) const;              // logical greater than or equal
    /** See @ref cond_oper_gteq "Conditional Operator >=" */
    bool operator >= (const IntM &) const;              // logical greater than or equal
    /** @} */
    // Assignment operators
    /** @defgroup Int_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup IntSM
    */
    /** See @ref Type_Assign */
    IntM &operator = (const MagicVar &);                // assign to UTL_VOID, etc.
    /** See @ref Type_Assign */
    IntM &operator = (int);                             // equal
    /** See @ref Type_Assign */
    IntM &operator = (const IntS &);                    // equal
    /** See @ref Type_Assign */
    IntM &operator = (const IntM &);                    // equal
    /** See @ref Type_Assign */
    IntM &operator = (const StringS &);
    /** See @ref Type_Assign */
    IntM &operator += (int);                            // plus equal
    /** See @ref Type_Assign */
    IntM &operator += (const IntS &);                   // plus equal
    /** See @ref Type_Assign */
    IntM &operator += (const IntM &);                   // plus equal
    /** See @ref Type_Assign */
    IntM &operator -= (int);                            // minus equal
    /** See @ref Type_Assign */
    IntM &operator -= (const IntS &);                   // minus equal
    /** See @ref Type_Assign */
    IntM &operator -= (const IntM &);                   // minus equal
    /** See @ref Type_Assign */
    IntM &operator *= (int);                            // times equal
    /** See @ref Type_Assign */
    IntM &operator *= (const IntS &);                   // times equal
    /** See @ref Type_Assign */
    IntM &operator *= (const IntM &);                   // times equal
    /** See @ref Type_Assign */
    IntM &operator /= (int);                            // divide equal
    /** See @ref Type_Assign */
    IntM &operator /= (const IntS &);                   // divide equal
    /** See @ref Type_Assign */
    IntM &operator /= (const IntM &);                   // divide equal
    /** See @ref Type_Assign */
    IntM &operator %= (int);                            // modulo equal
    /** See @ref Type_Assign */
    IntM &operator %= (const IntS &);                   // modulo equal
    /** See @ref Type_Assign */
    IntM &operator %= (const IntM &);                   // modulo equal
    /** See @ref Type_Assign */
    IntM &operator <<= (int);                           // left shift equal
    /** See @ref Type_Assign */
    IntM &operator <<= (const IntS &);                  // left shift equal
    /** See @ref Type_Assign */
    IntM &operator <<= (const IntM &);                  // left shift equal
    /** See @ref Type_Assign */
    IntM &operator >>= (int);                           // right shift equal
    /** See @ref Type_Assign */
    IntM &operator >>= (const IntS &);                  // right shift equal
    /** See @ref Type_Assign */
    IntM &operator >>= (const IntM &);                  // right shift equal
    /** See @ref Type_Assign */
    IntM &operator &= (int);                            // and equal
    /** See @ref Type_Assign */
    IntM &operator &= (const IntS &);                   // and equal
    /** See @ref Type_Assign */
    IntM &operator &= (const IntM &);                   // and equal
    /** See @ref Type_Assign */
    IntM &operator |= (int);                            // or equal
    /** See @ref Type_Assign */
    IntM &operator |= (const IntS &);                   // or equal
    /** See @ref Type_Assign */
    IntM &operator |= (const IntM &);                   // or equal
    /** See @ref Type_Assign */
    IntM &operator ^= (int);                            // exclusive or equal
    /** See @ref Type_Assign */
    IntM &operator ^= (const IntS &);                   // exclusive or equal
    /** See @ref Type_Assign */
    IntM &operator ^= (const IntM &);                   // exclusive or equal
    /** @} */
    // Casting operators
    /** @defgroup Int_CAST Type Casting Operators & BIFs
    @{
    @ingroup IntSM
    */
    /** See @ref Type_Cast_Oper */
    operator const UnsignedM () const;                  // get an Unsigned back
    /** See @ref Type_Cast_Oper */
    operator const FloatM () const;                     // get a Float back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    /** @} */
    /** @defgroup Int_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup IntSM
    */
    // rotate number of bits left through wordsize bits
    /** See @ref Type_bitwise_rotate "Bitwise Rotate" */
    const IntM RotateLeft(int bits, unsigned wordsize) const;
    // rotate number of bits right through wordsize bits
    /** See @ref Type_bitwise_rotate "Bitwise Rotate" */
    const IntM RotateRight(int bits, unsigned wordsize) const;
    /** @} */
    // Conditional operators
    /** @defgroup Int_COND Conditional Operators & BIFs
    @{
    @ingroup IntSM
    */
    // returns true if value in any site is equal to same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntM &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare "All-Site Comparison Methods" */
    bool AllNotEqual(const IntM &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    /** See @ref Type_Site_Compare "All-Site Comparison Methods" */
    bool AnyLess(const IntM &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare "All-Site Comparison Methods" */
    bool AnyLessOrEqual(const IntM &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare "All-Site Comparison Methods" */
    bool AnyGreater(const IntM &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare "All-Site Comparison Methods" */
    bool AnyGreaterOrEqual(const IntM &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Equal(const IntM &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    /** See @ref Type_PerSite_Compare "Per-Site Comparison Methods" */
    const BoolM NotEqual(const IntM &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    /** See @ref Type_PerSite_Compare "Per-Site Comparison Methods" */
    const BoolM Less(const IntM &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    /** See @ref Type_PerSite_Compare "Per-Site Comparison Methods" */
    const BoolM LessOrEqual(const IntM &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    /** See @ref Type_PerSite_Compare "Per-Site Comparison Methods" */
    const BoolM Greater(const IntM &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    /** See @ref Type_PerSite_Compare "Per-Site Comparison Methods" */
    const BoolM GreaterOrEqual(const IntM &) const;
    /** @} */

    /** @defgroup Int_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup IntSM
    */
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const IntM &);
    /** @} */
    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_SCALAR_M;
protected:
    explicit IntM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} end IntSM */

/** @defgroup Int_Arrays Integer Arrays and Lists
@{
@ingroup Int
*/

// ***************************************************************************** 
// RWIntS1DIter class - Read / Write data iterator class for IntS1D class.

class IntS1D;                                           // forward reference

/** @defgroup IntS1D Site-Less (single-valued) 1-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for IntS1D */
class RWIntS1DIter : public RWIterBase<int>
{
public:
    /** See @ref Type_Iter_Const */
    RWIntS1DIter() : RWIterBase<int>() {}
    /** See @ref Type_Iter_Const */
    RWIntS1DIter(const RWIntS1DIter & ot) : RWIterBase<int>(ot) {}
    // Assignment operators
    /** @cond OMIT */
    SV_ITER_INHERIT_ASSIGN(RWIntS1DIter, RWIterBase<int>);
    /** @endcond */
    /** See @ref Type_Iter_Const */
    RWIntS1DIter &operator = (IntS1D &);                // iterator for read / write
};

// ***************************************************************************** 
// RIntS1DIter class - Read only data iterator class for IntS1D class.

/** @brief Read-only iterator for IntS1D */
class RIntS1DIter : public RIterBase<int>
{
public:
    /** See @ref Type_Iter_Const */
    RIntS1DIter() : RIterBase<int>() {}
    /** See @ref Type_Iter_Const */
    RIntS1DIter(const RIntS1DIter & ot) : RIterBase<int>(ot) {}
    /** See @ref Type_Iter_Const */
    RIntS1DIter(const RWIntS1DIter & ot) : RIterBase<int>(ot) {}
    // Assignment operators
    /** @cond OMIT */
    SV_ITER_INHERIT_ASSIGN(RIntS1DIter, RIterBase<int>);
    /** @endcond */
    /** See @ref Type_Iter_Const */
    RIntS1DIter &operator = (const IntS1D &);           // iterator for read
};

// ***************************************************************************** 
// IntS1D class

/** @brief Class for IntS 1D array */
class IntS1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit IntS1D(int size = 0);                      // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit IntS1D(int size, int ival);                // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit IntS1D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    IntS1D(const IntS1D &);                             // copy constructor
    /** See @ref Type_Array_Const */
    explicit IntS1D(const StringS &);                   // Expr constructor
    template<size_t DIM>
    IntS1D(const int (&arr)[DIM]);                      // Static C array constructor
    /** See @ref Type_Array_Const */
    ~IntS1D();                                          // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    int &operator [] (int);                             // read or write a location
    /** See @ref Type_Array_Oper */
    int operator [] (int) const;                  // read a location
    // Unary operators
    /** See @ref Type_Array_Unary */
    IntS1D &operator ++ ();                             // pre increment
    /** See @ref Type_Array_Unary */
    IntS1D &operator -- ();                             // pre decrement
    /** See @ref Type_Array_Unary */
    const IntS1D operator ~ () const;                   // binary compliment
    /** See @ref Type_Array_Unary */
    const IntS1D operator - () const;                   // unary negate
    /** See @ref Type_Array_Unary */
    const IntS1D operator + () const;                   // unary plus
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const IntS1D operator + (int) const;                // addition
    /** See @ref Type_Array_Math */
    const IntS1D operator + (const IntS1D &) const;     // addition
    /** See @ref Type_Array_Math */
    const IntS1D operator - (int) const;                // subtraction
    /** See @ref Type_Array_Math */
    const IntS1D operator - (const IntS1D &) const;     // subtraction
    /** See @ref Type_Array_Math */
    const IntS1D operator * (int) const;                // multiplication
    /** See @ref Type_Array_Math */
    const IntS1D operator * (const IntS1D &) const;     // multiplication
    /** See @ref Type_Array_Math */
    const IntS1D operator / (int) const;                // division
    /** See @ref Type_Array_Math */
    const IntS1D operator / (const IntS1D &) const;     // division
    /** See @ref Type_Array_Math */
    const IntS1D operator % (int) const;                // modulo
    /** See @ref Type_Array_Math */
    const IntS1D operator % (const IntS1D &) const;     // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const IntS1D operator << (int) const;               // left shift
    /** See @ref Type_Array_Bitwise */
    const IntS1D operator << (const IntS1D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const IntS1D operator >> (int) const;               // right shift
    /** See @ref Type_Array_Bitwise */
    const IntS1D operator >> (const IntS1D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const IntS1D operator & (int) const;                // and
    /** See @ref Type_Array_Bitwise */
    const IntS1D operator & (const IntS1D &) const;     // and
    /** See @ref Type_Array_Bitwise */
    const IntS1D operator | (int) const;                // or
    /** See @ref Type_Array_Bitwise */
    const IntS1D operator | (const IntS1D &) const;     // or
    /** See @ref Type_Array_Bitwise */
    const IntS1D operator ^ (int) const;                // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntS1D operator ^ (const IntS1D &) const;     // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (int) const;                       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntS1D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (int) const;                       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntS1D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (int) const;                        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntS1D &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (int) const;                       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntS1D &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (int) const;                        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntS1D &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (int) const;                       // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntS1D &) const;            // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    IntS1D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    IntS1D &operator = (int);                           // equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator = (const IntS1D &);                // equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator = (const StringS &);
    template<size_t DIM>
    IntS1D &operator = (const int (&arr)[DIM]);         // Static C array constructor
    /** See @ref Type_Array_Assign */
    IntS1D &operator += (int);                          // plus equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator += (const IntS1D &);               // plus equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator -= (int);                          // minus equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator -= (const IntS1D &);               // minus equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator *= (int);                          // times equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator *= (const IntS1D &);               // times equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator /= (int);                          // divide equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator /= (const IntS1D &);               // divide equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator %= (int);                          // modulo equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator %= (const IntS1D &);               // modulo equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator <<= (int);                         // left shift equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator <<= (const IntS1D &);              // left shift equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator >>= (int);                         // right shift equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator >>= (const IntS1D &);              // right shift equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator &= (int);                          // and equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator &= (const IntS1D &);               // and equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator |= (int);                          // or equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator |= (const IntS1D &);               // or equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator ^= (int);                          // exclusive or equal
    /** See @ref Type_Array_Assign */
    IntS1D &operator ^= (const IntS1D &);               // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const UnsignedS1D () const;                // get an Unsigned array back
    /** See @ref Type_Array_Cast */
    operator const FloatS1D () const;                   // get a Float array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    IntS1D Slice(int start, int end) const;             // readable version
    /** See @ref Type_Array_Slice */
    IntS1DRef Slice(int start, int end);                // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWIntS1DIter Begin();                         // read / write version
    /** See @ref Type_Iter_Traversal */
    const RIntS1DIter Begin() const;                    // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWIntS1DIter RBegin();                        // read / write version
    /** See @ref Type_Iter_Traversal */
    const RIntS1DIter RBegin() const;                   // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntS1D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntS1D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntS1D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntS1D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntS1D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Equal(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Equal(const IntS1D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D NotEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D NotEqual(const IntS1D &) const;
    // returns array of bool representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Less(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Less(const IntS1D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D LessOrEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D LessOrEqual(const IntS1D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Greater(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Greater(const IntS1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D GreaterOrEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D GreaterOrEqual(const IntS1D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    /** See @ref Type_Array_GetPointers */
    void GetPointers(int *& start, int *& end);
    /** See @ref Type_Array_GetPointers */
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
/** @} */

// ***************************************************************************** 
// IntM1D class

/** @defgroup IntM1D Multisite 1-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Class for IntM 1D array */
class IntM1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit IntM1D(int size = 0);                      // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit IntM1D(int size, int ival);                // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit IntM1D(int size, const IntM &);            // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    IntM1D(const IntS1D &);                             // initialization constructor from S1D
    /** See @ref Type_Array_Const */
    explicit IntM1D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    IntM1D(const IntM1D &);                             // copy constructor
    template<size_t DIM>
    IntM1D(const int (&arr)[DIM]);                      // Static C array constructor
    /** See @ref Type_Array_Const */
    ~IntM1D();                                          // destructor
    /** See @ref Type_Array_Const */
    explicit IntM1D(const StringS &);                   // Expr constructor

    // Special operators
    /** See @ref Type_Array_Oper */
    const IntM operator [] (int) const;                       // read a location
    /** See @ref Type_Array_Oper */
    IntS1DRef operator [] (SITE);                      // access to data on specified site
    /** See @ref Type_Array_Oper */
    const IntS1D operator [] (SITE) const;                    // safe access version for reading

    // Unary operators
    /** See @ref Type_Array_Unary */
    IntM1D &operator ++ ();                             // pre increment
    /** See @ref Type_Array_Unary */
    IntM1D &operator -- ();                             // pre decrement
    /** See @ref Type_Array_Unary */
    const IntM1D operator ~ () const;                   // binary compliment
    /** See @ref Type_Array_Unary */
    const IntM1D operator - () const;                   // unary negate
    /** See @ref Type_Array_Unary */
    const IntM1D operator + () const;                   // unary plus
    // Arithmitic operators
    /** See @ref Type_Array_Math */
    const IntM1D operator + (int) const;                // addition
    /** See @ref Type_Array_Math */
    const IntM1D operator + (const IntM &) const;       // addition
    /** See @ref Type_Array_Math */
    const IntM1D operator + (const IntS1D &) const;     // addition
    /** See @ref Type_Array_Math */
    const IntM1D operator + (const IntM1D &) const;     // addition
    /** See @ref Type_Array_Math */
    const IntM1D operator - (int) const;                // subtraction
    /** See @ref Type_Array_Math */
    const IntM1D operator - (const IntM &) const;       // subtraction
    /** See @ref Type_Array_Math */
    const IntM1D operator - (const IntS1D &) const;     // subtraction
    /** See @ref Type_Array_Math */
    const IntM1D operator - (const IntM1D &) const;     // subtraction
    /** See @ref Type_Array_Math */
    const IntM1D operator * (int) const;                // multiplication
    /** See @ref Type_Array_Math */
    const IntM1D operator * (const IntM &) const;       // multiplication
    /** See @ref Type_Array_Math */
    const IntM1D operator * (const IntS1D &) const;     // multiplication
    /** See @ref Type_Array_Math */
    const IntM1D operator * (const IntM1D &) const;     // multiplication
    /** See @ref Type_Array_Math */
    const IntM1D operator / (int) const;                // division
    /** See @ref Type_Array_Math */
    const IntM1D operator / (const IntM &) const;       // division
    /** See @ref Type_Array_Math */
    const IntM1D operator / (const IntS1D &) const;     // division
    /** See @ref Type_Array_Math */
    const IntM1D operator / (const IntM1D &) const;     // division
    /** See @ref Type_Array_Math */
    const IntM1D operator % (int) const;                // modulo
    /** See @ref Type_Array_Math */
    const IntM1D operator % (const IntM &) const;       // modulo
    /** See @ref Type_Array_Math */
    const IntM1D operator % (const IntS1D &) const;     // modulo
    /** See @ref Type_Array_Math */
    const IntM1D operator % (const IntM1D &) const;     // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator << (int) const;               // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator << (const IntM &) const;      // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator << (const IntS1D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator << (const IntM1D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator >> (int) const;               // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator >> (const IntM &) const;      // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator >> (const IntS1D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator >> (const IntM1D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator & (int) const;                // and
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator & (const IntM &) const;       // and
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator & (const IntS1D &) const;     // and
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator & (const IntM1D &) const;     // and
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator | (int) const;                // or
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator | (const IntM &) const;       // or
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator | (const IntS1D &) const;     // or
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator | (const IntM1D &) const;     // or
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator ^ (int) const;                // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator ^ (const IntM &) const;       // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator ^ (const IntS1D &) const;     // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntM1D operator ^ (const IntM1D &) const;     // exclusive or
    /** See @ref Type_Array_Bitwise */
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (int) const;                       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntM &) const;              // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntS1D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntM1D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (int) const;                       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntM &) const;              // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntS1D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntM1D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (int) const;                        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntM &) const;               // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntS1D &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntM1D &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (int) const;                       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntM &) const;              // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntS1D &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntM1D &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (int) const;                        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntM &) const;               // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntS1D &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntM1D &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (int) const;                       // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntM &) const;              // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntS1D &) const;            // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntM1D &) const;            // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    IntM1D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    IntM1D &operator = (int);                           // equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator = (const IntM &);                  // equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator = (const IntS1D &);                // equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator = (const IntM1D &);                // equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator = (const StringS &);
    template<size_t DIM>
    IntM1D &operator = (const int (&arr)[DIM]);         // Static C array constructor
    /** See @ref Type_Array_Assign */
    IntM1D &operator += (int);                          // plus equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator += (const IntM &);                 // plus equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator += (const IntS1D &);               // plus equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator += (const IntM1D &);               // plus equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator -= (int);                          // minus equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator -= (const IntM &);                 // minus equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator -= (const IntS1D &);               // minus equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator -= (const IntM1D &);               // minus equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator *= (int);                          // times equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator *= (const IntM &);                 // times equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator *= (const IntS1D &);               // times equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator *= (const IntM1D &);               // times equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator /= (int);                          // divide equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator /= (const IntM &);                 // divide equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator /= (const IntS1D &);               // divide equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator /= (const IntM1D &);               // divide equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator %= (int);                          // modulo equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator %= (const IntM &);                 // modulo equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator %= (const IntS1D &);               // modulo equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator %= (const IntM1D &);               // modulo equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator <<= (int);                         // left shift equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator <<= (const IntM &);                // left shift equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator <<= (const IntS1D &);              // left shift equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator <<= (const IntM1D &);              // left shift equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator >>= (int);                         // right shift equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator >>= (const IntM &);                // right shift equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator >>= (const IntS1D &);              // right shift equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator >>= (const IntM1D &);              // right shift equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator &= (int);                          // and equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator &= (const IntM &);                 // and equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator &= (const IntS1D &);               // and equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator &= (const IntM1D &);               // and equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator |= (int);                          // or equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator |= (const IntM &);                 // or equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator |= (const IntS1D &);               // or equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator |= (const IntM1D &);               // or equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator ^= (int);                          // exclusive or equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator ^= (const IntM &);                 // exclusive or equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator ^= (const IntS1D &);               // exclusive or equal
    /** See @ref Type_Array_Assign */
    IntM1D &operator ^= (const IntM1D &);               // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const UnsignedM1D () const;                // get an Unsigned back
    /** See @ref Type_Array_Cast */
    operator const FloatM1D () const;                   // get a Float back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    IntM1D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    IntM1D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    IntM1DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    IntM1DRef Slice(const IntM & start, const IntM & end);
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const int val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index, const IntM &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntM1D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntM1D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntM1D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntM1D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntM1D &) const;

    // returns array of bool representing the test 
    // for equal
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(const IntS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(const IntM1D &) const;
    // returns array of bool representing the test 
    // for not equal
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(const IntS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(const IntM1D &) const;
    // returns array of bool representing the test 
    // for less than
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(const IntS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(const IntM1D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(const IntS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(const IntM1D &) const;
    // returns array of bool representing the test 
    // for greater than
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(const IntS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(const IntM1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(const IntS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(const IntM1D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const IntM1D &);

    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_ARRAY_M1D;
protected:
    void CResize(size_t, const int *);
    explicit IntM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// RWIntS2DIter class - Read / Write data iterator class for IntS2D class.

class IntS2D;                                           // forward reference

/** @defgroup IntS2D Site-Less (single-valued) 2-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for IntS2D */
class RWIntS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWIntS2DIter();
    /** See @ref Type_Iter_Const */
    RWIntS2DIter(const RWIntS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWIntS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWIntS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWIntS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWIntS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWIntS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWIntS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWIntS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWIntS2DIter &operator = (const RWIntS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWIntS2DIter &operator = (IntS2D &);                // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntS1DRef operator * ();                              // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntS1D &operator * () const;                  // access for read only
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
// RIntS2DIter class - Read only data iterator class for IntS2D class.

/** @brief Read-only iterator for IntS2D */
class RIntS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RIntS2DIter();
    /** See @ref Type_Iter_Const */
    RIntS2DIter(const RIntS2DIter &);
    /** See @ref Type_Iter_Const */
    RIntS2DIter(const RWIntS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RIntS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RIntS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RIntS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RIntS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RIntS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RIntS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RIntS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RIntS2DIter &operator = (const RIntS2DIter &);      // copy another iterator
    /** See @ref Type_Iter_Const */
    RIntS2DIter &operator = (const RWIntS2DIter &);     // copy RW iterator
    /** See @ref Type_Iter_Const */
    RIntS2DIter &operator = (const IntS2D &);           // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntS1D &operator * () const;                  // access for read only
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
// IntS2D class

/** @brief Class for IntS 2D array */
class IntS2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit IntS2D(int dim2 = 0, int dim1 = 0);        // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit IntS2D(int dim2, int dim1, int val);       // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit IntS2D(const StringS &);                   // Expr constructor
    /** See @ref Type_Array_Const */
    explicit IntS2D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    IntS2D(const IntS2D &);                             // copy constructor
    template<size_t DIM1,size_t DIM2>
    IntS2D(const int (&arr)[DIM1][DIM2]);               // Static C array constructor
    /** See @ref Type_Array_Const */
    ~IntS2D();                                          // destructor
    // Special operators
    IntS1DRef operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const IntS1D operator [] (int) const;                     // read a location
    // Unary operators
    /** See @ref Type_Array_Unary */
    IntS2D &operator ++ ();                             // pre increment
    /** See @ref Type_Array_Unary */
    IntS2D &operator -- ();                             // pre decrement
    /** See @ref Type_Array_Unary */
    const IntS2D operator ~ () const;                   // binary compliment
    /** See @ref Type_Array_Unary */
    const IntS2D operator - () const;                   // unary negate
    /** See @ref Type_Array_Unary */
    const IntS2D operator + () const;                   // unary plus
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const IntS2D operator + (int) const;                // addition
    /** See @ref Type_Array_Math */
    const IntS2D operator + (const IntS2D &) const;     // addition
    /** See @ref Type_Array_Math */
    const IntS2D operator - (int) const;                // subtraction
    /** See @ref Type_Array_Math */
    const IntS2D operator - (const IntS2D &) const;     // subtraction
    /** See @ref Type_Array_Math */
    const IntS2D operator * (int) const;                // multiplication
    /** See @ref Type_Array_Math */
    const IntS2D operator * (const IntS2D &) const;     // multiplication
    /** See @ref Type_Array_Math */
    const IntS2D operator / (int) const;                // division
    /** See @ref Type_Array_Math */
    const IntS2D operator / (const IntS2D &) const;     // division
    /** See @ref Type_Array_Math */
    const IntS2D operator % (int) const;                // modulo
    /** See @ref Type_Array_Math */
    const IntS2D operator % (const IntS2D &) const;     // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const IntS2D operator << (int) const;               // left shift
    /** See @ref Type_Array_Bitwise */
    const IntS2D operator << (const IntS2D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const IntS2D operator >> (int) const;               // right shift
    /** See @ref Type_Array_Bitwise */
    const IntS2D operator >> (const IntS2D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const IntS2D operator & (int) const;                // and
    /** See @ref Type_Array_Bitwise */
    const IntS2D operator & (const IntS2D &) const;     // and
    /** See @ref Type_Array_Bitwise */
    const IntS2D operator | (int) const;                // or
    /** See @ref Type_Array_Bitwise */
    const IntS2D operator | (const IntS2D &) const;     // or
    /** See @ref Type_Array_Bitwise */
    const IntS2D operator ^ (int) const;                // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntS2D operator ^ (const IntS2D &) const;     // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (int) const;                       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntS2D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (int) const;                       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntS2D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (int) const;                        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntS2D &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (int) const;                       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntS2D &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (int) const;                        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntS2D &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (int) const;                       // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntS2D &) const;            // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    IntS2D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    IntS2D &operator = (int);                           // equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator = (const IntS2D &);                // equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    /** See @ref Type_Array_Assign */
    IntS2D &operator = (const int (&arr)[DIM1][DIM2]);  // Static C array constructor
    /** See @ref Type_Array_Assign */
    IntS2D &operator += (int);                          // plus equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator += (const IntS2D &);               // plus equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator -= (int);                          // minus equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator -= (const IntS2D &);               // minus equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator *= (int);                          // times equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator *= (const IntS2D &);               // times equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator /= (int);                          // divide equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator /= (const IntS2D &);               // divide equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator %= (int);                          // modulo equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator %= (const IntS2D &);               // modulo equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator <<= (int);                         // left shift equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator <<= (const IntS2D &);              // left shift equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator >>= (int);                         // right shift equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator >>= (const IntS2D &);              // right shift equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator &= (int);                          // and equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator &= (const IntS2D &);               // and equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator |= (int);                          // or equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator |= (const IntS2D &);               // or equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator ^= (int);                          // exclusive or equal
    /** See @ref Type_Array_Assign */
    IntS2D &operator ^= (const IntS2D &);               // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const UnsignedS2D() const;                 // get an Unsigned array back
    /** See @ref Type_Array_Cast */
    operator const FloatS2D() const;                    // get a Float array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    IntS2D Slice(int start, int end) const;             // readable version
    /** See @ref Type_Array_Slice */
    IntS2DRef Slice(int start, int end);                // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWIntS2DIter Begin();                         // read / write version
    /** See @ref Type_Iter_Traversal */
    const RIntS2DIter Begin() const;                    // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWIntS2DIter RBegin();                        // read / write version
    /** See @ref Type_Iter_Traversal */
    const RIntS2DIter RBegin() const;                   // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntS2D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntS2D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntS2D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntS2D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntS2D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Equal(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Equal(const IntS2D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D NotEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D NotEqual(const IntS2D &) const;
    // returns array of bool representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Less(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Less(const IntS2D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D LessOrEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D LessOrEqual(const IntS2D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Greater(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Greater(const IntS2D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D GreaterOrEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D GreaterOrEqual(const IntS2D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    /** See @ref Type_Array_GetPointers */
    void GetPointers(int *& start, int *& end);
    /** See @ref Type_Array_GetPointers */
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
/** @} */

// ***************************************************************************** 
// IntM2D class

/** @defgroup IntM2D Multisite 2-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Class for IntM 2D array */
class IntM2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit IntM2D(int dim2 = 0, int dim1 = 0);        // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit IntM2D(int dim2, int dim1, int ival);      // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit IntM2D(int dim2, int dim1, const IntM &);  // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit IntM2D(const StringS &);                   // Expr constructor
    /** See @ref Type_Array_Const */
    IntM2D(const IntS2D &);                             // initialization constructor from S2D
    /** See @ref Type_Array_Const */
    explicit IntM2D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    IntM2D(const IntM2D &);                             // copy constructor
    /** See @ref Type_Array_Const */
    IntM2D(const IntM1D &);                             // construct from M1D
    /** See @ref Type_Array_Const */
    template<size_t DIM1,size_t DIM2>
    IntM2D(const int (&arr)[DIM1][DIM2]);               // Static C array constructor
    /** See @ref Type_Array_Const */
    ~IntM2D();                                          // destructor

    // Special operators
//    IntM1D &operator [] (int);            // read/write a location
    /** See @ref Type_Array_Oper */
    const IntM1D operator [] (int) const;                     // read a location
    /** See @ref Type_Array_Oper */
    IntS2DRef operator [] (SITE);                       // access to data on specified site
    /** See @ref Type_Array_Oper */
    const IntS2D operator [] (SITE) const;                    // safe access version for reading

    // Unary operators
    /** See @ref Type_Array_Unary */
    IntM2D &operator ++ ();                             // pre increment
    /** See @ref Type_Array_Unary */
    IntM2D &operator -- ();                             // pre decrement
    /** See @ref Type_Array_Unary */
    const IntM2D operator ~ () const;                   // binary compliment
    /** See @ref Type_Array_Unary */
    const IntM2D operator - () const;                   // unary negate
    /** See @ref Type_Array_Unary */
    const IntM2D operator + () const;                   // unary plus
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const IntM2D operator + (int) const;                // addition
    /** See @ref Type_Array_Math */
    const IntM2D operator + (const IntM &) const;       // addition
    /** See @ref Type_Array_Math */
    const IntM2D operator + (const IntS2D &) const;     // addition
    /** See @ref Type_Array_Math */
    const IntM2D operator + (const IntM2D &) const;     // addition
    /** See @ref Type_Array_Math */
    const IntM2D operator - (int) const;                // subtraction
    /** See @ref Type_Array_Math */
    const IntM2D operator - (const IntM &) const;       // subtraction
    /** See @ref Type_Array_Math */
    const IntM2D operator - (const IntS2D &) const;     // subtraction
    /** See @ref Type_Array_Math */
    const IntM2D operator - (const IntM2D &) const;     // subtraction
    /** See @ref Type_Array_Math */
    const IntM2D operator * (int) const;                // multiplication
    /** See @ref Type_Array_Math */
    const IntM2D operator * (const IntM &) const;       // multiplication
    /** See @ref Type_Array_Math */
    const IntM2D operator * (const IntS2D &) const;     // multiplication
    /** See @ref Type_Array_Math */
    const IntM2D operator * (const IntM2D &) const;     // multiplication
    /** See @ref Type_Array_Math */
    const IntM2D operator / (int) const;                // division
    /** See @ref Type_Array_Math */
    const IntM2D operator / (const IntM &) const;       // division
    /** See @ref Type_Array_Math */
    const IntM2D operator / (const IntS2D &) const;     // division
    /** See @ref Type_Array_Math */
    const IntM2D operator / (const IntM2D &) const;     // division
    /** See @ref Type_Array_Math */
    const IntM2D operator % (int) const;                // modulo
    /** See @ref Type_Array_Math */
    const IntM2D operator % (const IntM &) const;       // modulo
    /** See @ref Type_Array_Math */
    const IntM2D operator % (const IntS2D &) const;     // modulo
    /** See @ref Type_Array_Math */
    const IntM2D operator % (const IntM2D &) const;     // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator << (int) const;               // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator << (const IntM &) const;      // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator << (const IntS2D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator << (const IntM2D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator >> (int) const;               // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator >> (const IntM &) const;      // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator >> (const IntS2D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator >> (const IntM2D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator & (int) const;                // and
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator & (const IntM &) const;       // and
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator & (const IntS2D &) const;     // and
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator & (const IntM2D &) const;     // and
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator | (int) const;                // or
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator | (const IntM &) const;       // or
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator | (const IntS2D &) const;     // or
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator | (const IntM2D &) const;     // or
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator ^ (int) const;                // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator ^ (const IntM &) const;       // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator ^ (const IntS2D &) const;     // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntM2D operator ^ (const IntM2D &) const;     // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (int) const;                       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntM &) const;              // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntS2D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntM2D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (int) const;                       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntM &) const;              // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntS2D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntM2D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (int) const;                        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntM &) const;               // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntS2D &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntM2D &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (int) const;                       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntM &) const;              // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntS2D &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntM2D &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (int) const;                        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntM &) const;               // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntS2D &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntM2D &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (int) const;                       // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntM &) const;              // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntS2D &) const;            // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntM2D &) const;            // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    IntM2D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    IntM2D &operator = (int);                           // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator = (const IntM &);                  // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator = (const IntS2D &);                // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator = (const IntM2D &);                // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator = (const IntM1D &);                // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    IntM2D &operator = (const int (&arr)[DIM1][DIM2]);  // Static C array constructor
    /** See @ref Type_Array_Assign */
    IntM2D &operator += (int);                          // plus equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator += (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator += (const IntS2D &);               // plus equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator += (const IntM2D &);               // plus equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator -= (int);                          // minus equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator -= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator -= (const IntS2D &);               // minus equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator -= (const IntM2D &);               // minus equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator *= (int);                          // times equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator *= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator *= (const IntS2D &);               // times equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator *= (const IntM2D &);               // times equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator /= (int);                          // divide equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator /= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator /= (const IntS2D &);               // divide equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator /= (const IntM2D &);               // divide equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator %= (int);                          // modulo equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator %= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator %= (const IntS2D &);               // modulo equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator %= (const IntM2D &);               // modulo equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator <<= (int);                         // left shift equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator <<= (const IntM &);                // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator <<= (const IntS2D &);              // left shift equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator <<= (const IntM2D &);              // left shift equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator >>= (int);                         // right shift equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator >>= (const IntM &);                // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator >>= (const IntS2D &);              // right shift equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator >>= (const IntM2D &);              // right shift equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator &= (int);                          // and equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator &= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator &= (const IntS2D &);               // and equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator &= (const IntM2D &);               // and equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator |= (int);                          // or equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator |= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator |= (const IntS2D &);               // or equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator |= (const IntM2D &);               // or equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator ^= (int);                          // exclusive or equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator ^= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator ^= (const IntS2D &);               // exclusive or equal
    /** See @ref Type_Array_Assign */
    IntM2D &operator ^= (const IntM2D &);               // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const UnsignedM2D () const;                // get an Unsigned back
    /** See @ref Type_Array_Cast */
    operator const FloatM2D () const;                   // get a Float back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    IntM2D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    IntM2D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    IntM2DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    IntM2DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, int val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const IntM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, const IntM1D &val);
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, int index1, const IntM &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntM2D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntM2D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntM2D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntM2D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntM2D &) const;

    // returns array of bool representing the test 
    // for equal
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(const IntS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(const IntM2D &) const;
    // returns array of bool representing the test 
    // for not equal
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(const IntS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(const IntM2D &) const;
    // returns array of bool representing the test 
    // for less than
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(const IntS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(const IntM2D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(const IntS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(const IntM2D &) const;
    // returns array of bool representing the test 
    // for greater than
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(const IntS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(const IntM2D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(const IntS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(const IntM2D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const IntM2D &);

    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
protected:
    void CResize(size_t, size_t, const int *);
    explicit IntM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// RWIntS3DIter class - Read / Write data iterator class for IntS3D class.

class IntS3D;                                           // forward reference

/** @defgroup IntS3D Site-Less (single-valued) 3-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for IntS3D */
class RWIntS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWIntS3DIter();
    /** See @ref Type_Iter_Const */
    RWIntS3DIter(const RWIntS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWIntS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWIntS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWIntS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWIntS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWIntS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWIntS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWIntS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWIntS3DIter &operator = (const RWIntS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWIntS3DIter &operator = (IntS3D &);                // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntS2DRef operator * ();                              // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntS2D &operator * () const;                  // access for read only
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
// RIntS3DIter class - Read only data iterator class for IntS3D class.

/** @brief Read-only iterator for IntS3D */
class RIntS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RIntS3DIter();
    /** See @ref Type_Iter_Const */
    RIntS3DIter(const RIntS3DIter &);
    /** See @ref Type_Iter_Const */
    RIntS3DIter(const RWIntS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RIntS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RIntS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RIntS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RIntS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RIntS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RIntS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RIntS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RIntS3DIter &operator = (const RIntS3DIter &);      // copy another iterator
    /** See @ref Type_Iter_Const */
    RIntS3DIter &operator = (const RWIntS3DIter &);     // copy RW iterator
    /** See @ref Type_Iter_Const */
    RIntS3DIter &operator = (const IntS3D &);           // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntS2D &operator * () const;                  // access for read only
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
// IntS3D class

/** @brief Class for IntS 3-dimensional array */
class IntS3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit IntS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);        // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit IntS3D(int dim3, int dim2, int dim1, int val);       // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit IntS3D(const StringS &);                   // Expr constructor
    /** See @ref Type_Array_Const */
    explicit IntS3D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    IntS3D(const IntS3D &);                             // copy constructor
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    IntS3D(const int (&arr)[DIM1][DIM2][DIM3]);               // Static C array constructor
    /** See @ref Type_Array_Const */
    ~IntS3D();                                          // destructor
    // Special operators
    IntS2DRef operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const IntS2D operator [] (int) const;                     // read a location
    // Unary operators
    /** See @ref Type_Array_Unary */
    IntS3D &operator ++ ();                             // pre increment
    /** See @ref Type_Array_Unary */
    IntS3D &operator -- ();                             // pre decrement
    /** See @ref Type_Array_Unary */
    const IntS3D operator ~ () const;                   // binary compliment
    /** See @ref Type_Array_Unary */
    const IntS3D operator - () const;                   // unary negate
    /** See @ref Type_Array_Unary */
    const IntS3D operator + () const;                   // unary plus
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const IntS3D operator + (int) const;                // addition
    /** See @ref Type_Array_Math */
    const IntS3D operator + (const IntS3D &) const;     // addition
    /** See @ref Type_Array_Math */
    const IntS3D operator - (int) const;                // subtraction
    /** See @ref Type_Array_Math */
    const IntS3D operator - (const IntS3D &) const;     // subtraction
    /** See @ref Type_Array_Math */
    const IntS3D operator * (int) const;                // multiplication
    /** See @ref Type_Array_Math */
    const IntS3D operator * (const IntS3D &) const;     // multiplication
    /** See @ref Type_Array_Math */
    const IntS3D operator / (int) const;                // division
    /** See @ref Type_Array_Math */
    const IntS3D operator / (const IntS3D &) const;     // division
    /** See @ref Type_Array_Math */
    const IntS3D operator % (int) const;                // modulo
    /** See @ref Type_Array_Math */
    const IntS3D operator % (const IntS3D &) const;     // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const IntS3D operator << (int) const;               // left shift
    /** See @ref Type_Array_Bitwise */
    const IntS3D operator << (const IntS3D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const IntS3D operator >> (int) const;               // right shift
    /** See @ref Type_Array_Bitwise */
    const IntS3D operator >> (const IntS3D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const IntS3D operator & (int) const;                // and
    /** See @ref Type_Array_Bitwise */
    const IntS3D operator & (const IntS3D &) const;     // and
    /** See @ref Type_Array_Bitwise */
    const IntS3D operator | (int) const;                // or
    /** See @ref Type_Array_Bitwise */
    const IntS3D operator | (const IntS3D &) const;     // or
    /** See @ref Type_Array_Bitwise */
    const IntS3D operator ^ (int) const;                // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntS3D operator ^ (const IntS3D &) const;     // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (int) const;                       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntS3D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (int) const;                       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntS3D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (int) const;                        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntS3D &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (int) const;                       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntS3D &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (int) const;                        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntS3D &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (int) const;                       // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntS3D &) const;            // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    IntS3D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    IntS3D &operator = (int);                           // equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator = (const IntS3D &);                // equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    /** See @ref Type_Array_Assign */
    IntS3D &operator = (const int (&arr)[DIM1][DIM2][DIM3]);  // Static C array constructor
    /** See @ref Type_Array_Assign */
    IntS3D &operator += (int);                          // plus equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator += (const IntS3D &);               // plus equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator -= (int);                          // minus equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator -= (const IntS3D &);               // minus equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator *= (int);                          // times equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator *= (const IntS3D &);               // times equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator /= (int);                          // divide equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator /= (const IntS3D &);               // divide equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator %= (int);                          // modulo equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator %= (const IntS3D &);               // modulo equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator <<= (int);                         // left shift equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator <<= (const IntS3D &);              // left shift equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator >>= (int);                         // right shift equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator >>= (const IntS3D &);              // right shift equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator &= (int);                          // and equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator &= (const IntS3D &);               // and equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator |= (int);                          // or equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator |= (const IntS3D &);               // or equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator ^= (int);                          // exclusive or equal
    /** See @ref Type_Array_Assign */
    IntS3D &operator ^= (const IntS3D &);               // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const UnsignedS3D() const;                 // get an Unsigned array back
    /** See @ref Type_Array_Cast */
    operator const FloatS3D() const;                    // get a Float array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    IntS3D Slice(int start, int end) const;             // readable version
    /** See @ref Type_Array_Slice */
    IntS3DRef Slice(int start, int end);                // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWIntS3DIter Begin();                         // read / write version
    /** See @ref Type_Iter_Traversal */
    const RIntS3DIter Begin() const;                    // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWIntS3DIter RBegin();                        // read / write version
    /** See @ref Type_Iter_Traversal */
    const RIntS3DIter RBegin() const;                   // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntS3D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntS3D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntS3D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntS3D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntS3D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Equal(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Equal(const IntS3D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D NotEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D NotEqual(const IntS3D &) const;
    // returns array of bool representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Less(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Less(const IntS3D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D LessOrEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D LessOrEqual(const IntS3D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Greater(int) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Greater(const IntS3D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D GreaterOrEqual(int) const;
    /** See @ref Type_Array_Compare */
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
/** @} */

// ***************************************************************************** 
// IntM3D class

/** @defgroup IntM3D Multisite 3-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Class for IntM 3-dimensional array */
class IntM3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit IntM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);        // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit IntM3D(int dim3, int dim2, int dim1, int ival);      // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit IntM3D(int dim3, int dim2, int dim1, const IntM &);  // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit IntM3D(const StringS &);                   // Expr constructor
    /** See @ref Type_Array_Const */
    IntM3D(const IntS3D &);                             // initialization constructor from S3D
    /** See @ref Type_Array_Const */
    explicit IntM3D(const MagicVar &);                           // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    IntM3D(const IntM3D &);                             // copy constructor
    /** See @ref Type_Array_Const */
    IntM3D(const IntM2D &);                             // construct from M2D
    /** See @ref Type_Array_Const */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    IntM3D(const int (&arr)[DIM1][DIM2][DIM3]);               // Static C array constructor
    /** See @ref Type_Array_Const */
    ~IntM3D();                                          // destructor

    // Special operators
//    IntM2D &operator [] (int);            // read/write a location
    /** See @ref Type_Array_Oper */
    const IntM2D operator [] (int) const;                     // read a location
    /** See @ref Type_Array_Oper */
    IntS3DRef operator [] (SITE);                       // access to data on specified site
    /** See @ref Type_Array_Oper */
    const IntS3D operator [] (SITE) const;                    // safe access version for reading

    // Unary operators
    /** See @ref Type_Array_Unary */
    IntM3D &operator ++ ();                             // pre increment
    /** See @ref Type_Array_Unary */
    IntM3D &operator -- ();                             // pre decrement
    /** See @ref Type_Array_Unary */
    const IntM3D operator ~ () const;                   // binary compliment
    /** See @ref Type_Array_Unary */
    const IntM3D operator - () const;                   // unary negate
    /** See @ref Type_Array_Unary */
    const IntM3D operator + () const;                   // unary plus
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const IntM3D operator + (int) const;                // addition
    /** See @ref Type_Array_Math */
    const IntM3D operator + (const IntM &) const;       // addition
    /** See @ref Type_Array_Math */
    const IntM3D operator + (const IntS3D &) const;     // addition
    /** See @ref Type_Array_Math */
    const IntM3D operator + (const IntM3D &) const;     // addition
    /** See @ref Type_Array_Math */
    const IntM3D operator - (int) const;                // subtraction
    /** See @ref Type_Array_Math */
    const IntM3D operator - (const IntM &) const;       // subtraction
    /** See @ref Type_Array_Math */
    const IntM3D operator - (const IntS3D &) const;     // subtraction
    /** See @ref Type_Array_Math */
    const IntM3D operator - (const IntM3D &) const;     // subtraction
    /** See @ref Type_Array_Math */
    const IntM3D operator * (int) const;                // multiplication
    /** See @ref Type_Array_Math */
    const IntM3D operator * (const IntM &) const;       // multiplication
    /** See @ref Type_Array_Math */
    const IntM3D operator * (const IntS3D &) const;     // multiplication
    /** See @ref Type_Array_Math */
    const IntM3D operator * (const IntM3D &) const;     // multiplication
    /** See @ref Type_Array_Math */
    const IntM3D operator / (int) const;                // division
    /** See @ref Type_Array_Math */
    const IntM3D operator / (const IntM &) const;       // division
    /** See @ref Type_Array_Math */
    const IntM3D operator / (const IntS3D &) const;     // division
    /** See @ref Type_Array_Math */
    const IntM3D operator / (const IntM3D &) const;     // division
    /** See @ref Type_Array_Math */
    const IntM3D operator % (int) const;                // modulo
    /** See @ref Type_Array_Math */
    const IntM3D operator % (const IntM &) const;       // modulo
    /** See @ref Type_Array_Math */
    const IntM3D operator % (const IntS3D &) const;     // modulo
    /** See @ref Type_Array_Math */
    const IntM3D operator % (const IntM3D &) const;     // modulo
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator << (int) const;               // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator << (const IntM &) const;      // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator << (const IntS3D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator << (const IntM3D &) const;    // left shift
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator >> (int) const;               // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator >> (const IntM &) const;      // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator >> (const IntS3D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator >> (const IntM3D &) const;    // right shift
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator & (int) const;                // and
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator & (const IntM &) const;       // and
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator & (const IntS3D &) const;     // and
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator & (const IntM3D &) const;     // and
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator | (int) const;                // or
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator | (const IntM &) const;       // or
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator | (const IntS3D &) const;     // or
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator | (const IntM3D &) const;     // or
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator ^ (int) const;                // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator ^ (const IntM &) const;       // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator ^ (const IntS3D &) const;     // exclusive or
    /** See @ref Type_Array_Bitwise */
    const IntM3D operator ^ (const IntM3D &) const;     // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (int) const;                       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntM &) const;              // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntS3D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const IntM3D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (int) const;                       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntM &) const;              // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntS3D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntM3D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (int) const;                        // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntM &) const;               // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntS3D &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const IntM3D &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (int) const;                       // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntM &) const;              // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntS3D &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const IntM3D &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (int) const;                        // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntM &) const;               // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntS3D &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const IntM3D &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (int) const;                       // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntM &) const;              // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntS3D &) const;            // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const IntM3D &) const;            // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    IntM3D &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    IntM3D &operator = (int);                           // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator = (const IntM &);                  // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator = (const IntS3D &);                // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator = (const IntM3D &);                // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator = (const IntM2D &);                // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    IntM3D &operator = (const int (&arr)[DIM1][DIM2][DIM3]);  // Static C array constructor
    /** See @ref Type_Array_Assign */
    IntM3D &operator += (int);                          // plus equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator += (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator += (const IntS3D &);               // plus equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator += (const IntM3D &);               // plus equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator -= (int);                          // minus equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator -= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator -= (const IntS3D &);               // minus equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator -= (const IntM3D &);               // minus equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator *= (int);                          // times equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator *= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator *= (const IntS3D &);               // times equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator *= (const IntM3D &);               // times equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator /= (int);                          // divide equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator /= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator /= (const IntS3D &);               // divide equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator /= (const IntM3D &);               // divide equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator %= (int);                          // modulo equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator %= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator %= (const IntS3D &);               // modulo equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator %= (const IntM3D &);               // modulo equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator <<= (int);                         // left shift equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator <<= (const IntM &);                // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator <<= (const IntS3D &);              // left shift equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator <<= (const IntM3D &);              // left shift equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator >>= (int);                         // right shift equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator >>= (const IntM &);                // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator >>= (const IntS3D &);              // right shift equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator >>= (const IntM3D &);              // right shift equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator &= (int);                          // and equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator &= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator &= (const IntS3D &);               // and equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator &= (const IntM3D &);               // and equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator |= (int);                          // or equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator |= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator |= (const IntS3D &);               // or equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator |= (const IntM3D &);               // or equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator ^= (int);                          // exclusive or equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator ^= (const IntM &);                 // equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator ^= (const IntS3D &);               // exclusive or equal
    /** See @ref Type_Array_Assign */
    IntM3D &operator ^= (const IntM3D &);               // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const UnsignedM3D () const;                // get an Unsigned back
    /** See @ref Type_Array_Cast */
    operator const FloatM3D () const;                   // get a Float back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    IntM3D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    IntM3D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    IntM3DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    IntM3DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, int val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const IntM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, const IntM2D &val);
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, const IntM1D &val);
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, int index1, const IntM &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntM3D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntM3D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntM3D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntM3D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntM3D &) const;

    // returns array of bool representing the test 
    // for equal
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(const IntS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(const IntM3D &) const;
    // returns array of bool representing the test 
    // for not equal
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(const IntS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(const IntM3D &) const;
    // returns array of bool representing the test 
    // for less than
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(const IntS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(const IntM3D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(const IntS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(const IntM3D &) const;
    // returns array of bool representing the test 
    // for greater than
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(const IntS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(const IntM3D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(int) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(const IntM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(const IntS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(const IntM3D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const IntM3D &);

    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
protected:
    void CResize(size_t, size_t, size_t, const int *);
    explicit IntM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// IntSLIter class - iterator class for IntSL class

class IntSL;                                            // forward reference

/** @defgroup IntSL Site-Less (single-valued) List
@{
@ingroup Int_Arrays
*/
/** @brief Iterator for IntS List */
class IntSLIter
{
public:
    /** See @ref Type_Iter_Const */
    IntSLIter();
    /** See @ref Type_Iter_Const */
    IntSLIter(const IntSLIter &);
    /** See @ref Type_Iter_Const */
    ~IntSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    IntSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    IntSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    IntSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    IntSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const IntSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const IntSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    IntSLIter &operator = (const IntSLIter &);          // copy another iterator
    /** See @ref Type_Iter_Const */
    IntSLIter &operator = (IntSL &);                    // iterator for read / write
    /** See @ref Type_Iter_Const */
    IntSLIter &operator = (const IntSL &);              // iterator for read only
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    int &operator * ();                                 // access for read / write
    /** See @ref Type_Iter_Traversal */
    int operator * () const;                            // access for read only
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
// IntSL class

/** @brief Class for IntS List */
class IntSL : public BasicVar
{
public:
    // Administration
    /** See @ref Type_List_Constr */
    explicit IntSL(int size = 0);                       // default and initialization constructor, size only
    /** See @ref Type_List_Constr */
    explicit IntSL(int size, int val);                  // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    explicit IntSL(const MagicVar &);                            // initialize with UTL_VOID, etc.
    /** See @ref Type_List_Constr */
    IntSL(const IntSL &);                               // copy constructor
    /** See @ref Type_List_Constr */
    IntSL(const StringS &);                             // Expr constructor
    /** See @ref Type_List_Constr */
    ~IntSL();                                           // destructor
    // Special operators
    /** See @ref Type_List_Index */
    int &operator [] (int index);                       // read write access
    /** See @ref Type_List_Index */
    int operator [] (int index) const;                  // read only
    // List operators
    /** See @ref Type_List_QOper */
    const IntSL operator +( int) const;                 // add number to end of copied list
    /** See @ref Type_List_QOper */
    const IntSL operator + (const IntSL &) const;       // add specified list to end copied of list
    /** See @ref Type_List_QOper */
    const IntSL operator - (int) const;                 // remove number from list
    /** See @ref Type_List_QOper */
    const IntSL operator - (const IntSL &) const;       // remove specified list from list
    // Conditional operators
    /** See @ref Type_List_Compare */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator == (int) const;                       // logical equal, all values equal
    /** See @ref Type_List_Compare */
    bool operator == (const IntSL &) const;             // logical equal
    /** See @ref Type_List_Compare */
    bool operator != (int) const;                       // logical not equal, all values not equal
    /** See @ref Type_List_Compare */
    bool operator != (const IntSL &) const;             // logical not equal
    /** See @ref Type_List_Compare */
    bool operator < (int) const;                        // logical less than, all values less
    /** See @ref Type_List_Compare */
    bool operator < (const IntSL &) const;              // logical less than
    /** See @ref Type_List_Compare */
    bool operator <= (int) const;                       // logical less than or equal, all value less or equal
    /** See @ref Type_List_Compare */
    bool operator <= (const IntSL &) const;             // logical less than or equal
    /** See @ref Type_List_Compare */
    bool operator > (int) const;                        // logical greater than, all values greater than
    /** See @ref Type_List_Compare */
    bool operator > (const IntSL &) const;              // logical greater than
    /** See @ref Type_List_Compare */
    bool operator >= (int) const;                       // logical greater than or equal, all values greater or equal
    /** See @ref Type_List_Compare */
    bool operator >= (const IntSL &) const;             // logical greater than or equal
    // Assignment operators
    /** See @ref Type_List_Assign */
    IntSL &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
    /** See @ref Type_List_Assign */
    IntSL &operator = (int);                            // all elements equal
    /** See @ref Type_List_Assign */
    IntSL &operator = (const IntSL &);                  // equal
    /** See @ref Type_List_Assign */
    IntSL &operator = (const StringS &);                // Expr equal
    /** See @ref Type_List_Assign */
    IntSL &operator += (int);                           // add number to end of list
    /** See @ref Type_List_Assign */
    IntSL &operator += (const IntSL &);                 // add specified list to end of list
    /** See @ref Type_List_Assign */
    IntSL &operator -= (int);                           // remove number from list
    /** See @ref Type_List_Assign */
    IntSL &operator -= (const IntSL &);                 // remove specified list from list
    // Casting operators
    /** See @ref Type_List_Cast */
    operator const UnsignedSL () const;                 // get an Unsigned list back
    /** See @ref Type_List_Cast */
    operator const FloatSL () const;                    // get a Float list back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // returns true if list is empty
    /** See @ref Type_List_Empty */
    bool Empty() const;
    // get the number of elements in list
    /** See @ref Type_List_GetSize */
    int GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    /** See @ref Type_List_Find */
    const IntS Find(const IntS &val, int position = 0) const;
    // reverse find, search from end toward beginning.
    /** See @ref Type_List_Find */
    const IntS RFind(const IntS &val, int position = -1) const;
    // count the number of instances found
    /** See @ref Type_List_Count */
    const IntS Count(const IntS &val) const;
    // push a number or list to the front of the list
    /** See @ref Type_List_PushFront */
    void PushFront(int);
    /** See @ref Type_List_PushFront */
    void PushFront(const IntSL &);
    // pop a number from the front of the list
    /** See @ref Type_List_PopFront */
    const IntS PopFront();
    // access the first element in list
    /** See @ref Type_List_Front */
    const IntS Front() const;
    // push a number or list to the end of the list
    /** See @ref Type_List_PushBack */
    void PushBack(int);
    /** See @ref Type_List_PushBack */
    void PushBack(const IntSL &);
    // pop a number from the end of the list
    /** See @ref Type_List_PopBack */
    const IntS PopBack();
    // access the last element in list
    /** See @ref Type_List_Back */
    const IntS Back() const;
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
    /** See @ref Type_List_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_List_Resize */
    void Resize(int size, int val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of an iterator for this array
    /** See @ref Type_Iter_Traversal */
    const IntSLIter Begin();                            // read / write version
    /** See @ref Type_Iter_Traversal */
    const IntSLIter Begin() const;                      // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const IntSLIter RBegin();                           // read / write version
    /** See @ref Type_Iter_Traversal */
    const IntSLIter RBegin() const;                     // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntSL &) const;
    // returns true if value is not contained within the elements.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntSL &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntSL &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntSL &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntSL &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(int) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntSL &) const;

    friend class IntSLIter;
    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_LIST_S;
protected:
    explicit IntSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// IntML class

/** @defgroup IntML Multisite List
@{
@ingroup Int_Arrays
*/
/** @brief Class for IntM List */
class IntML : public BasicVar
{
public:
    // Administration
    /** See @ref Type_List_Constr */
    explicit IntML(int size = 0);                       // default and initialization constructor, size only
    /** See @ref Type_List_Constr */
    explicit IntML(int size, int val);                  // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    explicit IntML(int size, const IntM &val);          // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    IntML(const IntSL &);                               // initialization constructor
    /** See @ref Type_List_Constr */
    explicit IntML(const MagicVar &);                            // initialize with UTL_VOID, etc.
    /** See @ref Type_List_Constr */
    IntML(const IntML &);                               // copy constructor
    /** See @ref Type_List_Constr */
    IntML(const StringS &);                             // Expr constructor
    /** See @ref Type_List_Constr */
    ~IntML();                                           // destructor

    // Special operators
    /** See @ref Type_List_Index */
    IntSLRef operator [] (SITE);                        // access to data on specified site
    /** See @ref Type_List_Index */
    const IntSL operator [] (SITE) const;                     // safe access version for reading
    /** See @ref Type_List_Index */
    const IntM operator [] (int) const;                       // multisite data read, can't be used to write
    // List operators
    /** See @ref Type_List_QOper */
    const IntML operator + (int) const;                 // add number to end of list on each site
    /** See @ref Type_List_QOper */
    const IntML operator + (const IntM &) const;        // add number to end of list on each site
    /** See @ref Type_List_QOper */
    const IntML operator + (const IntSL &) const;       // add specified list to end of list on each site
    /** See @ref Type_List_QOper */
    const IntML operator + (const IntML &) const;       // add per site lists to end
    /** See @ref Type_List_QOper */
    const IntML operator - (int) const;                 // remove number from list on each site
    /** See @ref Type_List_QOper */
    const IntML operator - (const IntM &) const;        // remove number from list on each site
    /** See @ref Type_List_QOper */
    const IntML operator - (const IntSL &) const;       // remove specified list from list on each site
    /** See @ref Type_List_QOper */
    const IntML operator - (const IntML &) const;       // remove per site lists from list
    // Conditional operators
    /** See @ref Type_List_Compare */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator == (int) const;                       // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator == (const IntSL &) const;             // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator == (const IntML &) const;             // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator != (int) const;                       // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator != (const IntSL &) const;             // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator != (const IntML &) const;             // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator < (int) const;                        // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator < (const IntSL &) const;              // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator < (const IntML &) const;              // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator <= (int) const;                       // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator <= (const IntSL &) const;             // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator <= (const IntML &) const;             // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator > (int) const;                        // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator > (const IntSL &) const;              // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator > (const IntML &) const;              // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator >= (int) const;                       // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator >= (const IntSL &) const;             // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator >= (const IntML &) const;             // each site equal to specified list
    // Assignment operators
    /** See @ref Type_List_Assign */
    IntML &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
    /** See @ref Type_List_Assign */
    IntML &operator = (int);                            // equal
    /** See @ref Type_List_Assign */
    IntML &operator = (const IntM &);                   // equal
    /** See @ref Type_List_Assign */
    IntML &operator = (const IntSL &);                  // equal
    /** See @ref Type_List_Assign */
    IntML &operator = (const IntML &);                  // equal
    /** See @ref Type_List_Assign */
    IntML &operator = (const StringS &);                // Expr equal
    /** See @ref Type_List_Assign */
    IntML &operator += (int);                           // plus equal
    /** See @ref Type_List_Assign */
    IntML &operator += (const IntM &);                  // plus equal
    /** See @ref Type_List_Assign */
    IntML &operator += (const IntSL &);                 // plus equal
    /** See @ref Type_List_Assign */
    IntML &operator += (const IntML &);                 // plus equal
    /** See @ref Type_List_Assign */
    IntML &operator -= (int);                           // minus equal
    /** See @ref Type_List_Assign */
    IntML &operator -= (const IntM &);                  // minus equal
    /** See @ref Type_List_Assign */
    IntML &operator -= (const IntSL &);                 // minus equal
    /** See @ref Type_List_Assign */
    IntML &operator -= (const IntML &);                 // minus equal
    // Casting operators
    /** See @ref Type_List_Cast */
    operator const UnsignedML () const;                 // get an Unsigned list back
    /** See @ref Type_List_Cast */
    operator const FloatML () const;                    // get a Float list back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    int GetScalarValue() const;                         // return single value if configured as a SV_SCALAR_S
    // returns true if list is empty
    /** See @ref Type_List_Empty */
    const BoolM Empty() const;
    // get the number of elements in list
    /** See @ref Type_List_GetSize */
    const IntM GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    /** See @ref Type_List_Find */
    const IntM Find(const IntM &val) const;
    /** See @ref Type_List_Find */
    const IntM Find(const IntM &val, const IntM &position) const;
    // reverse find, search from end toward beginning.
    /** See @ref Type_List_Find */
    const IntM RFind(const IntM &val) const;
    /** See @ref Type_List_Find */
    const IntM RFind(const IntM &val, const IntM &position) const;
    // count the number of instances found
    /** See @ref Type_List_Count */
    const IntM Count(const IntM &val) const;

    // push a number or list to the front of the list
    /** See @ref Type_List_PushFront */
    void PushFront(int);
    /** See @ref Type_List_PushFront */
    void PushFront(const IntM &);
    /** See @ref Type_List_PushFront */
    void PushFront(const IntSL &);
    /** See @ref Type_List_PushFront */
    void PushFront(const IntML &);
    // pop a number from the front of the list
    /** See @ref Type_List_PopFront */
    const IntM PopFront();
    // access the first element in list
    /** See @ref Type_List_Front */
    const IntM Front() const;
    // push a number or list to the end of the list
    /** See @ref Type_List_PushBack */
    void PushBack(int);
    /** See @ref Type_List_PushBack */
    void PushBack(const IntM &);
    /** See @ref Type_List_PushBack */
    void PushBack(const IntSL &);
    /** See @ref Type_List_PushBack */
    void PushBack(const IntML &);
    // pop a number from the end of the list
    /** See @ref Type_List_PopBack */
    const IntM PopBack();
    // access the last element in list
    /** See @ref Type_List_Back */
    const IntM Back() const;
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
    /** See @ref Type_List_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_List_Resize */
    void Resize(int size, int val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_List_Resize */
    void Resize(int size, const IntM &val, SV_CONTENT content = SV_CONTENT_KEEP);

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(int) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(int) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(int) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(int) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(int) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(int) const;

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntSL &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntSL &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntSL &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntSL &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntSL &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntSL &) const;
    // returns true if value in any site is equal to same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntML &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntML &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const IntML &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const IntML &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const IntML &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const IntML &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Equal(const IntSL &) const;
    /** See @ref Type_PerSite_Compare */
    const BoolM Equal(const IntML &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM NotEqual(const IntSL &) const;
    /** See @ref Type_PerSite_Compare */
    const BoolM NotEqual(const IntML &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Less(const IntSL &) const;
    /** See @ref Type_PerSite_Compare */
    const BoolM Less(const IntML &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM LessOrEqual(const IntSL &) const;
    /** See @ref Type_PerSite_Compare */
    const BoolM LessOrEqual(const IntML &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Greater(const IntSL &) const;
    /** See @ref Type_PerSite_Compare */
    const BoolM Greater(const IntML &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM GreaterOrEqual(const IntSL &) const;
    /** See @ref Type_PerSite_Compare */
    const BoolM GreaterOrEqual(const IntML &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const IntML &);

    typedef int type;
    static const SV_TYPE  TYPE = SV_INT;
    static const SV_CONFIG CFG = SV_LIST_M;
protected:
    explicit IntML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfIntSIter class - Read / Write data iterator class for ArrayOfIntS class.

class ArrayOfIntS;                                      // forward reference

/** @defgroup IntArrayOfS ArrayOf Site-Less (single-valued)
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for ArrayOf IntS */
class RWArrayOfIntSIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfIntSIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfIntSIter(const RWArrayOfIntSIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfIntSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfIntSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfIntSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfIntSIter &operator = (const RWArrayOfIntSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfIntSIter &operator = (ArrayOfIntS &);      // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntS &operator * ();                                // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntS operator * () const;                     // access for read only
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
// RArrayOfIntSIter class - Read only data iterator class for ArrayOfIntS class.

/** @brief Read-only iterator for ArrayOf IntS */
class RArrayOfIntSIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfIntSIter();
    /** See @ref Type_Iter_Const */
    RArrayOfIntSIter(const RArrayOfIntSIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfIntSIter(const RWArrayOfIntSIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfIntSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfIntSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfIntSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfIntSIter &operator = (const RArrayOfIntSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntSIter &operator = (const RWArrayOfIntSIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntSIter &operator = (const ArrayOfIntS &); // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntS operator * () const;                     // access for read only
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
// ArrayOfIntS class

/** @brief Class for ArrayOf IntS */
class ArrayOfIntS : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS(int size = 0);                 // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS(int size, const IntS &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS(const MagicVar &);                      // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS(ArrayOfIntS &);                // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfIntS(const ArrayOfIntS &);                   // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfIntS();                                     // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    IntS &operator [] (int);                            // read or write a location
    /** See @ref Type_Array_Oper */
    const IntS operator [] (int) const;                 // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const IntS &) const;              // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfIntS &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntS &) const;              // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfIntS &) const;       // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfIntS &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfIntS &operator = (const IntS &);             // equal
    /** See @ref Type_Array_Const */
    ArrayOfIntS &operator = (const ArrayOfIntS &);      // equal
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
    const ArrayOfIntS Slice(int start, int end) const;  // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfIntS Slice(int start, int end);              // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntSIter Begin();                    // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntSIter Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntSIter RBegin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntSIter RBegin() const;              // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfIntS &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntS &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfIntS &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const IntS &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfIntS &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const IntS &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfIntS &) const;

    friend class RWArrayOfIntSIter;
    friend class RArrayOfIntSIter;
protected:
    explicit ArrayOfIntS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfIntMIter class - Read / Write data iterator class for ArrayOfIntM class.

class ArrayOfIntM;                                      // forward reference

/** @defgroup IntMArrayOf ArrayOf Multisite
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for ArrayOf IntM */
class RWArrayOfIntMIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfIntMIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfIntMIter(const RWArrayOfIntMIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfIntMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfIntMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfIntMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfIntMIter &operator = (const RWArrayOfIntMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfIntMIter &operator = (ArrayOfIntM &);      // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntM &operator * ();                                // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntM operator * () const;                     // access for read only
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
// RArrayOfIntMIter class - Read only data iterator class for ArrayOfIntM class.

/** @brief Read-only iterator for ArrayOf IntM */
class RArrayOfIntMIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfIntMIter();
    /** See @ref Type_Iter_Const */
    RArrayOfIntMIter(const RArrayOfIntMIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfIntMIter(const RWArrayOfIntMIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfIntMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfIntMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfIntMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfIntMIter &operator = (const RArrayOfIntMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntMIter &operator = (const RWArrayOfIntMIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntMIter &operator = (const ArrayOfIntM &); // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntM operator * () const;                     // access for read only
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
// ArrayOfIntM class

/** @brief Class for ArrayOf IntM */
class ArrayOfIntM : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM(int size = 0);                 // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM(int size, const IntM &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM(const MagicVar &);                      // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM(ArrayOfIntM &);                // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfIntM(const ArrayOfIntM &);                   // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfIntM();                                     // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    IntM &operator [] (int);                            // read or write a location
    /** See @ref Type_Array_Oper */
    const IntM operator [] (int) const;                 // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const IntM &) const;              // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfIntM &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntM &) const;              // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfIntM &) const;       // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    ArrayOfIntM &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    ArrayOfIntM &operator = (const IntM &);             // equal
    /** See @ref Type_Array_Assign */
    ArrayOfIntM &operator = (const ArrayOfIntM &);      // equal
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
    const ArrayOfIntM Slice(int start, int end) const;  // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfIntM Slice(int start, int end);              // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntMIter Begin();                    // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntMIter Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntMIter RBegin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntMIter RBegin() const;              // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfIntM &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfIntM &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const IntM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfIntM &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const IntM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfIntM &) const;

    friend class RWArrayOfIntMIter;
    friend class RArrayOfIntMIter;
protected:
    explicit ArrayOfIntM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfIntS1DIter class - Read / Write data iterator class for ArrayOfIntS1D class.

class ArrayOfIntS1D;                                    // forward reference

/** @defgroup IntArrayOfS1D ArrayOf Site-Less (single-valued) 1-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for ArrayOf IntS1D */
class RWArrayOfIntS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS1DIter(const RWArrayOfIntS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfIntS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfIntS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfIntS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS1DIter &operator = (const RWArrayOfIntS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS1DIter &operator = (ArrayOfIntS1D &);  // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntS1D &operator * ();                              // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntS1D operator * () const;                   // access for read only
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
// RArrayOfIntS1DIter class - Read only data iterator class for ArrayOfIntS1D class.

/** @brief Read-only iterator for ArrayOf IntS1D */
class RArrayOfIntS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfIntS1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfIntS1DIter(const RArrayOfIntS1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfIntS1DIter(const RWArrayOfIntS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfIntS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfIntS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfIntS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfIntS1DIter &operator = (const RArrayOfIntS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntS1DIter &operator = (const RWArrayOfIntS1DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntS1DIter &operator = (const ArrayOfIntS1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntS1D operator * () const;                   // access for read only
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
// ArrayOfIntS1D class

/** @brief Class for ArrayOf IntS1D */
class ArrayOfIntS1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS1D(int size = 0);               // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS1D(int size, const IntS1D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS1D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS1D(ArrayOfIntS1D &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfIntS1D(const ArrayOfIntS1D &);               // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfIntS1D();                                   // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    IntS1D &operator [] (int);                          // read or write a location
    /** See @ref Type_Array_Oper */
    const IntS1D operator [] (int) const;               // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const IntS1D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfIntS1D &) const;     // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntS1D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfIntS1D &) const;     // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfIntS1D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfIntS1D &operator = (const IntS1D &);         // equal
    /** See @ref Type_Array_Const */
    ArrayOfIntS1D &operator = (const ArrayOfIntS1D &);  // equal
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
    const ArrayOfIntS1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfIntS1D Slice(int start, int end);            // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntS1DIter Begin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntS1DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntS1DIter RBegin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntS1DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfIntS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfIntS1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const IntS1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfIntS1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const IntS1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfIntS1D &) const;

    friend class RWArrayOfIntS1DIter;
    friend class RArrayOfIntS1DIter;
protected:
    explicit ArrayOfIntS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfIntM1DIter class - Read / Write data iterator class for ArrayOfIntM1D class.

class ArrayOfIntM1D;                                    // forward reference

/** @defgroup IntArrayOfM1D ArrayOf Multisite 1-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for ArrayOf IntM1D */
class RWArrayOfIntM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM1DIter(const RWArrayOfIntM1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfIntM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfIntM1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfIntM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM1DIter &operator = (const RWArrayOfIntM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM1DIter &operator = (ArrayOfIntM1D &);  // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntM1D &operator * ();                              // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntM1D operator * () const;                   // access for read only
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
// RArrayOfIntM1DIter class - Read only data iterator class for ArrayOfIntM1D class.

/** @brief Read-only iterator for ArrayOf IntM1D */
class RArrayOfIntM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfIntM1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfIntM1DIter(const RArrayOfIntM1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfIntM1DIter(const RWArrayOfIntM1DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfIntM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfIntM1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfIntM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfIntM1DIter &operator = (const RArrayOfIntM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntM1DIter &operator = (const RWArrayOfIntM1DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntM1DIter &operator = (const ArrayOfIntM1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntM1D operator * () const;                   // access for read only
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
// ArrayOfIntM1D class

/** @brief Class for ArrayOf IntM1D */
class ArrayOfIntM1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM1D(int size = 0);               // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM1D(int size, const IntM1D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM1D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM1D(ArrayOfIntM1D &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfIntM1D(const ArrayOfIntM1D &);               // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfIntM1D();                                   // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    IntM1D &operator [] (int);                          // read or write a location
    /** See @ref Type_Array_Oper */
    const IntM1D operator [] (int) const;               // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const IntM1D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfIntM1D &) const;     // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntM1D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfIntM1D &) const;     // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfIntM1D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfIntM1D &operator = (const IntM1D &);         // equal
    /** See @ref Type_Array_Const */
    ArrayOfIntM1D &operator = (const ArrayOfIntM1D &);  // equal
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
    const ArrayOfIntM1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfIntM1D Slice(int start, int end);            // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntM1DIter Begin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntM1DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntM1DIter RBegin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntM1DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntM1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfIntM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntM1D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfIntM1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const IntM1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfIntM1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const IntM1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfIntM1D &) const;

    friend class RWArrayOfIntM1DIter;
    friend class RArrayOfIntM1DIter;
protected:
    explicit ArrayOfIntM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfIntSLIter class - Read / Write data iterator class for ArrayOfIntSL class.

class ArrayOfIntSL;                                     // forward reference

/** @defgroup IntArrayOfSL ArrayOf Site-Less (single-valued) List
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for ArrayOf IntS List */
class RWArrayOfIntSLIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfIntSLIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfIntSLIter(const RWArrayOfIntSLIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfIntSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfIntSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfIntSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfIntSLIter &operator = (const RWArrayOfIntSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfIntSLIter &operator = (ArrayOfIntSL &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntSL &operator * ();                               // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntSL operator * () const;                    // access for read only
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
// RArrayOfIntSLIter class - Read only data iterator class for ArrayOfIntSL class.

/** @brief Read-only iterator for ArrayOf IntS List */
class RArrayOfIntSLIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfIntSLIter();
    /** See @ref Type_Iter_Const */
    RArrayOfIntSLIter(const RArrayOfIntSLIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfIntSLIter(const RWArrayOfIntSLIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfIntSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfIntSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfIntSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfIntSLIter &operator = (const RArrayOfIntSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntSLIter &operator = (const RWArrayOfIntSLIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntSLIter &operator = (const ArrayOfIntSL &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntSL operator * () const;                    // access for read only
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
// ArrayOfIntSL class

/** @brief Class for ArrayOf IntS List */
class ArrayOfIntSL : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntSL(int size = 0);                // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntSL(int size, const IntSL &val);  // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntSL(const MagicVar &);                     // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntSL(ArrayOfIntSL &);              // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfIntSL(const ArrayOfIntSL &);                 // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfIntSL();                                    // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    IntSL &operator [] (int);                           // read or write a location
    /** See @ref Type_Array_Oper */
    const IntSL operator [] (int) const;                // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const IntSL &) const;             // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfIntSL &) const;      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntSL &) const;             // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfIntSL &) const;      // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfIntSL &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfIntSL &operator = (const IntSL &);           // equal
    /** See @ref Type_Array_Const */
    ArrayOfIntSL &operator = (const ArrayOfIntSL &);    // equal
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
    const ArrayOfIntSL Slice(int start, int end) const; // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfIntSL Slice(int start, int end);             // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntSL &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntSLIter Begin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntSLIter Begin() const;              // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntSLIter RBegin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntSLIter RBegin() const;             // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntSL &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfIntSL &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntSL &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfIntSL &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const IntSL &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfIntSL &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const IntSL &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfIntSL &) const;

    friend class RWArrayOfIntSLIter;
    friend class RArrayOfIntSLIter;
protected:
    explicit ArrayOfIntSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfIntMLIter class - Read / Write data iterator class for ArrayOfIntML class.

class ArrayOfIntML;                                     // forward reference

/** @defgroup IntArrayOfML ArrayOf Multisite List
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for ArrayOf IntM List */
class RWArrayOfIntMLIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfIntMLIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfIntMLIter(const RWArrayOfIntMLIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfIntMLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntMLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfIntMLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfIntMLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfIntMLIter &operator = (const RWArrayOfIntMLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfIntMLIter &operator = (ArrayOfIntML &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntML &operator * ();                               // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntML operator * () const;                    // access for read only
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
// RArrayOfIntMLIter class - Read only data iterator class for ArrayOfIntML class.

/** @brief Read-only iterator for ArrayOf IntM List */
class RArrayOfIntMLIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfIntMLIter();
    /** See @ref Type_Iter_Const */
    RArrayOfIntMLIter(const RArrayOfIntMLIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfIntMLIter(const RWArrayOfIntMLIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfIntMLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntMLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfIntMLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfIntMLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfIntMLIter &operator = (const RArrayOfIntMLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntMLIter &operator = (const RWArrayOfIntMLIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntMLIter &operator = (const ArrayOfIntML &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntML operator * () const;                    // access for read only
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
// ArrayOfIntML class

/** @brief Class for ArrayOf IntM List */
class ArrayOfIntML : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntML(int size = 0);                // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntML(int size, const IntML &val);  // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntML(const MagicVar &);                     // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntML(ArrayOfIntML &);              // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfIntML(const ArrayOfIntML &);                 // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfIntML();                                    // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    IntML &operator [] (int);                           // read or write a location
    /** See @ref Type_Array_Oper */
    const IntML operator [] (int) const;                // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const IntML &) const;             // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfIntML &) const;      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntML &) const;             // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfIntML &) const;      // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfIntML &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfIntML &operator = (const IntML &);           // equal
    /** See @ref Type_Array_Const */
    ArrayOfIntML &operator = (const ArrayOfIntML &);    // equal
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
    const ArrayOfIntML Slice(int start, int end) const; // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfIntML Slice(int start, int end);             // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntML &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntMLIter Begin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntMLIter Begin() const;              // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntMLIter RBegin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntMLIter RBegin() const;             // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntML &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfIntML &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntML &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfIntML &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const IntML &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfIntML &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const IntML &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfIntML &) const;

    friend class RWArrayOfIntMLIter;
    friend class RArrayOfIntMLIter;
protected:
    explicit ArrayOfIntML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfIntS2DIter class - Read / Write data iterator class for ArrayOfIntS2D class.

class ArrayOfIntS2D;                                    // forward reference

/** @defgroup IntArrayOfS2D ArrayOf Site-Less (single-valued) 2-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for ArrayOf IntS2D */
class RWArrayOfIntS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS2DIter(const RWArrayOfIntS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfIntS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfIntS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfIntS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS2DIter &operator = (const RWArrayOfIntS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS2DIter &operator = (ArrayOfIntS2D &);  // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntS2D &operator * ();                              // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntS2D operator * () const;                   // access for read only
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
// RArrayOfIntS2DIter class - Read only data iterator class for ArrayOfIntS2D class.

/** @brief Read-only iterator for ArrayOf IntS2D */
class RArrayOfIntS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfIntS2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfIntS2DIter(const RArrayOfIntS2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfIntS2DIter(const RWArrayOfIntS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfIntS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfIntS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfIntS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfIntS2DIter &operator = (const RArrayOfIntS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntS2DIter &operator = (const RWArrayOfIntS2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntS2DIter &operator = (const ArrayOfIntS2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntS2D operator * () const;                   // access for read only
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
// ArrayOfIntS2D class

/** @brief Class for ArrayOf IntS2D */
class ArrayOfIntS2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS2D(int size = 0);               // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS2D(int size, const IntS2D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS2D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS2D(ArrayOfIntS2D &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfIntS2D(const ArrayOfIntS2D &);               // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfIntS2D();                                   // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    IntS2D &operator [] (int);                          // read or write a location
    /** See @ref Type_Array_Oper */
    const IntS2D operator [] (int) const;               // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const IntS2D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfIntS2D &) const;     // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntS2D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfIntS2D &) const;     // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfIntS2D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfIntS2D &operator = (const IntS2D &);         // equal
    /** See @ref Type_Array_Const */
    ArrayOfIntS2D &operator = (const ArrayOfIntS2D &);  // equal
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
    const ArrayOfIntS2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfIntS2D Slice(int start, int end);            // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntS2DIter Begin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntS2DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntS2DIter RBegin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntS2DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfIntS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfIntS2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const IntS2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfIntS2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const IntS2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfIntS2D &) const;

    friend class RWArrayOfIntS2DIter;
    friend class RArrayOfIntS2DIter;
protected:
    explicit ArrayOfIntS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfIntM2DIter class - Read / Write data iterator class for ArrayOfIntM2D class.

class ArrayOfIntM2D;                                    // forward reference

/** @defgroup IntArrayOfM2D ArrayOf Multisite 2-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for ArrayOf IntM2D */
class RWArrayOfIntM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM2DIter(const RWArrayOfIntM2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfIntM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfIntM2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfIntM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM2DIter &operator = (const RWArrayOfIntM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM2DIter &operator = (ArrayOfIntM2D &);  // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntM2D &operator * ();                              // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntM2D operator * () const;                   // access for read only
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
// RArrayOfIntM2DIter class - Read only data iterator class for ArrayOfIntM2D class.

/** @brief Read-only iterator for ArrayOf IntM2D */
class RArrayOfIntM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfIntM2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfIntM2DIter(const RArrayOfIntM2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfIntM2DIter(const RWArrayOfIntM2DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfIntM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfIntM2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfIntM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfIntM2DIter &operator = (const RArrayOfIntM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntM2DIter &operator = (const RWArrayOfIntM2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntM2DIter &operator = (const ArrayOfIntM2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntM2D operator * () const;                   // access for read only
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
// ArrayOfIntM2D class

/** @brief Class for ArrayOf IntM2D */
class ArrayOfIntM2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM2D(int size = 0);               // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM2D(int size, const IntM2D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM2D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM2D(ArrayOfIntM2D &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfIntM2D(const ArrayOfIntM2D &);               // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfIntM2D();                                   // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    IntM2D &operator [] (int);                          // read or write a location
    /** See @ref Type_Array_Oper */
    const IntM2D operator [] (int) const;               // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const IntM2D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfIntM2D &) const;     // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntM2D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfIntM2D &) const;     // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfIntM2D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfIntM2D &operator = (const IntM2D &);         // equal
    /** See @ref Type_Array_Const */
    ArrayOfIntM2D &operator = (const ArrayOfIntM2D &);  // equal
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
    const ArrayOfIntM2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfIntM2D Slice(int start, int end);            // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntM2DIter Begin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntM2DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntM2DIter RBegin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntM2DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntM2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfIntM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntM2D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfIntM2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const IntM2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfIntM2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const IntM2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfIntM2D &) const;

    friend class RWArrayOfIntM2DIter;
    friend class RArrayOfIntM2DIter;
protected:
    explicit ArrayOfIntM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} end IntArrayOfM2D */

// *****************************************************************************
// RWArrayOfIntS3DIter class - Read / Write data iterator class for ArrayOfIntS3D class.

class ArrayOfIntS3D;                                    // forward reference

/** @defgroup IntArrayOfS3D ArrayOf Site-Less (single-valued) 3-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for ArrayOf IntS3D */
class RWArrayOfIntS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS3DIter(const RWArrayOfIntS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfIntS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfIntS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfIntS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS3DIter &operator = (const RWArrayOfIntS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfIntS3DIter &operator = (ArrayOfIntS3D &);  // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntS3D &operator * ();                              // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntS3D operator * () const;                   // access for read only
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
// RArrayOfIntS3DIter class - Read only data iterator class for ArrayOfIntS3D class.

/** @brief Read-only iterator for ArrayOf IntS3D */
class RArrayOfIntS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfIntS3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfIntS3DIter(const RArrayOfIntS3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfIntS3DIter(const RWArrayOfIntS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfIntS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfIntS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfIntS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfIntS3DIter &operator = (const RArrayOfIntS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntS3DIter &operator = (const RWArrayOfIntS3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntS3DIter &operator = (const ArrayOfIntS3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntS3D operator * () const;                   // access for read only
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
// ArrayOfIntS3D class

/** @brief Class for ArrayOf IntS3D */
class ArrayOfIntS3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS3D(int size = 0);               // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS3D(int size, const IntS3D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS3D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntS3D(ArrayOfIntS3D &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfIntS3D(const ArrayOfIntS3D &);               // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfIntS3D();                                   // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    IntS3D &operator [] (int);                          // read or write a location
    /** See @ref Type_Array_Oper */
    const IntS3D operator [] (int) const;               // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const IntS3D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfIntS3D &) const;     // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntS3D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfIntS3D &) const;     // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfIntS3D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfIntS3D &operator = (const IntS3D &);         // equal
    /** See @ref Type_Array_Const */
    ArrayOfIntS3D &operator = (const ArrayOfIntS3D &);  // equal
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
    const ArrayOfIntS3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfIntS3D Slice(int start, int end);            // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntS3DIter Begin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntS3DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntS3DIter RBegin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntS3DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfIntS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfIntS3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const IntS3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfIntS3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const IntS3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfIntS3D &) const;

    friend class RWArrayOfIntS3DIter;
    friend class RArrayOfIntS3DIter;
protected:
    explicit ArrayOfIntS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfIntM3DIter class - Read / Write data iterator class for ArrayOfIntM3D class.

class ArrayOfIntM3D;                                    // forward reference

/** @defgroup IntArrayOfM3D ArrayOf Multisite 3-dimensional array
@{
@ingroup Int_Arrays
*/
/** @brief Read-write iterator for ArrayOf IntM3D */
class RWArrayOfIntM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM3DIter(const RWArrayOfIntM3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfIntM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfIntM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfIntM3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfIntM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM3DIter &operator = (const RWArrayOfIntM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfIntM3DIter &operator = (ArrayOfIntM3D &);  // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    IntM3D &operator * ();                              // access for read / write
    /** See @ref Type_Iter_Traversal */
    const IntM3D operator * () const;                   // access for read only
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
// RArrayOfIntM3DIter class - Read only data iterator class for ArrayOfIntM3D class.

/** @brief Read-only iterator for ArrayOf IntM3D */
class RArrayOfIntM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfIntM3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfIntM3DIter(const RArrayOfIntM3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfIntM3DIter(const RWArrayOfIntM3DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfIntM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfIntM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfIntM3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfIntM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfIntM3DIter &operator = (const RArrayOfIntM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntM3DIter &operator = (const RWArrayOfIntM3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfIntM3DIter &operator = (const ArrayOfIntM3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const IntM3D operator * () const;                   // access for read only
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
// ArrayOfIntM3D class

/** @brief Class for ArrayOf IntM3D */
class ArrayOfIntM3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM3D(int size = 0);               // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM3D(int size, const IntM3D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM3D(const MagicVar &);                    // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfIntM3D(ArrayOfIntM3D &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfIntM3D(const ArrayOfIntM3D &);               // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfIntM3D();                                   // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    IntM3D &operator [] (int);                          // read or write a location
    /** See @ref Type_Array_Oper */
    const IntM3D operator [] (int) const;               // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const IntM3D &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfIntM3D &) const;     // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const IntM3D &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfIntM3D &) const;     // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfIntM3D &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfIntM3D &operator = (const IntM3D &);         // equal
    /** See @ref Type_Array_Const */
    ArrayOfIntM3D &operator = (const ArrayOfIntM3D &);  // equal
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
    const ArrayOfIntM3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfIntM3D Slice(int start, int end);            // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const IntM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntM3DIter Begin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntM3DIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfIntM3DIter RBegin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfIntM3DIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const IntM3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfIntM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const IntM3D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfIntM3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const IntM3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfIntM3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const IntM3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfIntM3D &) const;

    friend class RWArrayOfIntM3DIter;
    friend class RArrayOfIntM3DIter;
protected:
    explicit ArrayOfIntM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} end IntArrayOfM3D */

/** @} end Int_Arrays */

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
/** @} end Int */
} // namespace UTL

