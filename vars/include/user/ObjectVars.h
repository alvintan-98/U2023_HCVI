#pragma once

#include "BasicVars.h"
#include "IterVars.h"


// ****************************** Unison ***************************************
// ObjectVars.h
// Structured variable definitions for Object reference classes.
// ****************************** Unison ***************************************

// ***************************************************************************** 
// ObjectS class

/** @file
@brief Defines @ref Object_Ref "Object Reference" structured variables */
/** @defgroup Object_Ref Object Reference
@{
@ingroup StructuredVariables
        
An Object Reference is a reference to a Unison object that provides an API via class methods to the object.
There is a unique Object Type created for each unique Unison object. A set of
services to lookup Unison objects is provided, but these objects are just a
reference into the Unison version of the object. To create or delete the Unison object,
the user must use the Unison GUI tools or Object Processor tool.
*/

/** @defgroup ObjectS Site-Less (single-valued) Object
@{
@ingroup Object_Ref
*/
namespace UTL { 

    /** @brief Class for ObjectS variables */
    class ObjectS : public BasicVar
    {
    public:
        /** @defgroup ObjectS_INSTANTIATION Instantiation and Initialization
        @{
        @ingroup ObjectS
        */
                                                // Administration
        /** See @ref NNType_Constructors */
        ObjectS();                                      // default and initialization constructor
        /** See @ref NNType_Constructors */
        explicit ObjectS(const MagicVar &);                      // initialize with UTL_VOID, etc.
        /** See @ref NNType_Constructors */
        ObjectS(const ObjectS &);                       // copy constructor
        /** Instantiates the variable and initializes it to a value of type UTL::Object.*/
        ObjectS(const UTL::Object &);                   // constructor from object
        /** See @ref NNType_Constructors */
        ObjectS(const char *);                          // constructor from object name
        /** See @ref NNType_Constructors */
        ~ObjectS();                                     // destructor
        /** @} */

                                                // Conditional operators
        /** @defgroup ObjectS_COND Conditional Operators & BIFs
        @{
        @ingroup ObjectS
        */
        /** See @ref NNType_Cond */
        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
        /** See @ref NNType_Cond */
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
        /** See @ref NNType_Cond */
        bool operator == (const ObjectS &) const;       // logical equal
        /** See @ref NNType_Cond */
        bool operator != (const ObjectS &) const;       // logical not equal
        /** See @ref NNType_Cond */
        bool operator == (const UTL::Object &) const;        // logical equal
        /** See @ref NNType_Cond */
        bool operator != (const UTL::Object &) const;        // logical not equal
        /** See @ref NNType_Cond */
        bool operator == (const char *) const;
        /** See @ref NNType_Cond */
        bool operator != (const char *) const;
        /** @} */
                                                // Assignment operators
        /** @defgroup ObjectS_INSTANTIATION Instantiation and Initialization
        @{
        @ingroup ObjectS
        */
        /** See @ref NNType_Constructors */
        ObjectS &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
        /** See @ref NNType_Constructors */
        ObjectS &operator = (const ObjectS &);          // equal
        /** Copy assignment constructor, instantiates the variable and initializes it from a variable of type UTL::Object */
        ObjectS &operator = (const UTL::Object &);      // equal
        /** See @ref NNType_Constructors */
        ObjectS &operator = (const char *);             // equal
        /** @} */
                                                // Casting operators
        /** @defgroup Object_CAST Type Casting Operator
        @{
        @ingroup ObjectS
        */
        /** See @ref NNType_Casts */
        operator UTL::Object () const;                  // Get an Object back
        /** @} */
                                                // Services


        typedef UTL::Object type;
        static const SV_TYPE  TYPE = SV_OBJECT;
        static const SV_CONFIG CFG = SV_SCALAR_S;
    protected:
        explicit ObjectS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// ObjectM class

/** @defgroup ObjectM Multi-Site Object
@{
@ingroup Object_Ref
*/
    /** @brief Class for ObjectM variables */
    class ObjectM : public BasicVar
    {
    public:
        /** @defgroup ObjectM_INSTANTIATION Instantiation and Initialization
        @{
        @ingroup ObjectM
        */
                                                // Administration
        /** See @ref NNType_Constructors */
        ObjectM();                                      // default constructor
        /** See @ref NNType_Constructors */
        ObjectM(const ObjectS &);              // initialization constructor
        /** See @ref NNType_Constructors */
        ObjectM(const ObjectM &);                       // copy constructor
        /** See @ref NNType_Constructors */
        explicit ObjectM(const MagicVar &);             // initialize with UTL_VOID, etc.
        /** Instantiates the variable and initializes it to a value of type UTL::Object.*/
        ObjectM(const UTL::Object &);          // constructor from object
        /** See @ref NNType_Constructors */
        ObjectM(const char *);                 // constructor from object name
        ~ObjectM();                                     // destructor
        /** @} */

                                                // Special operators
        /** @defgroup Object_SITE Site Access operators
        @{
        @ingroup ObjectM
        */
        /** See @ref NNSite_Operators */
        ObjectSRef operator [] (SITE);                    // access to data on specified site
        /** See @ref NNSite_Operators */
        const ObjectS operator [] (SITE) const;         // safe access version for reading
        /** @} */
                                                // Conditional operators
        /** @defgroup ObjectM_COND Conditional Operators & BIFs
        @{
        @ingroup ObjectM
        */
        /** See @ref NNType_Cond */
        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
        /** See @ref NNType_Cond */
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
        /** See @ref NNType_Cond */
        bool operator == (const ObjectS &) const;       // logical equal
        /** See @ref NNType_Cond */
        bool operator == (const ObjectM &) const;       // logical equal
        /** See @ref NNType_Cond */
        bool operator != (const ObjectS &) const;       // logical not equal
        /** See @ref NNType_Cond */
        bool operator != (const ObjectM &) const;       // logical not equal
        /** See @ref NNType_Cond */
        bool operator == (const UTL::Object &) const;   // logical equal
        /** See @ref NNType_Cond */
        bool operator != (const UTL::Object &) const;   // logical not equal
        /** See @ref NNType_Cond */
        bool operator == (const char *) const;
        /** See @ref NNType_Cond */
        bool operator != (const char *) const;
        /** @} */
                                                // Assignment operators
        /** @defgroup ObjectM_INSTANTIATION Instantiation and Initialization
        @{
        @ingroup ObjectM
        */
        /** See @ref NNType_Constructors */
        ObjectM &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
        /** See @ref NNType_Constructors */
        ObjectM &operator = (const ObjectS &);          // equal
        /** See @ref NNType_Constructors */
        ObjectM &operator = (const ObjectM &);          // equal
        /** Copy assignment constructor, instantiates the variable and initializes it from a variable of type UTL::Object */
        ObjectM &operator = (const UTL::Object &);      // equal
        /** See @ref NNType_Constructors */
        ObjectM &operator = (const char *);             // equal
        /** @} */
                                                // Casting operators
                                                // Services

        /** @defgroup ObjectM_COND Conditional Operators & BIFs
        @{
        @ingroup ObjectM
        */
                                                        // returns true if value in any site is equal to same
                                                        // site on the specified variable.
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const ObjectM &) const;
                                                        // returns true if value in any site is not equal to 
                                                        // same site on the specified variable.
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const ObjectM &) const;

                                                        // returns multisite bool representing the test
                                                        // for equal on each site.
        /** See @ref NNType_Cond_PerSite */
        const BoolM Equal(const ObjectM &) const;
                                                        // returns multisite bool representing the test
                                                        // for not equal on each site.
        /** See @ref NNType_Cond_PerSite */
        const BoolM NotEqual(const ObjectM &) const;
        /** @} */

        /** @defgroup ObjectM_INSTANTIATION Instantiation and Initialization
        @{
        @ingroup ObjectM
        */
                                                        // assigns all loaded site values of the specified
                                                        // variable to this variable. Normal operation is
                                                        // on active sites.
        /** See @ref NNType_LoadedSitesAssign "LoadedSitesAssign" */
        void LoadedSitesAssign(const ObjectM &);
        /** @} */

        typedef UTL::Object type;
        static const SV_TYPE  TYPE = SV_OBJECT;
        static const SV_CONFIG CFG = SV_SCALAR_M;
    protected:
        explicit ObjectM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} ObjectM */
/** @defgroup Object_Arrays Object Arrays and Lists
@{
@ingroup Object_Ref
*/
// ***************************************************************************** 
// RWObjectS1DIter class - Read / Write data iterator class for ObjectS1D class.

class ObjectS1D;                                        // forward reference

/** @defgroup ObjectS1D 1-Dimension Object Array
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ObjectS1D */
    class RWObjectS1DIter : public RWIterBase<Object>
    {
    public:
        /** See @ref Type_Iter_Const */
        RWObjectS1DIter() : RWIterBase<Object>() {}
        /** See @ref Type_Iter_Const */
        RWObjectS1DIter(const RWObjectS1DIter & ot) : RWIterBase<Object>(ot) {}
        // Assignment operators
        /** @cond OMIT */
        SV_ITER_INHERIT_ASSIGN(RWObjectS1DIter, RWIterBase<Object>);
        /** @endcond */
        /** See @ref Type_Iter_Const */
        RWObjectS1DIter &operator = (ObjectS1D &);          // iterator for read / write
    };

// ***************************************************************************** 
// RObjectS1DIter class - Read only data iterator class for ObjectS1D class.

    /** @brief Read-only iterator for ObjectS1D */
    class RObjectS1DIter : public RIterBase<Object>
    {
    public:
        /** See @ref Type_Iter_Const */
        RObjectS1DIter() : RIterBase<Object>() {}
        /** See @ref Type_Iter_Const */
        RObjectS1DIter(const RObjectS1DIter & ot) : RIterBase<Object>(ot) {}
        /** See @ref Type_Iter_Const */
        RObjectS1DIter(const RWObjectS1DIter & ot) : RIterBase<Object>(ot) {}
        // Assignment operators
        /** @cond OMIT */
        SV_ITER_INHERIT_ASSIGN(RObjectS1DIter, RIterBase<Object>);
        /** @endcond */
        /** See @ref Type_Iter_Const */
        RObjectS1DIter &operator = (const ObjectS1D &);           // iterator for read
};

