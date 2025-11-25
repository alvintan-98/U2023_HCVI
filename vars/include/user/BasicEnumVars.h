#pragma once

// ****************************** Unison ***************************************
// BasicEnumVars.h
// Building blocks of the structured variable definitions for Enum classes.
// 
// These are really not meant to be used by customers directly as they are
// primitives for the templates.  They must be provided to make compilation
// possible.
// ****************************** Unison ***************************************

#include "BasicVars.h"
#include "IterVars.h"
#include <typeinfo>

// Predeclarations

namespace UTL {

    template <typename EN> class EnumS;
    template <typename EN> class EnumM;
    template <typename EN> class EnumS1D;
    template <typename EN> class REnumS1DIter;
    template <typename EN> class RWEnumS1DIter;
    template <typename EN> class EnumM1D;
    template <typename EN> class REnumM1DIter;
    template <typename EN> class RWEnumM1DIter;
    template <typename EN> class EnumS2D;
    template <typename EN> class REnumS2DIter;
    template <typename EN> class RWEnumS2DIter;
    template <typename EN> class EnumM2D;
    template <typename EN> class REnumM2DIter;
    template <typename EN> class RWEnumM2DIter;
    template <typename EN> class EnumS3D;
    template <typename EN> class REnumS3DIter;
    template <typename EN> class RWEnumS3DIter;
    template <typename EN> class EnumM3D;
    template <typename EN> class REnumM3DIter;
    template <typename EN> class RWEnumM3DIter;
    template <typename EN> class EnumSL;
    template <typename EN> class EnumSLIter;
    template <typename EN> class EnumML;


    template <typename EN> class ArrayOfEnumS;
    template <typename EN> class RArrayOfEnumSIter;
    template <typename EN> class RWArrayOfEnumSIter;
    template <typename EN> class ArrayOfEnumM;
    template <typename EN> class RArrayOfEnumMIter;
    template <typename EN> class RWArrayOfEnumMIter;
    template <typename EN> class ArrayOfEnumS1D;
    template <typename EN> class RArrayOfEnumS1DIter;
    template <typename EN> class RWArrayOfEnumS1DIter;
    template <typename EN> class ArrayOfEnumM1D;
    template <typename EN> class RArrayOfEnumM1DIter;
    template <typename EN> class RWArrayOfEnumM1DIter;
    template <typename EN> class ArrayOfEnumS2D;
    template <typename EN> class RArrayOfEnumS2DIter;
    template <typename EN> class RWArrayOfEnumS2DIter;
    template <typename EN> class ArrayOfEnumM2D;
    template <typename EN> class RArrayOfEnumM2DIter;
    template <typename EN> class RWArrayOfEnumM2DIter;
    template <typename EN> class ArrayOfEnumS3D;
    template <typename EN> class RArrayOfEnumS3DIter;
    template <typename EN> class RWArrayOfEnumS3DIter;
    template <typename EN> class ArrayOfEnumM3D;
    template <typename EN> class RArrayOfEnumM3DIter;
    template <typename EN> class RWArrayOfEnumM3DIter;
    template <typename EN> class ArrayOfEnumSL;
    template <typename EN> class RArrayOfEnumSLIter;
    template <typename EN> class RWArrayOfEnumSLIter;
    template <typename EN> class ArrayOfEnumML;
    template <typename EN> class RArrayOfEnumMLIter;
    template <typename EN> class RWArrayOfEnumMLIter;

    // ***************************************************************************** 
    // BasicEnumS class

    class BasicEnumS : public BasicVar
    {
    public:
        // Administration
        BasicEnumS();                                                  // default constructor
        BasicEnumS(const std::type_info &);                            // initialization constructor
        BasicEnumS(const std::type_info &, int);                       // initialization constructor
        BasicEnumS(const std::type_info &, const IntS &);              // initialization constructor
        explicit BasicEnumS(const MagicVar &);                                  // initialize with UTL_VOID, etc.
        BasicEnumS(const std::type_info &, const BasicEnumS &);        // copy constructor with std::type_info
        BasicEnumS(const BasicEnumS &);                                // copy constructor
        ~BasicEnumS();                                                 // destructor

        // Bitwise operators
        const BasicEnumS operator << (unsigned int) const;             // left shift
        const BasicEnumS operator >> (unsigned int) const;             // right shift
        const BasicEnumS operator & (int) const;                       // and
        const BasicEnumS operator & (const BasicEnumS &) const;        // and
        const BasicEnumS operator | (int) const;                       // or
        const BasicEnumS operator | (const BasicEnumS &) const;        // or
        const BasicEnumS operator ^ (int) const;                       // exclusive or
        const BasicEnumS operator ^ (const BasicEnumS &) const;        // exclusive or
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (int) const;                                  // logical equal
        bool operator == (const BasicEnumS &) const;                   // logical equal
        bool operator != (int) const;                                  // logical not equal
        bool operator != (const BasicEnumS &) const;                   // logical not equal
        bool operator < (int) const;                                   // logical less than
        bool operator < (const BasicEnumS &) const;                    // logical less than
        bool operator <= (int) const;                                  // logical less than or equal
        bool operator <= (const BasicEnumS &) const;                   // logical less than or equal
        bool operator > (int) const;                                   // logical greater than
        bool operator > (const BasicEnumS &) const;                    // logical greater than
        bool operator >= (int) const;                                  // logical greater than or equal
        bool operator >= (const BasicEnumS &) const;                   // logical greater than or equal
        // Assignment operators
        BasicEnumS &Assign(const std::type_info &, int);               // used by templates for operator = (int)
        BasicEnumS &operator = (const MagicVar &);                     // assign to UTL_VOID, etc.
        BasicEnumS &operator = (int);                                  // equal
        BasicEnumS &operator = (const BasicEnumS &);                   // equal
        BasicEnumS &operator <<= (unsigned int);                       // left shift equal
        BasicEnumS &operator >>= (unsigned int);                       // right shift equal
        BasicEnumS &operator &= (int);                                 // and equal
        BasicEnumS &operator &= (const BasicEnumS &);                  // and equal
        BasicEnumS &operator |= (int);                                 // or equal
        BasicEnumS &operator |= (const BasicEnumS &);                  // or equal
        BasicEnumS &operator ^= (int);                                 // exclusive or equal
        BasicEnumS &operator ^= (const BasicEnumS &);                  // exclusive or equal

        // Casting operators
        int GetIntVal () const;                                        // get an int back (not an operator to prevent tainting the template)
        operator const IntS () const;                                  // get an int back
        StringS GetEnumName() const;                                   // Get the contained enum name
        // Services
        int GetScalarValue() const;                                    // return single value if configured as a SV_SCALAR_S
        typedef int type;
        static const SV_TYPE  TYPE = SV_ENUM;
        static const SV_CONFIG CFG = SV_SCALAR_S;
    protected:
        friend class BasicEnumM;
        explicit BasicEnumS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };


    // ***************************************************************************** 
    // BasicEnumM class

    class BasicEnumM : public BasicVar
    {
    public:
        // Administration
        BasicEnumM();                                                  // default constructor
        BasicEnumM(const BasicEnumM &);                                // copy constructor
        explicit BasicEnumM(const MagicVar &);                         // initialize with UTL_VOID, etc.
        explicit BasicEnumM(const std::type_info &);                   // default constructor
        BasicEnumM(const std::type_info &, int ival);                  // initialization constructor
        BasicEnumM(const std::type_info &, const IntM &);              // initialization constructor
        BasicEnumM(const std::type_info &, const BasicEnumS &);        // initialization constructor
        BasicEnumM(const std::type_info &, const BasicEnumM &);        // copy constructor with std::type_info
        ~BasicEnumM();                                                 // destructor

        // Special operators
        BasicEnumS &operator [] (SITE);                                // access to data on specified site
        const BasicEnumS operator [] (SITE) const;                     // safe access version for reading

        // Arithmitic operators						// Bitwise operators
        const BasicEnumM operator << (unsigned int) const;             // left shift
        const BasicEnumM operator >> (unsigned int) const;             // right shift
        const BasicEnumM operator & (int) const;                       // and
        const BasicEnumM operator & (const BasicEnumS &) const;        // and
        const BasicEnumM operator & (const BasicEnumM &) const;        // and
        const BasicEnumM operator | (int) const;                       // or
        const BasicEnumM operator | (const BasicEnumS &) const;        // or
        const BasicEnumM operator | (const BasicEnumM &) const;        // or
        const BasicEnumM operator ^ (int) const;                       // exclusive or
        const BasicEnumM operator ^ (const BasicEnumS &) const;        // exclusive or
        const BasicEnumM operator ^ (const BasicEnumM &) const;        // exclusive or
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (int) const;                                  // logical equal
        bool operator == (const BasicEnumS &) const;                   // logical equal
        bool operator == (const BasicEnumM &) const;                   // logical equal
        bool operator != (int) const;                                  // logical not equal
        bool operator != (const BasicEnumS &) const;                   // logical not equal
        bool operator != (const BasicEnumM &) const;                   // logical not equal
        bool operator < (int) const;                                   // logical less than
        bool operator < (const BasicEnumS &) const;                    // logical less than
        bool operator < (const BasicEnumM &) const;                    // logical less than
        bool operator <= (int) const;                                  // logical less than or equal
        bool operator <= (const BasicEnumS &) const;                   // logical less than or equal
        bool operator <= (const BasicEnumM &) const;                   // logical less than or equal
        bool operator > (int) const;                                   // logical greater than
        bool operator > (const BasicEnumS &) const;                    // logical greater than
        bool operator > (const BasicEnumM &) const;                    // logical greater than
        bool operator >= (int) const;                                  // logical greater than or equal
        bool operator >= (const BasicEnumS &) const;                   // logical greater than or equal
        bool operator >= (const BasicEnumM &) const;                   // logical greater than or equal
        // Assignment operators
        BasicEnumM &Assign(const std::type_info &, int);
        BasicEnumM &Assign(const std::type_info &, const BasicEnumS &);
        BasicEnumM &operator = (const MagicVar &);                     // assign to UTL_VOID, etc.
        BasicEnumM &operator = (int);                                  // equal
        BasicEnumM &operator = (const BasicEnumS &);                   // equal
        BasicEnumM &operator = (const BasicEnumM &);                   // equal
        BasicEnumM &operator <<= (unsigned int);                       // left shift equal
        BasicEnumM &operator >>= (unsigned int);                       // right shift equal
        BasicEnumM &operator &= (int);                                 // and equal
        BasicEnumM &operator &= (const BasicEnumS &);                  // and equal
        BasicEnumM &operator &= (const BasicEnumM &);                  // and equal
        BasicEnumM &operator |= (int);                                 // or equal
        BasicEnumM &operator |= (const BasicEnumS &);                  // or equal
        BasicEnumM &operator |= (const BasicEnumM &);                  // or equal
        BasicEnumM &operator ^= (int);                                 // exclusive or equal
        BasicEnumM &operator ^= (const BasicEnumS &);                  // exclusive or equal
        BasicEnumM &operator ^= (const BasicEnumM &);                  // exclusive or equal
        // Casting operators
        operator const IntM () const;                                  // get an Int back
        // operator const UnsignedM () const;                             // get an Unsigned back
        // Services
        int GetScalarValue() const;                                    // return single value if configured as a SV_SCALAR_S
        StringS GetEnumName() const;                                   // Get the contained enum name

        bool AnyEqual(const BasicEnumM &) const;
        // returns true if value in any site is not equal to 
        // same site on the specified variable.
        bool AllNotEqual(const BasicEnumM &) const;
        // returns true if value in any site is less than same
        // site on the specified variable.
        bool AnyLess(const BasicEnumM &) const;
        // returns true if value in any site is less than or
        // equal to same site on the specified variable.
        bool AnyLessOrEqual(const BasicEnumM &) const;
        // returns true if value in any site is greater than 
        // same site on the specified variable.
        bool AnyGreater(const BasicEnumM &) const;
        // returns true if value in any site is greater than or
        // equal to same site on the specified variable.
        bool AnyGreaterOrEqual(const BasicEnumM &) const;

        // returns multisite bool representing the test
        // for equal on each site.
        const BoolM Equal(const BasicEnumM &) const;
        // returns multisite bool representing the test
        // for not equal on each site.
        const BoolM NotEqual(const BasicEnumM &) const;
        // returns multisite bool representing the test
        // for less than on each site.
        const BoolM Less(const BasicEnumM &) const;
        // returns multisite bool representing the test
        // for less than or equal on each site.
        const BoolM LessOrEqual(const BasicEnumM &) const;
        // returns multisite bool representing the test
        // for greater than on each site.
        const BoolM Greater(const BasicEnumM &) const;
        // returns multisite bool representing the test
        // for greater than or equal on each site.
        const BoolM GreaterOrEqual(const BasicEnumM &) const;

        // assigns all loaded site values of the specified
        // variable to this variable. Normal operation is
        // on active sites.
        void LoadedSitesAssign(const BasicEnumM &);



        // The following methods are provided because the compiler defines
        // constant values as an int which would normally require the user
        // to cast the const value. Example: (int)10. These inline
        // methods do the cast for the user without any incurred performance.
        const BasicEnumM operator << (int v1) const
        {
            return operator << ((unsigned int)v1);
        }
        const BasicEnumM operator >> (int v1) const
        {
            return operator >> ((unsigned int)v1);
        }
        BasicEnumM &operator <<= (int v1)
        {
            return operator <<= ((unsigned int)v1);
        }
        BasicEnumM &operator >>= (int v1)
        {
            return operator >>= ((unsigned int)v1);
        }
        typedef int type;
        static const SV_TYPE  TYPE = SV_ENUM;
        static const SV_CONFIG CFG = SV_SCALAR_M;
    protected:
        explicit BasicEnumM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };

    // ***************************************************************************** 
    // RWBasicEnumS1DIter class - Read / Write data iterator class for BasicEnumS1D class.

    class BasicEnumS1D;                                                // forward reference

    class RWBasicEnumS1DIter : public RWIterBase<int>
    {
    public:
        /** @copydoc Type_Iter_Const */
        RWBasicEnumS1DIter() : RWIterBase<int>() {}
        /** @copydoc Type_Iter_Const */
        RWBasicEnumS1DIter(const RWBasicEnumS1DIter & ot) : RWIterBase<int>(ot) {}
        // Assignment operators
        SV_ITER_INHERIT_ASSIGN(RWBasicEnumS1DIter, RWIterBase<int>);
        /** @copydoc Type_Iter_Const */
        RWBasicEnumS1DIter &operator = (BasicEnumS1D &);               // iterator for read / write
    };

    // ***************************************************************************** 
    // REnumS1DIter class - Read only data iterator class for EnumS1D class.

    class RBasicEnumS1DIter : public RIterBase<int>
    {
    public:
        /** @copydoc Type_Iter_Const */
        RBasicEnumS1DIter() : RIterBase<int>() {}
        /** @copydoc Type_Iter_Const */
        RBasicEnumS1DIter(const RBasicEnumS1DIter & ot) : RIterBase<int>(ot) {}
        /** @copydoc Type_Iter_Const */
        RBasicEnumS1DIter(const RWBasicEnumS1DIter & ot) : RIterBase<int>(ot) {}
        // Assignment operators
        /** @copydoc Type_Iter_Const */
        SV_ITER_INHERIT_ASSIGN(RBasicEnumS1DIter, RIterBase<int>);
        /** @copydoc Type_Iter_Const */
        RBasicEnumS1DIter &operator = (const BasicEnumS1D &);           // iterator for read
    };

    // ***************************************************************************** 
    // BasicEnumS1D class

    class BasicEnumS1D : public BasicVar
    {
    public:
        // Administration
        BasicEnumS1D();                                                // default constructor
        explicit BasicEnumS1D(const std::type_info &, int size = 0);   // initialization constructor, size only
        explicit BasicEnumS1D(const std::type_info &, int size, int val);    // initialization constructor, size and default
        explicit BasicEnumS1D(const MagicVar &);                                // initialize with UTL_VOID, etc.
        BasicEnumS1D(const std::type_info &, const BasicEnumS1D &);    // copy constructor with std::type_info
        BasicEnumS1D(const BasicEnumS1D &);                            // copy constructor
        BasicEnumS1D(const std::type_info &, size_t, const int *);     // Static C array constructor
        ~BasicEnumS1D();                                               // destructor

        // Special operators
        int &operator [] (int);                                        // read or write a location
        int operator [] (int) const;                                   // read a location
        // Bitwise operators
        const BasicEnumS1D operator | (int) const;                     // or
        const BasicEnumS1D operator | (const BasicEnumS1D &) const;    // or
        const BasicEnumS1D operator & (int) const;                     // and
        const BasicEnumS1D operator & (const BasicEnumS1D &) const;    // and
        const BasicEnumS1D operator ^ (int) const;                     // xor
        const BasicEnumS1D operator ^ (const BasicEnumS1D &) const;    // xor
        const BasicEnumS1D operator << (unsigned int) const;           // left shift
        const BasicEnumS1D operator >> (unsigned int) const;           // right shift
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (int) const;                                  // logical equal
        bool operator == (const BasicEnumS &) const;                   // logical equal
        bool operator == (const BasicEnumS1D &) const;                 // logical equal
        bool operator != (int) const;                                  // logical not equal
        bool operator != (const BasicEnumS &) const;                   // logical not equal
        bool operator != (const BasicEnumS1D &) const;                 // logical not equal
        bool operator < (int) const;                                   // logical less than
        bool operator < (const BasicEnumS &) const;                    // logical less than
        bool operator < (const BasicEnumS1D &) const;                  // logical less than
        bool operator <= (int) const;                                  // logical less than or equal
        bool operator <= (const BasicEnumS &) const;                   // logical less than or equal
        bool operator <= (const BasicEnumS1D &) const;                 // logical less than or equal
        bool operator > (int) const;                                   // logical greater than
        bool operator > (const BasicEnumS &) const;                    // logical greater than
        bool operator > (const BasicEnumS1D &) const;                  // logical greater than
        bool operator >= (int) const;                                  // logical greater than or equal
        bool operator >= (const BasicEnumS &) const;                   // logical greater than or equal
        bool operator >= (const BasicEnumS1D &) const;                 // logical greater than or equal
        // Assignment operators
        BasicEnumS1D &operator = (const MagicVar &);                   // assign to UTL_VOID, etc.
        BasicEnumS1D &operator = (int);                                // equal
        BasicEnumS1D &operator = (const BasicEnumS &);                 // equal
        BasicEnumS1D &operator = (const BasicEnumS1D &);               // equal
        BasicEnumS1D &operator |= (int);                               // or equal
        BasicEnumS1D &operator |= (const BasicEnumS &);                // or equal
        BasicEnumS1D &operator |= (const BasicEnumS1D &);              // or equal
        BasicEnumS1D &operator &= (int);                               // and equal
        BasicEnumS1D &operator &= (const BasicEnumS &);                // and equal
        BasicEnumS1D &operator &= (const BasicEnumS1D &);              // and equal
        BasicEnumS1D &operator ^= (int);                               // xor equal
        BasicEnumS1D &operator ^= (const BasicEnumS &);                // xor equal
        BasicEnumS1D &operator ^= (const BasicEnumS1D &);              // xor equal
        BasicEnumS1D &operator <<= (unsigned int);                     // shift left equal
        BasicEnumS1D &operator >>= (unsigned int);                     // shift right equal
        // Casting operators
        operator const IntS1D () const;                                // get an Int array back
        // operator const UnsignedS1D () const;                           // get an Unsigned array back
        // Services
        int GetScalarValue() const;                                    // return single value if configured as a SV_SCALAR_S

