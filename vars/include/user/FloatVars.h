#pragma once

#include "BasicVars.h"
#include "IterVars.h"


// ****************************** Unison ***************************************
// FloatVars.h
// Structured variable definitions for Float classes.
// ****************************** Unison ***************************************

/** @file
@brief Defines @ref Float "Float" structured variables */
/** @defgroup Float Float
@{
@ingroup StructuredVariables
*/

namespace UTL {

// ***************************************************************************** 
// FloatS class

/** @defgroup FloatSM Float Site-Less and Multisite
@{
@ingroup Float
*/
/** @brief Class for FloatS */
class FloatS : public BasicVar
{
public:
    /** @defgroup Float_CONSTRUCTORS Instantiation and Initialization
    @{
    @ingroup FloatSM
    */
    // Administration
    /** See @ref Type_Constructors */
    FloatS(double val = 0.0);                           // default and initialization constructor
    /** See @ref Type_Constructors */
    explicit FloatS(const MagicVar &);                           // initialize with UTL_VOID, etc.
    /** See @ref Type_Constructors */
    FloatS(const FloatS &);                             // copy constructor
    /** See @ref Type_Constructors */
    explicit FloatS(const StringS &);                   // Expr constructor
    /** See @ref Type_Constructors */
    ~FloatS();                                          // destructor
    /** @} */

    // Unary operators
    /** @defgroup Float_UNARY Unary Operators
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Operators */
    FloatS &operator ++ ();                             // pre increment
    /** See @ref Type_Operators */
    FloatS &operator -- ();                             // pre decrement
    /** See @ref Type_Operators */
    const FloatS operator - () const;                   // unary negate
    /** See @ref Type_Operators */
    const FloatS operator + () const;                   // unary plus
    /** @} */

    // Arithmetic operators
    /** @defgroup Float_ARITH Arithmetic Operators
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Math */
    const FloatS operator + (double) const;             // addition
    /** See @ref Type_Math */
    const FloatS operator + (const FloatS &) const;     // addition
    /** See @ref Type_Math */
    const FloatS operator - (double) const;             // subtraction
    /** See @ref Type_Math */
    const FloatS operator - (const FloatS &) const;     // subtraction
    /** See @ref Type_Math */
    const FloatS operator * (double) const;             // multiplication
    /** See @ref Type_Math */
    const FloatS operator * (const FloatS &) const;     // multiplication
    /** See @ref Type_Math */
    const FloatS operator / (double) const;             // division
    /** See @ref Type_Math */
    const FloatS operator / (const FloatS &) const;     // division
    /** @} */
    // Conditional operators
    /** @defgroup Float_COND Conditional Operators & BIFs
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator == (double) const;                    // logical equal
    /** See @ref Type_Cond */
    bool operator == (const FloatS &) const;            // logical equal
    /** See @ref Type_Cond */
    bool operator != (double) const;                    // logical not equal
    /** See @ref Type_Cond */
    bool operator != (const FloatS &) const;            // logical not equal
    /** See @ref Type_Cond */
    bool operator < (double) const;                     // logical less than
    /** See @ref Type_Cond */
    bool operator < (const FloatS &) const;             // logical less than
    /** See @ref Type_Cond */
    bool operator <= (double) const;                    // logical less than or equal
    /** See @ref Type_Cond */
    bool operator <= (const FloatS &) const;            // logical less than or equal
    /** See @ref Type_Cond */
    bool operator > (double) const;                     // logical greater than
    /** See @ref Type_Cond */
    bool operator > (const FloatS &) const;             // logical greater than
    /** See @ref Type_Cond */
    bool operator >= (double) const;                    // logical greater than or equal
    /** See @ref Type_Cond */
    bool operator >= (const FloatS &) const;            // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Assign */
    FloatS &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    /** See @ref Type_Assign */
    FloatS &operator = (double);                        // equal
    /** See @ref Type_Assign */
    FloatS &operator = (const FloatS &);                // equal
    /** See @ref Type_Assign */
    FloatS &operator += (double);                       // plus equal
    /** See @ref Type_Assign */
    FloatS &operator += (const FloatS &);               // plus equal
    /** See @ref Type_Assign */
    FloatS &operator -= (double);                       // minus equal
    /** See @ref Type_Assign */
    FloatS &operator -= (const FloatS &);               // minus equal
    /** See @ref Type_Assign */
    FloatS &operator *= (double);                       // times equal
    /** See @ref Type_Assign */
    FloatS &operator *= (const FloatS &);               // times equal
    /** See @ref Type_Assign */
    FloatS &operator /= (double);                       // divide equal
    /** See @ref Type_Assign */
    FloatS &operator /= (const FloatS &);               // divide equal
    /** See @ref Type_Assign */
    FloatS &operator = (const StringS &);
    /** @} */
    // Casting operators
    /** @defgroup Float_CAST Type Casting Operators & BIFs
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Cast_Oper */
    operator double () const;                           // get an double back
    /** See @ref Type_Cast_Oper */
    operator const IntS () const;                       // get an IntS back
    /** See @ref Type_Cast_Oper */
    operator const UnsignedS () const;                  // get an UnsignedS back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    /** @} */
    /** @defgroup Float_UNITS Float Units and Precision Operators & BIFs
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Float_SetUnitsIf */
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    /** See @ref Type_Float_SetUnits */
    void SetUnits(const StringS &);                     // program user units for variable
    /** See @ref Type_Float_GetUnits */
    const StringS GetUnits() const;                     // read back user units
    /** See @ref Type_Float_SetUnitR */
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    /** See @ref Type_Float_GetUnitR */
    double GetUnitRange() const;                        // get the fixed range back out
    /** See @ref Type_Float_SetP */
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    /** See @ref Type_Float_GetP */
    int GetPrecision() const;                           // get the precision back out
    /** @} */

    /** See @ref Type_Assign */
    FloatS & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((double)v1);
    }