// ***************************************************************************** 
// ObjectS1D class

    /** @brief Class for ObjectS 1D array */
    class ObjectS1D : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref Type_Array_Const */
        explicit ObjectS1D(int size = 0);                       // default and initialization constructor, size only
        /** See @ref Type_Array_Const */
        explicit ObjectS1D(int size, const UTL::Object & val);          // initialization constructor, size and default
        /** See @ref Type_Array_Const */
        explicit ObjectS1D(int size, const char * val);          // initialization constructor, size and default
        /** See @ref Type_Array_Const */
        explicit ObjectS1D(const MagicVar &);                    // initialize with UTL_VOID, etc.
        /** See @ref Type_Array_Const */
        ObjectS1D(const ObjectS1D &);                   // copy constructor
        /** See @ref Type_Array_Const */
        ~ObjectS1D();                                   // destructor
                                                // Special operators
        /** See @ref Type_Array_Oper */
        UTL::Object &operator [] (int);                 // read or write a location
        /** See @ref Type_Array_Oper */
        const UTL::Object operator [] (int) const;              // read a location
                                                // Unary operators
        const ObjectS1D operator ! () const;            // not operation
                                                // Conditional operators
        /** See @ref NNType_Cond */
        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
        /** See @ref NNType_Cond */
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
        /** See @ref NNType_Cond */
        bool operator == (const UTL::Object &) const;                           // logical equal
        /** See @ref NNType_Cond */
        bool operator == (const char *) const;                           // logical equal
        /** See @ref NNType_Cond */
        bool operator == (const ObjectS1D &) const;             // logical equal
        /** See @ref NNType_Cond */
        bool operator != (const UTL::Object &) const;                           // logical not equal
        /** See @ref NNType_Cond */
        bool operator != (const char *) const;                           // logical not equal
        /** See @ref NNType_Cond */
        bool operator != (const ObjectS1D &) const;             // logical not equal
                                                // Assignment operators
        /** See @ref Type_Array_Const */
        ObjectS1D &operator = (const MagicVar &);                       // assign to UTL_VOID, etc.
        /** See @ref Type_Array_Const */
        ObjectS1D &operator = (const UTL::Object &);                            // assign each element in array
        /** See @ref Type_Array_Const */
        ObjectS1D &operator = (const char *);                            // assign each element in array
        /** See @ref Type_Array_Const */
        ObjectS1D &operator = (const ObjectS1D &);                      // equal
                                                // Services
                                                        // get a slice of the major dimension
        /** See @ref Type_Array_Slice */
        ObjectS1D Slice(int start, int end) const;        // readable version
        /** See @ref Type_Array_Slice */
        ObjectS1DRef Slice(int start, int end);            // read - write version
                                                        // get the size of the array
        /** See @ref Type_Array_GetSize */
        int GetSize(int dim = 0) const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref Type_Array_Resize */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref Type_Array_Resize */
        void Resize(int size, const ObjectS &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        /** See @ref Type_Iter_Traversal */
        const RWObjectS1DIter Begin();                  // read / write version
        /** See @ref Type_Iter_Traversal */
        const RObjectS1DIter Begin() const;             // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref Type_Iter_Traversal */
        const RWObjectS1DIter RBegin();                 // read / write version
        /** See @ref Type_Iter_Traversal */
        const RObjectS1DIter RBegin() const;            // read only version
                                                        // returns true if value is equal in any element.
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const ObjectS1D &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const ObjectS1D &) const;
                            // returns array of bool representing the test 
                            // for equal per index
        /** See @ref NNType_Cond_PerSite */
    const BoolS1D Equal(const UTL::Object &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS1D Equal(const char *) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS1D Equal(const ObjectS1D &) const;
                            // returns array of bool representing the test 
                            // for not equal per index
        /** See @ref NNType_Cond_PerSite */
    const BoolS1D NotEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS1D NotEqual(const char *) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS1D NotEqual(const ObjectS1D &) const;

    friend class RWObjectS1DIter;
    friend class RObjectS1DIter;
    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_ARRAY_S1D;
    protected:
        explicit ObjectS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// ObjectM1D class

/** @defgroup ObjectM1D Multisite 1-Dimension Object Array
@{
@ingroup Object_Arrays
*/
    /** @brief Class for ObjectM 1D array */
    class ObjectM1D : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref Type_Array_Const */
        explicit ObjectM1D(int size = 0);                       // default and initialization constructor, size only
        /** See @ref Type_Array_Const */
        explicit ObjectM1D(int size, const UTL::Object & val);          // initialization constructor, size and default
        /** See @ref Type_Array_Const */
        explicit ObjectM1D(int size, const char * val);          // initialization constructor, size and default
        /** See @ref Type_Array_Const */
        explicit ObjectM1D(int size, const ObjectM &);  // initialization constructor, size and default
        /** See @ref Type_Array_Const */
        ObjectM1D(const ObjectS1D &);                   // initialization constructor from S1D
        /** See @ref Type_Array_Const */
        explicit ObjectM1D(const MagicVar &);                    // initialize with UTL_VOID, etc.
        /** See @ref Type_Array_Const */
        ObjectM1D(const ObjectM1D &);                   // copy constructor
        /** See @ref Type_Array_Const */
        ~ObjectM1D();                                   // destructor
                                                // Special operators
        /** See @ref Type_Array_Oper */
        const ObjectM operator [] (int) const;          // read a location
        /** See @ref Type_Array_Oper */
        ObjectS1DRef operator [] (SITE);                  // access to data on specified site
        /** See @ref Type_Array_Oper */
        const ObjectS1D operator [] (SITE) const;               // safe access version for reading
                                                // Conditional operators
        /** See @ref NNType_Cond */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref NNType_Cond */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref NNType_Cond */
        bool operator == (const UTL::Object &) const;           // logical equal
        /** See @ref NNType_Cond */
        bool operator == (const char *) const;                  // logical equal
        /** See @ref NNType_Cond */
        bool operator == (const ObjectM &) const;               // logical equal
        /** See @ref NNType_Cond */
        bool operator == (const ObjectS1D &) const;             // logical equal
        /** See @ref NNType_Cond */
        bool operator == (const ObjectM1D &) const;             // logical equal
        /** See @ref NNType_Cond */
        bool operator != (const UTL::Object &) const;           // logical not equal
        /** See @ref NNType_Cond */
        bool operator != (const char *) const;                  // logical not equal
        /** See @ref NNType_Cond */
        bool operator != (const ObjectM &) const;               // logical not equal
        /** See @ref NNType_Cond */
        bool operator != (const ObjectS1D &) const;             // logical not equal
        /** See @ref NNType_Cond */
        bool operator != (const ObjectM1D &) const;             // logical not equal
                                                // Assignment operators
        /** See @ref Type_Array_Const */
        ObjectM1D &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
        /** See @ref Type_Array_Const */
        ObjectM1D &operator = (const UTL::Object &);                    // assign each element
        /** See @ref Type_Array_Const */
        ObjectM1D &operator = (const char *);                    // assign each element
        /** See @ref Type_Array_Const */
        ObjectM1D &operator = (const ObjectM &);                        // assign each element
        /** See @ref Type_Array_Const */
        ObjectM1D &operator = (const ObjectS1D &);              // equal
        /** See @ref Type_Array_Const */
        ObjectM1D &operator = (const ObjectM1D &);              // equal
                                                // Services
                                                        // get a slice of the major dimension
                                                            // readable version
        /** See @ref Type_Array_Slice */
    ObjectM1D Slice(int start, int end) const;
        /** See @ref Type_Array_Slice */
    ObjectM1D Slice(const IntM & start, const IntM & end) const;
                                                            // read - write version
        /** See @ref Type_Array_Slice */
    ObjectM1DRef Slice(int start, int end);
        /** See @ref Type_Array_Slice */
    ObjectM1DRef Slice(const IntM & start, const IntM & end);
                                                        // get the size of the array
        /** See @ref Type_Array_GetSize */
        int GetSize(int dim = 0) const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref Type_Array_Resize */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref Type_Array_Resize */
        void Resize(int size, const UTL::Object & val, SV_CONTENT content = SV_CONTENT_KEEP);
        /** See @ref Type_Array_Resize */
        void Resize(int size, const char * val, SV_CONTENT content = SV_CONTENT_KEEP);
        /** See @ref Type_Array_Resize */
        void Resize(int size, const ObjectS &val, SV_CONTENT content = SV_CONTENT_KEEP);
        /** See @ref Type_Array_Resize */
        void Resize(int size, const ObjectM &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // write all sites at specified index
        /** See @ref Type_Array_SetValue */
        void SetValue(int index, const ObjectM &val);
                                                        // returns true if value is equal in any element.
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const ObjectM &) const;
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const ObjectS1D &) const;
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const ObjectM1D &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const ObjectM &) const;
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const ObjectS1D &) const;
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const ObjectM1D &) const;
                                                        // assigns all loaded site values of the specified
                                                        // variable to this variable. Normal operation is
                                                        // on active sites.
        /** See @ref NNType_LoadedSitesAssign "LoadedSitesAssign" */
        void LoadedSitesAssign(const ObjectM1D &);

        typedef UTL::Object type;
        static const SV_TYPE  TYPE = SV_OBJECT;
        static const SV_CONFIG CFG = SV_ARRAY_M1D;
    protected:
        explicit ObjectM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// RWObjectS2DIter class - Read / Write data iterator class for ObjectS2D class.

class ObjectS2D;                    // forward reference