        StringS GetEnumName() const;                                   // Get the contained enum name

        // get a slice of the major dimension
        BasicEnumS1D Slice(int start, int end) const;            // readable version
        BasicEnumS1DRef Slice(int start, int end);                        // read - write version
        // get the size of the array
        int GetSize(int dim = 0) const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resize or
        // initialize new cells with val on realloc.
        void Resize(int size, int val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(const std::type_info &, int size, int val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(const std::type_info &, int size, const BasicEnumS &, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWBasicEnumS1DIter Begin();                              // read / write version
        const RBasicEnumS1DIter Begin() const;                         // read only version
        // Get an instance of a reverse iterator for this array
        const RWBasicEnumS1DIter RBegin();                             // read / write version
        const RBasicEnumS1DIter RBegin() const;                        // read only version
        // returns true if value is equal in any element.
        bool AnyEqual(int) const;
        bool AnyEqual(const BasicEnumS &) const;
        bool AnyEqual(const BasicEnumS1D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(int) const;
        bool AllNotEqual(const BasicEnumS &) const;
        bool AllNotEqual(const BasicEnumS1D &) const;
        // returns true if value is less in any element.
        bool AnyLess(int) const;
        bool AnyLess(const BasicEnumS &) const;
        bool AnyLess(const BasicEnumS1D &) const;
        // returns true if value is less or equal in any element.
        bool AnyLessOrEqual(int) const;
        bool AnyLessOrEqual(const BasicEnumS &) const;
        bool AnyLessOrEqual(const BasicEnumS1D &) const;
        // returns true if value is greater in any element.
        bool AnyGreater(int) const;
        bool AnyGreater(const BasicEnumS &) const;
        bool AnyGreater(const BasicEnumS1D &) const;
        // returns true if value is greater or equal in any element.
        bool AnyGreaterOrEqual(int) const;
        bool AnyGreaterOrEqual(const BasicEnumS &) const;
        bool AnyGreaterOrEqual(const BasicEnumS1D &) const;
        // returns array of bool representing the test 
        // for equal per index
        const BoolS1D Equal(int) const;
        const BoolS1D Equal(const BasicEnumS &) const;
        const BoolS1D Equal(const BasicEnumS1D &) const;
        // returns array of bool representing the test 
        // for not equal per index
        const BoolS1D NotEqual(int) const;
        const BoolS1D NotEqual(const BasicEnumS &) const;
        const BoolS1D NotEqual(const BasicEnumS1D &) const;
        // returns array of bool representing the test 
        // for less than per index
        const BoolS1D Less(int) const;
        const BoolS1D Less(const BasicEnumS &) const;
        const BoolS1D Less(const BasicEnumS1D &) const;
        // returns array of bool representing the test 
        // for less than or equal per index
        const BoolS1D LessOrEqual(int) const;
        const BoolS1D LessOrEqual(const BasicEnumS &) const;
        const BoolS1D LessOrEqual(const BasicEnumS1D &) const;
        // returns array of bool representing the test 
        // for greater than per index
        const BoolS1D Greater(int) const;
        const BoolS1D Greater(const BasicEnumS &) const;
        const BoolS1D Greater(const BasicEnumS1D &) const;
        // returns array of bool representing the test 
        // for greater than or equal per index
        const BoolS1D GreaterOrEqual(int) const;
        const BoolS1D GreaterOrEqual(const BasicEnumS &) const;
        const BoolS1D GreaterOrEqual(const BasicEnumS1D &) const;


        // The following methods are provided because the compiler defines
        // constant values without a decimal as an int which would normally 
        // require the user to cast the constant value. Example: (double)10. 
        // These inline methods do the cast for the user without any incurred 
        // performance.
        const BasicEnumS1D operator << (int v1) const
        {
            return operator << ((unsigned int)v1);
        }
        const BasicEnumS1D operator >> (int v1) const
        {
            return operator >> ((unsigned int)v1);
        }
        BasicEnumS1D &operator <<= (int v1)
        {
            return operator <<= ((unsigned int)v1);
        }
        BasicEnumS1D &operator >>= (int v1)
        {
            return operator >>= ((unsigned int)v1);
        }

        friend class RWBasicEnumS1DIter;
        friend class RBasicEnumS1DIter;
        typedef int type;
        static const SV_TYPE  TYPE = SV_ENUM;
        static const SV_CONFIG CFG = SV_ARRAY_S1D;
    protected:
        template<typename> friend class EnumS1D;
        void CResize(const std::type_info &, size_t, const int *);
        explicit BasicEnumS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };

    // ***************************************************************************** 
    // BasicEnumM1D class

    class BasicEnumM1D : public BasicVar
    {
    public:
        // Administration
        BasicEnumM1D();                                                // default constructor
        explicit BasicEnumM1D(const std::type_info &, int size = 0);   // initialization constructor, size only
        explicit BasicEnumM1D(const std::type_info &, int size, int val);    // initialization constructor, size and default
        explicit BasicEnumM1D(const std::type_info &, int size, const BasicEnumM &);    // initialization constructor, size and default
        explicit BasicEnumM1D(const std::type_info &, const BasicEnumS1D &);    // initialization constructor, default
        explicit BasicEnumM1D(const MagicVar &);                                // initialize with UTL_VOID, etc.
        BasicEnumM1D(const std::type_info &, const BasicEnumM1D &);    // copy constructor with std::type_info
        BasicEnumM1D(const BasicEnumM1D &);                            // copy constructor
        BasicEnumM1D(const std::type_info &, size_t, const int *);     // Static C array constructor
        ~BasicEnumM1D();                                               // destructor

        // Special operators
        const BasicEnumM operator [] (int) const;                      // read a location
        BasicEnumS1DRef operator [] (SITE);                              // read or write a site
        const BasicEnumS1D operator [] (SITE) const;                   // read a site
        // Bitwise operators
        const BasicEnumM1D operator | (int) const;                     // or
        const BasicEnumM1D operator | (const BasicEnumM &) const;      // or
        const BasicEnumM1D operator | (const BasicEnumM1D &) const;    // or
        const BasicEnumM1D operator & (int) const;                     // and
        const BasicEnumM1D operator & (const BasicEnumM &) const;      // and
        const BasicEnumM1D operator & (const BasicEnumM1D &) const;    // and
        const BasicEnumM1D operator ^ (int) const;                     // xor
        const BasicEnumM1D operator ^ (const BasicEnumM &) const;      // xor
        const BasicEnumM1D operator ^ (const BasicEnumM1D &) const;    // xor
        const BasicEnumM1D operator << (unsigned int) const;           // left shift
        const BasicEnumM1D operator >> (unsigned int) const;           // right shift
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (int) const;                                  // logical equal
        bool operator == (const BasicEnumM &) const;                   // logical equal
        bool operator == (const BasicEnumM1D &) const;                 // logical equal
        bool operator != (int) const;                                  // logical not equal
        bool operator != (const BasicEnumM &) const;                   // logical not equal
        bool operator != (const BasicEnumM1D &) const;                 // logical not equal
        bool operator < (int) const;                                   // logical less than
        bool operator < (const BasicEnumM &) const;                    // logical less than
        bool operator < (const BasicEnumM1D &) const;                  // logical less than
        bool operator <= (int) const;                                  // logical less than or equal
        bool operator <= (const BasicEnumM &) const;                   // logical less than or equal
        bool operator <= (const BasicEnumM1D &) const;                 // logical less than or equal
        bool operator > (int) const;                                   // logical greater than
        bool operator > (const BasicEnumM &) const;                    // logical greater than
        bool operator > (const BasicEnumM1D &) const;                  // logical greater than
        bool operator >= (int) const;                                  // logical greater than or equal
        bool operator >= (const BasicEnumM &) const;                   // logical greater than or equal
        bool operator >= (const BasicEnumM1D &) const;                 // logical greater than or equal
        // Assignment operators
        BasicEnumM1D &operator = (const MagicVar &);                   // assign to UTL_VOID, etc.
        BasicEnumM1D &operator = (int);                                // equal
        BasicEnumM1D &operator = (const BasicEnumM &);                 // equal
        BasicEnumM1D &operator = (const BasicEnumM1D &);               // equal
        BasicEnumM1D &operator |= (int);                               // or equal
        BasicEnumM1D &operator |= (const BasicEnumM &);                // or equal
        BasicEnumM1D &operator |= (const BasicEnumM1D &);              // or equal
        BasicEnumM1D &operator &= (int);                               // and equal
        BasicEnumM1D &operator &= (const BasicEnumM &);                // and equal
        BasicEnumM1D &operator &= (const BasicEnumM1D &);              // and equal
        BasicEnumM1D &operator ^= (int);                               // xor equal
        BasicEnumM1D &operator ^= (const BasicEnumM &);                // xor equal
        BasicEnumM1D &operator ^= (const BasicEnumM1D &);              // xor equal
        BasicEnumM1D &operator <<= (unsigned int);                     // shift left equal
        BasicEnumM1D &operator >>= (unsigned int);                     // shift right equal
        // Casting operators
        operator const IntM1D () const;                                // get an Int array back
        // operator const UnsignedM1D () const;                           // get an Unsigned array back
        // Services
        int GetScalarValue() const;                                    // return single value if configured as a SV_SCALAR_S

        StringS GetEnumName() const;                                   // Get the contained enum name

                                                                       // get a slice of the major dimension
        // readable version
        BasicEnumM1D Slice(int start, int end) const;
        BasicEnumM1D Slice(const IntM & start, const IntM & end) const;
        // read - write version
        BasicEnumM1DRef Slice(int start, int end);
        BasicEnumM1DRef Slice(const IntM & start, const IntM & end);
        // get the size of the array
        int GetSize(int dim = 0) const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resize or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int size, int val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(const std::type_info &, int size, const BasicEnumM &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // returns true if value is equal in any element.
        void SetValue(int index, const MagicVar &);
        void SetValue(int index, const BasicEnumS &);
        void SetValue(int index, const BasicEnumM &);
        // returns true if value is equal in any element.
        bool AnyEqual(int) const;
        bool AnyEqual(const BasicEnumM &) const;
        bool AnyEqual(const BasicEnumM1D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(int) const;
        bool AllNotEqual(const BasicEnumM &) const;
        bool AllNotEqual(const BasicEnumM1D &) const;
        // returns true if value is less in any element.
        bool AnyLess(int) const;
        bool AnyLess(const BasicEnumM &) const;
        bool AnyLess(const BasicEnumM1D &) const;
        // returns true if value is less or equal in any element.
        bool AnyLessOrEqual(int) const;
        bool AnyLessOrEqual(const BasicEnumM &) const;
        bool AnyLessOrEqual(const BasicEnumM1D &) const;
        // returns true if value is greater in any element.
        bool AnyGreater(int) const;
        bool AnyGreater(const BasicEnumM &) const;
        bool AnyGreater(const BasicEnumM1D &) const;
        // returns true if value is greater or equal in any element.
        bool AnyGreaterOrEqual(int) const;
        bool AnyGreaterOrEqual(const BasicEnumM &) const;
        bool AnyGreaterOrEqual(const BasicEnumM1D &) const;
        // returns array of bool representing the test 
        // for equal per index
        const BoolM1D Equal(int) const;
        const BoolM1D Equal(const BasicEnumM &) const;
        const BoolM1D Equal(const BasicEnumM1D &) const;
        // returns array of bool representing the test 
        // for not equal per index
        const BoolM1D NotEqual(int) const;
        const BoolM1D NotEqual(const BasicEnumM &) const;
        const BoolM1D NotEqual(const BasicEnumM1D &) const;
        // returns array of bool representing the test 
        // for less than per index
        const BoolM1D Less(int) const;
        const BoolM1D Less(const BasicEnumM &) const;
        const BoolM1D Less(const BasicEnumM1D &) const;
        // returns array of bool representing the test 
        // for less than or equal per index
        const BoolM1D LessOrEqual(int) const;
        const BoolM1D LessOrEqual(const BasicEnumM &) const;
        const BoolM1D LessOrEqual(const BasicEnumM1D &) const;
        // returns array of bool representing the test 
        // for greater than per index
        const BoolM1D Greater(int) const;
        const BoolM1D Greater(const BasicEnumM &) const;
        const BoolM1D Greater(const BasicEnumM1D &) const;
        // returns array of bool representing the test 
        // for greater than or equal per index
        const BoolM1D GreaterOrEqual(int) const;
        const BoolM1D GreaterOrEqual(const BasicEnumM &) const;
        const BoolM1D GreaterOrEqual(const BasicEnumM1D &) const;


        // The following methods are provided because the compiler defines
        // constant values without a decimal as an int which would normally 
        // require the user to cast the constant value. Example: (double)10. 
        // These inline methods do the cast for the user without any incurred 
        // performance.
        const BasicEnumM1D operator << (int v1) const
        {
            return operator << ((unsigned int)v1);
        }
        const BasicEnumM1D operator >> (int v1) const
        {
            return operator >> ((unsigned int)v1);
        }
        BasicEnumM1D &operator <<= (int v1)
        {
            return operator <<= ((unsigned int)v1);
        }
        BasicEnumM1D &operator >>= (int v1)
        {
            return operator >>= ((unsigned int)v1);
        }

        // assigns all loaded site values of the specified
        // variable to this variable. Normal operation is
        // on active sites.
        void LoadedSitesAssign(const BasicEnumM1D &);
        typedef int type;
        static const SV_TYPE  TYPE = SV_ENUM;
        static const SV_CONFIG CFG = SV_ARRAY_M1D;
    protected:
        template<typename> friend class EnumM1D;
        void CResize(const std::type_info &, size_t, const int *);
        explicit BasicEnumM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };

    // ***************************************************************************** 
    // RWBasicEnumS2DIter class - Read / Write data iterator class for BasicEnumS2D class.

    class BasicEnumS2D;                                                // forward reference

    class RWBasicEnumS2DIter
    {
    public:
        RWBasicEnumS2DIter();
        RWBasicEnumS2DIter(const RWBasicEnumS2DIter &);
        ~RWBasicEnumS2DIter();
        // Traversal operators
        RWBasicEnumS2DIter &operator ++ ();
        RWBasicEnumS2DIter &operator += (int);
        RWBasicEnumS2DIter &operator -- ();
        RWBasicEnumS2DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWBasicEnumS2DIter &) const;
        bool operator != (const RWBasicEnumS2DIter &) const;
        // Assignment operators
        RWBasicEnumS2DIter &operator = (const RWBasicEnumS2DIter &);   // copy another iterator
        RWBasicEnumS2DIter &operator = (BasicEnumS2D &);               // iterator for read / write
        // Dref operator
        BasicEnumS1D &operator * ();                                   // access for read / write
        const BasicEnumS1D &operator * () const;                       // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // ***************************************************************************** 
    // REnumS2DIter class - Read only data iterator class for EnumS2D class.

    class RBasicEnumS2DIter
    {
    public:
        RBasicEnumS2DIter();
        RBasicEnumS2DIter(const RWBasicEnumS2DIter &);
        RBasicEnumS2DIter(const RBasicEnumS2DIter &);
        ~RBasicEnumS2DIter();
        // Traversal operators
        RBasicEnumS2DIter &operator ++ ();
        RBasicEnumS2DIter &operator += (int);
        RBasicEnumS2DIter &operator -- ();
        RBasicEnumS2DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RBasicEnumS2DIter &) const;
        bool operator != (const RBasicEnumS2DIter &) const;
        // Assignment operators
        RBasicEnumS2DIter &operator = (const RBasicEnumS2DIter &);     // copy another iterator
        RBasicEnumS2DIter &operator = (const RWBasicEnumS2DIter &);    // copy another iterator
        RBasicEnumS2DIter &operator = (const BasicEnumS2D &);          // iterator for read / write
        // Dref operator
        const BasicEnumS1D & operator * () const;                      // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // ***************************************************************************** 
    // BasicEnumS2D class

    class BasicEnumS2D : public BasicVar
    {
    public:
        // Administration
        BasicEnumS2D();                                                // default constructor
        explicit BasicEnumS2D(const std::type_info &, int dim1, int dim2);    // initialization constructor, size only
        explicit BasicEnumS2D(const std::type_info &, int dim1, int dim2, int val);    // initialization constructor, size and default
        explicit BasicEnumS2D(const MagicVar &);                                // initialize with UTL_VOID, etc.
        BasicEnumS2D(const std::type_info &, const BasicEnumS2D &);    // copy constructor with std::type_info
        BasicEnumS2D(const BasicEnumS2D &);                            // copy constructor
        BasicEnumS2D(const std::type_info &, size_t, size_t, const int *);    // Static C array constructor
        ~BasicEnumS2D();                                               // destructor

        // Special operators
        BasicEnumS1DRef operator [] (int);                                // read or write a location
        const BasicEnumS1D operator [] (int) const;                    // read a location
        // Bitwise operators
        const BasicEnumS2D operator | (int) const;                     // or
        const BasicEnumS2D operator | (const BasicEnumS2D &) const;    // or
        const BasicEnumS2D operator & (int) const;                     // and
        const BasicEnumS2D operator & (const BasicEnumS2D &) const;    // and
        const BasicEnumS2D operator ^ (int) const;                     // xor
        const BasicEnumS2D operator ^ (const BasicEnumS2D &) const;    // xor
        const BasicEnumS2D operator << (unsigned int) const;           // left shift
        const BasicEnumS2D operator >> (unsigned int) const;           // right shift
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (int) const;                                  // logical equal
        bool operator == (const BasicEnumS &) const;                   // logical equal
        bool operator == (const BasicEnumS2D &) const;                 // logical equal
        bool operator != (int) const;                                  // logical not equal
        bool operator != (const BasicEnumS &) const;                   // logical not equal
        bool operator != (const BasicEnumS2D &) const;                 // logical not equal
        bool operator < (int) const;                                   // logical less than
        bool operator < (const BasicEnumS &) const;                    // logical less than
        bool operator < (const BasicEnumS2D &) const;                  // logical less than
        bool operator <= (int) const;                                  // logical less than or equal
        bool operator <= (const BasicEnumS &) const;                   // logical less than or equal
        bool operator <= (const BasicEnumS2D &) const;                 // logical less than or equal
        bool operator > (int) const;                                   // logical greater than
        bool operator > (const BasicEnumS &) const;                    // logical greater than
        bool operator > (const BasicEnumS2D &) const;                  // logical greater than
        bool operator >= (int) const;                                  // logical greater than or equal
        bool operator >= (const BasicEnumS &) const;                   // logical greater than or equal
        bool operator >= (const BasicEnumS2D &) const;                 // logical greater than or equal
        // Assignment operators
        BasicEnumS2D &operator = (const MagicVar &);                   // assign to UTL_VOID, etc.
        BasicEnumS2D &operator = (int);                                // equal
        BasicEnumS2D &operator = (const BasicEnumS &);                 // equal
        BasicEnumS2D &operator = (const BasicEnumS2D &);               // equal
        BasicEnumS2D &operator |= (int);                               // or equal
        BasicEnumS2D &operator |= (const BasicEnumS &);                // or equal
        BasicEnumS2D &operator |= (const BasicEnumS2D &);              // or equal
        BasicEnumS2D &operator &= (int);                               // and equal
        BasicEnumS2D &operator &= (const BasicEnumS &);                // and equal
        BasicEnumS2D &operator &= (const BasicEnumS2D &);              // and equal
        BasicEnumS2D &operator ^= (int);                               // xor equal
        BasicEnumS2D &operator ^= (const BasicEnumS &);                // xor equal
        BasicEnumS2D &operator ^= (const BasicEnumS2D &);              // xor equal
        BasicEnumS2D &operator <<= (unsigned int);                     // shift left equal
        BasicEnumS2D &operator >>= (unsigned int);                     // shift right equal
        // Casting operators
        operator const IntS2D () const;                                // get an Int array back
        // operator const UnsignedS2D () const;                           // get an Unsigned array back
        // Services
        int GetScalarValue() const;                                    // return single value if configured as a SV_SCALAR_S

        StringS GetEnumName() const;                                   // Get the contained enum name

        // get a slice of the major dimension
        BasicEnumS2D Slice(int start, int end) const;            // readable version
        BasicEnumS2DRef Slice(int start, int end);                        // read - write version
        // get the size of a specified dimension, 1 or 2 or 0 for the total size
        int GetSize(int dim = 0) const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int dim1, int dim2, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resize or
        // initialize new cells with val on realloc.
        void Resize(int dim1, int dim2, int val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(const std::type_info &, int dim1, int dim2, int val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(const std::type_info &, int dim1, int dim2, const BasicEnumS &, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(int dim, int size, int val, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(const std::type_info &, int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(const std::type_info &, int dim, int size, const BasicEnumS &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWBasicEnumS2DIter Begin();                              // read / write version
        const RBasicEnumS2DIter Begin() const;                         // read only version
        // Get an instance of a reverse iterator for this array
        const RWBasicEnumS2DIter RBegin();                             // read / write version
        const RBasicEnumS2DIter RBegin() const;                        // read only version
        // returns true if value is equal in any element.
        bool AnyEqual(int) const;
        bool AnyEqual(const BasicEnumS &) const;
        bool AnyEqual(const BasicEnumS2D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(int) const;
        bool AllNotEqual(const BasicEnumS &) const;
        bool AllNotEqual(const BasicEnumS2D &) const;
        // returns true if value is less in any element.
        bool AnyLess(int) const;
        bool AnyLess(const BasicEnumS &) const;
        bool AnyLess(const BasicEnumS2D &) const;
        // returns true if value is less or equal in any element.
        bool AnyLessOrEqual(int) const;
        bool AnyLessOrEqual(const BasicEnumS &) const;
        bool AnyLessOrEqual(const BasicEnumS2D &) const;
        // returns true if value is greater in any element.
        bool AnyGreater(int) const;
        bool AnyGreater(const BasicEnumS &) const;
        bool AnyGreater(const BasicEnumS2D &) const;
        // returns true if value is greater or equal in any element.
        bool AnyGreaterOrEqual(int) const;
        bool AnyGreaterOrEqual(const BasicEnumS &) const;
        bool AnyGreaterOrEqual(const BasicEnumS2D &) const;
        // returns array of bool representing the test 
        // for equal per index
        const BoolS2D Equal(int) const;
        const BoolS2D Equal(const BasicEnumS &) const;
        const BoolS2D Equal(const BasicEnumS2D &) const;
        // returns array of bool representing the test 
        // for not equal per index
        const BoolS2D NotEqual(int) const;
        const BoolS2D NotEqual(const BasicEnumS &) const;
        const BoolS2D NotEqual(const BasicEnumS2D &) const;
        // returns array of bool representing the test 
        // for less than per index
        const BoolS2D Less(int) const;
        const BoolS2D Less(const BasicEnumS &) const;
        const BoolS2D Less(const BasicEnumS2D &) const;
        // returns array of bool representing the test 
        // for less than or equal per index
        const BoolS2D LessOrEqual(int) const;
        const BoolS2D LessOrEqual(const BasicEnumS &) const;
        const BoolS2D LessOrEqual(const BasicEnumS2D &) const;
        // returns array of bool representing the test 
        // for greater than per index
        const BoolS2D Greater(int) const;
        const BoolS2D Greater(const BasicEnumS &) const;
        const BoolS2D Greater(const BasicEnumS2D &) const;
        // returns array of bool representing the test 
        // for greater than or equal per index
        const BoolS2D GreaterOrEqual(int) const;
        const BoolS2D GreaterOrEqual(const BasicEnumS &) const;
        const BoolS2D GreaterOrEqual(const BasicEnumS2D &) const;


        // The following methods are provided because the compiler defines
        // constant values without a decimal as an int which would normally 
        // require the user to cast the constant value. Example: (double)10. 
        // These inline methods do the cast for the user without any incurred 
        // performance.
        const BasicEnumS2D operator << (int v1) const
        {
            return operator << ((unsigned int)v1);
        }
        const BasicEnumS2D operator >> (int v1) const
        {
            return operator >> ((unsigned int)v1);
        }
        BasicEnumS2D &operator <<= (int v1)
        {
            return operator <<= ((unsigned int)v1);
        }
        BasicEnumS2D &operator >>= (int v1)
        {
            return operator >>= ((unsigned int)v1);
        }

        friend class RWBasicEnumS2DIter;
        friend class RBasicEnumS2DIter;
        typedef int type;
        static const SV_TYPE  TYPE = SV_ENUM;
        static const SV_CONFIG CFG = SV_ARRAY_S2D;
    protected:
        template<typename> friend class EnumS2D;
        void CResize(const std::type_info &, size_t, size_t, const int *);
        explicit BasicEnumS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };

    // ***************************************************************************** 
    // BasicEnumM2D class

    class BasicEnumM2D : public BasicVar
    {
    public:
        // Administration
        BasicEnumM2D();                                                // default constructor
        explicit BasicEnumM2D(const std::type_info &, int dim1, int dim2);    // initialization constructor, size only
        explicit BasicEnumM2D(const std::type_info &, int dim1, int dim2, int val);    // initialization constructor, size and default
        explicit BasicEnumM2D(const std::type_info &, int dim1, int dim2, const BasicEnumM &);    // initialization constructor, size and default
        explicit BasicEnumM2D(const std::type_info &, const BasicEnumS2D &);    // initialization constructor, default
        explicit BasicEnumM2D(const std::type_info &, const BasicEnumM1D &);    // construct from M1D
        explicit BasicEnumM2D(const MagicVar &);                                // initialize with UTL_VOID, etc.
        BasicEnumM2D(const std::type_info &, const BasicEnumM2D &);    // copy constructor with std::type_info
        BasicEnumM2D(const BasicEnumM2D &);                            // copy constructor
        BasicEnumM2D(const std::type_info &, size_t, size_t, const int *);    // Static C array constructor
        ~BasicEnumM2D();                                               // destructor

        // Special operators
        const BasicEnumM1D operator [] (int) const;                    // read a location
        BasicEnumS2DRef operator [] (SITE);                              // read or write a site
        const BasicEnumS2D operator [] (SITE) const;                   // read a site
        // Bitwise operators
        const BasicEnumM2D operator | (int) const;                     // or
        const BasicEnumM2D operator | (const BasicEnumM &) const;      // or
        const BasicEnumM2D operator | (const BasicEnumM2D &) const;    // or
        const BasicEnumM2D operator & (int) const;                     // and
        const BasicEnumM2D operator & (const BasicEnumM &) const;      // and
        const BasicEnumM2D operator & (const BasicEnumM2D &) const;    // and
        const BasicEnumM2D operator ^ (int) const;                     // xor
        const BasicEnumM2D operator ^ (const BasicEnumM &) const;      // xor
        const BasicEnumM2D operator ^ (const BasicEnumM2D &) const;    // xor
        const BasicEnumM2D operator << (unsigned int) const;           // left shift
        const BasicEnumM2D operator >> (unsigned int) const;           // right shift
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (int) const;                                  // logical equal
        bool operator == (const BasicEnumM &) const;                   // logical equal
        bool operator == (const BasicEnumM2D &) const;                 // logical equal
        bool operator != (int) const;                                  // logical not equal
        bool operator != (const BasicEnumM &) const;                   // logical not equal
        bool operator != (const BasicEnumM2D &) const;                 // logical not equal
        bool operator < (int) const;                                   // logical less than
        bool operator < (const BasicEnumM &) const;                    // logical less than
        bool operator < (const BasicEnumM2D &) const;                  // logical less than
        bool operator <= (int) const;                                  // logical less than or equal
        bool operator <= (const BasicEnumM &) const;                   // logical less than or equal
        bool operator <= (const BasicEnumM2D &) const;                 // logical less than or equal
        bool operator > (int) const;                                   // logical greater than
        bool operator > (const BasicEnumM &) const;                    // logical greater than
        bool operator > (const BasicEnumM2D &) const;                  // logical greater than
        bool operator >= (int) const;                                  // logical greater than or equal
        bool operator >= (const BasicEnumM &) const;                   // logical greater than or equal
        bool operator >= (const BasicEnumM2D &) const;                 // logical greater than or equal
        // Assignment operators
        BasicEnumM2D &operator = (const MagicVar &);                   // assign to UTL_VOID, etc.
        BasicEnumM2D &operator = (int);                                // equal
        BasicEnumM2D &operator = (const BasicEnumM &);                 // equal
        BasicEnumM2D &operator = (const BasicEnumM2D &);               // equal
        BasicEnumM2D &operator = (const BasicEnumM1D &);               // equal
        BasicEnumM2D &operator |= (int);                               // or equal
        BasicEnumM2D &operator |= (const BasicEnumM &);                // or equal
        BasicEnumM2D &operator |= (const BasicEnumM2D &);              // or equal
        BasicEnumM2D &operator &= (int);                               // and equal
        BasicEnumM2D &operator &= (const BasicEnumM &);                // and equal
        BasicEnumM2D &operator &= (const BasicEnumM2D &);              // and equal
        BasicEnumM2D &operator ^= (int);                               // xor equal
        BasicEnumM2D &operator ^= (const BasicEnumM &);                // xor equal
        BasicEnumM2D &operator ^= (const BasicEnumM2D &);              // xor equal
        BasicEnumM2D &operator <<= (unsigned int);                     // shift left equal
        BasicEnumM2D &operator >>= (unsigned int);                     // shift right equal
        // Casting operators
        operator const IntM2D () const;                                // get an Int array back
        // operator const UnsignedM2D () const;                           // get an Unsigned array back
        // Services
        int GetScalarValue() const;                                    // return single value if configured as a SV_SCALAR_S

        StringS GetEnumName() const;                                   // Get the contained enum name

                                                                       // get a slice of the major dimension
        // readable version
        BasicEnumM2D Slice(int start, int end) const;
        BasicEnumM2D Slice(const IntM & start, const IntM & end) const;
        // read - write version
        BasicEnumM2DRef Slice(int start, int end);
        BasicEnumM2DRef Slice(const IntM & start, const IntM & end);
        // get the size of a specified dimension, 1 or 2 or 0 for the total size
        int GetSize(int dim = 0) const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int dim1, int dim2, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resize or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int dim1, int dim2, int val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(const std::type_info &, int dim1, int dim2, const BasicEnumM &val, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(const std::type_info &, int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(const std::type_info &, int dim, int size, const BasicEnumS &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // returns true if value is equal in any element.
        void SetValue(int index, const BasicEnumM1D &);
        // returns true if value is equal in any element.
        void SetValue(int index1, int index2, const BasicEnumM &);
        // returns true if value is equal in any element.
        bool AnyEqual(int) const;
        bool AnyEqual(const BasicEnumM &) const;
        bool AnyEqual(const BasicEnumM2D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(int) const;
        bool AllNotEqual(const BasicEnumM &) const;
        bool AllNotEqual(const BasicEnumM2D &) const;
        // returns true if value is less in any element.
        bool AnyLess(int) const;
        bool AnyLess(const BasicEnumM &) const;
        bool AnyLess(const BasicEnumM2D &) const;
        // returns true if value is less or equal in any element.
        bool AnyLessOrEqual(int) const;
        bool AnyLessOrEqual(const BasicEnumM &) const;
        bool AnyLessOrEqual(const BasicEnumM2D &) const;
        // returns true if value is greater in any element.
        bool AnyGreater(int) const;
        bool AnyGreater(const BasicEnumM &) const;
        bool AnyGreater(const BasicEnumM2D &) const;
        // returns true if value is greater or equal in any element.
        bool AnyGreaterOrEqual(int) const;
        bool AnyGreaterOrEqual(const BasicEnumM &) const;
        bool AnyGreaterOrEqual(const BasicEnumM2D &) const;
        // returns array of bool representing the test 
        // for equal per index
        const BoolM2D Equal(int) const;
        const BoolM2D Equal(const BasicEnumM &) const;
        const BoolM2D Equal(const BasicEnumM2D &) const;
        // returns array of bool representing the test 
        // for not equal per index
        const BoolM2D NotEqual(int) const;
        const BoolM2D NotEqual(const BasicEnumM &) const;
        const BoolM2D NotEqual(const BasicEnumM2D &) const;
        // returns array of bool representing the test 
        // for less than per index
        const BoolM2D Less(int) const;
        const BoolM2D Less(const BasicEnumM &) const;
        const BoolM2D Less(const BasicEnumM2D &) const;
        // returns array of bool representing the test 
        // for less than or equal per index
        const BoolM2D LessOrEqual(int) const;
        const BoolM2D LessOrEqual(const BasicEnumM &) const;
        const BoolM2D LessOrEqual(const BasicEnumM2D &) const;
        // returns array of bool representing the test 
        // for greater than per index
        const BoolM2D Greater(int) const;
        const BoolM2D Greater(const BasicEnumM &) const;
        const BoolM2D Greater(const BasicEnumM2D &) const;
        // returns array of bool representing the test 
        // for greater than or equal per index
        const BoolM2D GreaterOrEqual(int) const;
        const BoolM2D GreaterOrEqual(const BasicEnumM &) const;
        const BoolM2D GreaterOrEqual(const BasicEnumM2D &) const;


        // The following methods are provided because the compiler defines
        // constant values without a decimal as an int which would normally 
        // require the user to cast the constant value. Example: (double)10. 
        // These inline methods do the cast for the user without any incurred 
        // performance.
        const BasicEnumM2D operator << (int v1) const
        {
            return operator << ((unsigned int)v1);
        }
        const BasicEnumM2D operator >> (int v1) const
        {
            return operator >> ((unsigned int)v1);
        }
        BasicEnumM2D &operator <<= (int v1)
        {
            return operator <<= ((unsigned int)v1);
        }
        BasicEnumM2D &operator >>= (int v1)
        {
            return operator >>= ((unsigned int)v1);
        }

        // assigns all loaded site values of the specified
        // variable to this variable. Normal operation is
        // on active sites.
        void LoadedSitesAssign(const BasicEnumM2D &);

        typedef int type;
        static const SV_TYPE  TYPE = SV_ENUM;
        static const SV_CONFIG CFG = SV_ARRAY_M2D;
    protected:
        template<typename> friend class EnumM2D;
        void CResize(const std::type_info &, size_t, size_t, const int *);
        explicit BasicEnumM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };

    // ***************************************************************************** 
    // RWBasicEnumS3DIter class - Read / Write data iterator class for BasicEnumS3D class.

    class BasicEnumS3D;                                                // forward reference

    class RWBasicEnumS3DIter
    {
    public:
        RWBasicEnumS3DIter();
        RWBasicEnumS3DIter(const RWBasicEnumS3DIter &);
        ~RWBasicEnumS3DIter();
        // Traversal operators
        RWBasicEnumS3DIter &operator ++ ();
        RWBasicEnumS3DIter &operator += (int);
        RWBasicEnumS3DIter &operator -- ();
        RWBasicEnumS3DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWBasicEnumS3DIter &) const;
        bool operator != (const RWBasicEnumS3DIter &) const;
        // Assignment operators
        RWBasicEnumS3DIter &operator = (const RWBasicEnumS3DIter &);   // copy another iterator
        RWBasicEnumS3DIter &operator = (BasicEnumS3D &);               // iterator for read / write
        // Dref operator
        BasicEnumS2D &operator * ();                                   // access for read / write
        const BasicEnumS2D &operator * () const;                       // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // ***************************************************************************** 
    // REnumS3DIter class - Read only data iterator class for EnumS3D class.

    class RBasicEnumS3DIter
    {
    public:
        RBasicEnumS3DIter();
        RBasicEnumS3DIter(const RBasicEnumS3DIter &);
        RBasicEnumS3DIter(const RWBasicEnumS3DIter &);
        ~RBasicEnumS3DIter();
        // Traversal operators
        RBasicEnumS3DIter &operator ++ ();
        RBasicEnumS3DIter &operator += (int);
        RBasicEnumS3DIter &operator -- ();
        RBasicEnumS3DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RBasicEnumS3DIter &) const;
        bool operator != (const RBasicEnumS3DIter &) const;
        // Assignment operators
        RBasicEnumS3DIter &operator = (const RBasicEnumS3DIter &);     // copy another iterator
        RBasicEnumS3DIter &operator = (const RWBasicEnumS3DIter &);    // copy another iterator
        RBasicEnumS3DIter &operator = (const BasicEnumS3D &);          // iterator for read / write
        // Dref operator
        const BasicEnumS2D & operator * () const;                      // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // ***************************************************************************** 
    // BasicEnumS3D class

    class BasicEnumS3D : public BasicVar
    {
    public:
        // Administration
        BasicEnumS3D();                                                // default constructor
        explicit BasicEnumS3D(const std::type_info &, int dim1, int dim2, int dim3);    // initialization constructor, size only
        explicit BasicEnumS3D(const std::type_info &, int dim1, int dim2, int dim3, int val);    // initialization constructor, size and default
        explicit BasicEnumS3D(const MagicVar &);                                // initialize with UTL_VOID, etc.
        BasicEnumS3D(const std::type_info &, const BasicEnumS3D &);    // copy constructor with std::type_info
        BasicEnumS3D(const BasicEnumS3D &);                            // copy constructor
        BasicEnumS3D(const std::type_info &, size_t, size_t, size_t, const int *);    // Static C array constructor
        ~BasicEnumS3D();                                               // destructor

        // Special operators
        BasicEnumS2DRef operator [] (int);                                // read or write a location
        const BasicEnumS2D operator [] (int) const;                    // read a location
        // Bitwise operators
        const BasicEnumS3D operator | (int) const;                     // or
        const BasicEnumS3D operator | (const BasicEnumS3D &) const;    // or
        const BasicEnumS3D operator & (int) const;                     // and
        const BasicEnumS3D operator & (const BasicEnumS3D &) const;    // and
        const BasicEnumS3D operator ^ (int) const;                     // xor
        const BasicEnumS3D operator ^ (const BasicEnumS3D &) const;    // xor
        const BasicEnumS3D operator << (unsigned int) const;           // left shift
        const BasicEnumS3D operator >> (unsigned int) const;           // right shift
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (int) const;                                  // logical equal
        bool operator == (const BasicEnumS &) const;                   // logical equal
        bool operator == (const BasicEnumS3D &) const;                 // logical equal
        bool operator != (int) const;                                  // logical not equal
        bool operator != (const BasicEnumS &) const;                   // logical not equal
        bool operator != (const BasicEnumS3D &) const;                 // logical not equal
        bool operator < (int) const;                                   // logical less than
        bool operator < (const BasicEnumS &) const;                    // logical less than
        bool operator < (const BasicEnumS3D &) const;                  // logical less than
        bool operator <= (int) const;                                  // logical less than or equal
        bool operator <= (const BasicEnumS &) const;                   // logical less than or equal
        bool operator <= (const BasicEnumS3D &) const;                 // logical less than or equal
        bool operator > (int) const;                                   // logical greater than
        bool operator > (const BasicEnumS &) const;                    // logical greater than
        bool operator > (const BasicEnumS3D &) const;                  // logical greater than
        bool operator >= (int) const;                                  // logical greater than or equal
        bool operator >= (const BasicEnumS &) const;                   // logical greater than or equal
        bool operator >= (const BasicEnumS3D &) const;                 // logical greater than or equal
        // Assignment operators
        BasicEnumS3D &operator = (const MagicVar &);                   // assign to UTL_VOID, etc.
        BasicEnumS3D &operator = (int);                                // equal
        BasicEnumS3D &operator = (const BasicEnumS &);                 // equal
        BasicEnumS3D &operator = (const BasicEnumS3D &);               // equal
        BasicEnumS3D &operator |= (int);                               // or equal
        BasicEnumS3D &operator |= (const BasicEnumS &);                // or equal
        BasicEnumS3D &operator |= (const BasicEnumS3D &);              // or equal
        BasicEnumS3D &operator &= (int);                               // and equal
        BasicEnumS3D &operator &= (const BasicEnumS &);                // and equal
        BasicEnumS3D &operator &= (const BasicEnumS3D &);              // and equal
        BasicEnumS3D &operator ^= (int);                               // xor equal
        BasicEnumS3D &operator ^= (const BasicEnumS &);                // xor equal
        BasicEnumS3D &operator ^= (const BasicEnumS3D &);              // xor equal
        BasicEnumS3D &operator <<= (unsigned int);                     // shift left equal
        BasicEnumS3D &operator >>= (unsigned int);                     // shift right equal
        // Casting operators
        operator const IntS3D () const;                                // get an Int array back
        // operator const UnsignedS3D () const;                           // get an Unsigned array back
        // Services
        int GetScalarValue() const;                                    // return single value if configured as a SV_SCALAR_S

        StringS GetEnumName() const;                                   // Get the contained enum name

        // get a slice of the major dimension
        BasicEnumS3D Slice(int start, int end) const;            // readable version
        BasicEnumS3DRef Slice(int start, int end);                        // read - write version
        // get the size of a specified dimension, 1 or 2 or 0 for the total size
        int GetSize(int dim = 0) const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int dim1, int dim2, int dim3, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resize or
        // initialize new cells with val on realloc.
        void Resize(int dim1, int dim2, int dim3, int val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(const std::type_info &, int dim1, int dim2, int dim3, int val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(const std::type_info &, int dim1, int dim2, int dim3, const BasicEnumS &, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(int dim, int size, int val, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(const std::type_info &, int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(const std::type_info &, int dim, int size, const BasicEnumS &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWBasicEnumS3DIter Begin();                              // read / write version
        const RBasicEnumS3DIter Begin() const;                         // read only version
        // Get an instance of a reverse iterator for this array
        const RWBasicEnumS3DIter RBegin();                             // read / write version
        const RBasicEnumS3DIter RBegin() const;                        // read only version
        // returns true if value is equal in any element.
        bool AnyEqual(int) const;
        bool AnyEqual(const BasicEnumS &) const;
        bool AnyEqual(const BasicEnumS3D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(int) const;
        bool AllNotEqual(const BasicEnumS &) const;
        bool AllNotEqual(const BasicEnumS3D &) const;
        // returns true if value is less in any element.
        bool AnyLess(int) const;
        bool AnyLess(const BasicEnumS &) const;
        bool AnyLess(const BasicEnumS3D &) const;
        // returns true if value is less or equal in any element.
        bool AnyLessOrEqual(int) const;
        bool AnyLessOrEqual(const BasicEnumS &) const;
        bool AnyLessOrEqual(const BasicEnumS3D &) const;
        // returns true if value is greater in any element.
        bool AnyGreater(int) const;
        bool AnyGreater(const BasicEnumS &) const;
        bool AnyGreater(const BasicEnumS3D &) const;
        // returns true if value is greater or equal in any element.
        bool AnyGreaterOrEqual(int) const;
        bool AnyGreaterOrEqual(const BasicEnumS &) const;
        bool AnyGreaterOrEqual(const BasicEnumS3D &) const;
        // returns array of bool representing the test 
        // for equal per index
        const BoolS3D Equal(int) const;
        const BoolS3D Equal(const BasicEnumS &) const;
        const BoolS3D Equal(const BasicEnumS3D &) const;
        // returns array of bool representing the test 
        // for not equal per index
        const BoolS3D NotEqual(int) const;
        const BoolS3D NotEqual(const BasicEnumS &) const;
        const BoolS3D NotEqual(const BasicEnumS3D &) const;
        // returns array of bool representing the test 
        // for less than per index
        const BoolS3D Less(int) const;
        const BoolS3D Less(const BasicEnumS &) const;
        const BoolS3D Less(const BasicEnumS3D &) const;
        // returns array of bool representing the test 
        // for less than or equal per index
        const BoolS3D LessOrEqual(int) const;
        const BoolS3D LessOrEqual(const BasicEnumS &) const;
        const BoolS3D LessOrEqual(const BasicEnumS3D &) const;
        // returns array of bool representing the test 
        // for greater than per index
        const BoolS3D Greater(int) const;
        const BoolS3D Greater(const BasicEnumS &) const;
        const BoolS3D Greater(const BasicEnumS3D &) const;
        // returns array of bool representing the test 
        // for greater than or equal per index
        const BoolS3D GreaterOrEqual(int) const;
        const BoolS3D GreaterOrEqual(const BasicEnumS &) const;
        const BoolS3D GreaterOrEqual(const BasicEnumS3D &) const;


        // The following methods are provided because the compiler defines
        // constant values without a decimal as an int which would normally 
        // require the user to cast the constant value. Example: (double)10. 
        // These inline methods do the cast for the user without any incurred 
        // performance.
        const BasicEnumS3D operator << (int v1) const
        {
            return operator << ((unsigned int)v1);
        }
        const BasicEnumS3D operator >> (int v1) const
        {
            return operator >> ((unsigned int)v1);
        }
        BasicEnumS3D &operator <<= (int v1)
        {
            return operator <<= ((unsigned int)v1);
        }
        BasicEnumS3D &operator >>= (int v1)
        {
            return operator >>= ((unsigned int)v1);
        }

        friend class RWBasicEnumS3DIter;
        friend class RBasicEnumS3DIter;

        typedef int type;
        static const SV_TYPE  TYPE = SV_ENUM;
        static const SV_CONFIG CFG = SV_ARRAY_S3D;
    protected:
        template<typename> friend class EnumS3D;
        void CResize(const std::type_info &, size_t, size_t, size_t, const int *);
        explicit BasicEnumS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };

    // ***************************************************************************** 
    // BasicEnumM3D class

    class BasicEnumM3D : public BasicVar
    {
    public:
        // Administration
        BasicEnumM3D();                                                // default constructor
        explicit BasicEnumM3D(const std::type_info &, int dim1, int dim2, int dim3);    // initialization constructor, size only
        explicit BasicEnumM3D(const std::type_info &, int dim1, int dim2, int dim3, int val);    // initialization constructor, size and default
        explicit BasicEnumM3D(const std::type_info &, int dim1, int dim2, int dim3, const BasicEnumM &);    // initialization constructor, size and default
        explicit BasicEnumM3D(const std::type_info &, const BasicEnumS3D &);    // initialization constructor, default
        explicit BasicEnumM3D(const std::type_info &, const BasicEnumM2D &);    // construct from M2D
        explicit BasicEnumM3D(const MagicVar &);                                // initialize with UTL_VOID, etc.
        BasicEnumM3D(const std::type_info &, const BasicEnumM3D &);    // copy constructor with std::type_info
        BasicEnumM3D(const BasicEnumM3D &);                            // copy constructor
        BasicEnumM3D(const std::type_info &, size_t, size_t, size_t, const int *);    // Static C array constructor
        ~BasicEnumM3D();                                               // destructor

        // Special operators
        const BasicEnumM2D operator [] (int) const;                    // read a location
        BasicEnumS3DRef operator [] (SITE);                              // read or write a site
        const BasicEnumS3D operator [] (SITE) const;                   // read a site
        // Bitwise operators
        const BasicEnumM3D operator | (int) const;                     // or
        const BasicEnumM3D operator | (const BasicEnumM &) const;      // or
        const BasicEnumM3D operator | (const BasicEnumM3D &) const;    // or
        const BasicEnumM3D operator & (int) const;                     // and
        const BasicEnumM3D operator & (const BasicEnumM &) const;      // and
        const BasicEnumM3D operator & (const BasicEnumM3D &) const;    // and
        const BasicEnumM3D operator ^ (int) const;                     // xor
        const BasicEnumM3D operator ^ (const BasicEnumM &) const;      // xor
        const BasicEnumM3D operator ^ (const BasicEnumM3D &) const;    // xor
        const BasicEnumM3D operator << (unsigned int) const;           // left shift
        const BasicEnumM3D operator >> (unsigned int) const;           // right shift
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (int) const;                                  // logical equal
        bool operator == (const BasicEnumM &) const;                   // logical equal
        bool operator == (const BasicEnumM3D &) const;                 // logical equal
        bool operator != (int) const;                                  // logical not equal
        bool operator != (const BasicEnumM &) const;                   // logical not equal
        bool operator != (const BasicEnumM3D &) const;                 // logical not equal
        bool operator < (int) const;                                   // logical less than
        bool operator < (const BasicEnumM &) const;                    // logical less than
        bool operator < (const BasicEnumM3D &) const;                  // logical less than
        bool operator <= (int) const;                                  // logical less than or equal
        bool operator <= (const BasicEnumM &) const;                   // logical less than or equal
        bool operator <= (const BasicEnumM3D &) const;                 // logical less than or equal
        bool operator > (int) const;                                   // logical greater than
        bool operator > (const BasicEnumM &) const;                    // logical greater than
        bool operator > (const BasicEnumM3D &) const;                  // logical greater than
        bool operator >= (int) const;                                  // logical greater than or equal
        bool operator >= (const BasicEnumM &) const;                   // logical greater than or equal
        bool operator >= (const BasicEnumM3D &) const;                 // logical greater than or equal
        // Assignment operators
        BasicEnumM3D &operator = (const MagicVar &);                   // assign to UTL_VOID, etc.
        BasicEnumM3D &operator = (int);                                // equal
        BasicEnumM3D &operator = (const BasicEnumM &);                 // equal
        BasicEnumM3D &operator = (const BasicEnumM3D &);               // equal
        BasicEnumM3D &operator = (const BasicEnumM2D &);               // equal
        BasicEnumM3D &operator |= (int);                               // or equal
        BasicEnumM3D &operator |= (const BasicEnumM &);                // or equal
        BasicEnumM3D &operator |= (const BasicEnumM3D &);              // or equal
        BasicEnumM3D &operator &= (int);                               // and equal
        BasicEnumM3D &operator &= (const BasicEnumM &);                // and equal
        BasicEnumM3D &operator &= (const BasicEnumM3D &);              // and equal
        BasicEnumM3D &operator ^= (int);                               // xor equal
        BasicEnumM3D &operator ^= (const BasicEnumM &);                // xor equal
        BasicEnumM3D &operator ^= (const BasicEnumM3D &);              // xor equal
        BasicEnumM3D &operator <<= (unsigned int);                     // shift left equal
        BasicEnumM3D &operator >>= (unsigned int);                     // shift right equal
        // Casting operators
        operator const IntM3D () const;                                // get an Int array back
        // operator const UnsignedM3D () const;                           // get an Unsigned array back
        // Services
        int GetScalarValue() const;                                    // return single value if configured as a SV_SCALAR_S

        StringS GetEnumName() const;                                   // Get the contained enum name

                                                                       // get a slice of the major dimension
        // readable version
        BasicEnumM3D Slice(int start, int end) const;
        BasicEnumM3D Slice(const IntM & start, const IntM & end) const;
        // read - write version
        BasicEnumM3DRef Slice(int start, int end);
        BasicEnumM3DRef Slice(const IntM & start, const IntM & end);
        // get the size of a specified dimension, 1 or 2 or 0 for the total size
        int GetSize(int dim = 0) const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int dim1, int dim2, int dim3, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resize or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int dim1, int dim2, int dim3, int val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(const std::type_info &, int dim1, int dim2, int dim3, const BasicEnumM &val, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(const std::type_info &, int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        void ResizeDimension(const std::type_info &, int dim, int size, const BasicEnumS &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // returns true if value is equal in any element.
        void SetValue(int index, const BasicEnumM2D &);
        // returns true if value is equal in any element.
        void SetValue(int index2, int index1, const BasicEnumM1D &);
        // returns true if value is equal in any element.
        void SetValue(int index3, int index2, int index1, const BasicEnumM &);
        // returns true if value is equal in any element.
        bool AnyEqual(int) const;
        bool AnyEqual(const BasicEnumM &) const;
        bool AnyEqual(const BasicEnumM3D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(int) const;
        bool AllNotEqual(const BasicEnumM &) const;
        bool AllNotEqual(const BasicEnumM3D &) const;
        // returns true if value is less in any element.
        bool AnyLess(int) const;
        bool AnyLess(const BasicEnumM &) const;
        bool AnyLess(const BasicEnumM3D &) const;
        // returns true if value is less or equal in any element.
        bool AnyLessOrEqual(int) const;
        bool AnyLessOrEqual(const BasicEnumM &) const;
        bool AnyLessOrEqual(const BasicEnumM3D &) const;
        // returns true if value is greater in any element.
        bool AnyGreater(int) const;
        bool AnyGreater(const BasicEnumM &) const;
        bool AnyGreater(const BasicEnumM3D &) const;
        // returns true if value is greater or equal in any element.
        bool AnyGreaterOrEqual(int) const;
        bool AnyGreaterOrEqual(const BasicEnumM &) const;
        bool AnyGreaterOrEqual(const BasicEnumM3D &) const;
        // returns array of bool representing the test 
        // for equal per index
        const BoolM3D Equal(int) const;
        const BoolM3D Equal(const BasicEnumM &) const;
        const BoolM3D Equal(const BasicEnumM3D &) const;
        // returns array of bool representing the test 
        // for not equal per index
        const BoolM3D NotEqual(int) const;
        const BoolM3D NotEqual(const BasicEnumM &) const;
        const BoolM3D NotEqual(const BasicEnumM3D &) const;
        // returns array of bool representing the test 
        // for less than per index
        const BoolM3D Less(int) const;
        const BoolM3D Less(const BasicEnumM &) const;
        const BoolM3D Less(const BasicEnumM3D &) const;
        // returns array of bool representing the test 
        // for less than or equal per index
        const BoolM3D LessOrEqual(int) const;
        const BoolM3D LessOrEqual(const BasicEnumM &) const;
        const BoolM3D LessOrEqual(const BasicEnumM3D &) const;
        // returns array of bool representing the test 
        // for greater than per index
        const BoolM3D Greater(int) const;
        const BoolM3D Greater(const BasicEnumM &) const;
        const BoolM3D Greater(const BasicEnumM3D &) const;
        // returns array of bool representing the test 
        // for greater than or equal per index
        const BoolM3D GreaterOrEqual(int) const;
        const BoolM3D GreaterOrEqual(const BasicEnumM &) const;
        const BoolM3D GreaterOrEqual(const BasicEnumM3D &) const;


        // The following methods are provided because the compiler defines
        // constant values without a decimal as an int which would normally 
        // require the user to cast the constant value. Example: (double)10. 
        // These inline methods do the cast for the user without any incurred 
        // performance.
        const BasicEnumM3D operator << (int v1) const
        {
            return operator << ((unsigned int)v1);
        }
        const BasicEnumM3D operator >> (int v1) const
        {
            return operator >> ((unsigned int)v1);
        }
        BasicEnumM3D &operator <<= (int v1)
        {
            return operator <<= ((unsigned int)v1);
        }
        BasicEnumM3D &operator >>= (int v1)
        {
            return operator >>= ((unsigned int)v1);
        }

        // assigns all loaded site values of the specified
        // variable to this variable. Normal operation is
        // on active sites.
        void LoadedSitesAssign(const BasicEnumM3D &);

        typedef int type;
        static const SV_TYPE  TYPE = SV_ENUM;
        static const SV_CONFIG CFG = SV_ARRAY_M3D;
    protected:
        template<typename> friend class EnumM3D;
        void CResize(const std::type_info &, size_t, size_t, size_t, const int *);
        explicit BasicEnumM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };

    // ***************************************************************************** 
    // BasicEnumSLIter class - iterator class for BasicEnumSL class

    class BasicEnumSLIter
    {
    public:
        BasicEnumSLIter();
        BasicEnumSLIter(const BasicEnumSLIter &);
        ~BasicEnumSLIter();
        // Traversal operators
        BasicEnumSLIter &operator ++ ();
        BasicEnumSLIter &operator += (int);
        BasicEnumSLIter &operator -- ();
        BasicEnumSLIter &operator -= (int);
        // Comparison operators
        bool operator == (const BasicEnumSLIter &) const;
        bool operator != (const BasicEnumSLIter &) const;
        // Assignment operators
        BasicEnumSLIter &operator = (const BasicEnumSLIter &);         // copy another iterator
        BasicEnumSLIter &operator = (BasicEnumSL &);                   // iterator for read / write
        BasicEnumSLIter &operator = (const BasicEnumSL &);             // iterator for read only
        // Dref operator
        int &operator * ();                                            // access for read / write
        int operator * () const;                                       // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // ***************************************************************************** 
    // BasicEnumSL class

    class BasicEnumSL : public BasicVar
    {
    public:
        // Administration
        BasicEnumSL();
        explicit BasicEnumSL(const std::type_info&, int size = 0);     // default and initialization constructor, size only
        explicit BasicEnumSL(const std::type_info&, int size, int val);    // initialization constructor, size and default
        explicit BasicEnumSL(const MagicVar &);                                 // initialize with UTL_VOID, etc.
        BasicEnumSL(const std::type_info &, const BasicEnumSL &);      // copy constructor with std::type_info
        BasicEnumSL(const BasicEnumSL &);                              // copy constructor
        ~BasicEnumSL();                                                // destructor
        // Special operators
        int &operator [] (int index);                                  // read write access
        int operator [] (int index) const;                             // read only
        // List operators
        const BasicEnumSL operator + (int) const;                      // add number to end of copied list
        const BasicEnumSL operator + (const BasicEnumSL &) const;      // add specified list to end copied of list
        const BasicEnumSL operator - (int) const;                      // remove number from list
        const BasicEnumSL operator - (const BasicEnumSL &) const;      // remove specified list from list
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (int) const;                                  // equal, all values equal
        bool operator == (const BasicEnumSL &) const;                  // equal
        bool operator != (int) const;                                  // not equal, all values not equal
        bool operator != (const BasicEnumSL &) const;                  // not equal
        bool operator < (int) const;                                   // less than, all values less
        bool operator < (const BasicEnumSL &) const;                   // less than
        bool operator <= (int) const;                                  // less than or equal, all value less or equal
        bool operator <= (const BasicEnumSL &) const;                  // less than or equal
        bool operator > (int) const;                                   // greater than, all values greater than
        bool operator > (const BasicEnumSL &) const;                   // greater than
        bool operator >= (int) const;                                  // greater than or equal, all values greater or equal
        bool operator >= (const BasicEnumSL &) const;                  // logical greater than or equal
        // Assignment operators
        BasicEnumSL &operator = (const MagicVar &);                    // assign to UTL_VOID, etc.
        BasicEnumSL &operator = (int);                                 // all elements equal
        //BasicEnumSL &operator = (const BasicEnumS &);		// all elements equal
        BasicEnumSL &operator = (const BasicEnumSL &);                 // equal
        BasicEnumSL &operator += (int);                                // add number to end of list
        //BasicEnumSL &operator += (const BasicEnumS &);			// add number to end of list
        BasicEnumSL &operator += (const BasicEnumSL &);                // add specified list to end of list
        BasicEnumSL &operator -= (int);                                // remove number from list
        //BasicEnumSL &operator -= (const BasicEnumS &);			// remove number from list
        BasicEnumSL &operator -= (const BasicEnumSL &);                // remove specified list from list
        // Casting operators
        operator const IntSL () const;                                 // get an Int list back
        // operator const UnsignedSL () const;                            // get an Unsigned list back
        // Services
        int GetScalarValue() const;                                    // return single value if configured as a SV_SCALAR_S

        StringS GetEnumName() const;                                   // Get the contained enum name
        // returns true if list is empty
        bool Empty() const;
        // get the number of elements in list
        int GetSize(int dim = 0) const;
        // find location of a number in the list starting
        // at a specified offset. Will return -1 when number
        // is not found.
        const IntS Find(const BasicEnumS &val, int position = 0) const;
        // reverse find, search from end toward beginning.
        const IntS RFind(const BasicEnumS &val, int position = -1) const;
        // count the number of instances found
        const IntS Count(const BasicEnumS &val) const;
        // push a number or list to the front of the list
        void PushFront(const std::type_info&, int);
        //void PushFront(const BasicEnumS &);
        void PushFront(const std::type_info&, const BasicEnumSL &);
        // pop a number from the front of the list
        const BasicEnumS PopFront();
        // access the first element in list
        const BasicEnumS Front() const;
        // push a number or list to the end of the list
        void PushBack(const std::type_info&, int);
        //void PushBack(const BasicEnumS &);
        void PushBack(const std::type_info&, const BasicEnumSL &);
        // pop a number from the end of the list
        const BasicEnumS PopBack();
        // access the last element in list
        const BasicEnumS Back() const;
        // sort the list in ascending or decending order 
        // and optionally remove redundant elements
        void AscendingSort(bool remove_redundants = false);
        void DescendingSort(bool remove_redundants = false);
        // erase all the elements in the list
        void Erase();
        // resize the list, optionally initialize new elements
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_LOSE);
        void Resize(const std::type_info &, int size, int val, SV_CONTENT content = SV_CONTENT_LOSE);
        void Resize(const std::type_info &, int size, const BasicEnumS &, SV_CONTENT content = SV_CONTENT_LOSE);
        // Get an instance of an iterator for this array
        const BasicEnumSLIter Begin();                                 // read / write version
        const BasicEnumSLIter Begin() const;                           // read only version
        // Get an instance of a reverse iterator for this array
        const BasicEnumSLIter RBegin();                                // read / write version
        const BasicEnumSLIter RBegin() const;                          // read only version

        // returns true if value is equal in any element.
        bool AnyEqual(int) const;
        bool AnyEqual(const BasicEnumSL &) const;
        // returns true if value is not contained within the elements.
        bool AllNotEqual(int) const;
        bool AllNotEqual(const BasicEnumSL &) const;
        // returns true if value is less in any element.
        bool AnyLess(int) const;
        bool AnyLess(const BasicEnumSL &) const;
        // returns true if value is less or equal in any element.
        bool AnyLessOrEqual(int) const;
        bool AnyLessOrEqual(const BasicEnumSL &) const;
        // returns true if value is greater in any element.
        bool AnyGreater(int) const;
        bool AnyGreater(const BasicEnumSL &) const;
        // returns true if value is greater or equal in any element.
        bool AnyGreaterOrEqual(int) const;
        bool AnyGreaterOrEqual(const BasicEnumSL &) const;

        friend class BasicEnumSLIter;
        typedef int type;
        static const SV_TYPE  TYPE = SV_ENUM;
        static const SV_CONFIG CFG = SV_LIST_S;
    protected:
        explicit BasicEnumSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };

    // ***************************************************************************** 
    // BasicEnumML class

    class BasicEnumML : public BasicVar
    {
    public:
        // Administration
        BasicEnumML();
        explicit BasicEnumML(const std::type_info&, int size = 0);     // default and initialization constructor, size only
        explicit BasicEnumML(const std::type_info&, int size, int val);    // initialization constructor, size and default
        explicit BasicEnumML(const std::type_info&, int size, const BasicEnumM &);    // initialization constructor, size and default
        BasicEnumML(const BasicEnumSL &);                              // initialization constructor
        explicit BasicEnumML(const MagicVar &);                                 // initialize with UTL_VOID, etc.
        BasicEnumML(const std::type_info &, const BasicEnumML &);      // copy constructor with std::type_info
        BasicEnumML(const BasicEnumML &);                              // copy constructor
        ~BasicEnumML();                                                // destructor

        // Special operators
        BasicEnumSLRef operator [] (SITE);                               // access to data on specified site
        const BasicEnumSL operator [] (SITE) const;                    // safe access version for reading
        const BasicEnumM operator [] (int) const;                      // multisite data read, can't be used to write
        // List operators
        const BasicEnumML operator + (int) const;                      // add number to end of list on each site
        const BasicEnumML operator + (const BasicEnumM &) const;       // add number to end of list on each site
        const BasicEnumML operator + (const BasicEnumSL &) const;      // add specified list to end of list on each site
        const BasicEnumML operator + (const BasicEnumML &) const;      // add per site lists to end
        const BasicEnumML operator - (int) const;                      // remove number from list on each site
        const BasicEnumML operator - (const BasicEnumM &) const;       // remove number from list on each site
        const BasicEnumML operator - (const BasicEnumSL &) const;      // remove specified list from list on each site
        const BasicEnumML operator - (const BasicEnumML &) const;      // remove per site lists from list
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (int) const;                                  // all sites equal to specified value
        bool operator == (const BasicEnumSL &) const;                  // all sites equal to specified list
        bool operator == (const BasicEnumML &) const;                  // each site equal to specified list
        bool operator != (int) const;                                  // all sites equal to specified value
        bool operator != (const BasicEnumSL &) const;                  // all sites equal to specified list
        bool operator != (const BasicEnumML &) const;                  // each site equal to specified list
        bool operator < (int) const;                                   // all sites equal to specified value
        bool operator < (const BasicEnumSL &) const;                   // all sites equal to specified list
        bool operator < (const BasicEnumML &) const;                   // each site equal to specified list
        bool operator <= (int) const;                                  // all sites equal to specified value
        bool operator <= (const BasicEnumSL &) const;                  // all sites equal to specified list
        bool operator <= (const BasicEnumML &) const;                  // each site equal to specified list
        bool operator > (int) const;                                   // all sites equal to specified value
        bool operator > (const BasicEnumSL &) const;                   // all sites equal to specified list
        bool operator > (const BasicEnumML &) const;                   // each site equal to specified list
        bool operator >= (int) const;                                  // all sites equal to specified value
        bool operator >= (const BasicEnumSL &) const;                  // all sites equal to specified list
        bool operator >= (const BasicEnumML &) const;                  // each site equal to specified list
        // Assignment operators
        BasicEnumML &operator = (const MagicVar &);                    // assign to UTL_VOID, etc.
        BasicEnumML &operator = (int);                                 // equal
        BasicEnumML &operator = (const BasicEnumM &);                  // equal
        BasicEnumML &operator = (const BasicEnumSL &);                 // equal
        BasicEnumML &operator = (const BasicEnumML &);                 // equal
        BasicEnumML &operator += (int);                                // plus equal
        BasicEnumML &operator += (const BasicEnumM &);                 // plus equal
        BasicEnumML &operator += (const BasicEnumSL &);                // plus equal
        BasicEnumML &operator += (const BasicEnumML &);                // plus equal
        BasicEnumML &operator -= (int);                                // minus equal
        BasicEnumML &operator -= (const BasicEnumM &);                 // minus equal
        BasicEnumML &operator -= (const BasicEnumSL &);                // minus equal
        BasicEnumML &operator -= (const BasicEnumML &);                // minus equal
        // Casting operators
        operator const IntML () const;                                 // get a Int list back
        // operator const UnsignedML () const;                            // get a Unsigned list back
        // Services
        int GetScalarValue() const;                                    // return single value if configured as a SV_SCALAR_S

        StringS GetEnumName() const;                                   // Get the contained enum name
        // returns true if list is empty
        const BoolM Empty() const;
        // get the number of elements in list
        const IntM GetSize(int dim = 0) const;
        // find location of a number in the list starting
        // at a specified offset. Will return -1 when number
        // is not found.
        const IntM Find(const BasicEnumS &val) const;
        const IntM Find(const BasicEnumM &val) const;
        const IntM Find(const BasicEnumS &val, const IntS &position) const;
        const IntM Find(const BasicEnumM &val, const IntM &position) const;
        // reverse find, search from end toward beginning.
        const IntM RFind(const BasicEnumS &val) const;
        const IntM RFind(const BasicEnumM &val) const;
        const IntM RFind(const BasicEnumS &val, const IntS &position) const;
        const IntM RFind(const BasicEnumM &val, const IntM &position) const;
        // count the number of instances found
        const IntM Count(const BasicEnumS &val) const;
        const IntM Count(const BasicEnumM &val) const;

        // push a number or list to the front of the list
        void PushFront(const std::type_info&, int);
        void PushFront(const std::type_info&, const BasicEnumM &);
        void PushFront(const std::type_info&, const BasicEnumSL &);
        void PushFront(const std::type_info&, const BasicEnumML &);
        // pop a number from the front of the list
        const BasicEnumM PopFront();
        // access the first element in list
        const BasicEnumM Front() const;
        // push a number or list to the end of the list
        void PushBack(const std::type_info&, int);
        void PushBack(const std::type_info&, const BasicEnumM &);
        void PushBack(const std::type_info&, const BasicEnumSL &);
        void PushBack(const std::type_info&, const BasicEnumML &);
        // pop a number from the end of the list
        const BasicEnumM PopBack();
        // access the last element in list
        const BasicEnumM Back() const;
        // sort the list in ascending or decending order 
        // and optionally remove redundant elements
        void AscendingSort(bool remove_redundants = false);
        void DescendingSort(bool remove_redundants = false);
        // erase all the elements in the list
        void Erase();
        // resize the list, optionally initialize new elements
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_LOSE);
        void Resize(const std::type_info &, int size, int val, SV_CONTENT content = SV_CONTENT_LOSE);
        void Resize(const std::type_info &, int size, const BasicEnumM &, SV_CONTENT content = SV_CONTENT_LOSE);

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
        bool AnyEqual(const BasicEnumSL &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(const BasicEnumSL &) const;
        // returns true if value is less in any element.
        bool AnyLess(const BasicEnumSL &) const;
        // returns true if value is less or equal in any element.
        bool AnyLessOrEqual(const BasicEnumSL &) const;
        // returns true if value is greater in any element.
        bool AnyGreater(const BasicEnumSL &) const;
        // returns true if value is greater or equal in any element.
        bool AnyGreaterOrEqual(const BasicEnumSL &) const;

        // returns true if value in any site is equal to same
        // site on the specified variable.
        bool AnyEqual(const BasicEnumML &) const;
        // returns true if value in any site is not equal to 
        // same site on the specified variable.
        bool AllNotEqual(const BasicEnumML &) const;
        // returns true if value in any site is less than same
        // site on the specified variable.
        bool AnyLess(const BasicEnumML &) const;
        // returns true if value in any site is less than or
        // equal to same site on the specified variable.
        bool AnyLessOrEqual(const BasicEnumML &) const;
        // returns true if value in any site is greater than 
        // same site on the specified variable.
        bool AnyGreater(const BasicEnumML &) const;
        // returns true if value in any site is greater than or
        // equal to same site on the specified variable.
        bool AnyGreaterOrEqual(const BasicEnumML &) const;

        // returns multisite bool representing the test
        // for equal on each site.
        const BoolM Equal(const BasicEnumSL &) const;
        const BoolM Equal(const BasicEnumML &) const;
        // returns multisite bool representing the test
        // for not equal on each site.
        const BoolM NotEqual(const BasicEnumSL &) const;
        const BoolM NotEqual(const BasicEnumML &) const;
        // returns multisite bool representing the test
        // for less than on each site.
        const BoolM Less(const BasicEnumSL &) const;
        const BoolM Less(const BasicEnumML &) const;
        // returns multisite bool representing the test
        // for less than or equal on each site.
        const BoolM LessOrEqual(const BasicEnumSL &) const;
        const BoolM LessOrEqual(const BasicEnumML &) const;
        // returns multisite bool representing the test
        // for greater than on each site.
        const BoolM Greater(const BasicEnumSL &) const;
        const BoolM Greater(const BasicEnumML &) const;
        // returns multisite bool representing the test
        // for greater than or equal on each site.
        const BoolM GreaterOrEqual(const BasicEnumSL &) const;
        const BoolM GreaterOrEqual(const BasicEnumML &) const;
        // assigns all loaded site values of the specified
        // variable to this variable. Normal operation is
        // on active sites.
        void LoadedSitesAssign(const BasicEnumML &);
        typedef int type;
        static const SV_TYPE  TYPE = SV_ENUM;
        static const SV_CONFIG CFG = SV_LIST_M;
    protected:
        explicit BasicEnumML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };

    // *****************************************************************************
    // RWArrayOfBasicEnumSIter class - Read / Write data iterator class for ArrayOfBasicEnumS class.

    class ArrayOfBasicEnumS;                                           // forward reference

    class RWArrayOfBasicEnumSIter
    {
    public:
        RWArrayOfBasicEnumSIter();
        RWArrayOfBasicEnumSIter(const RWArrayOfBasicEnumSIter &);
        ~RWArrayOfBasicEnumSIter();
        // Traversal operators
        RWArrayOfBasicEnumSIter &operator ++ ();
        RWArrayOfBasicEnumSIter &operator += (int);
        RWArrayOfBasicEnumSIter &operator -- ();
        RWArrayOfBasicEnumSIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWArrayOfBasicEnumSIter &) const;
        bool operator != (const RWArrayOfBasicEnumSIter &) const;
        // Assignment operators
        RWArrayOfBasicEnumSIter &operator = (const RWArrayOfBasicEnumSIter &);    // copy another iterator
        RWArrayOfBasicEnumSIter &operator = (ArrayOfBasicEnumS &);     // iterator for read / write
        // Dref operator
        BasicEnumS &operator * ();                                     // access for read / write
        const BasicEnumS operator * () const;                          // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // RArrayOfBasicEnumSIter class - Read only data iterator class for ArrayOfBasicEnumS class.

    class RArrayOfBasicEnumSIter
    {
    public:
        RArrayOfBasicEnumSIter();
        RArrayOfBasicEnumSIter(const RArrayOfBasicEnumSIter &);
        RArrayOfBasicEnumSIter(const RWArrayOfBasicEnumSIter &);
        ~RArrayOfBasicEnumSIter();
        // Traversal operators
        RArrayOfBasicEnumSIter &operator ++ ();
        RArrayOfBasicEnumSIter &operator += (int);
        RArrayOfBasicEnumSIter &operator -- ();
        RArrayOfBasicEnumSIter &operator -= (int);
        // Comparison operators
        bool operator == (const RArrayOfBasicEnumSIter &) const;
        bool operator != (const RArrayOfBasicEnumSIter &) const;
        // Assignment operators
        RArrayOfBasicEnumSIter &operator = (const RArrayOfBasicEnumSIter &);    // copy another iterator
        RArrayOfBasicEnumSIter &operator = (const RWArrayOfBasicEnumSIter &);    // copy RW iterator
        RArrayOfBasicEnumSIter &operator = (const ArrayOfBasicEnumS &);    // iterator for read / write
        // Dref operator
        const BasicEnumS operator * () const;                          // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // ArrayOfBasicEnumS class

    class ArrayOfBasicEnumS : public BasicVar
    {
    public:
        // Administration
        explicit ArrayOfBasicEnumS(const std::type_info &, int size = 0);    // default and initialization constructor, size only
        explicit ArrayOfBasicEnumS(const std::type_info &, int size, const BasicEnumS &val);    // initialization constructor, size and default
        explicit ArrayOfBasicEnumS(const MagicVar &);                           // initialize with UTL_VOID, etc.
        explicit ArrayOfBasicEnumS(const std::type_info &, ArrayOfBasicEnumS &);    // non const copy constructor
        ArrayOfBasicEnumS(const std::type_info &, const ArrayOfBasicEnumS &);    // copy constructor with std::type_info
        ArrayOfBasicEnumS(const ArrayOfBasicEnumS &);                  // copy constructor
        ~ArrayOfBasicEnumS();                                          // destructor
        // Special operators
        BasicEnumS &operator [] (int);                                 // read or write a location
        const BasicEnumS operator [] (int) const;                      // read a location
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (const BasicEnumS &) const;                   // logical equal
        bool operator == (const ArrayOfBasicEnumS &) const;            // logical equal
        bool operator != (const BasicEnumS &) const;                   // logical not equal
        bool operator != (const ArrayOfBasicEnumS &) const;            // logical not equal
        // Assignment operators
        ArrayOfBasicEnumS &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
        ArrayOfBasicEnumS &operator = (const BasicEnumS &);            // equal
        ArrayOfBasicEnumS &operator = (const ArrayOfBasicEnumS &);     // equal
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
        const ArrayOfBasicEnumS Slice(int start, int end) const;       // readable version
        ArrayOfBasicEnumS Slice(int start, int end);                   // read - write version
        // get the size of the array
        int GetSize() const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resie or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int size, const BasicEnumS &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWArrayOfBasicEnumSIter Begin();                         // read / write version
        const RArrayOfBasicEnumSIter Begin() const;                    // read only version
        // Get an instance of a reverse iterator for this array
        const RWArrayOfBasicEnumSIter RBegin();                        // read / write version
        const RArrayOfBasicEnumSIter RBegin() const;                   // read only version

        // returns true if value is equal in any element.
        bool AnyEqual(const BasicEnumS &) const;
        bool AnyEqual(const ArrayOfBasicEnumS &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(const BasicEnumS &) const;
        bool AllNotEqual(const ArrayOfBasicEnumS &) const;
        // returns array of bool representing the test
        // for equal per index
        const BoolS1D Equal(const BasicEnumS &) const;
        const BoolS1D Equal(const ArrayOfBasicEnumS &) const;
        // returns array of bool representing the test
        // for not equal per index
        const BoolS1D NotEqual(const BasicEnumS &) const;
        const BoolS1D NotEqual(const ArrayOfBasicEnumS &) const;

        friend class RWArrayOfBasicEnumSIter;
        friend class RArrayOfBasicEnumSIter;
    protected:
        explicit ArrayOfBasicEnumS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };


    // *****************************************************************************
    // RWArrayOfBasicEnumMIter class - Read / Write data iterator class for ArrayOfBasicEnumM class.

    class ArrayOfBasicEnumM;                                           // forward reference

    class RWArrayOfBasicEnumMIter
    {
    public:
        RWArrayOfBasicEnumMIter();
        RWArrayOfBasicEnumMIter(const RWArrayOfBasicEnumMIter &);
        ~RWArrayOfBasicEnumMIter();
        // Traversal operators
        RWArrayOfBasicEnumMIter &operator ++ ();
        RWArrayOfBasicEnumMIter &operator += (int);
        RWArrayOfBasicEnumMIter &operator -- ();
        RWArrayOfBasicEnumMIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWArrayOfBasicEnumMIter &) const;
        bool operator != (const RWArrayOfBasicEnumMIter &) const;
        // Assignment operators
        RWArrayOfBasicEnumMIter &operator = (const RWArrayOfBasicEnumMIter &);    // copy another iterator
        RWArrayOfBasicEnumMIter &operator = (ArrayOfBasicEnumM &);     // iterator for read / write
        // Dref operator
        BasicEnumM &operator * ();                                     // access for read / write
        const BasicEnumM operator * () const;                          // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // RArrayOfBasicEnumMIter class - Read only data iterator class for ArrayOfBasicEnumM class.

    class RArrayOfBasicEnumMIter
    {
    public:
        RArrayOfBasicEnumMIter();
        RArrayOfBasicEnumMIter(const RArrayOfBasicEnumMIter &);
        RArrayOfBasicEnumMIter(const RWArrayOfBasicEnumMIter &);
        ~RArrayOfBasicEnumMIter();
        // Traversal operators
        RArrayOfBasicEnumMIter &operator ++ ();
        RArrayOfBasicEnumMIter &operator += (int);
        RArrayOfBasicEnumMIter &operator -- ();
        RArrayOfBasicEnumMIter &operator -= (int);
        // Comparison operators
        bool operator == (const RArrayOfBasicEnumMIter &) const;
        bool operator != (const RArrayOfBasicEnumMIter &) const;
        // Assignment operators
        RArrayOfBasicEnumMIter &operator = (const RArrayOfBasicEnumMIter &);    // copy another iterator
        RArrayOfBasicEnumMIter &operator = (const RWArrayOfBasicEnumMIter &);    // copy RW iterator
        RArrayOfBasicEnumMIter &operator = (const ArrayOfBasicEnumM &);    // iterator for read / write
        // Dref operator
        const BasicEnumM operator * () const;                          // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // ArrayOfBasicEnumM class

    class ArrayOfBasicEnumM : public BasicVar
    {
    public:
        // Administration
        explicit ArrayOfBasicEnumM(const std::type_info &, int size = 0);    // default and initialization constructor, size only
        explicit ArrayOfBasicEnumM(const std::type_info &, int size, const BasicEnumS &val);    // initialization constructor, size and default
        explicit ArrayOfBasicEnumM(const std::type_info &, int size, const BasicEnumM &val);    // initialization constructor, size and default
        explicit ArrayOfBasicEnumM(const MagicVar &);                           // initialize with UTL_VOID, etc.
        explicit ArrayOfBasicEnumM(const std::type_info &, ArrayOfBasicEnumM &);    // non const copy constructor
        ArrayOfBasicEnumM(const std::type_info &, const ArrayOfBasicEnumM &);    // copy constructor with std::type_info
        ArrayOfBasicEnumM(const ArrayOfBasicEnumM &);                  // copy constructor
        ~ArrayOfBasicEnumM();                                          // destructor
        // Special operators
        BasicEnumM &operator [] (int);                                 // read or write a location
        const BasicEnumM operator [] (int) const;                      // read a location
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (const BasicEnumS &) const;                   // logical equal
        bool operator == (const BasicEnumM &) const;                   // logical equal
        bool operator == (const ArrayOfBasicEnumM &) const;            // logical equal
        bool operator != (const BasicEnumS &) const;                   // logical not equal
        bool operator != (const BasicEnumM &) const;                   // logical not equal
        bool operator != (const ArrayOfBasicEnumM &) const;            // logical not equal
        // Assignment operators
        ArrayOfBasicEnumM &operator = (const MagicVar &);              // assign to UTL_VOID, etc.
        ArrayOfBasicEnumM &operator = (const BasicEnumS &);            // equal
        ArrayOfBasicEnumM &operator = (const BasicEnumM &);            // equal
        ArrayOfBasicEnumM &operator = (const ArrayOfBasicEnumM &);     // equal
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
        const ArrayOfBasicEnumM Slice(int start, int end) const;       // readable version
        ArrayOfBasicEnumM Slice(int start, int end);                   // read - write version
        // get the size of the array
        int GetSize() const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resie or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int size, const BasicEnumS &val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(const std::type_info &, int size, const BasicEnumM &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWArrayOfBasicEnumMIter Begin();                         // read / write version
        const RArrayOfBasicEnumMIter Begin() const;                    // read only version
        // Get an instance of a reverse iterator for this array
        const RWArrayOfBasicEnumMIter RBegin();                        // read / write version
        const RArrayOfBasicEnumMIter RBegin() const;                   // read only version

        // returns true if value is equal in any element.
        bool AnyEqual(const BasicEnumS &) const;
        bool AnyEqual(const BasicEnumM &) const;
        bool AnyEqual(const ArrayOfBasicEnumM &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(const BasicEnumS &) const;
        bool AllNotEqual(const BasicEnumM &) const;
        bool AllNotEqual(const ArrayOfBasicEnumM &) const;
        // returns array of bool representing the test
        // for equal per index
        const BoolS1D Equal(const BasicEnumS &) const;
        const BoolS1D Equal(const BasicEnumM &) const;
        const BoolS1D Equal(const ArrayOfBasicEnumM &) const;
        // returns array of bool representing the test
        // for not equal per index
        const BoolS1D NotEqual(const BasicEnumS &) const;
        const BoolS1D NotEqual(const BasicEnumM &) const;
        const BoolS1D NotEqual(const ArrayOfBasicEnumM &) const;

        friend class RWArrayOfBasicEnumMIter;
        friend class RArrayOfBasicEnumMIter;
    protected:
        explicit ArrayOfBasicEnumM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };


    // *****************************************************************************
    // RWArrayOfBasicEnumS1DIter class - Read / Write data iterator class for ArrayOfBasicEnumS1D class.

    class ArrayOfBasicEnumS1D;                                         // forward reference

    class RWArrayOfBasicEnumS1DIter
    {
    public:
        RWArrayOfBasicEnumS1DIter();
        RWArrayOfBasicEnumS1DIter(const RWArrayOfBasicEnumS1DIter &);
        ~RWArrayOfBasicEnumS1DIter();
        // Traversal operators
        RWArrayOfBasicEnumS1DIter &operator ++ ();
        RWArrayOfBasicEnumS1DIter &operator += (int);
        RWArrayOfBasicEnumS1DIter &operator -- ();
        RWArrayOfBasicEnumS1DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWArrayOfBasicEnumS1DIter &) const;
        bool operator != (const RWArrayOfBasicEnumS1DIter &) const;
        // Assignment operators
        RWArrayOfBasicEnumS1DIter &operator = (const RWArrayOfBasicEnumS1DIter &);    // copy another iterator
        RWArrayOfBasicEnumS1DIter &operator = (ArrayOfBasicEnumS1D &); // iterator for read / write
        // Dref operator
        BasicEnumS1D &operator * ();                                   // access for read / write
        const BasicEnumS1D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // RArrayOfBasicEnumS1DIter class - Read only data iterator class for ArrayOfBasicEnumS1D class.

    class RArrayOfBasicEnumS1DIter
    {
    public:
        RArrayOfBasicEnumS1DIter();
        RArrayOfBasicEnumS1DIter(const RArrayOfBasicEnumS1DIter &);
        RArrayOfBasicEnumS1DIter(const RWArrayOfBasicEnumS1DIter &);
        ~RArrayOfBasicEnumS1DIter();
        // Traversal operators
        RArrayOfBasicEnumS1DIter &operator ++ ();
        RArrayOfBasicEnumS1DIter &operator += (int);
        RArrayOfBasicEnumS1DIter &operator -- ();
        RArrayOfBasicEnumS1DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RArrayOfBasicEnumS1DIter &) const;
        bool operator != (const RArrayOfBasicEnumS1DIter &) const;
        // Assignment operators
        RArrayOfBasicEnumS1DIter &operator = (const RArrayOfBasicEnumS1DIter &);    // copy another iterator
        RArrayOfBasicEnumS1DIter &operator = (const RWArrayOfBasicEnumS1DIter &);    // copy RW iterator
        RArrayOfBasicEnumS1DIter &operator = (const ArrayOfBasicEnumS1D &);    // iterator for read / write
        // Dref operator
        const BasicEnumS1D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // ArrayOfBasicEnumS1D class

    class ArrayOfBasicEnumS1D : public BasicVar
    {
    public:
        // Administration
        explicit ArrayOfBasicEnumS1D(const std::type_info &, int size = 0);    // default and initialization constructor, size only
        explicit ArrayOfBasicEnumS1D(const std::type_info &, int size, const BasicEnumS1D &val);    // initialization constructor, size and default
        explicit ArrayOfBasicEnumS1D(const MagicVar &);                         // initialize with UTL_VOID, etc.
        explicit ArrayOfBasicEnumS1D(const std::type_info &, ArrayOfBasicEnumS1D &);    // non const copy constructor
        ArrayOfBasicEnumS1D(const std::type_info &, const ArrayOfBasicEnumS1D &);    // copy constructor with std::type_info
        ArrayOfBasicEnumS1D(const ArrayOfBasicEnumS1D &);              // copy constructor
        ~ArrayOfBasicEnumS1D();                                        // destructor
        // Special operators
        BasicEnumS1D &operator [] (int);                               // read or write a location
        const BasicEnumS1D operator [] (int) const;                    // read a location
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (const BasicEnumS1D &) const;                 // logical equal
        bool operator == (const ArrayOfBasicEnumS1D &) const;          // logical equal
        bool operator != (const BasicEnumS1D &) const;                 // logical not equal
        bool operator != (const ArrayOfBasicEnumS1D &) const;          // logical not equal
        // Assignment operators
        ArrayOfBasicEnumS1D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
        ArrayOfBasicEnumS1D &operator = (const BasicEnumS1D &);        // equal
        ArrayOfBasicEnumS1D &operator = (const ArrayOfBasicEnumS1D &); // equal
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
        const ArrayOfBasicEnumS1D Slice(int start, int end) const;     // readable version
        ArrayOfBasicEnumS1D Slice(int start, int end);                 // read - write version
        // get the size of the array
        int GetSize() const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resie or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int size, const BasicEnumS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWArrayOfBasicEnumS1DIter Begin();                       // read / write version
        const RArrayOfBasicEnumS1DIter Begin() const;                  // read only version
        // Get an instance of a reverse iterator for this array
        const RWArrayOfBasicEnumS1DIter RBegin();                      // read / write version
        const RArrayOfBasicEnumS1DIter RBegin() const;                 // read only version

        // returns true if value is equal in any element.
        bool AnyEqual(const BasicEnumS1D &) const;
        bool AnyEqual(const ArrayOfBasicEnumS1D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(const BasicEnumS1D &) const;
        bool AllNotEqual(const ArrayOfBasicEnumS1D &) const;
        // returns array of bool representing the test
        // for equal per index
        const BoolS1D Equal(const BasicEnumS1D &) const;
        const BoolS1D Equal(const ArrayOfBasicEnumS1D &) const;
        // returns array of bool representing the test
        // for not equal per index
        const BoolS1D NotEqual(const BasicEnumS1D &) const;
        const BoolS1D NotEqual(const ArrayOfBasicEnumS1D &) const;

        friend class RWArrayOfBasicEnumS1DIter;
        friend class RArrayOfBasicEnumS1DIter;
    protected:
        explicit ArrayOfBasicEnumS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };


    // *****************************************************************************
    // RWArrayOfBasicEnumM1DIter class - Read / Write data iterator class for ArrayOfBasicEnumM1D class.

    class ArrayOfBasicEnumM1D;                                         // forward reference

    class RWArrayOfBasicEnumM1DIter
    {
    public:
        RWArrayOfBasicEnumM1DIter();
        RWArrayOfBasicEnumM1DIter(const RWArrayOfBasicEnumM1DIter &);
        ~RWArrayOfBasicEnumM1DIter();
        // Traversal operators
        RWArrayOfBasicEnumM1DIter &operator ++ ();
        RWArrayOfBasicEnumM1DIter &operator += (int);
        RWArrayOfBasicEnumM1DIter &operator -- ();
        RWArrayOfBasicEnumM1DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWArrayOfBasicEnumM1DIter &) const;
        bool operator != (const RWArrayOfBasicEnumM1DIter &) const;
        // Assignment operators
        RWArrayOfBasicEnumM1DIter &operator = (const RWArrayOfBasicEnumM1DIter &);    // copy another iterator
        RWArrayOfBasicEnumM1DIter &operator = (ArrayOfBasicEnumM1D &); // iterator for read / write
        // Dref operator
        BasicEnumM1D &operator * ();                                   // access for read / write
        const BasicEnumM1D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // RArrayOfBasicEnumM1DIter class - Read only data iterator class for ArrayOfBasicEnumM1D class.

    class RArrayOfBasicEnumM1DIter
    {
    public:
        RArrayOfBasicEnumM1DIter();
        RArrayOfBasicEnumM1DIter(const RArrayOfBasicEnumM1DIter &);
        RArrayOfBasicEnumM1DIter(const RWArrayOfBasicEnumM1DIter &);
        ~RArrayOfBasicEnumM1DIter();
        // Traversal operators
        RArrayOfBasicEnumM1DIter &operator ++ ();
        RArrayOfBasicEnumM1DIter &operator += (int);
        RArrayOfBasicEnumM1DIter &operator -- ();
        RArrayOfBasicEnumM1DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RArrayOfBasicEnumM1DIter &) const;
        bool operator != (const RArrayOfBasicEnumM1DIter &) const;
        // Assignment operators
        RArrayOfBasicEnumM1DIter &operator = (const RArrayOfBasicEnumM1DIter &);    // copy another iterator
        RArrayOfBasicEnumM1DIter &operator = (const RWArrayOfBasicEnumM1DIter &);    // copy RW iterator
        RArrayOfBasicEnumM1DIter &operator = (const ArrayOfBasicEnumM1D &);    // iterator for read / write
        // Dref operator
        const BasicEnumM1D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // ArrayOfBasicEnumM1D class

    class ArrayOfBasicEnumM1D : public BasicVar
    {
    public:
        // Administration
        explicit ArrayOfBasicEnumM1D(const std::type_info &, int size = 0);    // default and initialization constructor, size only
        explicit ArrayOfBasicEnumM1D(const std::type_info &, int size, const BasicEnumM1D &val);    // initialization constructor, size and default
        explicit ArrayOfBasicEnumM1D(const MagicVar &);                         // initialize with UTL_VOID, etc.
        explicit ArrayOfBasicEnumM1D(const std::type_info &, ArrayOfBasicEnumM1D &);    // non const copy constructor
        ArrayOfBasicEnumM1D(const std::type_info &, const ArrayOfBasicEnumM1D &);    // copy constructor with std::type_info
        ArrayOfBasicEnumM1D(const ArrayOfBasicEnumM1D &);              // copy constructor
        ~ArrayOfBasicEnumM1D();                                        // destructor
        // Special operators
        BasicEnumM1D &operator [] (int);                               // read or write a location
        const BasicEnumM1D operator [] (int) const;                    // read a location
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (const BasicEnumM1D &) const;                 // logical equal
        bool operator == (const ArrayOfBasicEnumM1D &) const;          // logical equal
        bool operator != (const BasicEnumM1D &) const;                 // logical not equal
        bool operator != (const ArrayOfBasicEnumM1D &) const;          // logical not equal
        // Assignment operators
        ArrayOfBasicEnumM1D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
        ArrayOfBasicEnumM1D &operator = (const BasicEnumM1D &);        // equal
        ArrayOfBasicEnumM1D &operator = (const ArrayOfBasicEnumM1D &); // equal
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
        const ArrayOfBasicEnumM1D Slice(int start, int end) const;     // readable version
        ArrayOfBasicEnumM1D Slice(int start, int end);                 // read - write version
        // get the size of the array
        int GetSize() const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resie or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int size, const BasicEnumM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWArrayOfBasicEnumM1DIter Begin();                       // read / write version
        const RArrayOfBasicEnumM1DIter Begin() const;                  // read only version
        // Get an instance of a reverse iterator for this array
        const RWArrayOfBasicEnumM1DIter RBegin();                      // read / write version
        const RArrayOfBasicEnumM1DIter RBegin() const;                 // read only version

        // returns true if value is equal in any element.
        bool AnyEqual(const BasicEnumM1D &) const;
        bool AnyEqual(const ArrayOfBasicEnumM1D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(const BasicEnumM1D &) const;
        bool AllNotEqual(const ArrayOfBasicEnumM1D &) const;
        // returns array of bool representing the test
        // for equal per index
        const BoolS1D Equal(const BasicEnumM1D &) const;
        const BoolS1D Equal(const ArrayOfBasicEnumM1D &) const;
        // returns array of bool representing the test
        // for not equal per index
        const BoolS1D NotEqual(const BasicEnumM1D &) const;
        const BoolS1D NotEqual(const ArrayOfBasicEnumM1D &) const;

        friend class RWArrayOfBasicEnumM1DIter;
        friend class RArrayOfBasicEnumM1DIter;
    protected:
        explicit ArrayOfBasicEnumM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };


    // *****************************************************************************
    // RWArrayOfBasicEnumS2DIter class - Read / Write data iterator class for ArrayOfBasicEnumS2D class.

    class ArrayOfBasicEnumS2D;                                         // forward reference

    class RWArrayOfBasicEnumS2DIter
    {
    public:
        RWArrayOfBasicEnumS2DIter();
        RWArrayOfBasicEnumS2DIter(const RWArrayOfBasicEnumS2DIter &);
        ~RWArrayOfBasicEnumS2DIter();
        // Traversal operators
        RWArrayOfBasicEnumS2DIter &operator ++ ();
        RWArrayOfBasicEnumS2DIter &operator += (int);
        RWArrayOfBasicEnumS2DIter &operator -- ();
        RWArrayOfBasicEnumS2DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWArrayOfBasicEnumS2DIter &) const;
        bool operator != (const RWArrayOfBasicEnumS2DIter &) const;
        // Assignment operators
        RWArrayOfBasicEnumS2DIter &operator = (const RWArrayOfBasicEnumS2DIter &);    // copy another iterator
        RWArrayOfBasicEnumS2DIter &operator = (ArrayOfBasicEnumS2D &); // iterator for read / write
        // Dref operator
        BasicEnumS2D &operator * ();                                   // access for read / write
        const BasicEnumS2D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // RArrayOfBasicEnumS2DIter class - Read only data iterator class for ArrayOfBasicEnumS2D class.

    class RArrayOfBasicEnumS2DIter
    {
    public:
        RArrayOfBasicEnumS2DIter();
        RArrayOfBasicEnumS2DIter(const RArrayOfBasicEnumS2DIter &);
        RArrayOfBasicEnumS2DIter(const RWArrayOfBasicEnumS2DIter &);
        ~RArrayOfBasicEnumS2DIter();
        // Traversal operators
        RArrayOfBasicEnumS2DIter &operator ++ ();
        RArrayOfBasicEnumS2DIter &operator += (int);
        RArrayOfBasicEnumS2DIter &operator -- ();
        RArrayOfBasicEnumS2DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RArrayOfBasicEnumS2DIter &) const;
        bool operator != (const RArrayOfBasicEnumS2DIter &) const;
        // Assignment operators
        RArrayOfBasicEnumS2DIter &operator = (const RArrayOfBasicEnumS2DIter &);    // copy another iterator
        RArrayOfBasicEnumS2DIter &operator = (const RWArrayOfBasicEnumS2DIter &);    // copy RW iterator
        RArrayOfBasicEnumS2DIter &operator = (const ArrayOfBasicEnumS2D &);    // iterator for read / write
        // Dref operator
        const BasicEnumS2D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // ArrayOfBasicEnumS2D class

    class ArrayOfBasicEnumS2D : public BasicVar
    {
    public:
        // Administration
        explicit ArrayOfBasicEnumS2D(const std::type_info &, int size = 0);    // default and initialization constructor, size only
        explicit ArrayOfBasicEnumS2D(const std::type_info &, int size, const BasicEnumS2D &val);    // initialization constructor, size and default
        explicit ArrayOfBasicEnumS2D(const MagicVar &);                         // initialize with UTL_VOID, etc.
        explicit ArrayOfBasicEnumS2D(const std::type_info &, ArrayOfBasicEnumS2D &);    // non const copy constructor
        ArrayOfBasicEnumS2D(const std::type_info &, const ArrayOfBasicEnumS2D &);    // copy constructor with std::type_info
        ArrayOfBasicEnumS2D(const ArrayOfBasicEnumS2D &);              // copy constructor
        ~ArrayOfBasicEnumS2D();                                        // destructor
        // Special operators
        BasicEnumS2D &operator [] (int);                               // read or write a location
        const BasicEnumS2D operator [] (int) const;                    // read a location
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (const BasicEnumS2D &) const;                 // logical equal
        bool operator == (const ArrayOfBasicEnumS2D &) const;          // logical equal
        bool operator != (const BasicEnumS2D &) const;                 // logical not equal
        bool operator != (const ArrayOfBasicEnumS2D &) const;          // logical not equal
        // Assignment operators
        ArrayOfBasicEnumS2D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
        ArrayOfBasicEnumS2D &operator = (const BasicEnumS2D &);        // equal
        ArrayOfBasicEnumS2D &operator = (const ArrayOfBasicEnumS2D &); // equal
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
        const ArrayOfBasicEnumS2D Slice(int start, int end) const;     // readable version
        ArrayOfBasicEnumS2D Slice(int start, int end);                 // read - write version
        // get the size of the array
        int GetSize() const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resie or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int size, const BasicEnumS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWArrayOfBasicEnumS2DIter Begin();                       // read / write version
        const RArrayOfBasicEnumS2DIter Begin() const;                  // read only version
        // Get an instance of a reverse iterator for this array
        const RWArrayOfBasicEnumS2DIter RBegin();                      // read / write version
        const RArrayOfBasicEnumS2DIter RBegin() const;                 // read only version

        // returns true if value is equal in any element.
        bool AnyEqual(const BasicEnumS2D &) const;
        bool AnyEqual(const ArrayOfBasicEnumS2D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(const BasicEnumS2D &) const;
        bool AllNotEqual(const ArrayOfBasicEnumS2D &) const;
        // returns array of bool representing the test
        // for equal per index
        const BoolS1D Equal(const BasicEnumS2D &) const;
        const BoolS1D Equal(const ArrayOfBasicEnumS2D &) const;
        // returns array of bool representing the test
        // for not equal per index
        const BoolS1D NotEqual(const BasicEnumS2D &) const;
        const BoolS1D NotEqual(const ArrayOfBasicEnumS2D &) const;

        friend class RWArrayOfBasicEnumS2DIter;
        friend class RArrayOfBasicEnumS2DIter;
    protected:
        explicit ArrayOfBasicEnumS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };


    // *****************************************************************************
    // RWArrayOfBasicEnumM2DIter class - Read / Write data iterator class for ArrayOfBasicEnumM2D class.

    class ArrayOfBasicEnumM2D;                                         // forward reference

    class RWArrayOfBasicEnumM2DIter
    {
    public:
        RWArrayOfBasicEnumM2DIter();
        RWArrayOfBasicEnumM2DIter(const RWArrayOfBasicEnumM2DIter &);
        ~RWArrayOfBasicEnumM2DIter();
        // Traversal operators
        RWArrayOfBasicEnumM2DIter &operator ++ ();
        RWArrayOfBasicEnumM2DIter &operator += (int);
        RWArrayOfBasicEnumM2DIter &operator -- ();
        RWArrayOfBasicEnumM2DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWArrayOfBasicEnumM2DIter &) const;
        bool operator != (const RWArrayOfBasicEnumM2DIter &) const;
        // Assignment operators
        RWArrayOfBasicEnumM2DIter &operator = (const RWArrayOfBasicEnumM2DIter &);    // copy another iterator
        RWArrayOfBasicEnumM2DIter &operator = (ArrayOfBasicEnumM2D &); // iterator for read / write
        // Dref operator
        BasicEnumM2D &operator * ();                                   // access for read / write
        const BasicEnumM2D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // RArrayOfBasicEnumM2DIter class - Read only data iterator class for ArrayOfBasicEnumM2D class.

    class RArrayOfBasicEnumM2DIter
    {
    public:
        RArrayOfBasicEnumM2DIter();
        RArrayOfBasicEnumM2DIter(const RArrayOfBasicEnumM2DIter &);
        RArrayOfBasicEnumM2DIter(const RWArrayOfBasicEnumM2DIter &);
        ~RArrayOfBasicEnumM2DIter();
        // Traversal operators
        RArrayOfBasicEnumM2DIter &operator ++ ();
        RArrayOfBasicEnumM2DIter &operator += (int);
        RArrayOfBasicEnumM2DIter &operator -- ();
        RArrayOfBasicEnumM2DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RArrayOfBasicEnumM2DIter &) const;
        bool operator != (const RArrayOfBasicEnumM2DIter &) const;
        // Assignment operators
        RArrayOfBasicEnumM2DIter &operator = (const RArrayOfBasicEnumM2DIter &);    // copy another iterator
        RArrayOfBasicEnumM2DIter &operator = (const RWArrayOfBasicEnumM2DIter &);    // copy RW iterator
        RArrayOfBasicEnumM2DIter &operator = (const ArrayOfBasicEnumM2D &);    // iterator for read / write
        // Dref operator
        const BasicEnumM2D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // ArrayOfBasicEnumM2D class

    class ArrayOfBasicEnumM2D : public BasicVar
    {
    public:
        // Administration
        explicit ArrayOfBasicEnumM2D(const std::type_info &, int size = 0);    // default and initialization constructor, size only
        explicit ArrayOfBasicEnumM2D(const std::type_info &, int size, const BasicEnumM2D &val);    // initialization constructor, size and default
        explicit ArrayOfBasicEnumM2D(const MagicVar &);                         // initialize with UTL_VOID, etc.
        explicit ArrayOfBasicEnumM2D(const std::type_info &, ArrayOfBasicEnumM2D &);    // non const copy constructor
        ArrayOfBasicEnumM2D(const std::type_info &, const ArrayOfBasicEnumM2D &);    // copy constructor with std::type_info
        ArrayOfBasicEnumM2D(const ArrayOfBasicEnumM2D &);              // copy constructor
        ~ArrayOfBasicEnumM2D();                                        // destructor
        // Special operators
        BasicEnumM2D &operator [] (int);                               // read or write a location
        const BasicEnumM2D operator [] (int) const;                    // read a location
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (const BasicEnumM2D &) const;                 // logical equal
        bool operator == (const ArrayOfBasicEnumM2D &) const;          // logical equal
        bool operator != (const BasicEnumM2D &) const;                 // logical not equal
        bool operator != (const ArrayOfBasicEnumM2D &) const;          // logical not equal
        // Assignment operators
        ArrayOfBasicEnumM2D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
        ArrayOfBasicEnumM2D &operator = (const BasicEnumM2D &);        // equal
        ArrayOfBasicEnumM2D &operator = (const ArrayOfBasicEnumM2D &); // equal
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
        const ArrayOfBasicEnumM2D Slice(int start, int end) const;     // readable version
        ArrayOfBasicEnumM2D Slice(int start, int end);                 // read - write version
        // get the size of the array
        int GetSize() const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resie or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int size, const BasicEnumM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWArrayOfBasicEnumM2DIter Begin();                       // read / write version
        const RArrayOfBasicEnumM2DIter Begin() const;                  // read only version
        // Get an instance of a reverse iterator for this array
        const RWArrayOfBasicEnumM2DIter RBegin();                      // read / write version
        const RArrayOfBasicEnumM2DIter RBegin() const;                 // read only version

        // returns true if value is equal in any element.
        bool AnyEqual(const BasicEnumM2D &) const;
        bool AnyEqual(const ArrayOfBasicEnumM2D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(const BasicEnumM2D &) const;
        bool AllNotEqual(const ArrayOfBasicEnumM2D &) const;
        // returns array of bool representing the test
        // for equal per index
        const BoolS1D Equal(const BasicEnumM2D &) const;
        const BoolS1D Equal(const ArrayOfBasicEnumM2D &) const;
        // returns array of bool representing the test
        // for not equal per index
        const BoolS1D NotEqual(const BasicEnumM2D &) const;
        const BoolS1D NotEqual(const ArrayOfBasicEnumM2D &) const;

        friend class RWArrayOfBasicEnumM2DIter;
        friend class RArrayOfBasicEnumM2DIter;
    protected:
        explicit ArrayOfBasicEnumM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };


    // *****************************************************************************
    // RWArrayOfBasicEnumSLIter class - Read / Write data iterator class for ArrayOfBasicEnumSL class.

    class ArrayOfBasicEnumSL;                                          // forward reference

    class RWArrayOfBasicEnumSLIter
    {
    public:
        RWArrayOfBasicEnumSLIter();
        RWArrayOfBasicEnumSLIter(const RWArrayOfBasicEnumSLIter &);
        ~RWArrayOfBasicEnumSLIter();
        // Traversal operators
        RWArrayOfBasicEnumSLIter &operator ++ ();
        RWArrayOfBasicEnumSLIter &operator += (int);
        RWArrayOfBasicEnumSLIter &operator -- ();
        RWArrayOfBasicEnumSLIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWArrayOfBasicEnumSLIter &) const;
        bool operator != (const RWArrayOfBasicEnumSLIter &) const;
        // Assignment operators
        RWArrayOfBasicEnumSLIter &operator = (const RWArrayOfBasicEnumSLIter &);    // copy another iterator
        RWArrayOfBasicEnumSLIter &operator = (ArrayOfBasicEnumSL &);   // iterator for read / write
        // Dref operator
        BasicEnumSL &operator * ();                                    // access for read / write
        const BasicEnumSL operator * () const;                         // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // RArrayOfBasicEnumSLIter class - Read only data iterator class for ArrayOfBasicEnumSL class.

    class RArrayOfBasicEnumSLIter
    {
    public:
        RArrayOfBasicEnumSLIter();
        RArrayOfBasicEnumSLIter(const RArrayOfBasicEnumSLIter &);
        RArrayOfBasicEnumSLIter(const RWArrayOfBasicEnumSLIter &);
        ~RArrayOfBasicEnumSLIter();
        // Traversal operators
        RArrayOfBasicEnumSLIter &operator ++ ();
        RArrayOfBasicEnumSLIter &operator += (int);
        RArrayOfBasicEnumSLIter &operator -- ();
        RArrayOfBasicEnumSLIter &operator -= (int);
        // Comparison operators
        bool operator == (const RArrayOfBasicEnumSLIter &) const;
        bool operator != (const RArrayOfBasicEnumSLIter &) const;
        // Assignment operators
        RArrayOfBasicEnumSLIter &operator = (const RArrayOfBasicEnumSLIter &);    // copy another iterator
        RArrayOfBasicEnumSLIter &operator = (const RWArrayOfBasicEnumSLIter &);    // copy RW iterator
        RArrayOfBasicEnumSLIter &operator = (const ArrayOfBasicEnumSL &);    // iterator for read / write
        // Dref operator
        const BasicEnumSL operator * () const;                         // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // ArrayOfBasicEnumSL class

    class ArrayOfBasicEnumSL : public BasicVar
    {
    public:
        // Administration
        explicit ArrayOfBasicEnumSL(const std::type_info &, int size = 0);    // default and initialization constructor, size only
        explicit ArrayOfBasicEnumSL(const std::type_info &, int size, const BasicEnumSL &val);    // initialization constructor, size and default
        explicit ArrayOfBasicEnumSL(const MagicVar &);                          // initialize with UTL_VOID, etc.
        explicit ArrayOfBasicEnumSL(const std::type_info &, ArrayOfBasicEnumSL &);    // non const copy constructor
        ArrayOfBasicEnumSL(const std::type_info &, const ArrayOfBasicEnumSL &);    // copy constructor with std::type_info
        ArrayOfBasicEnumSL(const ArrayOfBasicEnumSL &);                // copy constructor
        ~ArrayOfBasicEnumSL();                                         // destructor
        // Special operators
        BasicEnumSL &operator [] (int);                                // read or write a location
        const BasicEnumSL operator [] (int) const;                     // read a location
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (const BasicEnumSL &) const;                  // logical equal
        bool operator == (const ArrayOfBasicEnumSL &) const;           // logical equal
        bool operator != (const BasicEnumSL &) const;                  // logical not equal
        bool operator != (const ArrayOfBasicEnumSL &) const;           // logical not equal
        // Assignment operators
        ArrayOfBasicEnumSL &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
        ArrayOfBasicEnumSL &operator = (const BasicEnumSL &);          // equal
        ArrayOfBasicEnumSL &operator = (const ArrayOfBasicEnumSL &);   // equal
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
        const ArrayOfBasicEnumSL Slice(int start, int end) const;      // readable version
        ArrayOfBasicEnumSL Slice(int start, int end);                  // read - write version
        // get the size of the array
        int GetSize() const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resie or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int size, const BasicEnumSL &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWArrayOfBasicEnumSLIter Begin();                        // read / write version
        const RArrayOfBasicEnumSLIter Begin() const;                   // read only version
        // Get an instance of a reverse iterator for this array
        const RWArrayOfBasicEnumSLIter RBegin();                       // read / write version
        const RArrayOfBasicEnumSLIter RBegin() const;                  // read only version

        // returns true if value is equal in any element.
        bool AnyEqual(const BasicEnumSL &) const;
        bool AnyEqual(const ArrayOfBasicEnumSL &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(const BasicEnumSL &) const;
        bool AllNotEqual(const ArrayOfBasicEnumSL &) const;
        // returns array of bool representing the test
        // for equal per index
        const BoolS1D Equal(const BasicEnumSL &) const;
        const BoolS1D Equal(const ArrayOfBasicEnumSL &) const;
        // returns array of bool representing the test
        // for not equal per index
        const BoolS1D NotEqual(const BasicEnumSL &) const;
        const BoolS1D NotEqual(const ArrayOfBasicEnumSL &) const;

        friend class RWArrayOfBasicEnumSLIter;
        friend class RArrayOfBasicEnumSLIter;
    protected:
        explicit ArrayOfBasicEnumSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };


    // *****************************************************************************
    // RWArrayOfBasicEnumMLIter class - Read / Write data iterator class for ArrayOfBasicEnumML class.

    class ArrayOfBasicEnumML;                                          // forward reference

    class RWArrayOfBasicEnumMLIter
    {
    public:
        RWArrayOfBasicEnumMLIter();
        RWArrayOfBasicEnumMLIter(const RWArrayOfBasicEnumMLIter &);
        ~RWArrayOfBasicEnumMLIter();
        // Traversal operators
        RWArrayOfBasicEnumMLIter &operator ++ ();
        RWArrayOfBasicEnumMLIter &operator += (int);
        RWArrayOfBasicEnumMLIter &operator -- ();
        RWArrayOfBasicEnumMLIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWArrayOfBasicEnumMLIter &) const;
        bool operator != (const RWArrayOfBasicEnumMLIter &) const;
        // Assignment operators
        RWArrayOfBasicEnumMLIter &operator = (const RWArrayOfBasicEnumMLIter &);    // copy another iterator
        RWArrayOfBasicEnumMLIter &operator = (ArrayOfBasicEnumML &);   // iterator for read / write
        // Dref operator
        BasicEnumML &operator * ();                                    // access for read / write
        const BasicEnumML operator * () const;                         // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // RArrayOfBasicEnumMLIter class - Read only data iterator class for ArrayOfBasicEnumML class.

    class RArrayOfBasicEnumMLIter
    {
    public:
        RArrayOfBasicEnumMLIter();
        RArrayOfBasicEnumMLIter(const RArrayOfBasicEnumMLIter &);
        RArrayOfBasicEnumMLIter(const RWArrayOfBasicEnumMLIter &);
        ~RArrayOfBasicEnumMLIter();
        // Traversal operators
        RArrayOfBasicEnumMLIter &operator ++ ();
        RArrayOfBasicEnumMLIter &operator += (int);
        RArrayOfBasicEnumMLIter &operator -- ();
        RArrayOfBasicEnumMLIter &operator -= (int);
        // Comparison operators
        bool operator == (const RArrayOfBasicEnumMLIter &) const;
        bool operator != (const RArrayOfBasicEnumMLIter &) const;
        // Assignment operators
        RArrayOfBasicEnumMLIter &operator = (const RArrayOfBasicEnumMLIter &);    // copy another iterator
        RArrayOfBasicEnumMLIter &operator = (const RWArrayOfBasicEnumMLIter &);    // copy RW iterator
        RArrayOfBasicEnumMLIter &operator = (const ArrayOfBasicEnumML &);    // iterator for read / write
        // Dref operator
        const BasicEnumML operator * () const;                         // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // ArrayOfBasicEnumML class

    class ArrayOfBasicEnumML : public BasicVar
    {
    public:
        // Administration
        explicit ArrayOfBasicEnumML(const std::type_info &, int size = 0);    // default and initialization constructor, size only
        explicit ArrayOfBasicEnumML(const std::type_info &, int size, const BasicEnumML &val);    // initialization constructor, size and default
        explicit ArrayOfBasicEnumML(const MagicVar &);                          // initialize with UTL_VOID, etc.
        explicit ArrayOfBasicEnumML(const std::type_info &, ArrayOfBasicEnumML &);    // non const copy constructor
        ArrayOfBasicEnumML(const std::type_info &, const ArrayOfBasicEnumML &);    // copy constructor with std::type_info
        ArrayOfBasicEnumML(const ArrayOfBasicEnumML &);                // copy constructor
        ~ArrayOfBasicEnumML();                                         // destructor
        // Special operators
        BasicEnumML &operator [] (int);                                // read or write a location
        const BasicEnumML operator [] (int) const;                     // read a location
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (const BasicEnumML &) const;                  // logical equal
        bool operator == (const ArrayOfBasicEnumML &) const;           // logical equal
        bool operator != (const BasicEnumML &) const;                  // logical not equal
        bool operator != (const ArrayOfBasicEnumML &) const;           // logical not equal
        // Assignment operators
        ArrayOfBasicEnumML &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
        ArrayOfBasicEnumML &operator = (const BasicEnumML &);          // equal
        ArrayOfBasicEnumML &operator = (const ArrayOfBasicEnumML &);   // equal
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
        const ArrayOfBasicEnumML Slice(int start, int end) const;      // readable version
        ArrayOfBasicEnumML Slice(int start, int end);                  // read - write version
        // get the size of the array
        int GetSize() const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resie or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int size, const BasicEnumML &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWArrayOfBasicEnumMLIter Begin();                        // read / write version
        const RArrayOfBasicEnumMLIter Begin() const;                   // read only version
        // Get an instance of a reverse iterator for this array
        const RWArrayOfBasicEnumMLIter RBegin();                       // read / write version
        const RArrayOfBasicEnumMLIter RBegin() const;                  // read only version

        // returns true if value is equal in any element.
        bool AnyEqual(const BasicEnumML &) const;
        bool AnyEqual(const ArrayOfBasicEnumML &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(const BasicEnumML &) const;
        bool AllNotEqual(const ArrayOfBasicEnumML &) const;
        // returns array of bool representing the test
        // for equal per index
        const BoolS1D Equal(const BasicEnumML &) const;
        const BoolS1D Equal(const ArrayOfBasicEnumML &) const;
        // returns array of bool representing the test
        // for not equal per index
        const BoolS1D NotEqual(const BasicEnumML &) const;
        const BoolS1D NotEqual(const ArrayOfBasicEnumML &) const;

        friend class RWArrayOfBasicEnumMLIter;
        friend class RArrayOfBasicEnumMLIter;
    protected:
        explicit ArrayOfBasicEnumML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };
    // *****************************************************************************
    // RWArrayOfBasicEnumS3DIter class - Read / Write data iterator class for ArrayOfBasicEnumS3D class.

    class ArrayOfBasicEnumS3D;                                         // forward reference

    class RWArrayOfBasicEnumS3DIter
    {
    public:
        RWArrayOfBasicEnumS3DIter();
        RWArrayOfBasicEnumS3DIter(const RWArrayOfBasicEnumS3DIter &);
        ~RWArrayOfBasicEnumS3DIter();
        // Traversal operators
        RWArrayOfBasicEnumS3DIter &operator ++ ();
        RWArrayOfBasicEnumS3DIter &operator += (int);
        RWArrayOfBasicEnumS3DIter &operator -- ();
        RWArrayOfBasicEnumS3DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWArrayOfBasicEnumS3DIter &) const;
        bool operator != (const RWArrayOfBasicEnumS3DIter &) const;
        // Assignment operators
        RWArrayOfBasicEnumS3DIter &operator = (const RWArrayOfBasicEnumS3DIter &);    // copy another iterator
        RWArrayOfBasicEnumS3DIter &operator = (ArrayOfBasicEnumS3D &); // iterator for read / write
        // Dref operator
        BasicEnumS3D &operator * ();                                   // access for read / write
        const BasicEnumS3D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // RArrayOfBasicEnumS3DIter class - Read only data iterator class for ArrayOfBasicEnumS3D class.

    class RArrayOfBasicEnumS3DIter
    {
    public:
        RArrayOfBasicEnumS3DIter();
        RArrayOfBasicEnumS3DIter(const RArrayOfBasicEnumS3DIter &);
        RArrayOfBasicEnumS3DIter(const RWArrayOfBasicEnumS3DIter &);
        ~RArrayOfBasicEnumS3DIter();
        // Traversal operators
        RArrayOfBasicEnumS3DIter &operator ++ ();
        RArrayOfBasicEnumS3DIter &operator += (int);
        RArrayOfBasicEnumS3DIter &operator -- ();
        RArrayOfBasicEnumS3DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RArrayOfBasicEnumS3DIter &) const;
        bool operator != (const RArrayOfBasicEnumS3DIter &) const;
        // Assignment operators
        RArrayOfBasicEnumS3DIter &operator = (const RArrayOfBasicEnumS3DIter &);    // copy another iterator
        RArrayOfBasicEnumS3DIter &operator = (const RWArrayOfBasicEnumS3DIter &);    // copy RW iterator
        RArrayOfBasicEnumS3DIter &operator = (const ArrayOfBasicEnumS3D &);    // iterator for read / write
        // Dref operator
        const BasicEnumS3D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // ArrayOfBasicEnumS3D class

    class ArrayOfBasicEnumS3D : public BasicVar
    {
    public:
        // Administration
        explicit ArrayOfBasicEnumS3D(const std::type_info &, int size = 0);    // default and initialization constructor, size only
        explicit ArrayOfBasicEnumS3D(const std::type_info &, int size, const BasicEnumS3D &val);    // initialization constructor, size and default
        explicit ArrayOfBasicEnumS3D(const MagicVar &);                         // initialize with UTL_VOID, etc.
        explicit ArrayOfBasicEnumS3D(const std::type_info &, ArrayOfBasicEnumS3D &);    // non const copy constructor
        ArrayOfBasicEnumS3D(const std::type_info &, const ArrayOfBasicEnumS3D &);    // copy constructor with std::type_info
        ArrayOfBasicEnumS3D(const ArrayOfBasicEnumS3D &);              // copy constructor
        ~ArrayOfBasicEnumS3D();                                        // destructor
        // Special operators
        BasicEnumS3D &operator [] (int);                               // read or write a location
        const BasicEnumS3D operator [] (int) const;                    // read a location
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (const BasicEnumS3D &) const;                 // logical equal
        bool operator == (const ArrayOfBasicEnumS3D &) const;          // logical equal
        bool operator != (const BasicEnumS3D &) const;                 // logical not equal
        bool operator != (const ArrayOfBasicEnumS3D &) const;          // logical not equal
        // Assignment operators
        ArrayOfBasicEnumS3D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
        ArrayOfBasicEnumS3D &operator = (const BasicEnumS3D &);        // equal
        ArrayOfBasicEnumS3D &operator = (const ArrayOfBasicEnumS3D &); // equal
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
        const ArrayOfBasicEnumS3D Slice(int start, int end) const;     // readable version
        ArrayOfBasicEnumS3D Slice(int start, int end);                 // read - write version
        // get the size of the array
        int GetSize() const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resie or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int size, const BasicEnumS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWArrayOfBasicEnumS3DIter Begin();                       // read / write version
        const RArrayOfBasicEnumS3DIter Begin() const;                  // read only version
        // Get an instance of a reverse iterator for this array
        const RWArrayOfBasicEnumS3DIter RBegin();                      // read / write version
        const RArrayOfBasicEnumS3DIter RBegin() const;                 // read only version

        // returns true if value is equal in any element.
        bool AnyEqual(const BasicEnumS3D &) const;
        bool AnyEqual(const ArrayOfBasicEnumS3D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(const BasicEnumS3D &) const;
        bool AllNotEqual(const ArrayOfBasicEnumS3D &) const;
        // returns array of bool representing the test
        // for equal per index
        const BoolS1D Equal(const BasicEnumS3D &) const;
        const BoolS1D Equal(const ArrayOfBasicEnumS3D &) const;
        // returns array of bool representing the test
        // for not equal per index
        const BoolS1D NotEqual(const BasicEnumS3D &) const;
        const BoolS1D NotEqual(const ArrayOfBasicEnumS3D &) const;

        friend class RWArrayOfBasicEnumS3DIter;
        friend class RArrayOfBasicEnumS3DIter;
    protected:
        explicit ArrayOfBasicEnumS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };


    // *****************************************************************************
    // RWArrayOfBasicEnumM3DIter class - Read / Write data iterator class for ArrayOfBasicEnumM3D class.

    class ArrayOfBasicEnumM3D;                                         // forward reference

    class RWArrayOfBasicEnumM3DIter
    {
    public:
        RWArrayOfBasicEnumM3DIter();
        RWArrayOfBasicEnumM3DIter(const RWArrayOfBasicEnumM3DIter &);
        ~RWArrayOfBasicEnumM3DIter();
        // Traversal operators
        RWArrayOfBasicEnumM3DIter &operator ++ ();
        RWArrayOfBasicEnumM3DIter &operator += (int);
        RWArrayOfBasicEnumM3DIter &operator -- ();
        RWArrayOfBasicEnumM3DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RWArrayOfBasicEnumM3DIter &) const;
        bool operator != (const RWArrayOfBasicEnumM3DIter &) const;
        // Assignment operators
        RWArrayOfBasicEnumM3DIter &operator = (const RWArrayOfBasicEnumM3DIter &);    // copy another iterator
        RWArrayOfBasicEnumM3DIter &operator = (ArrayOfBasicEnumM3D &); // iterator for read / write
        // Dref operator
        BasicEnumM3D &operator * ();                                   // access for read / write
        const BasicEnumM3D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // RArrayOfBasicEnumM3DIter class - Read only data iterator class for ArrayOfBasicEnumM3D class.

    class RArrayOfBasicEnumM3DIter
    {
    public:
        RArrayOfBasicEnumM3DIter();
        RArrayOfBasicEnumM3DIter(const RArrayOfBasicEnumM3DIter &);
        RArrayOfBasicEnumM3DIter(const RWArrayOfBasicEnumM3DIter &);
        ~RArrayOfBasicEnumM3DIter();
        // Traversal operators
        RArrayOfBasicEnumM3DIter &operator ++ ();
        RArrayOfBasicEnumM3DIter &operator += (int);
        RArrayOfBasicEnumM3DIter &operator -- ();
        RArrayOfBasicEnumM3DIter &operator -= (int);
        // Comparison operators
        bool operator == (const RArrayOfBasicEnumM3DIter &) const;
        bool operator != (const RArrayOfBasicEnumM3DIter &) const;
        // Assignment operators
        RArrayOfBasicEnumM3DIter &operator = (const RArrayOfBasicEnumM3DIter &);    // copy another iterator
        RArrayOfBasicEnumM3DIter &operator = (const RWArrayOfBasicEnumM3DIter &);    // copy RW iterator
        RArrayOfBasicEnumM3DIter &operator = (const ArrayOfBasicEnumM3D &);    // iterator for read / write
        // Dref operator
        const BasicEnumM3D operator * () const;                        // access for read only
        // Traversal
        void Begin();                                                  // start at beginning
        void RBegin();                                                 // start at end
        bool End() const;                                              // have we reached the end?
        bool REnd() const;                                             // have we reached the beginning?

    protected:
        hdr_handle HD;
    };

    // *****************************************************************************
    // ArrayOfBasicEnumM3D class

    class ArrayOfBasicEnumM3D : public BasicVar
    {
    public:
        // Administration
        explicit ArrayOfBasicEnumM3D(const std::type_info &, int size = 0);    // default and initialization constructor, size only
        explicit ArrayOfBasicEnumM3D(const std::type_info &, int size, const BasicEnumM3D &val);    // initialization constructor, size and default
        explicit ArrayOfBasicEnumM3D(const MagicVar &);                         // initialize with UTL_VOID, etc.
        explicit ArrayOfBasicEnumM3D(const std::type_info &, ArrayOfBasicEnumM3D &);    // non const copy constructor
        ArrayOfBasicEnumM3D(const std::type_info &, const ArrayOfBasicEnumM3D &);    // copy constructor with std::type_info
        ArrayOfBasicEnumM3D(const ArrayOfBasicEnumM3D &);              // copy constructor
        ~ArrayOfBasicEnumM3D();                                        // destructor
        // Special operators
        BasicEnumM3D &operator [] (int);                               // read or write a location
        const BasicEnumM3D operator [] (int) const;                    // read a location
        // Conditional operators
        bool operator == (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;                     // compare for UTL_VOID, etc.
        bool operator == (const BasicEnumM3D &) const;                 // logical equal
        bool operator == (const ArrayOfBasicEnumM3D &) const;          // logical equal
        bool operator != (const BasicEnumM3D &) const;                 // logical not equal
        bool operator != (const ArrayOfBasicEnumM3D &) const;          // logical not equal
        // Assignment operators
        ArrayOfBasicEnumM3D &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
        ArrayOfBasicEnumM3D &operator = (const BasicEnumM3D &);        // equal
        ArrayOfBasicEnumM3D &operator = (const ArrayOfBasicEnumM3D &); // equal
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
        const ArrayOfBasicEnumM3D Slice(int start, int end) const;     // readable version
        ArrayOfBasicEnumM3D Slice(int start, int end);                 // read - write version
        // get the size of the array
        int GetSize() const;
        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(const std::type_info &, int size, SV_CONTENT content = SV_CONTENT_KEEP);
        // resize or realloc, initialize with val on resie or
        // initialize new cells with val on realloc.
        void Resize(const std::type_info &, int size, const BasicEnumM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
        // Get an instance of a data iterator for this array
        const RWArrayOfBasicEnumM3DIter Begin();                       // read / write version
        const RArrayOfBasicEnumM3DIter Begin() const;                  // read only version
        // Get an instance of a reverse iterator for this array
        const RWArrayOfBasicEnumM3DIter RBegin();                      // read / write version
        const RArrayOfBasicEnumM3DIter RBegin() const;                 // read only version

        // returns true if value is equal in any element.
        bool AnyEqual(const BasicEnumM3D &) const;
        bool AnyEqual(const ArrayOfBasicEnumM3D &) const;
        // returns true if value is not equal in any element.
        bool AllNotEqual(const BasicEnumM3D &) const;
        bool AllNotEqual(const ArrayOfBasicEnumM3D &) const;
        // returns array of bool representing the test
        // for equal per index
        const BoolS1D Equal(const BasicEnumM3D &) const;
        const BoolS1D Equal(const ArrayOfBasicEnumM3D &) const;
        // returns array of bool representing the test
        // for not equal per index
        const BoolS1D NotEqual(const BasicEnumM3D &) const;
        const BoolS1D NotEqual(const ArrayOfBasicEnumM3D &) const;

        friend class RWArrayOfBasicEnumM3DIter;
        friend class RArrayOfBasicEnumM3DIter;
    protected:
        explicit ArrayOfBasicEnumM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
    };
}                                                                      // namespace UTL

