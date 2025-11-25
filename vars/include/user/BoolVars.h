#pragma once

#include "BasicVars.h"
#include "IterVars.h"


// ****************************** Unison ***************************************
// BoolVars.h
// Structured variable definitions for Bool classes.
// ****************************** Unison ***************************************

// ***************************************************************************** 
// BoolS class

/** @file
@brief Defines @ref Bool "Bool" structured variables */
/** @defgroup Bool Boolean
@{
@ingroup StructuredVariables
The following boolean scalar types are provided.

@starttable 
  @startrow
     @header{ Type }
     @header{ Acceptable values }
     @header{ Description }
  @endrow
  @startrow
     @cell{ BoolS }
     @cell{ true (1)\, false (0) }
     @cell{ Single-site bool. }
  @endrow
  @startrow
     @cell{ BoolM }
     @cell{ true (1)\, false (0) }
     @cell{ Multi-site bool. }
  @endrow
@endtable
*/

/** @defgroup BoolSM Boolean Site-less and Multisite
@{
@ingroup Bool
*/
namespace UTL {

/** @brief Class for BoolS */
class BoolS : public BasicVar
{
public:
    /** @defgroup Bool_INSTANTIATION Instantiation and Initialization
    @{
    @ingroup BoolSM
    */
    // Administration
    /** See @ref NNType_Constructors */
    BoolS(bool val = false);                            // default and initialization constructor
    /** See @ref NNType_Constructors */
    explicit BoolS(const MagicVar &);                            // initialize with UTL_VOID, etc.
    /** See @ref NNType_Constructors */
    BoolS(const BoolS &);                               // copy constructor
    /** See @ref NNType_Constructors */
    explicit BoolS(const StringS &);                    // Expr constructor
    /** See @ref NNType_Constructors */
    explicit BoolS(const char *);                       // Expr constructor
    /** See @ref NNType_Constructors */
    ~BoolS();                                           // destructor
    /** @} */

    // Unary operators
    /** @defgroup Bool_Operators Boolean Operators
    @{
    @anchor BoolSOperNot "BoolS::operator ! NOT" 
    @ingroup BoolSM
    */
    /**
    @par Synopsis

    - const Bool operator ! () const;

    @starttable 
      @startrow
         @header{ Operation }
         @header{ Applicable types }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ ! - NOT }
         @cell{ BoolS\, BoolM }
         @cell{ Not. Acts on all active sites. }
         @cell{ const &lt;type&gt; &lt;type&gt;::%operator! () const; }
      @endrow
    @endtable
    */
    const BoolS operator ! () const;                    // not operation
    // Logical operators
    /**
    @anchor BoolSOperAnd "BoolS::operator & AND" 
    @par Synopsis

    - const Bool operator & (bool) const;
    - const Bool operator & (const Bool &) const;

    @starttable 
      @startrow
         @header{ Operation }
         @header{ Applicable types }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ & - AND }
         @cell{ BoolS\, BoolM }
         @cell{ Logical AND with a value of a fundamental type. Acts on all active sites. }
         @cell{ const &lt;type&gt; &lt;type&gt;::%operator&amp; (bool val) const; }
      @endrow
      @startrow
         @cell{ & - AND }
         @cell{ BoolS\, BoolM }
         @cell{ Logical AND with a value of the same type. Acts on all active sites. }
         @cell{ const &lt;type&gt; &lt;type&gt;::%operator&amp; (const &lt;type&gt;&amp; val) const; }
      @endrow
    @endtable
    */
    const BoolS operator & (bool) const;                // and
    /** See @ref BoolSOperAnd */
    const BoolS operator & (const BoolS &) const;       // and
    /**
    @anchor BoolSOperOr "BoolS::operator | OR" 
    @par Synopsis

    - const Bool operator | (bool) const;
    - const Bool operator | (const Bool &) const;

    @starttable 
      @startrow
         @header{ Operation }
         @header{ Applicable types }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ | - OR }
         @cell{ BoolS\, BoolM }
         @cell{ Logical OR with a value of a fundamental type. Acts on all active sites. }
         @cell{ const &lt;type&gt; &lt;type&gt;::%operator|; (bool val) const; }
      @endrow
      @startrow
         @cell{ | - OR }
         @cell{ BoolS\, BoolM }
         @cell{ Logical OR with a value of the same type. Acts on all active sites. }
         @cell{ const &lt;type&gt; &lt;type&gt;::%operator|; (const &lt;type&gt;&amp; val) const; }
      @endrow
    @endtable
    */
    const BoolS operator | (bool) const;                // or
    /** See @ref BoolSOperOr */
    const BoolS operator | (const BoolS &) const;       // or
    /**
    @anchor BoolSOperXor "BoolS::operator ^ XOR" 
    @par Synopsis

    - const Bool operator ^ (bool) const;
    - const Bool operator ^ (const Bool &) const;

    @starttable 
      @startrow
         @header{ Operation }
         @header{ Applicable types }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ ^ - XOR }
         @cell{ BoolS\, BoolM }
         @cell{ Logical exclusive-OR with a value of a fundamental type. Acts on all active sites. }
         @cell{ const &lt;type&gt; &lt;type&gt;::%operator^; (bool val) const; }
      @endrow
      @startrow
         @cell{ ^ - XOR }
         @cell{ BoolS\, BoolM }
         @cell{ Logical exclusive-OR with a value of the same type. Acts on all active sites. }
         @cell{ const &lt;type&gt; &lt;type&gt;::%operator^; (const &lt;type&gt;&amp; val) const; }
      @endrow
    @endtable
    */
    const BoolS operator ^ (bool) const;                // exclusive or
    /** See @ref BoolSOperXor */
    const BoolS operator ^ (const BoolS &) const;       // exclusive or
    /** @} */
    // Conditional operators
    /** @defgroup Bool_COND Conditional Operators
    @{
    @ingroup BoolSM
    */
    /** See @ref NNType_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator == (bool) const;                      // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const BoolS &) const;             // logical equal
    /** See @ref NNType_Cond */
    bool operator != (bool) const;                      // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const BoolS &) const;             // logical not equal
    /** @} */
    // Assignment operators
    /** @defgroup Bool_ASSIGN Assignment Operators
    @{
    @ingroup BoolSM
    */
    /**
    @anchor BoolSOperEqual "BoolS::operator=" 
    @par Synopsis

    - const Bool operator = (bool) const;
    - const Bool operator = (const Bool &) const;
    - Bool &operator = (const MagicVar &);
    - Bool &operator = (const StringS &);
    - Bool &operator = (const char *);
    
    @starttable 
      @startrow
         @header{ Operation }
         @header{ Applicable types }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ = }
         @cell{ BoolS\, BoolM }
         @cell{ Assign with a value of a fundamental type. Acts on all active sites. }
         @cell{ &lt;type&gt;&amp; &lt;type&gt;::%operator&amp;= (bool val); }
      @endrow
      @startrow
         @cell{ = }
         @cell{ BoolS\, BoolM }
         @cell{ Assign with a value of a fundamental type. Acts on all active sites. }
         @cell{ &lt;type&gt;&amp; &lt;type&gt;::%operator&amp;= (const char* val); }
      @endrow
      @startrow
         @cell{ = }
         @cell{ BoolS\, BoolM }
         @cell{ Assign with a value of the same type. Acts on all active sites. }
         @cell{ &lt;type&gt;&amp; &lt;type&gt;::%operator&amp;= (const &lt;type&gt;&amp; val); }
      @endrow
      @startrow
         @cell{ = }
         @cell{ BoolS\, BoolM }
         @cell{ Assign with a value of type StringS. Acts on all active sites. }
         @cell{ &lt;type&gt;&amp; &lt;type&gt;::%operator&amp;= (const StringS &amp; val); }
      @endrow
      @startrow
         @cell{ = }
         @cell{ BoolS\, BoolM }
         @cell{ Assign with the value of a built-in variable such as UTL_VOID. Acts on all active sites. }
         @cell{ &lt;type&gt;&amp; &lt;type&gt;::%operator&amp;= (const MagicVar &amp; val); }
      @endrow
    @endtable
              
    @par See Also
              
    - @ref NNType_Assign "Non-Numeric Assignment Operators"
    */
    BoolS &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    BoolS &operator = (bool);                           // equal
    /** See @ref BoolSOperEqual */
    BoolS &operator = (const BoolS &);                  // equal
    /** See @ref BoolSOperEqual */
    BoolS &operator = (const StringS &);
    /** See @ref BoolSOperEqual */
    BoolS &operator = (const char *);
    /**
    @anchor BoolSOperAndEq "BoolS operator &="
    @par Synopsis

    - const Bool operator &= (bool) const;
    - const Bool operator &= (const Bool &) const;

    @starttable 
      @startrow
         @header{ Operation }
         @header{ Applicable types }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ &= - AND-assign }
         @cell{ BoolS\, BoolM }
         @cell{ AND-assign with a value of a fundamental type. Acts on all active sites. }
         @cell{ &lt;type&gt;&amp; &lt;type&gt;::%operator&amp;= (bool val); }
      @endrow
      @startrow
         @cell{ &= - AND-assign }
         @cell{ BoolS\, BoolM }
         @cell{ AND-assign with a value of the same type. Acts on all active sites. }
         @cell{ &lt;type&gt;&amp; &lt;type&gt;::%operator&amp;= (const &lt;type&gt;&amp; val); }
      @endrow
    @endtable
              
    @par See Also
              
    - @ref NNType_Assign "Non-Numeric Assignment Operators"
    */
    BoolS &operator &= (bool);                          // and equal
    /** See @ref BoolSOperAndEq */
    BoolS &operator &= (const BoolS &);                 // and equal
    /**
    @anchor BoolSOperOrEqual "BoolS::operator |=" 
    @par Synopsis

    - const Bool operator |= (bool) const;
    - const Bool operator |= (const Bool &) const;

    @starttable 
      @startrow
         @header{ Operation }
         @header{ Applicable types }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ |= - OR-assign }
         @cell{ BoolS\, BoolM }
         @cell{ OR-assign with a value of a fundamental type. Acts on all active sites. }
         @cell{ &lt;type&gt;&amp; &lt;type&gt;::%operator|= (bool val); }
      @endrow
      @startrow
         @cell{ |= - OR-assign }
         @cell{ BoolS\, BoolM }
         @cell{ OR-assign with a value of the same type. Acts on all active sites. }
         @cell{ &lt;type&gt;&amp; &lt;type&gt;::%operator|= (const &lt;type&gt;&amp; val); }
      @endrow
    @endtable
              
    @par See Also
              
    - @ref NNType_Assign "Non-Numeric Assignment Operators"
    */
    BoolS &operator |= (bool);                          // or equal
    /** See BoolSOperOrEqual */
    BoolS &operator |= (const BoolS &);                 // or equal
    /**
    @anchor BoolSOperXorEqual "BoolS::operator ^=" 
    @par Synopsis

    - const Bool operator ^= (bool) const;
    - const Bool operator ^= (const Bool &) const;

    @starttable 
      @startrow
         @header{ Operation }
         @header{ Applicable types }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ ^= - XOR-assign }
         @cell{ BoolS\, BoolM }
         @cell{ Exclusive-OR-assign with a value of a fundamental type. Acts on all active sites. }
         @cell{ &lt;type&gt;&amp; &lt;type&gt;::%operator^= (bool val); }
      @endrow
      @startrow
         @cell{ ^= - XOR-assign }
         @cell{ BoolS\, BoolM }
         @cell{ Exclusive-OR-assign with a value of the same type. Acts on all active sites. }
         @cell{ &lt;type&gt;&amp; &lt;type&gt;::%operator^= (const &lt;type&gt;&amp; val); }
      @endrow
    @endtable
              
    @par See Also
              
    - @ref NNType_Assign "Non-Numeric Assignment Operators"
    */
    BoolS &operator ^= (bool);                          // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolS &operator ^= (const BoolS &);                 // exclusive or equal
    /** @} */
    // Casting operators
    /** @defgroup Bool_CAST Type Casting Operators & BIFs
    @{
    @ingroup BoolSM
    */
    /** See @ref NNType_Casts */
    operator bool () const;                             // get an bool back
    // Services
    /** See @ref NNType_GetScalarValue "GetScalarValue" */
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    /** @} */