/** @defgroup ObjectS2D 2-Dimension Object Array
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ObjectS2D */
    class RWObjectS2DIter
    {
    public:
    /** See @ref Type_Iter_Const */
    RWObjectS2DIter();
    /** See @ref Type_Iter_Const */
    RWObjectS2DIter(const RWObjectS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RWObjectS2DIter();
                        // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWObjectS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWObjectS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWObjectS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWObjectS2DIter &operator -= (int);
                        // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWObjectS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWObjectS2DIter &) const;
                        // Assignment operators
    /** See @ref Type_Iter_Const */
    RWObjectS2DIter &operator = (const RWObjectS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWObjectS2DIter &operator = (ObjectS2D &);            // iterator for read / write
                        // Dref operator
    /** See @ref Type_Iter_Traversal */
    ObjectS1DRef operator * ();                // access for read / write
    /** See @ref Type_Iter_Traversal */
    const ObjectS1D &operator * () const;        // access for read only
                        // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                    // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                    // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RObjectS2DIter class - Read only data iterator class for ObjectS2D class.

    /** @brief Read-only iterator for ObjectS1D */
    class RObjectS2DIter
    {
    public:
    /** See @ref Type_Iter_Const */
    RObjectS2DIter();
    /** See @ref Type_Iter_Const */
    RObjectS2DIter(const RObjectS2DIter &);
    /** See @ref Type_Iter_Const */
    RObjectS2DIter(const RWObjectS2DIter &);
    /** See @ref Type_Iter_Const */
    ~RObjectS2DIter();
                        // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RObjectS2DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RObjectS2DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RObjectS2DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RObjectS2DIter &operator -= (int);
                        // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RObjectS2DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RObjectS2DIter &) const;
                        // Assignment operators
    /** See @ref Type_Iter_Const */
    RObjectS2DIter &operator = (const RObjectS2DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RObjectS2DIter &operator = (const RWObjectS2DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RObjectS2DIter &operator = (const ObjectS2D &);    // iterator for read / write
                        // Dref operator
    /** See @ref Type_Iter_Traversal */
    const ObjectS1D &operator * () const;    // access for read only
                        // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                    // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                    // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// ObjectS2D class

    /** @brief Class for ObjectS 2D array */
    class ObjectS2D : public BasicVar
    {
    public:
                        // Administration
    /** See @ref Type_Array_Const */
    explicit ObjectS2D(int dim2 = 0, int dim1 = 0);    // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ObjectS2D(int dim2, int dim1, const UTL::Object & val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ObjectS2D(int dim2, int dim1, const char * val);            // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ObjectS2D(const MagicVar &);            // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ObjectS2D(const ObjectS2D &);            // copy constructor
    /** See @ref Type_Array_Const */
    ~ObjectS2D();                    // destructor
                        // Special operators
    /** See @ref Type_Array_Oper */
    ObjectS1DRef operator [] (int);            // read or write a location
    /** See @ref Type_Array_Oper */
    const ObjectS1D operator [] (int) const;        // read a location
                        // Conditional operators
    /** See @ref NNType_Cond */
    bool operator == (const MagicVar &) const;    // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator != (const MagicVar &) const;    // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator == (const char *) const;        // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const UTL::Object &) const;    // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const ObjectS2D &) const;    // logical equal
    /** See @ref NNType_Cond */
    bool operator != (const char *) const;        // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const UTL::Object &) const;    // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const ObjectS2D &) const;    // logical not equal
                        // Assignment operators
    /** See @ref Type_Array_Const */
    ObjectS2D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ObjectS2D &operator = (const char *);            // equal
    /** See @ref Type_Array_Const */
    ObjectS2D &operator = (const UTL::Object &);        // equal
    /** See @ref Type_Array_Const */
    ObjectS2D &operator = (const ObjectS2D &);        // equal
                        // Services
                            // get a slice of the major dimension
        /** See @ref Type_Array_Slice */
    ObjectS2D Slice(int start, int end) const;    // readable version
        /** See @ref Type_Array_Slice */
    ObjectS2DRef Slice(int start, int end);        // read - write version
                            // get the size of a specified dimension, 1 or 2 or 0 for the total size
        /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
                            // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
                            // resize or realloc, initialize with val on resie or
                            // initialize new cells with val on realloc.
        /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize a specific dimension, 1 or 2. This is an 
                                                        // incrementalservice and will fault if called on an 
                                                        // unitialized array.
        /** See @ref Type_Array_ResizeD */
        void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize and initialize new cells with val on realloc.
        /** See @ref Type_Array_ResizeD */
        void ResizeDimension(int dim, int size, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                            // Get an instance of a data iterator for this array
        /** See @ref Type_Iter_Traversal */
        const RWObjectS2DIter Begin();            // read / write version
        /** See @ref Type_Iter_Traversal */
        const RObjectS2DIter Begin() const;        // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref Type_Iter_Traversal */
        const RWObjectS2DIter RBegin();            // read / write version
        /** See @ref Type_Iter_Traversal */
        const RObjectS2DIter RBegin() const;        // read only version

                            // returns true if value is equal in any element.
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ObjectS2D &) const;
                            // returns true if value is not equal in any element.
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ObjectS2D &) const;
                            // returns array of const char * representing the test 
                            // for equal per index
        /** See @ref NNType_Cond_PerSite */
    const BoolS2D Equal(const char *) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS2D Equal(const UTL::Object &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS2D Equal(const ObjectS2D &) const;
                            // returns array of const char * representing the test 
                            // for not equal per index
        /** See @ref NNType_Cond_PerSite */
    const BoolS2D NotEqual(const char *) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS2D NotEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS2D NotEqual(const ObjectS2D &) const;

    friend class RWObjectS2DIter;
    friend class RObjectS2DIter;
    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_ARRAY_S2D;
    protected:
        explicit ObjectS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// ObjectM2D class

/** @defgroup ObjectM2D Multisite 2-Dimension Object Array
@{
@ingroup Object_Arrays
*/
    /** @brief Class for ObjectM 2D array */
    class ObjectM2D : public BasicVar
    {
    public:
                        // Administration
    /** See @ref Type_Array_Const */
    explicit ObjectM2D(int dim2 = 0, int dim1 = 0);    // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ObjectM2D(int dim2, int dim1, const char * val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ObjectM2D(int dim2, int dim1, const UTL::Object &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ObjectM2D(int dim2, int dim1, const ObjectM &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
        ObjectM2D(const ObjectS2D &);                   // initialization constructor from S2D
    /** See @ref Type_Array_Const */
    explicit ObjectM2D(const MagicVar &);            // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ObjectM2D(const ObjectM2D &);            // copy constructor
    /** See @ref Type_Array_Const */
    ObjectM2D(const ObjectM1D &);            // construct from M1D
    /** See @ref Type_Array_Const */
    ~ObjectM2D();                    // destructor

                        // Special operators
//    ObjectM1D &operator [] (int);                // read/write a location
    const ObjectM1D operator [] (int) const;        // read a location
    ObjectS2DRef operator [] (SITE);            // access to data on specified site
    const ObjectS2D operator [] (SITE) const;        // safe access version for reading

                        // Conditional operators
    /** See @ref NNType_Cond */
    bool operator == (const MagicVar &) const;    // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator != (const MagicVar &) const;    // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator == (const char *) const;        // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const ObjectM &) const;    // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const ObjectS2D &) const;    // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const ObjectM2D &) const;    // logical equal
    /** See @ref NNType_Cond */
    bool operator != (const char *) const;        // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const ObjectM &) const;    // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const ObjectS2D &) const;    // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const ObjectM2D &) const;    // logical not equal
                        // Assignment operators
    /** See @ref Type_Array_Const */
    ObjectM2D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ObjectM2D &operator = (const char *);            // assign to every string in array
    /** Assign Object to every object in the array */
    ObjectM2D &operator = (const Object &);        // assign to every string in array
    /** Assign ObjectM to every ObjectM in the array */
    ObjectM2D &operator = (const ObjectM &);        // assign to every string in array
    /** See @ref Type_Array_Const */
    ObjectM2D &operator = (const ObjectS2D &);        // assign to every site
    /** See @ref Type_Array_Const */
    ObjectM2D &operator = (const ObjectM2D &);        // equal
    /** See @ref Type_Array_Const */
    ObjectM2D &operator = (const ObjectM1D &);        // equal
                        // Services
                            // get a slice of the major dimension
        /** See @ref Type_Array_Slice */
    ObjectM2D Slice(int start, int end) const;    // readable version
        /** See @ref Type_Array_Slice */
    ObjectM2D Slice(const IntM & start, const IntM & end) const;    // readable version
        /** See @ref Type_Array_Slice */
    ObjectM2DRef Slice(int start, int end);        // read - write version
        /** See @ref Type_Array_Slice */
    ObjectM2DRef Slice(const IntM & start, const IntM & end);        // read - write version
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
    void Resize(int dim2, int dim1, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
        /** See @ref Type_Array_Resize */
    void Resize(int dim2, int dim1, const ObjectM &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize a specific dimension, 1 or 2. This is an 
                                                        // incrementalservice and will fault if called on an 
                                                        // unitialized array.
        /** See @ref Type_Array_ResizeD */
        void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize and initialize new cells with val on realloc.
        /** See @ref Type_Array_ResizeD */
        void ResizeDimension(int dim, int size, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                            // write all sites at specified index
        /** See @ref Type_Array_SetValue */
    void SetValue(int index2, const ObjectM1D &val);
        /** See @ref Type_Array_SetValue */
    void SetValue(int index2, int index1, const ObjectM &val);
                            // returns true if value is equal in any element.
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ObjectM &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ObjectS2D &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ObjectM2D &) const;
                            // returns true if value is not equal in any element.
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ObjectM &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ObjectS2D &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ObjectM2D &) const;

                            // returns array of const char * representing the test 
                            // for equal
        /** See @ref NNType_Cond_PerSite */
    const BoolM2D Equal(const char *) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM2D Equal(const ObjectM &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM2D Equal(const ObjectS2D &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM2D Equal(const ObjectM2D &) const;
                            // returns array of const char * representing the test 
                            // for not equal
        /** See @ref NNType_Cond_PerSite */
    const BoolM2D NotEqual(const char *) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM2D NotEqual(const ObjectM &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM2D NotEqual(const ObjectS2D &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM2D NotEqual(const ObjectM2D &) const;
                            // assigns all loaded site values of the specified
                            // variable to this variable. Normal operation is
                            // on active sites.
    /** See @ref NNType_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const ObjectM2D &);

        typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
    protected:
        explicit ObjectM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// RWObjectS3DIter class - Read / Write data iterator class for ObjectS3D class.

class ObjectS3D;                    // forward reference

/** @defgroup ObjectS3D 3-Dimension Object Array
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ObjectS3D */
    class RWObjectS3DIter
    {
    public:
    /** See @ref Type_Iter_Const */
    RWObjectS3DIter();
    /** See @ref Type_Iter_Const */
    RWObjectS3DIter(const RWObjectS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RWObjectS3DIter();
                        // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RWObjectS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RWObjectS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RWObjectS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RWObjectS3DIter &operator -= (int);
                        // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RWObjectS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RWObjectS3DIter &) const;
                        // Assignment operators
    /** See @ref Type_Iter_Const */
    RWObjectS3DIter &operator = (const RWObjectS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RWObjectS3DIter &operator = (ObjectS3D &);            // iterator for read / write
                        // Dref operator
    /** See @ref Type_Iter_Traversal */
    ObjectS2DRef operator * ();                // access for read / write
    /** See @ref Type_Iter_Traversal */
    const ObjectS2D &operator * () const;        // access for read only
                        // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                    // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                    // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RObjectS3DIter class - Read only data iterator class for ObjectS3D class.

    /** @brief Read-only iterator for ObjectS3D */
    class RObjectS3DIter
    {
    public:
    /** See @ref Type_Iter_Const */
    RObjectS3DIter();
    /** See @ref Type_Iter_Const */
    RObjectS3DIter(const RObjectS3DIter &);
    /** See @ref Type_Iter_Const */
    RObjectS3DIter(const RWObjectS3DIter &);
    /** See @ref Type_Iter_Const */
    ~RObjectS3DIter();
                        // Traversal operators
    /** See @ref Type_Iter_Traversal */
    RObjectS3DIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
    RObjectS3DIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
    RObjectS3DIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
    RObjectS3DIter &operator -= (int);
                        // Comparison operators
    /** See @ref Type_Iter_Comp */
    bool operator == (const RObjectS3DIter &) const;
    /** See @ref Type_Iter_Comp */
    bool operator != (const RObjectS3DIter &) const;
                        // Assignment operators
    /** See @ref Type_Iter_Const */
    RObjectS3DIter &operator = (const RObjectS3DIter &);    // copy another iterator
    /** See @ref Type_Iter_Const */
    RObjectS3DIter &operator = (const RWObjectS3DIter &);    // copy RW iterator
    /** See @ref Type_Iter_Const */
    RObjectS3DIter &operator = (const ObjectS3D &);    // iterator for read / write
                        // Dref operator
    /** See @ref Type_Iter_Traversal */
    const ObjectS2D &operator * () const;    // access for read only
                        // Traversal
    /** See @ref Type_Iter_Traversal */
    void Begin();                    // start at beginning
    /** See @ref Type_Iter_Traversal */
    void RBegin();                    // start at end
    /** See @ref Type_Iter_Traversal */
    bool End() const;                // have we reached the end?
    /** See @ref Type_Iter_Traversal */
    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// ObjectS3D class

    /** @brief Class for ObjectS 3-dimensional array */
    class ObjectS3D : public BasicVar
    {
    public:
                        // Administration
    /** See @ref Type_Array_Const */
    explicit ObjectS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);    // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ObjectS3D(int dim3, int dim2, int dim1, const UTL::Object & val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ObjectS3D(int dim3, int dim2, int dim1, const char * val);            // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ObjectS3D(const MagicVar &);            // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ObjectS3D(const ObjectS3D &);            // copy constructor
    /** See @ref Type_Array_Const */
    ~ObjectS3D();                    // destructor
                        // Special operators
    /** See @ref Type_Array_Oper */
    ObjectS2DRef operator [] (int);            // read or write a location
    /** See @ref Type_Array_Oper */
    const ObjectS2D operator [] (int) const;        // read a location
                        // Conditional operators
    /** See @ref NNType_Cond */
    bool operator == (const MagicVar &) const;    // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator != (const MagicVar &) const;    // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator == (const char *) const;        // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const UTL::Object &) const;    // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const ObjectS3D &) const;    // logical equal
    /** See @ref NNType_Cond */
    bool operator != (const char *) const;        // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const UTL::Object &) const;    // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const ObjectS3D &) const;    // logical not equal
                        // Assignment operators
    /** See @ref Type_Array_Const */
    ObjectS3D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ObjectS3D &operator = (const char *);            // equal
    /** See @ref Type_Array_Const */
    ObjectS3D &operator = (const UTL::Object &);        // equal
    /** See @ref Type_Array_Const */
    ObjectS3D &operator = (const ObjectS3D &);        // equal
                        // Services
                            // get a slice of the major dimension
        /** See @ref Type_Array_Slice */
    ObjectS3D Slice(int start, int end) const;    // readable version
        /** See @ref Type_Array_Slice */
    ObjectS3DRef Slice(int start, int end);        // read - write version
                            // get the size of a specified dimension, 1 or 2 or 0 for the total size
        /** See @ref Type_Array_GetSize */
    int GetSize(int dim = 0) const;
                            // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
                            // resize or realloc, initialize with val on resie or
                            // initialize new cells with val on realloc.
        /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize a specific dimension, 1 or 2. This is an 
                                                        // incrementalservice and will fault if called on an 
                                                        // unitialized array.
        /** See @ref Type_Array_ResizeD */
        void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize and initialize new cells with val on realloc.
        /** See @ref Type_Array_ResizeD */
        void ResizeDimension(int dim, int size, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                            // Get an instance of a data iterator for this array
        /** See @ref Type_Iter_Traversal */
        const RWObjectS3DIter Begin();            // read / write version
        /** See @ref Type_Iter_Traversal */
        const RObjectS3DIter Begin() const;        // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref Type_Iter_Traversal */
        const RWObjectS3DIter RBegin();            // read / write version
        /** See @ref Type_Iter_Traversal */
        const RObjectS3DIter RBegin() const;        // read only version

                            // returns true if value is equal in any element.
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ObjectS3D &) const;
                            // returns true if value is not equal in any element.
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ObjectS3D &) const;
                            // returns array of const char * representing the test 
                            // for equal per index
        /** See @ref NNType_Cond_PerSite */
    const BoolS3D Equal(const char *) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS3D Equal(const UTL::Object &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS3D Equal(const ObjectS3D &) const;
                            // returns array of const char * representing the test 
                            // for not equal per index
        /** See @ref NNType_Cond_PerSite */
    const BoolS3D NotEqual(const char *) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS3D NotEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolS3D NotEqual(const ObjectS3D &) const;

    friend class RWObjectS3DIter;
    friend class RObjectS3DIter;

    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_ARRAY_S3D;
    protected:
        explicit ObjectS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// ObjectM3D class

/** @defgroup ObjectM3D Multisite 3-Dimension Object Array
@{
@ingroup Object_Arrays
*/
    /** @brief Class for ObjectM 3-dimensional array */
    class ObjectM3D : public BasicVar
    {
    public:
                        // Administration
    /** See @ref Type_Array_Const */
    explicit ObjectM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);    // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
    explicit ObjectM3D(int dim3, int dim2, int dim1, const char * val);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ObjectM3D(int dim3, int dim2, int dim1, const UTL::Object &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
    explicit ObjectM3D(int dim3, int dim2, int dim1, const ObjectM &);    // initialization constructor, size and default
    /** See @ref Type_Array_Const */
        ObjectM3D(const ObjectS3D &);                   // initialization constructor from S3D
    /** See @ref Type_Array_Const */
    explicit ObjectM3D(const MagicVar &);            // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ObjectM3D(const ObjectM3D &);            // copy constructor
    /** See @ref Type_Array_Const */
    ObjectM3D(const ObjectM2D &);            // construct from M2D
    /** See @ref Type_Array_Const */
    ~ObjectM3D();                    // destructor

                        // Special operators
//    ObjectM2D &operator [] (int);                // read/write a location
    const ObjectM2D operator [] (int) const;        // read a location
    ObjectS3DRef operator [] (SITE);            // access to data on specified site
    const ObjectS3D operator [] (SITE) const;        // safe access version for reading

                        // Conditional operators
    /** See @ref NNType_Cond */
    bool operator == (const MagicVar &) const;    // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator != (const MagicVar &) const;    // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
    bool operator == (const char *) const;        // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const ObjectM &) const;    // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const ObjectS3D &) const;    // logical equal
    /** See @ref NNType_Cond */
    bool operator == (const ObjectM3D &) const;    // logical equal
    /** See @ref NNType_Cond */
    bool operator != (const char *) const;        // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const ObjectM &) const;    // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const ObjectS3D &) const;    // logical not equal
    /** See @ref NNType_Cond */
    bool operator != (const ObjectM3D &) const;    // logical not equal
                        // Assignment operators
    /** See @ref Type_Array_Const */
    ObjectM3D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
    ObjectM3D &operator = (const char *);            // assign to every string in array
    /** Assign Object to every object in the array */
    ObjectM3D &operator = (const Object &);        // assign to every string in array
    /** Assign ObjectM to every ObjectM in the array */
    ObjectM3D &operator = (const ObjectM &);        // assign to every string in array
    /** See @ref Type_Array_Const */
    ObjectM3D &operator = (const ObjectS3D &);        // assign to every site
    /** See @ref Type_Array_Const */
    ObjectM3D &operator = (const ObjectM3D &);        // equal
    /** See @ref Type_Array_Const */
    ObjectM3D &operator = (const ObjectM2D &);        // equal
                        // Services
                            // get a slice of the major dimension
        /** See @ref Type_Array_Slice */
    ObjectM3D Slice(int start, int end) const;    // readable version
        /** See @ref Type_Array_Slice */
    ObjectM3D Slice(const IntM & start, const IntM & end) const;    // readable version
        /** See @ref Type_Array_Slice */
    ObjectM3DRef Slice(int start, int end);        // read - write version
        /** See @ref Type_Array_Slice */
    ObjectM3DRef Slice(const IntM & start, const IntM & end);        // read - write version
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
    void Resize(int dim3, int dim2, int dim1, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
        /** See @ref Type_Array_Resize */
    void Resize(int dim3, int dim2, int dim1, const ObjectM &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize a specific dimension, 1 or 2. This is an 
                                                        // incrementalservice and will fault if called on an 
                                                        // unitialized array.
        /** See @ref Type_Array_ResizeD */
        void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize and initialize new cells with val on realloc.
        /** See @ref Type_Array_ResizeD */
        void ResizeDimension(int dim, int size, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                            // write all sites at specified index
        /** See @ref Type_Array_SetValue */
    void SetValue(int index3, const ObjectM2D &val);
        /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, const ObjectM1D &val);
        /** See @ref Type_Array_SetValue */
    void SetValue(int index3, int index2, int index1, const ObjectM &val);
                            // returns true if value is equal in any element.
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ObjectM &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ObjectS3D &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ObjectM3D &) const;
                            // returns true if value is not equal in any element.
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const char *) const;
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ObjectM &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ObjectS3D &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ObjectM3D &) const;

                            // returns array of const char * representing the test 
                            // for equal
        /** See @ref NNType_Cond_PerSite */
    const BoolM3D Equal(const char *) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM3D Equal(const ObjectM &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM3D Equal(const ObjectS3D &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM3D Equal(const ObjectM3D &) const;
                            // returns array of const char * representing the test 
                            // for not equal
        /** See @ref NNType_Cond_PerSite */
    const BoolM3D NotEqual(const char *) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM3D NotEqual(const ObjectM &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM3D NotEqual(const ObjectS3D &) const;
        /** See @ref NNType_Cond_PerSite */
    const BoolM3D NotEqual(const ObjectM3D &) const;
                            // assigns all loaded site values of the specified
                            // variable to this variable. Normal operation is
                            // on active sites.
    /** See @ref NNType_LoadedSitesAssign "LoadedSitesAssign" */
    void LoadedSitesAssign(const ObjectM3D &);

    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
    protected:
        explicit ObjectM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// ObjectSLIter class - iterator class for ObjectSL class

class ObjectSL;                                 // forward reference

/** @defgroup ObjectSL Object List
@{
@ingroup Object_Arrays
*/
    /** @brief Iterator for ObjectSL */
    class ObjectSLIter
    {
    public:
        /** See @ref Type_Iter_Const */
        ObjectSLIter();
        /** See @ref Type_Iter_Const */
        ObjectSLIter(const ObjectSLIter &);
        /** See @ref Type_Iter_Const */
        ~ObjectSLIter();
                                                // Traversal operators
        /** See @ref Type_Iter_Traversal */
        ObjectSLIter &operator ++ ();
        /** See @ref Type_Iter_Traversal */
        ObjectSLIter &operator += (int);
        /** See @ref Type_Iter_Traversal */
        ObjectSLIter &operator -- ();
        /** See @ref Type_Iter_Traversal */
        ObjectSLIter &operator -= (int);
                                                // Comparison operators
        /** See @ref Type_Iter_Comp */
        bool operator == (const ObjectSLIter &) const;
        /** See @ref Type_Iter_Comp */
        bool operator != (const ObjectSLIter &) const;
                                                // Assignment operators
        /** See @ref Type_Iter_Const */
        ObjectSLIter &operator = (const ObjectSLIter &);        // copy another iterator
        /** See @ref Type_Iter_Const */
        ObjectSLIter &operator = (ObjectSL &);                  // iterator for read / write
        /** See @ref Type_Iter_Const */
        ObjectSLIter &operator = (const ObjectSL &);            // iterator for read only
                                                // Dref operator
        /** See @ref Type_Iter_Traversal */
        UTL::Object &operator * ();                          // access for read / write
        /** See @ref Type_Iter_Traversal */
        UTL::Object operator * () const;                     // access for read only
                                                // Traversal
        /** See @ref Type_Iter_Traversal */
        void Begin();                                   // start at beginning
        /** See @ref Type_Iter_Traversal */
        void RBegin();                                  // start at end
        /** See @ref Type_Iter_Traversal */
        bool End() const;                               // have we reached the end?
        /** See @ref Type_Iter_Traversal */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// ***************************************************************************** 
// ObjectSL class

    /** @brief Class for ObjectS List */
    class ObjectSL : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref Type_List_Constr */
        explicit ObjectSL(int size = 0);                // default and initialization constructor, size only
        /** See @ref Type_List_Constr */
        explicit ObjectSL(int size, const UTL::Object & val);   // initialization constructor, size and default
        /** See @ref Type_List_Constr */
        explicit ObjectSL(int size, const char * val);   // initialization constructor, size and default
        /** See @ref Type_List_Constr */
        explicit ObjectSL(const MagicVar &);                     // initialize with UTL_VOID, etc.
        /** See @ref Type_List_Constr */
        ObjectSL(const ObjectSL &);                     // copy constructor
        /** See @ref Type_List_Constr */
        ~ObjectSL();                                    // destructor
                                                // Special operators
        /** See @ref Type_List_Index */
        UTL::Object &operator [] (int index);           // read write access
        /** See @ref Type_List_Index */
        const UTL::Object operator [] (int index) const;      // read only
                                                // List operators
        /** See @ref Type_List_QOper */
        const ObjectSL operator + (const UTL::Object &) const;          // add number to end of copied list
        /** See @ref Type_List_QOper */
        const ObjectSL operator + (const char *) const;          // add number to end of copied list
        /** See @ref Type_List_QOper */
        const ObjectSL operator + (const ObjectSL &) const;     // add specified list to end copied of list
        /** See @ref Type_List_QOper */
        const ObjectSL operator - (const UTL::Object &) const;          // remove number from list
        /** See @ref Type_List_QOper */
        const ObjectSL operator - (const char *) const;          // remove number from list
        /** See @ref Type_List_QOper */
        const ObjectSL operator - (const ObjectSL &) const;     // remove specified list from list
                                                // Conditional operators
        /** See @ref Type_List_Compare */
        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
        /** See @ref Type_List_Compare */
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
        /** See @ref Type_List_Compare */
        bool operator == (const UTL::Object &) const;           // logical equal, all values equal
        /** See @ref Type_List_Compare */
        bool operator == (const char *) const;           // logical equal, all values equal
        /** See @ref Type_List_Compare */
        bool operator == (const ObjectSL &) const;      // logical equal
        /** See @ref Type_List_Compare */
        bool operator != (const UTL::Object &) const;           // logical not equal, all values not equal
        /** See @ref Type_List_Compare */
        bool operator != (const char *) const;           // logical not equal, all values not equal
        /** See @ref Type_List_Compare */
        bool operator != (const ObjectSL &) const;      // logical not equal
                                                // Assignment operators
        /** See @ref Type_List_Assign */
        ObjectSL &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        /** See @ref Type_List_Assign */
        ObjectSL &operator = (const UTL::Object &);             // all elements equal
        /** See @ref Type_List_Assign */
        ObjectSL &operator = (const char *);             // all elements equal
        /** See @ref Type_List_Assign */
        ObjectSL &operator = (const ObjectSL &);        // equal
        /** See @ref Type_List_Assign */
        ObjectSL &operator += (const UTL::Object &);            // add number to end of list
        /** See @ref Type_List_Assign */
        ObjectSL &operator += (const char *);            // add number to end of list
        /** See @ref Type_List_Assign */
        ObjectSL &operator += (const ObjectSL &);       // add specified list to end of list
        /** See @ref Type_List_Assign */
        ObjectSL &operator -= (const UTL::Object &);            // remove number from list
        /** See @ref Type_List_Assign */
        ObjectSL &operator -= (const char *);            // remove number from list
        /** See @ref Type_List_Assign */
        ObjectSL &operator -= (const ObjectSL &);       // remove specified list from list
                                                // Casting operators
                                                // Services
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
        const IntS Find(const ObjectS &val, int position = 0) const;
                                                        // reverse find, search from end toward beginning.
        /** See @ref Type_List_Find */
        const IntS RFind(const ObjectS &val, int position = -1) const;
                                                        // count the number of instances found
        /** See @ref Type_List_Count */
        const IntS Count(const ObjectS &val) const;
                                                        // push a number or list to the front of the list
        /** See @ref Type_List_PushFront */
        void PushFront(const UTL::Object &);
        /** See @ref Type_List_PushFront */
        void PushFront(const char *);
        /** See @ref Type_List_PushFront */
        void PushFront(const ObjectSL &);
                                                        // pop a number from the front of the list
        /** See @ref Type_List_PopFront */
        const ObjectS PopFront();
                                                        // access the first element in list
        /** See @ref Type_List_Front */
        const ObjectS Front() const;
                                                        // push a number or list to the end of the list
        /** See @ref Type_List_PushBack */
        void PushBack(const UTL::Object &);
        /** See @ref Type_List_PushBack */
        void PushBack(const char *);
        /** See @ref Type_List_PushBack */
        void PushBack(const ObjectSL &);
                                                        // pop a number from the end of the list
        /** See @ref Type_List_PopBack */
        const ObjectS PopBack();
                                                        // access the last element in list
        /** See @ref Type_List_Back */
        const ObjectS Back() const;
                                                        // erase all the elements in the list
        /** See @ref Type_List_Erase */
        void Erase();
                                                        // resize the list, optionally initialize new elements
        /** See @ref Type_Array_Resize */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
        /** See @ref Type_Array_Resize */
        void Resize(int size, const UTL::Object & val, SV_CONTENT content = SV_CONTENT_LOSE);
        /** See @ref Type_Array_Resize */
        void Resize(int size, const char * val, SV_CONTENT content = SV_CONTENT_LOSE);
                                                        // Get an instance of an iterator for this array
        /** See @ref Type_Iter_Traversal */
        const ObjectSLIter Begin();                     // read / write version
        /** See @ref Type_Iter_Traversal */
        const ObjectSLIter Begin() const;               // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref Type_Iter_Traversal */
        const ObjectSLIter RBegin();                    // read / write version
        /** See @ref Type_Iter_Traversal */
        const ObjectSLIter RBegin() const;              // read only version

                            // returns true if value is equal in any element.
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AnyEqual(const ObjectSL &) const;
                            // returns true if value is not contained within the elements.
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const UTL::Object &) const;
        /** See @ref NNType_Cond_AllSite */
    bool AllNotEqual(const ObjectSL &) const;

    friend class ObjectSLIter;
    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_LIST_S;
    protected:
        explicit ObjectSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// ***************************************************************************** 
// ObjectML class

/** @defgroup ObjectML Multisite Object List
@{
@ingroup Object_Arrays
*/
    /** @brief Class for ObjectM List */
    class ObjectML : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref Type_List_Constr */
        explicit ObjectML(int size = 0);                        // default and initialization constructor, size only
        /** See @ref Type_List_Constr */
        explicit ObjectML(int size, const UTL::Object & val);           // initialization constructor, size and default
        /** See @ref Type_List_Constr */
        explicit ObjectML(int size, const char * val);           // initialization constructor, size and default
        /** See @ref Type_List_Constr */
        explicit ObjectML(int size, const ObjectM &val);        // initialization constructor, size and default
        /** See @ref Type_List_Constr */
        ObjectML(const ObjectSL &);                             // initialization constructor
        /** See @ref Type_List_Constr */
        explicit ObjectML(const MagicVar &);                             // initialize with UTL_VOID, etc.
        /** See @ref Type_List_Constr */
        ObjectML(const ObjectML &);                             // copy constructor
        /** See @ref Type_List_Constr */
        ~ObjectML();                                    // destructor

                                                // Special operators
        /** See @ref Type_List_Index */
        ObjectSLRef operator [] (SITE);                           // access to data on specified site
        /** See @ref Type_List_Index */
        const ObjectSL operator [] (SITE) const;                // safe access version for reading
        /** See @ref Type_List_Index */
        const ObjectM operator [] (int) const;                  // multisite data read, can't be used to write
                                                // List operators
        /** See @ref Type_List_QOper */
        const ObjectML operator + (const UTL::Object &) const;          // add number to end of list on each site
        /** See @ref Type_List_QOper */
        const ObjectML operator + (const char *) const;         // add number to end of list on each site
        /** See @ref Type_List_QOper */
        const ObjectML operator + (const ObjectM &) const;      // add number to end of list on each site
        /** See @ref Type_List_QOper */
        const ObjectML operator + (const ObjectSL &) const;     // add specified list to end of list on each site
        /** See @ref Type_List_QOper */
        const ObjectML operator + (const ObjectML &) const;     // add per site lists to end
        /** See @ref Type_List_QOper */
        const ObjectML operator - (const UTL::Object &) const;          // remove number from list on each site
        /** See @ref Type_List_QOper */
        const ObjectML operator - (const char *) const;         // remove number from list on each site
        /** See @ref Type_List_QOper */
        const ObjectML operator - (const ObjectM &) const;      // remove number from list on each site
        /** See @ref Type_List_QOper */
        const ObjectML operator - (const ObjectSL &) const;     // remove specified list from list on each site
        /** See @ref Type_List_QOper */
        const ObjectML operator - (const ObjectML &) const;     // remove per site lists from list
                                                // Conditional operators
        /** See @ref Type_List_Compare */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref Type_List_Compare */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref Type_List_Compare */
        bool operator == (const UTL::Object &) const;                   // all sites equal to specified value
        /** See @ref Type_List_Compare */
        bool operator == (const char *) const;                  // all sites equal to specified value
        /** See @ref Type_List_Compare */
        bool operator == (const ObjectSL &) const;              // all sites equal to specified list
        /** See @ref Type_List_Compare */
        bool operator == (const ObjectML &) const;              // each site equal to specified list
        /** See @ref Type_List_Compare */
        bool operator != (const UTL::Object &) const;                   // all sites equal to specified value
        /** See @ref Type_List_Compare */
        bool operator != (const char *) const;                  // all sites equal to specified value
        /** See @ref Type_List_Compare */
        bool operator != (const ObjectSL &) const;              // all sites equal to specified list
        /** See @ref Type_List_Compare */
        bool operator != (const ObjectML &) const;              // each site equal to specified list
                                                // Assignment operators
        /** See @ref Type_List_Assign */
        ObjectML &operator = (const MagicVar &);                // assign to UTL_VOID, etc.
        /** See @ref Type_List_Assign */
        ObjectML &operator = (const UTL::Object &);                     // equal
        /** See @ref Type_List_Assign */
        ObjectML &operator = (const char *);                    // equal
        /** See @ref Type_List_Assign */
        ObjectML &operator = (const ObjectM &);                 // equal
        /** See @ref Type_List_Assign */
        ObjectML &operator = (const ObjectSL &);                // equal
        /** See @ref Type_List_Assign */
        ObjectML &operator = (const ObjectML &);                // equal
        /** See @ref Type_List_Assign */
        ObjectML &operator += (const UTL::Object &);                    // plus equal
        /** See @ref Type_List_Assign */
        ObjectML &operator += (const char *);                   // plus equal
        /** See @ref Type_List_Assign */
        ObjectML &operator += (const ObjectM &);                // plus equal
        /** See @ref Type_List_Assign */
        ObjectML &operator += (const ObjectSL &);               // plus equal
        /** See @ref Type_List_Assign */
        ObjectML &operator += (const ObjectML &);               // plus equal
        /** See @ref Type_List_Assign */
        ObjectML &operator -= (const UTL::Object &);                    // minus equal
        /** See @ref Type_List_Assign */
        ObjectML &operator -= (const char *);                   // minus equal
        /** See @ref Type_List_Assign */
        ObjectML &operator -= (const ObjectM &);                // minus equal
        /** See @ref Type_List_Assign */
        ObjectML &operator -= (const ObjectSL &);               // minus equal
        /** See @ref Type_List_Assign */
        ObjectML &operator -= (const ObjectML &);               // minus equal
                                                // Casting operators
                                                // Services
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
        const IntM Find(const ObjectM &val) const;
        /** See @ref Type_List_Find */
        const IntM Find(const ObjectM &val, const IntM &position) const;
                                                        // reverse find, search from end toward beginning.
        /** See @ref Type_List_Find */
        const IntM RFind(const ObjectM &val) const;
        /** See @ref Type_List_Find */
        const IntM RFind(const ObjectM &val, const IntM &position) const;
                                                        // count the number of instances found
        /** See @ref Type_List_Count */
        const IntM Count(const ObjectM &val) const;

                                                        // push a number or list to the front of the list
        /** See @ref Type_List_PushFront */
        void PushFront(const UTL::Object &);
        /** See @ref Type_List_PushFront */
        void PushFront(const char *);
        /** See @ref Type_List_PushFront */
        void PushFront(const ObjectM &);
        /** See @ref Type_List_PushFront */
        void PushFront(const ObjectSL &);
        /** See @ref Type_List_PushFront */
        void PushFront(const ObjectML &);
                                                        // pop a number from the front of the list
        /** See @ref Type_List_PopFront */
        const ObjectM PopFront();
                                                        // access the first element in list
        /** See @ref Type_List_Front */
        const ObjectM Front() const;
                                                        // push a number or list to the end of the list
        /** See @ref Type_List_PushBack */
        void PushBack(const UTL::Object &);
        /** See @ref Type_List_PushBack */
        void PushBack(const char *);
        /** See @ref Type_List_PushBack */
        void PushBack(const ObjectM &);
        /** See @ref Type_List_PushBack */
        void PushBack(const ObjectSL &);
        /** See @ref Type_List_PushBack */
        void PushBack(const ObjectML &);
                                                        // pop a number from the end of the list
        /** See @ref Type_List_PopBack */
        const ObjectM PopBack();
                                                        // access the last element in list
        /** See @ref Type_List_Back */
        const ObjectM Back() const;
                                                        // erase all the elements in the list
        /** See @ref Type_List_Erase */
        void Erase();
                                                        // resize the list, optionally initialize new elements
        /** See @ref Type_Array_Resize */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
        /** See @ref Type_Array_Resize */
        void Resize(int size, const UTL::Object & val, SV_CONTENT content = SV_CONTENT_LOSE);
        /** See @ref Type_Array_Resize */
        void Resize(int size, const char * val, SV_CONTENT content = SV_CONTENT_LOSE);
        /** See @ref Type_Array_Resize */
        void Resize(int size, const ObjectM &val, SV_CONTENT content = SV_CONTENT_LOSE);

                                                        // returns true if value is equal in any element.
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const UTL::Object &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const UTL::Object &) const;

                                                        // returns true if value is equal in any element.
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const ObjectSL &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const ObjectSL &) const;
                                                        // returns true if value in any site is equal to same
                                                        // site on the specified variable.
        /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const ObjectML &) const;
                                                        // returns true if value in any site is not equal to 
                                                        // same site on the specified variable.
        /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const ObjectML &) const;

                                                        // returns multisite bool representing the test
                                                        // for equal on each site.
        /** See @ref NNType_Cond_PerSite */
        const BoolM Equal(const ObjectSL &) const;
        /** See @ref NNType_Cond_PerSite */
        const BoolM Equal(const ObjectML &) const;
                                                        // returns multisite bool representing the test
                                                        // for not equal on each site.
        /** See @ref NNType_Cond_PerSite */
        const BoolM NotEqual(const ObjectSL &) const;
        /** See @ref NNType_Cond_PerSite */
        const BoolM NotEqual(const ObjectML &) const;
                                                        // assigns all loaded site values of the specified
                                                        // variable to this variable. Normal operation is
                                                        // on active sites.
        /** See @ref NNType_LoadedSitesAssign "LoadedSitesAssign" */
        void LoadedSitesAssign(const ObjectML &);

    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_LIST_M;
    protected:
        explicit ObjectML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfObjectSIter class - Read / Write data iterator class for ArrayOfObjectS class.

class ArrayOfObjectS;                                   // forward reference

/** @defgroup ObjectArrayOfS ArrayOf Object
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ArrayOf ObjectS */
    class RWArrayOfObjectSIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RWArrayOfObjectSIter();
        /** See @ref RWArrayOfBasicVarIterConstr */
        RWArrayOfObjectSIter(const RWArrayOfObjectSIter &);
        /** See @ref RWArrayOfBasicVarIterConstr */
        ~RWArrayOfObjectSIter();
                                                       // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RWArrayOfObjectSIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RWArrayOfObjectSIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RWArrayOfObjectSIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RWArrayOfObjectSIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RWArrayOfObjectSIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RWArrayOfObjectSIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RWArrayOfObjectSIter &operator = (const RWArrayOfObjectSIter &);      // copy another iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RWArrayOfObjectSIter &operator = (ArrayOfObjectS &);                    // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDerefR */
        ObjectS &operator * ();                         // access for read / write
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectS operator * () const;              // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectSIter class - Read only data iterator class for ArrayOfObjectS class.

    /** @brief Read-only iterator for ArrayOf ObjectS */
    class RArrayOfObjectSIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectSIter();
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectSIter(const RArrayOfObjectSIter &);
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectSIter(const RWArrayOfObjectSIter &);
        /** See @ref RWArrayOfBasicVarIterConstr */
        ~RArrayOfObjectSIter();
                                                // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RArrayOfObjectSIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RArrayOfObjectSIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RArrayOfObjectSIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RArrayOfObjectSIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RArrayOfObjectSIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RArrayOfObjectSIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RArrayOfObjectSIter &operator = (const RArrayOfObjectSIter &);          // copy another iterator
        /** See @ref RArrayOfBasicVarIterOperEqA0BVI */
        RArrayOfObjectSIter &operator = (const RWArrayOfObjectSIter &);       // copy RW iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RArrayOfObjectSIter &operator = (const ArrayOfObjectS &);     // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectS operator * () const;                      // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectS class

    /** @brief Class for ArrayOf ObjectS */
    class ArrayOfObjectS : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref ArrayOfBasicVarConstr */
        explicit ArrayOfObjectS(int size = 0);                  // default and initialization constructor, size only
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(int, const BasicVar&) */
        explicit ArrayOfObjectS(int size, const ObjectS &val);          // initialization constructor, size and default
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(const MagicVar&) */
        explicit ArrayOfObjectS(const MagicVar &);                       // initialize with UTL_VOID, etc.
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(ArrayOfBasicVar&) */
        explicit ArrayOfObjectS(ArrayOfObjectS &);              // non const copy constructor
        /** See @ref ArrayOfBasicVarConstConstr */
        ArrayOfObjectS(const ArrayOfObjectS &);                 // copy constructor
        /** See @ref ArrayOfBasicVarDestr */
        ~ArrayOfObjectS();                                      // destructor
                                                // Special operators
        /** See @ref ArrayOfBasicVarOperBrack */
        ObjectS &operator [] (int);                             // read or write a location
        /** See @ref ArrayOfBasicVarOperBrackR */
        const ObjectS operator [] (int) const;                  // read a location
                                                // Conditional operators
        /** See @ref ArrayOfBasicVarConstrMag */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarNotEqMag */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarEqEqBV */
        bool operator == (const ObjectS &) const;               // logical equal
        /** See @ref ArrayOfBasicVarEqEqAoBV */
        bool operator == (const ArrayOfObjectS &) const;       // logical equal
        /** See @ref ArrayOfBasicVarNotEqBV */
        bool operator != (const ObjectS &) const;               // logical not equal
        /** See @ref ArrayOfBasicVarNotEqAoBV */
        bool operator != (const ArrayOfObjectS &) const;       // logical not equal
                                                // Assignment operators
        /** See @ref BasicOperEqualMagic */
        ArrayOfObjectS &operator = (const MagicVar &);          // assign to UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarOperEqBV */
        ArrayOfObjectS &operator = (const ObjectS &);           // equal
        /** See @ref ArrayOfBasicVarOperEqAoBV */
        ArrayOfObjectS &operator = (const ArrayOfObjectS &);  // equal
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
        /** See @ref ArrayOfBasicVar::Slice() */
        const ArrayOfObjectS Slice(int start, int end) const;  // readable version
        /** See @ref ArrayOfBasicVar::Slice() */
        ArrayOfObjectS Slice(int start, int end);               // read - write version
                                                        // get the size of the array
        /** See @ref ArrayOfBasicVar::GetSize() */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, const ObjectS &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RWArrayOfObjectSIter Begin();                     // read / write version
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RArrayOfObjectSIter Begin() const;                // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RWArrayOfObjectSIter RBegin();                    // read / write version
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RArrayOfObjectSIter RBegin() const;               // read only version

                                                        // returns true if value is equal in any element.
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ObjectS &) const;
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ArrayOfObjectS &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ObjectS &) const;
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ArrayOfObjectS &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        /** See @ref ArrayOfBasicVar::Equal */
            const BoolS1D Equal(const ObjectS &) const;
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfObjectS &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ObjectS &) const;
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ArrayOfObjectS &) const;

        friend class RWArrayOfObjectSIter;
        friend class RArrayOfObjectSIter;
    protected:
        explicit ArrayOfObjectS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfObjectMIter class - Read / Write data iterator class for ArrayOfObjectM class.

class ArrayOfObjectM;                                   // forward reference

/** @defgroup ObjectArrayOfM ArrayOf Multisite Object
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ArrayOf ObjectM */
    class RWArrayOfObjectMIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RWArrayOfObjectMIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RWArrayOfObjectMIter(const RWArrayOfObjectMIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RWArrayOfObjectMIter();
                                                       // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RWArrayOfObjectMIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RWArrayOfObjectMIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RWArrayOfObjectMIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RWArrayOfObjectMIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RWArrayOfObjectMIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RWArrayOfObjectMIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RWArrayOfObjectMIter &operator = (const RWArrayOfObjectMIter &);      // copy another iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RWArrayOfObjectMIter &operator = (ArrayOfObjectM &);                    // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDerefR */
        ObjectM &operator * ();                         // access for read / write
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectM operator * () const;              // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectMIter class - Read only data iterator class for ArrayOfObjectM class.

    /** @brief Read-only iterator for ArrayOf ObjectM */
    class RArrayOfObjectMIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectMIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectMIter(const RArrayOfObjectMIter &);
        /** See @ref RArrayOfBasicVarIter::RArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectMIter(const RWArrayOfObjectMIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RArrayOfObjectMIter();
                                                // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RArrayOfObjectMIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RArrayOfObjectMIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RArrayOfObjectMIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RArrayOfObjectMIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RArrayOfObjectMIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RArrayOfObjectMIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RArrayOfObjectMIter &operator = (const RArrayOfObjectMIter &);          // copy another iterator
        /** See @ref RArrayOfBasicVarIterOperEqA0BVI */
        RArrayOfObjectMIter &operator = (const RWArrayOfObjectMIter &);       // copy RW iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RArrayOfObjectMIter &operator = (const ArrayOfObjectM &);     // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectM operator * () const;                      // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectM class

    /** @brief Class for ArrayOf ObjectM */
    class ArrayOfObjectM : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref ArrayOfBasicVarConstr */
        explicit ArrayOfObjectM(int size = 0);                  // default and initialization constructor, size only
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(int, const BasicVar&) */
        explicit ArrayOfObjectM(int size, const ObjectM &val);          // initialization constructor, size and default
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(const MagicVar&) */
        explicit ArrayOfObjectM(const MagicVar &);                       // initialize with UTL_VOID, etc.
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(ArrayOfBasicVar&) */
        explicit ArrayOfObjectM(ArrayOfObjectM &);              // non const copy constructor
        /** See @ref ArrayOfBasicVarConstConstr */
        ArrayOfObjectM(const ArrayOfObjectM &);                 // copy constructor
        /** See @ref ArrayOfBasicVarDestr */
        ~ArrayOfObjectM();                                      // destructor
                                                // Special operators
        /** See @ref ArrayOfBasicVarOperBrack */
        ObjectM &operator [] (int);                             // read or write a location
        /** See @ref ArrayOfBasicVarOperBrackR */
        const ObjectM operator [] (int) const;                  // read a location
                                                // Conditional operators
        /** See @ref ArrayOfBasicVarConstrMag */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarNotEqMag */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarEqEqBV */
        bool operator == (const ObjectM &) const;               // logical equal
        /** See @ref ArrayOfBasicVarEqEqAoBV */
        bool operator == (const ArrayOfObjectM &) const;       // logical equal
        /** See @ref ArrayOfBasicVarNotEqBV */
        bool operator != (const ObjectM &) const;               // logical not equal
        /** See @ref ArrayOfBasicVarNotEqAoBV */
        bool operator != (const ArrayOfObjectM &) const;       // logical not equal
                                                // Assignment operators
        /** See @ref BasicOperEqualMagic */
        ArrayOfObjectM &operator = (const MagicVar &);          // assign to UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarOperEqBV */
        ArrayOfObjectM &operator = (const ObjectM &);           // equal
        /** See @ref ArrayOfBasicVarOperEqAoBV */
        ArrayOfObjectM &operator = (const ArrayOfObjectM &);  // equal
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
        /** See @ref ArrayOfBasicVar::Slice() */
        const ArrayOfObjectM Slice(int start, int end) const;  // readable version
        /** See @ref ArrayOfBasicVar::Slice() */
        ArrayOfObjectM Slice(int start, int end);               // read - write version
                                                        // get the size of the array
        /** See @ref ArrayOfBasicVar::GetSize() */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, const ObjectM &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RWArrayOfObjectMIter Begin();                     // read / write version
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RArrayOfObjectMIter Begin() const;                // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RWArrayOfObjectMIter RBegin();                    // read / write version
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RArrayOfObjectMIter RBegin() const;               // read only version

                                                        // returns true if value is equal in any element.
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ObjectM &) const;
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ArrayOfObjectM &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ObjectM &) const;
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ArrayOfObjectM &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        /** See @ref ArrayOfBasicVar::Equal */
            const BoolS1D Equal(const ObjectM &) const;
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfObjectM &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ObjectM &) const;
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ArrayOfObjectM &) const;

        friend class RWArrayOfObjectMIter;
        friend class RArrayOfObjectMIter;
    protected:
        explicit ArrayOfObjectM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfObjectS1DIter class - Read / Write data iterator class for ArrayOfObjectS1D class.

class ArrayOfObjectS1D;                                 // forward reference

/** @defgroup ObjectArrayOfS1D ArrayOf Object Array
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ArrayOf ObjectS1D */
    class RWArrayOfObjectS1DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RWArrayOfObjectS1DIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RWArrayOfObjectS1DIter(const RWArrayOfObjectS1DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RWArrayOfObjectS1DIter();
                                                       // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RWArrayOfObjectS1DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RWArrayOfObjectS1DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RWArrayOfObjectS1DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RWArrayOfObjectS1DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RWArrayOfObjectS1DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RWArrayOfObjectS1DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RWArrayOfObjectS1DIter &operator = (const RWArrayOfObjectS1DIter &);      // copy another iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RWArrayOfObjectS1DIter &operator = (ArrayOfObjectS1D &);                // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDerefR */
        ObjectS1D &operator * ();                       // access for read / write
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectS1D operator * () const;            // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectS1DIter class - Read only data iterator class for ArrayOfObjectS1D class.

    /** @brief Read-only iterator for ArrayOf ObjectS1D */
    class RArrayOfObjectS1DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectS1DIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectS1DIter(const RArrayOfObjectS1DIter &);
        /** See @ref RArrayOfBasicVarIter::RArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectS1DIter(const RWArrayOfObjectS1DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RArrayOfObjectS1DIter();
                                                // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RArrayOfObjectS1DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RArrayOfObjectS1DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RArrayOfObjectS1DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RArrayOfObjectS1DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RArrayOfObjectS1DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RArrayOfObjectS1DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RArrayOfObjectS1DIter &operator = (const RArrayOfObjectS1DIter &);      // copy another iterator
        /** See @ref RArrayOfBasicVarIterOperEqA0BVI */
        RArrayOfObjectS1DIter &operator = (const RWArrayOfObjectS1DIter &);       // copy RW iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RArrayOfObjectS1DIter &operator = (const ArrayOfObjectS1D &);     // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectS1D operator * () const;                    // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectS1D class

    /** @brief Class for ArrayOf ObjectS1D */
    class ArrayOfObjectS1D : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref ArrayOfBasicVarConstr */
        explicit ArrayOfObjectS1D(int size = 0);                // default and initialization constructor, size only
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(int, const BasicVar&) */
        explicit ArrayOfObjectS1D(int size, const ObjectS1D &val);      // initialization constructor, size and default
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(const MagicVar&) */
        explicit ArrayOfObjectS1D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(ArrayOfBasicVar&) */
        explicit ArrayOfObjectS1D(ArrayOfObjectS1D &);          // non const copy constructor
        /** See @ref ArrayOfBasicVarConstConstr */
        ArrayOfObjectS1D(const ArrayOfObjectS1D &);             // copy constructor
        /** See @ref ArrayOfBasicVarDestr */
        ~ArrayOfObjectS1D();                                    // destructor
                                                // Special operators
        /** See @ref ArrayOfBasicVarOperBrack */
        ObjectS1D &operator [] (int);                           // read or write a location
        /** See @ref ArrayOfBasicVarOperBrackR */
        const ObjectS1D operator [] (int) const;                // read a location
                                                // Conditional operators
        /** See @ref ArrayOfBasicVarConstrMag */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarNotEqMag */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarEqEqBV */
        bool operator == (const ObjectS1D &) const;             // logical equal
        /** See @ref ArrayOfBasicVarEqEqAoBV */
        bool operator == (const ArrayOfObjectS1D &) const;       // logical equal
        /** See @ref ArrayOfBasicVarNotEqBV */
        bool operator != (const ObjectS1D &) const;             // logical not equal
        /** See @ref ArrayOfBasicVarNotEqAoBV */
        bool operator != (const ArrayOfObjectS1D &) const;       // logical not equal
                                                // Assignment operators
        /** See @ref BasicOperEqualMagic */
        ArrayOfObjectS1D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarOperEqBV */
        ArrayOfObjectS1D &operator = (const ObjectS1D &);       // equal
        /** See @ref ArrayOfBasicVarOperEqAoBV */
        ArrayOfObjectS1D &operator = (const ArrayOfObjectS1D &);  // equal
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
        /** See @ref ArrayOfBasicVar::Slice() */
        const ArrayOfObjectS1D Slice(int start, int end) const;  // readable version
        /** See @ref ArrayOfBasicVar::Slice() */
        ArrayOfObjectS1D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        /** See @ref ArrayOfBasicVar::GetSize() */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, const ObjectS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RWArrayOfObjectS1DIter Begin();                   // read / write version
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RArrayOfObjectS1DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RWArrayOfObjectS1DIter RBegin();                  // read / write version
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RArrayOfObjectS1DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ObjectS1D &) const;
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ArrayOfObjectS1D &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ObjectS1D &) const;
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ArrayOfObjectS1D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        /** See @ref ArrayOfBasicVar::Equal */
            const BoolS1D Equal(const ObjectS1D &) const;
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfObjectS1D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ObjectS1D &) const;
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ArrayOfObjectS1D &) const;

        friend class RWArrayOfObjectS1DIter;
        friend class RArrayOfObjectS1DIter;
    protected:
        explicit ArrayOfObjectS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfObjectM1DIter class - Read / Write data iterator class for ArrayOfObjectM1D class.

class ArrayOfObjectM1D;                                 // forward reference

/** @defgroup ObjectArrayOfM1D ArrayOf Multisite Object Array
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ArrayOf ObjectM1D */
    class RWArrayOfObjectM1DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RWArrayOfObjectM1DIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RWArrayOfObjectM1DIter(const RWArrayOfObjectM1DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RWArrayOfObjectM1DIter();
                                                       // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RWArrayOfObjectM1DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RWArrayOfObjectM1DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RWArrayOfObjectM1DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RWArrayOfObjectM1DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RWArrayOfObjectM1DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RWArrayOfObjectM1DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RWArrayOfObjectM1DIter &operator = (const RWArrayOfObjectM1DIter &);      // copy another iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RWArrayOfObjectM1DIter &operator = (ArrayOfObjectM1D &);                // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDerefR */
        ObjectM1D &operator * ();                       // access for read / write
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectM1D operator * () const;            // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectM1DIter class - Read only data iterator class for ArrayOfObjectM1D class.

    /** @brief Read-only iterator for ArrayOf ObjectM1D */
    class RArrayOfObjectM1DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectM1DIter();
        /** See @ref RWArrayOfBasicVarIterConstrAoBVI. The "R" version is for read-only access. */
        RArrayOfObjectM1DIter(const RArrayOfObjectM1DIter &);
        /** See @ref RArrayOfBasicVarIterConstrAoBVI */
        RArrayOfObjectM1DIter(const RWArrayOfObjectM1DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RArrayOfObjectM1DIter();
                                                // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RArrayOfObjectM1DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RArrayOfObjectM1DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RArrayOfObjectM1DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RArrayOfObjectM1DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RArrayOfObjectM1DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RArrayOfObjectM1DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RArrayOfObjectM1DIter &operator = (const RArrayOfObjectM1DIter &);      // copy another iterator
        /** See @ref RArrayOfBasicVarIterOperEqA0BVI */
        RArrayOfObjectM1DIter &operator = (const RWArrayOfObjectM1DIter &);       // copy RW iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RArrayOfObjectM1DIter &operator = (const ArrayOfObjectM1D &);     // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectM1D operator * () const;                    // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectM1D class

    /** @brief Class for ArrayOf ObjectM1D */
    class ArrayOfObjectM1D : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref ArrayOfBasicVarConstr */
        explicit ArrayOfObjectM1D(int size = 0);                // default and initialization constructor, size only
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(int, const BasicVar&) */
        explicit ArrayOfObjectM1D(int size, const ObjectM1D &val);      // initialization constructor, size and default
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(const MagicVar&) */
        explicit ArrayOfObjectM1D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(ArrayOfBasicVar&) */
        explicit ArrayOfObjectM1D(ArrayOfObjectM1D &);          // non const copy constructor
        /** See @ref ArrayOfBasicVarConstConstr */
        ArrayOfObjectM1D(const ArrayOfObjectM1D &);             // copy constructor
        /** See @ref ArrayOfBasicVarDestr */
        ~ArrayOfObjectM1D();                                    // destructor
                                                // Special operators
        /** See @ref ArrayOfBasicVarOperBrack */
        ObjectM1D &operator [] (int);                           // read or write a location
        /** See @ref ArrayOfBasicVarOperBrackR */
        const ObjectM1D operator [] (int) const;                // read a location
                                                // Conditional operators
        /** See @ref ArrayOfBasicVarConstrMag */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarNotEqMag */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarEqEqBV */
        bool operator == (const ObjectM1D &) const;             // logical equal
        /** See @ref ArrayOfBasicVarEqEqAoBV */
        bool operator == (const ArrayOfObjectM1D &) const;       // logical equal
        /** See @ref ArrayOfBasicVarNotEqBV */
        bool operator != (const ObjectM1D &) const;             // logical not equal
        /** See @ref ArrayOfBasicVarNotEqAoBV */
        bool operator != (const ArrayOfObjectM1D &) const;       // logical not equal
                                                // Assignment operators
        /** See @ref BasicOperEqualMagic */
        ArrayOfObjectM1D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarOperEqBV */
        ArrayOfObjectM1D &operator = (const ObjectM1D &);       // equal
        /** See @ref ArrayOfBasicVarOperEqAoBV */
        ArrayOfObjectM1D &operator = (const ArrayOfObjectM1D &);  // equal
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
        /** See @ref ArrayOfBasicVar::Slice() */
        const ArrayOfObjectM1D Slice(int start, int end) const;  // readable version
        /** See @ref ArrayOfBasicVar::Slice() */
        ArrayOfObjectM1D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        /** See @ref ArrayOfBasicVar::GetSize() */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, const ObjectM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RWArrayOfObjectM1DIter Begin();                   // read / write version
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RArrayOfObjectM1DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RWArrayOfObjectM1DIter RBegin();                  // read / write version
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RArrayOfObjectM1DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ObjectM1D &) const;
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ArrayOfObjectM1D &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ObjectM1D &) const;
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ArrayOfObjectM1D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ObjectM1D &) const;
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfObjectM1D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ObjectM1D &) const;
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ArrayOfObjectM1D &) const;

        friend class RWArrayOfObjectM1DIter;
        friend class RArrayOfObjectM1DIter;
    protected:
        explicit ArrayOfObjectM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfObjectS2DIter class - Read / Write data iterator class for ArrayOfObjectS2D class.

class ArrayOfObjectS2D;                                 // forward reference

/** @defgroup ObjectArrayOfS2D ArrayOf Object 2-Dimension Array
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ArrayOf ObjectS2D */
    class RWArrayOfObjectS2DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RWArrayOfObjectS2DIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RWArrayOfObjectS2DIter(const RWArrayOfObjectS2DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RWArrayOfObjectS2DIter();
                                                       // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RWArrayOfObjectS2DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RWArrayOfObjectS2DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RWArrayOfObjectS2DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RWArrayOfObjectS2DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RWArrayOfObjectS2DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RWArrayOfObjectS2DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RWArrayOfObjectS2DIter &operator = (const RWArrayOfObjectS2DIter &);      // copy another iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RWArrayOfObjectS2DIter &operator = (ArrayOfObjectS2D &);                // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDerefR */
        ObjectS2D &operator * ();                       // access for read / write
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectS2D operator * () const;            // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectS2DIter class - Read only data iterator class for ArrayOfObjectS2D class.

    /** @brief Read-only iterator for ArrayOf ObjectS2D */
    class RArrayOfObjectS2DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectS2DIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectS2DIter(const RArrayOfObjectS2DIter &);
        /** See @ref RArrayOfBasicVarIter::RArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectS2DIter(const RWArrayOfObjectS2DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RArrayOfObjectS2DIter();
                                                // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RArrayOfObjectS2DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RArrayOfObjectS2DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RArrayOfObjectS2DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RArrayOfObjectS2DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RArrayOfObjectS2DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RArrayOfObjectS2DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RArrayOfObjectS2DIter &operator = (const RArrayOfObjectS2DIter &);      // copy another iterator
        /** See @ref RArrayOfBasicVarIterOperEqA0BVI */
        RArrayOfObjectS2DIter &operator = (const RWArrayOfObjectS2DIter &);       // copy RW iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RArrayOfObjectS2DIter &operator = (const ArrayOfObjectS2D &);     // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectS2D operator * () const;                    // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectS2D class

    /** @brief Class for ArrayOf ObjectS2D */
    class ArrayOfObjectS2D : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref ArrayOfBasicVarConstr */
        explicit ArrayOfObjectS2D(int size = 0);                // default and initialization constructor, size only
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(int, const BasicVar&) */
        explicit ArrayOfObjectS2D(int size, const ObjectS2D &val);      // initialization constructor, size and default
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(const MagicVar&) */
        explicit ArrayOfObjectS2D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(ArrayOfBasicVar&) */
        explicit ArrayOfObjectS2D(ArrayOfObjectS2D &);          // non const copy constructor
        /** See @ref ArrayOfBasicVarConstConstr */
        ArrayOfObjectS2D(const ArrayOfObjectS2D &);             // copy constructor
        /** See @ref ArrayOfBasicVarDestr */
        ~ArrayOfObjectS2D();                                    // destructor
                                                // Special operators
        /** See @ref ArrayOfBasicVarOperBrack */
        ObjectS2D &operator [] (int);                           // read or write a location
        /** See @ref ArrayOfBasicVarOperBrackR */
        const ObjectS2D operator [] (int) const;                // read a location
                                                // Conditional operators
        /** See @ref ArrayOfBasicVarConstrMag */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarNotEqMag */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarEqEqBV */
        bool operator == (const ObjectS2D &) const;             // logical equal
        /** See @ref ArrayOfBasicVarEqEqAoBV */
        bool operator == (const ArrayOfObjectS2D &) const;       // logical equal
        /** See @ref ArrayOfBasicVarNotEqBV */
        bool operator != (const ObjectS2D &) const;             // logical not equal
        /** See @ref ArrayOfBasicVarNotEqAoBV */
        bool operator != (const ArrayOfObjectS2D &) const;       // logical not equal
                                                // Assignment operators
        /** See @ref BasicOperEqualMagic */
        ArrayOfObjectS2D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarOperEqBV */
        ArrayOfObjectS2D &operator = (const ObjectS2D &);       // equal
        /** See @ref ArrayOfBasicVarOperEqAoBV */
        ArrayOfObjectS2D &operator = (const ArrayOfObjectS2D &);  // equal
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
        /** See @ref ArrayOfBasicVar::Slice() */
        const ArrayOfObjectS2D Slice(int start, int end) const;  // readable version
        /** See @ref ArrayOfBasicVar::Slice() */
        ArrayOfObjectS2D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        /** See @ref ArrayOfBasicVar::GetSize() */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, const ObjectS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RWArrayOfObjectS2DIter Begin();                   // read / write version
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RArrayOfObjectS2DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RWArrayOfObjectS2DIter RBegin();                  // read / write version
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RArrayOfObjectS2DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ObjectS2D &) const;
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ArrayOfObjectS2D &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ObjectS2D &) const;
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ArrayOfObjectS2D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ObjectS2D &) const;
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfObjectS2D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ObjectS2D &) const;
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ArrayOfObjectS2D &) const;

        friend class RWArrayOfObjectS2DIter;
        friend class RArrayOfObjectS2DIter;
    protected:
        explicit ArrayOfObjectS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfObjectM2DIter class - Read / Write data iterator class for ArrayOfObjectM2D class.

