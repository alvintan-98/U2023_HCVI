#pragma once

#include "BasicVars.h"
#include "IterVars.h"


// ****************************** Unison ***************************************
// FloatVars.h
// Structured variable definitions for Float classes.
// ****************************** Unison ***************************************




namespace UTL {

// ***************************************************************************** 
// FloatS class


class FloatS : public BasicVar
{
public:

    // Administration
    FloatS(double val = 0.0);                           // default and initialization constructor
    explicit FloatS(const MagicVar &);                           // initialize with UTL_VOID, etc.
    FloatS(const FloatS &);                             // copy constructor
    explicit FloatS(const StringS &);                   // Expr constructor
    ~FloatS();                                          // destructor

    // Unary operators

    FloatS &operator ++ ();                             // pre increment
    FloatS &operator -- ();                             // pre decrement
    const FloatS operator - () const;                   // unary negate
    const FloatS operator + () const;                   // unary plus

    // Arithmetic operators

    const FloatS operator + (double) const;             // addition
    const FloatS operator + (const FloatS &) const;     // addition
    const FloatS operator - (double) const;             // subtraction
    const FloatS operator - (const FloatS &) const;     // subtraction
    const FloatS operator * (double) const;             // multiplication
    const FloatS operator * (const FloatS &) const;     // multiplication
    const FloatS operator / (double) const;             // division
    const FloatS operator / (const FloatS &) const;     // division
    // Conditional operators

    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (double) const;                    // logical equal
    bool operator == (const FloatS &) const;            // logical equal
    bool operator != (double) const;                    // logical not equal
    bool operator != (const FloatS &) const;            // logical not equal
    bool operator < (double) const;                     // logical less than
    bool operator < (const FloatS &) const;             // logical less than
    bool operator <= (double) const;                    // logical less than or equal
    bool operator <= (const FloatS &) const;            // logical less than or equal
    bool operator > (double) const;                     // logical greater than
    bool operator > (const FloatS &) const;             // logical greater than
    bool operator >= (double) const;                    // logical greater than or equal
    bool operator >= (const FloatS &) const;            // logical greater than or equal
    // Assignment operators
    FloatS &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    FloatS &operator = (double);                        // equal
    FloatS &operator = (const FloatS &);                // equal
    FloatS &operator += (double);                       // plus equal
    FloatS &operator += (const FloatS &);               // plus equal
    FloatS &operator -= (double);                       // minus equal
    FloatS &operator -= (const FloatS &);               // minus equal
    FloatS &operator *= (double);                       // times equal
    FloatS &operator *= (const FloatS &);               // times equal
    FloatS &operator /= (double);                       // divide equal
    FloatS &operator /= (const FloatS &);               // divide equal
    FloatS &operator = (const StringS &);
    // Casting operators

    operator double () const;                           // get an double back
    operator const IntS () const;                       // get an IntS back
    operator const UnsignedS () const;                  // get an UnsignedS back
    // Services
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S

    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    void SetUnits(const StringS &);                     // program user units for variable
    const StringS GetUnits() const;                     // read back user units
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    double GetUnitRange() const;                        // get the fixed range back out
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    int GetPrecision() const;                           // get the precision back out

    FloatS & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((double)v1);
    }


    // The following methods are provided because the compiler defines
    // constant values without a decimal as an int which would normally 
    // require the user to cast the constant value. Example: (double)10. 
    // These inline methods do the cast for the user without any incurred 
    // performance.
    bool operator == (int v1) const
    {
        return operator == ((double)v1);
    }
    bool operator != (int v1) const
    {
        return operator != ((double)v1);
    }
    bool operator < (int v1) const
    {
        return operator < ((double)v1);
    }
    bool operator <= (int v1) const
    {
        return operator <= ((double)v1);
    }
    bool operator > (int v1) const
    {
        return operator > ((double)v1);
    }
    bool operator >= (int v1) const
    {
        return operator >= ((double)v1);
    }

    const FloatS operator + (int v1) const
    {
        return operator + ((double)v1);
    }
    const FloatS operator - (int v1) const
    {
        return operator - ((double)v1);
    }
    const FloatS operator * (int v1) const
    {
        return operator * ((double)v1);
    }
    const FloatS operator / (int v1) const
    {
        return operator / ((double)v1);
    }

    FloatS &operator = (int v1)
    {
        return operator = ((double)v1);
    }
    FloatS &operator += (int v1)
    {
        return operator += ((double)v1);
    }
    FloatS &operator -= (int v1)
    {
        return operator -= ((double)v1);
    }
    FloatS &operator *= (int v1)
    {
        return operator *= ((double)v1);
    }
    FloatS &operator /= (int v1)
    {
        return operator /= ((double)v1);
    }
    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_SCALAR_S;
protected:
    explicit FloatS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// FloatM class

class FloatM : public BasicVar
{
public:
    // Administration

    FloatM();
    FloatM(double val);                                 // initialization constructor
    FloatM(const FloatS &);                             // initialization constructor
    explicit FloatM(const MagicVar &);                           // initialize with UTL_VOID, etc.
    FloatM(const FloatM &);                             // copy constructor
    explicit FloatM(const StringS &);                   // Expr constructor
    ~FloatM();                                          // destructor


    // Special operators
    FloatSRef operator [] (SITE);                         // access to data on specified site
    const FloatS operator [] (SITE) const;              // safe access version for reading
    // Unary operators
    FloatM &operator ++ ();                             // pre increment
    FloatM &operator -- ();                             // pre decrement
    const FloatM operator - () const;                   // unary negate
    const FloatM operator + () const;                   // unary plus
    // Arithmetic operators

    const FloatM operator + (double) const;             // addition
    const FloatM operator + (const FloatS &) const;     // addition
    const FloatM operator + (const FloatM &) const;     // addition
    const FloatM operator - (double) const;             // subtraction
    const FloatM operator - (const FloatS &) const;     // subtraction
    const FloatM operator - (const FloatM &) const;     // subtraction
    const FloatM operator * (double) const;             // multiplication
    const FloatM operator * (const FloatS &) const;     // multiplication
    const FloatM operator * (const FloatM &) const;     // multiplication
    const FloatM operator / (double) const;             // division
    const FloatM operator / (const FloatS &) const;     // division
    const FloatM operator / (const FloatM &) const;     // division
    // Conditional operators

    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (double) const;                    // logical equal
    bool operator == (const FloatS &) const;            // logical equal
    bool operator == (const FloatM &) const;            // logical equal
    bool operator != (double) const;                    // logical not equal
    bool operator != (const FloatS &) const;            // logical not equal
    bool operator != (const FloatM &) const;            // logical not equal
    bool operator < (double) const;                     // logical less than
    bool operator < (const FloatS &) const;             // logical less than
    bool operator < (const FloatM &) const;             // logical less than
    bool operator <= (double) const;                    // logical less than or equal
    bool operator <= (const FloatS &) const;            // logical less than or equal
    bool operator <= (const FloatM &) const;            // logical less than or equal
    bool operator > (double) const;                     // logical greater than
    bool operator > (const FloatS &) const;             // logical greater than
    bool operator > (const FloatM &) const;             // logical greater than
    bool operator >= (double) const;                    // logical greater than or equal
    bool operator >= (const FloatS &) const;            // logical greater than or equal
    bool operator >= (const FloatM &) const;            // logical greater than or equal
    // Assignment operators

    FloatM &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
    FloatM &operator = (double);                        // equal
    FloatM &operator = (const FloatS &);                // equal
    FloatM &operator = (const FloatM &);                // equal
    FloatM &operator = (const StringS &);
    FloatM &operator += (double);                       // plus equal
    FloatM &operator += (const FloatS &);               // plus equal
    FloatM &operator += (const FloatM &);               // plus equal
    FloatM &operator -= (double);                       // minus equal
    FloatM &operator -= (const FloatS &);               // minus equal
    FloatM &operator -= (const FloatM &);               // minus equal
    FloatM &operator *= (double);                       // times equal
    FloatM &operator *= (const FloatS &);               // times equal
    FloatM &operator *= (const FloatM &);               // times equal
    FloatM &operator /= (double);                       // divide equal
    FloatM &operator /= (const FloatS &);               // divide equal
    FloatM &operator /= (const FloatM &);               // divide equal
    // Casting operators

    operator const IntM () const;                       // get an Int back
    operator const UnsignedM () const;                  // get an Unsigned back
    // Services
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S

    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    void SetUnits(const StringS &);                     // program user units for variable
    const StringS GetUnits() const;                     // read back user units
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    double GetUnitRange() const;                        // get the fixed range back out
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    int GetPrecision() const;                           // get the precision back out
    // Conditional operators