    typedef bool type;
    static const SV_TYPE  TYPE = SV_BOOL;
    static const SV_CONFIG CFG = SV_SCALAR_S;
protected:
    explicit BoolS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// BoolM class

/** @brief Class for BoolM */
class BoolM : public BasicVar
{
public:
    /** @defgroup Bool_INSTANTIATION Instantiation and Initialization
    @{
    @ingroup BoolSM
    */
    // Administration
    /** See @ref NNType_Constructors */
    BoolM();
    /** See @ref NNType_Constructors */
    BoolM(bool val);                                    // initialization constructor
    /** See @ref NNType_Constructors */
    BoolM(const BoolS &);                               // initialization constructor
    /** See @ref NNType_Constructors */
    explicit BoolM(const MagicVar &);                            // initialize with UTL_VOID, etc.
    /** See @ref NNType_Constructors */
    BoolM(const BoolM &);                               // copy constructor
    /** See @ref NNType_Constructors */
    explicit BoolM(const StringS &);                    // Expr constructor
    /** See @ref NNType_Constructors */
    explicit BoolM(const char *);                       // Expr constructor
    /** See @ref NNType_Constructors */
    ~BoolM();                                           // destructor
    /** @} */

    // Special operators
    /** See @ref Site_Operators */
    BoolSRef operator [] (SITE);                          // access to data on specified site
    /** See @ref Site_Operators */
    const BoolS operator [] (SITE) const;               // safe access version for reading
    // Unary operators
    /** @defgroup Bool_Operators Boolean Operators
    @{
    @ingroup BoolSM
    */
    /** See @ref BoolSOperNot */
    const BoolM operator ! () const;                    // not operation
    // Logical operators
    /** See @ref BoolSOperAnd */
    const BoolM operator & (bool) const;                // and
    /** See @ref BoolSOperAnd */
    const BoolM operator & (const BoolS &) const;       // and
    /** See @ref BoolSOperAnd */
    const BoolM operator & (const BoolM &) const;       // and
    /** See @ref BoolSOperOr */
    const BoolM operator | (bool) const;                // or
    /** See @ref BoolSOperOr */
    const BoolM operator | (const BoolS &) const;       // or
    /** See @ref BoolSOperOr */
    const BoolM operator | (const BoolM &) const;       // or
    /** See @ref BoolSOperXor */
    const BoolM operator ^ (bool) const;                // exclusive or
    /** See @ref BoolSOperXor */
    const BoolM operator ^ (const BoolS &) const;       // exclusive or
    /** See @ref BoolSOperXor */
    const BoolM operator ^ (const BoolM &) const;       // exclusive or
    /** @} */
    // Conditional operators
    /** @defgroup Bool_COND Conditional Operators
    @{
    @ingroup BoolSM
    */
    /** See @ref NNType_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator == (bool) const;                      // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const BoolS &) const;             // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const BoolM &) const;             // logical equal
    /** See @ref NNType_Cond */
    bool operator != (bool) const;                      // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const BoolS &) const;             // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const BoolM &) const;             // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    BoolM &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    BoolM &operator = (bool);                           // equal
    /** See @ref BoolSOperEqual */
    BoolM &operator = (const BoolS &);                  // equal
    /** See @ref BoolSOperEqual */
    BoolM &operator = (const BoolM &);                  // equal
    /** See @ref BoolSOperEqual */
    BoolM &operator = (const StringS &);
    /** See @ref BoolSOperEqual */
    BoolM &operator = (const char *);
    /** See @ref BoolSOperAndEq */
    BoolM &operator &= (bool);                          // and equal
    /** See @ref BoolSOperAndEq */
    BoolM &operator &= (const BoolS &);                 // and equal
    /** See @ref BoolSOperAndEq */
    BoolM &operator &= (const BoolM &);                 // and equal
    /** See @ref BoolSOperOrEqual */
    BoolM &operator |= (bool);                          // or equal
    /** See @ref BoolSOperOrEqual */
    BoolM &operator |= (const BoolS &);                 // or equal
    /** See @ref BoolSOperOrEqual */
    BoolM &operator |= (const BoolM &);                 // or equal
    /** See @ref BoolSOperXorEqual */
    BoolM &operator ^= (bool);                          // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolM &operator ^= (const BoolS &);                 // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolM &operator ^= (const BoolM &);                 // exclusive or equal
    /** @} */
    // Casting operators
    /** @defgroup Bool_CAST Type Casting Operators & BIFs
    @{
    @ingroup BoolSM
    */
    /** See @ref NNType_Casts */
    operator IntM () const;                             // multisite integer
    // Services
    /** See @ref NNType_GetScalarValue "GetScalarValue" */
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    /** @} */

    // returns true if value in any site is equal to same
    // site on the specified variable.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolM &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolM &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    /** See @ref NNType_Cond_PerSite */
    const BoolM Equal(const BoolM &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    /** See @ref NNType_Cond_PerSite */
    const BoolM NotEqual(const BoolM &) const;

    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref NNType_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const BoolM &);