class ArrayOfObjectM2D;                                 // forward reference

/** @defgroup ObjectArrayOfM2D ArrayOf Multisite Object 2-Dimension Array
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ArrayOf ObjectM2D */
    class RWArrayOfObjectM2DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RWArrayOfObjectM2DIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RWArrayOfObjectM2DIter(const RWArrayOfObjectM2DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RWArrayOfObjectM2DIter();
                                                       // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RWArrayOfObjectM2DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RWArrayOfObjectM2DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RWArrayOfObjectM2DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RWArrayOfObjectM2DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RWArrayOfObjectM2DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RWArrayOfObjectM2DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RWArrayOfObjectM2DIter &operator = (const RWArrayOfObjectM2DIter &);      // copy another iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RWArrayOfObjectM2DIter &operator = (ArrayOfObjectM2D &);                // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDerefR */
        ObjectM2D &operator * ();                       // access for read / write
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectM2D operator * () const;            // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectM2DIter class - Read only data iterator class for ArrayOfObjectM2D class.

    /** @brief Read-only iterator for ArrayOf ObjectM2D */
    class RArrayOfObjectM2DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectM2DIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectM2DIter(const RArrayOfObjectM2DIter &);
        /** See @ref RArrayOfBasicVarIter::RArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectM2DIter(const RWArrayOfObjectM2DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RArrayOfObjectM2DIter();
                                                // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RArrayOfObjectM2DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RArrayOfObjectM2DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RArrayOfObjectM2DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RArrayOfObjectM2DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RArrayOfObjectM2DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RArrayOfObjectM2DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RArrayOfObjectM2DIter &operator = (const RArrayOfObjectM2DIter &);      // copy another iterator
        /** See @ref RArrayOfBasicVarIterOperEqA0BVI */
        RArrayOfObjectM2DIter &operator = (const RWArrayOfObjectM2DIter &);       // copy RW iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RArrayOfObjectM2DIter &operator = (const ArrayOfObjectM2D &);     // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectM2D operator * () const;                    // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectM2D class

    /** @brief Class for ArrayOf ObjectM2D */
    class ArrayOfObjectM2D : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref ArrayOfBasicVarConstr */
        explicit ArrayOfObjectM2D(int size = 0);                // default and initialization constructor, size only
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(int, const BasicVar&) */
        explicit ArrayOfObjectM2D(int size, const ObjectM2D &val);      // initialization constructor, size and default
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(const MagicVar&) */
        explicit ArrayOfObjectM2D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(ArrayOfBasicVar&) */
        explicit ArrayOfObjectM2D(ArrayOfObjectM2D &);          // non const copy constructor
        /** See @ref ArrayOfBasicVarConstConstr */
        ArrayOfObjectM2D(const ArrayOfObjectM2D &);             // copy constructor
        /** See @ref ArrayOfBasicVarDestr */
        ~ArrayOfObjectM2D();                                    // destructor
                                                // Special operators
        /** See @ref ArrayOfBasicVarOperBrack */
        ObjectM2D &operator [] (int);                           // read or write a location
        /** See @ref ArrayOfBasicVarOperBrackR */
        const ObjectM2D operator [] (int) const;                // read a location
                                                // Conditional operators
        /** See @ref ArrayOfBasicVarConstrMag */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarNotEqMag */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarEqEqBV */
        bool operator == (const ObjectM2D &) const;             // logical equal
        /** See @ref ArrayOfBasicVarEqEqAoBV */
        bool operator == (const ArrayOfObjectM2D &) const;       // logical equal
        /** See @ref ArrayOfBasicVarNotEqBV */
        bool operator != (const ObjectM2D &) const;             // logical not equal
        /** See @ref ArrayOfBasicVarNotEqAoBV */
        bool operator != (const ArrayOfObjectM2D &) const;       // logical not equal
                                                // Assignment operators
        /** See @ref BasicOperEqualMagic */
        ArrayOfObjectM2D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarOperEqBV */
        ArrayOfObjectM2D &operator = (const ObjectM2D &);       // equal
        /** See @ref ArrayOfBasicVarOperEqAoBV */
        ArrayOfObjectM2D &operator = (const ArrayOfObjectM2D &);  // equal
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
        /** See @ref ArrayOfBasicVar::Slice() */
        const ArrayOfObjectM2D Slice(int start, int end) const;  // readable version
        /** See @ref ArrayOfBasicVar::Slice() */
        ArrayOfObjectM2D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        /** See @ref ArrayOfBasicVar::GetSize() */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, const ObjectM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RWArrayOfObjectM2DIter Begin();                   // read / write version
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RArrayOfObjectM2DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RWArrayOfObjectM2DIter RBegin();                  // read / write version
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RArrayOfObjectM2DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ObjectM2D &) const;
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ArrayOfObjectM2D &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ObjectM2D &) const;
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ArrayOfObjectM2D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ObjectM2D &) const;
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfObjectM2D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ObjectM2D &) const;
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ArrayOfObjectM2D &) const;

        friend class RWArrayOfObjectM2DIter;
        friend class RArrayOfObjectM2DIter;
    protected:
        explicit ArrayOfObjectM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfObjectSLIter class - Read / Write data iterator class for ArrayOfObjectSL class.

