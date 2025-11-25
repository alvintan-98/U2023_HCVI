#pragma once

#include "BasicEnumVars.h"
#include "BasicEnumRefVars.h"
#include "BoolVars.h"
#include "IntVars.h"
#include "StringVars.h"

#include <typeinfo>

// ****************************** Unison ***************************************
// EnumVars.h
// Structured variable definitions for Enum classes.
// ****************************** Unison ***************************************

/** @file
@brief Defines @ref Enum "Enum" structured variables */
/** @defgroup Enum Enumerations
@{
@ingroup StructuredVariables
*/
namespace UTL {

// ***************************************************************************** 
// EnumS template

/** @defgroup EnumSM Enum Site-less and Multisite
@{
@ingroup Enum
@par Enum
        
The Enum structured variable types are implemented from a C++
template which expects a fundamental <i>enum</i> as its argument.
The template syntax uses \<enum_name\> to designate the enum
parameter.
@par System Enums
            
Nearly all of the system-supplied enums also have public typedefs
to allow system enum use without needing to create a new type.

For example, the UTL Function code below only allows the user to
enter #VI_CONNECT_MODE values to the my_mode argument.

@code
IntS MyRoutine(VIConnectModeM my_mode)
{
@endcode

VIConnectModeM is an EnumM publicly declared as
@code
typedef EnumM<VI_CONNECT_MODE> VIConnectModeM;  
@endcode
*/
/** @brief Template class for EnumS */
template <typename EN>
class EnumS : public BasicEnumS
{
public:
    /** @defgroup Enum_INSTANTIATION Instantiation and Initialization
    @{
    @ingroup EnumSM
    The Enum structured variable types are implemented from a C++
    template which expects a fundamental <i>enum</i> as its argument.
    The template syntax uses \<enum_name\> to designate the enum
    parameter.

    For example, the UTL Function code below only allows the user to
    enter #VI_CONNECT_MODE values to the my_mode argument.

    @code
IntS MyRoutine(VIConnectModeM my_mode)
{
    
    @endcode
            
    VIConnectModeM is an EnumM publicly declared as
    @code
typedef EnumM<VI_CONNECT_MODE> VIConnectModeM;  
    @endcode

    */
    // Administration
    /**
    @par Enum Constructors
    

    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ <dfn> &lt;Type&gt;::&lt;Type&gt; (); </dfn> }
         @cell{ EnumS\, EnumM }
         @cell{ Instantiates the variable and leaves it non-initialized.  }
      @endrow
      @startrow
         @cell{ <dfn> &lt;Type&gt;::&lt;Type&gt; (int val); </dfn> }
         @cell{ EnumS\, EnumM }
         @cell{ Instantiates the variable and initializes all loaded
                sites with a single value of the corresponding fundamental type.  }
      @endrow
      @startrow
         @cell{ <dfn> &lt;Type&gt;::&lt;Type&gt; (enum); </dfn> }
         @cell{ EnumS\, EnumM }
         @cell{ Instantiates the variable and initializes all loaded
                sites with a single value of the corresponding
                fundamental type. }
      @endrow
      @startrow
         @cell{ <dfn> &lt;Type&gt;::&lt;Type&gt; (const &lt;Type&gt;& val); </dfn> }
         @cell{ All types }
         @cell{ Copy constructor\, instantiates the variable and initializes it from a variable of the same type.  }
      @endrow
      @startrow
         @cell{ <dfn> &lt;TypeS&gt;::&lt;TypeS&gt; (const MagicVar &); </dfn> }
         @cell{ All types }
         @cell{ Instantiates the variable and initializes it from a built-in value such as #UTL_VOID.  }
      @endrow
      @startrow
         @cell{ <dfn> &lt;TypeM&gt;::&lt;TypeM&gt; (const &lt;TypeS&gt;& val); </dfn> }
         @cell{ EnumM }
         @cell{ Instantiates the variable and initializes it from a single-site value.  }
      @endrow
      @startrow
         @cell{ <dfn> &lt;Type&gt;::~&lt;Type&gt; (); </dfn> }
         @cell{ All types }
         @cell{ Destructor called when object is destroyed.}
      @endrow
    @endtable
    
    @par Examples
              
    @code
enum COLOR { RED, BLUE, GREEN};  // global fundamental enum named COLOR

...
EnumS<COLOR> my_EnumS(1);
EnumS<COLOR> my_color_EnumS(COLOR) ;
IntS my_int=2;
EnumS<COLOR> my_color_enum;
EnumS<COLOR> my_color_var = BLUE;
EnumS<COLOR> my_other_color(my_color_var);
EnumS<COLOR> my_uninit_enum(UTL_VOID);
EnumS<COLOR> my_int_enum(my_int);
EnumM<COLOR> my_EnumM(my_color_var);
EnumM<COLOR> my_color_enumM;
EnumM<COLOR> my_color_varM = BLUE;
...
    @endcode
    */
    EnumS();                                            // default constructor
    /** See @ref EnumS::EnumS() */
    EnumS(EN);                                          // initialization constructor
    /** See @ref EnumS::EnumS() */
    explicit EnumS(int);                                // initialization constructor (helps with ored enums during construction)
    /** See @ref EnumS::EnumS() */
    explicit EnumS(const IntS);                         // initialization constructor
    /** See @ref EnumS::EnumS() */
    EnumS(const BasicEnumS & val);                      // Adapter constructor
    /** See @ref EnumS::EnumS() */
    explicit EnumS(const MagicVar &);                            // initialize with UTL_VOID, etc.
    /** See @ref EnumS::EnumS() */
    EnumS(const EnumS<EN> &);                           // copy constructor
    /** See @ref EnumS::EnumS() */
    ~EnumS();                                           // destructor
    /** @} */

    // Bitwise operators
    /** @defgroup Enum_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Bitwise */
    const EnumS operator << (unsigned int) const;       // left shift
    /** See @ref Type_Bitwise */
    const EnumS operator >> (unsigned int) const;       // right shift
    /** See @ref Type_Bitwise */
    const EnumS operator & (EN) const;                  // and
    /** See @ref Type_Bitwise */
    const EnumS operator & (const EnumS &) const;       // and
    /** See @ref Type_Bitwise */
    const EnumS operator | (EN) const;                  // or
    /** See @ref Type_Bitwise */
    const EnumS operator | (const EnumS &) const;       // or
    /** See @ref Type_Bitwise */
    const EnumS operator ^ (EN) const;                  // exclusive or
    /** See @ref Type_Bitwise */
    const EnumS operator ^ (const EnumS &) const;       // exclusive or
    /** @} */

    // Conditional operators
    /** @defgroup Enum_COND Conditional Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator == (EN) const;                        // logical equal
    /** See @ref Type_Cond */
    bool operator == (const EnumS &) const;             // logical equal
    /** See @ref Type_Cond */
    bool operator != (EN) const;                        // logical not equal
    /** See @ref Type_Cond */
    bool operator != (const EnumS &) const;             // logical not equal
    /** See @ref Type_Cond */
    bool operator < (EN) const;                         // logical less than
    /** See @ref Type_Cond */
    bool operator < (const EnumS &) const;              // logical less than
    /** See @ref Type_Cond */
    bool operator <= (EN) const;                        // logical less than or equal
    /** See @ref Type_Cond */
    bool operator <= (const EnumS &) const;             // logical less than or equal
    /** See @ref Type_Cond */
    bool operator > (EN) const;                         // logical greater than
    /** See @ref Type_Cond */
    bool operator > (const EnumS &) const;              // logical greater than
    /** See @ref Type_Cond */
    bool operator >= (EN) const;                        // logical greater than or equal
    /** See @ref Type_Cond */
    bool operator >= (const EnumS &) const;             // logical greater than or equal
    /** @} */

    // Assignment operators
    /** @defgroup Enum_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Assign */
    EnumS &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
    /** See @ref Type_Assign */
    EnumS &operator = (EN);                             // equal
    /** See @ref Type_Assign */
    EnumS &operator = (const EnumS &);                  // equal
    /** See @ref Type_Assign */
    EnumS &operator <<= (unsigned int);                 // left shift equal
    /** See @ref Type_Assign */
    EnumS &operator >>= (unsigned int);                 // right shift equal
    /** See @ref Type_Assign */
    EnumS &operator &= (EN);                            // and equal
    /** See @ref Type_Assign */
    EnumS &operator &= (const EnumS &);                 // and equal
    /** See @ref Type_Assign */
    EnumS &operator |= (EN);                            // or equal
    /** See @ref Type_Assign */
    EnumS &operator |= (const EnumS &);                 // or equal
    /** See @ref Type_Assign */
    EnumS &operator ^= (EN);                            // exclusive or equal
    /** See @ref Type_Assign */
    EnumS &operator ^= (const EnumS &);                 // exclusive or equal
    /** @} */

    // Casting operators
    /** @defgroup Enum_CAST Type Casting Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Cast_Oper */
    operator EN () const;                               // get an enum back
    /** See @ref Type_Cast_Oper */
    operator const IntS () const;                       // get an IntS back
    /** @} */
    /** @defgroup Enum_Name Enum Name
    @{
    @ingroup EnumSM
    */
    /** @par Synopsis
    
    - StringS GetEnumName() const;
    
    @par Description
            
    Get the name of the contained enumeration, as a StringS.
    */
    StringS GetEnumName() const;                        // Get the name of the contained enumeration
    /** @} */

    /** @defgroup Enum_CAST Type Casting Operators & BIFs
    @{
    @ingroup EnumSM
    */
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    EN GetScalarValue() const;                          // return scalar value
    /** @} */

    // The following methods are provided because the compiler defines
    // constant values as an int which would normally require the user
    // to cast the const value. Example: (unsigned)10. These inline
    // methods do the cast for the user without any incurred performance.

    /** @defgroup Enum_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Bitwise */
    const EnumS operator << (int) const;                // left shift
    /** See @ref Type_Bitwise */
    const EnumS operator >> (int) const;                // right shift
    /** @} */
    /** @defgroup Enum_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Assign */
    EnumS &operator <<= (int);                          // left shift equal
    /** See @ref Type_Assign */
    EnumS &operator >>= (int);                          // right shift equal
    /** @} */

    typedef EN type;
    enum //SPR 158280, vkurkchi
    {
        TYPE = SV_ENUM,
        CFG  = SV_SCALAR_S
    };
protected:
    explicit EnumS(const UTL_NO_ARGS &) : BasicEnumS(UTL_NO_ARGS()) {}
    friend class EnumM<EN>;
    friend class EnumSL<EN>;
    friend class ArrayOfEnumS<EN>;
    friend class RArrayOfEnumSIter<EN>;
    friend class RWArrayOfEnumSIter<EN>;
};

// *****************************************************************************
// EnumM template

/** @brief Template class for EnumM */
template <typename EN>
class EnumM : public BasicEnumM
{
public:
    // Administration
    /** @defgroup Enum_INSTANTIATION Instantiation and Initialization
    @{
    @ingroup EnumSM
    */
    /** See @ref EnumS::EnumS() */
    EnumM();                                            // default constructor
    /** See @ref EnumS::EnumS() */
    EnumM(EN);                                          // initialization constructor
    /** See @ref EnumS::EnumS() */
    explicit EnumM(const IntM);                         // initialization constructor
    /** See @ref EnumS::EnumS() */
    EnumM(const BasicEnumM &val);                       // adapter constructor
    /** See @ref EnumS::EnumS() */
    EnumM(const EnumS<EN> &);                           // initialization constructor
    /** See @ref EnumS::EnumS() */
    explicit EnumM(const MagicVar &);                            // initialize with UTL_VOID, etc.
    /** See @ref EnumS::EnumS() */
    EnumM(const EnumM &);                               // copy constructor
    /** See @ref EnumS::EnumS() */
    ~EnumM();                                           // destructor
    /** @} */

    /** @defgroup Enum_Site Site Access Operators
    @{
    @ingroup EnumSM
    */
    // Special operators
    /** See @ref Site_Operators */
    EnumSRef<EN> operator [] (SITE);                      // access to data on specified site
    /** See @ref Site_Operators */
    const EnumS<EN> operator [] (SITE) const;           // safe access version for reading
    /** @} */

    // Bitwise operators
    /** @defgroup Enum_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Bitwise */
    const EnumM operator << (unsigned int) const;       // left shift
    /** See @ref Type_Bitwise */
    const EnumM operator >> (unsigned int) const;       // right shift
    /** See @ref Type_Bitwise */
    const EnumM operator & (EN) const;                  // and
    /** See @ref Type_Bitwise */
    const EnumM operator & (const EnumS<EN> &) const;   // and
    /** See @ref Type_Bitwise */
    const EnumM operator & (const EnumM &) const;       // and
    /** See @ref Type_Bitwise */
    const EnumM operator | (EN) const;                  // or
    /** See @ref Type_Bitwise */
    const EnumM operator | (const EnumS<EN> &) const;   // or
    /** See @ref Type_Bitwise */
    const EnumM operator | (const EnumM &) const;       // or
    /** See @ref Type_Bitwise */
    const EnumM operator ^ (EN) const;                  // exclusive or
    /** See @ref Type_Bitwise */
    const EnumM operator ^ (const EnumS<EN> &) const;   // exclusive or
    /** See @ref Type_Bitwise */
    const EnumM operator ^ (const EnumM &) const;       // exclusive or
    /** @} */

    // Conditional operators
    /** @defgroup Enum_COND Conditional Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Cond */
    bool operator == (EN) const;                        // logical equal
    /** See @ref Type_Cond */
    bool operator == (const EnumS<EN> &) const;         // logical equal
    /** See @ref Type_Cond */
    bool operator == (const EnumM &) const;             // logical equal
    /** See @ref Type_Cond */
    bool operator != (EN) const;                        // logical not equal
    /** See @ref Type_Cond */
    bool operator != (const EnumS<EN> &) const;         // logical not equal
    /** See @ref Type_Cond */
    bool operator != (const EnumM &) const;             // logical not equal
    /** See @ref Type_Cond */
    bool operator < (EN) const;                         // logical less than
    /** See @ref Type_Cond */
    bool operator < (const EnumS<EN> &) const;          // logical less than
    /** See @ref Type_Cond */
    bool operator < (const EnumM &) const;              // logical less than
    /** See @ref Type_Cond */
    bool operator <= (EN) const;                        // logical less than or equal
    /** See @ref Type_Cond */
    bool operator <= (const EnumS<EN> &) const;         // logical less than or equal
    /** See @ref Type_Cond */
    bool operator <= (const EnumM &) const;             // logical less than or equal
    /** See @ref Type_Cond */
    bool operator > (EN) const;                         // logical greater than
    /** See @ref Type_Cond */
    bool operator > (const EnumS<EN> &) const;          // logical greater than
    /** See @ref Type_Cond */
    bool operator > (const EnumM &) const;              // logical greater than
    /** See @ref Type_Cond */
    bool operator >= (EN) const;                        // logical greater than or equal
    /** See @ref Type_Cond */
    bool operator >= (const EnumS<EN> &) const;         // logical greater than or equal
    /** See @ref Type_Cond */
    bool operator >= (const EnumM &) const;             // logical greater than or equal
    /** @} */

    // Assignment operators
    /** @defgroup Enum_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Assign */
    EnumM &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
    /** See @ref Type_Assign */
    EnumM &operator = (EN );                            // equal
    /** See @ref Type_Assign */
    EnumM &operator = (const EnumS<EN> &);              // equal
    /** See @ref Type_Assign */
    EnumM &operator = (const EnumM &);                  // equal
    /** See @ref Type_Assign */
    EnumM &operator <<= (unsigned int);                 // left shift equal
    /** See @ref Type_Assign */
    EnumM &operator >>= (unsigned int);                 // right shift equal
    /** See @ref Type_Assign */
    EnumM &operator &= (EN);                            // and equal
    /** See @ref Type_Assign */
    EnumM &operator &= (const EnumS<EN> &);             // and equal
    /** See @ref Type_Assign */
    EnumM &operator &= (const EnumM &);                 // and equal
    /** See @ref Type_Assign */
    EnumM &operator |= (EN);                            // or equal
    /** See @ref Type_Assign */
    EnumM &operator |= (const EnumS<EN> &);             // or equal
    /** See @ref Type_Assign */
    EnumM &operator |= (const EnumM &);                 // or equal
    /** See @ref Type_Assign */
    EnumM &operator ^= (EN);                            // exclusive or equal
    /** See @ref Type_Assign */
    EnumM &operator ^= (const EnumS<EN> &);             // exclusive or equal
    /** See @ref Type_Assign */
    EnumM &operator ^= (const EnumM &);                 // exclusive or equal
    /** @} */

    // Casting operators
    /** @defgroup Enum_CAST Type Casting Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Cast_Oper */
    operator const IntM () const;                       // get an Int back

    // Services
    /** See @ref Type_Cast_GetScalarValue */
    EN GetScalarValue() const;                          // return single value if configured as a SV_SCALAR_S
    /** @} */
    /** @defgroup Enum_COND Conditional Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumM &) const;             
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumM &) const;              // Returns true if value in any site is not equal to
                                                        // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumM &) const;                  // Returns true if value in any site is less than same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumM &) const;           // Returns true if value in any site is less than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumM &) const;               // Returns true if value in any site is greater than
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumM &) const;        // Returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    /** See @ref Type_PerSite_Compare */
    const BoolM Equal(const EnumM &) const;             // Returns multisite bool representing the test
    // for equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM NotEqual(const EnumM &) const;          // Returns multisite bool representing the test
    // for not equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Less(const EnumM &) const;              // Returns multisite bool representing the test
    // for less than on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM LessOrEqual(const EnumM &) const;       // Returns multisite bool representing the test
    // for less than or equal on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM Greater(const EnumM &) const;           // Returns multisite bool representing the test
    // for greater than on each site.
    /** See @ref Type_PerSite_Compare */
    const BoolM GreaterOrEqual(const EnumM &) const;    // Returns multisite bool representing the test
    // for greater than or equal on each site.
    /** @} */

    /** @defgroup Enum_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const EnumM &);              // Assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** @} */
    /** @defgroup Enum_Name Enum Name
    @{
    @ingroup EnumSM
    */
    /** @} */
    /** See @ref EnumS::GetEnumName() */
    StringS GetEnumName() const;                        // Get the name of the contained enumeration


    // The following methods are provided because the compiler defines
    // constant values as an int which would normally require the user
    // to cast the const value. Example: (int)10. These inline
    // methods do the cast for the user without any incurred performance.
    /** @defgroup Enum_BITWISE Bitwise Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Bitwise */
    const EnumM operator << (int v1) const
    {
        return operator << ((unsigned int)v1);
    }
    /** See @ref Type_Bitwise */
    const EnumM operator >> (int v1) const
    {
        return operator >> ((unsigned int)v1);
    }
    /** @} end Enum_BITWISE */
    /** @defgroup Enum_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup EnumSM
    */
    /** See @ref Type_Assign */
    EnumM &operator <<= (int v1)
    {
        return operator <<= ((unsigned int)v1);
    }
    /** See @ref Type_Assign */
    EnumM &operator >>= (int v1)
    {
        return operator >>= ((unsigned int)v1);
    }
    /** @} end Enum_ASSIGN */
    typedef EN type;
    enum //SPR 158280, vkurkchi
    {
        TYPE = SV_ENUM,
        CFG  = SV_SCALAR_M
    };
protected:
    explicit EnumM(const UTL_NO_ARGS &) : BasicEnumM(UTL_NO_ARGS()) {}
    friend class EnumM1D<EN>;
    friend class EnumML<EN>;
    friend class ArrayOfEnumM<EN>;
    friend class RArrayOfEnumMIter<EN>;
    friend class RWArrayOfEnumMIter<EN>;
};
/** @} end EnumSM */

/** @defgroup Enum_Arrays Enum Arrays and Lists
@{
@ingroup Enum
*/

// ***************************************************************************** 
// RWEnumS1DIter template - Read / Write data iterator for EnumS1D

template <typename EN> class EnumS1D;                   // forward reference

/** @defgroup EnumS1D Site-Less (single-valued) 1-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for EnumS1D */
template <typename EN>
class RWEnumS1DIter : public RWBasicEnumS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWEnumS1DIter();
    /** See @ref Type_Iter_Const */
    RWEnumS1DIter(const RWEnumS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWEnumS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWEnumS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWEnumS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWEnumS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWEnumS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWEnumS1DIter<EN> &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWEnumS1DIter<EN> &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWEnumS1DIter &operator = (const RWEnumS1DIter<EN> &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWEnumS1DIter &operator = (EnumS1D<EN> &);          // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EN &operator * ();                                  // access for read / write
    /** See @ref Type_Iter_Traversal */
    EN operator * () const;                             // access for read only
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
    explicit RWEnumS1DIter(const RWBasicEnumS1DIter &);

    friend class EnumS1D<EN>;
};

// ***************************************************************************** 
// REnumS1DIter template - Read only data iterator for EnumS1D

/** @brief Read-only iterator for EnumS1D */
template <typename EN>
class REnumS1DIter : public RBasicEnumS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    REnumS1DIter();
    /** See @ref Type_Iter_Const */
    REnumS1DIter(const REnumS1DIter &);
    /** See @ref Type_Iter_Const */
    REnumS1DIter(const RWEnumS1DIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~REnumS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    REnumS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    REnumS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    REnumS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    REnumS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const REnumS1DIter<EN> &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const REnumS1DIter<EN> &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    REnumS1DIter &operator = (const REnumS1DIter<EN> &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    REnumS1DIter &operator = (const RWEnumS1DIter<EN> &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    REnumS1DIter &operator = (const EnumS1D<EN> &);     // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EN operator * () const;                             // access for read only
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
    explicit REnumS1DIter(const RBasicEnumS1DIter &);

    friend class EnumS1D<EN>;
};

// *****************************************************************************
// EnumS1D template

/** @brief Template class for EnumS1D */
template <typename EN>
class EnumS1D : public BasicEnumS1D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    EnumS1D();                                          // default constructor
    /** See @ref Type_Array_Const */
    explicit EnumS1D(int size);                         // initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit EnumS1D(int size, EN val);                 // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    EnumS1D(const BasicEnumS1D &val);                   // adapter constructor
    /** See @ref Type_Array_Const */
    explicit EnumS1D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    EnumS1D(const EnumS1D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    template<size_t DIM>
    EnumS1D(const EN (&arr)[DIM]);                      // Static C array constructor
    /** See @ref Type_Array_Const */
    ~EnumS1D();                                         // destructor

    // Special operators
    /** See @ref Type_Array_Oper */
    EN &operator [] (int);                              // read or write a location
    /** See @ref Type_Array_Oper */
    const EN operator [] (int) const;                         // read a location
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const EnumS1D operator | (EN) const;                // or
    /** See @ref Type_Array_Bitwise */
    const EnumS1D operator | (const EnumS1D &) const;   // or
    /** See @ref Type_Array_Bitwise */
    const EnumS1D operator & (EN) const;                // and
    /** See @ref Type_Array_Bitwise */
    const EnumS1D operator & (const EnumS1D &) const;   // and
    /** See @ref Type_Array_Bitwise */
    const EnumS1D operator ^ (EN) const;                // xor
    /** See @ref Type_Array_Bitwise */
    const EnumS1D operator ^ (const EnumS1D &) const;   // xor
    /** See @ref Type_Array_Bitwise */
    const EnumS1D operator << (unsigned int) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const EnumS1D operator >> (unsigned int) const;     // right shift
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (EN) const;                        // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumS1D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (EN) const;                        // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumS1D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (EN) const;                         // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const EnumS1D &) const;            // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (EN) const;                        // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const EnumS1D &) const;           // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (EN) const;                         // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const EnumS1D &) const;            // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (EN) const;                        // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const EnumS1D &) const;           // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    EnumS1D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    EnumS1D &operator = (EN);                           // equal
    /** See @ref Type_Array_Assign */
    EnumS1D &operator = (const EnumS1D &);              // equal
    /** See @ref Type_Array_Assign */
    template<size_t DIM>
    EnumS1D &operator = (const EN (&arr)[DIM]);         // Static C array constructor
    /** See @ref Type_Array_Assign */
    EnumS1D &operator |= (EN);                          // or equal
    /** See @ref Type_Array_Assign */
    EnumS1D &operator |= (const EnumS1D &);             // or equal
    /** See @ref Type_Array_Assign */
    EnumS1D &operator &= (EN);                          // and equal
    /** See @ref Type_Array_Assign */
    EnumS1D &operator &= (const EnumS1D &);             // and equal
    /** See @ref Type_Array_Assign */
    EnumS1D &operator ^= (EN);                          // xor equal
    /** See @ref Type_Array_Assign */
    EnumS1D &operator ^= (const EnumS1D &);             // xor equal
    /** See @ref Type_Array_Assign */
    EnumS1D &operator <<= (unsigned int);               // shift left equal
    /** See @ref Type_Array_Assign */
    EnumS1D &operator >>= (unsigned int);               // shift right equal
    // Casting operators
    operator const IntS1D () const;                     // get an Int array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    EN GetScalarValue() const;                          // return single value if configured as a SV_SCALAR_S

    /** See @ref EnumS::GetEnumName() */
    StringS GetEnumName() const;                        // Get the contained enum type info

    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    EnumS1D Slice(int start, int end) const;      // readable version
    /** See @ref Type_Array_Slice */
    EnumS1DRef<EN> Slice(int start, int end);                  // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resize or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, int val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWEnumS1DIter<EN> Begin();                    // read / write version
    /** See @ref Type_Iter_Traversal */
    const REnumS1DIter<EN> Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWEnumS1DIter<EN> RBegin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const REnumS1DIter<EN> RBegin() const;              // read only version
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumS1D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumS1D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumS1D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumS1D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumS1D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Equal(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Equal(const EnumS1D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D NotEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D NotEqual(const EnumS1D &) const;
    // returns array of bool representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Less(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Less(const EnumS1D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D LessOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D LessOrEqual(const EnumS1D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS1D Greater(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D Greater(const EnumS1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS1D GreaterOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS1D GreaterOrEqual(const EnumS1D &) const;


    // The following methods are provided because the compiler defines
    // constant values without a decimal as an int which would normally 
    // require the user to cast the constant value. Example: (double)10. 
    // These inline methods do the cast for the user without any incurred 
    // performance.
    /** See @ref Type_Array_Bitwise */
    const EnumS1D operator << (int v1) const
    {
        return operator << ((unsigned int)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const EnumS1D operator >> (int v1) const
    {
        return operator >> ((unsigned int)v1);
    }
    /** See @ref Type_Array_Assign */
    EnumS1D &operator <<= (int v1)
    {
        return operator <<= ((unsigned int)v1);
    }
    /** See @ref Type_Array_Assign */
    EnumS1D &operator >>= (int v1)
    {
        return operator >>= ((unsigned int)v1);
    }

    friend class RWEnumS1DIter<EN>;
    friend class REnumS1DIter<EN>;
    typedef EN type;
    static const SV_TYPE  TYPE = SV_ENUM;
    static const SV_CONFIG CFG = SV_ARRAY_S1D;
protected:
    explicit EnumS1D(const UTL_NO_ARGS &) : BasicEnumS1D(UTL_NO_ARGS()) {}
    friend class EnumM1D<EN>;
    friend class EnumS2D<EN>;
    friend class ArrayOfEnumS1D<EN>;
    friend class RArrayOfEnumS1DIter<EN>;
    friend class RWArrayOfEnumS1DIter<EN>;
};
/** @} */

// *****************************************************************************
// EnumM1D template

/** @defgroup EnumM1D Multisite 1-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Template class for EnumM1D */
template <typename EN>
class EnumM1D : public BasicEnumM1D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    EnumM1D();                                          // default constructor
    /** See @ref Type_Array_Const */
    explicit EnumM1D(int size);                         // initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit EnumM1D(int size, EN val);                 // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit EnumM1D(int size, const EnumM<EN> &);      // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    EnumM1D(const BasicEnumM1D &val);                   // adapter constructor
    /** See @ref Type_Array_Const */
    EnumM1D(const EnumS1D<EN> &);                       // initialization constructor from S1D
    /** See @ref Type_Array_Const */
    explicit EnumM1D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    EnumM1D(const EnumM1D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    template<size_t DIM>
    EnumM1D(const EN (&arr)[DIM]);                      // Static C array constructor
    /** See @ref Type_Array_Const */
    ~EnumM1D();                                         // destructor

    // Special operators
    /** See @ref Type_Array_Oper */
    const EnumM<EN> operator [] (int) const;            // read a location
    /** See @ref Type_Array_Oper */
    EnumS1DRef<EN> operator [] (SITE);                    // read or write a site
    /** See @ref Type_Array_Oper */
    const EnumS1D<EN> operator [] (SITE) const;         // safe access version for reading

    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator | (EN) const;                // or
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator | (const EnumM<EN> &) const; // or
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator | (const EnumM1D &) const;   // or
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator & (EN) const;                // and
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator & (const EnumM<EN> &) const; // and
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator & (const EnumM1D &) const;   // and
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator ^ (EN) const;                // xor
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator ^ (const EnumM<EN> &) const; // xor
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator ^ (const EnumM1D &) const;   // xor
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator << (unsigned int) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator >> (unsigned int) const;     // right shift
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (EN) const;                        // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumM<EN> &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumM1D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (EN) const;                        // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumM<EN> &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumM1D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (EN) const;                         // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const EnumM<EN> &) const;          // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const EnumM1D &) const;            // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (EN) const;                        // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const EnumM<EN> &) const;         // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const EnumM1D &) const;           // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (EN) const;                         // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const EnumM<EN> &) const;          // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const EnumM1D &) const;            // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (EN) const;                        // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const EnumM<EN> &) const;         // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const EnumM1D &) const;           // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    EnumM1D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    EnumM1D &operator = (EN);                           // equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator = (const EnumM<EN> &);            // equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator = (const EnumM1D &);              // equal
    /** See @ref Type_Array_Assign */
    template<size_t DIM>
    EnumM1D &operator = (const EN (&arr)[DIM]);         // Static C array constructor
    /** See @ref Type_Array_Assign */
    EnumM1D &operator |= (EN);                          // or equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator |= (const EnumM<EN> &);           // or equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator |= (const EnumM1D &);             // or equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator &= (EN);                          // and equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator &= (const EnumM<EN> &);           // and equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator &= (const EnumM1D &);             // and equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator ^= (EN);                          // xor equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator ^= (const EnumM<EN> &);           // xor equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator ^= (const EnumM1D &);             // xor equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator <<= (unsigned int);               // shift left equal
    /** See @ref Type_Array_Assign */
    EnumM1D &operator >>= (unsigned int);               // shift right equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntM1D () const;                     // get an Int array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    EN GetScalarValue() const;                          // return single value if configured as a SV_SCALAR_S

    /** See @ref EnumS::GetEnumName() */
    StringS GetEnumName() const;                        // Get the contained enum type info

    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    EnumM1D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    EnumM1D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    EnumM1DRef<EN> Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    EnumM1DRef<EN> Slice(const IntM & start, const IntM & end);
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resize or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, int val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumM<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // returns true if value is equal in any element.
    /** See @ref Type_Array_SetValue */
    void SetValue(int index, const EnumM<EN> &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumM<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumM<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumM1D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumM<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumM1D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumM<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumM1D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumM<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumM1D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumM<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumM1D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(const EnumM<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Equal(const EnumM1D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(const EnumM<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D NotEqual(const EnumM1D &) const;
    // returns array of bool representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(const EnumM<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Less(const EnumM1D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(const EnumM<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D LessOrEqual(const EnumM1D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(const EnumM<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D Greater(const EnumM1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(const EnumM<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM1D GreaterOrEqual(const EnumM1D &) const;


    // The following methods are provided because the compiler defines
    // constant values without a decimal as an int which would normally 
    // require the user to cast the constant value. Example: (double)10. 
    // These inline methods do the cast for the user without any incurred 
    // performance.
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator << (int v1) const
    {
        return operator << ((unsigned int)v1);
    }
    /** See @ref Type_Array_Bitwise */
    const EnumM1D operator >> (int v1) const
    {
        return operator >> ((unsigned int)v1);
    }
    /** See @ref Type_Array_Assign */
    EnumM1D &operator <<= (int v1)
    {
        return operator <<= ((unsigned int)v1);
    }
    /** See @ref Type_Array_Assign */
    EnumM1D &operator >>= (int v1)
    {
        return operator >>= ((unsigned int)v1);
    }
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const EnumM1D &);
    typedef EN type;
    static const SV_TYPE  TYPE = SV_ENUM;
    static const SV_CONFIG CFG = SV_ARRAY_M1D;
protected:
    explicit EnumM1D(const UTL_NO_ARGS &) : BasicEnumM1D(UTL_NO_ARGS()) {}
    friend class EnumM2D<EN>;

    friend class ArrayOfEnumM1D<EN>;
    friend class RArrayOfEnumM1DIter<EN>;
    friend class RWArrayOfEnumM1DIter<EN>;
};
/** @} */

// ***************************************************************************** 
// RWEnumS2DIter class - Read / Write data iterator class for EnumS2D class.

/** @defgroup EnumS2D Site-Less (single-valued) 2-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for EnumS2D */
template <typename EN>
class RWEnumS2DIter : public RWBasicEnumS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWEnumS2DIter();
    /** See @ref Type_Iter_Const */
    RWEnumS2DIter(const RWEnumS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWEnumS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWEnumS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWEnumS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWEnumS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWEnumS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWEnumS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWEnumS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWEnumS2DIter &operator = (const RWEnumS2DIter &);  // copy another iterator
    /** See @ref Type_Iter_Const */
    RWEnumS2DIter &operator = (EnumS2D<EN> &);          // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EnumS1D<EN> &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const EnumS1D<EN> &operator * () const;             // access for read only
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
    explicit RWEnumS2DIter(const RWBasicEnumS2DIter &);

    friend class EnumS2D<EN>;
};

// ***************************************************************************** 
// REnumS2DIter class - Read only data iterator class for EnumS2D class.

/** @brief Read-only iterator for EnumS2D */
template <typename EN>
class REnumS2DIter : public RBasicEnumS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    REnumS2DIter();
    /** See @ref Type_Iter_Const */
    REnumS2DIter(const REnumS2DIter &);
    /** See @ref Type_Iter_Const */
    REnumS2DIter(const RWEnumS2DIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~REnumS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    REnumS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    REnumS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    REnumS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    REnumS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const REnumS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const REnumS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    REnumS2DIter &operator = (const REnumS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    REnumS2DIter &operator = (const RWEnumS2DIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    REnumS2DIter &operator = (const EnumS2D<EN> &);     // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumS1D<EN> &operator * () const;             // access for read only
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
    explicit REnumS2DIter(const RBasicEnumS2DIter &);

    friend class EnumS2D<EN>;
};

// ***************************************************************************** 
// EnumS2D class

/** @brief Class for EnumS 2D array */
template <typename EN>
class EnumS2D : public BasicEnumS2D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit EnumS2D(int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit EnumS2D(int dim2, int dim1, EN val);       // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    EnumS2D(const BasicEnumS2D &val);                   // adapter constructor
    /** See @ref Type_Array_Const */
    explicit EnumS2D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    //EnumS2D(EnumS2D &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    EnumS2D(const EnumS2D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    template<size_t DIM2,size_t DIM1>
    EnumS2D(const EN (&arr)[DIM2][DIM1]);               // Static C array constructor
    /** See @ref Type_Array_Const */
    ~EnumS2D();                                         // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumS1DRef<EN> operator [] (int);                      // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumS1D<EN> operator [] (int) const;          // read a location
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const EnumS2D operator << (unsigned int) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const EnumS2D operator >> (unsigned int) const;     // right shift
    /** See @ref Type_Array_Bitwise */
    const EnumS2D operator & (EN) const;                // and
    /** See @ref Type_Array_Bitwise */
    const EnumS2D operator & (const EnumS2D &) const;   // and
    /** See @ref Type_Array_Bitwise */
    const EnumS2D operator | (EN) const;                // or
    /** See @ref Type_Array_Bitwise */
    const EnumS2D operator | (const EnumS2D &) const;   // or
    /** See @ref Type_Array_Bitwise */
    const EnumS2D operator ^ (EN) const;                // exclusive or
    /** See @ref Type_Array_Bitwise */
    const EnumS2D operator ^ (const EnumS2D &) const;   // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (EN) const;                        // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumS2D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (EN) const;                        // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumS2D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (EN) const;                         // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const EnumS2D &) const;            // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (EN) const;                        // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const EnumS2D &) const;           // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (EN) const;                         // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const EnumS2D &) const;            // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (EN) const;                        // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const EnumS2D &) const;           // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    EnumS2D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    EnumS2D &operator = (EN);                           // equal
    //EnumS2D &operator = (EnumS2D &);        // non const equal
    /** See @ref Type_Array_Assign */
    EnumS2D &operator = (const EnumS2D &);              // equal
    /** See @ref Type_Array_Assign */
    template<size_t DIM2,size_t DIM1>
    EnumS2D &operator = (const EN (&arr)[DIM2][DIM1]);  // Static C array constructor
    /** See @ref Type_Array_Assign */
    EnumS2D &operator <<= (unsigned int);               // left shift equal
    /** See @ref Type_Array_Assign */
    EnumS2D &operator >>= (unsigned int);               // right shift equal
    /** See @ref Type_Array_Assign */
    EnumS2D &operator &= (EN);                          // and equal
    /** See @ref Type_Array_Assign */
    EnumS2D &operator &= (const EnumS2D &);             // and equal
    /** See @ref Type_Array_Assign */
    EnumS2D &operator |= (EN);                          // or equal
    /** See @ref Type_Array_Assign */
    EnumS2D &operator |= (const EnumS2D &);             // or equal
    /** See @ref Type_Array_Assign */
    EnumS2D &operator ^= (EN);                          // exclusive or equal
    /** See @ref Type_Array_Assign */
    EnumS2D &operator ^= (const EnumS2D &);             // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntS2D () const;                     // get an Int array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    EN GetScalarValue() const;                          // return scalar value

    /** See @ref EnumS::GetEnumName() */
    StringS GetEnumName() const;                        // Get the contained enum type info

    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    EnumS2D Slice(int start, int end) const;      // readable version
    /** See @ref Type_Array_Slice */
    EnumS2DRef<EN> Slice(int start, int end);                  // read - write version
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
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const EnumS<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWEnumS2DIter<EN> Begin();                    // read / write version
    /** See @ref Type_Iter_Traversal */
    const REnumS2DIter<EN> Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWEnumS2DIter<EN> RBegin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const REnumS2DIter<EN> RBegin() const;              // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumS2D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumS2D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumS2D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumS2D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumS2D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Equal(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Equal(const EnumS2D &) const;
    // returns array of enum representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D NotEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D NotEqual(const EnumS2D &) const;
    // returns array of enum representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Less(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Less(const EnumS2D &) const;
    // returns array of enum representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D LessOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D LessOrEqual(const EnumS2D &) const;
    // returns array of enum representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS2D Greater(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D Greater(const EnumS2D &) const;
    // returns array of enum representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS2D GreaterOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS2D GreaterOrEqual(const EnumS2D &) const;

    friend class RWEnumS2DIter<EN>;
    friend class REnumS2DIter<EN>;
    typedef EN type;
    static const SV_TYPE  TYPE = SV_ENUM;
    static const SV_CONFIG CFG = SV_ARRAY_S2D;
protected:
    explicit EnumS2D(const UTL_NO_ARGS &) : BasicEnumS2D(UTL_NO_ARGS()) {}
    friend class EnumM2D<EN>;
};
/** @} */

// ***************************************************************************** 
// EnumM2D class

/** @defgroup EnumM2D Multisite 2-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Class for EnumM 2D array */
template <typename EN>
class EnumM2D : public BasicEnumM2D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit EnumM2D(int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit EnumM2D(int dim2, int dim1, EN val);       // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit EnumM2D(int dim2, int dim1, const EnumM<EN> &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    EnumM2D(const BasicEnumM2D &val);                   // adapter constructor
    /** See @ref Type_Array_Const */
    EnumM2D(const EnumS2D<EN> &);                       // initialization constructor from S2D
    /** See @ref Type_Array_Const */
    explicit EnumM2D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    //EnumM2D(EnumM2D &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    EnumM2D(const EnumM2D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    EnumM2D(const EnumM1D<EN> &);                       // construct from M1D
    /** See @ref Type_Array_Const */
    template<size_t DIM2,size_t DIM1>
    EnumM2D(const EN (&arr)[DIM2][DIM1]);               // Static C array constructor
    /** See @ref Type_Array_Const */
    ~EnumM2D();                                         // destructor

    // Special operators
//    EnumM1D<EN> &operator [] (int);                // read/write a location
    /** See @ref Type_Array_Oper */
    const EnumM1D<EN> operator [] (int) const;          // read a location
    /** See @ref Type_Array_Oper */
    EnumS2DRef<EN> operator [] (SITE);                    // access to data on specified site
    /** See @ref Type_Array_Oper */
    const EnumS2D<EN> operator [] (SITE) const;         // safe access version for reading

    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const EnumM2D operator << (unsigned int) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const EnumM2D operator >> (unsigned int) const;     // right shift
    /** See @ref Type_Array_Bitwise */
    const EnumM2D operator & (EN) const;                // and
    /** See @ref Type_Array_Bitwise */
    const EnumM2D operator & (const EnumM<EN> &) const; // and
    //const EnumM2D operator & (const EnumS2D<EN> &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const EnumM2D operator & (const EnumM2D &) const;   // and
    /** See @ref Type_Array_Bitwise */
    const EnumM2D operator | (EN) const;                // or
    /** See @ref Type_Array_Bitwise */
    const EnumM2D operator | (const EnumM<EN> &) const; // or
    //const EnumM2D operator | (const EnumS2D<EN> &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const EnumM2D operator | (const EnumM2D &) const;   // or
    /** See @ref Type_Array_Bitwise */
    const EnumM2D operator ^ (EN) const;                // exclusive or
    /** See @ref Type_Array_Bitwise */
    const EnumM2D operator ^ (const EnumM<EN> &) const; // exclusive or
    //const EnumM2D operator ^ (const EnumS2D<EN> &) const;    // exclusive or
    /** See @ref Type_Array_Bitwise */
    const EnumM2D operator ^ (const EnumM2D &) const;   // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (EN) const;                        // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumM<EN> &) const;         // logical equal
    //bool operator == (const EnumS2D<EN> &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumM2D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (EN) const;                        // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumM<EN> &) const;         // logical not equal
    //bool operator != (const EnumS2D<EN> &) const;    // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumM2D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (EN) const;                         // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const EnumM<EN> &) const;          // logical less than
    //bool operator < (const EnumS2D<EN> &) const;    // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const EnumM2D &) const;            // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (EN) const;                        // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const EnumM<EN> &) const;         // logical less than or equal
    //bool operator <= (const EnumS2D<EN> &) const;    // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const EnumM2D &) const;           // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (EN) const;                         // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const EnumM<EN> &) const;          // logical greater than
    //bool operator > (const EnumS2D<EN> &) const;    // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const EnumM2D &) const;            // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (EN) const;                        // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const EnumM<EN> &) const;         // logical greater than or equal
    //bool operator >= (const EnumS2D<EN> &) const;    // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const EnumM2D &) const;           // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    EnumM2D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    EnumM2D &operator = (EN);                           // equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator = (const EnumM<EN> &);            // equal
    //EnumM2D &operator = (const EnumS2D<EN> &);        // equal
    //EnumM2D &operator = (EnumM2D &);        // non const equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator = (const EnumM2D &);              // equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator = (const EnumM1D<EN> &);          // equal
    /** See @ref Type_Array_Assign */
    template<size_t DIM2,size_t DIM1>
    EnumM2D &operator = (const EN (&arr)[DIM2][DIM1]);  // Static C array constructor
    /** See @ref Type_Array_Assign */
    EnumM2D &operator <<= (unsigned int);               // left shift equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator >>= (unsigned int);               // right shift equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator &= (EN);                          // and equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator &= (const EnumM<EN> &);           // and equal
    //EnumM2D &operator &= (const EnumS2D<EN> &);        // and equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator &= (const EnumM2D &);             // and equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator |= (EN);                          // or equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator |= (const EnumM<EN> &);           // or equal
    //EnumM2D &operator |= (const EnumS2D<EN> &);        // or equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator |= (const EnumM2D &);             // or equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator ^= (EN);                          // exclusive or equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator ^= (const EnumM<EN> &);           // exclusive or equal
    //EnumM2D &operator ^= (const EnumS2D<EN> &);        // exclusive or equal
    /** See @ref Type_Array_Assign */
    EnumM2D &operator ^= (const EnumM2D &);             // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntM2D () const;                     // get an Int back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    EN GetScalarValue() const;                          // return scalar value

    /** See @ref EnumS::GetEnumName() */
    StringS GetEnumName() const;                        // Get the contained enum type info

    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    EnumM2D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    EnumM2D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    EnumM2DRef<EN> Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    EnumM2DRef<EN> Slice(const IntM & start, const IntM & end);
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
    void Resize(int dim2, int dim1, const EnumM<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const EnumS<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, const EnumM1D<EN> &val);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, int index1, const EnumM<EN> &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumM<EN> &) const;
    //bool AnyEqual(const EnumS2D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumM<EN> &) const;
    //bool AllNotEqual(const EnumS2D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumM2D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumM<EN> &) const;
    //bool AnyLess(const EnumS2D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumM2D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumM<EN> &) const;
    //bool AnyLessOrEqual(const EnumS2D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumM2D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumM<EN> &) const;
    //bool AnyGreater(const EnumS2D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumM2D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumM<EN> &) const;
    //bool AnyGreaterOrEqual(const EnumS2D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumM2D &) const;

    // returns array of enum representing the test 
    // for equal
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(const EnumM<EN> &) const;
    //const BoolM2D Equal(const EnumS2D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Equal(const EnumM2D &) const;
    // returns array of enum representing the test 
    // for not equal
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(const EnumM<EN> &) const;
    //const BoolM2D NotEqual(const EnumS2D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D NotEqual(const EnumM2D &) const;
    // returns array of enum representing the test 
    // for less than
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(const EnumM<EN> &) const;
    //const BoolM2D Less(const EnumS2D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Less(const EnumM2D &) const;
    // returns array of enum representing the test 
    // for less than or equal
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(const EnumM<EN> &) const;
    //const BoolM2D LessOrEqual(const EnumS2D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D LessOrEqual(const EnumM2D &) const;
    // returns array of enum representing the test 
    // for greater than
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(const EnumM<EN> &) const;
    //const BoolM2D Greater(const EnumS2D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D Greater(const EnumM2D &) const;
    // returns array of enum representing the test 
    // for greater than or equal
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(const EnumM<EN> &) const;
    //const BoolM2D GreaterOrEqual(const EnumS2D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM2D GreaterOrEqual(const EnumM2D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const EnumM2D &);

    typedef EN type;
    static const SV_TYPE  TYPE = SV_ENUM;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
protected:
    explicit EnumM2D(const UTL_NO_ARGS &) : BasicEnumM2D(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// RWEnumS3DIter class - Read / Write data iterator class for EnumS3D class.

/** @defgroup EnumS3D Site-Less (single-valued) 3-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for EnumS3D */
template <typename EN>
class RWEnumS3DIter : public RWBasicEnumS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWEnumS3DIter();
    /** See @ref Type_Iter_Const */
    RWEnumS3DIter(const RWEnumS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWEnumS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWEnumS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWEnumS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWEnumS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWEnumS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWEnumS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWEnumS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWEnumS3DIter &operator = (const RWEnumS3DIter &);  // copy another iterator
    /** See @ref Type_Iter_Const */
    RWEnumS3DIter &operator = (EnumS3D<EN> &);          // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EnumS2D<EN> &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const EnumS2D<EN> &operator * () const;             // access for read only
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
    explicit RWEnumS3DIter(const RWBasicEnumS3DIter &);

    friend class EnumS3D<EN>;
};

// ***************************************************************************** 
// REnumS3DIter class - Read only data iterator class for EnumS3D class.

/** @brief Read-only iterator for EnumS3D */
template <typename EN>
class REnumS3DIter : public RBasicEnumS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    REnumS3DIter();
    /** See @ref Type_Iter_Const */
    REnumS3DIter(const REnumS3DIter &);
    /** See @ref Type_Iter_Const */
    REnumS3DIter(const RWEnumS3DIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~REnumS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    REnumS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    REnumS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    REnumS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    REnumS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const REnumS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const REnumS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    REnumS3DIter &operator = (const REnumS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    REnumS3DIter &operator = (const RWEnumS3DIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    REnumS3DIter &operator = (const EnumS3D<EN> &);     // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumS2D<EN> &operator * () const;             // access for read only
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
    explicit REnumS3DIter(const RBasicEnumS3DIter &);

    friend class EnumS3D<EN>;
};

// ***************************************************************************** 
// EnumS3D class

/** @brief Class for EnumS 3-dimensional array */
template <typename EN>
class EnumS3D : public BasicEnumS3D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit EnumS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit EnumS3D(int dim3, int dim2, int dim1, EN val);       // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    EnumS3D(const BasicEnumS3D &val);                   // adapter constructor
    /** See @ref Type_Array_Const */
    explicit EnumS3D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    //EnumS3D(EnumS3D &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    EnumS3D(const EnumS3D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    EnumS3D(const EN (&arr)[DIM1][DIM2][DIM3]);               // Static C array constructor
    /** See @ref Type_Array_Const */
    ~EnumS3D();                                         // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumS2DRef<EN> operator [] (int);                      // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumS2D<EN> operator [] (int) const;          // read a location
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const EnumS3D operator << (unsigned int) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const EnumS3D operator >> (unsigned int) const;     // right shift
    /** See @ref Type_Array_Bitwise */
    const EnumS3D operator & (EN) const;                // and
    /** See @ref Type_Array_Bitwise */
    const EnumS3D operator & (const EnumS3D &) const;   // and
    /** See @ref Type_Array_Bitwise */
    const EnumS3D operator | (EN) const;                // or
    /** See @ref Type_Array_Bitwise */
    const EnumS3D operator | (const EnumS3D &) const;   // or
    /** See @ref Type_Array_Bitwise */
    const EnumS3D operator ^ (EN) const;                // exclusive or
    /** See @ref Type_Array_Bitwise */
    const EnumS3D operator ^ (const EnumS3D &) const;   // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (EN) const;                        // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumS3D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (EN) const;                        // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumS3D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (EN) const;                         // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const EnumS3D &) const;            // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (EN) const;                        // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const EnumS3D &) const;           // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (EN) const;                         // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const EnumS3D &) const;            // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (EN) const;                        // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const EnumS3D &) const;           // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    EnumS3D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    EnumS3D &operator = (EN);                           // equal
    //EnumS3D &operator = (EnumS3D &);        // non const equal
    /** See @ref Type_Array_Assign */
    EnumS3D &operator = (const EnumS3D &);              // equal
    /** See @ref Type_Array_Assign */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    EnumS3D &operator = (const EN (&arr)[DIM1][DIM2][DIM3]);  // Static C array constructor
    /** See @ref Type_Array_Assign */
    EnumS3D &operator <<= (unsigned int);               // left shift equal
    /** See @ref Type_Array_Assign */
    EnumS3D &operator >>= (unsigned int);               // right shift equal
    /** See @ref Type_Array_Assign */
    EnumS3D &operator &= (EN);                          // and equal
    /** See @ref Type_Array_Assign */
    EnumS3D &operator &= (const EnumS3D &);             // and equal
    /** See @ref Type_Array_Assign */
    EnumS3D &operator |= (EN);                          // or equal
    /** See @ref Type_Array_Assign */
    EnumS3D &operator |= (const EnumS3D &);             // or equal
    /** See @ref Type_Array_Assign */
    EnumS3D &operator ^= (EN);                          // exclusive or equal
    /** See @ref Type_Array_Assign */
    EnumS3D &operator ^= (const EnumS3D &);             // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntS3D () const;                     // get an Int array back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    EN GetScalarValue() const;                          // return scalar value

    /** See @ref EnumS::GetEnumName() */
    StringS GetEnumName() const;                        // Get the contained enum type info

    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    EnumS3D Slice(int start, int end) const;      // readable version
    /** See @ref Type_Array_Slice */
    EnumS3DRef<EN> Slice(int start, int end);                  // read - write version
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
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const EnumS<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWEnumS3DIter<EN> Begin();                    // read / write version
    /** See @ref Type_Iter_Traversal */
    const REnumS3DIter<EN> Begin() const;               // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWEnumS3DIter<EN> RBegin();                   // read / write version
    /** See @ref Type_Iter_Traversal */
    const REnumS3DIter<EN> RBegin() const;              // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumS3D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumS3D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumS3D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumS3D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumS3D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Equal(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Equal(const EnumS3D &) const;
    // returns array of enum representing the test 
    // for not equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D NotEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D NotEqual(const EnumS3D &) const;
    // returns array of enum representing the test 
    // for less than per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Less(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Less(const EnumS3D &) const;
    // returns array of enum representing the test 
    // for less than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D LessOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D LessOrEqual(const EnumS3D &) const;
    // returns array of enum representing the test 
    // for greater than per index
    /** See @ref Type_Array_Compare */
    const BoolS3D Greater(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D Greater(const EnumS3D &) const;
    // returns array of enum representing the test 
    // for greater than or equal per index
    /** See @ref Type_Array_Compare */
    const BoolS3D GreaterOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolS3D GreaterOrEqual(const EnumS3D &) const;

    friend class RWEnumS3DIter<EN>;
    friend class REnumS3DIter<EN>;

    typedef EN type;
    static const SV_TYPE  TYPE = SV_ENUM;
    static const SV_CONFIG CFG = SV_ARRAY_S3D;
protected:
    explicit EnumS3D(const UTL_NO_ARGS &) : BasicEnumS3D(UTL_NO_ARGS()) {}
    friend class EnumM3D<EN>;
};
/** @} */

// ***************************************************************************** 
// EnumM3D class

/** @defgroup EnumM3D Multisite 3-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Class for EnumM 3-dimensional array */
template <typename EN>
class EnumM3D : public BasicEnumM3D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit EnumM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);       // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit EnumM3D(int dim3, int dim2, int dim1, EN val);       // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit EnumM3D(int dim3, int dim2, int dim1, const EnumM<EN> &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    EnumM3D(const BasicEnumM3D &val);                   // adapter constructor
    /** See @ref Type_Array_Const */
    EnumM3D(const EnumS3D<EN> &);                       // initialization constructor from S3D
    /** See @ref Type_Array_Const */
    explicit EnumM3D(const MagicVar &);                          // initialize with UTL_VOID, etc.
    //EnumM3D(EnumM3D &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    EnumM3D(const EnumM3D &);                           // copy constructor
    /** See @ref Type_Array_Const */
    EnumM3D(const EnumM2D<EN> &);                       // construct from M2D
    /** See @ref Type_Array_Const */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    EnumM3D(const EN (&arr)[DIM1][DIM2][DIM3]);               // Static C array constructor
    /** See @ref Type_Array_Const */
    ~EnumM3D();                                         // destructor

    // Special operators
//    EnumM2D<EN> &operator [] (int);                // read/write a location
    /** See @ref Type_Array_Oper */
    const EnumM2D<EN> operator [] (int) const;          // read a location
    /** See @ref Type_Array_Oper */
    EnumS3DRef<EN> operator [] (SITE);                    // access to data on specified site
    /** See @ref Type_Array_Oper */
    const EnumS3D<EN> operator [] (SITE) const;         // safe access version for reading
    // Bitwise operators
    /** See @ref Type_Array_Bitwise */
    const EnumM3D operator << (unsigned int) const;     // left shift
    /** See @ref Type_Array_Bitwise */
    const EnumM3D operator >> (unsigned int) const;     // right shift
    /** See @ref Type_Array_Bitwise */
    const EnumM3D operator & (EN) const;                // and
    /** See @ref Type_Array_Bitwise */
    const EnumM3D operator & (const EnumM<EN> &) const; // and
    //const EnumM3D operator & (const EnumS3D<EN> &) const;    // and
    /** See @ref Type_Array_Bitwise */
    const EnumM3D operator & (const EnumM3D &) const;   // and
    /** See @ref Type_Array_Bitwise */
    const EnumM3D operator | (EN) const;                // or
    /** See @ref Type_Array_Bitwise */
    const EnumM3D operator | (const EnumM<EN> &) const; // or
    //const EnumM3D operator | (const EnumS3D<EN> &) const;    // or
    /** See @ref Type_Array_Bitwise */
    const EnumM3D operator | (const EnumM3D &) const;   // or
    /** See @ref Type_Array_Bitwise */
    const EnumM3D operator ^ (EN) const;                // exclusive or
    /** See @ref Type_Array_Bitwise */
    const EnumM3D operator ^ (const EnumM<EN> &) const; // exclusive or
    //const EnumM3D operator ^ (const EnumS3D<EN> &) const;    // exclusive or
    /** See @ref Type_Array_Bitwise */
    const EnumM3D operator ^ (const EnumM3D &) const;   // exclusive or
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (EN) const;                        // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumM<EN> &) const;         // logical equal
    //bool operator == (const EnumS3D<EN> &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumM3D &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (EN) const;                        // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumM<EN> &) const;         // logical not equal
    //bool operator != (const EnumS3D<EN> &) const;    // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumM3D &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator < (EN) const;                         // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const EnumM<EN> &) const;          // logical less than
    //bool operator < (const EnumS3D<EN> &) const;    // logical less than
    /** See @ref Type_Array_Cond */
    bool operator < (const EnumM3D &) const;            // logical less than
    /** See @ref Type_Array_Cond */
    bool operator <= (EN) const;                        // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const EnumM<EN> &) const;         // logical less than or equal
    //bool operator <= (const EnumS3D<EN> &) const;    // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator <= (const EnumM3D &) const;           // logical less than or equal
    /** See @ref Type_Array_Cond */
    bool operator > (EN) const;                         // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const EnumM<EN> &) const;          // logical greater than
    //bool operator > (const EnumS3D<EN> &) const;    // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator > (const EnumM3D &) const;            // logical greater than
    /** See @ref Type_Array_Cond */
    bool operator >= (EN) const;                        // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const EnumM<EN> &) const;         // logical greater than or equal
    //bool operator >= (const EnumS3D<EN> &) const;    // logical greater than or equal
    /** See @ref Type_Array_Cond */
    bool operator >= (const EnumM3D &) const;           // logical greater than or equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    EnumM3D &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    EnumM3D &operator = (EN);                           // equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator = (const EnumM<EN> &);            // equal
    //EnumM3D &operator = (const EnumS3D<EN> &);        // equal
    //EnumM3D &operator = (EnumM3D &);        // non const equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator = (const EnumM3D &);              // equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator = (const EnumM2D<EN> &);          // equal
    /** See @ref Type_Array_Assign */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    EnumM3D &operator = (const EN (&arr)[DIM1][DIM2][DIM3]);  // Static C array constructor
    /** See @ref Type_Array_Assign */
    EnumM3D &operator <<= (unsigned int);               // left shift equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator >>= (unsigned int);               // right shift equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator &= (EN);                          // and equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator &= (const EnumM<EN> &);           // and equal
    //EnumM3D &operator &= (const EnumS3D<EN> &);        // and equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator &= (const EnumM3D &);             // and equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator |= (EN);                          // or equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator |= (const EnumM<EN> &);           // or equal
    //EnumM3D &operator |= (const EnumS3D<EN> &);        // or equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator |= (const EnumM3D &);             // or equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator ^= (EN);                          // exclusive or equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator ^= (const EnumM<EN> &);           // exclusive or equal
    //EnumM3D &operator ^= (const EnumS3D<EN> &);        // exclusive or equal
    /** See @ref Type_Array_Assign */
    EnumM3D &operator ^= (const EnumM3D &);             // exclusive or equal
    // Casting operators
    /** See @ref Type_Array_Cast */
    operator const IntM3D () const;                     // get an Int back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    EN GetScalarValue() const;                          // return scalar value

    /** See @ref EnumS::GetEnumName() */
    StringS GetEnumName() const;                        // Get the contained enum type info

    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    EnumM3D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    EnumM3D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    EnumM3DRef<EN> Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    EnumM3DRef<EN> Slice(const IntM & start, const IntM & end);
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
    void Resize(int dim3, int dim2, int dim1, const EnumM<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const EnumS<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, const EnumM2D<EN> &val);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, const EnumM1D<EN> &val);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, int index1, const EnumM<EN> &val);
    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumM<EN> &) const;
    //bool AnyEqual(const EnumS3D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumM<EN> &) const;
    //bool AllNotEqual(const EnumS3D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumM3D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumM<EN> &) const;
    //bool AnyLess(const EnumS3D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumM3D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumM<EN> &) const;
    //bool AnyLessOrEqual(const EnumS3D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumM3D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumM<EN> &) const;
    //bool AnyGreater(const EnumS3D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumM3D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumM<EN> &) const;
    //bool AnyGreaterOrEqual(const EnumS3D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumM3D &) const;

    // returns array of enum representing the test 
    // for equal
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(const EnumM<EN> &) const;
    //const BoolM3D Equal(const EnumS3D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Equal(const EnumM3D &) const;
    // returns array of enum representing the test 
    // for not equal
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(const EnumM<EN> &) const;
    //const BoolM3D NotEqual(const EnumS3D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D NotEqual(const EnumM3D &) const;
    // returns array of enum representing the test 
    // for less than
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(const EnumM<EN> &) const;
    //const BoolM3D Less(const EnumS3D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Less(const EnumM3D &) const;
    // returns array of enum representing the test 
    // for less than or equal
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(const EnumM<EN> &) const;
    //const BoolM3D LessOrEqual(const EnumS3D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D LessOrEqual(const EnumM3D &) const;
    // returns array of enum representing the test 
    // for greater than
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(const EnumM<EN> &) const;
    //const BoolM3D Greater(const EnumS3D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D Greater(const EnumM3D &) const;
    // returns array of enum representing the test 
    // for greater than or equal
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(EN) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(const EnumM<EN> &) const;
    //const BoolM3D GreaterOrEqual(const EnumS3D<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM3D GreaterOrEqual(const EnumM3D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const EnumM3D &);

    typedef EN type;
    static const SV_TYPE  TYPE = SV_ENUM;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
protected:
    explicit EnumM3D(const UTL_NO_ARGS &) : BasicEnumM3D(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// EnumSLIter class - iterator class for EnumSL class

/** @defgroup EnumSL Site-Less (single-valued) List
@{
@ingroup Enum_Arrays
*/
/** @brief Iterator for EnumS List */
template <typename EN>
class EnumSLIter : public BasicEnumSLIter
{
public:
    /** See @ref Type_Iter_Const */
    EnumSLIter();
    /** See @ref Type_Iter_Const */
    EnumSLIter(const EnumSLIter &);
    /** See @ref Type_Iter_Const */
    ~EnumSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    EnumSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    EnumSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    EnumSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    EnumSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const EnumSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const EnumSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    EnumSLIter &operator = (const EnumSLIter &);        // copy another iterator
    /** See @ref Type_Iter_Const */
    EnumSLIter &operator = (EnumSL<EN> &);              // iterator for read / write
    /** See @ref Type_Iter_Const */
    EnumSLIter &operator = (const EnumSL<EN> &);        // iterator for read only
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EN &operator * ();                                  // access for read / write
    /** See @ref Type_Iter_Traversal */
    EN operator * () const;                             // access for read only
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
    explicit EnumSLIter(const BasicEnumSLIter &);

    friend class EnumSL<EN>;
};

// ***************************************************************************** 
// EnumSL class

/** @brief Class for EnumS List */
template <typename EN>
class EnumSL : public BasicEnumSL
{
public:
    // Administration
    /** See @ref Type_List_Constr */
    EnumSL();
    /** See @ref Type_List_Constr */
    explicit EnumSL(int size);                          // default and initialization constructor, size only
    /** See @ref Type_List_Constr */
    explicit EnumSL(int size, EN val);                  // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    EnumSL(const BasicEnumSL &val);                     // adapter constructor
    /** See @ref Type_List_Constr */
    explicit EnumSL(const MagicVar &);                           // initialize with UTL_VOID, etc.
    /** See @ref Type_List_Constr */
    EnumSL(const EnumSL &);                             // copy constructor
    /** See @ref Type_List_Constr */
    ~EnumSL();                                          // destructor
    // Special operators
    /** See @ref Type_List_Index */
    EN &operator [] (int index);                        // read write access
    /** See @ref Type_List_Index */
    const EN operator [] (int index) const;                   // read only
    // List operators
    /** See @ref Type_List_QOper */
    const EnumSL operator + (EN) const;                 // add number to end of copied list
    /** See @ref Type_List_QOper */
    const EnumSL operator + (const EnumSL &) const;     // add specified list to end copied of list
    /** See @ref Type_List_QOper */
    const EnumSL operator - (EN) const;                 // remove number from list
    /** See @ref Type_List_QOper */
    const EnumSL operator - (const EnumSL &) const;     // remove specified list from list
    // Conditional operators
    /** See @ref Type_List_Compare */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator == (EN) const;                        // equal, all values equal
    /** See @ref Type_List_Compare */
    bool operator == (const EnumSL &) const;            // equal
    /** See @ref Type_List_Compare */
    bool operator != (EN) const;                        // not equal, all values not equal
    /** See @ref Type_List_Compare */
    bool operator != (const EnumSL &) const;            // not equal
    /** See @ref Type_List_Compare */
    bool operator < (EN) const;                         // less than, all values less
    /** See @ref Type_List_Compare */
    bool operator < (const EnumSL &) const;             // less than
    /** See @ref Type_List_Compare */
    bool operator <= (EN) const;                        // less than or equal, all value less or equal
    /** See @ref Type_List_Compare */
    bool operator <= (const EnumSL &) const;            // less than or equal
    /** See @ref Type_List_Compare */
    bool operator > (EN) const;                         // greater than, all values greater than
    /** See @ref Type_List_Compare */
    bool operator > (const EnumSL &) const;             // greater than
    /** See @ref Type_List_Compare */
    bool operator >= (EN) const;                        // greater than or equal, all values greater or equal
    /** See @ref Type_List_Compare */
    bool operator >= (const EnumSL &) const;            // logical greater than or equal
    // Assignment operators
    /** See @ref Type_List_Assign */
    EnumSL &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    /** See @ref Type_List_Assign */
    EnumSL &operator = (EN);                            // all elements equal
    /** See @ref Type_List_Assign */
    EnumSL &operator = (const EnumSL &);                // equal
    /** See @ref Type_List_Assign */
    EnumSL &operator += (EN);                           // add number to end of list
    /** See @ref Type_List_Assign */
    EnumSL &operator += (const EnumSL &);               // add specified list to end of list
    /** See @ref Type_List_Assign */
    EnumSL &operator -= (EN);                           // remove number from list
    /** See @ref Type_List_Assign */
    EnumSL &operator -= (const EnumSL &);               // remove specified list from list
    // Casting operators
    /** See @ref Type_List_Cast */
    operator const IntSL () const;                      // get an Enum list back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    EN GetScalarValue() const;                          // return scalar value
    /** See @ref EnumS::GetEnumName() */
    StringS GetEnumName() const;                        // Get the contained enum type info
    // returns true if list is empty
    /** See @ref Type_List_Empty */
    bool Empty() const;
    // get the number of elements in list
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    /** See @ref Type_List_Find */
    const IntS Find(const EnumS<EN> &val, int position = 0) const;
    // reverse find, search from end toward beginning.
    /** See @ref Type_List_Find */
    const IntS RFind(const EnumS<EN> &val, int position = -1) const;
    // count the number of instances found
    /** See @ref Type_List_Count */
    const IntS Count(const EnumS<EN> &val) const;
    // push a number or list to the front of the list
    /** See @ref Type_List_PushFront */
    void PushFront(EN);
    /** See @ref Type_List_PushFront */
    void PushFront(const EnumSL &);
    // pop a number from the front of the list
    /** See @ref Type_List_PopFront */
    const EnumS<EN> PopFront();
    // access the first element in list
    /** See @ref Type_List_Front */
    const EnumS<EN> Front() const;
    // push a number or list to the end of the list
    /** See @ref Type_List_PushBack */
    void PushBack(EN);
    /** See @ref Type_List_PushBack */
    void PushBack(const EnumSL &);
    // pop a number from the end of the list
    /** See @ref Type_List_PopBack */
    const EnumS<EN> PopBack();
    // access the last element in list
    /** See @ref Type_List_Back */
    const EnumS<EN> Back() const;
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
    void Resize(int size);
    /** See @ref Type_Array_Resize */
    void Resize(int size, EN val);

    // Get an instance of an iterator for this array
    /** See @ref Type_Iter_Traversal */
    const EnumSLIter<EN> Begin();                       // read / write version
    /** See @ref Type_Iter_Traversal */
    const EnumSLIter<EN> Begin() const;                 // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const EnumSLIter<EN> RBegin();                      // read / write version
    /** See @ref Type_Iter_Traversal */
    const EnumSLIter<EN> RBegin() const;                // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumSL &) const;
    // returns true if value is not contained within the elements.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumSL &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumSL &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumSL &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumSL &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(EN) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumSL &) const;

    friend class EnumSLIter<EN>;
    typedef EN type;
    static const SV_TYPE  TYPE = SV_ENUM;
    static const SV_CONFIG CFG = SV_LIST_S;
protected:
    explicit EnumSL(const UTL_NO_ARGS &) : BasicEnumSL(UTL_NO_ARGS()) {}
    friend class EnumML<EN>;
    friend class ArrayOfEnumSL<EN>;
    friend class RArrayOfEnumSLIter<EN>;
    friend class RWArrayOfEnumSLIter<EN>;
};
/** @} */

// ***************************************************************************** 
// EnumML class

/** @defgroup EnumML Multisite List
@{
@ingroup Enum_Arrays
*/
/** @brief Class for EnumM List */
template <typename EN>
class EnumML : public BasicEnumML
{
public:
    // Administration
    /** See @ref Type_List_Constr */
    EnumML();
    /** See @ref Type_List_Constr */
    explicit EnumML(int size);                          // default and initialization constructor, size only
    /** See @ref Type_List_Constr */
    explicit EnumML(int size, EN val);                  // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    explicit EnumML(int size, const EnumM<EN> &);       // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    EnumML(const BasicEnumML &val);                     // adapter constructor
    /** See @ref Type_List_Constr */
    EnumML(const EnumSL<EN> &);                         // initialization constructor
    /** See @ref Type_List_Constr */
    explicit EnumML(const MagicVar &);                           // initialize with UTL_VOID, etc.
    /** See @ref Type_List_Constr */
    EnumML(const EnumML &);                             // copy constructor
    /** See @ref Type_List_Constr */
    ~EnumML();                                          // destructor

    // Special operators
    /** See @ref Type_List_Index */
    EnumSLRef<EN> operator [] (SITE);                     // access to data on specified site
    /** See @ref Type_List_Index */
    const EnumSL<EN> operator [] (SITE) const;          // safe access version for reading
    /** See @ref Type_List_Index */
    const EnumM<EN> operator [] (int) const;            // multisite data read, can't be used to write
    // List operators
    /** See @ref Type_List_QOper */
    const EnumML operator + (EN) const;                 // add number to end of list on each site
    /** See @ref Type_List_QOper */
    const EnumML operator + (const EnumM<EN> &) const;  // add number to end of list on each site
    /** See @ref Type_List_QOper */
    const EnumML operator + (const EnumSL<EN> &) const; // add specified list to end of list on each site
    /** See @ref Type_List_QOper */
    const EnumML operator + (const EnumML &) const;     // add per site lists to end
    /** See @ref Type_List_QOper */
    const EnumML operator - (EN) const;                 // remove number from list on each site
    /** See @ref Type_List_QOper */
    const EnumML operator - (const EnumM<EN> &) const;  // remove number from list on each site
    /** See @ref Type_List_QOper */
    const EnumML operator - (const EnumSL<EN> &) const; // remove specified list from list on each site
    /** See @ref Type_List_QOper */
    const EnumML operator - (const EnumML &) const;     // remove per site lists from list
    // Conditional operators
    /** See @ref Type_List_Compare */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_List_Compare */
    bool operator == (EN) const;                        // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator == (const EnumSL<EN> &) const;        // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator == (const EnumML &) const;            // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator != (EN) const;                        // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator != (const EnumSL<EN> &) const;        // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator != (const EnumML &) const;            // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator < (EN) const;                         // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator < (const EnumSL<EN> &) const;         // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator < (const EnumML &) const;             // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator <= (EN) const;                        // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator <= (const EnumSL<EN> &) const;        // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator <= (const EnumML &) const;            // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator > (EN) const;                         // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator > (const EnumSL<EN> &) const;         // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator > (const EnumML &) const;             // each site equal to specified list
    /** See @ref Type_List_Compare */
    bool operator >= (EN) const;                        // all sites equal to specified value
    /** See @ref Type_List_Compare */
    bool operator >= (const EnumSL<EN> &) const;        // all sites equal to specified list
    /** See @ref Type_List_Compare */
    bool operator >= (const EnumML &) const;            // each site equal to specified list
    // Assignment operators
    /** See @ref Type_List_Assign */
    EnumML &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    /** See @ref Type_List_Assign */
    EnumML &operator = (EN);                            // equal
    /** See @ref Type_List_Assign */
    EnumML &operator = (const EnumM<EN> &);             // equal
    /** See @ref Type_List_Assign */
    EnumML &operator = (const EnumSL<EN> &);            // equal
    /** See @ref Type_List_Assign */
    EnumML &operator = (const EnumML &);                // equal
    /** See @ref Type_List_Assign */
    EnumML &operator += (EN);                           // plus equal
    /** See @ref Type_List_Assign */
    EnumML &operator += (const EnumM<EN> &);            // plus equal
    /** See @ref Type_List_Assign */
    EnumML &operator += (const EnumSL<EN> &);           // plus equal
    /** See @ref Type_List_Assign */
    EnumML &operator += (const EnumML &);               // plus equal
    /** See @ref Type_List_Assign */
    EnumML &operator -= (EN);                           // minus equal
    /** See @ref Type_List_Assign */
    EnumML &operator -= (const EnumM<EN> &);            // minus equal
    /** See @ref Type_List_Assign */
    EnumML &operator -= (const EnumSL<EN> &);           // minus equal
    /** See @ref Type_List_Assign */
    EnumML &operator -= (const EnumML &);               // minus equal
    // Casting operators
    /** See @ref Type_List_Cast */
    operator const IntML () const;                      // get a Int list back
    // Services
    /** See @ref Type_Cast_GetScalarValue */
    EN GetScalarValue() const;                          // return scalar value
    /** See @ref EnumS::GetEnumName() */
    StringS GetEnumName() const;                        // Get the contained enum type info
    // returns true if list is empty
    /** See @ref Type_List_Empty */
    const BoolM Empty() const;
    // get the number of elements in list
    /** See @ref Type_Array_GetSize */
    const IntM GetSize() const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    /** See @ref Type_List_Find */
    const IntM Find(const EnumM<EN> &val) const;
    /** See @ref Type_List_Find */
    const IntM Find(const EnumM<EN> &val, const IntM &position) const;
    // reverse find, search from end toward beginning.
    /** See @ref Type_List_Find */
    const IntM RFind(const EnumM<EN> &val) const;
    /** See @ref Type_List_Find */
    const IntM RFind(const EnumM<EN> &val, const IntM &position) const;
    // count the number of instances found
    /** See @ref Type_List_Count */
    const IntM Count(const EnumM<EN> &val) const;

    // push a number or list to the front of the list
    /** See @ref Type_List_PushFront */
    void PushFront(EN);
    /** See @ref Type_List_PushFront */
    void PushFront(const EnumM<EN> &);
    /** See @ref Type_List_PushFront */
    void PushFront(const EnumSL<EN> &);
    /** See @ref Type_List_PushFront */
    void PushFront(const EnumML &);
    // pop a number from the front of the list
    /** See @ref Type_List_PopFront */
    const EnumM<EN> PopFront();
    // access the first element in list
    /** See @ref Type_List_Front */
    const EnumM<EN> Front() const;
    // push a number or list to the end of the list
    /** See @ref Type_List_PushBack */
    void PushBack(EN);
    /** See @ref Type_List_PushBack */
    void PushBack(const EnumM<EN> &);
    /** See @ref Type_List_PushBack */
    void PushBack(const EnumSL<EN> &);
    /** See @ref Type_List_PushBack */
    void PushBack(const EnumML &);
    // pop a number from the end of the list
    /** See @ref Type_List_PopBack */
    const EnumM<EN> PopBack();
    // access the last element in list
    /** See @ref Type_List_Back */
    const EnumM<EN> Back() const;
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
    void Resize(int size);
    /** See @ref Type_Array_Resize */
    void Resize(int size, EN val);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumM<EN> &val);

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(EN) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(EN) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(EN) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(EN) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(EN) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(EN) const;

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumSL<EN> &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumSL<EN> &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumSL<EN> &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumSL<EN> &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumSL<EN> &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumSL<EN> &) const;
    // returns true if value in any site is equal to same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumML &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumML &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const EnumML &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const EnumML &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const EnumML &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const EnumML &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM Equal(const EnumSL<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM Equal(const EnumML &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM NotEqual(const EnumSL<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM NotEqual(const EnumML &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    /** See @ref Type_Array_Compare */
    const BoolM Less(const EnumSL<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM Less(const EnumML &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM LessOrEqual(const EnumSL<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM LessOrEqual(const EnumML &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    /** See @ref Type_Array_Compare */
    const BoolM Greater(const EnumSL<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM Greater(const EnumML &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    /** See @ref Type_Array_Compare */
    const BoolM GreaterOrEqual(const EnumSL<EN> &) const;
    /** See @ref Type_Array_Compare */
    const BoolM GreaterOrEqual(const EnumML &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref Type_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const EnumML &);

    typedef EN type;
    static const SV_TYPE  TYPE = SV_ENUM;
    static const SV_CONFIG CFG = SV_LIST_M;
protected:
    explicit EnumML(const UTL_NO_ARGS &) : BasicEnumML(UTL_NO_ARGS()) {}
    friend class ArrayOfEnumML<EN>;
    friend class RArrayOfEnumMLIter<EN>;
    friend class RWArrayOfEnumMLIter<EN>;
};
/** @} */

// ArrayOf classes
// *****************************************************************************
// RWArrayOfEnumSIter class - Read / Write data iterator class for ArrayOfEnumS class.

template <typename EN> class ArrayOfEnumS;              // forward reference

/** @defgroup EnumArrayOfS ArrayOf Site-Less (single-valued)
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for ArrayOf EnumS*/
template <typename EN>
class RWArrayOfEnumSIter : public RWArrayOfBasicEnumSIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumSIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumSIter(const RWArrayOfEnumSIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfEnumSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfEnumSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfEnumSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumSIter &operator = (const RWArrayOfEnumSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumSIter &operator = (ArrayOfEnumS<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EnumS<EN> &operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const EnumS<EN> operator * () const;                // access for read only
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
    friend class ArrayOfEnumS<EN>;

    explicit RWArrayOfEnumSIter(const RWArrayOfBasicEnumSIter &);
};

// *****************************************************************************
// RArrayOfEnumSIter class - Read only data iterator class for ArrayOfEnumS class.

/** @brief Read-only iterator for ArrayOf EnumS*/
template <typename EN>
class RArrayOfEnumSIter : public RArrayOfBasicEnumSIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSIter();
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSIter(const RArrayOfEnumSIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSIter(const RWArrayOfEnumSIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfEnumSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfEnumSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfEnumSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSIter &operator = (const RArrayOfEnumSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSIter &operator = (const RWArrayOfEnumSIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSIter &operator = (const ArrayOfEnumS<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumS<EN> operator * () const;                // access for read only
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
    friend class ArrayOfEnumS<EN>;

    explicit RArrayOfEnumSIter(const RArrayOfBasicEnumSIter &);
};

// *****************************************************************************
// ArrayOfEnumS class

/** @brief Class for ArrayOf EnumS*/
template <typename EN>
class ArrayOfEnumS : public ArrayOfBasicEnumS
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS(int size = 0);                // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS(int size, const EnumS<EN> &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS(const MagicVar &);                     // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS(ArrayOfEnumS &);              // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfEnumS(const ArrayOfEnumS &);                 // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfEnumS();                                    // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumS<EN> &operator [] (int);                       // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumS<EN> operator [] (int) const;            // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumS<EN> &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfEnumS &) const;      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumS<EN> &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfEnumS &) const;      // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfEnumS &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfEnumS &operator = (const EnumS<EN> &);       // equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumS &operator = (ArrayOfEnumS &);          // non const equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumS &operator = (const ArrayOfEnumS &);    // equal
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
    // return any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfEnumS Slice(int start, int end) const; // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfEnumS Slice(int start, int end);             // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumS<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumSIter<EN> Begin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumSIter<EN> Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumSIter<EN> RBegin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumSIter<EN> RBegin() const;         // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumS<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfEnumS &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumS<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfEnumS &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const EnumS<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfEnumS &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const EnumS<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfEnumS &) const;

    friend class RWArrayOfEnumSIter<EN>;
    friend class RArrayOfEnumSIter<EN>;
protected:
    explicit ArrayOfEnumS(const UTL_NO_ARGS &) : ArrayOfBasicEnumS(UTL_NO_ARGS()) {}
    explicit ArrayOfEnumS(const ArrayOfBasicEnumS &);
};
/** @} */


// *****************************************************************************
// RWArrayOfEnumMIter class - Read / Write data iterator class for ArrayOfEnumM class.

template <typename EN> class ArrayOfEnumM;              // forward reference

/** @defgroup EnumMArrayOf ArrayOf Multisite
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for ArrayOf EnumM */
template <typename EN>
class RWArrayOfEnumMIter : public RWArrayOfBasicEnumMIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumMIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumMIter(const RWArrayOfEnumMIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfEnumMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfEnumMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfEnumMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumMIter &operator = (const RWArrayOfEnumMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumMIter &operator = (ArrayOfEnumM<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EnumM<EN> &operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const EnumM<EN> operator * () const;                // access for read only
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
    friend class ArrayOfEnumM<EN>;

    explicit RWArrayOfEnumMIter(const RWArrayOfBasicEnumMIter &);
};

// *****************************************************************************
// RArrayOfEnumMIter class - Read only data iterator class for ArrayOfEnumM class.

/** @brief Read-only iterator for ArrayOf EnumM */
template <typename EN>
class RArrayOfEnumMIter : public RArrayOfBasicEnumMIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMIter();
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMIter(const RArrayOfEnumMIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMIter(const RWArrayOfEnumMIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfEnumMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfEnumMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfEnumMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMIter &operator = (const RArrayOfEnumMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMIter &operator = (const RWArrayOfEnumMIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMIter &operator = (const ArrayOfEnumM<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumM<EN> operator * () const;                // access for read only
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
    friend class ArrayOfEnumM<EN>;

    explicit RArrayOfEnumMIter(const RArrayOfBasicEnumMIter &);
};

// *****************************************************************************
// ArrayOfEnumM class

/** @brief Template class for ArrayOf EnumM */
template <typename EN>
class ArrayOfEnumM : public ArrayOfBasicEnumM
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM(int size = 0);                // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM(int size, const EnumM<EN> &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM(const MagicVar &);                     // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM(ArrayOfEnumM &);              // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfEnumM(const ArrayOfEnumM &);                 // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfEnumM();                                    // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumM<EN> &operator [] (int);                       // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumM<EN> operator [] (int) const;            // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumM<EN> &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfEnumM &) const;      // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumM<EN> &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfEnumM &) const;      // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Assign */
    ArrayOfEnumM &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
    ArrayOfEnumM &operator = (const EnumM<EN> &);       // equal
    /** See @ref Type_Array_Assign */
    ArrayOfEnumM &operator = (ArrayOfEnumM &);          // non const equal
    /** See @ref Type_Array_Assign */
    ArrayOfEnumM &operator = (const ArrayOfEnumM &);    // equal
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
    // return any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfEnumM Slice(int start, int end) const; // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfEnumM Slice(int start, int end);             // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumM<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumMIter<EN> Begin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumMIter<EN> Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumMIter<EN> RBegin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumMIter<EN> RBegin() const;         // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumM<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfEnumM &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumM<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfEnumM &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const EnumM<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfEnumM &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const EnumM<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfEnumM &) const;

    friend class RWArrayOfEnumMIter<EN>;
    friend class RArrayOfEnumMIter<EN>;
protected:
    explicit ArrayOfEnumM(const UTL_NO_ARGS &) : ArrayOfBasicEnumM(UTL_NO_ARGS()) {}
    explicit ArrayOfEnumM(const ArrayOfBasicEnumM &);
};
/** @} */


// *****************************************************************************
// RWArrayOfEnumS1DIter class - Read / Write data iterator class for ArrayOfEnumS1D class.

template <typename EN> class ArrayOfEnumS1D;            // forward reference

/** @defgroup EnumArrayOfS1D ArrayOf Site-Less (single-valued) 1-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for ArrayOf EnumS1D */
template <typename EN>
class RWArrayOfEnumS1DIter : public RWArrayOfBasicEnumS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS1DIter(const RWArrayOfEnumS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfEnumS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfEnumS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfEnumS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS1DIter &operator = (const RWArrayOfEnumS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS1DIter &operator = (ArrayOfEnumS1D<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EnumS1D<EN> &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const EnumS1D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumS1D<EN>;

    explicit RWArrayOfEnumS1DIter(const RWArrayOfBasicEnumS1DIter &);
};

// *****************************************************************************
// RArrayOfEnumS1DIter class - Read only data iterator class for ArrayOfEnumS1D class.

/** @brief Read-only iterator for ArrayOf EnumS1D */
template <typename EN>
class RArrayOfEnumS1DIter : public RArrayOfBasicEnumS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS1DIter(const RArrayOfEnumS1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS1DIter(const RWArrayOfEnumS1DIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfEnumS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfEnumS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfEnumS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS1DIter &operator = (const RArrayOfEnumS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS1DIter &operator = (const RWArrayOfEnumS1DIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS1DIter &operator = (const ArrayOfEnumS1D<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumS1D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumS1D<EN>;

    explicit RArrayOfEnumS1DIter(const RArrayOfBasicEnumS1DIter &);
};

// *****************************************************************************
// ArrayOfEnumS1D class

/** @brief Class for ArrayOf EnumS1D */
template <typename EN>
class ArrayOfEnumS1D : public ArrayOfBasicEnumS1D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS1D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS1D(int size, const EnumS1D<EN> &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS1D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS1D(ArrayOfEnumS1D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfEnumS1D(const ArrayOfEnumS1D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfEnumS1D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumS1D<EN> &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumS1D<EN> operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumS1D<EN> &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfEnumS1D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumS1D<EN> &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfEnumS1D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfEnumS1D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfEnumS1D &operator = (const EnumS1D<EN> &);   // equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumS1D &operator = (ArrayOfEnumS1D &);      // non const equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumS1D &operator = (const ArrayOfEnumS1D &);    // equal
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
    // return any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfEnumS1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfEnumS1D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumS1D<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumS1DIter<EN> Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumS1DIter<EN> Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumS1DIter<EN> RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumS1DIter<EN> RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumS1D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfEnumS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumS1D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfEnumS1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const EnumS1D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfEnumS1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const EnumS1D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfEnumS1D &) const;

    friend class RWArrayOfEnumS1DIter<EN>;
    friend class RArrayOfEnumS1DIter<EN>;
protected:
    explicit ArrayOfEnumS1D(const UTL_NO_ARGS &) : ArrayOfBasicEnumS1D(UTL_NO_ARGS()) {}
    explicit ArrayOfEnumS1D(const ArrayOfBasicEnumS1D &);
};
/** @} */


// *****************************************************************************
// RWArrayOfEnumM1DIter class - Read / Write data iterator class for ArrayOfEnumM1D class.

template <typename EN> class ArrayOfEnumM1D;            // forward reference

/** @defgroup EnumArrayOfM1D ArrayOf Multisite 1-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for ArrayOf EnumM1D */
template <typename EN>
class RWArrayOfEnumM1DIter : public RWArrayOfBasicEnumM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM1DIter(const RWArrayOfEnumM1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfEnumM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfEnumM1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfEnumM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM1DIter &operator = (const RWArrayOfEnumM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM1DIter &operator = (ArrayOfEnumM1D<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EnumM1D<EN> &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const EnumM1D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumM1D<EN>;

    explicit RWArrayOfEnumM1DIter(const RWArrayOfBasicEnumM1DIter &);
};

// *****************************************************************************
// RArrayOfEnumM1DIter class - Read only data iterator class for ArrayOfEnumM1D class.

/** @brief Read-only iterator for ArrayOf EnumM1D */
template <typename EN>
class RArrayOfEnumM1DIter : public RArrayOfBasicEnumM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM1DIter(const RArrayOfEnumM1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM1DIter(const RWArrayOfEnumM1DIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfEnumM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfEnumM1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfEnumM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM1DIter &operator = (const RArrayOfEnumM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM1DIter &operator = (const RWArrayOfEnumM1DIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM1DIter &operator = (const ArrayOfEnumM1D<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumM1D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumM1D<EN>;

    explicit RArrayOfEnumM1DIter(const RArrayOfBasicEnumM1DIter &);
};

// *****************************************************************************
// ArrayOfEnumM1D class

/** @brief Class for ArrayOf EnumM1D */
template <typename EN>
class ArrayOfEnumM1D : public ArrayOfBasicEnumM1D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM1D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM1D(int size, const EnumM1D<EN> &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM1D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM1D(ArrayOfEnumM1D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfEnumM1D(const ArrayOfEnumM1D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfEnumM1D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumM1D<EN> &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumM1D<EN> operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumM1D<EN> &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfEnumM1D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumM1D<EN> &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfEnumM1D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfEnumM1D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfEnumM1D &operator = (const EnumM1D<EN> &);   // equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumM1D &operator = (ArrayOfEnumM1D &);      // non const equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumM1D &operator = (const ArrayOfEnumM1D &);    // equal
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
    // return any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfEnumM1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfEnumM1D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumM1D<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumM1DIter<EN> Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumM1DIter<EN> Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumM1DIter<EN> RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumM1DIter<EN> RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumM1D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfEnumM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumM1D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfEnumM1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const EnumM1D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfEnumM1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const EnumM1D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfEnumM1D &) const;

    friend class RWArrayOfEnumM1DIter<EN>;
    friend class RArrayOfEnumM1DIter<EN>;
protected:
    explicit ArrayOfEnumM1D(const UTL_NO_ARGS &) : ArrayOfBasicEnumM1D(UTL_NO_ARGS()) {}
    explicit ArrayOfEnumM1D(const ArrayOfBasicEnumM1D &);
};
/** @} */


// *****************************************************************************
// RWArrayOfEnumS2DIter class - Read / Write data iterator class for ArrayOfEnumS2D class.

template <typename EN> class ArrayOfEnumS2D;            // forward reference

/** @defgroup EnumArrayOfS2D ArrayOf Site-Less (single-valued) 2-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for ArrayOf EnumS2D */
template <typename EN>
class RWArrayOfEnumS2DIter : public RWArrayOfBasicEnumS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS2DIter(const RWArrayOfEnumS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfEnumS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfEnumS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfEnumS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS2DIter &operator = (const RWArrayOfEnumS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS2DIter &operator = (ArrayOfEnumS2D<EN> &);    // iterator for read / write
    // Dref operator
    EnumS2D<EN> &operator * ();                         // access for read / write
    const EnumS2D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumS2D<EN>;

    explicit RWArrayOfEnumS2DIter(const RWArrayOfBasicEnumS2DIter &);
};

// *****************************************************************************
// RArrayOfEnumS2DIter class - Read only data iterator class for ArrayOfEnumS2D class.

/** @brief Read-only iterator for ArrayOf EnumS2D */
template <typename EN>
class RArrayOfEnumS2DIter : public RArrayOfBasicEnumS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS2DIter(const RArrayOfEnumS2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS2DIter(const RWArrayOfEnumS2DIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfEnumS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfEnumS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfEnumS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS2DIter &operator = (const RArrayOfEnumS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS2DIter &operator = (const RWArrayOfEnumS2DIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS2DIter &operator = (const ArrayOfEnumS2D<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumS2D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumS2D<EN>;

    explicit RArrayOfEnumS2DIter(const RArrayOfBasicEnumS2DIter &);
};

// *****************************************************************************
// ArrayOfEnumS2D class

/** @brief Class for ArrayOf EnumS2D */
template <typename EN>
class ArrayOfEnumS2D : public ArrayOfBasicEnumS2D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS2D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS2D(int size, const EnumS2D<EN> &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS2D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS2D(ArrayOfEnumS2D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfEnumS2D(const ArrayOfEnumS2D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfEnumS2D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumS2D<EN> &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumS2D<EN> operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumS2D<EN> &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfEnumS2D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumS2D<EN> &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfEnumS2D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfEnumS2D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfEnumS2D &operator = (const EnumS2D<EN> &);   // equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumS2D &operator = (ArrayOfEnumS2D &);      // non const equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumS2D &operator = (const ArrayOfEnumS2D &);    // equal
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
    // return any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfEnumS2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfEnumS2D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumS2D<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumS2DIter<EN> Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumS2DIter<EN> Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumS2DIter<EN> RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumS2DIter<EN> RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumS2D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfEnumS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumS2D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfEnumS2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const EnumS2D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfEnumS2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const EnumS2D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfEnumS2D &) const;

    friend class RWArrayOfEnumS2DIter<EN>;
    friend class RArrayOfEnumS2DIter<EN>;
protected:
    explicit ArrayOfEnumS2D(const UTL_NO_ARGS &) : ArrayOfBasicEnumS2D(UTL_NO_ARGS()) {}
    explicit ArrayOfEnumS2D(const ArrayOfBasicEnumS2D &);
};
/** @} */


// *****************************************************************************
// RWArrayOfEnumM2DIter class - Read / Write data iterator class for ArrayOfEnumM2D class.

template <typename EN> class ArrayOfEnumM2D;            // forward reference

/** @defgroup EnumArrayOfM2D ArrayOf Multisite 2-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for ArrayOf EnumM2D */
template <typename EN>
class RWArrayOfEnumM2DIter : public RWArrayOfBasicEnumM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM2DIter(const RWArrayOfEnumM2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfEnumM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfEnumM2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfEnumM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM2DIter &operator = (const RWArrayOfEnumM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM2DIter &operator = (ArrayOfEnumM2D<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EnumM2D<EN> &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const EnumM2D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumM2D<EN>;

    explicit RWArrayOfEnumM2DIter(const RWArrayOfBasicEnumM2DIter &);
};

// *****************************************************************************
// RArrayOfEnumM2DIter class - Read only data iterator class for ArrayOfEnumM2D class.

/** @brief Read-only iterator for ArrayOf EnumM2D */
template <typename EN>
class RArrayOfEnumM2DIter : public RArrayOfBasicEnumM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM2DIter(const RArrayOfEnumM2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM2DIter(const RWArrayOfEnumM2DIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfEnumM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfEnumM2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfEnumM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM2DIter &operator = (const RArrayOfEnumM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM2DIter &operator = (const RWArrayOfEnumM2DIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM2DIter &operator = (const ArrayOfEnumM2D<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumM2D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumM2D<EN>;

    explicit RArrayOfEnumM2DIter(const RArrayOfBasicEnumM2DIter &);
};

// *****************************************************************************
// ArrayOfEnumM2D class

/** @brief Class for ArrayOf EnumM2D */
template <typename EN>
class ArrayOfEnumM2D : public ArrayOfBasicEnumM2D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM2D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM2D(int size, const EnumM2D<EN> &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM2D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM2D(ArrayOfEnumM2D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfEnumM2D(const ArrayOfEnumM2D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfEnumM2D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumM2D<EN> &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumM2D<EN> operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumM2D<EN> &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfEnumM2D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumM2D<EN> &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfEnumM2D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfEnumM2D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfEnumM2D &operator = (const EnumM2D<EN> &);   // equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumM2D &operator = (ArrayOfEnumM2D &);      // non const equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumM2D &operator = (const ArrayOfEnumM2D &);    // equal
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
    // return any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfEnumM2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfEnumM2D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumM2D<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumM2DIter<EN> Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumM2DIter<EN> Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumM2DIter<EN> RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumM2DIter<EN> RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumM2D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfEnumM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumM2D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfEnumM2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const EnumM2D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfEnumM2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const EnumM2D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfEnumM2D &) const;

    friend class RWArrayOfEnumM2DIter<EN>;
    friend class RArrayOfEnumM2DIter<EN>;
protected:
    explicit ArrayOfEnumM2D(const UTL_NO_ARGS &) : ArrayOfBasicEnumM2D(UTL_NO_ARGS()) {}
    explicit ArrayOfEnumM2D(const ArrayOfBasicEnumM2D &);
};
/** @} */


// *****************************************************************************
// RWArrayOfEnumSLIter class - Read / Write data iterator class for ArrayOfEnumSL class.

template <typename EN> class ArrayOfEnumSL;             // forward reference

/** @defgroup EnumArrayOfSL ArrayOf Site-Less (single-valued) List
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for ArrayOf EnumS List */
template <typename EN>
class RWArrayOfEnumSLIter : public RWArrayOfBasicEnumSLIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumSLIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumSLIter(const RWArrayOfEnumSLIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfEnumSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfEnumSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfEnumSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumSLIter &operator = (const RWArrayOfEnumSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumSLIter &operator = (ArrayOfEnumSL<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EnumSL<EN> &operator * ();                          // access for read / write
    /** See @ref Type_Iter_Traversal */
    const EnumSL<EN> operator * () const;               // access for read only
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
    friend class ArrayOfEnumSL<EN>;

    explicit RWArrayOfEnumSLIter(const RWArrayOfBasicEnumSLIter &);
};

// *****************************************************************************
// RArrayOfEnumSLIter class - Read only data iterator class for ArrayOfEnumSL class.

/** @brief Read-only iterator for ArrayOf EnumS List */
template <typename EN>
class RArrayOfEnumSLIter : public RArrayOfBasicEnumSLIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSLIter();
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSLIter(const RArrayOfEnumSLIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSLIter(const RWArrayOfEnumSLIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfEnumSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfEnumSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfEnumSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSLIter &operator = (const RArrayOfEnumSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSLIter &operator = (const RWArrayOfEnumSLIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumSLIter &operator = (const ArrayOfEnumSL<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumSL<EN> operator * () const;               // access for read only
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
    friend class ArrayOfEnumSL<EN>;

    explicit RArrayOfEnumSLIter(const RArrayOfBasicEnumSLIter &);
};

// *****************************************************************************
// ArrayOfEnumSL class

/** @brief Class for ArrayOf EnumS List */
template <typename EN>
class ArrayOfEnumSL : public ArrayOfBasicEnumSL
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumSL(int size = 0);               // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumSL(int size, const EnumSL<EN> &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumSL(const MagicVar &);                    // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumSL(ArrayOfEnumSL &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfEnumSL(const ArrayOfEnumSL &);               // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfEnumSL();                                   // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumSL<EN> &operator [] (int);                      // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumSL<EN> operator [] (int) const;           // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumSL<EN> &) const;        // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfEnumSL &) const;     // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumSL<EN> &) const;        // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfEnumSL &) const;     // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfEnumSL &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfEnumSL &operator = (const EnumSL<EN> &);     // equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumSL &operator = (ArrayOfEnumSL &);        // non const equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumSL &operator = (const ArrayOfEnumSL &);  // equal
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
    // return any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfEnumSL Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfEnumSL Slice(int start, int end);            // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumSL<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumSLIter<EN> Begin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumSLIter<EN> Begin() const;         // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumSLIter<EN> RBegin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumSLIter<EN> RBegin() const;        // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumSL<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfEnumSL &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumSL<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfEnumSL &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const EnumSL<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfEnumSL &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const EnumSL<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfEnumSL &) const;

    friend class RWArrayOfEnumSLIter<EN>;
    friend class RArrayOfEnumSLIter<EN>;
protected:
    explicit ArrayOfEnumSL(const UTL_NO_ARGS &) : ArrayOfBasicEnumSL(UTL_NO_ARGS()) {}
    explicit ArrayOfEnumSL(const ArrayOfBasicEnumSL &);
};
/** @} */


// *****************************************************************************
// RWArrayOfEnumMLIter class - Read / Write data iterator class for ArrayOfEnumML class.

template <typename EN> class ArrayOfEnumML;             // forward reference

/** @defgroup EnumArrayOfML ArrayOf Multisite List
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for ArrayOf EnumM List */
template <typename EN>
class RWArrayOfEnumMLIter : public RWArrayOfBasicEnumMLIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumMLIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumMLIter(const RWArrayOfEnumMLIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfEnumMLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumMLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfEnumMLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfEnumMLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumMLIter &operator = (const RWArrayOfEnumMLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumMLIter &operator = (ArrayOfEnumML<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EnumML<EN> &operator * ();                          // access for read / write
    /** See @ref Type_Iter_Traversal */
    const EnumML<EN> operator * () const;               // access for read only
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
    friend class ArrayOfEnumML<EN>;

    explicit RWArrayOfEnumMLIter(const RWArrayOfBasicEnumMLIter &);
};

// *****************************************************************************
// RArrayOfEnumMLIter class - Read only data iterator class for ArrayOfEnumML class.

/** @brief Read-only iterator for ArrayOf EnumM List */
template <typename EN>
class RArrayOfEnumMLIter : public RArrayOfBasicEnumMLIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMLIter();
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMLIter(const RArrayOfEnumMLIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMLIter(const RWArrayOfEnumMLIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfEnumMLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumMLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfEnumMLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfEnumMLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMLIter &operator = (const RArrayOfEnumMLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMLIter &operator = (const RWArrayOfEnumMLIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumMLIter &operator = (const ArrayOfEnumML<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumML<EN> operator * () const;               // access for read only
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
    friend class ArrayOfEnumML<EN>;

    explicit RArrayOfEnumMLIter(const RArrayOfBasicEnumMLIter &);
};

// *****************************************************************************
// ArrayOfEnumML class

/** @brief Class for ArrayOf EnumM List */
template <typename EN>
class ArrayOfEnumML : public ArrayOfBasicEnumML
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumML(int size = 0);               // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumML(int size, const EnumML<EN> &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumML(const MagicVar &);                    // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumML(ArrayOfEnumML &);            // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfEnumML(const ArrayOfEnumML &);               // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfEnumML();                                   // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumML<EN> &operator [] (int);                      // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumML<EN> operator [] (int) const;           // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumML<EN> &) const;        // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfEnumML &) const;     // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumML<EN> &) const;        // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfEnumML &) const;     // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfEnumML &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfEnumML &operator = (const EnumML<EN> &);     // equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumML &operator = (ArrayOfEnumML &);        // non const equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumML &operator = (const ArrayOfEnumML &);  // equal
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
    // return any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfEnumML Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfEnumML Slice(int start, int end);            // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumML<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumMLIter<EN> Begin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumMLIter<EN> Begin() const;         // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumMLIter<EN> RBegin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumMLIter<EN> RBegin() const;        // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumML<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfEnumML &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumML<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfEnumML &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const EnumML<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfEnumML &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const EnumML<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfEnumML &) const;

    friend class RWArrayOfEnumMLIter<EN>;
    friend class RArrayOfEnumMLIter<EN>;
protected:
    explicit ArrayOfEnumML(const UTL_NO_ARGS &) : ArrayOfBasicEnumML(UTL_NO_ARGS()) {}
    explicit ArrayOfEnumML(const ArrayOfBasicEnumML &);
};
/** @} end EnumArrayOfML*/

// *****************************************************************************
// RWArrayOfEnumS3DIter class - Read / Write data iterator class for ArrayOfEnumS3D class.

template <typename EN> class ArrayOfEnumS3D;            // forward reference

/** @defgroup EnumArrayOfS3D ArrayOf Site-Less (single-valued) 3-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for ArrayOf EnumS3D */
template <typename EN>
class RWArrayOfEnumS3DIter : public RWArrayOfBasicEnumS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS3DIter(const RWArrayOfEnumS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfEnumS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfEnumS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfEnumS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS3DIter &operator = (const RWArrayOfEnumS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumS3DIter &operator = (ArrayOfEnumS3D<EN> &);    // iterator for read / write
    // Dref operator
    EnumS3D<EN> &operator * ();                         // access for read / write
    const EnumS3D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumS3D<EN>;

    explicit RWArrayOfEnumS3DIter(const RWArrayOfBasicEnumS3DIter &);
};

// *****************************************************************************
// RArrayOfEnumS3DIter class - Read only data iterator class for ArrayOfEnumS3D class.

/** @brief Read-only iterator for ArrayOf EnumS3D */
template <typename EN>
class RArrayOfEnumS3DIter : public RArrayOfBasicEnumS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS3DIter(const RArrayOfEnumS3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS3DIter(const RWArrayOfEnumS3DIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfEnumS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfEnumS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfEnumS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS3DIter &operator = (const RArrayOfEnumS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS3DIter &operator = (const RWArrayOfEnumS3DIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumS3DIter &operator = (const ArrayOfEnumS3D<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumS3D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumS3D<EN>;

    explicit RArrayOfEnumS3DIter(const RArrayOfBasicEnumS3DIter &);
};

// *****************************************************************************
// ArrayOfEnumS3D class

/** @brief Class for ArrayOf EnumS3D */
template <typename EN>
class ArrayOfEnumS3D : public ArrayOfBasicEnumS3D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS3D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS3D(int size, const EnumS3D<EN> &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS3D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumS3D(ArrayOfEnumS3D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfEnumS3D(const ArrayOfEnumS3D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfEnumS3D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumS3D<EN> &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumS3D<EN> operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumS3D<EN> &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfEnumS3D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumS3D<EN> &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfEnumS3D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfEnumS3D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfEnumS3D &operator = (const EnumS3D<EN> &);   // equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumS3D &operator = (ArrayOfEnumS3D &);      // non const equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumS3D &operator = (const ArrayOfEnumS3D &);    // equal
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
    // return any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfEnumS3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfEnumS3D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumS3D<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumS3DIter<EN> Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumS3DIter<EN> Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumS3DIter<EN> RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumS3DIter<EN> RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumS3D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfEnumS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumS3D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfEnumS3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const EnumS3D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfEnumS3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const EnumS3D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfEnumS3D &) const;

    friend class RWArrayOfEnumS3DIter<EN>;
    friend class RArrayOfEnumS3DIter<EN>;
protected:
    explicit ArrayOfEnumS3D(const UTL_NO_ARGS &) : ArrayOfBasicEnumS3D(UTL_NO_ARGS()) {}
    explicit ArrayOfEnumS3D(const ArrayOfBasicEnumS3D &);
};
/** @} */


// *****************************************************************************
// RWArrayOfEnumM3DIter class - Read / Write data iterator class for ArrayOfEnumM3D class.

template <typename EN> class ArrayOfEnumM3D;            // forward reference

/** @defgroup EnumArrayOfM3D ArrayOf Multisite 3-dimensional array
@{
@ingroup Enum_Arrays
*/
/** @brief Read-write iterator for ArrayOf EnumM3D */
template <typename EN>
class RWArrayOfEnumM3DIter : public RWArrayOfBasicEnumM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM3DIter(const RWArrayOfEnumM3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfEnumM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfEnumM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfEnumM3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfEnumM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM3DIter &operator = (const RWArrayOfEnumM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfEnumM3DIter &operator = (ArrayOfEnumM3D<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    EnumM3D<EN> &operator * ();                         // access for read / write
    /** See @ref Type_Iter_Traversal */
    const EnumM3D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumM3D<EN>;

    explicit RWArrayOfEnumM3DIter(const RWArrayOfBasicEnumM3DIter &);
};

// *****************************************************************************
// RArrayOfEnumM3DIter class - Read only data iterator class for ArrayOfEnumM3D class.

/** @brief Read-only iterator for ArrayOf EnumM3D */
template <typename EN>
class RArrayOfEnumM3DIter : public RArrayOfBasicEnumM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM3DIter(const RArrayOfEnumM3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM3DIter(const RWArrayOfEnumM3DIter<EN> &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfEnumM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfEnumM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfEnumM3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfEnumM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM3DIter &operator = (const RArrayOfEnumM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM3DIter &operator = (const RWArrayOfEnumM3DIter<EN> &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfEnumM3DIter &operator = (const ArrayOfEnumM3D<EN> &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const EnumM3D<EN> operator * () const;              // access for read only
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
    friend class ArrayOfEnumM3D<EN>;

    explicit RArrayOfEnumM3DIter(const RArrayOfBasicEnumM3DIter &);
};

// *****************************************************************************
// ArrayOfEnumM3D class

/** @brief Class for ArrayOf EnumM3D */
template <typename EN>
class ArrayOfEnumM3D : public ArrayOfBasicEnumM3D
{
public:
    // Administration
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM3D(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM3D(int size, const EnumM3D<EN> &val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM3D(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    explicit ArrayOfEnumM3D(ArrayOfEnumM3D &);          // non const copy constructor
    /** See @ref Type_Array_Const */
    ArrayOfEnumM3D(const ArrayOfEnumM3D &);             // copy constructor
    /** See @ref Type_Array_Const */
    ~ArrayOfEnumM3D();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    EnumM3D<EN> &operator [] (int);                     // read or write a location
    /** See @ref Type_Array_Oper */
    const EnumM3D<EN> operator [] (int) const;          // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const EnumM3D<EN> &) const;       // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfEnumM3D &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const EnumM3D<EN> &) const;       // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const ArrayOfEnumM3D &) const;    // logical not equal
    // Assignment operators
    /** See @ref Type_Array_Const */
    ArrayOfEnumM3D &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ArrayOfEnumM3D &operator = (const EnumM3D<EN> &);   // equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumM3D &operator = (ArrayOfEnumM3D &);      // non const equal
    /** See @ref Type_Array_Const */
    ArrayOfEnumM3D &operator = (const ArrayOfEnumM3D &);    // equal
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
    // return any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
    SV_CONFIG GetArrayConfig () const;
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    const ArrayOfEnumM3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfEnumM3D Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const EnumM3D<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumM3DIter<EN> Begin();             // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumM3DIter<EN> Begin() const;        // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfEnumM3DIter<EN> RBegin();            // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfEnumM3DIter<EN> RBegin() const;       // read only version

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const EnumM3D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const ArrayOfEnumM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const EnumM3D<EN> &) const;
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const ArrayOfEnumM3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const EnumM3D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfEnumM3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const EnumM3D<EN> &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfEnumM3D &) const;

    friend class RWArrayOfEnumM3DIter<EN>;
    friend class RArrayOfEnumM3DIter<EN>;
protected:
    explicit ArrayOfEnumM3D(const UTL_NO_ARGS &) : ArrayOfBasicEnumM3D(UTL_NO_ARGS()) {}
    explicit ArrayOfEnumM3D(const ArrayOfBasicEnumM3D &);
};
/** @} */

/** @} end Enum_Arrays */
/** @} end Enum  
@cond NO_DOX */

// *****************************************************************************
// EnumS template implementation


template <typename EN>
inline EnumS<EN>::
EnumS() : BasicEnumS( typeid(EN) )
{
    // Nothing to do
}

template <typename EN>
inline EnumS<EN>::
EnumS(int val) : BasicEnumS( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumS<EN>::
EnumS(EN val) : BasicEnumS( typeid(EN), int(val) )
{
    // Nothing to do
}

template <typename EN>
inline EnumS<EN>::
EnumS(const IntS val) : BasicEnumS( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumS<EN>::
EnumS(const MagicVar &val) : BasicEnumS( val )
{
    // Nothing to do
}

template <typename EN>
inline EnumS<EN>::
EnumS(const EnumS<EN> &val) : BasicEnumS( val )
{
    // Nothing to do
}

template <typename EN>
inline EnumS<EN>::
EnumS(const BasicEnumS & val) : BasicEnumS( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumS<EN>::
~EnumS()
{
    // Nothing to do
}

template <typename EN>
inline const EnumS<EN> EnumS<EN>::
operator << (unsigned int val) const
{
    return EnumS<EN>( BasicEnumS::operator <<( int(val) ) );
}

template <typename EN>
inline const EnumS<EN> EnumS<EN>::
operator >> (unsigned int val) const
{
    return EnumS<EN>( BasicEnumS::operator >>( int(val) ) );
}

template <typename EN>
inline const EnumS<EN> EnumS<EN>::
operator & (EN val) const
{
    return EnumS<EN>( BasicEnumS::operator &( int(val) ) );
}

template <typename EN>
inline const EnumS<EN> EnumS<EN>::
operator & (const EnumS &val) const
{
    return EnumS<EN>( BasicEnumS::operator &( val ) );
}

template <typename EN>
inline const EnumS<EN> EnumS<EN>::
operator | (EN val) const
{
    return EnumS<EN>( BasicEnumS::operator |( int(val) ) );
}

template <typename EN>
inline const EnumS<EN> EnumS<EN>::
operator | (const EnumS &val) const
{
    return EnumS<EN>( BasicEnumS::operator |( val ) );
}

template <typename EN>
inline const EnumS<EN> EnumS<EN>::
operator ^ (EN val) const
{
    return EnumS<EN>( BasicEnumS::operator ^( int(val) ) );
}

template <typename EN>
inline const EnumS<EN> EnumS<EN>::
operator ^ (const EnumS &val) const
{
    return EnumS<EN>( BasicEnumS::operator ^( val ) );
}

template <typename EN>
inline bool EnumS<EN>::
operator == (const MagicVar &val) const
{
    return BasicEnumS::operator ==( val );
}

template <typename EN>
inline bool EnumS<EN>::
operator != (const MagicVar &val) const
{
    return BasicEnumS::operator !=( val );
}

template <typename EN>
inline bool EnumS<EN>::
operator == (EN val) const
{
    return BasicEnumS::operator ==( int(val) );
}

template <typename EN>
inline bool EnumS<EN>::
operator == (const EnumS<EN> &val) const
{
    return BasicEnumS::operator ==( val );
}

template <typename EN>
inline bool EnumS<EN>::
operator != (EN val) const
{
    return BasicEnumS::operator !=( int(val) );
}

template <typename EN>
inline bool EnumS<EN>::
operator != (const EnumS<EN> &val) const
{
    return BasicEnumS::operator !=( val );
}

template <typename EN>
inline bool EnumS<EN>::
operator < (EN val) const
{
    return BasicEnumS::operator <( int(val) );
}

template <typename EN>
inline bool EnumS<EN>::
operator < (const EnumS<EN> &val) const
{
    return BasicEnumS::operator <( val );
}

template <typename EN>
inline bool EnumS<EN>::
operator <= (EN val) const
{
    return BasicEnumS::operator <=( int(val) );
}

template <typename EN>
inline bool EnumS<EN>::
operator <= (const EnumS<EN> &val) const
{
    return BasicEnumS::operator <=( val );
}

template <typename EN>
inline bool EnumS<EN>::
operator > (EN val) const
{
    return BasicEnumS::operator >( int(val) );
}

template <typename EN>
inline bool EnumS<EN>::
operator > (const EnumS<EN> &val) const
{
    return BasicEnumS::operator >( val );
}

template <typename EN>
inline bool EnumS<EN>::
operator >= (EN val) const
{
    return BasicEnumS::operator >=( int(val) );
}

template <typename EN>
inline bool EnumS<EN>::
operator >= (const EnumS<EN> &val) const
{
    return BasicEnumS::operator >=( val );
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator = (const MagicVar &val)
{
    BasicEnumS::operator =( val );
    return *this;
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator = (EN val)
{
    Assign( typeid(EN), int(val) );
    return *this;
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator = (const EnumS<EN> &val)
{
    BasicEnumS::operator =( val );
    return *this;
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator <<= (unsigned int val)
{
    BasicEnumS::operator <<=( val );
    return *this;
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator >>= (unsigned int val)
{
    BasicEnumS::operator >>=( val );
    return *this;
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator &= (EN val)
{
    BasicEnumS::operator &=( int(val) );
    return *this;
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator &= (const EnumS<EN> &val)
{
    BasicEnumS::operator &=( val );
    return *this;
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator |= (EN val)
{
    BasicEnumS::operator |=( int(val) );
    return *this;
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator |= (const EnumS<EN> &val)
{
    BasicEnumS::operator |=( val );
    return *this;
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator ^= (EN val)
{
    BasicEnumS::operator ^=( int(val) );
    return *this;
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator ^= (const EnumS<EN> &val)
{
    BasicEnumS::operator ^=( val );
    return *this;
}

template <typename EN>
inline EnumS<EN>::
operator EN () const
{
    return EN( BasicEnumS::GetIntVal() );
}

template <typename EN>
inline EnumS<EN>::
operator const IntS () const
{
    return BasicEnumS::operator const IntS ();
}

template <typename EN>
inline StringS EnumS<EN>::
GetEnumName() const
{
    return BasicEnumS::GetEnumName();
}

template <typename EN>
inline const EnumS<EN> EnumS<EN>::
operator << (int val) const
{
    return operator <<( (unsigned int) val );
}

template <typename EN>
inline const EnumS<EN> EnumS<EN>::
operator >> (int val) const
{
    return operator >>( (unsigned int) val );
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator <<= (int val)
{
    return operator <<=( (unsigned int) val );
}

template <typename EN>
inline EnumS<EN> &EnumS<EN>::
operator >>= (int val)
{
    return operator >>=( (unsigned int) val );
}

template <typename EN>
inline EN EnumS<EN>::
GetScalarValue() const
{
    return EN( BasicEnumS::GetScalarValue() );
}

// *****************************************************************************
// EnumM template implementation


template <typename EN>
inline EnumM<EN>::
EnumM() : BasicEnumM( typeid(EN) )
{
    // Nothing to do
}

template <typename EN>
inline EnumM<EN>::
EnumM(EN val) : BasicEnumM( typeid(EN), int(val) )
{
    // Nothing to do
}

template <typename EN>
inline EnumM<EN>::
EnumM(const IntM val) : BasicEnumM( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumM<EN>::
EnumM(const EnumS<EN> &val) : BasicEnumM( typeid(EN), *( static_cast<const BasicEnumS*>(&val) ) )
{
    // Nothing to do
}

template <typename EN>
inline EnumM<EN>::
EnumM(const MagicVar &val) : BasicEnumM( val )
{
    // Nothing to do
}

template <typename EN>
inline EnumM<EN>::
EnumM(const EnumM &val) : BasicEnumM( val )
{
    // Nothing to do
}

template <typename EN>
inline EnumM<EN>::
~EnumM()
{
    // Nothing to do
}

template <typename EN>
inline EnumM<EN>::
EnumM(const BasicEnumM & val) : BasicEnumM( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumSRef<EN> EnumM<EN>::
operator [] (SITE site)
{
    return BasicEnumM::operator[](site);
}

template <typename EN>
inline const EnumS<EN> EnumM<EN>::
operator [] (SITE site) const
{
    return BasicEnumM::operator[](site);
}

template <typename EN>
inline const EnumM<EN> EnumM<EN>::
operator << (unsigned int val) const
{
    return EnumM<EN>( BasicEnumM::operator <<( int(val) ) );
}

template <typename EN>
inline const EnumM<EN> EnumM<EN>::
operator >> (unsigned int val) const
{
    return EnumM<EN>( BasicEnumM::operator >>( int(val) ) );
}

template <typename EN>
inline const EnumM<EN> EnumM<EN>::
operator & (EN val) const
{
    return EnumM<EN>( BasicEnumM::operator &( int(val) ) );
}

template <typename EN>
inline const EnumM<EN> EnumM<EN>::
operator & (const EnumS<EN> &val) const
{
    return EnumM<EN>( BasicEnumM::operator &( *( static_cast<const BasicEnumS*>(&val) ) ) );
}

template <typename EN>
inline const EnumM<EN> EnumM<EN>::
operator & (const EnumM<EN> &val) const
{
    return EnumM<EN>( BasicEnumM::operator &( val ) );
}

template <typename EN>
inline const EnumM<EN> EnumM<EN>::
operator | (EN val) const
{
    return EnumM<EN>( BasicEnumM::operator |( int(val) ) );
}

template <typename EN>
inline const EnumM<EN> EnumM<EN>::
operator | (const EnumS<EN> &val) const
{
    return EnumM<EN>( BasicEnumM::operator |( *( static_cast<const BasicEnumS*>(&val) ) ) );
}

template <typename EN>
inline const EnumM<EN> EnumM<EN>::
operator | (const EnumM<EN> &val) const
{
    return EnumM<EN>( BasicEnumM::operator |( val ) );
}

template <typename EN>
inline const EnumM<EN> EnumM<EN>::
operator ^ (EN val) const
{
    return EnumM<EN>( BasicEnumM::operator ^( int(val) ) );
}

template <typename EN>
inline const EnumM<EN> EnumM<EN>::
operator ^ (const EnumS<EN> &val) const
{
    return EnumM<EN>( BasicEnumM::operator ^( *( static_cast<const BasicEnumS*>(&val) ) ) );
}

template <typename EN>
inline const EnumM<EN> EnumM<EN>::
operator ^ (const EnumM<EN> &val) const
{
    return EnumM<EN>( BasicEnumM::operator ^( val ) );
}

template <typename EN>
inline bool EnumM<EN>::
operator == (const MagicVar &val) const
{
    return BasicEnumM::operator ==( val );
}

template <typename EN>
inline bool EnumM<EN>::
operator != (const MagicVar &val) const
{
    return BasicEnumM::operator !=( val );
}

template <typename EN>
inline bool EnumM<EN>::
operator == (EN val) const
{
    return BasicEnumM::operator ==( int(val) );
}

template <typename EN>
inline bool EnumM<EN>::
operator == (const EnumS<EN> &val) const
{
    return BasicEnumM::operator ==( *( static_cast<const BasicEnumS*>(&val) ) );
}

template <typename EN>
inline bool EnumM<EN>::
operator == (const EnumM<EN> &val) const
{
    return BasicEnumM::operator ==( val );
}

template <typename EN>
inline bool EnumM<EN>::
operator != (EN val) const
{
    return BasicEnumM::operator !=( int(val) );
}

template <typename EN>
inline bool EnumM<EN>::
operator != (const EnumS<EN> &val) const
{
    return BasicEnumM::operator !=( *( static_cast<const BasicEnumS*>(&val) ) );
}

template <typename EN>
inline bool EnumM<EN>::
operator != (const EnumM<EN> &val) const
{
    return BasicEnumM::operator !=( val );
}

template <typename EN>
inline bool EnumM<EN>::
operator < (EN val) const
{
    return BasicEnumM::operator <( int(val) );
}

template <typename EN>
inline bool EnumM<EN>::
operator < (const EnumS<EN> &val) const
{
    return BasicEnumM::operator <( *( static_cast<const BasicEnumS*>(&val) ) );
}

template <typename EN>
inline bool EnumM<EN>::
operator < (const EnumM<EN> &val) const
{
    return BasicEnumM::operator <( val );
}

template <typename EN>
inline bool EnumM<EN>::
operator <= (EN val) const
{
    return BasicEnumM::operator <=( int(val) );
}

template <typename EN>
inline bool EnumM<EN>::
operator <= (const EnumS<EN> &val) const
{
    return BasicEnumM::operator <=( *( static_cast<const BasicEnumS*>(&val) ) );
}

template <typename EN>
inline bool EnumM<EN>::
operator <= (const EnumM<EN> &val) const
{
    return BasicEnumM::operator <=( val );
}

template <typename EN>
inline bool EnumM<EN>::
operator > (EN val) const
{
    return BasicEnumM::operator >( int(val) );
}

template <typename EN>
inline bool EnumM<EN>::
operator > (const EnumS<EN> &val) const
{
    return BasicEnumM::operator >( *( static_cast<const BasicEnumS*>(&val) ) );
}

template <typename EN>
inline bool EnumM<EN>::
operator > (const EnumM<EN> &val) const
{
    return BasicEnumM::operator >( val );
}

template <typename EN>
inline bool EnumM<EN>::
operator >= (EN val) const
{
    return BasicEnumM::operator >=( int(val) );
}

template <typename EN>
inline bool EnumM<EN>::
operator >= (const EnumS<EN> &val) const
{
    return BasicEnumM::operator >=( *( static_cast<const BasicEnumS*>(&val) ) );
}

template <typename EN>
inline bool EnumM<EN>::
operator >= (const EnumM<EN> &val) const
{
    return BasicEnumM::operator >=( val );
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator = (const MagicVar &val)
{
    BasicEnumM::operator =( val );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator = (EN val)
{
    Assign( typeid(EN), int(val) );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator = (const EnumS<EN> &val)
{
    BasicEnumM::operator =( *( static_cast<const BasicEnumS*>(&val) ) );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator = (const EnumM &val)
{
    BasicEnumM::operator =( val );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator <<= (unsigned int val)
{
    BasicEnumM::operator <<=( val );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator >>= (unsigned int val)
{
    BasicEnumM::operator >>=( val );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator &= (EN val)
{
    BasicEnumM::operator &=( int(val) );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator &= (const EnumS<EN> &val)
{
    BasicEnumM::operator &=( *( static_cast<const BasicEnumS*>(&val) ) );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator &= (const EnumM<EN> &val)
{
    BasicEnumM::operator &=( val );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator |= (EN val)
{
    BasicEnumM::operator |=( int(val) );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator |= (const EnumS<EN> &val)
{
    BasicEnumM::operator |=( *( static_cast<const BasicEnumS*>(&val) ) );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator |= (const EnumM<EN> &val)
{
    BasicEnumM::operator |=( val );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator ^= (EN val)
{
    BasicEnumM::operator ^=( int(val) );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator ^= (const EnumS<EN> &val)
{
    BasicEnumM::operator ^=( *( static_cast<const BasicEnumS*>(&val) ) );
    return *this;
}

template <typename EN>
inline EnumM<EN> &EnumM<EN>::
operator ^= (const EnumM<EN> &val)
{
    BasicEnumM::operator ^=( val );
    return *this;
}

template <typename EN>
inline EnumM<EN>::
operator const IntM () const
{
    return BasicEnumM::operator const IntM ();
}

template <typename EN>
inline bool EnumM<EN>::
AnyEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM::AnyEqual(ot);     
}

template <typename EN>
inline bool EnumM<EN>::
AllNotEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM::AllNotEqual(ot);  
}

template <typename EN>
inline bool EnumM<EN>::
AnyLess(const EnumM<EN> &ot) const
{
    return BasicEnumM::AnyLess(ot);      
}

template <typename EN>
inline bool EnumM<EN>::
AnyLessOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool  EnumM<EN>::
AnyGreater(const EnumM<EN> &ot) const
{
    return BasicEnumM::AnyGreater(ot);   
}

template <typename EN>
inline bool EnumM<EN>::
AnyGreaterOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline const BoolM EnumM<EN>::
Equal(const EnumM<EN> &ot) const
{
    return BasicEnumM::Equal(ot);        
}

template <typename EN>
inline const BoolM EnumM<EN>::
NotEqual(const EnumM &ot) const
{
    return BasicEnumM::NotEqual(ot);     
}

template <typename EN>
inline const BoolM EnumM<EN>::
Less(const EnumM<EN> &ot) const
{
    return BasicEnumM::Less(ot);         
}

template <typename EN>
inline const BoolM EnumM<EN>::
LessOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM::LessOrEqual(ot);  
}

template <typename EN>
inline const BoolM EnumM<EN>::
Greater(const EnumM<EN> &ot) const
{
    return BasicEnumM::Greater(ot);      
}

template <typename EN>
inline const BoolM EnumM<EN>::
GreaterOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM::GreaterOrEqual(ot);
}

template <typename EN>
inline void EnumM<EN>::
LoadedSitesAssign(const EnumM<EN> &ot)
{
    BasicEnumM::LoadedSitesAssign(ot);              
}

template <typename EN>
inline StringS EnumM<EN>::
GetEnumName() const
{
    return BasicEnumM::GetEnumName();
}

template <typename EN>
inline EN EnumM<EN>::
GetScalarValue() const
{
    return EN( BasicEnumM::GetScalarValue() );
}

// *****************************************************************************
// RWEnumS1DIter template implementation

template <typename EN>
inline RWEnumS1DIter<EN>::
RWEnumS1DIter() : RWBasicEnumS1DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS1DIter<EN>::
RWEnumS1DIter(const RWEnumS1DIter<EN> &ot) : RWBasicEnumS1DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS1DIter<EN>::
RWEnumS1DIter(const RWBasicEnumS1DIter &ot) : RWBasicEnumS1DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS1DIter<EN>::
~RWEnumS1DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS1DIter<EN> &RWEnumS1DIter<EN>::
operator ++ ()
{
    RWBasicEnumS1DIter::operator ++();
    return *this;
}

template <typename EN>
inline RWEnumS1DIter<EN> &RWEnumS1DIter<EN>::
operator += (int v1)
{
    RWBasicEnumS1DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWEnumS1DIter<EN> &RWEnumS1DIter<EN>::
operator -- ()
{
    RWBasicEnumS1DIter::operator --();
    return *this;
}

template <typename EN>
inline RWEnumS1DIter<EN> &RWEnumS1DIter<EN>::
operator -= (int v1)
{
    RWBasicEnumS1DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWEnumS1DIter<EN>::
operator == (const RWEnumS1DIter &ot) const
{
    return RWBasicEnumS1DIter::operator ==(ot);
}

template <typename EN>
inline bool RWEnumS1DIter<EN>::
operator != (const RWEnumS1DIter & ot) const
{
    return RWBasicEnumS1DIter::operator!=(ot);
}


template <typename EN>
inline RWEnumS1DIter<EN> &RWEnumS1DIter<EN>::
operator = (const RWEnumS1DIter<EN> &ot)
{
    RWBasicEnumS1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWEnumS1DIter<EN> &RWEnumS1DIter<EN>::
operator = (EnumS1D<EN> &s1d)
{
    RWBasicEnumS1DIter::operator =(s1d);
    return *this;
}

template <typename EN>
inline EN &RWEnumS1DIter<EN>::
operator * ()
{
    return *reinterpret_cast<EN*>( &( RWBasicEnumS1DIter::operator *() ) );
}

template <typename EN>
inline EN RWEnumS1DIter<EN>::
operator * () const
{
    return static_cast<EN>( RWBasicEnumS1DIter::operator *() );
}

template <typename EN>
inline void RWEnumS1DIter<EN>::
Begin()
{
    RWBasicEnumS1DIter::Begin();
}

template <typename EN>
inline void RWEnumS1DIter<EN>::
RBegin()
{
    RWBasicEnumS1DIter::RBegin();
}

template <typename EN>
inline bool RWEnumS1DIter<EN>::
End() const
{
    return RWBasicEnumS1DIter::End();
}

template <typename EN>
inline bool RWEnumS1DIter<EN>::
REnd() const
{
    return RWBasicEnumS1DIter::REnd();
}

// *****************************************************************************
// REnumS1DIter template implementation

template <typename EN>
inline REnumS1DIter<EN>::
REnumS1DIter() : RBasicEnumS1DIter()
{
    // Nothing to do
}

template <typename EN>
inline REnumS1DIter<EN>::
REnumS1DIter(const REnumS1DIter<EN> &ot) : RBasicEnumS1DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline REnumS1DIter<EN>::
REnumS1DIter(const RWEnumS1DIter<EN> &ot) : RBasicEnumS1DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline REnumS1DIter<EN>::
REnumS1DIter(const RBasicEnumS1DIter &ot) : RBasicEnumS1DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline REnumS1DIter<EN>::
~REnumS1DIter()
{
    // Nothing to do
}

template <typename EN>
inline REnumS1DIter<EN> &REnumS1DIter<EN>::
operator ++ ()
{
    RBasicEnumS1DIter::operator ++();
    return *this;
}

template <typename EN>
inline REnumS1DIter<EN> &REnumS1DIter<EN>::
operator += (int v1)
{
    RBasicEnumS1DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline REnumS1DIter<EN> &REnumS1DIter<EN>::
operator -- ()
{
    RBasicEnumS1DIter::operator --();
    return *this;
}

template <typename EN>
inline REnumS1DIter<EN> &REnumS1DIter<EN>::
operator -= (int v1)
{
    RBasicEnumS1DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool REnumS1DIter<EN>::
operator == (const REnumS1DIter<EN> &ot) const
{
    return RBasicEnumS1DIter::operator ==(ot);
}

template <typename EN>
inline bool REnumS1DIter<EN>::
operator != (const REnumS1DIter<EN> & ot) const
{
    return RBasicEnumS1DIter::operator!=(ot);
}

template <typename EN>
inline REnumS1DIter<EN> &REnumS1DIter<EN>::
operator = (const REnumS1DIter<EN> &ot)
{
    RBasicEnumS1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline REnumS1DIter<EN> &REnumS1DIter<EN>::
operator = (const RWEnumS1DIter<EN> &ot)
{
    RBasicEnumS1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline REnumS1DIter<EN> &REnumS1DIter<EN>::
operator = (const EnumS1D<EN> &s1d)
{
    RBasicEnumS1DIter::operator =(s1d);
    return *this;
}

template <typename EN>
inline EN REnumS1DIter<EN>::
operator * () const
{
    return static_cast<EN>( RBasicEnumS1DIter::operator *() );
}

template <typename EN>
inline void REnumS1DIter<EN>::
Begin()
{
    RBasicEnumS1DIter::Begin();
}

template <typename EN>
inline void REnumS1DIter<EN>::
RBegin()
{
    RBasicEnumS1DIter::RBegin();
}

template <typename EN>
inline bool REnumS1DIter<EN>::
End() const
{
    return RBasicEnumS1DIter::End();
}

template <typename EN>
inline bool REnumS1DIter<EN>::
REnd() const
{
    return RBasicEnumS1DIter::REnd();
}

// *****************************************************************************
// EnumS1D template implementation


template <typename EN>
inline EnumS1D<EN>::
EnumS1D() : BasicEnumS1D( typeid(EN) )
{
    // Nothing to do
}

template <typename EN>
inline EnumS1D<EN>::
EnumS1D(int size) : BasicEnumS1D( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline EnumS1D<EN>::
EnumS1D(int size, EN val) : BasicEnumS1D( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline EnumS1D<EN>::
EnumS1D(const MagicVar &mv) : BasicEnumS1D( mv )
{
    // Nothing to do
}

template <typename EN>
inline EnumS1D<EN>::
EnumS1D(const EnumS1D<EN> &ot) : BasicEnumS1D( ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumS1D<EN>::
EnumS1D(const BasicEnumS1D &val) : BasicEnumS1D( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumS1D<EN>::
~EnumS1D()
{
    // Nothing to do
}

template <typename EN>
inline EN &EnumS1D<EN>::
operator [] (int off)
{
    return *(reinterpret_cast<EN*>( &BasicEnumS1D::operator [](off) ) );
}

template <typename EN>
inline const EN EnumS1D<EN>::
operator [] (int off) const
{
    return static_cast<EN>( BasicEnumS1D::operator [](off) );
}

template <typename EN>
inline const EnumS1D<EN> EnumS1D<EN>::
operator | (EN v1) const
{
    return EnumS1D<EN>( BasicEnumS1D::operator |(v1) );
}

template <typename EN>
inline const EnumS1D<EN> EnumS1D<EN>::
operator | (const EnumS1D<EN> &ot) const
{
    return EnumS1D<EN>( BasicEnumS1D::operator |(ot) );
}

template <typename EN>
inline const EnumS1D<EN> EnumS1D<EN>::
operator & (EN v1) const
{
    return EnumS1D<EN>( BasicEnumS1D::operator &(v1) );
}

template <typename EN>
inline const EnumS1D<EN> EnumS1D<EN>::
operator & (const EnumS1D<EN> &ot) const
{
    return EnumS1D<EN>( BasicEnumS1D::operator &(ot) );
}

template <typename EN>
inline const EnumS1D<EN> EnumS1D<EN>::
operator ^ (EN v1) const
{
    return EnumS1D<EN>( BasicEnumS1D::operator ^(v1) );
}

template <typename EN>
inline const EnumS1D<EN> EnumS1D<EN>::
operator ^ (const EnumS1D<EN> &ot) const
{
    return EnumS1D<EN>( BasicEnumS1D::operator ^(ot) );
}

template <typename EN>
inline const EnumS1D<EN> EnumS1D<EN>::
operator << (unsigned int v1) const
{
    return EnumS1D<EN>( BasicEnumS1D::operator <<(v1) );
}

template <typename EN>
inline const EnumS1D<EN> EnumS1D<EN>::
operator >> (unsigned int v1) const
{
    return EnumS1D<EN>( BasicEnumS1D::operator >>(v1) );
}

template <typename EN>
inline bool EnumS1D<EN>::
operator == (const MagicVar &v1) const
{
    return BasicEnumS1D::operator ==(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator != (const MagicVar &v1) const
{
    return BasicEnumS1D::operator !=(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator == (EN v1) const
{
    return BasicEnumS1D::operator ==(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator == (const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::operator ==(ot);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator != (EN v1) const
{
    return BasicEnumS1D::operator !=(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator != (const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::operator !=(ot);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator < (EN v1) const
{
    return BasicEnumS1D::operator <(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator < (const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::operator <(ot);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator <= (EN v1) const
{
    return BasicEnumS1D::operator <=(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator <= (const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::operator <=(ot);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator > (EN v1) const
{
    return BasicEnumS1D::operator >(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator > (const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::operator >(ot);
}
template <typename EN>
inline bool EnumS1D<EN>::
operator >= (EN v1) const
{
    return BasicEnumS1D::operator >=(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
operator >= (const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::operator >=(ot);
}

template <typename EN>
inline EnumS1D<EN> &EnumS1D<EN>::
operator = (const MagicVar &ot)
{
    BasicEnumS1D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> &EnumS1D<EN>::
operator = (EN v1)
{
    BasicEnumS1D::operator =(v1);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> &EnumS1D<EN>::
operator = (const EnumS1D<EN> &ot)
{
    BasicEnumS1D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> &EnumS1D<EN>::
operator |= (EN v1)
{
    BasicEnumS1D::operator |=(v1);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> &EnumS1D<EN>::
operator |= (const EnumS1D<EN> &ot)
{
    BasicEnumS1D::operator |=(ot);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> &EnumS1D<EN>::
operator &= (EN v1)
{
    BasicEnumS1D::operator &=(v1);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> &EnumS1D<EN>::
operator &= (const EnumS1D<EN> &ot)
{
    BasicEnumS1D::operator &=(ot);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> &EnumS1D<EN>::
operator ^= (EN v1)
{
    BasicEnumS1D::operator ^=(v1);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> &EnumS1D<EN>::
operator ^= (const EnumS1D<EN> &ot)
{
    BasicEnumS1D::operator ^=(ot);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> &EnumS1D<EN>::
operator <<= (unsigned int v1)
{
    BasicEnumS1D::operator <<=(v1);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> &EnumS1D<EN>::
operator >>= (unsigned int v1)
{
    BasicEnumS1D::operator >>=(v1);
    return *this;
}

template <typename EN>
inline EnumS1D<EN>::
operator const IntS1D () const
{
    return BasicEnumS1D::operator const IntS1D ();
}

template <typename EN>
inline StringS EnumS1D<EN>::
GetEnumName() const
{
    return BasicEnumS1D::GetEnumName();
}

template <typename EN>
inline EnumS1D<EN> EnumS1D<EN>::
Slice(int start, int end) const
{
    return BasicEnumS1D::Slice(start, end);
}

template <typename EN>
inline EnumS1DRef<EN> EnumS1D<EN>::
Slice(int start, int end)
{
    BasicEnumS1DRef retVal(BasicEnumS1D::Slice(start, end));
    return retVal;
}

template <typename EN>
inline int EnumS1D<EN>::
GetSize(int dim) const
{
    return BasicEnumS1D::GetSize(dim);
}

template <typename EN>
inline void EnumS1D<EN>::
Resize(int size, SV_CONTENT content)
{
    BasicEnumS1D::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void EnumS1D<EN>::
Resize(int size, int val, SV_CONTENT content)
{
    BasicEnumS1D::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline const RWEnumS1DIter<EN> EnumS1D<EN>::
Begin()
{
    return RWEnumS1DIter<EN>( BasicEnumS1D::Begin() );
}

template <typename EN>
inline const REnumS1DIter<EN> EnumS1D<EN>::
Begin() const
{
    return REnumS1DIter<EN>( BasicEnumS1D::Begin() );
}

template <typename EN>
inline const RWEnumS1DIter<EN> EnumS1D<EN>::
RBegin()
{
    return RWEnumS1DIter<EN>( BasicEnumS1D::RBegin() );
}

template <typename EN>
inline const REnumS1DIter<EN> EnumS1D<EN>::
RBegin() const
{
    return REnumS1DIter<EN>( BasicEnumS1D::RBegin() );
}

template <typename EN>
inline bool EnumS1D<EN>::
AnyEqual(EN v1) const
{
    return BasicEnumS1D::AnyEqual(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
AnyEqual(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::AnyEqual(ot);
}

template <typename EN>
inline bool EnumS1D<EN>::
AllNotEqual(EN v1) const
{
    return BasicEnumS1D::AllNotEqual(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
AllNotEqual(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumS1D<EN>::
AnyLess(EN v1) const
{
    return BasicEnumS1D::AnyLess(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
AnyLess(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::AnyLess(ot);
}

template <typename EN>
inline bool EnumS1D<EN>::
AnyLessOrEqual(EN v1) const
{
    return BasicEnumS1D::AnyLessOrEqual(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
AnyLessOrEqual(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumS1D<EN>::
AnyGreater(EN v1) const
{
    return BasicEnumS1D::AnyGreater(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
AnyGreater(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::AnyGreater(ot);
}

template <typename EN>
inline bool EnumS1D<EN>::
AnyGreaterOrEqual(EN v1) const
{
    return BasicEnumS1D::AnyGreaterOrEqual(v1);
}

template <typename EN>
inline bool EnumS1D<EN>::
AnyGreaterOrEqual(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
Equal(EN v1) const
{
    return BasicEnumS1D::Equal(v1);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
Equal(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::Equal(ot);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
NotEqual(EN v1) const
{
    return BasicEnumS1D::NotEqual(v1);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
NotEqual(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::NotEqual(ot);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
Less(EN v1) const
{
    return BasicEnumS1D::Less(v1);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
Less(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::Less(ot);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
LessOrEqual(EN v1) const
{
    return BasicEnumS1D::LessOrEqual(v1);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
LessOrEqual(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::LessOrEqual(ot);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
Greater(EN v1) const
{
    return BasicEnumS1D::Greater(v1);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
Greater(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::Greater(ot);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
GreaterOrEqual(EN v1) const
{
    return BasicEnumS1D::GreaterOrEqual(v1);
}

template <typename EN>
inline const BoolS1D EnumS1D<EN>::
GreaterOrEqual(const EnumS1D<EN> &ot) const
{
    return BasicEnumS1D::GreaterOrEqual(ot);
}

template <typename EN>
inline EN EnumS1D<EN>::
GetScalarValue() const
{
    return EN( BasicEnumS1D::GetScalarValue() );
}

// *****************************************************************************
// EnumM1D template implementation


template <typename EN>
inline EnumM1D<EN>::
EnumM1D() : BasicEnumM1D( typeid(EN) )
{
    // Nothing to do
}

template <typename EN>
inline EnumM1D<EN>::
EnumM1D(int size) : BasicEnumM1D( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline EnumM1D<EN>::
EnumM1D(int size, EN val) : BasicEnumM1D( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline EnumM1D<EN>::
EnumM1D(const MagicVar &mv) : BasicEnumM1D( mv )
{
    // Nothing to do
}

template <typename EN>
inline EnumM1D<EN>::
EnumM1D(int size, const EnumM<EN> &ot) : BasicEnumM1D( typeid(EN), size, ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumM1D<EN>::
EnumM1D(const EnumS1D<EN> &ot) : BasicEnumM1D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumM1D<EN>::
EnumM1D(const EnumM1D<EN> &ot) : BasicEnumM1D( ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumM1D<EN>::
EnumM1D(const BasicEnumM1D &val) : BasicEnumM1D( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumM1D<EN>::
~EnumM1D()
{
    // Nothing to do
}

template <typename EN>
inline const EnumM<EN> EnumM1D<EN>::
operator [] (int off) const
{
    return BasicEnumM1D::operator [](off);
}

template <typename EN>
inline EnumS1DRef<EN> EnumM1D<EN>::
operator [] (SITE site)
{
    BasicEnumS1DRef retVal(BasicEnumM1D::operator [](site));
    return retVal;
}

template <typename EN>
inline const EnumS1D<EN> EnumM1D<EN>::
operator [] (SITE site) const
{
    return BasicEnumM1D::operator [](site);
}

template <typename EN>
inline const EnumM1D<EN> EnumM1D<EN>::
operator | (EN v1) const
{
    return EnumM1D<EN>( BasicEnumM1D::operator |(v1) );
}

template <typename EN>
inline const EnumM1D<EN> EnumM1D<EN>::
operator | (const EnumM<EN> &ot) const
{
    return EnumM1D<EN>( BasicEnumM1D::operator |(ot) );
}

template <typename EN>
inline const EnumM1D<EN> EnumM1D<EN>::
operator | (const EnumM1D<EN> &ot) const
{
    return EnumM1D<EN>( BasicEnumM1D::operator |(ot) );
}

template <typename EN>
inline const EnumM1D<EN> EnumM1D<EN>::
operator & (EN v1) const
{
    return EnumM1D<EN>( BasicEnumM1D::operator &(v1) );
}

template <typename EN>
inline const EnumM1D<EN> EnumM1D<EN>::
operator & (const EnumM<EN> &ot) const
{
    return EnumM1D<EN>( BasicEnumM1D::operator &(ot) );
}

template <typename EN>
inline const EnumM1D<EN> EnumM1D<EN>::
operator & (const EnumM1D<EN> &ot) const
{
    return EnumM1D<EN>( BasicEnumM1D::operator &(ot) );
}

template <typename EN>
inline const EnumM1D<EN> EnumM1D<EN>::
operator ^ (EN v1) const
{
    return EnumM1D<EN>( BasicEnumM1D::operator ^(v1) );
}

template <typename EN>
inline const EnumM1D<EN> EnumM1D<EN>::
operator ^ (const EnumM<EN> &ot) const
{
    return EnumM1D<EN>( BasicEnumM1D::operator ^(ot) );
}

template <typename EN>
inline const EnumM1D<EN> EnumM1D<EN>::
operator ^ (const EnumM1D<EN> &ot) const
{
    return EnumM1D<EN>( BasicEnumM1D::operator ^(ot) );
}

template <typename EN>
inline const EnumM1D<EN> EnumM1D<EN>::
operator << (unsigned int v1) const
{
    return EnumM1D<EN>( BasicEnumM1D::operator <<(v1) );
}

template <typename EN>
inline const EnumM1D<EN> EnumM1D<EN>::
operator >> (unsigned int v1) const
{
    return EnumM1D<EN>( BasicEnumM1D::operator >>(v1) );
}

template <typename EN>
inline bool EnumM1D<EN>::
operator == (const MagicVar &v1) const
{
    return BasicEnumM1D::operator ==(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator != (const MagicVar &v1) const
{
    return BasicEnumM1D::operator !=(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator == (EN v1) const
{
    return BasicEnumM1D::operator ==(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator == (const EnumM<EN> &ot) const
{
    return BasicEnumM1D::operator ==(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator == (const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::operator ==(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator != (EN v1) const
{
    return BasicEnumM1D::operator !=(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator != (const EnumM<EN> &ot) const
{
    return BasicEnumM1D::operator !=(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator != (const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::operator !=(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator < (EN v1) const
{
    return BasicEnumM1D::operator <(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator < (const EnumM<EN> &ot) const
{
    return BasicEnumM1D::operator <(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator < (const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::operator <(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator <= (EN v1) const
{
    return BasicEnumM1D::operator <=(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator <= (const EnumM<EN> &ot) const
{
    return BasicEnumM1D::operator <=(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator <= (const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::operator <=(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator > (EN v1) const
{
    return BasicEnumM1D::operator >(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator > (const EnumM<EN> &ot) const
{
    return BasicEnumM1D::operator >(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator > (const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::operator >(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator >= (EN v1) const
{
    return BasicEnumM1D::operator >=(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator >= (const EnumM<EN> &ot) const
{
    return BasicEnumM1D::operator >=(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
operator >= (const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::operator >=(ot);
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator = (const MagicVar &ot)
{
    BasicEnumM1D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator = (const EnumM<EN> &ot)
{
    BasicEnumM1D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator = (EN v1)
{
    BasicEnumM1D::operator =(v1);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator = (const EnumM1D<EN> &ot)
{
    BasicEnumM1D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator |= (EN v1)
{
    BasicEnumM1D::operator |=(v1);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator |= (const EnumM<EN> &ot)
{
    BasicEnumM1D::operator |=(ot);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator |= (const EnumM1D<EN> &ot)
{
    BasicEnumM1D::operator |=(ot);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator &= (EN v1)
{
    BasicEnumM1D::operator &=(v1);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator &= (const EnumM<EN> &ot)
{
    BasicEnumM1D::operator &=(ot);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator &= (const EnumM1D<EN> &ot)
{
    BasicEnumM1D::operator &=(ot);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator ^= (EN v1)
{
    BasicEnumM1D::operator ^=(v1);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator ^= (const EnumM<EN> &ot)
{
    BasicEnumM1D::operator ^=(ot);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator ^= (const EnumM1D<EN> &ot)
{
    BasicEnumM1D::operator ^=(ot);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator <<= (unsigned int v1)
{
    BasicEnumM1D::operator <<=(v1);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> &EnumM1D<EN>::
operator >>= (unsigned int v1)
{
    BasicEnumM1D::operator >>=(v1);
    return *this;
}

template <typename EN>
inline EnumM1D<EN>::
operator const IntM1D () const
{
    return BasicEnumM1D::operator const IntM1D ();
}

template <typename EN>
inline StringS EnumM1D<EN>::
GetEnumName() const
{
    return BasicEnumM1D::GetEnumName();
}

template <typename EN>
inline EnumM1D<EN> EnumM1D<EN>::
Slice(int start, int end) const
{
    return BasicEnumM1D::Slice(start, end);
}

template <typename EN>
inline EnumM1DRef<EN> EnumM1D<EN>::
Slice(int start, int end)
{
    BasicEnumM1DRef retVal(BasicEnumM1D::Slice(start, end));
    return retVal;
}

template <typename EN>
inline EnumM1D<EN> EnumM1D<EN>::
Slice(const IntM & start, const IntM & end) const
{
    return BasicEnumM1D::Slice(start, end);
}

template <typename EN>
inline EnumM1DRef<EN> EnumM1D<EN>::
Slice(const IntM & start, const IntM & end)
{
    BasicEnumM1DRef retVal(BasicEnumM1D::Slice(start, end));
    return retVal;
}

template <typename EN>
inline int EnumM1D<EN>::
GetSize(int dim) const
{
    return BasicEnumM1D::GetSize(dim);
}

template <typename EN>
inline void EnumM1D<EN>::
Resize(int size, SV_CONTENT content)
{
    BasicEnumM1D::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void EnumM1D<EN>::
Resize(int size, int val, SV_CONTENT content)
{
    BasicEnumM1D::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline void EnumM1D<EN>::
Resize(int size, const EnumM<EN> &ot, SV_CONTENT content)
{
    BasicEnumM1D::Resize(typeid(EN), size, ot, content);
}

template <typename EN>
inline void EnumM1D<EN>::
SetValue(int index, const EnumM<EN> &val)
{
    BasicEnumM1D::SetValue(index, val);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyEqual(EN v1) const
{
    return BasicEnumM1D::AnyEqual(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::AnyEqual(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyEqual(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::AnyEqual(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
AllNotEqual(EN v1) const
{
    return BasicEnumM1D::AllNotEqual(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
AllNotEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
AllNotEqual(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyLess(EN v1) const
{
    return BasicEnumM1D::AnyLess(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyLess(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::AnyLess(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyLess(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::AnyLess(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyLessOrEqual(EN v1) const
{
    return BasicEnumM1D::AnyLessOrEqual(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyLessOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyLessOrEqual(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyGreater(EN v1) const
{
    return BasicEnumM1D::AnyGreater(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyGreater(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::AnyGreater(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyGreater(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::AnyGreater(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyGreaterOrEqual(EN v1) const
{
    return BasicEnumM1D::AnyGreaterOrEqual(v1);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyGreaterOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline bool EnumM1D<EN>::
AnyGreaterOrEqual(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
Equal(EN v1) const
{
    return BasicEnumM1D::Equal(v1);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
Equal(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::Equal(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
Equal(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::Equal(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
NotEqual(EN v1) const
{
    return BasicEnumM1D::NotEqual(v1);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
NotEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::NotEqual(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
NotEqual(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::NotEqual(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
Less(EN v1) const
{
    return BasicEnumM1D::Less(v1);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
Less(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::Less(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
Less(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::Less(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
LessOrEqual(EN v1) const
{
    return BasicEnumM1D::LessOrEqual(v1);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
LessOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::LessOrEqual(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
LessOrEqual(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::LessOrEqual(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
Greater(EN v1) const
{
    return BasicEnumM1D::Greater(v1);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
Greater(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::Greater(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
Greater(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::Greater(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
GreaterOrEqual(EN v1) const
{
    return BasicEnumM1D::GreaterOrEqual(v1);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
GreaterOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM1D::GreaterOrEqual(ot);
}

template <typename EN>
inline const BoolM1D EnumM1D<EN>::
GreaterOrEqual(const EnumM1D<EN> &ot) const
{
    return BasicEnumM1D::GreaterOrEqual(ot);
}

template <typename EN>
inline void EnumM1D<EN>::
LoadedSitesAssign(const EnumM1D<EN> &ot)
{
    BasicEnumM1D::LoadedSitesAssign(ot);              
}

template <typename EN>
inline EN EnumM1D<EN>::
GetScalarValue() const
{
    return EN( BasicEnumM1D::GetScalarValue() );
}

// *****************************************************************************
// RWEnumS2DIter template implementation

template <typename EN>
inline RWEnumS2DIter<EN>::
RWEnumS2DIter() : RWBasicEnumS2DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS2DIter<EN>::
RWEnumS2DIter(const RWEnumS2DIter<EN> &ot) : RWBasicEnumS2DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS2DIter<EN>::
RWEnumS2DIter(const RWBasicEnumS2DIter &ot) : RWBasicEnumS2DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS2DIter<EN>::
~RWEnumS2DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS2DIter<EN> &RWEnumS2DIter<EN>::
operator ++ ()
{
    RWBasicEnumS2DIter::operator ++();
    return *this;
}

template <typename EN>
inline RWEnumS2DIter<EN> &RWEnumS2DIter<EN>::
operator += (int v1)
{
    RWBasicEnumS2DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWEnumS2DIter<EN> &RWEnumS2DIter<EN>::
operator -- ()
{
    RWBasicEnumS2DIter::operator --();
    return *this;
}

template <typename EN>
inline RWEnumS2DIter<EN> &RWEnumS2DIter<EN>::
operator -= (int v1)
{
    RWBasicEnumS2DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWEnumS2DIter<EN>::
operator == (const RWEnumS2DIter &ot) const
{
    return RWBasicEnumS2DIter::operator ==(ot);
}

template <typename EN>
inline bool RWEnumS2DIter<EN>::
operator != (const RWEnumS2DIter & ot) const
{
    return RWBasicEnumS2DIter::operator!=(ot);
}


template <typename EN>
inline RWEnumS2DIter<EN> &RWEnumS2DIter<EN>::
operator = (const RWEnumS2DIter<EN> &ot)
{
    RWBasicEnumS2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWEnumS2DIter<EN> &RWEnumS2DIter<EN>::
operator = (EnumS2D<EN> &s1d)
{
    RWBasicEnumS2DIter::operator =(s1d);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> &RWEnumS2DIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumS1D<EN>*>( &RWBasicEnumS2DIter::operator *() ) );
}

template <typename EN>
inline const EnumS1D<EN> & RWEnumS2DIter<EN>::
operator * () const
{
    return *(reinterpret_cast<const EnumS1D<EN>*>( &RWBasicEnumS2DIter::operator *() ) );
}

template <typename EN>
inline void RWEnumS2DIter<EN>::
Begin()
{
    RWBasicEnumS2DIter::Begin();
}

template <typename EN>
inline void RWEnumS2DIter<EN>::
RBegin()
{
    RWBasicEnumS2DIter::RBegin();
}

template <typename EN>
inline bool RWEnumS2DIter<EN>::
End() const
{
    return RWBasicEnumS2DIter::End();
}

template <typename EN>
inline bool RWEnumS2DIter<EN>::
REnd() const
{
    return RWBasicEnumS2DIter::REnd();
}

// *****************************************************************************
// REnumS2DIter template implementation

template <typename EN>
inline REnumS2DIter<EN>::
REnumS2DIter() : RBasicEnumS2DIter()
{
    // Nothing to do
}

template <typename EN>
inline REnumS2DIter<EN>::
REnumS2DIter(const REnumS2DIter<EN> &ot) : RBasicEnumS2DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline REnumS2DIter<EN>::
REnumS2DIter(const RWEnumS2DIter<EN> &ot) : RBasicEnumS2DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline REnumS2DIter<EN>::
REnumS2DIter(const RBasicEnumS2DIter &ot) : RBasicEnumS2DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline REnumS2DIter<EN>::
~REnumS2DIter()
{
    // Nothing to do
}

template <typename EN>
inline REnumS2DIter<EN> &REnumS2DIter<EN>::
operator ++ ()
{
    RBasicEnumS2DIter::operator ++();
    return *this;
}

template <typename EN>
inline REnumS2DIter<EN> &REnumS2DIter<EN>::
operator += (int v1)
{
    RBasicEnumS2DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline REnumS2DIter<EN> &REnumS2DIter<EN>::
operator -- ()
{
    RBasicEnumS2DIter::operator --();
    return *this;
}

template <typename EN>
inline REnumS2DIter<EN> &REnumS2DIter<EN>::
operator -= (int v1)
{
    RBasicEnumS2DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool REnumS2DIter<EN>::
operator == (const REnumS2DIter<EN> &ot) const
{
    return RBasicEnumS2DIter::operator ==(ot);
}

template <typename EN>
inline bool REnumS2DIter<EN>::
operator != (const REnumS2DIter<EN> & ot) const
{
    return RBasicEnumS2DIter::operator!=(ot);
}

template <typename EN>
inline REnumS2DIter<EN> &REnumS2DIter<EN>::
operator = (const REnumS2DIter<EN> &ot)
{
    RBasicEnumS2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline REnumS2DIter<EN> &REnumS2DIter<EN>::
operator = (const RWEnumS2DIter<EN> &ot)
{
    RBasicEnumS2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline REnumS2DIter<EN> &REnumS2DIter<EN>::
operator = (const EnumS2D<EN> &s1d)
{
    RBasicEnumS2DIter::operator =(s1d);
    return *this;
}

template <typename EN>
inline const EnumS1D<EN> & REnumS2DIter<EN>::
operator * () const
{
    return *(reinterpret_cast<const EnumS1D<EN>*>( &RBasicEnumS2DIter::operator *() ) );
}

template <typename EN>
inline void REnumS2DIter<EN>::
Begin()
{
    RBasicEnumS2DIter::Begin();
}

template <typename EN>
inline void REnumS2DIter<EN>::
RBegin()
{
    RBasicEnumS2DIter::RBegin();
}

template <typename EN>
inline bool REnumS2DIter<EN>::
End() const
{
    return RBasicEnumS2DIter::End();
}

template <typename EN>
inline bool REnumS2DIter<EN>::
REnd() const
{
    return RBasicEnumS2DIter::REnd();
}

// *****************************************************************************
// EnumS2D template implementation


template <typename EN>
inline EnumS2D<EN>::
EnumS2D(int dim2, int dim1) : BasicEnumS2D( typeid(EN), dim2, dim1 )
{
    // Nothing to do
}

template <typename EN>
inline EnumS2D<EN>::
EnumS2D(int dim2, int dim1, EN val) : BasicEnumS2D( typeid(EN), dim2, dim1, val )
{
    // Nothing to do
}

template <typename EN>
inline EnumS2D<EN>::
EnumS2D(const MagicVar &mv) : BasicEnumS2D( mv )
{
    // Nothing to do
}

template <typename EN>
inline EnumS2D<EN>::
EnumS2D(const EnumS2D<EN> &ot) : BasicEnumS2D( ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumS2D<EN>::
EnumS2D(const BasicEnumS2D &val) : BasicEnumS2D( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumS2D<EN>::
~EnumS2D()
{
    // Nothing to do
}

template <typename EN>
inline EnumS1DRef<EN> EnumS2D<EN>::
operator [] (int off)
{
    BasicEnumS1DRef retVal(BasicEnumS2D::operator [](off));
    return retVal;
}

template <typename EN>
inline const EnumS1D<EN> EnumS2D<EN>::
operator [] (int off) const
{
    return BasicEnumS2D::operator [](off);
}

template <typename EN>
inline const EnumS2D<EN> EnumS2D<EN>::
operator | (EN v1) const
{
    return EnumS2D<EN>( BasicEnumS2D::operator |(v1) );
}

template <typename EN>
inline const EnumS2D<EN> EnumS2D<EN>::
operator | (const EnumS2D<EN> &ot) const
{
    return EnumS2D<EN>( BasicEnumS2D::operator |(ot) );
}

template <typename EN>
inline const EnumS2D<EN> EnumS2D<EN>::
operator & (EN v1) const
{
    return EnumS2D<EN>( BasicEnumS2D::operator &(v1) );
}

template <typename EN>
inline const EnumS2D<EN> EnumS2D<EN>::
operator & (const EnumS2D<EN> &ot) const
{
    return EnumS2D<EN>( BasicEnumS2D::operator &(ot) );
}

template <typename EN>
inline const EnumS2D<EN> EnumS2D<EN>::
operator ^ (EN v1) const
{
    return EnumS2D<EN>( BasicEnumS2D::operator ^(v1) );
}

template <typename EN>
inline const EnumS2D<EN> EnumS2D<EN>::
operator ^ (const EnumS2D<EN> &ot) const
{
    return EnumS2D<EN>( BasicEnumS2D::operator ^(ot) );
}

template <typename EN>
inline const EnumS2D<EN> EnumS2D<EN>::
operator << (unsigned int v1) const
{
    return EnumS2D<EN>( BasicEnumS2D::operator <<(v1) );
}

template <typename EN>
inline const EnumS2D<EN> EnumS2D<EN>::
operator >> (unsigned int v1) const
{
    return EnumS2D<EN>( BasicEnumS2D::operator >>(v1) );
}

template <typename EN>
inline bool EnumS2D<EN>::
operator == (const MagicVar &v1) const
{
    return BasicEnumS2D::operator ==(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator != (const MagicVar &v1) const
{
    return BasicEnumS2D::operator !=(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator == (EN v1) const
{
    return BasicEnumS2D::operator ==(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator == (const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::operator ==(ot);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator != (EN v1) const
{
    return BasicEnumS2D::operator !=(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator != (const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::operator !=(ot);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator < (EN v1) const
{
    return BasicEnumS2D::operator <(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator < (const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::operator <(ot);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator <= (EN v1) const
{
    return BasicEnumS2D::operator <=(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator <= (const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::operator <=(ot);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator > (EN v1) const
{
    return BasicEnumS2D::operator >(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator > (const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::operator >(ot);
}
template <typename EN>
inline bool EnumS2D<EN>::
operator >= (EN v1) const
{
    return BasicEnumS2D::operator >=(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
operator >= (const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::operator >=(ot);
}

template <typename EN>
inline EnumS2D<EN> &EnumS2D<EN>::
operator = (const MagicVar &ot)
{
    BasicEnumS2D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> &EnumS2D<EN>::
operator = (EN v1)
{
    BasicEnumS2D::operator =(v1);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> &EnumS2D<EN>::
operator = (const EnumS2D<EN> &ot)
{
    BasicEnumS2D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> &EnumS2D<EN>::
operator |= (EN v1)
{
    BasicEnumS2D::operator |=(v1);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> &EnumS2D<EN>::
operator |= (const EnumS2D<EN> &ot)
{
    BasicEnumS2D::operator |=(ot);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> &EnumS2D<EN>::
operator &= (EN v1)
{
    BasicEnumS2D::operator &=(v1);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> &EnumS2D<EN>::
operator &= (const EnumS2D<EN> &ot)
{
    BasicEnumS2D::operator &=(ot);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> &EnumS2D<EN>::
operator ^= (EN v1)
{
    BasicEnumS2D::operator ^=(v1);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> &EnumS2D<EN>::
operator ^= (const EnumS2D<EN> &ot)
{
    BasicEnumS2D::operator ^=(ot);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> &EnumS2D<EN>::
operator <<= (unsigned int v1)
{
    BasicEnumS2D::operator <<=(v1);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> &EnumS2D<EN>::
operator >>= (unsigned int v1)
{
    BasicEnumS2D::operator >>=(v1);
    return *this;
}

template <typename EN>
inline EnumS2D<EN>::
operator const IntS2D () const
{
    return BasicEnumS2D::operator const IntS2D ();
}

template <typename EN>
inline StringS EnumS2D<EN>::
GetEnumName() const
{
    return BasicEnumS2D::GetEnumName();
}

template <typename EN>
inline EnumS2D<EN> EnumS2D<EN>::
Slice(int start, int end) const
{
    return BasicEnumS2D::Slice(start, end);
}

template <typename EN>
inline EnumS2DRef<EN> EnumS2D<EN>::
Slice(int start, int end)
{
    BasicEnumS2DRef retVal(BasicEnumS2D::Slice(start, end));
    return retVal;
}

template <typename EN>
inline int EnumS2D<EN>::
GetSize(int dim) const
{
    return BasicEnumS2D::GetSize(dim);
}

template <typename EN>
inline void EnumS2D<EN>::
Resize(int dim2, int dim1, SV_CONTENT content)
{
    BasicEnumS2D::Resize(typeid(EN), dim2, dim1, content);
}

template <typename EN>
inline void EnumS2D<EN>::
Resize(int dim2, int dim1, int val, SV_CONTENT content)
{
    BasicEnumS2D::Resize(typeid(EN), dim2, dim1, val, content);
}

template <typename EN>
inline void EnumS2D<EN>::
ResizeDimension(int dim, int size, SV_CONTENT content)
{
    BasicEnumS2D::ResizeDimension(typeid(EN), dim, size, content);
}

template <typename EN>
inline void EnumS2D<EN>::
ResizeDimension(int dim, int size, const EnumS<EN> &val, SV_CONTENT content)
{
    BasicEnumS2D::ResizeDimension(typeid(EN), dim, size, val, content);
}

template <typename EN>
inline const RWEnumS2DIter<EN> EnumS2D<EN>::
Begin()
{
    return RWEnumS2DIter<EN>( BasicEnumS2D::Begin() );
}

template <typename EN>
inline const REnumS2DIter<EN> EnumS2D<EN>::
Begin() const
{
    return REnumS2DIter<EN>( BasicEnumS2D::Begin() );
}

template <typename EN>
inline const RWEnumS2DIter<EN> EnumS2D<EN>::
RBegin()
{
    return RWEnumS2DIter<EN>( BasicEnumS2D::RBegin() );
}

template <typename EN>
inline const REnumS2DIter<EN> EnumS2D<EN>::
RBegin() const
{
    return REnumS2DIter<EN>( BasicEnumS2D::RBegin() );
}

template <typename EN>
inline bool EnumS2D<EN>::
AnyEqual(EN v1) const
{
    return BasicEnumS2D::AnyEqual(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
AnyEqual(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::AnyEqual(ot);
}

template <typename EN>
inline bool EnumS2D<EN>::
AllNotEqual(EN v1) const
{
    return BasicEnumS2D::AllNotEqual(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
AllNotEqual(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumS2D<EN>::
AnyLess(EN v1) const
{
    return BasicEnumS2D::AnyLess(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
AnyLess(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::AnyLess(ot);
}

template <typename EN>
inline bool EnumS2D<EN>::
AnyLessOrEqual(EN v1) const
{
    return BasicEnumS2D::AnyLessOrEqual(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
AnyLessOrEqual(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumS2D<EN>::
AnyGreater(EN v1) const
{
    return BasicEnumS2D::AnyGreater(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
AnyGreater(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::AnyGreater(ot);
}

template <typename EN>
inline bool EnumS2D<EN>::
AnyGreaterOrEqual(EN v1) const
{
    return BasicEnumS2D::AnyGreaterOrEqual(v1);
}

template <typename EN>
inline bool EnumS2D<EN>::
AnyGreaterOrEqual(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
Equal(EN v1) const
{
    return BasicEnumS2D::Equal(v1);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
Equal(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::Equal(ot);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
NotEqual(EN v1) const
{
    return BasicEnumS2D::NotEqual(v1);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
NotEqual(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::NotEqual(ot);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
Less(EN v1) const
{
    return BasicEnumS2D::Less(v1);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
Less(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::Less(ot);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
LessOrEqual(EN v1) const
{
    return BasicEnumS2D::LessOrEqual(v1);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
LessOrEqual(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::LessOrEqual(ot);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
Greater(EN v1) const
{
    return BasicEnumS2D::Greater(v1);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
Greater(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::Greater(ot);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
GreaterOrEqual(EN v1) const
{
    return BasicEnumS2D::GreaterOrEqual(v1);
}

template <typename EN>
inline const BoolS2D EnumS2D<EN>::
GreaterOrEqual(const EnumS2D<EN> &ot) const
{
    return BasicEnumS2D::GreaterOrEqual(ot);
}

template <typename EN>
inline EN EnumS2D<EN>::
GetScalarValue() const
{
    return EN( BasicEnumS2D::GetScalarValue() );
}

// *****************************************************************************
// EnumM2D template implementation


template <typename EN>
inline EnumM2D<EN>::
EnumM2D(int dim2, int dim1) : BasicEnumM2D( typeid(EN), dim2, dim1 )
{
    // Nothing to do
}

template <typename EN>
inline EnumM2D<EN>::
EnumM2D(int dim2, int dim1, EN val) : BasicEnumM2D( typeid(EN), dim2, dim1, val )
{
    // Nothing to do
}

template <typename EN>
inline EnumM2D<EN>::
EnumM2D(const MagicVar &mv) : BasicEnumM2D( mv )
{
    // Nothing to do
}

template <typename EN>
inline EnumM2D<EN>::
EnumM2D(int dim2, int dim1, const EnumM<EN> &ot) : BasicEnumM2D( typeid(EN), dim2, dim1, ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumM2D<EN>::
EnumM2D(const EnumS2D<EN> &ot) : BasicEnumM2D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumM2D<EN>::
EnumM2D(const EnumM2D<EN> &ot) : BasicEnumM2D( ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumM2D<EN>::
EnumM2D(const BasicEnumM2D &val) : BasicEnumM2D( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumM2D<EN>::
EnumM2D(const EnumM1D<EN> &ot) : BasicEnumM2D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumM2D<EN>::
~EnumM2D()
{
    // Nothing to do
}

template <typename EN>
inline const EnumM1D<EN> EnumM2D<EN>::
operator [] (int off) const
{
    return BasicEnumM2D::operator [](off);
}

template <typename EN>
inline EnumS2DRef<EN> EnumM2D<EN>::
operator [] (SITE site)
{
    BasicEnumS2DRef retVal(BasicEnumM2D::operator [](site));
    return retVal;
}

template <typename EN>
inline const EnumS2D<EN> EnumM2D<EN>::
operator [] (SITE site) const
{
    return BasicEnumM2D::operator [](site);
}

template <typename EN>
inline const EnumM2D<EN> EnumM2D<EN>::
operator | (EN v1) const
{
    return EnumM2D<EN>( BasicEnumM2D::operator |(v1) );
}

template <typename EN>
inline const EnumM2D<EN> EnumM2D<EN>::
operator | (const EnumM<EN> &ot) const
{
    return EnumM2D<EN>( BasicEnumM2D::operator |(ot) );
}

template <typename EN>
inline const EnumM2D<EN> EnumM2D<EN>::
operator | (const EnumM2D<EN> &ot) const
{
    return EnumM2D<EN>( BasicEnumM2D::operator |(ot) );
}

template <typename EN>
inline const EnumM2D<EN> EnumM2D<EN>::
operator & (EN v1) const
{
    return EnumM2D<EN>( BasicEnumM2D::operator &(v1) );
}

template <typename EN>
inline const EnumM2D<EN> EnumM2D<EN>::
operator & (const EnumM<EN> &ot) const
{
    return EnumM2D<EN>( BasicEnumM2D::operator &(ot) );
}

template <typename EN>
inline const EnumM2D<EN> EnumM2D<EN>::
operator & (const EnumM2D<EN> &ot) const
{
    return EnumM2D<EN>( BasicEnumM2D::operator &(ot) );
}

template <typename EN>
inline const EnumM2D<EN> EnumM2D<EN>::
operator ^ (EN v1) const
{
    return EnumM2D<EN>( BasicEnumM2D::operator ^(v1) );
}

template <typename EN>
inline const EnumM2D<EN> EnumM2D<EN>::
operator ^ (const EnumM<EN> &ot) const
{
    return EnumM2D<EN>( BasicEnumM2D::operator ^(ot) );
}

template <typename EN>
inline const EnumM2D<EN> EnumM2D<EN>::
operator ^ (const EnumM2D<EN> &ot) const
{
    return EnumM2D<EN>( BasicEnumM2D::operator ^(ot) );
}

template <typename EN>
inline const EnumM2D<EN> EnumM2D<EN>::
operator << (unsigned int v1) const
{
    return EnumM2D<EN>( BasicEnumM2D::operator <<(v1) );
}

template <typename EN>
inline const EnumM2D<EN> EnumM2D<EN>::
operator >> (unsigned int v1) const
{
    return EnumM2D<EN>( BasicEnumM2D::operator >>(v1) );
}

template <typename EN>
inline bool EnumM2D<EN>::
operator == (const MagicVar &v1) const
{
    return BasicEnumM2D::operator ==(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator != (const MagicVar &v1) const
{
    return BasicEnumM2D::operator !=(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator == (EN v1) const
{
    return BasicEnumM2D::operator ==(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator == (const EnumM<EN> &ot) const
{
    return BasicEnumM2D::operator ==(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator == (const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::operator ==(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator != (EN v1) const
{
    return BasicEnumM2D::operator !=(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator != (const EnumM<EN> &ot) const
{
    return BasicEnumM2D::operator !=(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator != (const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::operator !=(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator < (EN v1) const
{
    return BasicEnumM2D::operator <(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator < (const EnumM<EN> &ot) const
{
    return BasicEnumM2D::operator <(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator < (const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::operator <(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator <= (EN v1) const
{
    return BasicEnumM2D::operator <=(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator <= (const EnumM<EN> &ot) const
{
    return BasicEnumM2D::operator <=(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator <= (const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::operator <=(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator > (EN v1) const
{
    return BasicEnumM2D::operator >(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator > (const EnumM<EN> &ot) const
{
    return BasicEnumM2D::operator >(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator > (const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::operator >(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator >= (EN v1) const
{
    return BasicEnumM2D::operator >=(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator >= (const EnumM<EN> &ot) const
{
    return BasicEnumM2D::operator >=(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
operator >= (const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::operator >=(ot);
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator = (const MagicVar &ot)
{
    BasicEnumM2D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator = (const EnumM<EN> &ot)
{
    BasicEnumM2D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator = (EN v1)
{
    BasicEnumM2D::operator =(v1);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator = (const EnumM2D<EN> &ot)
{
    BasicEnumM2D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator = (const EnumM1D<EN> &ot)
{
    BasicEnumM2D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator |= (EN v1)
{
    BasicEnumM2D::operator |=(v1);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator |= (const EnumM<EN> &ot)
{
    BasicEnumM2D::operator |=(ot);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator |= (const EnumM2D<EN> &ot)
{
    BasicEnumM2D::operator |=(ot);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator &= (EN v1)
{
    BasicEnumM2D::operator &=(v1);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator &= (const EnumM<EN> &ot)
{
    BasicEnumM2D::operator &=(ot);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator &= (const EnumM2D<EN> &ot)
{
    BasicEnumM2D::operator &=(ot);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator ^= (EN v1)
{
    BasicEnumM2D::operator ^=(v1);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator ^= (const EnumM<EN> &ot)
{
    BasicEnumM2D::operator ^=(ot);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator ^= (const EnumM2D<EN> &ot)
{
    BasicEnumM2D::operator ^=(ot);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator <<= (unsigned int v1)
{
    BasicEnumM2D::operator <<=(v1);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> &EnumM2D<EN>::
operator >>= (unsigned int v1)
{
    BasicEnumM2D::operator >>=(v1);
    return *this;
}

template <typename EN>
inline EnumM2D<EN>::
operator const IntM2D () const
{
    return BasicEnumM2D::operator const IntM2D ();
}

template <typename EN>
inline StringS EnumM2D<EN>::
GetEnumName() const
{
    return BasicEnumM2D::GetEnumName();
}

template <typename EN>
inline EnumM2D<EN> EnumM2D<EN>::
Slice(int start, int end) const
{
    return BasicEnumM2D::Slice(start, end);
}

template <typename EN>
inline EnumM2DRef<EN> EnumM2D<EN>::
Slice(int start, int end)
{
    BasicEnumM2DRef retVal(BasicEnumM2D::Slice(start, end));
    return retVal;
}

template <typename EN>
inline EnumM2D<EN> EnumM2D<EN>::
Slice(const IntM & start, const IntM & end) const
{
    return BasicEnumM2D::Slice(start, end);
}

template <typename EN>
inline EnumM2DRef<EN> EnumM2D<EN>::
Slice(const IntM & start, const IntM & end)
{
    BasicEnumM2DRef retVal(BasicEnumM2D::Slice(start, end));
    return retVal;
}

template <typename EN>
inline int EnumM2D<EN>::
GetSize(int dim) const
{
    return BasicEnumM2D::GetSize(dim);
}

template <typename EN>
inline void EnumM2D<EN>::
Resize(int dim2, int dim1, SV_CONTENT content)
{
    BasicEnumM2D::Resize(typeid(EN), dim2, dim1, content);
}

template <typename EN>
inline void EnumM2D<EN>::
Resize(int dim2, int dim1, int val, SV_CONTENT content)
{
    BasicEnumM2D::Resize(typeid(EN), dim2, dim1, val, content);
}

template <typename EN>
inline void EnumM2D<EN>::
Resize(int dim2, int dim1, const EnumM<EN> &ot, SV_CONTENT content)
{
    BasicEnumM2D::Resize(typeid(EN), dim2, dim1, ot, content);
}

template <typename EN>
inline void EnumM2D<EN>::
ResizeDimension(int dim, int size, SV_CONTENT content)
{
    BasicEnumM2D::ResizeDimension(typeid(EN), dim, size, content);
}

template <typename EN>
inline void EnumM2D<EN>::
ResizeDimension(int dim, int size, const EnumS<EN> &val, SV_CONTENT content)
{
    BasicEnumM2D::ResizeDimension(typeid(EN), dim, size, val, content);
}

template <typename EN>
inline void EnumM2D<EN>::
SetValue(int index2, const EnumM1D<EN> &val)
{
    BasicEnumM2D::SetValue(index2, val);
}

template <typename EN>
inline void EnumM2D<EN>::
SetValue(int index2, int index1, const EnumM<EN> &val)
{
    BasicEnumM2D::SetValue(index2, index1, val);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyEqual(EN v1) const
{
    return BasicEnumM2D::AnyEqual(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::AnyEqual(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyEqual(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::AnyEqual(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
AllNotEqual(EN v1) const
{
    return BasicEnumM2D::AllNotEqual(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
AllNotEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
AllNotEqual(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyLess(EN v1) const
{
    return BasicEnumM2D::AnyLess(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyLess(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::AnyLess(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyLess(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::AnyLess(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyLessOrEqual(EN v1) const
{
    return BasicEnumM2D::AnyLessOrEqual(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyLessOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyLessOrEqual(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyGreater(EN v1) const
{
    return BasicEnumM2D::AnyGreater(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyGreater(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::AnyGreater(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyGreater(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::AnyGreater(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyGreaterOrEqual(EN v1) const
{
    return BasicEnumM2D::AnyGreaterOrEqual(v1);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyGreaterOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline bool EnumM2D<EN>::
AnyGreaterOrEqual(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
Equal(EN v1) const
{
    return BasicEnumM2D::Equal(v1);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
Equal(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::Equal(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
Equal(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::Equal(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
NotEqual(EN v1) const
{
    return BasicEnumM2D::NotEqual(v1);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
NotEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::NotEqual(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
NotEqual(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::NotEqual(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
Less(EN v1) const
{
    return BasicEnumM2D::Less(v1);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
Less(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::Less(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
Less(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::Less(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
LessOrEqual(EN v1) const
{
    return BasicEnumM2D::LessOrEqual(v1);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
LessOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::LessOrEqual(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
LessOrEqual(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::LessOrEqual(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
Greater(EN v1) const
{
    return BasicEnumM2D::Greater(v1);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
Greater(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::Greater(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
Greater(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::Greater(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
GreaterOrEqual(EN v1) const
{
    return BasicEnumM2D::GreaterOrEqual(v1);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
GreaterOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM2D::GreaterOrEqual(ot);
}

template <typename EN>
inline const BoolM2D EnumM2D<EN>::
GreaterOrEqual(const EnumM2D<EN> &ot) const
{
    return BasicEnumM2D::GreaterOrEqual(ot);
}

template <typename EN>
inline void EnumM2D<EN>::
LoadedSitesAssign(const EnumM2D<EN> &ot)
{
    BasicEnumM2D::LoadedSitesAssign(ot);              
}

template <typename EN>
inline EN EnumM2D<EN>::
GetScalarValue() const
{
    return EN( BasicEnumM2D::GetScalarValue() );
}

// *****************************************************************************
// RWEnumS3DIter template implementation

template <typename EN>
inline RWEnumS3DIter<EN>::
RWEnumS3DIter() : RWBasicEnumS3DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS3DIter<EN>::
RWEnumS3DIter(const RWEnumS3DIter<EN> &ot) : RWBasicEnumS3DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS3DIter<EN>::
RWEnumS3DIter(const RWBasicEnumS3DIter &ot) : RWBasicEnumS3DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS3DIter<EN>::
~RWEnumS3DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWEnumS3DIter<EN> &RWEnumS3DIter<EN>::
operator ++ ()
{
    RWBasicEnumS3DIter::operator ++();
    return *this;
}

template <typename EN>
inline RWEnumS3DIter<EN> &RWEnumS3DIter<EN>::
operator += (int v1)
{
    RWBasicEnumS3DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWEnumS3DIter<EN> &RWEnumS3DIter<EN>::
operator -- ()
{
    RWBasicEnumS3DIter::operator --();
    return *this;
}

template <typename EN>
inline RWEnumS3DIter<EN> &RWEnumS3DIter<EN>::
operator -= (int v1)
{
    RWBasicEnumS3DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWEnumS3DIter<EN>::
operator == (const RWEnumS3DIter &ot) const
{
    return RWBasicEnumS3DIter::operator ==(ot);
}

template <typename EN>
inline bool RWEnumS3DIter<EN>::
operator != (const RWEnumS3DIter & ot) const
{
    return RWBasicEnumS3DIter::operator!=(ot);
}


template <typename EN>
inline RWEnumS3DIter<EN> &RWEnumS3DIter<EN>::
operator = (const RWEnumS3DIter<EN> &ot)
{
    RWBasicEnumS3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWEnumS3DIter<EN> &RWEnumS3DIter<EN>::
operator = (EnumS3D<EN> &s1d)
{
    RWBasicEnumS3DIter::operator =(s1d);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> &RWEnumS3DIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumS2D<EN>*>( &RWBasicEnumS3DIter::operator *() ) );
}

template <typename EN>
inline const EnumS2D<EN> & RWEnumS3DIter<EN>::
operator * () const
{
    return *(reinterpret_cast<const EnumS2D<EN>*>( &RWBasicEnumS3DIter::operator *() ) );
}

template <typename EN>
inline void RWEnumS3DIter<EN>::
Begin()
{
    RWBasicEnumS3DIter::Begin();
}

template <typename EN>
inline void RWEnumS3DIter<EN>::
RBegin()
{
    RWBasicEnumS3DIter::RBegin();
}

template <typename EN>
inline bool RWEnumS3DIter<EN>::
End() const
{
    return RWBasicEnumS3DIter::End();
}

template <typename EN>
inline bool RWEnumS3DIter<EN>::
REnd() const
{
    return RWBasicEnumS3DIter::REnd();
}

// *****************************************************************************
// REnumS3DIter template implementation

template <typename EN>
inline REnumS3DIter<EN>::
REnumS3DIter() : RBasicEnumS3DIter()
{
    // Nothing to do
}

template <typename EN>
inline REnumS3DIter<EN>::
REnumS3DIter(const REnumS3DIter<EN> &ot) : RBasicEnumS3DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline REnumS3DIter<EN>::
REnumS3DIter(const RWEnumS3DIter<EN> &ot) : RBasicEnumS3DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline REnumS3DIter<EN>::
REnumS3DIter(const RBasicEnumS3DIter &ot) : RBasicEnumS3DIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline REnumS3DIter<EN>::
~REnumS3DIter()
{
    // Nothing to do
}

template <typename EN>
inline REnumS3DIter<EN> &REnumS3DIter<EN>::
operator ++ ()
{
    RBasicEnumS3DIter::operator ++();
    return *this;
}

template <typename EN>
inline REnumS3DIter<EN> &REnumS3DIter<EN>::
operator += (int v1)
{
    RBasicEnumS3DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline REnumS3DIter<EN> &REnumS3DIter<EN>::
operator -- ()
{
    RBasicEnumS3DIter::operator --();
    return *this;
}

template <typename EN>
inline REnumS3DIter<EN> &REnumS3DIter<EN>::
operator -= (int v1)
{
    RBasicEnumS3DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool REnumS3DIter<EN>::
operator == (const REnumS3DIter<EN> &ot) const
{
    return RBasicEnumS3DIter::operator ==(ot);
}

template <typename EN>
inline bool REnumS3DIter<EN>::
operator != (const REnumS3DIter<EN> & ot) const
{
    return RBasicEnumS3DIter::operator!=(ot);
}

template <typename EN>
inline REnumS3DIter<EN> &REnumS3DIter<EN>::
operator = (const REnumS3DIter<EN> &ot)
{
    RBasicEnumS3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline REnumS3DIter<EN> &REnumS3DIter<EN>::
operator = (const RWEnumS3DIter<EN> &ot)
{
    RBasicEnumS3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline REnumS3DIter<EN> &REnumS3DIter<EN>::
operator = (const EnumS3D<EN> &s1d)
{
    RBasicEnumS3DIter::operator =(s1d);
    return *this;
}

template <typename EN>
inline const EnumS2D<EN> & REnumS3DIter<EN>::
operator * () const
{
    return *(reinterpret_cast<const EnumS2D<EN>*>( &RBasicEnumS3DIter::operator *() ) );
}

template <typename EN>
inline void REnumS3DIter<EN>::
Begin()
{
    RBasicEnumS3DIter::Begin();
}

template <typename EN>
inline void REnumS3DIter<EN>::
RBegin()
{
    RBasicEnumS3DIter::RBegin();
}

template <typename EN>
inline bool REnumS3DIter<EN>::
End() const
{
    return RBasicEnumS3DIter::End();
}

template <typename EN>
inline bool REnumS3DIter<EN>::
REnd() const
{
    return RBasicEnumS3DIter::REnd();
}

// *****************************************************************************
// EnumS3D template implementation


template <typename EN>
inline EnumS3D<EN>::
EnumS3D(int dim3, int dim2, int dim1) : BasicEnumS3D( typeid(EN), dim3, dim2, dim1 )
{
    // Nothing to do
}

template <typename EN>
inline EnumS3D<EN>::
EnumS3D(int dim3, int dim2, int dim1, EN val) : BasicEnumS3D( typeid(EN), dim3, dim2, dim1, val )
{
    // Nothing to do
}

template <typename EN>
inline EnumS3D<EN>::
EnumS3D(const MagicVar &mv) : BasicEnumS3D( mv )
{
    // Nothing to do
}

template <typename EN>
inline EnumS3D<EN>::
EnumS3D(const EnumS3D<EN> &ot) : BasicEnumS3D( ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumS3D<EN>::
EnumS3D(const BasicEnumS3D &val) : BasicEnumS3D( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumS3D<EN>::
~EnumS3D()
{
    // Nothing to do
}

template <typename EN>
inline EnumS2DRef<EN> EnumS3D<EN>::
operator [] (int off)
{
    BasicEnumS2DRef retVal(BasicEnumS3D::operator [](off));
    return retVal;
}

template <typename EN>
inline const EnumS2D<EN> EnumS3D<EN>::
operator [] (int off) const
{
    return BasicEnumS3D::operator [](off);
}

template <typename EN>
inline const EnumS3D<EN> EnumS3D<EN>::
operator | (EN v1) const
{
    return EnumS3D<EN>( BasicEnumS3D::operator |(v1) );
}

template <typename EN>
inline const EnumS3D<EN> EnumS3D<EN>::
operator | (const EnumS3D<EN> &ot) const
{
    return EnumS3D<EN>( BasicEnumS3D::operator |(ot) );
}

template <typename EN>
inline const EnumS3D<EN> EnumS3D<EN>::
operator & (EN v1) const
{
    return EnumS3D<EN>( BasicEnumS3D::operator &(v1) );
}

template <typename EN>
inline const EnumS3D<EN> EnumS3D<EN>::
operator & (const EnumS3D<EN> &ot) const
{
    return EnumS3D<EN>( BasicEnumS3D::operator &(ot) );
}

template <typename EN>
inline const EnumS3D<EN> EnumS3D<EN>::
operator ^ (EN v1) const
{
    return EnumS3D<EN>( BasicEnumS3D::operator ^(v1) );
}

template <typename EN>
inline const EnumS3D<EN> EnumS3D<EN>::
operator ^ (const EnumS3D<EN> &ot) const
{
    return EnumS3D<EN>( BasicEnumS3D::operator ^(ot) );
}

template <typename EN>
inline const EnumS3D<EN> EnumS3D<EN>::
operator << (unsigned int v1) const
{
    return EnumS3D<EN>( BasicEnumS3D::operator <<(v1) );
}

template <typename EN>
inline const EnumS3D<EN> EnumS3D<EN>::
operator >> (unsigned int v1) const
{
    return EnumS3D<EN>( BasicEnumS3D::operator >>(v1) );
}

template <typename EN>
inline bool EnumS3D<EN>::
operator == (const MagicVar &v1) const
{
    return BasicEnumS3D::operator ==(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator != (const MagicVar &v1) const
{
    return BasicEnumS3D::operator !=(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator == (EN v1) const
{
    return BasicEnumS3D::operator ==(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator == (const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::operator ==(ot);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator != (EN v1) const
{
    return BasicEnumS3D::operator !=(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator != (const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::operator !=(ot);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator < (EN v1) const
{
    return BasicEnumS3D::operator <(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator < (const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::operator <(ot);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator <= (EN v1) const
{
    return BasicEnumS3D::operator <=(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator <= (const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::operator <=(ot);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator > (EN v1) const
{
    return BasicEnumS3D::operator >(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator > (const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::operator >(ot);
}
template <typename EN>
inline bool EnumS3D<EN>::
operator >= (EN v1) const
{
    return BasicEnumS3D::operator >=(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
operator >= (const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::operator >=(ot);
}

template <typename EN>
inline EnumS3D<EN> &EnumS3D<EN>::
operator = (const MagicVar &ot)
{
    BasicEnumS3D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumS3D<EN> &EnumS3D<EN>::
operator = (EN v1)
{
    BasicEnumS3D::operator =(v1);
    return *this;
}

template <typename EN>
inline EnumS3D<EN> &EnumS3D<EN>::
operator = (const EnumS3D<EN> &ot)
{
    BasicEnumS3D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumS3D<EN> &EnumS3D<EN>::
operator |= (EN v1)
{
    BasicEnumS3D::operator |=(v1);
    return *this;
}

template <typename EN>
inline EnumS3D<EN> &EnumS3D<EN>::
operator |= (const EnumS3D<EN> &ot)
{
    BasicEnumS3D::operator |=(ot);
    return *this;
}

template <typename EN>
inline EnumS3D<EN> &EnumS3D<EN>::
operator &= (EN v1)
{
    BasicEnumS3D::operator &=(v1);
    return *this;
}

template <typename EN>
inline EnumS3D<EN> &EnumS3D<EN>::
operator &= (const EnumS3D<EN> &ot)
{
    BasicEnumS3D::operator &=(ot);
    return *this;
}

template <typename EN>
inline EnumS3D<EN> &EnumS3D<EN>::
operator ^= (EN v1)
{
    BasicEnumS3D::operator ^=(v1);
    return *this;
}

template <typename EN>
inline EnumS3D<EN> &EnumS3D<EN>::
operator ^= (const EnumS3D<EN> &ot)
{
    BasicEnumS3D::operator ^=(ot);
    return *this;
}

template <typename EN>
inline EnumS3D<EN> &EnumS3D<EN>::
operator <<= (unsigned int v1)
{
    BasicEnumS3D::operator <<=(v1);
    return *this;
}

template <typename EN>
inline EnumS3D<EN> &EnumS3D<EN>::
operator >>= (unsigned int v1)
{
    BasicEnumS3D::operator >>=(v1);
    return *this;
}

template <typename EN>
inline EnumS3D<EN>::
operator const IntS3D () const
{
    return BasicEnumS3D::operator const IntS3D ();
}

template <typename EN>
inline StringS EnumS3D<EN>::
GetEnumName() const
{
    return BasicEnumS3D::GetEnumName();
}

template <typename EN>
inline EnumS3D<EN> EnumS3D<EN>::
Slice(int start, int end) const
{
    return BasicEnumS3D::Slice(start, end);
}

template <typename EN>
inline EnumS3DRef<EN> EnumS3D<EN>::
Slice(int start, int end)
{
    BasicEnumS3DRef retVal(BasicEnumS3D::Slice(start, end));
    return retVal;
}

template <typename EN>
inline int EnumS3D<EN>::
GetSize(int dim) const
{
    return BasicEnumS3D::GetSize(dim);
}

template <typename EN>
inline void EnumS3D<EN>::
Resize(int dim3, int dim2, int dim1, SV_CONTENT content)
{
    BasicEnumS3D::Resize(typeid(EN), dim3, dim2, dim1, content);
}

template <typename EN>
inline void EnumS3D<EN>::
Resize(int dim3, int dim2, int dim1, int val, SV_CONTENT content)
{
    BasicEnumS3D::Resize(typeid(EN), dim3, dim2, dim1, val, content);
}

template <typename EN>
inline void EnumS3D<EN>::
ResizeDimension(int dim, int size, SV_CONTENT content)
{
    BasicEnumS3D::ResizeDimension(typeid(EN), dim, size, content);
}

template <typename EN>
inline void EnumS3D<EN>::
ResizeDimension(int dim, int size, const EnumS<EN> &val, SV_CONTENT content)
{
    BasicEnumS3D::ResizeDimension(typeid(EN), dim, size, val, content);
}

template <typename EN>
inline const RWEnumS3DIter<EN> EnumS3D<EN>::
Begin()
{
    return RWEnumS3DIter<EN>( BasicEnumS3D::Begin() );
}

template <typename EN>
inline const REnumS3DIter<EN> EnumS3D<EN>::
Begin() const
{
    return REnumS3DIter<EN>( BasicEnumS3D::Begin() );
}

template <typename EN>
inline const RWEnumS3DIter<EN> EnumS3D<EN>::
RBegin()
{
    return RWEnumS3DIter<EN>( BasicEnumS3D::RBegin() );
}

template <typename EN>
inline const REnumS3DIter<EN> EnumS3D<EN>::
RBegin() const
{
    return REnumS3DIter<EN>( BasicEnumS3D::RBegin() );
}

template <typename EN>
inline bool EnumS3D<EN>::
AnyEqual(EN v1) const
{
    return BasicEnumS3D::AnyEqual(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
AnyEqual(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::AnyEqual(ot);
}

template <typename EN>
inline bool EnumS3D<EN>::
AllNotEqual(EN v1) const
{
    return BasicEnumS3D::AllNotEqual(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
AllNotEqual(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumS3D<EN>::
AnyLess(EN v1) const
{
    return BasicEnumS3D::AnyLess(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
AnyLess(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::AnyLess(ot);
}

template <typename EN>
inline bool EnumS3D<EN>::
AnyLessOrEqual(EN v1) const
{
    return BasicEnumS3D::AnyLessOrEqual(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
AnyLessOrEqual(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumS3D<EN>::
AnyGreater(EN v1) const
{
    return BasicEnumS3D::AnyGreater(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
AnyGreater(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::AnyGreater(ot);
}

template <typename EN>
inline bool EnumS3D<EN>::
AnyGreaterOrEqual(EN v1) const
{
    return BasicEnumS3D::AnyGreaterOrEqual(v1);
}

template <typename EN>
inline bool EnumS3D<EN>::
AnyGreaterOrEqual(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
Equal(EN v1) const
{
    return BasicEnumS3D::Equal(v1);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
Equal(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::Equal(ot);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
NotEqual(EN v1) const
{
    return BasicEnumS3D::NotEqual(v1);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
NotEqual(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::NotEqual(ot);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
Less(EN v1) const
{
    return BasicEnumS3D::Less(v1);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
Less(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::Less(ot);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
LessOrEqual(EN v1) const
{
    return BasicEnumS3D::LessOrEqual(v1);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
LessOrEqual(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::LessOrEqual(ot);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
Greater(EN v1) const
{
    return BasicEnumS3D::Greater(v1);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
Greater(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::Greater(ot);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
GreaterOrEqual(EN v1) const
{
    return BasicEnumS3D::GreaterOrEqual(v1);
}

template <typename EN>
inline const BoolS3D EnumS3D<EN>::
GreaterOrEqual(const EnumS3D<EN> &ot) const
{
    return BasicEnumS3D::GreaterOrEqual(ot);
}

template <typename EN>
inline EN EnumS3D<EN>::
GetScalarValue() const
{
    return EN( BasicEnumS3D::GetScalarValue() );
}

// *****************************************************************************
// EnumM3D template implementation


template <typename EN>
inline EnumM3D<EN>::
EnumM3D(int dim3, int dim2, int dim1) : BasicEnumM3D( typeid(EN), dim3, dim2, dim1 )
{
    // Nothing to do
}

template <typename EN>
inline EnumM3D<EN>::
EnumM3D(int dim3, int dim2, int dim1, EN val) : BasicEnumM3D( typeid(EN), dim3, dim2, dim1, val )
{
    // Nothing to do
}

template <typename EN>
inline EnumM3D<EN>::
EnumM3D(const MagicVar &mv) : BasicEnumM3D( mv )
{
    // Nothing to do
}

template <typename EN>
inline EnumM3D<EN>::
EnumM3D(int dim3, int dim2, int dim1, const EnumM<EN> &ot) : BasicEnumM3D( typeid(EN), dim3, dim2, dim1, ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumM3D<EN>::
EnumM3D(const EnumS3D<EN> &ot) : BasicEnumM3D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumM3D<EN>::
EnumM3D(const EnumM3D<EN> &ot) : BasicEnumM3D( ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumM3D<EN>::
EnumM3D(const BasicEnumM3D &val) : BasicEnumM3D( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumM3D<EN>::
EnumM3D(const EnumM2D<EN> &ot) : BasicEnumM3D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumM3D<EN>::
~EnumM3D()
{
    // Nothing to do
}

template <typename EN>
inline const EnumM2D<EN> EnumM3D<EN>::
operator [] (int off) const
{
    return BasicEnumM3D::operator [](off);
}

template <typename EN>
inline EnumS3DRef<EN> EnumM3D<EN>::
operator [] (SITE site)
{
    BasicEnumS3DRef retVal(BasicEnumM3D::operator [](site));
    return retVal;
}

template <typename EN>
inline const EnumS3D<EN> EnumM3D<EN>::
operator [] (SITE site) const
{
    return BasicEnumM3D::operator [](site);
}

template <typename EN>
inline const EnumM3D<EN> EnumM3D<EN>::
operator | (EN v1) const
{
    return EnumM3D<EN>( BasicEnumM3D::operator |(v1) );
}

template <typename EN>
inline const EnumM3D<EN> EnumM3D<EN>::
operator | (const EnumM<EN> &ot) const
{
    return EnumM3D<EN>( BasicEnumM3D::operator |(ot) );
}

template <typename EN>
inline const EnumM3D<EN> EnumM3D<EN>::
operator | (const EnumM3D<EN> &ot) const
{
    return EnumM3D<EN>( BasicEnumM3D::operator |(ot) );
}

template <typename EN>
inline const EnumM3D<EN> EnumM3D<EN>::
operator & (EN v1) const
{
    return EnumM3D<EN>( BasicEnumM3D::operator &(v1) );
}

template <typename EN>
inline const EnumM3D<EN> EnumM3D<EN>::
operator & (const EnumM<EN> &ot) const
{
    return EnumM3D<EN>( BasicEnumM3D::operator &(ot) );
}

template <typename EN>
inline const EnumM3D<EN> EnumM3D<EN>::
operator & (const EnumM3D<EN> &ot) const
{
    return EnumM3D<EN>( BasicEnumM3D::operator &(ot) );
}

template <typename EN>
inline const EnumM3D<EN> EnumM3D<EN>::
operator ^ (EN v1) const
{
    return EnumM3D<EN>( BasicEnumM3D::operator ^(v1) );
}

template <typename EN>
inline const EnumM3D<EN> EnumM3D<EN>::
operator ^ (const EnumM<EN> &ot) const
{
    return EnumM3D<EN>( BasicEnumM3D::operator ^(ot) );
}

template <typename EN>
inline const EnumM3D<EN> EnumM3D<EN>::
operator ^ (const EnumM3D<EN> &ot) const
{
    return EnumM3D<EN>( BasicEnumM3D::operator ^(ot) );
}

template <typename EN>
inline const EnumM3D<EN> EnumM3D<EN>::
operator << (unsigned int v1) const
{
    return EnumM3D<EN>( BasicEnumM3D::operator <<(v1) );
}

template <typename EN>
inline const EnumM3D<EN> EnumM3D<EN>::
operator >> (unsigned int v1) const
{
    return EnumM3D<EN>( BasicEnumM3D::operator >>(v1) );
}

template <typename EN>
inline bool EnumM3D<EN>::
operator == (const MagicVar &v1) const
{
    return BasicEnumM3D::operator ==(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator != (const MagicVar &v1) const
{
    return BasicEnumM3D::operator !=(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator == (EN v1) const
{
    return BasicEnumM3D::operator ==(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator == (const EnumM<EN> &ot) const
{
    return BasicEnumM3D::operator ==(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator == (const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::operator ==(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator != (EN v1) const
{
    return BasicEnumM3D::operator !=(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator != (const EnumM<EN> &ot) const
{
    return BasicEnumM3D::operator !=(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator != (const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::operator !=(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator < (EN v1) const
{
    return BasicEnumM3D::operator <(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator < (const EnumM<EN> &ot) const
{
    return BasicEnumM3D::operator <(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator < (const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::operator <(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator <= (EN v1) const
{
    return BasicEnumM3D::operator <=(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator <= (const EnumM<EN> &ot) const
{
    return BasicEnumM3D::operator <=(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator <= (const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::operator <=(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator > (EN v1) const
{
    return BasicEnumM3D::operator >(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator > (const EnumM<EN> &ot) const
{
    return BasicEnumM3D::operator >(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator > (const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::operator >(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator >= (EN v1) const
{
    return BasicEnumM3D::operator >=(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator >= (const EnumM<EN> &ot) const
{
    return BasicEnumM3D::operator >=(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
operator >= (const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::operator >=(ot);
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator = (const MagicVar &ot)
{
    BasicEnumM3D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator = (const EnumM<EN> &ot)
{
    BasicEnumM3D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator = (EN v1)
{
    BasicEnumM3D::operator =(v1);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator = (const EnumM3D<EN> &ot)
{
    BasicEnumM3D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator = (const EnumM2D<EN> &ot)
{
    BasicEnumM3D::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator |= (EN v1)
{
    BasicEnumM3D::operator |=(v1);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator |= (const EnumM<EN> &ot)
{
    BasicEnumM3D::operator |=(ot);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator |= (const EnumM3D<EN> &ot)
{
    BasicEnumM3D::operator |=(ot);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator &= (EN v1)
{
    BasicEnumM3D::operator &=(v1);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator &= (const EnumM<EN> &ot)
{
    BasicEnumM3D::operator &=(ot);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator &= (const EnumM3D<EN> &ot)
{
    BasicEnumM3D::operator &=(ot);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator ^= (EN v1)
{
    BasicEnumM3D::operator ^=(v1);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator ^= (const EnumM<EN> &ot)
{
    BasicEnumM3D::operator ^=(ot);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator ^= (const EnumM3D<EN> &ot)
{
    BasicEnumM3D::operator ^=(ot);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator <<= (unsigned int v1)
{
    BasicEnumM3D::operator <<=(v1);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> &EnumM3D<EN>::
operator >>= (unsigned int v1)
{
    BasicEnumM3D::operator >>=(v1);
    return *this;
}

template <typename EN>
inline EnumM3D<EN>::
operator const IntM3D () const
{
    return BasicEnumM3D::operator const IntM3D ();
}

template <typename EN>
inline StringS EnumM3D<EN>::
GetEnumName() const
{
    return BasicEnumM3D::GetEnumName();
}

template <typename EN>
inline EnumM3D<EN> EnumM3D<EN>::
Slice(int start, int end) const
{
    return BasicEnumM3D::Slice(start, end);
}

template <typename EN>
inline EnumM3DRef<EN> EnumM3D<EN>::
Slice(int start, int end)
{
    BasicEnumM3DRef retVal(BasicEnumM3D::Slice(start, end));
    return retVal;
}

template <typename EN>
inline EnumM3D<EN> EnumM3D<EN>::
Slice(const IntM & start, const IntM & end) const
{
    return BasicEnumM3D::Slice(start, end);
}

template <typename EN>
inline EnumM3DRef<EN> EnumM3D<EN>::
Slice(const IntM & start, const IntM & end)
{
    BasicEnumM3DRef retVal(BasicEnumM3D::Slice(start, end));
    return retVal;
}

template <typename EN>
inline int EnumM3D<EN>::
GetSize(int dim) const
{
    return BasicEnumM3D::GetSize(dim);
}

template <typename EN>
inline void EnumM3D<EN>::
Resize(int dim3, int dim2, int dim1, SV_CONTENT content)
{
    BasicEnumM3D::Resize(typeid(EN), dim3, dim2, dim1, content);
}

template <typename EN>
inline void EnumM3D<EN>::
Resize(int dim3, int dim2, int dim1, int val, SV_CONTENT content)
{
    BasicEnumM3D::Resize(typeid(EN), dim3, dim2, dim1, val, content);
}

template <typename EN>
inline void EnumM3D<EN>::
Resize(int dim3, int dim2, int dim1, const EnumM<EN> &ot, SV_CONTENT content)
{
    BasicEnumM3D::Resize(typeid(EN), dim3, dim2, dim1, ot, content);
}

template <typename EN>
inline void EnumM3D<EN>::
ResizeDimension(int dim, int size, SV_CONTENT content)
{
    BasicEnumM3D::ResizeDimension(typeid(EN), dim, size, content);
}

template <typename EN>
inline void EnumM3D<EN>::
ResizeDimension(int dim, int size, const EnumS<EN> &val, SV_CONTENT content)
{
    BasicEnumM3D::ResizeDimension(typeid(EN), dim, size, val, content);
}

template <typename EN>
inline void EnumM3D<EN>::
SetValue(int index2, const EnumM2D<EN> &val)
{
    BasicEnumM3D::SetValue(index2, val);
}

template <typename EN>
inline void EnumM3D<EN>::
SetValue(int index2, int index1, const EnumM1D<EN> &val)
{
    BasicEnumM3D::SetValue(index2, index1, val);
}

template <typename EN>
inline void EnumM3D<EN>::
SetValue(int index3, int index2, int index1, const EnumM<EN> &val)
{
    BasicEnumM3D::SetValue(index3, index2, index1, val);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyEqual(EN v1) const
{
    return BasicEnumM3D::AnyEqual(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::AnyEqual(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyEqual(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::AnyEqual(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
AllNotEqual(EN v1) const
{
    return BasicEnumM3D::AllNotEqual(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
AllNotEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
AllNotEqual(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyLess(EN v1) const
{
    return BasicEnumM3D::AnyLess(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyLess(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::AnyLess(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyLess(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::AnyLess(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyLessOrEqual(EN v1) const
{
    return BasicEnumM3D::AnyLessOrEqual(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyLessOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyLessOrEqual(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyGreater(EN v1) const
{
    return BasicEnumM3D::AnyGreater(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyGreater(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::AnyGreater(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyGreater(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::AnyGreater(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyGreaterOrEqual(EN v1) const
{
    return BasicEnumM3D::AnyGreaterOrEqual(v1);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyGreaterOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline bool EnumM3D<EN>::
AnyGreaterOrEqual(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
Equal(EN v1) const
{
    return BasicEnumM3D::Equal(v1);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
Equal(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::Equal(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
Equal(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::Equal(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
NotEqual(EN v1) const
{
    return BasicEnumM3D::NotEqual(v1);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
NotEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::NotEqual(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
NotEqual(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::NotEqual(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
Less(EN v1) const
{
    return BasicEnumM3D::Less(v1);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
Less(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::Less(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
Less(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::Less(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
LessOrEqual(EN v1) const
{
    return BasicEnumM3D::LessOrEqual(v1);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
LessOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::LessOrEqual(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
LessOrEqual(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::LessOrEqual(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
Greater(EN v1) const
{
    return BasicEnumM3D::Greater(v1);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
Greater(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::Greater(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
Greater(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::Greater(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
GreaterOrEqual(EN v1) const
{
    return BasicEnumM3D::GreaterOrEqual(v1);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
GreaterOrEqual(const EnumM<EN> &ot) const
{
    return BasicEnumM3D::GreaterOrEqual(ot);
}

template <typename EN>
inline const BoolM3D EnumM3D<EN>::
GreaterOrEqual(const EnumM3D<EN> &ot) const
{
    return BasicEnumM3D::GreaterOrEqual(ot);
}

template <typename EN>
inline void EnumM3D<EN>::
LoadedSitesAssign(const EnumM3D<EN> &ot)
{
    BasicEnumM3D::LoadedSitesAssign(ot);              
}

template <typename EN>
inline EN EnumM3D<EN>::
GetScalarValue() const
{
    return EN( BasicEnumM3D::GetScalarValue() );
}

// *****************************************************************************
// EnumSLIter template implementation

template <typename EN>
inline EnumSLIter<EN>::
EnumSLIter() : BasicEnumSLIter()
{
    // Nothing to do
}

template <typename EN>
inline EnumSLIter<EN>::
EnumSLIter(const EnumSLIter<EN> &ot) : BasicEnumSLIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline EnumSLIter<EN>::
EnumSLIter(const BasicEnumSLIter &ot) : BasicEnumSLIter(ot)
{
    // Nothing to do
}

template <typename EN>
inline EnumSLIter<EN>::
~EnumSLIter()
{
    // Nothing to do
}

template <typename EN>
inline EnumSLIter<EN> &EnumSLIter<EN>::
operator ++ ()
{
    BasicEnumSLIter::operator ++();
    return *this;
}

template <typename EN>
inline EnumSLIter<EN> &EnumSLIter<EN>::
operator += (int v1)
{
    BasicEnumSLIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline EnumSLIter<EN> &EnumSLIter<EN>::
operator -- ()
{
    BasicEnumSLIter::operator --();
    return *this;
}

template <typename EN>
inline EnumSLIter<EN> &EnumSLIter<EN>::
operator -= (int v1)
{
    BasicEnumSLIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool EnumSLIter<EN>::
operator == (const EnumSLIter &ot) const
{
    return BasicEnumSLIter::operator ==(ot);
}

template <typename EN>
inline bool EnumSLIter<EN>::
operator != (const EnumSLIter & ot) const
{
    return BasicEnumSLIter::operator!=(ot);
}


template <typename EN>
inline EnumSLIter<EN> &EnumSLIter<EN>::
operator = (const EnumSLIter<EN> &ot)
{
    BasicEnumSLIter::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumSLIter<EN> &EnumSLIter<EN>::
operator = (EnumSL<EN> &s1d)
{
    BasicEnumSLIter::operator =(s1d);
    return *this;
}

template <typename EN>
inline EnumSLIter<EN> &EnumSLIter<EN>::
operator = (const EnumSL<EN> &s1d)
{
    BasicEnumSLIter::operator =(s1d);
    return *this;
}

template <typename EN>
inline EN &EnumSLIter<EN>::
operator * ()
{
    return *reinterpret_cast<EN*>( &( BasicEnumSLIter::operator *() ) );
}

template <typename EN>
inline EN EnumSLIter<EN>::
operator * () const
{
    return static_cast<EN>( BasicEnumSLIter::operator *() );
}

template <typename EN>
inline void EnumSLIter<EN>::
Begin()
{
    BasicEnumSLIter::Begin();
}

template <typename EN>
inline void EnumSLIter<EN>::
RBegin()
{
    BasicEnumSLIter::RBegin();
}

template <typename EN>
inline bool EnumSLIter<EN>::
End() const
{
    return BasicEnumSLIter::End();
}

template <typename EN>
inline bool EnumSLIter<EN>::
REnd() const
{
    return BasicEnumSLIter::REnd();
}

// *****************************************************************************
// EnumSL template implementation


template <typename EN>
inline EnumSL<EN>::
EnumSL() : BasicEnumSL( typeid(EN) )
{
    // Nothing to do
}

template <typename EN>
inline EnumSL<EN>::
EnumSL(int size) : BasicEnumSL( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline EnumSL<EN>::
EnumSL(int size, EN val) : BasicEnumSL( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline EnumSL<EN>::
EnumSL(const MagicVar &mv) : BasicEnumSL( mv )
{
    // Nothing to do
}

template <typename EN>
inline EnumSL<EN>::
EnumSL(const EnumSL<EN> &ot) : BasicEnumSL( ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumSL<EN>::
EnumSL(const BasicEnumSL &val) : BasicEnumSL( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumSL<EN>::
~EnumSL()
{
    // Nothing to do
}

template <typename EN>
inline EN &EnumSL<EN>::
operator [] (int off)
{
    return *(reinterpret_cast<EN*>( &BasicEnumSL::operator [](off) ) );
}

template <typename EN>
inline const EN EnumSL<EN>::
operator [] (int off) const
{
    return static_cast<EN>( BasicEnumSL::operator [](off) );
}

template<typename EN>
const EnumSL<EN> EnumSL<EN>::
operator + (EN ot) const
{
    return BasicEnumSL::operator +((int)ot);
}

template<typename EN>
const EnumSL<EN> EnumSL<EN>::
operator + (const EnumSL & ot) const
{
    return BasicEnumSL::operator +(ot);
}

template<typename EN>
const EnumSL<EN> EnumSL<EN>::
operator - (EN ot) const
{
    return BasicEnumSL::operator -((int)ot);
}

template<typename EN>
const EnumSL<EN> EnumSL<EN>::
operator - (const EnumSL & ot) const
{
    return BasicEnumSL::operator -(ot);
}

template <typename EN>
inline bool EnumSL<EN>::
operator == (const MagicVar &v1) const
{
    return BasicEnumSL::operator ==(v1);
}

template <typename EN>
inline bool EnumSL<EN>::
operator != (const MagicVar &v1) const
{
    return BasicEnumSL::operator !=(v1);
}

template <typename EN>
inline bool EnumSL<EN>::
operator == (EN v1) const
{
    return BasicEnumSL::operator ==(v1);
}

template <typename EN>
inline bool EnumSL<EN>::
operator == (const EnumSL<EN> &ot) const
{
    return BasicEnumSL::operator ==(ot);
}

template <typename EN>
inline bool EnumSL<EN>::
operator != (EN v1) const
{
    return BasicEnumSL::operator !=(v1);
}

template <typename EN>
inline bool EnumSL<EN>::
operator != (const EnumSL<EN> &ot) const
{
    return BasicEnumSL::operator !=(ot);
}

template <typename EN>
inline bool EnumSL<EN>::
operator < (EN v1) const
{
    return BasicEnumSL::operator <(v1);
}

template <typename EN>
inline bool EnumSL<EN>::
operator < (const EnumSL<EN> &ot) const
{
    return BasicEnumSL::operator <(ot);
}

template <typename EN>
inline bool EnumSL<EN>::
operator <= (EN v1) const
{
    return BasicEnumSL::operator <=(v1);
}

template <typename EN>
inline bool EnumSL<EN>::
operator <= (const EnumSL<EN> &ot) const
{
    return BasicEnumSL::operator <=(ot);
}

template <typename EN>
inline bool EnumSL<EN>::
operator > (EN v1) const
{
    return BasicEnumSL::operator >(v1);
}

template <typename EN>
inline bool EnumSL<EN>::
operator > (const EnumSL<EN> &ot) const
{
    return BasicEnumSL::operator >(ot);
}
template <typename EN>
inline bool EnumSL<EN>::
operator >= (EN v1) const
{
    return BasicEnumSL::operator >=(v1);
}

template <typename EN>
inline bool EnumSL<EN>::
operator >= (const EnumSL<EN> &ot) const
{
    return BasicEnumSL::operator >=(ot);
}

template <typename EN>
inline EnumSL<EN> &EnumSL<EN>::
operator = (const MagicVar &ot)
{
    BasicEnumSL::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumSL<EN> &EnumSL<EN>::
operator = (EN v1)
{
    BasicEnumSL::operator =(v1);
    return *this;
}

template <typename EN>
inline EnumSL<EN> &EnumSL<EN>::
operator = (const EnumSL<EN> &ot)
{
    BasicEnumSL::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumSL<EN> &EnumSL<EN>::
operator -= (const EnumSL<EN> &ot)
{
    BasicEnumSL::operator -=(ot);
    return *this;
}

template <typename EN>
inline EnumSL<EN> &EnumSL<EN>::
operator -= (EN ot)
{
    BasicEnumSL::operator -=((int)ot);
    return *this;
}

template <typename EN>
inline EnumSL<EN> &EnumSL<EN>::
operator += (const EnumSL<EN> &ot)
{
    BasicEnumSL::operator +=(ot);
    return *this;
}

template <typename EN>
inline EnumSL<EN> &EnumSL<EN>::
operator += (EN ot)
{
    BasicEnumSL::operator +=((int)ot);
    return *this;
}

template <typename EN>
inline void EnumSL<EN>::
Erase()
{
    BasicEnumSL::Erase();
}

template <typename EN>
inline bool EnumSL<EN>::
Empty() const
{
    return BasicEnumSL::Empty();
}

template <typename EN>
inline const EnumS<EN> EnumSL<EN>::
Back() const
{
    return EnumS<EN> ( BasicEnumSL::Back() );
}

template <typename EN>
inline const EnumS<EN> EnumSL<EN>::
PopBack()
{
    return EnumS<EN> ( BasicEnumSL::PopBack() );
}

template <typename EN>
inline void EnumSL<EN>::
PushBack(const EnumSL<EN> & ot)
{
    BasicEnumSL::PushBack(typeid(EN), ot);
}

template <typename EN>
inline void EnumSL<EN>::
PushBack(EN ot)
{
    BasicEnumSL::PushBack(typeid(EN), ot);
}

template <typename EN>
inline const EnumS<EN> EnumSL<EN>::
Front() const
{
    return EnumS<EN> ( BasicEnumSL::Front() );
}

template <typename EN>
inline const EnumS<EN> EnumSL<EN>::
PopFront()
{
    return EnumS<EN> ( BasicEnumSL::PopFront() );
}

template <typename EN>
inline void EnumSL<EN>::
PushFront(const EnumSL<EN> & ot)
{
    BasicEnumSL::PushFront(typeid(EN), ot);
}

template <typename EN>
inline void EnumSL<EN>::
PushFront(EN ot)
{
    BasicEnumSL::PushFront(typeid(EN), ot);
}

template <typename EN>
inline const IntS EnumSL<EN>::
Find(const EnumS<EN> & ot, int pos) const
{
    return BasicEnumSL::Find(ot,pos);
}

template <typename EN>
inline const IntS EnumSL<EN>::
RFind(const EnumS<EN> & ot, int pos) const
{
    return BasicEnumSL::RFind(ot,pos);
}

template <typename EN>
inline const IntS EnumSL<EN>::
Count(const EnumS<EN> & ot) const
{
    return BasicEnumSL::Count(ot);
}

template <typename EN>
inline void EnumSL<EN>::
AscendingSort(bool remove_redundants)
{
    BasicEnumSL::AscendingSort(remove_redundants);
}

template <typename EN>
inline void EnumSL<EN>::
DescendingSort(bool remove_redundants)
{
    BasicEnumSL::DescendingSort(remove_redundants);
}

template <typename EN>
inline EnumSL<EN>::
operator const IntSL () const
{
    return BasicEnumSL::operator const IntSL ();
}

template <typename EN>
inline StringS EnumSL<EN>::
GetEnumName() const
{
    return BasicEnumSL::GetEnumName();
}

template <typename EN>
inline int EnumSL<EN>::
GetSize() const
{
    return BasicEnumSL::GetSize();
}

template <typename EN>
inline void EnumSL<EN>::
Resize(int size)
{
    BasicEnumSL::Resize(typeid(EN), size);
}

template <typename EN>
inline void EnumSL<EN>::
Resize(int size, EN val)
{
    BasicEnumSL::Resize(typeid(EN), size, val);
}

template <typename EN>
inline const EnumSLIter<EN> EnumSL<EN>::
Begin()
{
    return EnumSLIter<EN>( BasicEnumSL::Begin() );
}

template <typename EN>
inline const EnumSLIter<EN> EnumSL<EN>::
Begin() const
{
    return EnumSLIter<EN>( BasicEnumSL::Begin() );
}

template <typename EN>
inline const EnumSLIter<EN> EnumSL<EN>::
RBegin()
{
    return EnumSLIter<EN>( BasicEnumSL::RBegin() );
}

template <typename EN>
inline const EnumSLIter<EN> EnumSL<EN>::
RBegin() const
{
    return EnumSLIter<EN>( BasicEnumSL::RBegin() );
}

template <typename EN>
inline bool EnumSL<EN>::
AnyEqual(EN val) const
{
    return BasicEnumSL::AnyEqual(val);
}

template <typename EN>
inline bool EnumSL<EN>::
AnyEqual(const EnumSL & ot) const
{
    return BasicEnumSL::AnyEqual(ot);
}

template <typename EN>
inline bool EnumSL<EN>::
AllNotEqual(EN val) const
{
    return BasicEnumSL::AllNotEqual(val);
}

template <typename EN>
inline bool EnumSL<EN>::
AllNotEqual(const EnumSL & ot) const
{
    return BasicEnumSL::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumSL<EN>::
AnyLess(EN val) const
{
    return BasicEnumSL::AnyLess(val);
}

template <typename EN>
inline bool EnumSL<EN>::
AnyLess(const EnumSL & ot) const
{
    return BasicEnumSL::AnyLess(ot);
}

template <typename EN>
inline bool EnumSL<EN>::
AnyLessOrEqual(EN val) const
{
    return BasicEnumSL::AnyLessOrEqual(val);
}

template <typename EN>
inline bool EnumSL<EN>::
AnyLessOrEqual(const EnumSL & ot) const
{
    return BasicEnumSL::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumSL<EN>::
AnyGreater(EN val) const
{
    return BasicEnumSL::AnyGreater(val);
}

template <typename EN>
inline bool EnumSL<EN>::
AnyGreater(const EnumSL & ot) const
{
    return BasicEnumSL::AnyGreater(ot);
}

template <typename EN>
inline bool EnumSL<EN>::
AnyGreaterOrEqual(EN val) const
{
    return BasicEnumSL::AnyGreaterOrEqual(val);
}

template <typename EN>
inline bool EnumSL<EN>::
AnyGreaterOrEqual(const EnumSL & ot) const
{
    return BasicEnumSL::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline EN EnumSL<EN>::
GetScalarValue() const
{
    return EN( BasicEnumSL::GetScalarValue() );
}


// *****************************************************************************
// EnumML template implementation


template <typename EN>
inline EnumML<EN>::
EnumML() : BasicEnumML( typeid(EN) )
{
    // Nothing to do
}

template <typename EN>
inline EnumML<EN>::
EnumML(int size) : BasicEnumML( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline EnumML<EN>::
EnumML(int size, EN val) : BasicEnumML( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline EnumML<EN>::
EnumML(const MagicVar &mv) : BasicEnumML( mv )
{
    // Nothing to do
}

template <typename EN>
inline EnumML<EN>::
EnumML(int size, const EnumM<EN> &ot) : BasicEnumML( typeid(EN), size, ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumML<EN>::
EnumML(const EnumSL<EN> &ot) : BasicEnumML( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumML<EN>::
EnumML(const EnumML<EN> &ot) : BasicEnumML( ot )
{
    // Nothing to do
}

template <typename EN>
inline EnumML<EN>::
EnumML(const BasicEnumML &val) : BasicEnumML( typeid(EN), val )
{
    // Nothing to do
}

template <typename EN>
inline EnumML<EN>::
~EnumML()
{
    // Nothing to do
}

template <typename EN>
inline const EnumM<EN> EnumML<EN>::
operator [] (int off) const
{
    return BasicEnumML::operator [](off);
}

template <typename EN>
inline EnumSLRef<EN> EnumML<EN>::
operator [] (SITE site)
{
    BasicEnumSLRef retVal(BasicEnumML::operator [](site));
    return retVal;
}

template <typename EN>
inline const EnumSL<EN> EnumML<EN>::
operator [] (SITE site) const
{
    return BasicEnumML::operator [](site);
}

template<typename EN>
inline const EnumML<EN> EnumML<EN>::
operator + (EN ot) const
{
    return BasicEnumML::operator +((int)ot);
}

template<typename EN>
inline const EnumML<EN> EnumML<EN>::
operator + (const EnumM<EN> & ot) const
{
    return BasicEnumML::operator +(ot);
}

template<typename EN>
inline const EnumML<EN> EnumML<EN>::
operator + (const EnumSL<EN> & ot) const
{
    return BasicEnumML::operator +(ot);
}

template<typename EN>
inline const EnumML<EN> EnumML<EN>::
operator + (const EnumML & ot) const
{
    return BasicEnumML::operator +(ot);
}

template<typename EN>
inline const EnumML<EN> EnumML<EN>::
operator - (EN ot) const
{
    return BasicEnumML::operator -((int)ot);
}

template<typename EN>
inline const EnumML<EN> EnumML<EN>::
operator - (const EnumM<EN> & ot) const
{
    return BasicEnumML::operator -(ot);
}

template<typename EN>
inline const EnumML<EN> EnumML<EN>::
operator - (const EnumSL<EN> & ot) const
{
    return BasicEnumML::operator -(ot);
}

template<typename EN>
inline const EnumML<EN> EnumML<EN>::
operator - (const EnumML & ot) const
{
    return BasicEnumML::operator -(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator == (const MagicVar &v1) const
{
    return BasicEnumML::operator ==(v1);
}

template <typename EN>
inline bool EnumML<EN>::
operator != (const MagicVar &v1) const
{
    return BasicEnumML::operator !=(v1);
}

template <typename EN>
inline bool EnumML<EN>::
operator == (EN v1) const
{
    return BasicEnumML::operator ==(v1);
}

template <typename EN>
inline bool EnumML<EN>::
operator == (const EnumML<EN> &ot) const
{
    return BasicEnumML::operator ==(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator == (const EnumSL<EN> &ot) const
{
    return BasicEnumML::operator ==(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator != (EN v1) const
{
    return BasicEnumML::operator !=(v1);
}

template <typename EN>
inline bool EnumML<EN>::
operator != (const EnumML<EN> &ot) const
{
    return BasicEnumML::operator !=(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator != (const EnumSL<EN> &ot) const
{
    return BasicEnumML::operator !=(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator < (EN v1) const
{
    return BasicEnumML::operator <(v1);
}

template <typename EN>
inline bool EnumML<EN>::
operator < (const EnumML<EN> &ot) const
{
    return BasicEnumML::operator <(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator < (const EnumSL<EN> &ot) const
{
    return BasicEnumML::operator <(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator <= (EN v1) const
{
    return BasicEnumML::operator <=(v1);
}

template <typename EN>
inline bool EnumML<EN>::
operator <= (const EnumML<EN> &ot) const
{
    return BasicEnumML::operator <=(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator <= (const EnumSL<EN> &ot) const
{
    return BasicEnumML::operator <=(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator > (EN v1) const
{
    return BasicEnumML::operator >(v1);
}

template <typename EN>
inline bool EnumML<EN>::
operator > (const EnumML<EN> &ot) const
{
    return BasicEnumML::operator >(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator > (const EnumSL<EN> &ot) const
{
    return BasicEnumML::operator >(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator >= (EN v1) const
{
    return BasicEnumML::operator >=(v1);
}

template <typename EN>
inline bool EnumML<EN>::
operator >= (const EnumML<EN> &ot) const
{
    return BasicEnumML::operator >=(ot);
}

template <typename EN>
inline bool EnumML<EN>::
operator >= (const EnumSL<EN> &ot) const
{
    return BasicEnumML::operator >=(ot);
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator = (const MagicVar &ot)
{
    BasicEnumML::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator = (const EnumM<EN> &ot)
{
    BasicEnumML::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator = (EN v1)
{
    BasicEnumML::operator =(v1);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator = (const EnumML<EN> &ot)
{
    BasicEnumML::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator = (const EnumSL<EN> &ot)
{
    BasicEnumML::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator -= (const EnumSL<EN> &ot)
{
    BasicEnumML::operator -=(ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator -= (const EnumML<EN> &ot)
{
    BasicEnumML::operator -=(ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator -= (const EnumM<EN> &ot)
{
    BasicEnumML::operator -=(ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator -= (EN ot)
{
    BasicEnumML::operator -=((int)ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator += (const EnumSL<EN> &ot)
{
    BasicEnumML::operator +=(ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator += (const EnumML<EN> &ot)
{
    BasicEnumML::operator +=(ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator += (const EnumM<EN> &ot)
{
    BasicEnumML::operator +=(ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> &EnumML<EN>::
operator += (EN ot)
{
    BasicEnumML::operator +=((int)ot);
    return *this;
}

template <typename EN>
inline void EnumML<EN>::
Erase()
{
    BasicEnumML::Erase();
}

template <typename EN>
inline const BoolM EnumML<EN>::
Empty() const
{
    return BasicEnumML::Empty();
}

template <typename EN>
inline const EnumM<EN> EnumML<EN>::
Back() const
{
    return EnumM<EN> ( BasicEnumML::Back() );
}

template <typename EN>
inline const EnumM<EN> EnumML<EN>::
PopBack()
{
    return EnumM<EN> ( BasicEnumML::PopBack() );
}

template <typename EN>
inline void EnumML<EN>::
PushBack(const EnumM<EN> & ot)
{
    BasicEnumML::PushBack(typeid(EN), ot);
}

template <typename EN>
inline void EnumML<EN>::
PushBack(const EnumSL<EN> & ot)
{
    BasicEnumML::PushBack(typeid(EN), ot);
}

template <typename EN>
inline void EnumML<EN>::
PushBack(const EnumML<EN> & ot)
{
    BasicEnumML::PushBack(typeid(EN), ot);
}

template <typename EN>
inline void EnumML<EN>::
PushBack(EN ot)
{
    BasicEnumML::PushBack(typeid(EN), ot);
}

template <typename EN>
inline const EnumM<EN> EnumML<EN>::
Front() const
{
    return EnumM<EN> ( BasicEnumML::Front() );
}

template <typename EN>
inline const EnumM<EN> EnumML<EN>::
PopFront()
{
    return EnumM<EN> ( BasicEnumML::PopFront() );
}

template <typename EN>
inline void EnumML<EN>::
PushFront(const EnumM<EN> & ot)
{
    BasicEnumML::PushFront(typeid(EN), ot);
}

template <typename EN>
inline void EnumML<EN>::
PushFront(const EnumSL<EN> & ot)
{
    BasicEnumML::PushFront(typeid(EN), ot);
}

template <typename EN>
inline void EnumML<EN>::
PushFront(const EnumML<EN> & ot)
{
    BasicEnumML::PushFront(typeid(EN), ot);
}

template <typename EN>
inline void EnumML<EN>::
PushFront(EN ot)
{
    BasicEnumML::PushFront(typeid(EN), ot);
}

template <typename EN>
inline const IntM EnumML<EN>::
Find(const EnumM<EN> & ot, const IntM & pos) const
{
    return BasicEnumML::Find(ot,pos);
}

template <typename EN>
inline const IntM EnumML<EN>::
Find(const EnumM<EN> & ot) const
{
    return BasicEnumML::Find(ot);
}

template <typename EN>
inline const IntM EnumML<EN>::
RFind(const EnumM<EN> & ot, const IntM & pos) const
{
    return BasicEnumML::RFind(ot,pos);
}

template <typename EN>
inline const IntM EnumML<EN>::
RFind(const EnumM<EN> & ot) const
{
    return BasicEnumML::RFind(ot);
}

template <typename EN>
inline const IntM EnumML<EN>::
Count(const EnumM<EN> & ot) const
{
    return BasicEnumML::Count(ot);
}

template <typename EN>
inline void EnumML<EN>::
AscendingSort(bool remove_redundants)
{
    BasicEnumML::AscendingSort(remove_redundants);
}

template <typename EN>
inline void EnumML<EN>::
DescendingSort(bool remove_redundants)
{
    BasicEnumML::DescendingSort(remove_redundants);
}

template <typename EN>
inline EnumML<EN>::
operator const IntML () const
{
    return BasicEnumML::operator const IntML ();
}

template <typename EN>
inline StringS EnumML<EN>::
GetEnumName() const
{
    return BasicEnumML::GetEnumName();
}

template <typename EN>
inline const IntM EnumML<EN>::
GetSize() const
{
    return BasicEnumML::GetSize();
}

template <typename EN>
inline void EnumML<EN>::
Resize(int size)
{
    BasicEnumML::Resize(typeid(EN), size);
}

template <typename EN>
inline void EnumML<EN>::
Resize(int size, EN val)
{
    BasicEnumML::Resize(typeid(EN), size, val);
}

template <typename EN>
inline void EnumML<EN>::
Resize(int size, const EnumM<EN> &ot)
{
    BasicEnumML::Resize(typeid(EN), size, ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyEqual(EN ot) const
{
    return BasicEnumML::AnyEqual(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyEqual(const EnumML<EN> &ot) const
{
    return BasicEnumML::AnyEqual(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyEqual(const EnumSL<EN> &ot) const
{
    return BasicEnumML::AnyEqual(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AllNotEqual(const EnumML<EN> &ot) const
{
    return BasicEnumML::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AllNotEqual(EN ot) const
{
    return BasicEnumML::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AllNotEqual(const EnumSL<EN> &ot) const
{
    return BasicEnumML::AllNotEqual(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyLess(EN ot) const
{
    return BasicEnumML::AnyLess(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyLess(const EnumML<EN> &ot) const
{
    return BasicEnumML::AnyLess(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyLess(const EnumSL<EN> &ot) const
{
    return BasicEnumML::AnyLess(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyLessOrEqual(EN ot) const
{
    return BasicEnumML::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyLessOrEqual(const EnumML<EN> &ot) const
{
    return BasicEnumML::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyLessOrEqual(const EnumSL<EN> &ot) const
{
    return BasicEnumML::AnyLessOrEqual(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyGreater(EN ot) const
{
    return BasicEnumML::AnyGreater(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyGreater(const EnumML<EN> &ot) const
{
    return BasicEnumML::AnyGreater(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyGreater(const EnumSL<EN> &ot) const
{
    return BasicEnumML::AnyGreater(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyGreaterOrEqual(EN ot) const
{
    return BasicEnumML::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyGreaterOrEqual(const EnumML<EN> &ot) const
{
    return BasicEnumML::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline bool EnumML<EN>::
AnyGreaterOrEqual(const EnumSL<EN> &ot) const
{
    return BasicEnumML::AnyGreaterOrEqual(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
Equal(const EnumML<EN> &ot) const
{
    return BasicEnumML::Equal(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
Equal(const EnumSL<EN> &ot) const
{
    return BasicEnumML::Equal(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
NotEqual(const EnumML<EN> &ot) const
{
    return BasicEnumML::NotEqual(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
NotEqual(const EnumSL<EN> &ot) const
{
    return BasicEnumML::NotEqual(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
Less(const EnumML<EN> &ot) const
{
    return BasicEnumML::Less(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
Less(const EnumSL<EN> &ot) const
{
    return BasicEnumML::Less(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
LessOrEqual(const EnumML<EN> &ot) const
{
    return BasicEnumML::LessOrEqual(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
LessOrEqual(const EnumSL<EN> &ot) const
{
    return BasicEnumML::LessOrEqual(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
Greater(const EnumML<EN> &ot) const
{
    return BasicEnumML::Greater(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
Greater(const EnumSL<EN> &ot) const
{
    return BasicEnumML::Greater(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
GreaterOrEqual(const EnumML<EN> &ot) const
{
    return BasicEnumML::GreaterOrEqual(ot);
}

template <typename EN>
inline const BoolM EnumML<EN>::
GreaterOrEqual(const EnumSL<EN> &ot) const
{
    return BasicEnumML::GreaterOrEqual(ot);
}

template <typename EN>
inline void EnumML<EN>::
LoadedSitesAssign(const EnumML<EN> &ot)
{
    BasicEnumML::LoadedSitesAssign(ot);              
}

template <typename EN>
inline EN EnumML<EN>::
GetScalarValue() const
{
    return EN( BasicEnumML::GetScalarValue() );
}

// *****************************************************************************
// Begin ArrayOf template implementation




// *****************************************************************************
// Begin RWArrayOfEnumSIter template implementation
// *****************************************************************************

template <typename EN>
inline RWArrayOfEnumSIter<EN>::
RWArrayOfEnumSIter( const RWArrayOfBasicEnumSIter & ot ) : RWArrayOfBasicEnumSIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumSIter<EN>::
RWArrayOfEnumSIter() : RWArrayOfBasicEnumSIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumSIter<EN>::
RWArrayOfEnumSIter(const RWArrayOfEnumSIter & ot) : RWArrayOfBasicEnumSIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumSIter<EN>::
~RWArrayOfEnumSIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumSIter<EN> & RWArrayOfEnumSIter<EN>::
operator ++ ()
{
    RWArrayOfBasicEnumSIter::operator ++();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumSIter<EN> & RWArrayOfEnumSIter<EN>::
operator += (int v1)
{
    RWArrayOfBasicEnumSIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumSIter<EN> & RWArrayOfEnumSIter<EN>::
operator -- ()
{
    RWArrayOfBasicEnumSIter::operator --();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumSIter<EN> & RWArrayOfEnumSIter<EN>::
operator -= (int v1)
{
    RWArrayOfBasicEnumSIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWArrayOfEnumSIter<EN>::
operator == (const RWArrayOfEnumSIter & ot) const
{
    return RWArrayOfBasicEnumSIter::operator ==(ot);
}

template <typename EN>
inline bool RWArrayOfEnumSIter<EN>::
operator != (const RWArrayOfEnumSIter & ot) const
{
    return RWArrayOfBasicEnumSIter::operator !=(ot);
}

template <typename EN>
inline RWArrayOfEnumSIter<EN> & RWArrayOfEnumSIter<EN>::
operator = (const RWArrayOfEnumSIter & ot)
{
    RWArrayOfBasicEnumSIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumSIter<EN> & RWArrayOfEnumSIter<EN>::
operator = (ArrayOfEnumS<EN> & ot)
{
    RWArrayOfBasicEnumSIter::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumS<EN> & RWArrayOfEnumSIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumS<EN>*>( &RWArrayOfBasicEnumSIter::operator *() ) );
}

template <typename EN>
inline const EnumS<EN> RWArrayOfEnumSIter<EN>::
operator * () const
{
    return EnumS<EN>( RWArrayOfBasicEnumSIter::operator *() );
}

template <typename EN>
inline void RWArrayOfEnumSIter<EN>::
Begin()
{
    RWArrayOfBasicEnumSIter::Begin();
}

template <typename EN>
inline void RWArrayOfEnumSIter<EN>::
RBegin()
{
    RWArrayOfBasicEnumSIter::RBegin();
}

template <typename EN>
inline bool RWArrayOfEnumSIter<EN>::
End() const
{
    return RWArrayOfBasicEnumSIter::End();
}

template <typename EN>
inline bool RWArrayOfEnumSIter<EN>::
REnd() const
{
    return RWArrayOfBasicEnumSIter::REnd();
}

// *****************************************************************************
// End RWArrayOfEnumSIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RArrayOfEnumSIter template implementation
// *****************************************************************************

template <typename EN>
inline RArrayOfEnumSIter<EN>::
RArrayOfEnumSIter( const RArrayOfBasicEnumSIter & ot ) : RArrayOfBasicEnumSIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumSIter<EN>::
RArrayOfEnumSIter() : RArrayOfBasicEnumSIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumSIter<EN>::
RArrayOfEnumSIter(const RArrayOfEnumSIter & ot) : RArrayOfBasicEnumSIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumSIter<EN>::
RArrayOfEnumSIter(const RWArrayOfEnumSIter<EN> & ot) : RArrayOfBasicEnumSIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumSIter<EN>::
~RArrayOfEnumSIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumSIter<EN> & RArrayOfEnumSIter<EN>::
operator ++ ()
{
    RArrayOfBasicEnumSIter::operator ++();
    return *this;
}

template <typename EN>
inline RArrayOfEnumSIter<EN> & RArrayOfEnumSIter<EN>::
operator += (int v1)
{
    RArrayOfBasicEnumSIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RArrayOfEnumSIter<EN> & RArrayOfEnumSIter<EN>::
operator -- ()
{
    RArrayOfBasicEnumSIter::operator --();
    return *this;
}

template <typename EN>
inline RArrayOfEnumSIter<EN> & RArrayOfEnumSIter<EN>::
operator -= (int v1)
{
    RArrayOfBasicEnumSIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RArrayOfEnumSIter<EN>::
operator == (const RArrayOfEnumSIter & ot) const
{
    return RArrayOfBasicEnumSIter::operator ==(ot);
}

template <typename EN>
inline bool RArrayOfEnumSIter<EN>::
operator != (const RArrayOfEnumSIter & ot) const
{
    return RArrayOfBasicEnumSIter::operator !=(ot);
}

template <typename EN>
inline RArrayOfEnumSIter<EN> & RArrayOfEnumSIter<EN>::
operator = (const RArrayOfEnumSIter & ot)
{
    RArrayOfBasicEnumSIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumSIter<EN> & RArrayOfEnumSIter<EN>::
operator = (const RWArrayOfEnumSIter<EN> & ot)
{
    RArrayOfBasicEnumSIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumSIter<EN> & RArrayOfEnumSIter<EN>::
operator = (const ArrayOfEnumS<EN> & ot)
{
    RArrayOfBasicEnumSIter::operator =(ot);
    return *this;
}

template <typename EN>
inline const EnumS<EN> RArrayOfEnumSIter<EN>::
operator * () const
{
    return EnumS<EN>( RArrayOfBasicEnumSIter::operator *() );
}

template <typename EN>
inline void RArrayOfEnumSIter<EN>::
Begin()
{
    RArrayOfBasicEnumSIter::Begin();
}

template <typename EN>
inline void RArrayOfEnumSIter<EN>::
RBegin()
{
    RArrayOfBasicEnumSIter::RBegin();
}

template <typename EN>
inline bool RArrayOfEnumSIter<EN>::
End() const
{
    return RArrayOfBasicEnumSIter::End();
}

template <typename EN>
inline bool RArrayOfEnumSIter<EN>::
REnd() const
{
    return RArrayOfBasicEnumSIter::REnd();
}

// *****************************************************************************
// End RArrayOfEnumSIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin ArrayOfEnumS template implementation
// *****************************************************************************

template <typename EN>
inline ArrayOfEnumS<EN>::
ArrayOfEnumS( const ArrayOfBasicEnumS & ot ) : ArrayOfBasicEnumS( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS<EN>::
ArrayOfEnumS(int size) : ArrayOfBasicEnumS( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS<EN>::
ArrayOfEnumS(int size, const EnumS<EN> &val) : ArrayOfBasicEnumS( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS<EN>::
ArrayOfEnumS(const MagicVar & ot) : ArrayOfBasicEnumS( typeid(EN), static_cast<const ArrayOfEnumS&>(ot) )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS<EN>::
ArrayOfEnumS(ArrayOfEnumS & ot) : ArrayOfBasicEnumS( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS<EN>::
ArrayOfEnumS(const ArrayOfEnumS & ot) : ArrayOfBasicEnumS( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS<EN>::
~ArrayOfEnumS()
{
    // Nothing to do
}

template <typename EN>
inline EnumS<EN> & ArrayOfEnumS<EN>::
operator [] (int v1)
{
    return *(reinterpret_cast<EnumS<EN>*>( &ArrayOfBasicEnumS::operator [](v1) ) );
}

template <typename EN>
inline const EnumS<EN> ArrayOfEnumS<EN>::
operator [] (int v1) const
{
    return EnumS<EN>( ArrayOfBasicEnumS::operator [](v1) );
}

template <typename EN>
inline bool ArrayOfEnumS<EN>::
operator == (const MagicVar & ot) const
{
    return ArrayOfBasicEnumS::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS<EN>::
operator != (const MagicVar & ot) const
{
    return ArrayOfBasicEnumS::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumS<EN>::
operator == (const EnumS<EN> & ot) const
{
    return ArrayOfBasicEnumS::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS<EN>::
operator == (const ArrayOfEnumS & ot) const
{
    return ArrayOfBasicEnumS::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS<EN>::
operator != (const EnumS<EN> & ot) const
{
    return ArrayOfBasicEnumS::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumS<EN>::
operator != (const ArrayOfEnumS & ot) const
{
    return ArrayOfBasicEnumS::operator !=(ot);
}

template <typename EN>
inline ArrayOfEnumS<EN> & ArrayOfEnumS<EN>::
operator = (const MagicVar & ot)
{
    ArrayOfBasicEnumS::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS<EN> & ArrayOfEnumS<EN>::
operator = (const EnumS<EN> & ot)
{
    ArrayOfBasicEnumS::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS<EN> & ArrayOfEnumS<EN>::
operator = (ArrayOfEnumS & ot)
{
    ArrayOfBasicEnumS::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS<EN> & ArrayOfEnumS<EN>::
operator = (const ArrayOfEnumS & ot)
{
    ArrayOfBasicEnumS::operator =(ot);
    return *this;
}

template <typename EN>
inline void ArrayOfEnumS<EN>::
SetFixedType(SV_TYPE type)
{
    ArrayOfBasicEnumS::SetFixedType(type);
}

template <typename EN>
inline SV_TYPE ArrayOfEnumS<EN>::
GetArrayType () const
{
    return ArrayOfBasicEnumS::GetArrayType();
}

template <typename EN>
inline void ArrayOfEnumS<EN>::
SetFixedConfig(SV_CONFIG config)
{
    ArrayOfBasicEnumS::SetFixedConfig(config);
}

template <typename EN>
inline SV_CONFIG ArrayOfEnumS<EN>::
GetArrayConfig () const
{
    return ArrayOfBasicEnumS::GetArrayConfig();
}

template <typename EN>
inline const ArrayOfEnumS<EN> ArrayOfEnumS<EN>::
Slice(int start, int end) const
{
    return ArrayOfEnumS<EN>( ArrayOfBasicEnumS::Slice(start, end) );
}

template <typename EN>
inline ArrayOfEnumS<EN> ArrayOfEnumS<EN>::
Slice(int start, int end)
{
    return ArrayOfEnumS<EN>( ArrayOfBasicEnumS::Slice(start, end) );
}

template <typename EN>
inline int ArrayOfEnumS<EN>::
GetSize() const
{
    return ArrayOfBasicEnumS::GetSize();
}

template <typename EN>
inline void ArrayOfEnumS<EN>::
Resize(int size, SV_CONTENT content)
{
    ArrayOfBasicEnumS::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void ArrayOfEnumS<EN>::
Resize(int size, const EnumS<EN> &val, SV_CONTENT content)
{
    ArrayOfBasicEnumS::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline const RWArrayOfEnumSIter<EN> ArrayOfEnumS<EN>::
Begin()
{
    return RWArrayOfEnumSIter<EN>( ArrayOfBasicEnumS::Begin() );
}

template <typename EN>
inline const RArrayOfEnumSIter<EN> ArrayOfEnumS<EN>::
Begin() const
{
    return RArrayOfEnumSIter<EN>( ArrayOfBasicEnumS::Begin() );
}

template <typename EN>
inline const RWArrayOfEnumSIter<EN> ArrayOfEnumS<EN>::
RBegin()
{
    return RWArrayOfEnumSIter<EN>( ArrayOfBasicEnumS::RBegin() );
}

template <typename EN>
inline const RArrayOfEnumSIter<EN> ArrayOfEnumS<EN>::
RBegin() const
{
    return RArrayOfEnumSIter<EN>( ArrayOfBasicEnumS::RBegin() );
}

template <typename EN>
inline bool ArrayOfEnumS<EN>::
AnyEqual(const EnumS<EN> & ot) const
{
    return ArrayOfBasicEnumS::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS<EN>::
AnyEqual(const ArrayOfEnumS & ot) const
{
    return ArrayOfBasicEnumS::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS<EN>::
AllNotEqual(const EnumS<EN> & ot) const
{
    return ArrayOfBasicEnumS::AllNotEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS<EN>::
AllNotEqual(const ArrayOfEnumS & ot) const
{
    return ArrayOfBasicEnumS::AllNotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS<EN>::
Equal(const EnumS<EN> & ot) const
{
    return ArrayOfBasicEnumS::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS<EN>::
Equal(const ArrayOfEnumS & ot) const
{
    return ArrayOfBasicEnumS::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS<EN>::
NotEqual(const EnumS<EN> & ot) const
{
    return ArrayOfBasicEnumS::NotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS<EN>::
NotEqual(const ArrayOfEnumS & ot) const
{
    return ArrayOfBasicEnumS::NotEqual(ot);
}

// *****************************************************************************
// End ArrayOfEnumS template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RWArrayOfEnumMIter template implementation
// *****************************************************************************

template <typename EN>
inline RWArrayOfEnumMIter<EN>::
RWArrayOfEnumMIter( const RWArrayOfBasicEnumMIter & ot ) : RWArrayOfBasicEnumMIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumMIter<EN>::
RWArrayOfEnumMIter() : RWArrayOfBasicEnumMIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumMIter<EN>::
RWArrayOfEnumMIter(const RWArrayOfEnumMIter & ot) : RWArrayOfBasicEnumMIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumMIter<EN>::
~RWArrayOfEnumMIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumMIter<EN> & RWArrayOfEnumMIter<EN>::
operator ++ ()
{
    RWArrayOfBasicEnumMIter::operator ++();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumMIter<EN> & RWArrayOfEnumMIter<EN>::
operator += (int v1)
{
    RWArrayOfBasicEnumMIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumMIter<EN> & RWArrayOfEnumMIter<EN>::
operator -- ()
{
    RWArrayOfBasicEnumMIter::operator --();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumMIter<EN> & RWArrayOfEnumMIter<EN>::
operator -= (int v1)
{
    RWArrayOfBasicEnumMIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWArrayOfEnumMIter<EN>::
operator == (const RWArrayOfEnumMIter & ot) const
{
    return RWArrayOfBasicEnumMIter::operator ==(ot);
}

template <typename EN>
inline bool RWArrayOfEnumMIter<EN>::
operator != (const RWArrayOfEnumMIter & ot) const
{
    return RWArrayOfBasicEnumMIter::operator !=(ot);
}

template <typename EN>
inline RWArrayOfEnumMIter<EN> & RWArrayOfEnumMIter<EN>::
operator = (const RWArrayOfEnumMIter & ot)
{
    RWArrayOfBasicEnumMIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumMIter<EN> & RWArrayOfEnumMIter<EN>::
operator = (ArrayOfEnumM<EN> & ot)
{
    RWArrayOfBasicEnumMIter::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM<EN> & RWArrayOfEnumMIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumM<EN>*>( &RWArrayOfBasicEnumMIter::operator *() ) );
}

template <typename EN>
inline const EnumM<EN> RWArrayOfEnumMIter<EN>::
operator * () const
{
    return EnumM<EN>( RWArrayOfBasicEnumMIter::operator *() );
}

template <typename EN>
inline void RWArrayOfEnumMIter<EN>::
Begin()
{
    RWArrayOfBasicEnumMIter::Begin();
}

template <typename EN>
inline void RWArrayOfEnumMIter<EN>::
RBegin()
{
    RWArrayOfBasicEnumMIter::RBegin();
}

template <typename EN>
inline bool RWArrayOfEnumMIter<EN>::
End() const
{
    return RWArrayOfBasicEnumMIter::End();
}

template <typename EN>
inline bool RWArrayOfEnumMIter<EN>::
REnd() const
{
    return RWArrayOfBasicEnumMIter::REnd();
}

// *****************************************************************************
// End RWArrayOfEnumMIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RArrayOfEnumMIter template implementation
// *****************************************************************************

template <typename EN>
inline RArrayOfEnumMIter<EN>::
RArrayOfEnumMIter( const RArrayOfBasicEnumMIter & ot ) : RArrayOfBasicEnumMIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumMIter<EN>::
RArrayOfEnumMIter() : RArrayOfBasicEnumMIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumMIter<EN>::
RArrayOfEnumMIter(const RArrayOfEnumMIter & ot) : RArrayOfBasicEnumMIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumMIter<EN>::
RArrayOfEnumMIter(const RWArrayOfEnumMIter<EN> & ot) : RArrayOfBasicEnumMIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumMIter<EN>::
~RArrayOfEnumMIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumMIter<EN> & RArrayOfEnumMIter<EN>::
operator ++ ()
{
    RArrayOfBasicEnumMIter::operator ++();
    return *this;
}

template <typename EN>
inline RArrayOfEnumMIter<EN> & RArrayOfEnumMIter<EN>::
operator += (int v1)
{
    RArrayOfBasicEnumMIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RArrayOfEnumMIter<EN> & RArrayOfEnumMIter<EN>::
operator -- ()
{
    RArrayOfBasicEnumMIter::operator --();
    return *this;
}

template <typename EN>
inline RArrayOfEnumMIter<EN> & RArrayOfEnumMIter<EN>::
operator -= (int v1)
{
    RArrayOfBasicEnumMIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RArrayOfEnumMIter<EN>::
operator == (const RArrayOfEnumMIter & ot) const
{
    return RArrayOfBasicEnumMIter::operator ==(ot);
}

template <typename EN>
inline bool RArrayOfEnumMIter<EN>::
operator != (const RArrayOfEnumMIter & ot) const
{
    return RArrayOfBasicEnumMIter::operator !=(ot);
}

template <typename EN>
inline RArrayOfEnumMIter<EN> & RArrayOfEnumMIter<EN>::
operator = (const RArrayOfEnumMIter & ot)
{
    RArrayOfBasicEnumMIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumMIter<EN> & RArrayOfEnumMIter<EN>::
operator = (const RWArrayOfEnumMIter<EN> & ot)
{
    RArrayOfBasicEnumMIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumMIter<EN> & RArrayOfEnumMIter<EN>::
operator = (const ArrayOfEnumM<EN> & ot)
{
    RArrayOfBasicEnumMIter::operator =(ot);
    return *this;
}

template <typename EN>
inline const EnumM<EN> RArrayOfEnumMIter<EN>::
operator * () const
{
    return EnumM<EN>( RArrayOfBasicEnumMIter::operator *() );
}

template <typename EN>
inline void RArrayOfEnumMIter<EN>::
Begin()
{
    RArrayOfBasicEnumMIter::Begin();
}

template <typename EN>
inline void RArrayOfEnumMIter<EN>::
RBegin()
{
    RArrayOfBasicEnumMIter::RBegin();
}

template <typename EN>
inline bool RArrayOfEnumMIter<EN>::
End() const
{
    return RArrayOfBasicEnumMIter::End();
}

template <typename EN>
inline bool RArrayOfEnumMIter<EN>::
REnd() const
{
    return RArrayOfBasicEnumMIter::REnd();
}

// *****************************************************************************
// End RArrayOfEnumMIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin ArrayOfEnumM template implementation
// *****************************************************************************

template <typename EN>
inline ArrayOfEnumM<EN>::
ArrayOfEnumM( const ArrayOfBasicEnumM & ot ) : ArrayOfBasicEnumM( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM<EN>::
ArrayOfEnumM(int size) : ArrayOfBasicEnumM( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM<EN>::
ArrayOfEnumM(int size, const EnumM<EN> &val) : ArrayOfBasicEnumM( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM<EN>::
ArrayOfEnumM(const MagicVar & ot) : ArrayOfBasicEnumM( typeid(EN), static_cast<const ArrayOfEnumM&>(ot) )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM<EN>::
ArrayOfEnumM(ArrayOfEnumM & ot) : ArrayOfBasicEnumM( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM<EN>::
ArrayOfEnumM(const ArrayOfEnumM & ot) : ArrayOfBasicEnumM( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM<EN>::
~ArrayOfEnumM()
{
    // Nothing to do
}

template <typename EN>
inline EnumM<EN> & ArrayOfEnumM<EN>::
operator [] (int v1)
{
    return *(reinterpret_cast<EnumM<EN>*>( &ArrayOfBasicEnumM::operator [](v1) ) );
}

template <typename EN>
inline const EnumM<EN> ArrayOfEnumM<EN>::
operator [] (int v1) const
{
    return EnumM<EN>( ArrayOfBasicEnumM::operator [](v1) );
}

template <typename EN>
inline bool ArrayOfEnumM<EN>::
operator == (const MagicVar & ot) const
{
    return ArrayOfBasicEnumM::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM<EN>::
operator != (const MagicVar & ot) const
{
    return ArrayOfBasicEnumM::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumM<EN>::
operator == (const EnumM<EN> & ot) const
{
    return ArrayOfBasicEnumM::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM<EN>::
operator == (const ArrayOfEnumM & ot) const
{
    return ArrayOfBasicEnumM::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM<EN>::
operator != (const EnumM<EN> & ot) const
{
    return ArrayOfBasicEnumM::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumM<EN>::
operator != (const ArrayOfEnumM & ot) const
{
    return ArrayOfBasicEnumM::operator !=(ot);
}

template <typename EN>
inline ArrayOfEnumM<EN> & ArrayOfEnumM<EN>::
operator = (const MagicVar & ot)
{
    ArrayOfBasicEnumM::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM<EN> & ArrayOfEnumM<EN>::
operator = (const EnumM<EN> & ot)
{
    ArrayOfBasicEnumM::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM<EN> & ArrayOfEnumM<EN>::
operator = (ArrayOfEnumM & ot)
{
    ArrayOfBasicEnumM::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM<EN> & ArrayOfEnumM<EN>::
operator = (const ArrayOfEnumM & ot)
{
    ArrayOfBasicEnumM::operator =(ot);
    return *this;
}

template <typename EN>
inline void ArrayOfEnumM<EN>::
SetFixedType(SV_TYPE type)
{
    ArrayOfBasicEnumM::SetFixedType(type);
}

template <typename EN>
inline SV_TYPE ArrayOfEnumM<EN>::
GetArrayType () const
{
    return ArrayOfBasicEnumM::GetArrayType();
}

template <typename EN>
inline void ArrayOfEnumM<EN>::
SetFixedConfig(SV_CONFIG config)
{
    ArrayOfBasicEnumM::SetFixedConfig(config);
}

template <typename EN>
inline SV_CONFIG ArrayOfEnumM<EN>::
GetArrayConfig () const
{
    return ArrayOfBasicEnumM::GetArrayConfig();
}

template <typename EN>
inline const ArrayOfEnumM<EN> ArrayOfEnumM<EN>::
Slice(int start, int end) const
{
    return ArrayOfEnumM<EN>( ArrayOfBasicEnumM::Slice(start, end) );
}

template <typename EN>
inline ArrayOfEnumM<EN> ArrayOfEnumM<EN>::
Slice(int start, int end)
{
    return ArrayOfEnumM<EN>( ArrayOfBasicEnumM::Slice(start, end) );
}

template <typename EN>
inline int ArrayOfEnumM<EN>::
GetSize() const
{
    return ArrayOfBasicEnumM::GetSize();
}

template <typename EN>
inline void ArrayOfEnumM<EN>::
Resize(int size, SV_CONTENT content)
{
    ArrayOfBasicEnumM::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void ArrayOfEnumM<EN>::
Resize(int size, const EnumM<EN> &val, SV_CONTENT content)
{
    ArrayOfBasicEnumM::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline const RWArrayOfEnumMIter<EN> ArrayOfEnumM<EN>::
Begin()
{
    return RWArrayOfEnumMIter<EN>( ArrayOfBasicEnumM::Begin() );
}

template <typename EN>
inline const RArrayOfEnumMIter<EN> ArrayOfEnumM<EN>::
Begin() const
{
    return RArrayOfEnumMIter<EN>( ArrayOfBasicEnumM::Begin() );
}

template <typename EN>
inline const RWArrayOfEnumMIter<EN> ArrayOfEnumM<EN>::
RBegin()
{
    return RWArrayOfEnumMIter<EN>( ArrayOfBasicEnumM::RBegin() );
}

template <typename EN>
inline const RArrayOfEnumMIter<EN> ArrayOfEnumM<EN>::
RBegin() const
{
    return RArrayOfEnumMIter<EN>( ArrayOfBasicEnumM::RBegin() );
}

template <typename EN>
inline bool ArrayOfEnumM<EN>::
AnyEqual(const EnumM<EN> & ot) const
{
    return ArrayOfBasicEnumM::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM<EN>::
AnyEqual(const ArrayOfEnumM & ot) const
{
    return ArrayOfBasicEnumM::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM<EN>::
AllNotEqual(const EnumM<EN> & ot) const
{
    return ArrayOfBasicEnumM::AllNotEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM<EN>::
AllNotEqual(const ArrayOfEnumM & ot) const
{
    return ArrayOfBasicEnumM::AllNotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM<EN>::
Equal(const EnumM<EN> & ot) const
{
    return ArrayOfBasicEnumM::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM<EN>::
Equal(const ArrayOfEnumM & ot) const
{
    return ArrayOfBasicEnumM::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM<EN>::
NotEqual(const EnumM<EN> & ot) const
{
    return ArrayOfBasicEnumM::NotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM<EN>::
NotEqual(const ArrayOfEnumM & ot) const
{
    return ArrayOfBasicEnumM::NotEqual(ot);
}

// *****************************************************************************
// End ArrayOfEnumM template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RWArrayOfEnumS1DIter template implementation
// *****************************************************************************

template <typename EN>
inline RWArrayOfEnumS1DIter<EN>::
RWArrayOfEnumS1DIter( const RWArrayOfBasicEnumS1DIter & ot ) : RWArrayOfBasicEnumS1DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS1DIter<EN>::
RWArrayOfEnumS1DIter() : RWArrayOfBasicEnumS1DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS1DIter<EN>::
RWArrayOfEnumS1DIter(const RWArrayOfEnumS1DIter & ot) : RWArrayOfBasicEnumS1DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS1DIter<EN>::
~RWArrayOfEnumS1DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS1DIter<EN> & RWArrayOfEnumS1DIter<EN>::
operator ++ ()
{
    RWArrayOfBasicEnumS1DIter::operator ++();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS1DIter<EN> & RWArrayOfEnumS1DIter<EN>::
operator += (int v1)
{
    RWArrayOfBasicEnumS1DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS1DIter<EN> & RWArrayOfEnumS1DIter<EN>::
operator -- ()
{
    RWArrayOfBasicEnumS1DIter::operator --();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS1DIter<EN> & RWArrayOfEnumS1DIter<EN>::
operator -= (int v1)
{
    RWArrayOfBasicEnumS1DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWArrayOfEnumS1DIter<EN>::
operator == (const RWArrayOfEnumS1DIter & ot) const
{
    return RWArrayOfBasicEnumS1DIter::operator ==(ot);
}

template <typename EN>
inline bool RWArrayOfEnumS1DIter<EN>::
operator != (const RWArrayOfEnumS1DIter & ot) const
{
    return RWArrayOfBasicEnumS1DIter::operator !=(ot);
}

template <typename EN>
inline RWArrayOfEnumS1DIter<EN> & RWArrayOfEnumS1DIter<EN>::
operator = (const RWArrayOfEnumS1DIter & ot)
{
    RWArrayOfBasicEnumS1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS1DIter<EN> & RWArrayOfEnumS1DIter<EN>::
operator = (ArrayOfEnumS1D<EN> & ot)
{
    RWArrayOfBasicEnumS1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumS1D<EN> & RWArrayOfEnumS1DIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumS1D<EN>*>( &RWArrayOfBasicEnumS1DIter::operator *() ) );
}

template <typename EN>
inline const EnumS1D<EN> RWArrayOfEnumS1DIter<EN>::
operator * () const
{
    return EnumS1D<EN>( RWArrayOfBasicEnumS1DIter::operator *() );
}

template <typename EN>
inline void RWArrayOfEnumS1DIter<EN>::
Begin()
{
    RWArrayOfBasicEnumS1DIter::Begin();
}

template <typename EN>
inline void RWArrayOfEnumS1DIter<EN>::
RBegin()
{
    RWArrayOfBasicEnumS1DIter::RBegin();
}

template <typename EN>
inline bool RWArrayOfEnumS1DIter<EN>::
End() const
{
    return RWArrayOfBasicEnumS1DIter::End();
}

template <typename EN>
inline bool RWArrayOfEnumS1DIter<EN>::
REnd() const
{
    return RWArrayOfBasicEnumS1DIter::REnd();
}

// *****************************************************************************
// End RWArrayOfEnumS1DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RArrayOfEnumS1DIter template implementation
// *****************************************************************************

template <typename EN>
inline RArrayOfEnumS1DIter<EN>::
RArrayOfEnumS1DIter( const RArrayOfBasicEnumS1DIter & ot ) : RArrayOfBasicEnumS1DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS1DIter<EN>::
RArrayOfEnumS1DIter() : RArrayOfBasicEnumS1DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS1DIter<EN>::
RArrayOfEnumS1DIter(const RArrayOfEnumS1DIter & ot) : RArrayOfBasicEnumS1DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS1DIter<EN>::
RArrayOfEnumS1DIter(const RWArrayOfEnumS1DIter<EN> & ot) : RArrayOfBasicEnumS1DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS1DIter<EN>::
~RArrayOfEnumS1DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS1DIter<EN> & RArrayOfEnumS1DIter<EN>::
operator ++ ()
{
    RArrayOfBasicEnumS1DIter::operator ++();
    return *this;
}

template <typename EN>
inline RArrayOfEnumS1DIter<EN> & RArrayOfEnumS1DIter<EN>::
operator += (int v1)
{
    RArrayOfBasicEnumS1DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RArrayOfEnumS1DIter<EN> & RArrayOfEnumS1DIter<EN>::
operator -- ()
{
    RArrayOfBasicEnumS1DIter::operator --();
    return *this;
}

template <typename EN>
inline RArrayOfEnumS1DIter<EN> & RArrayOfEnumS1DIter<EN>::
operator -= (int v1)
{
    RArrayOfBasicEnumS1DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RArrayOfEnumS1DIter<EN>::
operator == (const RArrayOfEnumS1DIter & ot) const
{
    return RArrayOfBasicEnumS1DIter::operator ==(ot);
}

template <typename EN>
inline bool RArrayOfEnumS1DIter<EN>::
operator != (const RArrayOfEnumS1DIter & ot) const
{
    return RArrayOfBasicEnumS1DIter::operator !=(ot);
}

template <typename EN>
inline RArrayOfEnumS1DIter<EN> & RArrayOfEnumS1DIter<EN>::
operator = (const RArrayOfEnumS1DIter & ot)
{
    RArrayOfBasicEnumS1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumS1DIter<EN> & RArrayOfEnumS1DIter<EN>::
operator = (const RWArrayOfEnumS1DIter<EN> & ot)
{
    RArrayOfBasicEnumS1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumS1DIter<EN> & RArrayOfEnumS1DIter<EN>::
operator = (const ArrayOfEnumS1D<EN> & ot)
{
    RArrayOfBasicEnumS1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline const EnumS1D<EN> RArrayOfEnumS1DIter<EN>::
operator * () const
{
    return EnumS1D<EN>( RArrayOfBasicEnumS1DIter::operator *() );
}

template <typename EN>
inline void RArrayOfEnumS1DIter<EN>::
Begin()
{
    RArrayOfBasicEnumS1DIter::Begin();
}

template <typename EN>
inline void RArrayOfEnumS1DIter<EN>::
RBegin()
{
    RArrayOfBasicEnumS1DIter::RBegin();
}

template <typename EN>
inline bool RArrayOfEnumS1DIter<EN>::
End() const
{
    return RArrayOfBasicEnumS1DIter::End();
}

template <typename EN>
inline bool RArrayOfEnumS1DIter<EN>::
REnd() const
{
    return RArrayOfBasicEnumS1DIter::REnd();
}

// *****************************************************************************
// End RArrayOfEnumS1DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin ArrayOfEnumS1D template implementation
// *****************************************************************************

template <typename EN>
inline ArrayOfEnumS1D<EN>::
ArrayOfEnumS1D( const ArrayOfBasicEnumS1D & ot ) : ArrayOfBasicEnumS1D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS1D<EN>::
ArrayOfEnumS1D(int size) : ArrayOfBasicEnumS1D( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS1D<EN>::
ArrayOfEnumS1D(int size, const EnumS1D<EN> &val) : ArrayOfBasicEnumS1D( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS1D<EN>::
ArrayOfEnumS1D(const MagicVar & ot) : ArrayOfBasicEnumS1D( typeid(EN), static_cast<const ArrayOfEnumS1D&>(ot) )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS1D<EN>::
ArrayOfEnumS1D(ArrayOfEnumS1D & ot) : ArrayOfBasicEnumS1D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS1D<EN>::
ArrayOfEnumS1D(const ArrayOfEnumS1D & ot) : ArrayOfBasicEnumS1D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS1D<EN>::
~ArrayOfEnumS1D()
{
    // Nothing to do
}

template <typename EN>
inline EnumS1D<EN> & ArrayOfEnumS1D<EN>::
operator [] (int v1)
{
    return *(reinterpret_cast<EnumS1D<EN>*>( &ArrayOfBasicEnumS1D::operator [](v1) ) );
}

template <typename EN>
inline const EnumS1D<EN> ArrayOfEnumS1D<EN>::
operator [] (int v1) const
{
    return EnumS1D<EN>( ArrayOfBasicEnumS1D::operator [](v1) );
}

template <typename EN>
inline bool ArrayOfEnumS1D<EN>::
operator == (const MagicVar & ot) const
{
    return ArrayOfBasicEnumS1D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS1D<EN>::
operator != (const MagicVar & ot) const
{
    return ArrayOfBasicEnumS1D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumS1D<EN>::
operator == (const EnumS1D<EN> & ot) const
{
    return ArrayOfBasicEnumS1D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS1D<EN>::
operator == (const ArrayOfEnumS1D & ot) const
{
    return ArrayOfBasicEnumS1D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS1D<EN>::
operator != (const EnumS1D<EN> & ot) const
{
    return ArrayOfBasicEnumS1D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumS1D<EN>::
operator != (const ArrayOfEnumS1D & ot) const
{
    return ArrayOfBasicEnumS1D::operator !=(ot);
}

template <typename EN>
inline ArrayOfEnumS1D<EN> & ArrayOfEnumS1D<EN>::
operator = (const MagicVar & ot)
{
    ArrayOfBasicEnumS1D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS1D<EN> & ArrayOfEnumS1D<EN>::
operator = (const EnumS1D<EN> & ot)
{
    ArrayOfBasicEnumS1D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS1D<EN> & ArrayOfEnumS1D<EN>::
operator = (ArrayOfEnumS1D & ot)
{
    ArrayOfBasicEnumS1D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS1D<EN> & ArrayOfEnumS1D<EN>::
operator = (const ArrayOfEnumS1D & ot)
{
    ArrayOfBasicEnumS1D::operator =(ot);
    return *this;
}

template <typename EN>
inline void ArrayOfEnumS1D<EN>::
SetFixedType(SV_TYPE type)
{
    ArrayOfBasicEnumS1D::SetFixedType(type);
}

template <typename EN>
inline SV_TYPE ArrayOfEnumS1D<EN>::
GetArrayType () const
{
    return ArrayOfBasicEnumS1D::GetArrayType();
}

template <typename EN>
inline void ArrayOfEnumS1D<EN>::
SetFixedConfig(SV_CONFIG config)
{
    ArrayOfBasicEnumS1D::SetFixedConfig(config);
}

template <typename EN>
inline SV_CONFIG ArrayOfEnumS1D<EN>::
GetArrayConfig () const
{
    return ArrayOfBasicEnumS1D::GetArrayConfig();
}

template <typename EN>
inline const ArrayOfEnumS1D<EN> ArrayOfEnumS1D<EN>::
Slice(int start, int end) const
{
    return ArrayOfEnumS1D<EN>( ArrayOfBasicEnumS1D::Slice(start, end) );
}

template <typename EN>
inline ArrayOfEnumS1D<EN> ArrayOfEnumS1D<EN>::
Slice(int start, int end)
{
    return ArrayOfEnumS1D<EN>( ArrayOfBasicEnumS1D::Slice(start, end) );
}

template <typename EN>
inline int ArrayOfEnumS1D<EN>::
GetSize() const
{
    return ArrayOfBasicEnumS1D::GetSize();
}

template <typename EN>
inline void ArrayOfEnumS1D<EN>::
Resize(int size, SV_CONTENT content)
{
    ArrayOfBasicEnumS1D::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void ArrayOfEnumS1D<EN>::
Resize(int size, const EnumS1D<EN> &val, SV_CONTENT content)
{
    ArrayOfBasicEnumS1D::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline const RWArrayOfEnumS1DIter<EN> ArrayOfEnumS1D<EN>::
Begin()
{
    return RWArrayOfEnumS1DIter<EN>( ArrayOfBasicEnumS1D::Begin() );
}

template <typename EN>
inline const RArrayOfEnumS1DIter<EN> ArrayOfEnumS1D<EN>::
Begin() const
{
    return RArrayOfEnumS1DIter<EN>( ArrayOfBasicEnumS1D::Begin() );
}

template <typename EN>
inline const RWArrayOfEnumS1DIter<EN> ArrayOfEnumS1D<EN>::
RBegin()
{
    return RWArrayOfEnumS1DIter<EN>( ArrayOfBasicEnumS1D::RBegin() );
}

template <typename EN>
inline const RArrayOfEnumS1DIter<EN> ArrayOfEnumS1D<EN>::
RBegin() const
{
    return RArrayOfEnumS1DIter<EN>( ArrayOfBasicEnumS1D::RBegin() );
}

template <typename EN>
inline bool ArrayOfEnumS1D<EN>::
AnyEqual(const EnumS1D<EN> & ot) const
{
    return ArrayOfBasicEnumS1D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS1D<EN>::
AnyEqual(const ArrayOfEnumS1D & ot) const
{
    return ArrayOfBasicEnumS1D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS1D<EN>::
AllNotEqual(const EnumS1D<EN> & ot) const
{
    return ArrayOfBasicEnumS1D::AllNotEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS1D<EN>::
AllNotEqual(const ArrayOfEnumS1D & ot) const
{
    return ArrayOfBasicEnumS1D::AllNotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS1D<EN>::
Equal(const EnumS1D<EN> & ot) const
{
    return ArrayOfBasicEnumS1D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS1D<EN>::
Equal(const ArrayOfEnumS1D & ot) const
{
    return ArrayOfBasicEnumS1D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS1D<EN>::
NotEqual(const EnumS1D<EN> & ot) const
{
    return ArrayOfBasicEnumS1D::NotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS1D<EN>::
NotEqual(const ArrayOfEnumS1D & ot) const
{
    return ArrayOfBasicEnumS1D::NotEqual(ot);
}

// *****************************************************************************
// End ArrayOfEnumS1D template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RWArrayOfEnumM1DIter template implementation
// *****************************************************************************

template <typename EN>
inline RWArrayOfEnumM1DIter<EN>::
RWArrayOfEnumM1DIter( const RWArrayOfBasicEnumM1DIter & ot ) : RWArrayOfBasicEnumM1DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM1DIter<EN>::
RWArrayOfEnumM1DIter() : RWArrayOfBasicEnumM1DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM1DIter<EN>::
RWArrayOfEnumM1DIter(const RWArrayOfEnumM1DIter & ot) : RWArrayOfBasicEnumM1DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM1DIter<EN>::
~RWArrayOfEnumM1DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM1DIter<EN> & RWArrayOfEnumM1DIter<EN>::
operator ++ ()
{
    RWArrayOfBasicEnumM1DIter::operator ++();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM1DIter<EN> & RWArrayOfEnumM1DIter<EN>::
operator += (int v1)
{
    RWArrayOfBasicEnumM1DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM1DIter<EN> & RWArrayOfEnumM1DIter<EN>::
operator -- ()
{
    RWArrayOfBasicEnumM1DIter::operator --();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM1DIter<EN> & RWArrayOfEnumM1DIter<EN>::
operator -= (int v1)
{
    RWArrayOfBasicEnumM1DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWArrayOfEnumM1DIter<EN>::
operator == (const RWArrayOfEnumM1DIter & ot) const
{
    return RWArrayOfBasicEnumM1DIter::operator ==(ot);
}

template <typename EN>
inline bool RWArrayOfEnumM1DIter<EN>::
operator != (const RWArrayOfEnumM1DIter & ot) const
{
    return RWArrayOfBasicEnumM1DIter::operator !=(ot);
}

template <typename EN>
inline RWArrayOfEnumM1DIter<EN> & RWArrayOfEnumM1DIter<EN>::
operator = (const RWArrayOfEnumM1DIter & ot)
{
    RWArrayOfBasicEnumM1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM1DIter<EN> & RWArrayOfEnumM1DIter<EN>::
operator = (ArrayOfEnumM1D<EN> & ot)
{
    RWArrayOfBasicEnumM1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM1D<EN> & RWArrayOfEnumM1DIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumM1D<EN>*>( &RWArrayOfBasicEnumM1DIter::operator *() ) );
}

template <typename EN>
inline const EnumM1D<EN> RWArrayOfEnumM1DIter<EN>::
operator * () const
{
    return EnumM1D<EN>( RWArrayOfBasicEnumM1DIter::operator *() );
}

template <typename EN>
inline void RWArrayOfEnumM1DIter<EN>::
Begin()
{
    RWArrayOfBasicEnumM1DIter::Begin();
}

template <typename EN>
inline void RWArrayOfEnumM1DIter<EN>::
RBegin()
{
    RWArrayOfBasicEnumM1DIter::RBegin();
}

template <typename EN>
inline bool RWArrayOfEnumM1DIter<EN>::
End() const
{
    return RWArrayOfBasicEnumM1DIter::End();
}

template <typename EN>
inline bool RWArrayOfEnumM1DIter<EN>::
REnd() const
{
    return RWArrayOfBasicEnumM1DIter::REnd();
}

// *****************************************************************************
// End RWArrayOfEnumM1DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RArrayOfEnumM1DIter template implementation
// *****************************************************************************

template <typename EN>
inline RArrayOfEnumM1DIter<EN>::
RArrayOfEnumM1DIter( const RArrayOfBasicEnumM1DIter & ot ) : RArrayOfBasicEnumM1DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM1DIter<EN>::
RArrayOfEnumM1DIter() : RArrayOfBasicEnumM1DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM1DIter<EN>::
RArrayOfEnumM1DIter(const RArrayOfEnumM1DIter & ot) : RArrayOfBasicEnumM1DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM1DIter<EN>::
RArrayOfEnumM1DIter(const RWArrayOfEnumM1DIter<EN> & ot) : RArrayOfBasicEnumM1DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM1DIter<EN>::
~RArrayOfEnumM1DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM1DIter<EN> & RArrayOfEnumM1DIter<EN>::
operator ++ ()
{
    RArrayOfBasicEnumM1DIter::operator ++();
    return *this;
}

template <typename EN>
inline RArrayOfEnumM1DIter<EN> & RArrayOfEnumM1DIter<EN>::
operator += (int v1)
{
    RArrayOfBasicEnumM1DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RArrayOfEnumM1DIter<EN> & RArrayOfEnumM1DIter<EN>::
operator -- ()
{
    RArrayOfBasicEnumM1DIter::operator --();
    return *this;
}

template <typename EN>
inline RArrayOfEnumM1DIter<EN> & RArrayOfEnumM1DIter<EN>::
operator -= (int v1)
{
    RArrayOfBasicEnumM1DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RArrayOfEnumM1DIter<EN>::
operator == (const RArrayOfEnumM1DIter & ot) const
{
    return RArrayOfBasicEnumM1DIter::operator ==(ot);
}

template <typename EN>
inline bool RArrayOfEnumM1DIter<EN>::
operator != (const RArrayOfEnumM1DIter & ot) const
{
    return RArrayOfBasicEnumM1DIter::operator !=(ot);
}

template <typename EN>
inline RArrayOfEnumM1DIter<EN> & RArrayOfEnumM1DIter<EN>::
operator = (const RArrayOfEnumM1DIter & ot)
{
    RArrayOfBasicEnumM1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumM1DIter<EN> & RArrayOfEnumM1DIter<EN>::
operator = (const RWArrayOfEnumM1DIter<EN> & ot)
{
    RArrayOfBasicEnumM1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumM1DIter<EN> & RArrayOfEnumM1DIter<EN>::
operator = (const ArrayOfEnumM1D<EN> & ot)
{
    RArrayOfBasicEnumM1DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline const EnumM1D<EN> RArrayOfEnumM1DIter<EN>::
operator * () const
{
    return EnumM1D<EN>( RArrayOfBasicEnumM1DIter::operator *() );
}

template <typename EN>
inline void RArrayOfEnumM1DIter<EN>::
Begin()
{
    RArrayOfBasicEnumM1DIter::Begin();
}

template <typename EN>
inline void RArrayOfEnumM1DIter<EN>::
RBegin()
{
    RArrayOfBasicEnumM1DIter::RBegin();
}

template <typename EN>
inline bool RArrayOfEnumM1DIter<EN>::
End() const
{
    return RArrayOfBasicEnumM1DIter::End();
}

template <typename EN>
inline bool RArrayOfEnumM1DIter<EN>::
REnd() const
{
    return RArrayOfBasicEnumM1DIter::REnd();
}

// *****************************************************************************
// End RArrayOfEnumM1DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin ArrayOfEnumM1D template implementation
// *****************************************************************************

template <typename EN>
inline ArrayOfEnumM1D<EN>::
ArrayOfEnumM1D( const ArrayOfBasicEnumM1D & ot ) : ArrayOfBasicEnumM1D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM1D<EN>::
ArrayOfEnumM1D(int size) : ArrayOfBasicEnumM1D( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM1D<EN>::
ArrayOfEnumM1D(int size, const EnumM1D<EN> &val) : ArrayOfBasicEnumM1D( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM1D<EN>::
ArrayOfEnumM1D(const MagicVar & ot) : ArrayOfBasicEnumM1D( typeid(EN), static_cast<const ArrayOfEnumM1D&>(ot) )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM1D<EN>::
ArrayOfEnumM1D(ArrayOfEnumM1D & ot) : ArrayOfBasicEnumM1D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM1D<EN>::
ArrayOfEnumM1D(const ArrayOfEnumM1D & ot) : ArrayOfBasicEnumM1D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM1D<EN>::
~ArrayOfEnumM1D()
{
    // Nothing to do
}

template <typename EN>
inline EnumM1D<EN> & ArrayOfEnumM1D<EN>::
operator [] (int v1)
{
    return *(reinterpret_cast<EnumM1D<EN>*>( &ArrayOfBasicEnumM1D::operator [](v1) ) );
}

template <typename EN>
inline const EnumM1D<EN> ArrayOfEnumM1D<EN>::
operator [] (int v1) const
{
    return EnumM1D<EN>( ArrayOfBasicEnumM1D::operator [](v1) );
}

template <typename EN>
inline bool ArrayOfEnumM1D<EN>::
operator == (const MagicVar & ot) const
{
    return ArrayOfBasicEnumM1D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM1D<EN>::
operator != (const MagicVar & ot) const
{
    return ArrayOfBasicEnumM1D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumM1D<EN>::
operator == (const EnumM1D<EN> & ot) const
{
    return ArrayOfBasicEnumM1D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM1D<EN>::
operator == (const ArrayOfEnumM1D & ot) const
{
    return ArrayOfBasicEnumM1D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM1D<EN>::
operator != (const EnumM1D<EN> & ot) const
{
    return ArrayOfBasicEnumM1D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumM1D<EN>::
operator != (const ArrayOfEnumM1D & ot) const
{
    return ArrayOfBasicEnumM1D::operator !=(ot);
}

template <typename EN>
inline ArrayOfEnumM1D<EN> & ArrayOfEnumM1D<EN>::
operator = (const MagicVar & ot)
{
    ArrayOfBasicEnumM1D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM1D<EN> & ArrayOfEnumM1D<EN>::
operator = (const EnumM1D<EN> & ot)
{
    ArrayOfBasicEnumM1D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM1D<EN> & ArrayOfEnumM1D<EN>::
operator = (ArrayOfEnumM1D & ot)
{
    ArrayOfBasicEnumM1D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM1D<EN> & ArrayOfEnumM1D<EN>::
operator = (const ArrayOfEnumM1D & ot)
{
    ArrayOfBasicEnumM1D::operator =(ot);
    return *this;
}

template <typename EN>
inline void ArrayOfEnumM1D<EN>::
SetFixedType(SV_TYPE type)
{
    ArrayOfBasicEnumM1D::SetFixedType(type);
}

template <typename EN>
inline SV_TYPE ArrayOfEnumM1D<EN>::
GetArrayType () const
{
    return ArrayOfBasicEnumM1D::GetArrayType();
}

template <typename EN>
inline void ArrayOfEnumM1D<EN>::
SetFixedConfig(SV_CONFIG config)
{
    ArrayOfBasicEnumM1D::SetFixedConfig(config);
}

template <typename EN>
inline SV_CONFIG ArrayOfEnumM1D<EN>::
GetArrayConfig () const
{
    return ArrayOfBasicEnumM1D::GetArrayConfig();
}

template <typename EN>
inline const ArrayOfEnumM1D<EN> ArrayOfEnumM1D<EN>::
Slice(int start, int end) const
{
    return ArrayOfEnumM1D<EN>( ArrayOfBasicEnumM1D::Slice(start, end) );
}

template <typename EN>
inline ArrayOfEnumM1D<EN> ArrayOfEnumM1D<EN>::
Slice(int start, int end)
{
    return ArrayOfEnumM1D<EN>( ArrayOfBasicEnumM1D::Slice(start, end) );
}

template <typename EN>
inline int ArrayOfEnumM1D<EN>::
GetSize() const
{
    return ArrayOfBasicEnumM1D::GetSize();
}

template <typename EN>
inline void ArrayOfEnumM1D<EN>::
Resize(int size, SV_CONTENT content)
{
    ArrayOfBasicEnumM1D::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void ArrayOfEnumM1D<EN>::
Resize(int size, const EnumM1D<EN> &val, SV_CONTENT content)
{
    ArrayOfBasicEnumM1D::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline const RWArrayOfEnumM1DIter<EN> ArrayOfEnumM1D<EN>::
Begin()
{
    return RWArrayOfEnumM1DIter<EN>( ArrayOfBasicEnumM1D::Begin() );
}

template <typename EN>
inline const RArrayOfEnumM1DIter<EN> ArrayOfEnumM1D<EN>::
Begin() const
{
    return RArrayOfEnumM1DIter<EN>( ArrayOfBasicEnumM1D::Begin() );
}

template <typename EN>
inline const RWArrayOfEnumM1DIter<EN> ArrayOfEnumM1D<EN>::
RBegin()
{
    return RWArrayOfEnumM1DIter<EN>( ArrayOfBasicEnumM1D::RBegin() );
}

template <typename EN>
inline const RArrayOfEnumM1DIter<EN> ArrayOfEnumM1D<EN>::
RBegin() const
{
    return RArrayOfEnumM1DIter<EN>( ArrayOfBasicEnumM1D::RBegin() );
}

template <typename EN>
inline bool ArrayOfEnumM1D<EN>::
AnyEqual(const EnumM1D<EN> & ot) const
{
    return ArrayOfBasicEnumM1D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM1D<EN>::
AnyEqual(const ArrayOfEnumM1D & ot) const
{
    return ArrayOfBasicEnumM1D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM1D<EN>::
AllNotEqual(const EnumM1D<EN> & ot) const
{
    return ArrayOfBasicEnumM1D::AllNotEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM1D<EN>::
AllNotEqual(const ArrayOfEnumM1D & ot) const
{
    return ArrayOfBasicEnumM1D::AllNotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM1D<EN>::
Equal(const EnumM1D<EN> & ot) const
{
    return ArrayOfBasicEnumM1D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM1D<EN>::
Equal(const ArrayOfEnumM1D & ot) const
{
    return ArrayOfBasicEnumM1D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM1D<EN>::
NotEqual(const EnumM1D<EN> & ot) const
{
    return ArrayOfBasicEnumM1D::NotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM1D<EN>::
NotEqual(const ArrayOfEnumM1D & ot) const
{
    return ArrayOfBasicEnumM1D::NotEqual(ot);
}

// *****************************************************************************
// End ArrayOfEnumM1D template implementation
// *****************************************************************************


// *****************************************************************************
// Begin RWArrayOfEnumS2DIter template implementation
// *****************************************************************************

template <typename EN>
inline RWArrayOfEnumS2DIter<EN>::
RWArrayOfEnumS2DIter( const RWArrayOfBasicEnumS2DIter & ot ) : RWArrayOfBasicEnumS2DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS2DIter<EN>::
RWArrayOfEnumS2DIter() : RWArrayOfBasicEnumS2DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS2DIter<EN>::
RWArrayOfEnumS2DIter(const RWArrayOfEnumS2DIter & ot) : RWArrayOfBasicEnumS2DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS2DIter<EN>::
~RWArrayOfEnumS2DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS2DIter<EN> & RWArrayOfEnumS2DIter<EN>::
operator ++ ()
{
    RWArrayOfBasicEnumS2DIter::operator ++();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS2DIter<EN> & RWArrayOfEnumS2DIter<EN>::
operator += (int v1)
{
    RWArrayOfBasicEnumS2DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS2DIter<EN> & RWArrayOfEnumS2DIter<EN>::
operator -- ()
{
    RWArrayOfBasicEnumS2DIter::operator --();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS2DIter<EN> & RWArrayOfEnumS2DIter<EN>::
operator -= (int v1)
{
    RWArrayOfBasicEnumS2DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWArrayOfEnumS2DIter<EN>::
operator == (const RWArrayOfEnumS2DIter & ot) const
{
    return RWArrayOfBasicEnumS2DIter::operator ==(ot);
}

template <typename EN>
inline bool RWArrayOfEnumS2DIter<EN>::
operator != (const RWArrayOfEnumS2DIter & ot) const
{
    return RWArrayOfBasicEnumS2DIter::operator !=(ot);
}

template <typename EN>
inline RWArrayOfEnumS2DIter<EN> & RWArrayOfEnumS2DIter<EN>::
operator = (const RWArrayOfEnumS2DIter & ot)
{
    RWArrayOfBasicEnumS2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS2DIter<EN> & RWArrayOfEnumS2DIter<EN>::
operator = (ArrayOfEnumS2D<EN> & ot)
{
    RWArrayOfBasicEnumS2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumS2D<EN> & RWArrayOfEnumS2DIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumS2D<EN>*>( &RWArrayOfBasicEnumS2DIter::operator *() ) );
}

template <typename EN>
inline const EnumS2D<EN> RWArrayOfEnumS2DIter<EN>::
operator * () const
{
    return EnumS2D<EN>( RWArrayOfBasicEnumS2DIter::operator *() );
}

template <typename EN>
inline void RWArrayOfEnumS2DIter<EN>::
Begin()
{
    RWArrayOfBasicEnumS2DIter::Begin();
}

template <typename EN>
inline void RWArrayOfEnumS2DIter<EN>::
RBegin()
{
    RWArrayOfBasicEnumS2DIter::RBegin();
}

template <typename EN>
inline bool RWArrayOfEnumS2DIter<EN>::
End() const
{
    return RWArrayOfBasicEnumS2DIter::End();
}

template <typename EN>
inline bool RWArrayOfEnumS2DIter<EN>::
REnd() const
{
    return RWArrayOfBasicEnumS2DIter::REnd();
}

// *****************************************************************************
// End RWArrayOfEnumS2DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RArrayOfEnumS2DIter template implementation
// *****************************************************************************

template <typename EN>
inline RArrayOfEnumS2DIter<EN>::
RArrayOfEnumS2DIter( const RArrayOfBasicEnumS2DIter & ot ) : RArrayOfBasicEnumS2DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS2DIter<EN>::
RArrayOfEnumS2DIter() : RArrayOfBasicEnumS2DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS2DIter<EN>::
RArrayOfEnumS2DIter(const RArrayOfEnumS2DIter & ot) : RArrayOfBasicEnumS2DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS2DIter<EN>::
RArrayOfEnumS2DIter(const RWArrayOfEnumS2DIter<EN> & ot) : RArrayOfBasicEnumS2DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS2DIter<EN>::
~RArrayOfEnumS2DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS2DIter<EN> & RArrayOfEnumS2DIter<EN>::
operator ++ ()
{
    RArrayOfBasicEnumS2DIter::operator ++();
    return *this;
}

template <typename EN>
inline RArrayOfEnumS2DIter<EN> & RArrayOfEnumS2DIter<EN>::
operator += (int v1)
{
    RArrayOfBasicEnumS2DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RArrayOfEnumS2DIter<EN> & RArrayOfEnumS2DIter<EN>::
operator -- ()
{
    RArrayOfBasicEnumS2DIter::operator --();
    return *this;
}

template <typename EN>
inline RArrayOfEnumS2DIter<EN> & RArrayOfEnumS2DIter<EN>::
operator -= (int v1)
{
    RArrayOfBasicEnumS2DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RArrayOfEnumS2DIter<EN>::
operator == (const RArrayOfEnumS2DIter & ot) const
{
    return RArrayOfBasicEnumS2DIter::operator ==(ot);
}

template <typename EN>
inline bool RArrayOfEnumS2DIter<EN>::
operator != (const RArrayOfEnumS2DIter & ot) const
{
    return RArrayOfBasicEnumS2DIter::operator !=(ot);
}

template <typename EN>
inline RArrayOfEnumS2DIter<EN> & RArrayOfEnumS2DIter<EN>::
operator = (const RArrayOfEnumS2DIter & ot)
{
    RArrayOfBasicEnumS2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumS2DIter<EN> & RArrayOfEnumS2DIter<EN>::
operator = (const RWArrayOfEnumS2DIter<EN> & ot)
{
    RArrayOfBasicEnumS2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumS2DIter<EN> & RArrayOfEnumS2DIter<EN>::
operator = (const ArrayOfEnumS2D<EN> & ot)
{
    RArrayOfBasicEnumS2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline const EnumS2D<EN> RArrayOfEnumS2DIter<EN>::
operator * () const
{
    return EnumS2D<EN>( RArrayOfBasicEnumS2DIter::operator *() );
}

template <typename EN>
inline void RArrayOfEnumS2DIter<EN>::
Begin()
{
    RArrayOfBasicEnumS2DIter::Begin();
}

template <typename EN>
inline void RArrayOfEnumS2DIter<EN>::
RBegin()
{
    RArrayOfBasicEnumS2DIter::RBegin();
}

template <typename EN>
inline bool RArrayOfEnumS2DIter<EN>::
End() const
{
    return RArrayOfBasicEnumS2DIter::End();
}

template <typename EN>
inline bool RArrayOfEnumS2DIter<EN>::
REnd() const
{
    return RArrayOfBasicEnumS2DIter::REnd();
}

// *****************************************************************************
// End RArrayOfEnumS2DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin ArrayOfEnumS2D template implementation
// *****************************************************************************

template <typename EN>
inline ArrayOfEnumS2D<EN>::
ArrayOfEnumS2D( const ArrayOfBasicEnumS2D & ot ) : ArrayOfBasicEnumS2D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS2D<EN>::
ArrayOfEnumS2D(int size) : ArrayOfBasicEnumS2D( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS2D<EN>::
ArrayOfEnumS2D(int size, const EnumS2D<EN> &val) : ArrayOfBasicEnumS2D( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS2D<EN>::
ArrayOfEnumS2D(const MagicVar & ot) : ArrayOfBasicEnumS2D( typeid(EN), static_cast<const ArrayOfEnumS2D&>(ot) )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS2D<EN>::
ArrayOfEnumS2D(ArrayOfEnumS2D & ot) : ArrayOfBasicEnumS2D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS2D<EN>::
ArrayOfEnumS2D(const ArrayOfEnumS2D & ot) : ArrayOfBasicEnumS2D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS2D<EN>::
~ArrayOfEnumS2D()
{
    // Nothing to do
}

template <typename EN>
inline EnumS2D<EN> & ArrayOfEnumS2D<EN>::
operator [] (int v1)
{
    return *(reinterpret_cast<EnumS2D<EN>*>( &ArrayOfBasicEnumS2D::operator [](v1) ) );
}

template <typename EN>
inline const EnumS2D<EN> ArrayOfEnumS2D<EN>::
operator [] (int v1) const
{
    return EnumS2D<EN>( ArrayOfBasicEnumS2D::operator [](v1) );
}

template <typename EN>
inline bool ArrayOfEnumS2D<EN>::
operator == (const MagicVar & ot) const
{
    return ArrayOfBasicEnumS2D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS2D<EN>::
operator != (const MagicVar & ot) const
{
    return ArrayOfBasicEnumS2D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumS2D<EN>::
operator == (const EnumS2D<EN> & ot) const
{
    return ArrayOfBasicEnumS2D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS2D<EN>::
operator == (const ArrayOfEnumS2D & ot) const
{
    return ArrayOfBasicEnumS2D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS2D<EN>::
operator != (const EnumS2D<EN> & ot) const
{
    return ArrayOfBasicEnumS2D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumS2D<EN>::
operator != (const ArrayOfEnumS2D & ot) const
{
    return ArrayOfBasicEnumS2D::operator !=(ot);
}

template <typename EN>
inline ArrayOfEnumS2D<EN> & ArrayOfEnumS2D<EN>::
operator = (const MagicVar & ot)
{
    ArrayOfBasicEnumS2D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS2D<EN> & ArrayOfEnumS2D<EN>::
operator = (const EnumS2D<EN> & ot)
{
    ArrayOfBasicEnumS2D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS2D<EN> & ArrayOfEnumS2D<EN>::
operator = (ArrayOfEnumS2D & ot)
{
    ArrayOfBasicEnumS2D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS2D<EN> & ArrayOfEnumS2D<EN>::
operator = (const ArrayOfEnumS2D & ot)
{
    ArrayOfBasicEnumS2D::operator =(ot);
    return *this;
}

template <typename EN>
inline void ArrayOfEnumS2D<EN>::
SetFixedType(SV_TYPE type)
{
    ArrayOfBasicEnumS2D::SetFixedType(type);
}

template <typename EN>
inline SV_TYPE ArrayOfEnumS2D<EN>::
GetArrayType () const
{
    return ArrayOfBasicEnumS2D::GetArrayType();
}

template <typename EN>
inline void ArrayOfEnumS2D<EN>::
SetFixedConfig(SV_CONFIG config)
{
    ArrayOfBasicEnumS2D::SetFixedConfig(config);
}

template <typename EN>
inline SV_CONFIG ArrayOfEnumS2D<EN>::
GetArrayConfig () const
{
    return ArrayOfBasicEnumS2D::GetArrayConfig();
}

template <typename EN>
inline const ArrayOfEnumS2D<EN> ArrayOfEnumS2D<EN>::
Slice(int start, int end) const
{
    return ArrayOfEnumS2D<EN>( ArrayOfBasicEnumS2D::Slice(start, end) );
}

template <typename EN>
inline ArrayOfEnumS2D<EN> ArrayOfEnumS2D<EN>::
Slice(int start, int end)
{
    return ArrayOfEnumS2D<EN>( ArrayOfBasicEnumS2D::Slice(start, end) );
}

template <typename EN>
inline int ArrayOfEnumS2D<EN>::
GetSize() const
{
    return ArrayOfBasicEnumS2D::GetSize();
}

template <typename EN>
inline void ArrayOfEnumS2D<EN>::
Resize(int size, SV_CONTENT content)
{
    ArrayOfBasicEnumS2D::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void ArrayOfEnumS2D<EN>::
Resize(int size, const EnumS2D<EN> &val, SV_CONTENT content)
{
    ArrayOfBasicEnumS2D::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline const RWArrayOfEnumS2DIter<EN> ArrayOfEnumS2D<EN>::
Begin()
{
    return RWArrayOfEnumS2DIter<EN>( ArrayOfBasicEnumS2D::Begin() );
}

template <typename EN>
inline const RArrayOfEnumS2DIter<EN> ArrayOfEnumS2D<EN>::
Begin() const
{
    return RArrayOfEnumS2DIter<EN>( ArrayOfBasicEnumS2D::Begin() );
}

template <typename EN>
inline const RWArrayOfEnumS2DIter<EN> ArrayOfEnumS2D<EN>::
RBegin()
{
    return RWArrayOfEnumS2DIter<EN>( ArrayOfBasicEnumS2D::RBegin() );
}

template <typename EN>
inline const RArrayOfEnumS2DIter<EN> ArrayOfEnumS2D<EN>::
RBegin() const
{
    return RArrayOfEnumS2DIter<EN>( ArrayOfBasicEnumS2D::RBegin() );
}

template <typename EN>
inline bool ArrayOfEnumS2D<EN>::
AnyEqual(const EnumS2D<EN> & ot) const
{
    return ArrayOfBasicEnumS2D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS2D<EN>::
AnyEqual(const ArrayOfEnumS2D & ot) const
{
    return ArrayOfBasicEnumS2D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS2D<EN>::
AllNotEqual(const EnumS2D<EN> & ot) const
{
    return ArrayOfBasicEnumS2D::AllNotEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS2D<EN>::
AllNotEqual(const ArrayOfEnumS2D & ot) const
{
    return ArrayOfBasicEnumS2D::AllNotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS2D<EN>::
Equal(const EnumS2D<EN> & ot) const
{
    return ArrayOfBasicEnumS2D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS2D<EN>::
Equal(const ArrayOfEnumS2D & ot) const
{
    return ArrayOfBasicEnumS2D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS2D<EN>::
NotEqual(const EnumS2D<EN> & ot) const
{
    return ArrayOfBasicEnumS2D::NotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS2D<EN>::
NotEqual(const ArrayOfEnumS2D & ot) const
{
    return ArrayOfBasicEnumS2D::NotEqual(ot);
}

// *****************************************************************************
// End ArrayOfEnumS2D template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RWArrayOfEnumM2DIter template implementation
// *****************************************************************************

template <typename EN>
inline RWArrayOfEnumM2DIter<EN>::
RWArrayOfEnumM2DIter( const RWArrayOfBasicEnumM2DIter & ot ) : RWArrayOfBasicEnumM2DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM2DIter<EN>::
RWArrayOfEnumM2DIter() : RWArrayOfBasicEnumM2DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM2DIter<EN>::
RWArrayOfEnumM2DIter(const RWArrayOfEnumM2DIter & ot) : RWArrayOfBasicEnumM2DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM2DIter<EN>::
~RWArrayOfEnumM2DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM2DIter<EN> & RWArrayOfEnumM2DIter<EN>::
operator ++ ()
{
    RWArrayOfBasicEnumM2DIter::operator ++();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM2DIter<EN> & RWArrayOfEnumM2DIter<EN>::
operator += (int v1)
{
    RWArrayOfBasicEnumM2DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM2DIter<EN> & RWArrayOfEnumM2DIter<EN>::
operator -- ()
{
    RWArrayOfBasicEnumM2DIter::operator --();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM2DIter<EN> & RWArrayOfEnumM2DIter<EN>::
operator -= (int v1)
{
    RWArrayOfBasicEnumM2DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWArrayOfEnumM2DIter<EN>::
operator == (const RWArrayOfEnumM2DIter & ot) const
{
    return RWArrayOfBasicEnumM2DIter::operator ==(ot);
}

template <typename EN>
inline bool RWArrayOfEnumM2DIter<EN>::
operator != (const RWArrayOfEnumM2DIter & ot) const
{
    return RWArrayOfBasicEnumM2DIter::operator !=(ot);
}

template <typename EN>
inline RWArrayOfEnumM2DIter<EN> & RWArrayOfEnumM2DIter<EN>::
operator = (const RWArrayOfEnumM2DIter & ot)
{
    RWArrayOfBasicEnumM2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM2DIter<EN> & RWArrayOfEnumM2DIter<EN>::
operator = (ArrayOfEnumM2D<EN> & ot)
{
    RWArrayOfBasicEnumM2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM2D<EN> & RWArrayOfEnumM2DIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumM2D<EN>*>( &RWArrayOfBasicEnumM2DIter::operator *() ) );
}

template <typename EN>
inline const EnumM2D<EN> RWArrayOfEnumM2DIter<EN>::
operator * () const
{
    return EnumM2D<EN>( RWArrayOfBasicEnumM2DIter::operator *() );
}

template <typename EN>
inline void RWArrayOfEnumM2DIter<EN>::
Begin()
{
    RWArrayOfBasicEnumM2DIter::Begin();
}

template <typename EN>
inline void RWArrayOfEnumM2DIter<EN>::
RBegin()
{
    RWArrayOfBasicEnumM2DIter::RBegin();
}

template <typename EN>
inline bool RWArrayOfEnumM2DIter<EN>::
End() const
{
    return RWArrayOfBasicEnumM2DIter::End();
}

template <typename EN>
inline bool RWArrayOfEnumM2DIter<EN>::
REnd() const
{
    return RWArrayOfBasicEnumM2DIter::REnd();
}

// *****************************************************************************
// End RWArrayOfEnumM2DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RArrayOfEnumM2DIter template implementation
// *****************************************************************************

template <typename EN>
inline RArrayOfEnumM2DIter<EN>::
RArrayOfEnumM2DIter( const RArrayOfBasicEnumM2DIter & ot ) : RArrayOfBasicEnumM2DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM2DIter<EN>::
RArrayOfEnumM2DIter() : RArrayOfBasicEnumM2DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM2DIter<EN>::
RArrayOfEnumM2DIter(const RArrayOfEnumM2DIter & ot) : RArrayOfBasicEnumM2DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM2DIter<EN>::
RArrayOfEnumM2DIter(const RWArrayOfEnumM2DIter<EN> & ot) : RArrayOfBasicEnumM2DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM2DIter<EN>::
~RArrayOfEnumM2DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM2DIter<EN> & RArrayOfEnumM2DIter<EN>::
operator ++ ()
{
    RArrayOfBasicEnumM2DIter::operator ++();
    return *this;
}

template <typename EN>
inline RArrayOfEnumM2DIter<EN> & RArrayOfEnumM2DIter<EN>::
operator += (int v1)
{
    RArrayOfBasicEnumM2DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RArrayOfEnumM2DIter<EN> & RArrayOfEnumM2DIter<EN>::
operator -- ()
{
    RArrayOfBasicEnumM2DIter::operator --();
    return *this;
}

template <typename EN>
inline RArrayOfEnumM2DIter<EN> & RArrayOfEnumM2DIter<EN>::
operator -= (int v1)
{
    RArrayOfBasicEnumM2DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RArrayOfEnumM2DIter<EN>::
operator == (const RArrayOfEnumM2DIter & ot) const
{
    return RArrayOfBasicEnumM2DIter::operator ==(ot);
}

template <typename EN>
inline bool RArrayOfEnumM2DIter<EN>::
operator != (const RArrayOfEnumM2DIter & ot) const
{
    return RArrayOfBasicEnumM2DIter::operator !=(ot);
}

template <typename EN>
inline RArrayOfEnumM2DIter<EN> & RArrayOfEnumM2DIter<EN>::
operator = (const RArrayOfEnumM2DIter & ot)
{
    RArrayOfBasicEnumM2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumM2DIter<EN> & RArrayOfEnumM2DIter<EN>::
operator = (const RWArrayOfEnumM2DIter<EN> & ot)
{
    RArrayOfBasicEnumM2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumM2DIter<EN> & RArrayOfEnumM2DIter<EN>::
operator = (const ArrayOfEnumM2D<EN> & ot)
{
    RArrayOfBasicEnumM2DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline const EnumM2D<EN> RArrayOfEnumM2DIter<EN>::
operator * () const
{
    return EnumM2D<EN>( RArrayOfBasicEnumM2DIter::operator *() );
}

template <typename EN>
inline void RArrayOfEnumM2DIter<EN>::
Begin()
{
    RArrayOfBasicEnumM2DIter::Begin();
}

template <typename EN>
inline void RArrayOfEnumM2DIter<EN>::
RBegin()
{
    RArrayOfBasicEnumM2DIter::RBegin();
}

template <typename EN>
inline bool RArrayOfEnumM2DIter<EN>::
End() const
{
    return RArrayOfBasicEnumM2DIter::End();
}

template <typename EN>
inline bool RArrayOfEnumM2DIter<EN>::
REnd() const
{
    return RArrayOfBasicEnumM2DIter::REnd();
}

// *****************************************************************************
// End RArrayOfEnumM2DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin ArrayOfEnumM2D template implementation
// *****************************************************************************

template <typename EN>
inline ArrayOfEnumM2D<EN>::
ArrayOfEnumM2D( const ArrayOfBasicEnumM2D & ot ) : ArrayOfBasicEnumM2D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM2D<EN>::
ArrayOfEnumM2D(int size) : ArrayOfBasicEnumM2D( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM2D<EN>::
ArrayOfEnumM2D(int size, const EnumM2D<EN> &val) : ArrayOfBasicEnumM2D( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM2D<EN>::
ArrayOfEnumM2D(const MagicVar & ot) : ArrayOfBasicEnumM2D( typeid(EN), static_cast<const ArrayOfEnumM2D&>(ot) )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM2D<EN>::
ArrayOfEnumM2D(ArrayOfEnumM2D & ot) : ArrayOfBasicEnumM2D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM2D<EN>::
ArrayOfEnumM2D(const ArrayOfEnumM2D & ot) : ArrayOfBasicEnumM2D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM2D<EN>::
~ArrayOfEnumM2D()
{
    // Nothing to do
}

template <typename EN>
inline EnumM2D<EN> & ArrayOfEnumM2D<EN>::
operator [] (int v1)
{
    return *(reinterpret_cast<EnumM2D<EN>*>( &ArrayOfBasicEnumM2D::operator [](v1) ) );
}

template <typename EN>
inline const EnumM2D<EN> ArrayOfEnumM2D<EN>::
operator [] (int v1) const
{
    return EnumM2D<EN>( ArrayOfBasicEnumM2D::operator [](v1) );
}

template <typename EN>
inline bool ArrayOfEnumM2D<EN>::
operator == (const MagicVar & ot) const
{
    return ArrayOfBasicEnumM2D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM2D<EN>::
operator != (const MagicVar & ot) const
{
    return ArrayOfBasicEnumM2D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumM2D<EN>::
operator == (const EnumM2D<EN> & ot) const
{
    return ArrayOfBasicEnumM2D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM2D<EN>::
operator == (const ArrayOfEnumM2D & ot) const
{
    return ArrayOfBasicEnumM2D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM2D<EN>::
operator != (const EnumM2D<EN> & ot) const
{
    return ArrayOfBasicEnumM2D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumM2D<EN>::
operator != (const ArrayOfEnumM2D & ot) const
{
    return ArrayOfBasicEnumM2D::operator !=(ot);
}

template <typename EN>
inline ArrayOfEnumM2D<EN> & ArrayOfEnumM2D<EN>::
operator = (const MagicVar & ot)
{
    ArrayOfBasicEnumM2D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM2D<EN> & ArrayOfEnumM2D<EN>::
operator = (const EnumM2D<EN> & ot)
{
    ArrayOfBasicEnumM2D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM2D<EN> & ArrayOfEnumM2D<EN>::
operator = (ArrayOfEnumM2D & ot)
{
    ArrayOfBasicEnumM2D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM2D<EN> & ArrayOfEnumM2D<EN>::
operator = (const ArrayOfEnumM2D & ot)
{
    ArrayOfBasicEnumM2D::operator =(ot);
    return *this;
}

template <typename EN>
inline void ArrayOfEnumM2D<EN>::
SetFixedType(SV_TYPE type)
{
    ArrayOfBasicEnumM2D::SetFixedType(type);
}

template <typename EN>
inline SV_TYPE ArrayOfEnumM2D<EN>::
GetArrayType () const
{
    return ArrayOfBasicEnumM2D::GetArrayType();
}

template <typename EN>
inline void ArrayOfEnumM2D<EN>::
SetFixedConfig(SV_CONFIG config)
{
    ArrayOfBasicEnumM2D::SetFixedConfig(config);
}

template <typename EN>
inline SV_CONFIG ArrayOfEnumM2D<EN>::
GetArrayConfig () const
{
    return ArrayOfBasicEnumM2D::GetArrayConfig();
}

template <typename EN>
inline const ArrayOfEnumM2D<EN> ArrayOfEnumM2D<EN>::
Slice(int start, int end) const
{
    return ArrayOfEnumM2D<EN>( ArrayOfBasicEnumM2D::Slice(start, end) );
}

template <typename EN>
inline ArrayOfEnumM2D<EN> ArrayOfEnumM2D<EN>::
Slice(int start, int end)
{
    return ArrayOfEnumM2D<EN>( ArrayOfBasicEnumM2D::Slice(start, end) );
}

template <typename EN>
inline int ArrayOfEnumM2D<EN>::
GetSize() const
{
    return ArrayOfBasicEnumM2D::GetSize();
}

template <typename EN>
inline void ArrayOfEnumM2D<EN>::
Resize(int size, SV_CONTENT content)
{
    ArrayOfBasicEnumM2D::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void ArrayOfEnumM2D<EN>::
Resize(int size, const EnumM2D<EN> &val, SV_CONTENT content)
{
    ArrayOfBasicEnumM2D::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline const RWArrayOfEnumM2DIter<EN> ArrayOfEnumM2D<EN>::
Begin()
{
    return RWArrayOfEnumM2DIter<EN>( ArrayOfBasicEnumM2D::Begin() );
}

template <typename EN>
inline const RArrayOfEnumM2DIter<EN> ArrayOfEnumM2D<EN>::
Begin() const
{
    return RArrayOfEnumM2DIter<EN>( ArrayOfBasicEnumM2D::Begin() );
}

template <typename EN>
inline const RWArrayOfEnumM2DIter<EN> ArrayOfEnumM2D<EN>::
RBegin()
{
    return RWArrayOfEnumM2DIter<EN>( ArrayOfBasicEnumM2D::RBegin() );
}

template <typename EN>
inline const RArrayOfEnumM2DIter<EN> ArrayOfEnumM2D<EN>::
RBegin() const
{
    return RArrayOfEnumM2DIter<EN>( ArrayOfBasicEnumM2D::RBegin() );
}

template <typename EN>
inline bool ArrayOfEnumM2D<EN>::
AnyEqual(const EnumM2D<EN> & ot) const
{
    return ArrayOfBasicEnumM2D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM2D<EN>::
AnyEqual(const ArrayOfEnumM2D & ot) const
{
    return ArrayOfBasicEnumM2D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM2D<EN>::
AllNotEqual(const EnumM2D<EN> & ot) const
{
    return ArrayOfBasicEnumM2D::AllNotEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM2D<EN>::
AllNotEqual(const ArrayOfEnumM2D & ot) const
{
    return ArrayOfBasicEnumM2D::AllNotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM2D<EN>::
Equal(const EnumM2D<EN> & ot) const
{
    return ArrayOfBasicEnumM2D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM2D<EN>::
Equal(const ArrayOfEnumM2D & ot) const
{
    return ArrayOfBasicEnumM2D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM2D<EN>::
NotEqual(const EnumM2D<EN> & ot) const
{
    return ArrayOfBasicEnumM2D::NotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM2D<EN>::
NotEqual(const ArrayOfEnumM2D & ot) const
{
    return ArrayOfBasicEnumM2D::NotEqual(ot);
}

// *****************************************************************************
// End ArrayOfEnumM2D template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RWArrayOfEnumSLIter template implementation
// *****************************************************************************

template <typename EN>
inline RWArrayOfEnumSLIter<EN>::
RWArrayOfEnumSLIter( const RWArrayOfBasicEnumSLIter & ot ) : RWArrayOfBasicEnumSLIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumSLIter<EN>::
RWArrayOfEnumSLIter() : RWArrayOfBasicEnumSLIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumSLIter<EN>::
RWArrayOfEnumSLIter(const RWArrayOfEnumSLIter & ot) : RWArrayOfBasicEnumSLIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumSLIter<EN>::
~RWArrayOfEnumSLIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumSLIter<EN> & RWArrayOfEnumSLIter<EN>::
operator ++ ()
{
    RWArrayOfBasicEnumSLIter::operator ++();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumSLIter<EN> & RWArrayOfEnumSLIter<EN>::
operator += (int v1)
{
    RWArrayOfBasicEnumSLIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumSLIter<EN> & RWArrayOfEnumSLIter<EN>::
operator -- ()
{
    RWArrayOfBasicEnumSLIter::operator --();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumSLIter<EN> & RWArrayOfEnumSLIter<EN>::
operator -= (int v1)
{
    RWArrayOfBasicEnumSLIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWArrayOfEnumSLIter<EN>::
operator == (const RWArrayOfEnumSLIter & ot) const
{
    return RWArrayOfBasicEnumSLIter::operator ==(ot);
}

template <typename EN>
inline bool RWArrayOfEnumSLIter<EN>::
operator != (const RWArrayOfEnumSLIter & ot) const
{
    return RWArrayOfBasicEnumSLIter::operator !=(ot);
}

template <typename EN>
inline RWArrayOfEnumSLIter<EN> & RWArrayOfEnumSLIter<EN>::
operator = (const RWArrayOfEnumSLIter & ot)
{
    RWArrayOfBasicEnumSLIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumSLIter<EN> & RWArrayOfEnumSLIter<EN>::
operator = (ArrayOfEnumSL<EN> & ot)
{
    RWArrayOfBasicEnumSLIter::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumSL<EN> & RWArrayOfEnumSLIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumSL<EN>*>( &RWArrayOfBasicEnumSLIter::operator *() ) );
}

template <typename EN>
inline const EnumSL<EN> RWArrayOfEnumSLIter<EN>::
operator * () const
{
    return EnumSL<EN>( RWArrayOfBasicEnumSLIter::operator *() );
}

template <typename EN>
inline void RWArrayOfEnumSLIter<EN>::
Begin()
{
    RWArrayOfBasicEnumSLIter::Begin();
}

template <typename EN>
inline void RWArrayOfEnumSLIter<EN>::
RBegin()
{
    RWArrayOfBasicEnumSLIter::RBegin();
}

template <typename EN>
inline bool RWArrayOfEnumSLIter<EN>::
End() const
{
    return RWArrayOfBasicEnumSLIter::End();
}

template <typename EN>
inline bool RWArrayOfEnumSLIter<EN>::
REnd() const
{
    return RWArrayOfBasicEnumSLIter::REnd();
}

// *****************************************************************************
// End RWArrayOfEnumSLIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RArrayOfEnumSLIter template implementation
// *****************************************************************************

template <typename EN>
inline RArrayOfEnumSLIter<EN>::
RArrayOfEnumSLIter( const RArrayOfBasicEnumSLIter & ot ) : RArrayOfBasicEnumSLIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumSLIter<EN>::
RArrayOfEnumSLIter() : RArrayOfBasicEnumSLIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumSLIter<EN>::
RArrayOfEnumSLIter(const RArrayOfEnumSLIter & ot) : RArrayOfBasicEnumSLIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumSLIter<EN>::
RArrayOfEnumSLIter(const RWArrayOfEnumSLIter<EN> & ot) : RArrayOfBasicEnumSLIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumSLIter<EN>::
~RArrayOfEnumSLIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumSLIter<EN> & RArrayOfEnumSLIter<EN>::
operator ++ ()
{
    RArrayOfBasicEnumSLIter::operator ++();
    return *this;
}

template <typename EN>
inline RArrayOfEnumSLIter<EN> & RArrayOfEnumSLIter<EN>::
operator += (int v1)
{
    RArrayOfBasicEnumSLIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RArrayOfEnumSLIter<EN> & RArrayOfEnumSLIter<EN>::
operator -- ()
{
    RArrayOfBasicEnumSLIter::operator --();
    return *this;
}

template <typename EN>
inline RArrayOfEnumSLIter<EN> & RArrayOfEnumSLIter<EN>::
operator -= (int v1)
{
    RArrayOfBasicEnumSLIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RArrayOfEnumSLIter<EN>::
operator == (const RArrayOfEnumSLIter & ot) const
{
    return RArrayOfBasicEnumSLIter::operator ==(ot);
}

template <typename EN>
inline bool RArrayOfEnumSLIter<EN>::
operator != (const RArrayOfEnumSLIter & ot) const
{
    return RArrayOfBasicEnumSLIter::operator !=(ot);
}

template <typename EN>
inline RArrayOfEnumSLIter<EN> & RArrayOfEnumSLIter<EN>::
operator = (const RArrayOfEnumSLIter & ot)
{
    RArrayOfBasicEnumSLIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumSLIter<EN> & RArrayOfEnumSLIter<EN>::
operator = (const RWArrayOfEnumSLIter<EN> & ot)
{
    RArrayOfBasicEnumSLIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumSLIter<EN> & RArrayOfEnumSLIter<EN>::
operator = (const ArrayOfEnumSL<EN> & ot)
{
    RArrayOfBasicEnumSLIter::operator =(ot);
    return *this;
}

template <typename EN>
inline const EnumSL<EN> RArrayOfEnumSLIter<EN>::
operator * () const
{
    return EnumSL<EN>( RArrayOfBasicEnumSLIter::operator *() );
}

template <typename EN>
inline void RArrayOfEnumSLIter<EN>::
Begin()
{
    RArrayOfBasicEnumSLIter::Begin();
}

template <typename EN>
inline void RArrayOfEnumSLIter<EN>::
RBegin()
{
    RArrayOfBasicEnumSLIter::RBegin();
}

template <typename EN>
inline bool RArrayOfEnumSLIter<EN>::
End() const
{
    return RArrayOfBasicEnumSLIter::End();
}

template <typename EN>
inline bool RArrayOfEnumSLIter<EN>::
REnd() const
{
    return RArrayOfBasicEnumSLIter::REnd();
}

// *****************************************************************************
// End RArrayOfEnumSLIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin ArrayOfEnumSL template implementation
// *****************************************************************************

template <typename EN>
inline ArrayOfEnumSL<EN>::
ArrayOfEnumSL( const ArrayOfBasicEnumSL & ot ) : ArrayOfBasicEnumSL( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumSL<EN>::
ArrayOfEnumSL(int size) : ArrayOfBasicEnumSL( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumSL<EN>::
ArrayOfEnumSL(int size, const EnumSL<EN> &val) : ArrayOfBasicEnumSL( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumSL<EN>::
ArrayOfEnumSL(const MagicVar & ot) : ArrayOfBasicEnumSL( typeid(EN), static_cast<const ArrayOfEnumSL&>(ot) )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumSL<EN>::
ArrayOfEnumSL(ArrayOfEnumSL & ot) : ArrayOfBasicEnumSL( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumSL<EN>::
ArrayOfEnumSL(const ArrayOfEnumSL & ot) : ArrayOfBasicEnumSL( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumSL<EN>::
~ArrayOfEnumSL()
{
    // Nothing to do
}

template <typename EN>
inline EnumSL<EN> & ArrayOfEnumSL<EN>::
operator [] (int v1)
{
    return *(reinterpret_cast<EnumSL<EN>*>( &ArrayOfBasicEnumSL::operator [](v1) ) );
}

template <typename EN>
inline const EnumSL<EN> ArrayOfEnumSL<EN>::
operator [] (int v1) const
{
    return EnumSL<EN>( ArrayOfBasicEnumSL::operator [](v1) );
}

template <typename EN>
inline bool ArrayOfEnumSL<EN>::
operator == (const MagicVar & ot) const
{
    return ArrayOfBasicEnumSL::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumSL<EN>::
operator != (const MagicVar & ot) const
{
    return ArrayOfBasicEnumSL::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumSL<EN>::
operator == (const EnumSL<EN> & ot) const
{
    return ArrayOfBasicEnumSL::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumSL<EN>::
operator == (const ArrayOfEnumSL & ot) const
{
    return ArrayOfBasicEnumSL::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumSL<EN>::
operator != (const EnumSL<EN> & ot) const
{
    return ArrayOfBasicEnumSL::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumSL<EN>::
operator != (const ArrayOfEnumSL & ot) const
{
    return ArrayOfBasicEnumSL::operator !=(ot);
}

template <typename EN>
inline ArrayOfEnumSL<EN> & ArrayOfEnumSL<EN>::
operator = (const MagicVar & ot)
{
    ArrayOfBasicEnumSL::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumSL<EN> & ArrayOfEnumSL<EN>::
operator = (const EnumSL<EN> & ot)
{
    ArrayOfBasicEnumSL::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumSL<EN> & ArrayOfEnumSL<EN>::
operator = (ArrayOfEnumSL & ot)
{
    ArrayOfBasicEnumSL::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumSL<EN> & ArrayOfEnumSL<EN>::
operator = (const ArrayOfEnumSL & ot)
{
    ArrayOfBasicEnumSL::operator =(ot);
    return *this;
}

template <typename EN>
inline void ArrayOfEnumSL<EN>::
SetFixedType(SV_TYPE type)
{
    ArrayOfBasicEnumSL::SetFixedType(type);
}

template <typename EN>
inline SV_TYPE ArrayOfEnumSL<EN>::
GetArrayType () const
{
    return ArrayOfBasicEnumSL::GetArrayType();
}

template <typename EN>
inline void ArrayOfEnumSL<EN>::
SetFixedConfig(SV_CONFIG config)
{
    ArrayOfBasicEnumSL::SetFixedConfig(config);
}

template <typename EN>
inline SV_CONFIG ArrayOfEnumSL<EN>::
GetArrayConfig () const
{
    return ArrayOfBasicEnumSL::GetArrayConfig();
}

template <typename EN>
inline const ArrayOfEnumSL<EN> ArrayOfEnumSL<EN>::
Slice(int start, int end) const
{
    return ArrayOfEnumSL<EN>( ArrayOfBasicEnumSL::Slice(start, end) );
}

template <typename EN>
inline ArrayOfEnumSL<EN> ArrayOfEnumSL<EN>::
Slice(int start, int end)
{
    return ArrayOfEnumSL<EN>( ArrayOfBasicEnumSL::Slice(start, end) );
}

template <typename EN>
inline int ArrayOfEnumSL<EN>::
GetSize() const
{
    return ArrayOfBasicEnumSL::GetSize();
}

template <typename EN>
inline void ArrayOfEnumSL<EN>::
Resize(int size, SV_CONTENT content)
{
    ArrayOfBasicEnumSL::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void ArrayOfEnumSL<EN>::
Resize(int size, const EnumSL<EN> &val, SV_CONTENT content)
{
    ArrayOfBasicEnumSL::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline const RWArrayOfEnumSLIter<EN> ArrayOfEnumSL<EN>::
Begin()
{
    return RWArrayOfEnumSLIter<EN>( ArrayOfBasicEnumSL::Begin() );
}

template <typename EN>
inline const RArrayOfEnumSLIter<EN> ArrayOfEnumSL<EN>::
Begin() const
{
    return RArrayOfEnumSLIter<EN>( ArrayOfBasicEnumSL::Begin() );
}

template <typename EN>
inline const RWArrayOfEnumSLIter<EN> ArrayOfEnumSL<EN>::
RBegin()
{
    return RWArrayOfEnumSLIter<EN>( ArrayOfBasicEnumSL::RBegin() );
}

template <typename EN>
inline const RArrayOfEnumSLIter<EN> ArrayOfEnumSL<EN>::
RBegin() const
{
    return RArrayOfEnumSLIter<EN>( ArrayOfBasicEnumSL::RBegin() );
}

template <typename EN>
inline bool ArrayOfEnumSL<EN>::
AnyEqual(const EnumSL<EN> & ot) const
{
    return ArrayOfBasicEnumSL::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumSL<EN>::
AnyEqual(const ArrayOfEnumSL & ot) const
{
    return ArrayOfBasicEnumSL::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumSL<EN>::
AllNotEqual(const EnumSL<EN> & ot) const
{
    return ArrayOfBasicEnumSL::AllNotEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumSL<EN>::
AllNotEqual(const ArrayOfEnumSL & ot) const
{
    return ArrayOfBasicEnumSL::AllNotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumSL<EN>::
Equal(const EnumSL<EN> & ot) const
{
    return ArrayOfBasicEnumSL::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumSL<EN>::
Equal(const ArrayOfEnumSL & ot) const
{
    return ArrayOfBasicEnumSL::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumSL<EN>::
NotEqual(const EnumSL<EN> & ot) const
{
    return ArrayOfBasicEnumSL::NotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumSL<EN>::
NotEqual(const ArrayOfEnumSL & ot) const
{
    return ArrayOfBasicEnumSL::NotEqual(ot);
}

// *****************************************************************************
// End ArrayOfEnumSL template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RWArrayOfEnumMLIter template implementation
// *****************************************************************************

template <typename EN>
inline RWArrayOfEnumMLIter<EN>::
RWArrayOfEnumMLIter( const RWArrayOfBasicEnumMLIter & ot ) : RWArrayOfBasicEnumMLIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumMLIter<EN>::
RWArrayOfEnumMLIter() : RWArrayOfBasicEnumMLIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumMLIter<EN>::
RWArrayOfEnumMLIter(const RWArrayOfEnumMLIter & ot) : RWArrayOfBasicEnumMLIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumMLIter<EN>::
~RWArrayOfEnumMLIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumMLIter<EN> & RWArrayOfEnumMLIter<EN>::
operator ++ ()
{
    RWArrayOfBasicEnumMLIter::operator ++();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumMLIter<EN> & RWArrayOfEnumMLIter<EN>::
operator += (int v1)
{
    RWArrayOfBasicEnumMLIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumMLIter<EN> & RWArrayOfEnumMLIter<EN>::
operator -- ()
{
    RWArrayOfBasicEnumMLIter::operator --();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumMLIter<EN> & RWArrayOfEnumMLIter<EN>::
operator -= (int v1)
{
    RWArrayOfBasicEnumMLIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWArrayOfEnumMLIter<EN>::
operator == (const RWArrayOfEnumMLIter & ot) const
{
    return RWArrayOfBasicEnumMLIter::operator ==(ot);
}

template <typename EN>
inline bool RWArrayOfEnumMLIter<EN>::
operator != (const RWArrayOfEnumMLIter & ot) const
{
    return RWArrayOfBasicEnumMLIter::operator !=(ot);
}

template <typename EN>
inline RWArrayOfEnumMLIter<EN> & RWArrayOfEnumMLIter<EN>::
operator = (const RWArrayOfEnumMLIter & ot)
{
    RWArrayOfBasicEnumMLIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumMLIter<EN> & RWArrayOfEnumMLIter<EN>::
operator = (ArrayOfEnumML<EN> & ot)
{
    RWArrayOfBasicEnumMLIter::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumML<EN> & RWArrayOfEnumMLIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumML<EN>*>( &RWArrayOfBasicEnumMLIter::operator *() ) );
}

template <typename EN>
inline const EnumML<EN> RWArrayOfEnumMLIter<EN>::
operator * () const
{
    return EnumML<EN>( RWArrayOfBasicEnumMLIter::operator *() );
}

template <typename EN>
inline void RWArrayOfEnumMLIter<EN>::
Begin()
{
    RWArrayOfBasicEnumMLIter::Begin();
}

template <typename EN>
inline void RWArrayOfEnumMLIter<EN>::
RBegin()
{
    RWArrayOfBasicEnumMLIter::RBegin();
}

template <typename EN>
inline bool RWArrayOfEnumMLIter<EN>::
End() const
{
    return RWArrayOfBasicEnumMLIter::End();
}

template <typename EN>
inline bool RWArrayOfEnumMLIter<EN>::
REnd() const
{
    return RWArrayOfBasicEnumMLIter::REnd();
}

// *****************************************************************************
// End RWArrayOfEnumMLIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RArrayOfEnumMLIter template implementation
// *****************************************************************************

template <typename EN>
inline RArrayOfEnumMLIter<EN>::
RArrayOfEnumMLIter( const RArrayOfBasicEnumMLIter & ot ) : RArrayOfBasicEnumMLIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumMLIter<EN>::
RArrayOfEnumMLIter() : RArrayOfBasicEnumMLIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumMLIter<EN>::
RArrayOfEnumMLIter(const RArrayOfEnumMLIter & ot) : RArrayOfBasicEnumMLIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumMLIter<EN>::
RArrayOfEnumMLIter(const RWArrayOfEnumMLIter<EN> & ot) : RArrayOfBasicEnumMLIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumMLIter<EN>::
~RArrayOfEnumMLIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumMLIter<EN> & RArrayOfEnumMLIter<EN>::
operator ++ ()
{
    RArrayOfBasicEnumMLIter::operator ++();
    return *this;
}

template <typename EN>
inline RArrayOfEnumMLIter<EN> & RArrayOfEnumMLIter<EN>::
operator += (int v1)
{
    RArrayOfBasicEnumMLIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RArrayOfEnumMLIter<EN> & RArrayOfEnumMLIter<EN>::
operator -- ()
{
    RArrayOfBasicEnumMLIter::operator --();
    return *this;
}

template <typename EN>
inline RArrayOfEnumMLIter<EN> & RArrayOfEnumMLIter<EN>::
operator -= (int v1)
{
    RArrayOfBasicEnumMLIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RArrayOfEnumMLIter<EN>::
operator == (const RArrayOfEnumMLIter & ot) const
{
    return RArrayOfBasicEnumMLIter::operator ==(ot);
}

template <typename EN>
inline bool RArrayOfEnumMLIter<EN>::
operator != (const RArrayOfEnumMLIter & ot) const
{
    return RArrayOfBasicEnumMLIter::operator !=(ot);
}

template <typename EN>
inline RArrayOfEnumMLIter<EN> & RArrayOfEnumMLIter<EN>::
operator = (const RArrayOfEnumMLIter & ot)
{
    RArrayOfBasicEnumMLIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumMLIter<EN> & RArrayOfEnumMLIter<EN>::
operator = (const RWArrayOfEnumMLIter<EN> & ot)
{
    RArrayOfBasicEnumMLIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumMLIter<EN> & RArrayOfEnumMLIter<EN>::
operator = (const ArrayOfEnumML<EN> & ot)
{
    RArrayOfBasicEnumMLIter::operator =(ot);
    return *this;
}

template <typename EN>
inline const EnumML<EN> RArrayOfEnumMLIter<EN>::
operator * () const
{
    return EnumML<EN>( RArrayOfBasicEnumMLIter::operator *() );
}

template <typename EN>
inline void RArrayOfEnumMLIter<EN>::
Begin()
{
    RArrayOfBasicEnumMLIter::Begin();
}

template <typename EN>
inline void RArrayOfEnumMLIter<EN>::
RBegin()
{
    RArrayOfBasicEnumMLIter::RBegin();
}

template <typename EN>
inline bool RArrayOfEnumMLIter<EN>::
End() const
{
    return RArrayOfBasicEnumMLIter::End();
}

template <typename EN>
inline bool RArrayOfEnumMLIter<EN>::
REnd() const
{
    return RArrayOfBasicEnumMLIter::REnd();
}

// *****************************************************************************
// End RArrayOfEnumMLIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin ArrayOfEnumML template implementation
// *****************************************************************************

template <typename EN>
inline ArrayOfEnumML<EN>::
ArrayOfEnumML( const ArrayOfBasicEnumML & ot ) : ArrayOfBasicEnumML( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumML<EN>::
ArrayOfEnumML(int size) : ArrayOfBasicEnumML( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumML<EN>::
ArrayOfEnumML(int size, const EnumML<EN> &val) : ArrayOfBasicEnumML( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumML<EN>::
ArrayOfEnumML(const MagicVar & ot) : ArrayOfBasicEnumML( typeid(EN), static_cast<const ArrayOfEnumML&>(ot) )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumML<EN>::
ArrayOfEnumML(ArrayOfEnumML & ot) : ArrayOfBasicEnumML( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumML<EN>::
ArrayOfEnumML(const ArrayOfEnumML & ot) : ArrayOfBasicEnumML( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumML<EN>::
~ArrayOfEnumML()
{
    // Nothing to do
}

template <typename EN>
inline EnumML<EN> & ArrayOfEnumML<EN>::
operator [] (int v1)
{
    return *(reinterpret_cast<EnumML<EN>*>( &ArrayOfBasicEnumML::operator [](v1) ) );
}

template <typename EN>
inline const EnumML<EN> ArrayOfEnumML<EN>::
operator [] (int v1) const
{
    return EnumML<EN>( ArrayOfBasicEnumML::operator [](v1) );
}

template <typename EN>
inline bool ArrayOfEnumML<EN>::
operator == (const MagicVar & ot) const
{
    return ArrayOfBasicEnumML::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumML<EN>::
operator != (const MagicVar & ot) const
{
    return ArrayOfBasicEnumML::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumML<EN>::
operator == (const EnumML<EN> & ot) const
{
    return ArrayOfBasicEnumML::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumML<EN>::
operator == (const ArrayOfEnumML & ot) const
{
    return ArrayOfBasicEnumML::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumML<EN>::
operator != (const EnumML<EN> & ot) const
{
    return ArrayOfBasicEnumML::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumML<EN>::
operator != (const ArrayOfEnumML & ot) const
{
    return ArrayOfBasicEnumML::operator !=(ot);
}

template <typename EN>
inline ArrayOfEnumML<EN> & ArrayOfEnumML<EN>::
operator = (const MagicVar & ot)
{
    ArrayOfBasicEnumML::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumML<EN> & ArrayOfEnumML<EN>::
operator = (const EnumML<EN> & ot)
{
    ArrayOfBasicEnumML::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumML<EN> & ArrayOfEnumML<EN>::
operator = (ArrayOfEnumML & ot)
{
    ArrayOfBasicEnumML::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumML<EN> & ArrayOfEnumML<EN>::
operator = (const ArrayOfEnumML & ot)
{
    ArrayOfBasicEnumML::operator =(ot);
    return *this;
}

template <typename EN>
inline void ArrayOfEnumML<EN>::
SetFixedType(SV_TYPE type)
{
    ArrayOfBasicEnumML::SetFixedType(type);
}

template <typename EN>
inline SV_TYPE ArrayOfEnumML<EN>::
GetArrayType () const
{
    return ArrayOfBasicEnumML::GetArrayType();
}

template <typename EN>
inline void ArrayOfEnumML<EN>::
SetFixedConfig(SV_CONFIG config)
{
    ArrayOfBasicEnumML::SetFixedConfig(config);
}

template <typename EN>
inline SV_CONFIG ArrayOfEnumML<EN>::
GetArrayConfig () const
{
    return ArrayOfBasicEnumML::GetArrayConfig();
}

template <typename EN>
inline const ArrayOfEnumML<EN> ArrayOfEnumML<EN>::
Slice(int start, int end) const
{
    return ArrayOfEnumML<EN>( ArrayOfBasicEnumML::Slice(start, end) );
}

template <typename EN>
inline ArrayOfEnumML<EN> ArrayOfEnumML<EN>::
Slice(int start, int end)
{
    return ArrayOfEnumML<EN>( ArrayOfBasicEnumML::Slice(start, end) );
}

template <typename EN>
inline int ArrayOfEnumML<EN>::
GetSize() const
{
    return ArrayOfBasicEnumML::GetSize();
}

template <typename EN>
inline void ArrayOfEnumML<EN>::
Resize(int size, SV_CONTENT content)
{
    ArrayOfBasicEnumML::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void ArrayOfEnumML<EN>::
Resize(int size, const EnumML<EN> &val, SV_CONTENT content)
{
    ArrayOfBasicEnumML::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline const RWArrayOfEnumMLIter<EN> ArrayOfEnumML<EN>::
Begin()
{
    return RWArrayOfEnumMLIter<EN>( ArrayOfBasicEnumML::Begin() );
}

template <typename EN>
inline const RArrayOfEnumMLIter<EN> ArrayOfEnumML<EN>::
Begin() const
{
    return RArrayOfEnumMLIter<EN>( ArrayOfBasicEnumML::Begin() );
}

template <typename EN>
inline const RWArrayOfEnumMLIter<EN> ArrayOfEnumML<EN>::
RBegin()
{
    return RWArrayOfEnumMLIter<EN>( ArrayOfBasicEnumML::RBegin() );
}

template <typename EN>
inline const RArrayOfEnumMLIter<EN> ArrayOfEnumML<EN>::
RBegin() const
{
    return RArrayOfEnumMLIter<EN>( ArrayOfBasicEnumML::RBegin() );
}

template <typename EN>
inline bool ArrayOfEnumML<EN>::
AnyEqual(const EnumML<EN> & ot) const
{
    return ArrayOfBasicEnumML::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumML<EN>::
AnyEqual(const ArrayOfEnumML & ot) const
{
    return ArrayOfBasicEnumML::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumML<EN>::
AllNotEqual(const EnumML<EN> & ot) const
{
    return ArrayOfBasicEnumML::AllNotEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumML<EN>::
AllNotEqual(const ArrayOfEnumML & ot) const
{
    return ArrayOfBasicEnumML::AllNotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumML<EN>::
Equal(const EnumML<EN> & ot) const
{
    return ArrayOfBasicEnumML::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumML<EN>::
Equal(const ArrayOfEnumML & ot) const
{
    return ArrayOfBasicEnumML::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumML<EN>::
NotEqual(const EnumML<EN> & ot) const
{
    return ArrayOfBasicEnumML::NotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumML<EN>::
NotEqual(const ArrayOfEnumML & ot) const
{
    return ArrayOfBasicEnumML::NotEqual(ot);
}

// Array template constructors
template <typename EN>
template <size_t DIM>
inline EnumS1D<EN>::
EnumS1D(const EN (&arr)[DIM]) : BasicEnumS1D(typeid(EN), DIM, reinterpret_cast<const int *>(arr))
{
}

template <typename EN>
template <size_t DIM>
inline EnumM1D<EN>::
EnumM1D(const EN (&arr)[DIM]) : BasicEnumM1D(typeid(EN), DIM, reinterpret_cast<const int *>(arr))
{
}

template <typename EN>
template <size_t DIM2, size_t DIM1>
inline EnumS2D<EN>::
EnumS2D(const EN (&arr)[DIM2][DIM1]) : BasicEnumS2D(typeid(EN), DIM2, DIM1, reinterpret_cast<const int *>(arr))
{
}

template <typename EN>
template <size_t DIM2, size_t DIM1>
inline EnumM2D<EN>::
EnumM2D(const EN (&arr)[DIM2][DIM1]) : BasicEnumM2D(typeid(EN), DIM2, DIM1, reinterpret_cast<const int *>(arr))
{
}

template <typename EN>
template <size_t DIM3, size_t DIM2, size_t DIM1>
inline EnumS3D<EN>::
EnumS3D(const EN (&arr)[DIM3][DIM2][DIM1]) : BasicEnumS3D(typeid(EN), DIM3, DIM2, DIM1, reinterpret_cast<const int *>(arr))
{
}

template <typename EN>
template <size_t DIM3, size_t DIM2, size_t DIM1>
inline EnumM3D<EN>::
EnumM3D(const EN (&arr)[DIM3][DIM2][DIM1]) : BasicEnumM3D(typeid(EN), DIM3, DIM2, DIM1, reinterpret_cast<const int *>(arr))
{
}

// Array template operators
template <typename EN>
template <size_t DIM>
inline EnumS1D<EN> & EnumS1D<EN>::
operator =(const EN (&arr)[DIM])
{
    BasicEnumS1D::CResize(typeid(EN), DIM, reinterpret_cast<const int *>(arr));
    return *this;
}

template <typename EN>
template <size_t DIM>
inline EnumM1D<EN> & EnumM1D<EN>::
operator =(const EN (&arr)[DIM])
{
    BasicEnumM1D::CResize(typeid(EN), DIM, reinterpret_cast<const int *>(arr));
    return *this;
}

template <typename EN>
template <size_t DIM2, size_t DIM1>
inline EnumS2D<EN> & EnumS2D<EN>::
operator =(const EN (&arr)[DIM2][DIM1])
{
    BasicEnumS2D::CResize(typeid(EN), DIM2, DIM1, reinterpret_cast<const int *>(arr));
    return *this;
}

template <typename EN>
template <size_t DIM2, size_t DIM1>
inline EnumM2D<EN> & EnumM2D<EN>::
operator =(const EN (&arr)[DIM2][DIM1])
{
    BasicEnumM2D::CResize(typeid(EN), DIM2, DIM1, reinterpret_cast<const int *>(arr));
    return *this;
}

template <typename EN>
template <size_t DIM3, size_t DIM2, size_t DIM1>
inline EnumS3D<EN> & EnumS3D<EN>::
operator =(const EN (&arr)[DIM3][DIM2][DIM1])
{
    BasicEnumS3D::CResize(typeid(EN), DIM3, DIM2, DIM1, reinterpret_cast<const int *>(arr));
    return *this;
}

template <typename EN>
template <size_t DIM3, size_t DIM2, size_t DIM1>
inline EnumM3D<EN> & EnumM3D<EN>::
operator =(const EN (&arr)[DIM3][DIM2][DIM1])
{
    BasicEnumM3D::CResize(typeid(EN), DIM3, DIM2, DIM1, reinterpret_cast<const int *>(arr));
    return *this;
}

// *****************************************************************************
// End ArrayOfEnumML template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RWArrayOfEnumS3DIter template implementation
// *****************************************************************************

template <typename EN>
inline RWArrayOfEnumS3DIter<EN>::
RWArrayOfEnumS3DIter( const RWArrayOfBasicEnumS3DIter & ot ) : RWArrayOfBasicEnumS3DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS3DIter<EN>::
RWArrayOfEnumS3DIter() : RWArrayOfBasicEnumS3DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS3DIter<EN>::
RWArrayOfEnumS3DIter(const RWArrayOfEnumS3DIter & ot) : RWArrayOfBasicEnumS3DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS3DIter<EN>::
~RWArrayOfEnumS3DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumS3DIter<EN> & RWArrayOfEnumS3DIter<EN>::
operator ++ ()
{
    RWArrayOfBasicEnumS3DIter::operator ++();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS3DIter<EN> & RWArrayOfEnumS3DIter<EN>::
operator += (int v1)
{
    RWArrayOfBasicEnumS3DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS3DIter<EN> & RWArrayOfEnumS3DIter<EN>::
operator -- ()
{
    RWArrayOfBasicEnumS3DIter::operator --();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS3DIter<EN> & RWArrayOfEnumS3DIter<EN>::
operator -= (int v1)
{
    RWArrayOfBasicEnumS3DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWArrayOfEnumS3DIter<EN>::
operator == (const RWArrayOfEnumS3DIter & ot) const
{
    return RWArrayOfBasicEnumS3DIter::operator ==(ot);
}

template <typename EN>
inline bool RWArrayOfEnumS3DIter<EN>::
operator != (const RWArrayOfEnumS3DIter & ot) const
{
    return RWArrayOfBasicEnumS3DIter::operator !=(ot);
}

template <typename EN>
inline RWArrayOfEnumS3DIter<EN> & RWArrayOfEnumS3DIter<EN>::
operator = (const RWArrayOfEnumS3DIter & ot)
{
    RWArrayOfBasicEnumS3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumS3DIter<EN> & RWArrayOfEnumS3DIter<EN>::
operator = (ArrayOfEnumS3D<EN> & ot)
{
    RWArrayOfBasicEnumS3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumS3D<EN> & RWArrayOfEnumS3DIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumS3D<EN>*>( &RWArrayOfBasicEnumS3DIter::operator *() ) );
}

template <typename EN>
inline const EnumS3D<EN> RWArrayOfEnumS3DIter<EN>::
operator * () const
{
    return EnumS3D<EN>( RWArrayOfBasicEnumS3DIter::operator *() );
}

template <typename EN>
inline void RWArrayOfEnumS3DIter<EN>::
Begin()
{
    RWArrayOfBasicEnumS3DIter::Begin();
}

template <typename EN>
inline void RWArrayOfEnumS3DIter<EN>::
RBegin()
{
    RWArrayOfBasicEnumS3DIter::RBegin();
}

template <typename EN>
inline bool RWArrayOfEnumS3DIter<EN>::
End() const
{
    return RWArrayOfBasicEnumS3DIter::End();
}

template <typename EN>
inline bool RWArrayOfEnumS3DIter<EN>::
REnd() const
{
    return RWArrayOfBasicEnumS3DIter::REnd();
}

// *****************************************************************************
// End RWArrayOfEnumS3DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RArrayOfEnumS3DIter template implementation
// *****************************************************************************

template <typename EN>
inline RArrayOfEnumS3DIter<EN>::
RArrayOfEnumS3DIter( const RArrayOfBasicEnumS3DIter & ot ) : RArrayOfBasicEnumS3DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS3DIter<EN>::
RArrayOfEnumS3DIter() : RArrayOfBasicEnumS3DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS3DIter<EN>::
RArrayOfEnumS3DIter(const RArrayOfEnumS3DIter & ot) : RArrayOfBasicEnumS3DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS3DIter<EN>::
RArrayOfEnumS3DIter(const RWArrayOfEnumS3DIter<EN> & ot) : RArrayOfBasicEnumS3DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS3DIter<EN>::
~RArrayOfEnumS3DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumS3DIter<EN> & RArrayOfEnumS3DIter<EN>::
operator ++ ()
{
    RArrayOfBasicEnumS3DIter::operator ++();
    return *this;
}

template <typename EN>
inline RArrayOfEnumS3DIter<EN> & RArrayOfEnumS3DIter<EN>::
operator += (int v1)
{
    RArrayOfBasicEnumS3DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RArrayOfEnumS3DIter<EN> & RArrayOfEnumS3DIter<EN>::
operator -- ()
{
    RArrayOfBasicEnumS3DIter::operator --();
    return *this;
}

template <typename EN>
inline RArrayOfEnumS3DIter<EN> & RArrayOfEnumS3DIter<EN>::
operator -= (int v1)
{
    RArrayOfBasicEnumS3DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RArrayOfEnumS3DIter<EN>::
operator == (const RArrayOfEnumS3DIter & ot) const
{
    return RArrayOfBasicEnumS3DIter::operator ==(ot);
}

template <typename EN>
inline bool RArrayOfEnumS3DIter<EN>::
operator != (const RArrayOfEnumS3DIter & ot) const
{
    return RArrayOfBasicEnumS3DIter::operator !=(ot);
}

template <typename EN>
inline RArrayOfEnumS3DIter<EN> & RArrayOfEnumS3DIter<EN>::
operator = (const RArrayOfEnumS3DIter & ot)
{
    RArrayOfBasicEnumS3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumS3DIter<EN> & RArrayOfEnumS3DIter<EN>::
operator = (const RWArrayOfEnumS3DIter<EN> & ot)
{
    RArrayOfBasicEnumS3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumS3DIter<EN> & RArrayOfEnumS3DIter<EN>::
operator = (const ArrayOfEnumS3D<EN> & ot)
{
    RArrayOfBasicEnumS3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline const EnumS3D<EN> RArrayOfEnumS3DIter<EN>::
operator * () const
{
    return EnumS3D<EN>( RArrayOfBasicEnumS3DIter::operator *() );
}

template <typename EN>
inline void RArrayOfEnumS3DIter<EN>::
Begin()
{
    RArrayOfBasicEnumS3DIter::Begin();
}

template <typename EN>
inline void RArrayOfEnumS3DIter<EN>::
RBegin()
{
    RArrayOfBasicEnumS3DIter::RBegin();
}

template <typename EN>
inline bool RArrayOfEnumS3DIter<EN>::
End() const
{
    return RArrayOfBasicEnumS3DIter::End();
}

template <typename EN>
inline bool RArrayOfEnumS3DIter<EN>::
REnd() const
{
    return RArrayOfBasicEnumS3DIter::REnd();
}

// *****************************************************************************
// End RArrayOfEnumS3DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin ArrayOfEnumS3D template implementation
// *****************************************************************************

template <typename EN>
inline ArrayOfEnumS3D<EN>::
ArrayOfEnumS3D( const ArrayOfBasicEnumS3D & ot ) : ArrayOfBasicEnumS3D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS3D<EN>::
ArrayOfEnumS3D(int size) : ArrayOfBasicEnumS3D( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS3D<EN>::
ArrayOfEnumS3D(int size, const EnumS3D<EN> &val) : ArrayOfBasicEnumS3D( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS3D<EN>::
ArrayOfEnumS3D(const MagicVar & ot) : ArrayOfBasicEnumS3D( typeid(EN), static_cast<const ArrayOfEnumS3D&>(ot) )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS3D<EN>::
ArrayOfEnumS3D(ArrayOfEnumS3D & ot) : ArrayOfBasicEnumS3D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS3D<EN>::
ArrayOfEnumS3D(const ArrayOfEnumS3D & ot) : ArrayOfBasicEnumS3D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumS3D<EN>::
~ArrayOfEnumS3D()
{
    // Nothing to do
}

template <typename EN>
inline EnumS3D<EN> & ArrayOfEnumS3D<EN>::
operator [] (int v1)
{
    return *(reinterpret_cast<EnumS3D<EN>*>( &ArrayOfBasicEnumS3D::operator [](v1) ) );
}

template <typename EN>
inline const EnumS3D<EN> ArrayOfEnumS3D<EN>::
operator [] (int v1) const
{
    return EnumS3D<EN>( ArrayOfBasicEnumS3D::operator [](v1) );
}

template <typename EN>
inline bool ArrayOfEnumS3D<EN>::
operator == (const MagicVar & ot) const
{
    return ArrayOfBasicEnumS3D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS3D<EN>::
operator != (const MagicVar & ot) const
{
    return ArrayOfBasicEnumS3D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumS3D<EN>::
operator == (const EnumS3D<EN> & ot) const
{
    return ArrayOfBasicEnumS3D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS3D<EN>::
operator == (const ArrayOfEnumS3D & ot) const
{
    return ArrayOfBasicEnumS3D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumS3D<EN>::
operator != (const EnumS3D<EN> & ot) const
{
    return ArrayOfBasicEnumS3D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumS3D<EN>::
operator != (const ArrayOfEnumS3D & ot) const
{
    return ArrayOfBasicEnumS3D::operator !=(ot);
}

template <typename EN>
inline ArrayOfEnumS3D<EN> & ArrayOfEnumS3D<EN>::
operator = (const MagicVar & ot)
{
    ArrayOfBasicEnumS3D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS3D<EN> & ArrayOfEnumS3D<EN>::
operator = (const EnumS3D<EN> & ot)
{
    ArrayOfBasicEnumS3D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS3D<EN> & ArrayOfEnumS3D<EN>::
operator = (ArrayOfEnumS3D & ot)
{
    ArrayOfBasicEnumS3D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumS3D<EN> & ArrayOfEnumS3D<EN>::
operator = (const ArrayOfEnumS3D & ot)
{
    ArrayOfBasicEnumS3D::operator =(ot);
    return *this;
}

template <typename EN>
inline void ArrayOfEnumS3D<EN>::
SetFixedType(SV_TYPE type)
{
    ArrayOfBasicEnumS3D::SetFixedType(type);
}

template <typename EN>
inline SV_TYPE ArrayOfEnumS3D<EN>::
GetArrayType () const
{
    return ArrayOfBasicEnumS3D::GetArrayType();
}

template <typename EN>
inline void ArrayOfEnumS3D<EN>::
SetFixedConfig(SV_CONFIG config)
{
    ArrayOfBasicEnumS3D::SetFixedConfig(config);
}

template <typename EN>
inline SV_CONFIG ArrayOfEnumS3D<EN>::
GetArrayConfig () const
{
    return ArrayOfBasicEnumS3D::GetArrayConfig();
}

template <typename EN>
inline const ArrayOfEnumS3D<EN> ArrayOfEnumS3D<EN>::
Slice(int start, int end) const
{
    return ArrayOfEnumS3D<EN>( ArrayOfBasicEnumS3D::Slice(start, end) );
}

template <typename EN>
inline ArrayOfEnumS3D<EN> ArrayOfEnumS3D<EN>::
Slice(int start, int end)
{
    return ArrayOfEnumS3D<EN>( ArrayOfBasicEnumS3D::Slice(start, end) );
}

template <typename EN>
inline int ArrayOfEnumS3D<EN>::
GetSize() const
{
    return ArrayOfBasicEnumS3D::GetSize();
}

template <typename EN>
inline void ArrayOfEnumS3D<EN>::
Resize(int size, SV_CONTENT content)
{
    ArrayOfBasicEnumS3D::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void ArrayOfEnumS3D<EN>::
Resize(int size, const EnumS3D<EN> &val, SV_CONTENT content)
{
    ArrayOfBasicEnumS3D::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline const RWArrayOfEnumS3DIter<EN> ArrayOfEnumS3D<EN>::
Begin()
{
    return RWArrayOfEnumS3DIter<EN>( ArrayOfBasicEnumS3D::Begin() );
}

template <typename EN>
inline const RArrayOfEnumS3DIter<EN> ArrayOfEnumS3D<EN>::
Begin() const
{
    return RArrayOfEnumS3DIter<EN>( ArrayOfBasicEnumS3D::Begin() );
}

template <typename EN>
inline const RWArrayOfEnumS3DIter<EN> ArrayOfEnumS3D<EN>::
RBegin()
{
    return RWArrayOfEnumS3DIter<EN>( ArrayOfBasicEnumS3D::RBegin() );
}

template <typename EN>
inline const RArrayOfEnumS3DIter<EN> ArrayOfEnumS3D<EN>::
RBegin() const
{
    return RArrayOfEnumS3DIter<EN>( ArrayOfBasicEnumS3D::RBegin() );
}

template <typename EN>
inline bool ArrayOfEnumS3D<EN>::
AnyEqual(const EnumS3D<EN> & ot) const
{
    return ArrayOfBasicEnumS3D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS3D<EN>::
AnyEqual(const ArrayOfEnumS3D & ot) const
{
    return ArrayOfBasicEnumS3D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS3D<EN>::
AllNotEqual(const EnumS3D<EN> & ot) const
{
    return ArrayOfBasicEnumS3D::AllNotEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumS3D<EN>::
AllNotEqual(const ArrayOfEnumS3D & ot) const
{
    return ArrayOfBasicEnumS3D::AllNotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS3D<EN>::
Equal(const EnumS3D<EN> & ot) const
{
    return ArrayOfBasicEnumS3D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS3D<EN>::
Equal(const ArrayOfEnumS3D & ot) const
{
    return ArrayOfBasicEnumS3D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS3D<EN>::
NotEqual(const EnumS3D<EN> & ot) const
{
    return ArrayOfBasicEnumS3D::NotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumS3D<EN>::
NotEqual(const ArrayOfEnumS3D & ot) const
{
    return ArrayOfBasicEnumS3D::NotEqual(ot);
}

// *****************************************************************************
// End ArrayOfEnumS3D template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RWArrayOfEnumM3DIter template implementation
// *****************************************************************************

template <typename EN>
inline RWArrayOfEnumM3DIter<EN>::
RWArrayOfEnumM3DIter( const RWArrayOfBasicEnumM3DIter & ot ) : RWArrayOfBasicEnumM3DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM3DIter<EN>::
RWArrayOfEnumM3DIter() : RWArrayOfBasicEnumM3DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM3DIter<EN>::
RWArrayOfEnumM3DIter(const RWArrayOfEnumM3DIter & ot) : RWArrayOfBasicEnumM3DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM3DIter<EN>::
~RWArrayOfEnumM3DIter()
{
    // Nothing to do
}

template <typename EN>
inline RWArrayOfEnumM3DIter<EN> & RWArrayOfEnumM3DIter<EN>::
operator ++ ()
{
    RWArrayOfBasicEnumM3DIter::operator ++();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM3DIter<EN> & RWArrayOfEnumM3DIter<EN>::
operator += (int v1)
{
    RWArrayOfBasicEnumM3DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM3DIter<EN> & RWArrayOfEnumM3DIter<EN>::
operator -- ()
{
    RWArrayOfBasicEnumM3DIter::operator --();
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM3DIter<EN> & RWArrayOfEnumM3DIter<EN>::
operator -= (int v1)
{
    RWArrayOfBasicEnumM3DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RWArrayOfEnumM3DIter<EN>::
operator == (const RWArrayOfEnumM3DIter & ot) const
{
    return RWArrayOfBasicEnumM3DIter::operator ==(ot);
}

template <typename EN>
inline bool RWArrayOfEnumM3DIter<EN>::
operator != (const RWArrayOfEnumM3DIter & ot) const
{
    return RWArrayOfBasicEnumM3DIter::operator !=(ot);
}

template <typename EN>
inline RWArrayOfEnumM3DIter<EN> & RWArrayOfEnumM3DIter<EN>::
operator = (const RWArrayOfEnumM3DIter & ot)
{
    RWArrayOfBasicEnumM3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RWArrayOfEnumM3DIter<EN> & RWArrayOfEnumM3DIter<EN>::
operator = (ArrayOfEnumM3D<EN> & ot)
{
    RWArrayOfBasicEnumM3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline EnumM3D<EN> & RWArrayOfEnumM3DIter<EN>::
operator * ()
{
    return *(reinterpret_cast<EnumM3D<EN>*>( &RWArrayOfBasicEnumM3DIter::operator *() ) );
}

template <typename EN>
inline const EnumM3D<EN> RWArrayOfEnumM3DIter<EN>::
operator * () const
{
    return EnumM3D<EN>( RWArrayOfBasicEnumM3DIter::operator *() );
}

template <typename EN>
inline void RWArrayOfEnumM3DIter<EN>::
Begin()
{
    RWArrayOfBasicEnumM3DIter::Begin();
}

template <typename EN>
inline void RWArrayOfEnumM3DIter<EN>::
RBegin()
{
    RWArrayOfBasicEnumM3DIter::RBegin();
}

template <typename EN>
inline bool RWArrayOfEnumM3DIter<EN>::
End() const
{
    return RWArrayOfBasicEnumM3DIter::End();
}

template <typename EN>
inline bool RWArrayOfEnumM3DIter<EN>::
REnd() const
{
    return RWArrayOfBasicEnumM3DIter::REnd();
}

// *****************************************************************************
// End RWArrayOfEnumM3DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin RArrayOfEnumM3DIter template implementation
// *****************************************************************************

template <typename EN>
inline RArrayOfEnumM3DIter<EN>::
RArrayOfEnumM3DIter( const RArrayOfBasicEnumM3DIter & ot ) : RArrayOfBasicEnumM3DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM3DIter<EN>::
RArrayOfEnumM3DIter() : RArrayOfBasicEnumM3DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM3DIter<EN>::
RArrayOfEnumM3DIter(const RArrayOfEnumM3DIter & ot) : RArrayOfBasicEnumM3DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM3DIter<EN>::
RArrayOfEnumM3DIter(const RWArrayOfEnumM3DIter<EN> & ot) : RArrayOfBasicEnumM3DIter( ot )
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM3DIter<EN>::
~RArrayOfEnumM3DIter()
{
    // Nothing to do
}

template <typename EN>
inline RArrayOfEnumM3DIter<EN> & RArrayOfEnumM3DIter<EN>::
operator ++ ()
{
    RArrayOfBasicEnumM3DIter::operator ++();
    return *this;
}


template <typename EN>
inline RArrayOfEnumM3DIter<EN> & RArrayOfEnumM3DIter<EN>::
operator += (int v1)
{
    RArrayOfBasicEnumM3DIter::operator +=(v1);
    return *this;
}

template <typename EN>
inline RArrayOfEnumM3DIter<EN> & RArrayOfEnumM3DIter<EN>::
operator -- ()
{
    RArrayOfBasicEnumM3DIter::operator --();
    return *this;
}

template <typename EN>
inline RArrayOfEnumM3DIter<EN> & RArrayOfEnumM3DIter<EN>::
operator -= (int v1)
{
    RArrayOfBasicEnumM3DIter::operator -=(v1);
    return *this;
}

template <typename EN>
inline bool RArrayOfEnumM3DIter<EN>::
operator == (const RArrayOfEnumM3DIter & ot) const
{
    return RArrayOfBasicEnumM3DIter::operator ==(ot);
}

template <typename EN>
inline bool RArrayOfEnumM3DIter<EN>::
operator != (const RArrayOfEnumM3DIter & ot) const
{
    return RArrayOfBasicEnumM3DIter::operator !=(ot);
}

template <typename EN>
inline RArrayOfEnumM3DIter<EN> & RArrayOfEnumM3DIter<EN>::
operator = (const RArrayOfEnumM3DIter & ot)
{
    RArrayOfBasicEnumM3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumM3DIter<EN> & RArrayOfEnumM3DIter<EN>::
operator = (const RWArrayOfEnumM3DIter<EN> & ot)
{
    RArrayOfBasicEnumM3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline RArrayOfEnumM3DIter<EN> & RArrayOfEnumM3DIter<EN>::
operator = (const ArrayOfEnumM3D<EN> & ot)
{
    RArrayOfBasicEnumM3DIter::operator =(ot);
    return *this;
}

template <typename EN>
inline const EnumM3D<EN> RArrayOfEnumM3DIter<EN>::
operator * () const
{
    return EnumM3D<EN>( RArrayOfBasicEnumM3DIter::operator *() );
}

template <typename EN>
inline void RArrayOfEnumM3DIter<EN>::
Begin()
{
    RArrayOfBasicEnumM3DIter::Begin();
}

template <typename EN>
inline void RArrayOfEnumM3DIter<EN>::
RBegin()
{
    RArrayOfBasicEnumM3DIter::RBegin();
}

template <typename EN>
inline bool RArrayOfEnumM3DIter<EN>::
End() const
{
    return RArrayOfBasicEnumM3DIter::End();
}

template <typename EN>
inline bool RArrayOfEnumM3DIter<EN>::
REnd() const
{
    return RArrayOfBasicEnumM3DIter::REnd();
}

// *****************************************************************************
// End RArrayOfEnumM3DIter template implementation
// *****************************************************************************

// *****************************************************************************
// Begin ArrayOfEnumM3D template implementation
// *****************************************************************************

template <typename EN>
inline ArrayOfEnumM3D<EN>::
ArrayOfEnumM3D( const ArrayOfBasicEnumM3D & ot ) : ArrayOfBasicEnumM3D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM3D<EN>::
ArrayOfEnumM3D(int size) : ArrayOfBasicEnumM3D( typeid(EN), size )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM3D<EN>::
ArrayOfEnumM3D(int size, const EnumM3D<EN> &val) : ArrayOfBasicEnumM3D( typeid(EN), size, val )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM3D<EN>::
ArrayOfEnumM3D(const MagicVar & ot) : ArrayOfBasicEnumM3D( typeid(EN), static_cast<const ArrayOfEnumM3D&>(ot) )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM3D<EN>::
ArrayOfEnumM3D(ArrayOfEnumM3D & ot) : ArrayOfBasicEnumM3D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM3D<EN>::
ArrayOfEnumM3D(const ArrayOfEnumM3D & ot) : ArrayOfBasicEnumM3D( typeid(EN), ot )
{
    // Nothing to do
}

template <typename EN>
inline ArrayOfEnumM3D<EN>::
~ArrayOfEnumM3D()
{
    // Nothing to do
}

template <typename EN>
inline EnumM3D<EN> & ArrayOfEnumM3D<EN>::
operator [] (int v1)
{
    return *(reinterpret_cast<EnumM3D<EN>*>( &ArrayOfBasicEnumM3D::operator [](v1) ) );
}

template <typename EN>
inline const EnumM3D<EN> ArrayOfEnumM3D<EN>::
operator [] (int v1) const
{
    return EnumM3D<EN>( ArrayOfBasicEnumM3D::operator [](v1) );
}

template <typename EN>
inline bool ArrayOfEnumM3D<EN>::
operator == (const MagicVar & ot) const
{
    return ArrayOfBasicEnumM3D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM3D<EN>::
operator != (const MagicVar & ot) const
{
    return ArrayOfBasicEnumM3D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumM3D<EN>::
operator == (const EnumM3D<EN> & ot) const
{
    return ArrayOfBasicEnumM3D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM3D<EN>::
operator == (const ArrayOfEnumM3D & ot) const
{
    return ArrayOfBasicEnumM3D::operator ==(ot);
}

template <typename EN>
inline bool ArrayOfEnumM3D<EN>::
operator != (const EnumM3D<EN> & ot) const
{
    return ArrayOfBasicEnumM3D::operator !=(ot);
}

template <typename EN>
inline bool ArrayOfEnumM3D<EN>::
operator != (const ArrayOfEnumM3D & ot) const
{
    return ArrayOfBasicEnumM3D::operator !=(ot);
}

template <typename EN>
inline ArrayOfEnumM3D<EN> & ArrayOfEnumM3D<EN>::
operator = (const MagicVar & ot)
{
    ArrayOfBasicEnumM3D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM3D<EN> & ArrayOfEnumM3D<EN>::
operator = (const EnumM3D<EN> & ot)
{
    ArrayOfBasicEnumM3D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM3D<EN> & ArrayOfEnumM3D<EN>::
operator = (ArrayOfEnumM3D & ot)
{
    ArrayOfBasicEnumM3D::operator =(ot);
    return *this;
}

template <typename EN>
inline ArrayOfEnumM3D<EN> & ArrayOfEnumM3D<EN>::
operator = (const ArrayOfEnumM3D & ot)
{
    ArrayOfBasicEnumM3D::operator =(ot);
    return *this;
}

template <typename EN>
inline void ArrayOfEnumM3D<EN>::
SetFixedType(SV_TYPE type)
{
    ArrayOfBasicEnumM3D::SetFixedType(type);
}

template <typename EN>
inline SV_TYPE ArrayOfEnumM3D<EN>::
GetArrayType () const
{
    return ArrayOfBasicEnumM3D::GetArrayType();
}

template <typename EN>
inline void ArrayOfEnumM3D<EN>::
SetFixedConfig(SV_CONFIG config)
{
    ArrayOfBasicEnumM3D::SetFixedConfig(config);
}

template <typename EN>
inline SV_CONFIG ArrayOfEnumM3D<EN>::
GetArrayConfig () const
{
    return ArrayOfBasicEnumM3D::GetArrayConfig();
}

template <typename EN>
inline const ArrayOfEnumM3D<EN> ArrayOfEnumM3D<EN>::
Slice(int start, int end) const
{
    return ArrayOfEnumM3D<EN>( ArrayOfBasicEnumM3D::Slice(start, end) );
}

template <typename EN>
inline ArrayOfEnumM3D<EN> ArrayOfEnumM3D<EN>::
Slice(int start, int end)
{
    return ArrayOfEnumM3D<EN>( ArrayOfBasicEnumM3D::Slice(start, end) );
}

template <typename EN>
inline int ArrayOfEnumM3D<EN>::
GetSize() const
{
    return ArrayOfBasicEnumM3D::GetSize();
}

template <typename EN>
inline void ArrayOfEnumM3D<EN>::
Resize(int size, SV_CONTENT content)
{
    ArrayOfBasicEnumM3D::Resize(typeid(EN), size, content);
}

template <typename EN>
inline void ArrayOfEnumM3D<EN>::
Resize(int size, const EnumM3D<EN> &val, SV_CONTENT content)
{
    ArrayOfBasicEnumM3D::Resize(typeid(EN), size, val, content);
}

template <typename EN>
inline const RWArrayOfEnumM3DIter<EN> ArrayOfEnumM3D<EN>::
Begin()
{
    return RWArrayOfEnumM3DIter<EN>( ArrayOfBasicEnumM3D::Begin() );
}

template <typename EN>
inline const RArrayOfEnumM3DIter<EN> ArrayOfEnumM3D<EN>::
Begin() const
{
    return RArrayOfEnumM3DIter<EN>( ArrayOfBasicEnumM3D::Begin() );
}

template <typename EN>
inline const RWArrayOfEnumM3DIter<EN> ArrayOfEnumM3D<EN>::
RBegin()
{
    return RWArrayOfEnumM3DIter<EN>( ArrayOfBasicEnumM3D::RBegin() );
}

template <typename EN>
inline const RArrayOfEnumM3DIter<EN> ArrayOfEnumM3D<EN>::
RBegin() const
{
    return RArrayOfEnumM3DIter<EN>( ArrayOfBasicEnumM3D::RBegin() );
}

template <typename EN>
inline bool ArrayOfEnumM3D<EN>::
AnyEqual(const EnumM3D<EN> & ot) const
{
    return ArrayOfBasicEnumM3D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM3D<EN>::
AnyEqual(const ArrayOfEnumM3D & ot) const
{
    return ArrayOfBasicEnumM3D::AnyEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM3D<EN>::
AllNotEqual(const EnumM3D<EN> & ot) const
{
    return ArrayOfBasicEnumM3D::AllNotEqual(ot);
}

template <typename EN>
inline bool ArrayOfEnumM3D<EN>::
AllNotEqual(const ArrayOfEnumM3D & ot) const
{
    return ArrayOfBasicEnumM3D::AllNotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM3D<EN>::
Equal(const EnumM3D<EN> & ot) const
{
    return ArrayOfBasicEnumM3D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM3D<EN>::
Equal(const ArrayOfEnumM3D & ot) const
{
    return ArrayOfBasicEnumM3D::Equal(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM3D<EN>::
NotEqual(const EnumM3D<EN> & ot) const
{
    return ArrayOfBasicEnumM3D::NotEqual(ot);
}

template <typename EN>
inline const BoolS1D ArrayOfEnumM3D<EN>::
NotEqual(const ArrayOfEnumM3D & ot) const
{
    return ArrayOfBasicEnumM3D::NotEqual(ot);
}

// *****************************************************************************
// End ArrayOfEnumM3D template implementation
// *****************************************************************************

/** @endcond */
} // namespace UTL 