    /** @defgroup Float_COND Conditional Operators & BIFs
    @{
    @ingroup FloatSM
    */
    // The following methods are provided because the compiler defines
    // constant values without a decimal as an int which would normally 
    // require the user to cast the constant value. Example: (double)10. 
    // These inline methods do the cast for the user without any incurred 
    // performance.
    /** See @ref Type_Cond */
    bool operator == (int v1) const
    {
        return operator == ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator != (int v1) const
    {
        return operator != ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator < (int v1) const
    {
        return operator < ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator <= (int v1) const
    {
        return operator <= ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator > (int v1) const
    {
        return operator > ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator >= (int v1) const
    {
        return operator >= ((double)v1);
    }
    /** @} */
    /** @defgroup Float_ARITH Arithmetic Operators
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Math */
    const FloatS operator + (int v1) const
    {
        return operator + ((double)v1);
    }
    /** See @ref Type_Math */
    const FloatS operator - (int v1) const
    {
        return operator - ((double)v1);
    }
    /** See @ref Type_Math */
    const FloatS operator * (int v1) const
    {
        return operator * ((double)v1);
    }
    /** See @ref Type_Math */
    const FloatS operator / (int v1) const
    {
        return operator / ((double)v1);
    }
    /** @} */
    /** @defgroup Float_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Assign */
    FloatS &operator = (int v1)
    {
        return operator = ((double)v1);
    }
    /** See @ref Type_Assign */
    FloatS &operator += (int v1)
    {
        return operator += ((double)v1);
    }
    /** See @ref Type_Assign */
    FloatS &operator -= (int v1)
    {
        return operator -= ((double)v1);
    }
    /** See @ref Type_Assign */
    FloatS &operator *= (int v1)
    {
        return operator *= ((double)v1);
    }
    /** See @ref Type_Assign */
    FloatS &operator /= (int v1)
    {
        return operator /= ((double)v1);
    }
    /** @} */
    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_SCALAR_S;
protected:
    explicit FloatS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// FloatM class

/** @brief Class for FloatM */
class FloatM : public BasicVar
{
public:
    // Administration
    /** @defgroup Float_CONSTRUCTORS Instantiation and Initialization
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Constructors */
    FloatM();
    /** See @ref Type_Constructors */
    FloatM(double val);                                 // initialization constructor
    /** See @ref Type_Constructors */
    FloatM(const FloatS &);                             // initialization constructor
    /** See @ref Type_Constructors */
    explicit FloatM(const MagicVar &);                           // initialize with UTL_VOID, etc.
    /** See @ref Type_Constructors */
    FloatM(const FloatM &);                             // copy constructor
    /** See @ref Type_Constructors */
    explicit FloatM(const StringS &);                   // Expr constructor
    /** See @ref Type_Constructors */
    ~FloatM();                                          // destructor
    /** @} */

    /** @defgroup Float_UNARY Unary Operators
    @{
    @ingroup FloatSM
    */
    // Special operators
    /** See @ref Site_Operators */
    FloatSRef operator [] (SITE);                         // access to data on specified site
    /** See @ref Site_Operators */
    const FloatS operator [] (SITE) const;              // safe access version for reading
    // Unary operators
    /** See @ref Type_Operators */
    FloatM &operator ++ ();                             // pre increment
    /** See @ref Type_Operators */
    FloatM &operator -- ();                             // pre decrement
    /** See @ref Type_Operators */
    const FloatM operator - () const;                   // unary negate
    /** See @ref Type_Operators */
    const FloatM operator + () const;                   // unary plus
    /** @} */
    // Arithmetic operators
    /** @defgroup Float_ARITH Arithmetic Operators
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Math */
    const FloatM operator + (double) const;             // addition
    /** See @ref Type_Math */
    const FloatM operator + (const FloatS &) const;     // addition
    /** See @ref Type_Math */
    const FloatM operator + (const FloatM &) const;     // addition
    /** See @ref Type_Math */
    const FloatM operator - (double) const;             // subtraction
    /** See @ref Type_Math */
    const FloatM operator - (const FloatS &) const;     // subtraction
    /** See @ref Type_Math */
    const FloatM operator - (const FloatM &) const;     // subtraction
    /** See @ref Type_Math */
    const FloatM operator * (double) const;             // multiplication
    /** See @ref Type_Math */
    const FloatM operator * (const FloatS &) const;     // multiplication
    /** See @ref Type_Math */
    const FloatM operator * (const FloatM &) const;     // multiplication
    /** See @ref Type_Math */
    const FloatM operator / (double) const;             // division
    /** See @ref Type_Math */
    const FloatM operator / (const FloatS &) const;     // division
    /** See @ref Type_Math */
    const FloatM operator / (const FloatM &) const;     // division
    /** @} */
    // Conditional operators
    /** @defgroup Float_COND Conditional Operators & BIFs
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator == (double) const;                    // logical equal
    /** See @ref Type_Cond */
    bool operator == (const FloatS &) const;            // logical equal
    /** See @ref Type_Cond */
    bool operator == (const FloatM &) const;            // logical equal
    /** See @ref Type_Cond */
    bool operator != (double) const;                    // logical not equal
    /** See @ref Type_Cond */
    bool operator != (const FloatS &) const;            // logical not equal
    /** See @ref Type_Cond */
    bool operator != (const FloatM &) const;            // logical not equal
    /** See @ref Type_Cond */
    bool operator < (double) const;                     // logical less than
    /** See @ref Type_Cond */
    bool operator < (const FloatS &) const;             // logical less than
    /** See @ref Type_Cond */
    bool operator < (const FloatM &) const;             // logical less than
    /** See @ref Type_Cond */
    bool operator <= (double) const;                    // logical less than or equal
    /** See @ref Type_Cond */
    bool operator <= (const FloatS &) const;            // logical less than or equal
    /** See @ref Type_Cond */
    bool operator <= (const FloatM &) const;            // logical less than or equal
    /** See @ref Type_Cond */
    bool operator > (double) const;                     // logical greater than
    /** See @ref Type_Cond */
    bool operator > (const FloatS &) const;             // logical greater than
    /** See @ref Type_Cond */
    bool operator > (const FloatM &) const;             // logical greater than
    /** See @ref Type_Cond */
    bool operator >= (double) const;                    // logical greater than or equal
    /** See @ref Type_Cond */
    bool operator >= (const FloatS &) const;            // logical greater than or equal
    /** See @ref Type_Cond */
    bool operator >= (const FloatM &) const;            // logical greater than or equal
    /** @} */
    // Assignment operators
    /** @defgroup Float_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Assign */
    FloatM &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    /** See @ref Type_Assign */
    FloatM &operator = (double);                        // equal
    /** See @ref Type_Assign */
    FloatM &operator = (const FloatS &);                // equal
    /** See @ref Type_Assign */
    FloatM &operator = (const FloatM &);                // equal
    /** See @ref Type_Assign */
    FloatM &operator = (const StringS &);
    /** See @ref Type_Assign */
    FloatM &operator += (double);                       // plus equal
    /** See @ref Type_Assign */
    FloatM &operator += (const FloatS &);               // plus equal
    /** See @ref Type_Assign */
    FloatM &operator += (const FloatM &);               // plus equal
    /** See @ref Type_Assign */
    FloatM &operator -= (double);                       // minus equal
    /** See @ref Type_Assign */
    FloatM &operator -= (const FloatS &);               // minus equal
    /** See @ref Type_Assign */
    FloatM &operator -= (const FloatM &);               // minus equal
    /** See @ref Type_Assign */
    FloatM &operator *= (double);                       // times equal
    /** See @ref Type_Assign */
    FloatM &operator *= (const FloatS &);               // times equal
    /** See @ref Type_Assign */
    FloatM &operator *= (const FloatM &);               // times equal
    /** See @ref Type_Assign */
    FloatM &operator /= (double);                       // divide equal
    /** See @ref Type_Assign */
    FloatM &operator /= (const FloatS &);               // divide equal
    /** See @ref Type_Assign */
    FloatM &operator /= (const FloatM &);               // divide equal
    /** @} */
    // Casting operators
    /** @defgroup Float_CAST Type Casting Operators & BIFs
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Cast_Oper */
    operator const IntM () const;                       // get an Int back
    /** See @ref Type_Cast_Oper */
    operator const UnsignedM () const;                  // get an Unsigned back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    /** @} */
    /** @defgroup Float_UNITS Float Units and Precision Operators & BIFs
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Float_SetUnitsIf */
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    /** See @ref Type_Float_SetUnits */
    void SetUnits(const StringS &);                     // program user units for variable
    /** See @ref Type_Float_GetUnits */
    const StringS GetUnits() const;                     // read back user units
    /** See @ref Type_Float_SetUnitR */
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    /** See @ref Type_Float_GetUnitR */
    double GetUnitRange() const;                        // get the fixed range back out
    /** See @ref Type_Float_SetP */
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    /** See @ref Type_Float_GetP */
    int GetPrecision() const;                           // get the precision back out
    /** @} */
    // Conditional operators
    /** @defgroup Float_COND Conditional Operators & BIFs
    @{
    @ingroup FloatSM
    */
    // returns true if value in any site is equal to same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatM &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatM &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatM &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatM &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatM &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatM &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Equal(const FloatM &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM NotEqual(const FloatM &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Less(const FloatM &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM LessOrEqual(const FloatM &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Greater(const FloatM &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM GreaterOrEqual(const FloatM &) const;
    /** @} */

    /** @defgroup Float_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup FloatSM
    */
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const FloatM &);
    /** @} */


    /** See @ref Type_Assign */
    FloatM & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((double)v1);
    }

    // The following methods are provided because the compiler defines
    // constant values without a decimal as an int which would normally 
    // require the user to cast the constant value. Example: (double)10. 
    // These inline methods do the cast for the user without any incurred 
    // performance.
    /** @defgroup Float_COND Conditional Operators & BIFs
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Cond */
    bool operator == (int v1) const
    {
        return operator == ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator != (int v1) const
    {
        return operator != ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator < (int v1) const
    {
        return operator < ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator <= (int v1) const
    {
        return operator <= ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator > (int v1) const
    {
        return operator > ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator >= (int v1) const
    {
        return operator >= ((double)v1);
    }
    /** @} */
    /** @defgroup Float_ARITH Arithmetic Operators
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Math */
    const FloatM operator + (int v1) const
    {
        return operator + ((double)v1);
    }
    /** See @ref Type_Math */
    const FloatM operator - (int v1) const
    {
        return operator - ((double)v1);
    }
    /** See @ref Type_Math */
    const FloatM operator * (int v1) const
    {
        return operator * ((double)v1);
    }
    /** See @ref Type_Math */
    const FloatM operator / (int v1) const
    {
        return operator / ((double)v1);
    }
    /** @} */
    /** @defgroup Float_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup FloatSM
    */
    /** See @ref Type_Assign */
    FloatM &operator = (int v1)
    {
        return operator = ((double)v1);
    }
    /** See @ref Type_Assign */
    FloatM &operator += (int v1)
    {
        return operator += ((double)v1);
    }
    /** See @ref Type_Assign */
    FloatM &operator -= (int v1)
    {
        return operator -= ((double)v1);
    }
    /** See @ref Type_Assign */
    FloatM &operator *= (int v1)
    {
        return operator *= ((double)v1);
    }
    /** See @ref Type_Assign */
    FloatM &operator /= (int v1)
    {
        return operator /= ((double)v1);
    }
    /** @} end Float_ASSIGN */
    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_SCALAR_M;
protected:
    explicit FloatM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} end FloatSM*/

/** @defgroup Float_Arrays Float Arrays and Lists
@{
@ingroup Float
*/
// ***************************************************************************** 
// RWFloatS1DIter class - Read / Write data iterator class for FloatS1D class.

class FloatS1D;                                         // forward reference

/** @defgroup FloatS1D Site-Less (single-valued) 1-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for FloatS1D */
class RWFloatS1DIter : public RWIterBase<double>
{
public:
    /** See @ref Type_Iter_Const */
    RWFloatS1DIter() : RWIterBase<double>() {}
    /** See @ref Type_Iter_Const */
    RWFloatS1DIter(const RWFloatS1DIter & ot) : RWIterBase<double>(ot) {}
    // Assignment operators
    /** @cond OMIT */
    SV_ITER_INHERIT_ASSIGN(RWFloatS1DIter, RWIterBase<double>);
    /** @endcond */
    /** See @ref Type_Iter_Const */
    RWFloatS1DIter &operator = (FloatS1D &);            // iterator for read / write
};

// ***************************************************************************** 
// RFloatS1DIter class - Read only data iterator class for FloatS1D class.

/** @brief Read-only iterator for FloatS1D */
class RFloatS1DIter : public RIterBase<double>
{
public:
    /** See @ref Type_Iter_Const */
    RFloatS1DIter() : RIterBase<double>() {}
    /** See @ref Type_Iter_Const */
    RFloatS1DIter(const RFloatS1DIter & ot) : RIterBase<double>(ot) {}
    /** See @ref Type_Iter_Const */
    RFloatS1DIter(const RWFloatS1DIter & ot) : RIterBase<double>(ot) {}
    // Assignment operators
    /** @cond OMIT */
    SV_ITER_INHERIT_ASSIGN(RFloatS1DIter, RIterBase<double>);
    /** @endcond */
    /** See @ref Type_Iter_Const */
    RFloatS1DIter &operator = (const FloatS1D &);       // iterator for read
};

// ***************************************************************************** 
// FloatS1D class

/** @brief Class for FloatS 1D array */
class FloatS1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit FloatS1D(int size = 0);                    // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit FloatS1D(int size, double val);            // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit FloatS1D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    FloatS1D(const FloatS1D &);                         // copy constructor
    /** See @ref Type_Array_Const */
    explicit FloatS1D(const StringS &);                 // Expr constructor
    template<size_t DIM>
    FloatS1D(const double (&arr)[DIM]);                 // Static C array constructor
    /** See @ref Type_Array_Const */
    ~FloatS1D();                                        // destructor

    // Special operators
    /** See @ref Type_Array_Oper */
    double &operator [] (int);                          // read or write a location
    /** See @ref Type_Array_Oper */
    double operator [] (int) const;               // read a location
    // Unary operators
    /** See @ref Type_Array_Unary */
    FloatS1D &operator ++ ();                           // pre increment
    /** See @ref Type_Array_Unary */
    FloatS1D &operator -- ();                           // pre decrement
    /** See @ref Type_Array_Unary */
    const FloatS1D operator - () const;                 // unary negate
    /** See @ref Type_Array_Unary */
    const FloatS1D operator + () const;                 // unary plus
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const FloatS1D operator + (double) const;           // addition
    /** See @ref Type_Array_Math */
    const FloatS1D operator + (const FloatS1D &) const; // addition
    /** See @ref Type_Array_Math */
    const FloatS1D operator - (double) const;           // subtraction
    /** See @ref Type_Array_Math */
    const FloatS1D operator - (const FloatS1D &) const; // subtraction
    /** See @ref Type_Array_Math */
    const FloatS1D operator * (double) const;           // multiplication
    /** See @ref Type_Array_Math */
    const FloatS1D operator * (const FloatS1D &) const; // multiplication
    /** See @ref Type_Array_Math */
    const FloatS1D operator / (double) const;           // division
    /** See @ref Type_Array_Math */
    const FloatS1D operator / (const FloatS1D &) const; // division
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (double) const;                    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatS1D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (double) const;                    // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatS1D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (double) const;                     // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatS1D &) const;           // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (double) const;                    // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatS1D &) const;          // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (double) const;                     // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatS1D &) const;           // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (double) const;                    // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatS1D &) const;          // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    FloatS1D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    FloatS1D &operator = (double);                      // equal
    /** See @ref Type_Array_Assign */
    FloatS1D &operator = (const FloatS1D &);            // equal
    /** See @ref Type_Array_Assign */
    FloatS1D &operator = (const StringS &);
    template<size_t DIM>
    FloatS1D &operator = (const double (&arr)[DIM]);    // Static C array constructor
    /** See @ref Type_Array_Assign */
    FloatS1D &operator += (double);                     // plus equal
    /** See @ref Type_Array_Assign */
    FloatS1D &operator += (const FloatS1D &);           // plus equal
    /** See @ref Type_Array_Assign */
    FloatS1D &operator -= (double);                     // minus equal
    /** See @ref Type_Array_Assign */
    FloatS1D &operator -= (const FloatS1D &);           // minus equal
    /** See @ref Type_Array_Assign */
    FloatS1D &operator *= (double);                     // times equal
    /** See @ref Type_Array_Assign */
    FloatS1D &operator *= (const FloatS1D &);           // times equal
    /** See @ref Type_Array_Assign */
    FloatS1D &operator /= (double);                     // divide equal
    /** See @ref Type_Array_Assign */
    FloatS1D &operator /= (const FloatS1D &);           // divide equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntS1D () const;                     // get an Int array back
    /** See @ref Type_Array_Cast */
    operator const UnsignedS1D () const;                // get an Unsigned array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    /** See @ref Type_Float_SetUnitsIf */
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    /** See @ref Type_Float_SetUnits */
    void SetUnits(const StringS &);                     // program user units for variable
    /** See @ref Type_Float_GetUnits */
    const StringS GetUnits() const;                     // read back user units
    /** See @ref Type_Float_SetUnitR */
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    /** See @ref Type_Float_GetUnitR */
    double GetUnitRange() const;                        // get the fixed range back out
    /** See @ref Type_Float_SetP */
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    /** See @ref Type_Float_GetP */
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    FloatS1D Slice(int start, int end) const;     // readable version
    /** See @ref Type_Array_Slice */
    FloatS1DRef Slice(int start, int end);                 // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWFloatS1DIter Begin();                       // read / write version
    /** See @ref Type_Iter_Traversal */
    const RFloatS1DIter Begin() const;                  // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWFloatS1DIter RBegin();                      // read / write version
    /** See @ref Type_Iter_Traversal */
    const RFloatS1DIter RBegin() const;                 // read only version
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatS1D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatS1D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatS1D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatS1D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Equal(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Equal(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D NotEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D NotEqual(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Less(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Less(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D LessOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D LessOrEqual(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Greater(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Greater(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D GreaterOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D GreaterOrEqual(const FloatS1D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    /** See @ref Type_Array_GetPointers */
    void GetPointers(double *& start, double *& end);
    /** See @ref Type_Array_GetPointers */
    void GetPointers(const double *& start, const double *& end) const;

    /** See @ref Type_Assign */
    FloatS1D & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((double)v1);
    }

    // The following methods are provided because the compiler defines
    // constant values without a decimal as an int which would normally 
    // require the user to cast the constant value. Example: (double)10. 
    // These inline methods do the cast for the user without any incurred 
    // performance.
    /** See @ref Type_Cond */
    bool operator == (int v1) const
    {
        return operator == ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator != (int v1) const
    {
        return operator != ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator < (int v1) const
    {
        return operator < ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator <= (int v1) const
    {
        return operator <= ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator > (int v1) const
    {
        return operator > ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator >= (int v1) const
    {
        return operator >= ((double)v1);
    }
    /** See @ref Type_Array_Math */
    const FloatS1D operator + (int v1) const
    {
        return operator + ((double)v1);
    }
    /** See @ref Type_Array_Math */
    const FloatS1D operator - (int v1) const
    {
        return operator - ((double)v1);
    }
    /** See @ref Type_Array_Math */
    const FloatS1D operator * (int v1) const
    {
        return operator * ((double)v1);
    }
    /** See @ref Type_Array_Math */
    const FloatS1D operator / (int v1) const
    {
        return operator / ((double)v1);
    }
    /** See @ref Type_Array_Assign */
    FloatS1D &operator = (int v1)
    {
        return operator = ((double)v1);
    }
    /** See @ref Type_Array_Assign */
    FloatS1D &operator += (int v1)
    {
        return operator += ((double)v1);
    }
    /** See @ref Type_Array_Assign */
    FloatS1D &operator -= (int v1)
    {
        return operator -= ((double)v1);
    }
    /** See @ref Type_Array_Assign */
    FloatS1D &operator *= (int v1)
    {
        return operator *= ((double)v1);
    }
    /** See @ref Type_Array_Assign */
    FloatS1D &operator /= (int v1)
    {
        return operator /= ((double)v1);
    }

    friend class RWFloatS1DIter;
    friend class RFloatS1DIter;
    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_ARRAY_S1D;
protected:
    explicit FloatS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, const double *);
};
/** @} */

// ***************************************************************************** 
// FloatM1D class

/** @defgroup FloatM1D Multisite 1-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Class for FloatM 1D array */
class FloatM1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit FloatM1D(int size = 0);                    // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit FloatM1D(int size, double val);            // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit FloatM1D(int size, const FloatM &);        // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit FloatM1D(const StringS &);                 // Expr constructor
    /** See @ref Type_Array_Const */
    FloatM1D(const FloatS1D &);                         // initialization constructor from S1D
    /** See @ref Type_Array_Const */
    explicit FloatM1D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    FloatM1D(const FloatM1D &);                         // copy constructor
    template<size_t DIM>
    FloatM1D(const double (&arr)[DIM]);                 // Static C array constructor
    /** See @ref Type_Array_Const */
    ~FloatM1D();                                        // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    const FloatM operator [] (int) const;               // read a location
    /** See @ref Type_Array_Oper */
    FloatS1DRef operator [] (SITE);                       // access to data on specified site
    /** See @ref Type_Array_Oper */
    const FloatS1D operator [] (SITE) const;            // safe access version for reading
    // Unary operators
    /** See @ref Type_Array_Unary */
    FloatM1D &operator ++ ();                           // pre increment
    /** See @ref Type_Array_Unary */
    FloatM1D &operator -- ();                           // pre decrement
    /** See @ref Type_Array_Unary */
    const FloatM1D operator - () const;                 // unary negate
    /** See @ref Type_Array_Unary */
    const FloatM1D operator + () const;                 // unary plus
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const FloatM1D operator + (double) const;           // addition
    /** See @ref Type_Array_Math */
    const FloatM1D operator + (const FloatM &) const;   // addition
    /** See @ref Type_Array_Math */
    const FloatM1D operator + (const FloatS1D &) const; // addition
    /** See @ref Type_Array_Math */
    const FloatM1D operator + (const FloatM1D &) const; // addition
    /** See @ref Type_Array_Math */
    const FloatM1D operator - (double) const;           // subtraction
    /** See @ref Type_Array_Math */
    const FloatM1D operator - (const FloatM &) const;   // subtraction
    /** See @ref Type_Array_Math */
    const FloatM1D operator - (const FloatS1D &) const; // subtraction
    /** See @ref Type_Array_Math */
    const FloatM1D operator - (const FloatM1D &) const; // subtraction
    /** See @ref Type_Array_Math */
    const FloatM1D operator * (double) const;           // multiplication
    /** See @ref Type_Array_Math */
    const FloatM1D operator * (const FloatM &) const;   // multiplication
    /** See @ref Type_Array_Math */
    const FloatM1D operator * (const FloatS1D &) const; // multiplication
    /** See @ref Type_Array_Math */
    const FloatM1D operator * (const FloatM1D &) const; // multiplication
    /** See @ref Type_Array_Math */
    const FloatM1D operator / (double) const;           // division
    /** See @ref Type_Array_Math */
    const FloatM1D operator / (const FloatM &) const;   // division
    /** See @ref Type_Array_Math */
    const FloatM1D operator / (const FloatS1D &) const; // division
    /** See @ref Type_Array_Math */
    const FloatM1D operator / (const FloatM1D &) const; // division
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (double) const;                    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatM &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatS1D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatM1D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (double) const;                    // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatM &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatS1D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatM1D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (double) const;                     // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatM &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatS1D &) const;           // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatM1D &) const;           // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (double) const;                    // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatM &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatS1D &) const;          // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatM1D &) const;          // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (double) const;                     // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatM &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatS1D &) const;           // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatM1D &) const;           // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (double) const;                    // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatM &) const;            // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatS1D &) const;          // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatM1D &) const;          // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    FloatM1D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    FloatM1D &operator = (double);                      // equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator = (const FloatM &);              // equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator = (const FloatS1D &);            // equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator = (const FloatM1D &);            // equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator = (const StringS &);
    template<size_t DIM>
    FloatM1D &operator = (const double (&arr)[DIM]);    // Static C array constructor
    /** See @ref Type_Array_Assign */
    FloatM1D &operator += (double);                     // plus equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator += (const FloatM &);             // plus equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator += (const FloatS1D &);           // plus equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator += (const FloatM1D &);           // plus equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator -= (double);                     // minus equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator -= (const FloatM &);             // minus equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator -= (const FloatS1D &);           // minus equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator -= (const FloatM1D &);           // minus equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator *= (double);                     // times equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator *= (const FloatM &);             // times equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator *= (const FloatS1D &);           // times equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator *= (const FloatM1D &);           // times equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator /= (double);                     // divide equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator /= (const FloatM &);             // divide equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator /= (const FloatS1D &);           // divide equal
    /** See @ref Type_Array_Assign */
    FloatM1D &operator /= (const FloatM1D &);           // divide equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntM1D () const;                     // get an Int array back
    /** See @ref Type_Array_Cast */
    operator const UnsignedM1D () const;                // get an Unsigned array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    /** See @ref Type_Float_SetUnitsIf */
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    /** See @ref Type_Float_SetUnits */
    void SetUnits(const StringS &);                     // program user units for variable
    /** See @ref Type_Float_GetUnits */
    const StringS GetUnits() const;                     // read back user units
    /** See @ref Type_Float_SetUnitR */
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    /** See @ref Type_Float_GetUnitR */
    double GetUnitRange() const;                        // get the fixed range back out
    /** See @ref Type_Float_SetP */
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    /** See @ref Type_Float_GetP */
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    FloatM1D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    FloatM1D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    FloatM1DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    FloatM1DRef Slice(const IntM & start, const IntM & end);
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resize or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, double val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index, const FloatM &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatM1D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatM1D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatM1D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatM1D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatM1D &) const;

    // returns array of bool representing the test 
    // for equal
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(const FloatS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(const FloatM1D &) const;
    // returns array of bool representing the test 
    // for not equal
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(const FloatS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(const FloatM1D &) const;
    // returns array of bool representing the test 
    // for less than
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(const FloatS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(const FloatM1D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(const FloatS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(const FloatM1D &) const;
    // returns array of bool representing the test 
    // for greater than
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(const FloatS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(const FloatM1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(const FloatS1D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(const FloatM1D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const FloatM1D &);


    /** See @ref Type_Assign */
    FloatM1D & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((double)v1);
    }
    void SetValue(int index, const UTL_VOID_VALUE_TYPE & v1)
    {
        SetValue(index,(double)v1);
    }

    // The following methods are provided because the compiler defines
    // constant values without a decimal as an int which would normally 
    // require the user to cast the constant value. Example: (double)10. 
    // These inline methods do the cast for the user without any incurred 
    // performance.
    /** See @ref Type_Cond */
    bool operator == (int v1) const
    {
        return operator == ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator != (int v1) const
    {
        return operator != ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator < (int v1) const
    {
        return operator < ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator <= (int v1) const
    {
        return operator <= ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator > (int v1) const
    {
        return operator > ((double)v1);
    }
    /** See @ref Type_Cond */
    bool operator >= (int v1) const
    {
        return operator >= ((double)v1);
    }
    /** See @ref Type_Array_Math */
    const FloatM1D operator + (int v1) const
    {
        return operator + ((double)v1);
    }
    /** See @ref Type_Array_Math */
    const FloatM1D operator - (int v1) const
    {
        return operator - ((double)v1);
    }
    /** See @ref Type_Array_Math */
    const FloatM1D operator * (int v1) const
    {
        return operator * ((double)v1);
    }
    /** See @ref Type_Array_Math */
    const FloatM1D operator / (int v1) const
    {
        return operator / ((double)v1);
    }
    /** See @ref Type_Array_Assign */
    FloatM1D &operator = (int v1)
    {
        return operator = ((double)v1);
    }
    /** See @ref Type_Array_Assign */
    FloatM1D &operator += (int v1)
    {
        return operator += ((double)v1);
    }
    /** See @ref Type_Array_Assign */
    FloatM1D &operator -= (int v1)
    {
        return operator -= ((double)v1);
    }
    /** See @ref Type_Array_Assign */
    FloatM1D &operator *= (int v1)
    {
        return operator *= ((double)v1);
    }
    /** See @ref Type_Array_Assign */
    FloatM1D &operator /= (int v1)
    {
        return operator /= ((double)v1);
    }
    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_ARRAY_M1D;
protected:
    explicit FloatM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, const double *);
};
/** @} */

// ***************************************************************************** 
// RWFloatS2DIter class - Read / Write data iterator class for FloatS2D class.

class FloatS2D;                                         // forward reference

/** @defgroup FloatS2D Site-Less (single-valued) 2-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for FloatS2D */
class RWFloatS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWFloatS2DIter();
    /** See @ref Type_Iter_Const */
    RWFloatS2DIter(const RWFloatS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWFloatS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWFloatS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWFloatS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWFloatS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWFloatS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWFloatS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWFloatS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWFloatS2DIter &operator = (const RWFloatS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWFloatS2DIter &operator = (FloatS2D &);            // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatS1DRef operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatS1D &operator * () const;                // access for read only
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
// RFloatS2DIter class - Read only data iterator class for FloatS2D class.

/** @brief Read-only iterator for FloatS1D */
class RFloatS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RFloatS2DIter();
    /** See @ref Type_Iter_Const */
    RFloatS2DIter(const RFloatS2DIter &);
    /** See @ref Type_Iter_Const */
    RFloatS2DIter(const RWFloatS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RFloatS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RFloatS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RFloatS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RFloatS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RFloatS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RFloatS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RFloatS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RFloatS2DIter &operator = (const RFloatS2DIter &);  // copy another iterator
    /** See @ref Type_Iter_Const */
    RFloatS2DIter &operator = (const RWFloatS2DIter &); // copy RW iterator
    /** See @ref Type_Iter_Const */
    RFloatS2DIter &operator = (const FloatS2D &);       // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatS1D &operator * () const;                // access for read only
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
// FloatS2D class

/** @brief Class for FloatS 2D array */
class FloatS2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit FloatS2D(int dim2 = 0, int dim1 = 0);      // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit FloatS2D(int dim2, int dim1, double val);  // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit FloatS2D(const StringS &);                 // Expr constructor
    /** See @ref Type_Array_Const */
    explicit FloatS2D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    FloatS2D(const FloatS2D &);                         // copy constructor
    template<size_t DIM1,size_t DIM2>
    FloatS2D(const double (&arr)[DIM1][DIM2]);          // Static C array constructor
    /** See @ref Type_Array_Const */
    ~FloatS2D();                                        // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatS1DRef operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatS1D operator [] (int) const;             // read a location
    // Unary operators
    /** See @ref Type_Array_Unary */
    FloatS2D &operator ++ ();                           // pre increment
    /** See @ref Type_Array_Unary */
    FloatS2D &operator -- ();                           // pre decrement
    /** See @ref Type_Array_Unary */
    const FloatS2D operator - () const;                 // unary negate
    /** See @ref Type_Array_Unary */
    const FloatS2D operator + () const;                 // unary plus
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const FloatS2D operator + (double) const;           // addition
    /** See @ref Type_Array_Math */
    const FloatS2D operator + (const FloatS2D &) const; // addition
    /** See @ref Type_Array_Math */
    const FloatS2D operator - (double) const;           // subtraction
    /** See @ref Type_Array_Math */
    const FloatS2D operator - (const FloatS2D &) const; // subtraction
    /** See @ref Type_Array_Math */
    const FloatS2D operator * (double) const;           // multiplication
    /** See @ref Type_Array_Math */
    const FloatS2D operator * (const FloatS2D &) const; // multiplication
    /** See @ref Type_Array_Math */
    const FloatS2D operator / (double) const;           // division
    /** See @ref Type_Array_Math */
    const FloatS2D operator / (const FloatS2D &) const; // division
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (double) const;                    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatS2D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (double) const;                    // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatS2D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (double) const;                     // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatS2D &) const;           // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (double) const;                    // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatS2D &) const;          // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (double) const;                     // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatS2D &) const;           // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (double) const;                    // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatS2D &) const;          // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    FloatS2D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    FloatS2D &operator = (double);                      // equal
    /** See @ref Type_Array_Assign */
    FloatS2D &operator = (const FloatS2D &);            // equal
    /** See @ref Type_Array_Assign */
    FloatS2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    FloatS2D &operator = (const double (&arr)[DIM1][DIM2]); // Static C array constructor
    /** See @ref Type_Array_Assign */
    FloatS2D &operator += (double);                     // plus equal
    /** See @ref Type_Array_Assign */
    FloatS2D &operator += (const FloatS2D &);           // plus equal
    /** See @ref Type_Array_Assign */
    FloatS2D &operator -= (double);                     // minus equal
    /** See @ref Type_Array_Assign */
    FloatS2D &operator -= (const FloatS2D &);           // minus equal
    /** See @ref Type_Array_Assign */
    FloatS2D &operator *= (double);                     // times equal
    /** See @ref Type_Array_Assign */
    FloatS2D &operator *= (const FloatS2D &);           // times equal
    /** See @ref Type_Array_Assign */
    FloatS2D &operator /= (double);                     // divide equal
    /** See @ref Type_Array_Assign */
    FloatS2D &operator /= (const FloatS2D &);           // divide equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntS2D () const;                     // get a Int array back
    /** See @ref Type_Array_Cast */
    operator const UnsignedS2D () const;                // get an Unsigned array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    /** See @ref Type_Float_SetUnitsIf */
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    /** See @ref Type_Float_SetUnits */
    void SetUnits(const StringS &);                     // program user units for variable
    /** See @ref Type_Float_GetUnits */
    const StringS GetUnits() const;                     // read back user units
    /** See @ref Type_Float_SetUnitR */
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    /** See @ref Type_Float_GetUnitR */
    double GetUnitRange() const;                        // get the fixed range back out
    /** See @ref Type_Float_SetP */
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    /** See @ref Type_Float_GetP */
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    FloatS2D Slice(int start, int end) const;     // readable version
    /** See @ref Type_Array_Slice */
    FloatS2DRef Slice(int start, int end);                 // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWFloatS2DIter Begin();                       // read / write version
    /** See @ref Type_Iter_Traversal */
    const RFloatS2DIter Begin() const;                  // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWFloatS2DIter RBegin();                      // read / write version
    /** See @ref Type_Iter_Traversal */
    const RFloatS2DIter RBegin() const;                 // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatS2D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatS2D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatS2D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatS2D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatS2D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Equal(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Equal(const FloatS2D &) const;
    // returns array of double representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D NotEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D NotEqual(const FloatS2D &) const;
    // returns array of double representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Less(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Less(const FloatS2D &) const;
    // returns array of double representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D LessOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D LessOrEqual(const FloatS2D &) const;
    // returns array of double representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Greater(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Greater(const FloatS2D &) const;
    // returns array of double representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D GreaterOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D GreaterOrEqual(const FloatS2D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    /** See @ref Type_Array_GetPointers */
    void GetPointers(double *& start, double *& end);
    /** See @ref Type_Array_GetPointers */
    void GetPointers(const double *& start, const double *& end) const;

    friend class RWFloatS2DIter;
    friend class RFloatS2DIter;
    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_ARRAY_S2D;
protected:
    explicit FloatS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, const double *);
};
/** @} */

// ***************************************************************************** 
// FloatM2D class

/** @defgroup FloatM2D Multisite 2-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Class for FloatM 2D array */
class FloatM2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit FloatM2D(int dim2 = 0, int dim1 = 0);      // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit FloatM2D(int dim2, int dim1, double val);  // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit FloatM2D(int dim2, int dim1, const FloatM &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    FloatM2D(const FloatS2D &);                         // initialization constructor from S2D
    /** See @ref Type_Array_Const */
    explicit FloatM2D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    FloatM2D(const FloatM2D &);                         // copy constructor
    /** See @ref Type_Array_Const */
    FloatM2D(const FloatM1D &);                         // construct from M1D
    /** See @ref Type_Array_Const */
    explicit FloatM2D(const StringS &);                 // Expr constructor
    template<size_t DIM1,size_t DIM2>
    FloatM2D(const double (&arr)[DIM1][DIM2]);          // Static C array constructor
    /** See @ref Type_Array_Const */
    ~FloatM2D();                                        // destructor

    // Special operators
//    FloatM1D &operator [] (int);            // read/write a location
    /** See @ref Type_Array_Oper */
    const FloatM1D operator [] (int) const;             // read a location
    /** See @ref Type_Array_Oper */
    FloatS2DRef operator [] (SITE);                       // access to data on specified site
    /** See @ref Type_Array_Oper */
    const FloatS2D operator [] (SITE) const;            // safe access version for reading

    // Unary operators
    /** See @ref Type_Array_Unary */
    FloatM2D &operator ++ ();                           // pre increment
    /** See @ref Type_Array_Unary */
    FloatM2D &operator -- ();                           // pre decrement
    /** See @ref Type_Array_Unary */
    const FloatM2D operator - () const;                 // unary negate
    /** See @ref Type_Array_Unary */
    const FloatM2D operator + () const;                 // unary plus
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const FloatM2D operator + (double) const;           // addition
    /** See @ref Type_Array_Math */
    const FloatM2D operator + (const FloatM &) const;   // addition
    /** See @ref Type_Array_Math */
    const FloatM2D operator + (const FloatS2D &) const; // addition
    /** See @ref Type_Array_Math */
    const FloatM2D operator + (const FloatM2D &) const; // addition
    /** See @ref Type_Array_Math */
    const FloatM2D operator - (double) const;           // subtraction
    /** See @ref Type_Array_Math */
    const FloatM2D operator - (const FloatM &) const;   // subtraction
    /** See @ref Type_Array_Math */
    const FloatM2D operator - (const FloatS2D &) const; // subtraction
    /** See @ref Type_Array_Math */
    const FloatM2D operator - (const FloatM2D &) const; // subtraction
    /** See @ref Type_Array_Math */
    const FloatM2D operator * (double) const;           // multiplication
    /** See @ref Type_Array_Math */
    const FloatM2D operator * (const FloatM &) const;   // multiplication
    /** See @ref Type_Array_Math */
    const FloatM2D operator * (const FloatS2D &) const; // multiplication
    /** See @ref Type_Array_Math */
    const FloatM2D operator * (const FloatM2D &) const; // multiplication
    /** See @ref Type_Array_Math */
    const FloatM2D operator / (double) const;           // division
    /** See @ref Type_Array_Math */
    const FloatM2D operator / (const FloatM &) const;   // division
    /** See @ref Type_Array_Math */
    const FloatM2D operator / (const FloatS2D &) const; // division
    /** See @ref Type_Array_Math */
    const FloatM2D operator / (const FloatM2D &) const; // division
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (double) const;                    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatM &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatS2D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatM2D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (double) const;                    // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatM &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatS2D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatM2D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (double) const;                     // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatM &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatS2D &) const;           // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatM2D &) const;           // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (double) const;                    // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatM &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatS2D &) const;          // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatM2D &) const;          // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (double) const;                     // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatM &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatS2D &) const;           // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatM2D &) const;           // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (double) const;                    // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatM &) const;            // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatS2D &) const;          // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatM2D &) const;          // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    FloatM2D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    FloatM2D &operator = (double);                      // equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator = (const FloatM &);              // equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator = (const FloatS2D &);            // equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator = (const FloatM2D &);            // equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator = (const FloatM1D &);            // equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    FloatM2D &operator = (const double (&arr)[DIM1][DIM2]); // Static C array constructor
    /** See @ref Type_Array_Assign */
    FloatM2D &operator += (double);                     // plus equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator += (const FloatM &);             // plus equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator += (const FloatS2D &);           // plus equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator += (const FloatM2D &);           // plus equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator -= (double);                     // minus equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator -= (const FloatM &);             // minus equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator -= (const FloatS2D &);           // minus equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator -= (const FloatM2D &);           // minus equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator *= (double);                     // times equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator *= (const FloatM &);             // times equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator *= (const FloatS2D &);           // times equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator *= (const FloatM2D &);           // times equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator /= (double);                     // divide equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator /= (const FloatM &);             // divide equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator /= (const FloatS2D &);           // divide equal
    /** See @ref Type_Array_Assign */
    FloatM2D &operator /= (const FloatM2D &);           // divide equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntM2D () const;                     // get a Int back
    /** See @ref Type_Array_Cast */
    operator const UnsignedM2D () const;                // get an Unsigned back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    /** See @ref Type_Float_SetUnitsIf */
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    /** See @ref Type_Float_SetUnits */
    void SetUnits(const StringS &);                     // program user units for variable
    /** See @ref Type_Float_GetUnits */
    const StringS GetUnits() const;                     // read back user units
    /** See @ref Type_Float_SetUnitR */
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    /** See @ref Type_Float_GetUnitR */
    double GetUnitRange() const;                        // get the fixed range back out
    /** See @ref Type_Float_SetP */
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    /** See @ref Type_Float_GetP */
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    FloatM2D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    FloatM2D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    FloatM2DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    FloatM2DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, double val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const FloatM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, const FloatM1D &val);
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, int index1, const FloatM &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatM2D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatM2D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatM2D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatM2D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatM2D &) const;

    // returns array of double representing the test 
    // for equal
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(const FloatS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(const FloatM2D &) const;
    // returns array of double representing the test 
    // for not equal
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(const FloatS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(const FloatM2D &) const;
    // returns array of double representing the test 
    // for less than
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(const FloatS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(const FloatM2D &) const;
    // returns array of double representing the test 
    // for less than or equal
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(const FloatS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(const FloatM2D &) const;
    // returns array of double representing the test 
    // for greater than
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(const FloatS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(const FloatM2D &) const;
    // returns array of double representing the test 
    // for greater than or equal
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(const FloatS2D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(const FloatM2D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const FloatM2D &);

    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
protected:
    explicit FloatM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, const double *);
};
/** @} */

// ***************************************************************************** 
// RWFloatS3DIter class - Read / Write data iterator class for FloatS3D class.

class FloatS3D;                                         // forward reference

/** @defgroup FloatS3D Site-Less (single-valued) 3-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for FloatS3D */
class RWFloatS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWFloatS3DIter();
    /** See @ref Type_Iter_Const */
    RWFloatS3DIter(const RWFloatS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWFloatS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWFloatS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWFloatS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWFloatS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWFloatS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWFloatS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWFloatS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWFloatS3DIter &operator = (const RWFloatS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWFloatS3DIter &operator = (FloatS3D &);            // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatS2DRef operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatS2D &operator * () const;                // access for read only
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
// RFloatS3DIter class - Read only data iterator class for FloatS3D class.

/** @brief Read-only iterator for FloatS3D */
class RFloatS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RFloatS3DIter();
    /** See @ref Type_Iter_Const */
    RFloatS3DIter(const RFloatS3DIter &);
    /** See @ref Type_Iter_Const */
    RFloatS3DIter(const RWFloatS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RFloatS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RFloatS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RFloatS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RFloatS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RFloatS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RFloatS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RFloatS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RFloatS3DIter &operator = (const RFloatS3DIter &);  // copy another iterator
    /** See @ref Type_Iter_Const */
    RFloatS3DIter &operator = (const RWFloatS3DIter &); // copy RW iterator
    /** See @ref Type_Iter_Const */
    RFloatS3DIter &operator = (const FloatS3D &);       // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatS2D &operator * () const;                // access for read only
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
// FloatS3D class

/** @brief Class for FloatS 3-dimensional array */
class FloatS3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit FloatS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);      // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit FloatS3D(int dim3, int dim2, int dim1, double val);  // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit FloatS3D(const StringS &);                 // Expr constructor
    /** See @ref Type_Array_Const */
    explicit FloatS3D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    FloatS3D(const FloatS3D &);                         // copy constructor
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    FloatS3D(const double (&arr)[DIM1][DIM2][DIM3]);          // Static C array constructor
    /** See @ref Type_Array_Const */
    ~FloatS3D();                                        // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatS2DRef operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatS2D operator [] (int) const;             // read a location
    // Unary operators
    /** See @ref Type_Array_Unary */
    FloatS3D &operator ++ ();                           // pre increment
    /** See @ref Type_Array_Unary */
    FloatS3D &operator -- ();                           // pre decrement
    /** See @ref Type_Array_Unary */
    const FloatS3D operator - () const;                 // unary negate
    /** See @ref Type_Array_Unary */
    const FloatS3D operator + () const;                 // unary plus
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const FloatS3D operator + (double) const;           // addition
    /** See @ref Type_Array_Math */
    const FloatS3D operator + (const FloatS3D &) const; // addition
    /** See @ref Type_Array_Math */
    const FloatS3D operator - (double) const;           // subtraction
    /** See @ref Type_Array_Math */
    const FloatS3D operator - (const FloatS3D &) const; // subtraction
    /** See @ref Type_Array_Math */
    const FloatS3D operator * (double) const;           // multiplication
    /** See @ref Type_Array_Math */
    const FloatS3D operator * (const FloatS3D &) const; // multiplication
    /** See @ref Type_Array_Math */
    const FloatS3D operator / (double) const;           // division
    /** See @ref Type_Array_Math */
    const FloatS3D operator / (const FloatS3D &) const; // division
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (double) const;                    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatS3D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (double) const;                    // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatS3D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (double) const;                     // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatS3D &) const;           // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (double) const;                    // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatS3D &) const;          // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (double) const;                     // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatS3D &) const;           // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (double) const;                    // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatS3D &) const;          // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    FloatS3D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    FloatS3D &operator = (double);                      // equal
    /** See @ref Type_Array_Assign */
    FloatS3D &operator = (const FloatS3D &);            // equal
    /** See @ref Type_Array_Assign */
    FloatS3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    FloatS3D &operator = (const double (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    /** See @ref Type_Array_Assign */
    FloatS3D &operator += (double);                     // plus equal
    /** See @ref Type_Array_Assign */
    FloatS3D &operator += (const FloatS3D &);           // plus equal
    /** See @ref Type_Array_Assign */
    FloatS3D &operator -= (double);                     // minus equal
    /** See @ref Type_Array_Assign */
    FloatS3D &operator -= (const FloatS3D &);           // minus equal
    /** See @ref Type_Array_Assign */
    FloatS3D &operator *= (double);                     // times equal
    /** See @ref Type_Array_Assign */
    FloatS3D &operator *= (const FloatS3D &);           // times equal
    /** See @ref Type_Array_Assign */
    FloatS3D &operator /= (double);                     // divide equal
    /** See @ref Type_Array_Assign */
    FloatS3D &operator /= (const FloatS3D &);           // divide equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntS3D () const;                     // get a Int array back
    /** See @ref Type_Array_Cast */
    operator const UnsignedS3D () const;                // get an Unsigned array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    /** See @ref Type_Float_SetUnitsIf */
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    /** See @ref Type_Float_SetUnits */
    void SetUnits(const StringS &);                     // program user units for variable
    /** See @ref Type_Float_GetUnits */
    const StringS GetUnits() const;                     // read back user units
    /** See @ref Type_Float_SetUnitR */
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    /** See @ref Type_Float_GetUnitR */
    double GetUnitRange() const;                        // get the fixed range back out
    /** See @ref Type_Float_SetP */
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    /** See @ref Type_Float_GetP */
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    FloatS3D Slice(int start, int end) const;     // readable version
    /** See @ref Type_Array_Slice */
    FloatS3DRef Slice(int start, int end);                 // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWFloatS3DIter Begin();                       // read / write version
    /** See @ref Type_Iter_Traversal */
    const RFloatS3DIter Begin() const;                  // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWFloatS3DIter RBegin();                      // read / write version
    /** See @ref Type_Iter_Traversal */
    const RFloatS3DIter RBegin() const;                 // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatS3D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatS3D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatS3D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatS3D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatS3D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Equal(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Equal(const FloatS3D &) const;
    // returns array of double representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D NotEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D NotEqual(const FloatS3D &) const;
    // returns array of double representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Less(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Less(const FloatS3D &) const;
    // returns array of double representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D LessOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D LessOrEqual(const FloatS3D &) const;
    // returns array of double representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Greater(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Greater(const FloatS3D &) const;
    // returns array of double representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D GreaterOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D GreaterOrEqual(const FloatS3D &) const;

    friend class RWFloatS3DIter;
    friend class RFloatS3DIter;

    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_ARRAY_S3D;
protected:
    explicit FloatS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, size_t, const double *);
};
/** @} */

// ***************************************************************************** 
// FloatM3D class

/** @defgroup FloatM3D Multisite 3-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Class for FloatM 3-dimensional array */
class FloatM3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit FloatM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);      // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit FloatM3D(int dim3, int dim2, int dim1, double val);  // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit FloatM3D(int dim3, int dim2, int dim1, const FloatM &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    FloatM3D(const FloatS3D &);                         // initialization constructor from S3D
    /** See @ref Type_Array_Const */
    explicit FloatM3D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    FloatM3D(const FloatM3D &);                         // copy constructor
    /** See @ref Type_Array_Const */
    FloatM3D(const FloatM2D &);                         // construct from M2D
    /** See @ref Type_Array_Const */
    explicit FloatM3D(const StringS &);                 // Expr constructor
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    FloatM3D(const double (&arr)[DIM1][DIM2][DIM3]);          // Static C array constructor
    /** See @ref Type_Array_Const */
    ~FloatM3D();                                        // destructor

    // Special operators
//    FloatM2D &operator [] (int);            // read/write a location
    /** See @ref Type_Array_Oper */
    const FloatM2D operator [] (int) const;             // read a location
    /** See @ref Type_Array_Oper */
    FloatS3DRef operator [] (SITE);                       // access to data on specified site
    /** See @ref Type_Array_Oper */
    const FloatS3D operator [] (SITE) const;            // safe access version for reading

    // Unary operators
    /** See @ref Type_Array_Unary */
    FloatM3D &operator ++ ();                           // pre increment
    /** See @ref Type_Array_Unary */
    FloatM3D &operator -- ();                           // pre decrement
    /** See @ref Type_Array_Unary */
    const FloatM3D operator - () const;                 // unary negate
    /** See @ref Type_Array_Unary */
    const FloatM3D operator + () const;                 // unary plus
    // Arithmetic operators
    /** See @ref Type_Array_Math */
    const FloatM3D operator + (double) const;           // addition
    /** See @ref Type_Array_Math */
    const FloatM3D operator + (const FloatM &) const;   // addition
    /** See @ref Type_Array_Math */
    const FloatM3D operator + (const FloatS3D &) const; // addition
    /** See @ref Type_Array_Math */
    const FloatM3D operator + (const FloatM3D &) const; // addition
    /** See @ref Type_Array_Math */
    const FloatM3D operator - (double) const;           // subtraction
    /** See @ref Type_Array_Math */
    const FloatM3D operator - (const FloatM &) const;   // subtraction
    /** See @ref Type_Array_Math */
    const FloatM3D operator - (const FloatS3D &) const; // subtraction
    /** See @ref Type_Array_Math */
    const FloatM3D operator - (const FloatM3D &) const; // subtraction
    /** See @ref Type_Array_Math */
    const FloatM3D operator * (double) const;           // multiplication
    /** See @ref Type_Array_Math */
    const FloatM3D operator * (const FloatM &) const;   // multiplication
    /** See @ref Type_Array_Math */
    const FloatM3D operator * (const FloatS3D &) const; // multiplication
    /** See @ref Type_Array_Math */
    const FloatM3D operator * (const FloatM3D &) const; // multiplication
    /** See @ref Type_Array_Math */
    const FloatM3D operator / (double) const;           // division
    /** See @ref Type_Array_Math */
    const FloatM3D operator / (const FloatM &) const;   // division
    /** See @ref Type_Array_Math */
    const FloatM3D operator / (const FloatS3D &) const; // division
    /** See @ref Type_Array_Math */
    const FloatM3D operator / (const FloatM3D &) const; // division
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (double) const;                    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatM &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatS3D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatM3D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (double) const;                    // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatM &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatS3D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatM3D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (double) const;                     // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatM &) const;             // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatS3D &) const;           // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const FloatM3D &) const;           // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (double) const;                    // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatM &) const;            // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatS3D &) const;          // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const FloatM3D &) const;          // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (double) const;                     // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatM &) const;             // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatS3D &) const;           // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const FloatM3D &) const;           // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (double) const;                    // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatM &) const;            // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatS3D &) const;          // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const FloatM3D &) const;          // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    FloatM3D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    FloatM3D &operator = (double);                      // equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator = (const FloatM &);              // equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator = (const FloatS3D &);            // equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator = (const FloatM3D &);            // equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator = (const FloatM2D &);            // equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    FloatM3D &operator = (const double (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    /** See @ref Type_Array_Assign */
    FloatM3D &operator += (double);                     // plus equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator += (const FloatM &);             // plus equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator += (const FloatS3D &);           // plus equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator += (const FloatM3D &);           // plus equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator -= (double);                     // minus equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator -= (const FloatM &);             // minus equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator -= (const FloatS3D &);           // minus equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator -= (const FloatM3D &);           // minus equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator *= (double);                     // times equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator *= (const FloatM &);             // times equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator *= (const FloatS3D &);           // times equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator *= (const FloatM3D &);           // times equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator /= (double);                     // divide equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator /= (const FloatM &);             // divide equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator /= (const FloatS3D &);           // divide equal
    /** See @ref Type_Array_Assign */
    FloatM3D &operator /= (const FloatM3D &);           // divide equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntM3D () const;                     // get a Int back
    /** See @ref Type_Array_Cast */
    operator const UnsignedM3D () const;                // get an Unsigned back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    /** See @ref Type_Float_SetUnitsIf */
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    /** See @ref Type_Float_SetUnits */
    void SetUnits(const StringS &);                     // program user units for variable
    /** See @ref Type_Float_GetUnits */
    const StringS GetUnits() const;                     // read back user units
    /** See @ref Type_Float_SetUnitR */
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    /** See @ref Type_Float_GetUnitR */
    double GetUnitRange() const;                        // get the fixed range back out
    /** See @ref Type_Float_SetP */
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    /** See @ref Type_Float_GetP */
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    FloatM3D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    FloatM3D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    FloatM3DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    FloatM3DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, double val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const FloatM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, const FloatM2D &val);
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, const FloatM1D &val);
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, int index1, const FloatM &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatM3D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatM3D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatM3D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatM3D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatM3D &) const;

    // returns array of double representing the test 
    // for equal
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(const FloatS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(const FloatM3D &) const;
    // returns array of double representing the test 
    // for not equal
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(const FloatS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(const FloatM3D &) const;
    // returns array of double representing the test 
    // for less than
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(const FloatS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(const FloatM3D &) const;
    // returns array of double representing the test 
    // for less than or equal
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(const FloatS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(const FloatM3D &) const;
    // returns array of double representing the test 
    // for greater than
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(const FloatS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(const FloatM3D &) const;
    // returns array of double representing the test 
    // for greater than or equal
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(double) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(const FloatM &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(const FloatS3D &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(const FloatM3D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const FloatM3D &);

    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
protected:
    explicit FloatM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, size_t, const double *);
};
/** @} */

// ***************************************************************************** 
// FloatSLIter class - iterator class for FloatSL class

class FloatSL;                                          // forward reference

/** @defgroup FloatSL Site-Less (single-valued) List
@{
@ingroup Float_Arrays
*/
/** @brief Iterator for FloatS List */
class FloatSLIter
{
public:
    /** See @ref Type_Iter_Const */
    FloatSLIter();
    /** See @ref Type_Iter_Const */
    FloatSLIter(const FloatSLIter &);
    /** See @ref Type_Iter_Const */
    ~FloatSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    FloatSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    FloatSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    FloatSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    FloatSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const FloatSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const FloatSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    FloatSLIter &operator = (const FloatSLIter &);      // copy another iterator
    /** See @ref Type_Iter_Const */
    FloatSLIter &operator = (FloatSL &);                // iterator for read / write
    /** See @ref Type_Iter_Const */
    FloatSLIter &operator = (const FloatSL &);          // iterator for read only
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    double &operator * ();                              // access for read / write
    /** See @ref Type_Iter_Traversal */
    double operator * () const;                         // access for read only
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
// FloatSL class

/** @brief Class for FloatS List */
class FloatSL : public BasicVar
{
public:
    // Administration
    /** See @ref Type_List_Constr */
    explicit FloatSL(int size = 0);                     // default and initialization constructor, size only
    /** See @ref Type_List_Constr */
    explicit FloatSL(int size, double val);             // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    explicit FloatSL(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref Type_List_Constr */
    FloatSL(const FloatSL &);                           // copy constructor
    /** See @ref Type_List_Constr */
    explicit FloatSL(const StringS &);                  // Expr constructor
    /** See @ref Type_List_Constr */
    ~FloatSL();                                         // destructor
    // Special operators
    /** See @ref Type_List_Index */
    double &operator [] (int index);                    // read write access
    /** See @ref Type_List_Index */
    double operator [] (int index) const;               // read only
    // List operators
    /** See @ref Type_List_QOper */
    const FloatSL operator + (double) const;            // add number to end of copied list
    /** See @ref Type_List_QOper */
    const FloatSL operator + (const FloatSL &) const;   // add specified list to end copied of list
    /** See @ref Type_List_QOper */
    const FloatSL operator - (double) const;            // remove number from list
    /** See @ref Type_List_QOper */
    const FloatSL operator - (const FloatSL &) const;   // remove specified list from list
    // Conditional operators
    /** See @ref Type_List_Compare */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator == (double) const;                    // logical equal
    /** See @ref Type_List_Compare */
    bool operator == (const FloatSL &) const;           // logical equal
    /** See @ref Type_List_Compare */
    bool operator != (double) const;                    // logical not equal
    /** See @ref Type_List_Compare */
    bool operator != (const FloatSL &) const;           // logical not equal
    /** See @ref Type_List_Compare */
    bool operator < (double) const;                     // logical less than
    /** See @ref Type_List_Compare */
    bool operator < (const FloatSL &) const;            // logical less than
    /** See @ref Type_List_Compare */
    bool operator <= (double) const;                    // logical less than or equal
    /** See @ref Type_List_Compare */
    bool operator <= (const FloatSL &) const;           // logical less than or equal
    /** See @ref Type_List_Compare */
    bool operator > (double) const;                     // logical greater than
    /** See @ref Type_List_Compare */
    bool operator > (const FloatSL &) const;            // logical greater than
    /** See @ref Type_List_Compare */
    bool operator >= (double) const;                    // logical greater than or equal
    /** See @ref Type_List_Compare */
    bool operator >= (const FloatSL &) const;           // logical greater than or equal
    // Assignment operators
    /** See @ref Type_List_Assign */
    FloatSL &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref Type_List_Assign */
    FloatSL &operator = (double);                       // all elements equal
    /** See @ref Type_List_Assign */
    FloatSL &operator = (const FloatSL &);              // equal
    /** See @ref Type_List_Assign */
    FloatSL &operator = (const StringS &);              // Expr equal
    /** See @ref Type_List_Assign */
    FloatSL &operator += (double);                      // add number to end of list
    /** See @ref Type_List_Assign */
    FloatSL &operator += (const FloatSL &);             // add specified list to end of list
    /** See @ref Type_List_Assign */
    FloatSL &operator -= (double);                      // remove number from list
    /** See @ref Type_List_Assign */
    FloatSL &operator -= (const FloatSL &);             // remove specified list from list
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntSL () const;                      // get an Int list back
    /** See @ref Type_Array_Cast */
    operator const UnsignedSL () const;                 // get an Unsigned list back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    /** See @ref Type_Float_SetUnitsIf */
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    /** See @ref Type_Float_SetUnits */
    void SetUnits(const StringS &);                     // program user units for variable
    /** See @ref Type_Float_GetUnits */
    const StringS GetUnits() const;                     // read back user units
    /** See @ref Type_Float_SetUnitR */
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    /** See @ref Type_Float_GetUnitR */
    double GetUnitRange() const;                        // get the fixed range back out
    /** See @ref Type_Float_SetP */
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    /** See @ref Type_Float_GetP */
    int GetPrecision() const;                           // get the precision back out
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
    const IntS Find(const FloatS &val, int position = 0) const;
    // reverse find, search from end toward beginning.
    /** See @ref Type_List_Find */
    const IntS RFind(const FloatS &val, int position = -1) const;
    // count the number of instances found
    /** See @ref Type_List_Count */
    const IntS Count(const FloatS &val) const;
    // push a number or list to the front of the list
    /** See @ref Type_List_PushFront */
    void PushFront(double);
    /** See @ref Type_List_PushFront */
    void PushFront(const FloatSL &);
    // pop a number from the front of the list
    /** See @ref Type_List_PopFront */
    const FloatS PopFront();
    // access the first element in list
    /** See @ref Type_List_Front */
    const FloatS Front() const;
    // push a number or list to the end of the list
    /** See @ref Type_List_PushBack */
    void PushBack(double);
    /** See @ref Type_List_PushBack */
    void PushBack(const FloatSL &);
    // pop a number from the end of the list
    /** See @ref Type_List_PopBack */
    const FloatS PopBack();
    // access the last element in list
    /** See @ref Type_List_Back */
    const FloatS Back() const;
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
    void Resize(int size, double val, SV_CONTENT content = SV_CONTENT_LOSE);
    // Get an instance of an iterator for this array
    /** See @ref Type_Iter_Traversal */
    const FloatSLIter Begin();                          // read / write version
    /** See @ref Type_Iter_Traversal */
    const FloatSLIter Begin() const;                    // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const FloatSLIter RBegin();                         // read / write version
    /** See @ref Type_Iter_Traversal */
    const FloatSLIter RBegin() const;                   // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatSL &) const;
    // returns true if value is not contained within the elements.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatSL &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatSL &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatSL &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatSL &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(double) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatSL &) const;

    friend class FloatSLIter;
    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_LIST_S;
protected:
    explicit FloatSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// FloatML class

/** @defgroup FloatML Multisite List
@{
@ingroup Float_Arrays
*/
/** @brief Class for FloatM List */
class FloatML : public BasicVar
{
public:
    // Administration
    /** See @ref Type_List_Constr */
    explicit FloatML(int size = 0);                     // default and initialization constructor, size only
    /** See @ref Type_List_Constr */
    explicit FloatML(int size, double val);             // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    explicit FloatML(int size, const FloatM &);         // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    FloatML(const FloatSL &);                           // initialization constructor
    /** See @ref Type_List_Constr */
    explicit FloatML(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref Type_List_Constr */
    FloatML(const FloatML &);                           // copy constructor
    /** See @ref Type_List_Constr */
    FloatML(const StringS &);                           // Expr constructor
    /** See @ref Type_List_Constr */
    ~FloatML();                                         // destructor

    // Special operators
    /** See @ref Type_List_Index */
    FloatSLRef operator [] (SITE);                        // access to data on specified site
    /** See @ref Type_List_Index */
    const FloatSL operator [] (SITE) const;             // safe access version for reading
    /** See @ref Type_List_Index */
    const FloatM operator [] (int) const;               // multisite data read, can't be used to write
    // List operators
    /** See @ref Type_List_QOper */
    const FloatML operator + (double) const;            // add number to end of list on each site
    /** See @ref Type_List_QOper */
    const FloatML operator + (const FloatM &) const;    // add number to end of list on each site
    /** See @ref Type_List_QOper */
    const FloatML operator + (const FloatSL &) const;   // add specified list to end of list on each site
    /** See @ref Type_List_QOper */
    const FloatML operator + (const FloatML &) const;   // add per site lists to end
    /** See @ref Type_List_QOper */
    const FloatML operator - (double) const;            // remove number from list on each site
    /** See @ref Type_List_QOper */
    const FloatML operator - (const FloatM &) const;    // remove number from list on each site
    /** See @ref Type_List_QOper */
    const FloatML operator - (const FloatSL &) const;   // remove specified list from list on each site
    /** See @ref Type_List_QOper */
    const FloatML operator - (const FloatML &) const;   // remove per site lists from list
    // Conditional operators
    /** See @ref Type_List_Compare */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator == (double) const;                    // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator == (const FloatSL &) const;           // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator == (const FloatML &) const;           // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator != (double) const;                    // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator != (const FloatSL &) const;           // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator != (const FloatML &) const;           // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator < (double) const;                     // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator < (const FloatSL &) const;            // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator < (const FloatML &) const;            // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator <= (double) const;                    // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator <= (const FloatSL &) const;           // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator <= (const FloatML &) const;           // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator > (double) const;                     // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator > (const FloatSL &) const;            // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator > (const FloatML &) const;            // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator >= (double) const;                    // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator >= (const FloatSL &) const;           // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator >= (const FloatML &) const;           // each site equal to specified list
    // Assignment operators
    /** See @ref Type_List_Assign */
    FloatML &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref Type_List_Assign */
    FloatML &operator = (double);                       // equal
    /** See @ref Type_List_Assign */
    FloatML &operator = (const FloatM &);               // equal
    /** See @ref Type_List_Assign */
    FloatML &operator = (const FloatSL &);              // equal
    /** See @ref Type_List_Assign */
    FloatML &operator = (const FloatML &);              // equal
    /** See @ref Type_List_Assign */
    FloatML &operator = (const StringS &);              // Expr equal
    /** See @ref Type_List_Assign */
    FloatML &operator += (double);                      // plus equal
    /** See @ref Type_List_Assign */
    FloatML &operator += (const FloatM &);              // plus equal
    /** See @ref Type_List_Assign */
    FloatML &operator += (const FloatSL &);             // plus equal
    /** See @ref Type_List_Assign */
    FloatML &operator += (const FloatML &);             // plus equal
    /** See @ref Type_List_Assign */
    FloatML &operator -= (double);                      // minus equal
    /** See @ref Type_List_Assign */
    FloatML &operator -= (const FloatM &);              // minus equal
    /** See @ref Type_List_Assign */
    FloatML &operator -= (const FloatSL &);             // minus equal
    /** See @ref Type_List_Assign */
    FloatML &operator -= (const FloatML &);             // minus equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntML () const;                      // get a Int list back
    /** See @ref Type_Array_Cast */
    operator const UnsignedML () const;                 // get an Unsigned list back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    /** See @ref Type_Float_SetUnitsIf */
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    /** See @ref Type_Float_SetUnits */
    void SetUnits(const StringS &);                     // program user units for variable
    /** See @ref Type_Float_GetUnits */
    const StringS GetUnits() const;                     // read back user units
    /** See @ref Type_Float_SetUnitR */
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    /** See @ref Type_Float_GetUnitR */
    double GetUnitRange() const;                        // get the fixed range back out
    /** See @ref Type_Float_SetP */
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    /** See @ref Type_Float_GetP */
    int GetPrecision() const;                           // get the precision back out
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
    const IntM Find(const FloatM &val) const;
    /** See @ref Type_List_Find */
    const IntM Find(const FloatM &val, const IntM &position) const;
    // reverse find, search from end toward beginning.
    /** See @ref Type_List_Find */
    const IntM RFind(const FloatM &val) const;
    /** See @ref Type_List_Find */
    const IntM RFind(const FloatM &val, const IntM &position) const;
    // count the number of instances found
    /** See @ref Type_List_Count */
    const IntM Count(const FloatM &val) const;

    // push a number or list to the front of the list
    /** See @ref Type_List_PushFront */
    void PushFront(double);
    /** See @ref Type_List_PushFront */
    void PushFront(const FloatM &);
    /** See @ref Type_List_PushFront */
    void PushFront(const FloatSL &);
    /** See @ref Type_List_PushFront */
    void PushFront(const FloatML &);
    // pop a number from the front of the list
    /** See @ref Type_List_PopFront */
    const FloatM PopFront();
    // access the first element in list
    /** See @ref Type_List_Front */
    const FloatM Front() const;
    // push a number or list to the end of the list
    /** See @ref Type_List_PushBack */
    void PushBack(double);
    /** See @ref Type_List_PushBack */
    void PushBack(const FloatM &);
    /** See @ref Type_List_PushBack */
    void PushBack(const FloatSL &);
    /** See @ref Type_List_PushBack */
    void PushBack(const FloatML &);
    // pop a number from the end of the list
    /** See @ref Type_List_PopBack */
    const FloatM PopBack();
    // access the last element in list
    /** See @ref Type_List_Back */
    const FloatM Back() const;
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
    void Resize(int size, double val, SV_CONTENT content = SV_CONTENT_LOSE);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatM &, SV_CONTENT content = SV_CONTENT_LOSE);

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(double) const;
    /** See @ref Type_Site_Compare */
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(double) const;
    /** See @ref Type_Site_Compare */
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(double) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(double) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(double) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(double) const;

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatSL &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatSL &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatSL &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatSL &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatSL &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatSL &) const;

    // returns true if value in any site is equal to same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatML &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatML &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const FloatML &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const FloatML &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const FloatML &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const FloatML &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM Equal(const FloatSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM Equal(const FloatML &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM NotEqual(const FloatSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM NotEqual(const FloatML &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    /** See @ref Type_Array_Compare */
    const BoolM Less(const FloatSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM Less(const FloatML &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM LessOrEqual(const FloatSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM LessOrEqual(const FloatML &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    /** See @ref Type_Array_Compare */
    const BoolM Greater(const FloatSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM Greater(const FloatML &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM GreaterOrEqual(const FloatSL &) const;
    /** See @ref Type_Array_Compare */
    const BoolM GreaterOrEqual(const FloatML &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const FloatML &);

    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_LIST_M;
protected:
    explicit FloatML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfFloatSIter class - Read / Write data iterator class for ArrayOfFloatS class.

class ArrayOfFloatS;                                    // forward reference

/** @defgroup FloatArrayOfS ArrayOf Site-Less (single-valued)
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for ArrayOf FloatS */
class RWArrayOfFloatSIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatSIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatSIter(const RWArrayOfFloatSIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfFloatSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfFloatSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfFloatSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatSIter &operator = (const RWArrayOfFloatSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatSIter &operator = (ArrayOfFloatS &);  // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatS &operator * ();                              // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatS operator * () const;                   // access for read only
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
// RArrayOfFloatSIter class - Read only data iterator class for ArrayOfFloatS class.

/** @brief Read-only iterator for ArrayOf FloatS */
class RArrayOfFloatSIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSIter();
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSIter(const RArrayOfFloatSIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSIter(const RWArrayOfFloatSIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfFloatSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfFloatSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfFloatSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSIter &operator = (const RArrayOfFloatSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSIter &operator = (const RWArrayOfFloatSIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSIter &operator = (const ArrayOfFloatS &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatS operator * () const;                   // access for read only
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
// ArrayOfFloatS class

/** @brief Class for ArrayOf FloatS */
class ArrayOfFloatS : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS(int size = 0);               // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS(int size, const FloatS &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS(const MagicVar &);                    // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS(ArrayOfFloatS &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfFloatS(const ArrayOfFloatS &);               // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfFloatS();                                   // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatS &operator [] (int);                          // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatS operator [] (int) const;               // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatS &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfFloatS &) const;     // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatS &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfFloatS &) const;     // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfFloatS &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfFloatS &operator = (const FloatS &);         // equal
    /** See @ref Type_Array_Const */
    ArrayOfFloatS &operator = (const ArrayOfFloatS &);  // equal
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
    const ArrayOfFloatS Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfFloatS Slice(int start, int end);            // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatSIter Begin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatSIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatSIter RBegin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatSIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfFloatS &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatS &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfFloatS &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const FloatS &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfFloatS &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const FloatS &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfFloatS &) const;

    friend class RWArrayOfFloatSIter;
    friend class RArrayOfFloatSIter;
protected:
    explicit ArrayOfFloatS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfFloatMIter class - Read / Write data iterator class for ArrayOfFloatM class.

class ArrayOfFloatM;                                    // forward reference

/** @defgroup FloatMArrayOf ArrayOf Multisite
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for ArrayOf FloatM */
class RWArrayOfFloatMIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatMIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatMIter(const RWArrayOfFloatMIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfFloatMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfFloatMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfFloatMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatMIter &operator = (const RWArrayOfFloatMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatMIter &operator = (ArrayOfFloatM &);  // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatM &operator * ();                              // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatM operator * () const;                   // access for read only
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
// RArrayOfFloatMIter class - Read only data iterator class for ArrayOfFloatM class.

/** @brief Read-only iterator for ArrayOf FloatM */
class RArrayOfFloatMIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMIter();
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMIter(const RArrayOfFloatMIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMIter(const RWArrayOfFloatMIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfFloatMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfFloatMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfFloatMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMIter &operator = (const RArrayOfFloatMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMIter &operator = (const RWArrayOfFloatMIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMIter &operator = (const ArrayOfFloatM &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatM operator * () const;                   // access for read only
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
// ArrayOfFloatM class

/** @brief Class for ArrayOf FloatM */
class ArrayOfFloatM : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM(int size = 0);               // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM(int size, const FloatM &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM(const MagicVar &);                    // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM(ArrayOfFloatM &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfFloatM(const ArrayOfFloatM &);               // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfFloatM();                                   // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatM &operator [] (int);                          // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatM operator [] (int) const;               // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatM &) const;            // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfFloatM &) const;     // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatM &) const;            // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfFloatM &) const;     // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    ArrayOfFloatM &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    ArrayOfFloatM &operator = (const FloatM &);         // equal
    /** See @ref Type_Array_Assign */
    ArrayOfFloatM &operator = (const ArrayOfFloatM &);  // equal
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
    const ArrayOfFloatM Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfFloatM Slice(int start, int end);            // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatMIter Begin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatMIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatMIter RBegin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatMIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfFloatM &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatM &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfFloatM &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const FloatM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfFloatM &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const FloatM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfFloatM &) const;

    friend class RWArrayOfFloatMIter;
    friend class RArrayOfFloatMIter;
protected:
    explicit ArrayOfFloatM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfFloatS1DIter class - Read / Write data iterator class for ArrayOfFloatS1D class.

/** @brief Class for ArrayOf FloatS1D */
class ArrayOfFloatS1D;                                  // forward reference

/** @defgroup FloatArrayOfS1D ArrayOf Site-Less (single-valued) 1-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for ArrayOf FloatS1D */
class RWArrayOfFloatS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS1DIter(const RWArrayOfFloatS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfFloatS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfFloatS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfFloatS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS1DIter &operator = (const RWArrayOfFloatS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS1DIter &operator = (ArrayOfFloatS1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatS1D &operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatS1D operator * () const;                 // access for read only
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
// RArrayOfFloatS1DIter class - Read only data iterator class for ArrayOfFloatS1D class.

/** @brief Read-only iterator for ArrayOf FloatS1D */
class RArrayOfFloatS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS1DIter(const RArrayOfFloatS1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS1DIter(const RWArrayOfFloatS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfFloatS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfFloatS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfFloatS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS1DIter &operator = (const RArrayOfFloatS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS1DIter &operator = (const RWArrayOfFloatS1DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS1DIter &operator = (const ArrayOfFloatS1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatS1D operator * () const;                 // access for read only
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
// ArrayOfFloatS1D class

/** @brief Class for ArrayOf FloatS1D */
class ArrayOfFloatS1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS1D(int size = 0);             // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS1D(int size, const FloatS1D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS1D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS1D(ArrayOfFloatS1D &);        // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfFloatS1D(const ArrayOfFloatS1D &);           // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfFloatS1D();                                 // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatS1D &operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatS1D operator [] (int) const;             // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatS1D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfFloatS1D &) const;   // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatS1D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfFloatS1D &) const;   // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfFloatS1D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfFloatS1D &operator = (const FloatS1D &);     // equal
    /** See @ref Type_Array_Const */
    ArrayOfFloatS1D &operator = (const ArrayOfFloatS1D &);    // equal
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
    const ArrayOfFloatS1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfFloatS1D Slice(int start, int end);          // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatS1DIter Begin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatS1DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatS1DIter RBegin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatS1DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfFloatS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfFloatS1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const FloatS1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfFloatS1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const FloatS1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfFloatS1D &) const;

    friend class RWArrayOfFloatS1DIter;
    friend class RArrayOfFloatS1DIter;
protected:
    explicit ArrayOfFloatS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfFloatM1DIter class - Read / Write data iterator class for ArrayOfFloatM1D class.

class ArrayOfFloatM1D;                                  // forward reference

/** @defgroup FloatArrayOfM1D ArrayOf Multisite 1-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for ArrayOf FloatM1D */
class RWArrayOfFloatM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM1DIter(const RWArrayOfFloatM1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfFloatM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfFloatM1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfFloatM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM1DIter &operator = (const RWArrayOfFloatM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM1DIter &operator = (ArrayOfFloatM1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatM1D &operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatM1D operator * () const;                 // access for read only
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
// RArrayOfFloatM1DIter class - Read only data iterator class for ArrayOfFloatM1D class.

/** @brief Read-only iterator for ArrayOf FloatM1D */
class RArrayOfFloatM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM1DIter(const RArrayOfFloatM1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM1DIter(const RWArrayOfFloatM1DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfFloatM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfFloatM1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfFloatM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM1DIter &operator = (const RArrayOfFloatM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM1DIter &operator = (const RWArrayOfFloatM1DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM1DIter &operator = (const ArrayOfFloatM1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatM1D operator * () const;                 // access for read only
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
// ArrayOfFloatM1D class

/** @brief Class for ArrayOf FloatM1D */
class ArrayOfFloatM1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM1D(int size = 0);             // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM1D(int size, const FloatM1D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM1D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM1D(ArrayOfFloatM1D &);        // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfFloatM1D(const ArrayOfFloatM1D &);           // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfFloatM1D();                                 // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatM1D &operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatM1D operator [] (int) const;             // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatM1D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfFloatM1D &) const;   // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatM1D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfFloatM1D &) const;   // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfFloatM1D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfFloatM1D &operator = (const FloatM1D &);     // equal
    /** See @ref Type_Array_Const */
    ArrayOfFloatM1D &operator = (const ArrayOfFloatM1D &);    // equal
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
    const ArrayOfFloatM1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfFloatM1D Slice(int start, int end);          // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatM1DIter Begin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatM1DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatM1DIter RBegin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatM1DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatM1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfFloatM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatM1D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfFloatM1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const FloatM1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfFloatM1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const FloatM1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfFloatM1D &) const;

    friend class RWArrayOfFloatM1DIter;
    friend class RArrayOfFloatM1DIter;
protected:
    explicit ArrayOfFloatM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfFloatSLIter class - Read / Write data iterator class for ArrayOfFloatSL class.

class ArrayOfFloatSL;                                   // forward reference

/** @defgroup FloatArrayOfSL ArrayOf Site-Less (single-valued) List
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for ArrayOf FloatS List */
class RWArrayOfFloatSLIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatSLIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatSLIter(const RWArrayOfFloatSLIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfFloatSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfFloatSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfFloatSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatSLIter &operator = (const RWArrayOfFloatSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatSLIter &operator = (ArrayOfFloatSL &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatSL &operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatSL operator * () const;                  // access for read only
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
// RArrayOfFloatSLIter class - Read only data iterator class for ArrayOfFloatSL class.

/** @brief Read-only iterator for ArrayOf FloatS List */
class RArrayOfFloatSLIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSLIter();
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSLIter(const RArrayOfFloatSLIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSLIter(const RWArrayOfFloatSLIter &);
    ~RArrayOfFloatSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfFloatSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfFloatSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSLIter &operator = (const RArrayOfFloatSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSLIter &operator = (const RWArrayOfFloatSLIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatSLIter &operator = (const ArrayOfFloatSL &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatSL operator * () const;                  // access for read only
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
// ArrayOfFloatSL class

/** @brief Class for ArrayOf FloatS List */
class ArrayOfFloatSL : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatSL(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatSL(int size, const FloatSL &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatSL(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatSL(ArrayOfFloatSL &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfFloatSL(const ArrayOfFloatSL &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfFloatSL();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatSL &operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatSL operator [] (int) const;              // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatSL &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfFloatSL &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatSL &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfFloatSL &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfFloatSL &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfFloatSL &operator = (const FloatSL &);       // equal
    /** See @ref Type_Array_Const */
    ArrayOfFloatSL &operator = (const ArrayOfFloatSL &);    // equal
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
    const ArrayOfFloatSL Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfFloatSL Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatSL &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatSLIter Begin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatSLIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatSLIter RBegin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatSLIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatSL &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfFloatSL &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatSL &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfFloatSL &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const FloatSL &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfFloatSL &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const FloatSL &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfFloatSL &) const;

    friend class RWArrayOfFloatSLIter;
    friend class RArrayOfFloatSLIter;
protected:
    explicit ArrayOfFloatSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfFloatMLIter class - Read / Write data iterator class for ArrayOfFloatML class.

class ArrayOfFloatML;                                   // forward reference

/** @defgroup FloatArrayOfML ArrayOf Multisite List
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for ArrayOf FloatM List */
class RWArrayOfFloatMLIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatMLIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatMLIter(const RWArrayOfFloatMLIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfFloatMLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatMLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfFloatMLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfFloatMLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatMLIter &operator = (const RWArrayOfFloatMLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatMLIter &operator = (ArrayOfFloatML &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatML &operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatML operator * () const;                  // access for read only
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
// RArrayOfFloatMLIter class - Read only data iterator class for ArrayOfFloatML class.

/** @brief Read-only iterator for ArrayOf FloatM List */
class RArrayOfFloatMLIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMLIter();
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMLIter(const RArrayOfFloatMLIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMLIter(const RWArrayOfFloatMLIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfFloatMLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatMLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfFloatMLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfFloatMLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMLIter &operator = (const RArrayOfFloatMLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMLIter &operator = (const RWArrayOfFloatMLIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatMLIter &operator = (const ArrayOfFloatML &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatML operator * () const;                  // access for read only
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
// ArrayOfFloatML class

/** @brief Class for ArrayOf FloatM List */
class ArrayOfFloatML : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatML(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatML(int size, const FloatML &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatML(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatML(ArrayOfFloatML &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfFloatML(const ArrayOfFloatML &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfFloatML();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatML &operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatML operator [] (int) const;              // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatML &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfFloatML &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatML &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfFloatML &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfFloatML &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfFloatML &operator = (const FloatML &);       // equal
    /** See @ref Type_Array_Const */
    ArrayOfFloatML &operator = (const ArrayOfFloatML &);    // equal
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
    const ArrayOfFloatML Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfFloatML Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatML &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatMLIter Begin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatMLIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatMLIter RBegin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatMLIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatML &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfFloatML &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatML &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfFloatML &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const FloatML &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfFloatML &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const FloatML &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfFloatML &) const;

    friend class RWArrayOfFloatMLIter;
    friend class RArrayOfFloatMLIter;
protected:
    explicit ArrayOfFloatML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfFloatS2DIter class - Read / Write data iterator class for ArrayOfFloatS2D class.

class ArrayOfFloatS2D;                                  // forward reference

/** @defgroup FloatArrayOfS2D ArrayOf Site-Less (single-valued) 2-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for ArrayOf FloatS2D */
class RWArrayOfFloatS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS2DIter(const RWArrayOfFloatS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfFloatS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfFloatS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfFloatS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS2DIter &operator = (const RWArrayOfFloatS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS2DIter &operator = (ArrayOfFloatS2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatS2D &operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatS2D operator * () const;                 // access for read only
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
// RArrayOfFloatS2DIter class - Read only data iterator class for ArrayOfFloatS2D class.

/** @brief Read-only iterator for ArrayOf FloatS2D */
class RArrayOfFloatS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS2DIter(const RArrayOfFloatS2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS2DIter(const RWArrayOfFloatS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfFloatS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfFloatS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfFloatS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS2DIter &operator = (const RArrayOfFloatS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS2DIter &operator = (const RWArrayOfFloatS2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS2DIter &operator = (const ArrayOfFloatS2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatS2D operator * () const;                 // access for read only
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
// ArrayOfFloatS2D class

/** @brief Class for ArrayOf FloatS2D */
class ArrayOfFloatS2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS2D(int size = 0);             // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS2D(int size, const FloatS2D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS2D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS2D(ArrayOfFloatS2D &);        // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfFloatS2D(const ArrayOfFloatS2D &);           // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfFloatS2D();                                 // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatS2D &operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatS2D operator [] (int) const;             // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatS2D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfFloatS2D &) const;   // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatS2D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfFloatS2D &) const;   // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfFloatS2D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfFloatS2D &operator = (const FloatS2D &);     // equal
    /** See @ref Type_Array_Const */
    ArrayOfFloatS2D &operator = (const ArrayOfFloatS2D &);    // equal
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
    const ArrayOfFloatS2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfFloatS2D Slice(int start, int end);          // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatS2DIter Begin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatS2DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatS2DIter RBegin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatS2DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfFloatS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfFloatS2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const FloatS2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfFloatS2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const FloatS2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfFloatS2D &) const;

    friend class RWArrayOfFloatS2DIter;
    friend class RArrayOfFloatS2DIter;
protected:
    explicit ArrayOfFloatS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfFloatM2DIter class - Read / Write data iterator class for ArrayOfFloatM2D class.

class ArrayOfFloatM2D;                                  // forward reference

/** @defgroup FloatArrayOfM2D ArrayOf Multisite 2-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for ArrayOf FloatM2D */
class RWArrayOfFloatM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM2DIter(const RWArrayOfFloatM2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfFloatM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Const */
    bool operator == (const RWArrayOfFloatM2DIter &) const;
    /** See @ref Type_Iter_Const */
    bool operator != (const RWArrayOfFloatM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM2DIter &operator = (const RWArrayOfFloatM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM2DIter &operator = (ArrayOfFloatM2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatM2D &operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatM2D operator * () const;                 // access for read only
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
// RArrayOfFloatM2DIter class - Read only data iterator class for ArrayOfFloatM2D class.

/** @brief Read-only iterator for ArrayOf FloatM2D */
class RArrayOfFloatM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM2DIter(const RArrayOfFloatM2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM2DIter(const RWArrayOfFloatM2DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfFloatM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfFloatM2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfFloatM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM2DIter &operator = (const RArrayOfFloatM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM2DIter &operator = (const RWArrayOfFloatM2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM2DIter &operator = (const ArrayOfFloatM2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatM2D operator * () const;                 // access for read only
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
// ArrayOfFloatM2D class

/** @brief Class for ArrayOf FloatM2D */
class ArrayOfFloatM2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM2D(int size = 0);             // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM2D(int size, const FloatM2D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM2D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM2D(ArrayOfFloatM2D &);        // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfFloatM2D(const ArrayOfFloatM2D &);           // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfFloatM2D();                                 // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatM2D &operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatM2D operator [] (int) const;             // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatM2D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfFloatM2D &) const;   // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatM2D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfFloatM2D &) const;   // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfFloatM2D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfFloatM2D &operator = (const FloatM2D &);     // equal
    /** See @ref Type_Array_Const */
    ArrayOfFloatM2D &operator = (const ArrayOfFloatM2D &);    // equal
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
    const ArrayOfFloatM2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfFloatM2D Slice(int start, int end);          // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatM2DIter Begin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatM2DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatM2DIter RBegin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatM2DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatM2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfFloatM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatM2D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfFloatM2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const FloatM2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfFloatM2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const FloatM2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfFloatM2D &) const;

    friend class RWArrayOfFloatM2DIter;
    friend class RArrayOfFloatM2DIter;
protected:
    explicit ArrayOfFloatM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} end FloatArrayOfM2D */

// *****************************************************************************
// RWArrayOfFloatS3DIter class - Read / Write data iterator class for ArrayOfFloatS3D class.

class ArrayOfFloatS3D;                                  // forward reference

/** @defgroup FloatArrayOfS3D ArrayOf Site-Less (single-valued) 3-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for ArrayOf FloatS3D */
class RWArrayOfFloatS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS3DIter(const RWArrayOfFloatS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfFloatS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfFloatS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfFloatS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS3DIter &operator = (const RWArrayOfFloatS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatS3DIter &operator = (ArrayOfFloatS3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatS3D &operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatS3D operator * () const;                 // access for read only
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
// RArrayOfFloatS3DIter class - Read only data iterator class for ArrayOfFloatS3D class.

/** @brief Read-only iterator for ArrayOf FloatS3D */
class RArrayOfFloatS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS3DIter(const RArrayOfFloatS3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS3DIter(const RWArrayOfFloatS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfFloatS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfFloatS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfFloatS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS3DIter &operator = (const RArrayOfFloatS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS3DIter &operator = (const RWArrayOfFloatS3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatS3DIter &operator = (const ArrayOfFloatS3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatS3D operator * () const;                 // access for read only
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
// ArrayOfFloatS3D class

/** @brief Class for ArrayOf FloatS3D */
class ArrayOfFloatS3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS3D(int size = 0);             // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS3D(int size, const FloatS3D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS3D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatS3D(ArrayOfFloatS3D &);        // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfFloatS3D(const ArrayOfFloatS3D &);           // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfFloatS3D();                                 // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatS3D &operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatS3D operator [] (int) const;             // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatS3D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfFloatS3D &) const;   // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatS3D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfFloatS3D &) const;   // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfFloatS3D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfFloatS3D &operator = (const FloatS3D &);     // equal
    /** See @ref Type_Array_Const */
    ArrayOfFloatS3D &operator = (const ArrayOfFloatS3D &);    // equal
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
    const ArrayOfFloatS3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfFloatS3D Slice(int start, int end);          // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatS3DIter Begin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatS3DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatS3DIter RBegin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatS3DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfFloatS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfFloatS3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const FloatS3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfFloatS3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const FloatS3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfFloatS3D &) const;

    friend class RWArrayOfFloatS3DIter;
    friend class RArrayOfFloatS3DIter;
protected:
    explicit ArrayOfFloatS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfFloatM3DIter class - Read / Write data iterator class for ArrayOfFloatM3D class.

class ArrayOfFloatM3D;                                  // forward reference

/** @defgroup FloatArrayOfM3D ArrayOf Multisite 3-dimensional array
@{
@ingroup Float_Arrays
*/
/** @brief Read-write iterator for ArrayOf FloatM3D */
class RWArrayOfFloatM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM3DIter(const RWArrayOfFloatM3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfFloatM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfFloatM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Const */
    bool operator == (const RWArrayOfFloatM3DIter &) const;
    /** See @ref Type_Iter_Const */
    bool operator != (const RWArrayOfFloatM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM3DIter &operator = (const RWArrayOfFloatM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfFloatM3DIter &operator = (ArrayOfFloatM3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    FloatM3D &operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
    const FloatM3D operator * () const;                 // access for read only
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
// RArrayOfFloatM3DIter class - Read only data iterator class for ArrayOfFloatM3D class.

/** @brief Read-only iterator for ArrayOf FloatM3D */
class RArrayOfFloatM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM3DIter(const RArrayOfFloatM3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM3DIter(const RWArrayOfFloatM3DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfFloatM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfFloatM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfFloatM3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfFloatM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM3DIter &operator = (const RArrayOfFloatM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM3DIter &operator = (const RWArrayOfFloatM3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfFloatM3DIter &operator = (const ArrayOfFloatM3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const FloatM3D operator * () const;                 // access for read only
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
// ArrayOfFloatM3D class

/** @brief Class for ArrayOf FloatM3D */
class ArrayOfFloatM3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM3D(int size = 0);             // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM3D(int size, const FloatM3D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM3D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfFloatM3D(ArrayOfFloatM3D &);        // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfFloatM3D(const ArrayOfFloatM3D &);           // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfFloatM3D();                                 // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    FloatM3D &operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const FloatM3D operator [] (int) const;             // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const FloatM3D &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfFloatM3D &) const;   // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const FloatM3D &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfFloatM3D &) const;   // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfFloatM3D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfFloatM3D &operator = (const FloatM3D &);     // equal
    /** See @ref Type_Array_Const */
    ArrayOfFloatM3D &operator = (const ArrayOfFloatM3D &);    // equal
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
    const ArrayOfFloatM3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfFloatM3D Slice(int start, int end);          // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const FloatM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatM3DIter Begin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatM3DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfFloatM3DIter RBegin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfFloatM3DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const FloatM3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfFloatM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const FloatM3D &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfFloatM3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const FloatM3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfFloatM3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const FloatM3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfFloatM3D &) const;

    friend class RWArrayOfFloatM3DIter;
    friend class RArrayOfFloatM3DIter;
protected:
    explicit ArrayOfFloatM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} end FloatArrayOfM3D */

/** @} end Float_Arrays */

// Operators
FloatS operator + (double, const FloatS &);
FloatS operator - (double, const FloatS &);
FloatS operator * (double, const FloatS &);
FloatS operator / (double, const FloatS &);

FloatS operator + (double, const IntS &);
FloatS operator - (double, const IntS &);
FloatS operator * (double, const IntS &);
FloatS operator / (double, const IntS &);

FloatS operator + (double, const UnsignedS &);
FloatS operator - (double, const UnsignedS &);
FloatS operator * (double, const UnsignedS &);
FloatS operator / (double, const UnsignedS &);

FloatS operator + (int, const FloatS &);
FloatS operator - (int, const FloatS &);
FloatS operator * (int, const FloatS &);
FloatS operator / (int, const FloatS &);

FloatS operator + (unsigned, const FloatS &);
FloatS operator - (unsigned, const FloatS &);
FloatS operator * (unsigned, const FloatS &);
FloatS operator / (unsigned, const FloatS &);

FloatS operator + (const FloatS &, unsigned);
FloatS operator - (const FloatS &, unsigned);
FloatS operator * (const FloatS &, unsigned);
FloatS operator / (const FloatS &, unsigned);

FloatM operator + (double, const FloatM &);
FloatM operator - (double, const FloatM &);
FloatM operator * (double, const FloatM &);
FloatM operator / (double, const FloatM &);

FloatM operator + (double, const IntM &);
FloatM operator - (double, const IntM &);
FloatM operator * (double, const IntM &);
FloatM operator / (double, const IntM &);

FloatM operator + (double, const UnsignedM &);
FloatM operator - (double, const UnsignedM &);
FloatM operator * (double, const UnsignedM &);
FloatM operator / (double, const UnsignedM &);

FloatM operator + (int, const FloatM &);
FloatM operator - (int, const FloatM &);
FloatM operator * (int, const FloatM &);
FloatM operator / (int, const FloatM &);

FloatM operator + (unsigned, const FloatM &);
FloatM operator - (unsigned, const FloatM &);
FloatM operator * (unsigned, const FloatM &);
FloatM operator / (unsigned, const FloatM &);

FloatM operator + (const FloatM &, unsigned);
FloatM operator - (const FloatM &, unsigned);
FloatM operator * (const FloatM &, unsigned);
FloatM operator / (const FloatM &, unsigned);

FloatM operator + (const FloatS &, const FloatM &);
FloatM operator - (const FloatS &, const FloatM &);
FloatM operator * (const FloatS &, const FloatM &);
FloatM operator / (const FloatS &, const FloatM &);

// Cross-type operators
FloatS operator + (const UnsignedS &, const FloatS &);
FloatS operator - (const UnsignedS &, const FloatS &);
FloatS operator * (const UnsignedS &, const FloatS &);
FloatS operator / (const UnsignedS &, const FloatS &);

FloatS operator + (const FloatS &, const UnsignedS &);
FloatS operator - (const FloatS &, const UnsignedS &);
FloatS operator * (const FloatS &, const UnsignedS &);
FloatS operator / (const FloatS &, const UnsignedS &);

FloatM operator + (const FloatS &, const UnsignedM &);
FloatM operator - (const FloatS &, const UnsignedM &);
FloatM operator * (const FloatS &, const UnsignedM &);
FloatM operator / (const FloatS &, const UnsignedM &);


FloatS operator + (const IntS &, const FloatS &);
FloatS operator - (const IntS &, const FloatS &);
FloatS operator * (const IntS &, const FloatS &);
FloatS operator / (const IntS &, const FloatS &);

FloatS operator + (const FloatS &, const IntS &);
FloatS operator - (const FloatS &, const IntS &);
FloatS operator * (const FloatS &, const IntS &);
FloatS operator / (const FloatS &, const IntS &);

FloatM operator + (const FloatS &, const IntM &);
FloatM operator - (const FloatS &, const IntM &);
FloatM operator * (const FloatS &, const IntM &);
FloatM operator / (const FloatS &, const IntM &);


FloatM operator + (const UnsignedS &, const FloatM &);
FloatM operator - (const UnsignedS &, const FloatM &);
FloatM operator * (const UnsignedS &, const FloatM &);
FloatM operator / (const UnsignedS &, const FloatM &);

FloatM operator + (const FloatM &, const UnsignedS &);
FloatM operator - (const FloatM &, const UnsignedS &);
FloatM operator * (const FloatM &, const UnsignedS &);
FloatM operator / (const FloatM &, const UnsignedS &);


FloatM operator + (const IntS &, const FloatM &);
FloatM operator - (const IntS &, const FloatM &);
FloatM operator * (const IntS &, const FloatM &);
FloatM operator / (const IntS &, const FloatM &);

FloatM operator + (const FloatM &, const IntS &);
FloatM operator - (const FloatM &, const IntS &);
FloatM operator * (const FloatM &, const IntS &);
FloatM operator / (const FloatM &, const IntS &);


FloatM operator + (const UnsignedM &, const FloatM &);
FloatM operator - (const UnsignedM &, const FloatM &);
FloatM operator * (const UnsignedM &, const FloatM &);
FloatM operator / (const UnsignedM &, const FloatM &);

FloatM operator + (const FloatM &, const UnsignedM &);
FloatM operator - (const FloatM &, const UnsignedM &);
FloatM operator * (const FloatM &, const UnsignedM &);
FloatM operator / (const FloatM &, const UnsignedM &);


FloatM operator + (const IntM &, const FloatM &);
FloatM operator - (const IntM &, const FloatM &);
FloatM operator * (const IntM &, const FloatM &);
FloatM operator / (const IntM &, const FloatM &);

FloatM operator + (const FloatM &, const IntM &);
FloatM operator - (const FloatM &, const IntM &);
FloatM operator * (const FloatM &, const IntM &);
FloatM operator / (const FloatM &, const IntM &);

// Array template constructors
template<size_t DIM>
FloatS1D::FloatS1D(const double (&arr)[DIM]) : BasicVar(SV_FLOAT, SV_ARRAY_S1D)
{
    CResize(DIM,arr);
}

template<size_t DIM>
FloatM1D::FloatM1D(const double (&arr)[DIM]) : BasicVar(SV_FLOAT, SV_ARRAY_M1D)
{
    CResize(DIM,arr);
}

template<size_t DIM1, size_t DIM2>
FloatS2D::FloatS2D(const double (&arr)[DIM1][DIM2]) : BasicVar(SV_FLOAT, SV_ARRAY_S2D)
{
    CResize(DIM1,DIM2,reinterpret_cast<const double*>(arr));
}

template<size_t DIM1, size_t DIM2>
FloatM2D::FloatM2D(const double (&arr)[DIM1][DIM2]) : BasicVar(SV_FLOAT, SV_ARRAY_M2D)
{
    CResize(DIM1,DIM2,reinterpret_cast<const double*>(arr));
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
FloatS3D::FloatS3D(const double (&arr)[DIM1][DIM2][DIM3]) : BasicVar(SV_FLOAT, SV_ARRAY_S3D)
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const double*>(arr));
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
FloatM3D::FloatM3D(const double (&arr)[DIM1][DIM2][DIM3]) : BasicVar(SV_FLOAT, SV_ARRAY_M3D)
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const double*>(arr));
}

// Array template operators
template<size_t DIM>
FloatS1D &FloatS1D::operator = (const double (&arr)[DIM])
{
    CResize(DIM,arr);
    return *this;
}

template<size_t DIM>
FloatM1D & FloatM1D::operator =(const double (&arr)[DIM])
{
    CResize(DIM,arr);
    return *this;
}

template<size_t DIM1, size_t DIM2>
FloatS2D & FloatS2D::operator =(const double (&arr)[DIM1][DIM2])
{
    CResize(DIM1,DIM2,reinterpret_cast<const double*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2>
FloatM2D & FloatM2D::operator =(const double (&arr)[DIM1][DIM2])
{
    CResize(DIM1,DIM2,reinterpret_cast<const double*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
FloatS3D & FloatS3D::operator =(const double (&arr)[DIM1][DIM2][DIM3])
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const double*>(arr));
    return *this;
}

template<size_t DIM1, size_t DIM2, size_t DIM3>
FloatM3D & FloatM3D::operator =(const double (&arr)[DIM1][DIM2][DIM3])
{
    CResize(DIM1,DIM2,DIM3,reinterpret_cast<const double*>(arr));
    return *this;
}

} // namespace UTL

/** @} end Float */