class ArrayOfObjectSL;                                  // forward reference

/** @defgroup ObjectArrayOfSL ArrayOf Object List
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ArrayOf ObjectS List */
    class RWArrayOfObjectSLIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RWArrayOfObjectSLIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RWArrayOfObjectSLIter(const RWArrayOfObjectSLIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RWArrayOfObjectSLIter();
                                                       // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RWArrayOfObjectSLIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RWArrayOfObjectSLIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RWArrayOfObjectSLIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RWArrayOfObjectSLIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RWArrayOfObjectSLIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RWArrayOfObjectSLIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RWArrayOfObjectSLIter &operator = (const RWArrayOfObjectSLIter &);      // copy another iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RWArrayOfObjectSLIter &operator = (ArrayOfObjectSL &);                  // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDerefR */
        ObjectSL &operator * ();                        // access for read / write
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectSL operator * () const;             // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectSLIter class - Read only data iterator class for ArrayOfObjectSL class.

    /** @brief Read-only iterator for ArrayOf ObjectS List */
    class RArrayOfObjectSLIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectSLIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectSLIter(const RArrayOfObjectSLIter &);
        /** See @ref RArrayOfBasicVarIter::RArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectSLIter(const RWArrayOfObjectSLIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RArrayOfObjectSLIter();
                                                // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RArrayOfObjectSLIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RArrayOfObjectSLIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RArrayOfObjectSLIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RArrayOfObjectSLIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RArrayOfObjectSLIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RArrayOfObjectSLIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RArrayOfObjectSLIter &operator = (const RArrayOfObjectSLIter &);        // copy another iterator
        /** See @ref RArrayOfBasicVarIterOperEqA0BVI */
        RArrayOfObjectSLIter &operator = (const RWArrayOfObjectSLIter &);       // copy RW iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RArrayOfObjectSLIter &operator = (const ArrayOfObjectSL &);     // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectSL operator * () const;                     // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectSL class

    /** @brief Class for ArrayOf ObjectS List */
    class ArrayOfObjectSL : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref ArrayOfBasicVarConstr */
        explicit ArrayOfObjectSL(int size = 0);                 // default and initialization constructor, size only
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(int, const BasicVar&) */
        explicit ArrayOfObjectSL(int size, const ObjectSL &val);        // initialization constructor, size and default
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(const MagicVar&) */
        explicit ArrayOfObjectSL(const MagicVar &);                      // initialize with UTL_VOID, etc.
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(ArrayOfBasicVar&) */
        explicit ArrayOfObjectSL(ArrayOfObjectSL &);            // non const copy constructor
        /** See @ref ArrayOfBasicVarConstConstr */
        ArrayOfObjectSL(const ArrayOfObjectSL &);               // copy constructor
        /** See @ref ArrayOfBasicVarDestr */
        ~ArrayOfObjectSL();                                     // destructor
                                                // Special operators
        /** See @ref ArrayOfBasicVarOperBrack */
        ObjectSL &operator [] (int);                            // read or write a location
        /** See @ref ArrayOfBasicVarOperBrackR */
        const ObjectSL operator [] (int) const;                 // read a location
                                                // Conditional operators
        /** See @ref ArrayOfBasicVarConstrMag */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarNotEqMag */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarEqEqBV */
        bool operator == (const ObjectSL &) const;              // logical equal
        /** See @ref ArrayOfBasicVarEqEqAoBV */
        bool operator == (const ArrayOfObjectSL &) const;       // logical equal
        /** See @ref ArrayOfBasicVarNotEqBV */
        bool operator != (const ObjectSL &) const;              // logical not equal
        /** See @ref ArrayOfBasicVarNotEqAoBV */
        bool operator != (const ArrayOfObjectSL &) const;       // logical not equal
                                                // Assignment operators
        /** See @ref BasicOperEqualMagic */
        ArrayOfObjectSL &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarOperEqBV */
        ArrayOfObjectSL &operator = (const ObjectSL &);         // equal
        /** See @ref ArrayOfBasicVarOperEqAoBV */
        ArrayOfObjectSL &operator = (const ArrayOfObjectSL &);  // equal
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
        /** See @ref ArrayOfBasicVar::Slice() */
        const ArrayOfObjectSL Slice(int start, int end) const;  // readable version
        /** See @ref ArrayOfBasicVar::Slice() */
        ArrayOfObjectSL Slice(int start, int end);              // read - write version
                                                        // get the size of the array
        /** See @ref ArrayOfBasicVar::GetSize() */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, const ObjectSL &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RWArrayOfObjectSLIter Begin();                    // read / write version
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RArrayOfObjectSLIter Begin() const;               // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RWArrayOfObjectSLIter RBegin();                   // read / write version
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RArrayOfObjectSLIter RBegin() const;              // read only version

                                                        // returns true if value is equal in any element.
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ObjectSL &) const;
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ArrayOfObjectSL &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ObjectSL &) const;
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ArrayOfObjectSL &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ObjectSL &) const;
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfObjectSL &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ObjectSL &) const;
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ArrayOfObjectSL &) const;

        friend class RWArrayOfObjectSLIter;
        friend class RArrayOfObjectSLIter;
    protected:
        explicit ArrayOfObjectSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfObjectMLIter class - Read / Write data iterator class for ArrayOfObjectML class.

