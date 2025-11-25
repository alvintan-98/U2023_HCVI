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
/** @file
@brief Defines @ref String "String" structured variables */
// StringS class
/** @defgroup String String
@{
@ingroup StructuredVariables
*/

/** @brief Class for StringS */
class StringS : public BasicVar
{
    /** @defgroup StringS Site-Less String
    @{
    @ingroup String
    */
public:
    // Administration
    /** @defgroup STRS_INSTANTIATION Instantiation and Initialization
    @{
    @ingroup StringS
    */
    /**
    @par Constructors
    
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS(); }
         @cell{ Instantiates the variable as an empty string.  }
      @endrow
      @startrow
         @cell{ StringS(const char * val\, int reserve_size = 0); }
         @cell{ Instantiates the variable and initializes it with the value of the char*.  }
      @endrow
      @startrow
         @cell{ StringS(const StringS&amp; val); }
         @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
      @endrow
      @startrow
         @cell{ ~%StringS(); }
         @cell{ Destructor called when object is destroyed.  }
      @endrow
    @endtable
    @par Example
              
    @code
StringS SVar1; // Empty
StringS SVar2("Hello"); // Initialized with "Hello"
StringS SVar2 = "Hello"; // Same as above
StringS SVar3 = SVar2; // Initialized from another StringS
    @endcode
    */
    StringS(const char *st = NULL, int reserve_size = 0);    // default and initialization constructor
    /** See @ref StringS() */
    explicit StringS(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref StringS() */
    StringS(const StringS &);                           // copy constructor
    /** See @ref StringS() */
    ~StringS();                                         // destructor
    /** @} */

    // index operator
    /** @defgroup STRS_INDEX Index operators
    @{
    @ingroup StringS
    */
    /**
    @anchor StringSOperBracket "StringS::operator [] (int position)" 
    @par Index Operators
    
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ operator[] (int position); }
         @cell{ Access to a character at a given zero-based position. }
      @endrow
    @endtable
    */
    char & operator [] (int position);
    /** See @ref StringSOperBracket */
    char operator [] (int position) const;
    /** @} */
    // Concatenation
    /** @defgroup STRS_CONCAT Concatenation operators
    @{
    @ingroup StringS
    */
    /** 
    @anchor StringSOperPlus "StringS::operator + (concatenate)" 
    @par Concatenation Operators
    
    @starttable
      @startrow
        @header{ Operator }
        @header{ Description }
        @header{ Synopsis }
      @endrow
      @startrow
         @cell{ + }
         @cell{ Concatenation with a fundamental value. }
         @cell{ const operator+ (const char* val); }
      @endrow
      @startrow
         @cell{ + }
         @cell{ Concatenation with a value of the same type. }
         @cell{ const operator+ (const &gt;type&lt;&amp; val) const; }
      @endrow
    @endtable
    */
    StringS operator + (const char *) const;            // addition
    /** See @ref StringSOperPlus */
    StringS operator + (const StringS &) const;         // addition
    /** See @ref StringSOperPlus */
    StringS operator + ( const BasicVar & ) const;      // addition
    /** @} */
    // Conditional operators
    /** @defgroup STRS_COND Conditional operators
    @{
    @ingroup StringS
    */
    /** 
    @anchor StringSCond "StringS Conditional Operators" 
    @par Conditional Operators
    
    Note that the following conditional operators are defined for strings as an
    ASCII compare for each character. The comparison continues until the end of one
    or both strings is reached; a difference in the lengths matters only for
    the "==" operator.
    @starttable
      @startrow
         @header{ Operator }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ == }
         @cell{ Logical equal with a value of a fundamental type. }
         @cell{ bool operator== (const char* val) const; }
      @endrow
      @startrow
         @cell{ == }
         @cell{ Logical equal with a value of the same type. }
         @cell{ bool operator== (const StringS&amp; val) const; }
      @endrow
      @startrow
         @cell{ != }
         @cell{ Logical not-equal with a value of a fundamental type. }
         @cell{ bool operator!= (const char* val) const; }
      @endrow
      @startrow
         @cell{ != }
         @cell{ Logical not-equal with a value of the same type. }
         @cell{ bool operator!= (const StringS&amp; val) const; }
      @endrow
      @startrow
         @cell{ < }
         @cell{ Logical less-than with a value of a fundamental type. }
         @cell{ bool operator&lt; (const char* val) const; }
      @endrow
      @startrow
         @cell{ < }
         @cell{ Logical less-than with a value of the same type. }
         @cell{ bool operator&lt; (const StringS&amp; val) const; }
      @endrow
      @startrow
         @cell{ <= }
         @cell{ Logical less-or-equal with a value of a fundamental type. }
         @cell{ bool operator&lt;= (const char* val) const; }
      @endrow
      @startrow
         @cell{ <= }
         @cell{ Logical less-or-equal with a value of the same type. }
         @cell{ bool operator&lt;= (const StringS&amp; val) const; }
      @endrow
      @startrow
         @cell{ > }
         @cell{ Logical greater-than with a value of a fundamental type. }
         @cell{ bool operator&gt; (const char* val) const; }
      @endrow
      @startrow
         @cell{ > }
         @cell{ Logical greater-than with a value of the same type. }
         @cell{ bool operator&gt; (const StringS&amp; val) const; }
      @endrow
      @startrow
         @cell{ >= }
         @cell{ Logical greater-or-equal with a value of a fundamental type. }
         @cell{ bool operator&gt;= (const char* val) const; }
      @endrow
      @startrow
         @cell{ >= }
         @cell{ Logical greater-or-equal with a value of the same type. }
         @cell{ bool operator&gt;= (const StringS&amp; val) const; }
      @endrow
    @endtable
    */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref StringSCond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref StringSCond */
    bool operator == (const char *) const;              // logical equal
    /** See @ref StringSCond */
    bool operator == (const StringS &) const;           // logical equal
    /** See @ref StringSCond */
    bool operator != (const char *) const;              // logical not equal
    /** See @ref StringSCond */
    bool operator != (const StringS &) const;           // logical not equal
    /** See @ref StringSCond */
    bool operator < (const char *) const;               // logical less than
    /** See @ref StringSCond */
    bool operator < (const StringS &) const;            // logical less than
    /** See @ref StringSCond */
    bool operator <= (const char *) const;              // logical less than or equal
    /** See @ref StringSCond */
    bool operator <= (const StringS &) const;           // logical less than or equal
    /** See @ref StringSCond */
    bool operator > (const char *) const;               // logical greater than
    /** See @ref StringSCond */
    bool operator > (const StringS &) const;            // logical greater than
    /** See @ref StringSCond */
    bool operator >= (const char *) const;              // logical greater than or equal
    /** See @ref StringSCond */
    bool operator >= (const StringS &) const;           // logical greater than or equal
    /** @} */
    // Assignment operators
    /** @defgroup STRS_ASSIGN Assignment operators
    @{
    @anchor StringSOperEqual "StringS Assignment Operators" 
    @ingroup StringS
    */
    /** 
    @par Assignment Operators
    
    @starttable
      @startrow
         @header{ Operator }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ = }
         @cell{ Assign a value of a fundamental type. }
         @cell{ StringS&amp; operator= (const char* val); }
      @endrow
      @startrow
         @cell{ = }
         @cell{ Assign a value of the same type. }
         @cell{ StringS&amp; operator= (const StringS&amp; val); }
      @endrow
      @startrow
         @cell{ += }
         @cell{ Add-assign (concatenate) with a value of a fundamental type. }
         @cell{ StringS&amp; operator+= (const char* val); }
      @endrow
      @startrow
         @cell{ += }
         @cell{ Add-assign (concatenate) with a value of the same type. }
         @cell{ StringS&amp; operator+= (const StringS&amp; val); }
      @endrow
    @endtable
    */
    StringS &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref StringSOperEqual */
    StringS &operator = (const char *);                 // equal
    /** See @ref StringSOperEqual */
    StringS &operator = (const StringS &);              // equal
    /** See @ref StringSOperEqual */
    StringS &operator += (const char *);                // plus equal
    /** See @ref StringSOperEqual */
    StringS &operator += (const StringS &);             // plus equal
    /** @} */
    // Casting operators
    /** @defgroup STRS_CAST Casting operators
    @{
    @ingroup StringS
    */
    /** 
    @par Casting Operators
    
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ operator const char*(); }
         @cell{ Type cast to the fundamental type. }
      @endrow
    @endtable
    @par Example
              
    @code
StringS SVarM = "Hello";
if (SVarS == "Hello there") ... // True if strings match
    SVarS += "world!";
    @endcode
    */
    operator const char * () const;                     // get an const char * back
    /** @} */
    // Services
    /** @defgroup STRS_SERVICES String Length, Search, and Edit Routines
    @{
    @ingroup StringS
    */
    // return the length of the string
    /** 
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ IntS Length () const; }
         @cell{ String length. }
      @endrow
    @endtable
    @par Example

    @code
StringS SVar = "Hello";
IntS LenS = Svar.Length();
    @endcode
    */
    const IntS Length() const;
    // insert a string at specified position
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS&amp; Insert (IntS position\, const StringS str); }
         @cell{ Insert a string at a given single-site zero-based position. This method will operate with fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringS SVar = "Hello again";
SVar.Insert (6, "there "); // Yields "Hello there again"
    @endcode
    */
    StringS &Insert(const IntS &position, const StringS &str);
    // erase string from specified position for
    // specified number of characters.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS&amp; Erase (IntS position\, IntS length); }
         @cell{ Erases a part of the string at a given zero-based position. This method will operate with fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringS SVar = "Hello there again";
SVar.Erase (6, 6); // Yields "Hello again"
    @endcode
    */
    StringS &Erase(const IntS &position, const IntS &length);
    // erase the complete string.
    /**
    
    - Erase()
    
    @par Description
    
    Erase the string completely.
    
    @par Example

    @code
StringS SVar = "Hello there";
SVar.Erase (); // Yields empty string ""
    @endcode
    */
    StringS &Erase();
    // replaces specified range of string with
    // specified string.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS& Replace (IntS position\, IntS length\, const StringS str); }
         @cell{ Replaces part of a string at a given single-site zero-based position. This method will operate with fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringS SVar = "Hello there again";
SVar.Replace (6, 5, "back"); // Yields "Hello back again"
    @endcode
    */
    StringS &Replace(const IntS &position, const IntS& length, const StringS &str);
    // Search forward to find a specified string 
    // starting at specified position.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ IntS Find (const StringS str\, IntS position = 0) const; }
         @cell{ Returns the zero-based position of a substring in the string. A single-site start search position can be specified. A negative value is returned if the substring cannot be found. This method will operate with fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringS SVar = "Hello there again";
IntS Pos = SVar.Find ("there"); // Yields 6
    @endcode
    */
    const IntS Find(const StringS &str, int position = 0) const;
    // Search backward to find a specified string 
    // starting at specified position.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ IntS RFind (const StringS str\, IntS position = 0) const ; }
         @cell{ Returns the zero-based position of a substring in the string by searching backwards from the end. A single-site start search position can be specified. A negative value is returned if the substring cannot be found. This method will operate with fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringS SVar = "Hello there there again";
IntS Pos = SVar.RFind ("there"); // Yields 12
    @endcode
    */
    const IntS RFind(const StringS &str, int position = StringEnd) const;
    // Return a sub portion of the string based
    // on specified position and length. Passing
    // StringEnd for length will return to the
    // end of the string.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS Substring (IntS position\, IntS length) const; }
         @cell{ Returns a substring from a given zero-based single-site position. This method will operate with fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringS SVar = "Hello there again";
StringS SSub = SVar.Substring (6, 5); // Yields "there"
    @endcode
    */
    const StringS Substring(const IntS &position, const IntS &length) const;
    /** @} STRS_SERVICES */
/** @} StringS */

    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_SCALAR_S;
protected:
    explicit StringS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// StringM class

/** @brief Class for StringM */
class StringM : public BasicVar
{
    /** @defgroup StringM Multi-site String
    @{
    @ingroup String
    */
public:
    // Administration
    /** @defgroup STRM_INSTANTIATION Instantiation and Initialization
    @{
    @ingroup StringM
    */
    /**
    @par Constructors
    
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringM(); }
         @cell{ Instantiates the variable as an empty string.  }
      @endrow
      @startrow
         @cell{ StringM(const char * val); }
         @cell{ Instantiates the variable and initializes all loaded sites with a single value of the corresponding fundamental type.  }
      @endrow
      @startrow
         @cell{ StringM(const char * val\, int reserve_size = 0); }
         @cell{ Instantiates the variable at a specific size and initializes all loaded sites with a single value of the corresponding fundamental type.  }
      @endrow
      @startrow
         @cell{ StringM(const StringM&amp; val); }
         @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
      @endrow
      @startrow
         @cell{ StringM (const StringS&amp; val); }
         @cell{ Instantiates the variable and initializes it from a single-site value.  }
      @endrow
    @endtable
    @par Example

    @code
StringS SVar1; // Empty
StringM SVar2("Hello"); // All loaded sites initialized with "Hello"
StringM SVar2 = "Hello"; // Same as above
StringM SVar3 (SVar2); // Initialized from multi-site
StringM SVar3 = SVar2; // Same as above
StringM SVar4 = SVar1; // Initialized from single-site
    @endcode
    */
    StringM();
    /** See @ref StringM() */
    StringM(const char *st, int reserve_size = 0);      // initialization constructor
    /** See @ref StringM() */
    StringM(const StringS &);                           // initialization constructor
    /** See @ref StringM() */
    explicit StringM(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref StringM() */
    StringM(const StringM &);                           // copy constructor
    /** See @ref StringM() */
    ~StringM();                                         // destructor
    /** @} */

    // Special operators
    /** @defgroup STRM_INDEX Index operators
    @{
    @ingroup StringM
    */
    /**
    @anchor StringMOperBracket "StringM::operator [] (SITE site)" 
    @par Index Operators
    
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS operator[] (SITE site); }
         @cell{ Site value access.  }
      @endrow
    @endtable
    */
    StringSRef operator [] (SITE);                        // access to data on specified site
    /** See @ref StringMOperBracket */
    const StringS operator [] (SITE) const;             // safe access version for reading
    /** @} */
    // Concatenation
    /** @defgroup STRM_CONCAT Concatenation operators
    @{
    @ingroup StringM
    */
    /** 
    @anchor StringMOperPlus "StringM::operator + (concatenate)" 
    @par Concatenation Operators
    
    @starttable
      @startrow
         @header{ Operator }
         @header{ Valid Types }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ + }
         @cell{ const String operator+ (const char* val); }
         @cell{ All String types }
         @cell{ Concatenation with a fundamental value. Acts on all active sites. }
      @endrow
      @startrow
         @cell{ + }
         @cell{ const String operator+ (const String& val) const; }
         @cell{ All String types }
         @cell{ Concatenation with a value of the same type. Acts on all active sites. }
      @endrow
      @startrow
         @cell{ + }
         @cell{ const StringM operator+ (const StringS& val) const; }
         @cell{ All StringM and StringM arrays }
         @cell{ Concatenation with a single-site value. Acts on all active sites. }
      @endrow
    @endtable
    */
    const StringM operator + (const char *) const;      // addition
    /** See @ref StringSOperPlus */
    const StringM operator + (const StringS &) const;   // addition
    /** See @ref StringSOperPlus */
    const StringM operator + (const StringM &) const;   // addition
    /** @} */
    // Conditional operators
    /** @defgroup STRM_COND Conditional Operators & BIFs
    @{
    @ingroup StringM
    */
    /** 
    @anchor StringMCond "StringM Conditional Operators" 
    @par Conditional Operators
    
    Note that the following conditional operators are defined for strings as an
    ASCII compare for each character. The comparison continues until the end of one
    or both strings is reached; a difference in the lengths matters only for
    the "==" operator.
    @starttable
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ == }
         @cell{ Logical equal with a value of a fundamental type. }
         @cell{ bool operator== (const char* val) const; }
      @endrow
      @startrow
         @cell{ == }
         @cell{ Logical equal with a value of the same type. }
         @cell{ bool operator== (const StringM&amp; val) const; }
      @endrow
       @startrow
         @cell{ == }
         @cell{ Logical equal with a single-site value. Returns <i>true</i> only if all active sites satisfy the condition.  }
         @cell{ bool operator== (const StringS&amp; val) const; }
      @endrow
      @startrow
         @cell{ != }
         @cell{ Logical not-equal with a value of a fundamental type. Returns <i>true</i> only if all active sites satisfy the condition.  }
         @cell{ bool operator!= (const char* val) const; }
      @endrow
      @startrow
         @cell{ != }
         @cell{ Logical not-equal with a value of the same type. Returns <i>true</i> only if all active sites satisfy the condition.  }
         @cell{ bool operator!= (const StringM&amp; val) const; }
      @endrow
      @startrow
         @cell{ != }
         @cell{ Logical not-equal with a single-site value. Returns <i>true</i> only if all active sites satisfy the condition.  }
         @cell{ bool operator!= (const StringS&amp; val) const; }
      @endrow
      @startrow
         @cell{ < }
         @cell{ Logical less-than with a value of a fundamental type. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&lt; (const char* val) const; }
      @endrow
      @startrow
         @cell{ < }
         @cell{ Logical less-than with a value of the same type. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&lt; (const StringM&amp; val) const; }
      @endrow
      @startrow
         @cell{ < }
         @cell{ Logical less-than with a single-site value. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&lt; (const StringS&amp; val) const; }
      @endrow
      @startrow
         @cell{ <= }
         @cell{ Logical less-or-equal with a value of a fundamental type. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&lt;= (const char* val) const; }
      @endrow
      @startrow
         @cell{ <= }
         @cell{ Logical less-or-equal with a value of the same type. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&lt;= (const StringM&amp; val) const; }
      @endrow
      @startrow
         @cell{ <= }
         @cell{ Logical less-or-equal with a single-site value. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&lt;= (const StringS&amp; val) const; }
      @endrow
      @startrow
         @cell{ > }
         @cell{ Logical greater-than with a value of a fundamental type. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&gt; (const char* val) const; }
      @endrow
      @startrow
         @cell{ > }
         @cell{ Logical greater-than with a value of the same type. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&gt; (const StringM&amp; val) const; }
      @endrow
      @startrow
         @cell{ > }
         @cell{ Logical greater-than with a single-site value. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&gt; (const StringS&amp; val) const; }
      @endrow
      @startrow
         @cell{ >= }
         @cell{ Logical greater-or-equal with a value of a fundamental type. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&gt;= (const char* val) const; }
      @endrow
      @startrow
         @cell{ >= }
         @cell{ Logical greater-or-equal with a value of the same type. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&gt;= (const StringM&amp; val) const; }
      @endrow
      @startrow
         @cell{ >= }
         @cell{ Logical greater-or-equal with a single-site value. Returns <i>true</i> only if all active sites satisfy the condition. }
         @cell{ bool operator&gt;= (const StringS&amp; val) const; }
      @endrow
    @endtable
    */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref StringMCond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref StringMCond */
    bool operator == (const char *) const;              // logical equal
    /** See @ref StringMCond */
    bool operator == (const StringS &) const;           // logical equal
    /** See @ref StringMCond */
    bool operator == (const StringM &) const;           // logical equal
    /** See @ref StringMCond */
    bool operator != (const char *) const;              // logical not equal
    /** See @ref StringMCond */
    bool operator != (const StringS &) const;           // logical not equal
    /** See @ref StringMCond */
    bool operator != (const StringM &) const;           // logical not equal
    /** See @ref StringMCond */
    bool operator < (const char *) const;               // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringS &) const;            // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringM &) const;            // logical less than
    /** See @ref StringMCond */
    bool operator <= (const char *) const;              // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringS &) const;           // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringM &) const;           // logical less than or equal
    /** See @ref StringMCond */
    bool operator > (const char *) const;               // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringS &) const;            // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringM &) const;            // logical greater than
    /** See @ref StringMCond */
    bool operator >= (const char *) const;              // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringS &) const;           // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringM &) const;           // logical greater than or equal
    /** @} */
    // Assignment operators
    /** @defgroup STRM_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup StringM
    */
    /** 
    @anchor StringMOperEqual "StringM Assignment Operators" 
    @par Assignment Operators
    
    @starttable
      @startrow
         @header{ Operator }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ = }
         @cell{ Assign a value of a fundamental type. Acts on all active sites. }
         @cell{ StringM&amp; operator= (const char* val); }
      @endrow
      @startrow
         @cell{ = }
         @cell{ Assign a value of the same type. Acts on all active sites. }
         @cell{ StringM&amp; operator= (const StringM&amp; val); }
      @endrow
      @startrow
         @cell{ = }
         @cell{ Assign a single-site value. Acts on all active sites. }
         @cell{ StringM&amp; operator= (const StringS&amp; val); }
      @endrow
      @startrow
         @cell{ += }
         @cell{ Add-assign (concatenate) with a value of a fundamental type. Acts on all active sites. }
         @cell{ StringM&amp; operator+= (const char* val); }
      @endrow
      @startrow
         @cell{ += }
         @cell{ Add-assign (concatenate) with a value of the same type. Acts on all active sites. }
         @cell{ StringM&amp; operator+= (const StringM&amp; val); }
      @endrow
      @startrow
         @cell{ += }
         @cell{ Add-assign (concatenate) with a single-site value. Acts on all active sites. }
         @cell{ StringM&amp; operator+= (const StringS&amp; val); }
      @endrow
    @endtable
    */
    StringM &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref StringMOperEqual */
    StringM &operator = (const char *);                 // equal
    /** See @ref StringMOperEqual */
    StringM &operator = (const StringS &);              // equal
    /** See @ref StringMOperEqual */
    StringM &operator = (const StringM &);              // equal
    /** See @ref StringMOperEqual */
    StringM &operator += (const char *);                // plus equal
    /** See @ref StringMOperEqual */
    StringM &operator += (const StringS &);             // plus equal
    /** See @ref StringMOperEqual */
    StringM &operator += (const StringM &);             // plus equal
    /** @} */
    // Services
    /** @defgroup STRM_SERVICES String Length, Search, and Edit Routines
    @{
    @ingroup StringM
    */
    // return the length of the string
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ IntM Length () const; }
         @cell{ String length. }
      @endrow
    @endtable
    @par Example

    @code
StringM SVar = "Hello";
SVar[SITE1] = "Hello there";
IntM LenM = Svar.Length();
    @endcode
    */
    const IntM Length() const;
    // insert a string at specified position
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringM&amp; Insert (IntS position\, const StringM str); }
         @cell{ Insert a string at a given single-site zero-based position. This method will operate with fundamental values. }
      @endrow
      @startrow
         @cell{ StringM&amp; Insert (IntM position\, const StringM str); }
         @cell{ Insert a string at a given multi-site zero-based position. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringM SVar = "Hello again";
SVar.Insert (6, "there "); // Yields "Hello there again"
    @endcode
    */
    StringM &Insert(const IntM &position, const StringM &str);
    // erase string from specified position for
    // specified number of characters.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringM&amp; Erase (IntS position\, IntS length); }
         @cell{ Erases a part of the string at a given zero-based position. This method will operate with fundamental values. }
      @endrow
      @startrow
         @cell{ StringM&amp; Erase (IntM position\, IntM length); }
         @cell{ Erases a part of the string at a given zero-based position. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringM SVar = "Hello there again";
SVar.Erase (6, 6); // Yields "Hello again"
    @endcode
    */
    StringM &Erase(const IntM &position, const IntM &length);
    // erase the complete string.
    /** See @ref StringS::Erase() */
    StringM &Erase();
    // replaces specified range of string with
    // specified string.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringM&amp; Replace (IntS position\, IntS length\, const StringM str); }
         @cell{ Replaces part of a string at a given single-site zero-based position. This method will operate with fundamental values. }
      @endrow
      @startrow
         @cell{ StringM&amp; Replace (IntM position\, IntM length\, const StringM str); }
         @cell{ Replaces part of a string at a given single-site zero-based position. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringM SVar = "Hello there again";
SVar.Replace (6, 5, "back"); // Yields "Hello back again"
    @endcode
    */
    StringM &Replace(const IntM &position, const IntM& length, const StringM &str);
    // Search forward to find a specified string 
    // starting at specified position.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ IntM Find (const StringM str\, IntM position) const; }
         @cell{ Returns the zero-based position of a substring in the string. A multi-site start search position can be specified. A negative value is returned if the substring cannot be found. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringM SVar = "Hello there again";
IntM Pos = SVar.Find ("there"); // Yields a multi-site 6
    @endcode
    */
    const IntM Find(const StringM &str) const;
    /** See @ref Find() */
    const IntM Find(const StringM &str, const IntM &position) const;
    // Search backward to find a specified string 
    // starting at specified position.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ IntM RFind (const StringM str\, IntM position) const; }
         @cell{ Returns the zero-based position of a substring in the string by searching backwards from the end. A multi-site start search position can be specified. A negative value is returned if the substring cannot be found. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringM SVar = "Hello there there again";
IntM Pos = SVar.RFind ("there"); // Yields a multi-site 12
    @endcode
    */
    const IntM RFind(const StringM &str) const;
    /** See @ref RFind() */
    const IntM RFind(const StringM &str, const IntM &position) const;
    // Return a sub portion of the string based
    // on specified position and length. Passing
    // StringEnd for length will return to the
    // end of the string.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringM Substring (IntS position\, IntS length) const; }
         @cell{ Returns a substring from a given zero-based position. This method will operate with fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringS SVar = "Hello there again";
StringS SSub = SVar.Substring (6, 5); // Yields "there"
    @endcode
    */
    const StringM Substring(const IntM &position, const IntM &length) const;
    // returns true if value in any site is equal to same
    // site on the specified variable.
    /** @} STRM_SERVICES */

    /** @defgroup STRM_COND Conditional Operators & BIFs
    @{
    @ingroup StringM
    */
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool AnyEqual (const StringM val) const; }
         @startcell 
            Logical equal with a value of the same type. Returns <i>true</i> if at least one 
            active site satisfies the condition. This 
            method will operate with single-site and fundamental values. 
         @endcell
      @endrow
    @endtable
    @par Example

    @code
StringM Var1 = "Hello";
Var1[SITE1] = "World";
if (Var1.AnyEqual("World")) ... // Site 1 matches the condition
    @endcode
    */
    bool AnyEqual(const StringM &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool AllNotEqual (const StringM val) const; }
         @startcell 
            Logical not-equal with a value of the same type. Returns <i>true</i> if all active
            sites satisfies the condition. This method will 
            operate with single-site and fundamental values.
         @endcell
      @endrow
    @endtable
    @par Example

    @code
StringM Var1 = "Hello";
Var1[SITE1] = "World";
if (Var1.AllNotEqual("Hello")) ... // If all sites matches the condition...
    @endcode
    */
    bool AllNotEqual(const StringM &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool AnyLess (const StringM val) const; }
         @cell{ Logical less-than with a value of the same type. Returns <i>true</i> if at least one active site satisfies the condition. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringM Var1 = "bbb";
Var1[SITE1] = "aaa";
if (Var1.AnyLess("bbb")) ... // Site 1 matches the condition
    @endcode
    */
    bool AnyLess(const StringM &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool AnyLessOrEqual (const StringM val) const; }
         @cell{ Logical less-or-equal with a value of the same type. Returns <i>true</i> if at least one active site satisfies the condition. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringM Var1 = "bbb";
Var1[SITE1] = "aaa";
if (Var1.AnyLessOrEqual("aaa")) ... // Site 1 matches the condition
    @endcode
    */
    bool AnyLessOrEqual(const StringM &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool AnyGreater (const StringM val) const; }
         @cell{ Logical greater-than with a value of the same type. Returns <i>true</i> if at least one active site satisfies the condition. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringM Var1 = "aaa";
Var1[SITE1] = "bbb";
if (Var1.AnyGreater("aaa")) ... // Site 1 matches the condition
    @endcode
    */
    bool AnyGreater(const StringM &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool AnyGreaterOrEqual (const StringM val) const; }
         @cell{ Logical greater-or-equal with a value of the same type. Returns <i>true</i> if at least one active site satisfies the condition. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringM Var1 = "aaa";
Var1[SITE1] = "bbb";
if (Var1.AnyGreaterOrEqual("bbb")) ... //
Site 1 matches the condition
    @endcode
    */
    bool AnyGreaterOrEqual(const StringM &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolM Equal (const StringM val) const; }
         @cell{ Logical equal with a value of the same type. Acts on all active sites and returns a multi-site bool result. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    */
    const BoolM Equal(const StringM &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolM NotEqual (const StringM val) const; }
         @cell{ Logical not-equal with a value of the same type. Acts on all active sites and returns a multi-site bool result. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    */
    const BoolM NotEqual(const StringM &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolM Less (const StringM val) const; }
         @cell{ Logical less-than with a value of the same type. Acts on all active sites and returns a multi-site bool result. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    */
    const BoolM Less(const StringM &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolM LessOrEqual (const StringM val) const; }
         @cell{ Logical less-or-equal with a value of the same type. Acts on all active sites and returns a multi-site bool result. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    */
    const BoolM LessOrEqual(const StringM &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolM Greater (const StringM val) const; }
         @cell{ Logical greater-than with a value of the same type. Acts on all active sites and returns a multi-site bool result. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    */
    const BoolM Greater(const StringM &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolM GreaterOrEqual (const StringM val) const; }
         @cell{ Logical greater-or-equal with a value of the same type. Acts on all active sites and returns a multi-site bool result. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    */
    const BoolM GreaterOrEqual(const StringM &) const;

    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** @} */

    /** @defgroup STRM_ASSIGN Assignment Operators & BIFs
    @{
    @ingroup StringM
    */
    /**
    LoadedSitesAssign
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ void LoadedSitesAssign (const StringM val); }
         @cell{ Assignment of all loaded sites. This method will operate with single-site and fundamental values. }
      @endrow
    @endtable
    */
    void LoadedSitesAssign(const StringM &);

    /** @} String_ASSIGN */
/** @} StringM */

    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_SCALAR_M;
protected:
    explicit StringM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

/** @defgroup String_Arrays String Arrays and Lists
@{
@ingroup String
*/

// ***************************************************************************** 
// RWStringS1DIter class - Read / Write data iterator class for StringS1D class.

class StringS1D;                                        // forward reference

/** @defgroup StringS1D Site-Less (single-valued) 1-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for StringS1D */
class RWStringS1DIter : public RWIterBase<StringS>
{
public:
    /** See @ref Type_Iter_Const */
    RWStringS1DIter() : RWIterBase<StringS>() {}
    /** See @ref Type_Iter_Const */
    RWStringS1DIter(const RWStringS1DIter & ot) : RWIterBase<StringS>(ot) {}
    // Assignment operators
    /** @cond OMIT */
    SV_ITER_INHERIT_ASSIGN(RWStringS1DIter, RWIterBase<StringS>);
    /** @endcond */
    /** See @ref Type_Iter_Const */
    RWStringS1DIter &operator = (StringS1D &);          // iterator for read / write
};

// ***************************************************************************** 
// RStringS1DIter class - Read only data iterator class for StringS1D class.

/** @brief Read-only iterator for StringS1D */
class RStringS1DIter : public RIterBase<StringS>
{
public:
    /** See @ref Type_Iter_Const */
    RStringS1DIter() : RIterBase<StringS>() {}
    /** See @ref Type_Iter_Const */
    RStringS1DIter(const RStringS1DIter & ot) : RIterBase<StringS>(ot) {}
    /** See @ref Type_Iter_Const */
    RStringS1DIter(const RWStringS1DIter & ot) : RIterBase<StringS>(ot) {}
    // Assignment operators
    /** @cond OMIT */
    SV_ITER_INHERIT_ASSIGN(RStringS1DIter, RIterBase<StringS>);
    /** @endcond */
    /** See @ref Type_Iter_Const */
    RStringS1DIter &operator = (const StringS1D &);           // iterator for read
};

// ***************************************************************************** 
// StringS1D class

/** @brief Class for StringS 1D array */
class StringS1D : public BasicVar
{
public:
    // Administration
    /** See @ref StringM::StringM() */
    explicit StringS1D(int size = 0);                   // default and initialization constructor, size only
    /** See @ref StringM::StringM() */
    explicit StringS1D(int size, const char *);         // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    explicit StringS1D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    /** See @ref StringM::StringM() */
    StringS1D(const StringS1D &);                       // copy constructor
    /** See @ref StringM::StringM() */
    template<size_t DIM>
    StringS1D(const char * const (&arr)[DIM]);                // Static C array constructor
    /** See @ref StringM::StringM() */
    ~StringS1D();                                       // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringS &operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const StringS operator [] (int) const;              // read a location
    // Concatenation
    /** See @ref StringSOperPlus */
    const StringS1D operator + (const char *) const;    // cat to every string in array
    /** See @ref StringSOperPlus */
    const StringS1D operator + (const StringS &) const; // cat to every string in array
    /** See @ref StringSOperPlus */
    const StringS1D operator + (const StringS1D &) const;    // cat to every string in array
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS1D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS1D &) const;         // logical not equal
    /** See @ref StringSCond */
    bool operator < (const StringS &) const;            // logical less than
    /** See @ref StringSCond */
    bool operator < (const StringS1D &) const;          // logical less than
    /** See @ref StringSCond */
    bool operator <= (const StringS &) const;           // logical less than or equal
    /** See @ref StringSCond */
    bool operator <= (const StringS1D &) const;         // logical less than or equal
    /** See @ref StringSCond */
    bool operator > (const StringS &) const;            // logical greater than
    /** See @ref StringSCond */
    bool operator > (const StringS1D &) const;          // logical greater than
    /** See @ref StringSCond */
    bool operator >= (const StringS &) const;           // logical greater than or equal
    /** See @ref StringSCond */
    bool operator >= (const StringS1D &) const;         // logical greater than or equal
    // Assignment operators
    /** See @ref StringSOperEqual */
    StringS1D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    /** See @ref StringSOperEqual */
    StringS1D &operator = (const char *);               // assigns all elements
    /** See @ref StringSOperEqual */
    StringS1D &operator = (const StringS &);            // assigns all elements
    /** See @ref StringSOperEqual */
    StringS1D &operator = (const StringS1D &);          // assigns all elements
    /** See @ref StringSOperEqual */
    template<size_t DIM>
    StringS1D &operator = (const char * const (&arr)[DIM]);   // Static C array constructor
    /** See @ref StringSOperEqual */
    StringS1D &operator += (const char *);              // cat to every string in array
    /** See @ref StringSOperEqual */
    StringS1D &operator += (const StringS &);           // cat to every string in array
    /** See @ref StringSOperEqual */
    StringS1D &operator += (const StringS1D &);         // cat to every string in array
    // Services
    // return the length of the string
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ IntS1D Length () const; }
         @cell{ String length of every string in the array. }
      @endrow
    @endtable
    @par Example

    @code
StringM SVar = "Hello";
SVar[1] = "Hello there";
IntS1D LenS1D = Svar.Length();
    @endcode
    */
    const IntS1D Length() const;
    // insert a string at specified position in each
    // string in the array
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS1D&amp; Insert (IntS position\, const StringS str); }
         @cell{ Insert a string at a given zero-based position in element in the array. This method will operate with fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringS1D SVar(5,"Hello again");
SVar.Insert (6, "there "); // Yields "Hello there again"
    @endcode
    */
    StringS1D &Insert(const IntS &position, const StringS &str);
    // erase all the strings in the array.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS1D&amp; Erase (); }
         @cell{ Erases all the strings in the array. }
      @endrow
    @endtable
    @par Example

    @code
StringS1D SVar(5,"Hello there again");
SVar.Erase(); // Clears all array elements"
    @endcode
    */
    StringS1D &Erase();
    // replaces specified range of each string with
    // specified string.
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS1D&amp; Replace (IntS position\, IntS length\, const StringS str); }
         @cell{ Replaces part of a string at a given zero-based position in each array element. This method will operate with fundamental values. }
      @endrow
    @endtable
    @par Example

    @code
StringS1D SVar(5,"Hello there again");
SVar.Replace (6, 5, "back"); // Yields "Hello back again"
    @endcode
    */
    StringS1D &Replace(const IntS &position, const IntS& length, const StringS &str);
    // get a slice of the major dimension
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS1D&amp; Slice (int start\, int end); }
         @cell{ Returns an array slice across the major dimension. }
      @endrow
    @endtable
    @par Example

    @code
StringS1D SVar(5,"Hello there again");
String S1D NVar = SVar.Slice(1, 3); // Returns an array with two elements
    @endcode
    */
    StringS1D Slice(int start, int end) const;    // readable version
    /** See @ref Slice() */
    StringS1DRef Slice(int start, int end);                // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWStringS1DIter Begin();                      // read / write version
    /** See @ref Type_Iter_Traversal */
    const RStringS1DIter Begin() const;                 // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWStringS1DIter RBegin();                     // read / write version
    /** See @ref Type_Iter_Traversal */
    const RStringS1DIter RBegin() const;                // read only version
    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS1D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS1D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS1D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS1D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS1D &) const;
    // returns array of bool representing the test 
    // for equal per index
    /** See @ref NNType_Cond_PerSite */
    const BoolS1D Equal(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolS1D Equal(const StringS1D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    /** See @ref NNType_Cond_PerSite */
    const BoolS1D NotEqual(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolS1D NotEqual(const StringS1D &) const;
    // returns array of bool representing the test 
    // for less than per index
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolS1D Less (char *) const; }
         @cell{ Logical less than with a fundamental value. Acts on all array elements and returns a bool result with the same number of dimensions and sites.  }
      @endrow
      @startrow
         @cell{ BoolS1D Less (StringS1D &) const; }
         @cell{ Logical less than with a String value. Acts on all array elements and returns a bool result with the same number of dimensions and sites.  }
      @endrow
    */
    const BoolS1D Less(const char *) const;
    /** See @ref Less() */
    const BoolS1D Less(const StringS1D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolS1D LessOrEqual (char *) const; }
         @cell{ Logical less than or equal to with a fundamental value. Acts on all array elements and returns a bool result with the same number of dimensions and sites.  }
      @endrow
      @startrow
         @cell{ BoolS1D LessOrEqual (StringS1D &) const; }
         @cell{ Logical less than or equal to with a fundamental value. Acts on all array elements and returns a bool result with the same number of dimensions and sites.  }
      @endrow
    */
    const BoolS1D LessOrEqual(const char *) const;
    /** See @ref LessOrEqual() */
    const BoolS1D LessOrEqual(const StringS1D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolS1D Greater (char *) const; }
         @cell{ Logical greater than to with a fundamental value. Acts on all array elements and returns a bool result with the same number of dimensions and sites.  }
      @endrow
      @startrow
         @cell{ BoolS1D LessOrEqual (StringS1D &) const; }
         @cell{ Logical greater than with a fundamental value. Acts on all array elements and returns a bool result with the same number of dimensions and sites.  }
      @endrow
    */
    const BoolS1D Greater(const char *) const;
    /** See @ref Greater() */
    const BoolS1D Greater(const StringS1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolS1D GreaterOrEqual (char *) const; }
         @cell{ Logical greater than or equal to with a fundamental value. Acts on all array elements and returns a bool result with the same number of dimensions and sites.  }
      @endrow
      @startrow
         @cell{ BoolS1D GreaterOrEqual (StringS1D &) const; }
         @cell{ Logical greater than or equal to with a fundamental value. Acts on all array elements and returns a bool result with the same number of dimensions and sites.  }
      @endrow
    */
    const BoolS1D GreaterOrEqual(const char *) const;
    /** See @ref GreaterOrEqual() */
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
/** @} */

// ***************************************************************************** 
// StringM1D class

/** @defgroup StringM1D Multisite 1-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Class for StringM 1D array */
class StringM1D : public BasicVar
{
public:
    // Administration
    /** See @ref StringM::StringM() */
    explicit StringM1D(int size = 0);                   // default and initialization constructor, size only
    /** See @ref StringM::StringM() */
    explicit StringM1D(int size, const char *);         // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    explicit StringM1D(int size, const StringS &);      // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    explicit StringM1D(int size, const StringM &);      // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    StringM1D(const StringS1D &);                       // initialization constructor from S1D
    /** See @ref StringM::StringM() */
    explicit StringM1D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    /** See @ref StringM::StringM() */
    StringM1D(const StringM1D &);                       // copy constructor
    /** See @ref StringM::StringM() */
    template<size_t DIM>
    StringM1D(const char * const (&arr)[DIM]);                // Static C array constructor
    /** See @ref StringM::StringM() */
    ~StringM1D();                                       // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    const StringM operator [] (int) const;              // read a location
    /** See @ref Type_Array_Oper */
    StringS1DRef operator [] (SITE);                      // access to data on specified site
    /** See @ref Type_Array_Oper */
    const StringS1D operator [] (SITE) const;           // safe access version for reading
    // Concatenation
    /** See @ref StringMOperPlus */
    const StringM1D operator + (const char *) const;    // cat to every string in array
    /** See @ref StringMOperPlus */
    const StringM1D operator + (const StringM &) const; // cat to every string in array
    /** See @ref StringMOperPlus */
    const StringM1D operator + (const StringS1D &) const;    // cat to each string in array
    /** See @ref StringMOperPlus */
    const StringM1D operator + (const StringM1D &) const;    // cat to each string in array
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const char *) const;              // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringM &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS1D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringM1D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const char *) const;              // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringM &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS1D &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringM1D &) const;         // logical not equal
    /** See @ref StringMCond */
    bool operator < (const char *) const;               // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringS &) const;            // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringM &) const;            // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringS1D &) const;          // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringM1D &) const;          // logical less than
    /** See @ref StringMCond */
    bool operator <= (const char *) const;              // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringS &) const;           // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringM &) const;           // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringS1D &) const;         // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringM1D &) const;         // logical less than or equal
    /** See @ref StringMCond */
    bool operator > (const char *) const;               // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringS &) const;            // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringM &) const;            // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringS1D &) const;          // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringM1D &) const;          // logical greater than
    /** See @ref StringMCond */
    bool operator >= (const char *) const;              // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringS &) const;           // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringM &) const;           // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringS1D &) const;         // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringM1D &) const;         // logical greater than or equal
    // Assignment operators
    /** See @ref StringMOperEqual */
    StringM1D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    /** See @ref StringMOperEqual */
    StringM1D &operator = (const char *);               // assign to every string in array
    /** See @ref StringMOperEqual */
    StringM1D &operator = (const StringS &);            // assign to every string in array
    /** See @ref StringMOperEqual */
    StringM1D &operator = (const StringM &);            // assign to every string in array
    /** See @ref StringMOperEqual */
    StringM1D &operator = (const StringS1D &);          // assign to every site
    /** See @ref StringMOperEqual */
    StringM1D &operator = (const StringM1D &);          // assign
    /** See @ref StringMOperEqual */
    template<size_t DIM>
    StringM1D &operator = (const char * const (&arr)[DIM]);   // Static C array constructor
    /** See @ref StringMOperEqual */
    StringM1D &operator += (const char *);              // cat to every string in array
    /** See @ref StringMOperEqual */
    StringM1D &operator += (const StringS &);           // cat to every string in array
    /** See @ref StringMOperEqual */
    StringM1D &operator += (const StringM &);           // cat to every string in array
    /** See @ref StringMOperEqual */
    StringM1D &operator += (const StringS1D &);         // cat to each string in array
    /** See @ref StringMOperEqual */
    StringM1D &operator += (const StringM1D &);         // cat to each string in array
    // Services
    // return the length of the string
    /** See @ref StringS1D::Length() */
    const IntM1D Length() const;
    // insert a string at specified position
    /** See @ref StringS1D::Insert() */
    StringM1D &Insert(const IntS &position, const StringM &str);
    // erase all strings
    /** See @ref StringS1D::Erase() */
    StringM1D &Erase();
    // replaces specified range of string with
    // specified string.
    /** See @ref StringS1D::Replace() */
    StringM1D &Replace(const IntM &position, const IntM& length, const StringM &str);
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    StringM1D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    StringM1D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    StringM1DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    StringM1DRef Slice(const IntM & start, const IntM & end);
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const char *, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index, const StringM &val);
    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringM &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS1D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringM &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS1D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringM1D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringM1D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringM1D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringM1D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS1D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringM1D &) const;

    // returns array of bool representing the test 
    // for equal
    /** See @ref NNType_Cond_PerSite */
    const BoolM1D Equal(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM1D Equal(const StringS &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM1D Equal(const StringM &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM1D Equal(const StringS1D &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM1D Equal(const StringM1D &) const;
    // returns array of bool representing the test 
    // for not equal
    /** See @ref NNType_Cond_PerSite */
    const BoolM1D NotEqual(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM1D NotEqual(const StringS &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM1D NotEqual(const StringM &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM1D NotEqual(const StringS1D &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM1D NotEqual(const StringM1D &) const;
    // returns array of bool representing the test 
    // for less than
    /** See @ref StringS1D::Less() */
    const BoolM1D Less(const char *) const;
    /** See @ref StringS1D::Less() */
    const BoolM1D Less(const StringS &) const;
    /** See @ref StringS1D::Less() */
    const BoolM1D Less(const StringM &) const;
    /** See @ref StringS1D::Less() */
    const BoolM1D Less(const StringS1D &) const;
    /** See @ref StringS1D::Less() */
    const BoolM1D Less(const StringM1D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM1D LessOrEqual(const char *) const;
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM1D LessOrEqual(const StringS &) const;
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM1D LessOrEqual(const StringM &) const;
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM1D LessOrEqual(const StringS1D &) const;
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM1D LessOrEqual(const StringM1D &) const;
    // returns array of bool representing the test 
    // for greater than
    /** See @ref StringS1D::Greater() */
    const BoolM1D Greater(const char *) const;
    /** See @ref StringS1D::Greater() */
    const BoolM1D Greater(const StringS &) const;
    /** See @ref StringS1D::Greater() */
    const BoolM1D Greater(const StringM &) const;
    /** See @ref StringS1D::Greater() */
    const BoolM1D Greater(const StringS1D &) const;
    /** See @ref StringS1D::Greater() */
    const BoolM1D Greater(const StringM1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM1D GreaterOrEqual(const char *) const;
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM1D GreaterOrEqual(const StringS &) const;
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM1D GreaterOrEqual(const StringM &) const;
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM1D GreaterOrEqual(const StringS1D &) const;
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM1D GreaterOrEqual(const StringM1D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref NNType_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const StringM1D &);
    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_ARRAY_M1D;
protected:
    explicit StringM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, const char * const *);
};
/** @} */

// ***************************************************************************** 
// RWStringS2DIter class - Read / Write data iterator class for StringS2D class.

class StringS2D;                                        // forward reference

/** @defgroup StringS2D Site-Less (single-valued) 2-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for StringS2D */
class RWStringS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWStringS2DIter();
    /** See @ref Type_Iter_Const */
    RWStringS2DIter(const RWStringS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWStringS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWStringS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWStringS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWStringS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWStringS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWStringS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWStringS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWStringS2DIter &operator = (const RWStringS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWStringS2DIter &operator = (StringS2D &);          // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringS1DRef operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringS1D &operator * () const;               // access for read only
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
// RStringS2DIter class - Read only data iterator class for StringS2D class.

/** @brief Read-only iterator for StringS2D */
class RStringS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RStringS2DIter();
    /** See @ref Type_Iter_Const */
    RStringS2DIter(const RStringS2DIter &);
    /** See @ref Type_Iter_Const */
    RStringS2DIter(const RWStringS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RStringS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RStringS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RStringS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RStringS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RStringS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RStringS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RStringS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RStringS2DIter &operator = (const RStringS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RStringS2DIter &operator = (const RWStringS2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RStringS2DIter &operator = (const StringS2D &);     // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringS1D &operator * () const;               // access for read only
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
// StringS2D class

/** @brief Class for StringS 2D array */
class StringS2D : public BasicVar
{
public:
    // Administration
    /** See @ref StringM::StringM() */
    explicit StringS2D(int dim2 = 0, int dim1 = 0);     // default and initialization constructor, size only
    /** See @ref StringM::StringM() */
    explicit StringS2D(int dim2, int dim1, const char * val);    // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    explicit StringS2D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    /** See @ref StringM::StringM() */
    StringS2D(const StringS2D &);                       // copy constructor
    /** See @ref StringM::StringM() */
    template<size_t DIM1,size_t DIM2>
    StringS2D(const char * const (&arr)[DIM1][DIM2]);         // Static C array constructor
    /** See @ref StringM::StringM() */
    ~StringS2D();                                       // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringS1DRef operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const StringS1D operator [] (int) const;            // read a location
    // Unary operators
    // Concatenation
    /** See @ref StringSOperPlus */
    const StringS2D operator + (const char *) const;    // addition
    /** See @ref StringSOperPlus */
    const StringS2D operator + (const StringS &) const; // addition
    /** See @ref StringSOperPlus */
    const StringS2D operator + (const StringS2D &) const;    // addition
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const char *) const;              // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS2D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const char *) const;              // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS2D &) const;         // logical not equal
    /** See @ref StringSCond */
    bool operator < (const char *) const;               // logical less than
    /** See @ref StringSCond */
    bool operator < (const StringS &) const;            // logical less than
    /** See @ref StringSCond */
    bool operator < (const StringS2D &) const;          // logical less than
    /** See @ref StringSCond */
    bool operator <= (const char *) const;              // logical less than or equal
    /** See @ref StringSCond */
    bool operator <= (const StringS &) const;           // logical less than or equal
    /** See @ref StringSCond */
    bool operator <= (const StringS2D &) const;         // logical less than or equal
    /** See @ref StringSCond */
    bool operator > (const char *) const;               // logical greater than
    /** See @ref StringSCond */
    bool operator > (const StringS &) const;            // logical greater than
    /** See @ref StringSCond */
    bool operator > (const StringS2D &) const;          // logical greater than
    /** See @ref StringSCond */
    bool operator >= (const char *) const;              // logical greater than or equal
    /** See @ref StringSCond */
    bool operator >= (const StringS &) const;           // logical greater than or equal
    /** See @ref StringSCond */
    bool operator >= (const StringS2D &) const;         // logical greater than or equal
    // Assignment operators
    /** See @ref StringSOperEqual */
    StringS2D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    /** See @ref StringSOperEqual */
    StringS2D &operator = (const char *);               // equal
    /** See @ref StringSOperEqual */
    StringS2D &operator = (const StringS &);            // equal
    /** See @ref StringSOperEqual */
    StringS2D &operator = (const StringS2D &);          // equal
    /** See @ref StringSOperEqual */
    template<size_t DIM1,size_t DIM2>
    StringS2D &operator = (const char * const (&arr)[DIM1][DIM2]); // Static C array constructor
    /** See @ref StringSOperEqual */
    StringS2D &operator += (const char *);              // plus equal
    /** See @ref StringSOperEqual */
    StringS2D &operator += (const StringS &);           // plus equal
    /** See @ref StringSOperEqual */
    StringS2D &operator += (const StringS2D &);         // plus equal
    // Services
    /** See @ref StringS1D::Length() */
    const IntS2D Length() const;
    // insert a string at specified position in each
    // string in the array
    /** See @ref StringS1D::Insert() */
    StringS2D &Insert(const IntS &position, const StringS &str);
    // erase all the strings in the array.
    /** See @ref StringS1D::Erase() */
    StringS2D &Erase();
    // replaces specified range of each string with
    // specified string.
    /** See @ref StringS1D::Replace() */
    StringS2D &Replace(const IntS &position, const IntS& length, const StringS &str);
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    StringS2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    StringS2DRef Slice(int start, int end);                // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWStringS2DIter Begin();                      // read / write version
    /** See @ref Type_Iter_Traversal */
    const RStringS2DIter Begin() const;                 // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWStringS2DIter RBegin();                     // read / write version
    /** See @ref Type_Iter_Traversal */
    const RStringS2DIter RBegin() const;                // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS2D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS2D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS2D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS2D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for equal per index
    /** See @ref NNType_Cond_PerSite */
    const BoolS2D Equal(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolS2D Equal(const StringS &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolS2D Equal(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for not equal per index
    /** See @ref NNType_Cond_PerSite */
    const BoolS2D NotEqual(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolS2D NotEqual(const StringS &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolS2D NotEqual(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for less than per index
    /** See @ref StringS1D::Less() */
    const BoolS2D Less(const char *) const;
    /** See @ref StringS1D::Less() */
    const BoolS2D Less(const StringS &) const;
    /** See @ref StringS1D::Less() */
    const BoolS2D Less(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for less than or equal per index
    /** See @ref StringS1D::LessOrEqual() */
    const BoolS2D LessOrEqual(const char *) const;
    /** See @ref StringS1D::LessOrEqual() */
    const BoolS2D LessOrEqual(const StringS &) const;
    /** See @ref StringS1D::LessOrEqual() */
    const BoolS2D LessOrEqual(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for greater than per index
    /** See @ref StringS1D::Greater() */
    const BoolS2D Greater(const char *) const;
    /** See @ref StringS1D::Greater() */
    const BoolS2D Greater(const StringS &) const;
    /** See @ref StringS1D::Greater() */
    const BoolS2D Greater(const StringS2D &) const;
    // returns array of const char * representing the test 
    // for greater than or equal per index
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolS2D GreaterOrEqual(const char *) const;
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolS2D GreaterOrEqual(const StringS &) const;
    /** See @ref StringS1D::GreaterOrEqual() */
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
/** @} */

// ***************************************************************************** 
// StringM2D class

/** @defgroup StringM2D Multisite 2-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Class StringM 2D array */
class StringM2D : public BasicVar
{
public:
    // Administration
    /** See @ref StringM::StringM() */
    explicit StringM2D(int dim2 = 0, int dim1 = 0);     // default and initialization constructor, size only
    /** See @ref StringM::StringM() */
    explicit StringM2D(int dim2, int dim1, const char * val);    // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    explicit StringM2D(int dim2, int dim1, const StringS &);    // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    explicit StringM2D(int dim2, int dim1, const StringM &);    // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    StringM2D(const StringS2D &);                       // initialization constructor from S2D
    /** See @ref StringM::StringM() */
    explicit StringM2D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    /** See @ref StringM::StringM() */
    StringM2D(const StringM2D &);                       // copy constructor
    /** See @ref StringM::StringM() */
    StringM2D(const StringM1D &);                       // construct from M1D
    /** See @ref StringM::StringM() */
    template<size_t DIM1,size_t DIM2>
    StringM2D(const char * const (&arr)[DIM1][DIM2]);         // Static C array constructor
    /** See @ref StringM::StringM() */
    ~StringM2D();                                       // destructor

    // Special operators
//	StringM1D &operator [] (int);				// read/write a location
    /** See @ref Type_Array_Oper */
    const StringM1D operator [] (int) const;            // read a location
    /** See @ref Type_Array_Oper */
    StringS2DRef operator [] (SITE);                      // access to data on specified site
    /** See @ref Type_Array_Oper */
    const StringS2D operator [] (SITE) const;           // safe access version for reading

    // Concatenation
    /** See @ref StringMOperPlus */
    const StringM2D operator + (const char *) const;    // cat to every string in array
    /** See @ref StringMOperPlus */
    const StringM2D operator + (const StringS &) const; // cat to every string in array
    /** See @ref StringMOperPlus */
    const StringM2D operator + (const StringM &) const; // cat to every string in array
    /** See @ref StringMOperPlus */
    const StringM2D operator + (const StringS2D &) const;    // cat to each string in array
    /** See @ref StringMOperPlus */
    const StringM2D operator + (const StringM2D &) const;    // cat to each string in array
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const char *) const;              // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringM &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS2D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringM2D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const char *) const;              // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringM &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS2D &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringM2D &) const;         // logical not equal
    /** See @ref StringMCond */
    bool operator < (const char *) const;               // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringS &) const;            // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringM &) const;            // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringS2D &) const;          // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringM2D &) const;          // logical less than
    /** See @ref StringMCond */
    bool operator <= (const char *) const;              // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringS &) const;           // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringM &) const;           // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringS2D &) const;         // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringM2D &) const;         // logical less than or equal
    /** See @ref StringMCond */
    bool operator > (const char *) const;               // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringS &) const;            // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringM &) const;            // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringS2D &) const;          // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringM2D &) const;          // logical greater than
    /** See @ref StringMCond */
    bool operator >= (const char *) const;              // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringS &) const;           // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringM &) const;           // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringS2D &) const;         // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringM2D &) const;         // logical greater than or equal
    // Assignment operators
    /** See @ref StringMOperEqual */
    StringM2D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    /** See @ref StringMOperEqual */
    StringM2D &operator = (const char *);               // assign to every string in array
    /** See @ref StringMOperEqual */
    StringM2D &operator = (const StringS &);            // assign to every string in array
    /** See @ref StringMOperEqual */
    StringM2D &operator = (const StringM &);            // assign to every string in array
    /** See @ref StringMOperEqual */
    StringM2D &operator = (const StringS2D &);          // assign to every site
    /** See @ref StringMOperEqual */
    StringM2D &operator = (const StringM2D &);          // equal
    /** See @ref StringMOperEqual */
    StringM2D &operator = (const StringM1D &);          // equal
    /** See @ref StringMOperEqual */
    template<size_t DIM1,size_t DIM2>
    StringM2D &operator = (const char * const (&arr)[DIM1][DIM2]); // Static C array constructor
    /** See @ref StringMOperEqual */
    StringM2D &operator += (const char *);              // cat to every string in array
    /** See @ref StringMOperEqual */
    StringM2D &operator += (const StringS &);           // cat to every string in array
    /** See @ref StringMOperEqual */
    StringM2D &operator += (const StringM &);           // cat to every string in array
    /** See @ref StringMOperEqual */
    StringM2D &operator += (const StringS2D &);         // cat to each string in array
    /** See @ref StringMOperEqual */
    StringM2D &operator += (const StringM2D &);         // cat to each string in array
    // Services
    /** See @ref StringS1D::Length() */
    const IntM2D Length() const;
    // insert a string at specified position
    /** See @ref StringS1D::Insert() */
    StringM2D &Insert(const IntM &position, const StringM &str);
    // erase all strings
    /** See @ref StringS1D::Erase() */
    StringM2D &Erase();
    // replaces specified range of string with
    // specified string.
    /** See @ref StringS1D::Replace() */
    StringM2D &Replace(const IntM &position, const IntM& length, const StringM &str);
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    StringM2D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    StringM2D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    StringM2DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    StringM2DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const char *val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const StringM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, const StringM1D &val);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index2, int index1, const StringM &val);
    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringM &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS2D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringM &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS2D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringM2D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringM2D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringM2D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS2D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyGreater(const StringM2D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS2D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringM2D &) const;

    // returns array of const char * representing the test 
    // for equal
    /** See @ref NNType_Cond_PerSite */
    const BoolM2D Equal(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM2D Equal(const StringS &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM2D Equal(const StringM &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM2D Equal(const StringS2D &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM2D Equal(const StringM2D &) const;
    // returns array of const char * representing the test 
    // for not equal
    /** See @ref NNType_Cond_PerSite */
    const BoolM2D NotEqual(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM2D NotEqual(const StringS &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM2D NotEqual(const StringM &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM2D NotEqual(const StringS2D &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM2D NotEqual(const StringM2D &) const;
    // returns array of const char * representing the test 
    // for less than
    /** See @ref StringS1D::Less() */
    const BoolM2D Less(const char *) const;
    /** See @ref StringS1D::Less() */
    const BoolM2D Less(const StringS &) const;
    /** See @ref StringS1D::Less() */
    const BoolM2D Less(const StringM &) const;
    /** See @ref StringS1D::Less() */
    const BoolM2D Less(const StringS2D &) const;
    /** See @ref StringS1D::Less() */
    const BoolM2D Less(const StringM2D &) const;
    // returns array of const char * representing the test 
    // for less than or equal
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM2D LessOrEqual(const char *) const;
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM2D LessOrEqual(const StringS &) const;
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM2D LessOrEqual(const StringM &) const;
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM2D LessOrEqual(const StringS2D &) const;
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM2D LessOrEqual(const StringM2D &) const;
    // returns array of const char * representing the test 
    // for greater than
    /** See @ref StringS1D::Greater() */
    const BoolM2D Greater(const char *) const;
    /** See @ref StringS1D::Greater() */
    const BoolM2D Greater(const StringS &) const;
    /** See @ref StringS1D::Greater() */
    const BoolM2D Greater(const StringM &) const;
    /** See @ref StringS1D::Greater() */
    const BoolM2D Greater(const StringS2D &) const;
    /** See @ref StringS1D::Greater() */
    const BoolM2D Greater(const StringM2D &) const;
    // returns array of const char * representing the test 
    // for greater than or equal
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM2D GreaterOrEqual(const char *) const;
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM2D GreaterOrEqual(const StringS &) const;
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM2D GreaterOrEqual(const StringM &) const;
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM2D GreaterOrEqual(const StringS2D &) const;
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM2D GreaterOrEqual(const StringM2D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref NNType_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const StringM2D &);
    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
protected:
    explicit StringM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, const char * const *);
};
/** @} */

// ***************************************************************************** 
// RWStringS3DIter class - Read / Write data iterator class for StringS3D class.

class StringS3D;                                        // forward reference

/** @defgroup StringS3D Site-Less (single-valued) 3-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for StringS3D */
class RWStringS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWStringS3DIter();
    /** See @ref Type_Iter_Const */
    RWStringS3DIter(const RWStringS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWStringS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWStringS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWStringS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWStringS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWStringS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWStringS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWStringS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWStringS3DIter &operator = (const RWStringS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWStringS3DIter &operator = (StringS3D &);          // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringS2DRef operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringS2D &operator * () const;               // access for read only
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
// RStringS3DIter class - Read only data iterator class for StringS3D class.

/** @brief Read-only iterator for StringS3D */
class RStringS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RStringS3DIter();
    /** See @ref Type_Iter_Const */
    RStringS3DIter(const RStringS3DIter &);
    /** See @ref Type_Iter_Const */
    RStringS3DIter(const RWStringS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RStringS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RStringS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RStringS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RStringS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RStringS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RStringS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RStringS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RStringS3DIter &operator = (const RStringS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RStringS3DIter &operator = (const RWStringS3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RStringS3DIter &operator = (const StringS3D &);     // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringS2D &operator * () const;               // access for read only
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
// StringS3D class

/** @brief Class for StringS 3-dimensional array */
class StringS3D : public BasicVar
{
public:
    // Administration
    /** See @ref StringM::StringM() */
    explicit StringS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);     // default and initialization constructor, size only
    /** See @ref StringM::StringM() */
    explicit StringS3D(int dim3, int dim2, int dim1, const char * val);    // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    explicit StringS3D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    /** See @ref StringM::StringM() */
    StringS3D(const StringS3D &);                       // copy constructor
    /** See @ref StringM::StringM() */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    StringS3D(const char * const (&arr)[DIM1][DIM2][DIM3]);         // Static C array constructor
    /** See @ref StringM::StringM() */
    ~StringS3D();                                       // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringS2DRef operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const StringS2D operator [] (int) const;            // read a location
    // Unary operators
    // Concatenation
    /** See @ref StringSOperPlus */
    const StringS3D operator + (const char *) const;    // addition
    /** See @ref StringSOperPlus */
    const StringS3D operator + (const StringS &) const; // addition
    /** See @ref StringSOperPlus */
    const StringS3D operator + (const StringS3D &) const;    // addition
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const char *) const;              // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS3D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const char *) const;              // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS3D &) const;         // logical not equal
    /** See @ref StringSCond */
    bool operator < (const char *) const;               // logical less than
    /** See @ref StringSCond */
    bool operator < (const StringS &) const;            // logical less than
    /** See @ref StringSCond */
    bool operator < (const StringS3D &) const;          // logical less than
    /** See @ref StringSCond */
    bool operator <= (const char *) const;              // logical less than or equal
    /** See @ref StringSCond */
    bool operator <= (const StringS &) const;           // logical less than or equal
    /** See @ref StringSCond */
    bool operator <= (const StringS3D &) const;         // logical less than or equal
    /** See @ref StringSCond */
    bool operator > (const char *) const;               // logical greater than
    /** See @ref StringSCond */
    bool operator > (const StringS &) const;            // logical greater than
    /** See @ref StringSCond */
    bool operator > (const StringS3D &) const;          // logical greater than
    /** See @ref StringSCond */
    bool operator >= (const char *) const;              // logical greater than or equal
    /** See @ref StringSCond */
    bool operator >= (const StringS &) const;           // logical greater than or equal
    /** See @ref StringSCond */
    bool operator >= (const StringS3D &) const;         // logical greater than or equal
    // Assignment operators
    /** See @ref StringSOperEqual */
    StringS3D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    /** See @ref StringSOperEqual */
    StringS3D &operator = (const char *);               // equal
    /** See @ref StringSOperEqual */
    StringS3D &operator = (const StringS &);            // equal
    /** See @ref StringSOperEqual */
    StringS3D &operator = (const StringS3D &);          // equal
    /** See @ref StringSOperEqual */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    StringS3D &operator = (const char * const (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    /** See @ref StringSOperEqual */
    StringS3D &operator += (const char *);              // plus equal
    /** See @ref StringSOperEqual */
    StringS3D &operator += (const StringS &);           // plus equal
    /** See @ref StringSOperEqual */
    StringS3D &operator += (const StringS3D &);         // plus equal
    // Services
    /** See @ref StringS2D::Length() */
    const IntS3D Length() const;
    // insert a string at specified position in each
    // string in the array
    /** See @ref StringS2D::Insert() */
    StringS3D &Insert(const IntS &position, const StringS &str);
    // erase all the strings in the array.
    /** See @ref StringS2D::Erase() */
    StringS3D &Erase();
    // replaces specified range of each string with
    // specified string.
    /** See @ref StringS2D::Replace() */
    StringS3D &Replace(const IntS &position, const IntS& length, const StringS &str);
    // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
    StringS3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    StringS3DRef Slice(int start, int end);                // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWStringS3DIter Begin();                      // read / write version
    /** See @ref Type_Iter_Traversal */
    const RStringS3DIter Begin() const;                 // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWStringS3DIter RBegin();                     // read / write version
    /** See @ref Type_Iter_Traversal */
    const RStringS3DIter RBegin() const;                // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS3D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS3D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS3D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS3D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for equal per index
    /** See @ref NNType_Cond_PerSite */
    const BoolS3D Equal(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolS3D Equal(const StringS &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolS3D Equal(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for not equal per index
    /** See @ref NNType_Cond_PerSite */
    const BoolS3D NotEqual(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolS3D NotEqual(const StringS &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolS3D NotEqual(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for less than per index
    /** See @ref StringS2D::Less() */
    const BoolS3D Less(const char *) const;
    /** See @ref StringS2D::Less() */
    const BoolS3D Less(const StringS &) const;
    /** See @ref StringS2D::Less() */
    const BoolS3D Less(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for less than or equal per index
    /** See @ref StringS2D::LessOrEqual() */
    const BoolS3D LessOrEqual(const char *) const;
    /** See @ref StringS2D::LessOrEqual() */
    const BoolS3D LessOrEqual(const StringS &) const;
    /** See @ref StringS2D::LessOrEqual() */
    const BoolS3D LessOrEqual(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for greater than per index
    /** See @ref StringS2D::Greater() */
    const BoolS3D Greater(const char *) const;
    /** See @ref StringS2D::Greater() */
    const BoolS3D Greater(const StringS &) const;
    /** See @ref StringS2D::Greater() */
    const BoolS3D Greater(const StringS3D &) const;
    // returns array of const char * representing the test 
    // for greater than or equal per index
    /** See @ref StringS2D::GreaterOrEqual() */
    const BoolS3D GreaterOrEqual(const char *) const;
    /** See @ref StringS2D::GreaterOrEqual() */
    const BoolS3D GreaterOrEqual(const StringS &) const;
    /** See @ref StringS2D::GreaterOrEqual() */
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
/** @} */

// ***************************************************************************** 
// StringM3D class

/** @defgroup StringM3D Multisite 3-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Class StringM 3-dimensional array */
class StringM3D : public BasicVar
{
public:
    // Administration
    /** See @ref StringM::StringM() */
    explicit StringM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);     // default and initialization constructor, size only
    /** See @ref StringM::StringM() */
    explicit StringM3D(int dim3, int dim2, int dim1, const char * val);    // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    explicit StringM3D(int dim3, int dim2, int dim1, const StringS &);    // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    explicit StringM3D(int dim3, int dim2, int dim1, const StringM &);    // initialization constructor, size and default
    /** See @ref StringM::StringM() */
    StringM3D(const StringS3D &);                       // initialization constructor from S3D
    /** See @ref StringM::StringM() */
    explicit StringM3D(const MagicVar &);                        // initialize with UTL_VOID, etc.
    /** See @ref StringM::StringM() */
    StringM3D(const StringM3D &);                       // copy constructor
    /** See @ref StringM::StringM() */
    StringM3D(const StringM2D &);                       // construct from M2D
    /** See @ref StringM::StringM() */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    StringM3D(const char * const (&arr)[DIM1][DIM2][DIM3]);         // Static C array constructor
    /** See @ref StringM::StringM() */
    ~StringM3D();                                       // destructor

    // Special operators
//	StringM2D &operator [] (int);				// read/write a location
    /** See @ref Type_Array_Oper */
    const StringM2D operator [] (int) const;            // read a location
    /** See @ref Type_Array_Oper */
    StringS3DRef operator [] (SITE);                      // access to data on specified site
    /** See @ref Type_Array_Oper */
    const StringS3D operator [] (SITE) const;           // safe access version for reading

    // Concatenation
    /** See @ref StringMOperPlus */
    const StringM3D operator + (const char *) const;    // cat to every string in array
    /** See @ref StringMOperPlus */
    const StringM3D operator + (const StringS &) const; // cat to every string in array
    /** See @ref StringMOperPlus */
    const StringM3D operator + (const StringM &) const; // cat to every string in array
    /** See @ref StringMOperPlus */
    const StringM3D operator + (const StringS3D &) const;    // cat to each string in array
    /** See @ref StringMOperPlus */
    const StringM3D operator + (const StringM3D &) const;    // cat to each string in array
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const char *) const;              // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringM &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS3D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringM3D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const char *) const;              // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringM &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS3D &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringM3D &) const;         // logical not equal
    /** See @ref StringMCond */
    bool operator < (const char *) const;               // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringS &) const;            // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringM &) const;            // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringS3D &) const;          // logical less than
    /** See @ref StringMCond */
    bool operator < (const StringM3D &) const;          // logical less than
    /** See @ref StringMCond */
    bool operator <= (const char *) const;              // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringS &) const;           // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringM &) const;           // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringS3D &) const;         // logical less than or equal
    /** See @ref StringMCond */
    bool operator <= (const StringM3D &) const;         // logical less than or equal
    /** See @ref StringMCond */
    bool operator > (const char *) const;               // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringS &) const;            // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringM &) const;            // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringS3D &) const;          // logical greater than
    /** See @ref StringMCond */
    bool operator > (const StringM3D &) const;          // logical greater than
    /** See @ref StringMCond */
    bool operator >= (const char *) const;              // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringS &) const;           // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringM &) const;           // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringS3D &) const;         // logical greater than or equal
    /** See @ref StringMCond */
    bool operator >= (const StringM3D &) const;         // logical greater than or equal
    // Assignment operators
    /** See @ref StringMOperEqual */
    StringM3D &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    /** See @ref StringMOperEqual */
    StringM3D &operator = (const char *);               // assign to every string in array
    /** See @ref StringMOperEqual */
    StringM3D &operator = (const StringS &);            // assign to every string in array
    /** See @ref StringMOperEqual */
    StringM3D &operator = (const StringM &);            // assign to every string in array
    /** See @ref StringMOperEqual */
    StringM3D &operator = (const StringS3D &);          // assign to every site
    /** See @ref StringMOperEqual */
    StringM3D &operator = (const StringM3D &);          // equal
    /** See @ref StringMOperEqual */
    StringM3D &operator = (const StringM2D &);          // equal
    /** See @ref StringMOperEqual */
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    StringM3D &operator = (const char * const (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    /** See @ref StringMOperEqual */
    StringM3D &operator += (const char *);              // cat to every string in array
    /** See @ref StringMOperEqual */
    StringM3D &operator += (const StringS &);           // cat to every string in array
    /** See @ref StringMOperEqual */
    StringM3D &operator += (const StringM &);           // cat to every string in array
    /** See @ref StringMOperEqual */
    StringM3D &operator += (const StringS3D &);         // cat to each string in array
    /** See @ref StringMOperEqual */
    StringM3D &operator += (const StringM3D &);         // cat to each string in array
    // Services
    /** See @ref StringS2D::Length() */
    const IntM3D Length() const;
    // insert a string at specified position
    /** See @ref StringS2D::Insert() */
    StringM3D &Insert(const IntM &position, const StringM &str);
    // erase all strings
    /** See @ref StringS2D::Erase() */
    StringM3D &Erase();
    // replaces specified range of string with
    // specified string.
    /** See @ref StringS2D::Replace() */
    StringM3D &Replace(const IntM &position, const IntM& length, const StringM &str);
    // get a slice of the major dimension
    // readable version
    /** See @ref Type_Array_Slice */
    StringM3D Slice(int start, int end) const;
    /** See @ref Type_Array_Slice */
    StringM3D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    /** See @ref Type_Array_Slice */
    StringM3DRef Slice(int start, int end);
    /** See @ref Type_Array_Slice */
    StringM3DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const char *val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const StringM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    /** See @ref Type_Array_ResizeD */
    void ResizeDimension(int dim, int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, const StringM2D &val);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, const StringM1D &val);
    // write all sites at specified index
    /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, int index1, const StringM &val);
    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringM &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS3D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const char *) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringM &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS3D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringM3D &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringM3D &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringM3D &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS3D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyGreater(const StringM3D &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const char *) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringM &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS3D &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringM3D &) const;

    // returns array of const char * representing the test 
    // for equal
    /** See @ref NNType_Cond_PerSite */
    const BoolM3D Equal(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM3D Equal(const StringS &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM3D Equal(const StringM &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM3D Equal(const StringS3D &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM3D Equal(const StringM3D &) const;
    // returns array of const char * representing the test 
    // for not equal
    /** See @ref NNType_Cond_PerSite */
    const BoolM3D NotEqual(const char *) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM3D NotEqual(const StringS &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM3D NotEqual(const StringM &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM3D NotEqual(const StringS3D &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM3D NotEqual(const StringM3D &) const;
    // returns array of const char * representing the test 
    // for less than
    /** See @ref StringS2D::Less() */
    const BoolM3D Less(const char *) const;
    /** See @ref StringS2D::Less() */
    const BoolM3D Less(const StringS &) const;
    /** See @ref StringS2D::Less() */
    const BoolM3D Less(const StringM &) const;
    /** See @ref StringS2D::Less() */
    const BoolM3D Less(const StringS3D &) const;
    /** See @ref StringS2D::Less() */
    const BoolM3D Less(const StringM3D &) const;
    // returns array of const char * representing the test 
    // for less than or equal
    /** See @ref StringS2D::LessOrEqual() */
    const BoolM3D LessOrEqual(const char *) const;
    /** See @ref StringS2D::LessOrEqual() */
    const BoolM3D LessOrEqual(const StringS &) const;
    /** See @ref StringS2D::LessOrEqual() */
    const BoolM3D LessOrEqual(const StringM &) const;
    /** See @ref StringS2D::LessOrEqual() */
    const BoolM3D LessOrEqual(const StringS3D &) const;
    /** See @ref StringS2D::LessOrEqual() */
    const BoolM3D LessOrEqual(const StringM3D &) const;
    // returns array of const char * representing the test 
    // for greater than
    /** See @ref StringS2D::Greater() */
    const BoolM3D Greater(const char *) const;
    /** See @ref StringS2D::Greater() */
    const BoolM3D Greater(const StringS &) const;
    /** See @ref StringS2D::Greater() */
    const BoolM3D Greater(const StringM &) const;
    /** See @ref StringS2D::Greater() */
    const BoolM3D Greater(const StringS3D &) const;
    /** See @ref StringS2D::Greater() */
    const BoolM3D Greater(const StringM3D &) const;
    // returns array of const char * representing the test 
    // for greater than or equal
    /** See @ref StringS2D::GreaterOrEqual() */
    const BoolM3D GreaterOrEqual(const char *) const;
    /** See @ref StringS2D::GreaterOrEqual() */
    const BoolM3D GreaterOrEqual(const StringS &) const;
    /** See @ref StringS2D::GreaterOrEqual() */
    const BoolM3D GreaterOrEqual(const StringM &) const;
    /** See @ref StringS2D::GreaterOrEqual() */
    const BoolM3D GreaterOrEqual(const StringS3D &) const;
    /** See @ref StringS2D::GreaterOrEqual() */
    const BoolM3D GreaterOrEqual(const StringM3D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref NNType_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const StringM3D &);

    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
protected:
    explicit StringM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, size_t, const char * const *);
};
/** @} */

// ***************************************************************************** 
// StringSLIter class - iterator class for StringSL class

class StringSL;                                         // forward reference

/** @defgroup StringSL Site-Less (single-valued) List
@{
@ingroup String_Arrays
*/
/** @brief Iterator for StringS List */
class StringSLIter
{
public:
    /** See @ref Type_Iter_Const */
    StringSLIter();
    /** See @ref Type_Iter_Const */
    StringSLIter(const StringSLIter &);
    /** See @ref Type_Iter_Const */
    ~StringSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    StringSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    StringSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    StringSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    StringSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const StringSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const StringSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    StringSLIter &operator = (const StringSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    StringSLIter &operator = (StringSL &);              // iterator for read / write
    /** See @ref Type_Iter_Const */
    StringSLIter &operator = (const StringSL &);        // iterator for read only
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringS &operator * ();                       // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringS operator * () const;                  // access for read only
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
// StringSL class

/** @brief Class for StringS List */
class StringSL : public BasicVar
{
public:
    // Administration
    /** See @ref Type_List_Constr */
    explicit StringSL(int size = 0);                    // default and initialization constructor, size only
    /** See @ref Type_List_Constr */
    explicit StringSL(int size, const StringS &);       // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    explicit StringSL(const MagicVar &);                         // initialize with UTL_VOID, etc.
    /** See @ref Type_List_Constr */
    StringSL(const StringSL &);                         // copy constructor
    /** See @ref Type_List_Constr */
    ~StringSL();                                        // destructor
    // Special operators
    /** See @ref Type_List_Index */
    StringS &operator [] (int index);                   // read write access
    /** See @ref Type_List_Index */
    const StringS operator [] (int index) const;        // read only
    // List operators
    /** See @ref Type_List_QOper */
    const StringSL operator + (const StringS &) const;  // add number to end of copied list
    /** See @ref Type_List_QOper */
    const StringSL operator + (const StringSL &) const; // add specified list to end copied of list
    /** See @ref Type_List_QOper */
    const StringSL operator - (const StringS &) const;  // remove number from list
    /** See @ref Type_List_QOper */
    const StringSL operator - (const StringSL &) const; // remove specified list from list
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const char *) const;              // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const StringSL &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const char *) const;              // logical not equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringSL &) const;          // logical not equal
    /** See @ref StringSCond */
    bool operator < (const char *) const;               // logical less than
    /** See @ref StringSCond */
    bool operator < (const StringSL &) const;           // logical less than
    /** See @ref StringSCond */
    bool operator <= (const char *) const;              // logical less than or equal
    /** See @ref StringSCond */
    bool operator <= (const StringSL &) const;          // logical less than or equal
    /** See @ref StringSCond */
    bool operator > (const char *) const;               // logical greater than
    /** See @ref StringSCond */
    bool operator > (const StringSL &) const;           // logical greater than
    /** See @ref StringSCond */
    bool operator >= (const char *) const;              // logical greater than or equal
    /** See @ref StringSCond */
    bool operator >= (const StringSL &) const;          // logical greater than or equal
    // Assignment operators
    /** See @ref Type_List_Assign */
    StringSL &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    /** See @ref Type_List_Assign */
    StringSL &operator = (const StringS &);             // all elements equal
    /** See @ref Type_List_Assign */
    StringSL &operator = (const StringSL &);            // equal
    /** See @ref Type_List_Assign */
    StringSL &operator += (const StringS &);            // add number to end of list
    /** See @ref Type_List_Assign */
    StringSL &operator += (const StringSL &);           // add specified list to end of list
    /** See @ref Type_List_Assign */
    StringSL &operator -= (const StringS &);            // remove number from list
    /** See @ref Type_List_Assign */
    StringSL &operator -= (const StringSL &);           // remove specified list from list
    // Services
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
    const IntS Find(const StringS &val, int position = 0) const;
    // reverse find, search from end toward beginning.
    /** See @ref Type_List_Find */
    const IntS RFind(const StringS &val, int position = -1) const;
    // count the number of instances found
    /** See @ref Type_List_Count */
    const IntS Count(const StringS &val) const;
    // push a number or list to the front of the list
    /** See @ref Type_List_PushFront */
    void PushFront(const StringS &);
    /** See @ref Type_List_PushFront */
    void PushFront(const StringSL &);
    // pop a number from the front of the list
    /** See @ref Type_List_PopFront */
    const StringS PopFront();
    // access the first element in list
    /** See @ref Type_List_Front */
    const StringS Front() const;
    // push a number or list to the end of the list
    /** See @ref Type_List_PushBack */
    void PushBack(const StringS &);
    /** See @ref Type_List_PushBack */
    void PushBack(const StringSL &);
    // pop a number from the end of the list
    /** See @ref Type_List_PopBack */
    const StringS PopBack();
    // access the last element in list
    /** See @ref Type_List_Back */
    const StringS Back() const;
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
    void Resize(int size, const StringS & val, SV_CONTENT content = SV_CONTENT_LOSE);
    // Get an instance of an iterator for this array
    /** See @ref Type_Iter_Traversal */
    const StringSLIter Begin();                         // read / write version
    /** See @ref Type_Iter_Traversal */
    const StringSLIter Begin() const;                   // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const StringSLIter RBegin();                        // read / write version
    /** See @ref Type_Iter_Traversal */
    const StringSLIter RBegin() const;                  // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringSL &) const;
    // returns true if value is not contained within the elements.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringSL &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringSL &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringSL &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringSL &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS &) const;
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringSL &) const;

    friend class StringSLIter;
    typedef const char * type;
    static const SV_TYPE  TYPE = SV_STRING;
    static const SV_CONFIG CFG = SV_LIST_S;
protected:
    explicit StringSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// StringML class

/** @defgroup StringML Multisite List
@{
@ingroup String_Arrays
*/
/** @brief Class for StringM List */
class StringML : public BasicVar
{
public:
    // Administration
    /** See @ref Type_List_Constr */
    explicit StringML(int size = 0);                    // default and initialization constructor, size only
    /** See @ref Type_List_Constr */
    explicit StringML(int size, const char *);          // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    explicit StringML(int size, const StringS &val);    // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    explicit StringML(int size, const StringM &val);    // initialization constructor, size and default
    /** See @ref Type_List_Constr */
    StringML(const StringSL &);                         // initialization constructor
    /** See @ref Type_List_Constr */
    explicit StringML(const MagicVar &);                         // initialize with UTL_VOID, etc.
    /** See @ref Type_List_Constr */
    StringML(const StringML &);                         // copy constructor
    /** See @ref Type_List_Constr */
    ~StringML();                                        // destructor

    // Special operators
    /** See @ref Type_List_Index */
    StringSLRef operator [] (SITE);                       // access to data on specified site
    /** See @ref Type_List_Index */
    const StringSL operator [] (SITE) const;            // safe access version for reading
    /** See @ref Type_List_Index */
    const StringM operator [] (int) const;              // multisite data read, can't be used to write
    // List operators
    /** See @ref Type_List_QOper */
    const StringML operator + (const StringS &) const;  // add number to end of list on each site
    /** See @ref Type_List_QOper */
    const StringML operator + (const StringM &) const;  // add number to end of list on each site
    /** See @ref Type_List_QOper */
    const StringML operator + (const StringSL &) const; // add specified list to end of list on each site
    /** See @ref Type_List_QOper */
    const StringML operator + (const StringML &) const; // add per site lists to end
    /** See @ref Type_List_QOper */
    const StringML operator - (const StringS &) const;  // remove number from list on each site
    /** See @ref Type_List_QOper */
    const StringML operator - (const StringM &) const;  // remove number from list on each site
    /** See @ref Type_List_QOper */
    const StringML operator - (const StringSL &) const; // remove specified list from list on each site
    /** See @ref Type_List_QOper */
    const StringML operator - (const StringML &) const; // remove per site lists from list
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS &) const;           // all sites equal to specified value
    /** See @ref Type_Array_Cond */
    bool operator == (const StringSL &) const;          // all sites equal to specified list
    /** See @ref Type_Array_Cond */
    bool operator == (const StringML &) const;          // each site equal to specified list
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS &) const;           // all sites equal to specified value
    /** See @ref Type_Array_Cond */
    bool operator != (const StringSL &) const;          // all sites equal to specified list
    /** See @ref Type_Array_Cond */
    bool operator != (const StringML &) const;          // each site equal to specified list
    /** See @ref StringMCond */
    bool operator < (const StringS &) const;            // all sites equal to specified value
    /** See @ref StringMCond */
    bool operator < (const StringSL &) const;           // all sites equal to specified list
    /** See @ref StringMCond */
    bool operator < (const StringML &) const;           // each site equal to specified list
    /** See @ref StringMCond */
    bool operator <= (const StringS &) const;           // all sites equal to specified value
    /** See @ref StringMCond */
    bool operator <= (const StringSL &) const;          // all sites equal to specified list
    /** See @ref StringMCond */
    bool operator <= (const StringML &) const;          // each site equal to specified list
    /** See @ref StringMCond */
    bool operator > (const StringS &) const;            // all sites equal to specified value
    /** See @ref StringMCond */
    bool operator > (const StringSL &) const;           // all sites equal to specified list
    /** See @ref StringMCond */
    bool operator > (const StringML &) const;           // each site equal to specified list
    /** See @ref StringMCond */
    bool operator >= (const StringS &) const;           // all sites equal to specified value
    /** See @ref StringMCond */
    bool operator >= (const StringSL &) const;          // all sites equal to specified list
    /** See @ref StringMCond */
    bool operator >= (const StringML &) const;          // each site equal to specified list
    // Assignment operators
    /** See @ref Type_List_Assign */
    StringML &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    /** See @ref Type_List_Assign */
    StringML &operator = (const StringS &);             // equal
    /** See @ref Type_List_Assign */
    StringML &operator = (const StringM &);             // equal
    /** See @ref Type_List_Assign */
    StringML &operator = (const StringSL &);            // equal
    /** See @ref Type_List_Assign */
    StringML &operator = (const StringML &);            // equal
    /** See @ref Type_List_Assign */
    StringML &operator += (const StringS &);            // plus equal
    /** See @ref Type_List_Assign */
    StringML &operator += (const StringM &);            // plus equal
    /** See @ref Type_List_Assign */
    StringML &operator += (const StringSL &);           // plus equal
    /** See @ref Type_List_Assign */
    StringML &operator += (const StringML &);           // plus equal
    /** See @ref Type_List_Assign */
    StringML &operator -= (const StringS &);            // minus equal
    /** See @ref Type_List_Assign */
    StringML &operator -= (const StringM &);            // minus equal
    /** See @ref Type_List_Assign */
    StringML &operator -= (const StringSL &);           // minus equal
    /** See @ref Type_List_Assign */
    StringML &operator -= (const StringML &);           // minus equal
    // Services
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
    const IntM Find(const StringM &val) const;
    /** See @ref Type_List_Find */
    const IntM Find(const StringM &val, const IntM &position) const;
    // reverse find, search from end toward beginning.
    /** See @ref Type_List_Find */
    const IntM RFind(const StringM &val) const;
    /** See @ref Type_List_Find */
    const IntM RFind(const StringM &val, const IntM &position) const;
    // count the number of instances found
    /** See @ref Type_List_Count */
    const IntM Count(const StringM &val) const;

    // push a number or list to the front of the list
    /** See @ref Type_List_PushFront */
    void PushFront(const StringS &);
    /** See @ref Type_List_PushFront */
    void PushFront(const StringM &);
    /** See @ref Type_List_PushFront */
    void PushFront(const StringSL &);
    /** See @ref Type_List_PushFront */
    void PushFront(const StringML &);
    // pop a number from the front of the list
    /** See @ref Type_List_PopFront */
    const StringM PopFront();
    // access the first element in list
    /** See @ref Type_List_Front */
    const StringM Front() const;
    // push a number or list to the end of the list
    /** See @ref Type_List_PushBack */
    void PushBack(const StringS &);
    /** See @ref Type_List_PushBack */
    void PushBack(const StringM &);
    /** See @ref Type_List_PushBack */
    void PushBack(const StringSL &);
    /** See @ref Type_List_PushBack */
    void PushBack(const StringML &);
    // pop a number from the end of the list
    /** See @ref Type_List_PopBack */
    const StringM PopBack();
    // access the last element in list
    /** See @ref Type_List_Back */
    const StringM Back() const;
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
    void Resize(int size, const StringS &val, SV_CONTENT content = SV_CONTENT_LOSE);
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringM &val, SV_CONTENT content = SV_CONTENT_LOSE);


    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringS &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringS &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringS &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringS &) const;

    // returns true if value is equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const StringSL &) const;
    // returns true if value is not equal in any element.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const StringSL &) const;
    // returns true if value is less in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringSL &) const;
    // returns true if value is less or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringSL &) const;
    // returns true if value is greater in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringSL &) const;
    // returns true if value is greater or equal in any element.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringSL &) const;
    // returns true if value in any site is equal to same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyEqual(const StringML &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AllNotEqual(const StringML &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLess(const StringML &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyLessOrEqual(const StringML &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreater(const StringML &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    /** See @ref Type_Site_Compare */
    bool AnyGreaterOrEqual(const StringML &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    /** See @ref NNType_Cond_PerSite */
    const BoolM Equal(const StringSL &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM Equal(const StringML &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    /** See @ref NNType_Cond_PerSite */
    const BoolM NotEqual(const StringSL &) const;
    /** See @ref NNType_Cond_PerSite */
    const BoolM NotEqual(const StringML &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    /** See @ref StringS1D::Less() */
    const BoolM Less(const StringSL &) const;
    /** See @ref StringS1D::Less() */
    const BoolM Less(const StringML &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM LessOrEqual(const StringSL &) const;
    /** See @ref StringS1D::LessOrEqual() */
    const BoolM LessOrEqual(const StringML &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    /** See @ref StringS1D::Greater() */
    const BoolM Greater(const StringSL &) const;
    /** See @ref StringS1D::Greater() */
    const BoolM Greater(const StringML &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM GreaterOrEqual(const StringSL &) const;
    /** See @ref StringS1D::GreaterOrEqual() */
    const BoolM GreaterOrEqual(const StringML &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    /** See @ref NNType_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const StringML &);

    // The following deal with compiler precedence levels on the methods that support
    // both StringS and StringM as a parameter.
    /** See @ref StringSOperEqual */
    StringML &operator = (const char *str)
    {
        return operator = (StringS(str));
    }
    /** See @ref StringSOperEqual */
    StringML &operator += (const char *str)
    {
        return operator += (StringS(str));
    }
    /** See @ref StringSOperEqual */
    StringML &operator -= (const char *str)
    {
        return operator -= (StringS(str));
    }
    /** See @ref Type_List_PushFront */
    void PushFront(const char *str)
    {
        PushFront(StringS(str));
    }
    /** See @ref Type_List_PushBack */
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
/** @} */

// *****************************************************************************
// RWArrayOfStringSIter class - Read / Write data iterator class for ArrayOfStringS class.

class ArrayOfStringS;                                   // forward reference

/** @defgroup StringArrayOfS ArrayOf Site-Less (single-valued)
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for ArrayOf StringS */
class RWArrayOfStringSIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfStringSIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfStringSIter(const RWArrayOfStringSIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfStringSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfStringSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfStringSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfStringSIter &operator = (const RWArrayOfStringSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfStringSIter &operator = (ArrayOfStringS &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringS &operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringS operator * () const;                  // access for read only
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
// RArrayOfStringSIter class - Read only data iterator class for ArrayOfStringS class.

/** @brief Read-only iterator for ArrayOf StringS */
class RArrayOfStringSIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfStringSIter();
    /** See @ref Type_Iter_Const */
    RArrayOfStringSIter(const RArrayOfStringSIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfStringSIter(const RWArrayOfStringSIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfStringSIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringSIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringSIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringSIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringSIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfStringSIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfStringSIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfStringSIter &operator = (const RArrayOfStringSIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringSIter &operator = (const RWArrayOfStringSIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringSIter &operator = (const ArrayOfStringS &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringS operator * () const;                  // access for read only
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
// ArrayOfStringS class

/** @brief Class for ArrayOf StringS */
class ArrayOfStringS : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS(int size, const StringS &val);    // initialization constructor, size and default
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS(ArrayOfStringS &);          // non const copy constructor
    /** See @ref Type_Iter_Const */
    ArrayOfStringS(const ArrayOfStringS &);             // copy constructor
    /** See @ref Type_Iter_Const */
    ~ArrayOfStringS();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringS &operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const StringS operator [] (int) const;              // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfStringS &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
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
    /** See @ref Type_Array_Slice */
    const ArrayOfStringS Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfStringS Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringSIter Begin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringSIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringSIter RBegin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringSIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ArrayOfStringS &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ArrayOfStringS &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const StringS &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfStringS &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const StringS &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfStringS &) const;

    friend class RWArrayOfStringSIter;
    friend class RArrayOfStringSIter;
protected:
    explicit ArrayOfStringS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfStringMIter class - Read / Write data iterator class for ArrayOfStringM class.

class ArrayOfStringM;                                   // forward reference

/** @defgroup StringMArrayOf ArrayOf Multisite
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for ArrayOf StringM */
class RWArrayOfStringMIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfStringMIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfStringMIter(const RWArrayOfStringMIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfStringMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfStringMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfStringMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfStringMIter &operator = (const RWArrayOfStringMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfStringMIter &operator = (ArrayOfStringM &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringM &operator * ();                             // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringM operator * () const;                  // access for read only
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
// RArrayOfStringMIter class - Read only data iterator class for ArrayOfStringM class.

/** @brief Read-only iterator for ArrayOf StringM */
class RArrayOfStringMIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfStringMIter();
    /** See @ref Type_Iter_Const */
    RArrayOfStringMIter(const RArrayOfStringMIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfStringMIter(const RWArrayOfStringMIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfStringMIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringMIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfStringMIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfStringMIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfStringMIter &operator = (const RArrayOfStringMIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringMIter &operator = (const RWArrayOfStringMIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringMIter &operator = (const ArrayOfStringM &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringM operator * () const;                  // access for read only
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
// ArrayOfStringM class

/** @brief Class for ArrayOf StringM */
class ArrayOfStringM : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM(int size = 0);              // default and initialization constructor, size only
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM(int size, const StringM &val);    // initialization constructor, size and default
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM(const MagicVar &);                   // initialize with UTL_VOID, etc.
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM(ArrayOfStringM &);          // non const copy constructor
    /** See @ref Type_Iter_Const */
    ArrayOfStringM(const ArrayOfStringM &);             // copy constructor
    /** See @ref Type_Iter_Const */
    ~ArrayOfStringM();                                  // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringM &operator [] (int);                         // read or write a location
    /** See @ref Type_Array_Oper */
    const StringM operator [] (int) const;              // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringM &) const;           // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfStringM &) const;    // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringM &) const;           // logical not equal
    /** See @ref Type_Array_Cond */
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
    /** See @ref Type_Array_Slice */
    const ArrayOfStringM Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfStringM Slice(int start, int end);           // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringMIter Begin();                 // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringMIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringMIter RBegin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringMIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringM &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ArrayOfStringM &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringM &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ArrayOfStringM &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const StringM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfStringM &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const StringM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfStringM &) const;

    friend class RWArrayOfStringMIter;
    friend class RArrayOfStringMIter;
protected:
    explicit ArrayOfStringM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfStringS1DIter class - Read / Write data iterator class for ArrayOfStringS1D class.

class ArrayOfStringS1D;                                 // forward reference

/** @defgroup StringArrayOfS1D ArrayOf Site-Less (single-valued) 1-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for ArrayOf StringS1D */
class RWArrayOfStringS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS1DIter(const RWArrayOfStringS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfStringS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfStringS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfStringS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS1DIter &operator = (const RWArrayOfStringS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS1DIter &operator = (ArrayOfStringS1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringS1D &operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringS1D operator * () const;                // access for read only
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
// RArrayOfStringS1DIter class - Read only data iterator class for ArrayOfStringS1D class.

/** @brief Read-only iterator for ArrayOf StringS1D */
class RArrayOfStringS1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfStringS1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfStringS1DIter(const RArrayOfStringS1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfStringS1DIter(const RWArrayOfStringS1DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfStringS1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfStringS1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfStringS1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfStringS1DIter &operator = (const RArrayOfStringS1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringS1DIter &operator = (const RWArrayOfStringS1DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringS1DIter &operator = (const ArrayOfStringS1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringS1D operator * () const;                // access for read only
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
// ArrayOfStringS1D class

/** @brief Class for ArrayOf StringS1D */
class ArrayOfStringS1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS1D(int size = 0);            // default and initialization constructor, size only
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS1D(int size, const StringS1D &val);    // initialization constructor, size and default
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS1D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS1D(ArrayOfStringS1D &);      // non const copy constructor
    /** See @ref Type_Iter_Const */
    ArrayOfStringS1D(const ArrayOfStringS1D &);         // copy constructor
    /** See @ref Type_Iter_Const */
    ~ArrayOfStringS1D();                                // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringS1D &operator [] (int);                       // read or write a location
    /** See @ref Type_Array_Oper */
    const StringS1D operator [] (int) const;            // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS1D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfStringS1D &) const;  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS1D &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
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
    /** See @ref Type_Array_Slice */
    const ArrayOfStringS1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfStringS1D Slice(int start, int end);         // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringS1DIter Begin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringS1DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringS1DIter RBegin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringS1DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS1D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ArrayOfStringS1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS1D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ArrayOfStringS1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const StringS1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfStringS1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const StringS1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfStringS1D &) const;

    friend class RWArrayOfStringS1DIter;
    friend class RArrayOfStringS1DIter;
protected:
    explicit ArrayOfStringS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfStringM1DIter class - Read / Write data iterator class for ArrayOfStringM1D class.

class ArrayOfStringM1D;                                 // forward reference

/** @defgroup StringArrayOfM1D ArrayOf Multisite 1-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for ArrayOf StringM1D */
class RWArrayOfStringM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM1DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM1DIter(const RWArrayOfStringM1DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfStringM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfStringM1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfStringM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM1DIter &operator = (const RWArrayOfStringM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM1DIter &operator = (ArrayOfStringM1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringM1D &operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringM1D operator * () const;                // access for read only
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
// RArrayOfStringM1DIter class - Read only data iterator class for ArrayOfStringM1D class.

/** @brief Read-only iterator for ArrayOf StringM1D */
class RArrayOfStringM1DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfStringM1DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfStringM1DIter(const RArrayOfStringM1DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfStringM1DIter(const RWArrayOfStringM1DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfStringM1DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM1DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM1DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM1DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM1DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfStringM1DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfStringM1DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfStringM1DIter &operator = (const RArrayOfStringM1DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringM1DIter &operator = (const RWArrayOfStringM1DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringM1DIter &operator = (const ArrayOfStringM1D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringM1D operator * () const;                // access for read only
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
// ArrayOfStringM1D class

/** @brief Class for ArrayOf StringM1D */
class ArrayOfStringM1D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM1D(int size = 0);            // default and initialization constructor, size only
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM1D(int size, const StringM1D &val);    // initialization constructor, size and default
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM1D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM1D(ArrayOfStringM1D &);      // non const copy constructor
    /** See @ref Type_Iter_Const */
    ArrayOfStringM1D(const ArrayOfStringM1D &);         // copy constructor
    /** See @ref Type_Iter_Const */
    ~ArrayOfStringM1D();                                // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringM1D &operator [] (int);                       // read or write a location
    /** See @ref Type_Array_Oper */
    const StringM1D operator [] (int) const;            // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringM1D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfStringM1D &) const;  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringM1D &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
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
    /** See @ref Type_Array_Slice */
    const ArrayOfStringM1D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfStringM1D Slice(int start, int end);         // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringM1DIter Begin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringM1DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringM1DIter RBegin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringM1DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringM1D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ArrayOfStringM1D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringM1D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ArrayOfStringM1D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const StringM1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfStringM1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const StringM1D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfStringM1D &) const;

    friend class RWArrayOfStringM1DIter;
    friend class RArrayOfStringM1DIter;
protected:
    explicit ArrayOfStringM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfStringSLIter class - Read / Write data iterator class for ArrayOfStringSL class.

class ArrayOfStringSL;                                  // forward reference

/** @defgroup StringArrayOfS2D ArrayOf Site-Less (single-valued) 2-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for ArrayOf StringS List */
class RWArrayOfStringSLIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfStringSLIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfStringSLIter(const RWArrayOfStringSLIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfStringSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfStringSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfStringSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfStringSLIter &operator = (const RWArrayOfStringSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfStringSLIter &operator = (ArrayOfStringSL &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringSL &operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringSL operator * () const;                 // access for read only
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
// RArrayOfStringSLIter class - Read only data iterator class for ArrayOfStringSL class.

/** @brief Read-only iterator for ArrayOf StringS List */
class RArrayOfStringSLIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfStringSLIter();
    /** See @ref Type_Iter_Const */
    RArrayOfStringSLIter(const RArrayOfStringSLIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfStringSLIter(const RWArrayOfStringSLIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfStringSLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringSLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringSLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringSLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringSLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfStringSLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfStringSLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfStringSLIter &operator = (const RArrayOfStringSLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringSLIter &operator = (const RWArrayOfStringSLIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringSLIter &operator = (const ArrayOfStringSL &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringSL operator * () const;                 // access for read only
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
// ArrayOfStringSL class

/** @brief Class for ArrayOf StringS List */
class ArrayOfStringSL : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringSL(int size = 0);             // default and initialization constructor, size only
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringSL(int size, const StringSL &val);    // initialization constructor, size and default
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringSL(const MagicVar &);                  // initialize with UTL_VOID, etc.
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringSL(ArrayOfStringSL &);        // non const copy constructor
    /** See @ref Type_Iter_Const */
    ArrayOfStringSL(const ArrayOfStringSL &);           // copy constructor
    /** See @ref Type_Iter_Const */
    ~ArrayOfStringSL();                                 // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringSL &operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const StringSL operator [] (int) const;             // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringSL &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfStringSL &) const;   // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringSL &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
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
    /** See @ref Type_Array_Slice */
    const ArrayOfStringSL Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfStringSL Slice(int start, int end);          // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringSL &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringSLIter Begin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringSLIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringSLIter RBegin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringSLIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringSL &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ArrayOfStringSL &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringSL &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ArrayOfStringSL &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const StringSL &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfStringSL &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const StringSL &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfStringSL &) const;

    friend class RWArrayOfStringSLIter;
    friend class RArrayOfStringSLIter;
protected:
    explicit ArrayOfStringSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfStringMLIter class - Read / Write data iterator class for ArrayOfStringML class.

class ArrayOfStringML;                                  // forward reference

/** @defgroup StringArrayOfML ArrayOf Multisite List
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for ArrayOf StringM List */
class RWArrayOfStringMLIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfStringMLIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfStringMLIter(const RWArrayOfStringMLIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfStringMLIter();
    // Traversal operators
    RWArrayOfStringMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringMLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfStringMLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfStringMLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfStringMLIter &operator = (const RWArrayOfStringMLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfStringMLIter &operator = (ArrayOfStringML &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringML &operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringML operator * () const;                 // access for read only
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
// RArrayOfStringMLIter class - Read only data iterator class for ArrayOfStringML class.

/** @brief Read-only iterator for ArrayOf StringM List */
class RArrayOfStringMLIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfStringMLIter();
    /** See @ref Type_Iter_Const */
    RArrayOfStringMLIter(const RArrayOfStringMLIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfStringMLIter(const RWArrayOfStringMLIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfStringMLIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringMLIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfStringMLIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfStringMLIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfStringMLIter &operator = (const RArrayOfStringMLIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringMLIter &operator = (const RWArrayOfStringMLIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringMLIter &operator = (const ArrayOfStringML &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringML operator * () const;                 // access for read only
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
// ArrayOfStringML class

/** @brief Class for ArrayOf StringM List */
class ArrayOfStringML : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringML(int size = 0);             // default and initialization constructor, size only
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringML(int size, const StringML &val);    // initialization constructor, size and default
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringML(const MagicVar &);                  // initialize with UTL_VOID, etc.
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringML(ArrayOfStringML &);        // non const copy constructor
    /** See @ref Type_Iter_Const */
    ArrayOfStringML(const ArrayOfStringML &);           // copy constructor
    /** See @ref Type_Iter_Const */
    ~ArrayOfStringML();                                 // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringML &operator [] (int);                        // read or write a location
    /** See @ref Type_Array_Oper */
    const StringML operator [] (int) const;             // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringML &) const;          // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfStringML &) const;   // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringML &) const;          // logical not equal
    /** See @ref Type_Array_Cond */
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
    /** See @ref Type_Array_Slice */
    const ArrayOfStringML Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfStringML Slice(int start, int end);          // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringML &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringMLIter Begin();                // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringMLIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringMLIter RBegin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringMLIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringML &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ArrayOfStringML &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringML &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ArrayOfStringML &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const StringML &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfStringML &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const StringML &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfStringML &) const;

    friend class RWArrayOfStringMLIter;
    friend class RArrayOfStringMLIter;
protected:
    explicit ArrayOfStringML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfStringS2DIter class - Read / Write data iterator class for ArrayOfStringS2D class.

class ArrayOfStringS2D;                                 // forward reference

/** @defgroup StringArrayOfS2D ArrayOf Site-Less (single-valued) 2-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for ArrayOf StringS2D */
class RWArrayOfStringS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS2DIter(const RWArrayOfStringS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfStringS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfStringS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfStringS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS2DIter &operator = (const RWArrayOfStringS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS2DIter &operator = (ArrayOfStringS2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringS2D &operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringS2D operator * () const;                // access for read only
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
// RArrayOfStringS2DIter class - Read only data iterator class for ArrayOfStringS2D class.

/** @brief Read-only iterator for ArrayOf StringS2D */
class RArrayOfStringS2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfStringS2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfStringS2DIter(const RArrayOfStringS2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfStringS2DIter(const RWArrayOfStringS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfStringS2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfStringS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfStringS2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfStringS2DIter &operator = (const RArrayOfStringS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringS2DIter &operator = (const RWArrayOfStringS2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringS2DIter &operator = (const ArrayOfStringS2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringS2D operator * () const;                // access for read only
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
// ArrayOfStringS2D class

/** @brief Class for ArrayOf StringS2D */
class ArrayOfStringS2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS2D(int size = 0);            // default and initialization constructor, size only
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS2D(int size, const StringS2D &val);    // initialization constructor, size and default
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS2D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS2D(ArrayOfStringS2D &);      // non const copy constructor
    /** See @ref Type_Iter_Const */
    ArrayOfStringS2D(const ArrayOfStringS2D &);         // copy constructor
    /** See @ref Type_Iter_Const */
    ~ArrayOfStringS2D();                                // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringS2D &operator [] (int);                       // read or write a location
    /** See @ref Type_Array_Oper */
    const StringS2D operator [] (int) const;            // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS2D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfStringS2D &) const;  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS2D &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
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
    /** See @ref Type_Array_Slice */
    const ArrayOfStringS2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfStringS2D Slice(int start, int end);         // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringS2DIter Begin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringS2DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringS2DIter RBegin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringS2DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS2D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ArrayOfStringS2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS2D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ArrayOfStringS2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const StringS2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfStringS2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const StringS2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfStringS2D &) const;

    friend class RWArrayOfStringS2DIter;
    friend class RArrayOfStringS2DIter;
protected:
    explicit ArrayOfStringS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfStringM2DIter class - Read / Write data iterator class for ArrayOfStringM2D class.

class ArrayOfStringM2D;                                 // forward reference

/** @defgroup StringArrayOfM2D ArrayOf Multisite 2-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for ArrayOf StringM2D */
class RWArrayOfStringM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM2DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM2DIter(const RWArrayOfStringM2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfStringM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfStringM2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfStringM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM2DIter &operator = (const RWArrayOfStringM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM2DIter &operator = (ArrayOfStringM2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringM2D &operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringM2D operator * () const;                // access for read only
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
// RArrayOfStringM2DIter class - Read only data iterator class for ArrayOfStringM2D class.

/** @brief Read-only iterator for ArrayOf StringM2D */
class RArrayOfStringM2DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfStringM2DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfStringM2DIter(const RArrayOfStringM2DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfStringM2DIter(const RWArrayOfStringM2DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfStringM2DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM2DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfStringM2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfStringM2DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfStringM2DIter &operator = (const RArrayOfStringM2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringM2DIter &operator = (const RWArrayOfStringM2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringM2DIter &operator = (const ArrayOfStringM2D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringM2D operator * () const;                // access for read only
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
// ArrayOfStringM2D class

/** @brief Class for ArrayOf StringM2D */
class ArrayOfStringM2D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM2D(int size = 0);            // default and initialization constructor, size only
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM2D(int size, const StringM2D &val);    // initialization constructor, size and default
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM2D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM2D(ArrayOfStringM2D &);      // non const copy constructor
    /** See @ref Type_Iter_Const */
    ArrayOfStringM2D(const ArrayOfStringM2D &);         // copy constructor
    /** See @ref Type_Iter_Const */
    ~ArrayOfStringM2D();                                // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringM2D &operator [] (int);                       // read or write a location
    /** See @ref Type_Array_Oper */
    const StringM2D operator [] (int) const;            // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringM2D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfStringM2D &) const;  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringM2D &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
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
    /** See @ref Type_Array_Slice */
    const ArrayOfStringM2D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfStringM2D Slice(int start, int end);         // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringM2DIter Begin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringM2DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringM2DIter RBegin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringM2DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringM2D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ArrayOfStringM2D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringM2D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ArrayOfStringM2D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const StringM2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfStringM2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const StringM2D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfStringM2D &) const;

    friend class RWArrayOfStringM2DIter;
    friend class RArrayOfStringM2DIter;
protected:
    explicit ArrayOfStringM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} StringArrayOfM2D */

// *****************************************************************************
// RWArrayOfStringS3DIter class - Read / Write data iterator class for ArrayOfStringS3D class.

class ArrayOfStringS3D;                                 // forward reference

/** @defgroup StringArrayOfS3D ArrayOf Site-Less (single-valued) 3-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for ArrayOf StringS3D */
class RWArrayOfStringS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS3DIter(const RWArrayOfStringS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfStringS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfStringS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfStringS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS3DIter &operator = (const RWArrayOfStringS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfStringS3DIter &operator = (ArrayOfStringS3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringS3D &operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringS3D operator * () const;                // access for read only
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
// RArrayOfStringS3DIter class - Read only data iterator class for ArrayOfStringS3D class.

/** @brief Read-only iterator for ArrayOf StringS3D */
class RArrayOfStringS3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfStringS3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfStringS3DIter(const RArrayOfStringS3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfStringS3DIter(const RWArrayOfStringS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfStringS3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringS3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfStringS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfStringS3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfStringS3DIter &operator = (const RArrayOfStringS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringS3DIter &operator = (const RWArrayOfStringS3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringS3DIter &operator = (const ArrayOfStringS3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringS3D operator * () const;                // access for read only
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
// ArrayOfStringS3D class

/** @brief Class for ArrayOf StringS3D */
class ArrayOfStringS3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS3D(int size = 0);            // default and initialization constructor, size only
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS3D(int size, const StringS3D &val);    // initialization constructor, size and default
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS3D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringS3D(ArrayOfStringS3D &);      // non const copy constructor
    /** See @ref Type_Iter_Const */
    ArrayOfStringS3D(const ArrayOfStringS3D &);         // copy constructor
    /** See @ref Type_Iter_Const */
    ~ArrayOfStringS3D();                                // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringS3D &operator [] (int);                       // read or write a location
    /** See @ref Type_Array_Oper */
    const StringS3D operator [] (int) const;            // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringS3D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfStringS3D &) const;  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringS3D &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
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
    /** See @ref Type_Array_Slice */
    const ArrayOfStringS3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfStringS3D Slice(int start, int end);         // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringS3DIter Begin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringS3DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringS3DIter RBegin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringS3DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringS3D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ArrayOfStringS3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringS3D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ArrayOfStringS3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const StringS3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfStringS3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const StringS3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfStringS3D &) const;

    friend class RWArrayOfStringS3DIter;
    friend class RArrayOfStringS3DIter;
protected:
    explicit ArrayOfStringS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfStringM3DIter class - Read / Write data iterator class for ArrayOfStringM3D class.

class ArrayOfStringM3D;                                 // forward reference

/** @defgroup StringArrayOfM3D ArrayOf Multisite 3-dimensional array
@{
@ingroup String_Arrays
*/
/** @brief Read-write iterator for ArrayOf StringM3D */
class RWArrayOfStringM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM3DIter();
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM3DIter(const RWArrayOfStringM3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWArrayOfStringM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWArrayOfStringM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWArrayOfStringM3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWArrayOfStringM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM3DIter &operator = (const RWArrayOfStringM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWArrayOfStringM3DIter &operator = (ArrayOfStringM3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    StringM3D &operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
    const StringM3D operator * () const;                // access for read only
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
// RArrayOfStringM3DIter class - Read only data iterator class for ArrayOfStringM3D class.

/** @brief Read-only iterator for ArrayOf StringM3D */
class RArrayOfStringM3DIter
{
public:
    /** See @ref Type_Iter_Const */
    RArrayOfStringM3DIter();
    /** See @ref Type_Iter_Const */
    RArrayOfStringM3DIter(const RArrayOfStringM3DIter &);
    /** See @ref Type_Iter_Const */
    RArrayOfStringM3DIter(const RWArrayOfStringM3DIter &);
    /** See @ref Type_Iter_Const */
    ~RArrayOfStringM3DIter();
    // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RArrayOfStringM3DIter &operator -= (int);
    // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RArrayOfStringM3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RArrayOfStringM3DIter &) const;
    // Assignment operators
    /** See @ref Type_Iter_Const */
    RArrayOfStringM3DIter &operator = (const RArrayOfStringM3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringM3DIter &operator = (const RWArrayOfStringM3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RArrayOfStringM3DIter &operator = (const ArrayOfStringM3D &);    // iterator for read / write
    // Dref operator
    /** See @ref Type_Iter_Traversal */
    const StringM3D operator * () const;                // access for read only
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
// ArrayOfStringM3D class

/** @brief Class for ArrayOf StringM3D */
class ArrayOfStringM3D : public BasicVar
{
public:
    // Administration
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM3D(int size = 0);            // default and initialization constructor, size only
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM3D(int size, const StringM3D &val);    // initialization constructor, size and default
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM3D(const MagicVar &);                 // initialize with UTL_VOID, etc.
    /** See @ref Type_Iter_Const */
    explicit ArrayOfStringM3D(ArrayOfStringM3D &);      // non const copy constructor
    /** See @ref Type_Iter_Const */
    ArrayOfStringM3D(const ArrayOfStringM3D &);         // copy constructor
    /** See @ref Type_Iter_Const */
    ~ArrayOfStringM3D();                                // destructor
    // Special operators
    /** See @ref Type_Array_Oper */
    StringM3D &operator [] (int);                       // read or write a location
    /** See @ref Type_Array_Oper */
    const StringM3D operator [] (int) const;            // read a location
    // Conditional operators
    /** See @ref Type_Array_Cond */
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
    bool operator == (const StringM3D &) const;         // logical equal
    /** See @ref Type_Array_Cond */
    bool operator == (const ArrayOfStringM3D &) const;  // logical equal
    /** See @ref Type_Array_Cond */
    bool operator != (const StringM3D &) const;         // logical not equal
    /** See @ref Type_Array_Cond */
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
    /** See @ref Type_Array_Slice */
    const ArrayOfStringM3D Slice(int start, int end) const;    // readable version
    /** See @ref Type_Array_Slice */
    ArrayOfStringM3D Slice(int start, int end);         // read - write version
    // get the size of the array
    /** See @ref Type_Array_GetSize */
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
    void Resize(int size, const StringM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringM3DIter Begin();               // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringM3DIter Begin() const;          // read only version
    // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
    const RWArrayOfStringM3DIter RBegin();              // read / write version
    /** See @ref Type_Iter_Traversal */
    const RArrayOfStringM3DIter RBegin() const;         // read only version

    // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const StringM3D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ArrayOfStringM3D &) const;
    // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const StringM3D &) const;
    /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ArrayOfStringM3D &) const;
    // returns array of bool representing the test
    // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const StringM3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D Equal(const ArrayOfStringM3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const StringM3D &) const;
    /** See @ref ArrayOfBasicVar::Equal */
    const BoolS1D NotEqual(const ArrayOfStringM3D &) const;

    friend class RWArrayOfStringM3DIter;
    friend class RArrayOfStringM3DIter;
protected:
    explicit ArrayOfStringM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} StringArrayOfM3D */

/** @} String_Arrays */
/** @} String */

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