    // returns true if value in any site is equal to same
    // site on the specified variable.
    bool AnyEqual(const FloatM &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    bool AllNotEqual(const FloatM &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    bool AnyLess(const FloatM &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    bool AnyLessOrEqual(const FloatM &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    bool AnyGreater(const FloatM &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    bool AnyGreaterOrEqual(const FloatM &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    const BoolM Equal(const FloatM &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    const BoolM NotEqual(const FloatM &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    const BoolM Less(const FloatM &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    const BoolM LessOrEqual(const FloatM &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    const BoolM Greater(const FloatM &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    const BoolM GreaterOrEqual(const FloatM &) const;


    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const FloatM &);


    FloatM & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((double)v1);
    }

    // The following methods are provided because the compiler defines
    // constant values without a decimal as an int which would normally 
    // require the user to cast the constant value. Example: (double)10. 
    // These inline methods do the cast for the user without any incurred 
    // performance.

    bool operator == (int v1) const
    {
        return operator == ((double)v1);
    }
    bool operator != (int v1) const
    {
        return operator != ((double)v1);
    }
    bool operator < (int v1) const
    {
        return operator < ((double)v1);
    }
    bool operator <= (int v1) const
    {
        return operator <= ((double)v1);
    }
    bool operator > (int v1) const
    {
        return operator > ((double)v1);
    }
    bool operator >= (int v1) const
    {
        return operator >= ((double)v1);
    }

    const FloatM operator + (int v1) const
    {
        return operator + ((double)v1);
    }
    const FloatM operator - (int v1) const
    {
        return operator - ((double)v1);
    }
    const FloatM operator * (int v1) const
    {
        return operator * ((double)v1);
    }
    const FloatM operator / (int v1) const
    {
        return operator / ((double)v1);
    }

    FloatM &operator = (int v1)
    {
        return operator = ((double)v1);
    }
    FloatM &operator += (int v1)
    {
        return operator += ((double)v1);
    }
    FloatM &operator -= (int v1)
    {
        return operator -= ((double)v1);
    }
    FloatM &operator *= (int v1)
    {
        return operator *= ((double)v1);
    }
    FloatM &operator /= (int v1)
    {
        return operator /= ((double)v1);
    }
    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_SCALAR_M;
protected:
    explicit FloatM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// ***************************************************************************** 
// RWFloatS1DIter class - Read / Write data iterator class for FloatS1D class.

class FloatS1D;                                         // forward reference


class RWFloatS1DIter : public RWIterBase<double>
{
public:
    RWFloatS1DIter() : RWIterBase<double>() {}
    RWFloatS1DIter(const RWFloatS1DIter & ot) : RWIterBase<double>(ot) {}
    // Assignment operators
    SV_ITER_INHERIT_ASSIGN(RWFloatS1DIter, RWIterBase<double>);
    RWFloatS1DIter &operator = (FloatS1D &);            // iterator for read / write
};

// ***************************************************************************** 
// RFloatS1DIter class - Read only data iterator class for FloatS1D class.

class RFloatS1DIter : public RIterBase<double>
{
public:
    RFloatS1DIter() : RIterBase<double>() {}
    RFloatS1DIter(const RFloatS1DIter & ot) : RIterBase<double>(ot) {}
    RFloatS1DIter(const RWFloatS1DIter & ot) : RIterBase<double>(ot) {}
    // Assignment operators
    SV_ITER_INHERIT_ASSIGN(RFloatS1DIter, RIterBase<double>);
    RFloatS1DIter &operator = (const FloatS1D &);       // iterator for read
};

// ***************************************************************************** 
// FloatS1D class

class FloatS1D : public BasicVar
{
public:
    // Administration
    explicit FloatS1D(int size = 0);                    // default and initialization constructor, size only
    explicit FloatS1D(int size, double val);            // initialization constructor, size and default
    explicit FloatS1D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    FloatS1D(const FloatS1D &);                         // copy constructor
    explicit FloatS1D(const StringS &);                 // Expr constructor
    template<size_t DIM>
    FloatS1D(const double (&arr)[DIM]);                 // Static C array constructor
    ~FloatS1D();                                        // destructor

    // Special operators
    double &operator [] (int);                          // read or write a location
    double operator [] (int) const;               // read a location
    // Unary operators
    FloatS1D &operator ++ ();                           // pre increment
    FloatS1D &operator -- ();                           // pre decrement
    const FloatS1D operator - () const;                 // unary negate
    const FloatS1D operator + () const;                 // unary plus
    // Arithmetic operators
    const FloatS1D operator + (double) const;           // addition
    const FloatS1D operator + (const FloatS1D &) const; // addition
    const FloatS1D operator - (double) const;           // subtraction
    const FloatS1D operator - (const FloatS1D &) const; // subtraction
    const FloatS1D operator * (double) const;           // multiplication
    const FloatS1D operator * (const FloatS1D &) const; // multiplication
    const FloatS1D operator / (double) const;           // division
    const FloatS1D operator / (const FloatS1D &) const; // division
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (double) const;                    // logical equal
    bool operator == (const FloatS1D &) const;          // logical equal
    bool operator != (double) const;                    // logical not equal
    bool operator != (const FloatS1D &) const;          // logical not equal
    bool operator < (double) const;                     // logical less than
    bool operator < (const FloatS1D &) const;           // logical less than
    bool operator <= (double) const;                    // logical less than or equal
    bool operator <= (const FloatS1D &) const;          // logical less than or equal
    bool operator > (double) const;                     // logical greater than
    bool operator > (const FloatS1D &) const;           // logical greater than
    bool operator >= (double) const;                    // logical greater than or equal
    bool operator >= (const FloatS1D &) const;          // logical greater than or equal
    // Assignment operators
    FloatS1D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    FloatS1D &operator = (double);                      // equal
    FloatS1D &operator = (const FloatS1D &);            // equal
    FloatS1D &operator = (const StringS &);
    template<size_t DIM>
    FloatS1D &operator = (const double (&arr)[DIM]);    // Static C array constructor
    FloatS1D &operator += (double);                     // plus equal
    FloatS1D &operator += (const FloatS1D &);           // plus equal
    FloatS1D &operator -= (double);                     // minus equal
    FloatS1D &operator -= (const FloatS1D &);           // minus equal
    FloatS1D &operator *= (double);                     // times equal
    FloatS1D &operator *= (const FloatS1D &);           // times equal
    FloatS1D &operator /= (double);                     // divide equal
    FloatS1D &operator /= (const FloatS1D &);           // divide equal
    // Casting operators
    operator const IntS1D () const;                     // get an Int array back
    operator const UnsignedS1D () const;                // get an Unsigned array back
    // Services
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    void SetUnits(const StringS &);                     // program user units for variable
    const StringS GetUnits() const;                     // read back user units
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    double GetUnitRange() const;                        // get the fixed range back out
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    FloatS1D Slice(int start, int end) const;     // readable version
    FloatS1DRef Slice(int start, int end);                 // read - write version
    // get the size of the array
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWFloatS1DIter Begin();                       // read / write version
    const RFloatS1DIter Begin() const;                  // read only version
    // Get an instance of a reverse iterator for this array
    const RWFloatS1DIter RBegin();                      // read / write version
    const RFloatS1DIter RBegin() const;                 // read only version
    // returns true if value is equal in any element.
    bool AnyEqual(double) const;
    bool AnyEqual(const FloatS1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(double) const;
    bool AllNotEqual(const FloatS1D &) const;
    // returns true if value is less in any element.
    bool AnyLess(double) const;
    bool AnyLess(const FloatS1D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(double) const;
    bool AnyLessOrEqual(const FloatS1D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(double) const;
    bool AnyGreater(const FloatS1D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(double) const;
    bool AnyGreaterOrEqual(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for equal per index
    const BoolS1D Equal(double) const;
    const BoolS1D Equal(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for not equal per index
    const BoolS1D NotEqual(double) const;
    const BoolS1D NotEqual(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for less than per index
    const BoolS1D Less(double) const;
    const BoolS1D Less(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for less than or equal per index
    const BoolS1D LessOrEqual(double) const;
    const BoolS1D LessOrEqual(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for greater than per index
    const BoolS1D Greater(double) const;
    const BoolS1D Greater(const FloatS1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal per index
    const BoolS1D GreaterOrEqual(double) const;
    const BoolS1D GreaterOrEqual(const FloatS1D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    void GetPointers(double *& start, double *& end);
    void GetPointers(const double *& start, const double *& end) const;

    FloatS1D & operator = (const UTL_VOID_VALUE_TYPE & v1)
    {
        return operator=((double)v1);
    }

    // The following methods are provided because the compiler defines
    // constant values without a decimal as an int which would normally 
    // require the user to cast the constant value. Example: (double)10. 
    // These inline methods do the cast for the user without any incurred 
    // performance.
    bool operator == (int v1) const
    {
        return operator == ((double)v1);
    }
    bool operator != (int v1) const
    {
        return operator != ((double)v1);
    }
    bool operator < (int v1) const
    {
        return operator < ((double)v1);
    }
    bool operator <= (int v1) const
    {
        return operator <= ((double)v1);
    }
    bool operator > (int v1) const
    {
        return operator > ((double)v1);
    }
    bool operator >= (int v1) const
    {
        return operator >= ((double)v1);
    }
    const FloatS1D operator + (int v1) const
    {
        return operator + ((double)v1);
    }
    const FloatS1D operator - (int v1) const
    {
        return operator - ((double)v1);
    }
    const FloatS1D operator * (int v1) const
    {
        return operator * ((double)v1);
    }
    const FloatS1D operator / (int v1) const
    {
        return operator / ((double)v1);
    }
    FloatS1D &operator = (int v1)
    {
        return operator = ((double)v1);
    }
    FloatS1D &operator += (int v1)
    {
        return operator += ((double)v1);
    }
    FloatS1D &operator -= (int v1)
    {
        return operator -= ((double)v1);
    }
    FloatS1D &operator *= (int v1)
    {
        return operator *= ((double)v1);
    }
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

// ***************************************************************************** 
// FloatM1D class


class FloatM1D : public BasicVar
{
public:
    // Administration
    explicit FloatM1D(int size = 0);                    // default and initialization constructor, size only
    explicit FloatM1D(int size, double val);            // initialization constructor, size and default
    explicit FloatM1D(int size, const FloatM &);        // initialization constructor, size and default
    explicit FloatM1D(const StringS &);                 // Expr constructor
    FloatM1D(const FloatS1D &);                         // initialization constructor from S1D
    explicit FloatM1D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    FloatM1D(const FloatM1D &);                         // copy constructor
    template<size_t DIM>
    FloatM1D(const double (&arr)[DIM]);                 // Static C array constructor
    ~FloatM1D();                                        // destructor
    // Special operators
    const FloatM operator [] (int) const;               // read a location
    FloatS1DRef operator [] (SITE);                       // access to data on specified site
    const FloatS1D operator [] (SITE) const;            // safe access version for reading
    // Unary operators
    FloatM1D &operator ++ ();                           // pre increment
    FloatM1D &operator -- ();                           // pre decrement
    const FloatM1D operator - () const;                 // unary negate
    const FloatM1D operator + () const;                 // unary plus
    // Arithmetic operators
    const FloatM1D operator + (double) const;           // addition
    const FloatM1D operator + (const FloatM &) const;   // addition
    const FloatM1D operator + (const FloatS1D &) const; // addition
    const FloatM1D operator + (const FloatM1D &) const; // addition
    const FloatM1D operator - (double) const;           // subtraction
    const FloatM1D operator - (const FloatM &) const;   // subtraction
    const FloatM1D operator - (const FloatS1D &) const; // subtraction
    const FloatM1D operator - (const FloatM1D &) const; // subtraction
    const FloatM1D operator * (double) const;           // multiplication
    const FloatM1D operator * (const FloatM &) const;   // multiplication
    const FloatM1D operator * (const FloatS1D &) const; // multiplication
    const FloatM1D operator * (const FloatM1D &) const; // multiplication
    const FloatM1D operator / (double) const;           // division
    const FloatM1D operator / (const FloatM &) const;   // division
    const FloatM1D operator / (const FloatS1D &) const; // division
    const FloatM1D operator / (const FloatM1D &) const; // division
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (double) const;                    // logical equal
    bool operator == (const FloatM &) const;            // logical equal
    bool operator == (const FloatS1D &) const;          // logical equal
    bool operator == (const FloatM1D &) const;          // logical equal
    bool operator != (double) const;                    // logical not equal
    bool operator != (const FloatM &) const;            // logical not equal
    bool operator != (const FloatS1D &) const;          // logical not equal
    bool operator != (const FloatM1D &) const;          // logical not equal
    bool operator < (double) const;                     // logical less than
    bool operator < (const FloatM &) const;             // logical less than
    bool operator < (const FloatS1D &) const;           // logical less than
    bool operator < (const FloatM1D &) const;           // logical less than
    bool operator <= (double) const;                    // logical less than or equal
    bool operator <= (const FloatM &) const;            // logical less than or equal
    bool operator <= (const FloatS1D &) const;          // logical less than or equal
    bool operator <= (const FloatM1D &) const;          // logical less than or equal
    bool operator > (double) const;                     // logical greater than
    bool operator > (const FloatM &) const;             // logical greater than
    bool operator > (const FloatS1D &) const;           // logical greater than
    bool operator > (const FloatM1D &) const;           // logical greater than
    bool operator >= (double) const;                    // logical greater than or equal
    bool operator >= (const FloatM &) const;            // logical greater than or equal
    bool operator >= (const FloatS1D &) const;          // logical greater than or equal
    bool operator >= (const FloatM1D &) const;          // logical greater than or equal
    // Assignment operators
    FloatM1D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    FloatM1D &operator = (double);                      // equal
    FloatM1D &operator = (const FloatM &);              // equal
    FloatM1D &operator = (const FloatS1D &);            // equal
    FloatM1D &operator = (const FloatM1D &);            // equal
    FloatM1D &operator = (const StringS &);
    template<size_t DIM>
    FloatM1D &operator = (const double (&arr)[DIM]);    // Static C array constructor
    FloatM1D &operator += (double);                     // plus equal
    FloatM1D &operator += (const FloatM &);             // plus equal
    FloatM1D &operator += (const FloatS1D &);           // plus equal
    FloatM1D &operator += (const FloatM1D &);           // plus equal
    FloatM1D &operator -= (double);                     // minus equal
    FloatM1D &operator -= (const FloatM &);             // minus equal
    FloatM1D &operator -= (const FloatS1D &);           // minus equal
    FloatM1D &operator -= (const FloatM1D &);           // minus equal
    FloatM1D &operator *= (double);                     // times equal
    FloatM1D &operator *= (const FloatM &);             // times equal
    FloatM1D &operator *= (const FloatS1D &);           // times equal
    FloatM1D &operator *= (const FloatM1D &);           // times equal
    FloatM1D &operator /= (double);                     // divide equal
    FloatM1D &operator /= (const FloatM &);             // divide equal
    FloatM1D &operator /= (const FloatS1D &);           // divide equal
    FloatM1D &operator /= (const FloatM1D &);           // divide equal
    // Casting operators
    operator const IntM1D () const;                     // get an Int array back
    operator const UnsignedM1D () const;                // get an Unsigned array back
    // Services
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    void SetUnits(const StringS &);                     // program user units for variable
    const StringS GetUnits() const;                     // read back user units
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    double GetUnitRange() const;                        // get the fixed range back out
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    // readable version
    FloatM1D Slice(int start, int end) const;
    FloatM1D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    FloatM1DRef Slice(int start, int end);
    FloatM1DRef Slice(const IntM & start, const IntM & end);
    // get the size of the array
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resize or
    // initialize new cells with val on realloc.
    void Resize(int size, double val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int size, const FloatM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index, const FloatM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(double) const;
    bool AnyEqual(const FloatM &) const;
    bool AnyEqual(const FloatS1D &) const;
    bool AnyEqual(const FloatM1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(double) const;
    bool AllNotEqual(const FloatM &) const;
    bool AllNotEqual(const FloatS1D &) const;
    bool AllNotEqual(const FloatM1D &) const;
    // returns true if value is less in any element.
    bool AnyLess(double) const;
    bool AnyLess(const FloatM &) const;
    bool AnyLess(const FloatS1D &) const;
    bool AnyLess(const FloatM1D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(double) const;
    bool AnyLessOrEqual(const FloatM &) const;
    bool AnyLessOrEqual(const FloatS1D &) const;
    bool AnyLessOrEqual(const FloatM1D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(double) const;
    bool AnyGreater(const FloatM &) const;
    bool AnyGreater(const FloatS1D &) const;
    bool AnyGreater(const FloatM1D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(double) const;
    bool AnyGreaterOrEqual(const FloatM &) const;
    bool AnyGreaterOrEqual(const FloatS1D &) const;
    bool AnyGreaterOrEqual(const FloatM1D &) const;

    // returns array of bool representing the test 
    // for equal
    const BoolM1D Equal(double) const;
    const BoolM1D Equal(const FloatM &) const;
    const BoolM1D Equal(const FloatS1D &) const;
    const BoolM1D Equal(const FloatM1D &) const;
    // returns array of bool representing the test 
    // for not equal
    const BoolM1D NotEqual(double) const;
    const BoolM1D NotEqual(const FloatM &) const;
    const BoolM1D NotEqual(const FloatS1D &) const;
    const BoolM1D NotEqual(const FloatM1D &) const;
    // returns array of bool representing the test 
    // for less than
    const BoolM1D Less(double) const;
    const BoolM1D Less(const FloatM &) const;
    const BoolM1D Less(const FloatS1D &) const;
    const BoolM1D Less(const FloatM1D &) const;
    // returns array of bool representing the test 
    // for less than or equal
    const BoolM1D LessOrEqual(double) const;
    const BoolM1D LessOrEqual(const FloatM &) const;
    const BoolM1D LessOrEqual(const FloatS1D &) const;
    const BoolM1D LessOrEqual(const FloatM1D &) const;
    // returns array of bool representing the test 
    // for greater than
    const BoolM1D Greater(double) const;
    const BoolM1D Greater(const FloatM &) const;
    const BoolM1D Greater(const FloatS1D &) const;
    const BoolM1D Greater(const FloatM1D &) const;
    // returns array of bool representing the test 
    // for greater than or equal
    const BoolM1D GreaterOrEqual(double) const;
    const BoolM1D GreaterOrEqual(const FloatM &) const;
    const BoolM1D GreaterOrEqual(const FloatS1D &) const;
    const BoolM1D GreaterOrEqual(const FloatM1D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const FloatM1D &);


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
    bool operator == (int v1) const
    {
        return operator == ((double)v1);
    }
    bool operator != (int v1) const
    {
        return operator != ((double)v1);
    }
    bool operator < (int v1) const
    {
        return operator < ((double)v1);
    }
    bool operator <= (int v1) const
    {
        return operator <= ((double)v1);
    }
    bool operator > (int v1) const
    {
        return operator > ((double)v1);
    }
    bool operator >= (int v1) const
    {
        return operator >= ((double)v1);
    }
    const FloatM1D operator + (int v1) const
    {
        return operator + ((double)v1);
    }
    const FloatM1D operator - (int v1) const
    {
        return operator - ((double)v1);
    }
    const FloatM1D operator * (int v1) const
    {
        return operator * ((double)v1);
    }
    const FloatM1D operator / (int v1) const
    {
        return operator / ((double)v1);
    }
    FloatM1D &operator = (int v1)
    {
        return operator = ((double)v1);
    }
    FloatM1D &operator += (int v1)
    {
        return operator += ((double)v1);
    }
    FloatM1D &operator -= (int v1)
    {
        return operator -= ((double)v1);
    }
    FloatM1D &operator *= (int v1)
    {
        return operator *= ((double)v1);
    }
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

// ***************************************************************************** 
// RWFloatS2DIter class - Read / Write data iterator class for FloatS2D class.

class FloatS2D;                                         // forward reference


class RWFloatS2DIter
{
public:
    RWFloatS2DIter();
    RWFloatS2DIter(const RWFloatS2DIter &);
    ~RWFloatS2DIter();
    // Traversal operators
    RWFloatS2DIter &operator ++ ();
    RWFloatS2DIter &operator += (int);
    RWFloatS2DIter &operator -- ();
    RWFloatS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWFloatS2DIter &) const;
    bool operator != (const RWFloatS2DIter &) const;
    // Assignment operators
    RWFloatS2DIter &operator = (const RWFloatS2DIter &);    // copy another iterator
    RWFloatS2DIter &operator = (FloatS2D &);            // iterator for read / write
    // Dref operator
    FloatS1DRef operator * ();                            // access for read / write
    const FloatS1D &operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RFloatS2DIter class - Read only data iterator class for FloatS2D class.

class RFloatS2DIter
{
public:
    RFloatS2DIter();
    RFloatS2DIter(const RFloatS2DIter &);
    RFloatS2DIter(const RWFloatS2DIter &);
    ~RFloatS2DIter();
    // Traversal operators
    RFloatS2DIter &operator ++ ();
    RFloatS2DIter &operator += (int);
    RFloatS2DIter &operator -- ();
    RFloatS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RFloatS2DIter &) const;
    bool operator != (const RFloatS2DIter &) const;
    // Assignment operators
    RFloatS2DIter &operator = (const RFloatS2DIter &);  // copy another iterator
    RFloatS2DIter &operator = (const RWFloatS2DIter &); // copy RW iterator
    RFloatS2DIter &operator = (const FloatS2D &);       // iterator for read / write
    // Dref operator
    const FloatS1D &operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// FloatS2D class

class FloatS2D : public BasicVar
{
public:
    // Administration
    explicit FloatS2D(int dim2 = 0, int dim1 = 0);      // default and initialization constructor, size only
    explicit FloatS2D(int dim2, int dim1, double val);  // initialization constructor, size and default
    explicit FloatS2D(const StringS &);                 // Expr constructor
    explicit FloatS2D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    FloatS2D(const FloatS2D &);                         // copy constructor
    template<size_t DIM1,size_t DIM2>
    FloatS2D(const double (&arr)[DIM1][DIM2]);          // Static C array constructor
    ~FloatS2D();                                        // destructor
    // Special operators
    FloatS1DRef operator [] (int);                         // read or write a location
    const FloatS1D operator [] (int) const;             // read a location
    // Unary operators
    FloatS2D &operator ++ ();                           // pre increment
    FloatS2D &operator -- ();                           // pre decrement
    const FloatS2D operator - () const;                 // unary negate
    const FloatS2D operator + () const;                 // unary plus
    // Arithmetic operators
    const FloatS2D operator + (double) const;           // addition
    const FloatS2D operator + (const FloatS2D &) const; // addition
    const FloatS2D operator - (double) const;           // subtraction
    const FloatS2D operator - (const FloatS2D &) const; // subtraction
    const FloatS2D operator * (double) const;           // multiplication
    const FloatS2D operator * (const FloatS2D &) const; // multiplication
    const FloatS2D operator / (double) const;           // division
    const FloatS2D operator / (const FloatS2D &) const; // division
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (double) const;                    // logical equal
    bool operator == (const FloatS2D &) const;          // logical equal
    bool operator != (double) const;                    // logical not equal
    bool operator != (const FloatS2D &) const;          // logical not equal
    bool operator < (double) const;                     // logical less than
    bool operator < (const FloatS2D &) const;           // logical less than
    bool operator <= (double) const;                    // logical less than or equal
    bool operator <= (const FloatS2D &) const;          // logical less than or equal
    bool operator > (double) const;                     // logical greater than
    bool operator > (const FloatS2D &) const;           // logical greater than
    bool operator >= (double) const;                    // logical greater than or equal
    bool operator >= (const FloatS2D &) const;          // logical greater than or equal
    // Assignment operators
    FloatS2D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    FloatS2D &operator = (double);                      // equal
    FloatS2D &operator = (const FloatS2D &);            // equal
    FloatS2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    FloatS2D &operator = (const double (&arr)[DIM1][DIM2]); // Static C array constructor
    FloatS2D &operator += (double);                     // plus equal
    FloatS2D &operator += (const FloatS2D &);           // plus equal
    FloatS2D &operator -= (double);                     // minus equal
    FloatS2D &operator -= (const FloatS2D &);           // minus equal
    FloatS2D &operator *= (double);                     // times equal
    FloatS2D &operator *= (const FloatS2D &);           // times equal
    FloatS2D &operator /= (double);                     // divide equal
    FloatS2D &operator /= (const FloatS2D &);           // divide equal
    // Casting operators
    operator const IntS2D () const;                     // get a Int array back
    operator const UnsignedS2D () const;                // get an Unsigned array back
    // Services
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    void SetUnits(const StringS &);                     // program user units for variable
    const StringS GetUnits() const;                     // read back user units
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    double GetUnitRange() const;                        // get the fixed range back out
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    FloatS2D Slice(int start, int end) const;     // readable version
    FloatS2DRef Slice(int start, int end);                 // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWFloatS2DIter Begin();                       // read / write version
    const RFloatS2DIter Begin() const;                  // read only version
    // Get an instance of a reverse iterator for this array
    const RWFloatS2DIter RBegin();                      // read / write version
    const RFloatS2DIter RBegin() const;                 // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(double) const;
    bool AnyEqual(const FloatS2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(double) const;
    bool AllNotEqual(const FloatS2D &) const;
    // returns true if value is less in any element.
    bool AnyLess(double) const;
    bool AnyLess(const FloatS2D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(double) const;
    bool AnyLessOrEqual(const FloatS2D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(double) const;
    bool AnyGreater(const FloatS2D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(double) const;
    bool AnyGreaterOrEqual(const FloatS2D &) const;
    // returns array of bool representing the test 
    // for equal per index
    const BoolS2D Equal(double) const;
    const BoolS2D Equal(const FloatS2D &) const;
    // returns array of double representing the test 
    // for not equal per index
    const BoolS2D NotEqual(double) const;
    const BoolS2D NotEqual(const FloatS2D &) const;
    // returns array of double representing the test 
    // for less than per index
    const BoolS2D Less(double) const;
    const BoolS2D Less(const FloatS2D &) const;
    // returns array of double representing the test 
    // for less than or equal per index
    const BoolS2D LessOrEqual(double) const;
    const BoolS2D LessOrEqual(const FloatS2D &) const;
    // returns array of double representing the test 
    // for greater than per index
    const BoolS2D Greater(double) const;
    const BoolS2D Greater(const FloatS2D &) const;
    // returns array of double representing the test 
    // for greater than or equal per index
    const BoolS2D GreaterOrEqual(double) const;
    const BoolS2D GreaterOrEqual(const FloatS2D &) const;

    // Gets pointers to the data. Start points to index 0, end
    // points to the location immediately after the last element
    void GetPointers(double *& start, double *& end);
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

// ***************************************************************************** 
// FloatM2D class


class FloatM2D : public BasicVar
{
public:
    // Administration
    explicit FloatM2D(int dim2 = 0, int dim1 = 0);      // default and initialization constructor, size only
    explicit FloatM2D(int dim2, int dim1, double val);  // initialization constructor, size and default
    explicit FloatM2D(int dim2, int dim1, const FloatM &);    // initialization constructor, size and default
    FloatM2D(const FloatS2D &);                         // initialization constructor from S2D
    explicit FloatM2D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    FloatM2D(const FloatM2D &);                         // copy constructor
    FloatM2D(const FloatM1D &);                         // construct from M1D
    explicit FloatM2D(const StringS &);                 // Expr constructor
    template<size_t DIM1,size_t DIM2>
    FloatM2D(const double (&arr)[DIM1][DIM2]);          // Static C array constructor
    ~FloatM2D();                                        // destructor

    // Special operators
//    FloatM1D &operator [] (int);            // read/write a location
    const FloatM1D operator [] (int) const;             // read a location
    FloatS2DRef operator [] (SITE);                       // access to data on specified site
    const FloatS2D operator [] (SITE) const;            // safe access version for reading

    // Unary operators
    FloatM2D &operator ++ ();                           // pre increment
    FloatM2D &operator -- ();                           // pre decrement
    const FloatM2D operator - () const;                 // unary negate
    const FloatM2D operator + () const;                 // unary plus
    // Arithmetic operators
    const FloatM2D operator + (double) const;           // addition
    const FloatM2D operator + (const FloatM &) const;   // addition
    const FloatM2D operator + (const FloatS2D &) const; // addition
    const FloatM2D operator + (const FloatM2D &) const; // addition
    const FloatM2D operator - (double) const;           // subtraction
    const FloatM2D operator - (const FloatM &) const;   // subtraction
    const FloatM2D operator - (const FloatS2D &) const; // subtraction
    const FloatM2D operator - (const FloatM2D &) const; // subtraction
    const FloatM2D operator * (double) const;           // multiplication
    const FloatM2D operator * (const FloatM &) const;   // multiplication
    const FloatM2D operator * (const FloatS2D &) const; // multiplication
    const FloatM2D operator * (const FloatM2D &) const; // multiplication
    const FloatM2D operator / (double) const;           // division
    const FloatM2D operator / (const FloatM &) const;   // division
    const FloatM2D operator / (const FloatS2D &) const; // division
    const FloatM2D operator / (const FloatM2D &) const; // division
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (double) const;                    // logical equal
    bool operator == (const FloatM &) const;            // logical equal
    bool operator == (const FloatS2D &) const;          // logical equal
    bool operator == (const FloatM2D &) const;          // logical equal
    bool operator != (double) const;                    // logical not equal
    bool operator != (const FloatM &) const;            // logical not equal
    bool operator != (const FloatS2D &) const;          // logical not equal
    bool operator != (const FloatM2D &) const;          // logical not equal
    bool operator < (double) const;                     // logical less than
    bool operator < (const FloatM &) const;             // logical less than
    bool operator < (const FloatS2D &) const;           // logical less than
    bool operator < (const FloatM2D &) const;           // logical less than
    bool operator <= (double) const;                    // logical less than or equal
    bool operator <= (const FloatM &) const;            // logical less than or equal
    bool operator <= (const FloatS2D &) const;          // logical less than or equal
    bool operator <= (const FloatM2D &) const;          // logical less than or equal
    bool operator > (double) const;                     // logical greater than
    bool operator > (const FloatM &) const;             // logical greater than
    bool operator > (const FloatS2D &) const;           // logical greater than
    bool operator > (const FloatM2D &) const;           // logical greater than
    bool operator >= (double) const;                    // logical greater than or equal
    bool operator >= (const FloatM &) const;            // logical greater than or equal
    bool operator >= (const FloatS2D &) const;          // logical greater than or equal
    bool operator >= (const FloatM2D &) const;          // logical greater than or equal
    // Assignment operators
    FloatM2D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    FloatM2D &operator = (double);                      // equal
    FloatM2D &operator = (const FloatM &);              // equal
    FloatM2D &operator = (const FloatS2D &);            // equal
    FloatM2D &operator = (const FloatM2D &);            // equal
    FloatM2D &operator = (const FloatM1D &);            // equal
    FloatM2D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2>
    FloatM2D &operator = (const double (&arr)[DIM1][DIM2]); // Static C array constructor
    FloatM2D &operator += (double);                     // plus equal
    FloatM2D &operator += (const FloatM &);             // plus equal
    FloatM2D &operator += (const FloatS2D &);           // plus equal
    FloatM2D &operator += (const FloatM2D &);           // plus equal
    FloatM2D &operator -= (double);                     // minus equal
    FloatM2D &operator -= (const FloatM &);             // minus equal
    FloatM2D &operator -= (const FloatS2D &);           // minus equal
    FloatM2D &operator -= (const FloatM2D &);           // minus equal
    FloatM2D &operator *= (double);                     // times equal
    FloatM2D &operator *= (const FloatM &);             // times equal
    FloatM2D &operator *= (const FloatS2D &);           // times equal
    FloatM2D &operator *= (const FloatM2D &);           // times equal
    FloatM2D &operator /= (double);                     // divide equal
    FloatM2D &operator /= (const FloatM &);             // divide equal
    FloatM2D &operator /= (const FloatS2D &);           // divide equal
    FloatM2D &operator /= (const FloatM2D &);           // divide equal
    // Casting operators
    operator const IntM2D () const;                     // get a Int back
    operator const UnsignedM2D () const;                // get an Unsigned back
    // Services
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    void SetUnits(const StringS &);                     // program user units for variable
    const StringS GetUnits() const;                     // read back user units
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    double GetUnitRange() const;                        // get the fixed range back out
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    // readable version
    FloatM2D Slice(int start, int end) const;
    FloatM2D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    FloatM2DRef Slice(int start, int end);
    FloatM2DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, double val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const FloatM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index2, const FloatM1D &val);
    void SetValue(int index2, int index1, const FloatM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(double) const;
    bool AnyEqual(const FloatM &) const;
    bool AnyEqual(const FloatS2D &) const;
    bool AnyEqual(const FloatM2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(double) const;
    bool AllNotEqual(const FloatM &) const;
    bool AllNotEqual(const FloatS2D &) const;
    bool AllNotEqual(const FloatM2D &) const;
    // returns true if value is less in any element.
    bool AnyLess(double) const;
    bool AnyLess(const FloatM &) const;
    bool AnyLess(const FloatS2D &) const;
    bool AnyLess(const FloatM2D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(double) const;
    bool AnyLessOrEqual(const FloatM &) const;
    bool AnyLessOrEqual(const FloatS2D &) const;
    bool AnyLessOrEqual(const FloatM2D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(double) const;
    bool AnyGreater(const FloatM &) const;
    bool AnyGreater(const FloatS2D &) const;
    bool AnyGreater(const FloatM2D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(double) const;
    bool AnyGreaterOrEqual(const FloatM &) const;
    bool AnyGreaterOrEqual(const FloatS2D &) const;
    bool AnyGreaterOrEqual(const FloatM2D &) const;

    // returns array of double representing the test 
    // for equal
    const BoolM2D Equal(double) const;
    const BoolM2D Equal(const FloatM &) const;
    const BoolM2D Equal(const FloatS2D &) const;
    const BoolM2D Equal(const FloatM2D &) const;
    // returns array of double representing the test 
    // for not equal
    const BoolM2D NotEqual(double) const;
    const BoolM2D NotEqual(const FloatM &) const;
    const BoolM2D NotEqual(const FloatS2D &) const;
    const BoolM2D NotEqual(const FloatM2D &) const;
    // returns array of double representing the test 
    // for less than
    const BoolM2D Less(double) const;
    const BoolM2D Less(const FloatM &) const;
    const BoolM2D Less(const FloatS2D &) const;
    const BoolM2D Less(const FloatM2D &) const;
    // returns array of double representing the test 
    // for less than or equal
    const BoolM2D LessOrEqual(double) const;
    const BoolM2D LessOrEqual(const FloatM &) const;
    const BoolM2D LessOrEqual(const FloatS2D &) const;
    const BoolM2D LessOrEqual(const FloatM2D &) const;
    // returns array of double representing the test 
    // for greater than
    const BoolM2D Greater(double) const;
    const BoolM2D Greater(const FloatM &) const;
    const BoolM2D Greater(const FloatS2D &) const;
    const BoolM2D Greater(const FloatM2D &) const;
    // returns array of double representing the test 
    // for greater than or equal
    const BoolM2D GreaterOrEqual(double) const;
    const BoolM2D GreaterOrEqual(const FloatM &) const;
    const BoolM2D GreaterOrEqual(const FloatS2D &) const;
    const BoolM2D GreaterOrEqual(const FloatM2D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const FloatM2D &);

    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
protected:
    explicit FloatM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, const double *);
};

// ***************************************************************************** 
// RWFloatS3DIter class - Read / Write data iterator class for FloatS3D class.

class FloatS3D;                                         // forward reference


class RWFloatS3DIter
{
public:
    RWFloatS3DIter();
    RWFloatS3DIter(const RWFloatS3DIter &);
    ~RWFloatS3DIter();
    // Traversal operators
    RWFloatS3DIter &operator ++ ();
    RWFloatS3DIter &operator += (int);
    RWFloatS3DIter &operator -- ();
    RWFloatS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWFloatS3DIter &) const;
    bool operator != (const RWFloatS3DIter &) const;
    // Assignment operators
    RWFloatS3DIter &operator = (const RWFloatS3DIter &);    // copy another iterator
    RWFloatS3DIter &operator = (FloatS3D &);            // iterator for read / write
    // Dref operator
    FloatS2DRef operator * ();                            // access for read / write
    const FloatS2D &operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RFloatS3DIter class - Read only data iterator class for FloatS3D class.

class RFloatS3DIter
{
public:
    RFloatS3DIter();
    RFloatS3DIter(const RFloatS3DIter &);
    RFloatS3DIter(const RWFloatS3DIter &);
    ~RFloatS3DIter();
    // Traversal operators
    RFloatS3DIter &operator ++ ();
    RFloatS3DIter &operator += (int);
    RFloatS3DIter &operator -- ();
    RFloatS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RFloatS3DIter &) const;
    bool operator != (const RFloatS3DIter &) const;
    // Assignment operators
    RFloatS3DIter &operator = (const RFloatS3DIter &);  // copy another iterator
    RFloatS3DIter &operator = (const RWFloatS3DIter &); // copy RW iterator
    RFloatS3DIter &operator = (const FloatS3D &);       // iterator for read / write
    // Dref operator
    const FloatS2D &operator * () const;                // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// FloatS3D class

class FloatS3D : public BasicVar
{
public:
    // Administration
    explicit FloatS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);      // default and initialization constructor, size only
    explicit FloatS3D(int dim3, int dim2, int dim1, double val);  // initialization constructor, size and default
    explicit FloatS3D(const StringS &);                 // Expr constructor
    explicit FloatS3D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    FloatS3D(const FloatS3D &);                         // copy constructor
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    FloatS3D(const double (&arr)[DIM1][DIM2][DIM3]);          // Static C array constructor
    ~FloatS3D();                                        // destructor
    // Special operators
    FloatS2DRef operator [] (int);                         // read or write a location
    const FloatS2D operator [] (int) const;             // read a location
    // Unary operators
    FloatS3D &operator ++ ();                           // pre increment
    FloatS3D &operator -- ();                           // pre decrement
    const FloatS3D operator - () const;                 // unary negate
    const FloatS3D operator + () const;                 // unary plus
    // Arithmetic operators
    const FloatS3D operator + (double) const;           // addition
    const FloatS3D operator + (const FloatS3D &) const; // addition
    const FloatS3D operator - (double) const;           // subtraction
    const FloatS3D operator - (const FloatS3D &) const; // subtraction
    const FloatS3D operator * (double) const;           // multiplication
    const FloatS3D operator * (const FloatS3D &) const; // multiplication
    const FloatS3D operator / (double) const;           // division
    const FloatS3D operator / (const FloatS3D &) const; // division
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (double) const;                    // logical equal
    bool operator == (const FloatS3D &) const;          // logical equal
    bool operator != (double) const;                    // logical not equal
    bool operator != (const FloatS3D &) const;          // logical not equal
    bool operator < (double) const;                     // logical less than
    bool operator < (const FloatS3D &) const;           // logical less than
    bool operator <= (double) const;                    // logical less than or equal
    bool operator <= (const FloatS3D &) const;          // logical less than or equal
    bool operator > (double) const;                     // logical greater than
    bool operator > (const FloatS3D &) const;           // logical greater than
    bool operator >= (double) const;                    // logical greater than or equal
    bool operator >= (const FloatS3D &) const;          // logical greater than or equal
    // Assignment operators
    FloatS3D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    FloatS3D &operator = (double);                      // equal
    FloatS3D &operator = (const FloatS3D &);            // equal
    FloatS3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    FloatS3D &operator = (const double (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    FloatS3D &operator += (double);                     // plus equal
    FloatS3D &operator += (const FloatS3D &);           // plus equal
    FloatS3D &operator -= (double);                     // minus equal
    FloatS3D &operator -= (const FloatS3D &);           // minus equal
    FloatS3D &operator *= (double);                     // times equal
    FloatS3D &operator *= (const FloatS3D &);           // times equal
    FloatS3D &operator /= (double);                     // divide equal
    FloatS3D &operator /= (const FloatS3D &);           // divide equal
    // Casting operators
    operator const IntS3D () const;                     // get a Int array back
    operator const UnsignedS3D () const;                // get an Unsigned array back
    // Services
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    void SetUnits(const StringS &);                     // program user units for variable
    const StringS GetUnits() const;                     // read back user units
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    double GetUnitRange() const;                        // get the fixed range back out
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    FloatS3D Slice(int start, int end) const;     // readable version
    FloatS3DRef Slice(int start, int end);                 // read - write version
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWFloatS3DIter Begin();                       // read / write version
    const RFloatS3DIter Begin() const;                  // read only version
    // Get an instance of a reverse iterator for this array
    const RWFloatS3DIter RBegin();                      // read / write version
    const RFloatS3DIter RBegin() const;                 // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(double) const;
    bool AnyEqual(const FloatS3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(double) const;
    bool AllNotEqual(const FloatS3D &) const;
    // returns true if value is less in any element.
    bool AnyLess(double) const;
    bool AnyLess(const FloatS3D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(double) const;
    bool AnyLessOrEqual(const FloatS3D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(double) const;
    bool AnyGreater(const FloatS3D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(double) const;
    bool AnyGreaterOrEqual(const FloatS3D &) const;
    // returns array of bool representing the test 
    // for equal per index
    const BoolS3D Equal(double) const;
    const BoolS3D Equal(const FloatS3D &) const;
    // returns array of double representing the test 
    // for not equal per index
    const BoolS3D NotEqual(double) const;
    const BoolS3D NotEqual(const FloatS3D &) const;
    // returns array of double representing the test 
    // for less than per index
    const BoolS3D Less(double) const;
    const BoolS3D Less(const FloatS3D &) const;
    // returns array of double representing the test 
    // for less than or equal per index
    const BoolS3D LessOrEqual(double) const;
    const BoolS3D LessOrEqual(const FloatS3D &) const;
    // returns array of double representing the test 
    // for greater than per index
    const BoolS3D Greater(double) const;
    const BoolS3D Greater(const FloatS3D &) const;
    // returns array of double representing the test 
    // for greater than or equal per index
    const BoolS3D GreaterOrEqual(double) const;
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

// ***************************************************************************** 
// FloatM3D class


class FloatM3D : public BasicVar
{
public:
    // Administration
    explicit FloatM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);      // default and initialization constructor, size only
    explicit FloatM3D(int dim3, int dim2, int dim1, double val);  // initialization constructor, size and default
    explicit FloatM3D(int dim3, int dim2, int dim1, const FloatM &);    // initialization constructor, size and default
    FloatM3D(const FloatS3D &);                         // initialization constructor from S3D
    explicit FloatM3D(const MagicVar &);                         // initialize with UTL_VOID, etc.
    FloatM3D(const FloatM3D &);                         // copy constructor
    FloatM3D(const FloatM2D &);                         // construct from M2D
    explicit FloatM3D(const StringS &);                 // Expr constructor
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    FloatM3D(const double (&arr)[DIM1][DIM2][DIM3]);          // Static C array constructor
    ~FloatM3D();                                        // destructor

    // Special operators
//    FloatM2D &operator [] (int);            // read/write a location
    const FloatM2D operator [] (int) const;             // read a location
    FloatS3DRef operator [] (SITE);                       // access to data on specified site
    const FloatS3D operator [] (SITE) const;            // safe access version for reading

    // Unary operators
    FloatM3D &operator ++ ();                           // pre increment
    FloatM3D &operator -- ();                           // pre decrement
    const FloatM3D operator - () const;                 // unary negate
    const FloatM3D operator + () const;                 // unary plus
    // Arithmetic operators
    const FloatM3D operator + (double) const;           // addition
    const FloatM3D operator + (const FloatM &) const;   // addition
    const FloatM3D operator + (const FloatS3D &) const; // addition
    const FloatM3D operator + (const FloatM3D &) const; // addition
    const FloatM3D operator - (double) const;           // subtraction
    const FloatM3D operator - (const FloatM &) const;   // subtraction
    const FloatM3D operator - (const FloatS3D &) const; // subtraction
    const FloatM3D operator - (const FloatM3D &) const; // subtraction
    const FloatM3D operator * (double) const;           // multiplication
    const FloatM3D operator * (const FloatM &) const;   // multiplication
    const FloatM3D operator * (const FloatS3D &) const; // multiplication
    const FloatM3D operator * (const FloatM3D &) const; // multiplication
    const FloatM3D operator / (double) const;           // division
    const FloatM3D operator / (const FloatM &) const;   // division
    const FloatM3D operator / (const FloatS3D &) const; // division
    const FloatM3D operator / (const FloatM3D &) const; // division
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (double) const;                    // logical equal
    bool operator == (const FloatM &) const;            // logical equal
    bool operator == (const FloatS3D &) const;          // logical equal
    bool operator == (const FloatM3D &) const;          // logical equal
    bool operator != (double) const;                    // logical not equal
    bool operator != (const FloatM &) const;            // logical not equal
    bool operator != (const FloatS3D &) const;          // logical not equal
    bool operator != (const FloatM3D &) const;          // logical not equal
    bool operator < (double) const;                     // logical less than
    bool operator < (const FloatM &) const;             // logical less than
    bool operator < (const FloatS3D &) const;           // logical less than
    bool operator < (const FloatM3D &) const;           // logical less than
    bool operator <= (double) const;                    // logical less than or equal
    bool operator <= (const FloatM &) const;            // logical less than or equal
    bool operator <= (const FloatS3D &) const;          // logical less than or equal
    bool operator <= (const FloatM3D &) const;          // logical less than or equal
    bool operator > (double) const;                     // logical greater than
    bool operator > (const FloatM &) const;             // logical greater than
    bool operator > (const FloatS3D &) const;           // logical greater than
    bool operator > (const FloatM3D &) const;           // logical greater than
    bool operator >= (double) const;                    // logical greater than or equal
    bool operator >= (const FloatM &) const;            // logical greater than or equal
    bool operator >= (const FloatS3D &) const;          // logical greater than or equal
    bool operator >= (const FloatM3D &) const;          // logical greater than or equal
    // Assignment operators
    FloatM3D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    FloatM3D &operator = (double);                      // equal
    FloatM3D &operator = (const FloatM &);              // equal
    FloatM3D &operator = (const FloatS3D &);            // equal
    FloatM3D &operator = (const FloatM3D &);            // equal
    FloatM3D &operator = (const FloatM2D &);            // equal
    FloatM3D &operator = (const StringS &);
    template<size_t DIM1,size_t DIM2,size_t DIM3>
    FloatM3D &operator = (const double (&arr)[DIM1][DIM2][DIM3]); // Static C array constructor
    FloatM3D &operator += (double);                     // plus equal
    FloatM3D &operator += (const FloatM &);             // plus equal
    FloatM3D &operator += (const FloatS3D &);           // plus equal
    FloatM3D &operator += (const FloatM3D &);           // plus equal
    FloatM3D &operator -= (double);                     // minus equal
    FloatM3D &operator -= (const FloatM &);             // minus equal
    FloatM3D &operator -= (const FloatS3D &);           // minus equal
    FloatM3D &operator -= (const FloatM3D &);           // minus equal
    FloatM3D &operator *= (double);                     // times equal
    FloatM3D &operator *= (const FloatM &);             // times equal
    FloatM3D &operator *= (const FloatS3D &);           // times equal
    FloatM3D &operator *= (const FloatM3D &);           // times equal
    FloatM3D &operator /= (double);                     // divide equal
    FloatM3D &operator /= (const FloatM &);             // divide equal
    FloatM3D &operator /= (const FloatS3D &);           // divide equal
    FloatM3D &operator /= (const FloatM3D &);           // divide equal
    // Casting operators
    operator const IntM3D () const;                     // get a Int back
    operator const UnsignedM3D () const;                // get an Unsigned back
    // Services
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    void SetUnits(const StringS &);                     // program user units for variable
    const StringS GetUnits() const;                     // read back user units
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    double GetUnitRange() const;                        // get the fixed range back out
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    int GetPrecision() const;                           // get the precision back out
    // get a slice of the major dimension
    // readable version
    FloatM3D Slice(int start, int end) const;
    FloatM3D Slice(const IntM & start, const IntM & end) const;
    // read - write version
    FloatM3DRef Slice(int start, int end);
    FloatM3DRef Slice(const IntM & start, const IntM & end);
    // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, double val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const FloatM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize a specific dimension, 1 or 2. This is an 
    // incrementalservice and will fault if called on an 
    // unitialized array.
    void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize and initialize new cells with val on realloc.
    void ResizeDimension(int dim, int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // write all sites at specified index
    void SetValue(int index3, const FloatM2D &val);
    void SetValue(int index3, int index2, const FloatM1D &val);
    void SetValue(int index3, int index2, int index1, const FloatM &val);
    // returns true if value is equal in any element.
    bool AnyEqual(double) const;
    bool AnyEqual(const FloatM &) const;
    bool AnyEqual(const FloatS3D &) const;
    bool AnyEqual(const FloatM3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(double) const;
    bool AllNotEqual(const FloatM &) const;
    bool AllNotEqual(const FloatS3D &) const;
    bool AllNotEqual(const FloatM3D &) const;
    // returns true if value is less in any element.
    bool AnyLess(double) const;
    bool AnyLess(const FloatM &) const;
    bool AnyLess(const FloatS3D &) const;
    bool AnyLess(const FloatM3D &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(double) const;
    bool AnyLessOrEqual(const FloatM &) const;
    bool AnyLessOrEqual(const FloatS3D &) const;
    bool AnyLessOrEqual(const FloatM3D &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(double) const;
    bool AnyGreater(const FloatM &) const;
    bool AnyGreater(const FloatS3D &) const;
    bool AnyGreater(const FloatM3D &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(double) const;
    bool AnyGreaterOrEqual(const FloatM &) const;
    bool AnyGreaterOrEqual(const FloatS3D &) const;
    bool AnyGreaterOrEqual(const FloatM3D &) const;

    // returns array of double representing the test 
    // for equal
    const BoolM3D Equal(double) const;
    const BoolM3D Equal(const FloatM &) const;
    const BoolM3D Equal(const FloatS3D &) const;
    const BoolM3D Equal(const FloatM3D &) const;
    // returns array of double representing the test 
    // for not equal
    const BoolM3D NotEqual(double) const;
    const BoolM3D NotEqual(const FloatM &) const;
    const BoolM3D NotEqual(const FloatS3D &) const;
    const BoolM3D NotEqual(const FloatM3D &) const;
    // returns array of double representing the test 
    // for less than
    const BoolM3D Less(double) const;
    const BoolM3D Less(const FloatM &) const;
    const BoolM3D Less(const FloatS3D &) const;
    const BoolM3D Less(const FloatM3D &) const;
    // returns array of double representing the test 
    // for less than or equal
    const BoolM3D LessOrEqual(double) const;
    const BoolM3D LessOrEqual(const FloatM &) const;
    const BoolM3D LessOrEqual(const FloatS3D &) const;
    const BoolM3D LessOrEqual(const FloatM3D &) const;
    // returns array of double representing the test 
    // for greater than
    const BoolM3D Greater(double) const;
    const BoolM3D Greater(const FloatM &) const;
    const BoolM3D Greater(const FloatS3D &) const;
    const BoolM3D Greater(const FloatM3D &) const;
    // returns array of double representing the test 
    // for greater than or equal
    const BoolM3D GreaterOrEqual(double) const;
    const BoolM3D GreaterOrEqual(const FloatM &) const;
    const BoolM3D GreaterOrEqual(const FloatS3D &) const;
    const BoolM3D GreaterOrEqual(const FloatM3D &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const FloatM3D &);

    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
protected:
    explicit FloatM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    void CResize(size_t, size_t, size_t, const double *);
};

// ***************************************************************************** 
// FloatSLIter class - iterator class for FloatSL class

class FloatSL;                                          // forward reference


class FloatSLIter
{
public:
    FloatSLIter();
    FloatSLIter(const FloatSLIter &);
    ~FloatSLIter();
    // Traversal operators
    FloatSLIter &operator ++ ();
    FloatSLIter &operator += (int);
    FloatSLIter &operator -- ();
    FloatSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const FloatSLIter &) const;
    bool operator != (const FloatSLIter &) const;
    // Assignment operators
    FloatSLIter &operator = (const FloatSLIter &);      // copy another iterator
    FloatSLIter &operator = (FloatSL &);                // iterator for read / write
    FloatSLIter &operator = (const FloatSL &);          // iterator for read only
    // Dref operator
    double &operator * ();                              // access for read / write
    double operator * () const;                         // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// FloatSL class

class FloatSL : public BasicVar
{
public:
    // Administration
    explicit FloatSL(int size = 0);                     // default and initialization constructor, size only
    explicit FloatSL(int size, double val);             // initialization constructor, size and default
    explicit FloatSL(const MagicVar &);                          // initialize with UTL_VOID, etc.
    FloatSL(const FloatSL &);                           // copy constructor
    explicit FloatSL(const StringS &);                  // Expr constructor
    ~FloatSL();                                         // destructor
    // Special operators
    double &operator [] (int index);                    // read write access
    double operator [] (int index) const;               // read only
    // List operators
    const FloatSL operator + (double) const;            // add number to end of copied list
    const FloatSL operator + (const FloatSL &) const;   // add specified list to end copied of list
    const FloatSL operator - (double) const;            // remove number from list
    const FloatSL operator - (const FloatSL &) const;   // remove specified list from list
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (double) const;                    // logical equal
    bool operator == (const FloatSL &) const;           // logical equal
    bool operator != (double) const;                    // logical not equal
    bool operator != (const FloatSL &) const;           // logical not equal
    bool operator < (double) const;                     // logical less than
    bool operator < (const FloatSL &) const;            // logical less than
    bool operator <= (double) const;                    // logical less than or equal
    bool operator <= (const FloatSL &) const;           // logical less than or equal
    bool operator > (double) const;                     // logical greater than
    bool operator > (const FloatSL &) const;            // logical greater than
    bool operator >= (double) const;                    // logical greater than or equal
    bool operator >= (const FloatSL &) const;           // logical greater than or equal
    // Assignment operators
    FloatSL &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    FloatSL &operator = (double);                       // all elements equal
    FloatSL &operator = (const FloatSL &);              // equal
    FloatSL &operator = (const StringS &);              // Expr equal
    FloatSL &operator += (double);                      // add number to end of list
    FloatSL &operator += (const FloatSL &);             // add specified list to end of list
    FloatSL &operator -= (double);                      // remove number from list
    FloatSL &operator -= (const FloatSL &);             // remove specified list from list
    // Casting operators
    operator const IntSL () const;                      // get an Int list back
    operator const UnsignedSL () const;                 // get an Unsigned list back
    // Services
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    void SetUnits(const StringS &);                     // program user units for variable
    const StringS GetUnits() const;                     // read back user units
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    double GetUnitRange() const;                        // get the fixed range back out
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    int GetPrecision() const;                           // get the precision back out
    // returns true if list is empty
    bool Empty() const;
    // get the number of elements in list
    int GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    const IntS Find(const FloatS &val, int position = 0) const;
    // reverse find, search from end toward beginning.
    const IntS RFind(const FloatS &val, int position = -1) const;
    // count the number of instances found
    const IntS Count(const FloatS &val) const;
    // push a number or list to the front of the list
    void PushFront(double);
    void PushFront(const FloatSL &);
    // pop a number from the front of the list
    const FloatS PopFront();
    // access the first element in list
    const FloatS Front() const;
    // push a number or list to the end of the list
    void PushBack(double);
    void PushBack(const FloatSL &);
    // pop a number from the end of the list
    const FloatS PopBack();
    // access the last element in list
    const FloatS Back() const;
    // sort the list in ascending or decending order 
    // and optionally remove redundant elements
    void AscendingSort(bool remove_redundants = false);
    void DescendingSort(bool remove_redundants = false);
    // erase all the elements in the list
    void Erase();
    // resize the list, optionally initialize new elements
    void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
    void Resize(int size, double val, SV_CONTENT content = SV_CONTENT_LOSE);
    // Get an instance of an iterator for this array
    const FloatSLIter Begin();                          // read / write version
    const FloatSLIter Begin() const;                    // read only version
    // Get an instance of a reverse iterator for this array
    const FloatSLIter RBegin();                         // read / write version
    const FloatSLIter RBegin() const;                   // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(double) const;
    bool AnyEqual(const FloatSL &) const;
    // returns true if value is not contained within the elements.
    bool AllNotEqual(double) const;
    bool AllNotEqual(const FloatSL &) const;
    // returns true if value is less in any element.
    bool AnyLess(double) const;
    bool AnyLess(const FloatSL &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(double) const;
    bool AnyLessOrEqual(const FloatSL &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(double) const;
    bool AnyGreater(const FloatSL &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(double) const;
    bool AnyGreaterOrEqual(const FloatSL &) const;

    friend class FloatSLIter;
    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_LIST_S;
protected:
    explicit FloatSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// FloatML class


class FloatML : public BasicVar
{
public:
    // Administration
    explicit FloatML(int size = 0);                     // default and initialization constructor, size only
    explicit FloatML(int size, double val);             // initialization constructor, size and default
    explicit FloatML(int size, const FloatM &);         // initialization constructor, size and default
    FloatML(const FloatSL &);                           // initialization constructor
    explicit FloatML(const MagicVar &);                          // initialize with UTL_VOID, etc.
    FloatML(const FloatML &);                           // copy constructor
    FloatML(const StringS &);                           // Expr constructor
    ~FloatML();                                         // destructor

    // Special operators
    FloatSLRef operator [] (SITE);                        // access to data on specified site
    const FloatSL operator [] (SITE) const;             // safe access version for reading
    const FloatM operator [] (int) const;               // multisite data read, can't be used to write
    // List operators
    const FloatML operator + (double) const;            // add number to end of list on each site
    const FloatML operator + (const FloatM &) const;    // add number to end of list on each site
    const FloatML operator + (const FloatSL &) const;   // add specified list to end of list on each site
    const FloatML operator + (const FloatML &) const;   // add per site lists to end
    const FloatML operator - (double) const;            // remove number from list on each site
    const FloatML operator - (const FloatM &) const;    // remove number from list on each site
    const FloatML operator - (const FloatSL &) const;   // remove specified list from list on each site
    const FloatML operator - (const FloatML &) const;   // remove per site lists from list
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (double) const;                    // all sites equal to specified value
    bool operator == (const FloatSL &) const;           // all sites equal to specified list
    bool operator == (const FloatML &) const;           // each site equal to specified list
    bool operator != (double) const;                    // all sites equal to specified value
    bool operator != (const FloatSL &) const;           // all sites equal to specified list
    bool operator != (const FloatML &) const;           // each site equal to specified list
    bool operator < (double) const;                     // all sites equal to specified value
    bool operator < (const FloatSL &) const;            // all sites equal to specified list
    bool operator < (const FloatML &) const;            // each site equal to specified list
    bool operator <= (double) const;                    // all sites equal to specified value
    bool operator <= (const FloatSL &) const;           // all sites equal to specified list
    bool operator <= (const FloatML &) const;           // each site equal to specified list
    bool operator > (double) const;                     // all sites equal to specified value
    bool operator > (const FloatSL &) const;            // all sites equal to specified list
    bool operator > (const FloatML &) const;            // each site equal to specified list
    bool operator >= (double) const;                    // all sites equal to specified value
    bool operator >= (const FloatSL &) const;           // all sites equal to specified list
    bool operator >= (const FloatML &) const;           // each site equal to specified list
    // Assignment operators
    FloatML &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    FloatML &operator = (double);                       // equal
    FloatML &operator = (const FloatM &);               // equal
    FloatML &operator = (const FloatSL &);              // equal
    FloatML &operator = (const FloatML &);              // equal
    FloatML &operator = (const StringS &);              // Expr equal
    FloatML &operator += (double);                      // plus equal
    FloatML &operator += (const FloatM &);              // plus equal
    FloatML &operator += (const FloatSL &);             // plus equal
    FloatML &operator += (const FloatML &);             // plus equal
    FloatML &operator -= (double);                      // minus equal
    FloatML &operator -= (const FloatM &);              // minus equal
    FloatML &operator -= (const FloatSL &);             // minus equal
    FloatML &operator -= (const FloatML &);             // minus equal
    // Casting operators
    operator const IntML () const;                      // get a Int list back
    operator const UnsignedML () const;                 // get an Unsigned list back
    // Services
    double GetScalarValue() const;                      // return single value if configured as a SV_SCALAR_S
    void SetUnitsIfUndefined(const StringS &);          // program units if not already defined
    void SetUnits(const StringS &);                     // program user units for variable
    const StringS GetUnits() const;                     // read back user units
    void SetUnitRange(double range);                    // program fixed range for units, 0.0 for auto range (default)
    double GetUnitRange() const;                        // get the fixed range back out
    void SetPrecision(int precision);                   // set the overall precision value, -1 for default
    int GetPrecision() const;                           // get the precision back out
    // returns true if list is empty
    const BoolM Empty() const;
    // get the number of elements in list
    const IntM GetSize(int dim = 0) const;
    // find location of a number in the list starting
    // at a specified offset. Will return -1 when number
    // is not found.
    const IntM Find(const FloatM &val) const;
    const IntM Find(const FloatM &val, const IntM &position) const;
    // reverse find, search from end toward beginning.
    const IntM RFind(const FloatM &val) const;
    const IntM RFind(const FloatM &val, const IntM &position) const;
    // count the number of instances found
    const IntM Count(const FloatM &val) const;

    // push a number or list to the front of the list
    void PushFront(double);
    void PushFront(const FloatM &);
    void PushFront(const FloatSL &);
    void PushFront(const FloatML &);
    // pop a number from the front of the list
    const FloatM PopFront();
    // access the first element in list
    const FloatM Front() const;
    // push a number or list to the end of the list
    void PushBack(double);
    void PushBack(const FloatM &);
    void PushBack(const FloatSL &);
    void PushBack(const FloatML &);
    // pop a number from the end of the list
    const FloatM PopBack();
    // access the last element in list
    const FloatM Back() const;
    // sort the list in ascending or decending order 
    // and optionally remove redundant elements
    void AscendingSort(bool remove_redundants = false);
    void DescendingSort(bool remove_redundants = false);
    // erase all the elements in the list
    void Erase();
    // resize the list, optionally initialize new elements
    void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
    void Resize(int size, double val, SV_CONTENT content = SV_CONTENT_LOSE);
    void Resize(int size, const FloatM &, SV_CONTENT content = SV_CONTENT_LOSE);

    // returns true if value is equal in any element.
    bool AnyEqual(double) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(double) const;
    // returns true if value is less in any element.
    bool AnyLess(double) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(double) const;
    // returns true if value is greater in any element.
    bool AnyGreater(double) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(double) const;

    // returns true if value is equal in any element.
    bool AnyEqual(const FloatSL &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const FloatSL &) const;
    // returns true if value is less in any element.
    bool AnyLess(const FloatSL &) const;
    // returns true if value is less or equal in any element.
    bool AnyLessOrEqual(const FloatSL &) const;
    // returns true if value is greater in any element.
    bool AnyGreater(const FloatSL &) const;
    // returns true if value is greater or equal in any element.
    bool AnyGreaterOrEqual(const FloatSL &) const;

    // returns true if value in any site is equal to same
    // site on the specified variable.
    bool AnyEqual(const FloatML &) const;
    // returns true if value in any site is not equal to 
    // same site on the specified variable.
    bool AllNotEqual(const FloatML &) const;
    // returns true if value in any site is less than same
    // site on the specified variable.
    bool AnyLess(const FloatML &) const;
    // returns true if value in any site is less than or
    // equal to same site on the specified variable.
    bool AnyLessOrEqual(const FloatML &) const;
    // returns true if value in any site is greater than 
    // same site on the specified variable.
    bool AnyGreater(const FloatML &) const;
    // returns true if value in any site is greater than or
    // equal to same site on the specified variable.
    bool AnyGreaterOrEqual(const FloatML &) const;

    // returns multisite bool representing the test
    // for equal on each site.
    const BoolM Equal(const FloatSL &) const;
    const BoolM Equal(const FloatML &) const;
    // returns multisite bool representing the test
    // for not equal on each site.
    const BoolM NotEqual(const FloatSL &) const;
    const BoolM NotEqual(const FloatML &) const;
    // returns multisite bool representing the test
    // for less than on each site.
    const BoolM Less(const FloatSL &) const;
    const BoolM Less(const FloatML &) const;
    // returns multisite bool representing the test
    // for less than or equal on each site.
    const BoolM LessOrEqual(const FloatSL &) const;
    const BoolM LessOrEqual(const FloatML &) const;
    // returns multisite bool representing the test
    // for greater than on each site.
    const BoolM Greater(const FloatSL &) const;
    const BoolM Greater(const FloatML &) const;
    // returns multisite bool representing the test
    // for greater than or equal on each site.
    const BoolM GreaterOrEqual(const FloatSL &) const;
    const BoolM GreaterOrEqual(const FloatML &) const;
    // assigns all loaded site values of the specified
    // variable to this variable. Normal operation is
    // on active sites.
    void LoadedSitesAssign(const FloatML &);

    typedef double type;
    static const SV_TYPE  TYPE = SV_FLOAT;
    static const SV_CONFIG CFG = SV_LIST_M;
protected:
    explicit FloatML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfFloatSIter class - Read / Write data iterator class for ArrayOfFloatS class.

class ArrayOfFloatS;                                    // forward reference


class RWArrayOfFloatSIter
{
public:
    RWArrayOfFloatSIter();
    RWArrayOfFloatSIter(const RWArrayOfFloatSIter &);
    ~RWArrayOfFloatSIter();
    // Traversal operators
    RWArrayOfFloatSIter &operator ++ ();
    RWArrayOfFloatSIter &operator += (int);
    RWArrayOfFloatSIter &operator -- ();
    RWArrayOfFloatSIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfFloatSIter &) const;
    bool operator != (const RWArrayOfFloatSIter &) const;
    // Assignment operators
    RWArrayOfFloatSIter &operator = (const RWArrayOfFloatSIter &);    // copy another iterator
    RWArrayOfFloatSIter &operator = (ArrayOfFloatS &);  // iterator for read / write
    // Dref operator
    FloatS &operator * ();                              // access for read / write
    const FloatS operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfFloatSIter class - Read only data iterator class for ArrayOfFloatS class.

class RArrayOfFloatSIter
{
public:
    RArrayOfFloatSIter();
    RArrayOfFloatSIter(const RArrayOfFloatSIter &);
    RArrayOfFloatSIter(const RWArrayOfFloatSIter &);
    ~RArrayOfFloatSIter();
    // Traversal operators
    RArrayOfFloatSIter &operator ++ ();
    RArrayOfFloatSIter &operator += (int);
    RArrayOfFloatSIter &operator -- ();
    RArrayOfFloatSIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfFloatSIter &) const;
    bool operator != (const RArrayOfFloatSIter &) const;
    // Assignment operators
    RArrayOfFloatSIter &operator = (const RArrayOfFloatSIter &);    // copy another iterator
    RArrayOfFloatSIter &operator = (const RWArrayOfFloatSIter &);    // copy RW iterator
    RArrayOfFloatSIter &operator = (const ArrayOfFloatS &);    // iterator for read / write
    // Dref operator
    const FloatS operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfFloatS class

class ArrayOfFloatS : public BasicVar
{
public:
    // Administration
    explicit ArrayOfFloatS(int size = 0);               // default and initialization constructor, size only
    explicit ArrayOfFloatS(int size, const FloatS &val);    // initialization constructor, size and default
    explicit ArrayOfFloatS(const MagicVar &);                    // initialize with UTL_VOID, etc.
    explicit ArrayOfFloatS(ArrayOfFloatS &);            // non const copy constructor
    ArrayOfFloatS(const ArrayOfFloatS &);               // copy constructor
    ~ArrayOfFloatS();                                   // destructor
    // Special operators
    FloatS &operator [] (int);                          // read or write a location
    const FloatS operator [] (int) const;               // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const FloatS &) const;            // logical equal
    bool operator == (const ArrayOfFloatS &) const;     // logical equal
    bool operator != (const FloatS &) const;            // logical not equal
    bool operator != (const ArrayOfFloatS &) const;     // logical not equal
    // Assignment operators
    ArrayOfFloatS &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    ArrayOfFloatS &operator = (const FloatS &);         // equal
    ArrayOfFloatS &operator = (const ArrayOfFloatS &);  // equal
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
    const ArrayOfFloatS Slice(int start, int end) const;    // readable version
    ArrayOfFloatS Slice(int start, int end);            // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const FloatS &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfFloatSIter Begin();                  // read / write version
    const RArrayOfFloatSIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfFloatSIter RBegin();                 // read / write version
    const RArrayOfFloatSIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const FloatS &) const;
    bool AnyEqual(const ArrayOfFloatS &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const FloatS &) const;
    bool AllNotEqual(const ArrayOfFloatS &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const FloatS &) const;
    const BoolS1D Equal(const ArrayOfFloatS &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const FloatS &) const;
    const BoolS1D NotEqual(const ArrayOfFloatS &) const;

    friend class RWArrayOfFloatSIter;
    friend class RArrayOfFloatSIter;
protected:
    explicit ArrayOfFloatS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfFloatMIter class - Read / Write data iterator class for ArrayOfFloatM class.

class ArrayOfFloatM;                                    // forward reference


class RWArrayOfFloatMIter
{
public:
    RWArrayOfFloatMIter();
    RWArrayOfFloatMIter(const RWArrayOfFloatMIter &);
    ~RWArrayOfFloatMIter();
    // Traversal operators
    RWArrayOfFloatMIter &operator ++ ();
    RWArrayOfFloatMIter &operator += (int);
    RWArrayOfFloatMIter &operator -- ();
    RWArrayOfFloatMIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfFloatMIter &) const;
    bool operator != (const RWArrayOfFloatMIter &) const;
    // Assignment operators
    RWArrayOfFloatMIter &operator = (const RWArrayOfFloatMIter &);    // copy another iterator
    RWArrayOfFloatMIter &operator = (ArrayOfFloatM &);  // iterator for read / write
    // Dref operator
    FloatM &operator * ();                              // access for read / write
    const FloatM operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfFloatMIter class - Read only data iterator class for ArrayOfFloatM class.

class RArrayOfFloatMIter
{
public:
    RArrayOfFloatMIter();
    RArrayOfFloatMIter(const RArrayOfFloatMIter &);
    RArrayOfFloatMIter(const RWArrayOfFloatMIter &);
    ~RArrayOfFloatMIter();
    // Traversal operators
    RArrayOfFloatMIter &operator ++ ();
    RArrayOfFloatMIter &operator += (int);
    RArrayOfFloatMIter &operator -- ();
    RArrayOfFloatMIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfFloatMIter &) const;
    bool operator != (const RArrayOfFloatMIter &) const;
    // Assignment operators
    RArrayOfFloatMIter &operator = (const RArrayOfFloatMIter &);    // copy another iterator
    RArrayOfFloatMIter &operator = (const RWArrayOfFloatMIter &);    // copy RW iterator
    RArrayOfFloatMIter &operator = (const ArrayOfFloatM &);    // iterator for read / write
    // Dref operator
    const FloatM operator * () const;                   // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfFloatM class

class ArrayOfFloatM : public BasicVar
{
public:
    // Administration
    explicit ArrayOfFloatM(int size = 0);               // default and initialization constructor, size only
    explicit ArrayOfFloatM(int size, const FloatM &val);    // initialization constructor, size and default
    explicit ArrayOfFloatM(const MagicVar &);                    // initialize with UTL_VOID, etc.
    explicit ArrayOfFloatM(ArrayOfFloatM &);            // non const copy constructor
    ArrayOfFloatM(const ArrayOfFloatM &);               // copy constructor
    ~ArrayOfFloatM();                                   // destructor
    // Special operators
    FloatM &operator [] (int);                          // read or write a location
    const FloatM operator [] (int) const;               // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const FloatM &) const;            // logical equal
    bool operator == (const ArrayOfFloatM &) const;     // logical equal
    bool operator != (const FloatM &) const;            // logical not equal
    bool operator != (const ArrayOfFloatM &) const;     // logical not equal
    // Assignment operators
    ArrayOfFloatM &operator = (const MagicVar &);       // assign to UTL_VOID, etc.
    ArrayOfFloatM &operator = (const FloatM &);         // equal
    ArrayOfFloatM &operator = (const ArrayOfFloatM &);  // equal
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
    const ArrayOfFloatM Slice(int start, int end) const;    // readable version
    ArrayOfFloatM Slice(int start, int end);            // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const FloatM &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfFloatMIter Begin();                  // read / write version
    const RArrayOfFloatMIter Begin() const;             // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfFloatMIter RBegin();                 // read / write version
    const RArrayOfFloatMIter RBegin() const;            // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const FloatM &) const;
    bool AnyEqual(const ArrayOfFloatM &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const FloatM &) const;
    bool AllNotEqual(const ArrayOfFloatM &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const FloatM &) const;
    const BoolS1D Equal(const ArrayOfFloatM &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const FloatM &) const;
    const BoolS1D NotEqual(const ArrayOfFloatM &) const;

    friend class RWArrayOfFloatMIter;
    friend class RArrayOfFloatMIter;
protected:
    explicit ArrayOfFloatM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfFloatS1DIter class - Read / Write data iterator class for ArrayOfFloatS1D class.

class ArrayOfFloatS1D;                                  // forward reference


class RWArrayOfFloatS1DIter
{
public:
    RWArrayOfFloatS1DIter();
    RWArrayOfFloatS1DIter(const RWArrayOfFloatS1DIter &);
    ~RWArrayOfFloatS1DIter();
    // Traversal operators
    RWArrayOfFloatS1DIter &operator ++ ();
    RWArrayOfFloatS1DIter &operator += (int);
    RWArrayOfFloatS1DIter &operator -- ();
    RWArrayOfFloatS1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfFloatS1DIter &) const;
    bool operator != (const RWArrayOfFloatS1DIter &) const;
    // Assignment operators
    RWArrayOfFloatS1DIter &operator = (const RWArrayOfFloatS1DIter &);    // copy another iterator
    RWArrayOfFloatS1DIter &operator = (ArrayOfFloatS1D &);    // iterator for read / write
    // Dref operator
    FloatS1D &operator * ();                            // access for read / write
    const FloatS1D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfFloatS1DIter class - Read only data iterator class for ArrayOfFloatS1D class.

class RArrayOfFloatS1DIter
{
public:
    RArrayOfFloatS1DIter();
    RArrayOfFloatS1DIter(const RArrayOfFloatS1DIter &);
    RArrayOfFloatS1DIter(const RWArrayOfFloatS1DIter &);
    ~RArrayOfFloatS1DIter();
    // Traversal operators
    RArrayOfFloatS1DIter &operator ++ ();
    RArrayOfFloatS1DIter &operator += (int);
    RArrayOfFloatS1DIter &operator -- ();
    RArrayOfFloatS1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfFloatS1DIter &) const;
    bool operator != (const RArrayOfFloatS1DIter &) const;
    // Assignment operators
    RArrayOfFloatS1DIter &operator = (const RArrayOfFloatS1DIter &);    // copy another iterator
    RArrayOfFloatS1DIter &operator = (const RWArrayOfFloatS1DIter &);    // copy RW iterator
    RArrayOfFloatS1DIter &operator = (const ArrayOfFloatS1D &);    // iterator for read / write
    // Dref operator
    const FloatS1D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfFloatS1D class

class ArrayOfFloatS1D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfFloatS1D(int size = 0);             // default and initialization constructor, size only
    explicit ArrayOfFloatS1D(int size, const FloatS1D &val);    // initialization constructor, size and default
    explicit ArrayOfFloatS1D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    explicit ArrayOfFloatS1D(ArrayOfFloatS1D &);        // non const copy constructor
    ArrayOfFloatS1D(const ArrayOfFloatS1D &);           // copy constructor
    ~ArrayOfFloatS1D();                                 // destructor
    // Special operators
    FloatS1D &operator [] (int);                        // read or write a location
    const FloatS1D operator [] (int) const;             // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const FloatS1D &) const;          // logical equal
    bool operator == (const ArrayOfFloatS1D &) const;   // logical equal
    bool operator != (const FloatS1D &) const;          // logical not equal
    bool operator != (const ArrayOfFloatS1D &) const;   // logical not equal
    // Assignment operators
    ArrayOfFloatS1D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    ArrayOfFloatS1D &operator = (const FloatS1D &);     // equal
    ArrayOfFloatS1D &operator = (const ArrayOfFloatS1D &);    // equal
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
    const ArrayOfFloatS1D Slice(int start, int end) const;    // readable version
    ArrayOfFloatS1D Slice(int start, int end);          // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const FloatS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfFloatS1DIter Begin();                // read / write version
    const RArrayOfFloatS1DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfFloatS1DIter RBegin();               // read / write version
    const RArrayOfFloatS1DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const FloatS1D &) const;
    bool AnyEqual(const ArrayOfFloatS1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const FloatS1D &) const;
    bool AllNotEqual(const ArrayOfFloatS1D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const FloatS1D &) const;
    const BoolS1D Equal(const ArrayOfFloatS1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const FloatS1D &) const;
    const BoolS1D NotEqual(const ArrayOfFloatS1D &) const;

    friend class RWArrayOfFloatS1DIter;
    friend class RArrayOfFloatS1DIter;
protected:
    explicit ArrayOfFloatS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfFloatM1DIter class - Read / Write data iterator class for ArrayOfFloatM1D class.

class ArrayOfFloatM1D;                                  // forward reference


class RWArrayOfFloatM1DIter
{
public:
    RWArrayOfFloatM1DIter();
    RWArrayOfFloatM1DIter(const RWArrayOfFloatM1DIter &);
    ~RWArrayOfFloatM1DIter();
    // Traversal operators
    RWArrayOfFloatM1DIter &operator ++ ();
    RWArrayOfFloatM1DIter &operator += (int);
    RWArrayOfFloatM1DIter &operator -- ();
    RWArrayOfFloatM1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfFloatM1DIter &) const;
    bool operator != (const RWArrayOfFloatM1DIter &) const;
    // Assignment operators
    RWArrayOfFloatM1DIter &operator = (const RWArrayOfFloatM1DIter &);    // copy another iterator
    RWArrayOfFloatM1DIter &operator = (ArrayOfFloatM1D &);    // iterator for read / write
    // Dref operator
    FloatM1D &operator * ();                            // access for read / write
    const FloatM1D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfFloatM1DIter class - Read only data iterator class for ArrayOfFloatM1D class.

class RArrayOfFloatM1DIter
{
public:
    RArrayOfFloatM1DIter();
    RArrayOfFloatM1DIter(const RArrayOfFloatM1DIter &);
    RArrayOfFloatM1DIter(const RWArrayOfFloatM1DIter &);
    ~RArrayOfFloatM1DIter();
    // Traversal operators
    RArrayOfFloatM1DIter &operator ++ ();
    RArrayOfFloatM1DIter &operator += (int);
    RArrayOfFloatM1DIter &operator -- ();
    RArrayOfFloatM1DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfFloatM1DIter &) const;
    bool operator != (const RArrayOfFloatM1DIter &) const;
    // Assignment operators
    RArrayOfFloatM1DIter &operator = (const RArrayOfFloatM1DIter &);    // copy another iterator
    RArrayOfFloatM1DIter &operator = (const RWArrayOfFloatM1DIter &);    // copy RW iterator
    RArrayOfFloatM1DIter &operator = (const ArrayOfFloatM1D &);    // iterator for read / write
    // Dref operator
    const FloatM1D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfFloatM1D class

class ArrayOfFloatM1D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfFloatM1D(int size = 0);             // default and initialization constructor, size only
    explicit ArrayOfFloatM1D(int size, const FloatM1D &val);    // initialization constructor, size and default
    explicit ArrayOfFloatM1D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    explicit ArrayOfFloatM1D(ArrayOfFloatM1D &);        // non const copy constructor
    ArrayOfFloatM1D(const ArrayOfFloatM1D &);           // copy constructor
    ~ArrayOfFloatM1D();                                 // destructor
    // Special operators
    FloatM1D &operator [] (int);                        // read or write a location
    const FloatM1D operator [] (int) const;             // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const FloatM1D &) const;          // logical equal
    bool operator == (const ArrayOfFloatM1D &) const;   // logical equal
    bool operator != (const FloatM1D &) const;          // logical not equal
    bool operator != (const ArrayOfFloatM1D &) const;   // logical not equal
    // Assignment operators
    ArrayOfFloatM1D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    ArrayOfFloatM1D &operator = (const FloatM1D &);     // equal
    ArrayOfFloatM1D &operator = (const ArrayOfFloatM1D &);    // equal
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
    const ArrayOfFloatM1D Slice(int start, int end) const;    // readable version
    ArrayOfFloatM1D Slice(int start, int end);          // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const FloatM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfFloatM1DIter Begin();                // read / write version
    const RArrayOfFloatM1DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfFloatM1DIter RBegin();               // read / write version
    const RArrayOfFloatM1DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const FloatM1D &) const;
    bool AnyEqual(const ArrayOfFloatM1D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const FloatM1D &) const;
    bool AllNotEqual(const ArrayOfFloatM1D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const FloatM1D &) const;
    const BoolS1D Equal(const ArrayOfFloatM1D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const FloatM1D &) const;
    const BoolS1D NotEqual(const ArrayOfFloatM1D &) const;

    friend class RWArrayOfFloatM1DIter;
    friend class RArrayOfFloatM1DIter;
protected:
    explicit ArrayOfFloatM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfFloatSLIter class - Read / Write data iterator class for ArrayOfFloatSL class.

class ArrayOfFloatSL;                                   // forward reference


class RWArrayOfFloatSLIter
{
public:
    RWArrayOfFloatSLIter();
    RWArrayOfFloatSLIter(const RWArrayOfFloatSLIter &);
    ~RWArrayOfFloatSLIter();
    // Traversal operators
    RWArrayOfFloatSLIter &operator ++ ();
    RWArrayOfFloatSLIter &operator += (int);
    RWArrayOfFloatSLIter &operator -- ();
    RWArrayOfFloatSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfFloatSLIter &) const;
    bool operator != (const RWArrayOfFloatSLIter &) const;
    // Assignment operators
    RWArrayOfFloatSLIter &operator = (const RWArrayOfFloatSLIter &);    // copy another iterator
    RWArrayOfFloatSLIter &operator = (ArrayOfFloatSL &);    // iterator for read / write
    // Dref operator
    FloatSL &operator * ();                             // access for read / write
    const FloatSL operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfFloatSLIter class - Read only data iterator class for ArrayOfFloatSL class.

class RArrayOfFloatSLIter
{
public:
    RArrayOfFloatSLIter();
    RArrayOfFloatSLIter(const RArrayOfFloatSLIter &);
    RArrayOfFloatSLIter(const RWArrayOfFloatSLIter &);
    ~RArrayOfFloatSLIter();
    // Traversal operators
    RArrayOfFloatSLIter &operator ++ ();
    RArrayOfFloatSLIter &operator += (int);
    RArrayOfFloatSLIter &operator -- ();
    RArrayOfFloatSLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfFloatSLIter &) const;
    bool operator != (const RArrayOfFloatSLIter &) const;
    // Assignment operators
    RArrayOfFloatSLIter &operator = (const RArrayOfFloatSLIter &);    // copy another iterator
    RArrayOfFloatSLIter &operator = (const RWArrayOfFloatSLIter &);    // copy RW iterator
    RArrayOfFloatSLIter &operator = (const ArrayOfFloatSL &);    // iterator for read / write
    // Dref operator
    const FloatSL operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfFloatSL class

class ArrayOfFloatSL : public BasicVar
{
public:
    // Administration
    explicit ArrayOfFloatSL(int size = 0);              // default and initialization constructor, size only
    explicit ArrayOfFloatSL(int size, const FloatSL &val);    // initialization constructor, size and default
    explicit ArrayOfFloatSL(const MagicVar &);                   // initialize with UTL_VOID, etc.
    explicit ArrayOfFloatSL(ArrayOfFloatSL &);          // non const copy constructor
    ArrayOfFloatSL(const ArrayOfFloatSL &);             // copy constructor
    ~ArrayOfFloatSL();                                  // destructor
    // Special operators
    FloatSL &operator [] (int);                         // read or write a location
    const FloatSL operator [] (int) const;              // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const FloatSL &) const;           // logical equal
    bool operator == (const ArrayOfFloatSL &) const;    // logical equal
    bool operator != (const FloatSL &) const;           // logical not equal
    bool operator != (const ArrayOfFloatSL &) const;    // logical not equal
    // Assignment operators
    ArrayOfFloatSL &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    ArrayOfFloatSL &operator = (const FloatSL &);       // equal
    ArrayOfFloatSL &operator = (const ArrayOfFloatSL &);    // equal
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
    const ArrayOfFloatSL Slice(int start, int end) const;    // readable version
    ArrayOfFloatSL Slice(int start, int end);           // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const FloatSL &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfFloatSLIter Begin();                 // read / write version
    const RArrayOfFloatSLIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfFloatSLIter RBegin();                // read / write version
    const RArrayOfFloatSLIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const FloatSL &) const;
    bool AnyEqual(const ArrayOfFloatSL &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const FloatSL &) const;
    bool AllNotEqual(const ArrayOfFloatSL &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const FloatSL &) const;
    const BoolS1D Equal(const ArrayOfFloatSL &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const FloatSL &) const;
    const BoolS1D NotEqual(const ArrayOfFloatSL &) const;

    friend class RWArrayOfFloatSLIter;
    friend class RArrayOfFloatSLIter;
protected:
    explicit ArrayOfFloatSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfFloatMLIter class - Read / Write data iterator class for ArrayOfFloatML class.

class ArrayOfFloatML;                                   // forward reference


class RWArrayOfFloatMLIter
{
public:
    RWArrayOfFloatMLIter();
    RWArrayOfFloatMLIter(const RWArrayOfFloatMLIter &);
    ~RWArrayOfFloatMLIter();
    // Traversal operators
    RWArrayOfFloatMLIter &operator ++ ();
    RWArrayOfFloatMLIter &operator += (int);
    RWArrayOfFloatMLIter &operator -- ();
    RWArrayOfFloatMLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfFloatMLIter &) const;
    bool operator != (const RWArrayOfFloatMLIter &) const;
    // Assignment operators
    RWArrayOfFloatMLIter &operator = (const RWArrayOfFloatMLIter &);    // copy another iterator
    RWArrayOfFloatMLIter &operator = (ArrayOfFloatML &);    // iterator for read / write
    // Dref operator
    FloatML &operator * ();                             // access for read / write
    const FloatML operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfFloatMLIter class - Read only data iterator class for ArrayOfFloatML class.

class RArrayOfFloatMLIter
{
public:
    RArrayOfFloatMLIter();
    RArrayOfFloatMLIter(const RArrayOfFloatMLIter &);
    RArrayOfFloatMLIter(const RWArrayOfFloatMLIter &);
    ~RArrayOfFloatMLIter();
    // Traversal operators
    RArrayOfFloatMLIter &operator ++ ();
    RArrayOfFloatMLIter &operator += (int);
    RArrayOfFloatMLIter &operator -- ();
    RArrayOfFloatMLIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfFloatMLIter &) const;
    bool operator != (const RArrayOfFloatMLIter &) const;
    // Assignment operators
    RArrayOfFloatMLIter &operator = (const RArrayOfFloatMLIter &);    // copy another iterator
    RArrayOfFloatMLIter &operator = (const RWArrayOfFloatMLIter &);    // copy RW iterator
    RArrayOfFloatMLIter &operator = (const ArrayOfFloatML &);    // iterator for read / write
    // Dref operator
    const FloatML operator * () const;                  // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfFloatML class

class ArrayOfFloatML : public BasicVar
{
public:
    // Administration
    explicit ArrayOfFloatML(int size = 0);              // default and initialization constructor, size only
    explicit ArrayOfFloatML(int size, const FloatML &val);    // initialization constructor, size and default
    explicit ArrayOfFloatML(const MagicVar &);                   // initialize with UTL_VOID, etc.
    explicit ArrayOfFloatML(ArrayOfFloatML &);          // non const copy constructor
    ArrayOfFloatML(const ArrayOfFloatML &);             // copy constructor
    ~ArrayOfFloatML();                                  // destructor
    // Special operators
    FloatML &operator [] (int);                         // read or write a location
    const FloatML operator [] (int) const;              // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const FloatML &) const;           // logical equal
    bool operator == (const ArrayOfFloatML &) const;    // logical equal
    bool operator != (const FloatML &) const;           // logical not equal
    bool operator != (const ArrayOfFloatML &) const;    // logical not equal
    // Assignment operators
    ArrayOfFloatML &operator = (const MagicVar &);      // assign to UTL_VOID, etc.
    ArrayOfFloatML &operator = (const FloatML &);       // equal
    ArrayOfFloatML &operator = (const ArrayOfFloatML &);    // equal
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
    const ArrayOfFloatML Slice(int start, int end) const;    // readable version
    ArrayOfFloatML Slice(int start, int end);           // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const FloatML &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfFloatMLIter Begin();                 // read / write version
    const RArrayOfFloatMLIter Begin() const;            // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfFloatMLIter RBegin();                // read / write version
    const RArrayOfFloatMLIter RBegin() const;           // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const FloatML &) const;
    bool AnyEqual(const ArrayOfFloatML &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const FloatML &) const;
    bool AllNotEqual(const ArrayOfFloatML &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const FloatML &) const;
    const BoolS1D Equal(const ArrayOfFloatML &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const FloatML &) const;
    const BoolS1D NotEqual(const ArrayOfFloatML &) const;

    friend class RWArrayOfFloatMLIter;
    friend class RArrayOfFloatMLIter;
protected:
    explicit ArrayOfFloatML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfFloatS2DIter class - Read / Write data iterator class for ArrayOfFloatS2D class.

class ArrayOfFloatS2D;                                  // forward reference


class RWArrayOfFloatS2DIter
{
public:
    RWArrayOfFloatS2DIter();
    RWArrayOfFloatS2DIter(const RWArrayOfFloatS2DIter &);
    ~RWArrayOfFloatS2DIter();
    // Traversal operators
    RWArrayOfFloatS2DIter &operator ++ ();
    RWArrayOfFloatS2DIter &operator += (int);
    RWArrayOfFloatS2DIter &operator -- ();
    RWArrayOfFloatS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfFloatS2DIter &) const;
    bool operator != (const RWArrayOfFloatS2DIter &) const;
    // Assignment operators
    RWArrayOfFloatS2DIter &operator = (const RWArrayOfFloatS2DIter &);    // copy another iterator
    RWArrayOfFloatS2DIter &operator = (ArrayOfFloatS2D &);    // iterator for read / write
    // Dref operator
    FloatS2D &operator * ();                            // access for read / write
    const FloatS2D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfFloatS2DIter class - Read only data iterator class for ArrayOfFloatS2D class.

class RArrayOfFloatS2DIter
{
public:
    RArrayOfFloatS2DIter();
    RArrayOfFloatS2DIter(const RArrayOfFloatS2DIter &);
    RArrayOfFloatS2DIter(const RWArrayOfFloatS2DIter &);
    ~RArrayOfFloatS2DIter();
    // Traversal operators
    RArrayOfFloatS2DIter &operator ++ ();
    RArrayOfFloatS2DIter &operator += (int);
    RArrayOfFloatS2DIter &operator -- ();
    RArrayOfFloatS2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfFloatS2DIter &) const;
    bool operator != (const RArrayOfFloatS2DIter &) const;
    // Assignment operators
    RArrayOfFloatS2DIter &operator = (const RArrayOfFloatS2DIter &);    // copy another iterator
    RArrayOfFloatS2DIter &operator = (const RWArrayOfFloatS2DIter &);    // copy RW iterator
    RArrayOfFloatS2DIter &operator = (const ArrayOfFloatS2D &);    // iterator for read / write
    // Dref operator
    const FloatS2D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfFloatS2D class

class ArrayOfFloatS2D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfFloatS2D(int size = 0);             // default and initialization constructor, size only
    explicit ArrayOfFloatS2D(int size, const FloatS2D &val);    // initialization constructor, size and default
    explicit ArrayOfFloatS2D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    explicit ArrayOfFloatS2D(ArrayOfFloatS2D &);        // non const copy constructor
    ArrayOfFloatS2D(const ArrayOfFloatS2D &);           // copy constructor
    ~ArrayOfFloatS2D();                                 // destructor
    // Special operators
    FloatS2D &operator [] (int);                        // read or write a location
    const FloatS2D operator [] (int) const;             // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const FloatS2D &) const;          // logical equal
    bool operator == (const ArrayOfFloatS2D &) const;   // logical equal
    bool operator != (const FloatS2D &) const;          // logical not equal
    bool operator != (const ArrayOfFloatS2D &) const;   // logical not equal
    // Assignment operators
    ArrayOfFloatS2D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    ArrayOfFloatS2D &operator = (const FloatS2D &);     // equal
    ArrayOfFloatS2D &operator = (const ArrayOfFloatS2D &);    // equal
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
    const ArrayOfFloatS2D Slice(int start, int end) const;    // readable version
    ArrayOfFloatS2D Slice(int start, int end);          // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const FloatS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfFloatS2DIter Begin();                // read / write version
    const RArrayOfFloatS2DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfFloatS2DIter RBegin();               // read / write version
    const RArrayOfFloatS2DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const FloatS2D &) const;
    bool AnyEqual(const ArrayOfFloatS2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const FloatS2D &) const;
    bool AllNotEqual(const ArrayOfFloatS2D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const FloatS2D &) const;
    const BoolS1D Equal(const ArrayOfFloatS2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const FloatS2D &) const;
    const BoolS1D NotEqual(const ArrayOfFloatS2D &) const;

    friend class RWArrayOfFloatS2DIter;
    friend class RArrayOfFloatS2DIter;
protected:
    explicit ArrayOfFloatS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfFloatM2DIter class - Read / Write data iterator class for ArrayOfFloatM2D class.

class ArrayOfFloatM2D;                                  // forward reference


class RWArrayOfFloatM2DIter
{
public:
    RWArrayOfFloatM2DIter();
    RWArrayOfFloatM2DIter(const RWArrayOfFloatM2DIter &);
    ~RWArrayOfFloatM2DIter();
    // Traversal operators
    RWArrayOfFloatM2DIter &operator ++ ();
    RWArrayOfFloatM2DIter &operator += (int);
    RWArrayOfFloatM2DIter &operator -- ();
    RWArrayOfFloatM2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfFloatM2DIter &) const;
    bool operator != (const RWArrayOfFloatM2DIter &) const;
    // Assignment operators
    RWArrayOfFloatM2DIter &operator = (const RWArrayOfFloatM2DIter &);    // copy another iterator
    RWArrayOfFloatM2DIter &operator = (ArrayOfFloatM2D &);    // iterator for read / write
    // Dref operator
    FloatM2D &operator * ();                            // access for read / write
    const FloatM2D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfFloatM2DIter class - Read only data iterator class for ArrayOfFloatM2D class.

class RArrayOfFloatM2DIter
{
public:
    RArrayOfFloatM2DIter();
    RArrayOfFloatM2DIter(const RArrayOfFloatM2DIter &);
    RArrayOfFloatM2DIter(const RWArrayOfFloatM2DIter &);
    ~RArrayOfFloatM2DIter();
    // Traversal operators
    RArrayOfFloatM2DIter &operator ++ ();
    RArrayOfFloatM2DIter &operator += (int);
    RArrayOfFloatM2DIter &operator -- ();
    RArrayOfFloatM2DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfFloatM2DIter &) const;
    bool operator != (const RArrayOfFloatM2DIter &) const;
    // Assignment operators
    RArrayOfFloatM2DIter &operator = (const RArrayOfFloatM2DIter &);    // copy another iterator
    RArrayOfFloatM2DIter &operator = (const RWArrayOfFloatM2DIter &);    // copy RW iterator
    RArrayOfFloatM2DIter &operator = (const ArrayOfFloatM2D &);    // iterator for read / write
    // Dref operator
    const FloatM2D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfFloatM2D class

class ArrayOfFloatM2D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfFloatM2D(int size = 0);             // default and initialization constructor, size only
    explicit ArrayOfFloatM2D(int size, const FloatM2D &val);    // initialization constructor, size and default
    explicit ArrayOfFloatM2D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    explicit ArrayOfFloatM2D(ArrayOfFloatM2D &);        // non const copy constructor
    ArrayOfFloatM2D(const ArrayOfFloatM2D &);           // copy constructor
    ~ArrayOfFloatM2D();                                 // destructor
    // Special operators
    FloatM2D &operator [] (int);                        // read or write a location
    const FloatM2D operator [] (int) const;             // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const FloatM2D &) const;          // logical equal
    bool operator == (const ArrayOfFloatM2D &) const;   // logical equal
    bool operator != (const FloatM2D &) const;          // logical not equal
    bool operator != (const ArrayOfFloatM2D &) const;   // logical not equal
    // Assignment operators
    ArrayOfFloatM2D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    ArrayOfFloatM2D &operator = (const FloatM2D &);     // equal
    ArrayOfFloatM2D &operator = (const ArrayOfFloatM2D &);    // equal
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
    const ArrayOfFloatM2D Slice(int start, int end) const;    // readable version
    ArrayOfFloatM2D Slice(int start, int end);          // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const FloatM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfFloatM2DIter Begin();                // read / write version
    const RArrayOfFloatM2DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfFloatM2DIter RBegin();               // read / write version
    const RArrayOfFloatM2DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const FloatM2D &) const;
    bool AnyEqual(const ArrayOfFloatM2D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const FloatM2D &) const;
    bool AllNotEqual(const ArrayOfFloatM2D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const FloatM2D &) const;
    const BoolS1D Equal(const ArrayOfFloatM2D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const FloatM2D &) const;
    const BoolS1D NotEqual(const ArrayOfFloatM2D &) const;

    friend class RWArrayOfFloatM2DIter;
    friend class RArrayOfFloatM2DIter;
protected:
    explicit ArrayOfFloatM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfFloatS3DIter class - Read / Write data iterator class for ArrayOfFloatS3D class.

class ArrayOfFloatS3D;                                  // forward reference


class RWArrayOfFloatS3DIter
{
public:
    RWArrayOfFloatS3DIter();
    RWArrayOfFloatS3DIter(const RWArrayOfFloatS3DIter &);
    ~RWArrayOfFloatS3DIter();
    // Traversal operators
    RWArrayOfFloatS3DIter &operator ++ ();
    RWArrayOfFloatS3DIter &operator += (int);
    RWArrayOfFloatS3DIter &operator -- ();
    RWArrayOfFloatS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfFloatS3DIter &) const;
    bool operator != (const RWArrayOfFloatS3DIter &) const;
    // Assignment operators
    RWArrayOfFloatS3DIter &operator = (const RWArrayOfFloatS3DIter &);    // copy another iterator
    RWArrayOfFloatS3DIter &operator = (ArrayOfFloatS3D &);    // iterator for read / write
    // Dref operator
    FloatS3D &operator * ();                            // access for read / write
    const FloatS3D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfFloatS3DIter class - Read only data iterator class for ArrayOfFloatS3D class.

class RArrayOfFloatS3DIter
{
public:
    RArrayOfFloatS3DIter();
    RArrayOfFloatS3DIter(const RArrayOfFloatS3DIter &);
    RArrayOfFloatS3DIter(const RWArrayOfFloatS3DIter &);
    ~RArrayOfFloatS3DIter();
    // Traversal operators
    RArrayOfFloatS3DIter &operator ++ ();
    RArrayOfFloatS3DIter &operator += (int);
    RArrayOfFloatS3DIter &operator -- ();
    RArrayOfFloatS3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfFloatS3DIter &) const;
    bool operator != (const RArrayOfFloatS3DIter &) const;
    // Assignment operators
    RArrayOfFloatS3DIter &operator = (const RArrayOfFloatS3DIter &);    // copy another iterator
    RArrayOfFloatS3DIter &operator = (const RWArrayOfFloatS3DIter &);    // copy RW iterator
    RArrayOfFloatS3DIter &operator = (const ArrayOfFloatS3D &);    // iterator for read / write
    // Dref operator
    const FloatS3D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfFloatS3D class

class ArrayOfFloatS3D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfFloatS3D(int size = 0);             // default and initialization constructor, size only
    explicit ArrayOfFloatS3D(int size, const FloatS3D &val);    // initialization constructor, size and default
    explicit ArrayOfFloatS3D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    explicit ArrayOfFloatS3D(ArrayOfFloatS3D &);        // non const copy constructor
    ArrayOfFloatS3D(const ArrayOfFloatS3D &);           // copy constructor
    ~ArrayOfFloatS3D();                                 // destructor
    // Special operators
    FloatS3D &operator [] (int);                        // read or write a location
    const FloatS3D operator [] (int) const;             // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const FloatS3D &) const;          // logical equal
    bool operator == (const ArrayOfFloatS3D &) const;   // logical equal
    bool operator != (const FloatS3D &) const;          // logical not equal
    bool operator != (const ArrayOfFloatS3D &) const;   // logical not equal
    // Assignment operators
    ArrayOfFloatS3D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    ArrayOfFloatS3D &operator = (const FloatS3D &);     // equal
    ArrayOfFloatS3D &operator = (const ArrayOfFloatS3D &);    // equal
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
    const ArrayOfFloatS3D Slice(int start, int end) const;    // readable version
    ArrayOfFloatS3D Slice(int start, int end);          // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const FloatS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfFloatS3DIter Begin();                // read / write version
    const RArrayOfFloatS3DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfFloatS3DIter RBegin();               // read / write version
    const RArrayOfFloatS3DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const FloatS3D &) const;
    bool AnyEqual(const ArrayOfFloatS3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const FloatS3D &) const;
    bool AllNotEqual(const ArrayOfFloatS3D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const FloatS3D &) const;
    const BoolS1D Equal(const ArrayOfFloatS3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const FloatS3D &) const;
    const BoolS1D NotEqual(const ArrayOfFloatS3D &) const;

    friend class RWArrayOfFloatS3DIter;
    friend class RArrayOfFloatS3DIter;
protected:
    explicit ArrayOfFloatS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfFloatM3DIter class - Read / Write data iterator class for ArrayOfFloatM3D class.

class ArrayOfFloatM3D;                                  // forward reference


class RWArrayOfFloatM3DIter
{
public:
    RWArrayOfFloatM3DIter();
    RWArrayOfFloatM3DIter(const RWArrayOfFloatM3DIter &);
    ~RWArrayOfFloatM3DIter();
    // Traversal operators
    RWArrayOfFloatM3DIter &operator ++ ();
    RWArrayOfFloatM3DIter &operator += (int);
    RWArrayOfFloatM3DIter &operator -- ();
    RWArrayOfFloatM3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RWArrayOfFloatM3DIter &) const;
    bool operator != (const RWArrayOfFloatM3DIter &) const;
    // Assignment operators
    RWArrayOfFloatM3DIter &operator = (const RWArrayOfFloatM3DIter &);    // copy another iterator
    RWArrayOfFloatM3DIter &operator = (ArrayOfFloatM3D &);    // iterator for read / write
    // Dref operator
    FloatM3D &operator * ();                            // access for read / write
    const FloatM3D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// RArrayOfFloatM3DIter class - Read only data iterator class for ArrayOfFloatM3D class.

class RArrayOfFloatM3DIter
{
public:
    RArrayOfFloatM3DIter();
    RArrayOfFloatM3DIter(const RArrayOfFloatM3DIter &);
    RArrayOfFloatM3DIter(const RWArrayOfFloatM3DIter &);
    ~RArrayOfFloatM3DIter();
    // Traversal operators
    RArrayOfFloatM3DIter &operator ++ ();
    RArrayOfFloatM3DIter &operator += (int);
    RArrayOfFloatM3DIter &operator -- ();
    RArrayOfFloatM3DIter &operator -= (int);
    // Comparison operators
    bool operator == (const RArrayOfFloatM3DIter &) const;
    bool operator != (const RArrayOfFloatM3DIter &) const;
    // Assignment operators
    RArrayOfFloatM3DIter &operator = (const RArrayOfFloatM3DIter &);    // copy another iterator
    RArrayOfFloatM3DIter &operator = (const RWArrayOfFloatM3DIter &);    // copy RW iterator
    RArrayOfFloatM3DIter &operator = (const ArrayOfFloatM3D &);    // iterator for read / write
    // Dref operator
    const FloatM3D operator * () const;                 // access for read only
    // Traversal
    void Begin();                                       // start at beginning
    void RBegin();                                      // start at end
    bool End() const;                                   // have we reached the end?
    bool REnd() const;                                  // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// *****************************************************************************
// ArrayOfFloatM3D class

class ArrayOfFloatM3D : public BasicVar
{
public:
    // Administration
    explicit ArrayOfFloatM3D(int size = 0);             // default and initialization constructor, size only
    explicit ArrayOfFloatM3D(int size, const FloatM3D &val);    // initialization constructor, size and default
    explicit ArrayOfFloatM3D(const MagicVar &);                  // initialize with UTL_VOID, etc.
    explicit ArrayOfFloatM3D(ArrayOfFloatM3D &);        // non const copy constructor
    ArrayOfFloatM3D(const ArrayOfFloatM3D &);           // copy constructor
    ~ArrayOfFloatM3D();                                 // destructor
    // Special operators
    FloatM3D &operator [] (int);                        // read or write a location
    const FloatM3D operator [] (int) const;             // read a location
    // Conditional operators
    bool operator == (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;          // compare for UTL_VOID, etc.
    bool operator == (const FloatM3D &) const;          // logical equal
    bool operator == (const ArrayOfFloatM3D &) const;   // logical equal
    bool operator != (const FloatM3D &) const;          // logical not equal
    bool operator != (const ArrayOfFloatM3D &) const;   // logical not equal
    // Assignment operators
    ArrayOfFloatM3D &operator = (const MagicVar &);     // assign to UTL_VOID, etc.
    ArrayOfFloatM3D &operator = (const FloatM3D &);     // equal
    ArrayOfFloatM3D &operator = (const ArrayOfFloatM3D &);    // equal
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
    const ArrayOfFloatM3D Slice(int start, int end) const;    // readable version
    ArrayOfFloatM3D Slice(int start, int end);          // read - write version
    // get the size of the array
    int GetSize() const;
    // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // resize or realloc, initialize with val on resie or
    // initialize new cells with val on realloc.
    void Resize(int size, const FloatM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // Get an instance of a data iterator for this array
    const RWArrayOfFloatM3DIter Begin();                // read / write version
    const RArrayOfFloatM3DIter Begin() const;           // read only version
    // Get an instance of a reverse iterator for this array
    const RWArrayOfFloatM3DIter RBegin();               // read / write version
    const RArrayOfFloatM3DIter RBegin() const;          // read only version

    // returns true if value is equal in any element.
    bool AnyEqual(const FloatM3D &) const;
    bool AnyEqual(const ArrayOfFloatM3D &) const;
    // returns true if value is not equal in any element.
    bool AllNotEqual(const FloatM3D &) const;
    bool AllNotEqual(const ArrayOfFloatM3D &) const;
    // returns array of bool representing the test
    // for equal per index
    const BoolS1D Equal(const FloatM3D &) const;
    const BoolS1D Equal(const ArrayOfFloatM3D &) const;
    // returns array of bool representing the test
    // for not equal per index
    const BoolS1D NotEqual(const FloatM3D &) const;
    const BoolS1D NotEqual(const ArrayOfFloatM3D &) const;

    friend class RWArrayOfFloatM3DIter;
    friend class RArrayOfFloatM3DIter;
protected:
    explicit ArrayOfFloatM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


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