class ArrayOfObjectML;                                  // forward reference

/** @defgroup ObjectArrayOfML ArrayOf Multisite Object List
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ArrayOf ObjectM List */
    class RWArrayOfObjectMLIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RWArrayOfObjectMLIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RWArrayOfObjectMLIter(const RWArrayOfObjectMLIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RWArrayOfObjectMLIter();
                                                       // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RWArrayOfObjectMLIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RWArrayOfObjectMLIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RWArrayOfObjectMLIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RWArrayOfObjectMLIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RWArrayOfObjectMLIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RWArrayOfObjectMLIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RWArrayOfObjectMLIter &operator = (const RWArrayOfObjectMLIter &);      // copy another iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RWArrayOfObjectMLIter &operator = (ArrayOfObjectML &);                  // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDerefR */
        ObjectML &operator * ();                        // access for read / write
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectML operator * () const;             // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectMLIter class - Read only data iterator class for ArrayOfObjectML class.

    /** @brief Read-only iterator for ArrayOf ObjectM List */
    class RArrayOfObjectMLIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectMLIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectMLIter(const RArrayOfObjectMLIter &);
        /** See @ref RArrayOfBasicVarIter::RArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectMLIter(const RWArrayOfObjectMLIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RArrayOfObjectMLIter();
                                                // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RArrayOfObjectMLIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RArrayOfObjectMLIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RArrayOfObjectMLIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RArrayOfObjectMLIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RArrayOfObjectMLIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RArrayOfObjectMLIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RArrayOfObjectMLIter &operator = (const RArrayOfObjectMLIter &);        // copy another iterator
        /** See @ref RArrayOfBasicVarIterOperEqA0BVI */
        RArrayOfObjectMLIter &operator = (const RWArrayOfObjectMLIter &);       // copy RW iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RArrayOfObjectMLIter &operator = (const ArrayOfObjectML &);     // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectML operator * () const;                     // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectML class

    /** @brief Class for ArrayOf ObjectM List */
    class ArrayOfObjectML : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref ArrayOfBasicVarConstr */
        explicit ArrayOfObjectML(int size = 0);                 // default and initialization constructor, size only
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(int, const BasicVar&) */
        explicit ArrayOfObjectML(int size, const ObjectML &val);        // initialization constructor, size and default
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(const MagicVar&) */
        explicit ArrayOfObjectML(const MagicVar &);                      // initialize with UTL_VOID, etc.
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(ArrayOfBasicVar&) */
        explicit ArrayOfObjectML(ArrayOfObjectML &);            // non const copy constructor
        /** See @ref ArrayOfBasicVarConstConstr */
        ArrayOfObjectML(const ArrayOfObjectML &);               // copy constructor
        /** See @ref ArrayOfBasicVarDestr */
        ~ArrayOfObjectML();                                     // destructor
                                                // Special operators
        /** See @ref ArrayOfBasicVarOperBrack */
        ObjectML &operator [] (int);                            // read or write a location
        /** See @ref ArrayOfBasicVarOperBrackR */
        const ObjectML operator [] (int) const;                 // read a location
                                                // Conditional operators
        /** See @ref ArrayOfBasicVarConstrMag */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarNotEqMag */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarEqEqBV */
        bool operator == (const ObjectML &) const;              // logical equal
        /** See @ref ArrayOfBasicVarEqEqAoBV */
        bool operator == (const ArrayOfObjectML &) const;       // logical equal
        /** See @ref ArrayOfBasicVarNotEqBV */
        bool operator != (const ObjectML &) const;              // logical not equal
        /** See @ref ArrayOfBasicVarNotEqAoBV */
        bool operator != (const ArrayOfObjectML &) const;       // logical not equal
                                                // Assignment operators
        /** See @ref BasicOperEqualMagic */
        ArrayOfObjectML &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarOperEqBV */
        ArrayOfObjectML &operator = (const ObjectML &);         // equal
        /** See @ref ArrayOfBasicVarOperEqAoBV */
        ArrayOfObjectML &operator = (const ArrayOfObjectML &);  // equal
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
        /** See @ref ArrayOfBasicVar::Slice() */
        const ArrayOfObjectML Slice(int start, int end) const;  // readable version
        /** See @ref ArrayOfBasicVar::Slice() */
        ArrayOfObjectML Slice(int start, int end);              // read - write version
                                                        // get the size of the array
        /** See @ref ArrayOfBasicVar::GetSize() */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, const ObjectML &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RWArrayOfObjectMLIter Begin();                    // read / write version
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RArrayOfObjectMLIter Begin() const;               // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RWArrayOfObjectMLIter RBegin();                   // read / write version
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RArrayOfObjectMLIter RBegin() const;              // read only version

                                                        // returns true if value is equal in any element.
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ObjectML &) const;
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ArrayOfObjectML &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ObjectML &) const;
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ArrayOfObjectML &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        /** See @ref ArrayOfBasicVar::Equal */
            const BoolS1D Equal(const ObjectML &) const;
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfObjectML &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ObjectML &) const;
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ArrayOfObjectML &) const;

        friend class RWArrayOfObjectMLIter;
        friend class RArrayOfObjectMLIter;
    protected:
        explicit ArrayOfObjectML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} ObjectArrayOfML */