    typedef bool type;
    static const SV_TYPE  TYPE = SV_BOOL;
    static const SV_CONFIG CFG = SV_SCALAR_M;
protected:
    explicit BoolM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

/** @defgroup Bool_Arrays Boolean Arrays
@{
@ingroup Bool
*/
// ***************************************************************************** 
// RWBoolS1DIter class - Read / Write data iterator class for BoolS1D class.

class BoolS1D;                                          // forward reference

/** @defgroup BoolS1D Site-Less (single-valued) 1-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Read-write iterator for BoolS1D */
class RWBoolS1DIter : public RWIterBase<bool>
{
public:
    /** See @ref Type_Iter_Const */
    RWBoolS1DIter() : RWIterBase<bool>() {}
    /** See @ref Type_Iter_Const */
    RWBoolS1DIter(const RWBoolS1DIter & ot) : RWIterBase<bool>(ot) {}
    // Assignment operators
    /** @cond OMIT */
    SV_ITER_INHERIT_ASSIGN(RWBoolS1DIter, RWIterBase<bool>);
    /** @endcond */
    /** See @ref Type_Iter_Const */
    RWBoolS1DIter &operator = (BoolS1D &);              // iterator for read / write
};

// ***************************************************************************** 
// RBoolS1DIter class - Read only data iterator class for BoolS1D class.

/** @brief Read-only iterator for BoolS */
class RBoolS1DIter : public RIterBase<bool>
{
public:
    /** See @ref Type_Iter_Const */
    RBoolS1DIter() : RIterBase<bool>() {}
    /** See @ref Type_Iter_Const */
    RBoolS1DIter(const RBoolS1DIter & ot) : RIterBase<bool>(ot) {}
    /** See @ref Type_Iter_Const */
    RBoolS1DIter(const RWBoolS1DIter & ot) : RIterBase<bool>(ot) {}
    // Assignment operators
    /** @cond OMIT */
    SV_ITER_INHERIT_ASSIGN(RBoolS1DIter, RIterBase<bool>);
    /** @endcond */
    /** See @ref Type_Iter_Const */
    RBoolS1DIter &operator = (const BoolS1D &);         // iterator for read
};

// ***************************************************************************** 
// BoolS1D class

/** @brief Class for BoolS 1D array*/
class BoolS1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit BoolS1D(int size = 0);                     // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit BoolS1D(int size, bool val);               // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit BoolS1D(const StringS &);                  // Expr constructor
    /** See @ref Type_Array_Const */
    explicit BoolS1D(const char *);                     // Expr constructor
    /** See @ref Type_Array_Const */
    explicit BoolS1D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    BoolS1D(const BoolS1D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    template<size_t DIM>
    BoolS1D(const bool (&arr)[DIM]);                    // Static C array constructor
    /** See @ref Type_Array_Const */
    ~BoolS1D();                                         // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    bool &operator [] (int);                            // read or write a location
    /** See @ref Type_Array_Oper */
    bool operator [] (int) const;                 // read a location
    // Unary operators
    /** See @ref BoolSOperNot */
    const BoolS1D operator ! () const;                  // not operation
    // Logical operators
    /** See @ref BoolSOperAnd */
    const BoolS1D operator & (bool) const;              // and with every element in array
    /** See @ref BoolSOperAnd */
    const BoolS1D operator & (const BoolS1D &) const;   // and each element in array
    /** See @ref BoolSOperOr */
    const BoolS1D operator | (bool) const;              // or with every element in array
    /** See @ref BoolSOperOr */
    const BoolS1D operator | (const BoolS1D &) const;   // or each element in array
    /** See @ref BoolSOperXor */
    const BoolS1D operator ^ (bool) const;              // exclusive or with every element in array
    /** See @ref BoolSOperXor */
    const BoolS1D operator ^ (const BoolS1D &) const;   // exclusive or each element in array
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (bool) const;                      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolS1D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (bool) const;                      // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolS1D &) const;           // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    BoolS1D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    BoolS1D &operator = (bool);                         // assign each element in array
    /** See @ref BoolSOperEqual */
    BoolS1D &operator = (const BoolS1D &);              // equal
    /** See @ref BoolSOperEqual */
    BoolS1D &operator = (const StringS &);
    /** See @ref BoolSOperEqual */
    BoolS1D &operator = (const char *);
    /** See @ref BoolSOperEqual */
    template<size_t DIM>
    BoolS1D &operator = (const bool (&arr)[DIM]);       // Static C array constructor
    /** See @ref BoolSOperAndEq */
    BoolS1D &operator &= (bool);                        // and equal each element in array
    /** See @ref BoolSOperAndEq */
    BoolS1D &operator &= (const BoolS1D &);             // and equal
    /** See @ref BoolSOperOrEqual */
    BoolS1D &operator |= (bool);                        // or equal each element in array
    /** See @ref BoolSOperOrEqual */
    BoolS1D &operator |= (const BoolS1D &);             // or equal
    /** See @ref BoolSOperXorEqual */
    BoolS1D &operator ^= (bool);                        // exclusive or equal each element in array
    /** See @ref BoolSOperXorEqual */
    BoolS1D &operator ^= (const BoolS1D &);             // exclusive or equal
    // Services
    /** See @ref NNType_GetScalarValue "GetScalarValue" */
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    BoolS1D Slice(int start, int end) const;      // readable version
    /** See @ref Type_Array_Slice */
    BoolS1DRef Slice(int start, int end);                  // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resize or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWBoolS1DIter Begin();                        // read / write version
    /** See @ref Type_Iter_Traversal */
    const RBoolS1DIter Begin() const;                   // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWBoolS1DIter RBegin();                       // read / write version
    /** See @ref Type_Iter_Traversal */
    const RBoolS1DIter RBegin() const;                  // read only version
    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(bool) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(bool) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolS1D &) const;
    // returns true if value is less in any element.

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    /** See @ref Type_Array_GetPointers */
    void GetPointers(bool *& start, bool *& end);
    /** See @ref Type_Array_GetPointers */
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
/** @} */

// ***************************************************************************** 
// BoolM1D class

/** @defgroup BoolM1D Multisite 1-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Class for BoolM 1D array */
class BoolM1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit BoolM1D(int size = 0);                     // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit BoolM1D(int size, bool val);               // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit BoolM1D(int size, const BoolM &);          // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit BoolM1D(const StringS &);                  // Expr constructor
    /** See @ref Type_Array_Const */
    explicit BoolM1D(const char *);                     // Expr constructor
    /** See @ref Type_Array_Const */
    BoolM1D(const BoolS1D &);                           // initialization constructor from S1D
    /** See @ref Type_Array_Const */
    explicit BoolM1D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    BoolM1D(const BoolM1D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    template<size_t DIM>
    BoolM1D(const bool (&arr)[DIM]);                    // Static C array constructor
    /** See @ref Type_Array_Const */
    ~BoolM1D();                                         // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    const BoolM operator [] (int) const;                // read a location
    /** See @ref Type_Array_Oper */
    BoolS1DRef operator [] (SITE);                        // access to data on specified site
    /** See @ref Type_Array_Oper */
    const BoolS1D operator [] (SITE) const;             // safe access version for reading
    // Unary operators
    /** See @ref BoolSOperNot */
    const BoolM1D operator ! () const;                  // not operation on every element
    // Logical operators
    /** See @ref BoolSOperAnd */
    const BoolM1D operator & (bool) const;              // and each element
    /** See @ref BoolSOperAnd */
    const BoolM1D operator & (const BoolM &) const;     // and each element
    /** See @ref BoolSOperAnd */
    const BoolM1D operator & (const BoolS1D &) const;   // and each site
    /** See @ref BoolSOperAnd */
    const BoolM1D operator & (const BoolM1D &) const;   // and
    /** See @ref BoolSOperOr */
    const BoolM1D operator | (bool) const;              // or each element
    /** See @ref BoolSOperOr */
    const BoolM1D operator | (const BoolM &) const;     // or each element
    /** See @ref BoolSOperOr */
    const BoolM1D operator | (const BoolS1D &) const;   // or each site
    /** See @ref BoolSOperOr */
    const BoolM1D operator | (const BoolM1D &) const;   // or
    /** See @ref BoolSOperXor */
    const BoolM1D operator ^ (bool) const;              // exclusive or each element
    /** See @ref BoolSOperXor */
    const BoolM1D operator ^ (const BoolM &) const;     // exclusive or each element
    /** See @ref BoolSOperXor */
    const BoolM1D operator ^ (const BoolS1D &) const;   // exclusive or each site
    /** See @ref BoolSOperXor */
    const BoolM1D operator ^ (const BoolM1D &) const;   // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (bool) const;                      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolM &) const;             // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolS1D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolM1D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (bool) const;                      // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolM &) const;             // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolS1D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolM1D &) const;           // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    BoolM1D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    BoolM1D &operator = (bool);                         // assign each element
    /** See @ref BoolSOperEqual */
    BoolM1D &operator = (const BoolM &);                // assign each element
    /** See @ref BoolSOperEqual */
    BoolM1D &operator = (const BoolS1D &);              // equal
    /** See @ref BoolSOperEqual */
    BoolM1D &operator = (const BoolM1D &);              // equal
    /** See @ref BoolSOperEqual */
    BoolM1D &operator = (const StringS &);
    /** See @ref BoolSOperEqual */
    BoolM1D &operator = (const char *);
    /** See @ref BoolSOperEqual */
    template<size_t DIM>
    BoolM1D &operator = (const bool (&arr)[DIM]);       // Static C array constructor
    /** See @ref BoolSOperAndEq */
    BoolM1D &operator &= (bool);                        // and equal each element
    /** See @ref BoolSOperAndEq */
    BoolM1D &operator &= (const BoolM &);               // and equal each element
    /** See @ref BoolSOperAndEq */
    BoolM1D &operator &= (const BoolS1D &);             // and equal
    /** See @ref BoolSOperAndEq */
    BoolM1D &operator &= (const BoolM1D &);             // and equal
    /** See @ref BoolSOperOrEqual */
    BoolM1D &operator |= (bool);                        // or equal each element
    /** See @ref BoolSOperOrEqual */
    BoolM1D &operator |= (const BoolM &);               // or equal each element
    /** See @ref BoolSOperOrEqual */
    BoolM1D &operator |= (const BoolS1D &);             // or equal
    /** See @ref BoolSOperOrEqual */
    BoolM1D &operator |= (const BoolM1D &);             // or equal
    /** See @ref BoolSOperXorEqual */
    BoolM1D &operator ^= (const BoolM &);               // exclusive or equal each element
    /** See @ref BoolSOperXorEqual */
    BoolM1D &operator ^= (bool);                        // exclusive or equal each element
    /** See @ref BoolSOperXorEqual */
    BoolM1D &operator ^= (const BoolS1D &);             // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolM1D &operator ^= (const BoolM1D &);             // exclusive or equal
    // Services
    /** See @ref NNType_GetScalarValue "GetScalarValue" */
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    BoolM1D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    BoolM1D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    BoolM1DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    BoolM1DRef Slice(const IntM & start, const IntM & end);
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, bool val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const BoolM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index, const BoolM &val);
    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(bool) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolM &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolS1D &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(bool) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolM &) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolS1D &) const;
    /** See @ref NNType_Cond_AllNotEqual */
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
/** @} */

// ***************************************************************************** 
// RWBoolS2DIter class - Read / Write data iterator class for BoolS2D class.

class BoolS2D;                                          // forward reference

/** @defgroup BoolS2D Site-Less (single-valued) 2-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Read-write iterator for BoolS2D */
class RWBoolS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWBoolS2DIter();
    /** See @ref Type_Iter_Const */
    RWBoolS2DIter(const RWBoolS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWBoolS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWBoolS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWBoolS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWBoolS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWBoolS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWBoolS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWBoolS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWBoolS2DIter &operator = (const RWBoolS2DIter &);  // copy another iterator
    /** See @ref Type_Iter_Const */
    RWBoolS2DIter &operator = (BoolS2D &);              // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    BoolS1DRef operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const BoolS1D &operator * () const;                 // access for read only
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
// RBoolS2DIter class - Read only data iterator class for BoolS2D class.

/** @brief Read-only iterator for BoolS2D */
class RBoolS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RBoolS2DIter();
    /** See @ref Type_Iter_Const */
    RBoolS2DIter(const RBoolS2DIter &);
    /** See @ref Type_Iter_Const */
    RBoolS2DIter(const RWBoolS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RBoolS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RBoolS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RBoolS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RBoolS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RBoolS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RBoolS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RBoolS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RBoolS2DIter &operator = (const RBoolS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RBoolS2DIter &operator = (const RWBoolS2DIter &);   // copy RW iterator
    /** See @ref Type_Iter_Const */
    RBoolS2DIter &operator = (const BoolS2D &);         // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const BoolS1D &operator * () const;                 // access for read only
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
// BoolS2D class

/** @brief Class for BoolS 2D array */
class BoolS2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit BoolS2D(int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit BoolS2D(int dim2, int dim1, bool val);     // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit BoolS2D(const StringS &);                  // Expr constructor
    /** See @ref Type_Array_Const */
    explicit BoolS2D(const char *);                     // Expr constructor
    /** See @ref Type_Array_Const */
    explicit BoolS2D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    BoolS2D(const BoolS2D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    template<size_t DIM1,size_t DIM2>
    BoolS2D(const bool (&arr)[DIM1][DIM2]);             // Static C array constructor
    /** See @ref Type_Array_Const */
    ~BoolS2D();                                         // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    BoolS1DRef operator [] (int);                          // read or write a location
    /** See @ref Type_Array_Oper */
    const BoolS1D operator [] (int) const;              // read a location
    // Unary operators
    /** See @ref BoolSOperNot */
    const BoolS2D operator ! () const;                  // not operation
    // Arithmitic operators
    /** See @ref BoolSOperAnd */
    const BoolS2D operator & (bool) const;              // and with every element in array
    /** See @ref BoolSOperAnd */
    const BoolS2D operator & (const BoolS2D &) const;   // and each element in array
    /** See @ref BoolSOperOr */
    const BoolS2D operator | (bool) const;              // or with every element in array
    /** See @ref BoolSOperOr */
    const BoolS2D operator | (const BoolS2D &) const;   // or each element in array
    /** See @ref BoolSOperXor */
    const BoolS2D operator ^ (bool) const;              // exclusive or with every element in array
    /** See @ref BoolSOperXor */
    const BoolS2D operator ^ (const BoolS2D &) const;   // exclusive or each element in array
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (bool) const;                      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolS2D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (bool) const;                      // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolS2D &) const;           // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    BoolS2D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    BoolS2D &operator = (bool);                         // equal
    /** See @ref BoolSOperEqual */
    BoolS2D &operator = (const BoolS2D &);              // equal
    /** See @ref BoolSOperEqual */
    BoolS2D &operator = (const StringS &);
    /** See @ref BoolSOperEqual */
    BoolS2D &operator = (const char *);
    /** See @ref BoolSOperEqual */
    template<size_t DIM1,size_t DIM2>
        BoolS2D &operator = (const bool (&arr)[DIM1][DIM2]);           // Static C array constructor
    /** See @ref BoolSOperAndEq */
    BoolS2D &operator &= (bool);                        // and equal
    /** See @ref BoolSOperAndEq */
    BoolS2D &operator &= (const BoolS2D &);             // and equal
    /** See @ref BoolSOperOrEqual */
    BoolS2D &operator |= (bool);                        // or equal
    /** See @ref BoolSOperOrEqual */
    BoolS2D &operator |= (const BoolS2D &);             // or equal
    /** See @ref BoolSOperXorEqual */
    BoolS2D &operator ^= (bool);                        // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolS2D &operator ^= (const BoolS2D &);             // exclusive or equal
    // Services
    /** See @ref NNType_GetScalarValue "GetScalarValue" */
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    BoolS2D Slice(int start, int end) const;      // readable version
    /** See @ref Type_Array_Slice */
    BoolS2DRef Slice(int start, int end);                  // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWBoolS2DIter Begin();                        // read / write version
    /** See @ref Type_Iter_Traversal */
    const RBoolS2DIter Begin() const;                   // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWBoolS2DIter RBegin();                       // read / write version
    /** See @ref Type_Iter_Traversal */
    const RBoolS2DIter RBegin() const;                  // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(bool) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(bool) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolS2D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    /** See @ref Type_Array_GetPointers */
    void GetPointers(bool *& start, bool *& end);
    /** See @ref Type_Array_GetPointers */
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
/** @} */

// ***************************************************************************** 
// BoolM2D class

/** @defgroup BoolM2D Multisite 2-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Class for BoolM 2D array */
class BoolM2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit BoolM2D(int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit BoolM2D(int dim2, int dim1, bool val);     // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit BoolM2D(int dim2, int dim1, const BoolM &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit BoolM2D(const StringS &);                  // Expr constructor
    /** See @ref Type_Array_Const */
    explicit BoolM2D(const char *);                     // Expr constructor
    /** See @ref Type_Array_Const */
    BoolM2D(const BoolS2D &);                           // initialization constructor from S2D
    /** See @ref Type_Array_Const */
    explicit BoolM2D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    BoolM2D(const BoolM2D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    BoolM2D(const BoolM1D &);                           // construct from M1D
    /** See @ref Type_Array_Const */
    template<size_t DIM1,size_t DIM2>
    BoolM2D(const bool (&arr)[DIM1][DIM2]);             // Static C array constructor
    /** See @ref Type_Array_Const */
    ~BoolM2D();                                         // destructor

    // Special operators
//    BoolM1D &operator [] (int);            // read/write a location
    /** See @ref Type_Array_Oper */
    const BoolM1D operator [] (int) const;              // read a location
    /** See @ref Type_Array_Oper */
    BoolS2DRef operator [] (SITE);                        // access to data on specified site
    /** See @ref Type_Array_Oper */
    const BoolS2D operator [] (SITE) const;             // safe access version for reading

    // Unary operators
    /** See @ref BoolSOperNot */
    const BoolM2D operator ! () const;                  // not operation
    // Logical operators
    /** See @ref BoolSOperAnd */
    const BoolM2D operator & (bool) const;              // and each element
    /** See @ref BoolSOperAnd */
    const BoolM2D operator & (const BoolM &) const;     // and each element
    /** See @ref BoolSOperAnd */
    const BoolM2D operator & (const BoolS2D &) const;   // and each site
    /** See @ref BoolSOperAnd */
    const BoolM2D operator & (const BoolM2D &) const;   // and
    /** See @ref BoolSOperOr */
    const BoolM2D operator | (bool) const;              // or each element
    /** See @ref BoolSOperOr */
    const BoolM2D operator | (const BoolM &) const;     // or each element
    /** See @ref BoolSOperOr */
    const BoolM2D operator | (const BoolS2D &) const;   // or each site
    /** See @ref BoolSOperOr */
    const BoolM2D operator | (const BoolM2D &) const;   // or
    /** See @ref BoolSOperXor */
    const BoolM2D operator ^ (bool) const;              // exclusive or each element
    /** See @ref BoolSOperXor */
    const BoolM2D operator ^ (const BoolM &) const;     // exclusive or each element
    /** See @ref BoolSOperXor */
    const BoolM2D operator ^ (const BoolS2D &) const;   // exclusive or each site
    /** See @ref BoolSOperXor */
    const BoolM2D operator ^ (const BoolM2D &) const;   // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (bool) const;                      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolM &) const;             // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolS2D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolM2D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (bool) const;                      // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolM &) const;             // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolS2D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolM2D &) const;           // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    BoolM2D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    BoolM2D &operator = (bool);                         // equal
    /** See @ref BoolSOperEqual */
    BoolM2D &operator = (const BoolM &);                // equal
    /** See @ref BoolSOperEqual */
    BoolM2D &operator = (const BoolS2D &);              // equal
    /** See @ref BoolSOperEqual */
    BoolM2D &operator = (const BoolM2D &);              // equal
    /** See @ref BoolSOperEqual */
    BoolM2D &operator = (const BoolM1D &);              // equal
    /** See @ref BoolSOperEqual */
    BoolM2D &operator = (const StringS &);
    /** See @ref BoolSOperEqual */
    BoolM2D &operator = (const char *);
    /** See @ref BoolSOperEqual */
    template<size_t DIM1,size_t DIM2>
        BoolM2D &operator = (const bool (&arr)[DIM1][DIM2]);           // Static C array constructor
    /** See @ref BoolSOperAndEq */
    BoolM2D &operator &= (bool);                        // and equal
    /** See @ref BoolSOperAndEq */
    BoolM2D &operator &= (const BoolM &);               // and equal
    /** See @ref BoolSOperAndEq */
    BoolM2D &operator &= (const BoolS2D &);             // and equal
    /** See @ref BoolSOperAndEq */
    BoolM2D &operator &= (const BoolM2D &);             // and equal
    /** See @ref BoolSOperOrEqual */
    BoolM2D &operator |= (bool);                        // or equal
    /** See @ref BoolSOperOrEqual */
    BoolM2D &operator |= (const BoolM &);               // or equal
    /** See @ref BoolSOperOrEqual */
    BoolM2D &operator |= (const BoolS2D &);             // or equal
    /** See @ref BoolSOperOrEqual */
    BoolM2D &operator |= (const BoolM2D &);             // or equal
    /** See @ref BoolSOperXorEqual */
    BoolM2D &operator ^= (bool);                        // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolM2D &operator ^= (const BoolM &);               // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolM2D &operator ^= (const BoolS2D &);             // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolM2D &operator ^= (const BoolM2D &);             // exclusive or equal
    // Services
    /** See @ref NNType_GetScalarValue "GetScalarValue" */
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    BoolM2D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    BoolM2D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    BoolM2DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    BoolM2DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, bool val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const BoolM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, const BoolM1D &val);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, int index1, const BoolM &val);
    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(bool) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolM &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolS2D &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(bool) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolM &) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolS2D &) const;
    /** See @ref NNType_Cond_AllNotEqual */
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
/** @} */

// ***************************************************************************** 
// RWBoolS3DIter class - Read / Write data iterator class for BoolS3D class.

class BoolS3D;                                          // forward reference

/** @defgroup BoolS3D Site-Less (single-valued) 3-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Read-write iterator for BoolS3D */
class RWBoolS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWBoolS3DIter();
    /** See @ref Type_Iter_Const */
    RWBoolS3DIter(const RWBoolS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWBoolS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWBoolS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWBoolS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWBoolS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWBoolS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWBoolS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWBoolS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWBoolS3DIter &operator = (const RWBoolS3DIter &);  // copy another iterator
    /** See @ref Type_Iter_Const */
    RWBoolS3DIter &operator = (BoolS3D &);              // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    BoolS2DRef operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const BoolS2D &operator * () const;                 // access for read only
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
// RBoolS3DIter class - Read only data iterator class for BoolS3D class.

/** @brief Read-only iterator for BoolS3D */
class RBoolS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RBoolS3DIter();
    /** See @ref Type_Iter_Const */
    RBoolS3DIter(const RBoolS3DIter &);
    /** See @ref Type_Iter_Const */
    RBoolS3DIter(const RWBoolS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RBoolS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RBoolS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RBoolS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RBoolS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RBoolS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RBoolS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RBoolS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RBoolS3DIter &operator = (const RBoolS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RBoolS3DIter &operator = (const RWBoolS3DIter &);   // copy RW iterator
    /** See @ref Type_Iter_Const */
    RBoolS3DIter &operator = (const BoolS3D &);         // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const BoolS2D &operator * () const;                 // access for read only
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
// BoolS3D class

/** @brief Class for BoolS 3-dimensional array */
class BoolS3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit BoolS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit BoolS3D(int dim3, int dim2, int dim1, bool val);     // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit BoolS3D(const StringS &);                  // Expr constructor
    /** See @ref Type_Array_Const */
    explicit BoolS3D(const char *);                     // Expr constructor
    /** See @ref Type_Array_Const */
    explicit BoolS3D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    BoolS3D(const BoolS3D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    BoolS3D(const bool (&arr)[DIM1][DIM2][DIM3]);             // Static C array constructor
    /** See @ref Type_Array_Const */
    ~BoolS3D();                                         // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    BoolS2DRef operator [] (int);                          // read or write a location
    /** See @ref Type_Array_Oper */
    const BoolS2D operator [] (int) const;              // read a location
    // Unary operators
    /** See @ref BoolSOperNot */
    const BoolS3D operator ! () const;                  // not operation
    // Arithmitic operators
    /** See @ref BoolSOperAnd */
    const BoolS3D operator & (bool) const;              // and with every element in array
    /** See @ref BoolSOperAnd */
    const BoolS3D operator & (const BoolS3D &) const;   // and each element in array
    /** See @ref BoolSOperOr */
    const BoolS3D operator | (bool) const;              // or with every element in array
    /** See @ref BoolSOperOr */
    const BoolS3D operator | (const BoolS3D &) const;   // or each element in array
    /** See @ref BoolSOperXor */
    const BoolS3D operator ^ (bool) const;              // exclusive or with every element in array
    /** See @ref BoolSOperXor */
    const BoolS3D operator ^ (const BoolS3D &) const;   // exclusive or each element in array
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (bool) const;                      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolS3D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (bool) const;                      // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolS3D &) const;           // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    BoolS3D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    BoolS3D &operator = (bool);                         // equal
    /** See @ref BoolSOperEqual */
    BoolS3D &operator = (const BoolS3D &);              // equal
    /** See @ref BoolSOperEqual */
    BoolS3D &operator = (const StringS &);
    /** See @ref BoolSOperEqual */
    BoolS3D &operator = (const char *);
    /** See @ref BoolSOperEqual */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
        BoolS3D &operator = (const bool (&arr)[DIM1][DIM2][DIM3]);           // Static C array constructor
    /** See @ref BoolSOperAndEq */
    BoolS3D &operator &= (bool);                        // and equal
    /** See @ref BoolSOperAndEq */
    BoolS3D &operator &= (const BoolS3D &);             // and equal
    /** See @ref BoolSOperOrEqual */
    BoolS3D &operator |= (bool);                        // or equal
    /** See @ref BoolSOperOrEqual */
    BoolS3D &operator |= (const BoolS3D &);             // or equal
    /** See @ref BoolSOperXorEqual */
    BoolS3D &operator ^= (bool);                        // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolS3D &operator ^= (const BoolS3D &);             // exclusive or equal
    // Services
    /** See @ref NNType_GetScalarValue "GetScalarValue" */
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    BoolS3D Slice(int start, int end) const;      // readable version
    /** See @ref Type_Array_Slice */
    BoolS3DRef Slice(int start, int end);                  // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWBoolS3DIter Begin();                        // read / write version
    /** See @ref Type_Iter_Traversal */
    const RBoolS3DIter Begin() const;                   // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWBoolS3DIter RBegin();                       // read / write version
    /** See @ref Type_Iter_Traversal */
    const RBoolS3DIter RBegin() const;                  // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(bool) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(bool) const;
    /** See @ref NNType_Cond_AllNotEqual */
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
/** @} */

// ***************************************************************************** 
// BoolM3D class

/** @defgroup BoolM3D Multisite 3-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Class for BoolM 3-dimensional  array */
class BoolM3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit BoolM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit BoolM3D(int dim3, int dim2, int dim1, bool val);     // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit BoolM3D(int dim3, int dim2, int dim1, const BoolM &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit BoolM3D(const StringS &);                  // Expr constructor
    /** See @ref Type_Array_Const */
    explicit BoolM3D(const char *);                     // Expr constructor
    /** See @ref Type_Array_Const */
    BoolM3D(const BoolS3D &);                           // initialization constructor from S3D
    /** See @ref Type_Array_Const */
    explicit BoolM3D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    BoolM3D(const BoolM3D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    BoolM3D(const BoolM2D &);                           // construct from M2D
    /** See @ref Type_Array_Const */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    BoolM3D(const bool (&arr)[DIM1][DIM2][DIM3]);             // Static C array constructor
    /** See @ref Type_Array_Const */
    ~BoolM3D();                                         // destructor

    // Special operators
//    BoolM2D &operator [] (int);            // read/write a location
    /** See @ref Type_Array_Oper */
    const BoolM2D operator [] (int) const;              // read a location
    /** See @ref Type_Array_Oper */
    BoolS3DRef operator [] (SITE);                        // access to data on specified site
    /** See @ref Type_Array_Oper */
    const BoolS3D operator [] (SITE) const;             // safe access version for reading

    // Unary operators
    /** See @ref BoolSOperNot */
    const BoolM3D operator ! () const;                  // not operation
    // Logical operators
    /** See @ref BoolSOperAnd */
    const BoolM3D operator & (bool) const;              // and each element
    /** See @ref BoolSOperAnd */
    const BoolM3D operator & (const BoolM &) const;     // and each element
    /** See @ref BoolSOperAnd */
    const BoolM3D operator & (const BoolS3D &) const;   // and each site
    /** See @ref BoolSOperAnd */
    const BoolM3D operator & (const BoolM3D &) const;   // and
    /** See @ref BoolSOperOr */
    const BoolM3D operator | (bool) const;              // or each element
    /** See @ref BoolSOperOr */
    const BoolM3D operator | (const BoolM &) const;     // or each element
    /** See @ref BoolSOperOr */
    const BoolM3D operator | (const BoolS3D &) const;   // or each site
    /** See @ref BoolSOperOr */
    const BoolM3D operator | (const BoolM3D &) const;   // or
    /** See @ref BoolSOperXor */
    const BoolM3D operator ^ (bool) const;              // exclusive or each element
    /** See @ref BoolSOperXor */
    const BoolM3D operator ^ (const BoolM &) const;     // exclusive or each element
    /** See @ref BoolSOperXor */
    const BoolM3D operator ^ (const BoolS3D &) const;   // exclusive or each site
    /** See @ref BoolSOperXor */
    const BoolM3D operator ^ (const BoolM3D &) const;   // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (bool) const;                      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolM &) const;             // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolS3D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolM3D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (bool) const;                      // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolM &) const;             // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolS3D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolM3D &) const;           // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    BoolM3D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    BoolM3D &operator = (bool);                         // equal
    /** See @ref BoolSOperEqual */
    BoolM3D &operator = (const BoolM &);                // equal
    /** See @ref BoolSOperEqual */
    BoolM3D &operator = (const BoolS3D &);              // equal
    /** See @ref BoolSOperEqual */
    BoolM3D &operator = (const BoolM3D &);              // equal
    /** See @ref BoolSOperEqual */
    BoolM3D &operator = (const BoolM2D &);              // equal
    /** See @ref BoolSOperEqual */
    BoolM3D &operator = (const StringS &);
    /** See @ref BoolSOperEqual */
    BoolM3D &operator = (const char *);
    /** See @ref BoolSOperEqual */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
        BoolM3D &operator = (const bool (&arr)[DIM1][DIM2][DIM3]);           // Static C array constructor
    /** See @ref BoolSOperAndEq */
    BoolM3D &operator &= (bool);                        // and equal
    /** See @ref BoolSOperAndEq */
    BoolM3D &operator &= (const BoolM &);               // and equal
    /** See @ref BoolSOperAndEq */
    BoolM3D &operator &= (const BoolS3D &);             // and equal
    /** See @ref BoolSOperAndEq */
    BoolM3D &operator &= (const BoolM3D &);             // and equal
    /** See @ref BoolSOperOrEqual */
    BoolM3D &operator |= (bool);                        // or equal
    /** See @ref BoolSOperOrEqual */
    BoolM3D &operator |= (const BoolM &);               // or equal
    /** See @ref BoolSOperOrEqual */
    BoolM3D &operator |= (const BoolS3D &);             // or equal
    /** See @ref BoolSOperOrEqual */
    BoolM3D &operator |= (const BoolM3D &);             // or equal
    /** See @ref BoolSOperXorEqual */
    BoolM3D &operator ^= (bool);                        // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolM3D &operator ^= (const BoolM &);               // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolM3D &operator ^= (const BoolS3D &);             // exclusive or equal
    /** See @ref BoolSOperXorEqual */
    BoolM3D &operator ^= (const BoolM3D &);             // exclusive or equal
    // Services
    /** See @ref NNType_GetScalarValue "GetScalarValue" */
    bool GetScalarValue() const;                        // return single value if configured as a SV_SCALAR_S
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    BoolM3D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    BoolM3D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    BoolM3DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    BoolM3DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, bool val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const BoolM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, const BoolM2D &val);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, const BoolM1D &val);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, int index1, const BoolM &val);
    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(bool) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolM &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolS3D &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(bool) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolM &) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolS3D &) const;
    /** See @ref NNType_Cond_AllNotEqual */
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
/** @} */

// *****************************************************************************
// RWArrayOfBoolSIter class - Read / Write data iterator class for ArrayOfBoolS class.

class ArrayOfBoolS;                                     // forward reference

/** @defgroup BoolArrayOfS ArrayOf Site-Less (single-valued)
@{
@ingroup Bool_Arrays
*/
/** @brief Read-write iterator for ArrayOf BoolS */
class RWArrayOfBoolSIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolSIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolSIter(const RWArrayOfBoolSIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfBoolSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfBoolSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfBoolSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolSIter &operator = (const RWArrayOfBoolSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolSIter &operator = (ArrayOfBoolS &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    BoolS &operator * ();                               // access for read / write
    /** See @ref Type_Iter_Traversal */
    const BoolS operator * () const;                    // access for read only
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
// RArrayOfBoolSIter class - Read only data iterator class for ArrayOfBoolS class.

/** @brief Read-only iterator for ArrayOf BoolS */
class RArrayOfBoolSIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfBoolSIter();
    /** See @ref Type_Iter_Const */
    RArrayOfBoolSIter(const RArrayOfBoolSIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfBoolSIter(const RWArrayOfBoolSIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfBoolSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfBoolSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfBoolSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfBoolSIter &operator = (const RArrayOfBoolSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolSIter &operator = (const RWArrayOfBoolSIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolSIter &operator = (const ArrayOfBoolS &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const BoolS operator * () const;                    // access for read only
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
// ArrayOfBoolS class

/** @brief Class for ArrayOf BoolS */
class ArrayOfBoolS : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS(int size = 0);                // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS(int size, const BoolS &val);  // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS(const MagicVar &);                     // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS(ArrayOfBoolS &);              // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfBoolS(const ArrayOfBoolS &);                 // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfBoolS();                                    // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    BoolS &operator [] (int);                           // read or write a location
    /** See @ref Type_Array_Oper */
    const BoolS operator [] (int) const;                // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolS &) const;             // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfBoolS &) const;      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolS &) const;             // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfBoolS &) const;      // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS &operator = (const BoolS &);           // equal
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS &operator = (const ArrayOfBoolS &);    // equal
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
    const ArrayOfBoolS Slice(int start, int end) const; // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfBoolS Slice(int start, int end);             // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const BoolS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolSIter Begin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolSIter Begin() const;              // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolSIter RBegin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolSIter RBegin() const;             // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolS &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const ArrayOfBoolS &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolS &) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const ArrayOfBoolS &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const BoolS &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfBoolS &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const BoolS &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfBoolS &) const;

    friend class RWArrayOfBoolSIter;
    friend class RArrayOfBoolSIter;
protected:
    explicit ArrayOfBoolS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfBoolMIter class - Read / Write data iterator class for ArrayOfBoolM class.

/** @brief Class for ArrayOf BoolM */
class ArrayOfBoolM;                                     // forward reference

/** @defgroup BoolMArrayOf ArrayOf Multisite
@{
@ingroup Bool_Arrays
*/
/** @brief Read-write iterator for ArrayOf BoolM */
class RWArrayOfBoolMIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolMIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolMIter(const RWArrayOfBoolMIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfBoolMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfBoolMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfBoolMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolMIter &operator = (const RWArrayOfBoolMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolMIter &operator = (ArrayOfBoolM &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    BoolM &operator * ();                               // access for read / write
    /** See @ref Type_Iter_Traversal */
    const BoolM operator * () const;                    // access for read only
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
// RArrayOfBoolMIter class - Read only data iterator class for ArrayOfBoolM class.

/** @brief Read-only iterator for ArrayOf BoolM */
class RArrayOfBoolMIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfBoolMIter();
    /** See @ref Type_Iter_Const */
    RArrayOfBoolMIter(const RArrayOfBoolMIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfBoolMIter(const RWArrayOfBoolMIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfBoolMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfBoolMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfBoolMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfBoolMIter &operator = (const RArrayOfBoolMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolMIter &operator = (const RWArrayOfBoolMIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolMIter &operator = (const ArrayOfBoolM &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const BoolM operator * () const;                    // access for read only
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
// ArrayOfBoolM class

/** @brief Class for ArrayOf BoolM */
class ArrayOfBoolM : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM(int size = 0);                // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM(int size, const BoolM &val);  // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM(const MagicVar &);                     // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM(ArrayOfBoolM &);              // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfBoolM(const ArrayOfBoolM &);                 // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfBoolM();                                    // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    BoolM &operator [] (int);                           // read or write a location
    /** See @ref Type_Array_Oper */
    const BoolM operator [] (int) const;                // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolM &) const;             // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfBoolM &) const;      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolM &) const;             // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfBoolM &) const;      // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM &operator = (const BoolM &);           // equal
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM &operator = (const ArrayOfBoolM &);    // equal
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
    const ArrayOfBoolM Slice(int start, int end) const; // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfBoolM Slice(int start, int end);             // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const BoolM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolMIter Begin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolMIter Begin() const;              // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolMIter RBegin();                  // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolMIter RBegin() const;             // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolM &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const ArrayOfBoolM &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolM &) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const ArrayOfBoolM &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const BoolM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfBoolM &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const BoolM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfBoolM &) const;

    friend class RWArrayOfBoolMIter;
    friend class RArrayOfBoolMIter;
protected:
    explicit ArrayOfBoolM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfBoolS1DIter class - Read / Write data iterator class for ArrayOfBoolS1D class.

class ArrayOfBoolS1D;                                   // forward reference

/** @defgroup BoolArrayOfS1D ArrayOf Site-Less (single-valued) 1-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Read-write iterator for ArrayOf BoolS1D */
class RWArrayOfBoolS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS1DIter(const RWArrayOfBoolS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfBoolS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfBoolS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfBoolS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS1DIter &operator = (const RWArrayOfBoolS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS1DIter &operator = (ArrayOfBoolS1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    BoolS1D &operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const BoolS1D operator * () const;                  // access for read only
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
// RArrayOfBoolS1DIter class - Read only data iterator class for ArrayOfBoolS1D class.

/** @brief Read-only iterator for ArrayOf BoolS1D */
class RArrayOfBoolS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS1DIter(const RArrayOfBoolS1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS1DIter(const RWArrayOfBoolS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfBoolS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfBoolS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfBoolS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS1DIter &operator = (const RArrayOfBoolS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS1DIter &operator = (const RWArrayOfBoolS1DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS1DIter &operator = (const ArrayOfBoolS1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const BoolS1D operator * () const;                  // access for read only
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
// ArrayOfBoolS1D class

/** @brief Class for ArrayOf BoolS1D */
class ArrayOfBoolS1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS1D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS1D(int size, const BoolS1D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS1D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS1D(ArrayOfBoolS1D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfBoolS1D(const ArrayOfBoolS1D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfBoolS1D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    BoolS1D &operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const BoolS1D operator [] (int) const;              // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolS1D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfBoolS1D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolS1D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfBoolS1D &) const;    // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS1D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS1D &operator = (const BoolS1D &);       // equal
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS1D &operator = (const ArrayOfBoolS1D &);    // equal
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
    const ArrayOfBoolS1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfBoolS1D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const BoolS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolS1DIter Begin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolS1DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolS1DIter RBegin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolS1DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolS1D &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const ArrayOfBoolS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolS1D &) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const ArrayOfBoolS1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const BoolS1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfBoolS1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const BoolS1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfBoolS1D &) const;

    friend class RWArrayOfBoolS1DIter;
    friend class RArrayOfBoolS1DIter;
protected:
    explicit ArrayOfBoolS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfBoolM1DIter class - Read / Write data iterator class for ArrayOfBoolM1D class.

class ArrayOfBoolM1D;                                   // forward reference

/** @defgroup BoolArrayOfM1D ArrayOf Multisite 1-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Read-write iterator for ArrayOf BoolM1D */
class RWArrayOfBoolM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM1DIter(const RWArrayOfBoolM1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfBoolM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Array_Cond */
    bool operator == (const RWArrayOfBoolM1DIter &) const;
    /** See @ref Type_Array_Cond */
    bool operator != (const RWArrayOfBoolM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM1DIter &operator = (const RWArrayOfBoolM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM1DIter &operator = (ArrayOfBoolM1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    BoolM1D &operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const BoolM1D operator * () const;                  // access for read only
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
// RArrayOfBoolM1DIter class - Read only data iterator class for ArrayOfBoolM1D class.

/** @brief Read-only iterator for ArrayOf BoolM1D */
class RArrayOfBoolM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM1DIter(const RArrayOfBoolM1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM1DIter(const RWArrayOfBoolM1DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfBoolM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfBoolM1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfBoolM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM1DIter &operator = (const RArrayOfBoolM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM1DIter &operator = (const RWArrayOfBoolM1DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM1DIter &operator = (const ArrayOfBoolM1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const BoolM1D operator * () const;                  // access for read only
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
// ArrayOfBoolM1D class

/** @brief Class for ArrayOf BoolM1D */
class ArrayOfBoolM1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM1D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM1D(int size, const BoolM1D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM1D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM1D(ArrayOfBoolM1D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfBoolM1D(const ArrayOfBoolM1D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfBoolM1D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    BoolM1D &operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const BoolM1D operator [] (int) const;              // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolM1D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfBoolM1D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolM1D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfBoolM1D &) const;    // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM1D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM1D &operator = (const BoolM1D &);       // equal
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM1D &operator = (const ArrayOfBoolM1D &);    // equal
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
    const ArrayOfBoolM1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfBoolM1D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const BoolM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolM1DIter Begin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolM1DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolM1DIter RBegin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolM1DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolM1D &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const ArrayOfBoolM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolM1D &) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const ArrayOfBoolM1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const BoolM1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfBoolM1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const BoolM1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfBoolM1D &) const;

    friend class RWArrayOfBoolM1DIter;
    friend class RArrayOfBoolM1DIter;
protected:
    explicit ArrayOfBoolM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfBoolS2DIter class - Read / Write data iterator class for ArrayOfBoolS2D class.

class ArrayOfBoolS2D;                                   // forward reference

/** @defgroup BoolArrayOfS2D ArrayOf Site-Less (single-valued) 2-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Read-write iterator for ArrayOf BoolS2D */
class RWArrayOfBoolS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS2DIter(const RWArrayOfBoolS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfBoolS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfBoolS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfBoolS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS2DIter &operator = (const RWArrayOfBoolS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS2DIter &operator = (ArrayOfBoolS2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    BoolS2D &operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const BoolS2D operator * () const;                  // access for read only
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
// RArrayOfBoolS2DIter class - Read only data iterator class for ArrayOfBoolS2D class.

/** @brief Read-only iterator for ArrayOf BoolS2D */
class RArrayOfBoolS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS2DIter(const RArrayOfBoolS2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS2DIter(const RWArrayOfBoolS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfBoolS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfBoolS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfBoolS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS2DIter &operator = (const RArrayOfBoolS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS2DIter &operator = (const RWArrayOfBoolS2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS2DIter &operator = (const ArrayOfBoolS2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const BoolS2D operator * () const;                  // access for read only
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
// ArrayOfBoolS2D class

/** @brief Class for ArrayOf BoolS2D */
class ArrayOfBoolS2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS2D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS2D(int size, const BoolS2D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS2D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS2D(ArrayOfBoolS2D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfBoolS2D(const ArrayOfBoolS2D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfBoolS2D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    BoolS2D &operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const BoolS2D operator [] (int) const;              // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolS2D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfBoolS2D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolS2D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfBoolS2D &) const;    // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS2D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS2D &operator = (const BoolS2D &);       // equal
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS2D &operator = (const ArrayOfBoolS2D &);    // equal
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
    const ArrayOfBoolS2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfBoolS2D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const BoolS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolS2DIter Begin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolS2DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolS2DIter RBegin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolS2DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolS2D &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const ArrayOfBoolS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolS2D &) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const ArrayOfBoolS2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const BoolS2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfBoolS2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const BoolS2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfBoolS2D &) const;

    friend class RWArrayOfBoolS2DIter;
    friend class RArrayOfBoolS2DIter;
protected:
    explicit ArrayOfBoolS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfBoolM2DIter class - Read / Write data iterator class for ArrayOfBoolM2D class.

class ArrayOfBoolM2D;                                   // forward reference

/** @defgroup BoolArrayOfM2D ArrayOf Multisite 2-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Read-write iterator for ArrayOf BoolM2D */
class RWArrayOfBoolM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM2DIter(const RWArrayOfBoolM2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfBoolM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfBoolM2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfBoolM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM2DIter &operator = (const RWArrayOfBoolM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM2DIter &operator = (ArrayOfBoolM2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    BoolM2D &operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const BoolM2D operator * () const;                  // access for read only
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
// RArrayOfBoolM2DIter class - Read only data iterator class for ArrayOfBoolM2D class.

/** @brief Read-only iterator for ArrayOf BoolM2D */
class RArrayOfBoolM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM2DIter(const RArrayOfBoolM2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM2DIter(const RWArrayOfBoolM2DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfBoolM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfBoolM2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfBoolM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM2DIter &operator = (const RArrayOfBoolM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM2DIter &operator = (const RWArrayOfBoolM2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM2DIter &operator = (const ArrayOfBoolM2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const BoolM2D operator * () const;                  // access for read only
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
// ArrayOfBoolM2D class

/** @brief Class for ArrayOf BoolM2D */
class ArrayOfBoolM2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM2D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM2D(int size, const BoolM2D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM2D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM2D(ArrayOfBoolM2D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfBoolM2D(const ArrayOfBoolM2D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfBoolM2D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    BoolM2D &operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const BoolM2D operator [] (int) const;              // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolM2D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfBoolM2D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolM2D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfBoolM2D &) const;    // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM2D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM2D &operator = (const BoolM2D &);       // equal
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM2D &operator = (const ArrayOfBoolM2D &);    // equal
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
    const ArrayOfBoolM2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfBoolM2D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const BoolM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolM2DIter Begin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolM2DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolM2DIter RBegin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolM2DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolM2D &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const ArrayOfBoolM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolM2D &) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const ArrayOfBoolM2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const BoolM2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfBoolM2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const BoolM2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfBoolM2D &) const;

    friend class RWArrayOfBoolM2DIter;
    friend class RArrayOfBoolM2DIter;
protected:
    explicit ArrayOfBoolM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfBoolS3DIter class - Read / Write data iterator class for ArrayOfBoolS3D class.

class ArrayOfBoolS3D;                                   // forward reference

/** @defgroup BoolArrayOfS3D ArrayOf Site-Less (single-valued) 3-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Read-write iterator for ArrayOf BoolS3D */
class RWArrayOfBoolS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS3DIter(const RWArrayOfBoolS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfBoolS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfBoolS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfBoolS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS3DIter &operator = (const RWArrayOfBoolS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolS3DIter &operator = (ArrayOfBoolS3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    BoolS3D &operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const BoolS3D operator * () const;                  // access for read only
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
// RArrayOfBoolS3DIter class - Read only data iterator class for ArrayOfBoolS3D class.

/** @brief Read-only iterator for ArrayOf BoolS3D */
class RArrayOfBoolS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS3DIter(const RArrayOfBoolS3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS3DIter(const RWArrayOfBoolS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfBoolS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfBoolS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfBoolS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS3DIter &operator = (const RArrayOfBoolS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS3DIter &operator = (const RWArrayOfBoolS3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolS3DIter &operator = (const ArrayOfBoolS3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const BoolS3D operator * () const;                  // access for read only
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
// ArrayOfBoolS3D class

/** @brief Class for ArrayOf BoolS3D */
class ArrayOfBoolS3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS3D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS3D(int size, const BoolS3D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS3D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolS3D(ArrayOfBoolS3D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfBoolS3D(const ArrayOfBoolS3D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfBoolS3D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    BoolS3D &operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const BoolS3D operator [] (int) const;              // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolS3D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfBoolS3D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolS3D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfBoolS3D &) const;    // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS3D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS3D &operator = (const BoolS3D &);       // equal
    /** See @ref BoolSOperEqual */
    ArrayOfBoolS3D &operator = (const ArrayOfBoolS3D &);    // equal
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
    const ArrayOfBoolS3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfBoolS3D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const BoolS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolS3DIter Begin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolS3DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolS3DIter RBegin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolS3DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolS3D &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const ArrayOfBoolS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolS3D &) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const ArrayOfBoolS3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const BoolS3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfBoolS3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const BoolS3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfBoolS3D &) const;

    friend class RWArrayOfBoolS3DIter;
    friend class RArrayOfBoolS3DIter;
protected:
    explicit ArrayOfBoolS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfBoolM3DIter class - Read / Write data iterator class for ArrayOfBoolM3D class.

class ArrayOfBoolM3D;                                   // forward reference

/** @defgroup BoolArrayOfM3D ArrayOf Multisite 3-dimensional array
@{
@ingroup Bool_Arrays
*/
/** @brief Read-write iterator for ArrayOf BoolM3D */
class RWArrayOfBoolM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM3DIter(const RWArrayOfBoolM3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfBoolM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfBoolM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfBoolM3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfBoolM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM3DIter &operator = (const RWArrayOfBoolM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfBoolM3DIter &operator = (ArrayOfBoolM3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    BoolM3D &operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const BoolM3D operator * () const;                  // access for read only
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
// RArrayOfBoolM3DIter class - Read only data iterator class for ArrayOfBoolM3D class.

/** @brief Read-only iterator for ArrayOf BoolM3D */
class RArrayOfBoolM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM3DIter(const RArrayOfBoolM3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM3DIter(const RWArrayOfBoolM3DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfBoolM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfBoolM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfBoolM3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfBoolM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM3DIter &operator = (const RArrayOfBoolM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM3DIter &operator = (const RWArrayOfBoolM3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfBoolM3DIter &operator = (const ArrayOfBoolM3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const BoolM3D operator * () const;                  // access for read only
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
// ArrayOfBoolM3D class

/** @brief Class for ArrayOf BoolM3D */
class ArrayOfBoolM3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM3D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM3D(int size, const BoolM3D &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM3D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfBoolM3D(ArrayOfBoolM3D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfBoolM3D(const ArrayOfBoolM3D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfBoolM3D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    BoolM3D &operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const BoolM3D operator [] (int) const;              // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const BoolM3D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfBoolM3D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const BoolM3D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfBoolM3D &) const;    // logical not equal
    // Assignment operators
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM3D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM3D &operator = (const BoolM3D &);       // equal
    /** See @ref BoolSOperEqual */
    ArrayOfBoolM3D &operator = (const ArrayOfBoolM3D &);    // equal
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
    const ArrayOfBoolM3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfBoolM3D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const BoolM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolM3DIter Begin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolM3DIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfBoolM3DIter RBegin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfBoolM3DIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const BoolM3D &) const;
    /** See @ref NNType_Cond_AnyEqual */
    bool AnyEqual(const ArrayOfBoolM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const BoolM3D &) const;
    /** See @ref NNType_Cond_AllNotEqual */
    bool AllNotEqual(const ArrayOfBoolM3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const BoolM3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfBoolM3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const BoolM3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfBoolM3D &) const;

    friend class RWArrayOfBoolM3DIter;
    friend class RArrayOfBoolM3DIter;
protected:
    explicit ArrayOfBoolM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

/** @} */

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

/** @} */