// *****************************************************************************
// RWArrayOfObjectS3DIter class - Read / Write data iterator class for ArrayOfObjectS3D class.

class ArrayOfObjectS3D;                                 // forward reference

/** @defgroup ObjectArrayOfS3D ArrayOf Object 3-Dimension Array
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ArrayOf ObjectS3D */
    class RWArrayOfObjectS3DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RWArrayOfObjectS3DIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RWArrayOfObjectS3DIter(const RWArrayOfObjectS3DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RWArrayOfObjectS3DIter();
                                                       // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RWArrayOfObjectS3DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RWArrayOfObjectS3DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RWArrayOfObjectS3DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RWArrayOfObjectS3DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RWArrayOfObjectS3DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RWArrayOfObjectS3DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RWArrayOfObjectS3DIter &operator = (const RWArrayOfObjectS3DIter &);      // copy another iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RWArrayOfObjectS3DIter &operator = (ArrayOfObjectS3D &);                // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDerefR */
        ObjectS3D &operator * ();                       // access for read / write
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectS3D operator * () const;            // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectS3DIter class - Read only data iterator class for ArrayOfObjectS3D class.

    /** @brief Read-only iterator for ArrayOf ObjectS3D */
    class RArrayOfObjectS3DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectS3DIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectS3DIter(const RArrayOfObjectS3DIter &);
        /** See @ref RArrayOfBasicVarIter::RArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectS3DIter(const RWArrayOfObjectS3DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RArrayOfObjectS3DIter();
                                                // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RArrayOfObjectS3DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RArrayOfObjectS3DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RArrayOfObjectS3DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RArrayOfObjectS3DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RArrayOfObjectS3DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RArrayOfObjectS3DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RArrayOfObjectS3DIter &operator = (const RArrayOfObjectS3DIter &);      // copy another iterator
        /** See @ref RArrayOfBasicVarIterOperEqA0BVI */
        RArrayOfObjectS3DIter &operator = (const RWArrayOfObjectS3DIter &);       // copy RW iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RArrayOfObjectS3DIter &operator = (const ArrayOfObjectS3D &);     // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectS3D operator * () const;                    // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectS3D class

    /** @brief Class for ArrayOf ObjectS3D */
    class ArrayOfObjectS3D : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref ArrayOfBasicVarConstr */
        explicit ArrayOfObjectS3D(int size = 0);                // default and initialization constructor, size only
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(int, const BasicVar&) */
        explicit ArrayOfObjectS3D(int size, const ObjectS3D &val);      // initialization constructor, size and default
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(const MagicVar&) */
        explicit ArrayOfObjectS3D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(ArrayOfBasicVar&) */
        explicit ArrayOfObjectS3D(ArrayOfObjectS3D &);          // non const copy constructor
        /** See @ref ArrayOfBasicVarConstConstr */
        ArrayOfObjectS3D(const ArrayOfObjectS3D &);             // copy constructor
        /** See @ref ArrayOfBasicVarDestr */
        ~ArrayOfObjectS3D();                                    // destructor
                                                // Special operators
        /** See @ref ArrayOfBasicVarOperBrack */
        ObjectS3D &operator [] (int);                           // read or write a location
        /** See @ref ArrayOfBasicVarOperBrackR */
        const ObjectS3D operator [] (int) const;                // read a location
                                                // Conditional operators
        /** See @ref ArrayOfBasicVarConstrMag */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarNotEqMag */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarEqEqBV */
        bool operator == (const ObjectS3D &) const;             // logical equal
        /** See @ref ArrayOfBasicVarEqEqAoBV */
        bool operator == (const ArrayOfObjectS3D &) const;       // logical equal
        /** See @ref ArrayOfBasicVarNotEqBV */
        bool operator != (const ObjectS3D &) const;             // logical not equal
        /** See @ref ArrayOfBasicVarNotEqAoBV */
        bool operator != (const ArrayOfObjectS3D &) const;       // logical not equal
                                                // Assignment operators
        /** See @ref BasicOperEqualMagic */
        ArrayOfObjectS3D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarOperEqBV */
        ArrayOfObjectS3D &operator = (const ObjectS3D &);       // equal
        /** See @ref ArrayOfBasicVarOperEqAoBV */
        ArrayOfObjectS3D &operator = (const ArrayOfObjectS3D &);  // equal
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
        /** See @ref ArrayOfBasicVar::Slice() */
        const ArrayOfObjectS3D Slice(int start, int end) const;  // readable version
        /** See @ref ArrayOfBasicVar::Slice() */
        ArrayOfObjectS3D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        /** See @ref ArrayOfBasicVar::GetSize() */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, const ObjectS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RWArrayOfObjectS3DIter Begin();                   // read / write version
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RArrayOfObjectS3DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RWArrayOfObjectS3DIter RBegin();                  // read / write version
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RArrayOfObjectS3DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ObjectS3D &) const;
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ArrayOfObjectS3D &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ObjectS3D &) const;
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ArrayOfObjectS3D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ObjectS3D &) const;
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfObjectS3D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ObjectS3D &) const;
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ArrayOfObjectS3D &) const;

        friend class RWArrayOfObjectS3DIter;
        friend class RArrayOfObjectS3DIter;
    protected:
        explicit ArrayOfObjectS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

// *****************************************************************************
// RWArrayOfObjectM3DIter class - Read / Write data iterator class for ArrayOfObjectM3D class.

class ArrayOfObjectM3D;                                 // forward reference

/** @defgroup ObjectArrayOfM3D ArrayOf Multisite Object 3-Dimension Array
@{
@ingroup Object_Arrays
*/
    /** @brief Read-write iterator for ArrayOf ObjectM3D */
    class RWArrayOfObjectM3DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RWArrayOfObjectM3DIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RWArrayOfObjectM3DIter(const RWArrayOfObjectM3DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RWArrayOfObjectM3DIter();
                                                       // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RWArrayOfObjectM3DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RWArrayOfObjectM3DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RWArrayOfObjectM3DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RWArrayOfObjectM3DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RWArrayOfObjectM3DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RWArrayOfObjectM3DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RWArrayOfObjectM3DIter &operator = (const RWArrayOfObjectM3DIter &);      // copy another iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RWArrayOfObjectM3DIter &operator = (ArrayOfObjectM3D &);                // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDerefR */
        ObjectM3D &operator * ();                       // access for read / write
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectM3D operator * () const;            // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectM3DIter class - Read only data iterator class for ArrayOfObjectM3D class.

    /** @brief Read-only iterator for ArrayOf ObjectM3D */
    class RArrayOfObjectM3DIter
    {
    public:
        /** See @ref RWArrayOfBasicVarIterConstr */
        RArrayOfObjectM3DIter();
        /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectM3DIter(const RArrayOfObjectM3DIter &);
        /** See @ref RArrayOfBasicVarIter::RArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
        RArrayOfObjectM3DIter(const RWArrayOfObjectM3DIter &);
        /** See @ref RWArrayOfBasicVarIterDest */
        ~RArrayOfObjectM3DIter();
                                                // Traversal operators
        /** See @ref RWArrayOfBasicVarIterPlusPlus */
        RArrayOfObjectM3DIter &operator ++ ();
        /** See @ref RWArrayOfBasicVarIterPlusEq */
        RArrayOfObjectM3DIter &operator += (int);
        /** See @ref RWArrayOfBasicVarIterMinusMinus */
        RArrayOfObjectM3DIter &operator -- ();
        /** See @ref RWArrayOfBasicVarIterMinusEq */
        RArrayOfObjectM3DIter &operator -= (int);
                                                // Comparison operators
        /** See @ref RWArrayOfBasicVarIterOperEqEq */
        bool operator == (const RArrayOfObjectM3DIter &) const;
        /** See @ref RWArrayOfBasicVarIterOperNotEq */
        bool operator != (const RArrayOfObjectM3DIter &) const;
                                                // Assignment operators
        /** See @ref RWArrayOfBasicVarIterCopy */
        RArrayOfObjectM3DIter &operator = (const RArrayOfObjectM3DIter &);      // copy another iterator
        /** See @ref RArrayOfBasicVarIterOperEqA0BVI */
        RArrayOfObjectM3DIter &operator = (const RWArrayOfObjectM3DIter &);       // copy RW iterator
        /** See @ref RWArrayOfBasicVarIterOperEqAoBV */
        RArrayOfObjectM3DIter &operator = (const ArrayOfObjectM3D &);     // iterator for read / write
                                                // Dref operator
        /** See @ref RWArrayOfBasicVarIterDeref */
        const ObjectM3D operator * () const;                    // access for read only
                                                // Traversal
        /** See @ref RWArrayOfBasicVarIter::Begin */
        void Begin();                                   // start at beginning
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        void RBegin();                                  // start at end
        /** See @ref RWArrayOfBasicVarIter::End */
        bool End() const;                               // have we reached the end?
        /** See @ref RWArrayOfBasicVarIter::REnd */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectM3D class

    /** @brief Class for ArrayOf ObjectM3D */
    class ArrayOfObjectM3D : public BasicVar
    {
    public:
                                                // Administration
        /** See @ref ArrayOfBasicVarConstr */
        explicit ArrayOfObjectM3D(int size = 0);                // default and initialization constructor, size only
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(int, const BasicVar&) */
        explicit ArrayOfObjectM3D(int size, const ObjectM3D &val);      // initialization constructor, size and default
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(const MagicVar&) */
        explicit ArrayOfObjectM3D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        /** See @ref ArrayOfBasicVar::ArrayOfBasicVar(ArrayOfBasicVar&) */
        explicit ArrayOfObjectM3D(ArrayOfObjectM3D &);          // non const copy constructor
        /** See @ref ArrayOfBasicVarConstConstr */
        ArrayOfObjectM3D(const ArrayOfObjectM3D &);             // copy constructor
        /** See @ref ArrayOfBasicVarDestr */
        ~ArrayOfObjectM3D();                                    // destructor
                                                // Special operators
        /** See @ref ArrayOfBasicVarOperBrack */
        ObjectM3D &operator [] (int);                           // read or write a location
        /** See @ref ArrayOfBasicVarOperBrackR */
        const ObjectM3D operator [] (int) const;                // read a location
                                                // Conditional operators
        /** See @ref ArrayOfBasicVarConstrMag */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarNotEqMag */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarEqEqBV */
        bool operator == (const ObjectM3D &) const;             // logical equal
        /** See @ref ArrayOfBasicVarEqEqAoBV */
        bool operator == (const ArrayOfObjectM3D &) const;       // logical equal
        /** See @ref ArrayOfBasicVarNotEqBV */
        bool operator != (const ObjectM3D &) const;             // logical not equal
        /** See @ref ArrayOfBasicVarNotEqAoBV */
        bool operator != (const ArrayOfObjectM3D &) const;       // logical not equal
                                                // Assignment operators
        /** See @ref BasicOperEqualMagic */
        ArrayOfObjectM3D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        /** See @ref ArrayOfBasicVarOperEqBV */
        ArrayOfObjectM3D &operator = (const ObjectM3D &);       // equal
        /** See @ref ArrayOfBasicVarOperEqAoBV */
        ArrayOfObjectM3D &operator = (const ArrayOfObjectM3D &);  // equal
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
        /** See @ref ArrayOfBasicVar::Slice() */
        const ArrayOfObjectM3D Slice(int start, int end) const;  // readable version
        /** See @ref ArrayOfBasicVar::Slice() */
        ArrayOfObjectM3D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        /** See @ref ArrayOfBasicVar::GetSize() */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        /** See @ref ArrayOfBasicVar::Resize() */
        void Resize(int size, const ObjectM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RWArrayOfObjectM3DIter Begin();                   // read / write version
        /** See @ref RWArrayOfBasicVarIter::Begin */
        const RArrayOfObjectM3DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RWArrayOfObjectM3DIter RBegin();                  // read / write version
        /** See @ref RWArrayOfBasicVarIter::RBegin */
        const RArrayOfObjectM3DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ObjectM3D &) const;
        /** See @ref ArrayOfBasicVar::AnyEqual */
        bool AnyEqual(const ArrayOfObjectM3D &) const;
                                                        // returns true if value is not equal in any element.
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ObjectM3D &) const;
        /** See @ref ArrayOfBasicVar::AllNotEqual */
        bool AllNotEqual(const ArrayOfObjectM3D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ObjectM3D &) const;
        /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfObjectM3D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ObjectM3D &) const;
        /** See @ref ArrayOfBasicVar::NotEqual */
        const BoolS1D NotEqual(const ArrayOfObjectM3D &) const;

        friend class RWArrayOfObjectM3DIter;
        friend class RArrayOfObjectM3DIter;
    protected:
        explicit ArrayOfObjectM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */

/** @} Object_Arrays */
/** @} Object_Ref */
} // namespace UTL

